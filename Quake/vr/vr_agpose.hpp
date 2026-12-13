// vr_agpose.hpp -- armed humanoids' pose keys (the Pose Studio, stage 2; archive/ROUND22.md, "Pose Studio"): changes
// laid on top of QC's procedural poses (QC/vr_armedgrunt_pose.qc VR_AGP_Keys), set by hand in the Pose Studio. One key
// per monster kind (0 the grunt, 1 the enforcer), weapon class, pose and phase: the right target's place and turn (its
// weapon, or its fist), the left's (its weapon, its free hand, its fist), each elbow's pole and the torso's turn. QC
// reads them through weapondrawnpose(e, code, 11..18) (the builtin slots are full) and blends them by its pose's
// weights: the stance's (carry or aim), the run's, the pickup's, a strike's phases (its wind-up, its blow, its follow
// through). Kept in vr_agrunt_poses (the changes from the shipped keys below, `shipped`); vr_agrunt_pose_dump prints
// them as code.

#pragma once

#include "Zancle/String/String.hpp"
#include "vr_agpose_shared.h"

#include <glm/vec3.hpp>
#include <glm/ext/quaternion_float.hpp>

namespace qvr::agpose
{

// The armed kinds (QC vr_armedmon.qc VR_AM_*: its table's rows, VR_AM_COUNT; aggrip and agholds the same).
// 0 the grunt, 1 the enforcer, 2 the knight (vr_agknight), 3 the death knight (vr_agdknight), 4 AD's knights
// (2026-11-27, agent/adposekind; archive/ROUND26.md, "adposekind"): the death guard's and the crossbow knight's (QC rows 4 and
// 5, VR_AM_PoseKind; the engine's armedRigs poseKind) one set of keys and grips, seeded from the knight's
// (shippedFrom). 5 AD's crossbow knight (2026-11-29, agent/retarget2; archive/ROUND26.md, "retarget2"): his own pose keys and
// IK stretch (no retarget made one key bend both knights' elbows alike: his words, "make the rigs not share the same
// poses"). Since unsharead (2026-12-03) nothing is shared: kind 4 "AD Death Guard", kind 5 "AD Crossbow Knight", each
// its own shipped rows (5's copied from 4's), grips and IK stretch, both following the knight's where they have none. A
// pose kind is not a row past 3 (armedPoseKind).
inline constexpr int      numKinds    = VR_AGK_NUM_KINDS;
inline constexpr int      adKnight    = VR_AGK_KIND_ADKNIGHT;
inline constexpr int      adCrossbow  = VR_AGK_KIND_ADCROSSBOW;
inline constexpr int      numRowKinds = 4;     // (the kinds that are their own row's: QC VR_AM_COUNT)
[[nodiscard]] const char* kindName(int kind);  // "grunt", "enforcer"
[[nodiscard]] const char* kindsName(int kind); // "grunts", "enforcers"
[[nodiscard]] const char* kindTitle(int kind); // "Grunt", "Enforcer"

// The weapon classes (QC VR_AGK_*: both from vr_agpose_shared.h). A single gun's class is its pose category (the Weapon
// Holds' Pose Category per kind and weapon, Auto its table's: vr_agholds.inc; agholds::poseClass): Gun the rifle (a
// long gun shouldered: every gun's class before the categories, his tuned keys), the others from 17. 7..9
// unused; 10..16 never a class: a code whose class digits are 10..16 is an old-format enforcer key (codeFromOld).
enum Class : int
{
    Fists = VR_AGK_FISTS,
    Gun   = VR_AGK_GUN, // a rifle: one long gun (the shotguns, the nailguns, the laser rifle, the plasma guns ...)
    // One-handed melee before the split (rigsplit, 2026-12-13; ROUND28 "rigsplit"): a key class still (shipped rows,
    // archived keys, snapshots: each read on by Sword, Axe and Hammer where the class has no key of its own:
    // meleeOf), no longer a class a humanoid holds or a window lists.
    Melee    = VR_AGK_MELEE,
    Melee2   = VR_AGK_MELEE2,   // a two-handed one (the left hand on its second grip)
    Saw      = VR_AGK_SAW,      // a chainsaw
    TwoMelee = VR_AGK_TWOMELEE, // a melee weapon in each hand
    TwoGuns  = VR_AGK_TWOGUNS,  // a gun in each hand
    Pistol = VR_AGK_PISTOL, // a pistol (the nail pistol, the revolver, the flare gun: the off hand free or cupping, the Weapon Holds')
    Launcher    = VR_AGK_LAUNCHER,    // a shoulder launcher (the rocket launchers)
    Sprayer     = VR_AGK_SPRAYER,     // a sprayer (the flamethrower, the poison sprayer)
    LaserCannon = VR_AGK_LASERCANNON, // the laser cannon (its own)
    Widowmaker  = VR_AGK_WIDOWMAKER,  // the Widowmaker (its own)
    // A pole weapon (2026-11-25, agent/agspearpose; archive/ROUND26.md, "agspearpose"): the spear (any slot with Other Hand
    // Anywhere 3: QC VR_AGP_Pole), both hands on its shaft, its head at the target, thrust. Its keys lie on QC's pole pose
    // (VR_AGP_Melee: VR_AGP_POLE_READY ...); none ship, so it starts as spearfix posed it. Its strike the Thrust (Overhead's number).
    Pole = VR_AGK_POLE,
    // One-handed melee by weapon (rigsplit): the readable swing's classes (meleetell::weaponClass: Sword + it). Each
    // starts as the Melee keys (meleeOf); a key of its own is the pose as it is drawn: its Ready (Aim) key holds the
    // class's guard (meleetell::guard) too, see guardFold.
    Sword      = VR_AGK_SWORD,      // a light blade: the swords, the crowbar, the daggers
    Axe        = VR_AGK_AXE,        // a heavy blade: the axes
    Hammer     = VR_AGK_HAMMER,     // a heavy head: Mjolnir, AD's hammer and mace
    NumClasses = VR_AGK_NUM_CLASSES // (the numbers' bound: isClass says which are classes)
};
[[nodiscard]] constexpr bool isClass(int klass)
{
    return (klass >= Fists && klass <= TwoGuns) || (klass >= Pistol && klass <= Widowmaker) || klass == Pole ||
           (klass >= Sword && klass <= Hammer);
}
// One-handed melee by weapon (Sword, Axe, Hammer), its readable swing's class (meleetell's: 0 sword, 1 axe, 2 hammer)
// and the class of one.
[[nodiscard]] constexpr bool isOneHanded(int klass)
{
    return klass >= Sword && klass <= Hammer;
}
[[nodiscard]] constexpr int tellClassOf(int klass)
{
    return klass - Sword;
}
[[nodiscard]] constexpr int oneHandedClass(int tellClass)
{
    return Sword + (tellClass < 0 ? 0 : tellClass > 2 ? 2 : tellClass);
}
// A class a humanoid holds and the windows list (every class but Melee, whose keys Sword, Axe and Hammer read).
[[nodiscard]] constexpr bool isHeldClass(int klass)
{
    return isClass(klass) && klass != Melee;
}
// The class the windows show for `klass` (an old Melee: Sword).
[[nodiscard]] constexpr int heldClass(int klass)
{
    return klass == Melee ? Sword : klass;
}
// A single gun's class (the categories, Gun first).
[[nodiscard]] constexpr bool isGunCategory(int klass)
{
    return klass == Gun || (klass >= Pistol && klass <= Widowmaker);
}
// One gun or two (aimed: the Aim stance).
[[nodiscard]] constexpr bool isGunClass(int klass)
{
    return isGunCategory(klass) || klass == TwoGuns;
}
// The pose categories as the Weapon Holds' Pose Category setting numbers them (1.., 0 Auto).
inline constexpr int gunCategories[]  = {Gun, Pistol, Launcher, Sprayer, LaserCannon, Widowmaker};
inline constexpr int numGunCategories = 6;
// The classes in the windows' order (the guns, the melee weapons, the fists).
inline constexpr int classOrder[] =
    {Gun, Pistol, Launcher, Sprayer, LaserCannon, Widowmaker, TwoGuns, Sword, Axe, Hammer, Melee2, Pole, Saw, TwoMelee, Fists};
inline constexpr int numClassOrder = 15;

// The poses (QC VR_AGK_*: both from vr_agpose_shared.h); a strike's keys are its phases, a stance's phase 0 only.
enum Pose : int
{
    Carry  = VR_AGK_CARRY,  // idle: carried (a two-handed melee weapon at port arms; the fists hanging)
    Aim    = VR_AGK_AIM,    // an enemy ahead: a gun aimed, a melee weapon ready, the fists' guard
    Run    = VR_AGK_RUN,    // on top of the stance, running (mid-stride)
    Pickup = VR_AGK_PICKUP, // taking a weapon up from the floor (its lowest frame)
    Cast   = VR_AGK_CAST,   // the death knight's fireball volley: his off hand out, its palm at you (a stance key)
    // The flashlight dazzle's shield (2026-11-30, dazzlerig; archive/ROUND26.md "dazzlerig"; was the Dazzle Studio's dazzle.txt):
    // a stance key (phase 0: the hold, laid on by the shield's share as it rises and falls) per kind and dazzle class
    // (dazzleClass: the classes held alike share one key). Its parts are changes laid on the procedural shield (QC
    // VR_AGP_Shield, through the engine's dazzletweak), its body's space: RPos the gun hand moved away, RTurn the gun
    // hand turned about its grip (aimed, only its roll about the aim line shows), LPos the shielding hand moved, LTurn
    // the shielding hand turned (one weapon its bare hand at the wrist, two the left weapon in it), ElbowL added to the
    // shielding elbow's way, DazzleExtra's x the shielding forearm's twist (degrees) and y the shield's extra IK
    // stretch (0 .. dazzleStretchMost, on top of its kind and class's). The runtime layers stay procedural on top: the
    // body-space anchor, the gun aimed at its target, the head clearance (vr_builtins_agpose.inc agShieldSend).
    Dazzle     = VR_AGK_DAZZLE,
    Jab        = VR_AGK_JAB,
    Cross      = VR_AGK_CROSS,
    Hook       = VR_AGK_HOOK, // (the right's; a left hook mirrors it)
    Uppercut   = VR_AGK_UPPERCUT,
    Overhead   = VR_AGK_OVERHEAD, // (a pole weapon's Thrust: the same number, Thrust below)
    Diagonal   = VR_AGK_DIAGONAL,
    Horizontal = VR_AGK_HORIZONTAL,
    Backhand   = VR_AGK_BACKHAND, // (two held: a left hand's swing mirrors the right's key)
    SawThrust  = VR_AGK_SAWTHRUST,
    Dual       = VR_AGK_DUAL, // two held, both at once (the scissor)
    // The shove (2026-10-28, agent/agshove; archive/ROUND22.md, "Armed humanoids' shove"): every class's push of the
    // player up close (QC vr_enemyshove.qc, VR_AGP_SHOVE): its phases the wind-up, the push (the contact: the push
    // lands as it ends) and the recovery.
    Shove = VR_AGK_SHOVE,
    // A bayonet's thrust (2026-11-29, thrusttune; archive/ROUND26.md "thrusttune"): a single gun's (its categories')
    // strike up close with a bayonet on it (QC VR_AGP_THRUST). Its phases the draw back (the wind-up's end), the
    // extension (the drive's end) and the follow-through (the hold's end), timed as the shove's (actProgress,
    // defaultPlace). Its keys' right-hand places are along the way to its target (x towards it: QC VR_AGP_ThrustPose
    // aims them), the rest as any key's.
    Bayonet  = VR_AGK_BAYONET,
    NumPoses = VR_AGK_NUM_POSES
};
inline constexpr int Thrust = VR_AGK_THRUST; // a pole weapon's thrust (its class's one strike: Overhead's number and act)

inline constexpr int numPhases = 3; // a strike's: 0 the wind-up, 1 the blow, 2 the follow-through (the shove's: push, recover)

enum Part : int
{
    RPos = 0, // the right target's place (its body's space, x forward, y left, z up; units)
    RTurn,    // ... its turn (a rotation vector in its body's space: its axis, its length in degrees)
    LPos,     // the left's
    LTurn,
    ElbowR, // the right elbow's pole (its chest's space; its length its share, added to the strike's own)
    ElbowL,
    Torso, // the torso's turn about its waist: yaw (left), pitch (forward), roll (to its right); degrees
    // The off hand on a single gun (2026-10-27, agent/offhand; archive/ROUND22.md, "Off hand: grip offset and Free"):
    // parts after the first seven, missing from older text (read as zero: no change, Auto). LPos/LTurn above are also
    // the free off hand's place and turn change (on its hanging place, model space) while it is off the gun.
    GripPos, // its grip target on the gun (a second grip, a cup) moved in the weapon's frame (x forward, y left, z up; units)
    GripTurn, // ... turned about its grip point (a rotation vector in the weapon's frame; degrees)
    OffHand,  // x: OffMode (the rest unused)
    // A strike's key's time (2026-11-02, agent/posekeys; archive/ROUND23.md, "Strike keys: their times and in-betweens"): x its
    // place in its act (actPlace: 0 the act's start, 1 the wind-up's end, 2 the strike's, 3 the hold's, 4 the act's end;
    // the fraction that share of the phase), y 1 when set (0: its phase's own place, defaultPlace; an in-between key
    // with y 0 is none). Missing from older text (read as zero: the phases' own places).
    Time,
    NumParts
};
inline constexpr int numOldParts = 7; // (the parts before 2026-10-27: every text and row has these; the rest may be missing)

// The Dazzle Shield key's twist and extra stretch (its GripPos part: a shield has no off-hand grip on a gun).
inline constexpr int   DazzleExtra       = GripPos;
inline constexpr float dazzleStretchMost = 0.5f; // (the shield's extra IK stretch's most; the sum at most stretchMost)
// The class whose Dazzle Shield key class `klass` uses (dazzle6's gun classes: the classes held alike share one): the
// rifle, the pistol, the heavy guns (the launcher's: launchers, sprayers, the laser cannon, the Widowmaker), a melee
// weapon in one hand (Melee's: Sword, Axe, Hammer, Melee2, Saw, Pole), the fists, two guns, two melee weapons.
[[nodiscard]] constexpr int dazzleClass(int klass)
{
    return klass == VR_AGK_SPRAYER || klass == VR_AGK_LASERCANNON || klass == VR_AGK_WIDOWMAKER ? VR_AGK_LAUNCHER
           : klass == VR_AGK_MELEE2 || klass == VR_AGK_SAW || klass == VR_AGK_POLE ||
                   (klass >= VR_AGK_SWORD && klass <= VR_AGK_HAMMER)
               ? VR_AGK_MELEE
               : klass;
}

// A key's off hand (its OffHand part's x): which hold the off hand takes while this key decides it (QC VR_AGK_Keys: the
// Pickup's when set, else Aim's while aimed, else Run's when set while running, else Carry's).
enum OffMode : int
{
    OffAuto = VR_AGK_OFF_AUTO, // the Weapon Holds' (its second grip, a cup, or free for a one-handed hold)
    OffGun = VR_AGK_OFF_GUN, // on the gun (its second grip, else cupping the right hand) even when the hold is one-handed
    OffFree     = VR_AGK_OFF_FREE, // off the gun, hanging free (moved by LPos/LTurn)
    NumOffModes = VR_AGK_NUM_OFF_MODES
};
[[nodiscard]] const char* offModeName(int mode); // "Auto (the Weapon Holds)", "On the Gun", "Free"
[[nodiscard]] inline int  offModeOf(const glm::vec3& part)
{
    const int m = static_cast<int>(part.x + 0.5f);
    return m > 0 && m < NumOffModes ? m : OffAuto;
}

struct Key
{
    glm::vec3 v[NumParts]{};
};

// A key's code: kind * 100000 + class * 1000 + pose * 10 + phase (the class two digits; before 2026-10-27 kind * 10000,
// one digit: the grunt's codes the same, an enforcer's 1xxxx now 10xxxx: codeFromOld).
inline constexpr int        kindStride = VR_AGK_KIND;
[[nodiscard]] constexpr int code(int kind, int klass, int pose, int phase)
{
    return kind * kindStride + klass * VR_AGK_CLASS + pose * VR_AGK_POSE + phase;
}
[[nodiscard]] constexpr int kindOf(int c)
{
    return c / kindStride;
}
[[nodiscard]] constexpr int classOf(int c)
{
    return (c / 1000) % 100;
}
[[nodiscard]] constexpr int poseOf(int c)
{
    return (c / 10) % 100;
}
[[nodiscard]] constexpr int phaseOf(int c)
{
    return c % 10;
}
[[nodiscard]] constexpr int withinKind(int c)
{
    return c % kindStride;
}
// An old-format code (kind * 10000: an enforcer's, its 1 and its class read as the class digits 10..16, never a
// class's: see Class) in the new format; any other code as it is (the grunt's the same in both).
[[nodiscard]] constexpr int codeFromOld(int c)
{
    return c >= 10000 && c < kindStride && classOf(c) >= 10 && classOf(c) <= 16 ? (c / 10000) * kindStride + c % 10000 : c;
}

// The Melee code (the same kind, pose and phase) a one-handed class's code reads where the class has no key of its
// own; -1 for any other class's.
[[nodiscard]] constexpr int meleeOf(int c)
{
    return c >= 0 && isOneHanded(classOf(c)) ? code(kindOf(c), Melee, poseOf(c), phaseOf(c)) : -1;
}

[[nodiscard]] constexpr bool isStrike(int pose)
{
    return pose >= Jab && pose < NumPoses;
}

// An armed swing's pose (QC VR_AGP_SWING: the four directions, a pole's Thrust, two at once): its strike and
// follow-through timed by the readable swing's multipliers (meleetell::strikeFrac).
[[nodiscard]] constexpr bool isSwing(int pose)
{
    return (pose >= Overhead && pose <= Backhand) || pose == Dual;
}

// A punch's pose (QC VR_AGP_PUNCH: the jab, the cross, the hook, the uppercut): its strike and follow-through timed
// by the unarmed attacks' multipliers (meleetell::punchFrac).
[[nodiscard]] constexpr bool isPunch(int pose)
{
    return pose >= Jab && pose <= Uppercut;
}

// A strike's keys (2026-11-02, agent/posekeys; archive/ROUND23.md, "Strike keys: their times and in-betweens"): its phase digits.
// 0..2 its named keys (the wind-up's, the blow's, the follow-through's; the shove's push and recover), always there (all
// zero: QC's pose as it is); 3..9 in-between keys added in the Pose Studio Data window (a key there only while its Time
// part's y is set). Each key has a place in its act (Time; unset, defaultPlace); the game blends the two keys either
// side of its time now (the stance before the first and after the last), along the act's own progress (actProgress: as
// the three keys always moved), so a key added where the act is changes nothing until it is edited. The act's phases'
// lengths (QC VR_AGP_Times: the wind-up, the strike, the hold, the recovery) and the blow (its hit, a parry's timing,
// the sounds) are QC's, never the keys': moving a key changes the look, not when the blow lands.
inline constexpr int   maxStrikeKeys = 10;
inline constexpr float placeGap      = 0.01f; // (keys kept at least this far apart in place)
// The act's phases' lengths (s): the wind-up, the strike, the hold (a chainsaw's cut; the shove's recover), the recovery.
struct ActTimes
{
    float t[4]{};
    bool  swing{false}; // an armed swing's (isSwing): the strike's place and progress by meleetell::strikeFrac
    bool  punch{false}; // a punch's (isPunch): ... by meleetell::punchFrac
    [[nodiscard]] float length() const
    {
        return t[0] + t[1] + t[2] + t[3];
    }
};
// The time `place` is at (s), and the place of time `s` (a phase of no length skipped).
[[nodiscard]] float placeTime(const ActTimes& a, float place);
[[nodiscard]] float actPlace(const ActTimes& a, float s);
// The act's progress at time `s` (QC's phases' shares as they always were): -1 the stance at its start, 0 the wind-up's
// key whole, 1 the blow's, 2 the follow-through's (held through a hold), 3 the stance at its end. A punch's, a swing's
// (the chainsaw's) and the shove's each their own (the punch's eased).
[[nodiscard]] float actProgress(int pose, const ActTimes& a, float s);
// Phase `phase`'s own place in pose `pose`'s act (where its key was always whole).
[[nodiscard]] float defaultPlace(int pose, int phase);
struct ActKey
{
    int   phase{0};
    float place{0.f};
    float progress{0.f};
    bool  timed{false}; // (its Time set)
};
// Strike `pose`'s keys of `kind` and `klass`, in their act's order (times `a`); returns how many (at most maxStrikeKeys).
int actKeys(int kind, int klass, int pose, const ActTimes& a, ActKey* out);
// The two keys either side of time `s` (their phases; -1 the stance) and the second's share.
struct ActBlend
{
    int   a{-1}, b{-1};
    float f{0.f};
};
[[nodiscard]] ActBlend actBlend(int kind, int klass, int pose, const ActTimes& a, float s);
// The weapon's straight way between two posed keys (ROUND28 "swings"). A weapon as it is posed: its hand's place, its
// direction (forward) and its edge (up), in one space. Between two of them the weapon turns the shortest way: its
// direction along the arc in the plane of the two end directions, its edge rolling evenly about it, the weapon as one
// rigid thing about one axis, so its hand and its tip go each along an arc in one plane (a straight line where the
// direction does not turn); what the hand moves across that plane is added by the chord, so each stays in one plane.
struct SwingPose
{
    glm::vec3 pos{0.f};
    glm::vec3 fw{1.f, 0.f, 0.f};
    glm::vec3 up{0.f, 0.f, 1.f};
};
// The weapon `share` (0..1) of the way from `a` to `b`.
[[nodiscard]] SwingPose swingAt(const SwingPose& a, const SwingPose& b, float share);
// How far along that way `now` is (0..1): by its direction's turn and its hand's travel, each by how far it moves the
// weapon (a point `reach` units along it for the turn). The game asks it of the pose its own blend made, so the speed
// along the way is the act's own (its phases' easing, the keys' times, the wind-up's hold).
[[nodiscard]] float swingShare(const SwingPose& a, const SwingPose& b, const SwingPose& now, float reach);
// The old blend for a comparison (vr_swingpath_old; Debug > Tests): the keys' numbers mixed on the swing as it was.
[[nodiscard]] bool swingOld();
void               setSwingOld(bool old);
// What the straight way costs the server (vr_swingpath_cost; ROUND28 "swings3"): while `left` > 0 the server's pose
// builtin times itself and what it spends on the two ends (PF_agpose, agSwingCostNote), a server frame at a time;
// the frames with exactly `want` humanoids inside a swing are summed apart. Printed when `left` runs out.
struct SwingCost
{
    int    left{0};  // server frames still to measure (0: off, nothing timed)
    int    want{16}; // a "full" frame: this many humanoids inside a swing
    float  lastTime{-1.f};
    int    frames{0}, fullFrames{0}, most{0};
    int    frameN{0}, frameSwings{0};
    double framePose{0.}, frameEnds{0.};
    int    n{0}, swings{0};
    double pose{0.}, ends{0.}, fullPose{0.}, fullEnds{0.};
};
[[nodiscard]] SwingCost& swingCost();
// The two ends kept, a trial (ROUND28 "swings3"; not the game's way: `mode` 0, the two made every frame). `mode` 1: a
// stretch's two keys' poses are made when the swing enters the stretch and kept; the frames after turn them by the
// humanoid's yaw since and move them with its chest's anchor instead of making them again, until `keepFor` has passed
// (agSwingEnds, agSwingSend: vr_builtins_agpose.inc). NOT the same weapon: a key's pose at a fixed time of the act also
// follows the player's place frame by frame (the stance's and the strike's turn to him: up to 3 units of hand and 12
// degrees over one stretch, measured), so kept ends lag it and step when made again. `mode` 2: made every frame and
// compared with the kept ones (vr_swingpath_cache prints the largest difference of the hand's place, in units, and
// of the weapon's turn, in degrees). `mode` 3: as 0 with the humanoid and its weapons copied before every dry run (as
// it first was; 0 copies them once a pose), for the cost's comparison.
struct SwingCache
{
    int   mode{0};
    float keepFor{0.165f}; // s: kept ends are made again after this (12 frames at 72 Hz)
    int   kept{0}, made{0}, checks{0};
    float maxPos{0.f}, maxTurn{0.f};
};
[[nodiscard]] SwingCache& swingCache();
// Changes whenever the pose keys or the stretches do (kept poses made from them are stale).
[[nodiscard]] unsigned keysSerial();
// Add Key at Playhead on the straight way (the Rig Studio; ROUND28 "swings2"): the key added holds the keys' old mix,
// which is not where the weapon is between two keys now. Asked here, the server's next pose of humanoid `ent` held on
// that key fits the key's right place and turn so its pose is the weapon as it was last sent (agSwingFitKey,
// vr_builtins_agpose.inc): the key is added where the weapon is. `frames`: given up after that many of its poses.
struct SwingFit
{
    int   ent{0};
    int   code{-1}; // (-1: none asked)
    int   frames{0};
    float at{0.f};      // the key's time into the act (s)
    int   fitted{0};    // how many were fitted (a test's count)
    float lastOff{0.f}; // the last fit: the weapon's hand from where it was (units), its turn from it (degrees)
    float lastTurn{0.f};
};
[[nodiscard]] SwingFit& swingFit();
// The keys as the game blends them at time `s` (an in-between key's start: its Time left zero).
[[nodiscard]] Key keyAt(int kind, int klass, int pose, const ActTimes& a, float s);
// Key `code`'s place (its Time, else its phase's own) and its time; the Cast's key: past its raise.
[[nodiscard]] float keyPlace(int code);
[[nodiscard]] float keyTime(int code, const ActTimes& a);
// Whether strike key `code` is there (a named key always; an in-between key while its Time is set).
[[nodiscard]] bool hasKey(int code);
// An in-between key added at time `s` (as the keys blend there); its phase, or -1 (all seven in use, or a key there).
int addKey(int kind, int klass, int pose, const ActTimes& a, float s);
// In-between key `code` removed (a named key never: false).
bool removeKey(int code);
// Key `code` moved to `place` (kept between its neighbours, placeGap apart); returns the place it took. clearKeyTime: a
// named key back on its phase's own place.
float setKeyPlace(int code, float place);
void  clearKeyTime(int code);

// A pose's legs (vr_aglegs.cpp; the Pickup's kneel): a key of its own, the pose's phase 1 on class 0 (the legs the same
// with any weapon; QC never reads it), its parts so (its body's space as the arms' keys: changes on the procedural
// pose, the places in units; for a right hand's reach, mirrored for a left's):
enum LegPart : int
{
    LegPelvis     = 0, // the pelvis's place (forward, left, up)
    LegPelvisTurn = 1, // ... its turn: yaw (left), pitch (forward), roll (to its right); degrees
    LegPlantFoot  = 2, // the planted foot's place (its ankle)
    LegKneelKnee  = 3, // the kneeling knee's pole (where it goes, as near as the leg allows)
    LegKneelFoot  = 4, // the kneeling foot's place (its ankle; its toes stay on the floor)
    LegPlantKnee  = 5, // the planted knee's pole
};
[[nodiscard]] constexpr int legCode(int kind, int pose)
{
    return code(kind, 0, pose, 1);
}
[[nodiscard]] constexpr bool isLegCode(int c)
{
    return c >= 0 && c % 10 == 1 && (c / 10) % 100 == Pickup;
}

// The shared poses: the Pickup's arms (2026-10-31, agent/sharedpickup; archive/ROUND23.md, "One shared Pickup pose") and the
// Cast (2026-11-01, agent/night1101; archive/ROUND23.md, "The death knight's Cast pose"): one key per kind every weapon class
// shares (its code on class 7, no class's), and a class's own key of that pose (its code as every key's) an override,
// used only where one is set: archived or shipped (own row, else the followed kind's, fitted), unless its "no override"
// mark (the class's phase 2 of that pose, all zero: archived, or a shipped row of the kind's own) says to use the shared
// one. get() and set() of a class's code of a shared pose take the shared key when the class has no override (QC, the
// studios: the same codes as before); old archived per-class Pickup keys are overrides as they are.
inline constexpr int         sharedClass   = VR_AGK_SHARED;
inline constexpr int         sharedPoses[] = {Pickup, Cast};
[[nodiscard]] constexpr bool isSharedPose(int pose)
{
    return pose == Pickup || pose == Cast;
}
[[nodiscard]] constexpr int sharedCode(int kind, int pose)
{
    return code(kind, sharedClass, pose, 0);
}
[[nodiscard]] constexpr int noOverrideCode(int kind, int klass, int pose)
{
    return code(kind, klass, pose, 2);
}
[[nodiscard]] constexpr bool isSharedKey(int c)
{
    return c >= 0 && classOf(c) == sharedClass && isSharedPose(poseOf(c)) && phaseOf(c) == 0;
}
// A class's own key of a shared pose (an override's: phase 0 of a class).
[[nodiscard]] constexpr bool isClassShared(int c)
{
    return c >= 0 && isClass(classOf(c)) && isSharedPose(poseOf(c)) && phaseOf(c) == 0;
}
[[nodiscard]] bool hasOverride(int kind, int klass, int pose);
// The code an edit of code `c` keeps: a class's shared pose with no override the shared key's; any other `c` itself.
[[nodiscard]] int editTarget(int c);
// The code whose key code `c` takes now (rigauto2: the Problems window's one row per key, Auto-Fix's edit): editTarget's,
// and a gun category's with no key of its own (none archived, no shipped row; its kind ships its own rows) its kind's
// rifle key as it is now (an archived rifle key too, as a ship's promotion would lay it on: get() reads it so).
[[nodiscard]] int sourceCode(int c);
// Class `klass`'s key of shared pose `pose` made its own (starting as the shared key is now), or back on the shared key.
void makeOverride(int kind, int klass, int pose);
void removeOverride(int kind, int klass, int pose);
// The Pose Studio's name of pose `pose` for kind `kind` and class `klass`: poseName, a shared pose's "Pickup (shared)",
// "Cast (override)"...
[[nodiscard]] const char* poseTitle(int kind, int klass, int pose);

// The kind whose shipped keys `kind` ships, fitted (itself when it has its own; the knights: the grunt's). The grip
// offsets' Every Weapon rows follow it (vr_aggrip.cpp: a kind with no Main or Off row of its own ships that kind's, fitted).
[[nodiscard]] int shippedKind(int kind);
// How many of kind `kind`'s shipped keys (codes) and IK stretch factors (classes) in effect come from no row of its own
// (another kind's rows, fitted; a gun category's rifle row): 0 for AD's two knights, every value an explicit row
// (unsharead2: a change of the knight's rows moves neither).
[[nodiscard]] int shippedBorrowed(int kind);

// Key `code` now (the studio's preview, else the archived change, else the shipped key); false: none (all zero). A
// one-handed class (Sword, Axe, Hammer) with no key of its own for `code`: the Melee key as it is now (meleeOf), its
// Ready key with the class's guard folded in (guardFold): the pose as it is drawn, as a key of its own says it.
bool get(int code, Key& out);
// Key `code` as the game adds it to its procedural pose (the pose builtins' agposekey): get()'s, but a one-handed
// class's Ready key without its guard (the game lays the guard itself: VR_AGP_Melee, meleetell::guard). A class with
// no key of its own: the Melee key, bit for bit as before the split.
bool engineKey(int code, Key& out);
// Key `code` is the one being dragged (setPreview's).
[[nodiscard]] bool previewing(int code);
// The guard in a one-handed class's Ready key (rigsplit; its Aim, phase 0). The game's ready pose is the guard
// (meleetell::guard: its place fitted to the kind, its blade's frame) with the old Melee key laid on it (the place
// added, the turn applied to the blade). guardFold makes that one key on the plain ready place (QC VR_AGP_READY,
// its blade VR_AGP_READY_FW), which the three classes share: RPos + the guard's place from the ready place, RTurn
// composed with the turn from the ready blade to the guard's. guardUnfold takes it off again (engineKey). One
// class's Ready key copied to another is then the same drawn pose.
[[nodiscard]] constexpr bool hasGuardFold(int code)
{
    return code >= 0 && isOneHanded(classOf(code)) && poseOf(code) == Aim && phaseOf(code) == 0;
}
void guardFold(int code, Key& k);
void guardUnfold(int code, Key& k);
// Whether one-handed class code `code` has a key of its own (an archived key, a shipped row of its kind's chain);
// false: it reads the Melee key.
[[nodiscard]] bool hasOwnKey(int code);
// Whether key `code` is one he changed in his config and that has not shipped yet (rigcopy: the Copy Pose window
// marks them amber and keeps them unless asked): an archived key that is not the shipped row of that very code. A
// shipped key is not his to keep: every row would be, and a copy would skip nearly every target.
[[nodiscard]] bool tuned(int code);
// Whether key `code` has a shipped row of that very code (not one read from elsewhere: another kind's rows fitted, a
// gun category's rifle key, the Melee key under Sword, Axe and Hammer). The Copy Pose window marks them quietly: a
// copy replaces them (one undo step brings them back).
[[nodiscard]] bool shippedOwn(int code);
// Key `k` of code `code`, made for kind `from`, by the old fit of kind `to` (Copy to the other kind's: its places
// scaled by the kinds' fit, the rest as it is): the Copy Pose window's start for a copy between humanoids and the
// measure it is held against.
[[nodiscard]] Key fitted(const Key& k, int code, int from, int to);
// Key `k` with left and right swapped (the hands' places and turns, the elbows' poles, the torso's yaw and roll
// mirrored in the body's middle plane; the off hand's grip offset, its mode and the key's time as they are).
[[nodiscard]] Key mirrored(const Key& k);
// A key's turn (a rotation vector: its axis, its length in degrees) as a rotation, and back (the shorter way round).
[[nodiscard]] glm::quat turnRotation(const glm::vec3& turn);
[[nodiscard]] glm::vec3 turnOf(const glm::quat& rotation);
[[nodiscard]] Key       value(int code);
// Key `code` as shipped (the archived change and the preview left out; rigqol: the Rig Studio's ghost).
[[nodiscard]] Key shippedValue(int code);

// The Pose Studio's drag: key `code` while a hand moves it (get returns it), then kept (set: written to
// vr_agrunt_poses, rounded as the dump prints; a shipped key's equal dropped).
void setPreview(int code, const Key& k);
void clearPreview();
void set(int code, const Key& k);
// Every phase of (kind, klass, pose) back to the shipped keys.
void resetPose(int kind, int klass, int pose);
// The Pickup's legs (legCode) of `kind` back to the shipped key.
void resetLegs(int kind);
// Every change of kind `from` laid on kind `to` (its own dropped): the places scaled by their fits (QC VR_AM_Fit's
// scale), the turns as they are. Returns how many keys.
int copyKind(int from, int to);

// The changes as code: rows for `shipped` (and, for the stances whose place is one QC constant, that constant's line).
void dumpText(za::String& out);
// configVersion 202 and 210 (the shipped keys became his): the archived keys equal to their shipped ones (or to none,
// where none ships) dropped from vr_agrunt_poses, as set() would; the text left as it is if any entry in it did not
// parse. Returns how many were dropped.
int dropShippedEqual();
// configVersion 211 (the gun categories, the wider code): the archived keys rewritten in the new code (an enforcer's
// 1xxxx now 10xxxx; `widened` how many), and each archived rifle (Gun) key laid on every gun category of its kind, pose
// and phase that has none (as the shipped ones start: nothing changes until a category is tuned). Returns how many
// laid on.
int migrateCategories(int* widened);

// The IK stretch per kind and class (vr_agrunt_ik_stretch, its changes from shippedStretch; like the player's
// vr_body_arm_stretch): how far its arms may lengthen to put a hand on its goal (1 none, at most stretchMost). The arm
// solve (vr_agarms.cpp) lengthens the upper arm and the forearm alike only as far as the goal needs, eased; the skin
// and the authored rig's arm bones stretch along with them. Copy to the other kind takes it as it is.
inline constexpr float stretchMost = 1.5f;
[[nodiscard]] float    stretch(int kind, int klass);
[[nodiscard]] float    shippedStretch(int kind, int klass);
void setStretch(int kind, int klass, float by); // (rounded to 0.01; the shipped value's equal dropped)

[[nodiscard]] const char* className(int klass);  // the dumps' ("a rifle")
[[nodiscard]] const char* classTitle(int klass); // the windows' ("Rifle")
[[nodiscard]] const char* poseName(int klass, int pose);
[[nodiscard]] const char* phaseName(int phase);
[[nodiscard]] const char* phaseName(int pose, int phase); // (the Shove's: "wind-up", "push", "recover"; 3..9 "in-between")
// The poses class `klass` steps through (the Pose Studio's < Pose >), in order; returns how many (at most `max`).
int posesOf(int klass, int* out, int max);

void registerCommands(); // vr_agrunt_pose_dump

} // namespace qvr::agpose
