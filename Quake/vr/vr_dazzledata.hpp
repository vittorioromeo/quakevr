#pragma once

// vr_dazzledata.hpp -- the flashlight dazzle's shield pose tweaked per armed humanoid kind and weapon class (his words
// 2026-11-28, item 14): changes laid on the base pose (QC vr_armedgrunt_dazzle.qc VR_AGP_Shield) for the shielding hand,
// its elbow and forearm, and the gun hand. They are the Rig Studio's Dazzle Shield keys (agpose::Dazzle: Rig Studio > Pose
// Studio Data, pose "Dazzle Shield"; archive/ROUND26.md "dazzlerig"), read by QC through dazzletweak (the server's pose: every
// client draws it from the pose message). Their tests: vr_rigstudio_test_dazzle, _dazzlesweep (vr_dazzletest.hpp).

#include <glm/vec3.hpp>
#include <glm/gtc/quaternion.hpp>

namespace qvr::dazzledata
{

inline constexpr int kindCount = 7; // QC's VR_AM_* rows: grunt, enforcer, knight, death knight, AD's death guard, crossbow knight, ogre

// The native pose (PF_agpose): the pose class of the humanoid now posed (agkClass; -1 none: its set's, the melee hint's).
void setGunClassHint(int poseClass);
// The native pose (vr_builtins_agpose.inc) around QC's VR_AGP_Shield: the humanoid holds a melee weapon.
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
    float     twist{0.f};
    float     stretch{0.f}; // the shield's extra IK stretch
    glm::vec3 gunOff{0.f};  // the gun hand moved away
    glm::vec3 gunTurn{0.f}; // ... turned about its grip (pitch, yaw, roll)
};
// The agpose class whose Dazzle Shield key gives the shielding arm (`shieldClass`) and the gun hand (`gunClass`): the
// pose class's (agpose::dazzleClass), unless it is not one the set and the melee flag can be held with (two weapons
// asked with a single weapon's class, a melee set with a gun's...), then that set's own: the rifle, the melee weapon,
// two guns, two melee weapons.
[[nodiscard]] int    shieldClass(int set, bool melee, int poseClass);
[[nodiscard]] int    gunClass(int set, bool melee, int poseClass);
[[nodiscard]] Shield shieldOf(int kind, int set, bool melee, int poseClass);
// The shield's extra IK stretch now (agShieldSend: the hints PF_agpose set).
[[nodiscard]] float stretchNow(int kind, int set, bool melee);

// The shield only while the body is upright (his words 2026-12-01, item 18; archive/ROUND26.md "dazzleup"): how high an
// armed humanoid's head is in frame `frame` of its model (the server's sv.models[modelIndex], a Quake MDL), over its
// feet, as a share of its standing frame's (`standFrame`): 1 standing, about 0.5 in a grunt's fall to its knees, near 0
// lying. Its head: the standing frame's vertices within `radius` of `eye` (its model's space: x forward, y left, z up;
// QC's vr_am_eye), followed into `frame`. 1 when not known (no such model or frame, no vertex there).
[[nodiscard]] float headHeightShare(int modelIndex, int frame, int standFrame, const glm::vec3& eye, float radius);
// Its model's frames (0: not a Quake MDL on the server).
[[nodiscard]] int frameCount(int modelIndex);

} // namespace qvr::dazzledata
