
#if defined(WADING)
#define KC2 c15_def.x
#define KCM1 c15_def.y
#define KC0 c15_def.z
#define KFADE c15_def.w
#define KHALF c4_def.x
#define KS2 c4_def.y
#define KDIST c4_def.z
#define KA c4_def.w
#define KREFL c13_def.x
#define KREFL0 c13_def.y
#define KZ0 c13_def.z
#define KZ1 c13_def.w
#define KRAMP c14_def.x
#define KONE c14_def.y
#elif defined(DEPTH)
#define KC2 c14_def.x
#define KCM1 c14_def.y
#define KC0 c14_def.z
#define KFADE c14_def.w
#define KS2 c4_def.x
#define KDIST c4_def.y
#define KREFL c4_def.z
#define KREFL0 c4_def.w
#define KA c13_def.x
#define KZ0 c13_def.y
#define KZ1 c13_def.z
#define KRAMP c12_def.x
#define KONE c12_def.y
#else
#define KC2 c12_def.x
#define KCM1 c12_def.y
#define KC0 c12_def.z
#define KFADE c12_def.w
#define KS2 c4_def.x
#define KDIST c4_def.y
#define KREFL c4_def.z
#define KREFL0 c4_def.w
#endif

#ifdef WATER_STYLES
// Styles 1 and 2 (wtr.style.x): the same inputs and the same colour model as the original, with the wave normal
// built so that its pattern does not repeat, a GGX sun glint in place of the original's Phong specular, and a foam
// line along the shore. Tuning (WaterParams::afTune):
//   tune[0]  x scale of the second octave, y scale of the third, z their rotation (radians, + and -), w scale of the
//            large-scale variation (per normal-map tile)
//   tune[1]  x, y the variation's low and high wave strength, z glint roughness at no wind, w roughness per unit of
//            wind velocity
//   tune[2]  x foam band and soft edge (depth-map units past the waterline), y foam strength, z glint strength, w hex cell size
//            (normal-map tiles)
vec2 w_rot(vec2 v, float a) {
    float c = cos(a), s = sin(a);
    return vec2(c * v.x - s * v.y, s * v.x + c * v.y);
}
uvec2 w_ihash(vec2 p) {
    uvec2 q = uvec2(ivec2(floor(p))) * uvec2(1597334673u, 3812015801u);
    uint n = (q.x ^ q.y) * 1597334673u;
    return uvec2(n, n * 3812015801u);
}
vec2 w_hash2(vec2 p) { return vec2(w_ihash(p)) * (1.0 / 4294967296.0); }
float w_noise(vec2 p) {
    vec2 i = floor(p), f = fract(p);
    vec2 u = f * f * (3.0 - 2.0 * f);
    float a = w_hash2(i).x, b = w_hash2(i + vec2(1.0, 0.0)).x;
    float c = w_hash2(i + vec2(0.0, 1.0)).x, d = w_hash2(i + vec2(1.0, 1.0)).x;
    return mix(mix(a, b, u.x), mix(c, d, u.x), u.y);
}
// The depth map (s3) with a cubic B-spline from four bilinear taps: smooth contours where the bilinear map shows its
// texels.
#ifdef DEPTH
float w_depth_cubic(vec2 uv) {
    vec2 ts = vec2(textureSize(s3, 0));
    vec2 st = uv * ts - 0.5;
    vec2 i = floor(st), f = st - i, f2 = f * f, f3 = f2 * f;
    vec2 w0 = (1.0 - 3.0 * f + 3.0 * f2 - f3) / 6.0, w1 = (4.0 - 6.0 * f2 + 3.0 * f3) / 6.0;
    vec2 w2 = (1.0 + 3.0 * f + 3.0 * f2 - 3.0 * f3) / 6.0, w3 = f3 / 6.0;
    vec2 g0 = w0 + w1, g1 = w2 + w3;
    vec2 h0 = (i - 0.5 + w1 / g0) / ts, h1 = (i + 1.5 + w3 / g1) / ts;
    return g0.y * (g0.x * texture(s3, h0).x + g1.x * texture(s3, vec2(h1.x, h0.y)).x) +
           g1.y * (g0.x * texture(s3, vec2(h0.x, h1.y)).x + g1.x * texture(s3, h1).x);
}
#endif
// Cellular (Worley) noise: the distances to the nearest and the second-nearest feature point; F2 - F1 is 0 on the cell
// borders, the foam's lace.
vec2 w_cell(vec2 x) {
    vec2 i = floor(x), f = x - i;
    float f1 = 8.0, f2 = 8.0;
    for (int k = -1; k <= 1; k++)
        for (int j = -1; j <= 1; j++) {
            vec2 o = vec2(float(j), float(k));
            vec2 r = o + w_hash2(i + o) - f;
            float d = dot(r, r);
            if (d < f1) { f2 = f1; f1 = d; } else if (d < f2) f2 = d;
        }
    return sqrt(vec2(f1, f2));
}
// The foam's cover at past (0 at the waterline, 1 one foam band out) for the foam styles 2-4, 0 to 1; pw is the
// normal-map coordinates' change per pixel, so the lace thins to its average where its cells shrink below a few
// pixels. Tuning (lace and lapping): ftune[0] x cells and y bubbles per normal-map
// tile, z the hole radius one band out, w the opacity; ftune[1] (lapping) x crests per band, y their speed (bands per
// second), z crest width, w the swash's reach; ftune[2] x the rim's width, y the swash's speed (radians per second),
// z the cells' drift, w how much the crests break up.
float w_foam_cover(float past, vec2 p, float pw, float t, float fs) {
    if (past >= 1.6)
        return 0.0;
    float dens = 1.0 - smoothstep(0.0, 1.0, past);
    if (fs < 2.5) {
        // Edge: a dense rim along the waterline, its width wandering, and a detached thinner line further out.
        float w = 0.25 + 0.35 * w_noise(p * 7.0);
        float rim = 1.0 - smoothstep(w * 0.7, w, past);
        float at = 0.6 + 0.2 * w_noise(p * 5.0 + vec2(7.0, 3.0));
        float line = 1.0 - smoothstep(0.03, 0.08, abs(past - at));
        line *= smoothstep(0.4, 0.55, w_noise(p * 13.0 + vec2(1.0, 9.0)));
        return max(rim, line * 0.85);
    }
    // Lace: a foam mass with round holes (the distance to the nearest cell point under a hole radius), the holes
    // growing from none at the waterline until only thin strands are left one band out; a second, finer scale of
    // bubbles, and the cells warped so that no grid shows.
    vec2 warp = vec2(w_noise(p * 5.0), w_noise(p * 5.0 + vec2(3.0, 7.0))) - 0.5;
    float drift = t * wtr.ftune[2].z;
    vec2 c1 = w_cell(p * wtr.ftune[0].x + warp * 1.6 + vec2(0.0, drift * 0.02));
    vec2 c2 = w_cell(p * wtr.ftune[0].y + warp * 3.0 + vec2(5.3, 1.7) - vec2(drift * 0.03, 0.0));
    float open = 1.0 - dens;
    float hole = mix(-0.15, wtr.ftune[0].z, open);
    float lace = smoothstep(hole, hole + 0.12, c1.x);
    lace *= smoothstep(hole * 0.6, hole * 0.6 + 0.1, c2.x);
    lace *= smoothstep(0.0, 0.08, dens);
    float rim = 0.0;
    if (fs > 3.5) {
        // Lapping: crests rolling in to the shore, made of the same bubbles, and a solid swash that runs up and back.
        float ph = fract(past * wtr.ftune[1].x + t * wtr.ftune[1].y + 0.5 * w_noise(p * 2.5));
        float crest = smoothstep(0.95 - wtr.ftune[1].z, 0.95, ph) * (1.0 - smoothstep(0.95, 1.0, ph));
        float br = wtr.ftune[2].w;
        float bubbly = smoothstep(br, br + 0.15, c1.x) * smoothstep(br * 0.6, br * 0.6 + 0.15, c2.x);
        lace = max(lace * 0.8, crest * bubbly * smoothstep(0.0, 0.25, dens));
        float run = wtr.ftune[1].w * sin(t * wtr.ftune[2].y + 6.0 * w_noise(p * 1.5));
        float rw = wtr.ftune[2].x;
        rim = 1.0 - smoothstep(rw * 0.5 + run, rw * 1.5 + run, past + 0.12 * (w_noise(p * 6.0) - 0.5));
    }
    // Where the cells shrink below a few pixels the lace thins to its average cover.
    lace = mix(lace, dens * dens * 0.6, smoothstep(0.08, 0.25, pw * wtr.ftune[0].y));
    return max(rim, lace) * wtr.ftune[0].w;
}
// log2 of normal-map texels per pixel along uv: above 0 the map is minified (no mips: it aliases).
float w_lod(vec2 gx, vec2 gy) {
    return 0.5 * log2(max(max(dot(gx, gx), dot(gy, gy)), 1.0e-14)) + log2(float(textureSize(s1, 0).x));
}
// One octave of the wave normal map at p scaled by s and turned by a, its slope turned back. Its weight w fades out as
// its texels shrink below a pixel; kept and lost collect the weights for the normalisation and the glint roughness.
vec3 w_octave(vec2 p, float s, float a, vec2 off, float w, inout float kept, inout float lost) {
    vec2 uv = w_rot(p * s, a) + off;
    vec2 gx = dFdx(uv), gy = dFdy(uv);
    float k = w * (1.0 - smoothstep(0.0, 1.5, w_lod(gx, gy)));
    kept += k;
    lost += w - k;
    vec3 n = textureGrad(s1, uv, gx, gy).xyz * 2.0 - 1.0;
    return vec3(w_rot(n.xy, -a), n.z) * k;
}
// The base octave by hex tiling (Mikkelsen, "Practical Real-Time Hex-Tiling", JCGT 2022): three taps with a random
// offset per hex cell, blended with sharpened weights and renormalised so the slope keeps its contrast. No rotation,
// so the waves keep the wind's direction.
vec3 w_hex(vec2 p, float cell, inout float kept, inout float lost) {
    vec2 gx = dFdx(p), gy = dFdy(p);
    float k = 1.0 - smoothstep(0.0, 1.5, w_lod(gx, gy));
    kept += k;
    lost += 1.0 - k;
    vec2 u = p * (3.4641016 / cell);
    vec2 sk = vec2(u.x, -0.57735027 * u.x + 1.15470054 * u.y);
    vec2 base = floor(sk);
    vec3 t = vec3(fract(sk), 0.0);
    t.z = 1.0 - t.x - t.y;
    vec3 w;
    vec2 v1, v2, v3;
    if (t.z > 0.0) {
        w = vec3(t.z, t.y, t.x);
        v1 = base; v2 = base + vec2(0.0, 1.0); v3 = base + vec2(1.0, 0.0);
    } else {
        w = vec3(-t.z, 1.0 - t.y, 1.0 - t.x);
        v1 = base + vec2(1.0, 1.0); v2 = base + vec2(1.0, 0.0); v3 = base + vec2(0.0, 1.0);
    }
    w = w * w * w;
    w /= w.x + w.y + w.z;
    vec3 n1 = textureGrad(s1, p + w_hash2(v1), gx, gy).xyz * 2.0 - 1.0;
    vec3 n2 = textureGrad(s1, p + w_hash2(v2), gx, gy).xyz * 2.0 - 1.0;
    vec3 n3 = textureGrad(s1, p + w_hash2(v3), gx, gy).xyz * 2.0 - 1.0;
    vec2 xy = (n1.xy * w.x + n2.xy * w.y + n3.xy * w.z) * inversesqrt(dot(w, w));
    float z = n1.z * w.x + n2.z * w.y + n3.z * w.z;
    return vec3(xy, z) * k;
}

vec4 water_styled() {
    vec2 eyeH = -t1.xy + psc.c[1].xy;
    float distH = length(eyeH);
    float fade = clamp(distH * KFADE + 1.0, 0.0, 1.0);
    float fade2 = fade * fade;
#ifdef WADING
    vec2 p = t7.zw + psc.c[0].xy;
#else
    vec2 p = t6.xy + psc.c[0].xy;
#endif
    float pw = length(fwidth(p));
    // The wave normal: octaves (style 1) or a hex-tiled base octave (style 2), times a large-scale variation.
    float kept = 0.0, lost = 0.0, total;
    vec3 ns;
    if (wtr.style.x < 1.5) {
        ns = w_octave(p, 1.0, 0.0, vec2(0.0), 1.0, kept, lost);
        ns += w_octave(p, wtr.tune[0].x, wtr.tune[0].z, vec2(0.37, 0.71), 0.7, kept, lost);
        ns += w_octave(p, wtr.tune[0].y, -wtr.tune[0].z, vec2(0.13, 0.53), 0.45, kept, lost);
        total = 2.15;
        ns.xy *= 1.0 / sqrt(1.0 + 0.49 + 0.2025);
    } else {
        ns = w_hex(p, wtr.tune[2].w, kept, lost);
        total = 1.0;
    }
    float nz = kept > 0.001 ? ns.z / kept : 1.0;
    vec2 pv = p * wtr.tune[0].w;
    float var = w_noise(pv) * 0.6 + w_noise(pv * 2.3 + vec2(17.0, 5.0)) * 0.4;
    float strength = mix(wtr.tune[1].x, wtr.tune[1].y, var);
    vec3 nw = vec3(ns.xy * (strength * fade2), nz);
#ifdef WADING
    vec2 disc = t6.xy - 0.5;
    float lenD = length(disc);
    float wBlend = clamp(max(KS2, (lenD + lenD) / psc.c[12].x), 0.0, 1.0);
    vec3 nd = texture(s4, t6.xy).xyz * 2.0 - 1.0;
    nw = mix(nw, nd, vec3((1.0 - wBlend) * psc.c[12].y));
#endif
    vec3 n = normalize(nw);
    // Glint roughness: the wind's, plus the slope the faded octaves and the distance fade took away.
    float rough = wtr.tune[1].z + wtr.tune[1].w * wtr.style.y;
    rough = min(sqrt(rough * rough + 0.12 * lost / total + 0.08 * (1.0 - fade2)), 0.6);

    float reflK = clamp(distH * KDIST, 0.0, 1.0) * KREFL + KREFL0;
    vec4 rp = vec4(reflK * n.xy + t0.xy, t0.z, 1.0);
    vec4 refl = textureProj(s0, vec4(dot(t2, rp), dot(t3, rp), dot(t4, rp), dot(t5, rp)));
    vec4 tex2 = texture(s2, n.xy * KS2 + p);
    vec3 eye = -t1.xyz + psc.c[1].xyz;
    float dist = length(eye);
    vec3 v = eye / max(dist, 1.0e-6);
    float ndv = clamp(dot(v, n), 0.0, 1.0);
    float fres = psc.c[11].x + (1.0 - psc.c[11].x) * pow(1.0 - ndv, 5.0);
    float alpha = max(psc.c[8].z, fres);
    vec3 rc = mix(psc.c[7].xyz, refl.xyz, psc.c[8].y);
    vec3 wc = mix(psc.c[6].xyz, psc.c[5].xyz, ndv);
    vec3 col = mix(wc, rc, fres);
    // GGX sun glint (Fresnel F0 0.02).
    vec3 l = normalize(psc.c[2].xyz);
    vec3 h = normalize(v + l);
    float a2 = rough * rough;
    float nh = clamp(dot(n, h), 0.0, 1.0);
    float dd = nh * nh * (a2 - 1.0) + 1.0;
    float ggx = a2 / (3.14159265 * dd * dd);
    float fh = 0.02 + 0.98 * pow(1.0 - clamp(dot(v, h), 0.0, 1.0), 5.0);
    // Like the original's Phong term only the game's sun visibility (c2.w) gates it: no n.l and no horizon fade, so
    // the path holds at sunset when the sun stands at the horizon.
    float glint = ggx * fh / (4.0 * max(ndv, 0.1));
    glint = min(glint * wtr.tune[2].z, 8.0);
    col += glint * psc.c[3].xyz * clamp(psc.c[2].w, 0.0, 1.0);
    col = mix(col, tex2.xyz, fade * psc.c[8].w);
#ifdef DEPTH
    // Shore. The depth map holds (water height + 50 - terrain height) / uDepthRange, so the waterline is at
    // wtr.style.w (0.4), not 0; at about 48 units a texel a steep bank runs from 0 to 1 within one texel and the
    // bilinear map can place the waterline a texel off. The shore therefore takes the least depth of the centre and
    // the four texels around it, so the band reaches out on the steep side too. The water fades in over tune[2].x past
    // the waterline (the original's deep alpha shaping kept), and a foam band lies over the same width, broken up by
    // noise that drifts with the waves and faded out before the depth map's coverage ends.
    // The shore depth: the cubic depth map, reaching out on steep banks by its slope (about one texel's worth) rather
    // than by the least of shifted taps, whose contours showed the texels as scallops along the foam's edge.
    float z = texture(s3, t6.zw).x;
    vec2 dt = vec2(1.0 / float(textureSize(s3, 0).x), 0.0);
    vec2 gz = vec2(texture(s3, t6.zw + dt.xy).x - texture(s3, t6.zw - dt.xy).x,
                   texture(s3, t6.zw + dt.yx).x - texture(s3, t6.zw - dt.yx).x) * 0.5;
    float zs = w_depth_cubic(t6.zw) - 0.75 * length(gz);
    float a = z >= 1.0 ? alpha : mix(0.25, alpha, z);
    float past = (zs - wtr.style.w) / max(wtr.tune[2].x, 0.01);
    // The soft edge: over the whole band for no foam and the soft line; for the foam styles 2-4 only under the foam's
    // solid rim, so that where the foam thins out there is water under it and not the ground.
    float fs = wtr.foam.x;
    a *= smoothstep(0.0, fs > 1.5 ? 0.12 : 1.0, past);
    // Foam styles (wtr.foam.x): 1 the soft line, its cover is also its opacity; 2-4 a cover that is opaque where
    // it lies (no see-through foam), the strength only tinting it.
    float far = 1.0 - smoothstep(3000.0, 4500.0, distH);
    vec3 foamCol = 0.85 * (psc.c[10].xyz * 0.6 + psc.c[3].xyz * clamp(psc.c[2].w, 0.0, 1.0) * clamp(l.z, 0.0, 1.0));
    if (fs > 0.5 && fs < 1.5) {
        float band = 1.0 - smoothstep(0.3, 1.0, past);
        float breakup = w_noise(p * 23.0) * 0.6 + w_noise(p * 61.0 + vec2(3.0, 11.0)) * 0.4;
        float foam = smoothstep(0.45, 0.8, band * (0.3 + 1.1 * breakup)) * wtr.tune[2].y * far;
        col = mix(col, foamCol, foam);
        a = max(a, foam);
    } else if (fs > 1.5) {
        // The foam's edge wanders a little in world space (the depth map's coordinates), so it does not trace the
        // terrain's contour line; the water's own edge above keeps the terrain.
        vec2 wq = t6.zw * float(textureSize(s3, 0).x);
        float wob = 0.35 * (w_noise(wq * 0.9) - 0.5) + 0.15 * (w_noise(wq * 3.1 + vec2(5.0, 2.0)) - 0.5);
        float pastF = past + wob * smoothstep(0.0, 0.3, past);   // none at the waterline: the rim stays on it
        float cover = w_foam_cover(pastF, p, pw, wtr.foam.y, fs);
        // Objects (rocks, posts, piers): the opaque surface behind this water pixel from the SSR depth chain (the
        // farthest of its 2x2 pixels, so a silhouette does not bleed onto the water beside it). Its distance from the
        // surface point along the view ray, in foam widths, drives the same cover; not where that surface lies as deep
        // as the terrain from the depth map (the lake bed: the shore foam covers it).
        // The distance is filtered bilinearly over the four nearest chain texels (half size would show steps); a
        // texel whose surface is in front of the water or the sky counts as far.
        float zw = wtr.obj.y / (gl_FragCoord.z - wtr.obj.x);
        if (wtr.obj.w > 0.5 && wtr.foam.z > 0.5 && zw > 0.0) {
            vec2 hp = gl_FragCoord.xy * 0.5 - 0.5;
            vec2 fw = fract(hp);
            vec4 g = textureGather(wtr_depth, (floor(hp) + 1.0) / vec2(textureSize(wtr_depth, 0)), 1);
            vec4 zb = g * wtr.obj.z;
            vec4 al = mix(vec4(1.0e4), dist * (zb / zw - 1.0), vec4(greaterThan(zb, vec4(zw))) * vec4(lessThan(g, vec4(0.9999))));
            float along = mix(mix(al.w, al.z, fw.x), mix(al.x, al.y, fw.x), fw.y);
            if (along < wtr.foam.z * 1.6) {
                float below = along * max(eye.z, 0.0) / max(dist, 1.0);
                float bed = z >= 1.0 ? 1.0e6 : (z - wtr.style.w) * 50.0 / max(wtr.style.w, 1.0e-3);
                float isObj = 1.0 - smoothstep(0.6, 0.85, below / max(bed, 1.0));
                cover = max(cover, w_foam_cover(along / wtr.foam.z, p, pw, wtr.foam.y, fs) * isObj);
            }
        }
        cover *= far;
        float shade = 0.82 + 0.18 * w_noise(p * 70.0 + vec2(9.0, 4.0));
        col = mix(col, foamCol * shade * (0.75 + 0.25 * wtr.tune[2].y), cover);
        a = mix(a, 1.0, cover);
    }
#ifdef WADING
    a = psc.c[12].x - 2.0 * lenD >= 0.0 ? a : 0.0;
#endif
    if (z <= 0.0)
        return vec4(0.0);
#else
    float a = alpha;
#endif
    float fogT = clamp((psc.c[9].x - dist) / psc.c[9].y, 0.0, 1.0);
    col = mix(col, psc.c[10].xyz, 1.0 - fogT);
    return vec4(col, a);
}
#endif

vec4 repl_main() {
#ifdef WATER_STYLES
    if (wtr.style.x >= 0.5)
        return water_styled();
#endif
    // Horizontal eye distance; the waves fade by (1 - d / 8192)^2.
    vec2 eyeH = -t1.xy + psc.c[1].xy;
    float rsH = min(inversesqrt(abs(dot(eyeH, eyeH) + KC0)), FLT_MAX);
    float distH = min(1.0 / rsH, FLT_MAX);
    float fade = clamp(distH * KFADE + -KCM1, 0.0, 1.0);
#ifdef WADING
    vec2 disc = t6.xy + vec2(KHALF);
    float rsD = min(inversesqrt(abs(dot(disc, disc) + KC0)), FLT_MAX);
    float lenD = min(1.0 / rsD, FLT_MAX);
    float discR = lenD + lenD;
    float wRad = min(1.0 / psc.c[12].x, FLT_MAX);
    wRad = discR * wRad;
    float wBlend = clamp(max(KS2, wRad), 0.0, 1.0);
    float wInv = -wBlend + -KCM1;
    float fade2 = fade * fade;
    vec2 nuv = vec2(t7.z + psc.c[0].x, t7.w + psc.c[0].y);
    vec4 nmap = texture(s1, nuv);
    vec4 dmap = texture(s4, t6.xy);
    vec3 nw = vec3(KC2) * nmap.xyz + vec3(KCM1);
    nw.xy = vec2(fade2) * nw.xy;
    float wB = wInv * psc.c[12].y;
    vec3 nd = vec3(KC2) * dmap.xyz + vec3(KCM1);
    float reflK = clamp(distH * KDIST, 0.0, 1.0);
    vec3 nsum = mix(nw, nd, vec3(wB));
    reflK = reflK * KREFL + KREFL0;
    vec3 n = nsum * vec3(min(inversesqrt(dot(nsum, nsum)), FLT_MAX));
#else
    float fade2 = fade * fade;
    vec2 nuv = t6.xy + psc.c[0].xy;
    vec4 nmap = texture(s1, nuv);
    vec3 nw = vec3(KC2) * nmap.xyz + vec3(KCM1);
    nw.xy = vec2(fade2) * nw.xy;
    float reflK = clamp(distH * KDIST, 0.0, 1.0);
    reflK = reflK * KREFL + KREFL0;
    vec3 n = nw * vec3(min(inversesqrt(dot(nw, nw)), FLT_MAX));
#endif
    // The reflection at the projected point, moved by the waves (more with distance).
    vec4 rp = vec4(vec2(reflK) * n.xy + t0.xy, t0.z, -KCM1);
    vec4 rproj = vec4(dot(t2, rp), dot(t3, rp), dot(t4, rp), dot(t5, rp));
#ifdef WADING
    float discEdge = KC2 * -lenD + psc.c[12].x;
#endif
    vec2 s2uv = n.xy * vec2(KS2) + nuv;
    float texBlend = fade * psc.c[8].w;
    vec4 refl = textureProj(s0, rproj);
    vec4 tex2 = texture(s2, s2uv);
#ifdef DEPTH
    vec4 depth = texture(s3, vec2(t6.z, t6.w));
#endif
    vec3 eye = -t1.xyz + psc.c[1].xyz;
    float eye2 = dot(eye, eye);
    float rsE = min(inversesqrt(abs(eye2)), FLT_MAX);
    vec3 v = eye * vec3(rsE);
    float dist = min(1.0 / rsE, FLT_MAX);
    // Schlick Fresnel with F0 = FresnelRI.
    float ndv = clamp(dot(v, n), 0.0, 1.0);
    float omc = -ndv + -KCM1;
    float omc4 = omc * omc;
    omc4 = omc4 * omc4;
    float omc5 = omc * omc4;
    float oneMinusF0 = -KCM1 + -psc.c[11].x;
    float rdn = dot(-v, n);
    float rdn2 = rdn + rdn;
    float fres = oneMinusF0 * omc5 + psc.c[11].x;
    vec3 r = n * vec3(-rdn2) + -v;
    float alpha = max(psc.c[8].z, fres);
    float rds = clamp(dot(r, psc.c[2].xyz), 0.0, 1.0);
    float spec = d3d_pow(rds, psc.c[8].x);
    float sunVis = clamp(psc.c[2].w, 0.0, 1.0);
    float fogT = -dist + psc.c[9].x;
    float fogR = min(1.0 / psc.c[9].y, FLT_MAX);
    fogT = clamp(fogT * fogR, 0.0, 1.0);
    float fogW = -fogT + -KCM1;
    // Colour: the water's colour by view angle, the tinted reflection by Fresnel, the sun's specular, the water type's
    // texture near the camera, fog.
    vec3 rc = refl.xyz + -psc.c[7].xyz;
    rc = vec3(psc.c[8].y) * rc + psc.c[7].xyz;
    vec3 dc = psc.c[6].xyz;
    dc = -dc + psc.c[5].xyz;
    vec3 wc = vec3(ndv) * dc + psc.c[6].xyz;
    vec3 col = mix(wc, rc, vec3(fres));
    vec3 sc = vec3(spec) * psc.c[3].xyz;
    col = sc * vec3(sunVis) + col;
    col = mix(col, tex2.xyz, vec3(texBlend));
    vec3 fogD = -col + psc.c[10].xyz;
    col = vec3(fogW) * fogD + col;
#ifdef DEPTH
    // Shore: none at depth 0, alpha 0 below 0.2, a 1 - t^3 ramp to 0.55, then towards 0.25 until depth 1.
    float z = depth.x;
    float aDeep = -alpha + KA;
    float zInv = -z + -KCM1;
    aDeep = zInv * aDeep + alpha;
    float zM1 = z + KCM1;
    float a = (zM1 >= 0.0) ? alpha : aDeep;
    float zS = z + KZ0;
    float t = zS * -KRAMP + KONE;
    float t2 = t * t;
    t = t * -t2 + -KCM1;
    float aRamp = a * t;
    float zR = z + KZ1;
    a = (zR >= 0.0) ? a : aRamp;
    a = (zS >= 0.0) ? a : KC0;
#ifdef WADING
    a = (discEdge >= 0.0) ? a : KC0;
#endif
    return mix(vec4(col, a), vec4(KC0), greaterThanEqual(vec4(-z), vec4(0.0)));
#else
    return vec4(col, alpha);
#endif
}
