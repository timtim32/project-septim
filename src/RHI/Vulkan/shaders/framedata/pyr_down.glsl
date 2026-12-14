void main() {
    ivec2 o = ivec2(gl_GlobalInvocationID.xy), dst = ivec2(pc.b.zw), src = ivec2(pc.b.xy);
    if (any(greaterThanEqual(o, dst))) return;
    ivec2 s = o * 2, hi = src - 1;
    ivec2 e = ivec2(o.x == dst.x - 1 && (src.x & 1) != 0 ? 2 : 1, o.y == dst.y - 1 && (src.y & 1) != 0 ? 2 : 1);
    vec2 r = vec2(1.0, 0.0);
    for (int y = 0; y <= e.y; y++)
        for (int x = 0; x <= e.x; x++) {
            vec2 v = imageLoad(uSrc, min(s + ivec2(x, y), hi)).rg;
            r = vec2(min(r.x, v.x), max(r.y, v.y));
        }
    imageStore(uDst, o, vec4(r, 0.0, 0.0));
}
