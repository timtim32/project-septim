void main() {
    vec2 pixcoord;
    vec4 offset[3];
    SMAABlendingWeightCalculationVS(vUV, pixcoord, offset);
    outColor = SMAABlendingWeightCalculationPS(vUV, pixcoord, offset, uTex0, uTex1, uTex3, vec4(0.0));
}
