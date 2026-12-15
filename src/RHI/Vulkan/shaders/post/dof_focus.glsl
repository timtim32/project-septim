// Auto focus, one pixel: the median of nine linear depths around the screen centre (sky left out), eased in log space
// toward it from the previous value (uTex4) with a 0.15 s time constant. pc.b = (fallback focus / far, the dialogue
// speaker's depth / far or 0, frame seconds, 1 = reset); pc.c.xy = the image size. The sky alone gives the fallback.
void main() {
    float z[9];
    int n = 0;
    for (int j = -1; j <= 1; j++)
        for (int i = -1; i <= 1; i++) {
            vec2 uv = vec2(0.5) + vec2(float(i), float(j) * pc.c.x / pc.c.y) * 0.012;
            float d = LinearAt(DepthPixel(uv));
            if (d < 0.999) z[n++] = d;
        }
    for (int i = 1; i < n; i++) {   // insertion sort of what was found
        float v = z[i];
        int j = i - 1;
        while (j >= 0 && z[j] > v) { z[j + 1] = z[j]; j--; }
        z[j + 1] = v;
    }
    float target = pc.b.y > 0.0 ? pc.b.y : n > 0 ? z[n / 2] : pc.b.x;
    target = max(target, 1e-6);
    float prev = texelFetch(uTex4, ivec2(0), 0).r;
    float a = 1.0 - exp(-pc.b.z / 0.15);
    float f = (pc.b.w > 0.5 || !(prev > 0.0)) ? target : exp(mix(log(prev), log(target), a));
    outColor = vec4(f);
}
