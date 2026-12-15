#version 450
#ifdef SKY
layout(push_constant) uniform PC { vec4 vp; vec4 pyr; vec4 pyr2; vec4 mark; uvec4 col0; uvec4 col1;
                                   vec4 sky; vec4 sh[9]; } pc;
vec3 SkyF(vec3 n) {
    return pc.sh[0].rgb * 0.282095 + pc.sh[1].rgb * (0.488603 * n.y) + pc.sh[2].rgb * (0.488603 * n.z)
         + pc.sh[3].rgb * (0.488603 * n.x) + pc.sh[4].rgb * (1.092548 * n.x * n.y)
         + pc.sh[5].rgb * (1.092548 * n.y * n.z) + pc.sh[6].rgb * (0.315392 * (3.0 * n.z * n.z - 1.0))
         + pc.sh[7].rgb * (1.092548 * n.x * n.z) + pc.sh[8].rgb * (0.546274 * (n.x * n.x - n.y * n.y));
}
#else
layout(push_constant) uniform PC { vec4 vp; vec4 pyr; vec4 pyr2; vec4 mark; uvec4 col0; uvec4 col1; } pc;
#endif
layout(set = 0, binding = 0) uniform sampler2D uLinear;
layout(set = 0, binding = 1) uniform sampler2D uMinMax;
layout(location = 0) out vec4 outColor;
vec3 Unpack(uint c) { return vec3(float(c & 255u), float((c >> 8) & 255u), float((c >> 16) & 255u)) / 255.0; }
float Ring(vec2 p, vec2 c, float r) { return 1.0 - smoothstep(1.0, 3.0, abs(length(p - c) - r)); }
void main() {
    vec2 p = gl_FragCoord.xy;
    vec4 res = vec4(0.0);
#ifdef PYRAMID
    int mode = int(pc.vp.z), lvl = mode == 1 ? 0 : int(pc.vp.w);
    vec2 dp = pc.pyr.xy + p / pc.vp.xy * pc.pyr.zw;
    ivec2 sz = mode == 1 ? textureSize(uLinear, 0) : textureSize(uMinMax, lvl);
    ivec2 t = clamp(ivec2(dp / pc.pyr2.xy * vec2(sz)), ivec2(0), sz - 1);
    vec2 mm = texelFetch(uMinMax, t, lvl).rg;
    float z = mode == 1 ? texelFetch(uLinear, t, 0).r : mode == 2 ? mm.x : mm.y;
    float n = max(pc.pyr2.z, 1e-6);
    float v = clamp(log(max(z, n) / n) / log(1.0 / n), 0.0, 1.0);
    res = vec4(v, v, v, 1.0);
#endif
    uint flags = uint(pc.pyr2.w);
    if ((flags & 1u) != 0u) {
        float s = max(24.0, floor(pc.vp.y / 28.0)), stride = s * 1.25;
        vec2 q = p - vec2(pc.vp.x - 6.0 * stride - s * 0.5, s * 0.5);
        int i = int(floor(q.x / stride));
        if (q.y >= 0.0 && q.y < s && i >= 0 && i < 6 && q.x - float(i) * stride < s)
            res = vec4(Unpack(i < 4 ? pc.col0[i] : pc.col1[i - 4]), 1.0);
        if ((flags & 2u) != 0u) res = mix(res, vec4(1.0, 0.85, 0.1, 1.0), Ring(p, pc.mark.xy, s * 0.7));
        if ((flags & 4u) != 0u) res = mix(res, vec4(0.1, 0.9, 1.0, 1.0), Ring(p, pc.mark.zw, s * 1.1));
    }
#ifdef SKY
    if ((flags & 8u) != 0u) {
        float s = max(24.0, floor(pc.vp.y / 28.0)), r = s * 2.0;
        vec3 flatAmb = pc.sky.rgb;
        float lum = dot(flatAmb, vec3(0.2126, 0.7152, 0.0722)), expo = 0.5 / max(lum, 1e-3);
        float exag = uintBitsToFloat(pc.col1.z);
        for (int k = 0; k < 2; k++) {
            vec2 c = vec2(pc.vp.x - s * 0.5 - r - (k == 0 ? 2.0 * r + s * 0.5 : 0.0), s * 2.0 + r);
            vec2 d = (p - c) / r;
            float q = dot(d, d);
            if (q < 1.0) {
                vec3 n = vec3(d.x, -sqrt(1.0 - q), -d.y);
                vec3 a = flatAmb;
                float ct = uintBitsToFloat(pc.col1.w);
                vec3 F = max(1.0 + (SkyF(n) - 1.0) * (1.0 + 2.0 * ct), 0.0);
                if (k == 1) a = exag > 0.0 ? max(flatAmb + (lum * SkyF(n) - flatAmb) * exag, 0.0)
                                           : max(flatAmb * (1.0 - 0.5 * ct), mix(flatAmb, lum * F, pc.sky.w));
                res = vec4(a * expo, 1.0);
            }
        }
    }
#endif
    if (res.a <= 0.0) discard;
    outColor = res;
}
