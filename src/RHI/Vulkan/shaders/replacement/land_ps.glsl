
vec4 repl_main() {
#ifdef SUN_SHADOWS
    ssh_sun_prepare();
#endif
    vec4 nmap = texture(s1, t1.xy);
    vec4 base = texture(s0, t0.xy);
    vec3 nb = nmap.xyz + c0_def.xxx;
    vec3 n2 = nb + nb;
    vec3 n = n2 * vec3(min(inversesqrt(dot(n2, n2)), FLT_MAX));
#ifdef LIGHT_UNPACKED
    float ndl = clamp(dot(n, t3.xyz), 0.0, 1.0);
#else
    vec3 lb = t3.xyz + c0_def.xxx;
    vec3 l = lb + lb;
    float ndl = clamp(dot(n, l), 0.0, 1.0);
#endif
    vec3 sun = vec3(ndl) * psc.c[2].xyz;
#ifdef SUN_SHADOWS
    float sunVis = ssh_sun_visibility_for(sun);
    sun *= sunVis;
#endif
#ifdef PROJ_SHADOW
    vec4 smask = texture(s3, vec2(t4.z, t4.w));
    vec4 smap = texture(s2, t4.xy);
    vec3 shadow = smask.xxx * (smap.xyz + c0_def.yyy) + c0_def.zzz;
    sun = sun * shadow;
#endif
    vec3 ambientBase = psc.c[1].xyz;
#ifdef SKY_AMBIENT
    ambientBase = sky_ambient(ambientBase);
#endif
    vec3 light = sun + ambientBase;
    vec3 albedo = base.xyz * t2.xyz;
    vec3 color = light * albedo;
#ifdef LANDLO
    vec4 noise = texture(s2, t0.xy * c0_def.yy);
    float lo = noise.x * c0_def.z + c0_def.z;
    color = color * vec3(lo);
    float alpha = t2.w;
#elif defined(LANDALPHA)
    float alpha = dot(psc.c[3], v0) + dot(psc.c[4], v1);
#else
    float alpha = ALPHA;
#endif
#ifdef SUN_SHADOWS
    color *= ssh_tint;
#endif
#ifdef SUN_RECORD
    float visAll = sunVis;
#ifdef PROJ_SHADOW
    visAll *= clamp(dot(shadow, vec3(0.2126, 0.7152, 0.0722)), 0.0, 1.0);
#endif
    ssh_record(sun, light, visAll, false);
#endif
#ifdef SKY_AMBIENT
    sky_mark(alpha, false);
#endif
    return vec4(color, alpha);
}
