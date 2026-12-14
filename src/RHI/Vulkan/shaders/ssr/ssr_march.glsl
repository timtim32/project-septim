vec2 ToPyr(vec3 p) {
    vec2 ndc = p.xy * pc.proj.xy / p.z + pc.proj.zw;
    return (pc.view.xy + vec2(ndc.x * 0.5 + 0.5, 0.5 - ndc.y * 0.5) * pc.view.zw) * 0.5;
}
void main() {
    ivec2 h = ivec2(gl_FragCoord.xy);
    ivec2 f = ivec2(pc.view.xy) + h * 2;
    outColor = vec4(0.0);
    float fFar = pc.proj2.z, fNear = pc.proj2.w;
    vec3 D = ViewPos(vec2(f) + 0.5, 1.0);
    float fDown = dot(D, pc.up.xyz);
    if (fDown >= -1e-6) return;
    float zP = pc.up.w / fDown;
    if (zP <= fNear || zP >= fFar * 0.999) return;
    float d = texelFetch(uDepth, f, 0).r;
    if (d < 1.0 && pc.proj2.y / (d - pc.proj2.x) < zP * 0.999) return;
    if (pc.misc.w > 0.5 && pc.misc.w < 1.5) { outColor = vec4(0.0, 1.0, 1.0, 1.0); return; }
    vec3 P = D * zP;
    vec3 R = reflect(normalize(P), pc.up.xyz);
    float L = fFar;
    if (R.z > 1e-4) L = min(L, (fFar * 0.999 - P.z) / R.z);
    if (R.z < -1e-4) L = min(L, (P.z - fNear * 2.0) / -R.z);
    if (L <= 0.0) return;
    vec3 Q = P + R * L;
    vec2 s0 = (vec2(f) + 0.5) * 0.5, s1 = ToPyr(Q);
    vec2 dS = s1 - s0;
    float fLen = max(abs(dS.x), abs(dS.y));
    if (fLen < 1.0) return;
    vec2 dir = vec2(dS.x >= 0.0 ? 1.0 : -1.0, dS.y >= 0.0 ? 1.0 : -1.0);
    vec2 invD = dir / max(abs(dS), vec2(1e-6));
    vec2 lo = pc.view.xy * 0.5, hi = (pc.view.xy + pc.view.zw) * 0.5;
    vec2 tEdge = (mix(lo, hi, step(0.0, dS)) - s0) * invD;
    float tMax = min(1.0, min(tEdge.x, tEdge.y));
    float k0 = 1.0 / P.z, k1 = 1.0 / Q.z, invFar = 1.0 / fFar;
    int iLevel = 0, iTop = int(pc.misc.y), iIters = int(pc.misc.x);
    float t = 1.0 / fLen;
    bool bHit = false;
    float tHit = 0.0;
    int i = 0;
    for (; i < iIters && t < tMax; i++) {
        vec2 s = s0 + dS * t;
        float fCell = exp2(float(iLevel));
        ivec2 lvl = textureSize(uPyr, iLevel);
        vec2 c = min(floor((s + dir * 1e-3) / fCell), vec2(lvl - 1));
        vec2 tb = ((c + step(0.0, dS)) * fCell - s0) * invD;
        float tExit = clamp(min(tb.x, tb.y), t + 1e-6, tMax);
        float zA = invFar / mix(k0, k1, t), zB = invFar / mix(k0, k1, tExit);
        float zNear = min(zA, zB), zFar = max(zA, zB);
        float zMin = texelFetch(uPyr, ivec2(c), iLevel).r;
        if (zFar < zMin) {
            t = tExit;
            iLevel = min(iLevel + 1, iTop);
        } else if (iLevel > 0) {
            iLevel--;
        } else {
            float zSurf = 2.0;
            ivec2 q = ivec2(c) * 2, qMax = textureSize(uDepth, 0) - 1;
            for (int k = 0; k < 4; k++) {
                float dk = texelFetch(uDepth, min(q + ivec2(k & 1, k >> 1), qMax), 0).r;
                if (dk < 1.0) zSurf = min(zSurf, pc.proj2.y / (dk - pc.proj2.x) * invFar);
            }
            if (zSurf < 0.9999 && zFar >= zSurf && zNear <= zSurf * (1.0 + pc.misc.z) + 1e-5) {
                tHit = clamp((1.0 / (zSurf * fFar) - k0) / (k1 - k0), t, tExit);
                bHit = true;
                break;
            }
            t = tExit;
        }
    }
    if (pc.misc.w > 2.5) { outColor = vec4(float(i) / float(iIters), t / tMax, bHit ? 1.0 : 0.0, 1.0); return; }
    if (!bHit) return;
    vec2 full = (s0 + dS * tHit) * 2.0;
    vec2 uvv = (full - pc.view.xy) / pc.view.zw;
    vec2 e = min(uvv, 1.0 - uvv) * vec2(pc.view.z / pc.view.w, 1.0);
    float fEdge = smoothstep(0.0, 0.1, min(e.x, e.y));
    float fBack = smoothstep(-0.15, 0.1, R.z);
    float a = fEdge * fBack;
    vec3 col = texture(uTex, full / pc.size.xy).rgb;
    outColor = vec4(col * a, a);
}
