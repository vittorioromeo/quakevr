// vr_flatlook.cpp -- see vr_flatlook.hpp.

#include "vr_flatlook.hpp"
#include "vr_bloom.hpp"
#include "vr_flathdr.hpp"
#include "tunables/vr_tunables_flat.hpp"
#include "cvars/vr_cvars_flat.hpp"
#include "cvar.h"
#include "cmd.h"
#include "console.h"
#include "glquake.h"
#include "host.h"
#include "qvk_programs.h"
#include "r_passes.h"
#include "vr_seat.hpp"
#include "vr_flatplay.hpp"
#include "vr_flatsight.hpp"
#include "vr_gfx.hpp"
#include "vr_glutil.hpp"
#include "vr_profile.hpp"
#include "vr_stereo.hpp"
#include "vr_tonemap.hpp" // the eyes' tone curve's knee and white point, used here too

#include "Zancle/Math/Clamp.hpp"
#include "vr_api_render.h"

namespace qvr::flatlook
{
namespace
{

// The pass (Quake/shaders/post/flatlook.frag): the view's copy (Scene, at 0,0) back into the window's target at
// Rect.xy, the glow added, graded and vignetted. The colours are Quake's as shown (gamma-encoded; the window's own
// gamma and contrast come after, in R_PostProcess). Tone mapping (vr_flat_tonemap: Tone.x 1, a float scene up to
// tonemap::sceneMax): the eyes' curve with their knee and white point rolls the top off, once: at the grade's exposure
// in the grade, at 1 in what the grade's strength blends from. Without it (Quake's clamp: an 8-bit scene) the grade's
// own roll-off of what its exposure pushes past 1. The grade: exposure (its top rolled off by the eyes' tone curve,
// QvrTonemap); shadows (a black point raised: crushed; or the blacks lifted); an S curve about mid grey of slope
// `contrast` there, black and white kept; a split tone by brightness (highlights towards amber, shadows towards blue,
// luma about kept); saturation about the luma; all of it blended in by its strength. The vignette darkens the corners,
// its edge the screen's shape (the middles of the sides get the part of it the size reaches). The zoom aim's visor look
// (Visor.x > 0: vr_flat_zoom_visor while a gun with no sights zooms; flatsight::zoomVisor): the lens's edge, red and
// blue a pixel or two apart (more as it engages: Visor.y, 1 falling to 0), darkened towards the visor's cool tint and
// lined like its panels (vr_flat_visor_crt's scanlines); four thin corner brackets round the middle; as it engages, a
// scan line sweeping down and a shimmer of lines.
constexpr qvk_state lookState{.program = QVK_FLAT_LOOK, .vertex = QVK_V_NONE, .cull = QVK_CULL_NONE};

// The three-seat layout alternates wide and narrow views each frame.
struct Copy
{
    qvk_image image{};
    uint64_t  used{};
};
Copy      copy[seat::maxSeats]; // seat-shared: scratch for each tile
long long passCount   = 0;      // seat-shared: the look pass's counter
bool      windowFloat = false;  // seat-shared: the window's targets were last made float (windowSceneFormat)

// vr_flat_tonemap changed: the window's targets made again in the format it asks for (as vid_fsaa's change does).
void onToneChanged(cvar_t* /*var*/)
{
    if (!host_initialized || !flatplay::windowFlat() || windowFloat == (vr_flat_tonemap.value > 0.f))
    {
        return;
    }
    R_SizeWindowTargets();
}

[[nodiscard]] float gradeStrength()
{
    return za::clamp(vr_flat_grade.value, 0.f, 1.f);
}

[[nodiscard]] float vignetteStrength()
{
    return za::clamp(vr_flat_vignette.value, 0.f, 1.f);
}

void info_f()
{
    Con_Printf("vr_flatlook_info: passes %lld, active %d, flatscreen play %d, float scene %d\n",
               passCount,
               active() ? 1 : 0,
               flatplay::active() ? 1 : 0,
               floatScene() ? 1 : 0);
}

// The view's copy at its size, in the window's scene's own format, and an array of one layer as a view's own images are
// (the look and the glow read either).
qvk_image ensureCopy(int seatIndex, int w, int h)
{
    const qvk_image_desc d{.name = "vr flat look copy",
                           .format = floatScene() ? QVK_RGBA16F // (the float scene's top kept for the curve and the glow)
                                                  : QVK_RGB10A2,
                           .kind   = QVK_2D_ARRAY,
                           .width  = w,
                           .height = h,
                           .layers = 1,
                           .use    = QVK_DRAWN | QVK_COPIED};
    auto& tile = copy[seatIndex];
    qvk_image_ensure(&tile.image, &d);
    tile.used = qvk_frame_number();
    return tile.image;
}

// Whether this view gets the pass: the window's, never an eye's or a teleporter's offscreen camera.
[[nodiscard]] bool drawn()
{
    const vrect_t& view = r_refdef.vrect;
    return active() && !stereo::isRenderingEye() && !VR_PortalDrawing() && R_NeedsPostprocess() && view.width >= 16 &&
           view.height >= 16;
}

void put(float (&to)[4], float x, float y, float z, float w)
{
    to[0] = x;
    to[1] = y;
    to[2] = z;
    to[3] = w;
}

// The pass, after the view is drawn (R_RenderView, after R_WarpScaleView): x, y, w, h the view's rectangle in the
// window's target; `view`: the texture that holds it already, from its corner and w x h (0: in the window's target). In
// QVK_VIEWS, as the scene is: the view's tint (V_PolyBlend) comes after it in the same stream.
void apply(int seatIndex, qvk_tex view, int x, int y, int w, int h)
{
    QVR_GPU_PROFILE("flat look");
    const bool      tone   = floatScene();
    const qvk_image target = R_WindowTarget();
    if (!view)
    {
        const qvk_image copy = ensureCopy(seatIndex, w, h);
        qvk_copy(qvk_stream_cmd(QVK_VIEWS), copy, 0, 0, 0, 0, target, 0, 0, qvk_rect{x, y, w, h});
        view = qvk_sample(copy, QVK_LINEAR);
    }
    const qvk_image glow = bloom::makeFlat(seatIndex, view, w, h, za::clamp(vr_flat_bloom.value, 0.f, 2.f));

    qvk_block_flat_look b{.GlowOn = glow.id ? 1.f : 0.f, .Scene_ = view, .Glow_ = glow.id ? qvk_sample(glow, QVK_LINEAR) : 0};
    put(b.Grade,
        gradeStrength(),
        za::clamp(vr_flat_grade_warmth.value, -2.f, 2.f),
        za::clamp(vr_flat_grade_saturation.value, 0.f, 3.f),
        za::clamp(vr_flat_grade_contrast.value, 0.25f, 3.f));
    put(b.Grade2,
        za::clamp(vr_flat_grade_shadows.value, -1.f, 1.f),
        za::clamp(vr_flat_grade_exposure.value, 0.25f, 4.f),
        vignetteStrength(),
        za::clamp(vr_flat_vignette_size.value, 0.05f, 1.f));
    put(b.Rect, static_cast<float>(x), static_cast<float>(y), 1.f / static_cast<float>(w), 1.f / static_cast<float>(h));
    // (flathdr: the curve's top the screen's peak, in Quake's gamma-encoded units of paper white)
    const bool hdr = tone && flathdr::on();
    put(b.Tone,
        hdr    ? flathdr::sceneTop()
        : tone ? 1.f
               : 0.f,
        tonemap::knee,
        tonemap::white,
        hdr ? za::clamp(vr_flat_hdr_emissive.value, 0.f, 4.f) : 0.f);
    float       shimmer = 0.f;
    const float visor   = flatsight::zoomVisor(shimmer);
    put(b.Visor, visor, shimmer, 0.f, static_cast<float>(w) / static_cast<float>(h));

    const qvk_pass p{.name = "flat look", .color = {{.image = target, .load = QVK_DISCARD}}, .area = {x, y, w, h}};
    const qvk_view none{};
    qvk_cmd* const c = R_BeginPass(QVK_VIEWS, &p, 1, nullptr);
    qvk_set_view(c, &none);
    gfx::fullscreen(c, lookState, b);
    R_EndPass(c);
    ++passCount;
}

} // namespace

bool active()
{
    float shimmer = 0.f;
    return flatplay::active() && (gradeStrength() > 0.f || vignetteStrength() > 0.f || vr_flat_bloom.value > 0.f ||
                                  floatScene() || flatsight::zoomVisor(shimmer) > 0.f);
}

unsigned windowSceneFormat(const unsigned format)
{
    windowFloat = flatplay::windowFlat() && vr_flat_tonemap.value > 0.f; // (mixedseats: the desk seat's view too)
    return windowFloat ? QVK_RGBA16F : format;
}

bool floatScene()
{
    return windowFloat && flatplay::active();
}

void init()
{
    Cmd_AddCommand("vr_flatlook_info", info_f);
    Cvar_SetCallback(&vr_flat_tonemap, onToneChanged);
}

} // namespace qvr::flatlook

using namespace qvr;

// R_NeedsPostprocess: flatscreen play's look draws into the post-process's target.
extern "C" int VR_FlatLook(void)
{
    return flatlook::active() ? 1 : 0;
}

// R_RenderView, after R_WarpScaleView: the window's view (never an eye's or a teleporter's offscreen camera) graded.
// `texture`: R_WarpScaleView's, the view already where the look reads it (0: it is in the window's target).
extern "C" void VR_FlatLookApply(int seatIndex, qvk_tex texture)
{
    if (!flatlook::drawn())
    {
        return;
    }
    const vrect_t& view = r_refdef.vrect;
    const int      x    = glx + view.x;
    const int      y    = gly + glheight - view.y - view.height;
    flatlook::apply(seatIndex, texture, x, y, view.width, view.height);
}

// R_WarpScaleView: the image (its corner the view's, the view's size) to draw the window's view into instead of the
// window's target when the look is the next to touch it: the look reads it there (`texture`), with no copy of its own.
// `texture` 0: the window's target, as without the look (no look, or the gate's picture is drawn over the view first).
extern "C" qvk_image VR_FlatLookSource(int seatIndex, qvk_tex* texture)
{
    *texture            = 0;
    const vrect_t& view = r_refdef.vrect;
    if (!flatlook::drawn() || VR_GateTransitionDraws())
    {
        return {};
    }
    const qvk_image copy = flatlook::ensureCopy(seatIndex, view.width, view.height);
    *texture             = qvk_sample(copy, QVK_LINEAR);
    return copy;
}

extern "C" void VR_TrimFlatLookTargets(unsigned idle)
{
    for (auto& tile : flatlook::copy)
    {
        if (tile.image.id && tile.used + idle < qvk_frame_number())
            qvk_image_destroy(&tile.image);
    }
    bloom::trimFlat(idle);
}
