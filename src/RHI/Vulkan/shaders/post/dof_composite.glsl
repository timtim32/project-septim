// Full size: the sharp image blended toward the half-size blur by the pixel's own blur amount (full at a radius of two
// half-size texels); first person pixels keep the sharp image. pc.c = (debug view, near / far, -, -).
void main() {
    vec2 p = gl_FragCoord.xy;
    vec2 uv = p * pc.frame.xy;
    vec3 col = texelFetch(uTex0, ivec2(p), 0).rgb;
    vec2 dp = DepthPixel(uv);
    float z = LinearAt(dp);
    bool fp = FirstPersonAt(uv);
    float coc = fp ? 0.0 : Coc(z);
    float blend = smoothstep(0.0, 1.0, coc * pc.b.z * 0.5);
    vec3 res = mix(col, texture(uTex1, uv).rgb, blend);
    int dbg = int(pc.c.x);
    if (dbg == 1) {   // the linear depth as this stage reads it, log scale as the depth pyramid view
        float n = max(pc.c.y, 1e-6);
        res = vec3(clamp(log(max(z, n) / n) / log(1.0 / n), 0.0, 1.0));
    } else if (dbg == 2) {   // the first person mask in red over a dimmed image
        float l = dot(col, vec3(0.299, 0.587, 0.114));
        res = fp ? vec3(1.0, 0.15, 0.15) * (0.4 + 0.6 * l) : vec3(l * 0.5);
    } else if (dbg == 3) {   // the blur amount in blue over a dimmed image
        float l = dot(col, vec3(0.299, 0.587, 0.114));
        res = mix(vec3(l * 0.4), vec3(0.2, 0.55, 1.0), coc);
    }
    outColor = vec4(res, 1.0);
}
