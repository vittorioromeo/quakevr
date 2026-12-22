// vr_flick.hpp -- flick reload: spinning the super shotgun open with a flick of the wrist.

#pragma once

#include "vr_hand.hpp"
#include "vr_hands.hpp"

namespace qvr
{
class SeatCtx;
namespace seat
{
struct Seat;
}
} // namespace qvr

// Each function says whose hand it is about.
namespace qvr::flick
{

// Once per hands update: detects the gesture and sets s.visualRot (the weapon's drawn angles,
// spinning a full turn after a flick).
void update(seat::Seat& who, hands::State& s);

// Whether `hand` is flicking this frame (VRBITS0_*_RELOADFLICKING).
[[nodiscard]] bool flicking(const SeatCtx& who, Hand hand);

// Whether both hands on the super shotgun in `hand` just pried it open or lifted its barrels shut (immersive reloading,
// phase 2b): sent as the other hand's flick bit for a moment (vr_client.cpp), the server breaking it open or closing it.
[[nodiscard]] bool pried(const SeatCtx& who, Hand hand);

// Whether the weapon in `hand` may be flick-reloaded now, by the gesture or the +flickreload commands: not held
// two-handed but by a cup (twohand::flickAllowed).
[[nodiscard]] bool allowed(Hand hand);

// Starts the spin without the gesture (the +flickreload commands).
void spin(const SeatCtx& who, Hand hand);

// How far the weapon in `hand` has turned in its spin, in degrees (0 .. 360: 90 the barrel up, 180
// back, 270 down), or -1 when it is not spinning (vr_shells.cpp times a flick's casings by it).
[[nodiscard]] float spinAngle(const SeatCtx& who, Hand hand);

} // namespace qvr::flick
