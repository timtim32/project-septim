void main() {
    vec3 c = min(textureLod(uTex0, vUV, 0.0).rgb, vec3(256.0));
    float t = pc.a.x, k = pc.a.y;
    if (t > 0.0) {
        float br = max(c.r, max(c.g, c.b));
        float rq = clamp(br - t + k, 0.0, 2.0 * k);
        rq = rq * rq / (4.0 * k + 1e-5);
        c *= max(rq, br - t) / max(br, 1e-4);
    }
    outColor = vec4(max(c, vec3(0.0)), 1.0);
}
