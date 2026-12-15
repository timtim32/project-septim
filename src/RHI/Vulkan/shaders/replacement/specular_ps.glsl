
vec3 spc_normalize(vec3 v) {
    return v * vec3(min(inversesqrt(dot(v, v)), FLT_MAX));
}

vec4 repl_main() {
#ifdef SUN_SHADOWS
    ssh_sun_prepare();
#endif
#ifdef POINT_SHADOWS
    psh_prepare();
#endif
#ifdef PARALLAX
    float height = texture(s1, t0.xy).w;
    vec2 offset = vec2(min(inversesqrt(abs(dot(t7.xyz, t7.xyz))), FLT_MAX)) * t7.xy;
    vec2 uv = offset * vec2(height * 0.04 + -0.02) + t0.xy;
#else
    vec2 uv = t0.xy;
#endif
    vec4 nmap = texture(s0, uv);
    vec3 nb = nmap.xyz + vec3(-0.5);
    nb = nb + nb;
    vec3 n = spc_normalize(nb);
#ifdef HAIR
    vec2 a = n.xy * 0.5;
    float aw = n.z * 0.5 + 1.0;
    vec3 b = n * 0.5 + vec3(-0.0, -0.0, 1.0);
    float d = a.x * b.x;
    d = a.y * b.y + d;
    d = aw * b.z + d;
    vec3 t = b * vec3(min(inversesqrt(abs(d)), FLT_MAX));
    float th = dot(t, spc_normalize(t3.xyz));
    vec3 l = spc_normalize(t1.xyz);
    float gloss = nmap.w * 0.7;
    float x = clamp(abs(-th + dot(t, l)), 0.0, 1.0);
    float spec = gloss * d3d_pow(-x + 1.0, 30.0);
#else
    float spec = nmap.w * d3d_pow(clamp(dot(n, spc_normalize(t3.xyz)), 0.0, 1.0), psc.c[7].z);
    vec3 l = spc_normalize(t1.xyz);
#endif
    float ndl = dot(n, l);
    float edge = spec * max(ndl + 0.5, -0.0);
    float sel = (-ndl + 0.2 >= 0.0) ? edge : spec;
    vec3 term = vec3(sel) * psc.c[2].xyz;
#if defined(POINT) && defined(POINT_SHADOWS)
    term *= psh_visibility_for(term, 0);
#elif !defined(POINT) && defined(SUN_SHADOWS)
    term *= ssh_sun_visibility_for(term);
#endif
#ifdef PROJ_SHADOW
    vec3 shadow = vec3(texture(s5, t6.zw).x) * (texture(s4, t6.xy).xyz + vec3(-1.0)) + vec3(1.0);
    term = term * shadow;
#endif
#ifdef POINT
    float atten = clamp(-texture(s3, t5.zw).x + (-texture(s3, t5.xy).x + 1.0), 0.0, 1.0);
    term = term * vec3(atten);
#endif
    vec4 color = vec4(clamp(term, 0.0, 1.0), dot(term, vec3(1.0)));
#if defined(SUN_SHADOWS) && !defined(POINT)
    color.rgb *= ssh_tint;
#endif
#if defined(POINT_SHADOWS) && defined(POINT)
    color.rgb *= psh_tint;
#endif
    return color;
}
