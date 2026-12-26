// vr_fgfx.hpp -- force grab's look (vr_wpnforcegrab.qc does the grabbing): the object a hand
// points at glows softly round its edges (vr_forcegrab_outline), fading in and out; a faint beam
// runs from the hand to it; locked on, a crackling tendril of energy joins them; pulled, the tendril
// follows the object and it leaves a sparkling trail. The server sends each hand's target and state
// (STAT_QVR_FGMAIN, STAT_QVR_FGOFF: entity * 4 + state). All in the force grab's hue
// (vr_forcegrab_hue; by default the player's, vr_hue.hpp).

#pragma once

#include <glm/vec3.hpp>
#include <glm/gtc/quaternion.hpp>
#include "q_defs.h"
#include "render.h"
#include "vr_hands.hpp"

namespace qvr::fgfx
{

// Once a frame, before the eyes: fades the glows, queues the beams and the trail.
// `flat`: flatscreen play's view (vr_view.cpp), the beams drawn in the scene's translucent pass.
void queue(const hands::State& s, bool flat = false);

// How much `e` glows (0..1), for the renderers.
[[nodiscard]] float entityGlow(const entity_t* e);

// The glow's colour (the force grab's hue: vr_forcegrab_hue, by default vr_player_hue).
[[nodiscard]] glm::vec3 glowColor();

// Hand `hand`'s (0 off, 1 main) force grab as the server sends it: its object's entity, its state (1 aimed at, 2 locked
// on, 3 flying to the hand) and the point it is taken by (its middle as drawn; a weapon its handle). False: none.
[[nodiscard]] bool handTarget(int hand, int& ent, int& state, glm::vec3& at);

// The thing hand `hand` reaches for by H, to take it by hand (QC VR_FlatGrab_StartReach: the same stat, state 0: no
// force grab, so none of its look), and the point it is taken by. False: none.
[[nodiscard]] bool placeOf(int ent, glm::vec3& pos, glm::quat& rot); // where an entity is drawn, its origin and turn
[[nodiscard]] bool reachSpot(int hand, glm::vec3& at); // the spot on a living enemy H's hand reaches for (false: none)
[[nodiscard]] bool reachTarget(int hand, int& ent, glm::vec3& at);

// Where a thing just sent flying lay (its middle, by the server's update before this one): read as handTarget first says 3.
[[nodiscard]] glm::vec3 setOffFrom(int ent);

// Where the effects start from on hand `hand`: its palm (hands::palmPoint, the empty jointed hand's), not a point ahead
// of the hand's own (his note 2026-11-10: the effect began above the hand).
[[nodiscard]] glm::vec3 palmOrigin(const hands::State& s, int hand);

} // namespace qvr::fgfx
