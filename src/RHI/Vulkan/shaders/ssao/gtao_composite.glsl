layout(location = 0) out vec4 outColor;
layout(set = 0, binding = 5) uniform usampler2D uMark;
bool Marked(ivec2 p, float z) {
    if (pc.misc2.z <= 0.0 || p.x >= int(pc.misc2.z) || p.y >= int(pc.misc2.w)) return false;
    uint m = texelFetch(uMark, p, 0).r;
    return m != 0xFFFFFFFFu && abs(uintBitsToFloat(m) - z) <= 0.002 * z;
}
void main() {
    ivec2 p = ivec2(gl_FragCoord.xy), lo, hi, loH, hiH;
    Bounds(lo, hi, loH, hiH);
    float d = texelFetch(uDepth, p, 0).r, ao = 1.0;
    float z = ViewZ(d);
    if (d < 0.999999 && z > 0.0 && z < pc.prm.w && !Marked(p, z)) {
        float zl = z * pc.misc2.y, total = 0.0, wsum = 0.0, best = 1e9, bestAO = 1.0;
        ivec2 b = p >> 1;
        vec2 f = vec2(p & 1) * 0.5;
        for (int i = 0; i < 4; i++) {
            ivec2 e = ivec2(i & 1, i >> 1);
            ivec2 q = clamp(b + e, loH, hiH);
            float bw = (e.x != 0 ? f.x : 1.0 - f.x) * (e.y != 0 ? f.y : 1.0 - f.y);
            vec2 v = texelFetch(uAO, q, 0).rg;
            float aq = v.x, zq = v.y;
            float w = bw * DepthWeight(zq, zl);
            total += aq * w;
            wsum += w;
            if (bw > 0.0 && abs(zq - zl) < best) { best = abs(zq - zl); bestAO = aq; }
        }
        ao = wsum > 1e-4 ? total / wsum : bestAO;
    }
    outColor = vec4(ao, ao, ao, 1.0);
}
