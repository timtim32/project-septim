
struct ReplCounters { uint maxBits; uint pixels; uint over[4]; };
layout(set = 0, binding = 48, std430) buffer ReplCompare { ReplCounters e[]; } rcmp;
void repl_compare(vec4 a, vec4 b) {
    if (gl_HelperInvocation) return;
    // The slot after the entries holds the negative control's offset (comparison mode 2), else 0.
    vec4 d = abs((b + uintBitsToFloat(rcmp.e[REPL_COUNT].maxBits)) - a);
    float m = max(max(d.r, d.g), max(d.b, d.a));
    if (isnan(m) || isinf(m)) m = 1.0e30;
    atomicAdd(rcmp.e[REPL_INDEX].pixels, 1u);
    atomicMax(rcmp.e[REPL_INDEX].maxBits, floatBitsToUint(m));
    if (m > 1.0 / 4096.0) atomicAdd(rcmp.e[REPL_INDEX].over[0], 1u);
    if (m > 1.0 / 1024.0) atomicAdd(rcmp.e[REPL_INDEX].over[1], 1u);
    if (m > 1.0 / 256.0) atomicAdd(rcmp.e[REPL_INDEX].over[2], 1u);
    if (m > 1.0 / 64.0) atomicAdd(rcmp.e[REPL_INDEX].over[3], 1u);
}
