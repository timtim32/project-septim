// Depth of field helpers (after post_common). uTex2 = the depth pyramid's linear depth (half the depth buffer, view
// depth / far), uTex3 = the first person mask over the viewport (R8, point sampled), uTex4 = the auto focus (1x1, view
// depth / far), uTex5 = the near layer (the composite).
// pc.a = the world viewport in depth-buffer pixels (x, y, w, h) at the pyramid's build
// pc.b = (focus / far, transition / far, largest blur radius in half-size texels, flags: 1 first person mask, 2 auto);
// auto: pc.b.x = the eye model's K, pc.b.y = the dialogue weight
// pc.c.z = transition / focus (auto)
layout(set = 0, binding = 4) uniform sampler2D uTex4;
layout(set = 0, binding = 5) uniform sampler2D uTex5;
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
bool Auto() { return (int(pc.b.w) & 2) != 0; }
// Signed blur amount: far 0..1 (none up to the focus, full at focus + transition). Auto focus: the eye model, K (1/f -
// 1/z) like a real eye (far positive, near negative), mixed by the dialogue weight toward mode 2's dialogue look:
// only what is behind the speaker blurs, full at focus + focus r (r = transition / focus setting). Nothing in front
// of the focus blurs there: the focus is the head bone, so the face and shoulders lie just in front of it.
float Coc(float z) {
    if (!Auto())
        return clamp((z - pc.b.x) / max(pc.b.y, 1e-6), 0.0, 1.0);
    float f = max(texelFetch(uTex4, ivec2(0), 0).r, 1e-6), t = max(f * pc.c.z, 1e-6);
    float eye = clamp(pc.b.x * (1.0 / f - 1.0 / max(z, 1e-6)), -1.0, 1.0);
    if (pc.b.y <= 0.0)
        return eye;
    return mix(eye, clamp((z - f) / t, 0.0, 1.0), pc.b.y);
}
