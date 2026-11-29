#pragma once

// vr_dazzledata.hpp -- the flashlight dazzle's shield pose tweaked per armed humanoid kind and weapon class (his words
// 2026-11-28, item 14): changes laid on the base pose (QC vr_armedgrunt_dazzle.qc VR_AGP_Shield) for the shielding hand,
// its elbow and forearm, and the gun hand. They are the Rig Studio's Dazzle Shield keys (agpose::Dazzle: Rig Studio > Pose
// Studio Data, pose "Dazzle Shield"; ROUND26.md "dazzlerig"), read by QC through dazzletweak (the server's pose: every
// client draws it from the pose message). Their tests: vr_rigstudio_test_dazzle, _dazzlesweep (vr_dazzletest.hpp).

#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>

namespace qvr::dazzledata
{

inline constexpr int kindCount = 6; // QC's VR_AM_* rows: grunt, enforcer, knight, death knight, AD's death guard, crossbow knight

// The native pose (PF_agpose): the pose class of the humanoid now posed (agkClass; -1 none: its set's, the melee hint's).
void setGunClassHint(int poseClass);
// The native pose (vr_builtins_agpose.inc) around QC's VR_AGP_Shield: the humanoid holds a melee weapon. QuakeC's own pose
// (vr_agpose_native 0) leaves it off.
void setMeleeHint(bool melee);

// A turn's pitch, yaw, roll (QC makevectors' reading; held::axesFromAngles(.., true)) as a rotation of its body's frame.
[[nodiscard]] glm::quat turnQuat(const glm::vec3& pyr);
// ... as a rotation vector (its axis times its degrees): a key's turn part.
[[nodiscard]] glm::vec3 turnVector(const glm::vec3& pyr);
// A rotation vector (degrees) as pitch, yaw, roll (QC makevectors' reading: turnQuat's inverse).
[[nodiscard]] glm::vec3 pyrOf(const glm::vec3& rotVec);

void PF_dazzletweak(); // QC: vector(float kind, float dual, float field) dazzletweak

// The shield's tweaks of a humanoid of `kind` (QC's VR_AM_* row: agpose's kinds 0..5 the same) holding two weapons (`set`
// 1) or one, its right weapon a melee one (`melee`), posed with agpose class `poseClass` (-1 unknown: QuakeC's own pose).
struct Shield
{
    glm::vec3 hand{0.f};     // the shielding hand moved (its body's space; units)
    glm::vec3 handTurn{0.f}; // ... turned (pitch, yaw, roll: QC makevectors' reading)
    glm::vec3 handVec{0.f};  // ... the same turn as a rotation vector (degrees)
    glm::vec3 elbow{0.f};    // added to its elbow's way
    float twist{0.f};
    float stretch{0.f};      // the shield's extra IK stretch
    glm::vec3 gunOff{0.f};   // the gun hand moved away
    glm::vec3 gunTurn{0.f};  // ... turned about its grip (pitch, yaw, roll)
};
// The agpose class whose Dazzle Shield key gives the shielding arm (`shieldClass`) and the gun hand (`gunClass`): the
// pose class's (agpose::dazzleClass), unless it is not one the set and the melee flag can be held with (two weapons
// asked with a single weapon's class, a melee set with a gun's...), then that set's own: the rifle, the melee weapon, two
// guns, two melee weapons.
[[nodiscard]] int shieldClass(int set, bool melee, int poseClass);
[[nodiscard]] int gunClass(int set, bool melee, int poseClass);
[[nodiscard]] Shield shieldOf(int kind, int set, bool melee, int poseClass);
// The shield's extra IK stretch now (agShieldSend: the hints PF_agpose set).
[[nodiscard]] float stretchNow(int kind, int set, bool melee);

} // namespace qvr::dazzledata
