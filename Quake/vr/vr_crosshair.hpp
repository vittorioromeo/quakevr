// vr_crosshair.hpp -- the weapons' aiming aid: a dot or laser from each muzzle (vr_crosshair).

#pragma once

#include <glm/vec3.hpp>
#include "vr_hands.hpp"

namespace qvr::crosshair
{

// Once per frame, before the eyes are drawn: queues the crosshairs (vr_lines).
void queue(const hands::State& s);

// What the crosshair is on (vr_test_carve_world aims there). Flat screen: the ray through the middle of the screen
// (flatplay::crosshairRay) and what it is on (flatsight::crosshairHit, where the guns aim). Headset: the main hand's
// crosshair (else the off hand's) -- from its muzzle along the shot, to the world it meets (the dot's point, without
// vr_crosshairy's lift or vr_crosshair_depth) -- or the head's gaze when neither hand holds a weapon with one. False:
// no pose (not connected).
bool target(glm::vec3& from, glm::vec3& dir, glm::vec3& at);

} // namespace qvr::crosshair
