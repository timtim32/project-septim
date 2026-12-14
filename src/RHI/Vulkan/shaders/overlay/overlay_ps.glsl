#version 450
layout(set = 0, binding = 0) uniform sampler2D uFont;
layout(location = 0) in vec4 vColor;
layout(location = 1) in vec2 vUV;
layout(location = 0) out vec4 outColor;
void main() {
    outColor = vec4(vColor.rgb, vColor.a * texture(uFont, vUV).a);
}
