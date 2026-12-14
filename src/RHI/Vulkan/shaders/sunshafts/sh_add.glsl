void main() {
    vec2 uv = (gl_FragCoord.xy - pc.view.xy) * pc.view.zw;
    vec3 c = texture(uTex, uv).r * pc.color.rgb;
    if (pc.color.w > 0.5) {
        float r = length((uv - pc.sun.xy) / pc.view.zw);
        if (r > 6.0 && r < 9.0) c = vec3(1.0, 0.0, 1.0);
    }
    outColor = vec4(c, 1.0);
}
