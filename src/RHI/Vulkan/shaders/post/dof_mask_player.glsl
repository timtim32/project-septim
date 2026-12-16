// Depth of field's third person mask (after post_common): 1 where the depth buffer's stencil, right after the world
// pass, has bit 0x80 (the third person player's draws set it, every other draw that passes the depth test clears it).
// uStencil = the depth buffer's stencil aspect (point); the target covers the viewport, pc.a.xy = its origin in
// depth-buffer pixels.
layout(set = 0, binding = 4) uniform usampler2D uStencil;
void main() {
    ivec2 sz = textureSize(uStencil, 0);
    ivec2 p = clamp(ivec2(gl_FragCoord.xy) + ivec2(pc.a.xy), ivec2(0), sz - 1);
    outColor = vec4((texelFetch(uStencil, p, 0).r & 0x80u) != 0u ? 1.0 : 0.0);
}
