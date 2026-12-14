void main() {
    vec2 uv = gl_FragCoord.xy / pc.size.xy;
    vec2 full = pc.view.xy + vec2(uv.x, 1.0 - uv.y) * pc.view.zw;
    vec4 c = texture(uTex, ((full - pc.view.xy - 0.5) * 0.5 + 0.5) / pc.size.zw);
    int iDebug = int(pc.misc.w);
    if (iDebug == 1) { outColor = vec4(0.0, 1.0, 1.0, 0.5 * c.a); return; }
    if (iDebug == 2) { outColor = vec4(c.a > 1e-3 ? c.rgb / c.a : vec3(0.0), 1.0); return; }
    if (iDebug == 3) { outColor = vec4(c.rgb, 1.0); return; }
    if (c.a < 1e-3) discard;
    outColor = vec4(c.rgb / c.a, min(1.0, c.a * pc.extra.x));
}
