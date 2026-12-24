// vr_agonesaw.hpp -- the chainsaw (and the drill) held in one hand by an armed humanoid big enough to (the ogre:
// ogrearmed): its stances and its strokes as keyframes, one table, posed by the engine's pose code
// (vr_builtins_agpose.inc) and the game's (vr_armedgrunt_pose.cpp) alike. The arm, the wrist and the body are then the
// same IK's as every armed humanoid's (vr_agarms.cpp). docs/vr-port/ARMED_MONSTERS.md, "The ogre".

#pragma once

#include <glm/vec3.hpp>

namespace qvr::onesaw
{

// Its strokes (the act's kind, .vr_ag_act_kind, of a VR_AGP_SAW act).
enum Stroke : int
{
    Thrust = 0, // driven into its target and held there (the drill's only one)
    Swing  = 1, // across from its right, then back
    Smash  = 2, // brought down from over its head
    NumStrokes
};

// A stroke's phases, seconds: its wind-up, its blow, its hold (cutting), its way back.
struct Times
{
    float wind, blow, hold, back;
};

// The two-handed saw's thrust (every other armed humanoid's: VR_AGP_Times).
inline constexpr Times twoHandedTimes{0.3f, 0.15f, 0.7f, 0.3f};

// Degrees its body turns right as its left hand's gun aims (its gun's shoulder forward).
inline constexpr float aimTurn = -14.f;

// Whether pose kind `kind` holds the chainsaw in its right hand alone.
[[nodiscard]] bool oneHanded(int kind);

// A gun aimed in one hand: how far under the shoulder and how far out it is held, as parts of the arm: at the eyes' line, or
// at the chest with a bent elbow of a kind whose head is before its shoulders (its face would be behind its arm).
struct AimHold
{
    float below, out;
};
[[nodiscard]] AimHold aimHold(int kind);

// A weapon code (a map's "weapon" key, the toolgun's) of the chainsaw or the drill.
[[nodiscard]] constexpr bool sawCode(int code)
{
    return code == 14 || code == 107;
}

[[nodiscard]] Times times(int stroke);

// From when on in a stroke its bar cuts (seconds; `t` its phases as played, slowed by the difficulty).
[[nodiscard]] float cutsFrom(int stroke, const Times& t);

// The most a stroke bites out of a player, a tenth of a second apart (its damage in as many even shares): the swing
// once each way.
[[nodiscard]] int bites(int stroke);

// Units a tenth of a second it steps at its target `s` seconds into a stroke whose wind-up takes `wind`: a little as it
// winds up, then into it till its hold ends (id's ogre: 10 a frame while it cuts); no nearer than `stepKeep`, its
// middle to yours: past that its bar is behind you.
[[nodiscard]] float    stepIn(float s, float wind);
inline constexpr float stepKeep = 46.f;

// The monster model's frame its legs take `s` seconds into a stroke (a step of its own walk), or -1: its stand's.
[[nodiscard]] float legsFrame(int stroke, float s, const Times& t);

// The pose keys (agpose::Pose, the Rig Studio's) laid on a stroke, and the stroke a pose's keys are laid on (-1: none).
[[nodiscard]] int strokePose(int stroke);
[[nodiscard]] int strokeOf(int pose);

// What the pose is made from.
struct In
{
    int       stroke{-1}; // -1: none, a stance
    float     s{0.f};     // seconds into the stroke
    Times     t{};        // its phases as played
    float     ready{0.f}; // 0..1: its enemy known
    float     run{0.f};   // 0..1: running
    float     aim{0.f};   // 0..1: its other hand's gun aimed
    bool      gun{false}; // its other hand holds a gun: the saw is raised only near its enemy
    float     time{0.f};  // seconds (the hold's shake)
    float     arm{1.f};   // its right arm's reach, its left's
    float     armLeft{1.f};
    glm::vec3 shoulder{0.f}; // the right one, the left one
    glm::vec3 shoulderLeft{0.f};
    glm::vec3 target{0.f}; // where it strikes (body space)
    glm::vec3 waist{0.f};  // what its body turns about (agTurnPose's)
};

struct Out
{
    glm::vec3 hand{0.f};  // the right hand's place (body space: x forward, y left, z up)
    glm::vec3 left{0.f};  // the left one's, with nothing in it
    glm::vec3 fw{0.f};    // the bar's way
    glm::vec3 up{0.f};    // the saw's top
    glm::vec3 torso{0.f}; // degrees: turned left, bent forward, its right shoulder dropped
    glm::vec3 elbow{0.f}; // the right elbow's pull (a pole; its length its weight)
};

[[nodiscard]] Out pose(const In& in);

// A gun hanging in one hand at height `handZ` (its holder's origin 0, the floor 24 under it), its muzzle `muzzle` units
// before the hand: the way it points, `side` out to its own side: down as far as every kind's pistol does, a long one
// only as far as its muzzle stays off the floor.
[[nodiscard]] glm::vec3 hanging(float handZ, float muzzle, const glm::vec3& side);
} // namespace qvr::onesaw
