#version 450
layout(set = 0, binding = 0, std140) uniform Vol {
    mat4 toShadow[4];
    vec4 splitFar, ray, r0, r1, r2, sun, sunColor, medium, slices, grid, depth, pix, misc, fog;
    mat4 prevVP;
    vec4 temporal;
    vec4 haze;
    vec4 ambient;
    vec4 lightInfo;
    vec4 lights[16];
} vol;
float SliceZ(float s) { return vol.slices.x * exp2(s / vol.slices.w * vol.slices.z); }
vec3 Source(vec3 d) {
    float gg = vol.sunColor.w, cs = dot(normalize(d), vol.sun.xyz);
    float hg = (1.0 - gg * gg) / pow(max(1.0 + gg * gg - 2.0 * gg * cs, 1e-4), 1.5);
    float phase = 0.3 + 0.7 * hg;
    return vol.misc.w * (phase <= 1.0 ? vol.fog.rgb * phase : vol.fog.rgb + (phase - 1.0) * vol.sunColor.rgb);
}
