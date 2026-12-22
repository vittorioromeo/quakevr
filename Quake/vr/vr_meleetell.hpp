#pragma once

// vr_meleetell.hpp -- the armed humanoids' readable melee swing (ROUND28 "meleetell", "meleeonly"; archive/MELEE_AUDIT_1211.md,
// point 1), their only swing: a wind-up into a chamber on the swing's side, a hold there, a strike whose blade tip is
// capped in speed, a natural guard per weapon class, a sideways stance near its enemy, and its feet planted from the
// wind-up to the end of the strike (one short step in while it winds up). Each phase's length times its global
// multiplier (vr_agrunt_tell_mul_*: Wind-Up, Wind-Up Hold, Strike, Follow-Through, Recovery). Their unarmed attacks
// (the punches, the shove) have their own phase multipliers here too (vr_unarmed_tell_mul_*, "meleeunarmed"). The
// difficulty scales every attack's wind-up (its hold too) and recovery, never its strike ("meleeskill"). Both the
// engine's pose (vr_builtins_agpose.inc) and the game's (vr_armedgrunt_pose.cpp, its fallback and the act's timing)
// call these, so they stay one. Local frames: x forward, y left, z up (units, the humanoid's own).

#include <glm/vec3.hpp>
#include "Zancle/String/String.hpp"

struct edict_s;
using edict_t = edict_s;

namespace qvr::meleetell
{
// The weapon classes (the tunables' _sword, _axe, _hammer).
inline constexpr int classSword  = 0; // a light blade: the swords, the crowbar, the daggers
inline constexpr int classAxe    = 1; // a heavy blade: the axes (the chainsaw swings as before)
inline constexpr int classHammer = 2; // a heavy head: Mjolnir, AD's hammer and mace

inline constexpr int numClasses = 3;
inline constexpr int numKinds   = 4; // the swing directions (below: keys)

struct Keys
{
    glm::vec3 w, wfw, c, e, efw; // the wind-up key, its blade; the strike's control point; its end, its blade
};

// A class's natural guard (the right hand; its blade's way).
struct Guard
{
    glm::vec3 at, fw;
};

// The swing keys (ROUND28 "swingstudio"): each class's four directions and its guard, read from the shipped data file
// (quakevr/data/meleetell_keys.txt, edited in the Rig Studio's Pose Studio Data > Swing Keys). A missing file or line
// is an error (a warning naming it) and leaves a plain placeholder key in its place.
struct Set
{
    Keys  swing[numClasses][numKinds];
    Guard guard[numClasses];
};
[[nodiscard]] Set&        data();  // the keys in play; an edit: touched() after it
[[nodiscard]] const Set&  saved(); // the keys as last loaded or saved (the studio's Reset Key)
void                      touched();
[[nodiscard]] int         generation(); // bumped by each edit and load
[[nodiscard]] bool        dirty();      // edited since the file was loaded or saved
[[nodiscard]] bool        fileFound();  // the last load found the file
[[nodiscard]] int         missing();    // the last load's entries (swing and guard lines) not in the file
[[nodiscard]] const char* filePath();   // where it is read and written
bool                      load();       // the file (false: no file: the placeholders, with a warning)
bool                      save();       // data() written (then dirty() false)
[[nodiscard]] za::String  fileText(const Set& s);
// The file's lines over `into` (unknown lines skipped); returns how many swing and guard entries it set (each at most
// once: a whole file 15).
int                       parse(const char* text, Set& into);
[[nodiscard]] bool        same(const Set& a, const Set& b); // bit for bit
[[nodiscard]] const char* className(int wc);                // "sword", "axe", "hammer"
[[nodiscard]] const char* kindName(int kind);               // "overhead", "diagonal", "flat", "rising"
[[nodiscard]] int         kindIndex(float kind);            // (QC: any other kind the rising one)

// The four swing directions' keys (QC VR_AGP_SwingKeys: 0 overhead, 1 diagonal right to left, 2 flat right to left,
// 3 rising left to right) for class `wc`: data()'s.
[[nodiscard]] const Keys& keys(int wc, float kind);

// The studio's probe of its subject, the humanoid of edict `edictNum` (watch; 0: none): the body fit (VR_AM_Fit's scale
// and shift) and the target's height shift (dz) that its last right-hand melee pose used, and the hand's place it set
// (the swing's frame, before the fit); noted false: none yet since it is watched, or another humanoid.
void watch(int edictNum);
void note(const edict_t* g, int wc, const glm::vec3& fitScale, const glm::vec3& fitShift, float dz, const glm::vec3& hand);
bool noted(int edictNum, int& wc, glm::vec3& fitScale, glm::vec3& fitShift, float& dz, glm::vec3& hand);

// A held melee weapon's class: `heavy` its VR_AGP_Heavy, `wid` its weapon id, `swordKind` its AD melee kind.
[[nodiscard]] int weaponClass(bool heavy, float wid, float swordKind);

// The phases' global multipliers (vr_agrunt_tell_mul_*, clamped to mulLeast..mulMost; 1 each: the tuned swing).
inline constexpr float mulLeast = 0.25f;
inline constexpr float mulMost  = 4.f;
enum Phase : int
{
    PhaseWindup,  // the wind-up's motion into the chamber
    PhaseHold,    // the wind-up's hold at the chamber
    PhaseStrike,  // the strike, from the chamber to the blow
    PhaseFollow,  // the follow-through, from the blow to the strike's end
    PhaseRecover, // the recovery, back to the guard
    NumPhaseMuls
};
[[nodiscard]] float mul(int phase);
// A test calibrated on a quicker swing (agrunt 79's stale drawn grip: timed on the old
// 0.28 / 0.15 s swing) calls this each frame: every phase multiplier times `k` for 0.3 s more (real time), lapsing on
// its own once the test stops calling.
void quicken(float k);

// The difficulty's scales ("meleeskill"; vr_agrunt_tell_skill_*, vr_agrunt_tell_skill_recover_*; Normal 1): every armed
// humanoid's melee attack's wind-up with its hold, and its recovery. One set for the swings, the chainsaw, the
// bayonet's thrust, the punches and the shove; no strike, follow-through or cast reads them.
[[nodiscard]] float skillWindup();
[[nodiscard]] float skillRecover();
// Both on an attack's times (swingTimes, punchTimes and shoveTimes do it themselves).
void skillTimes(float& tw, float& tr);

// The strike's eased progress at which the blow lands (VR_AGP_Melee's u1 >= 0.55) and its share of the strike's time
// before the multipliers (VR_Smooth's inverse of it).
inline constexpr float blowEased = 0.55f;
[[nodiscard]] float    blowShare();

// A swing's wind-up (its motion and its hold together), strike (through the blow and the follow-through) and recovery,
// before the speed scale: the class's tunables, the strike made long enough for the tip speed cap, every phase by its
// multiplier, the wind-up and the recovery by the difficulty. `tr` comes in as the act's own recovery (its weight's).
void swingTimes(int wc, float kind, float& tw, float& ts, float& tr);

// The wind-up's progress at `s` seconds into a swing whose wind-up is `tw` (before VR_Smooth): 0..1 over the motion,
// then 1 over the hold at the chamber.
[[nodiscard]] float windFrac(float s, float tw, int wc);

// The strike's progress along its keys' curve (before VR_Smooth) at share `x` of its time (0..1): the strike to the
// blow and the follow-through after it each stretched by its own multiplier (equal ones: `x` itself). Its inverse:
// strikeTime.
[[nodiscard]] float strikeFrac(float x);
[[nodiscard]] float strikeTime(float progress);

// ---- The unarmed attacks (ROUND28 "meleeunarmed"): a humanoid's punches (its fists) and its shove ----
// Their phases' global multipliers (vr_unarmed_tell_mul_*, clamped as the swing's; 1 each: the attacks as tuned).
// Neither has a hold before its strike, so there is no hold multiplier.
enum UnarmedPhase : int
{
    UnarmedWindup,  // a punch's fist drawn back; the shove's arms drawn in
    UnarmedStrike,  // a punch's strike to the blow; the shove's push (it lands at the push's end)
    UnarmedFollow,  // a punch's blow to the strike's end; the shove's arms held out after the push
    UnarmedRecover, // the way back to the guard (a punch), to the stance (the shove)
    NumUnarmedMuls
};
[[nodiscard]] float unarmedMul(int phase);

// A punch's blow: at this share of its strike's time before the multipliers, and its progress there (VR_AGP_Fists'
// u >= 0.8; the Pose Keys' blow at place 1.8).
inline constexpr float punchBlow = 0.8f;

// A punch's times (VR_AGP_Times: `tw`, `ts`, `tr` come in as the punch's own), each phase by its multiplier: the
// strike's part before the blow by Strike, after it by Follow-Through; the wind-up and the recovery by the difficulty.
void punchTimes(float& tw, float& ts, float& tr);
// The shove's (its wind, its push, the hold after it `th`, its way back), each by its multiplier, its wind and its way
// back by the difficulty.
void shoveTimes(float& tw, float& ts, float& th, float& tr);

// A punch's strike, as strikeFrac and strikeTime are a swing's: its progress at share `x` of its time, and the
// inverse (equal multipliers: the identity).
[[nodiscard]] float punchFrac(float x);
[[nodiscard]] float punchTime(float progress);

// A puncher's step in each tenth of a second (VR_AGP_Frame) times this, `striking` or winding up: as far in all
// whatever its phases' lengths.
[[nodiscard]] float punchStride(bool striking);

// The chamber (the wind-up key drawn further back from the strike's control point `c`), and its inverse: the wind-up
// key whose chamber is `held`.
[[nodiscard]] glm::vec3 chamberOf(int wc, const glm::vec3& w, const glm::vec3& c);
[[nodiscard]] glm::vec3 unchamber(int wc, const glm::vec3& held, const glm::vec3& c);

// The ready guard blended toward the class's natural guard (by its tunable share).
void guard(int wc, glm::vec3& ready, glm::vec3& readyFw);

// The wind-up's torso twist scale.
[[nodiscard]] float twist();

// The sideways stance's torso yaw (degrees; 0 far): `rdy` its guard's share (vr_agp_rdy, smoothed), `dist` its enemy's
// flat distance (units).
[[nodiscard]] float stanceYaw(float rdy, float dist);

// How far armed humanoid `g` is drawn from its origin now, in the world (hitmodel::drawnOriginLag: a stepping monster
// is drawn between its last two places): the stance's distance is from there, and the waist its pose turns about is
// there (VR_AGP_TorsoNow, VR_AGP_TurnPose and the engine's). Zero with vr_armjitter_old's bit 16 (the comparison's
// before: the waist at its origin; ROUND28 "meleesmooth2 s1").
[[nodiscard]] glm::vec3 drawnLag(edict_s* g);
// ... and how far a point riding its chest's anchor is from where the client has it on the drawn body: `handL` the
// anchor as the pose has it (about its origin, in its own axes: forward, left, up, as drawn in the world), less the
// anchor on the body as drawn (its origin's lag and its yaw's lag taken out). The pose's turn about the waist is
// about the waist moved by this (VR_AGP_TurnPose), or the hands step with the origin and the yaw. Zero as drawnLag.
[[nodiscard]] glm::vec3 turnShift(edict_s* g, const glm::vec3& handL);

// The feet (VR_AGP_Frame): planted (no step, its stand frame held) from the end of the wind-up's motion to the end of
// the strike; the units it steps in over the wind-up's motion.
[[nodiscard]] bool  plant();
[[nodiscard]] float step();
[[nodiscard]] float stepAt(float s, float tw, int wc); // the units stepped by `s` into the swing (eased)

void init(); // vr_meleetell_selftest, vr_meleetell_keys; the keys' file loaded (vr_main)
} // namespace qvr::meleetell
