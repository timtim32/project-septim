#version 450
layout(push_constant) uniform PC { vec4 view; vec4 proj; vec4 proj2; vec4 up; vec4 misc; vec4 size; vec4 extra; } pc;
layout(binding = 0) uniform sampler2D uTex;
layout(binding = 1) uniform sampler2D uDepth;
layout(binding = 2) uniform sampler2D uPyr;
layout(location = 0) out vec4 outColor;
vec3 ViewPos(vec2 full, float z) {
    vec2 ndc = vec2((full.x - pc.view.x) / pc.view.z * 2.0 - 1.0, 1.0 - (full.y - pc.view.y) / pc.view.w * 2.0);
    return vec3((ndc - pc.proj.zw) * z / pc.proj.xy, z);
}
