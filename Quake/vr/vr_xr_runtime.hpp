// vr_xr_runtime.hpp -- which OpenXR runtime the OpenXR backend loads (vr_xr_runtime), and in what order it tries the
// others when that one fails (Auto).
//
// The loader loads the runtime named by XR_RUNTIME_JSON, or the system's active one
// (HKLM\SOFTWARE\Khronos\OpenXR\1\ActiveRuntime); the installed ones are listed under ...\AvailableRuntimes. Auto
// (vr_xr_runtime 4, the default) picks the one whose app is running: Virtual Desktop's Streamer -> VDXR, SteamVR's
// vrserver/vrmonitor -> SteamVR, Meta's OVRServer_x64 -> Meta's runtime; then the system's active runtime, then the
// other installed ones. While the Streamer runs, Virtual Desktop's own OpenXR runtime setting (its StreamerSettings.json)
// set to SteamVR puts SteamVR first, VDXR next. The loader unloads a runtime when its last instance is destroyed and
// reads XR_RUNTIME_JSON again at the next xrCreateInstance, so the backend tries them in turn in one process (verified
// with the fake runtime, Misc/quakevr/fakexr; docs/vr-port/TESTING.md, "OpenXR runtime choice").

#pragma once

#include "vr_xr_log_paths.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/String/String.hpp"

namespace qvr::xrruntime
{

// One runtime to try: its manifest (empty: the loader's own choice, the system's active runtime), what it is, and why
// it is tried.
struct Attempt
{
    za::String manifest;
    za::String label;  // "Virtual Desktop (VDXR)", "SteamVR", "Meta (Oculus)", or the manifest's file name
    za::String reason; // "Streamer running", "the system's active runtime"...
};

struct Plan
{
    za::Vector<Attempt> attempts;                // in order (at least one)
    bool                keepEnvironment = false; // XR_RUNTIME_JSON was set outside the game: left as it is
    bool                fallback        = false; // on to the next when one fails (Auto)
    za::String          summary;                 // "Auto: Virtual Desktop (VDXR) - Streamer running"
    za::String          mode;                    // "Auto", "System default"... (or "XR_RUNTIME_JSON")
};

// vr_xr_runtime_explain; and XR_RUNTIME_JSON as the game was started with it (before the backend first sets it).
void registerCommands();

// What vr_xr_runtime and the system say now (reads the registry and the running processes, or vr_xr_test_*'s).
[[nodiscard]] Plan plan();

// XR_RUNTIME_JSON for the attempt, and the implicit API layers' switches (before xrCreateInstance). layersOff: every
// layer that has a switch turned off until the next use(), whatever vr_xr_api_layers says.
void use(const Plan& plan, const Attempt& attempt, bool layersOff = false);

// The implicit API layers on now, by name: those use(..., true) turns off, and those it can't (the manifest has no
// disable_environment). Windows only: empty elsewhere.
struct LayersOn
{
    za::Vector<za::String> switchable;
    za::Vector<za::String> fixed;
};
[[nodiscard]] LayersOn   layersOn();
[[nodiscard]] za::String namesOf(const za::Vector<za::String>& layers, const char* separator = ", ");

// The attempt fails without loading anything (vr_xr_test_fail; in the test environment, no manifest).
[[nodiscard]] bool simulatedFailure(const Attempt& attempt);

// First failed runtime tried on this start. Menu lines: reason, advice, diagnostic.
void reportFailure(const Attempt& attempt, const char* stage, const char* reason, const char* advice, int result, unsigned fault);
[[nodiscard]] const char* failureLine(int line);

// The outcome of the backend's start, shown in Options > Headset under OpenXR Runtime: the attempt that started
// (its index in the plan), or none (-1).
void setOutcome(const Plan& plan, int started);

// That line ("" before the backend first started).
[[nodiscard]] const char* statusLine();

// The log of the backend's starts, <game folder>/qvr_openxr.txt (rewritten at the game's first start, added to at each
// restart; each line written at once, so a crash loses none): the command line, XR_RUNTIME_JSON as the game started,
// vr_xr_runtime_explain's report, each attempt (XR_RUNTIME_JSON set, the runtime the loader loaded, the call that
// failed), the outcome, the stops.
// See vr_xr_log_paths.hpp.

// A start begins: the log's header and vr_xr_runtime_explain's report.
void beginLog();

// To the console and the log (once a start began).
void note(const char* format, ...);
void warn(const char* format, ...);

// To the log only.
void logLine(const char* text);

// After xrCreateInstance: the runtime the loader loaded (xrGetInstanceProperties' name), and whether it is the
// attempt's (its manifest's library loaded), else a warning.
void loaded(const Attempt& attempt, const char* runtimeName);

// Before a runtime is unloaded (the backend's stop): the graphics DLLs it may have loaded (d3d11.dll, dxgi.dll,
// d3d12.dll, vulkan-1.dll) kept loaded for good, as the GPU driver may still use them (VDXR's d3d11.dll: NVIDIA's
// OpenGL driver crashed the game reading it once unloaded).
void keepGraphicsModules();

// For the crash report's VR line: the implicit API layers (on/off) and the known overlays' DLLs in the game.
// (vr_xr_runtime_explain and each start's log list them in full: every layer's library, every other program's DLL.)
// vr_xr_api_layers 0: use() turns each implicit layer off by its manifest's disable_environment variable.
[[nodiscard]] za::String layersAndOverlays();

// The attempt is SteamVR's (its manifest steamxr_win64.json).
[[nodiscard]] bool isSteamVR(const Attempt& attempt);

// SteamVR's programs running now: its server or window, and its compositor, which it starts once it has a headset.
struct SteamVrProcesses
{
    bool server     = false;
    bool compositor = false;
};
[[nodiscard]] SteamVrProcesses steamVrProcesses();

// vr_xr_debug 1: XR_LOADER_DEBUG=all (unless set outside the game), before VR starts (Linux: before video init too).
// The loader reads it at its first message, so it counts from the next game start when the loader already spoke.
void loaderDebug();

// Linux: the OpenXR loader's (and the runtime's) stdout and stderr while it loads a runtime (xrEnumerate...,
// xrCreateInstance), caught and written to the start's log as "OpenXR loader output (<call>): ..." lines; a failed
// call's error lines to the console too. The loader writes its errors to stderr only (and with XR_LOADER_DEBUG all its
// messages to stdout), which a player's log never had. (Windows: nothing.) Caught in <game folder>/qvr_openxr_loader.txt
// (loaderOutputPath; its first line names `call`), rewritten each call and kept: a crash or a hang inside the call (the
// game killed) leaves what was caught so far, which the run's incident copies, a bug report and diagnostics mode take
// (vr_runlogs.cpp, sources). Meanwhile the terminal's own stdout and stderr: VR_TerminalFd.
void captureLoaderOutput(const char* call);
void endLoaderOutput(const char* call, bool failed);

// xrCreateInstance failed with XR_ERROR_RUNTIME_UNAVAILABLE: what to try, for the attempt's runtime (SteamVR on Linux:
// start it first, the Flatpak's /dev/shm, the logs to read, the other runtimes).
void runtimeUnavailable(const Attempt& attempt);

// Linux, before SDL's video init (VID_Init; the config's vr_xr_runtime* read first): when a runtime the start would try
// is SteamVR (whose OpenXR has the GLX binding only, no XR_MNDX_egl_enable), an X server is there (DISPLAY: X11 or
// XWayland) and the player set no SDL video driver or EGL variable, SDL is asked for X11 with GLX (SDL_VIDEODRIVER=x11,
// SDL_VIDEO_X11_FORCE_EGL=0, and SDL3's SDL_VIDEO_DRIVER, SDL_VIDEO_FORCE_EGL for sdl2-compat). What it did goes to the
// console and each start's log. Other runtimes bind SDL's context whichever it is (GLX, or EGL with XR_MNDX_egl_enable).
void beforeVideoInit();

} // namespace qvr::xrruntime
