// One direction of the separable gather blur at half size (pc.c.zw = the direction). The taps cover the centre's
// radius; a tap counts only where its own radius reaches the centre, so a sharper (nearer) pixel never bleeds into the
// blurred background around it (near-field taps, negative, never count). Alpha keeps the centre's blur amount.
void main() {
    vec2 p = gl_FragCoord.xy;
    vec4 c = texelFetch(uTex0, ivec2(p), 0);
    float R = pc.b.z;
    float rc = c.a * R;
    vec3 sum = c.rgb;
    float wsum = 1.0;
    if (rc > 0.25) {
        const int K = 8;
        for (int i = -K; i <= K; i++) {
            if (i == 0) continue;
            float d = float(i) * rc / float(K);
            vec4 s = texture(uTex0, (p + pc.c.zw * d) * pc.frame.xy);
            float w = clamp(s.a * R - abs(d) + 1.0, 0.0, 1.0);
            sum += s.rgb * w;
            wsum += w;
        }
    }
    outColor = vec4(sum / wsum, c.a);
}
