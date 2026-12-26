// vr_backend_openxr.cpp -- OpenXR runtime backend (OpenGL, Windows).
//
// Session lifecycle, stage reference space, the controllers' actions (poses, buttons, sticks,
// haptics), one swapchain per eye and one for the 2D panel, and the wait/begin/locate/end frame
// loop. Linux binds GLX or EGL; Android (the Quest) OpenGL ES (XR_KHR_opengl_es_enable, the loader's Android init;
// its runtime's extensions: vr_backend_openxr_quest.cpp). The graphics binding (XR_KHR_opengl_enable, WGL, GL
// swapchain formats and images) is
// the renderer-bound part: a Vulkan engine binds with XR_KHR_vulkan_enable2 instead
// (docs/vr-port/PORTING.md).

#include <stdarg.h>
#include <stdint.h>
#include "q_stdinc.h"
#include "sys.h"
#include "strl_fn.h"
#include "common.h"
#include "cvar.h"
#include "console.h"
#include "SDL_video.h"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Vocabulary/UniquePtr.hpp"
#include "vr_backend.hpp"
#include "vr_input.hpp"
#include "vr_profile.h"
#include "vr_xr_runtime.hpp"
#include "vr_startmode.hpp"
#include "tunables/vr_tunables_misc_x.hpp"
#include "vr_xr_stall.hpp"
#ifdef _WIN32
    // (includes10) The Win32 binding (XrGraphicsBindingOpenGLWin32KHR) is this TU's alone: <windows.h> and
    // XR_USE_PLATFORM_WIN32 before the backend's header (which includes openxr_platform.h without them).
    #include "q_windows.h"
    #include <unknwn.h> // IUnknown, which openxr_platform.h needs and lean Windows headers omit
    #define XR_USE_PLATFORM_WIN32
#else
    #include <pthread.h> // pthread_self (the GL-context log line)
    #include <time.h>    // clock_gettime, localtime_r, tm (wallClock)
#endif
#include "vr_backend_openxr_internal.hpp"
#include "cvars/vr_cvars_debug.hpp"
#include "cvars/vr_cvars_misc_d.hpp"
#include "cvars/vr_cvars_misc_f.hpp"
#include "cvars/vr_cvars_misc_h.hpp"
#include "cvars/vr_cvars_xr.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strlen.hpp"
#include "Zancle/Base/Strncmp.hpp"
#include "Zancle/Base/Strstr.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/String/String.hpp"
#include "vr_api_runtime.h"
#include "vr_api_fs.h"
#include "vr_profile.hpp"

#ifdef QVR_HAVE_OPENXR

    #include <openxr/openxr_reflection.h>

namespace qvr::oxr
{
namespace
{

// The debug messenger (any thread; every run, vr_diagnostics_xr): the message to the run's openxr_debug.log
// (vr_runlogs.cpp, rate-limited).
XRAPI_ATTR XrBool32 XRAPI_CALL debugMessage(XrDebugUtilsMessageSeverityFlagsEXT severity,
                                            XrDebugUtilsMessageTypeFlagsEXT,
                                            const XrDebugUtilsMessengerCallbackDataEXT* data,
                                            void*)
{
    const char* level = (severity & XR_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT)     ? "error"
                        : (severity & XR_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT) ? "warning"
                        : (severity & XR_DEBUG_UTILS_MESSAGE_SEVERITY_INFO_BIT_EXT)
                            ? "info"
                            : "verbose";
    VR_DiagnosticsXr(level, data ? data->messageId : nullptr, data ? data->functionName : nullptr, data ? data->message : nullptr);
    return XR_FALSE;
}

    #ifdef __ANDROID__
// Android: the loader's init (XR_KHR_loader_init_android, before any other OpenXR call: it finds the runtime through
// the system's broker) and the instance's Android info (XR_KHR_android_create_instance) take the JavaVM and the
// activity: SDL's, the activity held as a global reference for the process's life. Once a process.
struct AndroidLoader
{
    bool    tried{false};
    bool    ready{false};
    JavaVM* vm{nullptr};
    jobject activity{nullptr};
};
AndroidLoader androidLoader;

bool initAndroidLoader()
{
    if (androidLoader.tried)
    {
        return androidLoader.ready;
    }
    androidLoader.tried    = true;
    JNIEnv* const env      = static_cast<JNIEnv*>(SDL_AndroidGetJNIEnv());
    const jobject activity = env ? static_cast<jobject>(SDL_AndroidGetActivity()) : nullptr;
    if (!env || !activity || env->GetJavaVM(&androidLoader.vm) != JNI_OK || !androidLoader.vm)
    {
        xrruntime::warn("OpenXR: no JavaVM or activity from SDL (env %p, activity %p): the loader not initialised\n",
                        static_cast<void*>(env),
                        static_cast<void*>(activity));
        return false;
    }
    androidLoader.activity = env->NewGlobalRef(activity);
    env->DeleteLocalRef(activity);
    PFN_xrInitializeLoaderKHR initialize = nullptr;
    xrGetInstanceProcAddr(XR_NULL_HANDLE, "xrInitializeLoaderKHR", reinterpret_cast<PFN_xrVoidFunction*>(&initialize));
    XrLoaderInitInfoAndroidKHR info{XR_TYPE_LOADER_INIT_INFO_ANDROID_KHR};
    info.applicationVM      = androidLoader.vm;
    info.applicationContext = androidLoader.activity;
    const XrResult result   = initialize ? initialize(reinterpret_cast<const XrLoaderInitInfoBaseHeaderKHR*>(&info))
                                         : XR_ERROR_FUNCTION_UNSUPPORTED;
    xrruntime::logLine(va("OpenXR: xrInitializeLoaderKHR (JavaVM %p, activity %p): %d\n",
                          static_cast<void*>(androidLoader.vm),
                          static_cast<void*>(androidLoader.activity),
                          static_cast<int>(result)));
    androidLoader.ready = XR_SUCCEEDED(result);
    if (!androidLoader.ready)
    {
        xrruntime::warn("OpenXR: xrInitializeLoaderKHR failed (%d): no OpenXR on this device\n", static_cast<int>(result));
    }
    return androidLoader.ready;
}
    #endif

} // namespace

void resultText(XrInstance instance, XrResult result, char (&text)[XR_MAX_RESULT_STRING_SIZE])
{
    text[0] = '\0';
    switch (result)
    {
    #define QVR_XR_RESULT_NAME(name, value)       \
        case name:                                \
            q_strlcpy(text, #name, sizeof(text)); \
            return;
        XR_LIST_ENUM_XrResult(QVR_XR_RESULT_NAME)
    #undef QVR_XR_RESULT_NAME
            default : break;
    }
    if (instance != XR_NULL_HANDLE)
    {
        xrResultToString(instance, result, text);
    }
}


OpenXrBackend::~OpenXrBackend()
{
    stop();
}

const char* OpenXrBackend::name() const
{
    return "openxr";
}

const char* OpenXrBackend::runtimeName() const
{
    return runtime[0] ? runtime : "openxr";
}

void OpenXrBackend::sayCrashed(const char* next, bool layersTried) const
{
    const char* const who = runtime[0] ? runtime : currentAttempt.label.cStr();
    // (What to change; the log has the layers and overlays.)
    Con_Printf("\x02VR: %s crashed (%s): the game caught it and %s.\n", who, faultText, next);
    if (!layersTried)
    {
        Con_Printf(
            "VR: %svr_xr_api_layers 0 turns off the OpenXR API layers installed (overlays, toolkits); "
            "qvr_openxr.txt has the details\n",
            vdxr ? "set Virtual Desktop's OpenXR runtime to SteamVR (the Streamer's settings), or " : "");
    }
    VR_LogsIncident(va("%s crashed (%s), caught", who, faultText));
}

bool OpenXrBackend::start()
{
    layersNotice.clear();
    xrruntime::beginLog();
    xrruntime::loaderDebug();
    const xrruntime::Plan plan = xrruntime::plan();
    xrruntime::note("OpenXR runtime choice: %s\n", plan.summary.cStr());
    for (za::SizeT i = 0; i < plan.attempts.size(); i++)
    {
        const xrruntime::Attempt& attempt = plan.attempts[i];
        if (i > 0 && !plan.fallback)
        {
            break;
        }
        xrruntime::use(plan, attempt);
        if (xrruntime::simulatedFailure(attempt))
        {
            xrruntime::warn("OpenXR: %s failed (simulated: vr_xr_test_fail, or no manifest in the test environment)\n",
                            attempt.label.cStr());
            if (!attempt.manifest.empty())
                xrruntime::reportFailure(attempt, "Test", "Simulated runtime failure.", "Disable vr_xr_test_fail and retry.", 0, 0);
            continue;
        }
        currentAttempt = attempt;
        q_snprintf(crashBase, sizeof(crashBase), "OpenXR, starting %s", attempt.label.cStr());
        VR_SetCrashVr(crashBase);
        // SteamVR not running: loading its runtime starts it, and a headset takes a while to come up (createSystem
        // waits; the panel now: the load itself takes seconds).
        steamVrStarts = xrruntime::isSteamVR(attempt) && !xrruntime::steamVrProcesses().server;
        if (steamVrStarts)
        {
            xrruntime::note("OpenXR: SteamVR isn't running: the game starts it\n");
            (void)startmode::waitForSteamVr(0.0, vr_xr_steamvr_cold.value, false);
        }
        bool started     = startRuntime();
        bool layersTried = false; // (without the API layers too: once a runtime)
        if (!started && layersSuspected)
        {
            // An API layer (an overlay's, a toolkit's) sits between the game and the runtime and can break either: the
            // same runtime once more without them, this start only. A missing headset is not a layer's doing.
            const xrruntime::LayersOn on = xrruntime::layersOn();
            if (!on.fixed.empty())
            {
                xrruntime::warn("OpenXR: API layers the game can't turn off (no switch in their manifests): %s\n",
                                xrruntime::namesOf(on.fixed).cStr());
            }
            if (!on.switchable.empty())
            {
                const za::String names = xrruntime::namesOf(on.switchable);
                const bool       one   = on.switchable.size() == 1;
                layersTried            = true;
                if (runtimeFaulted)
                {
                    sayCrashed("tries it again without the API layers", true);
                }
                xrruntime::warn("OpenXR: %s failed to start: once more without the API layers (%s)\n",
                                attempt.label.cStr(),
                                names.cStr());
                stop();
                resetRuntimeState();
                xrruntime::use(plan, attempt, true);
                q_snprintf(crashBase, sizeof(crashBase), "OpenXR, starting %s without API layers", attempt.label.cStr());
                VR_SetCrashVr(crashBase);
                started = startRuntime();
                if (started)
                {
                    const char* const what = one ? "layer" : "layers";
                    const char* const why  = one ? "it stopped VR" : "one of them stopped it";
                    xrruntime::warn("VR started without the add-on %s %s: %s\n", what, names.cStr(), why);
                    xrruntime::note(
                        "VR: to start without API layers every time: Advanced Settings > Debug > Profiling and Memory > "
                        "OpenXR API Layers off\n");
                    layersNotice = va("VR started without the add-on %s\n", what);
                    layersNotice += xrruntime::namesOf(on.switchable, "\n");
                    layersNotice += va("\n%s.", why);
                }
                else
                {
                    xrruntime::warn("OpenXR: %s failed without the API layers too\n", attempt.label.cStr());
                }
            }
        }
        if (started)
        {
            xrruntime::setOutcome(plan, static_cast<int>(i));
            step("started");
            return true;
        }
        xrruntime::warn("OpenXR: %s failed to start\n", attempt.label.cStr());
        if (runtimeFaulted)
        {
            sayCrashed(i + 1 < plan.attempts.size() && plan.fallback ? "tries the next runtime" : "plays flat", layersTried);
        }
        stop(); // (all of it: the next runtime starts from nothing)
        resetRuntimeState();
        if (startmode::waitStopped())
        {
            break; // (the player chose the flat screen)
        }
    }
    xrruntime::setOutcome(plan, -1);
    return false;
}

bool OpenXrBackend::startRuntime()
{
    layersSuspected = false;
    // Each a step of the start-up trace (vr_startlog.cpp): a runtime that hangs in one shows which.
    const auto traced = [this](const char* what, bool (OpenXrBackend::*create)(), const char* reason)
    {
        VR_StepBegin(va("OpenXR: %s", what));
        lastCheck     = XR_SUCCESS;
        startupFault  = 0;
        const bool ok = (this->*create)();
        VR_StepEnd();
        if (ok)
            return true;
        const bool noContext = lastCheck == XR_SUCCESS && create == &OpenXrBackend::createSession; // (the game's own)
        // (XR_ERROR_RUNTIME_UNAVAILABLE from a runtime that never answered: none is there. From one that did, a layer
        // can have made it.)
        const bool noRuntime = lastCheck == XR_ERROR_RUNTIME_UNAVAILABLE && !runtimeAnswered;
        const bool noHeadset = lastCheck == XR_ERROR_FORM_FACTOR_UNAVAILABLE;
        layersSuspected      = runtimeFaulted || (!noContext && !noRuntime && !noHeadset);
        const char* advice   = "Run Diagnostics for the full log.";
        if (runtimeFaulted)
        {
            reason = "The VR runtime crashed.";
            advice = "Disable OpenXR overlays and retry.";
        }
        else if (noContext)
        {
            reason = "OpenGL context unavailable.";
            advice = "Check GPU drivers and VR runtime.";
        }
        else
            switch (lastCheck)
            {
                case XR_ERROR_FORM_FACTOR_UNAVAILABLE:
                    reason = (xrruntime::isSteamVR(currentAttempt) || ZA_STRSTR(runtime, "SteamVR"))
                                 ? "SteamVR found no headset."
                                 : "Headset unavailable.";
                    advice = (vdxr || currentAttempt.label == "Virtual Desktop (VDXR)")
                                 ? "Connect your headset in Virtual Desktop."
                                 : "Wake and connect your headset.";
                    break;
                case XR_ERROR_RUNTIME_UNAVAILABLE:
                    reason = "OpenXR runtime unavailable.";
                    advice = "Start your VR app or change runtime.";
                    break;
                case XR_ERROR_GRAPHICS_DEVICE_INVALID:
                    reason = "VR rejected the graphics device.";
                    advice = "Check GPU selection and drivers.";
                    break;
                case XR_ERROR_API_LAYER_NOT_PRESENT:
                    reason = "An OpenXR API layer is missing.";
                    advice = "Check installed OpenXR layers.";
                    break;
                case XR_ERROR_EXTENSION_NOT_PRESENT:
                    reason = "Required OpenXR extension missing.";
                    advice = "Update or switch your VR runtime.";
                    break;
                case XR_ERROR_API_VERSION_UNSUPPORTED:
                    reason = "OpenXR version unsupported.";
                    advice = "Update or switch your VR runtime.";
                    break;
                case XR_ERROR_SESSION_LOST:
                    reason = "VR session lost during startup.";
                    advice = "Restart your VR app and retry.";
                    break;
                case XR_ERROR_INSTANCE_LOST:
                    reason = "Connection to VR runtime lost.";
                    advice = "Restart your VR app and retry.";
                    break;
                case XR_ERROR_LIMIT_REACHED:
                    reason = "VR runtime limit reached.";
                    advice = "Close other VR apps and retry.";
                    break;
                case XR_ERROR_FORM_FACTOR_UNSUPPORTED:
                    reason = "Runtime does not support a headset.";
                    advice = "Choose a different OpenXR runtime.";
                    break;
                case XR_ERROR_SWAPCHAIN_FORMAT_UNSUPPORTED:
                    reason = "VR image format unsupported.";
                    advice = "Check GPU drivers and VR runtime.";
                    break;
                default:
                    break;
            }
        xrruntime::reportFailure(currentAttempt, what, reason, advice, static_cast<int>(lastCheck), startupFault);
        return false;
    };
    if (!(traced("instance", &OpenXrBackend::createInstance, "OpenXR initialization failed.") &&
          traced("system", &OpenXrBackend::createSystem, "VR system setup failed.") &&
          traced("session", &OpenXrBackend::createSession, "VR session setup failed.") &&
          traced("spaces", &OpenXrBackend::createSpaces, "VR tracking space setup failed.") &&
          traced("actions", &OpenXrBackend::createActions, "VR controller setup failed.") &&
          traced("swapchains", &OpenXrBackend::createSwapchains, "VR eye image setup failed.")))
        return false;
    // (The body tracker: made once the session has the focus, bodytrack::xr::frame in the frame loop.)

    // The runtime paces frames (xrWaitFrame): the desktop mirror must not wait for vsync.
    SDL_GL_SetSwapInterval(0);
    swapIntervalChanged = true;
    return true;
}

void OpenXrBackend::stop()
{
    if (instance != XR_NULL_HANDLE)
    {
        xrruntime::keepGraphicsModules();
        xrruntime::logLine(va("stopping %s\n", runtime[0] ? runtime : "the runtime"));
    }
    if (frameBegun)
    {
        endFrame(false);
    }

    for (Swapchain* sc :
         {&swapchains[0], &swapchains[1], &panel, &spaceWarpMotion[0], &spaceWarpMotion[1], &spaceWarpDepth[0], &spaceWarpDepth[1]})
    {
        if (sc->handle != XR_NULL_HANDLE)
        {
            const XrSwapchain handle = sc->handle;
            guarded("xrDestroySwapchain", [handle] { return xrDestroySwapchain(handle); });
            *sc = Swapchain{};
        }
    }
    destroyRetired(true); // (before the session they belong to)
    panelPending = panelShown = false;
    clearTrackingHistory();
    spaceWarpFailed         = false;
    spaceWarpAcquired[0] = spaceWarpAcquired[1] = spaceWarpReleased[0] = spaceWarpReleased[1] = false;
    timing                                                                                    = Timing{};
    for (int eye = 0; eye < 2; eye++)
    {
        hidden[eye]      = HiddenArea{};
        hiddenStale[eye] = true;
    }
    getVisibilityMask = nullptr;

    destroySpace(gazeSpace);
    gazeAction = XR_NULL_HANDLE; // (destroyed with the action set)
    bodytrack::xr::destroy();
    for (XrSpace& space : handSpaces)
    {
        destroySpace(space);
    }
    destroySpace(viewSpace);
    destroySpace(worldSpace);

    if (messenger != XR_NULL_HANDLE)
    {
        PFN_xrDestroyDebugUtilsMessengerEXT destroy = nullptr;
        xrGetInstanceProcAddr(instance, "xrDestroyDebugUtilsMessengerEXT", reinterpret_cast<PFN_xrVoidFunction*>(&destroy));
        if (destroy)
        {
            destroy(messenger);
        }
        messenger = XR_NULL_HANDLE;
    }

    if (actionSet != XR_NULL_HANDLE)
    {
        xrDestroyActionSet(actionSet);
        actionSet = XR_NULL_HANDLE;
    }

    if (session != XR_NULL_HANDLE)
    {
        const XrSession handle = session;
        guarded("xrDestroySession", [handle] { return xrDestroySession(handle); });
        session = XR_NULL_HANDLE;
    }

    if (instance != XR_NULL_HANDLE)
    {
        const XrInstance handle = instance;
        guarded("xrDestroyInstance", [handle] { return xrDestroyInstance(handle); });
        instance = XR_NULL_HANDLE;
        q_snprintf(crashBase, sizeof(crashBase), "OpenXR stopped (%s)", runtime[0] ? runtime : "no runtime");
        VR_SetCrashVr(crashBase);
    }

    if (sessionRunning || swapIntervalChanged)
    {
        SDL_GL_SetSwapInterval(Cvar_VariableValue("vid_vsync") != 0.f ? 1 : 0);
    }
    sessionRunning = false;
}

const char* OpenXrBackend::wallClock()
{
    #ifdef _WIN32
    SYSTEMTIME t;
    GetLocalTime(&t);
    return va("%02d:%02d:%02d.%03d", t.wHour, t.wMinute, t.wSecond, t.wMilliseconds);
    #else
    timespec ts{};
    clock_gettime(CLOCK_REALTIME, &ts);
    tm local{};
    localtime_r(&ts.tv_sec, &local);
    return va("%02d:%02d:%02d.%03ld", local.tm_hour, local.tm_min, local.tm_sec, ts.tv_nsec / 1000000);
    #endif
}

const char* OpenXrBackend::stateName(XrSessionState state)
{
    switch (state)
    {
        case XR_SESSION_STATE_IDLE:
            return "IDLE";
        case XR_SESSION_STATE_READY:
            return "READY";
        case XR_SESSION_STATE_SYNCHRONIZED:
            return "SYNCHRONIZED";
        case XR_SESSION_STATE_VISIBLE:
            return "VISIBLE";
        case XR_SESSION_STATE_FOCUSED:
            return "FOCUSED";
        case XR_SESSION_STATE_STOPPING:
            return "STOPPING";
        case XR_SESSION_STATE_LOSS_PENDING:
            return "LOSS_PENDING";
        case XR_SESSION_STATE_EXITING:
            return "EXITING";
        default:
            return "UNKNOWN";
    }
}

void OpenXrBackend::noteState(const char* name)
{
    if (stateTrailCount == stateTrailMax)
    {
        for (int i = 1; i < stateTrailMax; i++)
        {
            stateTrail[i - 1] = stateTrail[i];
        }
        stateTrailCount--;
    }
    stateTrail[stateTrailCount++] = name;
    stateTrailText[0]             = '\0';
    for (int i = 0; i < stateTrailCount; i++)
    {
        q_strlcat(stateTrailText, i ? " > " : "", sizeof(stateTrailText));
        q_strlcat(stateTrailText, stateTrail[i], sizeof(stateTrailText));
    }
}

OpenXrBackend::SessionEnd OpenXrBackend::sessionEnd() const
{
    return endReason;
}

const char* OpenXrBackend::sessionStates() const
{
    return stateTrailText;
}

bool OpenXrBackend::check(XrResult result, const char* what) const
{
    if (XR_SUCCEEDED(result))
    {
        return true;
    }

    lastCheck                            = result;
    char text[XR_MAX_RESULT_STRING_SIZE] = "";
    resultText(instance, result, text);
    xrruntime::warn("OpenXR: %s failed: %s (%d)\n", what, text, static_cast<int>(result));
    return false;
}

void OpenXrBackend::step(const char* format, ...)
{
    char    text[512];
    va_list args;
    va_start(args, format);
    q_vsnprintf(text, sizeof(text), format, args);
    va_end(args);
    VR_GLStep("OpenXR: %s", text);
    VR_DiagnosticsNote(va("step: %s\n", text));
    xrruntime::logLine(va("%s OpenXR: %s\n", wallClock(), text));
    setCrashVr(text);
}

void OpenXrBackend::traceFrame(const char* call, const char* detail)
{
    if (traceFramesLeft > 0)
    {
        step("frame %d: %s%s", tracedFrame, call, detail);
    }
}

void OpenXrBackend::destroySpace(XrSpace& space)
{
    if (space != XR_NULL_HANDLE)
    {
        xrDestroySpace(space);
        space = XR_NULL_HANDLE;
    }
}

void OpenXrBackend::setCrashVr(const char* lastStep)
{
    char controllers[2 * XR_MAX_PATH_LENGTH + 32] = "";
    if (profileName[0][0] || profileName[1][0])
    {
        q_snprintf(controllers,
                   sizeof(controllers),
                   "; controllers %s / %s",
                   profileName[0][0] ? shortProfile(profileName[0]) : "none",
                   profileName[1][0] ? shortProfile(profileName[1]) : "none");
    }
    VR_SetCrashVr(lastStep ? va("%s%s; last OpenXR step: %s", crashBase, controllers, lastStep)
                           : va("%s%s", crashBase, controllers));
}

void OpenXrBackend::resetRuntimeState()
{
    systemId          = XR_NULL_SYSTEM_ID;
    sessionState      = XR_SESSION_STATE_UNKNOWN;
    stateTrailCount   = 0;
    stateTrailText[0] = '\0';
    endReason         = SessionEnd::Lost;
    lostByResult      = false;
    panelFailedWidth = panelFailedHeight = 0;
    visibilityMaskExtension              = false;
    userPresenceExtension = userPresenceSensor = userAbsent = false;
    eyeGazeOffered                                          = false;
    eyeGazeAsked                                            = false;
    eyeGazeExtension                                        = false;
    #ifndef _WIN32
    eglExtension = false;
    #endif
    quest = QuestExtensions{};
    for (bool& v : vendorProfile)
    {
        v = false;
    }
    runtime[0]     = '\0';
    vdxr           = false;
    runtimeFaulted = false;
    debugUtils     = false;
    faultText[0]   = '\0';
    offeredFormats.clear();
    maxImageWidth = maxImageHeight = 0;
}

bool OpenXrBackend::createInstance()
{
    #ifdef __ANDROID__
    // Android: the loader initialised first; OpenGL ES and the instance's Android info (the activity).
    if (!initAndroidLoader())
    {
        return false;
    }
    za::Vector<const char*> extensions{XR_KHR_OPENGL_ES_ENABLE_EXTENSION_NAME, XR_KHR_ANDROID_CREATE_INSTANCE_EXTENSION_NAME};
    XrInstanceCreateInfoAndroidKHR androidInfo{XR_TYPE_INSTANCE_CREATE_INFO_ANDROID_KHR};
    androidInfo.applicationVM       = androidLoader.vm;
    androidInfo.applicationActivity = androidLoader.activity;
    const void* const platformNext  = &androidInfo;
    #else
    za::Vector<const char*> extensions{XR_KHR_OPENGL_ENABLE_EXTENSION_NAME};
    const void* const       platformNext = nullptr;
    #endif
    bodytrack::xr::reset();
    za::U32 available = 0;
    // (The loader loads the runtime here first: its messages, and the runtime's, caught for the log on Linux.)
    xrruntime::captureLoaderOutput("xrEnumerateInstanceExtensionProperties");
    const XrResult enumerated = xrEnumerateInstanceExtensionProperties(nullptr, 0, &available, nullptr);
    xrruntime::endLoaderOutput("xrEnumerateInstanceExtensionProperties", false); // (xrCreateInstance's say it again)
    if (XR_FAILED(enumerated))
    {
        char text[XR_MAX_RESULT_STRING_SIZE] = "";
        resultText(XR_NULL_HANDLE, enumerated, text);
        xrruntime::logLine(
            va("OpenXR: xrEnumerateInstanceExtensionProperties failed: %s (%d): the loader couldn't load "
               "the runtime, or the runtime offers nothing\n",
               text,
               static_cast<int>(enumerated)));
        available = 0;
    }
    runtimeAnswered = available > 0; // (the loader reads the layers' extensions from their manifests: no layer runs yet)
    za::Vector<XrExtensionProperties> extensionList(available, XrExtensionProperties{XR_TYPE_EXTENSION_PROPERTIES});
    if (available)
    {
        xrEnumerateInstanceExtensionProperties(nullptr, available, &available, extensionList.data());
    }
    za::String offered;
    for (const XrExtensionProperties& p : extensionList)
    {
        offered += offered.empty() ? "" : " ";
        offered += p.extensionName;
    }
    xrruntime::logLine(va("OpenXR: %u extensions offered: ", available));
    xrruntime::logLine(offered.cStr()); // (longer than va's buffer)
    xrruntime::logLine("\n");
    for (const XrExtensionProperties& p : extensionList)
    {
        quest.want(p.extensionName, extensions); // (Android: refresh rate, performance levels, foveation)
        // Quest 3 controllers get their own profile with this extension (Touch otherwise).
        if (!ZA_STRCMP(p.extensionName, "XR_META_touch_controller_plus"))
        {
            extensions.pushBack("XR_META_touch_controller_plus");
        }
        for (int v = 0; v < VendorCount; v++)
        {
            if (vr_xr_vendor_profiles.value != 0.f && !ZA_STRCMP(p.extensionName, vendorExtensions[v]))
            {
                extensions.pushBack(vendorExtensions[v]);
                vendorProfile[v] = true;
                xrruntime::logLine(
                    va("OpenXR: the %s controller profile enabled (vr_xr_vendor_profiles)\n", vendorExtensions[v]));
            }
        }
    #if !defined(_WIN32) && !defined(__ANDROID__)
        // Linux: the EGL binding, for an EGL context (SDL's Wayland driver, or X11 on EGL): Monado and WiVRn
        // have it, SteamVR doesn't (createSession).
        if (!ZA_STRCMP(p.extensionName, XR_MNDX_EGL_ENABLE_EXTENSION_NAME))
        {
            extensions.pushBack(XR_MNDX_EGL_ENABLE_EXTENSION_NAME);
            eglExtension = true;
        }
    #endif
        // The lenses' hidden area (vr_visibility_mask).
        if (!ZA_STRCMP(p.extensionName, XR_KHR_VISIBILITY_MASK_EXTENSION_NAME))
        {
            extensions.pushBack(XR_KHR_VISIBILITY_MASK_EXTENSION_NAME);
            visibilityMaskExtension = true;
        }
        // The headset taken off (vr_xr_user_presence: the Steam Frame, SteamVR).
        if (!ZA_STRCMP(p.extensionName, XR_EXT_USER_PRESENCE_EXTENSION_NAME))
        {
            extensions.pushBack(XR_EXT_USER_PRESENCE_EXTENSION_NAME);
            userPresenceExtension = true;
        }
        // Eye tracking for the foveation's centre (vr_foveated_gaze; asked for only when it is on: some runtimes ask
        // the player's permission or start the eye tracker for it).
        if (!ZA_STRCMP(p.extensionName, XR_EXT_EYE_GAZE_INTERACTION_EXTENSION_NAME))
        {
            eyeGazeOffered = true;
            if (vr_foveated_gaze.value != 0.f)
            {
                extensions.pushBack(XR_EXT_EYE_GAZE_INTERACTION_EXTENSION_NAME);
                eyeGazeExtension = true;
                eyeGazeAsked     = true;
            }
        }
        // Body tracking (vr_bodytrack_xr.cpp): the FB tracker, Meta's full body, fidelity and calibration.
        if (const char* body = bodytrack::xr::wanted(p.extensionName))
        {
            extensions.pushBack(body);
        }
        // The loader's and the runtime's own messages (every run: logs/<date>_<time>/openxr_debug.log).
        if (vr_diagnostics_xr.value != 0.f && !ZA_STRCMP(p.extensionName, XR_EXT_DEBUG_UTILS_EXTENSION_NAME))
        {
            extensions.pushBack(XR_EXT_DEBUG_UTILS_EXTENSION_NAME);
            debugUtils = true;
        }
    }
    // Diagnostics mode: Khronos' core validation layer, an explicit layer: shipped in quakevr/xr_layers/, which
    // diagnostics puts in XR_API_LAYER_PATH (vr_diagnostics.cpp, useValidationLayer: its output goes to
    // openxr_validation.log); or one the player installed. Never outside diagnostics mode (archive/ROUND22.md).
    za::Vector<const char*> layers;
    if (VR_DiagnosticsOn())
    {
        za::U32 layerCount = 0;
        xrEnumerateApiLayerProperties(0, &layerCount, nullptr);
        za::Vector<XrApiLayerProperties> layerList(layerCount, XrApiLayerProperties{XR_TYPE_API_LAYER_PROPERTIES});
        if (layerCount)
        {
            xrEnumerateApiLayerProperties(layerCount, &layerCount, layerList.data());
        }
        za::String names;
        for (const XrApiLayerProperties& l : layerList)
        {
            names += va("%s%s", names.empty() ? "" : " ", l.layerName);
            if (vr_diagnostics_xr_validation.value != 0.f && !ZA_STRCMP(l.layerName, "XR_APILAYER_LUNARG_core_validation"))
            {
                layers.pushBack("XR_APILAYER_LUNARG_core_validation");
            }
        }
        const char* validation = !layers.empty()                             ? "ON (openxr_validation.log)"
                                 : vr_diagnostics_xr_validation.value != 0.f ? "not found (not used)"
                                                                             : "off (vr_diagnostics_xr_validation 0)";
        VR_DiagnosticsNote(va("OpenXR API layers the loader lists: %s; core validation: %s; debug messenger: %s\n",
                              names.empty() ? "none" : names.cStr(),
                              validation,
                              debugUtils ? "on (XR_EXT_debug_utils)" : "not offered"));
    }

    XrInstanceCreateInfo info{XR_TYPE_INSTANCE_CREATE_INFO};
    q_strlcpy(info.applicationInfo.applicationName, "Quake VR", XR_MAX_APPLICATION_NAME_SIZE);
    info.applicationInfo.applicationVersion = 1;
    q_strlcpy(info.applicationInfo.engineName, "Ironwail", XR_MAX_ENGINE_NAME_SIZE);
    info.applicationInfo.engineVersion = 1;
    info.applicationInfo.apiVersion    = XR_API_VERSION_1_0;
    info.enabledExtensionCount         = static_cast<za::U32>(extensions.size());
    info.enabledExtensionNames         = extensions.data();
    info.enabledApiLayerCount          = static_cast<za::U32>(layers.size());
    info.enabledApiLayerNames          = layers.empty() ? nullptr : layers.data();
    // The messenger chained to the instance's creation (the loader's and the runtime's messages while it is made),
    // then one of its own for the instance's life (createDebugMessenger).
    XrDebugUtilsMessengerCreateInfoEXT messengerInfo{XR_TYPE_DEBUG_UTILS_MESSENGER_CREATE_INFO_EXT};
    // (Verbose only in diagnostics mode: a runtime's per-call chatter.)
    messengerInfo.messageSeverities = (VR_DiagnosticsOn() ? XR_DEBUG_UTILS_MESSAGE_SEVERITY_VERBOSE_BIT_EXT : 0) |
                                      XR_DEBUG_UTILS_MESSAGE_SEVERITY_INFO_BIT_EXT |
                                      XR_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT |
                                      XR_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT;
    // (Not XR_DEBUG_UTILS_MESSAGE_TYPE_CONFORMANCE_BIT_EXT: the loader fails the instance for that bit.)
    messengerInfo.messageTypes = XR_DEBUG_UTILS_MESSAGE_TYPE_GENERAL_BIT_EXT |
                                 XR_DEBUG_UTILS_MESSAGE_TYPE_VALIDATION_BIT_EXT |
                                 XR_DEBUG_UTILS_MESSAGE_TYPE_PERFORMANCE_BIT_EXT;
    messengerInfo.userCallback = debugMessage;
    info.next                  = platformNext; // (Android: the activity)
    if (debugUtils && vr_diagnostics_xr.value >= 2.f)
    {
        messengerInfo.next = platformNext;
        info.next          = &messengerInfo;
    }
    za::String enabled;
    for (const char* e : extensions)
    {
        enabled += enabled.empty() ? "" : " ";
        enabled += e;
    }
    xrruntime::logLine(va("OpenXR: extensions enabled: %s\n", enabled.cStr()));

    step("xrCreateInstance (%s)", currentAttempt.label.cStr());
    xrruntime::captureLoaderOutput("xrCreateInstance");
    XrResult created = xrCreateInstance(&info, &instance);
    xrruntime::endLoaderOutput("xrCreateInstance", XR_FAILED(created));
    if (XR_FAILED(created) && (debugUtils || !layers.empty()))
    {
        // The logs must not cost the VR start: again without the messenger and the validation layer.
        VR_DiagnosticsNote(
            va("xrCreateInstance failed (%d) with the debug messenger/validation layer (instance %p left): "
               "again without\n",
               static_cast<int>(created),
               static_cast<void*>(instance)));
        if (instance != XR_NULL_HANDLE)
        {
            xrDestroyInstance(instance); // (the loader's own failure after the runtime's instance was made)
            instance = XR_NULL_HANDLE;
        }
        char text[XR_MAX_RESULT_STRING_SIZE] = "";
        resultText(XR_NULL_HANDLE, created, text);
        xrruntime::warn("OpenXR: xrCreateInstance failed: %s (%d) with the debug messenger: again without it\n",
                        text,
                        static_cast<int>(created));
        debugUtils = false;
        za::Vector<const char*> kept;
        for (const char* e : extensions)
        {
            if (ZA_STRCMP(e, XR_EXT_DEBUG_UTILS_EXTENSION_NAME) != 0)
            {
                kept.pushBack(e);
            }
        }
        extensions                 = static_cast<za::Vector<const char*>&&>(kept);
        info.enabledExtensionCount = static_cast<za::U32>(extensions.size());
        info.enabledExtensionNames = extensions.data();
        info.enabledApiLayerCount  = 0;
        info.enabledApiLayerNames  = nullptr;
        info.next                  = platformNext;
        xrruntime::captureLoaderOutput("xrCreateInstance (again, without the API layers and the debug messenger)");
        created = xrCreateInstance(&info, &instance);
        xrruntime::endLoaderOutput("xrCreateInstance", XR_FAILED(created));
    }
    if (!check(created, "xrCreateInstance"))
    {
        if (created == XR_ERROR_RUNTIME_UNAVAILABLE)
        {
            xrruntime::runtimeUnavailable(currentAttempt); // (what to try)
        }
        return false;
    }
    quest.bind(instance);

    XrInstanceProperties props{XR_TYPE_INSTANCE_PROPERTIES};
    if (XR_SUCCEEDED(xrGetInstanceProperties(instance, &props)))
    {
        q_snprintf(runtime,
                   sizeof(runtime),
                   "%s %u.%u.%u",
                   props.runtimeName,
                   XR_VERSION_MAJOR(props.runtimeVersion),
                   XR_VERSION_MINOR(props.runtimeVersion),
                   XR_VERSION_PATCH(props.runtimeVersion));
        vdxr = !ZA_STRNCMP(props.runtimeName, "VirtualDesktopXR", 16);
        Con_Printf("OpenXR runtime: %s\n", runtime);
    }
    xrruntime::loaded(currentAttempt, runtime[0] ? runtime : "a runtime without a name");
    if (debugUtils)
    {
        PFN_xrCreateDebugUtilsMessengerEXT create = nullptr;
        xrGetInstanceProcAddr(instance, "xrCreateDebugUtilsMessengerEXT", reinterpret_cast<PFN_xrVoidFunction*>(&create));
        const bool made = create && XR_SUCCEEDED(create(instance, &messengerInfo, &messenger));
        VR_DiagnosticsNote(va("OpenXR %s: the debug messenger %s\n", runtime, made ? "on" : "FAILED"));
    }
    // The crash report's VR line from here: which runtime, and what sits between it and the game.
    const za::String around = xrruntime::layersAndOverlays();
    xrruntime::logLine(va("OpenXR: %s\n", around.cStr()));
    VR_LogsSystemLine(va("VR: OpenXR %s (%s); %s\n",
                         runtime[0] ? runtime : "a runtime without a name",
                         currentAttempt.label.cStr(),
                         around.cStr())); // (the run's system.txt: vr_runlogs.cpp)
    q_snprintf(crashBase,
               sizeof(crashBase),
               "OpenXR %s (%s); %s",
               runtime[0] ? runtime : "a runtime without a name",
               currentAttempt.label.cStr(),
               around.cStr());
    VR_SetCrashVr(crashBase);

    return true;
}

bool OpenXrBackend::createSystem()
{
    XrSystemGetInfo info{XR_TYPE_SYSTEM_GET_INFO};
    info.formFactor = XR_FORM_FACTOR_HEAD_MOUNTED_DISPLAY;
    step("xrGetSystem");
    XrResult result = xrGetSystem(instance, &info, &systemId);
    // SteamVR just started (by this instance, or a moment before) says there is no headset until its driver
    // (Virtual Desktop's, the Link's) finds it: asked again for a while (vr_xr_steamvr_wait).
    const bool steamVR = xrruntime::isSteamVR(currentAttempt) || ZA_STRSTR(runtime, "SteamVR");
    // A SteamVR the game started itself is given longer (vr_xr_steamvr_cold; longer still once its compositor runs,
    // which it starts for a headset it found), with a panel that says so and Escape to stop.
    const float patience = steamVrStarts ? vr_xr_steamvr_cold.value : vr_xr_steamvr_wait.value;
    if (result == XR_ERROR_FORM_FACTOR_UNAVAILABLE && steamVR && patience > 0.f)
    {
        xrruntime::note("OpenXR: SteamVR has no headset yet: asking again for up to %g s (%s)\n",
                        patience,
                        steamVrStarts ? "the game started it" : "vr_xr_steamvr_wait");
        const double                begin = Sys_DoubleTime();
        double                      most  = patience;
        int                         tries = 1;
        xrruntime::SteamVrProcesses runs;
        bool                        ran = false;
        while (result == XR_ERROR_FORM_FACTOR_UNAVAILABLE && Sys_DoubleTime() - begin < most)
        {
            if (steamVrStarts)
            {
                if (tries % 4 == 1) // (once a second)
                {
                    runs = xrruntime::steamVrProcesses();
                    if (ran && !runs.server)
                    {
                        xrruntime::note("OpenXR: SteamVR closed\n");
                        break;
                    }
                    ran = ran || runs.server;
                    if (runs.compositor && most < vr_xr_steamvr_cold_headset.value)
                    {
                        most = vr_xr_steamvr_cold_headset.value;
                        xrruntime::note("OpenXR: SteamVR starts a headset: waiting for up to %g s\n", most);
                    }
                }
                if (!startmode::waitForSteamVr(Sys_DoubleTime() - begin, most, runs.compositor))
                {
                    xrruntime::note("OpenXR: the player stopped waiting for SteamVR\n");
                    break;
                }
            }
    #ifdef _WIN32
            Sleep(250);
    #else
            usleep(250 * 1000);
    #endif
            result = xrGetSystem(instance, &info, &systemId);
            tries++;
        }
        xrruntime::note("OpenXR: SteamVR %s after %.1f s (%d tries)\n",
                        XR_SUCCEEDED(result) ? "found the headset" : "still has no headset",
                        Sys_DoubleTime() - begin,
                        tries);
    }
    if (!check(result, "xrGetSystem (is the headset connected?)"))
    {
        return false;
    }
    XrSystemProperties system{XR_TYPE_SYSTEM_PROPERTIES};
    if (XR_SUCCEEDED(xrGetSystemProperties(instance, systemId, &system)))
    {
        q_strlcpy(this->system, system.systemName, sizeof(this->system));
        maxImageWidth       = system.graphicsProperties.maxSwapchainImageWidth;
        maxImageHeight      = system.graphicsProperties.maxSwapchainImageHeight;
        const za::SizeT len = ZA_STRLEN(crashBase);
        q_snprintf(crashBase + len, sizeof(crashBase) - len, "; headset \"%s\"", system.systemName);
        xrruntime::logLine(va("OpenXR: system \"%s\" (vendor 0x%x): at most %u layers, swapchain images up to %ux%u\n",
                              system.systemName,
                              system.vendorId,
                              system.graphicsProperties.maxLayerCount,
                              system.graphicsProperties.maxSwapchainImageWidth,
                              system.graphicsProperties.maxSwapchainImageHeight));
    }
    quest.spaceWarpProperties(instance, systemId); // (vr_xr_spacewarp: the motion vectors' size, the console's line)

    // The headset taken off (vr_xr_user_presence): the extension enabled, and the system's sensor.
    if (userPresenceExtension)
    {
        XrSystemUserPresencePropertiesEXT presence{XR_TYPE_SYSTEM_USER_PRESENCE_PROPERTIES_EXT};
        XrSystemProperties                props{XR_TYPE_SYSTEM_PROPERTIES};
        props.next         = &presence;
        userPresenceSensor = XR_SUCCEEDED(xrGetSystemProperties(instance, systemId, &props)) &&
                             presence.supportsUserPresence == XR_TRUE;
    }
    xrruntime::logLine(
        va("OpenXR: user presence (XR_EXT_user_presence): %s%s\n",
           userPresenceSensor      ? "on: the headset taken off pauses as the runtime's menu does (vr_xr_user_presence)"
           : userPresenceExtension ? "offered, but the system has no sensor for it"
                                   : "not offered by the runtime",
           userPresenceSensor && VR_Unattended() ? "; ignored for this run (-unattended)" : ""));

    // Eye tracking (vr_foveated_gaze): the extension enabled, and the system's eye tracker able to give the gaze.
    if (eyeGazeExtension)
    {
        XrSystemEyeGazeInteractionPropertiesEXT gaze{XR_TYPE_SYSTEM_EYE_GAZE_INTERACTION_PROPERTIES_EXT};
        XrSystemProperties                      props{XR_TYPE_SYSTEM_PROPERTIES};
        props.next       = &gaze;
        eyeGazeExtension = XR_SUCCEEDED(xrGetSystemProperties(instance, systemId, &props)) &&
                           gaze.supportsEyeGazeInteraction == XR_TRUE;
    }
    xrruntime::logLine(
        va("OpenXR: eye tracking (XR_EXT_eye_gaze_interaction): %s\n",
           // clang-format off
        eyeGazeExtension    ? "on: the foveation follows the gaze while tracked, the lens centre otherwise (vr_foveated_gaze 1)"
        : !eyeGazeOffered   ? "not offered by the runtime"
        : eyeGazeAsked      ? "offered, but the system has no eye tracker (or it is not shared with the PC): the lens centre"
                        // clang-format on
                        : "offered, not used (vr_foveated_gaze 0)"));

    // Required before creating an OpenGL (ES) session.
    #ifdef __ANDROID__
    PFN_xrGetOpenGLESGraphicsRequirementsKHR getRequirements = nullptr;
    if (!check(xrGetInstanceProcAddr(instance,
                                     "xrGetOpenGLESGraphicsRequirementsKHR",
                                     reinterpret_cast<PFN_xrVoidFunction*>(&getRequirements)),
               "xrGetInstanceProcAddr (graphics requirements)"))
        return false;
    XrGraphicsRequirementsOpenGLESKHR requirements{XR_TYPE_GRAPHICS_REQUIREMENTS_OPENGL_ES_KHR};
    if (!getRequirements ||
        !check(getRequirements(instance, systemId, &requirements), "xrGetOpenGLESGraphicsRequirementsKHR"))
    {
        return false;
    }
    xrruntime::logLine(va("OpenXR: OpenGL ES %u.%u to %u.%u wanted (the context: %s)\n",
                          XR_VERSION_MAJOR(requirements.minApiVersionSupported),
                          XR_VERSION_MINOR(requirements.minApiVersionSupported),
                          XR_VERSION_MAJOR(requirements.maxApiVersionSupported),
                          XR_VERSION_MINOR(requirements.maxApiVersionSupported),
                          reinterpret_cast<const char*>(glGetString(GL_VERSION))));
    return true;
    #else
    // Required before creating an OpenGL session.
    PFN_xrGetOpenGLGraphicsRequirementsKHR getRequirements = nullptr;
    if (!check(xrGetInstanceProcAddr(instance,
                                     "xrGetOpenGLGraphicsRequirementsKHR",
                                     reinterpret_cast<PFN_xrVoidFunction*>(&getRequirements)),
               "xrGetInstanceProcAddr (graphics requirements)"))
        return false;
    XrGraphicsRequirementsOpenGLKHR requirements{XR_TYPE_GRAPHICS_REQUIREMENTS_OPENGL_KHR};
    return getRequirements &&
           check(getRequirements(instance, systemId, &requirements), "xrGetOpenGLGraphicsRequirementsKHR");
    #endif
}
    #ifndef _WIN32

bool OpenXrBackend::contextReady(const char* what)
{
    const char*         why = "";
    const xrgl::Binding now = xrgl::current(&why);
    const void* nowSurface  = now.api == xrgl::Api::Egl ? now.eglDraw : reinterpret_cast<const void*>(now.drawable);
    const void* boundSurface = glctx.api == xrgl::Api::Egl ? glctx.eglDraw : reinterpret_cast<const void*>(glctx.drawable);
    xrruntime::logLine(
        va("%s OpenXR: %s: %s context %p, surface %p current on thread %lu (the session's: %s %p, %p)\n",
           wallClock(),
           what,
           xrgl::apiName(now.api),
           now.context,
           nowSurface,
           static_cast<unsigned long>(pthread_self()),
           xrgl::apiName(glctx.api),
           glctx.context,
           boundSurface));
    if (!glctx.context || (glctx.api == xrgl::Api::Glx && !glctx.drawable))
    {
        xrruntime::warn("OpenXR: %s not called: no GL context bound to the session (%s)\n",
                        what,
                        now.api != xrgl::Api::None ? "" : why);
        return false;
    }
    if (xrgl::same(now, glctx))
    {
        return true;
    }
    if (now.api == xrgl::Api::Egl && glctx.api == xrgl::Api::Egl && now.context == glctx.context)
    {
        // The session's EGL context, current with another surface (mid-game: the window's, where the session was made
        // with its own): the runtime's GL calls need the context alone. Making the session's surface current again
        // failed on the Quest (C4p: the eye swapchains made anew for vr_xr_foveation).
        return true;
    }
    const bool made = xrgl::makeCurrent(glctx);
    xrruntime::warn(
        "OpenXR: %s: the game's %s context wasn't current on this thread (%s %p instead of %p): made "
        "current again: %s\n",
        what,
        xrgl::apiName(glctx.api),
        xrgl::apiName(now.api),
        now.context,
        glctx.context,
        made ? "done" : "FAILED: the call not made");
    return made;
}

        #ifdef __ANDROID__
// Android: the ES driver's extensions that matter to the eyes' images (the renderer draws each eye on its own and
// copies it into its swapchain: multiview, one pass into a two-layer swapchain, is C5's; the QCOM foveation is what
// XR_FB_foveation drives), for the log.
void OpenXrBackend::logGlInterop()
{
    constexpr const char* names[]    = {"GL_OVR_multiview2",
                                        "GL_OVR_multiview_multisampled_render_to_texture",
                                        "GL_EXT_multisampled_render_to_texture",
                                        "GL_QCOM_texture_foveated",
                                        "GL_EXT_sRGB_write_control"};
    const char*           extensions = reinterpret_cast<const char*>(glGetString(GL_EXTENSIONS));
    za::String            text;
    for (const char* name : names)
    {
        text += va("%s%s %s", text.empty() ? "" : ", ", name, extensions && ZA_STRSTR(extensions, name) ? "yes" : "NO");
    }
    GLint images[2] = {}; // (5b's open item: the world and model fragment shaders' image units)
    glGetIntegerv(GL_MAX_FRAGMENT_IMAGE_UNIFORMS, &images[0]);
    glGetIntegerv(GL_MAX_COMBINED_IMAGE_UNIFORMS, &images[1]);
    xrruntime::logLine(va("OpenXR: GL ES: %s; %s; fragment/combined image uniforms %d/%d\n",
                          reinterpret_cast<const char*>(glGetString(GL_RENDERER)),
                          text.cStr(),
                          images[0],
                          images[1]));
    // The eyes' sRGB swapchain (GL_SRGB8_ALPHA8) takes the game's colours as they are, gamma-encoded already, as the PC's
    // OpenGL does with GL_FRAMEBUFFER_SRGB off. OpenGL ES encodes every write to an sRGB image unless
    // EXT_sRGB_write_control turns that off: encoded twice, the headset showed the game pale and bright (C4f).
    // -glesdebug srgbencode keeps the driver's encoding (the check).
    if (extensions && ZA_STRSTR(extensions, "GL_EXT_sRGB_write_control") && !VR_GLESDebug(VR_GLES_DEBUG_SRGBENCODE))
    {
        constexpr GLenum framebufferSrgb = 0x8DB9; // GL_FRAMEBUFFER_SRGB_EXT
        glDisable(framebufferSrgb);
        xrruntime::logLine(
            "OpenXR: GL ES: sRGB writes as they are (EXT_sRGB_write_control; -glesdebug srgbencode: encoded)\n");
    }
}
        #else
void OpenXrBackend::logGlInterop()
{
    constexpr const char* names[] =
        {"glCreateMemoryObjectsEXT", "glImportMemoryFdEXT", "glTextureStorageMem2DEXT", "glImportSemaphoreFdEXT"};
    za::String text;
    for (const char* name : names)
    {
        text += va("%s%s %s", text.empty() ? "" : ", ", name, xrgl::proc(glctx.api, name) ? "yes" : "NO");
    }
    const char* extensions = reinterpret_cast<const char*>(glGetString(GL_EXTENSIONS));
    const bool fd = extensions ? ZA_STRSTR(extensions, "GL_EXT_memory_object_fd") != nullptr : true; // (core: not listed)
    xrruntime::logLine(va("OpenXR: GL interop: %s%s\n", text.cStr(), fd ? "" : " (GL_EXT_memory_object_fd not listed)"));
}
        #endif
    #else

bool OpenXrBackend::contextReady(const char* what)
{
    const HGLRC rc       = wglGetCurrentContext();
    const HDC   dc       = wglGetCurrentDC();
    const HWND  window   = glDC ? WindowFromDC(static_cast<HDC>(glDC)) : nullptr;
    const bool  windowOk = window && IsWindow(window);
    xrruntime::logLine(
        va("%s OpenXR: %s: GL context %p, DC %p current on thread %lu (the session's: %p, %p; its window %p%s)\n",
           wallClock(),
           what,
           static_cast<void*>(rc),
           static_cast<void*>(dc),
           GetCurrentThreadId(),
           static_cast<void*>(glRC),
           static_cast<void*>(glDC),
           static_cast<void*>(window),
           windowOk ? "" : ", GONE"));
    if (!glRC || !glDC || !windowOk)
    {
        xrruntime::warn("OpenXR: %s not called: the GL context bound to the session (%p, DC %p) has no window any more\n",
                        what,
                        static_cast<void*>(glRC),
                        static_cast<void*>(glDC));
        return false;
    }
    if (rc == glRC && dc == glDC)
    {
        return true;
    }
    const BOOL made = wglMakeCurrent(static_cast<HDC>(glDC), static_cast<HGLRC>(glRC));
    xrruntime::warn(
        "OpenXR: %s: the game's GL context wasn't current on this thread (%p, DC %p instead of %p, %p): "
        "made current again: %s\n",
        what,
        static_cast<void*>(rc),
        static_cast<void*>(dc),
        static_cast<void*>(glRC),
        static_cast<void*>(glDC),
        made ? "done" : va("FAILED (error %lu): the call not made", GetLastError()));
    return made != FALSE;
}

void OpenXrBackend::logGlInterop()
{
    constexpr const char* names[] = {"glCreateMemoryObjectsEXT",
                                     "glImportMemoryWin32HandleEXT",
                                     "glTextureStorageMem2DEXT",
                                     "glImportSemaphoreWin32HandleEXT",
                                     "wglDXOpenDeviceNV",
                                     "wglDXRegisterObjectNV"};
    za::String            text;
    bool                  memoryObjects = true;
    for (za::SizeT i = 0; i < sizeof(names) / sizeof(names[0]); i++)
    {
        const intptr_t p   = reinterpret_cast<intptr_t>(wglGetProcAddress(names[i]));
        const bool     has = p != 0 && p != 1 && p != 2 && p != 3 && p != -1; // (some drivers' failure values)
        memoryObjects      = memoryObjects && (i >= 3 || has);
        text += va("%s%s %s", text.empty() ? "" : ", ", names[i], has ? "yes" : "NO");
    }
    xrruntime::logLine(va("OpenXR: GL interop: %s\n", text.cStr()));
    if (vdxr && !memoryObjects)
    {
        xrruntime::warn("OpenXR: the GL driver lacks GL_EXT_memory_object_win32, which VDXR's OpenGL path needs\n");
    }
}
    #endif

bool OpenXrBackend::createSession()
{
    #ifdef _WIN32
    XrGraphicsBindingOpenGLWin32KHR binding{XR_TYPE_GRAPHICS_BINDING_OPENGL_WIN32_KHR};
    binding.hDC              = wglGetCurrentDC();
    binding.hGLRC            = wglGetCurrentContext();
    glDC                     = binding.hDC;
    glRC                     = binding.hGLRC;
    void* const boundContext = static_cast<void*>(glRC);
    logGlInterop();
    step("xrCreateSession (OpenGL: hDC %p, hGLRC %p)", static_cast<void*>(glDC), static_cast<void*>(glRC));
    #else
    // Linux: SDL's context, GLX (XR_KHR_opengl_enable's Xlib binding: the context and its window's drawable) or
    // EGL (XR_MNDX_egl_enable: the display, config and context; SDL's Wayland driver, or X11 on EGL).
    const char* driver = SDL_GetCurrentVideoDriver();
    driver             = driver ? driver : "none";
    const char* why    = "";
    glctx              = xrgl::current(&why);
    if (glctx.api == xrgl::Api::None)
    {
        xrruntime::warn("OpenXR: xrCreateSession not called: %s (SDL video driver %s)\n", why, driver);
        return false;
    }
        #ifdef __ANDROID__
    // Android: XR_KHR_opengl_es_enable's binding, SDL's EGL display, config and context (its ES 3.2 context).
    if (why[0])
    {
        xrruntime::warn("OpenXR: %s\n", why);
    }
    XrGraphicsBindingOpenGLESAndroidKHR esBinding{XR_TYPE_GRAPHICS_BINDING_OPENGL_ES_ANDROID_KHR};
    esBinding.display       = static_cast<EGLDisplay>(glctx.eglDisplay);
    esBinding.config        = static_cast<EGLConfig>(glctx.eglConfig);
    esBinding.context       = static_cast<EGLContext>(glctx.context);
    const void* binding     = &esBinding;
    const char* bindingName = "xrCreateSession (OpenGL ES binding, XR_KHR_opengl_es_enable)";
    logGlInterop();
    step(
        "xrCreateSession (OpenGL ES, binding XrGraphicsBindingOpenGLESAndroidKHR: %s; display %p, config %p, context %p, "
        "surface %p)",
        xrgl::eglDescription(glctx),
        glctx.eglDisplay,
        glctx.eglConfig,
        glctx.context,
        glctx.eglDraw);
        #else
    if (glctx.api == xrgl::Api::Egl && !eglExtension)
    {
        xrruntime::warn(
            "OpenXR: xrCreateSession not called: SDL's GL context is EGL (SDL video driver %s) and %s "
            "doesn't offer XR_MNDX_egl_enable (the EGL binding; it has the GLX one only): run with "
            "SDL_VIDEODRIVER=x11 SDL_VIDEO_X11_FORCE_EGL=0 (X11 or XWayland: GLX), or with a runtime that "
            "has it (Monado, WiVRn)\n",
            driver,
            runtime[0] ? runtime : "the runtime");
        glctx = xrgl::Binding{};
        return false;
    }
    if (why[0])
    {
        xrruntime::warn("OpenXR: %s\n", why);
    }
    XrGraphicsBindingOpenGLXlibKHR glxBinding{XR_TYPE_GRAPHICS_BINDING_OPENGL_XLIB_KHR};
    XrGraphicsBindingEGLMNDX       eglBinding{XR_TYPE_GRAPHICS_BINDING_EGL_MNDX};
    const void*                    binding     = nullptr;
    const char*                    bindingName = "";
    if (glctx.api == xrgl::Api::Glx)
    {
        glxBinding.xDisplay    = static_cast<Display*>(glctx.display);
        glxBinding.visualid    = glctx.visualId;
        glxBinding.glxFBConfig = static_cast<GLXFBConfig>(glctx.fbConfig);
        glxBinding.glxDrawable = glctx.drawable;
        glxBinding.glxContext  = static_cast<GLXContext>(glctx.context);
        binding                = &glxBinding;
        bindingName            = "xrCreateSession (GLX binding, XR_KHR_opengl_enable)";
        logGlInterop();
        step(
            "xrCreateSession (OpenGL, GLX binding XrGraphicsBindingOpenGLXlibKHR: SDL video driver %s; display %p, "
            "drawable 0x%lx, GLX context %p, FBConfig %p, visual 0x%x)",
            driver,
            glctx.display,
            glctx.drawable,
            glctx.context,
            glctx.fbConfig,
            glctx.visualId);
    }
    else
    {
        eglBinding.getProcAddress = reinterpret_cast<PFN_xrEglGetProcAddressMNDX>(xrgl::eglGetProcAddressFn());
        eglBinding.display        = glctx.eglDisplay;
        eglBinding.config         = glctx.eglConfig;
        eglBinding.context        = glctx.context;
        binding                   = &eglBinding;
        bindingName               = "xrCreateSession (EGL binding, XR_MNDX_egl_enable)";
        logGlInterop();
        step(
            "xrCreateSession (OpenGL, EGL binding XrGraphicsBindingEGLMNDX: SDL video driver %s, %s; display %p, "
            "config %p, context %p, surface %p)",
            driver,
            xrgl::eglDescription(glctx),
            glctx.eglDisplay,
            glctx.eglConfig,
            glctx.context,
            glctx.eglDraw);
    }
        #endif
    void* const boundContext = glctx.context;
    #endif
    // (SDL's idea of the current context: the same one, or the engine's context is not what is current here.)
    if (static_cast<void*>(SDL_GL_GetCurrentContext()) != boundContext)
    {
        xrruntime::warn("OpenXR: the current GL context %p is not SDL's (%p)\n",
                        boundContext,
                        static_cast<void*>(SDL_GL_GetCurrentContext()));
    }
    if (!contextReady("xrCreateSession"))
    {
        return false;
    }

    XrSessionCreateInfo info{XR_TYPE_SESSION_CREATE_INFO};
    #ifdef _WIN32
    info.next                     = &binding;
    const char* const bindingName = "xrCreateSession";
    #else
    info.next = binding;
    #endif
    info.systemId            = systemId;
    const XrInstance inst    = instance;
    XrSession        made    = XR_NULL_HANDLE;
    const XrResult   created = guarded("xrCreateSession", [inst, &info, &made] {
        return xrCreateSession(inst, &info, &made);
    });
    session                  = made;
    if (runtimeFaulted || !check(created, bindingName))
    {
        return false;
    }
    quest.log(session);

    getVisibilityMask = nullptr;
    if (visibilityMaskExtension)
    {
        xrGetInstanceProcAddr(instance, "xrGetVisibilityMaskKHR", reinterpret_cast<PFN_xrVoidFunction*>(&getVisibilityMask));
    }
    Con_Printf("OpenXR: hidden area mesh %s\n", getVisibilityMask ? "available (XR_KHR_visibility_mask)" : "not available");
    return true;
}

bool OpenXrBackend::createSpaces()
{
    // Stage (origin on the floor) if the runtime has it, local otherwise.
    za::U32 count = 0;
    xrEnumerateReferenceSpaces(session, 0, &count, nullptr);
    za::Vector<XrReferenceSpaceType> types(count);
    xrEnumerateReferenceSpaces(session, count, &count, types.data());

    XrReferenceSpaceCreateInfo info{XR_TYPE_REFERENCE_SPACE_CREATE_INFO};
    info.poseInReferenceSpace.orientation.w = 1.f;
    info.referenceSpaceType                 = XR_REFERENCE_SPACE_TYPE_LOCAL;
    for (XrReferenceSpaceType t : types)
    {
        if (t == XR_REFERENCE_SPACE_TYPE_STAGE)
        {
            info.referenceSpaceType = XR_REFERENCE_SPACE_TYPE_STAGE;
        }
    }

    if (info.referenceSpaceType == XR_REFERENCE_SPACE_TYPE_LOCAL)
    {
        // Local space has its origin at the head; put the floor a standing height below.
        info.poseInReferenceSpace.position.y = -vr_height_calibration.value;
        Con_Printf("OpenXR: no stage space, using local space\n");
    }

    if (!check(xrCreateReferenceSpace(session, &info, &worldSpace), "xrCreateReferenceSpace"))
    {
        return false;
    }
    xrruntime::logLine(
        va("OpenXR: layers: a projection layer in %s space (2 views, a swapchain an eye, no depth layer), "
           "and a quad layer for the panel while the world isn't drawn (menus, loading)\n",
           info.referenceSpaceType == XR_REFERENCE_SPACE_TYPE_STAGE ? "stage" : "local"));

    XrReferenceSpaceCreateInfo viewInfo{XR_TYPE_REFERENCE_SPACE_CREATE_INFO};
    viewInfo.referenceSpaceType                 = XR_REFERENCE_SPACE_TYPE_VIEW;
    viewInfo.poseInReferenceSpace.orientation.w = 1.f;
    return check(xrCreateReferenceSpace(session, &viewInfo, &viewSpace), "xrCreateReferenceSpace (view)");
}

void OpenXrBackend::beginSession()
{
    XrSessionBeginInfo beginInfo{XR_TYPE_SESSION_BEGIN_INFO};
    beginInfo.primaryViewConfigurationType = XR_VIEW_CONFIGURATION_TYPE_PRIMARY_STEREO;
    sessionRunning                         = check(xrBeginSession(session, &beginInfo), "xrBeginSession");
    if (sessionRunning)
    {
        panelFailedWidth = panelFailedHeight = 0; // (a panel swapchain that failed: tried again, the runtime may be back)
        userAbsent = false; // (worn until the runtime says otherwise: XR_EXT_user_presence's event comes after the begin)
        firstProjection = true;
        traceFramesLeft = tracedFrames; // (traceFrame: the session's first frames' calls as steps)
        tracedFrame     = 1;
        // (Usually none yet: runtimes pick them at the first xrSyncActions, and say so with an event.)
        updateControllers();
        xrruntime::logLine(va("OpenXR: controller profiles at the session's start: left %s, right %s\n",
                              profileName[0][0] ? profileName[0] : "none yet",
                              profileName[1][0] ? profileName[1] : "none yet"));
        // What the buttons' keys do (a config's gamepad bindings over the VR ones look like the wrong profile).
        char keys[640];
        qvr::input::describeBindings(keys, sizeof(keys));
        xrruntime::logLine(va("OpenXR: the controller keys: %s\n", keys));
        nextProfileCheck = 0.0;
    }
}

bool OpenXrBackend::pollEvents()
{
    // vr_debug_buttons turned on: the profiles the runtime picked, now (they print when they change too).
    if (vr_debug_buttons.value != debugButtonsWas)
    {
        debugButtonsWas = vr_debug_buttons.value;
        if (debugButtonsWas && sessionRunning)
        {
            updateControllers();
        }
    }
    checkControllers();
    XrEventDataBuffer event{XR_TYPE_EVENT_DATA_BUFFER};
    XrResult          polled = XR_SUCCESS;
    while ((polled = xrPollEvent(instance, &event)) == XR_SUCCESS)
    {
        switch (event.type)
        {
            case XR_TYPE_EVENT_DATA_INSTANCE_LOSS_PENDING:
                // The runtime is going away (SteamVR shut down, updated...): flat (vr_restart starts VR again).
                noteState("INSTANCE_LOSS_PENDING");
                endReason = SessionEnd::Lost;
                xrruntime::logLine(
                    va("%s instance loss pending: the runtime is going away (states: %s)\n", wallClock(), stateTrailText));
                return false;
            case XR_TYPE_EVENT_DATA_INTERACTION_PROFILE_CHANGED:
                updateControllers();
                break;
            case XR_TYPE_EVENT_DATA_USER_PRESENCE_CHANGED_EXT:
            {
                // The headset taken off or put back on (vr_xr_user_presence; from PR #75, by Kasper Olesen).
                const auto& changed = reinterpret_cast<const XrEventDataUserPresenceChangedEXT&>(event);
                if (changed.session == session && userPresenceSensor)
                {
                    const bool absent = changed.isUserPresent == XR_FALSE;
                    if (absent != userAbsent)
                    {
                        noteState(absent ? "UNWORN" : "WORN");
                        char held[64];
                        q_snprintf(held, sizeof(held), "back on (%d frames held while off)", absentHeld);
                        const char* ignored = absent ? presenceIgnored() : nullptr;
                        // (ignored: the game plays on; a stop that follows is the runtime's, "xr session STOPPING")
                        VR_PerfEvent(VR_PERF_MARK,
                                     0.0,
                                     !absent   ? "xr user present"
                                     : ignored ? "xr user absent (ignored)"
                                               : "xr user absent");
                        xrruntime::logLine(va("%s user presence: the headset %s%s%s%s\n",
                                              wallClock(),
                                              absent ? "taken off" : held,
                                              ignored ? " (ignored: " : "",
                                              ignored ? ignored : "",
                                              ignored ? ")" : ""));
                        if (ignored)
                        {
                            // (the console too: an unmanned run's log, the Quest's logcat, says why it played on)
                            Con_Printf("VR: the headset was taken off, ignored (%s)\n", ignored);
                        }
                        absentHeld = 0;
                    }
                    userAbsent = absent;
                }
                break;
            }
            case XR_TYPE_EVENT_DATA_REFERENCE_SPACE_CHANGE_PENDING:
                clearTrackingHistory();
                break;
            case XR_TYPE_EVENT_DATA_VISIBILITY_MASK_CHANGED_KHR:
            {
                const auto& changed = reinterpret_cast<const XrEventDataVisibilityMaskChangedKHR&>(event);
                if (changed.viewIndex < 2)
                {
                    hiddenStale[changed.viewIndex] = true;
                }
                break;
            }
            case XR_TYPE_EVENT_DATA_SESSION_STATE_CHANGED:
            {
                const auto& changed = reinterpret_cast<const XrEventDataSessionStateChanged&>(event);
                sessionState        = changed.state;
                noteState(stateName(sessionState));
                // (the perf recorder: a frame by a session change is the runtime's, e.g. the unworn headset asleep
                // and woken; perf_report.py's "xr:session")
                VR_PerfEvent(VR_PERF_MARK, 0.0, va("xr session %s", stateName(sessionState)));
                xrstall::note(
                    va("%s session %s%s\n",
                       wallClock(),
                       stateName(sessionState), // (Tracy too)
                       sessionState == XR_SESSION_STATE_VISIBLE
                           ? (vr_xr_unfocused.value != 0.f
                                  ? " (no input focus, e.g. the runtime's menu: the last frame "
                                    "shown again, not rendered; vr_xr_unfocused 1)"
                                  : " (no input focus, e.g. the runtime's menu; vr_xr_unfocused 0: "
                                    "rendered)")
                           : ""));
                if (sessionState == XR_SESSION_STATE_READY)
                {
                    beginSession();
                }
                else if (sessionState == XR_SESSION_STATE_STOPPING)
                {
                    clearTrackingHistory();
                    // Ended as the runtime asks; what comes next says why: READY (it starts again: the headset
                    // back on, the runtime restarted), EXITING (the player quit the game from the runtime's menu),
                    // LOSS_PENDING (the headset or runtime gone).
                    if (sessionRunning)
                    {
                        check(xrEndSession(session), "xrEndSession");
                    }
                    sessionRunning = false;
                    xrruntime::logLine(
                        va("%s session ended (xrEndSession): waiting for the runtime: READY starts it "
                           "again, EXITING quits the game (vr_xr_exit_quits)\n",
                           wallClock()));
                }
                else if (sessionState == XR_SESSION_STATE_EXITING)
                {
                    endReason = SessionEnd::Exit;
                    xrruntime::logLine(
                        va("%s the runtime asks the game to exit (states: %s)\n", wallClock(), stateTrailText));
                    return false;
                }
                else if (sessionState == XR_SESSION_STATE_LOSS_PENDING)
                {
                    endReason = SessionEnd::Lost;
                    xrruntime::logLine(
                        va("%s session loss pending: the headset or the runtime is going away "
                           "(states: %s)\n",
                           wallClock(),
                           stateTrailText));
                    return false;
                }
                break;
            }
            default:
                break;
        }
        event = XrEventDataBuffer{XR_TYPE_EVENT_DATA_BUFFER};
    }

    return !lostBy(polled, "xrPollEvent"); // (any other failure: no events this frame)
}

} // namespace qvr::oxr

namespace qvr
{

za::UniquePtr<Backend> makeOpenXrBackend()
{
    return za::makeUnique<oxr::OpenXrBackend>();
}

} // namespace qvr

#else

namespace qvr
{

za::UniquePtr<Backend> makeOpenXrBackend()
{
    return nullptr;
}

} // namespace qvr

#endif
