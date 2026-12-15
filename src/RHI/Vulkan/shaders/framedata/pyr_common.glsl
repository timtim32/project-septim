#version 450
layout(local_size_x = 8, local_size_y = 8) in;
layout(push_constant) uniform PC { vec4 a; vec4 b; } pc;
layout(set = 0, binding = 0) uniform sampler2D uDepth;
layout(set = 0, binding = 1, r16f) uniform writeonly image2D uLinear;
layout(set = 0, binding = 2, rg16f) uniform writeonly image2D uDst;
layout(set = 0, binding = 3, rg16f) uniform readonly image2D uSrc;
