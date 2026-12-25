// vr_handslide.hpp -- a hand on a big held thing goes along it to where its arm reaches (ROUND29 "gripgap").
//
// The player's body holds a crate off the hands (carry2h::bodyClear): the drawn hand stays where it holds it, and with
// the crate between them that is further off than the arm is long, so the hand stood up to half a metre off the arm's
// end. Now it slides over the crate's sides, round an edge if need be, to the nearest place its wrist is on the arm.
// Looks only: the hold (where the crate is in the hand, when it lets go) is as it was.

#pragma once

#include <glm/vec3.hpp>
#include <glm/mat3x3.hpp>
#include <glm/gtc/quaternion.hpp>

namespace qvr::handslide
{

// A thing's drawn box in the world: its middle, its axes, half its size along each.
struct Box
{
    glm::vec3 centre{0.f};
    glm::mat3 axes{1.f};
    glm::vec3 half{0.f};
};

// The arm: its shoulder in the world and the furthest from it that its wrist gets; in the hand's frame the wrist and
// the palm's middle.
struct Arm
{
    glm::vec3 shoulder{0.f};
    float     most{0.f};
    glm::vec3 wrist{0.f};
    glm::vec3 palm{0.f};
    glm::vec3 normal{0.f, 0.f, 1.f}; // out of its palm
};

struct Place
{
    glm::vec3 pos{0.f}; // the hand's, and its axes
    glm::mat3 rot{1.f};
};

// Where the hand at `at` on `box` goes for its wrist to be on `arm` (as it is, if it is already); nowhere on the box
// near enough: the nearest there is, drawn in to the arm's end. `into`: the way into the box there (0: not moved).
[[nodiscard]] Place reach(const Box& box, const Arm& arm, const Place& at, glm::vec3& into);

// A hand's way there and back, eased (each seat's hands: vr_view_hands.cpp).
struct Slide
{
    int       ent{0}; // what it holds; 0: not slid
    double    last{0.0};
    glm::vec3 pos{0.f}; // where it is drawn, in the thing's frame
    glm::quat rot{1.f, 0.f, 0.f, 0.f};
};

// `at`, the hand's place on the entity `ent`, moved to where it is drawn now on its way to `goal`, its palm's
// middle (`palm`, in the hand's frame) never in the box on the way. False: left where it is.
bool step(Slide& slide, int ent, const Box& box, const Place& goal, const glm::vec3& palm, double now, Place& at);

} // namespace qvr::handslide
