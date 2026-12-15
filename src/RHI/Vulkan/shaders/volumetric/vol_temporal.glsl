layout(local_size_x = 8, local_size_y = 8, local_size_z = 1) in;
layout(set = 0, binding = 10) uniform sampler3D uInjectT;
layout(set = 0, binding = 11) uniform sampler3D uHistPrev;
layout(set = 0, binding = 12, rgba16f) uniform writeonly image3D uHistCur;
void main() {
    ivec3 g = ivec3(gl_GlobalInvocationID);
    ivec3 n = ivec3(vol.grid.xy, vol.slices.w);
    if (any(greaterThanEqual(g, n))) return;
    vec4 cur = texelFetch(uInjectT, g, 0);
    vec4 o = cur;
    if (vol.temporal.w < 1.0) {
        vec2 uv = (vec2(g.xy) + 0.5) / vol.grid.xy;
        vec3 v = vec3(uv * vol.ray.xy + vol.ray.zw, 1.0) * SliceZ(float(g.z) + 0.5);
        vec3 p = v.x * vol.r0.xyz + v.y * vol.r1.xyz + v.z * vol.r2.xyz;
        vec4 c = vol.prevVP * vec4(p, 1.0);
        if (c.w > vol.slices.x) {
            vec3 q = vec3(c.x / c.w * 0.5 + 0.5, 0.5 - c.y / c.w * 0.5, log2(c.w / vol.slices.x) / vol.slices.z);
            if (all(greaterThanEqual(q, vec3(0.0))) && all(lessThanEqual(q, vec3(1.0)))) {
                vec4 lo = cur, hi = cur;
                for (int i = 0; i < 6; i++) {
                    ivec3 d = ivec3(0); d[i >> 1] = (i & 1) == 0 ? -1 : 1;
                    vec4 a = texelFetch(uInjectT, clamp(g + d, ivec3(0), n - 1), 0);
                    lo = min(lo, a); hi = max(hi, a);
                }
                vec4 h = clamp(texture(uHistPrev, q), lo, hi);
                o = mix(h, cur, vol.temporal.w);
            }
        }
    }
    imageStore(uHistCur, g, o);
}
