#version 450
layout(push_constant) uniform PC {
    vec4 proj; vec4 proj2; vec4 vp; vec4 prm; vec4 misc; vec4 misc2; vec4 view;
} pc;
layout(set = 0, binding = 0) uniform sampler2D uDepth;
layout(set = 0, binding = 1) uniform sampler2D uLinear;
layout(set = 0, binding = 2) uniform sampler2D uMinMax;
layout(set = 0, binding = 4) uniform sampler2D uAO;
float ViewZ(float d) { return pc.proj2.y / (d - pc.proj2.x); }
vec3 ViewPosAt(vec2 fp, float z) { return vec3(z * (fp * pc.view.xy + pc.view.zw), z); }
vec3 ViewPos(ivec2 p) { return ViewPosAt(vec2(p) + 0.5, ViewZ(texelFetch(uDepth, p, 0).r)); }
void Bounds(out ivec2 lo, out ivec2 hi, out ivec2 loH, out ivec2 hiH) {
    lo = ivec2(pc.vp.xy);
    hi = ivec2(pc.vp.xy + pc.vp.zw) - 1;
    loH = (lo + 1) / 2;
    hiH = hi / 2;
}
float DepthWeight(float zq, float z) { return max(0.0, 1.0 - abs(zq - z) / (0.05 * z + pc.misc2.y)); }
