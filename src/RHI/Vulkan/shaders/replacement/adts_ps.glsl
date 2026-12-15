
#ifdef PROJ_SHADOW
#define SHADOW_MAP
#endif
#ifdef SI
#define GLOW
#endif
#if defined(LIGHTS) && LIGHTS == 2
#define POINT_LIGHT
#endif
#ifdef STBB
#define SUN_SCALE 0.85
#endif
#ifdef LODLANDCLIP
#define FADE_NOISE
#endif
#define AmbientColor psc.c[1]
#define PSLightColor psc.c[2]
#define PointColor psc.c[3]
#define EmittanceColor psc.c[6]
#define Toggles psc.c[7]

vec3 sls_normalize(vec3 v) {
    return v * min(inversesqrt(dot(v, v)), 3.402823466e+38);
}

// p * q, fogged in the shader when Toggles.y > 0 in the originals' shape: w * (fog - p * q) + p * q.
vec3 sls_fog(vec3 p, vec3 q) {
    vec3 lit = p * q;
    vec3 fogged = v1.w * (p * -q + v1.rgb) + lit;
    return Toggles.y > 0.0 ? fogged : lit;
}

// PARALLAX (PAR2000-2011, PAR2026-2029): the base and normal maps are read at the coordinates shifted by the height in
// the base map's alpha along the view vector t6; the glow map stays at t0.
#ifdef PARALLAX
vec2 sls_uv() {
    float height = texture(s0, t0.xy).w;
    vec2 offset = vec2(min(inversesqrt(abs(dot(t6.xyz, t6.xyz))), 3.402823466e+38)) * t6.xy;
    return offset * vec2(height * 0.04 + -0.02) + t0.xy;
}
// The base map's alpha is the height there, so the output alpha is the material's alone.
float sls_alpha(vec4 base) {
    return AmbientColor.a;
}
#else
vec2 sls_uv() {
    return t0.xy;
}
float sls_alpha(vec4 base) {
    return base.a * AmbientColor.a;
}
#endif

#ifdef HAIR
vec3 sls_hair_albedo(vec3 base) {
    vec4 layer = texture(s4, t0.xy);
    vec3 tint = v0.yyy * (vec3(-0.5) + EmittanceColor.rgb) + vec3(0.5);
    return (tint + tint) * mix(base, layer.rgb, layer.www);
}

#ifdef SPECULAR
// The hair's highlight: along the strand t (the normal bent toward +z), from the angle between the light and the half
// vector around it.
float sls_hair_spec(vec3 n, vec3 h, float gloss) {
    vec2 a = n.xy * 0.5;
    float aw = n.z * 0.5 + 1.0;
    vec3 b = n * 0.5 + vec3(-0.0, -0.0, 1.0);
    float d = a.x * b.x;
    d = a.y * b.y + d;
    d = aw * b.z + d;
    vec3 t = b * min(inversesqrt(abs(d)), 3.402823466e+38);
    float th = dot(t, h);
    float x = clamp(abs(-th + dot(t, t1.xyz)), 0.0, 1.0);
    return (gloss * 0.7) * d3d_pow(-x + 1.0, 30.0);
}
#endif
#endif

#if defined(SPECULAR) && defined(POINT_LIGHT)
// SPECULAR LIGHTS=2 (SLS2021, SLS2022 with SI): t3 and t4 the sun's and the point light's half vectors, t5 the
// attenuation map coordinates.
vec4 repl_main() {
    vec2 uv = sls_uv();
#ifdef SUN_SHADOWS
    ssh_sun_prepare();
#endif
#ifdef POINT_SHADOWS
    psh_prepare();
#endif
    vec4 nmap = texture(s1, uv);
    vec3 hp = sls_normalize(t4.xyz);
    vec3 nb = nmap.xyz + vec3(-0.5);
    nb = nb + nb;
    vec3 n = sls_normalize(nb);
    float specP = nmap.w * d3d_pow(clamp(dot(n, hp), 0.0, 1.0), Toggles.z);
    vec3 lp = sls_normalize(t2.xyz);
    float ndlP = dot(n, lp);
    float edgeP = specP * max(ndlP + 0.5, 0.0);
    float sP = (-ndlP + 0.2 >= 0.0) ? edgeP : specP;
    vec3 specPoint = vec3(sP) * PointColor.xyz;
    float atten = clamp(-texture(s5, t5.zw).x + (-texture(s5, t5.xy).x + 1.0), 0.0, 1.0);
    vec4 base = texture(s0, uv);
    vec3 hs = sls_normalize(t3.xyz);
    float specS = nmap.w * d3d_pow(clamp(dot(n, hs), 0.0, 1.0), Toggles.z);
    float ndlS = dot(n, t1.xyz);
    float edgeS = specS * max(ndlS + 0.5, 0.0);
    float sS = (-ndlS + 0.2 >= 0.0) ? edgeS : specS;
    vec3 pointSpec = clamp(specPoint * vec3(atten), 0.0, 1.0);
    vec3 sunSpec = clamp(vec3(sS) * PSLightColor.xyz, 0.0, 1.0);
    vec3 albedo = Toggles.x <= 0.0 ? base.xyz : base.xyz * v0.xyz;
    vec3 point = vec3(clamp(ndlP, 0.0, 1.0)) * PointColor.xyz;
    point = vec3(atten) * point;
    vec3 sun = PSLightColor.xyz * vec3(clamp(ndlS, 0.0, 1.0));
#ifdef SUN_SHADOWS
    float sunVis = ssh_sun_visibility_for(sun + sunSpec);
    sun *= sunVis;
    sunSpec *= sunVis;
#endif
#ifdef POINT_SHADOWS
    float pointVis = psh_visibility_for(point + pointSpec, 1);
    point *= pointVis;
    pointSpec *= pointVis;
#endif
    vec3 specular = pointSpec + sunSpec;
    vec3 ambientBase = AmbientColor.xyz;
#ifdef SKY_AMBIENT
    ambientBase = sky_ambient(ambientBase);
#endif
#ifdef GLOW
    vec3 ambient = EmittanceColor.xyz * texture(s4, t0.xy).xyz + ambientBase;
#else
    vec3 ambient = ambientBase;
#endif
    vec3 light = max((sun + point) + ambient, 0.0);
    vec3 lit = light * albedo + specular;
    vec3 color = Toggles.y <= 0.0 ? lit : mix(lit, v1.xyz, v1.www);
#ifdef SUN_SHADOWS
    color *= ssh_tint;
#endif
#ifdef POINT_SHADOWS
    color *= psh_tint;
#endif
#ifdef SUN_RECORD
    ssh_record(sun, light, sunVis, false);
#endif
#ifdef SKY_AMBIENT
    sky_mark(sls_alpha(base), false);
#endif
    return vec4(color, sls_alpha(base));
}
#else
vec4 repl_main() {
    vec2 uv = sls_uv();
#ifdef SUN_SHADOWS
    ssh_sun_prepare();
#endif
#ifdef POINT_SHADOWS
    psh_prepare();
#endif
#ifdef FADE_NOISE
#ifndef SHADOW_MAP
    if (-(t7.x + -0.1) < 0.0) d3d_killed = true;
#endif
    float noise = texture(s6, t0.xy * 20.0).x;
#endif
    vec4 nmap = texture(s1, uv);
    vec4 base = texture(s0, uv);
    vec3 n = sls_normalize(nmap.xyz * 2.0 - 1.0);
#ifdef SPECULAR
    float ndl = dot(n, t1.xyz);
#ifdef HAIR
    float spec = sls_hair_spec(n, sls_normalize(t3.xyz), nmap.a);
#else
    float spec = nmap.a * d3d_pow(clamp(dot(n, sls_normalize(t3.xyz)), 0.0, 1.0), Toggles.z);
#endif
    float edge = spec * max(ndl + 0.5, -0.0);
    vec3 specular = clamp((-ndl + 0.2 >= 0.0 ? edge : spec) * PSLightColor.rgb, 0.0, 1.0);
    vec3 sun = clamp(ndl, 0.0, 1.0) * PSLightColor.rgb;
#else
    vec3 sun = PSLightColor.rgb * clamp(dot(n, t1.xyz), 0.0, 1.0);
#endif
#ifdef SUN_SCALE
    sun *= SUN_SCALE;
#endif
#ifdef SUN_SHADOWS
#ifdef SPECULAR
    float sunVis = ssh_sun_visibility_for(sun + specular);
    specular *= sunVis;
#else
    float sunVis = ssh_sun_visibility_for(sun);
#endif
    sun *= sunVis;
#endif
#ifdef SHADOW_MAP
    vec3 shadow = texture(s7, t7.zw).x * (texture(s6, t7.xy).rgb - 1.0) + 1.0;
    sun *= shadow;
#ifdef SPECULAR
    specular *= shadow;
#endif
#endif
    vec3 ambientBase = AmbientColor.rgb;
#ifdef SKY_AMBIENT
    ambientBase = sky_ambient(ambientBase);
#endif
#ifdef GLOW
    vec3 ambient = EmittanceColor.rgb * texture(s4, t0.xy).rgb + ambientBase;
#else
    vec3 ambient = ambientBase;
#endif
#ifdef POINT_LIGHT
    float atten = clamp(-texture(s5, t4.zw).x + (-texture(s5, t4.xy).x + 1.0), 0.0, 1.0);
    vec3 point = atten * (clamp(dot(n, sls_normalize(t2.xyz)), 0.0, 1.0) * PointColor.rgb);
#ifdef POINT_SHADOWS
    point *= psh_visibility_for(point, 1);
#endif
    vec3 light = max((sun + point) + ambient, 0.0);
#elif defined(SPECULAR)
    vec3 light = max(sun + ambient, -0.0);
#else
    vec3 light = max(sun + ambient, 0.0);
#endif
#if defined(HAIR)
    vec3 albedo = sls_hair_albedo(base.rgb);
#elif !defined(FADE_NOISE)
    vec3 albedo = Toggles.x > 0.0 ? base.rgb * v0.rgb : base.rgb;
#endif
#if defined(SPECULAR)
    vec3 lit = light * albedo + specular;
    vec3 color = Toggles.y > 0.0 ? mix(lit, v1.rgb, v1.www) : lit;
#elif defined(FADE_NOISE)
    vec3 color = sls_fog(base.rgb * light, vec3(noise * 0.5 + 0.5));
#else
    vec3 color = sls_fog(light, albedo);
#endif
#ifdef SUN_SHADOWS
    color *= ssh_tint;
#endif
#ifdef POINT_SHADOWS
    color *= psh_tint;
#endif
#ifdef SUN_RECORD
#if defined(FADE_NOISE) && !defined(SHADOW_MAP)
    bool sshKilled = d3d_killed;
#else
    bool sshKilled = false;
#endif
    float visAll = sunVis;
#ifdef SHADOW_MAP
    visAll *= clamp(dot(shadow, vec3(0.2126, 0.7152, 0.0722)), 0.0, 1.0);
#endif
    ssh_record(sun, light, visAll, sshKilled);
#endif
#ifdef SKY_AMBIENT
#if defined(FADE_NOISE) && !defined(SHADOW_MAP)
    sky_mark(sls_alpha(base), d3d_killed);
#else
    sky_mark(sls_alpha(base), false);
#endif
#endif
    return vec4(color, sls_alpha(base));
}
#endif
