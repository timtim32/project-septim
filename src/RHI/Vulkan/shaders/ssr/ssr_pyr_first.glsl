#version 450
layout(local_size_x = 8, local_size_y = 8) in;
layout(push_constant) uniform PC { vec4 a; vec4 b; } pc;
layout(binding = 0) uniform sampler2D uDepth;
layout(binding = 1, rg16f) uniform writeonly image2D uDst;
float Lin(ivec2 p) {
    p = min(p, ivec2(pc.b.xy) - 1);
    return clamp(pc.a.y / (texelFetch(uDepth, p, 0).r - pc.a.x) * pc.a.z, 0.0, 1.0);
}
void main() {
    ivec2 o = ivec2(gl_GlobalInvocationID.xy);
    if (any(greaterThanEqual(o, ivec2(pc.b.zw)))) return;
    ivec2 s = o * 2;
    float z0 = Lin(s), z1 = Lin(s + ivec2(1, 0)), z2 = Lin(s + ivec2(0, 1)), z3 = Lin(s + ivec2(1, 1));
    imageStore(uDst, o, vec4(min(min(z0, z1), min(z2, z3)), max(max(z0, z1), max(z2, z3)), 0.0, 0.0));
}
