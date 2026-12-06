// vr_upscale.cpp -- see vr_upscale.hpp.
//
// FSR 1 (vr_upscale 1): EASU, a fragment pass over the lens circle's bounding box into a texture of the image's size,
// then a fragment pass over the whole image into the eye's image: RCAS on the EASU result within the circle, a
// bilinear tap of the rendered image outside it, the two blended over a thin band at the circle's edge.
// NIS (vr_upscale 2): NVScaler, a compute pass over the box's 32x24 blocks into the same texture (its sharpening is
// built in), then the same fragment pass copying it within the circle.
// Both headers are compiled unchanged: ffx_fsr1.h's GLSL path after a small stand-in for ffx_a.h (the types and helpers
// it uses, as ffx_a.h defines them for A_GLSL), NIS_Scaler.h's GLSL path after our declarations of the resources it
// names. The constants are made on the CPU: FsrEasuCon's and FsrRcasCon's formulas here, NIS_Config.h's
// NVScalerUpdateConfig and coefficient tables as they are.

#include "cvar_type.h"
#include <glm/vec2.hpp>
#include <glm/glm.hpp>
#include <glm/trigonometric.hpp>
#include "q_defs.h"
#include "cvar.h"
#include "q_gl.h"
#include "console.h"
#include "gl_texmgr.h"
#include "glquake.h"
#include "host.h"
#include "client.h" // (CL_SeatIndex, MAX_SPLITSEATS: flatResolveStats by seat)
#include "vr_glutil.hpp"
#include "vr_upscale.hpp"
#include "vr_dlss.hpp"
#include "vr_backend.hpp"
#include "cvars/vr_cvars_flat.hpp"
#include "cvars/vr_cvars_misc_u.hpp"
#include "tunables/vr_tunables_misc_u.hpp"
#include "vr_main.hpp"

#include "nis/NIS_Config.h"

#include "Zancle/Base/GetArraySize.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Math/Ceil.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Exp2.hpp"
#include "Zancle/Math/Floor.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Tan.hpp"
#include "Zancle/String/String.hpp"
#include "vr_api_fs.h"
#include "q_gltypes.h"
#include "vr_api_render.h"


#ifndef GL_TEXTURE_FETCH_BARRIER_BIT
    #define GL_TEXTURE_FETCH_BARRIER_BIT 0x00000008
#endif
#ifndef GL_COMPUTE_SHADER
    #define GL_COMPUTE_SHADER 0x91B9
#endif

namespace qvr::upscale
{
namespace
{

// ---------------------------------------------------------------------------------------------------------------------
// Shaders

constexpr const char* fullscreenVs = gfx::fullscreenTriangleVs;

// What ffx_fsr1.h needs of ffx_a.h (A_GPU, A_GLSL, 32-bit only): the same definitions, trimmed to those it uses.
constexpr const char* ffxA = R"(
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
)";

constexpr const char* const fsrHeader[] = {
#include "fsr1/ffx_fsr1.glsl.inc"
};

constexpr const char* const nisHeader[] = {
#include "nis/NIS_Scaler.glsl.inc"
};

// EASU into the upscaled texture, within the lens circle (Reach, a tangent: beyond it, nothing reads the pixel).
constexpr const char* easuPrelude = R"(#version 430
layout(binding = 0) uniform sampler2D Source;
layout(location = 0) uniform vec4 Con0; // FsrEasuCon's constants (floats' bits)
layout(location = 1) uniform vec4 Con1;
layout(location = 2) uniform vec4 Con2;
layout(location = 3) uniform vec4 Con3;
layout(location = 4) uniform vec4 Lens; // the projection centre (pixels), 1 / pixels per tangent
layout(location = 5) uniform float Reach; // <= 0: everywhere
layout(location = 0) out vec4 Out;
#define FSR_EASU_F 1
)";

constexpr const char* easuMain = R"(
AF4 FsrEasuRF(AF2 p) { return textureGather(Source, p, 0); }
AF4 FsrEasuGF(AF2 p) { return textureGather(Source, p, 1); }
AF4 FsrEasuBF(AF2 p) { return textureGather(Source, p, 2); }
void main()
{
    if(Reach > 0.0 && length((gl_FragCoord.xy - Lens.xy) * Lens.zw) > Reach)
    {
        Out = vec4(0.0);
        return;
    }
    AF3 c;
    FsrEasuF(c, AU2(gl_FragCoord.xy), floatBitsToUint(Con0), floatBitsToUint(Con1), floatBitsToUint(Con2),
        floatBitsToUint(Con3));
    Out = vec4(c, 1.0);
}
)";

// The eye's image: the upscaled texture within the circle (Mode 1: RCAS on it, 0: as it is), the rendered image's
// bilinear tap outside, blended between the tangents Radius.y and Radius.x.
constexpr const char* composePrelude = R"(#version 430
layout(binding = 0) uniform sampler2D Source;
layout(binding = 1) uniform sampler2D Up;
layout(location = 0) uniform vec4 Lens;
layout(location = 1) uniform vec2 Radius; // x <= 0: everywhere
layout(location = 2) uniform vec2 InvSize; // the image's pixels to the source's uv (1 / the image's size, times the source's drawn part)
layout(location = 3) uniform float RcasSharpness; // FsrRcasCon's con[0]
layout(location = 4) uniform int Mode;
layout(location = 5) uniform vec2 Offset; // the image's corner in the target (the window's view: r_refdef.vrect's)
layout(location = 0) out vec4 Out;
#define FSR_RCAS_F 1
)";

constexpr const char* composeMain = R"(
AF4 FsrRcasLoadF(ASU2 p) { return texelFetch(Up, clamp(p, ivec2(0), textureSize(Up, 0) - 1), 0); }
void FsrRcasInputF(inout AF1 r, inout AF1 g, inout AF1 b) {}
void main()
{
    vec2 p = gl_FragCoord.xy - Offset;
    float w = 1.0;
    if(Radius.x > 0.0)
        w = 1.0 - smoothstep(Radius.y, Radius.x, length((p - Lens.xy) * Lens.zw));
    vec3 c = vec3(0.0);
    if(w < 1.0)
        c = textureLod(Source, p * InvSize, 0.0).rgb;
    if(w > 0.0)
    {
        vec3 u;
        if(Mode == 1)
            FsrRcasF(u.r, u.g, u.b, AU2(p), AU4(floatBitsToUint(RcasSharpness), 0u, 0u, 0u));
        else
            u = texelFetch(Up, ivec2(p), 0).rgb;
        c = mix(c, u, w);
    }
    Out = vec4(c, 1.0);
}
)";

// NVScaler (NIS_Config.h's NVIDIA block sizes), over the blocks from BlockOffset.
constexpr const char* nisPrelude = R"(#version 430
#define NIS_SCALER 1
#define NIS_HDR_MODE 0
#define NIS_GLSL 1
#define NIS_HLSL 0
#define NIS_HLSL_6_2 0
#define NIS_CLAMP_OUTPUT 0
#define NIS_BLOCK_WIDTH 32
#define NIS_BLOCK_HEIGHT 24
#define NIS_THREAD_GROUP_SIZE 128
layout(local_size_x = NIS_THREAD_GROUP_SIZE) in;
layout(binding = 0) uniform sampler2D in_texture;
layout(binding = 1) uniform sampler2D coef_scaler;
layout(binding = 2) uniform sampler2D coef_usm;
layout(location = 0) uniform float kDetectRatio;
layout(location = 1) uniform float kDetectThres;
layout(location = 2) uniform float kMinContrastRatio;
layout(location = 3) uniform float kRatioNorm;
layout(location = 4) uniform float kContrastBoost;
layout(location = 5) uniform float kEps;
layout(location = 6) uniform float kSharpStartY;
layout(location = 7) uniform float kSharpScaleY;
layout(location = 8) uniform float kSharpStrengthMin;
layout(location = 9) uniform float kSharpStrengthScale;
layout(location = 10) uniform float kSharpLimitMin;
layout(location = 11) uniform float kSharpLimitScale;
layout(location = 12) uniform float kScaleX;
layout(location = 13) uniform float kScaleY;
layout(location = 14) uniform float kDstNormX;
layout(location = 15) uniform float kDstNormY;
layout(location = 16) uniform float kSrcNormX;
layout(location = 17) uniform float kSrcNormY;
layout(location = 18) uniform int BlockOffsetX;
layout(location = 19) uniform int BlockOffsetY;
// The header's GLSL path is Vulkan's (a texture and a sampler combined where used): here the textures sample as they
// are (bilinear, clamped: the sampler it names).
#define sampler2D(texture, sampler) texture
)";
// (then its output, the upscaled target's format: an eye's RGBA8, the window's RGBA16F: Up)
constexpr const char* nisOutEye    = "layout(binding = 7, rgba8) uniform writeonly image2D out_texture;\n";
constexpr const char* nisOutWindow = "layout(binding = 7, rgba16f) uniform writeonly image2D out_texture;\n";

constexpr const char* nisMain = R"(
void main()
{
    NVScaler(gl_WorkGroupID.xy + uvec2(BlockOffsetX, BlockOffsetY), gl_LocalInvocationID.x);
}
)";

[[nodiscard]] GLuint compileShader(GLenum type, const za::String& source, const char* name)
{
    VR_GLStep("compile %s %s shader",
              name,
              type == GL_VERTEX_SHADER     ? "vertex"
              : type == GL_FRAGMENT_SHADER ? "fragment"
                                           : "compute");
    const GLuint shader = GL_CreateShaderFunc(type);
    const char*  text   = source.cStr();
    VR_GLShaderSource(shader, 1, &text); // (-glescompat: as ES 3.2 GLSL)
    GL_CompileShaderFunc(shader);
    if (!gfx::compiled(shader, name))
    {
        GL_DeleteShaderFunc(shader);
        return 0;
    }
    return shader;
}

// A program of a vertex and a fragment shader, or of a compute shader (vertex null). 0 if it fails.
[[nodiscard]] GLuint buildProgram(const char* vertex, GLenum type, const za::String& source, const char* name)
{
    const GLuint vs = vertex ? compileShader(GL_VERTEX_SHADER, vertex, name) : 0;
    const GLuint s  = compileShader(type, source, name);
    if (!s || (vertex && !vs))
    {
        if (vs)
        {
            GL_DeleteShaderFunc(vs);
        }
        if (s)
        {
            GL_DeleteShaderFunc(s);
        }
        return 0;
    }
    return gfx::linkProgram(vs, s, name);
}

template <za::SizeT N>
[[nodiscard]] za::String joined(const char* const (&pieces)[N])
{
    za::String s;
    for (const char* p : pieces)
    {
        s += p;
    }
    return s;
}

struct Program
{
    GLuint id{0};
    bool   failed{false};
};
Program easuProgram, composeProgram, nisProgram, nisWindowProgram; // seat-shared: GL programs

// FSR's programs: built on first use (the 60 KB source put together only then), or 0 if they failed.
[[nodiscard]] GLuint fsrProgram(Program& p, const char* prelude, const char* upscaleMain, const char* name)
{
    if (p.id || p.failed)
    {
        return p.id;
    }
    const za::String source = za::String{prelude} + ffxA + joined(fsrHeader) + upscaleMain;
    p.id                    = buildProgram(fullscreenVs, GL_FRAGMENT_SHADER, source, name);
    p.failed                = !p.id;
    gfx::ownDeferred(p.id, &p.failed);
    return p.id;
}

[[nodiscard]] GLuint easu()
{
    return fsrProgram(easuProgram, easuPrelude, easuMain, "vr fsr easu");
}

[[nodiscard]] GLuint compose()
{
    return fsrProgram(composeProgram, composePrelude, composeMain, "vr upscale compose");
}

// NIS for an eye's RGBA8 upscaled target, or (window) the window's RGBA16F one.
[[nodiscard]] GLuint nis(bool window)
{
    Program& p = window ? nisWindowProgram : nisProgram;
    if (p.id || p.failed)
    {
        return p.id;
    }
    if (VR_GLESForm(VR_GLES_FORM_GLSL)) // NIS's GLSL leans on desktop GLSL's implicit conversions throughout: not on ES (FSR instead)
    {
        p.failed = true;
        return 0;
    }
    const za::String source = za::String{nisPrelude} + (window ? nisOutWindow : nisOutEye) + joined(nisHeader) + nisMain;
    p.id     = buildProgram(nullptr, GL_COMPUTE_SHADER, source, window ? "vr nis window" : "vr nis");
    p.failed = !p.id;
    gfx::ownDeferred(p.id, &p.failed);
    return p.id;
}

// ---------------------------------------------------------------------------------------------------------------------
// Resources

// A colour target of its own: the upscaler's output, the image's size (an eye's RGBA8: what the eye images hold; the
// window's RGBA16F: its scene may be float, vr_flat_tonemap), or the window's view warped for it (flatSource).
struct Target
{
    GLuint   tex{0};
    GLuint   fbo{0};
    int      width{0};
    int      height{0};
    unsigned made{0}; // times made (again): the window's per seat in flatResolveStats (split_upscale_test)
};
Target eyeUp, flatSource; // seat-shared: GL targets
// audit_pc: the window's upscaled view, one per seat (its tile's size): one shared by the seats' passes was made again
// twice a frame with tiles of two sizes (three seats, scr_splitlayout 3: the wide tile, then the small ones)
Target windowUp[MAX_SPLITSEATS]; // seat-shared: a table by seat (GL targets)

void ensureTarget(Target& t, int width, int height, GLenum format, const char* label)
{
    if (t.tex && t.width == width && t.height == height)
    {
        return;
    }
    ++t.made;
    if (t.tex)
    {
        GL_DeleteFramebuffersFunc(1, &t.fbo);
        GL_DeleteNativeTexture(t.tex);
    }
    glGenTextures(1, &t.tex);
    GL_BindNative(GL_TEXTURE0, GL_TEXTURE_2D, t.tex);
    GL_TexStorage2DFunc(GL_TEXTURE_2D, 1, format, width, height);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAX_LEVEL, 0);
    GL_ObjectLabelFunc(GL_TEXTURE, t.tex, -1, label);
    GL_BindNative(GL_TEXTURE0, GL_TEXTURE_2D, 0);
    GL_GenFramebuffersFunc(1, &t.fbo);
    GL_BindFramebufferFunc(GL_FRAMEBUFFER, t.fbo);
    GL_FramebufferTexture2DFunc(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, t.tex, 0);
    t.width  = width;
    t.height = height;
}

void releaseTarget(Target& t)
{
    if (t.tex)
    {
        GL_DeleteFramebuffersFunc(1, &t.fbo);
        GL_DeleteNativeTexture(t.tex);
    }
    t = Target{};
}

// NIS's coefficient tables (NIS_Config.h), as 2 x 64 RGBA32F textures: row = phase, 8 taps in two texels.
GLuint coefScaler = 0;
GLuint coefUsm    = 0;

[[nodiscard]] GLuint coefficientTexture(const float (&table)[kPhaseCount][kFilterSize], const char* label)
{
    GLuint tex = 0;
    glGenTextures(1, &tex);
    GL_BindNative(GL_TEXTURE0, GL_TEXTURE_2D, tex);
    GL_TexStorage2DFunc(GL_TEXTURE_2D, 1, GL_RGBA32F, 2, static_cast<GLsizei>(kPhaseCount));
    glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, 2, static_cast<GLsizei>(kPhaseCount), GL_RGBA, GL_FLOAT, table);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAX_LEVEL, 0);
    GL_ObjectLabelFunc(GL_TEXTURE, tex, -1, label);
    GL_BindNative(GL_TEXTURE0, GL_TEXTURE_2D, 0);
    return tex;
}

// ---------------------------------------------------------------------------------------------------------------------

// FsrEasuCon (ffx_fsr1.h): the input's viewport (the drawn part, from the corner) inW x inH of a texture texW x texH.
void easuConstants(float inW, float inH, float texW, float texH, float outW, float outH, float con[16])
{
    const auto u = [](float f) { return f; }; // AU1_AF1: the shader takes the floats' bits
    con[0]       = u(inW / outW);
    con[1]       = u(inH / outH);
    con[2]       = u(0.5f * inW / outW - 0.5f);
    con[3]       = u(0.5f * inH / outH - 0.5f);
    con[4]       = u(1.f / texW);
    con[5]       = u(1.f / texH);
    con[6]       = u(1.f / texW);
    con[7]       = u(-1.f / texH);
    con[8]       = u(-1.f / texW);
    con[9]       = u(2.f / texH);
    con[10]      = u(1.f / texW);
    con[11]      = u(2.f / texH);
    con[12]      = u(0.f);
    con[13]      = u(4.f / texH);
    con[14] = con[15] = 0.f;
}

// The source's drawn part (width x height of its texture, allocated allocatedWidth x allocatedHeight: larger under
// dynamic resolution, its ceiling) edged with copies of its last column and row, kEdge texels wide (as far as the
// texture goes): what the filters read past the edge (EASU's and NIS's taps, RCAS's neighbours at scale 1, the
// bilinear blit and taps) is then what clamp-to-edge gave them when the part was the whole texture.
constexpr int kEdge = 4;
void          edgeDrawnPart(GLuint sourceFbo, int width, int height, int allocatedWidth, int allocatedHeight)
{
    if (width >= allocatedWidth && height >= allocatedHeight)
    {
        return;
    }
    GL_BindFramebufferFunc(GL_READ_FRAMEBUFFER, sourceFbo);
    GL_BindFramebufferFunc(GL_DRAW_FRAMEBUFFER, sourceFbo);
    const int x1 = za::min(width + kEdge, allocatedWidth), y1 = za::min(height + kEdge, allocatedHeight);
    if (x1 > width) // the last column, stretched (rows 0 .. height)
    {
        GL_BlitFramebufferFunc(width - 1, 0, width, height, width, 0, x1, height, GL_COLOR_BUFFER_BIT, GL_NEAREST);
    }
    if (y1 > height) // the last row with its edge, stretched
    {
        GL_BlitFramebufferFunc(0, height - 1, x1, height, 0, height, x1, y1, GL_COLOR_BUFFER_BIT, GL_NEAREST);
    }
}

// A sharpness (0 none .. 1 most) as RCAS's stops of reduction (0 = RCAS's most): 1 -> 0, 0.5 -> 1, 0.1 -> 1.8.
[[nodiscard]] float rcasConstant(float sharpness)
{
    const float stops = 2.f * (1.f - za::clamp(sharpness, 0.f, 1.f));
    return za::exp2(-stops); // FsrRcasCon's con[0] (as its float)
}

// The upscaler's choices (vr_upscale for the eyes, vr_flat_upscale for the window): 0 Bilinear, 1 FSR, 2 NIS,
// 3 Nearest (pixelated).
constexpr int kBilinear = 0, kFsr = 1, kNis = 2, kNearest = 3;

[[nodiscard]] int modeOf(const cvar_t& cvar)
{
    const int mode = static_cast<int>(cvar.value);
    if (mode == 4) // the window's DLSS (vr_dlss.cpp): FSR while it can't run (when it runs: RCAS alone after it)
    {
        return kFsr;
    }
    return za::clamp(mode, kBilinear, kNearest);
}

// What one resample is asked for: the upscaler, its sharpening, RCAS alone at scale 1, and whose it is.
struct Settings
{
    int   mode{kBilinear};
    float sharpness{0.f};
    bool  sharpenAtNative{false};
    bool  window{false}; // the window's view (its RGBA16F target, NIS's program for it), not an eye's
};

[[nodiscard]] float eyeSharpness()
{
    return za::clamp(vr_upscale_sharpness.value, 0.f, 1.f);
}

[[nodiscard]] bool eyeSharpenAtNative()
{
    const int mode = modeOf(vr_upscale);
    return vr_upscale_sharpen_native.value != 0.f && (mode == kFsr || mode == kNis) && eyeSharpness() > 0.f;
}

[[nodiscard]] Settings eyeSettings()
{
    return {modeOf(vr_upscale), eyeSharpness(), eyeSharpenAtNative(), false};
}

// (dlsssharpen) The window's view after DLSS (at its full size) gets RCAS alone at Sharpening's strength: DLSS's own
// sharpness is deprecated, so ours runs on its output, where FSR's RCAS would (after the warp, before the HUD).
[[nodiscard]] float windowSharpness()
{
    return za::clamp(vr_flat_upscale_sharpness.value, 0.f, 1.f);
}

[[nodiscard]] bool windowSharpensDlss()
{
    return VR_DlssDrawn() && windowSharpness() > 0.f;
}

[[nodiscard]] Settings windowSettings()
{
    return {modeOf(vr_flat_upscale), windowSharpness(), windowSharpensDlss(), true};
}

// The part (width x height) scaled into imageWidth x imageHeight at (x, y) of `target` without a filter's own pass.
void blit(GLuint sourceFbo, int width, int height, GLuint target, int x, int y, int imageWidth, int imageHeight, GLenum filter)
{
    GL_BindFramebufferFunc(GL_READ_FRAMEBUFFER, sourceFbo);
    GL_BindFramebufferFunc(GL_DRAW_FRAMEBUFFER, target);
    GL_BlitFramebufferFunc(0, 0, width, height, x, y, x + imageWidth, y + imageHeight, GL_COLOR_BUFFER_BIT, filter);
    GL_BindFramebufferFunc(GL_FRAMEBUFFER, target);
}

// Bilinear and clamped: EASU's gathers and NIS's taps at the edges, the bilinear outside the circle.
void sourceSampling(GLuint source)
{
    GL_BindNative(GL_TEXTURE0, GL_TEXTURE_2D, source);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
}

[[nodiscard]] bool blitsOnly(const Settings& s, int width, int height, int imageWidth, int imageHeight)
{
    const bool upscaling = width < imageWidth && height < imageHeight;
    const bool native    = width == imageWidth && height == imageHeight;
    const bool filtered  = s.mode == kFsr || s.mode == kNis;
    return !(upscaling && filtered) && !(native && s.sharpenAtNative);
}

bool warned = false;

// resample's work for an eye or the window: the source's part into imageWidth x imageHeight at (x, y) of `target`,
// within the lens circle `radius` (a tangent; 0: everywhere) about `l`.
void resampleWith(
    const Settings& s,
    const Lens&     l,
    float           radius,
    GLuint          source,
    GLuint          sourceFbo,
    int             width,
    int             height,
    int             allocatedWidth,
    int             allocatedHeight,
    GLuint          target,
    int             x,
    int             y,
    int             imageWidth,
    int             imageHeight)
{
    edgeDrawnPart(sourceFbo, width, height, allocatedWidth, allocatedHeight);
    int        mode      = s.mode;
    const bool upscaling = width < imageWidth && height < imageHeight;
    const bool native    = width == imageWidth && height == imageHeight;
    if (blitsOnly(s, width, height, imageWidth, imageHeight))
    {
        blit(sourceFbo, width, height, target, x, y, imageWidth, imageHeight, mode == kNearest ? GL_NEAREST : GL_LINEAR);
        return;
    }

    if (native)
    {
        mode = kFsr; // sharpening alone: RCAS, whichever upscaler is chosen
    }
    NISConfig config{};
    // NIS's own slider at half ours: its 0.5 oversharpens (dark halos by text) where FSR's RCAS at our 0.5 doesn't.
    if (mode == kNis &&
        (!NVScalerUpdateConfig(config, 0.5f * s.sharpness, 0, 0, width, height, allocatedWidth, allocatedHeight, 0, 0, imageWidth, imageHeight, imageWidth, imageHeight) ||
         !nis(s.window)))
    {
        mode = kFsr; // NIS scales by 1 to 2 per side only (or its shader failed): FSR instead
    }
    const GLuint composeId = compose();
    if (!composeId || (upscaling && mode == kFsr && !easu()))
    {
        if (!warned)
        {
            warned = true;
            Con_Warning("VR: vr_upscale: the shaders failed; resampling bilinearly\n");
        }
        blit(sourceFbo, width, height, target, x, y, imageWidth, imageHeight, GL_LINEAR);
        return;
    }

    // The circle (and a band of 8% of its radius fading to bilinear), and the box around it that the upscaler covers,
    // with room for RCAS's neighbours.
    const glm::vec2 invPpt = 1.f / l.pixelsPerTangent;
    const float     margin = 3.f * za::max(invPpt.x, invPpt.y); // 3 pixels, as a tangent
    int             x0 = 0, y0 = 0, x1 = imageWidth, y1 = imageHeight;
    if (radius > 0.f)
    {
        const glm::vec2 half = (radius + margin) * l.pixelsPerTangent;
        x0                   = za::clamp(static_cast<int>(za::floor(l.centre.x - half.x)), 0, imageWidth);
        x1                   = za::clamp(static_cast<int>(za::ceil(l.centre.x + half.x)), 0, imageWidth);
        y0                   = za::clamp(static_cast<int>(za::floor(l.centre.y - half.y)), 0, imageHeight);
        y1                   = za::clamp(static_cast<int>(za::ceil(l.centre.y + half.y)), 0, imageHeight);
    }

    sourceSampling(source);
    GLuint upscaled = source; // at render scale 1: RCAS straight on the post-processed image
    if (upscaling && x1 > x0 && y1 > y0)
    {
        Target& up = s.window ? windowUp[za::clamp(CL_SeatIndex(), 0, MAX_SPLITSEATS - 1)] : eyeUp;
        ensureTarget(up,
                     imageWidth,
                     imageHeight,
                     s.window ? GL_RGBA16F : GL_RGBA8,
                     s.window ? "vr upscaled window" : "vr upscaled eye");
        upscaled = up.tex;
        if (mode == kFsr)
        {
            float con[16];
            easuConstants(static_cast<float>(width),
                          static_cast<float>(height),
                          static_cast<float>(allocatedWidth),
                          static_cast<float>(allocatedHeight),
                          static_cast<float>(imageWidth),
                          static_cast<float>(imageHeight),
                          con);
            GL_BindFramebufferFunc(GL_FRAMEBUFFER, up.fbo);
            glViewport(0, 0, imageWidth, imageHeight);
            glEnable(GL_SCISSOR_TEST);
            glScissor(x0, y0, x1 - x0, y1 - y0);
            GL_SetState(GLS_BLEND_OPAQUE | GLS_NO_ZTEST | GLS_NO_ZWRITE | GLS_CULL_NONE | GLS_ATTRIBS(0));
            GL_UseProgram(easu());
            GL_BindNative(GL_TEXTURE0, GL_TEXTURE_2D, source);
            for (int i = 0; i < 4; i++)
            {
                GL_Uniform4fvFunc(i, 1, &con[i * 4]);
            }
            GL_Uniform4fFunc(4, l.centre.x, l.centre.y, invPpt.x, invPpt.y);
            GL_Uniform1fFunc(5, radius > 0.f ? radius + margin : 0.f);
            glDrawArrays(GL_TRIANGLES, 0, 3);
            glDisable(GL_SCISSOR_TEST);
        }
        else
        {
            if (!coefScaler)
            {
                coefScaler = coefficientTexture(coef_scale, "vr nis scaler coefficients");
                coefUsm    = coefficientTexture(coef_usm, "vr nis usm coefficients");
            }
            constexpr int blockWidth = 32, blockHeight = 24;
            const int     bx0 = x0 / blockWidth, by0 = y0 / blockHeight;
            const int     bx1 = (x1 + blockWidth - 1) / blockWidth, by1 = (y1 + blockHeight - 1) / blockHeight;
            GL_UseProgram(nis(s.window));
            GL_BindNative(GL_TEXTURE0, GL_TEXTURE_2D, source);
            GL_BindNative(GL_TEXTURE1, GL_TEXTURE_2D, coefScaler);
            GL_BindNative(GL_TEXTURE2, GL_TEXTURE_2D, coefUsm);
            GL_BindImageTextureFunc(7, up.tex, 0, GL_FALSE, 0, GL_WRITE_ONLY, s.window ? GL_RGBA16F : GL_RGBA8);
            const float values[] =
                {config.kDetectRatio,
                 config.kDetectThres,
                 config.kMinContrastRatio,
                 config.kRatioNorm,
                 config.kContrastBoost,
                 config.kEps,
                 config.kSharpStartY,
                 config.kSharpScaleY,
                 config.kSharpStrengthMin,
                 config.kSharpStrengthScale,
                 config.kSharpLimitMin,
                 config.kSharpLimitScale,
                 config.kScaleX,
                 config.kScaleY,
                 config.kDstNormX,
                 config.kDstNormY,
                 config.kSrcNormX,
                 config.kSrcNormY};
            for (int i = 0; i < static_cast<int>(za::getArraySize(values)); i++)
            {
                GL_Uniform1fFunc(i, values[i]);
            }
            GL_Uniform1iFunc(18, bx0);
            GL_Uniform1iFunc(19, by0);
            GL_DispatchComputeFunc(static_cast<GLuint>(bx1 - bx0), static_cast<GLuint>(by1 - by0), 1);
            GL_MemoryBarrierFunc(GL_TEXTURE_FETCH_BARRIER_BIT);
        }
    }

    // RCAS (FSR, or sharpening alone at scale 1), or NIS's result as it is; bilinear outside the circle.
    const bool rcas = mode == kFsr && s.sharpness > 0.f;
    GL_BindFramebufferFunc(GL_FRAMEBUFFER, target);
    glViewport(x, y, imageWidth, imageHeight);
    GL_SetState(GLS_BLEND_OPAQUE | GLS_NO_ZTEST | GLS_NO_ZWRITE | GLS_CULL_NONE | GLS_ATTRIBS(0));
    GL_UseProgram(composeId);
    GL_BindNative(GL_TEXTURE0, GL_TEXTURE_2D, source);
    GL_BindNative(GL_TEXTURE1, GL_TEXTURE_2D, upscaled);
    GL_Uniform4fFunc(0, l.centre.x, l.centre.y, invPpt.x, invPpt.y);
    GL_Uniform2fFunc(1, radius, radius * 0.92f);
    // (the image's pixels to the source's uv: its drawn part over its texture, 1 when whole)
    GL_Uniform2fFunc(2,
                     (static_cast<float>(width) / static_cast<float>(allocatedWidth)) / imageWidth,
                     (static_cast<float>(height) / static_cast<float>(allocatedHeight)) / imageHeight);
    GL_Uniform1fFunc(3, rcasConstant(s.sharpness));
    GL_Uniform1iFunc(4, rcas ? 1 : 0);
    GL_Uniform2fFunc(5, static_cast<float>(x), static_cast<float>(y));
    glDrawArrays(GL_TRIANGLES, 0, 3);
}

// The window's view's scale (vr_flat_render_scale), as far as its targets go (made for VR_SceneTargetFactor's).
constexpr float kFlatScaleMin = 0.25f, kFlatScaleMax = 2.f;

[[nodiscard]] float flatScaleWanted()
{
    return za::clamp(vr_flat_render_scale.value, kFlatScaleMin, kFlatScaleMax);
}

// vr_flat_render_scale changed: the window's targets made again when they must grow or may shrink (as vid_fsaa's
// change does). (In a frame's middle framebufs may be an eye's; a cvar changes between frames.)
void onFlatScaleChanged(cvar_t* /*var*/)
{
    if (!host_initialized || !framebufs.scene.fbo || za::max(flatScaleWanted(), 1.f) == framebufs.scene_factor)
    {
        return;
    }
    GL_DeleteFrameBuffers();
    GL_CreateFrameBuffers();
}

} // namespace

Lens lens(int eye, int width, int height)
{
    const Fov&  fov = frameState().eyes[eye & 1].fov;
    const float l = za::tan(fov.left), r = za::tan(fov.right), u = za::tan(fov.up), d = za::tan(fov.down);
    Lens        out;
    if (r - l <= 0.f || u - d <= 0.f)
    {
        out.centre           = {0.5f * width, 0.5f * height};
        out.pixelsPerTangent = {0.5f * width, 0.5f * height};
        return out;
    }
    out.pixelsPerTangent = {width / (r - l), height / (u - d)};
    out.centre           = {-l * out.pixelsPerTangent.x, -d * out.pixelsPerTangent.y}; // GL: row 0 is the bottom (down)
    return out;
}

bool sharpenAtNative()
{
    return eyeSharpenAtNative();
}

float radiusTangent()
{
    const float degrees = vr_upscale_radius.value;
    if (degrees <= 0.f || degrees >= 89.f)
    {
        return 0.f;
    }
    return za::tan(glm::radians(degrees));
}

bool resamplesBilinearly(int width, int height, int imageWidth, int imageHeight)
{
    const Settings s        = eyeSettings();
    const bool     sameSize = width == imageWidth && height == imageHeight;
    return blitsOnly(s, width, height, imageWidth, imageHeight) && (s.mode != kNearest || sameSize);
}

void resample(int    eye,
              GLuint source,
              GLuint sourceFbo,
              int    width,
              int    height,
              int    allocatedWidth,
              int    allocatedHeight,
              GLuint target,
              int    imageWidth,
              int    imageHeight)
{
    resampleWith(eyeSettings(),
                 lens(eye, imageWidth, imageHeight),
                 radiusTangent(),
                 source,
                 sourceFbo,
                 width,
                 height,
                 allocatedWidth,
                 allocatedHeight,
                 target,
                 0,
                 0,
                 imageWidth,
                 imageHeight);
}

// Its GL programs made now (gfx::precompilePrograms, at start-up), as their first use would: no compile in play.
void precompilePrograms()
{
    (void)easu();
    (void)compose();
    (void)nis(false);
    (void)nis(true);
}

void releaseTargets()
{
    releaseTarget(eyeUp);
}

void init()
{
    Cvar_SetCallback(&vr_flat_render_scale, onFlatScaleChanged);
}

float sceneTargetFactor()
{
    return za::max(flatScaleWanted(), 1.f);
}

FlatResolveStats flatResolves[MAX_SPLITSEATS]; // seat-shared: a table by seat, each seat's tile's resamples (flatResolveStats)

FlatResolveStats flatResolveStats(int seat)
{
    if (seat < 0 || seat >= MAX_SPLITSEATS)
    {
        return FlatResolveStats{};
    }
    FlatResolveStats r = flatResolves[seat];
    r.targetsMade      = windowUp[seat].made;
    return r;
}

float flatViewScale()
{
    const float made = framebufs.scene_factor > 0.f ? framebufs.scene_factor : 1.f;
    if (dlss::active()) // (DLSS Mode's render size in Render Scale's place: vr_dlss.cpp)
    {
        return za::min(dlss::scale(), made);
    }
    return za::min(flatScaleWanted(), made);
}

} // namespace qvr::upscale

using namespace qvr;

// SCR_UpdateScreen: the window's r_refdef.scale (the view drawn at 1/scale a side): 1 / vr_flat_render_scale.
extern "C" float VR_FlatViewDivisor(void)
{
    return 1.f / upscale::flatViewScale();
}

// R_WarpScaleView: whether the window's view, drawn srcw x srch, is resampled into its w x h by vr_flat_upscale's
// upscaler (Bilinear, FSR, NIS; Nearest is the warp's own taps): never an eye's or a gate's view.
extern "C" int VR_FlatUpscaling(int srcw, int srch, int w, int h)
{
    if (VR_RenderingEye() || VR_PortalDrawing())
    {
        return 0;
    }
    if (srcw == w && srch == h)
    {
        return upscale::windowSharpensDlss() ? 1 : 0; // (dlsssharpen: DLSS's output sharpened at its size)
    }
    return upscale::modeOf(vr_flat_upscale) != upscale::kNearest;
}

// ... the framebuffer the warp draws the view into, at its own size (from the corner of a texture allocw x alloch:
// the scene targets' size, so splitscreen tiles of other sizes share it).
extern "C" unsigned VR_FlatUpscaleSource(int allocw, int alloch)
{
    upscale::ensureTarget(upscale::flatSource, allocw, alloch, GL_RGBA16F, "vr window view to upscale");
    return upscale::flatSource.fbo;
}

// ... or (splitshadow: the perf audit's P-B; vr_flat_upscale_direct) when nothing warps the view (no water warp, blood,
// blend or flat TAA: R_WarpScaleView's test), the scene's own image handed to the upscaler, with no copy into
// flatSource (the warp's copy was exact: nearest taps at the texels' centres).
extern "C" int VR_FlatUpscaleDirect(void)
{
    return vr_flat_upscale_direct.value != 0.f;
}

// ... and resampled into (x, y, w, h) of `target` (the composite or the window), the HUD and menus drawn over it after:
// from `srctex` (of `srcfbo`), or the warp's copy (flatSource) when 0.
extern "C" void VR_FlatUpscaleResolve(
    unsigned srctex,
    unsigned srcfbo,
    int      srcw,
    int      srch,
    int      allocw,
    int      alloch,
    unsigned target,
    int      x,
    int      y,
    int      w,
    int      h)
{
    const upscale::Lens     l{{0.5f * w, 0.5f * h}, {0.5f * w, 0.5f * h}};
    const upscale::Settings s   = upscale::windowSettings();
    const GLuint            tex = srctex ? srctex : upscale::flatSource.tex;
    const GLuint            fbo = srctex ? srcfbo : upscale::flatSource.fbo;
    upscale::resampleWith(s, l, 0.f, tex, fbo, srcw, srch, allocw, alloch, target, x, y, w, h);
    const int seat = CL_SeatIndex();
    if (seat >= 0 && seat < MAX_SPLITSEATS)
    {
        upscale::FlatResolveStats& r = upscale::flatResolves[seat];
        r                            = {r.count + 1,
                                        s.mode,
                                        srcw,
                                        srch,
                                        w,
                                        h,
                                        r.sharpens + (s.sharpenAtNative && srcw == w && srch == h ? 1u : 0u),
                                        0u,
                                        r.direct + (srctex ? 1u : 0u)};
    }
}
