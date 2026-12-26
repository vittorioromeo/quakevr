#pragma once

// vr_backend_openxr_internal.hpp -- the OpenXR backend's class (vr_backend_openxr.cpp: see there) and the helpers its
// parts share. Internal: included by vr_backend_openxr.cpp, vr_backend_openxr_actions.cpp, vr_backend_openxr_frame.cpp
// and vr_backend_openxr_panel.cpp alone.

// jni.h first: its JNIEnv methods name a parameter `cls`, which client.h's splitscreen macro (`cls` = the seat's client
// static) would rewrite once any engine header is in (the Android build failed in jni.h after the split merge).
#if defined(QVR_HAVE_OPENXR) && defined(__ANDROID__)
    #include <jni.h>
#endif

#include "vr_backend.hpp"
#include "vr_backend_place.hpp"
#include "cvars/vr_cvars_xr.hpp"
#include "vr_api_fs.h"

#ifdef QVR_HAVE_OPENXR

    #include "vr_bodytrack_xr.hpp"
    #include <glm/vec2.hpp>
    #include "q_stdinc.h"
    #include "strl_fn.h"
    #include "common.h"
    #include "q_gl.h"
    #include "vr_input.hpp"
    #include "vr_main.hpp"
    #include "vr_profile.hpp"
    #include "vr_tracy.h"
    #include "vr_xr_runtime.hpp"
    #include "vr_xr_stall.hpp"

    #include "Zancle/Base/InitializerList.hpp"
    #include "Zancle/Base/IntTypes.hpp"
    #include "Zancle/Base/SizeT.hpp"
    #include "Zancle/Container/Vector.hpp"
    #include "Zancle/Math/MinMax.hpp"
    #include "Zancle/String/String.hpp"
    #include "Zancle/Vocabulary/UniquePtr.hpp"

    #if defined(SDL_FRAMEWORK) || defined(NO_SDL_CONFIG)
        #include <SDL2/SDL.h>
    #else
        #include "SDL.h"
    #endif

    #include "vr_platform.h"

    #ifdef _WIN32
    // (includes10) No <windows.h> here: the Win32 binding (XrGraphicsBindingOpenGLWin32KHR, XR_USE_PLATFORM_WIN32) is
    // vr_backend_openxr.cpp's alone, which includes <windows.h> and defines it before this header; the GL context's
    // handles are void* here (vr_platform.h's glCurrentContext...). The GL structs without a platform
    // (XrSwapchainImageOpenGLKHR) need none.
    #elif defined(__ANDROID__)
        // Android (the Quest): the loader's Android init and instance (XR_KHR_loader_init_android,
        // XR_KHR_android_create_instance: the JavaVM and the activity) and the ES binding (XrGraphicsBindingOpenGLESAndroidKHR,
        // XR_KHR_opengl_es_enable: SDL's EGL display, config and context, found as on Linux: vr_xr_linuxgl.hpp).
        #include "vr_xr_linuxgl.hpp"
        #include <EGL/egl.h>
        #include <pthread.h>
        #include <unistd.h>
        #define XR_USE_PLATFORM_ANDROID
        #define XR_USE_GRAPHICS_API_OPENGL_ES
    #else
        // Linux: the GLX binding (XrGraphicsBindingOpenGLXlibKHR) or the EGL one (XrGraphicsBindingEGLMNDX). Their X11, GLX
        // and EGL types declared as Xlib.h, glx.h and egl.h have them (without those headers' macros here:
        // vr_xr_linuxgl.cpp has them).
        #include "vr_xr_linuxgl.hpp"
typedef unsigned long            XID;
typedef struct _XDisplay         Display;
typedef XID                      GLXDrawable;
typedef struct __GLXcontextRec*  GLXContext;
typedef struct __GLXFBConfigRec* GLXFBConfig;
typedef void*                    EGLDisplay;
typedef void*                    EGLConfig;
typedef void*                    EGLContext;
        #define XR_USE_PLATFORM_XLIB
        #define XR_USE_PLATFORM_EGL
    #endif
    #define XR_USE_GRAPHICS_API_OPENGL
    #include <openxr/openxr.h>
    #include <openxr/openxr_platform.h>

    #ifndef GL_SRGB8_ALPHA8
        #define GL_SRGB8_ALPHA8 0x8C43
    #endif

    #include <stdarg.h>

namespace qvr::oxr
{

    // A swapchain's GL image: XR_KHR_opengl_enable's, or XR_KHR_opengl_es_enable's on Android (the same fields).
    #ifdef __ANDROID__
using SwapchainImageGl                                = XrSwapchainImageOpenGLESKHR;
inline constexpr XrStructureType swapchainImageGlType = XR_TYPE_SWAPCHAIN_IMAGE_OPENGL_ES_KHR;
    #else
using SwapchainImageGl                                = XrSwapchainImageOpenGLKHR;
inline constexpr XrStructureType swapchainImageGlType = XR_TYPE_SWAPCHAIN_IMAGE_OPENGL_KHR;
    #endif

// The Quest's runtime extensions (vr_backend_openxr_quest.cpp), each enabled when offered, on Android alone (the PC's
// runtimes never get them: its behaviour unchanged): XR_FB_display_refresh_rate (vr_xr_refresh_rate),
// XR_EXT_performance_settings (vr_xr_cpu_level, vr_xr_gpu_level), XR_FB_foveation with XR_FB_foveation_configuration
// and XR_FB_swapchain_update_state (vr_xr_foveation: the eye swapchains' fixed foveation). All in Khronos' headers
// (Meta's SDK has only its preview extensions besides). Every setting's 0 leaves the runtime's own.
struct QuestExtensions
{
    bool   refreshRate{false};
    bool   perfSettings{false};
    bool   foveation{false};  // (the three extensions together)
    za::U8 foveationParts{0}; // the three's bits, as offered (want)
    // Application SpaceWarp (XR_FB_space_warp, vr_xr_spacewarp): enabled when offered; usable once the system's
    // properties give its motion vector images' size (spaceWarpProperties).
    bool                                     spaceWarp{false};
    int                                      spaceWarpWidth{0};
    int                                      spaceWarpHeight{0};
    PFN_xrEnumerateDisplayRefreshRatesFB     enumerateRefreshRates{nullptr};
    PFN_xrRequestDisplayRefreshRateFB        requestRefreshRate{nullptr};
    PFN_xrPerfSettingsSetPerformanceLevelEXT setPerformanceLevel{nullptr};
    PFN_xrCreateFoveationProfileFB           createFoveationProfile{nullptr};
    PFN_xrDestroyFoveationProfileFB          destroyFoveationProfile{nullptr};
    PFN_xrUpdateSwapchainFB                  updateSwapchain{nullptr};
    // audit_questcpu: XR_KHR_android_thread_settings (vr_xr_thread_hints): the main thread's and the pool workers'
    // roles told to the runtime (xrSetAndroidApplicationThreadKHR, as PFN_xrVoidFunction: its type is Android's alone);
    // again for a new session or a remade pool. A role once given stays until the game restarts.
    bool               threadSettings{false};
    PFN_xrVoidFunction setThread{nullptr};
    float              hintsApplied{0.f};
    XrSession          hintsSession{XR_NULL_HANDLE};
    za::U32            hintsPool{0};
    void               applyThreadHints(XrSession session);
    // The values applied (apply: again when a cvar or an eye swapchain changes; -1: not yet).
    float       refreshApplied{-1.f};
    float       cpuApplied{-1.f};
    float       gpuApplied{-1.f};
    float       foveationApplied{-1.f};
    float       offsetApplied{0.f}; // vr_xr_foveation_offset's, with the level
    XrSwapchain foveated[2]{XR_NULL_HANDLE, XR_NULL_HANDLE};
    // C4p: vr_xr_foveation changed while the eye swapchains are in use: the runtime crashed in xrEndFrame after the
    // update (QUEST_OPTIMISATIONS.md 6v), so the backend makes new swapchains first and the level goes on them before their use.
    bool wantNewEyes{false};
    // questcrash: the eye swapchains last made were made foveation-capable (vr_xr_foveation over 0 then). Off makes
    // plain ones: the post-process path into capable (scaled-bin) images with no level crashed the runtime in
    // xrEndFrame (SIGSEGV 0x30 in libGLESv2_adreno), at once after High -> Off and on every start with Off saved.
    bool eyesCapable{false};
    // These eye swapchains carry a level over 0 (applied: the frame's own; vr_xr_foveation may have changed since).
    [[nodiscard]] bool foveates(XrSwapchain left, XrSwapchain right) const
    {
        return foveationApplied >= 1.f && left != XR_NULL_HANDLE && foveated[0] == left && foveated[1] == right;
    }

    // Requests `offered` when it is one of these (Android): appended to `enabled`. Off Android, nothing.
    void want(const char* offered, za::Vector<const char*>& enabled);
    // The functions, after xrCreateInstance (an extension without them is dropped).
    void bind(XrInstance instance);
    // The system's SpaceWarp properties (the motion vector images' recommended size; none: SpaceWarp dropped), and the
    // console's line saying whether the runtime supports it.
    void spaceWarpProperties(XrInstance instance, XrSystemId system);
    // The cvars' values, when they or the eye swapchains changed (a running session; every frame, cheap).
    void apply(XrSession session, const XrSwapchain (&eyes)[2]);
    // Chained into an eye swapchain's create info (XR_FB_foveation: its images foveation-capable, only while
    // vr_xr_foveation is over 0: eyesCapable); null: not.
    [[nodiscard]] const void* swapchainNext(XrSwapchainCreateInfoFoveationFB& storage);
    // The refresh rates offered and the levels, for the log (start).
    void log(XrSession session) const;
};

// An XrResult's name ("XR_ERROR_RUNTIME_UNAVAILABLE"), from the specification's list (openxr_reflection.h: no instance
// needed, as a failed xrCreateInstance has none for xrResultToString); else the runtime's xrResultToString (an
// extension's code), else "".
void resultText(XrInstance instance, XrResult result, char (&text)[XR_MAX_RESULT_STRING_SIZE]);

// Reads away the GL errors left pending (at most 16): the runtime's own GL calls check glGetError.
inline void drainGlErrors()
{
    for (int i = 0; i < 16 && glGetError() != GL_NO_ERROR; i++)
    {
    }
}

// A crash inside the runtime, caught where the game calls it (vr_xr_guard 1): 1.0.0 died in VDXR 1.1.0's
// xrEnumerateSwapchainImages, a null read (virtualdesktop-openxr.dll+0x9a668): its OpenGL path takes the swapchain's
// GL images as made once its D3D11 images are, and reads the first of none. The D3D11 images are fetched before the
// image structs' type is checked, so an earlier call that failed that check (an API layer's, enumerating the game's
// swapchain as D3D11 or Vulkan ones) leaves the swapchain in that state (archive/ROUND22.md, "VDXR swapchain crash").
// (includes10) The structured exception handler is vr_platform_win.cpp's (plat::guardedRun); elsewhere call() is
// just called (a crash inside the runtime is the crash handler's, vr_crash.cpp).
using Fault = plat::Fault;

template <typename Call>
XrResult guardedCall(Call& call, Fault& fault)
{
    struct Run
    {
        Call*    call;
        XrResult result;
    };
    Run run{&call, XR_ERROR_RUNTIME_FAILURE};
    if (!plat::guardedRun([](void* r) { static_cast<Run*>(r)->result = (*static_cast<Run*>(r)->call)(); }, &run, fault))
    {
        return XR_ERROR_RUNTIME_FAILURE;
    }
    return run.result;
}

// describeFault(fault, ...): plat::describeFault ("an access violation reading 0x0 in virtualdesktop-openxr.dll+0x9a668").
using plat::describeFault;

class OpenXrBackend final : public Backend
{
public:
    ~OpenXrBackend() override;

    [[nodiscard]] const char* name() const override;

    [[nodiscard]] const char* runtimeName() const override;

    // The runtime vr_xr_runtime chooses (vr_xr_runtime.hpp); with Auto, while one fails (no headset, not running), the
    // next: the loader unloads a runtime with its last instance and reads XR_RUNTIME_JSON again at the next.
    [[nodiscard]] bool start() override;

    [[nodiscard]] bool startRuntime();

    // The runtime crashed in this start, caught: said in the game too, with what the game does next.
    void sayCrashed(const char* next, bool layersTried) const;

    void stop() override;

    [[nodiscard]] bool beginFrame(TrackingState& tracking, FrameState& frame) override;

    [[nodiscard]] bool frameActive() const override;

    void eyeResolution(int& width, int& height) const override;

    [[nodiscard]] EyeSizes eyeSizes() const override;

    [[nodiscard]] const HiddenArea* hiddenArea(int eye) const override;

    [[nodiscard]] bool runtimeMenuOpen() const override;
    [[nodiscard]] bool userPresent() const override;

    [[nodiscard]] const char* systemName() const override;
    [[nodiscard]] const char* controllerProfile(int side) const override
    {
        return side >= 0 && side < 2 ? profileName[side] : "";
    }
    [[nodiscard]] EyeTracking eyeTracking() const override
    {
        return eyeGazeExtension ? EyeTracking::Ready
               : eyeGazeAsked   ? EyeTracking::NoTracker
               : eyeGazeOffered ? EyeTracking::NotAsked
                                : EyeTracking::NotOffered;
    }

    bool setEyeImageRect(int eye, int width, int height, int x = 0, int y = 0) override
    {
        eyeRects[eye]       = {width, height};
        eyeRectOrigins[eye] = width > 0 && height > 0 ? XrOffset2Di{x, y} : XrOffset2Di{0, 0};
        return true;
    }

    [[nodiscard]] qvk_image acquireEyeImage(int eye) override;
    [[nodiscard]] unsigned  eyeImagesSerial() const override
    {
        return eyeSwapchainsMade;
    }
    [[nodiscard]] bool eyeImagesFoveated() const override
    {
        return quest.foveates(swapchains[0].handle, arrayEyes ? swapchains[0].handle : swapchains[1].handle);
    }
    [[nodiscard]] int eyeImageLayers() const override
    {
        return arrayEyes ? 2 : 1;
    }

    void releaseEyeImage(int eye) override;

    // Application SpaceWarp (vr_backend_openxr_frame.cpp): the motion vector and depth swapchains made at the first use
    [[nodiscard]] bool spaceWarpOffered(int& width, int& height) const override
    {
        width  = quest.spaceWarpWidth;
        height = quest.spaceWarpHeight;
        return quest.spaceWarp && !spaceWarpFailed;
    }
    [[nodiscard]] SpaceWarpImages acquireSpaceWarpImages(int eye) override;
    void                          releaseSpaceWarpImages(int eye) override;
    void                          setSpaceWarpFrame(const SpaceWarpFrame& frame) override
    {
        spaceWarpFrame = frame;
    }

    [[nodiscard]] bool holdEyes() override;
    void               endFrame(bool rendered) override;

    [[nodiscard]] qvk_image acquirePanelImage(int width, int height) override;

    void releasePanelImage() override;

    [[nodiscard]] bool runtimePanel(Pose& pose, glm::vec2& size) const override;

private:
    // The panel: runtimePanelWidth wide, the canvas's shape, placed by placeRuntimePanel (vr_backend.hpp).
    [[nodiscard]] glm::vec2 panelSize() const;

    void placePanel();

    bool ensurePanelSwapchain(int width, int height);

    struct Swapchain
    {
        XrSwapchain                  handle{XR_NULL_HANDLE};
        za::I32                      width{0};
        za::I32                      height{0};
        za::Vector<SwapchainImageGl> images;
        qvk_image image{}; // stands for the one acquired, whichever it is (OpenGL's have no qvk_image)
    };
    static void forget(Swapchain& sc); // its record emptied (the swapchain destroyed, or kept by retireSwapchain)

    XrInstance  instance{XR_NULL_HANDLE};
    XrSystemId  systemId{XR_NULL_SYSTEM_ID};
    XrSession   session{XR_NULL_HANDLE};
    XrSpace     worldSpace{XR_NULL_HANDLE};
    XrSpace     viewSpace{XR_NULL_HANDLE};
    bool        formatLogged{false}; // the swapchain's format printed (createSwapchains: once)
    XrActionSet actionSet{XR_NULL_HANDLE};
    XrAction    gripPose{XR_NULL_HANDLE};
    XrAction    triggerAction{XR_NULL_HANDLE};
    XrAction    gripAction{XR_NULL_HANDLE};
    XrAction    primaryAction{XR_NULL_HANDLE};
    XrAction    secondaryAction{XR_NULL_HANDLE};
    XrAction    stickClickAction{XR_NULL_HANDLE};
    XrAction    menuAction{XR_NULL_HANDLE};
    XrAction    stickAction{XR_NULL_HANDLE};
    XrAction    triggerValueAction{XR_NULL_HANDLE};
    XrAction    gripValueAction{XR_NULL_HANDLE};
    XrAction    thumbTouchAction{XR_NULL_HANDLE};
    XrAction    triggerTouchAction{XR_NULL_HANDLE};
    XrAction    hapticAction{XR_NULL_HANDLE};
    XrPath      handPaths[2]{XR_NULL_PATH, XR_NULL_PATH}; // [0] left, [1] right
    XrSpace     handSpaces[2]{XR_NULL_HANDLE, XR_NULL_HANDLE};
    Swapchain   swapchains[2];
    XrExtent2Di eyeRects[2]{}; // setEyeImageRect: the part of each eye's image shown this frame (0 x 0: all of it)
    XrOffset2Di eyeRectOrigins[2]{}; // ... and its lower left corner (GL's origin, as the OpenGL (ES) bindings take it)
    Swapchain   panel;
    // SpaceWarp's (XR_FB_space_warp): each eye's motion vectors (RGBA16F) and depth, at the runtime's recommended size;
    // made at their first use, gone with the session. Failed: never again this session (the eyes keep their full rate).
    Swapchain          spaceWarpMotion[2];
    Swapchain          spaceWarpDepth[2];
    bool               spaceWarpFailed{false};
    bool               spaceWarpAcquired[2]{false, false};
    bool               spaceWarpReleased[2]{false, false}; // this frame's, both: the frame carries them
    SpaceWarpFrame     spaceWarpFrame;
    [[nodiscard]] bool ensureSpaceWarpSwapchains();
    za::I32            panelFailedWidth{
        0}; // the size its swapchain failed at in this session, or is being made at (ensurePanelSwapchain)
    za::I32 panelFailedHeight{0};
    // Swapchains replaced mid-session (the panel at a new size, the eyes' new images) are destroyed only after
    // retireFrames more frames ended without them (retireSwapchain, destroyRetired): the Quest's runtime, worn, still
    // composites the last frames that showed them, and destroying the loading panel's swapchain at once as the hub's
    // first frames came crashed it in xrEndFrame (SIGSEGV 0x30 in libGLESv2_adreno: hubcrash2).
    struct Retired
    {
        XrSwapchain handle{XR_NULL_HANDLE};
        int         frames{0}; // frames ended since it was retired
    };
    static constexpr int retiredMax   = 8;
    static constexpr int retireFrames = 4;
    Retired              retired[retiredMax];
    void                 retireSwapchain(Swapchain& sc);
    void destroyRetired(bool all); // after each frame (those retired long enough), or all of them (the session's end)
    za::I64 colorFormat{GL_RGBA8};
    bool    panelPending{false}; // an image was released for the frame being finished
    bool    panelShown{false};   // the panel was in the last submitted frame (keeps its place)
    double  panelLastShown{-10.0};
    XrPosef panelPose{{0.f, 0.f, 0.f, 1.f}, {0.f, 0.f, 0.f}};
    Pose    panelPlaced; // the same
    // Published together. A partial locate never replaces either eye.
    EyeView lastEyes[2]{};
    void    clearTrackingHistory()
    {
        lastEyes[0] = lastEyes[1] = {};
        lastHead = lastHands[0] = lastHands[1] = {};
        haveLastViews = holding = false;
    }
    Pose lastHead;     // the last valid head pose, which the panel is placed in front of
    Pose lastHands[2]; // each controller's last valid pose (by side), kept while its tracking is lost (keepLost)
    XrSessionState sessionState{XR_SESSION_STATE_UNKNOWN};
    // The session's last states as they came (sessionStates()), the oldest dropped; and why the session ended.
    static constexpr int stateTrailMax = 12;
    const char*          stateTrail[stateTrailMax]{}; // stateName()s, the instance's loss too (string literals)
    int                  stateTrailCount{0};
    char                 stateTrailText[stateTrailMax * 24]{};
    SessionEnd           endReason{SessionEnd::Lost};
    bool                 sessionRunning{false};
    bool                 swapIntervalChanged{false};
    bool                 frameBegun{false};
    // The session's first frames traced (traceFrame): frames left, and the one now (1 = the first).
    static constexpr int    tracedFrames = 10;
    int                     traceFramesLeft{0};
    bool                    firstProjection{true};
    int                     tracedFrame{0};
    XrFrameState            frameState{XR_TYPE_FRAME_STATE};
    XrView                  views[2]{{XR_TYPE_VIEW}, {XR_TYPE_VIEW}};
    bool                    fovLogged{false}; // the runtime's fields of view said (once: questvis)
    XrViewConfigurationView configViews[2]{{XR_TYPE_VIEW_CONFIGURATION_VIEW}, {XR_TYPE_VIEW_CONFIGURATION_VIEW}};
    bool                    visibilityMaskExtension{false}; // XR_KHR_visibility_mask enabled
    // XR_EXT_user_presence (vr_xr_user_presence; from PR #75, by Kasper Olesen): enabled when offered; the system's
    // sensor (supportsUserPresence); the headset off by the runtime's last XrEventDataUserPresenceChangedEXT (on until
    // one says otherwise, and again at each session start).
    bool userPresenceExtension{false};
    bool userPresenceSensor{false};
    bool userAbsent{false};
    int  absentHeld{0}; // the frames held while it was off (logged when it is back on)
    // Why the headset's sensor is ignored now (nullptr: it isn't): vr_xr_user_presence 0, vr_debug_head_pose 1, or an
    // automated run (-unattended, a timedemo, a scripted test's vr_fixed_frames 1) that nobody wears it for.
    [[nodiscard]] const char* presenceIgnored() const;
    // Eye tracking (vr_foveated_gaze): XR_EXT_eye_gaze_interaction offered, enabled (asked for, and the system has it),
    // its pose action and space (FrameState::gaze).
    bool               eyeGazeOffered{false};
    bool               eyeGazeAsked{false};
    bool               eyeGazeExtension{false};
    XrAction           gazeAction{XR_NULL_HANDLE};
    XrSpace            gazeSpace{XR_NULL_HANDLE};
    [[nodiscard]] Pose locateGaze(XrTime time) const;
    // The vendors' controller profiles (vr_xr_vendor_profiles), each enabled when the runtime offers its extension:
    // suggestBindings gives each its buttons, the menu button among them.
    enum VendorProfile
    {
        VendorPico,    // XR_BD_controller_interaction: Pico Neo 3, Pico 4
        VendorCosmos,  // HTC Vive Cosmos
        VendorFocus3,  // HTC Vive Focus 3 (and XR Elite)
        VendorHp,      // HP Reverb G2
        VendorOdyssey, // Samsung Odyssey (a WMR controller)
        VendorFrame,   // Valve Steam Frame (from PR #75, by Kasper Olesen)
        VendorCount
    };
    static constexpr const char* vendorExtensions[VendorCount] =
        {"XR_BD_controller_interaction",
         "XR_HTC_vive_cosmos_controller_interaction",
         "XR_HTC_vive_focus3_controller_interaction",
         "XR_EXT_hp_mixed_reality_controller",
         "XR_EXT_samsung_odyssey_controller",
         "XR_VALVE_frame_controller_interaction"};
    bool                     vendorProfile[VendorCount]{};
    char                     runtime[XR_MAX_RUNTIME_NAME_SIZE + 32]{}; // its name and version
    char                     system[XR_MAX_SYSTEM_NAME_SIZE]{};        // the headset's name (systemName)
    bool                     vdxr{false};                              // Virtual Desktop's own runtime (VDXR)
    bool                     debugUtils{false};                        // diagnostics mode: XR_EXT_debug_utils enabled
    XrDebugUtilsMessengerEXT messenger{XR_NULL_HANDLE};
    bool                     steamVrStarts{false}; // this attempt's SteamVR wasn't running: the game starts it
    mutable XrResult         lastCheck{XR_SUCCESS};
    unsigned                 startupFault{};
    bool                     runtimeAnswered{false}; // the loader loaded it: it listed its extensions (createInstance)
    bool                     layersSuspected{false}; // startRuntime failed as an API layer can make it (start)
    bool                     runtimeFaulted{false};  // it crashed inside a guarded call (guarded): this start fails
    char                     faultText[512]{};  // "xrEnumerateSwapchainImages: an access violation reading 0x0 in ..."
    char                     crashBase[1024]{}; // the crash report's VR line: the runtime, its version, the headset
    za::Vector<za::I64>      offeredFormats;    // xrEnumerateSwapchainFormats' (createSwapchain checks against it)
    za::U32                  maxImageWidth{0};  // the system's largest swapchain image (0: not known)
    za::U32                  maxImageHeight{0};
    #ifdef _WIN32
    void* glDC{nullptr}; // the game's GL context, as bound to the session (HDC, HGLRC)
    void* glRC{nullptr};
    #else
    xrgl::Binding glctx;               // the game's GLX or EGL context, as bound to the session
    bool          eglExtension{false}; // XR_MNDX_egl_enable enabled (the EGL binding possible)
    #endif
    QuestExtensions                  quest;                // the Quest's runtime extensions (Android)
    xrruntime::Attempt               currentAttempt;       // the runtime being started (start())
    float                            debugButtonsWas{0.f}; // vr_debug_buttons last frame
    PFN_xrGetVisibilityMaskKHR       getVisibilityMask{nullptr};
    HiddenArea                       hidden[2];
    bool                             hiddenStale[2]{true, true}; // to fetch (again) before the next frame
    XrCompositionLayerProjectionView lastViews[2]{};             // the last rendered frame's views (vr_xr_unfocused)
    bool                             haveLastViews{false};
    bool                             holding{false}; // this frame shows them again (FrameState::hold)

    // vr_xr_log_timing: each second's OpenXR calls (CPU ms), frames and display periods, a line in qvr_openxr.txt.
    enum Call
    {
        CallPoll,
        CallWait,
        CallBegin,
        CallSync,
        CallAcquire,
        CallWaitImage,
        CallRelease,
        CallEnd,
        CallCount
    };
    struct CallTime
    {
        double sum{0.0};
        double max{0.0};
        int    count{0};
    };
    struct Timing
    {
        CallTime calls[CallCount];
        CallTime period;           // between xrWaitFrame's returns
        double   since{-1.0};      // the second's start (Sys_DoubleTime)
        double   lastWaited{-1.0}; // the last xrWaitFrame's return
        XrTime   lastDisplay{0};   // its predictedDisplayTime
        int      frames{0};        // xrEndFrame calls
        int      rendered{0};      // with the eyes rendered
        int      held{0};          // with the last ones again (vr_xr_unfocused)
        int      empty{0};         // without a layer
        int      panels{0};        // with the runtime's panel (a quad layer)
        int      spaceWarped{0};   // with SpaceWarp's motion vectors and depth (XR_FB_space_warp)
        int      endedLate{0};     // finished by the next beginFrame (the screen not drawn: a load)
        int      noRender{0};      // shouldRender false
        int      missed{0};        // display periods skipped (predictedDisplayTime moved on by more than one)
        int      periodNs{0};      // predictedDisplayPeriod
    };
    Timing timing;

    double timeCall(Call call, double since);
    double frameWaitMs{0.0}; // this frame's xrWaitFrame (xrstall::frame)

    // check's, for xrWaitFrame and xrEndFrame: each failure timestamped in the log and Tracy, repeats folded.
    bool checkFrameCall(XrResult result, const char* what) const;

    // After xrWaitFrame: the frame period, the display periods missed, and once a second the log's line.
    void noteWaited();

    // XR_ERROR_SESSION_LOST or XR_ERROR_INSTANCE_LOST from xrPollEvent, xrWaitFrame, xrBeginFrame or xrEndFrame: the
    // headset or the runtime gone without its loss event first (a crashed compositor). True for those codes: the
    // session ends as for the events (beginFrame false, endReason Lost: flat); said once, in the log and the states.
    bool lostBy(XrResult result, const char* call);
    bool lostByResult{false}; // (xrEndFrame's ends the session at the next beginFrame)

    // A frame the runtime did not pace (no xrWaitFrame: the session IDLE, between STOPPING and READY, a failed wait):
    // held to about a display period after the last such frame, as xrWaitFrame holds one, so the loop does not spin
    // with the swap interval 0 (at host_maxfps, or unbounded with host_maxfps 0).
    void   paceUnwaited();
    double unwaitedLast{0.0}; // when the last such frame went on (Sys_DoubleTime)

    // A load must not wait on the frames a throttling runtime gives (C5c: an unworn or still headset gave 3 frames in
    // 36 s and e1m1's signon waited at 3/4: each signon step takes a host frame). While the client is not yet signed on
    // and the last xrWaitFrame blocked for throttleWaitMs or more, the host runs unwaited frames (paceUnwaited) between
    // waits, xrWaitFrame called again only throttleRetry seconds after the last one ended.
    [[nodiscard]] bool      loadThrottled() const;
    static constexpr double throttleWaitMs = 250.0;
    static constexpr double throttleRetry  = 0.5;
    double                  lastWaitEnd{0.0};   // when the last xrWaitFrame returned (Sys_DoubleTime)
    double                  lastWaitMs{0.0};    // how long it blocked
    int                     throttledFrames{0}; // unwaited host frames run so for a load (the log's count)

    // The local time, for the log (hh:mm:ss.mmm).
    [[nodiscard]] static const char* wallClock();

    [[nodiscard]] static const char* stateName(XrSessionState state);

    // A state (or the instance's loss) into the trail sessionStates() gives, the oldest dropped past stateTrailMax.
    void noteState(const char* name);

    [[nodiscard]] SessionEnd sessionEnd() const override;

    [[nodiscard]] const char* sessionStates() const override;

    // Reads an eye's hidden area (the triangles the lenses never show).
    void fetchHiddenArea(int eye);

    bool check(XrResult result, const char* what) const;

    // A line in the start's breadcrumbs before the call it names (the crash report's "Last GL steps", gl_startup.log
    // while the game starts), in qvr_openxr.txt, and in the crash report's VR line.
    void step(const char* format, ...);
    // The session's first tracedFrames frames: a step before each frame call ("frame 2: xrBeginFrame"), so a crash
    // inside the runtime's call says which call and which frame (GitHub #82: SteamVR's client crashed in the first
    // xrBeginFrame, or on its own thread by the fourth frame, and the report's last step was the panel's swapchain).
    void traceFrame(const char* call, const char* detail = "");

    // An OpenXR call under vr_xr_guard's handler: a crash inside the runtime is logged and returned as a failure, the
    // runtime marked as crashed (this start fails; the stop's destroy calls, guarded too, are all it gets after).
    template <typename Call>
    XrResult guarded(const char* what, Call&& call)
    {
        if (vr_xr_guard.value == 0.f)
        {
            return call();
        }
        Fault          fault;
        const XrResult result = guardedCall(call, fault);
        if (fault.code == 0)
        {
            return result;
        }
        char text[384];
        describeFault(fault, text, sizeof(text));
        q_snprintf(faultText, sizeof(faultText), "%s: %s", what, text);
        runtimeFaulted = true;
        startupFault   = static_cast<unsigned>(fault.code);
        xrruntime::warn("OpenXR: %s crashed inside %s: %s; caught (vr_xr_guard 1), this VR start fails\n",
                        runtime[0] ? runtime : "the runtime",
                        what,
                        text);
        VR_GLStep("OpenXR: %s crashed: %s (caught)", what, text);
        // The runtime may have left its own GL context current (VDXR switches to the game's around its GL calls).
    #ifdef _WIN32
        if (glRC && plat::glCurrentContext() != glRC)
        {
            const bool made = plat::glMakeCurrent(glDC, glRC);
            xrruntime::warn("OpenXR: the game's GL context made current again after the crash: %s\n",
                            made ? "done" : "FAILED");
        }
    #endif
        return XR_ERROR_RUNTIME_FAILURE;
    }

    // A swapchain of width x height images in colorFormat, validated against what the runtime offered (the format,
    // the size, the sample count), each request logged before the call; the images checked (a count, none zero).
    // (format: 0 colorFormat; SpaceWarp's give theirs)
    bool createSwapchain(Swapchain&            sc,
                         za::I32               width,
                         za::I32               height,
                         XrSwapchainUsageFlags usage,
                         const char*           what,
                         za::I64               format    = 0,
                         za::U32               arraySize = 1);

    [[nodiscard]] static const char* glFormatName(za::I64 format);

    // The swapchain's next image, acquired and waited for; 0 on failure.
    [[nodiscard]] qvk_image acquireImage(const Swapchain& sc);

    bool releaseImage(const Swapchain& sc);

    static void destroySpace(XrSpace& space);

    // Tracked hand -> physical side (0 left): HAND_MAIN is the right controller, left-handed too (vr_backend.hpp).
    [[nodiscard]] static int handSide(int hand);

    [[nodiscard]] static Pose toPose(const XrPosef& p, bool valid);

    // The controller pose the old (OpenVR) engine used, SteamVR's "raw" device pose, from
    // OpenXR's grip pose: the weapon offsets and gun angles were tuned for it. Per controller,
    // the grip pose is the raw pose moved by T(offset) * R(xyz degrees): SteamVR's
    // "openxr_grip" rendermodel components, as collected by xrizer
    // (src/input/profiles/*.rs, offset_grip_pose). Vive wands and unknown controllers: none.
    enum class Controller
    {
        Other,
        Touch,
        Index
    };
    Controller controller[2]{Controller::Other, Controller::Other}; // per side (0 left)

    // The profile the runtime plays each hand's controller as (xrGetCurrentInteractionProfile): its bindings in
    // suggestBindings are the buttons the game gets. Looked up when the session starts running and at each
    // XR_TYPE_EVENT_DATA_INTERACTION_PROFILE_CHANGED (and when vr_debug_buttons is turned on); a change is logged in
    // qvr_openxr.txt and the console, and named in the crash report's VR line. VDXR may report Index controllers for
    // Quest ones ("Emulate Index controllers").
    char       profileName[2][XR_MAX_PATH_LENGTH]{}; // per side (0 left); "" none yet
    bool       limitedWarned{false};                 // the limited-controls warning given (once a start)
    char       limitedNotice[320]{};                 // to centre-print once in a game (pollEvents)
    za::String layersNotice;                         // the same: VR started without the API layers (start)

    // Profiles suggestBindings has buttons for (the simple controller has only a trigger and a menu button).
    static constexpr const char* fullProfiles[] =
        {"/interaction_profiles/oculus/touch_controller",
         "/interaction_profiles/meta/touch_plus_controller",
         "/interaction_profiles/valve/index_controller",
         "/interaction_profiles/htc/vive_controller",
         "/interaction_profiles/microsoft/motion_controller",
         "/interaction_profiles/bytedance/pico_neo3_controller",
         "/interaction_profiles/bytedance/pico4_controller",
         "/interaction_profiles/htc/vive_cosmos_controller",
         "/interaction_profiles/htc/vive_focus3_controller",
         "/interaction_profiles/hp/mixed_reality_controller",
         "/interaction_profiles/samsung/odyssey_controller",
         "/interaction_profiles/valve/frame_controller_valve"};

    [[nodiscard]] static const char* shortProfile(const char* name);

    // The crash report's VR line: the runtime and headset, the controllers' profiles once known, and the last step.
    void setCrashVr(const char* lastStep);

    void updateControllers();

    [[nodiscard]] Pose toLegacyPose(const Pose& grip, int side) const;

    [[nodiscard]] Pose locate(XrSpace space, XrTime time) const;

    // What a runtime that failed to start leaves behind (stop() destroys its handles).
    void resetRuntimeState();

    bool createInstance();

    bool createSystem();

    // Before a call in which the runtime makes GL calls of its own (xrCreateSwapchain, xrEnumerateSwapchainImages; the
    // session's binding, createSession): the game's context current on this thread, the very one bound to the session,
    // its DC still its window's. Logged with both handles; made current again when it isn't; false (the call not made,
    // the start fails) when that fails or the window is gone. (1.0.1: two runtimes, VDXR and SteamVR, died in the first
    // swapchain on one player's PC: a runtime's GL calls without the game's context read null function pointers.)
    #ifndef _WIN32
    // Linux: the same with GLX (the context and its drawable, the window's) or EGL (the context and its surfaces).
    bool contextReady(const char* what);

    // What the GL driver offers a runtime that shares its Vulkan images with the game (Monado's GL client:
    // GL_EXT_memory_object_fd and GL_EXT_semaphore_fd), logged before the session.
    void logGlInterop();
    #else
    bool contextReady(const char* what);

    // What the GL driver offers a runtime that shares its D3D11 images with the game, logged before the session: VDXR
    // imports them with GL_EXT_memory_object_win32 (glCreateMemoryObjectsEXT, glImportMemoryWin32HandleEXT,
    // glTextureStorageMem2DEXT: seen in its 1.1.0 code), others with WGL_NV_DX_interop2.
    void logGlInterop();
    #endif

    bool createSession();

    bool createSpaces();

    [[nodiscard]] XrPath path(const char* s) const;

    [[nodiscard]] XrAction makeAction(XrActionType type, const char* name, const char* localized, bool perHand);

    struct Binding
    {
        XrAction*   action;
        const char* path;
    };

    [[nodiscard]] XrResult suggestList(XrPath profile, const za::Vector<XrActionSuggestedBinding>& list) const;

    // One profile's bindings (1.0.1, archive/ROUND22.md "Controls as if another controller"). A runtime turns a whole suggestion
    // down for a single path it lacks (XR_ERROR_PATH_UNSUPPORTED), and then plays the controllers as another profile the
    // game bound (Touch as a simple controller: no grips, no A/B). So when the whole is turned down, the bindings are
    // added again one at a time (the grip pose first), each one the runtime turns down dropped and named (qvr_openxr.txt
    // and the console), the rest kept: one bad path costs that path, never the profile. None taken: the runtime does not
    // have the profile at all (another vendor's, an extension's), which is expected and said in qvr_openxr.txt only.
    bool suggest(const char* profile, za::InitializerList<Binding> bindings);

    // The actions are the controllers' physical controls; the game assigns them through key
    // bindings. Controllers without some control (Vive wands, WMR) map the closest one.
    void suggestBindings();

    bool createActions();

    [[nodiscard]] bool boolState(XrAction action, XrPath subaction) const;

    [[nodiscard]] float floatState(XrAction action, XrPath subaction) const;

    [[nodiscard]] glm::vec2 vec2State(XrAction action, XrPath subaction) const;

    void readInput(InputState& in) const;

public:
    void haptic(int hand, float seconds, float frequency, float amplitude) override;

private:
    bool createSwapchains();

    // The eyes' swapchains, at the recommended size for the whole session: vr_render_scale changes
    // the size the eyes are rendered at, resampled into these (vr_stereo.cpp). Not recreated at
    // another size: SteamVR's OpenGL path keeps copying into textures of the first eye images'
    // size, so larger new images were shown cropped (a corner, magnified: a stretched, wrong
    // projection) and smaller ones not at all (a GL_INVALID_VALUE copy).
    // vr_xr_eye_scale: smaller than recommended (each side; within 64 and the largest), at the start only.
    bool     createEyeSwapchains();
    unsigned eyeSwapchainsMade{0}; // eyeImagesSerial: counts createEyeSwapchains' calls
    // questopt6e: both eyes in swapchains[0], two-layer images (swapchains[1] none); the image
    // acquired once a frame (arrayHeld, arrayImage) and released with the right eye's (or at endFrame).
    bool                      arrayEyes{false};
    bool                      arrayHeld{false};
    qvk_image                 arrayImage{};
    [[nodiscard]] static bool arrayEyesWanted();
    float eyeScaleMade{1.f}; // the vr_xr_eye_scale the eye swapchains were made at (the Quest's: new ones when it changes)

    void beginSession();

    double nextProfileCheck{0.0}; // pollEvents: a hand without a profile looked up again every 2 s (an event missed)

    // Each frame: the hands' profiles if a runtime has not said (a hand with none, every 2 s); the limited-controls
    // warning centre-printed once a game is on (updateControllers).
    void checkControllers();

    // Returns false if the session is lost or the application should exit VR.
    bool pollEvents();
};

} // namespace qvr::oxr

#endif // QVR_HAVE_OPENXR
