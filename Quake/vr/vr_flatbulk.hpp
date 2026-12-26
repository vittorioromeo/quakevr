// vr_flatbulk.hpp -- flat play: where a hand holds a thing so big that in the fist's guard it would stand in the view (a head,
// a gib, a limb; ROUND29 "flatgrab"): low, out to its side and away from the eye, its long axis forward and outward. Worked
// out from the thing as drawn and the field of view, once a hold; vr_flatfgrab.cpp poses the hand there.

#pragma once

#include "vr_held.hpp"
#include <glm/mat3x3.hpp>
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>

namespace qvr::flatbulk
{

[[nodiscard]] glm::vec2 viewLens();

struct Settings
{
    glm::vec3 guard, wanted;
    float     guardPitch, pitch, yaw, share, reach;
    bool      operator==(const Settings&) const = default;
};
[[nodiscard]] Settings settings();

struct Fit
{
    held::DrawnAs shape{};
    Settings      options{};
    glm::vec3     shoulder{0.f};
    int           ent{0};      // what it is of; 0: none
    bool          on{false};   // the thing is in the way in the guard: the hand goes to `at`, `axes`
    glm::vec3     origin{0.f}; // its place in the hand it was worked out for (held::placeInHand)
    glm::mat3     turn{1.f};
    glm::vec2     lens{0.f}; // the view's half width and height, at a distance of 1
    glm::vec3     at{0.f};   // the hand off the eye, in the view's frame (forward, left, up)
    glm::mat3     axes{1.f}; // and its axes there
};

// (`outer` and `held` below: at most 26 points each.)
// Whether `fit` still is of thing `ent`, held so, seen through `lens`.
[[nodiscard]] bool fits(const Fit&           fit,
                        int                  ent,
                        const glm::vec3&     origin,
                        const glm::mat3&     turn,
                        const glm::vec2&     lens,
                        const held::DrawnAs& shape,
                        const Settings&      options,
                        const glm::vec3&     shoulder);

// `fit` worked out anew: its ent, origin, turn and lens set by the caller. `outer`: the thing's outermost points in its
// own axes, `held` those of the part of it that is in the hand (a jointed limb's: the rest may hang down out of the
// view); `shoulder`: hand `side`'s (1 right, -1 left) off the eye, level; `span`: the arm's reach.
void solve(Fit& fit, const held::Outline& outer, const held::Outline& held, float side);

#ifndef QVR_NO_TESTS
[[nodiscard]] bool projectionOrderTest();
#endif
} // namespace qvr::flatbulk
