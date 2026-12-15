uint Pcg(uint v) {
    uint s = v * 747796405u + 2891336453u;
    uint w = ((s >> ((s >> 28u) + 4u)) ^ s) * 277803737u;
    return (w >> 22u) ^ w;
}
void main() {
    vec2 d = vUV - 0.5;
    vec3 c;
    if (pc.a.w > 0.0) {
        vec2 o = d * (pc.a.w * 0.012);
        c = vec3(textureLod(uTex0, vUV + o, 0.0).r, textureLod(uTex0, vUV, 0.0).g, textureLod(uTex0, vUV - o, 0.0).b);
    } else {
        c = texelFetch(uTex0, ivec2(gl_FragCoord.xy), 0).rgb;
    }
    if (pc.a.x > 0.0) {
        float k = min(pc.frame.z / pc.frame.w, 16.0 / 9.0);
        float r = length(vec2(d.x * k, d.y)) / length(vec2(0.5 * k, 0.5));
        float inner = mix(0.15, 0.85, pc.a.y);
        float f = smoothstep(inner, 1.1, r);
        c *= 1.0 - 0.75 * pc.a.x * f;
    }
    if (pc.a.z > 0.0) {
        uvec2 q = uvec2(gl_FragCoord.xy);
        uint h = Pcg(q.x + Pcg(q.y + Pcg(uint(pc.b.x))));
        float n = float(h & 0xffffu) / 65535.0 + float(h >> 16u) / 65535.0 - 1.0;
        float l = dot(c, vec3(0.2126, 0.7152, 0.0722));
        c += n * pc.a.z * 0.10 * (0.35 + 2.6 * l * (1.0 - l));
    }
    outColor = vec4(clamp(c, 0.0, 1.0), 1.0);
}
