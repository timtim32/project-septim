// Depth of field helpers (after post_common). uTex2 = the depth pyramid's linear depth (half the depth buffer, view
// depth / far), uTex3 = the first person mask over the viewport (R8, point sampled).
// pc.a = the world viewport in depth-buffer pixels (x, y, w, h) at the pyramid's build
// pc.b = (focus / far, transition / far, largest blur radius in half-size texels, flags: 1 first person mask)
vec2 DepthPixel(vec2 uv) { return pc.a.xy + uv * pc.a.zw; }
float LinearAt(vec2 dp) {
    ivec2 sz = textureSize(uTex2, 0);
    return texelFetch(uTex2, clamp(ivec2(dp * 0.5), ivec2(0), sz - 1), 0).r;
}
// The weapon and hands at uv (0..1 over the image, which the mask's viewport covers).
bool FirstPersonAt(vec2 uv) {
    if ((int(pc.b.w) & 1) == 0) return false;
    ivec2 sz = textureSize(uTex3, 0);
    return texelFetch(uTex3, clamp(ivec2(uv * vec2(sz)), ivec2(0), sz - 1), 0).r > 0.5;
}
// Blur amount 0..1: none up to the focus, rising linearly to full at focus + transition.
float Coc(float z) { return clamp((z - pc.b.x) / max(pc.b.y, 1e-6), 0.0, 1.0); }
