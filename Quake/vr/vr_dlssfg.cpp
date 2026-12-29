// Native Vulkan frame generation for flat-screen play.
#include "vr_dlssfg.hpp"
#include "vr_dlss.hpp"
#include "vk/vk_pair.h"
#include "vr_flathdr.hpp"
#include "vr_api_render.h" // (VR_RenderingEye, VR_PortalDrawing)
#include "vr_reflex.hpp"

#if defined(_WIN32) && !defined(__ANDROID__)
    #include "q_windows.h"
    #include "vk/vk_ngx.hpp"
    #include "dlss/qvr_dlss_abi.h"
    #define QVR_DLSSFG 1
#endif

#include "q_types.h"
#include "cvar_type.h"
#include "common.h"
#include "cvar.h"
#include "cmd.h"
#include "console.h"
#include "screen.h"
#include "render.h"
#include "keys.h"
#include "client.h"
#include "mathlib.h"
#include "sys.h"
#include "vid.h"
#include "image.h"
#include "glquake.h"
#include "vr_flatplay.hpp"
#include "vr_temporal.hpp"
#include "vr_testkit.hpp"
#include "vr_profile.hpp"
#include "vr_tracy.h"
#include "cvars/vr_cvars_flat.hpp"
#include "cvars/vr_cvars_misc_n.hpp"
#include "cvars/vr_cvars_misc_f.hpp" // (vr_fixed_frames: the test's pacing check on the real clock only)
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Algorithm/Sort.hpp"

#include <string.h>
#include <stdlib.h>
#include <wchar.h>

extern "C" qboolean scr_drawloading; // (gl_screen.c: a loading screen)

namespace qvr::dlssfg
{

namespace
{

constexpr int         kUpscaleDlss  = 4; // vr_flat_upscale's DLSS
constexpr int         kSets         = 2; // The motion test compares against the previous backbuffer.
constexpr int         kMaxGenerated = QVK_MAX_GENERATED;
constexpr const char* kNeedsDlss    = "Needs Upscaling: DLSS (its DLAA mode keeps the full resolution).";
constexpr const char* kNoDll =
    "NVIDIA's nvngx_dlssg.dll isn't next to the game's exe (Quake VR doesn't ship it): run Setup again and tick "
    "NVIDIA DLSS, which downloads it from NVIDIA.";
constexpr const char* kNoCard     = "Frame Generation needs an NVIDIA RTX 40-series graphics card or newer.";
constexpr const char* kNotRunning = "DLSS isn't running.";
constexpr const char* kSplit =
    "Off in splitscreen: Frame Generation works on one view, not the players' tiles (DLSS "
    "itself still upscales each tile).";

// Frame generation's colour inputs under HDR output (flathdr2's scRGB) are scaled so the brightest value is 1, and its
// frames back up by the inverse as they are presented (Image::gain). Its motion estimate breaks on scRGB much past 1 (flathdr3: values
// past ~2, 160 nits, smeared bright stairs and grass into waves, worse the higher the peak; DLSSG.ColorBuffersHDR on
// or off made no difference): at 1 the generated frames match SDR's. The scale is linear, so the blend is unchanged.
[[nodiscard]] float inputGain(bool hdr)
{
    return hdr ? 1.f / za::max(1.f, flathdr::brightest()) : 1.f;
}

// Render into the same row order throughout. The final pass flips for presentation.
struct Set
{
    qvk_image hudless{}, backbuffer{}, generated[kMaxGenerated]{};
};

struct DlssfgTest
{
    int      left            = 0;     // frames to go (0: no test)
    bool     armed           = false; // waiting for the first generated frame (forced: starts at once)
    int      total           = 0;
    unsigned fgFramesAtStart = 0;
    unsigned pausedAtStart   = 0;
    bool     hudWanted       = false; // the HUD check at the next generated frame
    bool     hudDone         = false;
    int      hudPixels       = 0;  // the backbuffer's pixels that differ from the HUD-less copy (the HUD)
    int      smeared         = 0;  // ... of them, the generated frame's that differ from the real frame
    int      movedPixels     = 0;  // the scene's pixels the generated frame changed (it isn't a copy)
    int      wrongPixels     = -1; // the presented images' that aren't exactly the window's or NGX's (-1: not compared)
    int      warpFrames      = 0;  // the generated frames measured against their real neighbours (warpError)
    double   warpSum         = 0.0; // ... their errors' sum
    double   warpWorst       = 0.0;
    double   clockStart      = 0.0; // the second half's start: its frame rates (real clock only)
    unsigned presentsAtClock = 0;
};

// vr_dlssfg_bench <frames>: the frame rates on the clock as they run (real frames, presents), the main thread's time
// in the present call and in Reflex's sleep, and the GPU's render time (Reflex's reports): TEMPORAL.md 9b.5's ledger.
struct Bench
{
    int               left    = 0; // frames to go (0: none)
    int               total   = 0;
    double            readyBy = 0.0; // deadline for the first generated frame when benchmarking Frame Generation
    int               warmup  = 0;   // frames left out first (the map's start, NGX's first frames)
    int               slowMs  = 0; // the last 40 of those made this much longer (a slow stretch just before the clock)
    bool              started = false; // timing starts after warmup
    double            start   = 0.0;
    unsigned          presentsAtStart = 0;
    double            presentSeconds  = 0.0;
    double            sleepAtStart    = 0.0;
    double            heldAtStart     = 0.0;
    double            ownSeconds      = 0.0; // the main thread's part of the frames: their start to their hand-over
    double            worstFrame      = 0.0;
    double            lastPresent     = 0.0;
    za::Vector<float> gaps, latencies;
    qvk_pair_samples  samples{};
};

enum Mark
{
    kHudlessBegin,
    kHudlessEnd,
    kPresentBegin,
    kCopied,
    kGenerateBegin,
    kGenerateEnd,
    kMarks
};
constexpr int kMarkFrames = 8;
struct Marks
{
    qvk_query         queries[kMarkFrames][kMarks / 2]{};
    unsigned          frame = 0;
    za::Vector<float> durations[kMarks / 2];
};

struct Fg
{
    bool        dllChecked          = false;
    bool        dllMissing          = false;
    bool        availabilityChecked = false;
    const char* why                 = nullptr;
    char        whyText[224]        = {};
    int         allocated           = 0;
    unsigned    chain               = 0;
    bool        limited             = false; // no room for even one extra present
    int         maxCount            = 1;     // most frames generated between two real ones (NGX's MultiFrameCountMax)
    Set         sets[kSets];
    qvk_image   shown[2]{}; // Tests render both presentations offscreen for pixel comparisons.
    int         w = 0, h = 0;
    int         cur          = 0;
    bool        hdr          = false; // the images are R16G16B16A16_FLOAT, scRGB (flathdr's HDR output)
    bool        hudlessTaken = false; // VR_FrameGenHudless took this frame's
    bool        generated    = false; // the last present had generated frames (the FPS counter's multiplier)
    bool        reset        = true;
    double      lastTime     = 0.0;
    double      times[5]     = {}; // the last real frames' intervals, in turn (0: none yet)
    unsigned    timesIn      = 0;
    unsigned    fgFrames     = 0;
    unsigned    paused       = 0;
    unsigned    fails        = 0;
    char        failure[224] = {};
    bool        shotWanted   = false;
    char        status[192]  = {};
    DlssfgTest  test;
    Bench       bench;
    Marks       marks;
};
Fg fg; // seat-shared: the one window's frame generation

[[nodiscard]] int force()
{
    return static_cast<int>(vr_nvidia_force_unavailable.value);
}

[[nodiscard]] bool dllMissing()
{
#ifdef QVR_DLSSFG
    if (!fg.dllChecked)
    {
        fg.dllChecked = true;
        wchar_t     path[MAX_PATH + 32];
        const DWORD n              = GetModuleFileNameW(nullptr, path, MAX_PATH);
        path[n < MAX_PATH ? n : 0] = 0;
        wchar_t* slash             = wcsrchr(path, L'\\');
        if (slash)
        {
            slash[1] = 0;
        }
        wcscat(path, L"nvngx_dlssg.dll");
        fg.dllMissing = GetFileAttributesW(path) == INVALID_FILE_ATTRIBUTES;
    }
#else
    fg.dllMissing = true;
#endif
    return fg.dllMissing;
}

// `full`: DLSS's NGX started to know (frame generation's own use); else a menu row's look, which never starts it
[[nodiscard]] const char* reason(bool full = true)
{
    if (force() == 7)
    {
        return kNoDll;
    }
    if (force() == 8)
    {
        return kNoCard;
    }
    if (const char* why = dlss::unavailableReason())
    {
        return why;
    }
    if (static_cast<int>(vr_flat_upscale.value) != kUpscaleDlss)
    {
        return kNeedsDlss;
    }
    if (SCR_SeatsDrawn() > 1) // (splitdlss: the HUD-less copy, the motion and the camera are one view's)
    {
        return kSplit;
    }
    if (dllMissing())
    {
        return kNoDll;
    }
#ifdef QVR_DLSSFG
    const auto* api = static_cast<const QvrDlssApi*>(dlss::moduleApi(full));
    if (!api)
    {
        const char* why = dlss::unavailableReason(); // (after a start: NGX's refusal, or still starting)
        return why ? why : kNotRunning;
    }
    if (!fg.availabilityChecked)
    {
        fg.availabilityChecked = true;
        if (api->fgAvailable(&fg.maxCount, fg.whyText, sizeof(fg.whyText)) != 0)
        {
            fg.why = fg.whyText;
            Con_Printf("dlssfg: %s\n", fg.why);
        }
        else
        {
            // (NGX's MultiFrameCountMax, the driver's: a later driver may allow more than the rows kept here)
            fg.maxCount = za::clamp(fg.maxCount, 1, kMaxGenerated);
            Con_DPrintf("dlssfg: available, up to %d generated frames\n", fg.maxCount);
        }
    }
    if (fg.why)
    {
        return fg.why;
    }
    return fg.failure[0] ? fg.failure : nullptr;
#else
    (void)full;
    return "Windows only.";
#endif
}

// A frame of play: no menu, console or loading screen over it (frame generation pauses for those: they'd smear)
[[nodiscard]] bool gameFrame()
{
    return key_dest == key_game && scr_con_current <= 0.f && !con_forcedup && !scr_drawloading;
}

void freeTargets()
{
    for (Set& s : fg.sets)
    {
        qvk_image_destroy(&s.backbuffer);
        qvk_image_destroy(&s.hudless);
        for (auto& made : s.generated)
            qvk_image_destroy(&made);
    }
    for (auto& shown : fg.shown)
        qvk_image_destroy(&shown);
    fg.allocated = fg.w = fg.h = 0;
    fg.reset                   = true;
}

void fail(const char* what)
{
    q_snprintf(fg.failure, sizeof(fg.failure), "%s", what);
    fg.fails++;
    Con_Printf("dlssfg: %s\n", fg.failure);
}

[[nodiscard]] qvk_image makeImage(const char* label, bool write = false)
{
    const qvk_image_desc d{.name   = label,
                           .format = fg.hdr ? QVK_RGBA16F : QVK_RGBA8,
                           .kind   = QVK_2D,
                           .width  = fg.w,
                           .height = fg.h,
                           .use    = static_cast<uint32_t>((write ? QVK_STORED : QVK_DRAWN) | QVK_COPIED)};
    return qvk_image_create(&d);
}

[[nodiscard]] bool ensureTargets(int w, int h, bool hdr)
{
    const int wantedCount = za::clamp(static_cast<int>(vr_flat_dlss_fg.value), 1, fg.maxCount);
    unsigned  chain;
    const int count = static_cast<int>(qvk_pair_capacity(wantedCount, &chain));
    if (fg.chain != chain)
    {
        fg.chain = chain;
        fg.reset = true;
    }
    fg.limited = count == 0;
    if (fg.limited)
    {
        fg.reset = true;
        return false;
    }
    if (fg.w == w && fg.h == h && fg.sets[0].backbuffer.id && fg.hdr == hdr && fg.allocated == count)
        return true;
    if (fg.w)
        qvk_wait_idle(); // NGX may release a feature on the next evaluation.
    freeTargets();
    fg.allocated = count;
    fg.w         = w;
    fg.h         = h;
    fg.hdr       = hdr;
    for (Set& s : fg.sets)
    {
        s.hudless    = makeImage("frame generation scene");
        s.backbuffer = makeImage("frame generation input");
        for (int i = 0; i < count; ++i)
            s.generated[i] = makeImage("interpolated frame", true);
        if (!s.hudless.id || !s.backbuffer.id || !s.generated[count - 1].id)
        {
            freeTargets();
            fail("Couldn't allocate the frame generation targets.");
            return false;
        }
    }
    return true;
}

void windowInto(qvk_image dst, int w, int h)
{
    if (!flathdr::on())
    {
        qvk_copy(qvk_stream_cmd(QVK_WINDOW), dst, 0, 0, 0, 0, qvk_window_image(), 0, 0, {0, 0, w, h});
        return;
    }
    const qvk_pass pass{.name = "frame generation input", .color = {{.image = dst, .load = QVK_DISCARD}}};
    if (qvk_cmd* cmd = qvk_pass_begin(QVK_WINDOW, &pass, 1))
    {
        const qvk_view view{};
        qvk_set_view(cmd, &view);
        if (fg.hdr)
            flathdr::drawTarget(cmd, w, h, inputGain(true));
        else
            flathdr::drawSdr(cmd);
        qvk_pass_end(cmd);
    }
}

void readPixels(qvk_image tex, za::Vector<unsigned char>& out)
{
    out.resize(static_cast<size_t>(fg.w) * static_cast<size_t>(fg.h) * 4);
    if (!qvk_read(tex, 0, 0, {0, 0, fg.w, fg.h}, QVK_RGBA8, out.data()))
        fail("Couldn't read the frame generation image.");
}
[[nodiscard]] int pixelDiff(const unsigned char* a, const unsigned char* b)
{
    return za::abs(a[0] - b[0]) + za::abs(a[1] - b[1]) + za::abs(a[2] - b[2]);
}

// The generated frame against its real neighbours, the scene's pixels (the HUD left out), in 6 bands of rows: the sum
// of |G - R1| + |G - R0| over the sum of |R1 - R0|, the worst band's. A frame between the two reads 1 to ~1.6 (each
// pixel between theirs, or the picture moved part way); one warped by wrong depth, motion or camera far over it (its
// pixels in neither: flathdr3's HDR stairs 2.7 to 5). -1: too little moved.
[[nodiscard]] double warpError(const za::Vector<unsigned char>& prev,
                               const za::Vector<unsigned char>& cur,
                               const za::Vector<unsigned char>& hud,
                               const za::Vector<unsigned char>& gen)
{
    constexpr int bands      = 6;
    double        off[bands] = {}, gap[bands] = {};
    const size_t  rowBytes = static_cast<size_t>(fg.w) * 4;
    for (size_t i = 0; i < cur.size(); i += 4)
    {
        if (pixelDiff(&cur[i], &hud[i]) <= 48)
        {
            const size_t b = (i / rowBytes) * bands / static_cast<size_t>(fg.h);
            off[b] += pixelDiff(&gen[i], &cur[i]) + pixelDiff(&gen[i], &prev[i]);
            gap[b] += pixelDiff(&cur[i], &prev[i]);
        }
    }
    double worst = -1.0;
    for (int b = 0; b < bands; b++)
    {
        if (gap[b] > 2.0 * static_cast<double>(cur.size() / 4 / bands))
        {
            worst = q_max(worst, off[b] / gap[b]);
        }
    }
    return worst;
}

// The test's HUD check (vr_dlssfg_test) and the review shots (vr_dlssfg_shot): the backbuffer, the HUD-less copy and
// the first generated frame read back (bottom-first rows, all three); `prev`: the last real frame's set, `count` frames
// generated (the warp measure: each of them)
// HDR output: compare both images with the expected frame_generation_present.frag outputs in floats, the
// real frame, and NGX's with every pixel the 2D pass drew on it, times the gain, to a half float's rounding.
[[nodiscard]] int wrongHdrPixels(const Set& s, float gain)
{
    const auto read = [&](qvk_image tex)
    {
        za::Vector<float> out;
        out.resize(static_cast<size_t>(fg.w) * static_cast<size_t>(fg.h) * 4);
        if (!qvk_read(tex, 0, 0, {0, 0, fg.w, fg.h}, QVK_RGBA32F, out.data()))
            fail("Couldn't read the frame generation HDR image.");
        return out;
    };
    const za::Vector<float> bb = read(s.backbuffer), hud = read(s.hudless), gen = read(s.generated[0]);
    const za::Vector<float> shown = read(fg.shown[0]), presented = read(fg.shown[1]);
    const auto              same = [&](const float* got, const float* want)
    {
        bool ok = true;
        for (int c = 0; c < 3; c++)
        {
            const float w = want[c] * gain;
            ok            = ok && za::abs(got[c] - w) <= za::abs(w) / 1024.f + 1e-6f; // (false for a NaN)
        }
        return ok;
    };
    int   wrong = 0;
    float most  = 0.f;
    for (int y = 0; y < fg.h; y++)
    {
        for (int x = 0; x < fg.w; x++)
        {
            const size_t i    = (static_cast<size_t>(y) * fg.w + x) * 4;
            const size_t up   = (static_cast<size_t>(fg.h - 1 - y) * fg.w + x) * 4;
            const bool   drew = bb[i] != hud[i] || bb[i + 1] != hud[i + 1] || bb[i + 2] != hud[i + 2];
            wrong += same(&presented[up], &bb[i]) && same(&shown[up], drew ? &bb[i] : &gen[i]) ? 0 : 1;
            most = q_max(most, presented[up]);
        }
    }
    Con_Printf("dlssfg: HDR images compared in floats, gain %g, brightest red %.2f\n", gain, most);
    return wrong;
}

void inspect(const Set& s, const Set& prev, int count, const qvk_pair& images)
{
    for (int i = 0; i < 2; ++i)
    {
        if (!fg.shown[i].id)
            fg.shown[i] = makeImage("frame generation test");
        qvk_pair_draw(fg.shown[i], &images, i == 0 ? 0u : static_cast<unsigned>(count), false);
    }
    za::Vector<unsigned char> bb, hud, gen, before;
    readPixels(s.backbuffer, bb);
    readPixels(s.hudless, hud);
    za::Vector<unsigned char> shown, presented;
    readPixels(fg.shown[0], shown);     // (the right way up: row y comes from h - 1 - y)
    readPixels(fg.shown[1], presented); // (the real frame as presented: upright, HDR output unscaled)
    readPixels(prev.backbuffer, before);
    for (int i = count - 1; i >= 0; i--) // (the first last: `gen` the HUD check's and the shot's)
    {
        // NOLINTNEXTLINE(clang-analyzer-security.ArrayBound): count <= maxCount <= kMaxGenerated
        readPixels(s.generated[i], gen);
        if (fg.test.left > 0 && fg.test.left <= fg.test.total / 2 && vr_fixed_frames.value != 0.f)
        {
            const double err = warpError(before, bb, hud, gen);
            if (err >= 0.0)
            {
                fg.test.warpFrames++;
                fg.test.warpSum += err;
                fg.test.warpWorst = q_max(fg.test.warpWorst, err);
            }
        }
    }
    if (fg.test.hudWanted)
    {
        fg.test.hudWanted = false;
        fg.test.hudDone   = true;
        int hudPixels = 0, smeared = 0, moved = 0, wrong = 0;
        for (size_t i = 0; i < bb.size(); i += 4)
        {
            const size_t px = i / 4;
            const size_t up = (static_cast<size_t>(fg.h - 1) - px / fg.w) * fg.w + px % fg.w;
            // The generated image must keep every HUD pixel from the real frame.
            const unsigned char* const want = pixelDiff(&bb[i], &hud[i]) != 0 ? &bb[i] : &gen[i];
            wrong += pixelDiff(&presented[up * 4], &bb[i]) != 0 || pixelDiff(&shown[up * 4], want) != 0 ? 1 : 0;
            if (pixelDiff(&bb[i], &hud[i]) > 48)
            {
                hudPixels++;
                smeared += pixelDiff(&shown[up * 4], &presented[up * 4]) > 48 ? 1 : 0;
            }
            else
            {
                moved += pixelDiff(&gen[i], &bb[i]) > 24 ? 1 : 0;
            }
        }
        fg.test.hudPixels   = hudPixels;
        fg.test.smeared     = smeared;
        fg.test.movedPixels = moved;
        fg.test.wrongPixels = fg.hdr ? wrongHdrPixels(s, images.gain) : wrong; // (HDR: `wrong` is of clamped bytes)
    }
    if (fg.shotWanted)
    {
        fg.shotWanted = false;
        const bool ok = Image_WritePNG("dlssfg_real.png", bb.data(), fg.w, fg.h, 32, true) &&
                        Image_WritePNG("dlssfg_hudless.png", hud.data(), fg.w, fg.h, 32, true) &&
                        Image_WritePNG("dlssfg_generated.png", gen.data(), fg.w, fg.h, 32, true) &&
                        Image_WritePNG("dlssfg_shown.png", shown.data(), fg.w, fg.h, 32, false) &&
                        Image_WritePNG("dlssfg_prev.png", before.data(), fg.w, fg.h, 32, true);
        Con_Printf(
            "dlssfg_shot: %s dlssfg_real.png, dlssfg_hudless.png, dlssfg_generated.png (raw), dlssfg_shown.png, "
            "dlssfg_prev.png; warp error %.3f\n",
            ok ? "wrote" : "couldn't write",
            warpError(before, bb, hud, gen));
    }
}

#ifdef QVR_DLSSFG
// Inputs use bottom-first rows. Reflect clip Y, and map legacy depth if needed.
void camera(const dlss::FrameInputs& in, QvrDlssFgEval& e)
{
    const float s             = in.reversedZ ? 1.f : 0.5f;
    const float t             = in.reversedZ ? 0.f : 0.5f;
    const float toDisplay[16] = {1.f, 0.f, 0.f, 0.f, 0.f, -1.f, 0.f, 0.f, 0.f, 0.f, s, 0.f, 0.f, 0.f, t, 1.f};
    float       fromDisplay[16], invViewProj[16], a[16], b[16];
    temporal::mul4(toDisplay, in.proj, e.viewToClip);
    if (!temporal::invert4(e.viewToClip, e.clipToView) || !temporal::invert4(toDisplay, fromDisplay) ||
        !temporal::invert4(in.viewProj, invViewProj))
    {
        e.reset = 1;
        return;
    }
    temporal::mul4(toDisplay, in.prevViewProj, a);
    temporal::mul4(a, invViewProj, b);
    temporal::mul4(b, fromDisplay, e.clipToPrevClip);
    if (!temporal::invert4(e.clipToPrevClip, e.prevClipToClip))
    {
        e.reset = 1;
    }
    vec3_t angles, fwd, right, up;
    VectorCopy(in.angles, angles);
    AngleVectors(angles, fwd, right, up);
    VectorCopy(in.origin, e.pos);
    VectorCopy(fwd, e.fwd);
    VectorCopy(right, e.right);
    VectorCopy(up, e.up);
    e.nearPlane = in.nearUnits;
    e.farPlane  = in.farUnits;
    e.fovY      = r_refdef.fov_y * static_cast<float>(M_PI) / 180.f;
    e.aspect    = static_cast<float>(in.renderWidth) / static_cast<float>(q_max(in.renderHeight, 1));
}
#endif

void testFrame();

[[nodiscard]] bool marking()
{
    return fg.bench.left > 0 && fg.bench.started;
}

void mark(Mark m)
{
    if (!marking())
        return;
    Marks&   k = fg.marks;
    auto&    q = k.queries[k.frame % kMarkFrames][m / 2];
    qvk_cmd* c = qvk_stream_cmd(QVK_WINDOW);
    if (!(m & 1))
        q = qvk_query_begin(c, QVK_Q_TIME, "frame generation");
    else if (q.id)
        qvk_query_end(c, q);
}

void nextMarks()
{
    Marks& k = fg.marks;
    ++k.frame;
    for (int n = 0; n < kMarks / 2; ++n)
    {
        auto&    q = k.queries[k.frame % kMarkFrames][n];
        uint64_t out[4]{};
        if (q.id && qvk_query_done(q, out))
            k.durations[n].pushBack(static_cast<float>(out[0]) * 1e-6f);
        q = {};
    }
}
// A line of the bench's timeline: the values' median, 95th percentile and largest
void printSpread(const char* what, za::Vector<float>& v, const char* channel = "dlssfg_gpu")
{
    if (v.empty())
    {
        return;
    }
    za::quickSort(v.begin(), v.end());
    Con_Printf("%s: %-34s p50 %7.3f  p95 %7.3f  p99 %7.3f  worst %7.3f  (%d)\n",
               channel,
               what,
               static_cast<double>(v[v.size() / 2]),
               static_cast<double>(v[v.size() * 95 / 100]),
               static_cast<double>(v[v.size() * 99 / 100]),
               static_cast<double>(v.back()),
               static_cast<int>(v.size()));
}

void printTimeline()
{
    for (int i = 0; i < kMarkFrames; ++i)
        nextMarks();
    printSpread("HUD-less copy (ms)", fg.marks.durations[0]);
    printSpread("backbuffer copy (ms)", fg.marks.durations[1]);
    printSpread("frame generation (ms)", fg.marks.durations[2]);
    for (auto& durations : fg.marks.durations)
        durations.clear();
}

} // namespace

const char* unavailableReason()
{
    return reason(false); // (a menu row's look: never starts NGX)
}

bool wanted()
{
    return vr_flat_dlss_fg.value >= 1.f && flatplay::active() && !reason();
}

int multiplier()
{
    return wanted() && !fg.limited ? 1 + fg.allocated : 1;
}

// The real frames' interval, the beat's: the median of the last ones, so that one long frame doesn't stretch it and a
// slow stretch's end shows within three frames (the mean it was took about 25).
[[nodiscard]] double frameInterval()
{
    const int n = static_cast<int>(q_min(fg.timesIn, 5u));
    if (n == 0)
    {
        return 1.0 / 60.0;
    }
    double sorted[5];
    for (int i = 0; i < n; i++)
    {
        int at = i;
        for (; at > 0 && sorted[at - 1] > fg.times[i]; at--)
        {
            sorted[at] = sorted[at - 1];
        }
        sorted[at] = fg.times[i];
    }
    return sorted[n / 2];
}

bool present()
{
#ifdef QVR_DLSSFG
    const dlss::FrameInputs* in = dlss::frameInputs();
    fg.generated                = false;
    const bool taken            = fg.hudlessTaken;
    fg.hudlessTaken             = false;
    if (!taken || !in || !wanted())
    {
        fg.reset = true;
        fg.paused += wanted() ? 1 : 0;
        return false;
    }
    int w = 0, h = 0;
    VID_LoadingSize(&w, &h);
    if (w != fg.w || h != fg.h)
    {
        fg.reset = true;
        return false; // (the window and swapchain are resizing)
    }
    if (fg.hdr != flathdr::presentsHdr() || fg.hdr != (qvk_window_output() != QVK_SDR))
    {
        fg.reset = true;
        return false; // (the next present will reconfigure the swapchain)
    }
    const auto* api   = static_cast<const QvrDlssApi*>(dlss::moduleApi());
    Set&        s     = fg.sets[fg.cur];
    const int   count = fg.allocated;

    mark(kPresentBegin);
    windowInto(s.backbuffer, w, h);
    mark(kCopied);

    QvrDlssFgEval e{};
    e.width         = w;
    e.height        = h;
    e.renderWidth   = in->renderWidth;
    e.renderHeight  = in->renderHeight;
    e.count         = count;
    e.reset         = fg.reset || in->reset ? 1 : 0;
    e.depthInverted = in->reversedZ ? 1 : 0;
    e.hdr           = fg.hdr ? 1 : 0;
    e.mvScaleX      = static_cast<float>(in->renderWidth);
    e.mvScaleY      = static_cast<float>(in->renderHeight);
    e.jitterX       = in->jitterX;
    e.jitterY       = in->jitterY;
    camera(*in, e);
    mark(kGenerateBegin);
    bool ok       = api != nullptr;
    char why[192] = {};
    for (int i = 1; i <= count && ok; i++)
    {
        e.index = i;
        ok      = ngx::generate(*api,
                                e,
                                qvk_stream_cmd(QVK_WINDOW),
                                s.backbuffer,
                                s.hudless,
                                in->depth,
                                in->motion,
                                s.generated[i - 1],
                                why,
                                sizeof(why));
    }
    mark(kGenerateEnd);
    if (!ok)
    {
        fail(why[0] ? why : "Couldn't record Frame Generation's commands.");
        return false;
    }

    qvk_pair images{.real    = s.backbuffer,
                    .hudless = s.hudless,
                    .count   = static_cast<unsigned>(count),
                    .start   = marking() ? reflex::frameStart() : 0.,
                    .gain    = 1.f / inputGain(fg.hdr)};
    for (int i = 0; i < count; ++i)
        images.generated[i] = s.generated[i];
    const bool measure = fg.test.left > 0 && fg.test.left <= fg.test.total / 2 && vr_fixed_frames.value != 0.f;
    if ((!e.reset && (fg.test.hudWanted || measure)) || fg.shotWanted) // (the warp measure: fixed frames only)
    {
        inspect(s, fg.sets[(fg.cur + kSets - 1) % kSets], count, images);
    }

    // the present thread's: generated at once, the real one evenly after
    const double now = Sys_DoubleTime();
    const double dt  = now - fg.lastTime;
    if (!fg.reset && dt > 0.0 && dt < 0.1)
    {
        fg.times[fg.timesIn++ % 5] = dt;
    }
    fg.lastTime    = now;
    images.spacing = frameInterval() / (count + 1);
    fg.generated   = qvk_pair_request(&images);
    if (!fg.generated)
    {
        fg.reset = true;
        return false;
    }
    if (marking())
    {
        fg.bench.ownSeconds += Sys_DoubleTime() - reflex::frameStart();
    }
    fg.reset = false;
    fg.cur   = (fg.cur + 1) % kSets;
    fg.fgFrames++;
    return true;
#else
    return false;
#endif
}

const char* statusLine()
{
    if (vr_flat_dlss_fg.value < 1.f)
    {
        return "Frame Generation: off";
    }
    if (const char* why = reason())
    {
        q_snprintf(fg.status, sizeof(fg.status), "Frame Generation: unavailable: %s", why);
        return fg.status;
    }
    if (fg.limited)
        return "Frame Generation: waiting for swapchain capacity";
    const qvk_pair_stats st = qvk_pair_measure(false);
    q_snprintf(fg.status,
               sizeof(fg.status),
               "Frame Generation: %dx, %u frames, %u paused, present gap %.2f ms (spread %.2f)",
               multiplier(),
               fg.fgFrames,
               fg.paused,
               st.meanGapMs,
               st.spreadGapMs);
    return fg.status;
}

namespace
{

// vr_dlssfg_test's verdict: forced, off with the reason (and Reflex as set); else every frame of play generated, the
// presents the multiplier's (generated : real), evenly spaced (real clock: -RealTime), Reflex on with latency reports,
// and the HUD not smeared on a generated frame.
void finishTest()
{
    testkit::Tally t;
    if (force() > 0 || static_cast<int>(vr_flat_upscale.value) != kUpscaleDlss)
    {
        const char* why = reason();
        Con_Printf("dlssfg_test: forced %d (upscale %g): %s\n", force(), vr_flat_upscale.value, why ? why : "(none)");
        t.check(!wanted() && why, "dlssfg_test", "on despite the reason");
        t.check(fg.fgFrames == fg.test.fgFramesAtStart, "dlssfg_test", "generated while unavailable");
        const float       was        = vr_nvidia_force_unavailable.value;
        const int         forced[]   = {7, 8, 5};
        const char* const expected[] = {"nvngx_dlssg.dll", "RTX 40", "nvngx_dlss.dll"};
        for (int k = 0; k < 3; k++)
        {
            Cvar_SetValueQuick(&vr_nvidia_force_unavailable, static_cast<float>(forced[k]));
            const char* r = reason();
            Con_Printf("dlssfg_test: forced %d: %s\n", forced[k], r ? r : "(none)");
            t.check(!wanted() && r && strstr(r, expected[k]), "dlssfg_test", "a forced reason not reported");
        }
        Cvar_SetValueQuick(&vr_nvidia_force_unavailable, was);
    }
    else
    {
        const unsigned       frames = fg.fgFrames - fg.test.fgFramesAtStart;
        const qvk_pair_stats st     = qvk_pair_measure(false);
        const char*          why    = reason();
        Con_Printf("dlssfg: %dx, %u frames generated in %d, %u paused, %u failures%s%s\n",
                   multiplier(),
                   frames,
                   fg.test.total,
                   fg.paused - fg.test.pausedAtStart,
                   fg.fails,
                   why ? ": " : "",
                   why ? why : "");
        Con_Printf(
            "dlssfg: presents %u real, %u generated; gap %.2f ms (spread %.2f), generated to real %.2f ms, real to "
            "generated %.2f ms\n",
            st.real,
            st.generated,
            st.meanGapMs,
            st.spreadGapMs,
            st.meanGenToRealMs,
            st.meanRealToGenMs);
        Con_Printf("dlssfg: HUD %d pixels, %d smeared on the generated frame; %d scene pixels changed\n",
                   fg.test.hudPixels,
                   fg.test.smeared,
                   fg.test.movedPixels);
        Con_Printf("dlssfg: presented images: %d pixels wrong\n", fg.test.wrongPixels);
        t.check(fg.test.wrongPixels == 0,
                "dlssfg_test",
                "the presented images aren't the frame and NGX's, the right way up, or not compared");
        Con_Printf("dlssfg: warp error %.3f mean, %.3f worst over %d generated frames\n",
                   fg.test.warpFrames > 0 ? fg.test.warpSum / fg.test.warpFrames : -1.0,
                   fg.test.warpWorst,
                   fg.test.warpFrames);
        Con_Printf("dlssfg: %s\n", reflex::statusLine());
        t.check(wanted(), "dlssfg_test", "not on");
        // (flathdr3: the generated frames between their real neighbours, no band of rows warped; fixed frames only)
        const double warp = fg.test.warpFrames > 0 ? fg.test.warpSum / fg.test.warpFrames : -1.0;
        t.check(vr_fixed_frames.value == 0.f || (fg.test.warpFrames >= fg.test.total / 4 && warp <= 2.0),
                "dlssfg_test",
                "the generated frames warped (warp error over 2) or not measured");
        t.check(frames + 2 >= static_cast<unsigned>(fg.test.total) && fg.paused == fg.test.pausedAtStart,
                "dlssfg_test",
                "frames of play not generated");
        t.check(fg.fails == 0, "dlssfg_test", "failures");
        const unsigned perReal = static_cast<unsigned>(multiplier() - 1);
        t.check(st.real > 0 && st.generated + 4 * perReal >= st.real * perReal && st.generated <= st.real * perReal + 4,
                "dlssfg_test",
                "the presents aren't the multiplier's");
        t.check(reflex::active(), "dlssfg_test", "Reflex not on with Frame Generation");
        if (vr_fixed_frames.value == 0.f) // (pacing is real time: -RealTime runs)
        {
            const double longer = q_max(st.meanGenToRealMs, st.meanRealToGenMs);
            t.check(longer > 0.0 && za::abs(st.meanGenToRealMs - st.meanRealToGenMs) <= 0.35 * longer,
                    "dlssfg_test",
                    "generated and real frames unevenly spaced");
            // The frame rates (fgperf): the presents the multiplier's x the real frames, and the real frames at the
            // FPS limit (the cap is theirs; the main thread never held back by the present thread: that ratchet ran
            // 2x at ~10 real frames a second, and the cap x the multiplier on the driver's limit gave a quarter of it)
            const double seconds = q_max(1e-6, Sys_DoubleTime() - fg.test.clockStart);
            const double real    = (fg.test.total - fg.test.total / 2) / seconds;
            const double shown   = (qvk_window_shown() - fg.test.presentsAtClock) / seconds;
            const float  cap     = Cvar_VariableValue("host_maxfps");
            Con_Printf("dlssfg: real %.1f fps, presented %.1f fps (cap %g)\n", real, shown, cap);
            t.check(shown >= (multiplier() - 0.2) * real, "dlssfg_test", "presented frames not the multiplier's");
            t.check(cap <= 0.f || real >= 0.8 * cap, "dlssfg_test", "real frames well under the FPS limit");
        }
        t.check(fg.test.hudDone && fg.test.hudPixels > 50, "dlssfg_test", "the HUD not checked (or no HUD)");
        t.check(fg.test.smeared * 20 <= fg.test.hudPixels, "dlssfg_test", "the HUD smeared on the generated frame (>5%)");
        // (the HUD-less copy is this frame's view before the visor, crosshair and 2D pass: the HUD a part of the window
        // (e1m1's start: the visor's panels about 30%). It was the last frame's back buffer while the post-process ran:
        // 91% of the pixels "HUD", the generated frames all but the real one)
        t.check(fg.test.hudPixels * 2 < fg.w * fg.h, "dlssfg_test", "the HUD-less copy is not this frame's view");
        // (flathdr: frame generation on HDR output's scRGB images, the swapchain scRGB)
        Con_Printf("dlssfg: HDR output %s, images %s, swapchain %s\n",
                   flathdr::on() ? "on" : "off",
                   fg.hdr ? "scRGB" : "RGBA8",
                   (qvk_window_output() != QVK_SDR) ? "scRGB" : "SDR");
        t.check(flathdr::presentsHdr() == fg.hdr && fg.hdr == (qvk_window_output() != QVK_SDR),
                "dlssfg_test",
                "HDR output and frame generation's images disagree");
    }
    t.verdict("dlssfg_test");
}

void testFrame()
{
    if (fg.test.armed && (fg.fgFrames != fg.test.fgFramesAtStart || force() > 0 ||
                          static_cast<int>(vr_flat_upscale.value) != kUpscaleDlss || vr_flat_dlss_fg.value < 1.f))
    {
        fg.test.armed           = false;
        fg.test.left            = fg.test.total;
        fg.test.fgFramesAtStart = fg.fgFrames;
        fg.test.pausedAtStart   = fg.paused;
    }
    if (fg.test.left <= 0)
    {
        return;
    }
    fg.test.left--;
    if (fg.test.left == fg.test.total / 2)
    {
        fg.test.hudWanted = true;
        qvk_pair_measure(true); // (the pacing from here: the start's ramp left out)
        fg.test.clockStart      = Sys_DoubleTime();
        fg.test.presentsAtClock = qvk_window_shown();
    }
    if (fg.test.left == 0)
    {
        finishTest();
    }
}

} // namespace

void benchPresent(double presentSeconds)
{
    Bench& b = fg.bench;
    if (b.left <= 0)
    {
        return;
    }
    // NGX starts asynchronously. A fast run can finish all 90 warmup frames and even the sample before
    // the first generated frame. The slow-frame trial would then measure a different renderer.
    if (b.readyBy > 0.0)
    {
        if (!fg.generated)
        {
            if (Sys_DoubleTime() >= b.readyBy)
            {
                b.left = 0;
                Con_Printf("dlssfg_bench: no generated frame in 30 seconds. %s\n", statusLine());
                Con_Printf("dlssfg_bench: done\n");
            }
            return;
        }
        b.readyBy = 0.0;
    }
    if (marking())
    {
        nextMarks();
    }
    const double now = Sys_DoubleTime();
    if (b.warmup > 0)
    {
        if (b.slowMs > 0 && b.warmup <= 40)
        {
            Sys_Sleep(static_cast<unsigned long>(b.slowMs));
        }
        b.warmup--;
        return;
    }
    if (!b.started)
    {
        // Count completed presents at both boundaries. The last slow warmup pair can still be queued.
        qvk_window_finish();
        if (fg.generated)
        {
            // Preallocate off the pacing thread. Bound long runs to 20 MB at 4x.
            const unsigned frames = static_cast<unsigned>(q_min(b.total, 1'000'000));
            b.gaps.resize(frames * (1 + kMaxGenerated));
            b.latencies.resize(frames);
            b.samples = {b.gaps.data(), b.latencies.data(), static_cast<unsigned>(b.gaps.size()), frames};
            qvk_pair_record(&b.samples);
        }
        b.started         = true;
        b.start           = Sys_DoubleTime();
        b.lastPresent     = b.start;
        b.presentsAtStart = qvk_window_shown();
        b.sleepAtStart    = reflex::sleepSeconds();
        b.heldAtStart     = qvk_pair_measure(true).heldSeconds;
        return;
    }
    b.presentSeconds += presentSeconds;
    b.worstFrame  = q_max(b.worstFrame, now - b.lastPresent);
    b.lastPresent = now;
    if (--b.left > 0)
    {
        return;
    }
    qvk_window_finish();
    const double   seconds  = q_max(1e-6, Sys_DoubleTime() - b.start);
    const double   real     = b.total / seconds;
    const unsigned presents = qvk_window_shown() - b.presentsAtStart;
    const double   shown    = presents > 0 ? presents / seconds : real;
    Con_Printf(
        "dlssfg_bench: fg %dx, cap %g, vsync %g: real %.1f fps, presented %.1f fps (%.2fx), frame %.2f ms (worst "
        "%.2f), present call %.2f ms, reflex sleep %.2f ms, gpu %.2f ms\n",
        multiplier(),
        Cvar_VariableValue("host_maxfps"),
        Cvar_VariableValue("vid_vsync"),
        real,
        shown,
        shown / real,
        1000.0 / real,
        1000.0 * b.worstFrame,
        1000.0 * b.presentSeconds / b.total,
        1000.0 * (reflex::sleepSeconds() - b.sleepAtStart) / b.total,
        reflex::gpuRenderMs());
    const qvk_pair_stats st = qvk_pair_measure(false);
    Con_Printf(
        "dlssfg_bench: present thread: gap %.2f ms (spread %.2f), generated to real %.2f, real to generated %.2f, "
        "present call %.2f ms\n",
        st.meanGapMs,
        st.spreadGapMs,
        st.meanGenToRealMs,
        st.meanRealToGenMs,
        st.meanCallMs);
    Con_Printf("dlssfg_bench: main thread: frame start to its hand-over %.2f ms, held for the images %.2f ms of it\n",
               1000.0 * b.ownSeconds / b.total,
               1000.0 * (qvk_pair_measure(false).heldSeconds - b.heldAtStart) / b.total);
    qvk_pair_record(nullptr);
    b.gaps.resize(b.samples.gapCount);
    b.latencies.resize(b.samples.latencyCount);
    printSpread("present thread gaps (ms)", b.gaps, "dlssfg_bench");
    printSpread("simulation to real present (ms)", b.latencies, "dlssfg_bench");
    b.gaps      = {};
    b.latencies = {};
    b.samples   = {};
    printTimeline();
    Con_Printf("dlssfg_bench: done\n");
}

void shutdown()
{
    qvk_pair_record(nullptr);
    freeTargets();
    fg = Fg{};
}
void registerCommands()
{
    // vr_dlssfg_bench <frames> [slow ms]: that many frames timed on the clock (run it with vr_fixed_frames 0), then its
    // line; with a second number the 40 frames before them are slowed by it (does the beat recover?)
    Cmd_AddCommand("vr_dlssfg_bench",
                   []
    {
        qvk_pair_record(nullptr);
        fg.bench       = Bench{};
        fg.bench.total = Cmd_Argc() > 1 ? q_max(30, atoi(Cmd_Argv(1))) : 600;
        fg.bench.left  = fg.bench.total;
        if (vr_flat_dlss_fg.value >= 1.f && static_cast<int>(vr_flat_upscale.value) == kUpscaleDlss)
        {
            fg.bench.readyBy = Sys_DoubleTime() + 30.0;
        }
        fg.bench.warmup = 90;
        fg.bench.slowMs = Cmd_Argc() > 2 ? CLAMP(0, atoi(Cmd_Argv(2)), 90) : 0;
    });
    Cmd_AddCommand("vr_dlssfg_stats", [] { Con_Printf("%s\n", statusLine()); });
    // vr_dlssfg_shot: the next generated frame written with its real frame and HUD-less copy (dlssfg_*.png)
    Cmd_AddCommand("vr_dlssfg_shot", [] { fg.shotWanted = true; });
    // vr_dlssfg_test <frames>: that many frames, then the verdict (finishTest)
    Cmd_AddCommand("vr_dlssfg_test",
                   []
    {
        fg.test                 = DlssfgTest{};
        fg.test.total           = Cmd_Argc() > 1 ? q_max(16, atoi(Cmd_Argv(1))) : 120;
        fg.test.armed           = true;
        fg.test.fgFramesAtStart = fg.fgFrames;
        fg.test.pausedAtStart   = fg.paused;
        Con_Printf("dlssfg_test: %d frames, vr_flat_dlss_fg %g, forced %d\n", fg.test.total, vr_flat_dlss_fg.value, force());
    });
}

} // namespace qvr::dlssfg

using namespace qvr;

extern "C" unsigned VR_FrameGenShown(void)
{
    return qvk_pair_shown();
}

// gl_screen.c, after the 3D view and before the 2D pass: the test's frame
extern "C" void VR_FrameGenHudless(void)
{
    dlssfg::testFrame();
}

// R_RenderView, the window's view after the flat look and before the visor HUD and the crosshair (gl_rmain.c): the
// HUD-less copy of the window's image (frame generation's input: the visor, crosshair, HUD and messages are drawn after
// it, so they aren't interpolated; it used to be taken after the visor and crosshair, which then smeared).
extern "C" void VR_FrameGenView(void)
{
    dlssfg::fg.hudlessTaken = false;
    if (VR_RenderingEye() || VR_PortalDrawing() || !dlssfg::wanted() || !dlss::frameInputs() || !dlssfg::gameFrame())
    {
        return;
    }
    int w = 0, h = 0;
    VID_LoadingSize(&w, &h);
    if (w <= 0 || h <= 0 || !dlssfg::ensureTargets(w, h, flathdr::presentsHdr()))
    {
        return;
    }
    // The visor, HUD, crosshair and messages are drawn after this snapshot.
    // Run the same post-process now so both inputs have the same colors.
    if (R_NeedsPostprocess())
    {
        R_PostProcess();
    }
    const dlssfg::Set& set = dlssfg::fg.sets[dlssfg::fg.cur];
    dlssfg::mark(dlssfg::kHudlessBegin);
    dlssfg::windowInto(set.hudless, w, h);
    dlssfg::mark(dlssfg::kHudlessEnd);
    dlssfg::fg.hudlessTaken = true;
}
