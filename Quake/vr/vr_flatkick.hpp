// vr_flatkick.hpp -- flatscreen play's front kick (flatkick; his words 2026-12-01: "a flatscreen-only front kick mechanic
// bound to MMB by default ... The animation needs to involve the entire body of the player ... The kick should always aim
// for a torso-height target, it should be snappy and violent"; docs/vr-port/FLATPLAY.md, "The front kick").
//
// The kick key (vr_flat_key_kick, the middle mouse button) starts it: the kicking leg chambers (the knee up), extends (the
// foot out at the torso of what is in front, the sole first), holds, retracts and comes back down; both hands go a little
// down and back, the trunk leans back, the view tips and shifts with it and jolts on the impact. The game's kick lands as
// the leg reaches out (impulse 19, the game's VR_FlatKick: the two-handed shove's blow with the kick's numbers: stamina,
// push, knockdown chance; vr_melee_bash.cpp). Every part's time, curve and place is a Front Kick tunable.
#pragma once

#include <glm/vec3.hpp>

struct edict_s;

namespace qvr::hands
{
struct State;
}

namespace qvr::flatkick
{

// vr_flat_kick_now, vr_flat_kick_test, vr_flat_kick_aim_test, vr_flat_kick_report (Debug).
void init();

// The kick key's press (flatplay's keys) or vr_flat_kick_now: a kick starts unless one runs or it cools down.
void press(const char* from);

// Once a frame from flatplay::frame (`on`: the mode runs): the kick stepped, the game told as the leg reaches out.
void frame(bool on);

// After the rest of flatplay's pose (poseHands): both hands down and back by the kick's share.
void apply(hands::State& s);

// Whether a kick runs now (from the chamber to the foot back down).
[[nodiscard]] bool busy();

// The drawn body's kicking leg (vr_avatar_legs.cpp solveLeg, the local player's own body only): `side` 0 the body's
// left, 1 its right; `hip` the thigh's top, `thigh`/`shin` the bones' lengths. The leg goes out along the view's level
// frame, not the body's (kick2h: a long gun's stance turns the hips off the view).
// Moves `target` (the ankle) and `kneeDir` by the kick's share (the chamber: the knee up to the chest; the extension:
// the foot out at the aim) and sets `stretch` (1 ..vr_flat_kick_stretch: both bones' lengths times it, to reach);
// false when this leg is not kicking.
[[nodiscard]] bool leg(int side, const glm::vec3& hip, float thigh, float shin, glm::vec3& target, glm::vec3& kneeDir, float& stretch);
// The kicking leg as solved (solveLeg, after leg()): the hip, the knee, the ankle and the bones' unstretched lengths,
// for vr_flat_kick_report and vr_flat_kick_test (the knee's height, its bend's side, the stretch, the foot on the view).
void legPosed(int side, const glm::vec3& hip, const glm::vec3& knee, const glm::vec3& foot, float thigh, float shin);
// The kicking foot's toes (the sole to the target, the toes up off the shin `shinDir`) and that turn's share; 0: none.
[[nodiscard]] float footToes(int side, const glm::vec3& shinDir, glm::vec3& toes);

// The trunk's lean back (degrees, about the body's left: negative leans back), vr_avatar.cpp's solveTorso.
[[nodiscard]] float torsoLean();

// The view's share of the kick (VR_FlatViewLean, vr_flatmove.cpp): `angles` += pitch, 0, roll; `shift` the eye's move in
// the world (back and down off the view's level frame at yaw `yaw`).
void view(float yaw, glm::vec3& angles, glm::vec3& shift);

// The torso-height aim (shared by the game's VR_FlatKick and the drawn leg): what is in front of `player` (a monster or
// a thing a shove moves: solid, damageable) within vr_flat_kick_aim_cone degrees of the level look at `yaw` and
// vr_flat_kick_aim_range units, the nearest; its torso's height (vr_flat_kick_aim_torso of its box up from its bottom).
// None in front: the player's own torso height. On the VM that runs now (the server's).
struct Aim
{
    bool found{false};
    float z{0.f};           // the world height the kick goes for
    int target{0};          // its edict number (0: none)
    float dist{0.f};        // how far it is (horizontally, from the player's origin)
};
[[nodiscard]] Aim torsoAim(const edict_s* player, float yaw);

// The game's last kick (vr_melee_bash.cpp VR_FlatKick, and the two-handed shove's for comparison): what the tests read.
struct GameReport
{
    int kicks{0};           // VR_FlatKick calls
    int shoves{0};          // VR_FlatShove calls with both hands
    float aimZ{0.f};        // the height the kick's sweep went at
    float torsoZ{0.f};      // the target's torso height (aim found) or the player's own
    int target{0};          // its edict number
    int hits{0};            // what the sweep met
    float push{0.f};        // the push handed to the blow (the shove's times vr_flat_kick_push)
    float stamina{0.f};     // the stamina cost asked (VR_Bash_Pay)
    float chance{0.f};      // the last knockdown roll's chance (VR_Knockdown_Try)
    int downs{0};           // VR_Knockdown_Try's rolls under the chance (down; a stagger's balance under half)
};
[[nodiscard]] GameReport& gameReport();

// While the game's VR_FlatKick runs (a scope): the blow's helpers it shares with the shove scale by the kick's numbers.
[[nodiscard]] bool gameKicking();
void setGameKicking(bool on);

} // namespace qvr::flatkick
