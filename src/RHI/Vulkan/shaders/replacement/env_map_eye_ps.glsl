
vec4 repl_main() {
#ifdef SUN_SHADOWS
    ssh_sun_prepare();
#endif
    vec3 nb = t1.xyz + vec3(-0.5);
    nb = nb + nb;
    vec3 e = t2.xyz * vec3(min(inversesqrt(dot(t2.xyz, t2.xyz)), FLT_MAX));
    float ne = dot(nb, e);
    float nn = dot(nb, nb);
    float ne2 = ne + ne;
    vec3 r = vec3(ne2) * nb + -(e * vec3(nn));
    vec3 env = texture(s1, r).xyz * vec3(texture(s0, t0.xy).w);
    env = env * psc.c[1].www;
    env = psc.c[7].x <= 0.0 ? env : env * v0.xyz;
    env = env * psc.c[2].xyz;
#ifdef SUN_SHADOWS
    env *= ssh_sun_visibility_for(env);
#endif
    env = env * t1.www;
    env = env * vec3(3.0);
#ifdef SUN_SHADOWS
    env *= ssh_tint;
#endif
    return vec4(env, 1.0);
}
