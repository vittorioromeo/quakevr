// vr_gatetransition.hpp -- from one level to the next (hubgate, mapfade; docs/vr-port/archive/ROUND28.md): the view is covered,
// the map loads under the cover, and the cover goes. The hub's portal and every other way the game itself changes level.
//
// - Stepping: the load's command is put off (defer; vr_gate_transition_in seconds). The hub's portal: the picture the
//   arch shows (vr_gatepicture.hpp) grows from it over the view. With no picture (the Quest; a campaign not entered yet)
//   the view fades to the portal's violet. Any other way out (an exit, an episode's gate, the intermission's end, a
//   hub's button): the portal's rim and its sparks open ahead over a fade to black.
// - Holding: the command runs. Nothing is drawn (the load blocks the main thread): the window keeps its last frame. The
//   headset is given the eyes' last images again, where they were in the room (Backend::holdEyes; the runtime goes on
//   turning them with the head): for every frame begun meanwhile (holdFrame: one ended with no layer is black, and stays
//   up while the load blocks) and ten times a second from inside the load (VR_LoadPump). A load over a second shows its
//   panel: small, low in the window; in the headset before those images.
// - Melting: the new map's first frames under the cover; then it goes (vr_gate_transition_out seconds). The picture is
//   drawn from the eye's own angles and field of view, so it lies on the map.
// - Leaving: no map came (refused, missing, a failed spawn): the cover fades at once. Whatever happens, frames drawn
//   end it: never by a load's success alone.
//
// In a headset nothing zooms or turns by itself: the picture stands in the room with the arch, each eye sees it in depth,
// and the play space arrives turned so that it goes on the same way there (arrivalSpace).
// An exit with an intermission (VR_LevelExitFade, vr_levelexit.cpp) covers the cut to its camera first, with no command:
// the intermission fades up from the black, and its end is a way out as any other.
//
// One player alone, no splitscreen, no demo; `map`, a save loaded, a death's restart are as before.
#pragma once

#include <glm/vec3.hpp>

namespace qvr
{
class Backend;
}

namespace qvr::gatetransition
{

void registerCommands();   // vr_gate_step, vr_gate_wait, vr_gate_done
void precompilePrograms(); // gfx::precompilePrograms, at start-up: no compile in the step

// changelevel, map, load, vr_campaign_select and the like, about to run (Cmd_Argv: the command): true, put off until
// the view is covered (it runs again then).
[[nodiscard]] bool defer();

[[nodiscard]] bool covers();    // the load runs under the cover: no "Loading..." notice, a small panel
void               holdFrame(); // Holding: a headset's frame begun and not drawn ends with the eyes' last images
[[nodiscard]] bool holdOrFill(Backend& be); // those images for this frame, or the cover's colour where they can't be held
[[nodiscard]] float     archGlow(); // how strong the arch's edge glows: gone as the rim opens (one line, never two)
[[nodiscard]] float     hudShare(); // how much of the flat visor shows: it fades out while the view is covered
[[nodiscard]] glm::vec3 colour();   // the cover's where the headset's last frame can't be held: the violet, or black

// VR_OnSetAngle, the server's `yaw` for the player: true, the play space's turn to arrive with (else the head faces `yaw`).
[[nodiscard]] bool arrivalSpace(float yaw, float& spaceYaw);

// An eye's scene drawn into `fbo` (VR_RenderView, before its glow and post-process): the cover over it.
void drawEye(int eye, unsigned fbo, int x, int y, int width, int height);

} // namespace qvr::gatetransition
