#version 450
layout(push_constant) uniform PC { vec4 sun; vec4 view; vec4 pass; vec4 color; } pc;
layout(binding = 0) uniform sampler2D uTex;
layout(binding = 1) uniform sampler2D uDepth;
layout(location = 0) out vec4 outColor;
