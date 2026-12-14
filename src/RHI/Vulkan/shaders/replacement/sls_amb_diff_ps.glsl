
vec3 sls_normalize(vec3 v) {
    return v * vec3(min(inversesqrt(dot(v, v)), FLT_MAX));
}

vec4 repl_main() {
#ifdef SUN_SHADOWS
    ssh_sun_prepare();
#endif
#ifdef POINT_SHADOWS
    psh_prepare();
#endif
    float atten1 = clamp(-texture(s4, t4.zw).x + (-texture(s4, t4.xy).x + c0_def.y), 0.0, 1.0);
    vec4 nmap = texture(s1, t0.xy);
    float atten2 = clamp(-texture(s4, t5.zw).x + (-texture(s4, t5.xy).x + c0_def.y), 0.0, 1.0);
    vec4 base = texture(s0, t0.xy);
    vec3 l1 = sls_normalize(t2.xyz);
    vec3 nb = nmap.xyz + c0_def.xxx;
    nb = nb + nb;
    vec3 n = sls_normalize(nb);
    vec3 point1 = vec3(clamp(dot(n, l1), 0.0, 1.0)) * psc.c[3].xyz;
    point1 = vec3(atten1) * point1;
    vec3 sun = psc.c[2].xyz * vec3(clamp(dot(n, t1.xyz), 0.0, 1.0));
    vec3 l2 = sls_normalize(t3.xyz);
    vec3 point2 = vec3(clamp(dot(n, l2), 0.0, 1.0)) * psc.c[4].xyz;
    point2 = point2 * vec3(atten2);
#ifdef SUN_SHADOWS
    float sunVis = ssh_sun_visibility_for(sun);
    sun *= sunVis;
#endif
#ifdef POINT_SHADOWS
    point1 *= psh_visibility_for(point1, 1);
    point2 *= psh_visibility_for(point2, 2);
#endif
    vec3 ambientBase = psc.c[1].xyz;
#ifdef SKY_AMBIENT
    ambientBase = sky_ambient(ambientBase);
#endif
    vec3 light = (point2 + (sun + point1)) + ambientBase;
#ifdef SUN_SHADOWS
    light *= ssh_tint;
#endif
#ifdef POINT_SHADOWS
    light *= psh_tint;
#endif
#ifdef SUN_RECORD
    ssh_record(sun, light, sunVis, false);
#endif
#ifdef SKY_AMBIENT
    sky_mark(base.w, false);
#endif
    return vec4(light, base.w);
}
