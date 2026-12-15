vec3 Aces(vec3 x) { return (x * (2.51 * x + 0.03)) / (x * (2.43 * x + 0.59) + 0.14); }
vec3 AgxContrast(vec3 x) {
    vec3 x2 = x * x, x4 = x2 * x2;
    return 15.5 * x4 * x2 - 40.14 * x4 * x + 31.96 * x4 - 6.868 * x2 * x + 0.4298 * x2 + 0.1191 * x - 0.00232;
}
vec3 Agx(vec3 v) {
    const mat3 kIn = mat3(0.842479062253094, 0.0423282422610123, 0.0423756549057051,
                          0.0784335999999992, 0.878468636469772, 0.0784336,
                          0.0792237451477643, 0.0791661274605434, 0.879142973793104);
    const mat3 kOut = mat3(1.19687900512017, -0.0528968517574562, -0.0529716355144438,
                           -0.0980208811401368, 1.15190312990417, -0.0980434501171241,
                           -0.0990297440797205, -0.0989611768448433, 1.15107367264116);
    const float kMinEv = -12.47393, kMaxEv = 4.026069;
    v = clamp(log2(max(kIn * v, vec3(1e-10))), kMinEv, kMaxEv);
    v = AgxContrast((v - kMinEv) / (kMaxEv - kMinEv));
    return kOut * v;
}
void main() {
    vec2 uv = (gl_FragCoord.xy - pc.frame.xy) * pc.frame.zw;
    vec3 x = max(textureLod(uTex0, uv, 0.0).rgb, vec3(0.0)) * pow(pc.a.y, 1.0 / 2.2);
    float w = pow(clamp(pc.a.z, 2.0, 6.0), 2.2);
    vec3 lin = pow(x, vec3(2.2));
    vec3 c;
    if (pc.a.x < 1.5)
        c = pow(clamp(Aces(0.6 * lin) / Aces(vec3(0.6 * w)), 0.0, 1.0), vec3(1.0 / 2.2));
    else
        c = clamp(Agx(lin * (16.29 / w)), 0.0, 1.0);
    float k = smoothstep(0.3, 0.8, max(x.r, max(x.g, x.b)));
    outColor = vec4(mix(min(x, vec3(1.0)), c, k), 1.0);
}
