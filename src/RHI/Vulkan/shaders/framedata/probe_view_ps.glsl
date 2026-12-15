#version 450
// Render probes: one probe buffer full screen over the back buffer (VkProbes.cpp W_DrawProbeView; RHI.h "Render
// probes" for the tag's packing). size: back-buffer w h, world target w h; mode: x the view, y the draw table's size,
// z bits 1 AO, 2 contact, 4 tag available.
layout(push_constant) uniform PC { vec4 size; uvec4 mode; } pc;
layout(set = 0, binding = 0) uniform usampler2D uTag;
layout(set = 0, binding = 1) uniform sampler2D uAO;
layout(set = 0, binding = 2) uniform sampler2D uContact;
layout(std430, set = 0, binding = 3) readonly buffer Families { uint code[]; } fam;
layout(location = 0) out vec4 outColor;

vec3 Hash(uint x) {
    x ^= x >> 16; x *= 0x7feb352du; x ^= x >> 15; x *= 0x846ca68bu; x ^= x >> 16;
    return vec3(float(x & 255u), float((x >> 8) & 255u), float((x >> 16) & 255u)) / 255.0;
}

const vec3 kNone = vec3(0.12, 0.0, 0.22);   // no value at this pixel
// Family codes (VkProbes.cpp): 0 unknown, 1 original lit, 2 original other, 3 + class - 1 replaced.
const vec3 kFamily[9] = vec3[9](vec3(0.3), vec3(0.95, 0.1, 0.1), vec3(0.25, 0.25, 0.3), vec3(0.2, 0.8, 0.3),
                                vec3(0.6, 0.45, 0.25), vec3(0.2, 0.5, 1.0), vec3(0.9, 0.6, 0.1), vec3(1.0, 0.6, 0.8),
                                vec3(0.4, 1.0, 0.4));
const vec3 kCascade[8] = vec3[8](vec3(1.0, 0.25, 0.25), vec3(0.25, 1.0, 0.25), vec3(0.3, 0.4, 1.0), vec3(1.0, 1.0, 0.2),
                                 vec3(1.0, 0.3, 1.0), vec3(0.2, 1.0, 1.0), vec3(1.0, 1.0, 1.0), kNone);

void main() {
    vec2 uv = gl_FragCoord.xy / pc.size.xy;
    ivec2 t = ivec2(uv * pc.size.zw);
    uint m = pc.mode.x;
    bool bTag = (pc.mode.z & 4u) != 0u;
    uvec4 g = bTag ? texelFetch(uTag, t, 0) : uvec4(0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0u);
    bool none = g.z == 0xFFFFFFFFu;
    uint a = g.w;
    vec3 c = kNone;
    if (m == 1u) {                    // draw: a colour per draw ID
        if (!none) c = Hash(g.z + 1u);
    } else if (m == 2u) {             // family: originals red
        if (!none) c = kFamily[min(g.z < pc.mode.y ? fam.code[g.z] : 0u, 8u)];
    } else if (m == 3u) {             // sunVis: the last draw's own sun term
        if (!none && (a & 0x20000000u) != 0u) c = vec3(float(a & 63u) / 63.0);
    } else if (m == 4u || m == 5u) {  // sunRecord, sunShare: the last receiver's record
        if (g.y != 0xFFFFFFFFu) c = vec3(float(m == 4u ? (g.y >> 8) & 255u : g.y & 255u) / 255.0);
    } else if (m == 6u) {             // cascade
        if (!none && (a & 0x20000000u) != 0u) c = kCascade[(a >> 24) & 7u];
    } else if (m == 7u) {             // sky: ratio 0..2 as 0..1
        if (!none && (a & 0x80000000u) != 0u) c = vec3(float((a >> 6) & 63u) / 63.0);
    } else if (m == 8u) {             // point: the darkest slot
        if (!none && (a & 0x40000000u) != 0u) {
            float v = 1.0;
            for (int i = 0; i < 3; i++) v = min(v, float((a >> (12u + 4u * uint(i))) & 15u) / 15.0);
            c = vec3(v);
        }
    } else if (m == 9u) {             // ao (half size)
        if ((pc.mode.z & 1u) != 0u) c = vec3(texelFetch(uAO, min(t / 2, textureSize(uAO, 0) - 1), 0).r);
    } else if (m == 10u) {            // contact
        if ((pc.mode.z & 2u) != 0u) c = vec3(texelFetch(uContact, t, 0).r);
    }
    outColor = vec4(c, 1.0);
}
