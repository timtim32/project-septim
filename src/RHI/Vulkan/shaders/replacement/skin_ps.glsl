
#ifdef PROJ_SHADOW
#define SHADOW_MAP
#endif
#if defined(LIGHTS) && LIGHTS == 2
#define POINT_LIGHT
#endif
#define AmbientColor psc.c[1]
#define PSLightColor psc.c[2]
#define PointColor psc.c[3]
#define Toggles psc.c[7]

vec3 skn_normalize(vec3 v) {
    return v * vec3(min(inversesqrt(dot(v, v)), FLT_MAX));
}

vec4 repl_main() {
#ifdef SUN_SHADOWS
    ssh_sun_prepare();
#endif
#ifdef POINT_SHADOWS
    psh_prepare();
#endif
    vec3 nb = texture(s1, t0.xy).xyz + vec3(-0.5);
    nb = nb + nb;
    vec3 n = skn_normalize(nb);
    float rimBase = -max(dot(n, skn_normalize(t6.xyz)), 0.0) + 1.0;
    float rim = rimBase * (rimBase * rimBase);
    vec3 sun = PSLightColor.xyz * vec3(max(dot(n, t1.xyz), 0.0)) + (vec3(rim) * PSLightColor.xyz) * vec3(0.5);
#ifdef SUN_SHADOWS
    float sunVis = ssh_sun_visibility_for(sun);
    sun *= sunVis;
#endif
#ifdef POINT_LIGHT
    vec3 point = PointColor.xyz * vec3(max(dot(n, skn_normalize(t2.xyz)), 0.0)) + (vec3(rim) * PointColor.xyz) * vec3(0.5);
    float atten = clamp(-texture(s5, t4.zw).x + (-texture(s5, t4.xy).x + 1.0), 0.0, 1.0);
#ifdef POINT_SHADOWS
    point *= psh_visibility_for(point * vec3(atten), 1);
#endif
#endif
    vec3 ambient = AmbientColor.xyz;
#ifdef SKY_AMBIENT
    ambient = sky_ambient(ambient);
#endif
#ifdef SHADOW_MAP
    vec3 shadow = vec3(texture(s7, t7.zw).x) * (texture(s6, t7.xy).xyz + vec3(-1.0)) + vec3(1.0);
#ifdef POINT_LIGHT
    vec3 light = max((sun * shadow + vec3(atten) * point) + ambient, 0.0);
#else
    vec3 light = max(sun * shadow + ambient, 0.0);
#endif
#elif defined(POINT_LIGHT)
    vec3 light = max((point * vec3(atten) + sun) + ambient, 0.0);
#else
    vec3 light = max(sun + ambient, 0.0);
#endif
    vec4 base = texture(s0, t0.xy);
    vec3 tint = texture(s3, t0.xy).xyz;
    vec3 albedo = vec3(2.0) * (texture(s2, t0.xy).xyz + vec3(-0.5)) + base.xyz;
    albedo = (tint + tint) * albedo;
    albedo = albedo + albedo;
    albedo = Toggles.x <= 0.0 ? albedo : albedo * v0.xyz;
    vec3 lit = light * albedo;
    vec3 color = Toggles.y <= 0.0 ? lit : v1.www * (light * -albedo + v1.xyz) + lit;
#ifdef SUN_SHADOWS
    color *= ssh_tint;
#endif
#ifdef POINT_SHADOWS
    color *= psh_tint;
#endif
#ifdef SUN_RECORD
    float visAll = sunVis;
#ifdef SHADOW_MAP
    visAll *= clamp(dot(shadow, vec3(0.2126, 0.7152, 0.0722)), 0.0, 1.0);
#endif
    ssh_record(sun, light, visAll, false);
#endif
#ifdef SKY_AMBIENT
    sky_mark(base.w * AmbientColor.w, false);
#endif
    return vec4(color, base.w * AmbientColor.w);
}
