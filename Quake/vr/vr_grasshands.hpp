// vr_grasshands.hpp -- your hands, and what they hold, bend the grass (grasshands; his words 2026-12-05: "In VR it
// should be possible to disturb the blades of grass with your hands ... or anything you're holding in your hands";
// docs/vr-port/archive/ROUND26.md, "grasshands").
//
// - Each hand (VR or flat screen: the hands as drawn) is a bender in the bend map (vr_grassbend.hpp) as props are: a push
//   round it (vr_grass_hand_radius) away from it and along its move, weaker toward the blades' tips, nothing over them;
//   pressed down to the floor, a little crush (vr_grass_hand_crush). What it holds (a weapon, a prop, a torch: its model's
//   box) is a row of benders along its length, as thick as the box (vr_grass_hand_held). What they went through springs
//   back over vr_grass_hand_wake (its wake); vr_grass_hand_push scales the push.
// - The floor under a hand: grass::turfBelow (the grass's own faces): over bare floor nothing is splatted.
// - vr_grass_hand_test [map]: the mock's hands swept, pressed and held over the grass, a gun dragged through it: the bend
//   map's values checked.
#pragma once

#include <glm/vec3.hpp>
#include "Zancle/Vocabulary/FunctionRef.hpp"

namespace qvr
{
class SeatCtx;
}
namespace qvr::hands
{
struct State;
}

namespace qvr::view
{
struct ViewEntity;
}

namespace qvr::grass::grasshands
{

// Once a frame per seat (vr_view.cpp, the view's effects), the hands posed: where each hand and what it holds are
// (`weapon`: the view's two weapon entities), and vr_grass_hand_test's steps.
void frame(const SeatCtx& ctx, const hands::State& s, const view::ViewEntity weapon[2]);

// From the bend map's frame (vr_grass.cpp updateFrameUbo, between bendmap::frameBegin and frameEnd): the hands' shapes
// splatted. The number splatted.
int splat(const SeatCtx& ctx);

// Moss shares the bend points. Other local seats supply their last posed hands;
// remote players supply their visible avatar's hands and weapons.
void visitPoints(const SeatCtx& ctx, za::FunctionRef<void(const glm::vec3& at, float radius, const glm::vec3& velocity)> fn);

// vr_grass_hand_test, vr_grass_hand_info (once at client init).
void registerCommands();

// ambmoss (vr_amb_moss.cpp): the hanging moss wants the hands' points too, with the grass off; set each frame.
void alsoWanted(bool on);
// Hand `hand`'s points as last posed (the hand, then what it holds along its length): their middles, radii and
// speeds (`at`, `radius`, `vel`: room for `room`), the held thing's ends and its weapon slot (-2: none drawn). The
// count; 0 when stale (no pose this tenth of a second) or none.
int handPoints(int hand, float* at, float* radius, float* vel, int room, float* heldA, float* heldB, int& weaponSlot);

// The blade test the cuts share (ambmoss's hanging moss, grasscut's grass; cutburn): whether hand `hand` holds a
// bladed weapon in weapon slot `slot` (false for slot < 0). Never a blunt one (bluntModel: the crowbar, Mjolnir, AD's
// hammers and maces, a club, the fist), whatever its hotspots; a gun with a bayonet or a dagger on it
// (attach::strikes); a model named axe, knife, dagger, sword, saw, blade, machete, sickle, scythe, bayonet; or a
// weapon with a Blade hotspot.
[[nodiscard]] bool bladeHeld(int hand, int slot);
// The model names the blade test reads (vr_grass_cut_test checks them).
[[nodiscard]] bool bluntModel(const char* name);
[[nodiscard]] bool sharpModel(const char* name);
// What a sweep needs to cut: a bladed weapon (grass, moss), or any weapon held (cobwebs: light enough for a crowbar,
// a gun's barrel).
enum class Edge
{
    Sharp,
    Any,
};
// Hand `hand`'s held weapon swept faster than `minSpeed` (units/s, its fastest point) as last posed: its length's ends
// and that point's velocity. False: nothing held (or, Sharp, no blade), too slow, or no fresh pose.
[[nodiscard]] bool bladeSweep(int hand, float minSpeed, glm::vec3& a, glm::vec3& b, glm::vec3& vel, Edge edge = Edge::Sharp);

// Clears cached hand poses across all local seats and remote players (called on ClientState reset).
void reset();

} // namespace qvr::grass::grasshands
