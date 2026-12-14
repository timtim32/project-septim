#version 450
layout(set = 0, binding = 0) uniform sampler2D uTex0;
layout(set = 0, binding = 1) uniform sampler2D uTex1;
layout(set = 0, binding = 2) uniform sampler2D uTex2;
layout(set = 0, binding = 3) uniform sampler2D uTex3;
layout(push_constant) uniform PC { vec4 frame; vec4 a; vec4 b; vec4 c; } pc;
layout(location = 0) in vec2 vUV;
layout(location = 0) out vec4 outColor;
