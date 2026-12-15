// Auto focus, half size: the near layer. 40 taps on a Vogel disc over the largest radius R; a tap counts where it is in
// front of the focus (negative blur amount n) and its own radius n R reaches the centre, so the foreground spreads
// over what is behind it. Colour: their average. Alpha: the coverage (the reaching taps over the taps inside the
// largest reaching radius), faded out below a radius of two texels so a barely blurred foreground keeps its
// full-size detail.
void main() {
    vec2 p = gl_FragCoord.xy;
    vec4 c = texelFetch(uTex0, ivec2(p), 0);
    float R = pc.b.z;
    const int N = 40;
    vec3 col = vec3(0.0);
    float wsum = 0.0, ndil = 0.0;
    float n0 = max(-c.a, 0.0);
    if (n0 > 0.0) { col = c.rgb; wsum = 1.0; ndil = n0; }
    for (int i = 0; i < N; i++) {
        float r = sqrt((float(i) + 0.5) / float(N)) * R, t = float(i) * 2.39996323;
        vec4 s = texture(uTex0, (p + r * vec2(cos(t), sin(t))) * pc.frame.xy);
        float n = max(-s.a, 0.0);
        float w = n > 0.0 ? clamp(n * R - r + 1.0, 0.0, 1.0) : 0.0;
        col += s.rgb * w;
        wsum += w;
        if (w > 0.0) ndil = max(ndil, n);
    }
    float inside = n0 > 0.0 ? 1.0 : 0.0;   // the taps the largest reaching radius covers, weighted as above
    if (ndil > 0.0) {
        inside = 1.0;
        for (int i = 0; i < N; i++)
            inside += clamp(ndil * R - sqrt((float(i) + 0.5) / float(N)) * R + 1.0, 0.0, 1.0);
    }
    float cov = inside > 0.0 ? clamp(wsum / inside, 0.0, 1.0) : 0.0;
    outColor = vec4(wsum > 0.0 ? col / wsum : c.rgb, cov * smoothstep(0.0, 1.0, ndil * R * 0.5));
}
