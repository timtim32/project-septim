float Lin(ivec2 p) {
    float d = texelFetch(uDepth, min(p, ivec2(pc.b.xy) - 1), 0).r;
    return clamp(pc.a.y / (d - pc.a.x) * pc.a.z, 0.0, 1.0);
}
void main() {
    ivec2 o = ivec2(gl_GlobalInvocationID.xy);
    if (any(greaterThanEqual(o, ivec2(pc.b.zw)))) return;
    ivec2 s = o * 2;
    float z0 = Lin(s), z1 = Lin(s + ivec2(1, 0)), z2 = Lin(s + ivec2(0, 1)), z3 = Lin(s + ivec2(1, 1));
    imageStore(uLinear, o, vec4(z0));
    imageStore(uDst, o, vec4(min(min(z0, z1), min(z2, z3)), max(max(z0, z1), max(z2, z3)), 0.0, 0.0));
}
