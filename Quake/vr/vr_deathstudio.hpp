#pragma once

// vr_deathstudio.hpp -- the Death Studio (vr_deathstudio.cpp; docs/vr-port/DEATHSTUDIO.md): the humanoids' active-ragdoll
// deaths (vr_ragactive.cpp) seen and tweaked in an ImGui window over flat-screen play, in the test hall (vrtesthall: a
// floor, a wall, a ledge, a pool): a humanoid, a place, a cause and where it strikes; Play / Replay (the same seed) /
// a seed of its own; slow motion, pause and step; an orbit camera; an overlay of the behaviours that ran and the
// channels' strengths over time; the global multipliers (vr_ragdoll_active_death_*) and each behaviour's settings.

namespace qvr::deathstudio
{

void               init();  // the command: vr_deathstudio [open|close|toggle|test|play [cause]|replay|shot <cause> <s>]
void               frame(); // vr_main's client frame, with the other ImGui tools (it closes when one of them opens)
void               shutdown(); // closed (the input grab, the time scale and the pause given back)
[[nodiscard]] bool open();
// VR_RagtoolHolds (Host_ServerFrame): the game held still while the studio is paused (its single steps run).
[[nodiscard]] bool holds();
// VR_RagtoolOverlay: the debug lines drawn over the flat view while the studio is open.
[[nodiscard]] bool linesOn();
// The view's debug draws (vr_view.cpp, with ragtool::draw): the subject's skeleton and targets, the blow's arrow.
void draw();
// V_CalcRefdef (VR_DeathStudioView, last): the orbit camera round the subject while the window is open. False: left.
bool cameraView(float* vieworg, float* viewangles);

} // namespace qvr::deathstudio
