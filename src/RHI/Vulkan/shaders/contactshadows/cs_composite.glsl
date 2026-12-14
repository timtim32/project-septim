layout(location = 0) out vec4 outColor;
layout(set = 0, binding = 3) uniform usampler2D uRec;
float ViewZ(float d) { return pc.proj.y / (d - pc.proj.x); }
vec3 ViewPos(ivec2 p) {
    float z = ViewZ(texelFetch(uDepth, p, 0).r);
    return vec3(z * ((vec2(p) + 0.5) * pc.view.xy + pc.view.zw), z);
}
void main() {
    ivec2 p = ivec2(gl_FragCoord.xy), lo = pc.bounds.xy, hi = pc.bounds.zw;
    float d = texelFetch(uDepth, p, 0).r, m = 1.0;
    if (d < 0.999999) {
        float z0 = ViewZ(d), s = 0.0, ws = 0.0;
        for (int y = -1; y <= 1; y++)
            for (int x = -1; x <= 1; x++) {
                ivec2 q = clamp(p + ivec2(x, y), lo, hi);
                float w = max(0.0, 1.0 - abs(ViewZ(texelFetch(uDepth, q, 0).r) - z0) / (0.02 * z0));
                s += texelFetch(uShadow, q, 0).r * w;
                ws += w;
            }
        s /= max(ws, 1e-4);
        if (s < 1.0) {
            vec3 P = ViewPos(p);
            vec3 pr = ViewPos(min(p + ivec2(1, 0), hi)), pl = ViewPos(max(p - ivec2(1, 0), lo));
            vec3 pd = ViewPos(min(p + ivec2(0, 1), hi)), pu = ViewPos(max(p - ivec2(0, 1), lo));
            vec3 dx = abs(pr.z - P.z) < abs(P.z - pl.z) ? pr - P : P - pl;
            vec3 dy = abs(pd.z - P.z) < abs(P.z - pu.z) ? pd - P : P - pu;
            vec3 N = normalize(cross(dx, dy));
            if (dot(N, P) > 0.0) N = -N;
            float facing = smoothstep(0.1, 0.35, dot(N, pc.sun.xyz));
            m = 1.0 - pc.prm.w * facing * (1.0 - s);
            uint stride = floatBitsToUint(pc.proj.w);
            if (stride > 0u) {
                uint r = texelFetch(uRec, p, 0).g;
                float zr = unpackHalf2x16(r >> 16).x;
                if (r != 0xFFFFFFFFu && abs(zr - z0) <= 0.004 * z0) {
                    float vis = float((r >> 8) & 255u) / 255.0, share = float(r & 255u) / 255.0;
                    m = 1.0 - pc.proj.z * share * max(0.0, 1.0 - s / max(vis, 1e-3));
                }
            }
        }
    }
    outColor = vec4(m, m, m, 1.0);
}
