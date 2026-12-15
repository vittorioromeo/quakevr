// vr_main.hpp -- access to the VR module's per-frame state from other VR sources.

#pragma once

#include "Zancle/String/String.hpp"
#include "Zancle/Container/Vector.hpp"

namespace qvr
{

// vr_backend.hpp's (includes-5: declared only, so that a file asking vrActive() needs neither glm nor the backend; a
// file that reads tracking() or frameState() includes vr_backend.hpp)
struct TrackingState;
struct FrameState;
class Backend;

// Tracking from the running backend, or a fixed standing pose (the mock backend's) when VR is
// off: the Quake VR progs always need hands, even when played on a flat screen.
[[nodiscard]] const TrackingState& tracking();

// Bumped by every map load (R_NewMap): per-map data keyed on cl.worldmodel alone would outlive a map loaded again
// into the same model (the same name from another file: vr_relit_maps switched, or the original vs the re-release).
#if !defined(QVR_SERVER_TU) && !defined(QVR_SHARED_TU)
[[nodiscard]] int worldGeneration();
#endif

// The current seat plays in the headset: a headset session is up and the current seat is not the flat-screen player
// of mixed seats (SPLITSCREEN.md, "Mixed VR + flat seats": seat 0 in the headset, the desk seat on the desktop window,
// playing as flatscreen play does). With no desk seat (the opt-in off) the same as headsetUp().
[[nodiscard]] bool vrActive();

// A headset session is up, whichever seat is current: the frame's pacing, the mirror, the runtime's own needs.
[[nodiscard]] bool headsetUp();

// The game's desktop window lacks the keyboard's focus (another program's window in front), or
// vr_debug_window_unfocused says so; a test run's hidden window (QVR_TEST_BACKGROUND) counts as focused.
[[nodiscard]] bool windowUnfocused();

// The desktop window's presents since the last take (VR_SkipSwap, VR_MirrorPresented): those made and how long the
// swap took, those left out (vr_mock_fast's, the unfocused mirror's, vr_window_unfocused_rate 0, the focused one's
// vr_mirror_hz), and the present rate's cap the last frame had (0: none). For the OpenXR timing line.
struct MirrorPresents
{
    int    presented{0};
    int    skipped{0};
    double swapMsSum{0.0};
    double swapMsMax{0.0};
    double capHz{0.0};
};
[[nodiscard]] MirrorPresents takeMirrorPresents();

// Nothing of the desktop window can be seen: it is minimized or hidden (SDL's flags), or vr_debug_window_hidden says
// so. A test run's never-shown window (QVR_TEST_HIDDEN) counts as shown: its screenshots read what is drawn. Not a
// window covered by others: OBS's Window Capture records a covered window (vr_spectator_skip_hidden).
[[nodiscard]] bool windowNotVisible();

// The running backend (null when VR is off) and its current frame.
[[nodiscard]] Backend* backend();
// A backend (re)start asked for (start-up, a vr_backend change) and not yet made: it happens at the next frame's start.
[[nodiscard]] bool backendRestartPending();
// The start-up's shader compile (vr_shaderload.cpp): the backend started before the configs, so the headset shows the
// loading panel instead of the runtime's dots; once a run, at the first frame, with no backend yet. True if one runs.
// The configs then keep it (vr_enabled 1, the same backend) or restart it as usual.
bool startForLoading();
// A map load's long wait (vr_shaderload.cpp VR_MapLoadingFrame): a frame of the backend's for the loading panel, the
// one the host frame began if it is still open, else a new one. False: none (no backend, the session not running).
[[nodiscard]] bool              loadingFrameBegin();
[[nodiscard]] const FrameState& frameState();

// QVR round 21: the frames' rate and cost, averaged over half a second, for the wrist gadget's FPS counter
// (vr_gadget_fps): frames a second (from the frames' periods), the CPU's work a frame (the host frame less the
// runtime's and the swap's waits: the memory log's busy_ms) and the eyes' GPU time a frame (its gpu_eyes_ms; -1 while
// none has been read back), from the phases timed every frame anyway (vr_profile.hpp). False until the first half
// second is in. Call it once a frame while it is shown.
struct FrameRate
{
    float fps{0.f};
    float cpuMs{0.f};
    float gpuMs{-1.f};
};
[[nodiscard]] bool frameRate(FrameRate& out);

// The menu's status box's lines (vr_menu_status): VR, mock VR or flat; the runtime; the resolution rendered; the target
// rate; the frames a second and the CPU's and GPU's work; the RAM and VRAM held. Once a frame while it is shown.
void statusLines(za::Vector<za::String>& out);
// Its eye lines (vr_status prints them too): the size rendered, as the runtime's times Eye Image Size times Render
// Scale; the panel (vr_xr_panel, or by the headset's name) and the runtime's and the eyes' shares of its pixels; a
// warning over vr_xr_res_warn (lines beginning with '!').
void eyeSizeLines(const Backend& b, za::Vector<za::String>& out);

// The runtime's own menu has the focus (or vr_debug_runtime_menu), and a single player game is paused for it
// (vr_xr_unfocused_pause): as of this frame's VR_BeginFrame.
[[nodiscard]] bool runtimeMenuOpen();
[[nodiscard]] bool runtimeMenuPaused();

} // namespace qvr
