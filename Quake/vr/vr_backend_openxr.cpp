// vr_backend_openxr.cpp -- OpenXR instance, Vulkan device selection and session lifecycle.
// Tracking, input and composition use the same OpenXR backend on the PC and Quest.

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
#include "Zancle/Base/Macros.hpp"
#include "Zancle/Vocabulary/UniquePtr.hpp"
#include "vr_backend.hpp"
#include "vr_device.hpp"
#include "vr_input.hpp"
#include "vr_profile.h"
#include "vr_xr_runtime.hpp"
#include "vr_startmode.hpp"
#include "tunables/vr_tunables_misc_x.hpp"
#include "vr_xr_stall.hpp"
#ifdef _WIN32
    #include "q_windows.h"
#else
    #include <time.h> // clock_gettime, localtime_r, tm (wallClock)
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
    qvk_device_hooks_remove(this);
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
        if (graphics.prepared && (attempt.manifest != currentAttempt.manifest || attempt.label != currentAttempt.label))
        {
            stop();
            resetRuntimeState();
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
            reason = graphics.restart ? "Headset needs another Vulkan device." : "Vulkan device unavailable.";
            advice = graphics.restart ? "Restart with the headset on." : "Check GPU drivers and VR runtime.";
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
    const bool ready  = graphics.prepared;
    graphics.prepared = false;
    if (!((ready || (traced("instance", &OpenXrBackend::createInstance, "OpenXR initialization failed.") &&
                     traced("system", &OpenXrBackend::createSystem, "VR system setup failed."))) &&
          traced("session", &OpenXrBackend::createSession, "VR session setup failed.") &&
          traced("spaces", &OpenXrBackend::createSpaces, "VR tracking space setup failed.") &&
          traced("actions", &OpenXrBackend::createActions, "VR controller setup failed.") &&
          traced("swapchains", &OpenXrBackend::createSwapchains, "VR eye image setup failed.")))
        return false;
    // (The body tracker: made once the session has the focus, bodytrack::xr::frame in the frame loop.)
    return true;
}

void OpenXrBackend::stop()
{
    collectFrame();
    if (instance != XR_NULL_HANDLE)
    {
        xrruntime::keepGraphicsModules();
        xrruntime::logLine(va("stopping %s\n", runtime[0] ? runtime : "the runtime"));
    }
    if (frameBegun)
    {
        endFrame(false);
        collectFrame();
    }

    if (session != XR_NULL_HANDLE)
    {
        for (Swapchain* sc :
             {&swapchains[0], &swapchains[1], &panel, &spaceWarpMotion[0], &spaceWarpMotion[1], &spaceWarpDepth[0], &spaceWarpDepth[1]})
        {
            retireSwapchain(*sc);
        }
        // Unwrap queues the destruction of the image views. Wait only when actually ending a session.
        qvk_submit(QVK_WINDOW);
        qvk_wait_idle();
        destroyRetired(true);
    }
    panelPending = panelShown = false;
    clearTrackingHistory();
    spaceWarpFailed      = false;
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
        onGraphicsQueue([&] { return guarded("xrDestroySession", [handle] { return xrDestroySession(handle); }); });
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
    VR_GPUStep("OpenXR: %s", text);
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
    graphics                                                = Graphics{};
    quest                                                   = QuestExtensions{};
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
    // The Android loader must be initialised before asking which graphics bindings are offered.
    if (!initAndroidLoader())
    {
        return false;
    }
    za::Vector<const char*>        extensions{XR_KHR_ANDROID_CREATE_INSTANCE_EXTENSION_NAME};
    XrInstanceCreateInfoAndroidKHR androidInfo{XR_TYPE_INSTANCE_CREATE_INFO_ANDROID_KHR};
    androidInfo.applicationVM       = androidLoader.vm;
    androidInfo.applicationActivity = androidLoader.activity;
    const void* const platformNext  = &androidInfo;
    #else
    za::Vector<const char*> extensions;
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
    bool enable1 = false;
    bool enable2 = false;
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
        if (!ZA_STRCMP(p.extensionName, XR_KHR_VULKAN_ENABLE2_EXTENSION_NAME))
        {
            enable2 = true;
        }
        if (!ZA_STRCMP(p.extensionName, XR_KHR_VULKAN_ENABLE_EXTENSION_NAME))
        {
            enable1 = true;
        }
        if (!ZA_STRCMP(p.extensionName, XR_KHR_VULKAN_SWAPCHAIN_FORMAT_LIST_EXTENSION_NAME))
        {
            extensions.pushBack(XR_KHR_VULKAN_SWAPCHAIN_FORMAT_LIST_EXTENSION_NAME);
            graphics.lists = true;
        }
        if (!ZA_STRCMP(p.extensionName, XR_KHR_SWAPCHAIN_USAGE_INPUT_ATTACHMENT_BIT_EXTENSION_NAME))
        {
            extensions.pushBack(XR_KHR_SWAPCHAIN_USAGE_INPUT_ATTACHMENT_BIT_EXTENSION_NAME);
            graphics.input = true;
        }
    #ifdef XR_META_vulkan_swapchain_create_info
        if (!ZA_STRCMP(p.extensionName, XR_META_VULKAN_SWAPCHAIN_CREATE_INFO_EXTENSION_NAME))
        {
            extensions.pushBack(XR_META_VULKAN_SWAPCHAIN_CREATE_INFO_EXTENSION_NAME);
            graphics.meta = true;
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

    // A runtime started after the device should report its required extension list.
    graphics.enable2 = enable2 && (!qvk_native_device()->device || !enable1);
    if (!enable1 && !enable2 && runtimeAnswered)
    {
        xrruntime::warn("OpenXR: this runtime offers no Vulkan graphics binding.\n");
        lastCheck = XR_ERROR_EXTENSION_NOT_PRESENT;
        return false;
    }
    extensions.pushBack(graphics.enable2 ? XR_KHR_VULKAN_ENABLE2_EXTENSION_NAME : XR_KHR_VULKAN_ENABLE_EXTENSION_NAME);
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
    if (result == XR_ERROR_FORM_FACTOR_UNAVAILABLE && steamVR && patience > 0.f && qvk_native_device()->device)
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

    return graphicsRequirements();
}

bool OpenXrBackend::graphicsRequirements()
{
    const auto load = [this](const char* name, auto& function)
    {
        return check(xrGetInstanceProcAddr(instance, name, reinterpret_cast<PFN_xrVoidFunction*>(&function)), name) &&
               function != nullptr;
    };
    PFN_xrGetVulkanGraphicsRequirementsKHR requirements{};
    XrGraphicsRequirementsVulkanKHR        versions{XR_TYPE_GRAPHICS_REQUIREMENTS_VULKAN_KHR};
    const char* name = graphics.enable2 ? "xrGetVulkanGraphicsRequirements2KHR" : "xrGetVulkanGraphicsRequirementsKHR";
    if (!load(name, requirements) || !check(requirements(instance, systemId, &versions), name))
    {
        return false;
    }
    const auto low  = versions.minApiVersionSupported;
    const auto high = versions.maxApiVersionSupported;
    xrruntime::note("OpenXR: Vulkan %u.%u to %u.%u, XR_KHR_vulkan_enable%s\n",
                    XR_VERSION_MAJOR(low),
                    XR_VERSION_MINOR(low),
                    XR_VERSION_MAJOR(high),
                    XR_VERSION_MINOR(high),
                    graphics.enable2 ? "2" : "");
    if (graphics.enable2)
    {
        return load("xrGetVulkanGraphicsDevice2KHR", graphics.pick2) &&
               load("xrCreateVulkanInstanceKHR", graphics.makeInstance) &&
               load("xrCreateVulkanDeviceKHR", graphics.makeDevice);
    }

    if (!load("xrGetVulkanGraphicsDeviceKHR", graphics.pick))
    {
        return false;
    }
    for (int d = 0; d < 2; ++d)
    {
        const char* request = d ? "xrGetVulkanDeviceExtensionsKHR" : "xrGetVulkanInstanceExtensionsKHR";
        PFN_xrGetVulkanInstanceExtensionsKHR query{};
        za::U32                              size{};
        if (!load(request, query) || !check(query(instance, systemId, 0, &size, nullptr), request) || size > 65536)
        {
            return false;
        }
        auto& names = graphics.required[d];
        names.resize(size + 1, '\0');
        if (size && !check(query(instance, systemId, size, &size, names.data()), request))
        {
            return false;
        }
        for (char& ch : names)
        {
            if (ch == ' ')
            {
                ch = '\0';
            }
        }
    }
    return true;
}

VkPhysicalDevice OpenXrBackend::graphicsDevice(VkInstance vkInstance)
{
    VkPhysicalDevice gpu{};
    const XrVulkanGraphicsDeviceGetInfoKHR info{XR_TYPE_VULKAN_GRAPHICS_DEVICE_GET_INFO_KHR, nullptr, systemId, vkInstance};
    const XrResult result = graphics.enable2 ? graphics.pick2(instance, &info, &gpu)
                                             : graphics.pick(instance, systemId, vkInstance, &gpu);
    return check(result, "OpenXR graphics device") ? gpu : VK_NULL_HANDLE;
}

bool OpenXrBackend::checkDevice()
{
    const qvk_native& vk = *qvk_native_device();
    // An XR session can restart on the same pair, but enable2 cannot adopt a device made by the window.
    if (graphics.enable2 && (!vk.xr_instance || !vk.xr_device))
    {
        xrruntime::warn(
            "OpenXR: this runtime requires Vulkan creation through OpenXR. Restart the game with the headset on.\n");
        graphics.restart = true;
        return false;
    }
    if (graphicsDevice(vk.instance) != vk.gpu)
    {
        xrruntime::warn("OpenXR: the headset needs a different GPU. Restart the game with the headset on.\n");
        graphics.restart = true;
        return false;
    }
    for (int d = 0; d < 2; ++d)
    {
        const auto& names = graphics.required[d];
        for (za::SizeT pos = 0; pos < names.size();)
        {
            const char* name = names.data() + pos;
            if (*name && !qvk_native_extension(d != 0, name))
            {
                xrruntime::warn("OpenXR: Vulkan %s lacks %s. Restart the game with the headset on.\n",
                                d ? "device" : "instance",
                                name);
                graphics.restart = true;
                return false;
            }
            pos += ZA_STRLEN(name) + 1;
        }
    }
    return true;
}

void OpenXrBackend::installHooks()
{
    qvk_device_hooks hooks{};
    hooks.ctx  = this;
    hooks.pick = [](void* ctx, VkInstance vkInstance)
    { return static_cast<OpenXrBackend*>(ctx)->graphicsDevice(vkInstance); };
    if (graphics.enable2)
    {
        hooks.xr_vulkan2    = true;
        hooks.make_instance = [](void* ctx, const VkInstanceCreateInfo* info, VkInstance* out)
        {
            auto& xr = *static_cast<OpenXrBackend*>(ctx);
            const XrVulkanInstanceCreateInfoKHR
                ci{XR_TYPE_VULKAN_INSTANCE_CREATE_INFO_KHR, nullptr, xr.systemId, 0, qvk_native_device()->getproc, info, nullptr};
            VkResult result = VK_ERROR_INITIALIZATION_FAILED;
            return xr.check(xr.graphics.makeInstance(xr.instance, &ci, out, &result), "xrCreateVulkanInstanceKHR")
                       ? result
                       : VK_ERROR_INITIALIZATION_FAILED;
        };
        hooks.make_device = [](void* ctx, VkPhysicalDevice gpu, const VkDeviceCreateInfo* info, VkDevice* out)
        {
            auto& xr = *static_cast<OpenXrBackend*>(ctx);
            const XrVulkanDeviceCreateInfoKHR
                ci{XR_TYPE_VULKAN_DEVICE_CREATE_INFO_KHR, nullptr, xr.systemId, 0, qvk_native_device()->getproc, gpu, info, nullptr};
            VkResult result = VK_ERROR_INITIALIZATION_FAILED;
            return xr.check(xr.graphics.makeDevice(xr.instance, &ci, out, &result), "xrCreateVulkanDeviceKHR")
                       ? result
                       : VK_ERROR_INITIALIZATION_FAILED;
        };
    }
    else
    {
        hooks.extensions = [](void* ctx, bool device, const char** out, int max)
        {
            const auto& names = static_cast<OpenXrBackend*>(ctx)->graphics.required[device];
            int         count{};
            for (za::SizeT pos = 0; pos < names.size() && count < max;)
            {
                const char* name = names.data() + pos;
                if (*name)
                {
                    out[count++] = name;
                }
                pos += ZA_STRLEN(name) + 1;
            }
            return count;
        };
    }
    qvk_device_hooks_add(&hooks);
}

// No window yet. Leave a cold SteamVR's waiting panel and the normal runtime/layer
// fallback to start(), which can also bring up a headset connected later.
bool OpenXrBackend::prepare()
{
    xrruntime::beginLog();
    xrruntime::loaderDebug();
    const auto plan = xrruntime::plan();
    if (plan.attempts.empty())
    {
        return false;
    }
    currentAttempt = plan.attempts[0];
    if (xrruntime::simulatedFailure(currentAttempt) ||
        (xrruntime::isSteamVR(currentAttempt) && !xrruntime::steamVrProcesses().server))
    {
        return false;
    }
    xrruntime::use(plan, currentAttempt);
    graphics.prepared = createInstance() && createSystem();
    return graphics.prepared;
}

bool OpenXrBackend::createSession()
{
    if (!checkDevice())
    {
        return false;
    }
    const auto& vk = *qvk_native_device();
    const XrGraphicsBindingVulkanKHR
        binding{XR_TYPE_GRAPHICS_BINDING_VULKAN_KHR, nullptr, vk.instance, vk.gpu, vk.device, vk.family, 0};
    step("xrCreateSession (Vulkan queue family %u, queue 0)", vk.family);
    const char* const   bindingName = "xrCreateSession";
    XrSessionCreateInfo info{XR_TYPE_SESSION_CREATE_INFO};
    info.next                = &binding;
    info.systemId            = systemId;
    const XrInstance inst    = instance;
    XrSession        made    = XR_NULL_HANDLE;
    const XrResult   created = onGraphicsQueue([&]
    { return guarded("xrCreateSession", [inst, &info, &made] { return xrCreateSession(inst, &info, &made); }); });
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
    sessionRunning = check(onGraphicsQueue([&] { return xrBeginSession(session, &beginInfo); }), "xrBeginSession");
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
                        check(onGraphicsQueue([&] { return xrEndSession(session); }), "xrEndSession");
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

namespace
{
struct Prepared
{
    za::UniquePtr<oxr::OpenXrBackend> backend;
};
mem::Device<Prepared> prepared;
} // namespace

void prepareOpenXr()
{
    auto backend = za::makeUnique<oxr::OpenXrBackend>();
    if (backend->prepare())
    {
        backend->installHooks();
        prepared.backend = ZA_MOVE(backend);
    }
}

void discardPreparedOpenXr()
{
    prepared.backend.reset();
}

za::UniquePtr<Backend> makeOpenXrBackend()
{
    if (prepared.backend)
    {
        return ZA_MOVE(prepared.backend);
    }
    return za::makeUnique<oxr::OpenXrBackend>();
}

} // namespace qvr

#else

namespace qvr
{

void prepareOpenXr()
{
}
void discardPreparedOpenXr()
{
}
za::UniquePtr<Backend> makeOpenXrBackend()
{
    return nullptr;
}

} // namespace qvr

#endif
