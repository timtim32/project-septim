const float PI = 3.14159265, HALF_PI = 1.57079633;
float FastAcos(float x) {
    float a = abs(x), r = (-0.156583 * a + HALF_PI) * sqrt(1.0 - a);
    return x >= 0.0 ? r : PI - r;
}
float Bayer(ivec2 p) {
    const int b[16] = int[16](0, 8, 2, 10, 12, 4, 14, 6, 3, 11, 1, 9, 15, 7, 13, 5);
    return (float(b[(p.y & 3) * 4 + (p.x & 3)]) + 0.5) / 16.0;
}
vec3 SamplePos(ivec2 q, int m, bool bNear) {
    float z = bNear ? ViewZ(texelFetch(uDepth, q * 2, 0).r)
                    : (m == 0 ? texelFetch(uLinear, q, 0).r : texelFetch(uMinMax, q >> m, m).r) * pc.proj2.z;
    return ViewPosAt(vec2(q * 2) + 0.5, z);
}
void main() {
    ivec2 o = ivec2(gl_GlobalInvocationID.xy), lo, hi, loH, hiH;
    if (any(greaterThanEqual(o, ivec2(pc.misc.zw)))) return;
    Bounds(lo, hi, loH, hiH);
    ivec2 s = o * 2;
    float lin = texelFetch(uLinear, o, 0).r;
    float d = texelFetch(uDepth, min(s, hi), 0).r;
    if (any(lessThan(s, lo)) || any(greaterThan(s, hi)) || d >= 0.999999) {
        imageStore(uDst, o, vec4(1.0, lin, 0.0, 0.0));
        return;
    }
    float z = ViewZ(d);
    if (z <= 0.0 || z >= pc.prm.w) { imageStore(uDst, o, vec4(1.0, lin, 0.0, 0.0)); return; }
    vec3 P = ViewPosAt(vec2(s) + 0.5, z);
    vec3 pr = ViewPos(min(s + ivec2(1, 0), hi)), pl = ViewPos(max(s - ivec2(1, 0), lo));
    vec3 pd = ViewPos(min(s + ivec2(0, 1), hi)), pu = ViewPos(max(s - ivec2(0, 1), lo));
    vec3 dx = abs(pr.z - P.z) < abs(P.z - pl.z) ? pr - P : P - pl;
    vec3 dy = abs(pd.z - P.z) < abs(P.z - pu.z) ? pd - P : P - pu;
    vec3 N = normalize(cross(dx, dy));
    if (dot(N, P) > 0.0) N = -N;
    vec3 V = normalize(-P);
    float pix = 4.0 * z / (pc.proj.x * pc.vp.z);
    float radius = pc.prm.x, rPix = min(radius / pix, pc.misc2.x);
    if (rPix < 1.3) { imageStore(uDst, o, vec4(1.0, lin, 0.0, 0.0)); return; }
    float fRange = 0.615 * radius, fMul = -1.0 / fRange, fAdd = radius * (1.0 - 0.615) / fRange + 1.0;
    int slices = int(pc.misc.x), steps = clamp(int(ceil(rPix / 6.0)), 2, int(pc.misc.y));
    int lastMip = int(pc.proj2.w);
    float noiseSlice = Bayer(o), noiseSample = Bayer(o.yx + ivec2(1, 2)), minS = 1.3 / rPix;
    float vis = 0.0, da = PI / float(slices);
    vec2 cs = vec2(cos(noiseSlice * da), sin(noiseSlice * da)), rot = vec2(cos(da), sin(da));
    for (int sl = 0; sl < slices; sl++) {
        vec2 omega = vec2(cs.x, -cs.y);
        vec3 dirV = vec3(cs, 0.0);
        cs = vec2(cs.x * rot.x - cs.y * rot.y, cs.x * rot.y + cs.y * rot.x);
        vec3 ortho = dirV - dot(dirV, V) * V;
        vec3 axis = normalize(cross(ortho, V));
        vec3 pN = N - axis * dot(N, axis);
        float pNLen = length(pN);
        float cosN = clamp(dot(pN, V) / max(pNLen, 1e-4), 0.0, 1.0);
        float n = sign(dot(ortho, pN)) * FastAcos(cosN);
        float sinN = sin(n), low0 = -sinN, low1 = sinN;
        float hc0 = low0, hc1 = low1;
        for (int st = 0; st < steps; st++) {
            float t = (float(st) + fract(noiseSample + float(sl + st * steps) * 0.6180339887)) / float(steps);
            vec2 off = (t * t + minS) * rPix * omega;
            float len = length(off);
            int m = clamp(int(log2(len) - 2.3), 0, lastMip);
            ivec2 io = ivec2(round(off));
            bool bNear = len < 4.0;
            vec3 d0 = SamplePos(clamp(o + io, loH, hiH), m, bNear) - P;
            vec3 d1 = SamplePos(clamp(o - io, loH, hiH), m, bNear) - P;
            float q0 = dot(d0, d0) + 1e-8, q1 = dot(d1, d1) + 1e-8;
            float i0 = inversesqrt(q0), i1 = inversesqrt(q1), l0 = q0 * i0, l1 = q1 * i1;
            float c0 = dot(d0, V) * i0, c1 = dot(d1, V) * i1;
            hc0 = max(hc0, mix(low0, c0, clamp(l0 * fMul + fAdd, 0.0, 1.0)));
            hc1 = max(hc1, mix(low1, c1, clamp(l1 * fMul + fAdd, 0.0, 1.0)));
        }
        pNLen = mix(pNLen, 1.0, 0.05);
        float h0 = -FastAcos(hc1), h1 = FastAcos(hc0);
        h0 = n + clamp(h0 - n, -HALF_PI, HALF_PI);
        h1 = n + clamp(h1 - n, -HALF_PI, HALF_PI);
        float arc0 = cosN + 2.0 * h0 * sinN - cos(2.0 * h0 - n);
        float arc1 = cosN + 2.0 * h1 * sinN - cos(2.0 * h1 - n);
        vis += pNLen * 0.25 * (arc0 + arc1);
    }
    vis = max(pow(clamp(vis / float(slices), 0.0, 1.0), pc.prm.y), 0.03);
    imageStore(uDst, o, vec4(mix(vis, 1.0, smoothstep(pc.prm.z, pc.prm.w, z)), lin, 0.0, 0.0));
}
