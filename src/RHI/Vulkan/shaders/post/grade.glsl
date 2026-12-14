vec3 Luma3(vec3 c) { return vec3(dot(c, vec3(0.2126, 0.7152, 0.0722))); }
vec3 Lut(vec3 c) {
    float n = pc.c.y;
    c = clamp(c, 0.0, 1.0) * (n - 1.0);
    float b0 = floor(c.b);
    float b1 = min(b0 + 1.0, n - 1.0);
    vec2 uv = vec2((c.r + 0.5) / (n * n), (c.g + 0.5) / n);
    vec3 l0 = textureLod(uTex1, uv + vec2(b0 / n, 0.0), 0.0).rgb;
    vec3 l1 = textureLod(uTex1, uv + vec2(b1 / n, 0.0), 0.0).rgb;
    return mix(l0, l1, c.b - b0);
}
void main() {
    vec3 c = texelFetch(uTex0, ivec2(gl_FragCoord.xy), 0).rgb;
    vec3 lin = pow(c, vec3(2.2));
    lin *= vec3(1.0 + 0.1 * pc.b.x, 1.0, 1.0 - 0.1 * pc.b.x);
    lin *= vec3(1.0 + 0.05 * pc.b.y, 1.0 - 0.1 * pc.b.y, 1.0 + 0.05 * pc.b.y);
    lin = pc.b.w * (lin + pc.b.z * (1.0 - lin));
    lin = pow(max(lin, 0.0), vec3(1.0 / pc.c.x));
    c = pow(lin, vec3(1.0 / 2.2));
    c = (c - 0.5) * pc.a.x + 0.5;
    c = mix(Luma3(c), c, pc.a.y);
    float sat = clamp(max(c.r, max(c.g, c.b)) - min(c.r, min(c.g, c.b)), 0.0, 1.0);
    c = clamp(mix(Luma3(c), c, 1.0 + pc.a.z * (1.0 - sat)), 0.0, 1.0);
    if (pc.c.w > 0.0)
        c = mix(c, Lut(c), pc.c.w);
    float noise = fract(52.9829189 * fract(dot(gl_FragCoord.xy, vec2(0.06711056, 0.00583715))));
    outColor = vec4(c + (noise - 0.5) / 255.0, 1.0);
}
