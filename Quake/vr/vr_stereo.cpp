// vr_stereo.cpp -- draws the eyes, and what the window shows of them.
//
// Each eye's view is set up as Quake's (V_SetupView moves it to the eye: vr_view.cpp) with the eye's asymmetric
// projection (VR_OverrideProjection); then both are drawn in one round (r_passes.c), an eye a pass, or both in the same
// passes (vr_stereo_single.cpp says when). Each finished scene goes through the post-process with the eye's UI into the
// headset's image (at a vr_render_scale other than 1 into an image of the scaled size, resampled from there:
// vr_upscale.cpp), or on a tiler the scene is drawn straight into it. The images are acquired once the scenes are the
// GPU's, released after the submit that draws them. Then the window: the eye it shows (or both: vr_window_view), or its
// spectator camera's view, with the 2D layer drawn over it as usual.

#include "vid_rect.h"
#include "refdef.h"
#include "keys_seat.h"
#include "vr_bench.hpp"
#include "vr_fgfx.hpp"
#include "vr_flatlook.hpp"
#include "vr_flathdr.hpp"
#include "vr_gfx.hpp"
#include "vr_eyecheck.hpp"
#include "vr_files.hpp"
#include "vr_glutil.hpp"
#include "vr_bloom.hpp"
#include "vr_bullettime.hpp"
#include "vr_body.hpp"
#include "vr_envmap.hpp"
#include "vr_foveated.hpp"
#include "cvars/vr_cvars_misc_f.hpp"
#include "cvars/vr_cvars_misc_t.hpp"
#include "cvars/vr_cvars_xr.hpp"
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/mat3x3.hpp>
#include <glm/mat4x4.hpp>
#include "sys.h"
#include "common.h"
#include "mathlib.h"
#include "cmd.h"
#include "console.h"
#include "vid.h"
#include "screen.h"
#include "render.h"
#include "client.h"
#include "image.h"
#include "keys.h"
#include "menu.h"
#include "glquake.h"
#include "host.h"
#include "vr_engine_render.hpp"
#include "vr_backend.hpp"
#include "vr_crosshair.hpp"
#include "vr_cvars.hpp"
#include "vr_dynres.hpp"
#include "vr_gfxpresets.hpp"
#include "vr_flatplay.hpp"
#include "vr_hands.hpp"
#include "vr_seat_ctx.hpp"
#include "vr_haze.hpp"
#include "vr_lines.hpp"
#include "vr_closeup.hpp"
#include "vr_loading.hpp"
#include "vr_main.hpp"
#include "vr_meleehud.hpp"
#include "vr_menuui.hpp"
#include "vr_panel.hpp"
#include "vr_portals.hpp"
#include "vr_profile.hpp"
#include "vr_stereo.hpp"
#include "vr_device.hpp"
#include "vr_spacewarp.hpp"
#include "vr_stereo_single.hpp"
#include "vr_text3d.hpp"
#include "vr_takes.hpp"
#include "vr_temporal.hpp"
#include "vr_testkit.hpp"
#include "vr_tonemap.hpp"

#include "vr_tracy.h"
#include "tunables/vr_tunables_misc_e.hpp"
#include "tunables/vr_tunables_misc_g.hpp"
#include "tunables/vr_tunables_misc_m.hpp"
#include "vr_upscale.hpp"
#include "vr_view.hpp"
#include "vr_water.hpp"
#include "vr_window.hpp"

#include "vr_gatetransition.hpp"
#include "vr_geom.hpp"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/Memcmp.hpp"
#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Container/Array.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Lround.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Tan.hpp"
#include "Zancle/String/String.hpp"
#include "vr_api_host.h"
#include "vr_api_fs.h"
#include "r_passes.h"
#include "qvk_programs.h"
#include "vr_api_client.h"
#include "vr_api_render.h"

#include <stdio.h>

extern "C" qboolean water_warp; // gl_rmain.c: r_waterwarp bends this view

namespace qvr::stereo
{
namespace
{

// ---- What is drawn into ----

// What an eye, the window's spectator camera (vr_window.cpp) or a still is drawn into, and how it was made. Allocated
// at allocatedWidth x allocatedHeight (what vid.width/vid.height say meanwhile); a frame draws the lower left
// drawnWidth x drawnHeight of them, the rest left as it was.
struct Camera
{
    r_targets_t targets{};
    qvk_image   warped{}; // under water without the underwater view (r_waterwarp): the scene bent
    int         allocatedWidth  = 0;
    int         allocatedHeight = 0;
    int         drawnWidth      = 0;
    int         drawnHeight     = 0;
    int         samples         = 0;
    qvk_format  format          = QVK_FMT_NONE;
    int         eyes            = 0;
    unsigned    generation      = 0; // bumped each time the images are made again
};
mem::Device<Camera> eyeCameras[2]; // the eyes'; both in one view: the left's alone, its images of two layers
mem::Device<Camera> spectatorCamera;
// The right eye's scene draws into the left's depth, and with MSAA into its samples: each is read by its own view
// alone, which begins by clearing it.
// What the UI over a view holds (VR_UiDraw).
struct Ui
{
    bool on       = false;
    bool headText = false; // the head-locked text (centre prints, notify lines)
    bool headset  = false; // the headset's own eye: the takes' recording light and rating prompt (vr_takes.cpp)
};

// What the frame being drawn has set up.
struct Drawing
{
    Ui   ui;                      // of the pass being drawn
    bool borrowedDepth   = false; // the right eye's targets hold the left's depth, its resolve and motion
    bool borrowedSamples = false; // ... and its multisampled colours
};
mem::Device<Drawing> drawing;

// vr_render_scale: the eyes are post-processed into this image, a layer an eye, and resampled from it into the headset's.
// At scale 1 too with vr_upscale_sharpen_native; and with both eyes in one pass when the headset's images are two.
mem::Device<Camera> resample;           // (warped alone)
bool                resampling = false; // this frame's eyes are

// Stills (beginStills): their targets, and the frame's own state put back by endStills.
constexpr float stillNear = 4.f;
struct Stills
{
    Camera   camera;
    refdef_t view{};
    int width = 0, height = 0, glx = 0, gly = 0, glwidth = 0, glheight = 0, samples = 0, sceneWidth = 0, sceneHeight = 0;
    int  directForm = 0;
    bool drawing    = false;
};
mem::Device<Stills> stills;

bool flatFloatDepth = false; // seat-shared: the window's views keep float depth for flatscreen play (VR_WindowTargetsDepth)

// ---- The view being drawn ----

bool renderingEye = false;
int directForm = 0; // the eyes drawn straight into their images (directEye): 0 off, 2 scene, 3 in-place finish, 4 private tile
int  directNoted   = 0;     // the form the console last said the eyes are drawn with (-1 wanted but not possible)
bool spectatorView = false; // rendering the window's spectator camera (as an eye)
int  currentEye    = 0;
bool firstEye      = false; // no other eye rendered before it this frame

// What a view's set-up left in the engine's globals (setUpView). Both eyes are set up before either is drawn, so each
// finds its own again when its turn comes (VR_ViewSetup, current).
struct ViewState
{
    refdef_t  refdef{};
    float     proj[16]{}, view[16]{};
    glm::vec3 forward{0.f}, left{0.f}, up{0.f};
    glm::vec4 blend{0.f};     // the screen's tint (V_CalcBlend)
    glm::vec3 wobble{0.f};    // under water (water::viewWobble)
    int       medium = 0;     // the liquid of this eye (0 in air)
    bool      warp   = false; // r_waterwarp bends the finished scene
};
mem::Device<ViewState> viewStates[3]; // the eyes, then the spectator camera or a still

// vr_eyeshot: a number for this session's shots.
int eyeshotCount = 0;

[[nodiscard]] Camera& leftCamera()
{
    return eyeCameras[0];
}

[[nodiscard]] int sampleCount(float fsaa)
{
    return za::clamp(Q_nextPow2(static_cast<int>(za::max(1.f, fsaa))), 1, qvk_device()->max_samples);
}

// The spectator camera's MSAA (vr_spectator_aa): the window's (vid_fsaa), or none.
[[nodiscard]] float spectatorFsaa()
{
    return vr_spectator_aa.value > 0.f ? vid_fsaa.value : 0.f;
}

// v's targets in `camera`, made when they aren't yet, or not as v (its eyes, samples, output) and the size want them.
void ensureCamera(Camera& camera, r_view_t& v, int allocatedWidth, int allocatedHeight, uint32_t flags)
{
    const qvk_format format = tonemap::sceneImageFormat();
    const uint32_t   before = camera.targets.scene.id, depthBefore = camera.targets.zbuffer.id;
    R_ViewTargets(&v, &camera.targets, allocatedWidth, allocatedHeight, format, flags);
    if (before != camera.targets.scene.id || depthBefore != camera.targets.zbuffer.id)
    {
        camera.generation++;
    }
    camera.allocatedWidth  = allocatedWidth;
    camera.allocatedHeight = allocatedHeight;
    camera.drawnWidth      = v.width;
    camera.drawnHeight     = v.height;
    camera.samples         = v.samples;
    camera.format          = format;
    camera.eyes            = v.eyes;
}

void freeCamera(Camera& camera)
{
    const unsigned generation = camera.generation;
    R_FreeTargets(&camera.targets);
    if (camera.warped.id)
    {
        qvk_image_destroy(&camera.warped);
    }
    camera            = Camera{};
    camera.generation = generation + 1;
}

void returnBorrowed()
{
    if (drawing.borrowedDepth)
    {
        eyeCameras[1].targets.zbuffer = {};
        eyeCameras[1].targets.motion  = {};
        eyeCameras[1].targets.depth1x = {};
    }
    if (drawing.borrowedSamples)
    {
        eyeCameras[1].targets.scene = {};
    }
    drawing.borrowedDepth = drawing.borrowedSamples = false;
}

// The frame's eyes' targets: of one view of both, or of a view each.
void ensureEyes(r_view_t* views, int count, int allocatedWidth, int allocatedHeight, uint32_t flags)
{
    returnBorrowed();
    ensureCamera(eyeCameras[0], views[0], allocatedWidth, allocatedHeight, flags);
    if (count < 2)
    {
        if (eyeCameras[1].allocatedWidth)
        {
            freeCamera(eyeCameras[1]);
        }
        return;
    }
    r_targets_t&       right = eyeCameras[1].targets;
    const r_targets_t& left  = eyeCameras[0].targets;
    // R_RenderRound resolves temporal AA and SpaceWarp for each eye before drawing the next.
    // Only the current-frame inputs are shared. Each eye keeps its own history and resolved colour.
    right.zbuffer         = left.zbuffer;
    right.motion          = left.motion;
    right.depth1x         = left.depth1x;
    drawing.borrowedDepth = true;
    if (views[0].samples > 1)
    {
        if (right.scene.id)
        {
            qvk_image_destroy(&right.scene);
        }
        right.scene             = left.scene;
        drawing.borrowedSamples = true;
    }
    ensureCamera(eyeCameras[1], views[1], allocatedWidth, allocatedHeight, flags);
}

// An image like the finished scene, of as many layers: `image` made for v's.
void ensureLike(qvk_image& image, const char* name, qvk_format format, int width, int height, int layers)
{
    const qvk_image_desc desc{.name   = name,
                              .format = format,
                              .kind   = QVK_2D_ARRAY,
                              .width  = width,
                              .height = height,
                              .layers = layers,
                              .use    = QVK_DRAWN | QVK_COPIED};
    qvk_image_ensure(&image, &desc);
}

// The engine's sizes for a view: `allocated` its targets', `drawn` the part of them.
void useView(int allocatedWidth, int allocatedHeight, int drawnWidth, int drawnHeight)
{
    vid.width  = allocatedWidth;
    vid.height = allocatedHeight;
    glx = gly        = 0;
    glwidth          = drawnWidth;
    glheight         = drawnHeight;
    r_refdef.vrect.x = r_refdef.vrect.y = 0;
    r_refdef.vrect.width                = drawnWidth;
    r_refdef.vrect.height               = drawnHeight;
}

// (what the menu's Antialiasing and others read of the scene being drawn)
void useSamples(int samples, int width, int height)
{
    framebufs.scene.samples = samples;
    framebufs.scene_width   = width;
    framebufs.scene_height  = height;
}

// The window's own state round the views of others.
struct WindowState
{
    int     width, height, glxWas, glyWas, glwidthWas, glheightWas, samples, sceneWidth, sceneHeight;
    vrect_t vrect;
    float   fovX, fovY;
};

[[nodiscard]] WindowState saveWindow()
{
    return {vid.width,
            vid.height,
            glx,
            gly,
            glwidth,
            glheight,
            framebufs.scene.samples,
            framebufs.scene_width,
            framebufs.scene_height,
            r_refdef.vrect,
            r_refdef.fov_x,
            r_refdef.fov_y};
}

void restoreWindow(const WindowState& w)
{
    vid.width      = w.width;
    vid.height     = w.height;
    glx            = w.glxWas;
    gly            = w.glyWas;
    glwidth        = w.glwidthWas;
    glheight       = w.glheightWas;
    r_refdef.vrect = w.vrect;
    r_refdef.fov_x = w.fovX;
    r_refdef.fov_y = w.fovY;
    useSamples(w.samples, w.sceneWidth, w.sceneHeight);
}

// r_refdef's view as `v`, and what its set-up left kept in `s`.
void setUpView(r_view_t& v, ViewState& s)
{
    tonemap::sceneDithered = false; // (VR_SceneDither: set by the view)
    R_ViewFromRefdef(&v);
    s.refdef = r_refdef;
    ZA_MEMCPY(s.proj, r_matproj, sizeof(s.proj));
    ZA_MEMCPY(s.view, r_matview, sizeof(s.view));
    s.forward          = {vpn[0], vpn[1], vpn[2]};
    s.left             = {-vright[0], -vright[1], -vright[2]};
    s.up               = {vup[0], vup[1], vup[2]};
    const float* blend = V_SeatView()->blend;
    ZA_MEMCPY(v.eye_blend, blend, sizeof(v.eye_blend));
    s.blend  = {blend[0], blend[1], blend[2], blend[3]};
    s.wobble = water::viewWobble();
    s.medium = water::viewMedium();
    s.warp   = water_warp;
}

// A view's own globals again, for what is drawn over its finished scene.
void current(const r_view_t& v, const ViewState& s)
{
    currentEye = v.eye;
    r_refdef   = s.refdef;
    ZA_MEMCPY(r_matproj, s.proj, sizeof(s.proj));
    ZA_MEMCPY(r_matview, s.view, sizeof(s.view));
    ZA_MEMCPY(r_matviewproj, v.viewproj[0], sizeof(r_matviewproj));
    for (int i = 0; i < 3; i++)
    {
        r_origin[i] = v.origin[0][i];
        vpn[i]      = s.forward[i];
        vright[i]   = -s.left[i];
        vup[i]      = s.up[i];
    }
}

// Eye `e` of a view, alone (a view of one is itself): to draw over its layer of what the view drew.
[[nodiscard]] r_view_t eyeOf(const r_view_t& v, int e)
{
    r_view_t one = v;
    if (v.eyes == 2)
    {
        one.eyes = 1;
        one.eye  = e;
        ZA_MEMCPY(one.viewproj[0], v.viewproj[e], sizeof(one.viewproj[0]));
        ZA_MEMCPY(one.origin[0], v.origin[e], sizeof(one.origin[0]));
        R_ViewFrustum(&one);
    }
    return one;
}

// The layer of its own images that eye `e` of the view lies in.
[[nodiscard]] int layerOf(const r_view_t& v, int e)
{
    return v.eyes == 2 ? e : 0;
}

// ---- vr_eyeshot ----

void writePfm(const za::String& path, const za::Vector<float>& rgb, int width, int height)
{
    FILE* f = fopen(path.cStr(), "wb");
    if (!f)
    {
        return;
    }
    fprintf(f, "PF\n%d %d\n-1.0\n", width, height); // bottom row first, as GL reads
    fwrite(rgb.data(), sizeof(float), rgb.size(), f);
    fclose(f);
}

// A picture to read back: the lower left `width` x `height` of a layer of an image of ours, or the part of the
// headset's that the eye was drawn into.
struct Picture
{
    qvk_image image{};
    int       layer = 0;
    int       width = 0, height = 0;
    bool      headset = false; // its first row is the picture's top
};

// Its colours without the alpha, bottom row first.
template <typename T>
[[nodiscard]] za::Vector<T> readPicture(const Picture& p, qvk_format as)
{
    const za::SizeT row = static_cast<za::SizeT>(p.width) * 4;
    za::Vector<T>   rgba(row * p.height);
    za::Vector<T>   rgb(static_cast<za::SizeT>(p.width) * p.height * 3);
    const bool ours = !backend() || backend()->eyeImagesOurs(); // (the mock's: qvk_read gives its rows as they lie)
    const int  y    = p.headset && !ours ? qvk_image_info(p.image)->height - p.height : 0;
    if (!qvk_read(p.image, 0, p.layer, qvk_rect{0, y, p.width, p.height}, as, rgba.data()))
    {
        Con_Printf("eyeshot: \"%s\" can't be read\n", qvk_image_info(p.image)->name);
    }
    for (int r = 0; r < p.height; r++)
    {
        const T* from = &rgba[row * static_cast<za::SizeT>(p.headset && ours ? p.height - 1 - r : r)];
        T*       to   = &rgb[static_cast<za::SizeT>(p.width) * 3 * r];
        for (int i = 0; i < p.width; i++)
        {
            for (int c = 0; c < 3; c++)
            {
                to[i * 3 + c] = from[i * 4 + c];
            }
        }
    }
    return rgb;
}

// An eye's picture, and with vr_eyeshot 2 its float `scene`, to <gamedir>/eyeshots; vr_eyeshot cleared after the right
// eye's.
void eyeshot(int eye, const Picture& picture, const Picture& scene, const refdef_t& view)
{
    const za::String dir = za::String{com_gamedir} + "/eyeshots";
    files::createDirectories(dir.cStr());
    const char*      side = eye == 0 ? "L" : "R";
    const za::String base = va("eyeshots/%s_%03d_%s", cl.mapname[0] ? cl.mapname : "none", eyeshotCount, side);

    za::Vector<byte> pixels = readPicture<byte>(picture, QVK_RGBA8);
    Image_WritePNG((base + ".png").cStr(), pixels.data(), picture.width, picture.height, 24, false);
    if (vr_eyeshot.value >= 2.f && vr_eyeshot.value < 3.f)
    {
        writePfm(za::String{com_gamedir} + "/" + base + ".pfm",
                 readPicture<float>(scene, QVK_RGBA32F),
                 scene.width,
                 scene.height);
    }
    Con_Printf("Wrote %s.png (the eye at %.2f %.2f %.2f, angles %.2f %.2f %.2f)\n",
               base.cStr(),
               view.vieworg[0],
               view.vieworg[1],
               view.vieworg[2],
               view.viewangles[0],
               view.viewangles[1],
               view.viewangles[2]);
    if (eye == 1)
    {
        ++eyeshotCount;
        Cvar_SetQuick(&vr_eyeshot, "0");
    }
}

// ---- Over the finished scene ----

constexpr qvk_state pictureState{.program = QVK_PICTURE, .vertex = QVK_V_NONE, .cull = QVK_CULL_NONE};
constexpr qvk_state mirrorState{.program = QVK_MIRROR, .vertex = QVK_V_NONE, .cull = QVK_CULL_NONE};
constexpr qvk_state blendState{.program = QVK_VIEWBLEND, .vertex = QVK_V_NONE, .blend = QVK_BLEND_ALPHA, .cull = QVK_CULL_NONE};
constexpr qvk_state warpState{.program = QVK_WARPSCALE_AT(1), .vertex = QVK_V_NONE, .cull = QVK_CULL_NONE};

// The screen's tint in this view, as V_PolyBlend has it (view.c): 0 0 0 0 for none.
[[nodiscard]] glm::vec4 tintOf(const ViewState& s)
{
    if (!gl_polyblend.value || s.blend.a <= 0.f)
    {
        return glm::vec4{0.f};
    }
    if (softemu) // (the palette's remapping shifts the colours; but black behind a centre print's text)
    {
        const cshift_t& c = V_SeatView()->contents;
        if (!c.percent || za::max(c.destcolor[0], za::max(c.destcolor[1], c.destcolor[2])) > 0)
        {
            return glm::vec4{0.f};
        }
    }
    return s.blend;
}

// The tint and the blood at the view's edges, into the open pass.
[[nodiscard]] float sceneTime()
{
    return static_cast<float>(cl.time);
}

void drawBlend(qvk_cmd* c, const ViewState& s, qvk_rect area)
{
    const glm::vec4 tint = tintOf(s);
    if (tint.a <= 0.f && !VR_BloodActive())
    {
        return;
    }
    qvk_block_viewblend block{.Color = {tint.r, tint.g, tint.b, tint.a}};
    VR_BloodBlock(block.Blood, block.BloodViewport, block.BloodSize, area);
    gfx::fullscreen(c, blendState, block);
}

[[nodiscard]] bool finishDraws(const ViewState& s)
{
    return s.warp || VR_BloodActive() || tintOf(s).a > 0.f;
}

// Over the scene before its post-process: Quake's own warp under water, the tint and the blood. Of both eyes in one
// pass while they have the same. Then its glow (VR_Bloom_Between left it: bloomAfterFinish).
void finishScene(r_view_t& v, Camera& camera, const ViewState* states)
{
    if (!finishDraws(states[0]) && !(v.eyes == 2 && finishDraws(states[1])))
    {
        return;
    }
    const bool two = v.eyes == 2;
    if (states[0].warp || (two && states[1].warp))
    {
        const qvk_image_desc from = *qvk_image_info(v.composite);
        ensureLike(camera.warped, "warped scene", from.format, from.width, from.height, v.eyes);
        const qvk_pass            pass{.name  = "warp",
                                       .color = {{.image = camera.warped, .load = QVK_DISCARD}},
                                       .views = static_cast<uint8_t>(v.eyes),
                                       .area  = v.area};
        qvk_cmd* const            c   = R_BeginPass(QVK_VIEWS, &pass, 1, &v);
        const glm::vec4           map = viewUvMap(v.width, v.height, from.width, from.height);
        const qvk_block_warpscale block{
            .UVScaleWarpTime = {map.x, map.y, 1.f / 256.f, M_ForcedUnderwater() ? static_cast<float>(realtime) : sceneTime()},
            .Tex_ = qvk_sample(v.composite, v.samples > 1 ? QVK_LINEAR : QVK_NEAREST),
        };
        qvk_set_view(c, &v.set);
        gfx::fullscreen(c, warpState, block);
        R_EndPass(c);
        v.composite = camera.warped;
    }
    const auto blends = [](const ViewState& s) { return VR_BloodActive() || tintOf(s).a > 0.f; };
    const bool same   = !two || tintOf(states[0]) == tintOf(states[1]);
    const int  count  = !blends(states[0]) && !(two && blends(states[1])) ? 0 : same ? 1 : 2;
    for (int e = 0; e < count; e++)
    {
        r_view_t       one = same ? v : eyeOf(v, e);
        const qvk_pass pass{.name  = "view blend",
                            .color = {{.image = v.composite, .layer = e, .load = QVK_LOAD}},
                            .views = static_cast<uint8_t>(one.eyes),
                            .area  = v.area};
        qvk_cmd* const c = R_BeginPass(QVK_VIEWS, &pass, 1, &one);
        qvk_set_view(c, &one.set);
        drawBlend(c, states[e], pass.area);
        R_EndPass(c);
    }
    bloom::make(v);
}

// The UI in a view, into the open pass: the lasers, the HUD panel or the menu (with its pointer), the wrist gadget's log.
// Not depth tested: over whatever is there. Without `headText` for recording (vr_spectator_hide_hud_text,
// vr_mirror_hide_hud_text); `headset` never in what OBS records.
void drawUi(const r_view_t& v)
{
    if (!drawing.ui.on)
    {
        return;
    }
    QVR_GPU_PROFILE("ui");
    lines::drawInEye(glm::vec3{v.middle[0], v.middle[1], v.middle[2]});
    panel::drawInEye(hands::current(), drawing.ui.headText);
    text3d::drawOverlay();
    if (drawing.ui.headset)
    {
        takes::drawInEye(hands::current());
    }
}

// The UI alone over what an image holds, in a pass of its own.
void uiPass(const r_view_t& of,
            const char*     name,
            qvk_stream      stream,
            qvk_image       to,
            int             layer,
            const qvk_rect& area,
            bool            flipped,
            const Ui&       what)
{
    r_view_t       v = of;
    const qvk_pass pass{.name    = name,
                        .color   = {{.image = to, .layer = layer, .load = QVK_LOAD}},
                        .views   = static_cast<uint8_t>(v.eyes),
                        .flipped = flipped,
                        .area    = area};
    R_EyesBlockFlipped(&v, to, flipped ? &area : nullptr);
    qvk_cmd* const c = R_BeginPass(stream, &pass, 1, &v);
    qvk_set_view(c, &v.set);
    drawing.ui = what;
    drawUi(v);
    drawing.ui = {};
    R_EndPass(c);
}

// ---- The window's view ----

enum class Sampling
{
    Nearest,    // an eye as it is
    CatmullRom, // the smoothed mirror, the spectator camera at the window's size or below
    Bilinear,   // the spectator camera above the window's size
};

// A finished scene for the window: its colours, its glow (0: none) and its view's axes, for the underwater wobble. The
// spectator camera keeps its own for the frames it shows its last image again (NOTES.md vrfiringrange_2026-10-02_01-32-14:
// with the eyes' glow there instead, the hands and the HUD's text showed through faintly, offset, turning with the head).
struct Shown
{
    qvk_image image{};
    int       layer      = 0;
    int       drawnWidth = 0, drawnHeight = 0;
    bool      headset = false; // the headset's own finished image (the direct path): turned over, nothing to add
    qvk_image bloom{};
    glm::vec4 proj{0.f};
    glm::vec3 forward{0.f}, left{0.f}, up{0.f};
    glm::vec3 wobble{0.f};
    bool      spectator = false;
};

[[nodiscard]] Shown shownOf(const r_view_t& v, int layer, const ViewState& s)
{
    Shown shown;
    shown.image       = v.composite;
    shown.layer       = layer;
    shown.drawnWidth  = v.width;
    shown.drawnHeight = v.height;
    shown.bloom       = v.bloom;
    shown.proj        = {s.proj[0], s.proj[4], s.proj[1], s.proj[9]};
    shown.forward     = s.forward;
    shown.left        = s.left;
    shown.up          = s.up;
    shown.wobble      = s.wobble;
    return shown;
}

void put(float* to, const glm::vec4& v)
{
    to[0] = v.x;
    to[1] = v.y;
    to[2] = v.z;
    to[3] = v.w;
}

void put(float* to, const glm::vec3& v)
{
    to[0] = v.x;
    to[1] = v.y;
    to[2] = v.z;
}

// Draws `from` into the rectangle dx0..dx1 by `height` of the open pass's target through `map`.
void drawShown(qvk_cmd* c, const Shown& from, const glm::mat3& map, Sampling sampling, int dx0, int dx1, int height)
{
    const qvk_image_desc size     = *qvk_image_info(from.image);
    const bool           filtered = sampling != Sampling::Nearest;
    // (the headset's image has the picture's top in its first row, and the part drawn there)
    const auto       column = [&from](const glm::vec3& m) { return from.headset ? glm::vec3{m.x, m.z - m.y, m.z} : m; };
    qvk_block_mirror b{};
    put(b.Dest,
        glm::vec4{static_cast<float>(dx0), 0.f, 1.f / static_cast<float>(dx1 - dx0), 1.f / static_cast<float>(height)});
    b.Params[0] = sampling == Sampling::Nearest ? 0.f : sampling == Sampling::CatmullRom ? 1.f : 2.f;
    if (!from.headset)
    {
        qvk_tex grade = 0;
        put(b.Tone, tonemap::toneOf(grade));
        b.GradeLUT_ = grade;
        if (filtered && from.wobble.y + from.wobble.z > 0.f)
        {
            put(b.WaterParams, glm::vec4{sceneTime(), from.wobble.y, from.wobble.z, 0.f});
        }
    }
    put(b.WaterProj, from.proj);
    put(b.WaterFwd, from.forward);
    put(b.WaterLeft, from.left);
    put(b.WaterUp, from.up);
    put(b.Map0, column(map[0]));
    put(b.Map1, column(map[1]));
    put(b.Map2, column(map[2]));
    // Only the actual spectator scene: toggling this setting never changes either mirror mode or the headset.
    // This also follows the live fade while the spectator repeats a retained scene between camera frames.
    if (from.spectator && vr_spectator_bullettime_fx.value != 0.f)
    {
        const bullettime::Look slow = bullettime::look();
        put(b.SlowLook, glm::vec4{slow.strength, slow.desaturate, slow.vignette, 0.f});
        put(b.SlowTint, slow.tint);
    }
    b.SceneSize[0] = static_cast<float>(from.drawnWidth);
    b.SceneSize[1] = static_cast<float>(from.drawnHeight);
    put(b.SceneMap, viewUvMap(from.drawnWidth, from.drawnHeight, size.width, size.height));
    b.Eye    = static_cast<float>(from.layer);
    b.Scene_ = qvk_sample(from.image, filtered ? QVK_LINEAR : QVK_NEAREST);
    if (from.bloom.id)
    {
        put(b.BloomMap, bloom::map(from.bloom, from.drawnWidth, from.drawnHeight));
        b.BloomStrength = 1.f;
        b.Bloom_        = qvk_sample(from.bloom, QVK_LINEAR);
    }
    const qvk_view none{};
    qvk_set_view(c, &none);
    gfx::fullscreen(c, mirrorState, b);
}

// ... into the window's columns dx0 to dx1 (what the 2D layer is then drawn over). The window's state is current.
void drawToWindow(const Shown& from, const glm::mat3& map, Sampling sampling, int dx0, int dx1)
{
    QVR_GPU_PROFILE("mirror");
    const qvk_pass pass{.name  = "window mirror",
                        .color = {{.image = R_WindowTarget(), .load = QVK_DISCARD}},
                        .area  = {dx0, 0, dx1 - dx0, vid.height}};
    qvk_cmd* const c = R_BeginPass(QVK_WINDOW, &pass, 1, nullptr);
    drawShown(c, from, map, sampling, dx0, dx1, vid.height);
    R_EndPass(c);
}

// The map of a crop: the window's rectangle (-1..1) onto the scene's uv rectangle x0, y0, width, height.
[[nodiscard]] glm::mat3 cropMap(float x0, float y0, float w, float h)
{
    return glm::mat3{glm::vec3{0.5f * w, 0.f, 0.f},
                     glm::vec3{0.f, 0.5f * h, 0.f},
                     glm::vec3{x0 + 0.5f * w, y0 + 0.5f * h, 1.f}};
}

// Whether the window mirrors this eye (mirrorToWindow). Not while nothing of the window can be seen (minimized or
// hidden; audit_pc): neither the mirror nor its copy of the UI is drawn, the headset's images the same; drawn again
// the frame the window shows.
[[nodiscard]] bool mirrored(int eye)
{
    if (windowNotVisible())
    {
        return false;
    }
    switch (window::view())
    {
        case window::View::Raw:
            return window::eye() < 0 || window::eye() == eye;
        case window::View::Smoothed:
            return window::eye() == eye;
        default:
            return false;
    }
}

// The window's view of a drawn eye: the shown eye (or each, side by side: vr_window_view) cropped to the window's
// aspect ratio, or the smoothed mirror of the shown eye.
void mirrorToWindow(int eye, const Shown& from)
{
    const int windowWidth = vid.width, windowHeight = vid.height;
    if (window::view() == window::View::Smoothed)
    {
        Backend*          be     = backend();
        const HiddenArea* hidden = be && vr_visibility_mask.value != 0.f ? be->hiddenArea(eye) : nullptr;
        if (hidden && hidden->indices.empty())
        {
            hidden = nullptr;
        }
        const glm::mat3 map = window::mirrorMap(frameState().eyes[eye].fov,
                                                static_cast<float>(windowWidth) / static_cast<float>(windowHeight),
                                                hidden);
        drawToWindow(from, map, Sampling::CatmullRom, 0, windowWidth);
        return;
    }

    int dx0 = 0, dx1 = windowWidth;
    if (window::eye() < 0)
    {
        dx0 = eye * windowWidth / 2;
        dx1 = dx0 + windowWidth / 2;
    }
    // The eye's drawn part (its targets may be larger: dynamic resolution's ceiling).
    const int   drawnWidth = from.drawnWidth, drawnHeight = from.drawnHeight;
    const float eyeAspect    = static_cast<float>(drawnWidth) / drawnHeight;
    const float windowAspect = static_cast<float>(dx1 - dx0) / windowHeight;

    int x0 = 0, y0 = 0, x1 = drawnWidth, y1 = drawnHeight;
    if (windowAspect > eyeAspect)
    {
        const int h = static_cast<int>(drawnWidth / windowAspect);
        y0          = (drawnHeight - h) / 2;
        y1          = y0 + h;
    }
    else
    {
        const int w = static_cast<int>(drawnHeight * windowAspect);
        x0          = (drawnWidth - w) / 2;
        x1          = x0 + w;
    }
    const float ew = static_cast<float>(drawnWidth);
    const float eh = static_cast<float>(drawnHeight);
    drawToWindow(from, cropMap(x0 / ew, y0 / eh, (x1 - x0) / ew, (y1 - y0) / eh), Sampling::Nearest, dx0, dx1);
}

// ---- The lenses' hidden area ----

// (vr_visibility_mask): the runtime's hidden triangles, from the eye's tangent space to clip space by the eye's field of
// view, drawn black at the near plane right after the scene's clear: every later depth-tested fragment there fails early,
// so the world's, models' and particles' shaders skip those pixels, and bloom and the mirror see black.
// Both eyes' in one buffer, the left's first, the eye beside each corner: a pass of both draws them all and the shader
// puts the other eye's outside. Made again only when what they are made from changes: the runtime's mesh (a
// visibility-mask event gives a new one), an eye's field of view.
struct HiddenEye // what an eye's were made from
{
    Fov                   fov;
    za::Vector<glm::vec2> vertices; // the runtime's mesh, copied
    za::Vector<za::U32>   indices;
    uint32_t              first = 0, count = 0; // its corners in the buffer
};
struct HiddenMeshes
{
    qvk_buffer buffer{};
    bool       made    = false;
    long long  uploads = 0;
    HiddenEye  eyes[2];
};
mem::Device<HiddenMeshes> hiddenMeshes;

[[nodiscard]] bool sameFov(const Fov& a, const Fov& b)
{
    return a.left == b.left && a.right == b.right && a.up == b.up && a.down == b.down;
}

template <typename T>
[[nodiscard]] bool sameContents(const za::Vector<T>& a, const za::Vector<T>& b)
{
    return a.size() == b.size() && (a.empty() || ZA_MEMCMP(a.data(), b.data(), a.size() * sizeof(T)) == 0);
}

// The frame's meshes in the buffer; false: this headset hides nothing.
[[nodiscard]] bool ensureHiddenMeshes()
{
    Backend* be = vr_visibility_mask.value != 0.f ? backend() : nullptr;
    if (!be)
    {
        return false;
    }
    const HiddenArea* const areas[2] = {be->hiddenArea(0), be->hiddenArea(1)};
    const HiddenArea        none;
    bool                    same = hiddenMeshes.made;
    for (int eye = 0; eye < 2; eye++)
    {
        const HiddenArea& area = areas[eye] ? *areas[eye] : none;
        const HiddenEye&  e    = hiddenMeshes.eyes[eye];
        same = same && sameFov(e.fov, frameState().eyes[eye].fov) && sameContents(e.vertices, area.vertices) &&
               sameContents(e.indices, area.indices);
    }
    if (!same)
    {
        za::Vector<glm::vec4> corners;
        for (int eye = 0; eye < 2; eye++)
        {
            const HiddenArea& area = areas[eye] ? *areas[eye] : none;
            HiddenEye&        e    = hiddenMeshes.eyes[eye];
            e.fov                  = frameState().eyes[eye].fov;
            e.vertices             = area.vertices;
            e.indices              = area.indices;
            e.first                = static_cast<uint32_t>(corners.size());
            const float l = za::tan(e.fov.left), r = za::tan(e.fov.right), u = za::tan(e.fov.up), d = za::tan(e.fov.down);
            if (r - l > 0.f && u - d > 0.f)
            {
                for (const za::U32 i : area.indices)
                {
                    const glm::vec2 t = area.vertices[i];
                    corners.pushBack(glm::vec4{(2.f * t.x - (r + l)) / (r - l),
                                               (2.f * t.y - (u + d)) / (u - d),
                                               static_cast<float>(eye),
                                               0.f});
                }
            }
            e.count = static_cast<uint32_t>(corners.size()) - e.first;
        }
        if (hiddenMeshes.buffer.id)
        {
            qvk_buffer_destroy(&hiddenMeshes.buffer);
        }
        if (!corners.empty())
        {
            hiddenMeshes.buffer = qvk_buffer_create("eyes' hidden area",
                                                    static_cast<uint32_t>(corners.size() * sizeof(glm::vec4)),
                                                    corners.data());
        }
        hiddenMeshes.made = true;
        hiddenMeshes.uploads++;
        Con_DPrintf("VR: the eyes' hidden areas made (%u and %u triangles)\n",
                    hiddenMeshes.eyes[0].count / 3,
                    hiddenMeshes.eyes[1].count / 3);
    }
    return hiddenMeshes.buffer.id != 0;
}

void drawHiddenArea(qvk_cmd* c, const r_view_t& v)
{
    if (!ensureHiddenMeshes())
    {
        return;
    }
    static constexpr qvk_state state{.program = QVK_HIDDEN_AREA, .vertex = QVK_V_VEC4, .cull = QVK_CULL_NONE, .z = QVK_Z_WRITE};
    const HiddenEye& e = hiddenMeshes.eyes[v.eye & 1];
    // (a view through a gate is a part of the eye's image)
    const glm::vec4             cut = v.kind == R_VIEW_PORTAL ? portals::cutOfEye() : glm::vec4{1.f, 1.f, 0.f, 0.f};
    const qvk_block_hidden_area block{.Cut = {cut.x, cut.y, cut.z, cut.w}, .Eye = v.eyes == 2 ? -1 : v.eye & 1};
    const qvk_draw_desc draw{.state     = &state,
                             .block     = &block,
                             .blocksize = sizeof(block),
                             .vertices  = {qvk_all(hiddenMeshes.buffer)},
                             .count = v.eyes == 2 ? hiddenMeshes.eyes[0].count + hiddenMeshes.eyes[1].count : e.count,
                             .first = v.eyes == 2 ? 0 : e.first};
    if (draw.count)
    {
        qvk_draw(c, &draw);
    }
}

// ---- The spectator camera ----

// The window's spectator camera (vr_window.cpp): the scene a third time, after the eyes (their images already given to
// the runtime), from the steadied head with the camera's field of view, at the window's size times
// vr_spectator_scale, as the eyes render it (the same entities, lights, shadow maps, particles, glow and UI: the
// hands, weapons, body, flashlight, lasers, HUD panel and menu where they are in the world), then drawn into the
// window.
// The spectator camera's pace (vr_spectator_rate): drawn every frame, every 2nd or 3rd, or at most so many times a
// second; between, the window shows its last image again (the window pass alone). The steadied head it is drawn from
// follows the head every frame (window::update), so each image is where the camera is at its time.
struct SpectatorPlan
{
    bool  draw{};
    int   width{}, height{}, samples{};
    float scale{};
};
struct SpectatorPace
{
    SpectatorPlan plan;
    double        lastFrame = -1.0;  // realtime at the last VR frame that showed the spectator camera
    double        owed      = 0.0;   // seconds since the last image, less the cap's period (at most one period)
    int           frames    = 0;     // frames since the last image (every 2nd or 3rd)
    bool          shown     = false; // the targets hold an image of this window view (made since the view came back)
    Shown         image;             // that image, its glow and view axes
};
SpectatorPace spectatorPace;

// Whether this frame draws the camera anew. `fits`: its targets are made for this frame's size and MSAA (else it
// must, as they are made again).
[[nodiscard]] bool spectatorDue(bool fits)
{
    SpectatorPace& p         = spectatorPace;
    const double   now       = realtime;
    const bool     continued = p.shown && fits && p.lastFrame >= 0.0 && now - p.lastFrame < 0.25;
    const double   dt        = continued ? now - p.lastFrame : 0.0;
    p.lastFrame              = now;
    const int rate           = static_cast<int>(vr_spectator_rate.value);
    if (!continued || rate <= 1)
    {
        p.owed   = 0.0;
        p.frames = 0;
        return true;
    }
    if (rate <= 3)
    {
        if (++p.frames < rate)
        {
            return false;
        }
        p.frames = 0;
        return true;
    }
    // A cap: an image once a period has passed (half a millisecond early is on time: a frame's jitter must not skip
    // it), the time over kept for the next (at most a period: no burst after a hitch).
    const double period = 1.0 / static_cast<double>(rate);
    p.owed += dt;
    if (p.owed < period - 0.0005)
    {
        return false;
    }
    p.owed = za::clamp(p.owed - period, 0.0, period);
    return true;
}

// The menus' preview of the spectator camera (vr_spectator_preview; vr_menuui.cpp places it, bottom left, and draws it
// in the eyes): the camera's image as the window shows it (its glow, tone, wobble and bullet time look), small, with
// mipmaps for the panel's distance. Made from each new image while a menu shows it: one pass of its pixels.
struct SpectatorPreview
{
    gfx::RenderTarget target;
    int               images = 0;    // the camera's images so far
    int               made   = -1;   // the image it was made from
    double            madeAt = -1.0; // realtime when it was last made or found current
};
SpectatorPreview previewState;
constexpr int    previewWidth = 384;

void makePreview(int windowWidth, int windowHeight)
{
    SpectatorPreview& p = previewState;
    if (!menuui::spectatorPreviewWanted())
    {
        return;
    }
    const int height = za::max(16,
                               static_cast<int>(za::lround(static_cast<double>(previewWidth) * windowHeight / windowWidth)));
    if (p.made != p.images || p.target.width != previewWidth || p.target.height != height)
    {
        QVR_GPU_PROFILE("spectator preview");
        if (!p.target.ensure(previewWidth, height, gfx::RenderTargetFormat{.mipmaps = true}, "spectator preview"))
        {
            Con_Warning("VR: the spectator preview's image can't be made\n");
            return;
        }
        qvk_cmd* const c = gfx::beginTarget(p.target, QVK_VIEWS, "spectator preview");
        drawShown(c, spectatorPace.image, cropMap(0.f, 0.f, 1.f, 1.f), Sampling::Bilinear, 0, p.target.width, p.target.height);
        R_EndPass(c);
        qvk_mips(qvk_stream_cmd(QVK_VIEWS), p.target.image, -1);
        p.made = p.images;
    }
    p.madeAt = realtime;
}

// vr_spectator_skip_hidden: nothing of the window to see (minimized or hidden: qvr::windowNotVisible), and no menu
// showing the camera's preview: its whole frame skipped (the scene, its culling, glow, UI and the window pass). The
// window keeps what it last showed; the frame it shows again draws the camera anew. The changes on the console
// (developer 1), with the frames skipped.
struct SpectatorSkip
{
    bool skipping = false;
    int  frames   = 0; // frames skipped since it began
};
SpectatorSkip spectatorSkip;

[[nodiscard]] bool spectatorSkipped()
{
    SpectatorSkip& s = spectatorSkip;
    const bool skip  = vr_spectator_skip_hidden.value != 0.f && windowNotVisible() && !menuui::spectatorPreviewWanted();
    if (skip != s.skipping)
    {
        if (skip)
        {
            Con_DPrintf("spectator camera: skipped, the window not visible\n");
        }
        else
        {
            Con_DPrintf("spectator camera: drawn again, the window visible (%d frames skipped)\n", s.frames);
        }
        s.skipping = skip;
        s.frames   = 0;
    }
    if (skip)
    {
        s.frames++;
    }
    return skip;
}

// One view drawn alone, as an eye (the spectator camera, a still): r_refdef's, `width` x `height` with `samples`.
void drawAlone(r_view_t& v, r_viewkind_t kind, Camera& camera, int width, int height, int samples)
{
    setUpView(v, viewStates[2]);
    v.kind    = kind;
    v.samples = samples;
    v.width   = width;
    v.height  = height;
    v.area    = {0, 0, width, height};
    ensureCamera(camera, v, width, height, 0);
    R_RenderRound(&v, 1);
    finishScene(v, camera, &viewStates[2]);
}

// Schedule the spectator before the eyes so shadow selection sees the
// very same camera. Reused spectator images need no additional casters.


void planSpectator(bool enabled)
{
    auto& p = spectatorPace.plan;
    p.draw  = false;
    if (!enabled)
        return;
    p.scale            = window::spectatorScale();
    p.width            = za::max(16, static_cast<int>(za::lround(vid.width * p.scale)));
    p.height           = za::max(16, static_cast<int>(za::lround(vid.height * p.scale)));
    p.samples          = sampleCount(spectatorFsaa());
    const Camera& made = spectatorCamera;
    p.draw             = spectatorDue(made.allocatedWidth == p.width && made.allocatedHeight == p.height &&
                                      made.samples == p.samples && made.format == tonemap::sceneImageFormat());
    if (p.draw)
        (void)window::spectator(static_cast<float>(vid.width) / za::max(1, vid.height));
}

void renderSpectator()
{
    const int windowWidth = vid.width, windowHeight = vid.height;
    const auto& [due, width, height, samples, scale] = spectatorPace.plan;
    const Sampling sampling                          = scale > 1.f ? Sampling::Bilinear : Sampling::CatmullRom;
    if (due) // (else its last image again)
    {
        QVR_GPU_PROFILE("spectator");
        const WindowState     windowState = saveWindow();
        const window::Camera& camera      = window::spectatorCamera();
        useView(width, height, width, height); // (drawn whole: its size is the window's, not dynamic resolution's)
        useSamples(samples, width, height);
        renderingEye  = true;
        spectatorView = true;
        currentEye    = 0;
        firstEye      = false; // the eyes' entities, as they set them up
        V_SetupView();
        r_view_t v{};
        drawAlone(v, R_VIEW_SPECTATOR, spectatorCamera, width, height, samples);
        current(v, viewStates[2]);
        geom::store(camera.origin, v.middle);
        uiPass(v,
               "spectator UI",
               QVK_VIEWS,
               v.composite,
               0,
               v.area,
               false,
               {.on = true, .headText = vr_spectator_hide_hud_text.value == 0.f && !recordingClean()});
        spectatorView                 = false;
        renderingEye                  = false;
        spectatorPace.image           = shownOf(v, 0, viewStates[2]);
        spectatorPace.image.spectator = true;
        spectatorPace.shown           = true;
        previewState.images++;
        restoreWindow(windowState);
    }
    makePreview(windowWidth, windowHeight);
    drawToWindow(spectatorPace.image, cropMap(0.f, 0.f, 1.f, 1.f), sampling, 0, windowWidth);
}

// ---- The eyes ----

// This frame's sizes: the headset's images, the part of them the layer shows, what the eyes are drawn at and what is
// allocated for it.
struct EyeFrame
{
    int  imageWidth = 0, imageHeight = 0;
    int  shownWidth = 0, shownHeight = 0;
    int  drawnWidth = 0, drawnHeight = 0;
    int  allocatedWidth = 0, allocatedHeight = 0;
    bool layered = false; // one image of two layers, not two images

    // The part of an eye's image that is drawn: at its first rows, the picture's top (setEyeImageRect).
    [[nodiscard]] qvk_rect part() const
    {
        return {0, imageHeight - shownHeight, shownWidth, shownHeight};
    }
    [[nodiscard]] int layer(int eye) const
    {
        return layered ? eye : 0;
    }
};

// Both eyes' images from the runtime, the left's first; false, and none kept, when it doesn't give both.
[[nodiscard]] bool acquireImages(Backend& be, qvk_image images[2])
{
    for (int eye = 0; eye < 2; eye++)
    {
        profile::begin("xr acquire", true); // xrWaitSwapchainImage (one image of both: the first eye's; the second's has it)
        images[eye] = be.acquireEyeImage(eye);
        profile::end();
        if (!images[eye].id)
        {
            for (int got = 0; got < eye; got++)
            {
                be.releaseEyeImage(got);
            }
            return false;
        }
    }
    return true;
}

// The UI over a headset's eye in play: in the pass that finishes it.
[[nodiscard]] Ui headsetUi()
{
    return {.on = true, .headText = !recordingClean(), .headset = true}; // (recording mode: no head text)
}

// The finished eyes into the headset's images: tone curve, grade and the UI in one pass, of one eye or of both.
void postToImages(r_view_t* views, int count, const EyeFrame& f, const qvk_image images[2], bool withUi)
{
    const qvk_rect part = f.part();
    for (int i = 0; i < count; i++)
    {
        r_view_t& v = views[i];
        v.output    = images[v.eye];
        v.layer     = f.layer(v.eye);
        current(v, viewStates[v.eye]);
        drawing.ui = withUi ? headsetUi() : Ui{};
        R_DrawPost(&v, QVK_EYES, &part);
        drawing.ui = {};
    }
}

// ... at the size they were drawn at into `resample` first, and from there into the images. The UI over the result, at
// the image's size: not warped or blurred under water (vr_water.cpp), nor resampled.
void postResampled(r_view_t* views, int count, const EyeFrame& f)
{
    ensureLike(resample.warped, "stereo resample target", QVK_RGBA8, f.allocatedWidth, f.allocatedHeight, 2);
    const qvk_rect drawn{0, 0, f.drawnWidth, f.drawnHeight};
    for (int i = 0; i < count; i++)
    {
        r_view_t& v = views[i];
        v.output    = resample.warped;
        v.layer     = v.eye;
        current(v, viewStates[v.eye]);
        R_DrawPost(&v, QVK_VIEWS, &drawn);
    }
}

void resampleIntoImage(const r_view_t& of, int eye, const EyeFrame& f, qvk_image image, bool withUi)
{
    QVR_GPU_PROFILE("upscale");
    r_view_t       v    = eyeOf(of, eye);
    const qvk_rect part = f.part();
    const qvk_pass pass{.name    = "resample and UI",
                        .color   = {{.image = image, .layer = f.layer(eye), .load = QVK_DISCARD}},
                        .flipped = true,
                        .area    = part};
    current(v, viewStates[eye]);
    R_EyesBlockFlipped(&v, image, &part);
    // (vr_upscale.cpp: an upscaler's passes, before this one opens; or the plain picture)
    qvk_block_upscale_compose upscaled;
    const bool filtered = upscale::prepareEye(eye, resample.warped, eye, f.drawnWidth, f.drawnHeight, part, upscaled);
    qvk_cmd* const          c = R_BeginPass(QVK_EYES, &pass, 1, &v);
    const qvk_view_of       one{.layer = eye, .layers = 1};
    const qvk_block_picture block{
        .Place    = {0.f, 0.f, 1.f, 1.f},
        .Part     = {0.f,
                     0.f,
                     static_cast<float>(f.drawnWidth) / static_cast<float>(f.allocatedWidth),
                     static_cast<float>(f.drawnHeight) / static_cast<float>(f.allocatedHeight)},
        .Tint     = {1.f, 1.f, 1.f, 1.f},
        .Picture_ = qvk_sample_part(resample.warped, upscale::nearest() ? QVK_NEAREST : QVK_LINEAR, &one),
    };
    const qvk_draw_desc draw{.state = &pictureState, .block = &block, .blocksize = sizeof(block), .count = 6};
    qvk_set_view(c, &v.set);
    if (filtered)
    {
        upscale::drawEye(c, upscaled);
    }
    else
    {
        qvk_draw(c, &draw);
    }
    drawing.ui = withUi ? headsetUi() : Ui{};
    drawUi(v);
    drawing.ui = {};
    R_EndPass(c);
}

// vr_eyeshot 1 takes the eye's final image (after the resample, before the UI); 2 the rendered one (before the
// resample) with its float scene; 3 the final image with the UI (the HUD panel, the menus), as the headset shows it.
// For 1 and 2 the UI is drawn in a pass of its own after the picture was read.
void shootEyes(const r_view_t* views, int count, const EyeFrame& f, const qvk_image images[2], bool resampled)
{
    const bool rendered = vr_eyeshot.value >= 2.f && vr_eyeshot.value < 3.f;
    const bool withUi   = vr_eyeshot.value >= 3.f;
    for (int eye = 0; eye < 2; eye++)
    {
        const r_view_t& v = views[count == 2 ? eye : 0];
        const Picture   final{images[eye], f.layer(eye), f.shownWidth, f.shownHeight, true};
        const Picture   before{resample.warped, eye, f.drawnWidth, f.drawnHeight, false};
        const Picture   scene{v.composite, layerOf(v, eye), f.drawnWidth, f.drawnHeight, false};
        eyeshot(eye, rendered && resampled ? before : final, v.direct ? final : scene, viewStates[eye].refdef);
        if (!withUi)
        {
            const r_view_t one = eyeOf(v, eye);
            current(one, viewStates[eye]);
            uiPass(one, "UI", QVK_EYES, images[eye], f.layer(eye), f.part(), true, headsetUi());
        }
    }
    if (!withUi)
    {
        qvk_submit(QVK_EYES);
    }
}

// What the direct path can't do this frame (null: nothing). The tiler's: the eye's scene drawn straight into the
// headset's image, no post-process, its depth in the tile alone, so that the runtime's foveation reaches the scene. The
// scene's shaders roll their colours off themselves (VR_SceneTone): only while that and the finish in the tile are all
// the post-process would do (tonemap::postInScene). The software look maps every colour through the palette
// in the post-process. The in-tile finish has no palette lookup.
[[nodiscard]] const char* notDirect(const EyeFrame& f, bool single, int samples)
{
    // (the last frame's liquid: the eye's own is known in its view)
    const glm::vec3 wobble = water::viewWobble();
    // clang-format off
    return !qvk_device()->tiler                                   ? ""
           : eyecheck::way() != eyecheck::Way::Usual             ? "black eye recovery"
           : vr_tile_grade.value < 0.f                            ? "vr_tile_grade -1"
           : samples > 1 && tonemap::finishWanted()               ? "MSAA with a post-process finish"
           : single && !f.layered                                 ? "single-pass stereo without the two-layer image"
           : spacewarp::frameOn()                                 ? "SpaceWarp (its motion target needs the scene's targets)"
           : temporal::wanted()                                   ? "temporal antialiasing"
           : resampling                                           ? "resampled into the image"
           : f.drawnWidth > f.imageWidth || f.drawnHeight > f.imageHeight ? "larger than the image"
           : !tonemap::postInScene()                              ? "an exposure, the headset gamma or contrast, or no in-tile grade"
           : softemu != SOFTEMU_OFF                               ? "software palette"
           : vr_bloom.value != 0.f                                ? "bloom"
           : R_GetEffectiveAlphaMode() == ALPHAMODE_OIT           ? "OIT"
           : wobble.y + wobble.z > 0.f || water_warp              ? "under water"
                                                                  : nullptr;
    // clang-format on
}

// Debug only. A single eye per pass keeps the ring in its own lens coordinates,
// and samples the same layer that was attached to the scene.
void showRates(r_view_t v, const EyeFrame& f, qvk_stream stream, qvk_image image, int layer, bool runtime)
{
    const bool     flipped = stream == QVK_EYES;
    const auto     part    = flipped ? f.part() : v.area;
    const qvk_pass pass{.name    = "foveation debug",
                        .color   = {{.image = image, .layer = layer, .load = QVK_LOAD}},
                        .flipped = flipped,
                        .area    = part};
    R_EyesBlockFlipped(&v, image, flipped ? &part : nullptr);
    auto* c = R_BeginPass(stream, &pass, 1, &v);
    qvk_set_view(c, &v.set);
    const auto zones = (runtime || vr_foveated_debug.value >= 2.f)
                           ? foveated::runtimeZones(za::max(1, static_cast<int>(vr_xr_foveation.value)),
                                                    vr_xr_foveation_offset.value)
                           : foveated::DensityZones{};
    foveated::drawDebug(c, v.eye, part.w, part.h, f.drawnWidth, f.drawnHeight, zones);
    R_EndPass(c);
}

// What the world hides from the eyes (vr_occlusion.cpp) takes a job each about a millisecond on a headset: begun here,
// it is done when the first model is asked about. The hands and the body are posed meanwhile (V_SetupView).
void hideEarly(const EyeFrame& f)
{
    if (temporal::wanted()) // (each frame's matrices are jittered: they wouldn't be the round's)
    {
        return;
    }
    const refdef_t was = r_refdef;
    r_view_t       views[2]{};
    bool           valid = true;
    for (int eye = 0; eye < 2 && valid; eye++)
    {
        r_view_t& v = views[eye];
        currentEye  = eye;
        firstEye    = false;
        valid       = view::eyeRefdef();
        float proj[16], look[16];
        R_StereoViewMatrices(proj, look, v.viewproj[0]);
        for (int i = 0; i < 3; i++)
        {
            v.origin[0][i] = r_refdef.vieworg[i];
        }
        v.kind   = R_VIEW_EYE;
        v.eye    = eye;
        v.eyes   = 1;
        v.width  = f.drawnWidth;
        v.height = f.drawnHeight;
    }
    r_refdef = was;
    if (valid)
    {
        R_HideBegin(views, 2, true);
    }
}

// Both eyes, drawn and given to the runtime. The mirror keeps only images that we own.
[[nodiscard]] bool renderEyes(Backend& be, const EyeFrame& f, Shown shown[2])
{
    const int samples = sampleCount(temporal::eyeFsaa(vid_fsaa.value));
    bool      single  = stereosingle::wanted();
    const char* why = !single                       ? nullptr
                      : !foveated::layered(samples) ? "the device only supports one shading rate layer"
                      : temporal::wanted()          ? "temporal antialiasing"
                      : spacewarp::frameOn()        ? "SpaceWarp"
                      : resampling && !upscale::resamplesBilinearly(f.drawnWidth, f.drawnHeight, f.imageWidth, f.imageHeight)
                          ? "an upscaling pass"
                          : nullptr;
    if (why)
    {
        stereosingle::twoPass(why);
        single = false;
    }
    const char* const off    = notDirect(f, single, samples);
    const bool        direct = off == nullptr;
    qvk_image         images[2]{};
    if (direct && !acquireImages(be, images)) // (the scene goes into them)
    {
        return false;
    }

    // A runtime can decline the extra input-attachment usage. In that case the
    // private tile still permits a single render pass without sampling the headset.
    const bool canFinish = direct && samples == 1;
    const bool needGrade = canFinish && tonemap::finishWanted();
    const bool own = canFinish &&
                     (vr_tile_grade.value >= 2.f || (needGrade && (!(qvk_image_info(images[0])->use & QVK_TILE_READ) ||
                                                                   !(qvk_image_info(images[1])->use & QVK_TILE_READ))));
    const bool finish = needGrade || own;
    const int  form   = direct ? (own ? 4 : finish ? 3 : 2) : 0;
    const int  noted  = direct ? form : qvk_device()->tiler ? -1 : 0;
    if (noted != directNoted)
    {
        directNoted = noted;
        if (direct)
            Con_Printf("VR: eyes drawn straight into the headset's images (form %d)%s\n",
                       form,
                       own      ? ", private tile"
                       : finish ? ", in-place finish"
                                : "");
        else
            Con_Printf("VR: eyes through the post-process%s%s%s\n",
                       noted < 0 ? " (straight into the images wanted, not now: " : "",
                       noted < 0 ? off : "",
                       noted < 0 ? ")" : "");
    }
    useView(f.allocatedWidth, f.allocatedHeight, f.drawnWidth, f.drawnHeight);
    useSamples(samples, f.allocatedWidth, f.allocatedHeight);
    temporal::beginFrame(ViewSize{f.allocatedWidth, f.allocatedHeight, f.drawnWidth, f.drawnHeight}, samples);
    directForm             = form;
    tonemap::curveInFinish = own;
    renderingEye           = true;
    hideEarly(f);

    r_view_t views[2]{};
    for (int eye = 0; eye < 2; eye++)
    {
        r_view_t& v = views[eye];
        currentEye  = eye;
        firstEye    = eye == 0;
        temporal::beginEye(eye);
        V_SetupView();
        setUpView(v, viewStates[eye]);
        v.eye     = eye;
        v.samples = samples;
        v.width   = f.drawnWidth;
        v.height  = f.drawnHeight;
        v.direct  = direct;
        v.finish  = finish;
        v.stream  = direct ? QVK_EYES : QVK_VIEWS;
        v.area    = direct ? f.part() : qvk_rect{0, 0, f.drawnWidth, f.drawnHeight};
        v.output  = images[eye];
        v.layer   = f.layer(eye);
    }
    int count = 2;
    // The fog and the liquid shader's inside/outside flag belong to the shared frame block.
    // Split just the views where the eyes straddle a liquid's surface.
    const bool sameMedium = viewStates[0].medium == viewStates[1].medium;
    // A shared view has a single palette blend, and the direct UI draws a single tint.
    const bool sameTint = softemu ? viewStates[0].blend == viewStates[1].blend
                                  : !direct || tintOf(viewStates[0]) == tintOf(viewStates[1]);
    if (single && sameMedium && sameTint)
    {
        r_view_t both = views[0];
        both.eyes     = 2;
        ZA_MEMCPY(both.viewproj[1], views[1].viewproj[0], sizeof(both.viewproj[1]));
        ZA_MEMCPY(both.origin[1], views[1].origin[0], sizeof(both.origin[1]));
        if (R_ViewFrustum(&both))
        {
            views[0] = both;
            count    = 1;
        }
    }
    if (single && count == 2)
    {
        stereosingle::twoPass(!sameMedium ? "eyes in different liquids"
                              : !sameTint ? "different eye tints"
                                          : "the eyes' frusta");
    }

    if (count == 2)
    {
        // Each frustum and the shading still use the eye's own origin. Geometry
        // built to face the viewer (loot pillars, ribbons) must be the same
        // object for both eyes, just as in a multiview pass.
        for (int i = 0; i < 3; ++i)
        {
            const float middle = 0.5f * (views[0].origin[0][i] + views[1].origin[0][i]);
            views[0].middle[i] = middle;
            views[1].middle[i] = middle;
        }
    }

    const int targetWidth  = direct ? f.imageWidth : f.allocatedWidth; // (a pass's targets are of one size)
    const int targetHeight = direct ? f.imageHeight : f.allocatedHeight;
    ensureEyes(views,
               count,
               targetWidth,
               targetHeight,
               own                  ? R_TARGET_TILE
               : temporal::wanted() ? R_TARGET_MOTION | (temporal::halfMotion() ? R_TARGET_HALF_MOTION : 0)
                                    : 0);
    for (int i = 0; i < count; ++i)
    {
        auto& v = views[i];
        v.rate  = direct ? foveated::supported()
                               ? foveated::rateImageFlipped(v.eye, v.eyes, v.area, targetWidth, targetHeight, samples)
                               : be.eyeDensity(v.eye)
                         : foveated::rateImage(v.eye, v.eyes, v.width, v.height, targetWidth, targetHeight, samples);
        // What no standalone preset draws has its pipelines made from the first frame on that does.
        if (qvk_device()->tiler && ((direct && !v.rate.id) || eyecheck::way() != eyecheck::Way::Usual ||
                                    vr_retro.value != 0.f || vr_retrolight.value != 0.f))
        {
            VR_WarmMobile();
        }
    }
    const bool shot   = vr_eyeshot.value > 0.f;
    const bool withUi = !shot || vr_eyeshot.value >= 3.f; // (else after the picture was taken: shootEyes)
    {
        QVR_GPU_PROFILE("eyes");
        drawing.ui = withUi && direct ? headsetUi() : Ui{};
        R_RenderRound(views, count);
        drawing.ui = {};
    }
    directForm             = 0;
    tonemap::curveInFinish = false;
    stereosingle::drawn(nullptr);
    temporal::endEye();
    R_AliasEyeCacheBegin(0);
    closeup::afterEye(0); // (vr_debug_coverage: the monsters' share of the eye)
    closeup::afterEye(1);

    // The images acquired only once the scenes are recorded and given to the GPU, so the runtime's wait for them
    // overlaps the scenes' drawing.
    const bool twoImages = count == 1 && !f.layered; // (a pass of both draws into one image of two layers)
    const bool resampled = !direct && (resampling || twoImages);
    if (!direct)
    {
        for (int i = 0; i < count; i++)
        {
            r_view_t& v = views[i];
            finishScene(v, eyeCameras[i], &viewStates[v.eye]);
            if (vr_dynres_test_load.value != 0.f) // (Debug > Profiling)
            {
                const qvk_pass pass{.name  = "test load",
                                    .color = {{.image = v.composite, .load = QVK_LOAD}},
                                    .views = static_cast<uint8_t>(v.eyes),
                                    .area  = v.area};
                qvk_cmd* const c = R_BeginPass(QVK_VIEWS, &pass, 1, &v);
                qvk_set_view(c, &v.set);
                dynres::testLoad(c, v);
                R_EndPass(c);
            }
        }
        if (resampled)
        {
            postResampled(views, count, f);
        }
        qvk_submit(QVK_VIEWS);
        if (!acquireImages(be, images))
        {
            renderingEye = false;
            return false;
        }
    }
    {
        QVR_GPU_PROFILE("postprocess");
        for (int eye = 0; eye < 2; eye++)
        {
            const Fov& fov = frameState().eyes[eye].fov; // (the canvas's size: vr_menu_resolution)
            panel::noteEyeImage(static_cast<float>(f.shownHeight) / za::max(1e-3f, za::tan(fov.up) - za::tan(fov.down)));
        }
        if (resampled)
        {
            for (int eye = 0; eye < 2; eye++)
            {
                resampleIntoImage(views[count == 2 ? eye : 0], eye, f, images[eye], withUi);
            }
        }
        else if (!direct)
        {
            postToImages(views, count, f, images, withUi);
        }
    }
    if (vr_foveated_debug.value != 0.f)
    {
        for (int eye = 0; eye < 2; ++eye)
        {
            const auto one = eyeOf(views[count == 2 ? eye : 0], eye);
            showRates(one, f, QVK_EYES, images[eye], f.layer(eye), direct && be.eyeImagesFoveated());
        }
    }
    for (int eye = 0; eye < 2; eye++) // (the Quest: is there a picture? Copied with what draws it)
    {
        // (a read turns the rows of a runtime's image, ours it reads as they lie: the part is at the first ones)
        const bool runtime = !be.eyeImagesOurs();
        const int  y       = runtime ? f.imageHeight - f.shownHeight : 0;
        eyecheck::lookAt(eye, images[eye], f.layer(eye), 0, y, f.shownWidth, f.shownHeight, runtime);
    }
    qvk_submit(QVK_EYES);
    if (shot)
    {
        shootEyes(views, count, f, images, resampled);
    }
    for (int eye = 0; eye < 2; eye++) // (after the submit that draws them)
    {
        profile::begin("xr release", true); // xrReleaseSwapchainImage
        be.releaseEyeImage(eye);
        profile::end();
    }

    // What the window shows of them: the scene of ours with a copy of the UI, or the image itself where there is none
    // (the direct path, with images that aren't the runtime's).
    for (int eye = 0; eye < 2; eye++)
    {
        if (!mirrored(eye))
        {
            continue;
        }
        const r_view_t one = eyeOf(views[count == 2 ? eye : 0], eye);
        if (direct)
        {
            if (f.layered && be.eyeImagesOurs())
            {
                shown[eye]         = shownOf(one, eye, viewStates[eye]);
                shown[eye].image   = images[eye];
                shown[eye].headset = true;
                shown[eye].bloom   = {};
            }
            continue;
        }
        const int layer = layerOf(views[count == 2 ? eye : 0], eye);
        current(one, viewStates[eye]);
        uiPass(one,
               "mirror UI",
               QVK_VIEWS,
               one.composite,
               layer,
               one.area,
               false,
               {.on = true, .headText = vr_mirror_hide_hud_text.value == 0.f && !recordingClean()});
        if (vr_foveated_debug.value != 0.f)
        {
            showRates(one, f, QVK_VIEWS, one.composite, layer, false);
        }
        shown[eye] = shownOf(one, layer, viewStates[eye]);
    }
    // The last eye's between frames, whichever the window shows: tools and effects start from its vieworg.
    r_refdef     = viewStates[1].refdef;
    renderingEye = false;
    return true;
}

} // namespace

bool bloomAfterFinish(const r_view_t& v)
{
    if (v.direct || (v.kind != R_VIEW_EYE && v.kind != R_VIEW_SPECTATOR))
    {
        return false;
    }
    const ViewState* const states = &viewStates[v.kind == R_VIEW_SPECTATOR ? 2 : v.eye];
    return finishDraws(states[0]) || (v.eyes == 2 && finishDraws(states[1]));
}

void beginStills(refdef_t& view, int size)
{
    stills.view        = view;
    stills.width       = vid.width;
    stills.height      = vid.height;
    stills.glx         = glx;
    stills.gly         = gly;
    stills.glwidth     = glwidth;
    stills.glheight    = glheight;
    stills.samples     = framebufs.scene.samples;
    stills.sceneWidth  = framebufs.scene_width;
    stills.sceneHeight = framebufs.scene_height;
    stills.directForm  = directForm;
    stills.drawing = renderingEye = spectatorView = true; // (as the spectator camera: no lenses, no foveation)
    currentEye                                    = 0;
    firstEye                                      = false;
    directForm                                    = 0;
    useView(size, size, size, size);
    useSamples(1, size, size);
}

StillView renderStill(refdef_t& view, const glm::vec3& origin, const glm::vec3& angles)
{
    geom::store(origin, view.vieworg);
    geom::store(angles, view.viewangles);
    view.fov_x = view.fov_y = 90.f;
    view.scale              = 1;
    r_view_t v{};
    drawAlone(v, R_VIEW_STILL, stills.camera, vid.width, vid.height, 1);
    const qvk_view_of depth{.aspect = QVK_ASPECT_DEPTH};
    return {qvk_sample(v.composite, QVK_LINEAR), qvk_sample_part(v.depth1x, QVK_NEAREST, &depth), stillNear, gl_farclip.value};
}

void endStills(refdef_t& view)
{
    stills.drawing = renderingEye = spectatorView = false;
    directForm                                    = stills.directForm;
    view                                          = stills.view;
    vid.width                                     = stills.width;
    vid.height                                    = stills.height;
    glx                                           = stills.glx;
    gly                                           = stills.gly;
    glwidth                                       = stills.glwidth;
    glheight                                      = stills.glheight;
    useSamples(stills.samples, stills.sceneWidth, stills.sceneHeight);
    freeCamera(stills.camera);
}

bool fillEyes(Backend& be, const glm::vec3& colour)
{
    const bool layered = be.eyeImageLayers() == 2;
    be.setEyeImageRect(0, 0, 0);
    be.setEyeImageRect(1, 0, 0);
    qvk_image images[2]{};
    if (!acquireImages(be, images))
    {
        return false;
    }
    for (int eye = 0; eye < 2; eye++)
    {
        const qvk_pass pass{.name    = "fill the eyes",
                            .color   = {{.image = images[eye],
                                         .layer = layered ? eye : 0,
                                         .load  = QVK_CLEAR,
                                         .clear = {colour.r, colour.g, colour.b, 1.f}}},
                            .flipped = true};
        R_EndPass(R_BeginPass(QVK_EYES, &pass, 1, nullptr));
    }
    qvk_submit(QVK_WINDOW); // (mid-load: whatever the window has recorded goes with it)
    be.releaseEyeImage(0);
    be.releaseEyeImage(1);
    return true;
}

bool isStill()
{
    return stills.drawing;
}

bool spectatorScheduled()
{
    return spectatorPace.plan.draw;
}

bool isSpectator()
{
    return spectatorView;
}

bool isWindowView()
{
    return spectatorView || !renderingEye;
}

ViewSize viewSize()
{
    return {vid.width, vid.height, glwidth, glheight};
}

glm::vec4 viewUvMap(int drawnWidth, int drawnHeight, int allocatedWidth, int allocatedHeight)
{
    const double w = za::max(allocatedWidth, 1), h = za::max(allocatedHeight, 1);
    return {static_cast<float>(drawnWidth / w),
            static_cast<float>(drawnHeight / h),
            static_cast<float>(0.5 / w),
            static_cast<float>(0.5 / h)};
}

qvk_tex spectatorPreview(float& aspect)
{
    const SpectatorPreview& p = previewState;
    if (!p.target.tex || p.made < 0 || p.madeAt < 0.0 || realtime - p.madeAt > 0.25)
    {
        return 0;
    }
    aspect = static_cast<float>(p.target.height) / static_cast<float>(p.target.width);
    return p.target.tex;
}

bool isRenderingEye()
{
    return renderingEye;
}

int directEye()
{
    return renderingEye && !VR_PortalDrawing() ? directForm : 0; // (through a gate: a picture, toned with the eye's own pixels)
}

int eye()
{
    return currentEye;
}

bool isFirstEye()
{
    return firstEye;
}

int nextEyeshot()
{
    return eyeshotCount;
}

unsigned eyeTargetsGeneration()
{
    return leftCamera().generation;
}

void eyeMatrices(int eye, float proj[16], float view[16])
{
    ZA_MEMCPY(proj, viewStates[eye & 1].proj, sizeof(viewStates[0].proj));
    ZA_MEMCPY(view, viewStates[eye & 1].view, sizeof(viewStates[0].view));
}

namespace
{

// Debug > Profiling > LRZ Probe (vr_debug_lrz_probe; qlrz): opaque quads over the middle quarter of the eye, drawn as
// the hidden area is (the vertex colour, no discard, depth tested and written, every colour channel): 0 near (half the
// depth range), 1 behind it, 2 far behind the scene. Made once.
za::Array<gfx::StaticTriangles, 3> lrzProbeQuads; // seat-shared: constant

void drawLrzProbe(int point)
{
    const int probe = static_cast<int>(vr_debug_lrz_probe.value);
    if (probe == 0 || (probe < 0 ? -probe : probe) != point)
    {
        return;
    }
    if (!lrzProbeQuads[0].count)
    {
        static constexpr float nearness[3] = {0.5f, 0.25f, 0.0005f}; // depth, from the far plane (0) to the near one (1)
        static constexpr float corners[6][2] =
            {{-0.5f, -0.5f}, {0.5f, -0.5f}, {0.5f, 0.5f}, {-0.5f, -0.5f}, {0.5f, 0.5f}, {-0.5f, 0.5f}};
        za::Vector<gfx::Vertex> vertices;
        for (int q = 0; q < 3; q++)
        {
            vertices.clear();
            for (const auto& corner : corners)
            {
                gfx::Vertex v;
                v.pos   = {corner[0], corner[1], nearness[q]};
                v.color = q == 0 ? glm::vec4{1.f, 0.f, 1.f, 1.f} : glm::vec4{0.f, 1.f, 0.f, 1.f};
                vertices.pushBack(v);
            }
            gfx::upload(lrzProbeQuads[q], vertices);
        }
    }
    gfx::State state;
    state.shade      = gfx::Shade::Color;
    state.blend      = gfx::Blend::Opaque;
    state.depthTest  = true;
    state.depthWrite = true;
    state.clipSpace  = true;
    if (probe > 0)
    {
        gfx::draw(lrzProbeQuads[0], glm::mat4{1.f}, state);
        gfx::draw(lrzProbeQuads[1], glm::mat4{1.f}, state);
    }
    else
    {
        gfx::draw(lrzProbeQuads[2], glm::mat4{1.f}, state);
    }
}

} // namespace

void releaseTargets()
{
    const bool held = leftCamera().allocatedWidth || spectatorCamera.allocatedWidth;
    returnBorrowed();
    foveated::release();
    freeCamera(eyeCameras[0]);
    freeCamera(eyeCameras[1]);
    freeCamera(spectatorCamera);
    freeCamera(resample);
    previewState.target.destroy();
    previewState.made   = -1;
    spectatorPace.shown = false;
    spectatorPace.image = {};
    if (hiddenMeshes.buffer.id)
    {
        qvk_buffer_destroy(&hiddenMeshes.buffer); // (freed once the frames that use it are done)
    }
    hiddenMeshes.made = false;
    gfx::releaseSceneTargets();
    temporal::releaseTargets();
    spacewarp::releaseTargets();
    bloom::releaseTargets();
    haze::releaseTargets();
    water::releaseTargets();
    upscale::releaseTargets();
    portals::releaseTargets();
    if (held)
    {
        Con_DPrintf("VR: the eyes' targets released\n");
    }
}

namespace
{

// vr_stereo_targets_test (Misc/quakevr/stereo_targets_test.sh): what the eyes' images and buffers do over frames.
// `begin` notes the counts, `steady` (frames later, the view unchanged) checks nothing was made again, `released`
// (after VR stopped) that the eye-sized ones are gone; `verdict` prints the line.
struct TargetsTest
{
    testkit::Tally tally;
    int            frame         = 0;
    long long      hiddenUploads = 0;
    int            halfMade      = 0; // the half-size particles' targets
    unsigned       eyeGeneration = 0; // the eye targets' at begin (made again: another)
    int renderTargetsMade = 0; // gfx::targetsMade at begin (the resample target, the glow's chain, the particles')
    int dynresChanges     = 0;
    int drawnWidth        = 0;
};
TargetsTest           targetsTest;
constexpr const char* targetsTestName = "stereo_targets";

void targetsCheck(bool ok, const char* what)
{
    targetsTest.tally.check(ok);
    Con_Printf("%s: %s %s\n", targetsTestName, ok ? "PASS" : "FAIL", what);
}

void targetsTest_f()
{
    TargetsTest&  t    = targetsTest;
    const Camera& left = leftCamera();
    const char*   step = Cmd_Argc() > 1 ? Cmd_Argv(1) : "";
    if (!q_strcasecmp(step, "begin"))
    {
        t.tally.reset();
        t.frame             = host_framecount;
        t.hiddenUploads     = hiddenMeshes.uploads;
        t.halfMade          = gfx::halfTargetsMade();
        t.eyeGeneration     = left.generation;
        t.renderTargetsMade = gfx::targetsMade;
        t.dynresChanges     = dynres::changes();
        t.drawnWidth        = left.drawnWidth;
        Con_Printf("%s: begun (hidden area uploads %lld, half-size particles' targets %d)\n",
                   targetsTestName,
                   t.hiddenUploads,
                   t.halfMade);
    }
    else if (!q_strcasecmp(step, "steady"))
    {
        targetsCheck(host_framecount - t.frame >= 10 && left.drawnWidth > 0,
                     va("eyes drawn since begin (%d frames, %dx%d)", host_framecount - t.frame, left.drawnWidth, left.drawnHeight));
        targetsCheck(left.generation == t.eyeGeneration,
                     va("the eyes' targets not made again (generation %u at begin, %u now)", t.eyeGeneration, left.generation));
        if (vr_visibility_mask.value != 0.f && vr_mock_hidden_area.value != 0.f)
        {
            targetsCheck(hiddenMeshes.made && hiddenMeshes.eyes[0].count && hiddenMeshes.eyes[1].count,
                         va("both eyes' hidden areas in one buffer (%u and %u triangles)",
                            hiddenMeshes.eyes[0].count / 3,
                            hiddenMeshes.eyes[1].count / 3));
            targetsCheck(hiddenMeshes.uploads == t.hiddenUploads,
                         va("... not uploaded again (%lld at begin, %lld now)", t.hiddenUploads, hiddenMeshes.uploads));
        }
        if (vr_particle_halfres_force.value != 0.f)
        {
            targetsCheck(gfx::halfTargetsMade() > 0 && gfx::halfTargetsMade() == t.halfMade,
                         va("half-size particles' targets not made again (%d at begin, %d now)",
                            t.halfMade,
                            gfx::halfTargetsMade()));
        }
    }
    else if (!q_strcasecmp(step, "stepped"))
    {
        // (after dynamic resolution stepped: vr_dynres 2 and a load, vr_dynres_test_load)
        targetsCheck(dynres::changes() > t.dynresChanges,
                     va("dynamic resolution stepped since begin (%d steps)", dynres::changes() - t.dynresChanges));
        targetsCheck(left.drawnWidth != t.drawnWidth && left.drawnWidth < left.allocatedWidth,
                     va("the eyes drawn at another size, a part of their targets (%dx%d of %dx%d; %d wide at begin)",
                        left.drawnWidth,
                        left.drawnHeight,
                        left.allocatedWidth,
                        left.allocatedHeight,
                        t.drawnWidth));
        targetsCheck(left.generation == t.eyeGeneration,
                     va("the eyes' targets not made again (generation %u at begin, %u now)", t.eyeGeneration, left.generation));
        targetsCheck(gfx::targetsMade == t.renderTargetsMade,
                     va("no render target made again (%d made at begin, %d now: %s)",
                        t.renderTargetsMade,
                        gfx::targetsMade,
                        gfx::targetsMadeByName().cStr()));
    }
    else if (!q_strcasecmp(step, "released"))
    {
        // (after VR stopped: vr_enabled 0)
        const auto gone = [](const Camera& c)
        {
            return !c.allocatedWidth && !c.targets.scene.id && !c.targets.zbuffer.id && !c.targets.resolved.id &&
                   !c.warped.id;
        };
        targetsCheck(backend() == nullptr, "VR stopped");
        targetsCheck(gone(eyeCameras[0]) && gone(eyeCameras[1]), "the eyes' targets released");
        targetsCheck(gone(spectatorCamera), "the spectator camera's targets released");
        targetsCheck(gone(resample), "the resample target released");
        targetsCheck(!hiddenMeshes.buffer.id, "the hidden areas' buffer released");
    }
    else if (!q_strcasecmp(step, "verdict"))
    {
        t.tally.verdict(targetsTestName);
    }
    else
    {
        Con_Printf("vr_stereo_targets_test begin | steady | stepped | released | verdict\n");
    }
}

} // namespace

void init()
{
    Cmd_AddCommand("vr_stereo_targets_test", targetsTest_f);
    panel::init();
}

} // namespace qvr::stereo

using namespace qvr;

// The flat screen's one view (SCR_UpdateScreen when VR_RenderView drew no eyes: flatscreen play, vr_enabled 0) set up as
// the eyes' first: its models take the shadow pass's lerp and matrices (vr_shadow_setup_share; r_alias.c
// R_AliasTransformShared) instead of working them out again, as the headset's first eye does (perf 2026-11-09: the
// flat view set every model up twice). Kept for no second eye; vr_alias_eye_cache 0 neither.
extern "C" void VR_WindowViewBegin()
{
    R_AliasEyeCacheBegin(vr_alias_eye_cache.value > 0.f ? 1 : 0);
}

extern "C" void VR_WindowViewEnd()
{
    R_AliasEyeCacheEnd();
}

// R_SetupView: `v` is drawn next. The eyes were all set up before the first is drawn.
extern "C" void VR_ViewSetup(const r_view_t* v)
{
    using namespace stereo;
    if (!renderingEye)
    {
        return;
    }
    const bool eyes = v->kind == R_VIEW_EYE;
    if (!eyes && v->kind != R_VIEW_SPECTATOR && v->kind != R_VIEW_STILL) // (through a gate: its own)
    {
        currentEye = v->eye;
        stereosingle::drawn(nullptr);
        R_AliasEyeCacheBegin(0);
        return;
    }
    const ViewState& s     = viewStates[eyes ? v->eye & 1 : 2];
    currentEye             = v->eye;
    firstEye               = eyes && v->eye == 0;
    r_refdef               = s.refdef;
    tonemap::sceneDithered = false;
    if (!eyes)
    {
        return;
    }
    stereosingle::drawn(v->eyes == 2 ? v : nullptr);
    temporal::beginEye(v->eye);
    // The models' set-up the same for both eyes: the first eye's kept for the second (vr_alias_eye_cache; r_alias.c)
    R_AliasEyeCacheBegin(vr_alias_eye_cache.value <= 0.f || v->eyes == 2 ? 0 : v->eye == 0 ? 1 : 2);
}

// The two projections need not be symmetric. Use the same saved eye axes and projection as the mirror.
extern "C" void VR_EyePostWater(void* block, const r_view_t* v)
{
    using namespace stereo;
    auto& b = *static_cast<qvk_block_postprocess*>(block);
    for (int e = 0; e < v->eyes; ++e)
    {
        const ViewState& s = viewStates[v->eye + e];
        put(b.WaterParams[e], glm::vec4{s.wobble, 0.f});
        put(b.WaterProj[e], glm::vec4{s.proj[0], s.proj[4], s.proj[1], s.proj[9]});
        put(b.WaterFwd[e].v, s.forward);
        put(b.WaterLeft[e].v, s.left);
        put(b.WaterUp[e].v, s.up);
    }
}

// The last draws of a headset's eye (r_passes.c).
extern "C" void VR_UiDraw(qvk_cmd* c, const r_view_t* v)
{
    using namespace stereo;
    if (!renderingEye || v->kind != R_VIEW_EYE)
    {
        return;
    }
    if (v->direct) // (no pass between the scene and the UI)
    {
        drawBlend(c, viewStates[v->eye & 1], {0, 0, v->width, v->height});
        if (vr_dynres_test_load.value != 0.f)
        {
            dynres::testLoad(c, *v);
        }
    }
    drawUi(*v);
}

// (no lenses in front of the spectator camera, nor of a still)
extern "C" void VR_HiddenArea_Draw(qvk_cmd* c, const r_view_t* v)
{
    if (stereo::renderingEye && !stereo::spectatorView && (v->kind == R_VIEW_EYE || v->kind == R_VIEW_PORTAL))
    {
        stereo::drawHiddenArea(c, *v);
    }
}

namespace
{

// Whether there are eyes to draw this frame. (frameActive: not again after the frame was finished, a loading plaque
// redraws the screen.)
[[nodiscard]] bool eyesDue(const Backend* be, const FrameState& frame)
{
    return be && frame.shouldRender && be->frameActive() && cls.state == ca_connected && cls.signon == SIGNONS &&
           cl.worldmodel && !con_forcedup && hands::current().valid;
}

// The eye images' size (the runtime's, fixed for the session), the size the eyes are drawn at this frame
// (vr_render_scale times it) and the size their targets are allocated at: under dynamic resolution the ceiling's
// (vr_dynres.hpp), its bucket's part drawn; else the same. False: the runtime has none yet.
[[nodiscard]] bool eyeFrame(const Backend& be, stereo::EyeFrame& f)
{
    be.eyeResolution(f.imageWidth, f.imageHeight);
    if (f.imageWidth <= 0 || f.imageHeight <= 0)
    {
        return false;
    }
    const EyeSizes sizes = be.eyeSizes();
    f.drawnWidth         = scaledEyeSize(f.imageWidth, sizes.maxWidth);
    f.drawnHeight        = scaledEyeSize(f.imageHeight, sizes.maxHeight);
    // The Quest 3's driver draws nothing in the last row of tiles (320 pixels high there) of a pass with a density map when
    // the picture reaches 16 rows or less into it: at 968 rows, an older frame showed below row 960. In steps of 32 it never does.
    if (qvk_device()->tiler && f.drawnHeight < f.imageHeight && f.drawnHeight > 32)
    {
        f.drawnHeight -= f.drawnHeight % 32;
    }
    f.allocatedWidth = za::max(f.drawnWidth, dynres::eyeSize(f.imageWidth, sizes.maxWidth, dynres::allocationScale()));
    f.allocatedHeight = za::max(f.drawnHeight, dynres::eyeSize(f.imageHeight, sizes.maxHeight, dynres::allocationScale()));
    f.shownWidth  = f.imageWidth;
    f.shownHeight = f.imageHeight;
    f.layered     = be.eyeImageLayers() == 2;
    return true;
}

} // namespace

extern "C" int VR_RenderView()
{
    Backend*          be    = backend();
    const FrameState& frame = frameState();
    if (!eyesDue(be, frame))
    {
        return 0; // the backend ends the frame without layers
    }

    // The window's render scale (vr_flat_render_scale: its view drawn at 1/r_refdef.scale) is the flat screen's: the
    // eyes' size is vr_render_scale's (and dynres), and it would shrink them on top of it and turn foveated rendering
    // off. The frame's view at full size, for the eyes, the gates and the spectator (vr_spectator_scale);
    // SCR_UpdateScreen sets it from vr_flat_render_scale again next frame.
    r_refdef.scale = 1;

    // The runtime's menu has the focus (vr_xr_unfocused): its last frame shown again, the GPU left to the menu. The
    // window keeps its last image.
    if (frame.hold)
    {
        profile::begin("xr submit", true); // xrEndFrame
        be->endFrame(true);
        profile::end();
        return 1;
    }

    dynres::beginFrame(); // (the scale this frame is drawn at, for its GPU time read back later)
    gfxpresets::frame();  // (a graphics pick too slow to use: put back, questcrash)
    stereo::EyeFrame f;
    if (!eyeFrame(*be, f))
    {
        return 0;
    }
    stereo::resampling = f.drawnWidth != f.imageWidth || f.drawnHeight != f.imageHeight || upscale::sharpenAtNative();
    // vr_eye_subimage (QUEST_OPTIMISATIONS.md C2g): an eye drawn smaller and resampled bilinearly is post-processed
    // straight into the first rows of its image instead, and the layer shows that part: the compositor's own sampling
    // scales it (it resamples the image anyway), one full-screen read and write an eye fewer (a tiler's bandwidth). The
    // part's pixels are the resample target's; the UI is drawn into it at the eye's size.
    const int subImageMode = static_cast<int>(vr_eye_subimage.value);
    // vr_menu_native (questvis): with a menu open, never the part: the world resampled to the image's size and the UI
    // (the menu) drawn over it at that size, as sharp as at scale 1 while the world keeps its own scale
    const bool menuNative = key_dest == key_menu && vr_menu_native.value != 0.f;
    bool subImage = stereo::resampling && !menuNative && f.drawnWidth <= f.imageWidth &&
                    f.drawnHeight <= f.imageHeight && (subImageMode >= 2 || (subImageMode == 1 && qvk_device()->tiler)) &&
                    upscale::resamplesBilinearly(f.drawnWidth, f.drawnHeight, f.imageWidth, f.imageHeight);
    subImage = be->setEyeImageRect(0, subImage ? f.drawnWidth : 0, subImage ? f.drawnHeight : 0) && subImage;
    subImage = be->setEyeImageRect(1, subImage ? f.drawnWidth : 0, subImage ? f.drawnHeight : 0) && subImage;
    if (subImage)
    {
        stereo::resampling = false;
        f.shownWidth       = f.drawnWidth;
        f.shownHeight      = f.drawnHeight;
    }
    else
    {
        be->setEyeImageRect(0, 0, 0); // (the left eye's set before the right's refused)
    }
    // (profiling builds: the eyes' drawn width over the image's, vr_render_scale's result, and the width itself)
    VR_TracyPlot("Render scale", static_cast<double>(f.drawnWidth) / f.imageWidth);
    VR_TracyPlot("Eye render width", f.drawnWidth);

    // SpaceWarp (vr_spacewarp.cpp): its motion vectors are temporal AA's, so it decides before temporal::beginFrame
    spacewarp::beginFrame();
    const stereo::WindowState windowState = stereo::saveWindow();

    window::update(frame, hands::current()); // what the window shows, the steadied head
    crosshair::queue(hands::current());
    fgfx::queue(hands::current());
    meleehud::queue(hands::current()); // the counter glow (vr_counter_glow)
    body::queueDebug(hands::current());
    seat::withLocalSeat(0, // (a headset's view is seat 0's) the reflections: a few faces of the cubes, once for both eyes
                        [](const SeatCtx& ctx)
    {
        const hands::State& at = hands::current();
        envmap::update(ctx, {at.head, (at.pos[0] + at.pos[1]) * 0.5f}, true);
    });

    const bool spectatorSkipped = window::view() == window::View::Spectator && stereo::spectatorSkipped();
    stereo::planSpectator(window::view() == window::View::Spectator && !spectatorSkipped);
    stereo::Shown shown[2];
    const bool    drawn = stereo::renderEyes(*be, f, shown);
    R_AliasEyeCacheEnd();
    stereosingle::endFrame();
    stereo::directForm   = 0;
    stereo::renderingEye = false;

    spacewarp::endFrame(); // (the frame's play-space delta, depth planes, skipped: given to the backend)
    // Both eyes, or no projection layer at all (an eye's image could not be acquired).
    profile::begin("xr submit", true); // xrEndFrame
    be->endFrame(drawn);
    profile::end();
    bench::submitted();
    loading::submitted(drawn); // (the level change's notice was in them: vr_loading.cpp)
    stereo::restoreWindow(windowState);

    // The window, once the headset has its images: it does not delay them. The spectator camera not while nothing of
    // the window can be seen (minimized or hidden: vr_spectator_skip_hidden), unless the menus' preview shows it.
    const bool spectatorOn = window::view() == window::View::Spectator && drawn;
    if (spectatorOn && !spectatorSkipped)
    {
        stereo::renderSpectator();
    }
    else
    {
        stereo::spectatorPace.shown = false; // (drawn anew when it comes back)
        for (int eye = 0; eye < 2; eye++)
        {
            if (shown[eye].image.id)
            {
                stereo::mirrorToWindow(eye, shown[eye]);
            }
        }
    }
    stereo::restoreWindow(windowState);
    panel::setStereoThisFrame(drawn);
    return drawn;
}

// vr_mock_fast 2 (VR_SkipScreen): what VR_RenderView does that the game reads, without the drawing: each eye's view set
// up (V_SetupView: the refdef, and with the first eye the view entities, the weapons' and hands' poses: the melee's
// samples), at the eyes' sizes. Not the drawing's queues (crosshair, HUD glow...) nor the window: nothing is drawn.
extern "C" void VR_HeadlessView()
{
    Backend*         be = backend();
    stereo::EyeFrame f;
    if (!eyesDue(be, frameState()) || !eyeFrame(*be, f))
    {
        return;
    }
    const stereo::WindowState windowState = stereo::saveWindow();
    for (int eye = 0; eye < 2; eye++)
    {
        stereo::useView(f.allocatedWidth, f.allocatedHeight, f.drawnWidth, f.drawnHeight);
        stereo::renderingEye = true;
        stereo::currentEye   = eye;
        stereo::firstEye     = eye == 0;
        V_SetupView();
        stereo::renderingEye = false;
    }
    stereo::restoreWindow(windowState);
}

extern "C" int VR_RenderingEye()
{
    return stereo::renderingEye;
}

extern "C" void VR_LrzProbe(int point)
{
    if (stereo::renderingEye && !stereo::spectatorView && vr_debug_lrz_probe.value != 0.f)
    {
        stereo::drawLrzProbe(point);
    }
}

// ---- The window's targets (gl_rmain.c R_SizeWindowTargets) ----

extern "C" unsigned VR_SceneColorFormat(unsigned format)
{
    return flatlook::windowSceneFormat(format); // (float in flatscreen play with vr_flat_tonemap)
}

// The scene's targets' size over vid's (flatscale: larger with vr_flat_render_scale above 1).
extern "C" float VR_SceneTargetFactor(void)
{
    return upscale::sceneTargetFactor();
}

// While no window is shown they are a token's size.
extern "C" int VR_WindowTargetsToken(void)
{
    return VR_NoWindow() ? 1 : 0;
}

extern "C" void VR_WindowTargetsDepth(void)
{
    // Flatscreen play draws the VR body at a monitor's camera, so it takes the eyes' near plane too (VR_FlatNearPlane),
    // which needs their float depth.
    stereo::flatFloatDepth = flatplay::windowFlat() && R_DepthFormat() == QVK_D32F_S8; // (mixedseats: the desk seat's too)
}

// Flatscreen play's near plane, the headset's (vr_nearclip), with the window's targets holding the eyes' float depth:
// the desktop's near plane of up to 4 units (12 cm) cuts open the hands, the arms and the weapons the mode holds at the
// camera (a shouldered gun at the ironsight, a hand raised to the face). Everything takes the one projection, the world
// too, so the model's shadows, outlines and the overlays on it line up as they do in a headset, and its depth against
// nearby world is the true one. Reversed Z in float depth loses nothing by it: a relative 2^-24 at any near plane and
// distance, against the 24-bit depth's z/(4 * 2^24) at the desktop's. 0: the desktop's plane is kept (a tiler's 24 bits
// have no precision to spare, so held items are only drawn at the plane, VR_AliasNearEye).
extern "C" float VR_FlatNearPlane()
{
    return stereo::flatFloatDepth && flatplay::active() ? CLAMP(0.02f, vr_nearclip.value, 4.f) : 0.f;
}

extern "C" int VR_SceneSamples(int samples)
{
    return temporal::windowSamples(samples); // (none under flat-screen play's TAA, vr_flat_taa)
}

extern "C" qvk_image VR_PostProcessTarget()
{
    return flathdr::postTarget(); // (flathdr: the window's float target while HDR output is on, else 0)
}

// The projection's depth terms for near plane n.
static void setProjectionNear(float matrix[16], const float n)
{
    const float f     = gl_farclip.value;
    matrix[0 * 4 + 2] = -n / (f - n);
    matrix[3 * 4 + 2] = f * n / (f - n);
}

// Replaces the symmetric projection with the eye's asymmetric one. Ironwail's projection maps
// Quake view space (x forward, y left, z up) to clip space; only the terms producing clip x/y
// change, the (reversed-Z) depth terms are kept.
extern "C" void VR_OverrideProjection(float matrix[16])
{
    if (!stereo::renderingEye)
    {
        if (const float flatNear = VR_FlatNearPlane(); flatNear > 0.f)
        {
            setProjectionNear(matrix, flatNear);
        }
        return;
    }

    float l, r, u, d;
    if (stereo::stills.drawing)
    {
        l = d = -1.f;
        r = u = 1.f;
    }
    else if (stereo::spectatorView)
    {
        const window::Camera& c = window::spectatorCamera();
        l                       = -c.tanX;
        r                       = c.tanX;
        u                       = c.tanY;
        d                       = -c.tanY;
    }
    else
    {
        const Fov& fov = frameState().eyes[stereo::currentEye].fov;
        l              = za::tan(fov.left);
        r              = za::tan(fov.right);
        u              = za::tan(fov.up);
        d              = za::tan(fov.down);
    }

    matrix[1 * 4 + 0] = -2.f / (r - l);     // clip x from -y (right)
    matrix[0 * 4 + 0] = -(r + l) / (r - l); // off-axis shift, times depth (x)
    matrix[2 * 4 + 1] = 2.f / (u - d);      // clip y from z (up)
    matrix[0 * 4 + 1] = -(u + d) / (u - d);

    // Hands, weapons and the body come much closer to the eyes than to a monitor's view: the
    // desktop's near plane (up to 4 units, 12 cm) cut them open, and 1 unit (3 cm) still cut a shouldered gun's
    // stock and receiver. Reversed Z in a float depth buffer keeps the precision far away at any near plane; a
    // 24-bit one loses it below 1 unit (held items are never cut anyway: vr_nearclip_held).
    if (stereo::stills.drawing)
    {
        setProjectionNear(matrix, stereo::stillNear);
        return;
    }
    setProjectionNear(matrix, CLAMP(R_DepthFormat() == QVK_D32F_S8 ? 0.02f : 1.f, vr_nearclip.value, 4.f));
}
