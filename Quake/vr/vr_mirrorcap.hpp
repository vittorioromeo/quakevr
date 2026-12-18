// vr_mirrorcap.hpp -- the desktop window's presents in VR while another program's window has the focus
// (vr_window_unfocused_rate 0, automatic): as when focused, unless the GPU driver holds them. Some drivers cap a
// background window's frame rate (NVIDIA's Background Application Max Frame Rate) by making its present wait, which held
// the headset's frames to that rate (10 fps, then Virtual Desktop stopped the session: archive/ROUND22.md, "The game
// window losing focus in VR"). The wait shows in the swap itself or, the driver working on its own thread, in the next
// frame's end call (xrEndFrame). The watch times both:
//   Watching  the focused window's rule. heldNeeded presents in a row held, evenly spaced: suspected.
//   Trial     no present for trialFrames frames. The frames no faster without them (a slow GPU, a hitch): not a cap, the
//             rule again, and no new suspicion for a while.
//   Capped    presents spaced a little wider than the cap, which never wait. Now and then a probe: one present a few ms
//             sooner than the cap allows. Not held: the cap is gone, Watching again. Presents held although
//             spaced so: no cap after all, Watching, no new suspicion for a while.
// The cap found is remembered: the next loss of the focus starts Capped, with a probe at once.
#pragma once

namespace qvr::mirrorcap
{

// Each frame, before its present is decided (VR_SkipSwap; now: Sys_DoubleTime). on: the automatic rule counts (VR up,
// the window unfocused).
enum class Pace
{
    Rule,    // the focused window's rule decides
    Skip,    // no present this frame
    Present, // a present this frame (Capped)
};
[[nodiscard]] Pace frame(double now, bool on);

// The window's swap, from start to done, and each VR frame's end call (both backends), done now.
void presented(double start, double done);
void frameEnded(double endMs, double now);

// The cap held to now (Hz; 0 none), and the presents a second made under it.
[[nodiscard]] double capHz();
[[nodiscard]] double presentHz();

// The Recording page's lines (40 characters at most): what the window does without the focus, and, for a cap, what to
// do about it (line 0 and 1).
[[nodiscard]] const char* statusLine();
[[nodiscard]] const char* adviceLine(int line);

// vr_debug_clock's part: the state, the held presents since the focus was lost and how long the cap took to find.
[[nodiscard]] const char* debugLine();

// Tests: vr_debug_mirror_bgcap's wait, acted out in the swap (a negative one: in the end call), and
// vr_debug_swap_hitch's. behind: VR up, the window unfocused.
void              debugSwapWait(bool behind);
void              debugEndWait();
void              debugHitch(double ms, int swaps);
void              forget(); // as if the game had just started
[[nodiscard]] int told();   // the caps told to the player since the start
void              test();   // vr_mirrorcap_test (vr_mirrorcap_test.cpp)
void debugProbe(); // vr_debug_mirror_probe [forget]: the next probe now; forget: as if the game had just started
// Waits (the high-resolution timer, then a spin) until the time (Sys_DoubleTime) and returns it then.
double waitUntil(double until);

} // namespace qvr::mirrorcap
