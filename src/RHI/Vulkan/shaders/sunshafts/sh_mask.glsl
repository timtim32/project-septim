void main() {
    vec2 uv = gl_FragCoord.xy * pc.sun.zw;
    vec2 full = pc.view.xy + uv / pc.view.zw;
    ivec2 p = ivec2(full - 0.5);
    float sky = 0.0;
    for (int i = 0; i < 4; i++)
        sky += texelFetch(uDepth, p + ivec2(i & 1, i >> 1), 0).r >= 0.999999 ? 0.25 : 0.0;
    vec3 c = texture(uTex, full / vec2(textureSize(uTex, 0))).rgb;
    float b = min(dot(c, vec3(0.2126, 0.7152, 0.0722)), 4.0);
    vec2 d = (uv - pc.sun.xy) * vec2(pc.pass.y, 1.0);
    float f = clamp(1.0 - length(d) / pc.pass.x, 0.0, 1.0);
    outColor = vec4(sky * b * pow(f, pc.pass.z), 0.0, 0.0, 1.0);
}
