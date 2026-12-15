void main() {
    vec2 p = gl_FragCoord.xy;
    vec3 D = ViewPos(p, 1.0);
    float fDown = dot(D, pc.up.xyz);
    if (fDown >= -1e-6) discard;
    float zP = pc.up.w / fDown;
    if (zP <= pc.proj2.w || zP >= pc.proj2.z * 0.999) discard;
    float d = texelFetch(uDepth, ivec2(p), 0).r;
    float z = d >= 1.0 ? pc.proj2.z : pc.proj2.y / (d - pc.proj2.x);
    float fIn = zP * (1.0 - 2.0 / max(-pc.up.w, 4.0));
    if (int(pc.misc.w) == 1 && z < fIn) { outColor = vec4(1.0, clamp(z / zP, 0.0, 1.0), 0.0, 0.6); return; }
    if (z < fIn) discard;
    vec4 c = texture(uTex, ((p - pc.view.xy - 0.5) * 0.5 + 0.5) / pc.size.zw);
    int iDebug = int(pc.misc.w);
    if (iDebug == 1) { outColor = vec4(0.0, 1.0, 1.0, c.a > 1e-3 ? 0.7 : 0.35); return; }
    if (iDebug == 2) { outColor = vec4(c.a > 1e-3 ? c.rgb / c.a : vec3(0.0), 1.0); return; }
    if (iDebug == 3) { outColor = vec4(c.rgb, 1.0); return; }
    if (c.a < 1e-3) discard;
    float fCos = clamp(-dot(normalize(D), pc.up.xyz), 0.0, 1.0);
    float F = pc.extra.y + (1.0 - pc.extra.y) * pow(1.0 - fCos, 5.0);
    outColor = vec4(c.rgb / c.a, min(1.0, c.a * F * pc.extra.x));
}
