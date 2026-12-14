layout(local_size_x = 8, local_size_y = 8, local_size_z = 1) in;
layout(set = 0, binding = 2) uniform sampler3D uInjectRead;
layout(set = 0, binding = 3, rgba16f) uniform writeonly image3D uInteg;
void main() {
    ivec2 g = ivec2(gl_GlobalInvocationID.xy);
    if (g.x >= int(vol.grid.x) || g.y >= int(vol.grid.y)) return;
    vec3 L = vec3(0.0);
    float T = 1.0, zPrev = SliceZ(0.0);
    int n = int(vol.slices.w);
    for (int s = 0; s < n; s++) {
        float z = SliceZ(float(s + 1));
        vec4 a = texelFetch(uInjectRead, ivec3(g, s), 0);
        vec2 uv = (vec2(g) + 0.5) / vol.grid.xy;
        float dl = (z - zPrev) * length(vec3(uv * vol.ray.xy + vol.ray.zw, 1.0));
        float e = max(a.a, 1e-9), ts = exp(-e * dl);
        L += T * a.rgb / e * (1.0 - ts);
        T *= ts;
        imageStore(uInteg, ivec3(g, s), vec4(L, T));
        zPrev = z;
    }
}
