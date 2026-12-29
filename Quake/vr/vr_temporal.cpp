// Temporal anti-aliasing in the eyes (docs/vr-port/TEMPORAL.md, stages 2a and 2b).
//
// Motion vectors (uv one frame ago minus uv now, from unjittered view-projections; uv in the engine's rows, y up):
// - the camera's: each pixel's point from the depth and the eye's inverse view-projection, projected by the eye's
//   view-projection one frame ago (the resolve's compute pass, below);
// - the models' and the moving brush models' own: their draws with QVK_MOTION write the view's motion target (r_view_t's
//   `motion`, colour 1 of its scene passes, RGBA32F: xy the motion, z the fragment's depth, w the view's stamp). Alias
//   models' vertex shader keeps each vertex's world position in a slot of a buffer (two halves, by frame:
//   VR_TemporalPositions), so the previous frame's position is exactly what was drawn, whatever the vertex path
//   (smoothing, rebuilt swings, dents, the recoil's zero blend); brush models carry their previous matrix. The hands,
//   weapons and body are ordinary alias models in world space, and so is the eye's view-projection: a hand held still
//   in front of the eyes keeps its place in both frames, so head motion does not smear it. A motion texel is used only
//   where its stamp is this eye's and its depth the final depth (nothing opaque drawn over it later).
// - the reactive mask: OIT's stencil bit 2, and bit 4 for the VR particles and the heat haze (QVK_ST_MARK_REACTIVE);
//   liquids' motion texels carry a flag (their animated warp): the resolve trusts the current frame more there.
//
// The resolve (VR_TemporalResolve_Between, after the scene, before the water warp, the view blend, bloom and the tone
// curve): one compute pass per eye: the velocity of the nearest pixel of the 3x3 (Karis 2014), the history at uv +
// motion (Catmull-Rom), rejected off screen or where the previous frame's depth there is nearer than this pixel was
// expected (disocclusion), clipped to the 3x3's variance box in YCoCg (Salvi), blended in a reversible tone curve's
// space (Karis' luminance weighting). Then a fullscreen pass copies it into the scene with the optional sharpening
// (vr_taa_sharpen). The jitter (Halton 2,3, 8 phases, the same in both eyes) moves only the scene's projection: the
// layers submitted to the runtime keep the unjittered pose and field of view.
//
// The histories: each view (an eye, the window's or a splitscreen seat's tile) has two images, one read and the other
// written, in turns. Three frames may be recorded ahead of the GPU, but it runs them one after another, so two are
// enough. A history that isn't the frame's before (new images, a map, another size or setting, a view that wasn't drawn,
// a jump) isn't read: `reset`.
//
// Debug views (vr_temporal_debug): 1 the vectors, 2 the mask and the rejected pixels, 3 the reprojection test (the
// previous frame through the vectors); vr_temporal_error prints the reprojection's error.

#include "q_types.h"
#include "cvar_type.h"
#include "vr_glutil.hpp"
#include "vr_temporal.hpp"
#include "vr_dlss.hpp"
#include "vr_envmap.hpp"
#include "vr_hands.hpp"
#include "vr_seat_ctx.hpp"
#include "cvars/vr_cvars_flat.hpp"
#include "cvars/vr_cvars_misc_s.hpp"
#include "cvars/vr_cvars_misc_t.hpp"
#include "tunables/vr_tunables_misc_t.hpp"
#include "common.h"
#include "mathlib.h"
#include "cvar.h"
#include "cmd.h"
#include "console.h"
#include "screen.h"
#include "render.h"
#include "client.h"
#include "protocol.h"
#include "gl_model.h"
#include "glquake.h"
#include "host.h"
#include "qvk_programs.h"
#include "r_passes.h"
#include "vr_device.hpp"
#include "vr_engine_render.hpp"
#include "vr_flatplay.hpp"
#include "vr_profile.hpp"
#include "vr_spacewarp.hpp"
#include "vr_stereo.hpp"
#include "vr_testkit.hpp"
#include "vr_api_render.h"
#include "vr_api_fs.h"

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/UIntPtrT.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Clamp.hpp"

namespace qvr::temporal
{
namespace
{

// ---------------------------------------------------------------------------------------------------------------------
// State

// An entity's previous frame: an alias model's vertex slots, a brush model's matrix.
struct Slot
{
    const entity_t* ent{nullptr};
    const qmodel_t* model{nullptr};
    long            frame{-1};
    int             verts{0};
    int             skin{0};
    int             base{-1};     // this frame's slot (vertices), in this frame's half
    int             prevBase{-1}; // the previous frame's, in the other half (-1 none)
    float           mat[12]{};    // a brush model's matrix this frame (transposed 4x3, as its instance)
    float           prev[12]{};
};

constexpr int      slotTableSize = 4096; // a power of two
constexpr int      vertsPerHalf  = 1 << 20;
constexpr uint32_t halfBytes     = vertsPerHalf * 16u;
// EyeState's index for flat-screen play's window view (vr_flat_taa), after the two eyes; splitscreen: flatView + the
// seat, each tile its own history (splitdlss)
constexpr int flatView   = 2;
constexpr int flatViews  = MAX_SPLITSEATS;
constexpr int statsViews = flatView + flatViews; // the views' error sums in the stats buffer (4 uints each)

struct EyeState
{
    qvk_image mask{}, denseMotion{}; // DLSS inputs at this seat's render size
    uint64_t  inputsUsed{};
    qvk_image history[2]{};                  // RGBA16F, in turns
    qvk_image depth[2]{};                    // R32F, the distances along the view
    int       drawnWidth{0}, drawnHeight{0}; // the part drawn last time (another: the history anew)
    unsigned resolves{0}; // the TAA's or DLSS's resolves of this view, and those with no history (vr_split_upscale_test)
    unsigned               resets{0};
    int                    cur{0};         // the one that holds the last resolve
    bool                   valid{false};   // ... and may be read
    long                   frame{-1};      // the frame it was last resolved
    long                   setUp{-1};      // ... and that its matrices below are of (VR_TemporalProjection)
    uint64_t               usedFrame{0};   // the core's frame of the last resolve
    float                  viewProj[16]{}; // this frame's, unjittered
    float                  proj[16]{};     // ... its projection alone (frame generation's camera)
    float                  prevViewProj[16]{};
    bool                   havePrev{false};
    vec3_t                 origin{}, angles{}, prevOrigin{}, prevAngles{};
    float                  nearUnits{0.f}, farUnits{0.f}; // this frame's projection's planes (SpaceWarp's depth)
    qvk_data_TemporalBlock block{};                       // this frame's, for the scene's shaders
    bool                   targetsFit{false}; // its motion target was the scene's size (vr_temporal_attachcheck)
};

struct TemporalState
{
    bool frameActive{false}; // the eyes (or the flat window's view) collect this frame
    bool flat{false};        // this frame's view is flat-screen play's window (VR_FlatRenderView), not the eyes
    bool eyeActive{false};   // between beginEye and endEye, collecting
    int  eye{0};
    int  flatEye{flatView}; // the flat view being drawn: flatView + its splitscreen seat
    unsigned viewsBegun{0}; // this frame's views begun so far (a bit an EyeState): one begun again starts the next frame
    long     frameIndex{0};   // the screen's frames (the eyes', the window's, or all splitscreen tiles' at once)
    unsigned flatResolves{0}; // the flat window's TAA resolves (flatTaaResolves)
    int      width{0}, height{0};
    float    jitter[2]{}; // this frame's, in pixels
    // SpaceWarp alone (no TAA, no debug view): the stamps stay within 1..1000.5, exact in a motion target of half floats
    bool     motionHalf{false};
    EyeState eyes[statsViews]; // the left eye, the right, the flat window's view (flatView; splitscreen: one a seat)
    int      posUsed{0};
    bool     taaWas{false};
    int      debugWas{0};
    const qmodel_t*  worldmodel{nullptr};
    za::Vector<Slot> slots[flatViews]; // Allocated per active seat. The two eyes share the first table.

    void clearSlots()
    {
        for (auto& table : slots)
        {
            table.clear();
        }
    }
};
TemporalState temporalState;

// What the views share: each writes it before it reads it.
struct Shared
{
    qvk_image  display{};   // RGBA16F, the debug views (made with the first)
    qvk_buffer positions{}; // the alias models' vertices, two halves
    qvk_buffer stats{};
    uint64_t   displayUsed{0}, positionsUsed{0}; // the core's frames
};
mem::Device<Shared> shared;

testkit::Tally attachTally; // vr_temporal_attachcheck's checks

const qvk_state applyState{.program = QVK_TAA_APPLY, .vertex = QVK_V_NONE, .cull = QVK_CULL_NONE, .z = QVK_Z_OFF};

} // namespace

// ---------------------------------------------------------------------------------------------------------------------
// Helpers

void mul4(const float* a, const float* b, float* out) // out = a * b, column-major (MatrixMultiply's)
{
    for (int c = 0; c < 4; c++)
    {
        for (int r = 0; r < 4; r++)
        {
            out[c * 4 + r] = a[0 * 4 + r] * b[c * 4 + 0] + a[1 * 4 + r] * b[c * 4 + 1] + a[2 * 4 + r] * b[c * 4 + 2] +
                             a[3 * 4 + r] * b[c * 4 + 3];
        }
    }
}

bool invert4(const float* m, float* out)
{
    float inv[16];
    inv[0]  = m[5] * m[10] * m[15] - m[5] * m[11] * m[14] - m[9] * m[6] * m[15] + m[9] * m[7] * m[14] +
              m[13] * m[6] * m[11] - m[13] * m[7] * m[10];
    inv[4]  = -m[4] * m[10] * m[15] + m[4] * m[11] * m[14] + m[8] * m[6] * m[15] - m[8] * m[7] * m[14] -
              m[12] * m[6] * m[11] + m[12] * m[7] * m[10];
    inv[8]  = m[4] * m[9] * m[15] - m[4] * m[11] * m[13] - m[8] * m[5] * m[15] + m[8] * m[7] * m[13] +
              m[12] * m[5] * m[11] - m[12] * m[7] * m[9];
    inv[12] = -m[4] * m[9] * m[14] + m[4] * m[10] * m[13] + m[8] * m[5] * m[14] - m[8] * m[6] * m[13] -
              m[12] * m[5] * m[10] + m[12] * m[6] * m[9];
    inv[1]  = -m[1] * m[10] * m[15] + m[1] * m[11] * m[14] + m[9] * m[2] * m[15] - m[9] * m[3] * m[14] -
              m[13] * m[2] * m[11] + m[13] * m[3] * m[10];
    inv[5]  = m[0] * m[10] * m[15] - m[0] * m[11] * m[14] - m[8] * m[2] * m[15] + m[8] * m[3] * m[14] +
              m[12] * m[2] * m[11] - m[12] * m[3] * m[10];
    inv[9]  = -m[0] * m[9] * m[15] + m[0] * m[11] * m[13] + m[8] * m[1] * m[15] - m[8] * m[3] * m[13] -
              m[12] * m[1] * m[11] + m[12] * m[3] * m[9];
    inv[13] = m[0] * m[9] * m[14] - m[0] * m[10] * m[13] - m[8] * m[1] * m[14] + m[8] * m[2] * m[13] +
              m[12] * m[1] * m[10] - m[12] * m[2] * m[9];
    inv[2]  = m[1] * m[6] * m[15] - m[1] * m[7] * m[14] - m[5] * m[2] * m[15] + m[5] * m[3] * m[14] +
              m[13] * m[2] * m[7] - m[13] * m[3] * m[6];
    inv[6]  = -m[0] * m[6] * m[15] + m[0] * m[7] * m[14] + m[4] * m[2] * m[15] - m[4] * m[3] * m[14] -
              m[12] * m[2] * m[7] + m[12] * m[3] * m[6];
    inv[10] = m[0] * m[5] * m[15] - m[0] * m[7] * m[13] - m[4] * m[1] * m[15] + m[4] * m[3] * m[13] +
              m[12] * m[1] * m[7] - m[12] * m[3] * m[5];
    inv[14] = -m[0] * m[5] * m[14] + m[0] * m[6] * m[13] + m[4] * m[1] * m[14] - m[4] * m[2] * m[13] -
              m[12] * m[1] * m[6] + m[12] * m[2] * m[5];
    inv[3]  = -m[1] * m[6] * m[11] + m[1] * m[7] * m[10] + m[5] * m[2] * m[11] - m[5] * m[3] * m[10] -
              m[9] * m[2] * m[7] + m[9] * m[3] * m[6];
    inv[7]  = m[0] * m[6] * m[11] - m[0] * m[7] * m[10] - m[4] * m[2] * m[11] + m[4] * m[3] * m[10] +
              m[8] * m[2] * m[7] - m[8] * m[3] * m[6];
    inv[11] = -m[0] * m[5] * m[11] + m[0] * m[7] * m[9] + m[4] * m[1] * m[11] - m[4] * m[3] * m[9] -
              m[8] * m[1] * m[7] + m[8] * m[3] * m[5];
    inv[15] = m[0] * m[5] * m[10] - m[0] * m[6] * m[9] - m[4] * m[1] * m[10] + m[4] * m[2] * m[9] + m[8] * m[1] * m[6] -
              m[8] * m[2] * m[5];
    const double det = static_cast<double>(m[0]) * inv[0] + static_cast<double>(m[1]) * inv[4] +
                       static_cast<double>(m[2]) * inv[8] + static_cast<double>(m[3]) * inv[12];
    if (det == 0.0)
    {
        return false;
    }
    const float r = static_cast<float>(1.0 / det);
    for (int i = 0; i < 16; i++)
    {
        out[i] = inv[i] * r;
    }
    return true;
}

namespace
{

[[nodiscard]] float halton(int index, int base)
{
    float f = 1.f, r = 0.f;
    while (index > 0)
    {
        f /= static_cast<float>(base);
        r += f * static_cast<float>(index % base);
        index /= base;
    }
    return r;
}

[[nodiscard]] bool debugging()
{
    return vr_temporal_debug.value != 0.f;
}

[[nodiscard]] bool taaOn()
{
    // (flat DLSS takes the TAA's jitter and inputs, and resolves in its place: vr_dlss.cpp)
    return (temporalState.flat ? vr_flat_taa.value != 0.f || dlss::active() : vr_taa.value != 0.f) && !debugging();
}

// Collecting the view being set up: the eye's (not the spectator camera's), or the flat window's; never a teleporter's
// offscreen view drawn for it (VR_PortalDrawing: no jitter, no motion, no resolve into the view's history).
[[nodiscard]] bool collecting()
{
    if (!temporalState.eyeActive || VR_PortalDrawing())
    {
        return false;
    }
    return temporalState.flat ? !stereo::isRenderingEye() : stereo::isRenderingEye() && !stereo::isSpectator();
}

// The state of a view that collects in this frame: set up since it began, one eye, with a motion target. Null: it has
// none (a view of both eyes, a gate's, a camera's).
[[nodiscard]] EyeState* stateOf(const r_view_t& v)
{
    if (!temporalState.frameActive || v.eyes != 1 || !v.motion.id ||
        v.kind != (temporalState.flat ? R_VIEW_FLAT : R_VIEW_EYE))
    {
        return nullptr;
    }
    EyeState& e = temporalState.eyes[temporalState.flat ? temporalState.flatEye : v.eye & 1];
    return e.setUp == temporalState.frameIndex ? &e : nullptr;
}

void release(EyeState& e)
{
    for (int i = 0; i < 2; i++)
    {
        qvk_image_destroy(&e.history[i]);
        qvk_image_destroy(&e.depth[i]);
    }
    e.valid = false;
}

// True: it was made anew, black.
bool ensureImage(qvk_image& image, const char* name, qvk_format format, int width, int height)
{
    const qvk_image_desc desc{.name = name, .format = format, .kind = QVK_2D, .width = width, .height = height, .use = QVK_STORED};
    if (!qvk_image_ensure(&image, &desc))
    {
        return false;
    }
    constexpr float black[4] = {0.f, 0.f, 0.f, 0.f};
    qvk_image_clear(image, black);
    return true;
}

// A view's history at width x height (another size: anew, and not to be read before it is written).
void ensureHistory(EyeState& e, int width, int height)
{
    bool made = false;
    for (int i = 0; i < 2; i++)
    {
        made |= ensureImage(e.history[i], "taa history", QVK_RGBA16F, width, height);
        made |= ensureImage(e.depth[i], "taa history depth", QVK_R32F, width, height);
    }
    e.valid = e.valid && !made;
}

void ensureBuffers()
{
    if (!shared.positions.id)
    {
        shared.positions = qvk_buffer_create("taa model positions", 2 * halfBytes, nullptr);
        temporalState.clearSlots(); // (nothing of a frame before is in there)
    }
    if (!shared.stats.id)
    {
        constexpr za::U32 zero[statsViews * 4] = {};
        shared.stats                           = qvk_buffer_create("taa stats", sizeof(zero), zero);
    }
    shared.positionsUsed = qvk_frame_number();
}

// What no view used for some seconds goes: TAA switched off, a seat left, the headset put down.
void dropIdle(unsigned idleFrames)
{
    const uint64_t now  = qvk_frame_number();
    const auto     idle = [now, idleFrames](uint64_t used) { return used + idleFrames < now; };
    for (EyeState& e : temporalState.eyes)
    {
        if (e.history[0].id && idle(e.usedFrame))
        {
            release(e);
        }
        if (e.mask.id && idle(e.inputsUsed))
        {
            qvk_image_destroy(&e.mask);
            qvk_image_destroy(&e.denseMotion);
        }
    }
    if (shared.display.id && idle(shared.displayUsed))
    {
        qvk_image_destroy(&shared.display);
    }
    if (shared.positions.id && idle(shared.positionsUsed))
    {
        qvk_buffer_destroy(&shared.positions);
    }
}

// The entity's slot this frame (shifting the last frame's into prev); nullptr if the table is full.
Slot* slotFor(const entity_t* e)
{
    auto& slots = temporalState.slots[temporalState.flat ? temporalState.flatEye - flatView : 0];
    if (slots.size() != slotTableSize)
    {
        slots.resize(slotTableSize);
    }
    const za::UIntPtrT key   = reinterpret_cast<za::UIntPtrT>(e);
    int                i     = static_cast<int>(((key >> 4) * 2654435761u) & (slotTableSize - 1));
    Slot*              reuse = nullptr;
    for (int n = 0; n < slotTableSize; n++, i = (i + 1) & (slotTableSize - 1))
    {
        Slot& s = slots[static_cast<za::SizeT>(i)];
        if (s.ent == e)
        {
            return &s;
        }
        if (!s.ent)
        {
            break;
        }
        if (!reuse && s.frame < temporalState.frameIndex - 1)
        {
            reuse = &s;
        }
    }
    if (!reuse)
    {
        reuse = &slots[static_cast<za::SizeT>(i)];
        if (reuse->ent)
        {
            return nullptr;
        }
    }
    *reuse     = Slot{};
    reuse->ent = e;
    return reuse;
}

} // namespace

// ---------------------------------------------------------------------------------------------------------------------

bool halfMotion()
{
    return temporalState.motionHalf;
}

bool wanted()
{
    return vr_taa.value != 0.f || debugging() || spacewarp::frameOn();
}

float eyeFsaa(float fsaa)
{
    return wanted() ? 0.f : fsaa;
}

bool flatWanted()
{
    // (splitscreen: each seat's tile its own history, splitdlss; mixedseats: the eyes have theirs, the desk view none yet)
    return (vr_flat_taa.value != 0.f || dlss::active()) && flatplay::active() && flatViewsCollect();
}

bool flatViewsCollect()
{
    // SCR_ViewsDrawn adds the desk player to at least one other view.
    return CL_SeatDesk() <= 0;
}

int windowSamples(int samples)
{
    return msaaOffReason(false) ? 1 : samples;
}

const char* msaaOffReason(bool vr)
{
    constexpr const char* taa = "Off while Temporal Antialiasing (TAA) is on: TAA smooths the edges in its place.";
    if (vr)
    {
        return vr_taa.value != 0.f ? taa : nullptr;
    }
    if (!flatplay::flagGiven() || !flatViewsCollect())
    {
        return nullptr;
    }
    // (DLSS only when it can run (the cheap checks: the targets are made before NGX starts): else Upscaling DLSS acts
    // as FSR and MSAA stays)
    if (dlss::chosen(false))
    {
        return "Off while Upscaling is DLSS: DLSS smooths the edges in its place.";
    }
    return vr_flat_taa.value != 0.f ? taa : nullptr;
}

unsigned flatTaaResolves()
{
    return temporalState.flatResolves;
}

FlatViewStats flatViewStats(int seat)
{
    if (seat < 0 || seat >= flatViews)
    {
        return {};
    }
    const EyeState& e = temporalState.eyes[flatView + seat];
    return {e.resolves, e.resets, e.drawnWidth, e.drawnHeight};
}

namespace
{

// The frame's views (the eyes, or the flat window's; splitscreen: each seat's tile, `seat`): the jitter, the models'
// positions. `flat` the window. `width` x `height` the part of the view drawn. A view begun twice: the next frame (the
// tiles share one: the same jitter, the models' positions kept apart by seat).
void begin(int width, int height, int samples, bool flat, int seat = 0)
{
    const int      first    = flat ? flatView + za::clamp(seat, 0, flatViews - 1) : 0;
    const unsigned bit      = 1u << first;
    const bool     newFrame = !temporalState.viewsBegun || (temporalState.viewsBegun & bit) != 0;
    if (newFrame)
    {
        temporalState.frameIndex++;
        temporalState.viewsBegun = 0;
    }
    temporalState.viewsBegun |= bit;
    temporalState.flatEye     = flat ? first : flatView;
    temporalState.flat        = flat;
    temporalState.frameActive = (flat ? flatWanted() : wanted()) && samples <= 1 && width > 0 && height > 0;
    if (!temporalState.frameActive)
    {
        return;
    }
    if (cl.worldmodel != temporalState.worldmodel) // a new map: no entity's previous frame, no history
    {
        temporalState.worldmodel = cl.worldmodel;
        temporalState.clearSlots();
        for (EyeState& e : temporalState.eyes)
        {
            e.valid    = false;
            e.havePrev = false;
        }
    }
    const bool taa = taaOn();
    if (taa != temporalState.taaWas || static_cast<int>(vr_temporal_debug.value) != temporalState.debugWas)
    {
        for (EyeState& e : temporalState.eyes)
        {
            e.valid = false;
        }
        temporalState.taaWas   = taa;
        temporalState.debugWas = static_cast<int>(vr_temporal_debug.value);
    }
    temporalState.motionHalf = !taa && !debugging();
    if (temporalState.motionHalf && !flat)
        VR_WarmHalfMotion();
    ensureBuffers();
    temporalState.width  = width;
    temporalState.height = height;

    // Halton (2, 3), 8 phases, centred: the same offset in both eyes (TEMPORAL.md 6); only with TAA resolving
    // (flat DLSS: 8 x (display/render)^2 phases, NVIDIA's guidance: every render pixel's spread over the output's)
    const int phases        = flat && dlss::active() ? dlss::jitterPhases() : 8;
    const int phase         = static_cast<int>(temporalState.frameIndex % phases) + 1;
    temporalState.jitter[0] = taa ? halton(phase, 2) - 0.5f : 0.f;
    temporalState.jitter[1] = taa ? halton(phase, 3) - 0.5f : 0.f;

    // The models' positions: this frame's half written, the other read (VR_TemporalPositions); the tiles of one frame
    // one after another in this frame's half
    if (newFrame)
    {
        temporalState.posUsed = 0;
    }
    if (newFrame && vr_temporal_debug.value == 3.f)
    {
        constexpr za::U32 zero[statsViews * 4] = {};
        qvk_buffer_write(shared.stats, 0, zero, sizeof(zero));
    }
}

} // namespace

void beginFrame(const stereo::ViewSize& size, int samples)
{
    begin(size.drawnWidth, size.drawnHeight, samples, false);
}

void beginEye(int eye)
{
    temporalState.eye       = eye;
    temporalState.eyeActive = temporalState.frameActive;
}

void endEye()
{
    temporalState.eyeActive = false;
}

// TAA reads the stencil during resolve. Only the DLSS input requires a separate R8 image.
[[nodiscard]] qvk_tex reactiveStencil(const r_view_t& v)
{
    const qvk_view_of stencil{.layers = 1, .aspect = QVK_ASPECT_STENCIL};
    return qvk_sample_part(v.depth1x, QVK_NEAREST, &stencil);
}

void prepareDlss(const r_view_t& v, EyeState& e, const float* inverse, bool jump)
{
    ensureImage(e.mask, "taa reactive mask", QVK_R8, v.width, v.height);
    ensureImage(e.denseMotion, "dlss motion", QVK_RG16F, v.width, v.height);
    e.inputsUsed              = qvk_frame_number();
    const auto&        jitter = e.block.TemporalJitter;
    qvk_block_taa_mask block{
        .SampleInfo  = {jitter[0], jitter[1], jitter[2], jump ? 1.f : 0.f},
        .Stencil_    = reactiveStencil(v),
        .SceneDepth_ = qvk_sample(v.depth1x, QVK_NEAREST),
        .Motion_     = qvk_sample(v.motion, QVK_NEAREST),
    };
    mul4(e.block.PrevViewProj, inverse, block.ToPrevious);
    const qvk_bind_image    out[] = {{.slot = 2, .image = e.denseMotion}, {.slot = 3, .image = e.mask}};
    const qvk_dispatch_desc dispatch{
        .program   = QVK_TAA_MASK,
        .block     = &block,
        .blocksize = sizeof(block),
        .images    = out,
        .numimages = 2,
        .x         = static_cast<uint32_t>((v.width + 15) / 16),
        .y         = static_cast<uint32_t>((v.height + 15) / 16),
        .z         = 1,
    };
    qvk_dispatch(qvk_stream_cmd(v.stream), &dispatch);
}

void registerCommands()
{
    // vr_flat_taa (or Upscaling to or from DLSS) changed in flat-screen play: the window's targets made again, without
    // MSAA under it (windowSamples)
    constexpr auto remakeWindow = [](cvar_t*)
    {
        const int samples = Q_nextPow2(static_cast<int>(q_max(1.f, vid_fsaa.value)));
        if (host_initialized && flatplay::flagGiven() && framebufs.scene_width > 0 &&
            q_min(windowSamples(samples), framebufs.max_samples) != framebufs.scene.samples)
        {
            R_SizeWindowTargets();
        }
    };
    Cvar_SetCallback(&vr_flat_taa, remakeWindow);
    Cvar_SetCallback(&vr_flat_upscale, remakeWindow);
    dlss::registerCommands();         // vr_dlss_stats, vr_dlss_test (vr_dlss.cpp)
    splitupscale::registerCommands(); // vr_split_upscale_test (vr_splitupscale_test.cpp)
    Cmd_AddCommand("vr_temporal_error",
                   []
    {
        if (!shared.stats.id)
        {
            Con_Printf("vr_temporal_error: no data (vr_temporal_debug 3 in the headset first)\n");
            return;
        }
        za::U32 stats[statsViews * 4] = {};
        if (!qvk_read_buffer(qvk_all(shared.stats), stats))
        {
            Con_Printf("vr_temporal_error: the statistics could not be read back\n");
            return;
        }
        for (int eye = temporalState.flat ? flatView : 0; eye < (temporalState.flat ? statsViews : 2); eye++)
        {
            const za::U32* s = stats + eye * 4;
            const double   n = s[2] > 0 ? static_cast<double>(s[2]) : 1.0;
            if (temporalState.flat && eye > flatView && s[2] == 0)
            {
                continue; // (splitscreen's other seats: only those drawn)
            }
            Con_Printf(
                "vr_temporal_error %s: reprojected %.3f, not reprojected %.3f (mean |luma| 0-255), %u pixels, "
                "%.1f%% of the eye\n",
                eye == 0          ? "L"
                : eye == 1        ? "R"
                : eye == flatView ? "flat"
                                  : va("flat seat %d", eye - flatView + 1),
                s[0] / (4.0 * n),
                s[1] / (4.0 * n),
                s[2],
                100.0 * s[2] / q_max(1.0, static_cast<double>(temporalState.width) * temporalState.height));
        }
    });
    // vr_temporal_attachcheck <label> | end: each view of the last frame was resolved, from a motion target of its scene's
    // size (a dynamic resolution's step or a Render Scale change once left the targets made anew without it). "taa_attach:
    // PASS|FAIL <label>: ..." a check; `end` the verdict "taa_attach: N passed, M failed". Misc/quakevr/taa_attach_test.sh.
    Cmd_AddCommand("vr_temporal_attachcheck",
                   []
    {
        const char* label = Cmd_Argc() > 1 ? Cmd_Argv(1) : "now";
        if (!ZA_STRCMP(label, "end"))
        {
            attachTally.verdict("taa_attach");
            attachTally.reset();
            return;
        }
        if (!temporalState.frameActive)
        {
            attachTally.check(false, "taa_attach", va("%s: TAA not drawing (vr_taa 1, the eyes drawn, no MSAA)", label));
            return;
        }
        const int first = temporalState.flat ? temporalState.flatEye : 0;
        const int last  = temporalState.flat ? temporalState.flatEye : 1;
        for (int i = first; i <= last; i++)
        {
            const EyeState& e = temporalState.eyes[i];
            const bool ok = e.frame == temporalState.frameIndex && e.setUp == e.frame &&
                            e.drawnWidth == temporalState.width && e.drawnHeight == temporalState.height && e.targetsFit;
            const char* what = va("%s: view %d: frame %ld, set up in %ld, resolved in %ld; %dx%d drawn of %dx%d, %s",
                                  label,
                                  i,
                                  temporalState.frameIndex,
                                  e.setUp,
                                  e.frame,
                                  e.drawnWidth,
                                  e.drawnHeight,
                                  temporalState.width,
                                  temporalState.height,
                                  e.targetsFit ? "its motion target the scene's size"
                                               : "its motion target not the scene's size");
            if (ok)
            {
                Con_Printf("taa_attach: PASS %s\n", what);
            }
            attachTally.check(ok, "taa_attach", what);
        }
    });
}

void releaseTargets()
{
    if (temporalState.flat)
    {
        return; // (flatscreen play's window holds them: not VR's)
    }
    for (EyeState& e : temporalState.eyes)
    {
        release(e);
        qvk_image_destroy(&e.mask);
        qvk_image_destroy(&e.denseMotion);
    }
    qvk_image_destroy(&shared.display);
    temporalState.frameActive = false;
}

namespace
{

// This frame's view is the next one's previous.
void keep(EyeState& e)
{
    e.frame = temporalState.frameIndex;
    ZA_MEMCPY(e.prevViewProj, e.viewProj, sizeof(e.prevViewProj));
    e.havePrev = true;
    VectorCopy(e.origin, e.prevOrigin);
    VectorCopy(e.angles, e.prevAngles);
}

// The view isn't the last frame's a little further: a gap in the frames, a jump (teleport, respawn) or a large turn (snap
// turn): one frame aliased rather than a ghost of the old view (TEMPORAL.md 12, question 6: the conservative answer).
[[nodiscard]] bool jumped(const EyeState& e)
{
    if (e.frame != temporalState.frameIndex - 1 || !e.havePrev)
    {
        return true;
    }
    vec3_t d;
    VectorSubtract(e.origin, e.prevOrigin, d);
    float turn = 0.f;
    for (int i = 0; i < 3; i++)
    {
        const float a = za::abs(e.angles[i] - e.prevAngles[i]);
        turn          = q_max(turn, a > 180.f ? 360.f - a : a);
    }
    return VectorLength(d) > 40.f || turn > 25.f;
}

// The history's other image from the scene, its motion and the last one; with a debug view, what it shows. `mode`:
// vr_temporal_debug's. Returns what the scene is given.
[[nodiscard]] qvk_image resolvePass(const r_view_t& v, EyeState& e, const float inverse[16], int mode, bool reset)
{
    const qvk_image_desc targets = *qvk_image_info(v.composite);
    const int            next    = e.cur ^ 1;
    if (mode != 0)
    {
        ensureImage(shared.display, "taa debug view", QVK_RGBA16F, targets.width, targets.height);
        shared.displayUsed = qvk_frame_number();
    }
    qvk_block_taa_resolve block{
        .Jitter = {e.block.TemporalJitter[0], e.block.TemporalJitter[1], e.block.TemporalJitter[2], 1.f /* reversed Z */},
        .Params      = {za::clamp(vr_taa_blend.value, 0.01f, 1.f),
                        za::clamp(vr_taa_clip.value, 0.25f, 4.f),
                        za::clamp(vr_taa_reactive.value, 0.f, 1.f),
                        reset ? 1.f : 0.f},
        .ViewSize    = {static_cast<float>(v.width), static_cast<float>(v.height)},
        .Mode        = mode,
        .Eye         = static_cast<int32_t>(&e - temporalState.eyes),
        .SceneColor_ = qvk_sample(v.composite, QVK_NEAREST),
        .SceneDepth_ = qvk_sample(v.depth1x, QVK_NEAREST),
        .Motion_     = qvk_sample(v.motion, QVK_NEAREST),
        .Stencil_    = reactiveStencil(v),
        .History_    = qvk_sample(e.history[e.cur], QVK_LINEAR),
        .PrevDepth_  = qvk_sample(e.depth[e.cur], QVK_NEAREST),
    };
    ZA_MEMCPY(block.InvViewProj, inverse, sizeof(block.InvViewProj));
    ZA_MEMCPY(block.PrevViewProj, e.havePrev ? e.prevViewProj : e.viewProj, sizeof(block.PrevViewProj));
    const qvk_bind       stats{.slot = 15, .r = qvk_all(shared.stats)};
    const qvk_bind_image images[] = {
        {.slot = 0, .image = e.history[next]},
        {.slot = 1, .image = e.depth[next]},
        {.slot = 2, .image = mode != 0 ? shared.display : e.history[next]}, // (written with a debug view alone)
    };
    const qvk_dispatch_desc dispatch{
        .program    = QVK_TAA_RESOLVE,
        .block      = &block,
        .blocksize  = sizeof(block),
        .storage    = &stats,
        .numstorage = 1,
        .images     = images,
        .numimages  = 3,
        .x          = static_cast<uint32_t>((v.width + 15) / 16),
        .y          = static_cast<uint32_t>((v.height + 15) / 16),
        .z          = 1,
    };
    qvk_dispatch(qvk_stream_cmd(v.stream), &dispatch);
    e.cur = next;
    return mode != 0 ? shared.display : e.history[next];
}

// ... into the scene, sharpened (vr_taa_sharpen).
void applyPass(const r_view_t& v, qvk_image from, float sharpen)
{
    const qvk_pass pass{.name = "taa apply", .color = {{.image = v.composite, .load = QVK_DISCARD}}, .area = v.area};
    const qvk_block_taa_apply block{
        .Last    = {static_cast<float>(v.width - 1), static_cast<float>(v.height - 1)},
        .Sharpen = sharpen,
        .Src_    = qvk_sample(from, QVK_NEAREST),
    };
    if (qvk_cmd* const c = R_BeginPass(v.stream, &pass, 1, &v))
    {
        qvk_set_view(c, &v.set);
        gfx::fullscreen(c, applyState, block);
        R_EndPass(c);
    }
}

void resolve(r_view_t& v)
{
    EyeState* const state = stateOf(v);
    if (!state || state->frame == temporalState.frameIndex) // (once a view and frame)
    {
        return;
    }
    QVR_GPU_PROFILE("taa");
    EyeState&            e       = *state;
    const qvk_image_desc targets = *qvk_image_info(v.composite);
    const qvk_image_desc motion  = *qvk_image_info(v.motion);
    const bool           taa     = taaOn();
    e.targetsFit                 = motion.width == targets.width && motion.height == targets.height;
    if (v.width != e.drawnWidth || v.height != e.drawnHeight)
    {
        e.valid = false; // (a dynres step: the previous frame's is another size's, though its images are not made again)
    }
    e.drawnWidth  = v.width;
    e.drawnHeight = v.height;

    // (the jump alone: SpaceWarp's skipped frame; TAA's history also restarts when it has none)
    const bool jump = jumped(e);
    if (temporalState.flat)
        e.resolves++;

    float inverse[16];
    if (!invert4(e.viewProj, inverse))
    {
        return;
    }
    const float* const before = e.havePrev ? e.prevViewProj : e.viewProj;
    if (spacewarp::frameOn()) // (vr_spacewarp.cpp: the eye's motion vectors and depth for the runtime)
    {
        spacewarp::EyeInputs in;
        in.eye          = v.eye;
        in.depthTex     = qvk_sample(v.depth1x, QVK_NEAREST);
        in.motionTex    = qvk_sample(v.motion, QVK_NEAREST);
        in.invViewProj  = inverse;
        in.prevViewProj = before;
        in.stamp        = e.block.TemporalJitter[2];
        in.drawnWidth   = v.width;
        in.drawnHeight  = v.height;
        in.nearUnits    = e.nearUnits;
        in.farUnits     = e.farUnits;
        in.reversed     = true;
        in.jump         = jump;
        in.halfMotion   = motion.format == QVK_RGBA16F;
        in.origin       = e.origin;
        in.angles       = e.angles;
        spacewarp::eyePass(in);
    }
    if (!taa && !debugging()) // (SpaceWarp alone)
    {
        e.valid = false;
        keep(e);
        return;
    }

    // Flat DLSS resolves in the TAA's place, the same inputs (vr_dlss.cpp; motion and reactive pixels: prepareDlss): its result
    // in the scene at the window view's size; the TAA's history restarts if it takes over again. (A failure: the TAA
    // resolves this frame.) (jump: DLSS keeps its own history, e.valid is the TAA's; the view: the seat's own feature)
    const int mode = static_cast<int>(za::clamp(vr_temporal_debug.value, 0.f, 3.f));
    if (temporalState.flat && mode == 0 && dlss::active())
    {
        QVR_GPU_PROFILE("dlss");
        prepareDlss(v, e, inverse, jump);
        const dlss::Inputs
            in{&v,
               e.mask,
               e.denseMotion,
               v.width,
               v.height,
               temporalState.jitter[0],
               temporalState.jitter[1],
               jump,
               true,
               e.proj,
               e.viewProj,
               before,
               e.origin,
               e.angles,
               e.nearUnits,
               e.farUnits,
               temporalState.flatEye - flatView};
        if (dlss::evaluate(in))
        {
            e.resets += jump ? 1u : 0u;
            e.valid = false;
            keep(e);
            return;
        }
    }

    // Only the built-in resolve reads history, including on an NGX failure.
    ensureHistory(e, temporalState.flat ? v.width : targets.width, temporalState.flat ? v.height : targets.height);
    e.usedFrame      = qvk_frame_number();
    const bool reset = !e.valid || jump;
    if (temporalState.flat && reset)
        ++e.resets;
    temporalState.flatResolves += temporalState.flat ? 1u : 0u;
    const qvk_image result = resolvePass(v, e, inverse, mode, reset);
    applyPass(v, result, mode == 0 ? za::clamp(vr_taa_sharpen.value, 0.f, 2.f) : 0.f);
    e.valid = true;
    keep(e);
}

} // namespace

} // namespace qvr::temporal

using namespace qvr;
using temporal::temporalState;

// R_ViewFromRefdef: the eye's unjittered view-projection kept, the jitter added to its projection, and the motion
// vectors' block for the shaders (the previous frame's view-projection).
extern "C" void VR_TemporalProjection(float proj[16], const float view[16])
{
    if (!temporal::collecting())
    {
        return;
    }
    temporal::EyeState& e = temporalState.eyes[temporalState.eye];
    temporal::mul4(proj, view, e.viewProj);
    ZA_MEMCPY(e.proj, proj, sizeof(e.proj));
    { // the planes from the depth terms (R_ViewMatrices: GL_FrustumMatrix, VR_OverrideProjection's near)
        const float a = proj[0 * 4 + 2], b = proj[3 * 4 + 2];
        e.nearUnits = b / (1.f - a);
        e.farUnits  = -b / a;
    }
    VectorCopy(r_refdef.vieworg, e.origin);
    VectorCopy(r_refdef.viewangles, e.angles);

    const float width = static_cast<float>(temporalState.width), height = static_cast<float>(temporalState.height);
    const float dx = 2.f * temporalState.jitter[0] / width;
    const float dy = 2.f * temporalState.jitter[1] / height;
    for (int c = 0; c < 4; c++) // clip xy += offset * clip w
    {
        proj[c * 4 + 0] += dx * proj[c * 4 + 3];
        proj[c * 4 + 1] += dy * proj[c * 4 + 3];
    }

    // (each view of a frame its own stamp: the eyes', or the flat views' (splitscreen's tiles share the motion target);
    // never 0, which the target is cleared to)
    const long views = temporalState.flat ? 8 : 2;
    static_assert(temporal::statsViews <= 8, "a flat view's stamp: frameIndex * 8 + its index");
    const long  number = temporalState.frameIndex * views + temporalState.eye;
    const float stamp  = static_cast<float>((temporalState.motionHalf ? number % 1000 : number & 0xFFFFF) + 1);
    e.block            = {
        .TemporalJitter = {temporalState.jitter[0] / width, temporalState.jitter[1] / height, stamp, 1.f},
        .TemporalSize   = {1.f / width, 1.f / height, width, height},
    };
    ZA_MEMCPY(e.block.PrevViewProj, e.havePrev ? e.prevViewProj : e.viewProj, sizeof(e.block.PrevViewProj));
    e.setUp = temporalState.frameIndex;
}

// R_ViewUploads: ... given to the view that collects (any other's stays empty: no motion vectors).
extern "C" void VR_TemporalView(r_view_t* v)
{
    if (const temporal::EyeState* const e = temporal::stateOf(*v))
    {
        v->set.block[QVK_VB_TEMPORAL] = qvk_upload(&e->block, sizeof(e->block));
    }
}

// A skin change may turn previously blended surfaces into position writers. Do not
// expose their old bytes. Both eyes in one frame refer to the same world positions.
static constexpr void bookAlias(temporal::Slot& slot, long frame, int& used, const qmodel_t* model, int skin, int alpha, int verts)
{
    if (!ENTALPHA_OPAQUE(alpha) || slot.frame == frame)
        return;
    const bool continuous = slot.frame == frame - 1 && slot.model == model && slot.skin == skin && slot.verts == verts;
    slot.prevBase         = continuous ? slot.base : -1;
    slot.base             = -1;
    if (verts <= temporal::vertsPerHalf - used)
    {
        slot.base = used;
        used += (verts + 15) & ~15; // 256-byte alignment for VR_TemporalPositions
    }
    slot.frame = frame;
    slot.model = model;
    slot.skin  = skin;
    slot.verts = verts;
}

static_assert(
    []
{
    temporal::Slot s{};
    int            used = 0;
    bookAlias(s, 1, used, nullptr, 0, 0, 23);
    bookAlias(s, 1, used, nullptr, 0, 0, 23); // other eye
    if (used != 32 || s.base != 0)
        return false;
    used = 0;
    bookAlias(s, 2, used, nullptr, 0, 128, 23); // translucent, no writer
    if (used != 0 || s.frame != 1)
        return false;
    bookAlias(s, 3, used, nullptr, 0, 255, 23);
    if (s.prevBase != -1 || s.base != 0)
        return false;
    bookAlias(s, 4, used, nullptr, 0, 0, 23);
    if (s.prevBase != 0)
        return false;
    bookAlias(s, 5, used, nullptr, 1, 0, 23);
    return s.prevBase == -1;
}(),
    "alias history requires a writer in the preceding frame");

// An alias instance's vertex slots: x where its vertices are kept this frame, y where they were last frame (-1 none).
static void aliasMotion(const entity_t* e, int out[4])
{
    const int totalverts = out[3];
    if (!e || totalverts <= 0)
    {
        return;
    }
    temporal::Slot* s = temporal::slotFor(e);
    if (!s)
    {
        return;
    }
    bookAlias(*s, temporalState.frameIndex, temporalState.posUsed, e->model, e->skinnum, e->alpha, totalverts);
    if (s->frame != temporalState.frameIndex)
        return;
    out[0] = s->base;
    out[1] = s->base >= 0 ? s->prevBase : -1;
}

// The buffers of those slots for a draw of `count` instances (`motion`: the first one's numbers of
// aliasMotion, `stride` bytes from one to the next): where this frame's positions go, and the last frame's.
// Where they go is the part of the instances' own slots, their numbers made to count from its start: no two draws of a
// pass name the same bytes to write. Empty while nothing collects, or for instances without slots.
extern "C" void VR_TemporalPositions(const entity_t* const* entities, int* motion, int stride, int count, qvk_range* now, qvk_range* before)
{
    *now = *before = {};
    if (!temporalState.frameActive || !temporal::shared.positions.id || !temporal::collecting())
    {
        return;
    }
    const auto at = [&](int i)
    { return reinterpret_cast<int*>(reinterpret_cast<char*>(motion) + static_cast<za::PtrDiffT>(i) * stride); };
    int lo = temporal::vertsPerHalf, hi = 0;
    for (int i = 0; i < count; i++)
    {
        int* m = at(i);
        aliasMotion(entities[i], m);
        if (m[0] >= 0)
        {
            lo = q_min(lo, m[0]);
            hi = q_max(hi, m[0] + m[3]);
        }
    }
    if (lo >= hi)
    {
        return;
    }
    for (int i = 0; i < count; i++)
    {
        at(i)[0] -= at(i)[0] >= 0 ? lo : 0;
    }
    constexpr uint32_t vertex = temporal::halfBytes / temporal::vertsPerHalf;
    const uint32_t     half   = static_cast<uint32_t>(temporalState.frameIndex & 1);
    *now                      = {temporal::shared.positions,
                                 half * temporal::halfBytes + static_cast<uint32_t>(lo) * vertex,
                                 static_cast<uint32_t>(hi - lo) * vertex};
    *before                   = {temporal::shared.positions, (half ^ 1u) * temporal::halfBytes, temporal::halfBytes};
}

// A brush instance's previous matrix (transposed 4x3, as `world`): last frame's, or `world` itself.
extern "C" void VR_TemporalBrushPrev(const entity_t* e, const float world[12], float prev[12])
{
    ZA_MEMCPY(prev, world, 12 * sizeof(float));
    if (!temporal::collecting() || !e || e == &cl_entities[0])
    {
        return;
    }
    temporal::Slot* s = temporal::slotFor(e);
    if (!s)
    {
        return;
    }
    if (s->frame != temporalState.frameIndex)
    {
        const bool continues = s->frame == temporalState.frameIndex - 1 && s->model == e->model;
        ZA_MEMCPY(s->prev, continues ? s->mat : world, sizeof(s->prev));
        ZA_MEMCPY(s->mat, world, sizeof(s->mat));
        s->frame = temporalState.frameIndex;
        s->model = e->model;
    }
    ZA_MEMCPY(prev, s->prev, 12 * sizeof(float));
}

// Between the passes, after the scene: the eye's temporal pass (TAA, or a debug view) into its scene colour,
// SpaceWarp's images.
extern "C" void VR_TemporalResolve_Between(r_view_t* v)
{
    temporal::resolve(*v);
}

// Also runs while the scene goes straight to the display and there is no resolve for either eye.
extern "C" void VR_TrimTemporalTargets(unsigned idle)
{
    temporal::dropIdle(idle);
}

// SCR_UpdateScreen, no eyes drawn: the window's view, with flat-screen play's TAA (vr_flat_taa) the eyes' way: the same
// jitter, motion vectors, reactive mask, resolve (before the warp, the flat look's bloom and tone curve) and
// sharpening, as a third view (flatView) in the window's own scene target, the scene's corner the view
// (vr_flat_render_scale's). The visor, the crosshair and the 2D are drawn after the resolve, never jittered or kept.
// `seat`: whose view it is; `turn`: its frame to draw its reflections' cubes (vr_envmap.hpp).
extern "C" void VR_FlatRenderView(int seat, int turn)
{
    seat::withLocalSeat(seat,
                        [turn](const SeatCtx& ctx)
    {
        // (the hands as last posed: this frame's are posed as the view is drawn)
        const hands::State& at = hands::lastPosed();
        envmap::update(ctx, {ctx.eye(), (at.pos[0] + at.pos[1]) * 0.5f}, turn != 0);
    });
    dlss::frameBegin(); // (vr_dlss.cpp: nothing of DLSS's in this frame's view yet)
    // (once more after it is turned off: a frame counted that no view was resolved in, so that the last history isn't
    // the frame before's when it is turned on again)
    if (temporal::flatWanted() || temporalState.flat)
    {
        int w = 0, h = 0;
        R_SceneDrawnSize(&w, &h);
        // Splitscreen's tiles (splitdlss): each seat its own view and history
        temporal::begin(w, h, framebufs.scene.samples, true, SCR_SeatsDrawn() > 1 ? CL_SeatIndex() : 0);
        temporalState.flat = temporalState.frameActive;
    }
    if (!temporalState.flat)
    {
        V_RenderView();
        return;
    }
    temporal::beginEye(temporalState.flatEye);
    V_RenderView();
    temporal::endEye();
}

// R_NeedsSceneEffects: the window's view drawn in the scene's own target while it collects (the resolve reads it).
extern "C" int VR_FlatTaaActive()
{
    return temporalState.flat && temporalState.eyeActive ? 1 : 0;
}
