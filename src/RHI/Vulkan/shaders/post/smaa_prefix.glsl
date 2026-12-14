#define SMAA_GLSL_4 1
#define SMAA_PRESET_HIGH 1
#define SMAA_RT_METRICS pc.frame
#define SMAA_INCLUDE_VS 1
#define SMAA_INCLUDE_PS 1
#define SMAA_AREATEX_SELECT(sample) vec2(sample.r, sample.a)
#define SMAA_SEARCHTEX_SELECT(sample) sample.r
