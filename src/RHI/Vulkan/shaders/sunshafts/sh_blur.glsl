void main() {
    vec2 uv = gl_FragCoord.xy * pc.sun.zw;
    int n = int(pc.pass.z);
    vec2 dt = (pc.sun.xy - uv) * (pc.pass.x / float(n));
    float s = 0.0, w = 1.0, sw = 0.0;
    for (int i = 0; i < n; i++) {
        s += texture(uTex, uv + dt * float(i)).r * w;
        sw += w;
        w *= pc.pass.y;
    }
    outColor = vec4(s / sw, 0.0, 0.0, 1.0);
}
