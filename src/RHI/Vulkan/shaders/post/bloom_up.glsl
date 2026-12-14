vec3 T(vec2 o) { return textureLod(uTex1, vUV + o * pc.b.xy, 0.0).rgb; }
void main() {
    vec3 wide = (T(vec2(-1, -1)) + T(vec2(1, -1)) + T(vec2(-1, 1)) + T(vec2(1, 1))
               + 2.0 * (T(vec2(0, -1)) + T(vec2(-1, 0)) + T(vec2(1, 0)) + T(vec2(0, 1))) + 4.0 * T(vec2(0, 0))) / 16.0;
    vec3 here = textureLod(uTex0, vUV, 0.0).rgb;
    outColor = vec4(mix(here, wide, pc.b.z) * pc.b.w, 1.0);
}
