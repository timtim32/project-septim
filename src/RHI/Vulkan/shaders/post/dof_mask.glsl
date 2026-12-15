// Depth of field's first person mask (after post_common): 1 where the depth buffer, right after the first person pass,
// is below 1 (that pass clears the depth to 1 and draws the weapon and hands into it). uTex3 = the depth buffer (point);
// the target covers the viewport, pc.a.xy = its origin in depth-buffer pixels.
void main() {
    ivec2 sz = textureSize(uTex3, 0);
    ivec2 p = clamp(ivec2(gl_FragCoord.xy) + ivec2(pc.a.xy), ivec2(0), sz - 1);
    outColor = vec4(texelFetch(uTex3, p, 0).r < 1.0 ? 1.0 : 0.0);
}
