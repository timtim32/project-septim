
layout(set = 0, binding = 52, std140) uniform Water {
    vec4 style;     // x style (0 the original, 1 multi-scale, 2 hex tiling), y wind velocity, z wind direction
                    // (radians), w the depth map's value at the waterline (50 / uDepthRange)
    vec4 tune[3];   // WaterParams::afTune
    vec4 foam;      // x foam style (0 off, 1 soft line, 2 edge, 3 lace, 4 lapping), y time (seconds), z object foam
                    // width (world units; 0 none)
    vec4 ftune[3];  // WaterParams::afFoamTune
    vec4 obj;       // object foam: x P22, y P32, z far, w 1 when wtr_depth holds this frame's depth chain
} wtr;
// s14: the screen-space reflections' min/max chain of the opaque depth (z / far; r the nearest, g the farthest of 2x2
// pixels, half size), or the 2D dummy when wtr.obj.w is 0.
layout(set = 0, binding = 30) uniform sampler2D wtr_depth;
