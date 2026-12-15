
layout(set = 0, binding = 51, std140) uniform SkyAmbient {
    vec4 sh[9];
    vec4 rot[3];    // view space -> world: world_i = dot(rot[i].xyz, v)
    vec4 proj;      // P00, P11, P20, P21
    vec4 proj2;     // P22, P32, strength (0: the flat ambient), unused
    vec4 viewport;  // x + 0.5, y + 0.5, width, height
    vec4 zrange;    // the viewport's MinZ and 1 / (MaxZ - MinZ), mark stride and rows (0: no occlusion)
    mat4 reproj;    // view space -> the previous frame's clip space
    vec4 aoView;    // the previous occlusion's world viewport (full pixels)
    vec4 aoMisc;    // 1 / its far plane, its half width and height
} sky;
layout(set = 0, binding = 31) uniform sampler2D sky_ao;   // s15: occlusion (r), linear depth (g), half size
float sky_z = 0.0;   // view depth when the occlusion was applied (0: not applied)
float sky_ao_factor = 1.0;

// The previous frame's occlusion at view-space position p: four half-size texels around its reprojection, weighted
// bilinearly and by depth similarity as the composite does; none similar (disoccluded) or outside: no occlusion.
// Fast path: one bilinear sample (linear sampler, s15) whose blended depth is within a quarter of the tolerance
// stands for the four texels (all of them similar, or the rest of tiny weight); elsewhere, at depth edges and
// disocclusions, the four taps.
float sky_occlusion(vec3 p) {
    vec4 c = sky.reproj * vec4(p, 1.0);
    if (c.w <= 0.0)
        return 1.0;
    vec2 ndc = c.xy / c.w;
    vec2 full = sky.aoView.xy + vec2(ndc.x * 0.5 + 0.5, 0.5 - ndc.y * 0.5) * sky.aoView.zw;
    if (any(lessThan(full, sky.aoView.xy)) || any(greaterThanEqual(full, sky.aoView.xy + sky.aoView.zw)))
        return 1.0;
    vec2 u = (full - 0.5) * 0.5;
    ivec2 b = ivec2(floor(u));
    vec2 f = u - vec2(b);
    ivec2 lo = ivec2((sky.aoView.xy + 1.0) * 0.5), hi = min(ivec2((sky.aoView.xy + sky.aoView.zw) * 0.5),
                                                            ivec2(sky.aoMisc.yz)) - 1;
    float zl = c.w * sky.aoMisc.x, tol = 0.05 * zl + sky.aoMisc.x, total = 0.0, wsum = 0.0;
    vec2 q = textureLod(sky_ao, (clamp(u, vec2(lo), vec2(hi)) + 0.5) / sky.aoMisc.yz, 0.0).rg;
    if (abs(q.y - zl) < 0.25 * tol)
        return q.x;
    for (int i = 0; i < 4; i++) {
        ivec2 e = ivec2(i & 1, i >> 1);
        vec2 v = texelFetch(sky_ao, clamp(b + e, lo, hi), 0).rg;
        float bw = (e.x != 0 ? f.x : 1.0 - f.x) * (e.y != 0 ? f.y : 1.0 - f.y);
        float w = bw * max(0.0, 1.0 - abs(v.y - zl) / tol);
        total += v.x * w;
        wsum += w;
    }
    return wsum > 0.05 ? total / wsum : 1.0;
}

vec3 sky_normal() {
    vec2 ndc = vec2(2.0 * (gl_FragCoord.x - sky.viewport.x) / sky.viewport.z - 1.0,
                    1.0 - 2.0 * (gl_FragCoord.y - sky.viewport.y) / sky.viewport.w);
    float z = sky.proj2.y / ((gl_FragCoord.z - sky.zrange.x) * sky.zrange.y - sky.proj2.x);
    vec3 p = vec3((ndc.x - sky.proj.z) * z / sky.proj.x, (ndc.y - sky.proj.w) * z / sky.proj.y, z);
    if (sky.zrange.z > 0.0) {
        sky_ao_factor = sky_occlusion(p);
        sky_z = z;
    }
    vec3 n = cross(dFdy(p), dFdx(p));
    float l = dot(n, n);
    if (!(l > 1e-30))
        return vec3(0.0, 0.0, 1.0);
    n *= inversesqrt(l);
    if (dot(n, p) > 0.0)
        n = -n;  // toward the camera
    return vec3(dot(sky.rot[0].xyz, n), dot(sky.rot[1].xyz, n), dot(sky.rot[2].xyz, n));
}

vec3 sky_F(vec3 n) {
    return sky.sh[0].rgb * 0.282095 + sky.sh[1].rgb * (0.488603 * n.y) + sky.sh[2].rgb * (0.488603 * n.z)
         + sky.sh[3].rgb * (0.488603 * n.x) + sky.sh[4].rgb * (1.092548 * n.x * n.y)
         + sky.sh[5].rgb * (1.092548 * n.y * n.z) + sky.sh[6].rgb * (0.315392 * (3.0 * n.z * n.z - 1.0))
         + sky.sh[7].rgb * (1.092548 * n.x * n.z) + sky.sh[8].rgb * (0.546274 * (n.x * n.x - n.y * n.y));
}

vec3 sky_ambient(vec3 flatAmb) {
    float s = sky.proj2.z;
    if (!(s > 0.0))
        return flatAmb;
    vec3 n = sky_normal();
    float lum = dot(flatAmb, vec3(0.2126, 0.7152, 0.0722)), c = sky.proj2.w;
    // Contrast c: the variation by direction times 1 + 2c, the floor down to (1 - c/2) of the flat ambient.
    vec3 F = max(1.0 + (sky_F(n) - 1.0) * (1.0 + 2.0 * c), 0.0);
    vec3 amb = max(flatAmb * (1.0 - 0.5 * c), mix(flatAmb, lum * F, s)) * sky_ao_factor;
#ifdef PROBES
    // Render probes (VkProbes.cpp): the sky ambient over the flat ambient (luminance).
    probe_sky = dot(amb, vec3(0.2126, 0.7152, 0.0722)) / max(lum, 1e-4);
    probe_flags |= 0x80000000u;
#endif
    return amb;
}

// The alpha test of the draw (d3d_alpha_test) without the discard.
bool sky_alpha_pass(float a) {
    if (d3d_alpha_on == 0)
        return true;
    int func = rs.miscI.x;
    if (func == 8)
        return true;
    float av = round(clamp(a, 0.0, 1.0) * 255.0), rv = round(rs.alphaRef.x * 255.0);
    if (func == 1) return false;
    if (func == 2) return av < rv;
    if (func == 3) return av == rv;
    if (func == 4) return av <= rv;
    if (func == 5) return av > rv;
    if (func == 6) return av != rv;
    return av >= rv;
}

// After the colour: marks in the receiver tag (r) that this fragment applied the occlusion, unless it is killed or
// fails the alpha test. The tag keeps the last fragment that passed the depth test; the composite compares the
// depth.
void sky_mark(float alpha, bool killed) {
    if (sky_z <= 0.0 || killed || !sky_alpha_pass(alpha))
        return;
    repl_tag.x = floatBitsToUint(sky_z);
}
