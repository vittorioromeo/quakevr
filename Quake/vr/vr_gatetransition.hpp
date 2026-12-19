// vr_gatetransition.hpp -- stepping into the hub's portal (hubgate; docs/vr-port/ROUND28.md): the way from the hub into
// the campaign it leads to, over the one map load between them.
//
// - Stepping: the load's command is put off (defer; vr_gate_transition_in seconds). On a flat screen the picture the
//   arch shows (vr_gatepicture.hpp) grows from it over the view, turning to face as one arrives. In a headset, or with
//   no picture, the view fades to the portal's violet: nothing moves or zooms there.
// - Holding: the command runs. Nothing is drawn (the load blocks the main thread): the window keeps its last frame, the
//   picture; the headset's compositor keeps the violet. A load over a second shows its panel: small, low in the picture;
//   in the headset before the violet (VR_LoadPump, stereo::fillEyes).
// - Melting: the new map's first frames under the picture, drawn from the eye's own angles and field of view, so it lies
//   on the map; then it dissolves (vr_gate_transition_out seconds). The violet fades.
// - Leaving: no map came (refused, missing, a failed spawn): the cover fades at once. Whatever happens, frames drawn
//   end it: never by a load's success alone.
//
// Only the hub's own portal, one player, no splitscreen; every other level change is as before.
#pragma once

#include <glm/vec3.hpp>

namespace qvr::gatetransition
{

void registerCommands();   // vr_gate_step, vr_gate_wait, vr_gate_done
void precompilePrograms(); // gfx::precompilePrograms, at start-up: no compile in the step

// changelevel, vr_campaign_select and the like, about to run (Cmd_Argv: the command): true, put off until the view is
// covered (it runs again then).
[[nodiscard]] bool defer();

[[nodiscard]] bool      covers();      // the load runs under the cover: no "Loading..." notice, a small panel
[[nodiscard]] bool      violetCover(); // ... and the cover is the violet (a headset, or no picture)
[[nodiscard]] float     hudShare();    // how much of the flat visor shows: it fades out while the view is covered
[[nodiscard]] glm::vec3 violet();      // the portal's, darkened: what the headset holds

} // namespace qvr::gatetransition
