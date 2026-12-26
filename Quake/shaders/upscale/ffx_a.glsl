// What ffx_fsr1.h needs of ffx_a.h (A_GPU, A_GLSL, 32-bit only): the same definitions, trimmed to those it uses.
#define A_GPU 1
#define A_GLSL 1
#define AP1 bool
#define AF1 float
#define AF2 vec2
#define AF3 vec3
#define AF4 vec4
#define AU1 uint
#define AU2 uvec2
#define AU3 uvec3
#define AU4 uvec4
#define ASU1 int
#define ASU2 ivec2
#define AF1_(a) AF1(a)
#define AF2_(a) AF2(a)
#define AF3_(a) AF3(a)
#define AF4_(a) AF4(a)
#define AU1_(a) AU1(a)
#define AU3_(a) AU3(a)
#define AF1_AU1(x) uintBitsToFloat(AU1(x))
#define AF2_AU2(x) uintBitsToFloat(AU2(x))
#define AF3_AU3(x) uintBitsToFloat(AU3(x))
#define AU1_AF1(x) floatBitsToUint(AF1(x))
#define AU3_AF3(x) floatBitsToUint(AF3(x))
#define AU1_AH2_AF2 packHalf2x16
#define A_STATIC
#define outAU4 out AU4
#define varAF2(x) AF2 x
#define initAF2(x, y) AF2(x, y)
#define A_INFP_F uintBitsToFloat(0x7f800000u)
AF1 ARcpF1(AF1 x) { return AF1_(1.0) / x; }
AF1 AExp2F1(AF1 x) { return exp2(x); }
AF1 AFractF1(AF1 x) { return fract(x); }
AF1 ASatF1(AF1 x) { return clamp(x, AF1_(0.0), AF1_(1.0)); }
AF3 ASatF3(AF3 x) { return clamp(x, AF3_(0.0), AF3_(1.0)); }
AF1 AMin3F1(AF1 x, AF1 y, AF1 z) { return min(x, min(y, z)); }
AF1 AMax3F1(AF1 x, AF1 y, AF1 z) { return max(x, max(y, z)); }
AF3 AMin3F3(AF3 x, AF3 y, AF3 z) { return min(x, min(y, z)); }
AF3 AMax3F3(AF3 x, AF3 y, AF3 z) { return max(x, max(y, z)); }
AF1 APrxLoRcpF1(AF1 a) { return AF1_AU1(AU1_(0x7ef07ebb) - AU1_AF1(a)); }
AF1 APrxLoRsqF1(AF1 a) { return AF1_AU1(AU1_(0x5f347d74) - (AU1_AF1(a) >> AU1_(1))); }
AF1 APrxMedRcpF1(AF1 a) { AF1 b = AF1_AU1(AU1_(0x7ef19fff) - AU1_AF1(a)); return b * (-b * a + AF1_(2.0)); }
AF3 APrxMedRcpF3(AF3 a) { AF3 b = AF3_AU3(AU3_(0x7ef19fff) - AU3_AF3(a)); return b * (-b * a + AF3_(2.0)); }
AF3 AGtZeroF3(AF3 m) { return ASatF3(m * AF3_(A_INFP_F)); }
