layout(set = 0, binding = 2) uniform sampler3D uInjectRead;
layout(set = 0, binding = 4) uniform sampler3D uIntegRead;
layout(set = 0, binding = 9) uniform sampler2D uDepth;
layout(location = 0) out vec4 outColor;
void main() {
    ivec2 p = ivec2(gl_FragCoord.xy);
    vec2 uv = (vec2(p) + 0.5 - vol.depth.zw) * vol.pix.zw;
    float d = texelFetch(uDepth, p, 0).r;
    bool sky = d >= 0.999999;
    if (sky && vol.misc.x <= 0.0) discard;
    float zr = sky ? 1e30 : vol.depth.y / (d - vol.depth.x);
    float z = min(zr, vol.slices.y);
    float n = vol.slices.w;
    vec3 dir = vec3(uv * vol.ray.xy + vol.ray.zw, 1.0);
    float k = log2(max(z, vol.slices.x) / vol.slices.x) / vol.slices.z * n;
    vec4 v = texture(uIntegRead, vec3(uv, clamp((k - 0.5) / n, 0.5 / n, 1.0 - 0.5 / n)));
    if (z <= vol.slices.x) v = vec4(0.0, 0.0, 0.0, 1.0);
    if (sky) {
        float s = vol.misc.x;
        float t = pow(max(v.a, 0.0), s);
        v.rgb *= 1.0 - v.a > 1e-4 ? (1.0 - t) / (1.0 - v.a) : s;
        v.a = t;
        float zf = vol.slices.y, zb = clamp(vol.misc.z / length(dir), zf, 1e6);
        vec3 pa = dir * zf;
        float ha = vol.r2.w + pa.x * vol.r0.z + pa.y * vol.r1.z + pa.z * vol.r2.z;
        float dh = (zb - zf) * (dir.x * vol.r0.z + dir.y * vol.r1.z + dir.z * vol.r2.z);
        float x = max(vol.medium.y * dh, -40.0);
        float g = abs(x) < 1e-4 ? 1.0 - 0.5 * x : (1.0 - exp(-x)) / x;
        float ext = 4.0 * s * vol.medium.x * exp(-clamp(vol.medium.y * ha, -20.0, 80.0));
        float tb = exp(-ext * (zb - zf) * length(dir) * g);
        v.rgb = mix(v.rgb, vol.fog.rgb * (1.0 - v.a), 1.0 - tb) + v.a * (1.0 - tb) * vol.fog.rgb;
        v.a *= tb;
    }
    float f = sky ? 0.0 : clamp((zr * length(dir) - vol.misc.y) / max(vol.misc.z - vol.misc.y, 1.0), 0.0, 1.0);
    vec4 o = vec4((1.0 - f) * v.rgb + f * vol.fog.rgb * (1.0 - v.a), v.a);
    int dbg = int(vol.grid.z);
    if (dbg == 1) outColor = vec4(o.rgb, 0.0);
    else if (dbg == 2) {
        vec4 a = texture(uInjectRead, vec3(uv, (vol.grid.w + 0.5) / n));
        outColor = vec4(a.rgb / max(a.a, 1e-9) * 0.25, 0.0);
    } else outColor = o;
}
