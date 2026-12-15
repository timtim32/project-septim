// Half size: the colour (the linear sampler at the 2x2 block's centre averages it) and its blur amount in alpha; 0
// where any of the four full-size pixels is first person. pc.c.xy = the full size.
void main() {
    vec2 uv = gl_FragCoord.xy * pc.frame.xy;
    vec3 col = texture(uTex0, uv).rgb;
    vec2 dp = DepthPixel(uv);
    float coc = Coc(LinearAt(dp));
    vec2 q = 0.5 / pc.c.xy;   // half a full-size pixel
    if (FirstPersonAt(uv + vec2(-q.x, -q.y)) || FirstPersonAt(uv + vec2(q.x, -q.y)) ||
        FirstPersonAt(uv + vec2(-q.x, q.y)) || FirstPersonAt(uv + vec2(q.x, q.y)))
        coc = 0.0;
    outColor = vec4(col, coc);
}
