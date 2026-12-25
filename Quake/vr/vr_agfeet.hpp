// vr_agfeet.hpp -- the armed humanoids' feet kept on the floor (ROUND29.md "agpose"; a tester's words 2026-12-25: "legs
// have a static "standing" pose when they're firing their weapons, but they still move a little bit towards the player,
// which makes it look like they're skating"). Their frames say nothing of where they go: a foot its pose has on the
// floor stays where it stands in the world, and as its body has gone or turned on past vr_agrunt_feet_step it takes a
// short step to its place under the body, one foot at a time, faster the faster the body goes. A foot its pose lifts (a
// walk's, a run's) goes as the pose has it. Legs only: the pelvis, the upper body and the aim are the pose's.

#pragma once

#include <glm/vec3.hpp>
#include "vr_aglegs.hpp"

namespace qvr::agfeet
{

// A leg as its pose has it now (model space), its bones' lengths, and how high over its place at rest its foot is
// (units of the model).
struct Leg
{
    glm::vec3 hip{0.f}, knee{0.f}, ankle{0.f}, toe{0.f};
    glm::vec3 hinge{0.f, 1.f, 0.f}; // its knee's
    float     thigh{0.f}, shin{0.f};
    float     rise{0.f};
};

// Where the body stands as drawn.
struct Place
{
    glm::vec3 origin{0.f};
    float     yaw{0.f}; // degrees
    float     scale{1.f};
};

// `ent`'s feet this frame. `loose`: both follow the pose now (a take's kneel, a rig studio's arms). Out: its knees,
// ankles and toes, for rig2::legsOnRig. False: as the pose has them.
bool plant(int ent, const Leg (&pose)[2], const Place& at, bool loose, aglegs::Placed& out);

// The knee of a leg whose ankle goes to `ankle` (within its reach), bent the way its pose's is.
[[nodiscard]] glm::vec3 kneeFor(const Leg& leg, const glm::vec3& ankle);

// Where its ankles and toes were drawn (model space): its joints' limits may keep a foot from its place, dragged along then.
void drawnAt(int ent, const glm::vec3 (&ankle)[2], const glm::vec3 (&toe)[2], const Place& at);

void registerCommands(); // vr_agfeet_info

} // namespace qvr::agfeet
