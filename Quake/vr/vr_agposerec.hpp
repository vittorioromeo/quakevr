// vr_agposerec.hpp -- the armed humanoids' pose builtins recorded (agposecache, archive/ROUND27.md): while on, every
// answer of `agpose` (the weapon-prop pose, vr_builtins_agpose.inc) and `disarmhull` (the disarm volumes,
// vr_disarmhull.cpp) is folded into one running hash with what it was asked, and counted by where the pose came from.
// Two builds giving one digest over the same fixed-frame run answered alike: the regression net for any speed-up of
// either builtin (vr_agrunt_test 282, vr_agposecache_test.cpp). Off (the default): one load and a branch a call.

#pragma once

#include <glm/vec3.hpp>
#include "Zancle/Base/IntTypes.hpp"
#include "edict.h"

namespace qvr::agposerec
{

// Where an armed humanoid's pose came from when agpose was asked (the first that holds, in this order).
enum Source : int
{
    Dead = 0,  // its health gone (a dead hand still holding its weapon)
    Knockdown, // knocked down (vr_knockdown)
    Pickup,    // taking a weapon up (vr_ag_took_at)
    Tugged,    // the player's hand on its weapon (vr_ag_tug_pl)
    Act,       // a blow: punch, swing, saw, shove, cast (vr_ag_act)
    Aim,       // aiming (vr_ag_aimw)
    Run,       // running (vr_agp_runw)
    Idle,      // none of those
    Sources
};
inline constexpr int classes = 3; // 0 fists (no weapon), 1 melee, 2 a gun

struct Counts
{
    za::U64 hash{0};                      // FNV-1a over every answer and its question, in order
    int     agpose{0};                    // agpose calls
    int     agposeDone{0};                // ... answered TRUE (the engine posed it)
    int     bySource[Sources][classes]{}; // agpose calls by source and the weapon's class
    int     disarmhull{0};                // disarmhull calls
    int     disarmhullMet{0};             // ... a hull found (the answer's z set)
    int     byWhat[4]{}; // disarmhull by query: 0 weapon path, 1 hand path (1/2), 2 box (30-32), 3 others
};

[[nodiscard]] bool          on();
void                        start(); // counts and hash from zero, recording
void                        stop();
[[nodiscard]] const Counts& counts();

// (the builtins' own: their answer, after they made it)
void agpose(edict_t* g, edict_t* p, int source, int klass, float answer);
void disarmhull(edict_t* e, int what, const glm::vec3& a, const glm::vec3& b, float grow, const float* answer);

// "agposerec: ..." lines on the console (the counts by source, the digest).
void print(const char* label);

} // namespace qvr::agposerec
