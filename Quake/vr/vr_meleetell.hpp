#pragma once

// vr_meleetell.hpp -- the armed humanoids' readable melee swing (ROUND28 "meleetell"; MELEE_AUDIT_1211.md, point 1):
// a slower, wider wind-up into a chamber on the swing's side, a hold there, a strike whose blade tip is capped in
// speed, a natural guard per weapon class, a sideways stance near its enemy, and its feet planted from the wind-up to
// the end of the strike (one short step in while it winds up). vr_agrunt_meleetell 0: the old swing exactly. Both the
// engine's pose (vr_builtins_agpose.inc) and the game's (vr_armedgrunt_pose.cpp, its QuakeC fallback and the act's
// timing) call these, so they stay one. Local frames: x forward, y left, z up (units, the humanoid's own).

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

// The readable swing's keys (ROUND28 "swingstudio"): each class's four directions and its guard. In play the data
// file's (quakevr/data/meleetell_keys.txt, edited in the Rig Studio's Pose Studio Data > Swing Keys); the built-in
// ones (the old table for every class) are the fallback and the file's missing lines.
struct Set
{
    Keys  swing[numClasses][numKinds];
    Guard guard[numClasses];
};
[[nodiscard]] const Set&  builtIn();
[[nodiscard]] Set&        data(); // the keys in play (NEW's); an edit: touched() after it
void                      touched();
[[nodiscard]] int         generation(); // bumped by each edit and load
[[nodiscard]] bool        dirty();      // edited since the file was loaded or saved
[[nodiscard]] bool        fileFound();  // the last load found the file
[[nodiscard]] const char* filePath();   // where it is read and written
bool                      load();       // the file over the built-ins (false: no file: the built-ins)
bool                      save();       // data() written (then dirty() false)
[[nodiscard]] za::String  fileText(const Set& s);
void                      parse(const char* text, Set& into); // lines over `into` (unknown lines skipped)
[[nodiscard]] bool        same(const Set& a, const Set& b);   // bit for bit
[[nodiscard]] const char* className(int wc);                  // "sword", "axe", "hammer"
[[nodiscard]] const char* kindName(int kind);                 // "overhead", "diagonal", "flat", "rising"
[[nodiscard]] int         kindIndex(float kind);              // (QC: any other kind the rising one)

[[nodiscard]] bool on(); // vr_agrunt_meleetell
// A test calibrated on the old swing (its timing and speed: test 78's held-early parry, 79's stale grip) calls this
// each frame: the old swing for 0.3 s more (real time), lapsing on its own once the test stops calling.
void holdOld();

// The humanoid the pose or the act's timing now asks about (each entry point: agTimes, agMelee, VR_AGP_Times...): with
// vr_agrunt_meleetell_ab on, on() answers for it (its A/B side or turn) instead of the cvar.
void focus(const edict_t* e);
// Its A/B state: -1 none (the cvar's), 0 OLD, 1 NEW (the labels).
[[nodiscard]] int abState(int edictNum);
// The strike demo synced for the A/B (VR_AGP_Demo): false when it is off. `next` its next swing's time (kept in
// vr_ag_demo_next); `kind` the direction to swing now, or -1 not yet.
[[nodiscard]] bool abDemo(float time, float& next, float& kind);

// The four swing directions' keys (QC VR_AGP_SwingKeys: 0 overhead, 1 diagonal right to left, 2 flat right to left,
// 3 rising left to right) for class `wc`: on, data()'s; off, the old table exactly (the file never changes OLD).
[[nodiscard]] const Keys& keys(int wc, float kind);

// The Rig Studio's Play OLD / NEW: humanoid `edictNum`'s swing forced (side 0 OLD, 1 NEW; -1 none: the cvar's and the
// A/B's). One humanoid at a time; a studio-only (flat, single-player) setting.
void              force(int edictNum, int side);
[[nodiscard]] int forcedSide(int edictNum);
// The studio's probe: the body fit (VR_AM_Fit's scale and shift) and the target's height shift (dz) that the last
// right-hand melee pose of each humanoid used, and the hand's place it set (the swing's frame, before the fit); false:
// none yet for it.
void note(const edict_t* g, int wc, const glm::vec3& fitScale, const glm::vec3& fitShift, float dz, const glm::vec3& hand);
bool noted(int edictNum, int& wc, glm::vec3& fitScale, glm::vec3& fitShift, float& dz, glm::vec3& hand);

// A held melee weapon's class: `heavy` its VR_AGP_Heavy, `wid` its weapon id, `swordKind` its AD melee kind.
[[nodiscard]] int weaponClass(bool heavy, float wid, float swordKind);

// A swing's wind-up (its motion and its hold together), strike and recovery, before the speed scale: from the old
// times (tw, ts, tr) when off; on: the class's tunables, the strike made long enough for the tip speed cap, the wind-up
// scaled by the skill.
void swingTimes(int wc, float kind, float& tw, float& ts, float& tr);

// The wind-up's progress at `s` seconds into a swing whose wind-up is `tw` (before VR_Smooth): s / tw when off; on,
// 0..1 over the motion then 1 over the hold at the chamber.
[[nodiscard]] float windFrac(float s, float tw, int wc);

// The chamber (the wind-up key) on: drawn further back from the strike's control point.
void chamber(int wc, glm::vec3& w, const glm::vec3& c);
// The same whatever on() says (the studio's chamber marker), and its inverse: the wind-up key whose chamber is `held`.
[[nodiscard]] glm::vec3 chamberOf(int wc, const glm::vec3& w, const glm::vec3& c);
[[nodiscard]] glm::vec3 unchamber(int wc, const glm::vec3& held, const glm::vec3& c);

// The ready guard on: blended toward the class's natural guard (by its tunable share).
void guard(int wc, glm::vec3& ready, glm::vec3& readyFw);

// The wind-up's torso twist scale (1 off).
[[nodiscard]] float twist();

// The sideways stance's torso yaw (degrees; 0 off or far): `rdy` its guard's share (vr_agp_rdy, smoothed), `dist` its
// enemy's flat distance (units).
[[nodiscard]] float stanceYaw(float rdy, float dist);

// The feet (VR_AGP_Frame): planted (no step, its stand frame held) from the end of the wind-up's motion to the end of
// the strike; the units it steps in over the wind-up's motion.
[[nodiscard]] bool  plant();
[[nodiscard]] float step();
[[nodiscard]] float stepAt(float s, float tw, int wc); // the units stepped by `s` into the swing (eased; 0 off)

void init(); // vr_meleetell_selftest (vr_main)
} // namespace qvr::meleetell
