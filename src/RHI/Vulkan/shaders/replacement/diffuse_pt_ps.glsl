
vec3 dpt_normalize(vec3 v) {
    return v * vec3(min(inversesqrt(dot(v, v)), FLT_MAX));
}
float dpt_atten(vec4 t) {
    return clamp(-texture(s3, t.zw).x + (-texture(s3, t.xy).x + c0_def.y), 0.0, 1.0);
}

vec4 repl_main() {
#ifdef POINT_SHADOWS
    psh_prepare();
#endif
    vec4 nmap = texture(s0, t0.xy);
    vec3 nb = nmap.xyz + c0_def.xxx;
    nb = nb + nb;
    vec3 n = dpt_normalize(nb);
    vec3 p1 = vec3(dpt_atten(t5)) * (vec3(clamp(dot(n, dpt_normalize(t2.xyz)), 0.0, 1.0)) * psc.c[3].xyz);
    vec3 d0 = vec3(clamp(dot(n, dpt_normalize(t1.xyz)), 0.0, 1.0)) * psc.c[2].xyz;
#if LIGHTS == 3
    vec3 d2 = vec3(clamp(dot(n, dpt_normalize(t3.xyz)), 0.0, 1.0)) * psc.c[4].xyz;
#endif
#ifdef POINT_SHADOWS
    vec3 p0 = d0 * vec3(dpt_atten(t4));
    p0 *= psh_visibility_for(p0, 0);
    p1 *= psh_visibility_for(p1, 1);
    vec3 light = p0 + p1;
#if LIGHTS == 3
    vec3 p2 = d2 * vec3(dpt_atten(t6));
    p2 *= psh_visibility_for(p2, 2);
    light = p2 + light;
#endif
    light *= psh_tint;
#else
    vec3 light = d0 * vec3(dpt_atten(t4)) + p1;
#if LIGHTS == 3
    light = d2 * vec3(dpt_atten(t6)) + light;
#endif
#endif
    return vec4(light, c0_def.y);
}
