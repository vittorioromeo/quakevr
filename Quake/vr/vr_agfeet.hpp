// vr_agfeet.hpp -- the armed humanoids' feet kept on the floor (ROUND29 "agpose"; a tester's words 2026-12-25: "legs
// have a static "standing" pose when they're firing their weapons, but they still move a little bit towards the player,
// which makes it look like they're skating"). Their frames say nothing of where they go: a foot its pose has on the
// floor stays where it stands in the world until its body has gone or turned on past it, and then takes one long calm
// step (vr_agrunt_feet_step), landing ahead of its hip; one foot at a time, the leading one first for a body going
// sideways, and they never pass each other. Few, long and slow (the author, 2026-12-25). Only while its
// frames stand. Walking, running, pain and kneeling animations control their own legs.
// The pelvis, upper body and aim always follow the pose.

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
    glm::vec3 sole{0.f};            // under its foot's middle
    glm::vec3 hinge{0.f, 1.f, 0.f}; // its knee's: the knee goes to the side of hinge x (hip to ankle)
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

// Inclusive .mdl frame numbers, in VR_AM_Row order. The pain ranges come from
// orig_mon_*.cpp. Grunt and enforcer pickups already use pain frames. The other
// rows also kneel to pick up a weapon (VR_AM_Row's f_take), then rise again.
struct Frames
{
    int                          first{0}, last{-1};
    [[nodiscard]] constexpr bool contains(int frame) const
    {
        return first <= frame && frame <= last;
    }
};

struct Gait
{
    Frames run, walk, pain, kneel;
};
inline constexpr Gait knightGait{{9, 16}, {52, 65}, {28, 41}, {66, 74}};
inline constexpr Gait gaits[7] = {
    {{73, 80}, {90, 113}, {40, 72}, {}},      // grunt (painb drops to one knee)
    {{23, 30}, {7, 22}, {66, 101}, {}},       // enforcer
    knightGait,                               // knight
    {{29, 36}, {9, 28}, {37, 41}, {43, 47}},  // death knight
    knightGait,                               // AD Death Guard
    knightGait,                               // AD crossbow knight
    {{25, 32}, {9, 24}, {67, 111}, {53, 57}}, // ogre
};
[[nodiscard]] constexpr bool walks(int row, int frame)
{
    const Gait& g = gaits[row];
    return g.run.contains(frame) || g.walk.contains(frame);
}

[[nodiscard]] constexpr bool animatedLegs(int row, int frame)
{
    const Gait& g = gaits[row];
    return walks(row, frame) || g.pain.contains(frame) || g.kneel.contains(frame);
}

// Fade planting out on entry. Keep it off through the blend out so armedBegin
// releases both anchors and the next stance (including firing) plants afresh.
[[nodiscard]] constexpr float standing(int row, int from, int to, float blend)
{
    return animatedLegs(row, from) ? 0.f : animatedLegs(row, to) ? 1.f - blend : 1.f;
}

// Where its feet go (model space): its knees, ankles and toes, for rig2::legsOnRig, and where its soles are to be then.
struct Target
{
    aglegs::Placed legs;
    glm::vec3      sole[2]{glm::vec3{0.f}, glm::vec3{0.f}};
    float          on{0.f}; // how far its legs are these, not its pose's (0 to 1)
};

// `ent`'s feet this frame. `loose`: both follow the pose now (a take's kneel, a rig studio's arms). `stands`: standing()
// (over 0). False: as the pose has them.
// (its record claimed before: plant and drawnAt touch that alone, so different entities' may run beside each other)
bool plant(int ent, const Leg (&pose)[2], const Place& at, bool loose, float stands, Target& out);
// `ent`'s record found or made for this frame's plant (main thread), and its solves added to vr_agfeet_info's (after).
void claim(int ent);
// ... or its feet the pose's own this frame: planted afresh the next time (main thread).
void letGo(int ent);
void count(int ent, int row); // (row: armedRigs')
// vr_agarms_pool_check: `ent`'s record copied out and put back (false: none).
inline constexpr int stateBytes = 512;
bool                 saveState(int ent, unsigned char* out);
void                 loadState(int ent, const unsigned char* in);

// The knee of a leg whose ankle goes to `ankle` (within its reach), bent the way its pose's is.
[[nodiscard]] glm::vec3 kneeFor(const Leg& leg, const glm::vec3& ankle);

// Where its soles were drawn (model space): its joints' limits may keep a foot from its place, dragged along then.
void drawnAt(int ent, const glm::vec3 (&sole)[2], const Place& at);

// Why each of `ent`'s feet went as it did in the frame it was last drawn (the test's, vr_agbodypose_test.cpp).
enum class Why : unsigned char
{
    Pose,    // its pose lifts it, or all of the body is loose
    Step,    // it takes a step
    Held,    // it stands
    Dragged, // it should stand; its leg is too short for that
    Missed,  // it should stand; its joints' limits don't let it
};
struct Look
{
    Why   why[2]{};
    float missed[2]{}; // units its joints left it from where it should be
};
[[nodiscard]] bool lookOf(int ent, Look& out);

void registerCommands(); // vr_agfeet_info

} // namespace qvr::agfeet
