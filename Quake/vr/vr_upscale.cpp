// vr_upscale.cpp -- see vr_upscale.hpp.
//
// FSR 1 (vr_upscale 1): EASU, a pass over the lens circle's bounding box into an image of the target's size, then a
// draw over the whole target: RCAS on the EASU result within the circle, a bilinear tap of the rendered image outside
// it, the two blended over a thin band at the circle's edge.
// NIS (vr_upscale 2): NVScaler, a compute pass over the box's blocks into the same image (its sharpening is
// built in), then the same draw copying it within the circle.
// The first half needs no pass open (filter); the second is one draw (compose.frag), for an eye in the pass that its UI
// is drawn in too. Quake/shaders/upscale holds the vendors' own shaders. The constants are made on the CPU:
// FsrEasuCon's and FsrRcasCon's formulas here, NIS_Config.h's NVScalerUpdateConfig and coefficient tables as they are.
//
// Rows: all of this counts them from the bottom, as the images it reads and writes do. An eye's image is a runtime's, its
// first row at the top: the pass is `flipped`, which turns the draw and QVR_FRAGCOORD together (nothing to do here).

#include "cvar_type.h"
#include <glm/vec2.hpp>
#include <glm/glm.hpp>
#include <glm/trigonometric.hpp>
#include "q_defs.h"
#include "cvar.h"
#include "console.h"
#include "glquake.h"
#include "host.h"
#include "client.h" // (CL_SeatIndex, MAX_SPLITSEATS: flatResolveStats by seat)
#include "vr_glutil.hpp"
#include "vr_stereo.hpp"
#include "vr_upscale.hpp"
#include "vr_dlss.hpp"
#include "vr_backend.hpp"
#include "cvars/vr_cvars_flat.hpp"
#include "cvars/vr_cvars_misc_u.hpp"
#include "tunables/vr_tunables_misc_u.hpp"
#include "vr_main.hpp"

#include "nis/NIS_Config.h"

#include "Zancle/Math/Ceil.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Exp2.hpp"
#include "Zancle/Math/Floor.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Tan.hpp"
#include "vr_api_fs.h"
#include "qvk_programs.h"
#include "r_passes.h"
#include "vr_device.hpp"
#include "vr_api_render.h"

namespace qvr::upscale
{
namespace
{

// ---------------------------------------------------------------------------------------------------------------------
// Resources

// An image of its own: the upscaler's output, the target's size (an eye's RGBA8: what the eye images hold; the window's
// RGBA16F: its scene may be float, vr_flat_tonemap), or the window's view warped for it (flatSource).
struct Target
{
    qvk_image image{};
    uint64_t  used{0}; // the core's frame of its last use
    unsigned  made{0}; // times made (again): the window's per seat in flatResolveStats (split_upscale_test)
};

struct Images
{
    // An eye's: the other eye's is read before it is written
    Target eyeUp;
    Target flatSource;
    // audit_pc: the window's upscaled view, one per seat (its tile's size): one shared by the seats' passes was made
    // again twice a frame with tiles of two sizes (three seats, scr_splitlayout 3: the wide tile, then the small ones)
    Target windowUp[MAX_SPLITSEATS];
    // NIS's coefficient tables (NIS_Config.h), 2 x 64 RGBA32F: row = phase, 8 taps in two texels
    qvk_image coefScaler{}, coefUsm{};
};
mem::Device<Images> images;

constexpr int idleFrames = 300; // an image that nothing used for so many frames goes

[[nodiscard]] qvk_image ensureTarget(Target& t, int width, int height, qvk_format format, uint32_t use, const char* name)
{
    const qvk_image_desc desc{.name = name, .format = format, .kind = QVK_2D, .width = width, .height = height, .use = use};
    t.made += qvk_image_ensure(&t.image, &desc) ? 1u : 0u;
    t.used = qvk_frame_number();
    return t.image;
}

void dropIdle(Target& t)
{
    if (t.image.id && t.used + idleFrames < qvk_frame_number())
    {
        qvk_image_destroy(&t.image);
    }
}

[[nodiscard]] qvk_image coefficients(const float (&table)[kPhaseCount][kFilterSize], const char* name)
{
    constexpr int        rows = static_cast<int>(kPhaseCount);
    const qvk_image_desc desc{.name = name, .format = QVK_RGBA32F, .kind = QVK_2D, .width = 2, .height = rows};
    const qvk_image      image = qvk_image_create(&desc);
    qvk_image_write(image, 0, 0, {0, 0, 2, rows}, table, sizeof(table[0]));
    return image;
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
void edgeDrawnPart(qvk_cmd* c, qvk_image source, int layer, int width, int height, int allocatedWidth, int allocatedHeight)
{
    const int x1 = za::min(width + kEdge, allocatedWidth), y1 = za::min(height + kEdge, allocatedHeight);
    if (x1 > width) // the last column, stretched (rows 0 .. height)
    {
        qvk_scale(c, source, 0, layer, {width, 0, x1 - width, height}, source, 0, layer, {width - 1, 0, 1, height}, false);
    }
    if (y1 > height) // the last row with its edge, stretched
    {
        qvk_scale(c, source, 0, layer, {0, height, x1, y1 - height}, source, 0, layer, {0, height - 1, x1, 1}, false);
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

[[nodiscard]] bool blitsOnly(const Settings& s, int width, int height, int imageWidth, int imageHeight)
{
    const bool upscaling = width < imageWidth && height < imageHeight;
    const bool native    = width == imageWidth && height == imageHeight;
    const bool filtered  = s.mode == kFsr || s.mode == kNis;
    return !(upscaling && filtered) && !(native && s.sharpenAtNative);
}

constexpr qvk_state easuState{.program = QVK_FSR_EASU, .vertex = QVK_V_NONE, .cull = QVK_CULL_NONE, .z = QVK_Z_OFF};
constexpr qvk_state composeState{.program = QVK_UPSCALE_COMPOSE, .vertex = QVK_V_NONE, .cull = QVK_CULL_NONE, .z = QVK_Z_OFF};

// The colours that are resampled: the bottom left width x height of an image's layer.
struct Source
{
    qvk_image image{};
    int       layer{0};
    int       width{0}, height{0};
    int       allocatedWidth{0}, allocatedHeight{0};
};

// The upscaler's image, to.w x to.h, written within the box x0 <= x < x1, y0 <= y < y1: FSR's EASU.
void easuPass(qvk_stream stream, const Source& from, qvk_tex source, qvk_image up, const Lens& l, float reach, qvk_rect box)
{
    const qvk_image_desc out = *qvk_image_info(up);
    float                con[16];
    easuConstants(static_cast<float>(from.width),
                  static_cast<float>(from.height),
                  static_cast<float>(from.allocatedWidth),
                  static_cast<float>(from.allocatedHeight),
                  static_cast<float>(out.width),
                  static_cast<float>(out.height),
                  con);
    const qvk_block_fsr_easu block{
        .Con0    = {con[0], con[1], con[2], con[3]},
        .Con1    = {con[4], con[5], con[6], con[7]},
        .Con2    = {con[8], con[9], con[10], con[11]},
        .Con3    = {con[12], con[13], con[14], con[15]},
        .Lens    = {l.centre.x, l.centre.y, 1.f / l.pixelsPerTangent.x, 1.f / l.pixelsPerTangent.y},
        .Reach   = reach,
        .Source_ = source,
    };
    const qvk_pass pass{.name = "fsr easu", .color = {{.image = up, .load = QVK_DISCARD}}, .area = box};
    if (qvk_cmd* const c = R_BeginPass(stream, &pass, 1, nullptr))
    {
        constexpr qvk_view none{};
        qvk_set_view(c, &none);
        gfx::fullscreen(c, easuState, block);
        R_EndPass(c);
    }
}

// ... NIS's blocks over that box.
void nisDispatch(qvk_stream stream, const NISConfig& config, bool window, qvk_tex source, qvk_image up, qvk_rect box)
{
    if (!images.coefScaler.id)
    {
        images.coefScaler = coefficients(coef_scale, "vr nis scaler coefficients");
        images.coefUsm    = coefficients(coef_usm, "vr nis usm coefficients");
    }
    // Match upscale/nis.comp. The Quest pack uses 13,424 bytes of workgroup
    // storage at 32 x 12 instead of 21,776 at 32 x 24.
#ifdef __ANDROID__
    constexpr int blockWidth = 32, blockHeight = 12;
#else
    constexpr int blockWidth = 32, blockHeight = 24;
#endif
    const int           bx0 = box.x / blockWidth, by0 = box.y / blockHeight;
    const int           bx1 = (box.x + box.w + blockWidth - 1) / blockWidth;
    const int           by1 = (box.y + box.h + blockHeight - 1) / blockHeight;
    const qvk_block_nis block{
        .kDetectRatio        = config.kDetectRatio,
        .kDetectThres        = config.kDetectThres,
        .kMinContrastRatio   = config.kMinContrastRatio,
        .kRatioNorm          = config.kRatioNorm,
        .kContrastBoost      = config.kContrastBoost,
        .kEps                = config.kEps,
        .kSharpStartY        = config.kSharpStartY,
        .kSharpScaleY        = config.kSharpScaleY,
        .kSharpStrengthMin   = config.kSharpStrengthMin,
        .kSharpStrengthScale = config.kSharpStrengthScale,
        .kSharpLimitMin      = config.kSharpLimitMin,
        .kSharpLimitScale    = config.kSharpLimitScale,
        .kScaleX             = config.kScaleX,
        .kScaleY             = config.kScaleY,
        .kDstNormX           = config.kDstNormX,
        .kDstNormY           = config.kDstNormY,
        .kSrcNormX           = config.kSrcNormX,
        .kSrcNormY           = config.kSrcNormY,
        .BlockOffsetX        = bx0,
        .BlockOffsetY        = by0,
        .in_texture_         = source,
        .coef_scaler_        = qvk_sample(images.coefScaler, QVK_NEAREST),
        .coef_usm_           = qvk_sample(images.coefUsm, QVK_NEAREST),
    };
    const qvk_bind_image    out{.slot = 7, .image = up};
    const qvk_dispatch_desc dispatch{
        .program   = static_cast<uint16_t>(QVK_NIS_AT(window ? 1 : 0)),
        .block     = &block,
        .blocksize = sizeof(block),
        .images    = &out,
        .numimages = 1,
        .x         = static_cast<uint32_t>(bx1 - bx0),
        .y         = static_cast<uint32_t>(by1 - by0),
        .z         = 1,
    };
    qvk_dispatch(qvk_stream_cmd(stream), &dispatch);
}

// A resample's work before the draw into `to` (a corner and a size) of its target, for an eye or the window, within the
// lens circle `radius` (a tangent; 0: everywhere) about `l` (in `to`): no pass of `stream` open. True: composeState
// with `block` draws it; false: the part only wants scaling into `to` (blitsOnly).
[[nodiscard]] bool filter(const Settings&            s,
                          const Lens&                l,
                          float                      radius,
                          qvk_stream                 stream,
                          const Source&              from,
                          qvk_rect                   to,
                          qvk_block_upscale_compose& block)
{
    edgeDrawnPart(qvk_stream_cmd(stream), from.image, from.layer, from.width, from.height, from.allocatedWidth, from.allocatedHeight);
    if (blitsOnly(s, from.width, from.height, to.w, to.h))
    {
        return false;
    }
    const bool upscaling = from.width < to.w && from.height < to.h;
    const bool native    = from.width == to.w && from.height == to.h;
    int        mode      = native ? kFsr : s.mode; // (native: sharpening alone: RCAS, whichever upscaler is chosen)
    NISConfig  config{};
    // NIS's own slider at half ours: its 0.5 oversharpens (dark halos by text) where FSR's RCAS at our 0.5 doesn't.
    if (mode == kNis &&
        !NVScalerUpdateConfig(config,
                              0.5f * s.sharpness,
                              0,
                              0,
                              from.width,
                              from.height,
                              from.allocatedWidth,
                              from.allocatedHeight,
                              0,
                              0,
                              to.w,
                              to.h,
                              to.w,
                              to.h))
    {
        mode = kFsr; // NIS scales by 1 to 2 per side only: FSR instead
    }

    // The circle (and a band of 8% of its radius fading to bilinear), and the box around it that the upscaler covers,
    // with room for RCAS's neighbours.
    const glm::vec2 invPpt = 1.f / l.pixelsPerTangent;
    const float     margin = 3.f * za::max(invPpt.x, invPpt.y); // 3 pixels, as a tangent
    int             x0 = 0, y0 = 0, x1 = to.w, y1 = to.h;
    if (radius > 0.f)
    {
        const glm::vec2 half = (radius + margin) * l.pixelsPerTangent;
        x0                   = za::clamp(static_cast<int>(za::floor(l.centre.x - half.x)), 0, to.w);
        x1                   = za::clamp(static_cast<int>(za::ceil(l.centre.x + half.x)), 0, to.w);
        y0                   = za::clamp(static_cast<int>(za::floor(l.centre.y - half.y)), 0, to.h);
        y1                   = za::clamp(static_cast<int>(za::ceil(l.centre.y + half.y)), 0, to.h);
    }

    // (bilinear and clamped: EASU's gathers and NIS's taps at the edges, the bilinear outside the circle)
    const qvk_view_of layer{.layer = from.layer, .layers = 1};
    const qvk_tex     source   = qvk_sample_part(from.image, QVK_LINEAR, &layer);
    qvk_tex           upscaled = source; // at render scale 1: RCAS straight on the post-processed image
    if (upscaling && x1 > x0 && y1 > y0)
    {
        Target&         t = s.window ? images.windowUp[za::clamp(CL_SeatIndex(), 0, MAX_SPLITSEATS - 1)] : images.eyeUp;
        const qvk_image up = ensureTarget(t,
                                          to.w,
                                          to.h,
                                          s.window ? QVK_RGBA16F : QVK_RGBA8,
                                          mode == kFsr ? QVK_DRAWN : QVK_STORED,
                                          s.window ? "vr upscaled window" : "vr upscaled eye");
        const qvk_rect  box{x0, y0, x1 - x0, y1 - y0};
        if (mode == kFsr)
        {
            easuPass(stream, from, source, up, l, radius > 0.f ? radius + margin : 0.f, box);
        }
        else
        {
            nisDispatch(stream, config, s.window, source, up, box);
        }
        upscaled = qvk_sample(up, QVK_NEAREST);
    }

    // RCAS (FSR, or sharpening alone at scale 1), or NIS's result as it is; bilinear outside the circle.
    block = {
        .Lens   = {l.centre.x, l.centre.y, invPpt.x, invPpt.y},
        .Radius = {radius, radius * 0.92f},
        // (the image's pixels to the source's uv: its drawn part over its texture, 1 when whole)
        .InvSize       = {(static_cast<float>(from.width) / static_cast<float>(from.allocatedWidth)) / to.w,
                          (static_cast<float>(from.height) / static_cast<float>(from.allocatedHeight)) / to.h},
        .Offset        = {static_cast<float>(to.x), static_cast<float>(to.y)},
        .RcasSharpness = rcasConstant(s.sharpness),
        .Mode          = mode == kFsr && s.sharpness > 0.f ? 1 : 0,
        .Source_       = source,
        .Up_           = upscaled,
    };
    return true;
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
    if (!host_initialized || framebufs.scene_width <= 0 || za::max(flatScaleWanted(), 1.f) == framebufs.scene_factor)
    {
        return;
    }
    R_SizeWindowTargets();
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

bool nearest()
{
    return modeOf(vr_upscale) == kNearest;
}

bool prepareEye(int eye, qvk_image source, int layer, int width, int height, qvk_rect to, qvk_block_upscale_compose& block)
{
    const qvk_image_desc allocated = *qvk_image_info(source);
    return filter(eyeSettings(),
                  lens(eye, to.w, to.h),
                  radiusTangent(),
                  QVK_EYES,
                  {source, layer, width, height, allocated.width, allocated.height},
                  to,
                  block);
}

void drawEye(qvk_cmd* c, const qvk_block_upscale_compose& block)
{
    gfx::fullscreen(c, composeState, block);
}

void releaseTargets()
{
    qvk_image_destroy(&images.eyeUp.image);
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
    r.targetsMade      = images.windowUp[seat].made;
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

// ... the image the warp draws the view into, at its own size (from the corner of one allocw x alloch: the scene
// targets' size, so splitscreen tiles of other sizes share it).
extern "C" qvk_image VR_FlatUpscaleSource(int allocw, int alloch)
{
    return upscale::ensureTarget(upscale::images.flatSource, allocw, alloch, QVK_RGBA16F, QVK_DRAWN | QVK_COPIED, "vr window view to upscale");
}

// ... and resampled into (x, y, w, h) of `target` (the composite, the window's, or what the flat look reads), the HUD
// and menus drawn over it after: from `from` (the scene's colour, or DLSS's output), or the warp's copy (flatSource)
// when there is none.
extern "C" void VR_FlatUpscaleResolve(
    qvk_image from,
    int       srcw,
    int       srch,
    int       allocw,
    int       alloch,
    qvk_image target,
    int       x,
    int       y,
    int       w,
    int       h)
{
    const upscale::Lens       l{{0.5f * w, 0.5f * h}, {0.5f * w, 0.5f * h}};
    const upscale::Settings   s = upscale::windowSettings();
    const upscale::Source     source{from.id ? from : upscale::images.flatSource.image, 0, srcw, srch, allocw, alloch};
    const qvk_rect            to{x, y, w, h};
    qvk_block_upscale_compose block;
    if (!upscale::filter(s, l, 0.f, QVK_VIEWS, source, to, block))
    {
        qvk_scale(qvk_stream_cmd(QVK_VIEWS), target, 0, 0, to, source.image, 0, 0, {0, 0, srcw, srch}, s.mode != upscale::kNearest);
    }
    else
    {
        const qvk_pass pass{.name = "upscale compose", .color = {{.image = target, .load = QVK_DISCARD}}, .area = to};
        if (qvk_cmd* const c = R_BeginPass(QVK_VIEWS, &pass, 1, nullptr))
        {
            constexpr qvk_view none{};
            qvk_set_view(c, &none);
            gfx::fullscreen(c, upscale::composeState, block);
            R_EndPass(c);
        }
    }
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
                                        r.direct + (from.id ? 1u : 0u)};
    }
}

// Between the passes, after a view: the images that no resample used for some seconds go. (The resamples themselves
// want the finished picture: they come after the post-process, R_WarpScaleView and the eyes' own pass.)
extern "C" void VR_Upscale_Between(r_view_t* /* v */)
{
    for (upscale::Target& t : upscale::images.windowUp)
    {
        upscale::dropIdle(t);
    }
    upscale::dropIdle(upscale::images.flatSource);
    upscale::dropIdle(upscale::images.eyeUp);
}
