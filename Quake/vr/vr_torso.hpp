// vr_torso.hpp -- which way the torso faces (hands::State::bodyYaw), estimated from the head and the hands.

#pragma once

#include "vr_hands.hpp"

namespace qvr::torso
{

// Once per hands update in VR, after the head and hands are placed: the torso's yaw (world degrees). `headYaw` is the
// head's (hands.cpp's headYawBlended), `turnYaw` the play space's turn (the estimate is kept in the play space, so that
// snap and smooth turns and the server's yaw turn it at once), `handsValid` whether both controllers are tracked.
[[nodiscard]] float estimate(const hands::State& s, float headYaw, float turnYaw, bool handsValid);

// Equipment Anchor Headset (vr_gear_anchor 1; GitHub #85, Pavlov's way): the yaw the holsters and pouches face (world
// degrees), once per hands update in VR. The head's, but still until the head is more than vr_gear_anchor_deadzone off
// (a glance round does not swing them), then eased there at vr_gear_anchor_speed; kept in the play space as estimate().
[[nodiscard]] float gearYaw(float headYaw, float turnYaw);
// For vr_gear_anchor_test: the most gearYaw has turned since gearMark() (degrees), and its yaw in the play space.
void                gearMark();
[[nodiscard]] float gearSwing();
[[nodiscard]] float gearYawInSpace();

// Starts the estimate over from the head (a new map, tracking lost); the gear's yaw too.
void reset();

// vr_torso_report [label]: the last estimate's parts, in the play space's degrees (left positive).
void report_f();

} // namespace qvr::torso
