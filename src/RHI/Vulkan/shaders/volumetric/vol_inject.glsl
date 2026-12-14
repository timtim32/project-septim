layout(local_size_x = 8, local_size_y = 8, local_size_z = 1) in;
layout(set = 0, binding = 1, rgba16f) uniform writeonly image3D uInject;
layout(set = 0, binding = 5) uniform sampler2DShadow uCascade0;
layout(set = 0, binding = 6) uniform sampler2DShadow uCascade1;
layout(set = 0, binding = 7) uniform sampler2DShadow uCascade2;
layout(set = 0, binding = 8) uniform sampler2DShadow uCascade3;
float CascadeVis(int c, vec3 v) {
    vec4 s = vol.toShadow[c] * vec4(v, 1.0);
    vec3 t = vec3(s.x * 0.5 + 0.5, 0.5 - s.y * 0.5, s.z);
    if (any(lessThan(t.xy, vec2(0.0))) || any(greaterThan(t.xy, vec2(1.0))) || t.z >= 1.0) return 1.0;
    t.z -= 1e-4;
    return c == 0 ? texture(uCascade0, t) : c == 1 ? texture(uCascade1, t)
         : c == 2 ? texture(uCascade2, t) : texture(uCascade3, t);
}
void main() {
    ivec3 g = ivec3(gl_GlobalInvocationID);
    if (g.x >= int(vol.grid.x) || g.y >= int(vol.grid.y) || g.z >= int(vol.slices.w)) return;
    vec2 uv = (vec2(g.xy) + 0.5 + vol.temporal.yz) / vol.grid.xy;
    float z = SliceZ(float(g.z) + 0.5 + vol.temporal.x);
    vec3 dir = vec3(uv * vol.ray.xy + vol.ray.zw, 1.0);
    vec3 v = dir * z;
    float h = vol.r2.w + v.x * vol.r0.z + v.y * vol.r1.z + v.z * vol.r2.z;
    float ext = vol.medium.z * exp(-length(v) * vol.haze.x) + vol.medium.x * exp(-clamp(vol.medium.y * h, -20.0, 80.0));
    float vis = 1.0;
    int n = int(vol.medium.w);
    if (n > 0 && z < vol.splitFar[n - 1]) {
        int c = 0;
        while (c < n - 1 && z > vol.splitFar[c]) c++;
        vis = mix(1.0, CascadeVis(c, v), vol.sun.w);
    }
    vec3 c = vol.ambient.rgb + Source(dir) * (vol.ambient.w * vis);
    int nl = int(vol.lightInfo.x);
    if (nl > 0) {
        vec3 p = v.x * vol.r0.xyz + v.y * vol.r1.xyz + v.z * vol.r2.xyz;
        vec3 l = vec3(0.0);
        for (int i = 0; i < nl; i++) {
            vec3 d = vol.lights[2 * i].xyz - p;
            float x = dot(d, d) * vol.lights[2 * i].w;
            if (x < 1.0) l += vol.lights[2 * i + 1].rgb * ((1.0 - x) * (1.0 - x));
        }
        c += l * vol.lightInfo.y;
    }
    imageStore(uInject, g, vec4(c * ext, ext));
}
