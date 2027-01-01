// vr_dynres.hpp -- dynamic resolution (vr_dynres): the eyes' render scale driven by their measured GPU time, so a GPU
// short of the headset's refresh rate holds it.
//
// The eyes' GPU time (the timestamps for the eyes, including a single multiview pass,
// read back a few frames late) is compared with a budget, vr_dynres_target of the headset's display
// period. The scale moves between vr_dynres_min and its ceiling (vr_dynres_max; below 0, the default: Render Scale, so a
// GPU with headroom renders exactly as without it) in buckets of 0.05 down from the ceiling. The eyes' targets (and
// what is sized by them: the resample target, the glow's chain, TAA's history, the particles', the haze's copies) are
// allocated once at the ceiling (allocationScale) and a bucket draws their bottom left part (stereo::ViewSize: every pass
// reads its drawn size and keeps to it), so a step makes nothing again, in the frame that is over budget; only the
// ceiling's own change (vr_dynres_max, Render Scale, turning it on or off) does (as moving the Render Scale slider remakes
// them). The ceiling's memory is held throughout, also while the bucket is lower. Each frame's time is read
// against the scale that frame was drawn at (pixels go with its square), so the latency does not make it overshoot.
// Down is fast: two frames in a row over the budget drop it at once to the bucket that fits, as far as needed. Up is
// slow: one bucket at a time, only once the slower average says the next one fits within 85 % of the budget, a second
// after a drop and half a second after a rise; the gap between the two is the hysteresis that keeps it from pumping.
// The resample to the headset's size is the existing upscaler's (vr_upscale), TAA's when it is on.

#pragma once

#include "r_passes.h"

namespace qvr::dynres
{

// The scale the eyes are drawn at this frame (vr_render_scale's when off or not in VR), within 0.25..2.
[[nodiscard]] float scale();

// The scale the eyes' targets are allocated at: the ceiling while on (scale() is never above it), else scale(). A
// bucket change draws a smaller or larger part of the same targets (stereo::ViewSize); only the ceiling's own change
// (vr_dynres_max, Render Scale) or turning it on or off makes them again.
[[nodiscard]] float allocationScale();

// How many times the bucket changed so far (the tests').
[[nodiscard]] int changes();

// An eye's size at `scale` for an eye image of `image` pixels (a side), within `max` (0: none) and at least 16:
// scaledEyeSize's (vr_backend.hpp) at scale(), the eyes' targets' at allocationScale().
[[nodiscard]] int eyeSize(int image, int max, float scale);

// At a frame's eyes (VR_RenderView): notes the scale this frame is drawn at (its frame serial, profile.cpp's).
void beginFrame();

// A frame's eyes' GPU time, read back (vr_profile.cpp): `serial` the frame's, `eyesMs` its eyes' (0: none drawn).
void gpuFrame(unsigned long long serial, double eyesMs);

// The status box's line ("Dynamic res x0.85 of 1.00, GPU 6.1 of 7.9 ms"); false while off.
[[nodiscard]] bool statusLine(char* out, int size);

// vr_dynres_test_load: an artificial GPU cost in the eye being drawn (Debug > Profiling), a full-view pass that costs
// this many units of work a pixel (it changes no pixel), to test the controller without a heavy scene. Into the pass
// `c` (OpenGL: null, into the eye's composite), over the view's v.width x v.height. Negative: that load for one frame
// (its two eyes), a spike, then 0.
void testLoad(qvk_cmd* c, const r_view_t& v);

// The per-map rules (questdefaults, his call 2026-12-07 on deepquest P8; the Quest's values, none on a PC): the hub
// (vrstart) lowers the floor to vr_dynres_min_hub, Arcane Dimensions' maps cap Render Scale at vr_render_scale_ad_max.
// Worked out each frame from the map played (nothing written into the player's settings: the next map has its own).
enum class MapRule
{
    None,
    Hub,
    ArcaneDimensions,
};
[[nodiscard]] MapRule ruleFor(const char* map, bool adCampaign);

// What the rules give now (vr_dynres_rules): the rule, the floor outside fights, the ceiling.
struct RuleState
{
    MapRule rule{MapRule::None};
    float   floor{0.f}, ceiling{0.f};
};
[[nodiscard]] RuleState ruleState();

// The display's refresh rate to ask the runtime for (0: its own): vr_xr_refresh_rate, on a big map at most
// vr_xr_refresh_rate_big. Between two maps the last one's.
[[nodiscard]] float refreshRate();

// Registers vr_dynres_rules (Debug > Profiling: the map's rule, the floor and the ceiling now; with expected values, a
// PASS/FAIL line for the tests: Misc/quakevr/questdefaults_test.sh). Client init.
void init();

} // namespace qvr::dynres
