// vr_flamewobble.hpp -- flames stirred by a hand passing them (Vittorio, 2026-10-19: "passing a hand quickly through or
// near a torch or another flame makes the flame lean in the direction the hand moved, as if moving the air").
//
// Each frame the tracked hands' speeds in the room (the play space's own motion left out: walking past a torch does not
// stir it) are read. A hand faster than vr_flame_wobble_speed (m/s) pushes the flames near it: a lean (sideways units
// a unit up) on a damped spring, so the flame swings the hand's way, overshoots a little back and settles in about a
// second. The push grows with the hand's speed and its nearness (none past a reach that grows with the flame's size),
// times vr_flame_wobble_strength; only the flames near a fast hand are looked at, and only the ones swinging are kept.
//
// Leaned: the map's flame models (progs/flame2.mdl: braziers, the large and small flames, burning bodies' flames:
// sheared over their base in VR_AliasPreTransform), the wall torches' fires (vr_walltorch.cpp: their flame tilted as by
// the torch's own motion), the pyro's pilot light (its particles carried along); and the fire and smoke particles
// near the fast hand are carried with the air it moves (particles::gust). id's whole torch model (progs/flame.mdl,
// vr_walltorch 0: stick and flame in one) and candles are not leaned (their stick would lean too).
//
// The wind (Vittorio, 2026-12-20): on a map with a wind or gusts (vr_wind.hpp: the grass's, with Grass Wind), the same
// springs lean the flames under the open sky the way it blows: the map's fires, the torches on their walls, held or
// lying, the pilot light. A hint in the steady wind, vr_wind_flames in a gust; the gust of their own place, so they
// bend with the grass beside them.
// - Outdoors: five lines up from the flame, one straight and four aslant, three of them meeting the sky is the open.
//   Looked at once for a flame that stays, again where it has been carried to (at most ten times a second, a few flames
//   a frame), and eased: a torch carried through a door bends less and less. Under a roof: upright, as without a wind.
// - AD's braziers and long torch are fire and bowl in one model, as id's whole torch: only their tongues of fire bend.
// - Without a wind nothing here runs.

#pragma once

#include "q_defs.h"
#include "render.h"

#include <glm/vec2.hpp>
#include <glm/vec3.hpp>

#include "Zancle/Base/IntTypes.hpp"


namespace qvr
{
class SeatStep;
class WorldStep;
} // namespace qvr

namespace qvr::hands
{
struct State;
}

namespace qvr::flamewobble
{

// Once a frame, as the view is set up (the hands placed): the hands' speeds, the pushes, the springs stepped.
void hands(const SeatStep& own, const hands::State& s); // each local player's, as drawn: what stirs the flames
void frame(const WorldStep& step);

// A flame drawn by its own code (a wall torch's fire, the pilot light): its key (unique among these, stable from frame
// to frame), its foot and height (world units, up the world's z), what carries it (that hand's own motion is not a
// push). Registered for the next frame's pushes; returns its lean now (sideways units a unit up, world x y; zero
// when still or with vr_flame_wobble 0).
struct Carrier
{
    int entity{0}; // the held thing it burns on: whichever player's hand has it
    int hand{-1};  // ... or a player's hand (handOf)
};
[[nodiscard]] constexpr int handOf(const int seat, const int hand)
{
    return 2 * seat + hand;
}
[[nodiscard]] glm::vec2 source(za::U32 key, const glm::vec3& foot, float height, const Carrier& carrier);

// VR_AliasPreTransform: a map flame model swinging, sheared over its base (world space). Nothing for the others.
void leanModel(const entity_t* e, float matrix[16]);

// `e` swinging (leanModel would shear it). Reads only: the AO gather's workers ask it (vr_ao.cpp).
[[nodiscard]] bool wobbling(const entity_t* e);

// Whether this map's wind bends flames at all.
[[nodiscard]] bool windy();
// How far the wind leans `e`, a map's flame (sideways units a unit up; zero without a wind): its tongues of fire's.
[[nodiscard]] glm::vec2 blown(const entity_t* e);

// The flames the wind is asked for (vr_flame_wind_test.cpp).
struct Blown
{
    glm::vec3 at{0.f};   // its middle
    glm::vec2 lean{0.f}; // now
    float     sky{0.f};  // the open sky over it where it was last looked at, 0..1
    float     open{0.f}; // ... eased: how much of the wind it gets
    bool      looked{false};
    bool      stays{false}; // a map's own, never moved
};
[[nodiscard]] int   blownCount();
[[nodiscard]] Blown blownAt(int i);
[[nodiscard]] Blown blownSource(za::U32 key); // source()'s
constexpr float     DOOR_TIME = 0.6f;         // seconds from the open to under a roof at the least

// A new map, a disconnect.
void clear();

// vr_flame_wobble_info (Debug > Info): the hands' speeds, the swinging flames, the nearest flames to you.
void registerCommands();

} // namespace qvr::flamewobble
