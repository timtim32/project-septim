#version 450
layout(set = 0, binding = 0) uniform sampler2D uTex;
layout(set = 0, binding = 1, std140) uniform GammaLut { vec4 lut[256]; } g;
layout(location = 0) in vec2 vUV;
layout(location = 0) out vec4 outColor;
void main() {
    vec3 c = clamp(texture(uTex, vUV).rgb, 0.0, 1.0) * 255.0;
    ivec3 i0 = clamp(ivec3(floor(c)), 0, 255);
    ivec3 i1 = min(i0 + 1, ivec3(255));
    vec3 f = c - vec3(i0);
    vec3 r0 = vec3(g.lut[i0.r].r, g.lut[i0.g].g, g.lut[i0.b].b);
    vec3 r1 = vec3(g.lut[i1.r].r, g.lut[i1.g].g, g.lut[i1.b].b);
    outColor = vec4(mix(r0, r1, f), 1.0);
}
