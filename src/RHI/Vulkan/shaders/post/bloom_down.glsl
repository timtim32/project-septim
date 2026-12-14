vec3 S(vec2 o) { return textureLod(uTex0, vUV + o * pc.b.xy, 0.0).rgb; }
float W(vec3 c) { return 1.0 / (1.0 + dot(c, vec3(0.2126, 0.7152, 0.0722))); }
void main() {
    vec3 a = S(vec2(-2, -2)), b = S(vec2(0, -2)), c = S(vec2(2, -2));
    vec3 d = S(vec2(-2, 0)), e = S(vec2(0, 0)), f = S(vec2(2, 0));
    vec3 g = S(vec2(-2, 2)), h = S(vec2(0, 2)), i = S(vec2(2, 2));
    vec3 j = S(vec2(-1, -1)), k = S(vec2(1, -1)), l = S(vec2(-1, 1)), m = S(vec2(1, 1));
    vec3 r;
    if (pc.b.z > 0.5) {
        vec3 g0 = (j + k + l + m) * 0.25, g1 = (a + b + d + e) * 0.25, g2 = (b + c + e + f) * 0.25;
        vec3 g3 = (d + e + g + h) * 0.25, g4 = (e + f + h + i) * 0.25;
        float w0 = 0.5 * W(g0), w1 = 0.125 * W(g1), w2 = 0.125 * W(g2), w3 = 0.125 * W(g3), w4 = 0.125 * W(g4);
        r = (g0 * w0 + g1 * w1 + g2 * w2 + g3 * w3 + g4 * w4) / (w0 + w1 + w2 + w3 + w4);
    } else {
        r = e * 0.125 + (a + c + g + i) * 0.03125 + (b + d + f + h) * 0.0625 + (j + k + l + m) * 0.125;
    }
    outColor = vec4(r, 1.0);
}
