#version 450
layout(push_constant) uniform PC { vec4 view; vec4 r0; vec4 r1; vec4 r2; vec4 fog; vec4 prm; } pc;
layout(binding = 0) uniform sampler2D uDepth;
layout(location = 0) out vec4 outColor;
void main() {
    ivec2 p = ivec2(gl_FragCoord.xy);
    float d = texelFetch(uDepth, p, 0).r;
    bool sky = d >= 0.999999;
    if (sky && pc.prm.w <= 0.0) discard;
    vec3 v = vec3((vec2(p) + 0.5) * pc.view.xy + pc.view.zw, 1.0);
    v *= sky ? pc.prm.z / length(v) : pc.r1.w / (d - pc.r0.w);
    float L = length(v);
    float dz = v.x * pc.r0.z + v.y * pc.r1.z + v.z * pc.r2.z;
    float b = pc.prm.x;
    float h0 = clamp(b * pc.r2.w, -20.0, 80.0);
    float x = max(b * dz, -40.0);
    float g = abs(x) < 1e-4 ? 1.0 - 0.5 * x : (1.0 - exp(-x)) / x;
    float F = 1.0 - exp(-pc.fog.a * exp(-h0) * L * g * (sky ? pc.prm.w : 1.0));
    float fe = sky ? 0.0 : clamp((L - pc.prm.y) / max(pc.prm.z - pc.prm.y, 1.0), 0.0, 1.0);
    outColor = vec4(pc.fog.rgb, max(F - fe, 0.0) / max(1.0 - fe, 1e-4));
}
