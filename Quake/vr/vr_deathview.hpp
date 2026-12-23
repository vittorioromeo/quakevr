// vr_deathview.hpp -- the death view (vr_death_view; archive/ROUND21.md, "Player ragdolls"): dying (not gibbed), the player's
// body becomes a ragdoll (QC vr_deathdoll.qc spawns it: a body of its own with progs/player.mdl, rigged in
// vr_ragdoll.cpp, ragdolled at once by vr_box3d.cpp as a dead monster's), and the view:
// - 0 Off: as before (no body; the view where the eyes were).
// - 1 Third Person: the view stays where the eyes were; the body lies there to look at, its head on.
// - 2 Immersive: the view in the body's head (its head bone's eyes, headless as drawn for you), your own head's turns
//   and steps on it; for comfort its place is smoothed, it turns with the head only in yaw (vr_death_view_turn: smoothed,
//   at most vr_death_view_turn_speed), never pitches or rolls, and the view fades in from black as it goes there
//   (vr_death_view_fade); the hands and the gear are not drawn.
// All back on respawning or loading a save (health over 0). The owner sees the head of the same
// ragdoll on a remote server if the server marks it in its snapshot. Falls back to Third Person without it.
#pragma once

#include <glm/vec3.hpp>
#include "vr_hands.hpp"

namespace qvr
{
class SeatCtx;
}
namespace qvr::deathview
{
void receiveDoll(const SeatCtx& ctx, int num);
#ifndef QVR_CLIENT_TU
int dollOf(int player, bool* hidden = nullptr);
#endif

// The view of eye `eye` (applyEyeView: `origin` and `angles` from the tracked eye, changed in place while the
// Immersive view holds). Once a frame its state is worked out (the first eye's call).
void eyeView(const hands::State& s, int eye, glm::vec3& origin, glm::vec3& angles);

// A place and a facing by the tracked head (a panel's in front of it) put where the Immersive view has them, changed in
// place while it holds.
void place(const hands::State& s, glm::vec3& origin, glm::vec3& angles);

// Flatscreen play (V_CalcRefdef: VR_FlatDeathView): the same view on the screen. Immersive: in the body's head as the
// headset's is (its place smoothed, its turn in yaw added to the mouse's look, Quake's dead roll gone); Vomit Mode: the
// head's own place and turn, the mouse's look on top. Third Person and Off: the view as it was (Quake's, on the floor).
void flatView(glm::vec3& origin, glm::vec3& angles);

// Down in a co-op arena, looking on through a camera of their own (vr_fallencam.hpp): no death view.
[[nodiscard]] bool lookingOn();

// Whether the Immersive view holds now (the hands and the gear not drawn).
[[nodiscard]] bool immersive();

// Dead, the ragdoll body's eyes as drawn now (its head bone's; the flatscreen third-person camera follows them,
// vr_flattp.cpp). False: alive, no body (vr_death_view 0, gibbed, a remote client) or its head not drawn yet.
[[nodiscard]] bool bodyEyes(glm::vec3& eyes);

// A new map, a disconnect: nothing held.
void clear();

// vr_death_view_status: what the death view does now (tests: Debug > Tests).
void registerCommands();

} // namespace qvr::deathview
