#version 450
layout(push_constant) uniform PC {
    vec4 light; ivec4 wave; ivec4 bounds; vec4 prm; vec4 proj; vec4 view; vec4 sun;
} pc;
layout(set = 0, binding = 0) uniform sampler2D uDepth;
layout(set = 0, binding = 2) uniform sampler2D uShadow;
float Depth(ivec2 p) {
    return any(lessThan(p, pc.bounds.xy)) || any(greaterThan(p, pc.bounds.zw)) ? 1.0 : texelFetch(uDepth, p, 0).r;
}
