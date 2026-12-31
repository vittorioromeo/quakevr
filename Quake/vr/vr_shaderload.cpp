#include "vr_svstatus.hpp"
// vr_shaderload.cpp -- the loading panel while the pipelines of the start are made (Quake/shaders/pipelines.txt, the
// groups; vk/vk_pipeline.c: on the job threads): "Compiling shaders: N / M" with a progress bar drawn on the CPU into a
// small image (the console font) and shown as the runtime's panel (an OpenXR quad layer: the headset keeps getting
// frames, no runtime dots) and in the window (small and centred over its last frame dimmed, flatloadbar2). Nothing else
// runs meanwhile (host.c _Host_Frame returns after it). The same panel during a map load: the hull's wait for the
// world's collision (VR_MapLoadingFrame), and the whole load's stages in player words once it has run a second
// (flatloadbar: qvr::loadbar, VR_LoadCount, VR_LoadPump), flat and VR. Each of its frames is one of the core's own:
// what the load has recorded ends before it (qvk_frame_end), so a range of the frame's memory (qvk_upload) isn't kept
// over a call that may draw it.

#include "q_types.h"
#include "vr_backend.hpp"
#include "vr_gatetransition.hpp"
#include "vr_stereo.hpp"
#include "cvars/vr_cvars_xr.hpp"
#include "cvars/vr_cvars_misc_s.hpp"
#include "cvars/vr_cvars_misc_t.hpp"
#include "cvars/vr_cvars_misc_l.hpp"
#include "q_defs.h"
#include "sys.h"
#include "strl_fn.h"
#include "common.h"
#include "cvar.h"
#include "console.h"
#include "wad.h"
#include "client.h"
#include "gl_texmgr.h"
#include "image.h"
#include "glquake.h"
#include "host.h"
#include "r_passes.h"
#include "vr_main.hpp"
#include "vr_mem.hpp"
#include "vr_startlog.hpp"

#include "vr_api_fs.h"
#include "vr_api_host.h"
#include "vr_api_runtime.h"
#include "qvk_pipelines.h"
#include "qvk_programs.h"

#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strlen.hpp"
#include "Zancle/Base/Strncmp.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/MinMax.hpp"

// vk/vk_selftest_window.c, for vr_load_panel_wrapped: how a picture lies in a runtime's image.
extern "C" void vk_window_runtimes(void (*draw)(qvk_image to), const byte* rows, int w, int h, int wrong[3]);

namespace
{

constexpr int imageWidth  = 768;
constexpr int imageHeight = 192;

struct LoadState
{
    unsigned char pixels[imageWidth * imageHeight * 4]{}; // RGBA, bottom row first (GL's)
    qvk_image     panel{};                                // them
    qvk_image     backdrop{};           // the window's last frame before the panel (flatloadbar2; none: black)
    float         backdropLight  = 0.f; // ... its brightness under the panel
    unsigned      backdropFrame  = 0;   // ... the frame it was taken from (VID_LoadingLastFrame; 0: none)
    char          windowShot[64] = "";  // vr_load_panel_shot: the window's next image saved too, as screenshots/<this>
    bool          firstShown     = false; // the first loading frame noted in the start-up trace
    double        started        = 0.0;   // its time (Sys_DoubleTime)
    int           frames = 0, panelFrames = 0,
                  windowFrames = 0;         // this set's loading frames; those shown in the headset, in the window
    double        swapped      = 0.0;       // s in the window's presents (since the map load's start: its end line)
    int           lastDone = -1, steps = 0; // the progress seen: how many times it moved
    bool          earlyStarted  = false;    // the VR session started for it (qvr::startForLoading)
    bool          starting      = false;    // the start's pipelines are being made
    int           pipelines     = 0;
    double        asked         = 0.0; // when they were asked for (Sys_DoubleTime)
    bool          warmedHalf    = false;
    unsigned      warmedSamples = 0;     // bit mask of queued sample counts
    bool          mobileToo     = false; // the group `mobile` queued with them
};
LoadState load;

constexpr double earlyAfter = 0.5; // s of the start's pipelines after which the VR session is started for them (from the cache: less)

// The window's pixels read back (the backdrop, the window's shot: the main thread, used within the call).
struct PanelScratch
{
    za::Vector<unsigned char> window;
    auto                      members()
    {
        return qvr::mem::list(window);
    }
};
qvr::mem::Scratch<PanelScratch> shaderloadScratch{"loadpanel"}; // seat-shared: a scratch buffer filled and read in one call

void shaderloadPut(int x, int y, unsigned rgba)
{
    if (x < 0 || y < 0 || x >= imageWidth || y >= imageHeight)
    {
        return;
    }
    unsigned char* p = load.pixels + ((imageHeight - 1 - y) * imageWidth + x) * 4;
    ZA_MEMCPY(p, &rgba, 4);
}

void fill(int x0, int y0, int w, int h, unsigned rgba)
{
    for (int y = y0; y < y0 + h; y++)
    {
        for (int x = x0; x < x0 + w; x++)
        {
            shaderloadPut(x, y, rgba);
        }
    }
}

[[nodiscard]] unsigned rgba(int r, int g, int b)
{
    const unsigned char c[4] = {static_cast<unsigned char>(r), static_cast<unsigned char>(g), static_cast<unsigned char>(b), 255};
    unsigned v;
    ZA_MEMCPY(&v, c, 4);
    return v;
}

// A line in the console font (gfx.wad's conchars: 16x16 characters of 8x8, palette 0 clear), `scale` image pixels a
// font pixel, centred; at most as many characters as fit.
void text(const char* s, int y, int scale, bool alt)
{
    lumpinfo_t* info = nullptr;
    const byte* font = static_cast<const byte*>(W_GetLumpName("conchars", &info));
    if (!font || !info || info->disksize < 128 * 128)
    {
        return;
    }
    const int fit = (imageWidth - 24) / (8 * scale); // (clear of the edge)
    const int n   = za::min(static_cast<int>(ZA_STRLEN(s)), fit);
    const int x0  = (imageWidth - n * 8 * scale) / 2;
    for (int i = 0; i < n; i++)
    {
        const int   c     = (static_cast<unsigned char>(s[i]) & 127) | (alt ? 128 : 0);
        const byte* glyph = font + (c / 16) * 128 * 8 + (c % 16) * 8;
        for (int gy = 0; gy < 8; gy++)
        {
            for (int gx = 0; gx < 8; gx++)
            {
                const byte index = glyph[gy * 128 + gx];
                if (index)
                {
                    fill(x0 + (i * 8 + gx) * scale, y + gy * scale, scale, scale, d_8to24table[index] | 0xff000000u);
                }
            }
        }
    }
}

// The panel: a heading, a bar done/total full, a line under it and a footer (the shaders' and a map load's: shared).
void drawPanel(const char* heading, int done, int total, const char* last, const char* footer)
{
    const unsigned background = rgba(18, 14, 10);
    fill(0, 0, imageWidth, imageHeight, background);
    const unsigned edge = rgba(110, 80, 40);
    fill(0, 0, imageWidth, 3, edge);
    fill(0, imageHeight - 3, imageWidth, 3, edge);
    fill(0, 0, 3, imageHeight, edge);
    fill(imageWidth - 3, 0, 3, imageHeight, edge);

    text("QUAKE VR", 14, 4, true);
    text(heading, 58, 2, false);

    const int barX = 48, barY = 88, barW = imageWidth - 96, barH = 22;
    fill(barX - 2, barY - 2, barW + 4, barH + 4, edge);
    fill(barX, barY, barW, barH, rgba(30, 24, 18));
    const int filled = total > 0 ? barW * za::min(done, total) / total : 0;
    fill(barX, barY, filled, barH, rgba(200, 150, 60));

    text(last && *last ? last : "", 124, 2, false);
    text(footer, 156, 2, true);
}

void drawImage(int done, int total, const char* last, double seconds)
{
    char heading[64];
    q_snprintf(heading, sizeof(heading), "Compiling shaders: %d / %d", done, total);
    drawPanel(heading, done, total, last, va("%.0f s - the next starts take them from the cache", seconds));
}

// A frame is being drawn (a load's first one still counts its stages), or a pass is open: the panel would end the
// core's frame under those who draw. That frame shows a picture itself.
[[nodiscard]] bool othersDraw()
{
    return VID_FrameBegun() || R_OpenPass(nullptr);
}

// The pixels into the panel's picture, in a frame of the core's own.
void upload()
{
    VID_EndCoreFrame();
    const qvk_image_desc desc{.name = "loading panel", .format = QVK_RGBA8, .width = imageWidth, .height = imageHeight};
    qvk_image_ensure(&load.panel, &desc);
    qvk_image_write(load.panel, 0, 0, qvk_rect{0, 0, imageWidth, imageHeight}, load.pixels, imageWidth * 4);
}

constexpr qvk_state pictureState{.program = QVK_PICTURE, .vertex = QVK_V_NONE, .cull = QVK_CULL_NONE};

// A whole picture at x, y, w x h of a target of `size`, its brightness scaled. Drawn sharp at half its size, a pixel's middle lies
// just between two texels: moved a sixteenth of one, so that it is always the upper right one, as OpenGL's blit took it.
void drawPicture(qvk_cmd* c, qvk_image picture, qvk_sampler filter, const qvk_rect& at, const qvk_image_desc& size, float light)
{
    const float             w = static_cast<float>(size.width), h = static_cast<float>(size.height);
    const qvk_image_desc*   from = qvk_image_info(picture);
    const float             u    = filter == QVK_NEAREST ? 0.0625f / static_cast<float>(from->width) : 0.f;
    const float             v    = filter == QVK_NEAREST ? 0.0625f / static_cast<float>(from->height) : 0.f;
    const qvk_block_picture block{
        .Place    = {static_cast<float>(at.x) / w,
                     static_cast<float>(at.y) / h,
                     static_cast<float>(at.x + at.w) / w,
                     static_cast<float>(at.y + at.h) / h},
        .Part     = {u, v, 1.f + u, 1.f + v},
        .Tint     = {light, light, light, 1.f},
        .Picture_ = qvk_sample(picture, filter),
    };
    const qvk_draw_desc draw{.state = &pictureState, .block = &block, .blocksize = sizeof(block), .count = 6};
    qvk_draw(c, &draw);
}

// (cleared, not only discarded: a picture whose pipeline isn't made yet is left out)
[[nodiscard]] qvk_cmd* beginPanelPass(qvk_stream stream, const char* name, qvk_image to, bool flipped)
{
    qvk_pass pass{.name = name, .flipped = flipped};
    pass.color[0]          = {.image = to, .load = QVK_CLEAR};
    pass.color[0].clear[3] = 1.f;
    qvk_cmd* const c       = R_BeginPass(stream, &pass, 1, nullptr);
    const qvk_view view{};
    qvk_set_view(c, &view);
    return c;
}

// The panel over the whole of a runtime's image.
void drawInRuntimesImage(qvk_image image)
{
    const qvk_image_desc size = *qvk_image_info(image);
    qvk_cmd* const       c    = beginPanelPass(QVK_EYES, "loading panel (headset)", image, true);
    drawPicture(c, load.panel, QVK_LINEAR, qvk_rect{0, 0, size.width, size.height}, size, 1.f);
    R_EndPass(c);
}

// The headset: the image into the runtime's panel (its quad layer) and the frame ended with no eyes.
void toHeadset()
{
    qvr::Backend* be = qvr::backend();
    if (!be || !be->frameActive())
    {
        return;
    }
    const qvk_image image = qvr::frameState().shouldRender ? be->acquirePanelImage(imageWidth, imageHeight) : qvk_image{};
    if (image.id)
    {
        drawInRuntimesImage(image);
        be->releasePanelImage();
        load.panelFrames++;
    }
    // (a level's change: the panel before what covers the load, the eyes' last frame)
    const bool covered = qvr::gatetransition::covers() && qvr::frameState().shouldRender &&
                         qvr::gatetransition::holdOrFill(*be);
    be->endFrame(covered);
}

// The window's w x h pixels, opaque, into the scratch (RGBA, bottom row first).
[[nodiscard]] za::Vector<unsigned char>& readWindow(int w, int h)
{
    za::Vector<unsigned char>& px = shaderloadScratch.window;
    px.clear();
    px.resize(static_cast<za::SizeT>(w) * static_cast<za::SizeT>(h) * 4, static_cast<unsigned char>(0));
    if (!qvk_read(qvk_window_image(), 0, 0, qvk_rect{0, 0, w, h}, QVK_RGBA8, px.data()))
    {
        Con_SafePrintf("loading panel: the window's picture can't be read\n");
    }
    for (za::SizeT i = 3; i < px.size(); i += 4)
    {
        px[i] = 255;
    }
    return px;
}

// The panel's backdrop (flatloadbar2, his words: "the previous screen (e.g. console) visible underneath"): the window's
// last frame (the console, a menu, the map before: a load draws none), copied when the panel first shows after it, once a
// load, then put under each of the panel's frames at half its brightness (a 50% black over it). None (the start's
// pipelines: nothing drawn yet): black.
void takeBackdrop()
{
    const unsigned frame = VID_LoadingLastFrame();
    if (frame == load.backdropFrame)
    {
        return; // (the same frame: kept; the window resized meanwhile: stretched to it)
    }
    load.backdropFrame = frame;
    if (!frame)
    {
        return;
    }
    const qvk_image window = qvk_window_image();
    qvk_image_desc  desc   = *qvk_image_info(window);
    desc.name              = "loading panel's backdrop";
    desc.use               = QVK_COPIED;
    qvk_image_ensure(&load.backdrop, &desc);
    qvk_copy(qvk_stream_cmd(QVK_WINDOW), load.backdrop, 0, 0, 0, 0, window, 0, 0, qvk_rect{0, 0, desc.width, desc.height});
    load.backdropLight = qvr::gatetransition::covers() ? 1.f : 0.5f;
    if (developer.value) // (a safe print: no redraw from inside the panel's frame)
    {
        Con_SafePrintf("loading panel: the window's last frame (%dx%d) taken as its backdrop\n", desc.width, desc.height);
    }
}

// The backdrop given back (the load over); its frame kept, so the panel's own frames never become one.
void dropBackdrop()
{
    if (load.backdrop.id)
    {
        qvk_image_destroy(&load.backdrop);
    }
}

// The panel's width in a w x h window (his words: "much smaller, centered"): a third of the window at most, scaled
// with it, at a ratio to the image that keeps the console font sharp: half (the image draws in 2x2 blocks: each a
// pixel) or a whole multiple (at least half: a small window).
[[nodiscard]] int panelWidth(int w, int h)
{
    const int most = za::min(w / 3, (h / 3) * imageWidth / imageHeight);
    return most < imageWidth ? imageWidth / 2 : imageWidth * (most / imageWidth);
}

// The window: its last frame dimmed (takeBackdrop), the image over it, centred, then shown. Ends the core's frame.
void toWindow()
{
    int w = 0, h = 0;
    VID_LoadingSize(&w, &h);
    if (!VR_NoWindow() && w > 0 && h > 0)
    {
        takeBackdrop();
        // (over the hub's portal's picture, which stays as it is: half as large, at its foot)
        const bool           low  = qvr::gatetransition::covers();
        const int            dw   = low ? panelWidth(w, h) / 2 : panelWidth(w, h);
        const int            dh   = dw * imageHeight / imageWidth;
        const int            dy   = low ? h / 24 : (h - dh) / 2;
        const qvk_image      to   = qvk_window_image();
        const qvk_image_desc size = *qvk_image_info(to);
        qvk_cmd* const       c    = beginPanelPass(QVK_WINDOW, "loading panel (window)", to, false);
        if (load.backdrop.id)
        {
            const qvk_image_desc* from = qvk_image_info(load.backdrop);
            const bool            same = from->width == w && from->height == h;
            drawPicture(c, load.backdrop, same ? QVK_NEAREST : QVK_LINEAR, qvk_rect{0, 0, w, h}, size, load.backdropLight);
        }
        drawPicture(c, load.panel, low ? QVK_LINEAR : QVK_NEAREST, qvk_rect{(w - dw) / 2, dy, dw, dh}, size, 1.f);
        R_EndPass(c);
        if (load.windowShot[0]) // (a test aid: what the window shows, before it is shown)
        {
            char path[MAX_OSPATH];
            q_snprintf(path, sizeof(path), "%s/screenshots/%s", com_gamedir, load.windowShot);
            COM_CreatePath(path);
            const bool saved = Image_WritePNGPath(path, readWindow(w, h).data(), w, h, 32, false);
            Con_SafePrintf("loading panel: %s screenshots/%s (the window, %dx%d: the panel %dx%d, %s)\n",
                           saved ? "saved" : "couldn't save",
                           load.windowShot,
                           w,
                           h,
                           dw,
                           dh,
                           load.backdrop.id ? "over the last frame dimmed" : "on black");
            load.windowShot[0] = '\0';
        }
        load.windowFrames++;
    }
    const double swapStart = Sys_DoubleTime();
    VID_LoadingSwap();
    load.swapped += Sys_DoubleTime() - swapStart;
}

// One frame of a map load's panel (the hull's wait and the whole load's stages: shared): drawn, into the headset (VR
// running, or started for it at a start) and the window. Returns the frames that reached the headset.
int mapPanelFrame(const char* heading, const char* detail, double share, const char* footer, bool& earlyStarted)
{
    if (!qvr::backend() && qvr::startForLoading())
    {
        earlyStarted = true;
    }
    constexpr int barSteps = 1000;
    drawPanel(heading, static_cast<int>(za::max(0.0, za::min(share, 1.0)) * barSteps), barSteps, detail, footer);
    upload();
    int shown = 0;
    if (qvr::loadingFrameBegin())
    {
        const int before = load.panelFrames;
        toHeadset();
        shown = load.panelFrames - before;
    }
    toWindow();
    return shown;
}

// The next frame's window image saved too, as screenshots/<file's name>_window.png (vr_load_panel_shot: before the frame).
void armWindowShot(const char* file)
{
    const int stem = static_cast<int>(ZA_STRLEN(file)) - 4; // (less ".png")
    q_snprintf(load.windowShot, sizeof(load.windowShot), "%.*s_window.png", za::max(stem, 0), file);
}

// The panel's image as drawn last saved as screenshots/<file> (vr_load_panel_shot, a test aid).
void savePanel(const char* file, double share, const char* heading)
{
    load.windowShot[0] = '\0'; // (no window: none saved)
    char path[MAX_OSPATH];
    q_snprintf(path, sizeof(path), "%s/screenshots/%s", com_gamedir, file);
    COM_CreatePath(path);
    const bool saved = Image_WritePNGPath(path, load.pixels, imageWidth, imageHeight, 32, false); // (bottom row first: flipped)
    Con_SafePrintf("loading panel: %s screenshots/%s at %.0f%% (\"%s\")\n",
                   saved ? "saved" : "couldn't save",
                   file,
                   share * 100.0,
                   heading);
}

} // namespace

// vr_load_panel_wrapped, a test after a load: the last panel as the headset gets it, in an image that stands for the runtime's.
extern "C" void VR_LoadPanelWrapped_f(void)
{
    int wrong[3]{};
    upload();
    vk_window_runtimes(drawInRuntimesImage, load.pixels, imageWidth, imageHeight, wrong);
    Con_SafePrintf("vr_load_panel_wrapped: %s: %d pixels wrong read bottom row first, %d from the image's top (upside down: %d)\n",
                   !wrong[0] && !wrong[1] && wrong[2] > 1000 ? "PASS" : "FAIL",
                   wrong[0],
                   wrong[1],
                   wrong[2]);
}

// The start's pipelines are made: the trace's step ended, the panel's frames said.
static void panelOver()
{
    VR_StepEnd();
    Con_SafePrintf("loading panel: %d frames (%d in the headset, %d in the window), progress moved %d times%s\n",
                   load.frames,
                   load.panelFrames,
                   load.windowFrames,
                   load.steps,
                   load.earlyStarted ? "; the VR session started early for it" : "");
    load.firstShown = false;
    dropBackdrop();
}

// The start's pipelines asked for, those of the play once they are done (it goes on with these being made).
// -vkwarm <group>: another group waited for (play: a first start on a slow headset, for this panel's tests).
extern "C" void VR_PipelinesStart(void)
{
    const int warm     = COM_CheckParm("-vkwarm");
    load.warmedSamples = COM_CheckParm("-vkfullwarm") ? ~0u : 0u;
    load.mobileToo     = !VR_Android() || load.warmedSamples;
    qvk_pipelines_warm(qvk_pipelines_txt, warm && warm + 1 < com_argc ? com_argv[warm + 1] : "start", 0);
    load.warmedHalf = false;
    load.pipelines  = qvk_pipelines_left();
    load.starting   = true;
    load.asked      = Sys_DoubleTime();
    VR_GPUStep("pipelines: %d begun", load.pipelines);
}

// On a tiler each VkPipeline keeps driver storage until the device is
// closed. The standalone presets use one sample. Queue whole additional
// sample counts only when the player selects them, including both eye
// layouts, post-processing and the direct paths. Sample counts are powers
// of two, so each occupies one bit and reselecting it is free.
// The group `mobile` holds what no standalone preset draws. A headset queues
// it once a frame needs it (VR_WarmMobile), a PC under -vkmobile always.
extern "C" void VR_WarmSamples(int samples)
{
    if (samples > 0 && !(load.warmedSamples & static_cast<unsigned>(samples)))
    {
        load.warmedSamples |= static_cast<unsigned>(samples);
        qvk_pipelines_warm(qvk_pipelines_txt, "quest", samples);
        if (load.mobileToo)
        {
            qvk_pipelines_warm(qvk_pipelines_txt, "mobile", samples);
        }
    }
}

extern "C" void VR_WarmHalfMotion()
{
    if (!load.warmedHalf)
    {
        load.warmedHalf  = true;
        const bool tiler = qvk_device()->tiler;
        qvk_pipelines_warm_half_motion(qvk_pipelines_txt, tiler ? "quest" : "play");
        if (tiler && load.mobileToo)
        {
            qvk_pipelines_warm_half_motion(qvk_pipelines_txt, "mobile");
        }
    }
}

extern "C" void VR_WarmMobile(void)
{
    if (load.mobileToo)
    {
        return;
    }
    load.mobileToo = true;
    for (unsigned samples = 1; samples <= load.warmedSamples; samples <<= 1)
    {
        if (load.warmedSamples & samples)
        {
            qvk_pipelines_warm(qvk_pipelines_txt, "mobile", static_cast<int>(samples));
        }
    }
    if (load.warmedHalf)
    {
        qvk_pipelines_warm_half_motion(qvk_pipelines_txt, "mobile");
    }
}

extern "C" int VR_PipelinesPending(void)
{
    if (load.starting && !qvk_pipelines_left())
    {
        load.starting = false;
        VR_GPUStep("pipelines: done in %.0f ms", (Sys_DoubleTime() - load.asked) * 1000.0);
        if ((qvr::vr_xr_spacewarp.value || qvr::vr_spacewarp_test.value) && !qvr::vr_taa.value)
            VR_WarmHalfMotion();
        if (!qvk_device()->tiler)
        {
            qvk_pipelines_warm(qvk_pipelines_txt, "play", 0);
        }
        else if (load.warmedSamples != ~0u)
        {
            VR_WarmSamples(1);
        }
        else
        {
            qvk_pipelines_warm(qvk_pipelines_txt, "quest", 0);
            qvk_pipelines_warm(qvk_pipelines_txt, "mobile", 0);
        }
        if (load.firstShown)
        {
            panelOver();
        }
    }
    return load.starting ? 1 : 0;
}

extern "C" int VR_ShadersLoadingFrame(void)
{
    if (!VR_PipelinesPending())
    {
        return 0;
    }
    const double now = Sys_DoubleTime();
    if (!load.firstShown)
    {
        load.firstShown = true;
        load.started    = now;
        load.frames = load.panelFrames = load.windowFrames = load.steps = 0;
        load.lastDone                                                   = -1;
        load.earlyStarted                                               = false;
        VR_StepBegin("pipelines: the loading panel's frames"); // (the start-up trace: ended at panelOver)
    }
    const int total = load.pipelines;
    const int done  = za::max(0, total - qvk_pipelines_left());
    if (done != load.lastDone)
    {
        load.steps++;
        load.lastDone = done;
    }
    load.frames++;
    // A first start (seconds, not the cache's fraction of one): the VR session started now, before the configs, so the panel
    // reaches the headset (QUEST_OPTIMISATIONS.md 6zv). All from the cache: the start-up as before (the session after them).
    if (now - load.started > earlyAfter && qvr::startForLoading())
    {
        load.earlyStarted = true;
    }
    drawImage(done, total, "", now - load.started);
    upload();
    const int before = load.panelFrames;
    toHeadset();
    toWindow();
    if (load.panelFrames == before) // (nobody paced it: the threads that make them get the processor)
    {
        Sys_Sleep(10);
    }
    return 1;
}

// A map load's long wait (vr_hull.cpp settle: the world's collision compiled on the pool; vrstart's first load after it
// changed, i.e. after every update: ~45 s on a Quest 3, the main thread idle meanwhile). Without frames the headset showed
// the runtime's dots that long (at a start the VR session isn't even up: it starts after the configs' frame), and a player
// who closed the "stuck" game lost the compile (no cache written) and met it again at every start (questrelaunch). Each
// call: one frame of the same panel (the session started for it at a start, as for the shaders), unless the frame the
// host began is still open, which it ends. The host frame's own frame stays ended (its views skipped: frameActive).
// Returns whether a frame reached the headset (the runtime paced it), so its caller needn't sleep.
namespace
{
struct MapWait
{
    int  frames = 0, panelFrames = 0; // this wait's frames: pumped, shown in the headset
    bool earlyStarted = false;        // the VR session started for it
};
MapWait mapWait;             // seat-shared: the one map load's shader wait
void    barShownElsewhere(); // (below: the collision wait's frame, a frame of the load's too)
} // namespace

// The headset (VR running, or started for it at a start) and the window (flat-screen, or the desktop beside VR; not
// the Quest's immersive app: VR_NoWindow).
namespace qvr::shaderload
{
int mapLoadingWantedImpl()
{
    return qvr::vr_load_panel.value != 0.f && cls.state != ca_dedicated &&
           (qvr::backend() || host_framecount == 0 || !VR_NoWindow());
}

int mapLoadingFrameImpl(const char* heading, const char* detail, double done, double seconds)
{
    if (!VR_MapLoadingWanted() || othersDraw())
    {
        return 0;
    }
    mapWait.frames++;
    const double share = za::max(0.0, za::min(done, 1.0));
    const bool   shot  = qvr::vr_load_panel_shot.value > 0.f && share >= qvr::vr_load_panel_shot.value;
    if (shot) // (a test aid: the image saved once, as drawn below)
    {
        Cvar_SetValueQuick(&qvr::vr_load_panel_shot, 0.f);
        armWindowShot("load_panel.png");
    }
    const int shown = mapPanelFrame(heading,
                                    detail,
                                    share,
                                    va("%.0f s - the next loads take it from the cache", seconds),
                                    mapWait.earlyStarted);
    mapWait.panelFrames += shown;
    barShownElsewhere();
    if (shot)
    {
        savePanel("load_panel.png", share, heading);
    }
    return shown; // (none shown, e.g. flat-screen, the headset asleep or a mock backend that doesn't pace: the caller sleeps)
}

void mapLoadingDoneImpl(const char* map, double seconds)
{
    if (mapWait.frames)
    {
        Con_SafePrintf("loading panel: %s's collision, %.1f s: %d frames (%d in the headset)%s\n",
                       map,
                       seconds,
                       mapWait.frames,
                       mapWait.panelFrames,
                       mapWait.earlyStarted ? "; the VR session started early for it" : "");
    }
    mapWait = MapWait{};
}
} // namespace qvr::shaderload

// The whole load's panel (flatloadbar, archive/ROUND26.md): his flat vrstart took 13 s with nothing shown (the entities' spawn
// 6.2 s, the model light grid rebuilt 5.1 s). While a map load runs (from its command, vr_startup.cpp's timing, to its
// first frame drawn), the stages it is in (the trace's steps, VR_StepBegin; ended by VR_StepEnd or VR_TimeMark) are
// followed whether or not the trace runs; once the load has run a second, the innermost stage with words is shown
// with a bar: its own count where it counts (VR_LoadCount: the entities, the light grid's layers, the models, the
// sounds), else the share of the load's stages done (the last load's count of them the whole). Drawn from inside the
// long stages (their counts, the model loads: VR_LoadPump) and at each stage's start and end, at most every 100 ms.
namespace
{

constexpr double showAfter = 1.0; // s a load runs before its panel shows (a fast load shows nothing)
constexpr double drawEvery = 0.1; // s between its frames, at most (each a few ms: the image, the swap, the headset's frame)
constexpr int stageDepth   = 8;  // stages nested (deeper ones: not followed)
constexpr int stageName    = 96; // a stage's name kept (VR_StepBegin's)
constexpr int defaultMarks = 60; // the stages of a load, before one was counted (vrstart's: ~55)

// A stage's words (its name's start, VR_StepBegin's or VR_TimeMark's): the panel's heading; what it counts (VR_LoadCount;
// "%": shown as a share; nullptr: it doesn't) and the shot's name for it (vr_load_panel_shot); a note under the bar.
struct StageWords
{
    const char* stage;
    const char* heading;
    const char* unit;
    const char* shot;
    const char* note;
};
constexpr StageWords stageWords[] = {
    {"server: entities spawned", "Spawning the map's monsters and items", "entities", "load_panel_entities.png", nullptr},
    {"server: monsters' limbs", "Preparing the monsters' limbs", nullptr, nullptr, nullptr},
    {"VR_NewMap: model light grid", "Lighting the models", "%", "load_panel_lightgrid.png", "built once for each map version"},
    {"client: models precached", "Loading models", "models", "load_panel_models.png", nullptr},
    {"client: sounds precached", "Loading sounds", "sounds", "load_panel_sounds.png", nullptr},
    {"VR_NewMap: view models", "Preparing your hands and weapons", nullptr, nullptr, nullptr},
    {"VR_NewMap: liquids", "Preparing water, slime and lava", nullptr, nullptr, nullptr},
    {"VR_NewMap: ", "Preparing effects", nullptr, nullptr, nullptr},
    {"client: R_NewMap", "Preparing textures and lightmaps", nullptr, nullptr, nullptr},
    {"server: world model", "Loading the map's geometry", nullptr, nullptr, nullptr},
    {"server: progs", "Loading the game code", nullptr, nullptr, nullptr},
    {"server: 2 frames", "Settling the physics", nullptr, nullptr, nullptr},
};

struct BarStage
{
    char name[stageName];
    int  done, total; // its count (VR_LoadCount; total 0: none)
};

struct LoadBar
{
    bool     active   = false;
    double   start    = 0.0;              // the load's (its command's) start (Sys_DoubleTime)
    double   lastDraw = 0.0, drawn = 0.0; // the last frame's time; the time spent drawing them (s: the panel's cost)
    double   lastHeld          = 0.0;     // behind a level's cover, before there is a panel: the headset's last frame
    double   longestGap        = 0.0;     // s: the longest time between two of its frames (a stage that doesn't pump)
    char     gapAt[stageName]  = "";      // ... the stage it ended in
    char     lastAt[stageName] = "";      // the stage of the last frame
    BarStage stages[stageDepth]{};
    int      depth = 0, lost = 0;         // stages open (followed; past stageDepth)
    int      marks  = 0;                  // stages ended (VR_TimeMark)
    int      frames = 0, panelFrames = 0; // frames drawn; those in the headset
    unsigned shots        = 0;            // vr_load_panel_shot's images saved this load (a bit per stageWords entry)
    bool     earlyStarted = false;        // the VR session started for it
    bool     drawing      = false; // in its frame: the VR start a first frame makes opens a stage, whose pump waits
};
LoadBar bar;                          // seat-shared: the loading panel's (one window)
int     expectedMarks = defaultMarks; // seat-shared: the loading panel's (one window); the last load's stages

[[nodiscard]] const StageWords* wordsOf(const char* name)
{
    for (const StageWords& w : stageWords)
    {
        if (!ZA_STRNCMP(name, w.stage, ZA_STRLEN(w.stage)))
        {
            return &w;
        }
    }
    return nullptr;
}

// The innermost stage with words (and it), or none.
[[nodiscard]] const StageWords* shownStage(const BarStage*& stage)
{
    for (int i = za::min(bar.depth, stageDepth); i-- > 0;)
    {
        if (const StageWords* w = wordsOf(bar.stages[i].name))
        {
            stage = &bar.stages[i];
            return w;
        }
    }
    stage = nullptr;
    return nullptr;
}

// The collision wait's panel drew a frame (VR_MapLoadingFrame, inside the load): the longest gap is the time with no
// frame of either (its 50 s on the Quest's cold hub had been "the longest gap 50.94 s").
void barShownElsewhere()
{
    if (bar.active && bar.frames > 0)
    {
        bar.lastDraw = Sys_DoubleTime();
    }
}

[[nodiscard]] BarStage* innermost()
{
    return bar.depth > 0 && bar.lost == 0 ? &bar.stages[bar.depth - 1] : nullptr;
}

// The panel's frame if one is due (vr_load_panel_shot: from the load's start, and at once when a counted stage reaches
// its share, its image saved).
void pump()
{
    // (Not inside its own frame: the first frame's early VR start opens "VR backend start", whose pump came here before
    // lastDraw was set and measured a gap from 0, "the longest gap 77235.97 s"; the start's time is the next gap.)
    if (!bar.active || bar.drawing || !host_initialized || !VR_OnMainThread() || othersDraw())
    {
        return;
    }
    const double      now    = Sys_DoubleTime();
    const float       shotAt = qvr::vr_load_panel_shot.value;
    const StageWords* shotOf = nullptr;
    if (shotAt > 0.f)
    {
        const BarStage*   s = innermost();
        const StageWords* w = s ? wordsOf(s->name) : nullptr;
        if (w && w->shot && s->total > 0 && s->done >= shotAt * static_cast<float>(s->total) &&
            !(bar.shots & (1u << static_cast<unsigned>(w - stageWords))))
        {
            shotOf = w;
        }
    }
    if (!shotOf && (now - bar.lastDraw < drawEvery || (shotAt <= 0.f && now - bar.start < showAfter)))
    {
        // (behind a level's cover the headset gets its frames from the first moment on, before there is a panel: the
        // eyes' last images again, which the runtime keeps turning with the head)
        if (qvr::gatetransition::covers() && now - za::max(bar.lastDraw, bar.lastHeld) >= drawEvery)
        {
            bar.lastHeld = now;
            if (qvr::loadingFrameBegin())
            {
                qvr::gatetransition::holdFrame();
            }
        }
        return;
    }
    if (!VR_MapLoadingWanted())
    {
        return;
    }
    const BarStage*   stage = nullptr;
    const StageWords* words = shownStage(stage);
    const char*       map   = qvr::svstatus::local().mapOr(cl.mapname[0] ? cl.mapname : "the map");
    char              heading[64], detail[96], footer[64];
    double            share;
    if (words && words->unit && stage->total > 0)
    {
        share = static_cast<double>(stage->done) / stage->total;
        if (words->unit[0] == '%')
        {
            q_snprintf(detail, sizeof(detail), "%s: %.0f%%", map, share * 100.0);
        }
        else
        {
            q_snprintf(detail, sizeof(detail), "%s: %d of %d %s", map, stage->done, stage->total, words->unit);
        }
    }
    else
    {
        expectedMarks = za::max(expectedMarks, bar.marks + 1);
        share         = static_cast<double>(bar.marks) / expectedMarks;
        q_snprintf(detail, sizeof(detail), "%s: step %d of about %d", map, bar.marks + 1, expectedMarks);
    }
    q_strlcpy(heading, words ? words->heading : va("Loading %s", map), sizeof(heading));
    if (words && words->note)
    {
        q_snprintf(footer, sizeof(footer), "%.0f s - %s", now - bar.start, words->note);
    }
    else
    {
        q_snprintf(footer, sizeof(footer), "%.0f s", now - bar.start);
    }
    if (shotOf)
    {
        armWindowShot(shotOf->shot);
    }
    bar.frames++; // (first: VR_LoadPanelOwnsWindow from its first frame)
    bar.drawing = true;
    bar.panelFrames += mapPanelFrame(heading, detail, share, footer, bar.earlyStarted);
    bar.drawing = false;
    if (shotOf)
    {
        bar.shots |= 1u << static_cast<unsigned>(shotOf - stageWords);
        savePanel(shotOf->shot, share, heading);
    }
    const char* at = bar.depth > 0 ? bar.stages[za::min(bar.depth, stageDepth) - 1].name : "the load";
    if (bar.frames > 1)
    {
        const double gap = now - bar.lastDraw;
        if (gap > bar.longestGap)
        {
            bar.longestGap = gap;
            q_strlcpy(bar.gapAt, at, sizeof(bar.gapAt));
        }
        if (gap > 0.5) // (developer 1: where the panel stood still)
        {
            Con_DPrintf("loading panel: %.2f s without a frame, from \"%s\" to \"%s\"\n", gap, bar.lastAt, at);
        }
    }
    q_strlcpy(bar.lastAt, at, sizeof(bar.lastAt));
    bar.lastDraw = Sys_DoubleTime();
    bar.drawn += bar.lastDraw - now;
}

} // namespace

namespace qvr::loadbar
{

void begin(double start)
{
    if (bar.active)
    {
        return; // (a command's load: begun at the command; its spawn and its client's start continue it)
    }
    // Window settings have now run. Give the selected MSAA pipelines the
    // map load to compile, before a local player or spectator needs them.
    if (!framebufs.token && framebufs.scene.samples > 1 && qvk_device()->tiler)
        VR_WarmSamples(framebufs.scene.samples);
    bar          = LoadBar{};
    bar.active   = true;
    bar.start    = start;
    load.swapped = 0.0;
}

void stepBegin(const char* step)
{
    if (!bar.active)
    {
        return;
    }
    if (bar.depth >= stageDepth)
    {
        bar.lost++;
        return;
    }
    BarStage& s = bar.stages[bar.depth++];
    q_strlcpy(s.name, step, sizeof(s.name));
    s.done = s.total = 0;
    pump();
}

void stepEnd()
{
    if (!bar.active)
    {
        return;
    }
    if (bar.lost > 0)
    {
        bar.lost--;
    }
    else if (bar.depth > 0)
    {
        bar.depth--;
    }
    pump();
}

void mark(const char* stage)
{
    if (!bar.active)
    {
        return;
    }
    bar.marks++;
    if (const BarStage* s = innermost(); s && !ZA_STRNCMP(s->name, stage, sizeof(s->name) - 1))
    {
        bar.depth--;
    }
    pump();
}

void end()
{
    if (!bar.active)
    {
        return;
    }
    const double seconds = Sys_DoubleTime() - bar.start;
    if (bar.frames)
    {
        Con_SafePrintf(
            "loading panel: %s's load, %.1f s: %d frames (%d in the headset), %.1f ms drawing them (%.1f in the "
            "window's presents), the longest gap %.2f s (ending in \"%s\")%s\n",
            qvr::svstatus::local().mapOr(cl.mapname),
            seconds,
            bar.frames,
            bar.panelFrames,
            bar.drawn * 1000.0,
            load.swapped * 1000.0,
            bar.longestGap,
            bar.gapAt,
            bar.earlyStarted ? "; the VR session started early for it" : "");
    }
    if (bar.marks >= 10)
    {
        expectedMarks = bar.marks; // (the next load's whole: a map's loads differ little)
    }
    dropBackdrop();
    bar = LoadBar{};
}

} // namespace qvr::loadbar

extern "C" void VR_LoadCount(int done, int total)
{
    if (!VR_OnMainThread() || !bar.active)
    {
        return;
    }
    if (BarStage* s = innermost())
    {
        s->done  = done;
        s->total = total;
    }
    pump();
}

extern "C" void VR_LoadPump(void)
{
    if (VR_OnMainThread() && bar.active)
    {
        pump();
    }
}

// A flat load over the console (not connected: each print redraws it, and so does each host frame before the signon,
// a whole frame shown) would flash the console between the panel's frames: while the panel is up, neither draws (the
// load spares their frames). With VR running the frames go on as before (they feed the headset's frame loop).
extern "C" int VR_LoadPanelOwnsWindow(void)
{
    return !qvr::backend() && bar.active && bar.frames > 0 ? 1 : 0; // (the load's end, or its failure, ends it: never left on)
}

void qvr::loadbar::panel(const char* heading, const char* line, double share, const char* footer)
{
    drawPanel(heading, static_cast<int>(share * 1000.0), 1000, line, footer);
    upload();
    toWindow();
}
