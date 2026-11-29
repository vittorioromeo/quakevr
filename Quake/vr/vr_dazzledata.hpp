#pragma once

// vr_dazzledata.hpp -- the flashlight dazzle's shield pose tweaked per armed humanoid kind (his words 2026-11-28, item 14;
// ROUND26.md "dazzlestudio"): offsets laid on the base pose (QC vr_armedgrunt_dazzle.qc VR_AGP_Shield) for the shielding
// hand, its elbow and forearm, and the gun hand moved away, one set for a single weapon and one for two. All zero (the
// default) is the base pose exactly. Kept in quakevr/data/dazzle.txt (vr_dazzle_file), edited by the Dazzle Studio
// (vr_dazzlestudio.hpp), read by QC through dazzletweak (the server's pose: every client draws it from the pose message).

#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>

namespace qvr::dazzledata
{

inline constexpr int kindCount = 6; // QC's VR_AM_* rows: grunt, enforcer, knight, death knight, AD's death guard, crossbow knight
inline constexpr int setCount = 2;  // 0 one weapon (or none), 1 two weapons (vr_agrunt_dazzle_dual's shield)

struct Tweak
{
    glm::vec3 hand{0.f};     // the shielding hand's grip moved (its body's space: forward, left, up; units)
    glm::vec3 handTurn{0.f}; // the shielding hand turned (pitch, yaw, roll; degrees, its body's frame): one weapon its bare
                             // hand at the wrist, two weapons the left weapon in that hand
    glm::vec3 elbow{0.f};    // added to the elbow's way (VR_AG_SHIELD_POLE '0.3 1 -0.45', normalized after)
    float twist{0.f};        // the elbow turned about the shoulder-to-hand line (degrees: its forearm rolled)
    // (the gun hand's tweak is its weapon class's, GunTweak below: dazzle6)
    float stretch{0.f};     // the dazzle's own IK stretch: added to its kind and class's (agpose::stretch) while it shields,
                             // times the shield's share; 0 none, at most stretchMost (the sum at most agpose::stretchMost)

    // The dazzle's own IK stretch's most (his words 2026-11-29: "add IK stretch specifically for the dazzle pose").
    static constexpr float stretchMost = 0.5f;

    [[nodiscard]] bool zero() const;
};

// The gun hand while it shields, per kind and weapon class (his words 2026-11-30, dazzle item 3: tweaking the Death
// Knight's shotgun's gun hand moved its pistol's, the fists' moved every other's; ROUND26.md "dazzle6"): each class held
// its own way, so each its own tweak. Saved as `<kind> <class> gun|gun_turn x y z`; an old file's set lines (`single gun`)
// seed the classes they covered, so his look stays.
enum GunClass : int
{
    GunPistol = 0, // the pistols (agpose::Pistol)
    GunRifle,      // the rifles and shotguns (agpose::Gun)
    GunHeavy,      // the launchers, sprayers, the laser cannon, the Widowmaker
    GunMelee,      // a melee weapon in one hand (Melee, Melee2, Saw, Pole)
    GunFists,      // no weapon
    GunTwo,        // two guns (the dual set)
    GunTwoMelee,   // two melee weapons
    gunClassCount
};

struct GunTweak
{
    glm::vec3 off{0.f};  // the gun hand moved away while it shields (its body's space; units, times the shield's share)
    glm::vec3 turn{0.f}; // the gun hand (its weapon) turned about its grip while it shields (pitch, yaw, roll; its body's
                         // frame); aimed (vr_agrunt_dazzle_gunaim) the weapon turned back onto its target after, so of a
                         // turn only its roll about the aim line shows
    [[nodiscard]] bool zero() const { return off == glm::vec3{0.f} && turn == glm::vec3{0.f}; }
};

// The gun class of agpose class `poseClass` (agpose::Class; QC VR_AGK_Class).
[[nodiscard]] int gunClassOf(int poseClass);
[[nodiscard]] const char* gunClassName(int c);  // "pistol" .. (the file's words)
[[nodiscard]] const char* gunClassLabel(int c); // "Pistol" .. (the studio's)
// The gun hand's tweak of `kind` and gun class `c` (clamped).
[[nodiscard]] GunTweak& gunAt(int kind, int c);
// The native pose (PF_agpose): the pose class of the humanoid now posed (agkClass; -1 none: its set's, the melee hint's).
// dazzletweak's gun fields (4, 5) answer from its gun class.
void setGunClassHint(int poseClass);

// A turn's pitch, yaw, roll (QC makevectors' reading; held::axesFromAngles(.., true)) as a rotation of its body's frame.
[[nodiscard]] glm::quat turnQuat(const glm::vec3& pyr);
// ... as a rotation vector (its axis times its degrees): the pose message's free-hand turn (QC dazzletweak field 6).
[[nodiscard]] glm::vec3 turnVector(const glm::vec3& pyr);

[[nodiscard]] const char* kindName(int kind); // "grunt" .. (the file's words)
[[nodiscard]] const char* kindLabel(int kind); // "Grunt" .. (the studio's)

// The tweak of `kind`'s set (clamped indices); loaded from the file at first use.
[[nodiscard]] Tweak& at(int kind, int set);
// The melee set (his words 2026-11-30, route 3; while its right hand holds a melee weapon): until it is its own
// (setMeleeOwn, the studio's first edit of it; a `<kind> single_melee` line) a copy of the ranged set kept current.
[[nodiscard]] Tweak& meleeAt(int kind, int set);
[[nodiscard]] bool meleeOwn(int kind, int set);
void setMeleeOwn(int kind, int set, bool own);
// The set a humanoid of `kind` shielding uses (`melee`: holding a melee weapon).
[[nodiscard]] const Tweak& used(int kind, int set, bool melee);
// The native pose (vr_builtins_agpose.inc) around QC's VR_AGP_Shield: the humanoid holds a melee weapon (dazzletweak then
// answers from its melee set). QuakeC's own pose (vr_agpose_native 0) leaves it off: the ranged set.
void setMeleeHint(bool melee);
void touched(); // an edit made (the unsaved mark)
[[nodiscard]] int revision();
[[nodiscard]] int savedRevision();

[[nodiscard]] const char* filePath();
bool load(); // false: no file (all zero)
bool save();
void clear(); // every tweak zero (not saved)

void init();          // the commands: vr_dazzle_load, vr_dazzle_save
void PF_dazzletweak(); // QC: vector(float kind, float dual, float field) dazzletweak

// ---- The Rig Studio's Dazzle Shield pose (dazzlerig; agpose::Dazzle): what dazzletweak answers from now ----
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
// guns, two melee weapons (as the old sets: single, single_melee, dual, dual_melee).
[[nodiscard]] int shieldClass(int set, bool melee, int poseClass);
[[nodiscard]] int gunClass(int set, bool melee, int poseClass);
[[nodiscard]] Shield shieldOf(int kind, int set, bool melee, int poseClass);
// A rotation vector (degrees) as pitch, yaw, roll (QC makevectors' reading: turnQuat's inverse).
[[nodiscard]] glm::vec3 pyrOf(const glm::vec3& rotVec);
// The shield's extra IK stretch now (agShieldSend: the hints PF_agpose set).
[[nodiscard]] float stretchNow(int kind, int set, bool melee);

} // namespace qvr::dazzledata
