
// One light: (1 - saturate(distance / radius)) * saturate(dot(n, direction)), in the originals' shape.
float ll_light(vec4 t, vec3 n) {
    float d2 = dot(t.xyz, t.xyz);
    float rs = min(inversesqrt(abs(d2)), FLT_MAX);
    vec3 dir = vec3(rs) * t.xyz;
    float len = min(1.0 / rs, FLT_MAX);
    float att = -clamp(len * min(1.0 / t.w, FLT_MAX), 0.0, 1.0) + c0_def.y;
    return att * clamp(dot(n, dir), 0.0, 1.0);
}

vec4 repl_main() {
#ifdef POINT_SHADOWS
    psh_prepare();
#endif
    vec4 nmap = texture(s1, t0.xy);
    vec4 base = texture(s0, t0.xy);
    vec3 nb = nmap.xyz + c0_def.xxx;
    vec3 n2 = nb + nb;
    vec3 n = n2 * vec3(min(inversesqrt(dot(n2, n2)), FLT_MAX));
#ifdef POINT_SHADOWS
    // Each light's term shadowed by its own row (t2/c2 light slot 0, t3/c3 slot 1, t4/c4 slot 2).
    float l1 = ll_light(t3, n), l0 = ll_light(t2, n), l2 = ll_light(t4, n);
    l1 *= psh_visibility_for(vec3(l1), 1);
    l0 *= psh_visibility_for(vec3(l0), 0);
    l2 *= psh_visibility_for(vec3(l2), 2);
    vec3 light = vec3(l1) * psc.c[3].xyz;
    light = vec3(l0) * psc.c[2].xyz + light;
    light = vec3(l2) * psc.c[4].xyz + light;
#else
    vec3 light = vec3(ll_light(t3, n)) * psc.c[3].xyz;
    light = vec3(ll_light(t2, n)) * psc.c[2].xyz + light;
    light = vec3(ll_light(t4, n)) * psc.c[4].xyz + light;
#endif
    vec3 albedo = base.xyz * t1.xyz;
    vec3 color = light * albedo;
#ifdef POINT_SHADOWS
    color *= psh_tint;
#endif
#ifdef LANDALPHA
    float alpha = dot(psc.c[1], v0) + dot(psc.c[6], v1);
#else
    float alpha = ALPHA;
#endif
    return vec4(color, alpha);
}
