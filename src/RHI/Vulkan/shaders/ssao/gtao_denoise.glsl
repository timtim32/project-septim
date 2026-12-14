shared vec2 sTile[12][12];
void main() {
    ivec2 lo, hi, loH, hiH;
    Bounds(lo, hi, loH, hiH);
    ivec2 g = ivec2(gl_WorkGroupID.xy) * 8, l = ivec2(gl_LocalInvocationID.xy), o = g + l;
    for (int i = int(gl_LocalInvocationIndex); i < 144; i += 64) {
        ivec2 t = ivec2(i % 12, i / 12);
        sTile[t.y][t.x] = texelFetch(uAO, clamp(g + t - 2, loH, hiH), 0).rg;
    }
    barrier();
    if (any(greaterThanEqual(o, ivec2(pc.misc.zw)))) return;
    vec2 c = sTile[l.y + 2][l.x + 2];
    if (any(lessThan(o, loH)) || any(greaterThan(o, hiH))) {
        imageStore(uDst, o, vec4(1.0, c.y, 0.0, 0.0));
        return;
    }
    float total = 0.0, wsum = 0.0;
    for (int y = 0; y < 5; y++)
        for (int x = 0; x < 5; x++) {
            vec2 v = sTile[l.y + y][l.x + x];
            float w = DepthWeight(v.y, c.y);
            total += v.x * w;
            wsum += w;
        }
    imageStore(uDst, o, vec4(wsum > 1e-4 ? total / wsum : c.x, c.y, 0.0, 0.0));
}
