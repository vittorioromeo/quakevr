// vr_gripfit_points.hpp -- the drawn hand's points, chosen once per rig (vr_gripfit.hpp's: the fit and the seat on the
// server, and the client's check that a thing lies on the palm).

#pragma once

#include "vr_handrig.hpp"

#include "Zancle/Container/Vector.hpp"

#include <glm/mat4x4.hpp>

namespace qvr::grasp
{
struct Shape;
}

namespace qvr::gripfit
{

inline constexpr int bodyMost     = 40; // the palm, the back of the hand, the wrist
inline constexpr int fingerMost   = 4;  // a finger's (the thumb's with its ball)
inline constexpr int palmSkinMost = 24; // seat's points: the palm's side
inline constexpr int padMost      = 8;  // a finger's
inline constexpr float backMost = 1.25f; // cm it is off the palm for a finger at most (deeper in it, the finger stays in it)

// The rig's points (its vertices' indices), chosen once per rig: the palm joint's, and each finger's.
struct RigPoints
{
    bool            made{false};
    unsigned        generation{0};
    za::Vector<int> body;
    za::Vector<int> finger[handrig::FingerCount];
    za::Vector<int> palmSkin;                   // seat's: the palm's side, short of the wrist
    za::Vector<int> pads[handrig::FingerCount]; // and each finger's
    float           length{0.f};                // the hand's length (rig units, along +x)
};

[[nodiscard]] const RigPoints& rigPointsNow(); // the hand's rig's as it is now

// Whether the open palm's skin, as placed, lies on `shape` at `inRig` (the hand's rig space; `cm` in its units): seat's
// work, which the hand's own fit then leaves alone.
[[nodiscard]] bool palmLaid(const grasp::Shape& shape, const glm::mat4& inRig, float cm);

} // namespace qvr::gripfit
