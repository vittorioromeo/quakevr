#pragma once

// vr_meleeaudit.hpp -- the melee audit's logger (docs/vr-port/archive/MELEE_AUDIT_1211.md; Debug > Tests): measures,
// changes nothing. vr_meleeaudit_log 1: each client frame, one "MA|" line per living armed humanoid (knights and death
// knights are, by vr_agknight / vr_agdknight): the game time, its act (2 a swing, 6 a thrust...), when it began, its
// swing kind, its blow dealt yet, its held weapon's drawn hand and tip, and the gap between that blade and the player's
// box (units; <= 0 touching). Misc/quakevr/meleeaudit/swings.py turns the lines into the per-kind timing table.

#include <glm/vec3.hpp>

namespace qvr::meleeaudit
{
// Armed humanoid `edictNum`'s held weapon as drawn (the trail's and the log's): its hilt end and its tip (world);
// false: none held or drawn. The Rig Studio's swing trail (Swing Keys) reads it too.
bool blade(int edictNum, glm::vec3& hilt, glm::vec3& tip, glm::vec3* hand = nullptr);
void init();

// The arms' motion log and test (ROUND28 "meleesmooth"): one armed humanoid's arms as drawn this frame, noted by the
// arms' placing (vr_hitreact_skin.cpp relinkSkinnedEnd) while wantsArms(). Model space is the humanoid's own (x
// forward, y left, z up; model units); armjitter.py turns it into the world by its drawn origin, yaw and scale.
// vr_armjitter_log 1: an "MJ|" line per humanoid per drawn frame (Misc/quakevr/meleeaudit/armjitter.py reads them).
// Where this is its server the line ends with the right weapon in the world: its grip and 30 units along it as drawn
// (its client entity), then as the game has it this frame (the weapon the hit, the parry and the tell read):
// Misc/quakevr/meleeaudit/swingdrawn.py and vr_swingdrawn_test compare them (ROUND28 "swings4").
// vr_armjitter_test <seconds>: the change of step a frame (the second difference, in units at 72 Hz) of the wrist and
// the weapon's tip in the humanoid's own space while it moves and is not striking; ends `armjitter_test: N passed, M
// failed`.
struct ArmsDrawn
{
    int       ent{0};
    int       frame{0}, pose1{0}, pose2{0}; // its entity frame, the poses drawn between
    float     blend{0.f};
    glm::vec3 origin{0.f}; // as drawn (world)
    float     yawDeg{0.f}, scale{1.f};
    bool      striking{false};            // in an act (set by arms() from the game where this is its server)
    double    msgTime{0.0}, msgPrev{0.0}; // its last two pose messages' times
    glm::vec3 anchor{0.f};                // the animation's chest anchor vertex (model space)
    glm::vec3 chest{0.f};                 // its chest's joint as posed
    glm::vec3 target{0.f};                // the right weapon's place wanted
    glm::vec3 targetTip{0.f};             // ... and 30 units along it as wanted
    glm::vec3 grip{0.f}, tip{0.f};        // the right weapon as placed: its grip, 30 units along it
    glm::vec3 wrist{0.f}, elbow{0.f};     // the right arm as solved
    glm::vec3 wristL{0.f};                // the left wrist
    // What held the right hand off its goal (agarms::Placed's): its reach, its shoulder's limit, the torso's clearing,
    // the body's push, its wrist's turn back, why its elbow left its pole, the skin retry, the jump ease's share left,
    // how far the arm retarget moved the hold (units), the off hand on the second grip (1 + its slide back, units),
    // how far the authored rig's limits moved the weapon off the solved hand (units)
    float why[11]{};
    int   prop{0}; // its right weapon's entity: arms() adds the weapon as drawn and as the game has it (world)
};
[[nodiscard]] bool wantsArms();
void               arms(const ArmsDrawn& a);
void               frame(); // vr_main's client frame: the lines (nothing while vr_meleeaudit_log is 0)
} // namespace qvr::meleeaudit
