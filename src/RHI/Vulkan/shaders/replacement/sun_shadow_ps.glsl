
#ifdef SUN_SHADOWS
// Sun shadow cascades (VkSunShadows.cpp): the depth maps in s8..s11 (comparison) and s12 (plain, cascade 0), the
// block with the matrices from view space into each cascade, the projection and the draw's viewport.
layout(set = 0, binding = 49, std140) uniform SunShadow {
    mat4 toShadow[4];
    vec4 splitFar;
    vec4 texelWorld;
    vec4 depthRange;
    vec4 proj;      // P00, P11, P20, P21
    vec4 proj2;     // P22, P32, softness, fade share
    vec4 viewport;  // x + 0.5, y + 0.5, width, height
    vec4 zrange;    // the viewport's MinZ and 1 / (MaxZ - MinZ), the shadow's strength
    ivec4 misc;     // cascades, PCSS, debug, record stride (0: no record)
} ssh;
float ssh_z = 0.0;
layout(set = 0, binding = 24) uniform sampler2DShadow ssh_c0;
layout(set = 0, binding = 25) uniform sampler2DShadow ssh_c1;
layout(set = 0, binding = 26) uniform sampler2DShadow ssh_c2;
layout(set = 0, binding = 27) uniform sampler2DShadow ssh_c3;
layout(set = 0, binding = 28) uniform sampler2D ssh_r0;

vec3 ssh_tint = vec3(1.0);

// The pixel's position in the world camera's view space, from its depth and the projection.
vec3 ssh_view_pos() {
    vec2 ndc = vec2(2.0 * (gl_FragCoord.x - ssh.viewport.x) / ssh.viewport.z - 1.0,
                    1.0 - 2.0 * (gl_FragCoord.y - ssh.viewport.y) / ssh.viewport.w);
    float z = ssh.proj2.y / ((gl_FragCoord.z - ssh.zrange.x) * ssh.zrange.y - ssh.proj2.x);
    return vec3((ndc.x - ssh.proj.z) * z / ssh.proj.x, (ndc.y - ssh.proj.w) * z / ssh.proj.y, z);
}

// The filter runs only where the sun's term is not zero (ssh_sun_filter), outside uniform control flow, so the taps
// take level 0 explicitly (the maps have one level: the same result as the implicit level).
float ssh_tap(int i, vec3 c) {
    if (i == 0) return textureLod(ssh_c0, c, 0.0);
    if (i == 1) return textureLod(ssh_c1, c, 0.0);
    if (i == 2) return textureLod(ssh_c2, c, 0.0);
    return textureLod(ssh_c3, c, 0.0);
}

// The depth test of the 2x2 texels a bilinear tap at c.xy reads (1 = lit), summed.
float ssh_gather(int i, vec3 c) {
    vec4 g;
    if (i == 0) g = textureGather(ssh_c0, c.xy, c.z);
    else if (i == 1) g = textureGather(ssh_c1, c.xy, c.z);
    else if (i == 2) g = textureGather(ssh_c2, c.xy, c.z);
    else g = textureGather(ssh_c3, c.xy, c.z);
    return dot(g, vec4(1.0));
}

vec2 ssh_texel(int i) {
    if (i == 0) return 1.0 / vec2(textureSize(ssh_c0, 0));
    if (i == 1) return 1.0 / vec2(textureSize(ssh_c1, 0));
    if (i == 2) return 1.0 / vec2(textureSize(ssh_c2, 0));
    return 1.0 / vec2(textureSize(ssh_c3, 0));
}

// Texture coordinates (xy) and depth (z) of view-space p in cascade i.
vec3 ssh_coord(int i, vec3 p) {
    vec4 c = ssh.toShadow[i] * vec4(p, 1.0);
    return vec3(c.x * 0.5 + 0.5, 0.5 - c.y * 0.5, c.z);
}

// Filtered depth test: a 3x3 grid of bilinear comparisons, r texels apart (one texel: a smooth 4x4 footprint).
// Early out: gathers at the four corner taps (and the centre when r > 1) read the texels of those taps; all lit or
// all shadowed (most pixels: open sun or deep shadow) returns that value without the nine taps. At r = 1 the corner
// taps cover every texel the nine read, so the result is exact; at wider r only a caster thinner than the gaps between
// the gathered taps, away from the centre, could be missed.
float ssh_pcf(int i, vec3 s, float r) {
    vec2 d = ssh_texel(i) * r;
    float g = ssh_gather(i, vec3(s.xy - d, s.z)) + ssh_gather(i, vec3(s.xy + d, s.z))
            + ssh_gather(i, vec3(s.xy + vec2(d.x, -d.y), s.z)) + ssh_gather(i, vec3(s.xy + vec2(-d.x, d.y), s.z));
    float gn = 16.0;
    if (r > 1.0) {
        g += ssh_gather(i, s);
        gn = 20.0;
    }
    if (g == 0.0 || g == gn)
        return g / gn;
    float sum = 0.0;
    for (int y = -1; y <= 1; y++)
        for (int x = -1; x <= 1; x++)
            sum += ssh_tap(i, vec3(s.xy + vec2(float(x), float(y)) * d, s.z));
    return sum * (1.0 / 9.0);
}

// Soft shadows in cascade 0 on ultra (PCSS): sharp where a caster touches the receiver, wider with distance. The sun
// is a disc of angular radius 0.5 degrees times the softness setting (the real sun is 0.27; a wider disc reads
// better at Oblivion's scale). A blocker search over the raw depth (s12) finds the casters' mean depth; the penumbra
// is that distance times the disc's tangent. The search takes 8 taps and the filter 12, on golden-angle (Vogel)
// discs turned per pixel (shadow_disk_rotation), so the steps between taps turn into fine grain instead of bands; a
// Vogel disc is even at any tap count, where a subset of the 16-tap Poisson disc is not. Its radius is scaled by
// 1.3068 to the Poisson disc's RMS radius (0.924 against 0.707), so the penumbra keeps its width.
vec2 ssh_vogel(int k, float n) {
    float a = float(k) * 2.3999632;
    return 1.3068 * sqrt((float(k) + 0.5) / n) * vec2(cos(a), sin(a));
}

float ssh_pcss(vec3 s) {
    vec2 tx = ssh_texel(0);
    float tanSun = 0.0087269 * max(ssh.proj2.z, 0.05);
    float texel = ssh.texelWorld[0];
    // Casters up to 1500 units above the receiver widen the search; at least two texels, at most 32.
    float search = clamp(1500.0 * tanSun / texel, 2.0, 32.0);
    mat2 rot = shadow_disk_rotation();
    float sum = 0.0, count = 0.0;
    for (int k = 0; k < 8; k++)
    {
        float d = textureLod(ssh_r0, s.xy + rot * ssh_vogel(k, 8.0) * (search * tx), 0.0).r;
        if (d < s.z)
        {
            sum += d;
            count += 1.0;
        }
    }
    if (count == 0.0)
        return 1.0;
    float penumbra = (s.z - sum / count) * ssh.depthRange[0] * tanSun / texel;
    float r = clamp(penumbra, 1.0, search);
    float vis = 0.0;
    for (int k = 0; k < 12; k++)
        vis += textureLod(ssh_c0, vec3(s.xy + rot * ssh_vogel(k, 12.0) * (r * tx), s.z), 0.0);
    return vis * (1.0 / 12.0);
}

// How much of the sun reaches this pixel (1 = lit), in two steps: ssh_sun_prepare at the top of the shader, in uniform
// control flow (view position, the geometric normal from its derivatives, the cascade and the biased coordinates),
// and ssh_sun_filter only where the sun's term is not zero (the filter's value is multiplied by zero elsewhere).
int ssh_i = -1;      // the cascade, -1: outside the cascades (lit)
vec3 ssh_s;          // coordinates and depth in cascade ssh_i
float ssh_r = 1.0;   // the PCF's width in texels
bool ssh_sun_prepare() {
    int n = ssh.misc.x;
    if (n <= 0)
        return false;
    vec3 p = ssh_view_pos();
    ssh_z = p.z;
    vec3 dpx = dFdx(p), dpy = dFdy(p);
    vec3 ng = cross(dpy, dpx);
    ng *= inversesqrt(max(dot(ng, ng), 1e-30));
    if (dot(ng, p) > 0.0)
        ng = -ng;  // toward the camera
    float z = p.z;
    if (z >= ssh.splitFar[n - 1])
        return false;
    int i = 0;
    while (i < n - 1 && z >= ssh.splitFar[i])
        i++;
    float texel = ssh.texelWorld[i];
    // Normal offset (1.5 texels) against acne on slopes, and one texel of depth against acne on flat ground.
    vec3 s = ssh_coord(i, p + ng * (1.5 * texel));
    s.z -= texel / ssh.depthRange[i];
    s.xy = clamp(s.xy, vec2(0.0), vec2(1.0));
    ssh_i = i;
    ssh_s = s;
    ssh_r = max(1.0, ssh.proj2.z * ssh.texelWorld[0] / texel);
    if (ssh.misc.z != 0)
        ssh_tint = i == 0 ? vec3(1.0, 0.45, 0.45) : i == 1 ? vec3(0.45, 1.0, 0.45) : i == 2 ? vec3(0.45, 0.6, 1.0)
                                                                                     : vec3(1.0, 1.0, 0.4);
    return true;
}

float ssh_sun_filter() {
    int i = ssh_i, n = ssh.misc.x;
    if (i < 0)
        return 1.0;
    float vis = i == 0 && ssh.misc.y != 0 ? ssh_pcss(ssh_s) : ssh_pcf(i, ssh_s, ssh_r);
    float start = i > 0 ? ssh.splitFar[i - 1] : 0.0;
    if (i == n - 1)
    {
        float fadeStart = ssh.splitFar[i] - ssh.proj2.w * (ssh.splitFar[i] - start);
        vis = mix(vis, 1.0, smoothstep(fadeStart, ssh.splitFar[i], ssh_z));
    }
    return mix(1.0, vis, ssh.zrange.z);
}

// The sun's visibility for a term: the filter only where the term is not zero.
float ssh_sun_visibility_for(vec3 term) {
    if (!any(notEqual(term, vec3(0.0))))
        return 1.0;
    float vis = ssh_sun_filter();
#ifdef PROBES
    // Render probes (VkProbes.cpp): the visibility and cascade of the pixel's sun term.
    probe_sun = vis;
    probe_cascade = ssh_i;
    probe_flags |= 0x20000000u;
#endif
    return vis;
}
#ifdef SUN_RECORD
// Writes this fragment into the record (the receiver tag's g; per pixel of the world target: view depth as half in
// the high 16 bits, sun visibility and the sun's share of the light in 8 bits each): sun is the sun's term as lit,
// light the whole light it is part of, visAll how much of the sun the shadows leave. The contact shadows read it to
// take only the sun that is left, and compare the depth.
void ssh_record(vec3 sun, vec3 light, float visAll, bool killed) {
    if (ssh.misc.w > 0 && ssh.misc.x > 0 && !killed && ssh_z > 0.0)
    {
        const vec3 kLuma = vec3(0.2126, 0.7152, 0.0722);
        float shareSun = clamp(dot(sun, kLuma) / max(dot(light, kLuma), 1e-4), 0.0, 1.0);
        repl_tag.y = (packHalf2x16(vec2(ssh_z, 0.0)) << 16) | (uint(visAll * 255.0 + 0.5) << 8)
                     | uint(shareSun * 255.0 + 0.5);
    }
}
#endif
#endif
