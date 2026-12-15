void main() {
    vec4 offset;
    SMAANeighborhoodBlendingVS(vUV, offset);
    outColor = vec4(SMAANeighborhoodBlendingPS(vUV, offset, uTex0, uTex1).rgb, 1.0);
}
