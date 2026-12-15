#define WAVE_SIZE 64
#define FADE_OUT_SAMPLES 8
#define READ_COUNT (SAMPLE_COUNT / WAVE_SIZE + 2)
layout(local_size_x = WAVE_SIZE) in;
layout(set = 0, binding = 1, CS_FORMAT) uniform writeonly image2D uDst;
shared float sDepth[READ_COUNT * WAVE_SIZE];
void Extents(ivec3 gid, int tid, out vec2 delta, out vec2 pixel, out float dist, out bool xMajor) {
    ivec2 xy = gid.yz * WAVE_SIZE + pc.wave.xy;
    vec2 lightXY = floor(pc.light.xy) + 0.5;
    vec2 lightFrac = pc.light.xy - lightXY;
    bool reverse = pc.light.w > 0.0;
    ivec2 sxy = sign(xy);
    bool horizontal = abs(xy.x + sxy.y) < abs(xy.y - sxy.x);
    ivec2 axis = ivec2(horizontal ? sxy.y : 0, horizontal ? 0 : -sxy.x);
    xy = axis * gid.x + xy;
    vec2 xyf = vec2(xy);
    xMajor = abs(xyf.x) > abs(xyf.y);
    float major = xMajor ? xyf.x : xyf.y;
    float majorStart = abs(major), majorEnd = abs(major) - float(WAVE_SIZE);
    float maFrac = xMajor ? lightFrac.x : lightFrac.y;
    maFrac = major > 0.0 ? -maFrac : maFrac;
    vec2 startXY = xyf + lightXY;
    vec2 endXY = mix(pc.light.xy, startXY, (majorEnd + maFrac) / (majorStart + maFrac));
    delta = startXY - endXY;
    float step = float(tid ^ (reverse ? 0 : (WAVE_SIZE - 1)));
    pixel = mix(startXY, endXY, step / float(WAVE_SIZE));
    dist = majorStart - step + maFrac;
}
void main() {
    int tid = int(gl_LocalInvocationID.x);
    vec2 delta, pixel;
    float dist;
    bool xMajor;
    Extents(ivec3(gl_WorkGroupID), tid, delta, pixel, dist, xMajor);
    float sampling[READ_COUNT], shadowing[READ_COUNT], thick[READ_COUNT], sdist[READ_COUNT];
    float dir = -pc.light.w;
    bool isEdge = false;
    ivec2 writeXY = ivec2(floor(pixel));
    for (int i = 0; i < READ_COUNT; i++) {
        ivec2 rxy = ivec2(floor(pixel));
        float minor = xMajor ? pixel.y : pixel.x;
        int b = fract(minor) - 0.5 > 0.0 ? 1 : -1;
        vec2 d = vec2(Depth(rxy), Depth(rxy + ivec2(xMajor ? 0 : b, xMajor ? b : 0)));
        thick[i] = max(abs(1.0 - d.x), 1e-7);
        bool point = abs(d.x - d.y) > thick[i] * pc.prm.y;
        if (i == 0) isEdge = point;
        sampling[i] = d.x;
        shadowing[i] = point ? d.x : d.x + abs(d.x - d.y);
        sdist[i] = dist + float(WAVE_SIZE * i) * dir;
        pixel += delta * dir;
    }
    for (int i = 0; i < READ_COUNT; i++) {
        float stored = (shadowing[i] - pc.light.z) / sdist[i];
        if (i != 0) stored = sdist[i] > 0.0 ? stored : 1e10;
        sDepth[i * WAVE_SIZE + tid] = stored;
    }
    barrier();
    float startDepth = (sampling[0] - pc.light.z) / sdist[0];
    int si = tid + 1;
    vec4 shadow = vec4(1.0);
    float hard = 1.0;
    float depthScale = min(sdist[0] + dir, 1.0 / pc.prm.x) * sdist[0] / thick[0];
    startDepth = startDepth * depthScale - 1.0;
    for (int i = 0; i < HARD_SHADOW_SAMPLES; i++)
        hard = min(hard, abs(startDepth - sDepth[si + i] * depthScale));
    for (int i = HARD_SHADOW_SAMPLES; i < SAMPLE_COUNT - FADE_OUT_SAMPLES; i++)
        shadow[i & 3] = min(shadow[i & 3], abs(startDepth - sDepth[si + i] * depthScale));
    for (int i = SAMPLE_COUNT - FADE_OUT_SAMPLES; i < SAMPLE_COUNT; i++) {
        float fade = float(i + 1 - (SAMPLE_COUNT - FADE_OUT_SAMPLES)) / float(FADE_OUT_SAMPLES + 1) * 0.75;
        shadow[i & 3] = min(shadow[i & 3], abs(startDepth - sDepth[si + i] * depthScale) + fade);
    }
    shadow = clamp(shadow * pc.prm.z + (1.0 - pc.prm.z), 0.0, 1.0);
    hard = clamp(hard * pc.prm.z + (1.0 - pc.prm.z), 0.0, 1.0);
    float result = min(hard, dot(shadow, vec4(0.25)));
    if (pc.wave.z == 1) result = isEdge ? 1.0 : 0.0;
    if (pc.wave.z == 2) result = fract(float(gl_WorkGroupID.x) / float(WAVE_SIZE));
    if (all(greaterThanEqual(writeXY, pc.bounds.xy)) && all(lessThanEqual(writeXY, pc.bounds.zw)))
        imageStore(uDst, writeXY, vec4(result));
}
