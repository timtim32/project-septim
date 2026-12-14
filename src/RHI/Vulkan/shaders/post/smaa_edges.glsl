void main() {
    vec4 offset[3];
    SMAAEdgeDetectionVS(vUV, offset);
    outColor = vec4(SMAALumaEdgeDetectionPS(vUV, offset, uTex0), 0.0, 0.0);
}
