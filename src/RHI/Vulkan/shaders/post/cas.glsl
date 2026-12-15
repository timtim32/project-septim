vec3 Tap(ivec2 p, int x, int y) {
    ivec2 q = clamp(p + ivec2(x, y), ivec2(0), ivec2(pc.frame.zw) - 1);
    return texelFetch(uTex0, q, 0).rgb;
}
void main() {
    ivec2 p = ivec2(gl_FragCoord.xy);
    vec3 a = Tap(p, -1, -1), b = Tap(p, 0, -1), c = Tap(p, 1, -1);
    vec3 d = Tap(p, -1, 0), e = Tap(p, 0, 0), f = Tap(p, 1, 0);
    vec3 g = Tap(p, -1, 1), h = Tap(p, 0, 1), i = Tap(p, 1, 1);
    vec3 mnRGB = min(min(min(d, e), min(f, b)), h);
    vec3 mnRGB2 = min(mnRGB, min(min(a, c), min(g, i)));
    mnRGB += mnRGB2;
    vec3 mxRGB = max(max(max(d, e), max(f, b)), h);
    vec3 mxRGB2 = max(mxRGB, max(max(a, c), max(g, i)));
    mxRGB += mxRGB2;
    vec3 ampRGB = sqrt(clamp(min(mnRGB, 2.0 - mxRGB) / max(mxRGB, vec3(1e-5)), 0.0, 1.0));
    float peak = -1.0 / mix(8.0, 5.0, clamp(pc.a.x, 0.0, 1.0));
    vec3 wRGB = ampRGB * peak;
    vec3 rcpWeightRGB = 1.0 / (1.0 + 4.0 * wRGB);
    outColor = vec4(clamp((b * wRGB + d * wRGB + f * wRGB + h * wRGB + e) * rcpWeightRGB, 0.0, 1.0), 1.0);
}
