
layout(set = 0, binding = 53, std140) uniform PointShadow {
    vec4 proj;      // P00, P11, P20, P21 of the world camera
    vec4 proj2;     // P22, P32, softness (texels; PCSS light size scale), unused
    vec4 viewport;  // x + 0.5, y + 0.5, width, height
    vec4 zrange;    // the viewport's MinZ and 1 / (MaxZ - MinZ)
    vec4 atlas;     // 1 / width, 1 / height, face size, border texels
    vec4 rot[3];    // view space -> world: world_i = dot(rot[i].xyz, v)
    ivec4 misc;     // lights on, PCSS, debug, rows
    vec4 light[24]; // per row: [2r] position (view space), radius; [2r + 1] P22, P32, tan half angle, strength
    mat4 toFace[72];// per row and face (+X, -X, +Y, -Y, +Z, -Z): view space -> the face's clip space
} psh;
layout(push_constant) uniform PointShadowRows { ivec4 rows; } psh_rows;
layout(set = 0, binding = 29) uniform sampler2DShadow psh_atlas;
layout(set = 0, binding = 30) uniform sampler2D psh_raw;
vec3 psh_tint = vec3(1.0);
vec3 psh_p = vec3(0.0), psh_ng = vec3(0.0, 0.0, -1.0);
bool psh_on = false;

// At the top of the shader, in uniform control flow: the view position and the geometric normal from its derivatives.
void psh_prepare() {
    if (psh.misc.x <= 0)
        return;
    vec2 ndc = vec2(2.0 * (gl_FragCoord.x - psh.viewport.x) / psh.viewport.z - 1.0,
                    1.0 - 2.0 * (gl_FragCoord.y - psh.viewport.y) / psh.viewport.w);
    float z = psh.proj2.y / ((gl_FragCoord.z - psh.zrange.x) * psh.zrange.y - psh.proj2.x);
    vec3 p = vec3((ndc.x - psh.proj.z) * z / psh.proj.x, (ndc.y - psh.proj.w) * z / psh.proj.y, z);
    vec3 ng = cross(dFdy(p), dFdx(p));
    ng *= inversesqrt(max(dot(ng, ng), 1e-30));
    if (dot(ng, p) > 0.0)
        ng = -ng;  // toward the camera
    psh_p = p;
    psh_ng = ng;
    psh_on = true;
}

vec3 psh_world(vec3 v) {
    return vec3(dot(psh.rot[0].xyz, v), dot(psh.rot[1].xyz, v), dot(psh.rot[2].xyz, v));
}

float psh_gather(vec2 c, float z) {
    return dot(textureGather(psh_atlas, c, z), vec4(1.0));
}

// The sun's PCF (ssh_pcf) inside one face: a 3x3 grid of bilinear compares r texels apart, clamped to the face, with
// the gather early out at the corner taps (and the centre when r > 1).
float psh_pcf(vec2 s, float z, vec2 lo, vec2 hi, float r) {
    vec2 d = psh.atlas.xy * r;
    float g = psh_gather(clamp(s - d, lo, hi), z) + psh_gather(clamp(s + d, lo, hi), z)
            + psh_gather(clamp(s + vec2(d.x, -d.y), lo, hi), z) + psh_gather(clamp(s + vec2(-d.x, d.y), lo, hi), z);
    float gn = 16.0;
    if (r > 1.0) {
        g += psh_gather(s, z);
        gn = 20.0;
    }
    if (g == 0.0 || g == gn)
        return g / gn;
    float sum = 0.0;
    for (int y = -1; y <= 1; y++)
        for (int x = -1; x <= 1; x++)
            sum += textureLod(psh_atlas, vec3(clamp(s + vec2(float(x), float(y)) * d, lo, hi), z), 0.0);
    return sum * (1.0 / 9.0);
}

// The sun's PCSS (ssh_pcss) for a sphere light of radius 8 units times the softness: a blocker search over the raw
// depth (s14), the penumbra from the blockers' distance, filtered with the rotated disc; both radii stay inside the
// face's border.
float psh_pcss(vec2 s, float z, vec2 lo, vec2 hi, float dist, float texel, vec4 L1) {
    float size = 8.0 * max(psh.proj2.z, 0.05);
    float maxR = psh.atlas.w - 1.0;
    float search = clamp(size / texel, 1.0, maxR);
    mat2 rot = shadow_disk_rotation();
    float sum = 0.0, count = 0.0;
    for (int k = 0; k < 16; k++) {
        float b = textureLod(psh_raw, clamp(s + rot * shadow_disk[k] * (search * psh.atlas.xy), lo, hi), 0.0).r;
        if (b < z) {
            sum += L1.y / (b - L1.x);  // the blocker's distance along the face
            count += 1.0;
        }
    }
    if (count == 0.0)
        return 1.0;
    float blocker = max(sum / count, 1.0);
    float r = clamp((dist - blocker) * size / blocker / texel, 1.0, maxR);
    float vis = 0.0;
    for (int k = 0; k < 16; k++)
        vis += textureLod(psh_atlas, vec3(clamp(s + rot * shadow_disk[k] * (r * psh.atlas.xy), lo, hi), z), 0.0);
    return vis * (1.0 / 16.0);
}

// How much of the light in slot (0..3) reaches this pixel (1 = lit); the atlas is read only where the light's term is
// not zero (outside its radius or facing away the term is zero already).
float psh_visibility_calc(vec3 term, int slot) {
    if (!psh_on || !any(notEqual(term, vec3(0.0))))
        return 1.0;
    int row = psh_rows.rows[slot];
    if (row < 0 || row >= psh.misc.w)
        return 1.0;
    vec4 L0 = psh.light[2 * row], L1 = psh.light[2 * row + 1];
    if (!(L1.w > 0.0))
        return 1.0;
    vec3 v = psh_p - L0.xyz;
    if (dot(v, v) >= L0.w * L0.w)
        return 1.0;
    float F = psh.atlas.z;
    vec3 a = abs(psh_world(v));
    float texel = 2.0 * max(max(a.x, a.y), a.z) * L1.z / F;
    // Normal offset (1.5 texels at this distance) against acne on slopes, one texel of depth against acne head on.
    vec3 pb = psh_p + psh_ng * (1.5 * texel);
    vec3 w = psh_world(pb - L0.xyz);
    vec3 b = abs(w);
    int face;
    float dist;
    if (b.x >= b.y && b.x >= b.z) {
        face = w.x > 0.0 ? 0 : 1;
        dist = b.x;
    } else if (b.y >= b.z) {
        face = w.y > 0.0 ? 2 : 3;
        dist = b.y;
    } else {
        face = w.z > 0.0 ? 4 : 5;
        dist = b.z;
    }
    vec4 c = psh.toFace[row * 6 + face] * vec4(pb, 1.0);
    vec2 uv = vec2(c.x / c.w * 0.5 + 0.5, 0.5 - c.y / c.w * 0.5);
    float z = L1.x + L1.y / max(dist - texel, 1.0);
    vec2 org = vec2(float(face), float(row)) * F;
    vec2 lo = (org + 0.5) * psh.atlas.xy, hi = (org + F - 0.5) * psh.atlas.xy;
    vec2 st = clamp((org + uv * F) * psh.atlas.xy, lo, hi);
    float vis = psh.misc.y != 0 ? psh_pcss(st, z, lo, hi, dist, texel, L1)
                                : psh_pcf(st, z, lo, hi, max(1.0, psh.proj2.z));
    vis = mix(1.0, vis, L1.w);
    if (psh.misc.z != 0) {
        const vec3 kTint[6] = vec3[](vec3(1.0, 0.45, 0.45), vec3(0.45, 1.0, 0.45), vec3(0.45, 0.6, 1.0),
                                     vec3(1.0, 1.0, 0.4), vec3(1.0, 0.5, 1.0), vec3(0.4, 1.0, 1.0));
        psh_tint = kTint[row % 6];
    }
    return vis;
}

// The visibility of a point light's term in light slot `slot` (1 where the slot has no shadowed light).
float psh_visibility_for(vec3 term, int slot) {
    float vis = psh_visibility_calc(term, slot);
#ifdef PROBES
    // Render probes (VkProbes.cpp): the slot's visibility where it has a shadowed light.
    if (psh_on && slot >= 0 && slot < 3 && psh_rows.rows[slot] >= 0 && any(notEqual(term, vec3(0.0))))
    {
        probe_point[slot] = vis;
        probe_flags |= 0x40000000u;
    }
#endif
    return vis;
}
