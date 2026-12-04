// vr_walljump.hpp -- wall jumps, flatscreen and headset alike (his words 2026-12-01, words_1201flat3 item 1: "Pressing
// jump while already in the air and touching a wall within a small window of time should trigger a follow up jump ...
// bouncing the player off in a convincing direction, like a billiards ball bouncing off a bank ... influenced both by the
// angle of approach against the wall, but also by the direction the player is moving and a very little bit by the camera
// direction too. This should cost stamina. Make every aspect of this feature customizable").
//
// - When (pmove's moves: single player, a remote client's moves on the server and his own replay, one code path; the walk
//   sv_phys.c runs, a flatscreen player's, the same step once a frame: VR_ClassicWallJump, vr_predict.cpp). In the
//   air, not swimming, crawling, hanging, mantling or on a grappling rope: each move looks for a wall (a plane steeper
//   than a floor) within vr_walljump_reach units of his box along his way, along the stick's way and back at the wall
//   last met. A press of jump in the air (a new press: the key let go since) and a wall met, each within
//   vr_walljump_window seconds of the other either way (pressed a little before he reaches it, or a little after he left
//   it), jump him off it. At most vr_walljump_max in one airtime, vr_walljump_cooldown apart, never twice off the same
//   wall in one airtime (a wall within vr_walljump_same_wall degrees of the last's facing), and only with the stamina
//   for it (vr_walljump_stamina, the melee's pool). (walljump3) A wall counts only where it rises vr_walljump_ledge
//   over his box's top (lower: a ledge to mantle, a pool's edge); in water or a water jump out, mantling or holding on
//   (hold()), none, nor for vr_walljump_grace seconds after (his presses climbing out were taken as new presses).
// - Where to (bankShot). His way along the floor as he met the wall bounces off it as a ball off a cushion: the part
//   along the wall kept, the part into it turned out times vr_walljump_restitution. That way is mixed with the stick's
//   (vr_walljump_wish) and a little of the camera's yaw (vr_walljump_look) (vr_walljump_bank the bounce's own weight),
//   kept at least vr_walljump_min_out out from the wall (a share of the way: never into it, never along it); his speed
//   along the floor is vr_walljump_keep of what he came in with, within vr_walljump_min_speed .. vr_walljump_max_speed,
//   and at least vr_walljump_out_speed straight off the wall (walljump3: never a second jump straight up). Up: vr_walljump_up
//   units/s (or what he rises at already, if faster): a little more than a jump's lift, never more.
// - What it sounds and looks like (the server's: EdictBody's hook). The jump's grunt again (vr_walljump_grunt) and the
//   foot planted hard on what the wall is made of (physsound::wallKick: a boot's heavy step and the texture's heavy
//   knock, wood, metal or stone; vr_walljump_volume). His own client is told (QVR_SVC_WALLKICK): the drawn foot nearer
//   the wall kicks off it (leg(), vr_avatar_legs.cpp: flat first and third person, a headset's body with legs),
//   planted on the wall's face (a line from the hip), never through it, vr_walljump_leg_*.
// - Settings: vr_walljump (Wall Jumps, Locomotion; a server rule: a host's applies to everyone), every number a
//   vr_walljump_* tunable (Tunables > Movement > Wall Jumps). vr_walljump_debug prints each. vr_walljump_test (Debug).

#pragma once

#include <glm/vec3.hpp>

struct edict_s;
struct trace_t;

namespace qvr::walljump
{

// The numbers a move runs by (tuning(): the settings').
struct Tuning
{
    bool  on{false};
    float window{0.2f};      // s: a press and a wall met at most this far apart, either way
    float reach{10.f};       // units: a wall this near his box counts as met
    float cooldown{0.3f};    // s: after one, the next no sooner
    int   most{3};           // wall jumps in one airtime at most
    float sameWall{30.f};    // degrees: a wall facing within this of the last one's is the same wall (0: no rule)
    float restitution{0.8f}; // the bounce: the part into the wall turned out times this
    float keep{0.9f};        // his speed along the floor kept
    float minSpeed{220.f};   // units/s along the floor at least ...
    float maxSpeed{450.f};   // ... and at most
    float bank{1.f};         // the bounce's weight in the way out
    float wish{0.35f};       // the stick's
    float look{0.1f};        // the camera yaw's
    float minOut{0.35f};     // the way out's share off the wall at least (0..1)
    float outSpeed{150.f};   // units/s straight off the wall at least (0: none)
    float ledge{16.f};       // units: a wall rises at least this far over his box's top where met (0: any)
    float propLedge{8.f};    // units: a prop's top at least this far over his feet where met (impacts)
    float grace{0.5f};       // s: none this soon after swimming, a water jump, a mantle or a hold
    float up{240.f};         // units/s up
    float stamina{15.f};     // its cost from the melee's pool
};

// A move's memory of it (pmove::Body's; the server's per client, sent in his state for his replay).
inline constexpr float never = 2.f; // s: the timers' cap (longer ago than any window)
struct State
{
    float pressAgo{never}; // s since a press of jump in the air not yet used
    float wallAgo{never};  // s since a wall was met in the air
    float cooldown{0.f};   // s before the next may go
    float normal[2]{};     // the wall met: its facing along the floor (unit)
    float inVel[2]{};      // his way along the floor as he met it (before it stopped him)
    float lastNormal[2]{}; // the last wall jumped off this airtime (sameWall)
    int   used{0};         // wall jumps this airtime
    bool  jumpWas{false};  // the jump key held at the last move (a new press: held now, not then)

    [[nodiscard]] bool idle() const
    {
        return pressAgo >= never && wallAgo >= never && cooldown <= 0.f && used == 0;
    }
};

// What a wall jump did (pmove's hook: the server's sounds, stamina, his client's kick; the tests).
struct Kick
{
    glm::vec3 normal{0.f}; // the wall's facing (along the floor)
    glm::vec3 at{0.f};     // the contact (on the wall at his waist)
    glm::vec3 inVel{0.f};  // his way along the floor as he met it
    glm::vec3 wish{0.f};   // the stick's way (unit or 0)
    glm::vec3 look{0.f};   // the camera's yaw (unit)
    glm::vec3 out{0.f};    // his velocity after it
    float     cost{0.f};
};

[[nodiscard]] Tuning tuning();

// Not his to kick off now (walljump3: in water or a water jump out, mantling, holding a ledge, a ladder or a rope): the
// jump key followed (a press in it is spent: no stale "new press" once he is out), the airtime's count given back, and
// no wall jump for t.grace seconds after (the cooldown held up: a press mashed climbing out kicks off nothing).
void hold(State& w, bool jump, const Tuning& t);

// The air move's wish (x, y, z units/s; the walk's and sv_user.c's SV_AirMove's): within vr_walljump_cooldown of a wall
// jump, its part back into that wall dropped (walljump3: Quake's air control, the key held into the wall, undid the
// push off it within 4 frames: "a walljump can be completely upright").
void keepOff(const State& w, float* wishvel);

// The way out (x, y units/s) for his way in `inVel` (x, y) off a wall facing `n` (x, y, unit), the stick's `wish` and
// the camera's `look` (unit or 0) by `t`. The vertical is the caller's (Tuning::up).
void bankShot(const Tuning& t, const float* inVel, const float* n, const float* wish, const float* look, float* out);

// Server: a wall jump by `player` (pmove's EdictBody hook): the stamina paid, the grunt, the foot's knock, his client
// told. Returns the share of the cost paid.
float serverKicked(edict_s* player, const Kick& k);

// (impacts) Server, the game's (vr_melee_bash.cpp): the player (`playerOfs`, an edict's prog offset) kicked off the
// live monster `monsterOfs` at `at` along `dir` (into it): a one-handed shove on it, its push and damage times
// `strength` (vr_walljump_enemy_shove): a stagger, rarely a fall. (wallreact) With `react` (vr_walljump_enemy_react) a
// shove that neither started its pain animation nor knocked it (a pain roll under 5-7 damage: a fiend's, a death
// knight's, a shambler's; a zombie's under 9) is followed by its pain animation (its pain called again, harder each
// time until it plays), else a steady ragdoll stagger, else a short shove back. Returns the reaction's React bits.
enum React : int
{
    reactPain    = 1,  // its pain animation began (the shove's own)
    reactKnock   = 2,  // a knockdown began (a ragdoll stagger, a topple)
    reactFlinch  = 4,  // (react) its pain animation, called again
    reactStagger = 8,  // (react) a steady ragdoll stagger
    reactPush    = 16, // (react) a short shove back only
};
int gameShove(int playerOfs, int monsterOfs, const glm::vec3& at, const glm::vec3& dir, float strength, bool react);
// (wallreact) vr_walljump_react_test's: the monster `monsterOfs` put into a state, the game's: 1 walking (its th_walk),
// 2 attacking the player `playerOfs` (its th_melee, else its th_missile); anything else: left standing.
void gameTestState(int monsterOfs, int playerOfs, int state);

// (sysprefs2, A Loco 11) What a wall's trace met (pmove::Body::traceWallJump).
struct WallMet
{
    bool  entity{false}; // a solid entity (not the world, nor a brush model)
    bool  body{false};   // ... a monster or a player: no ledge to climb (the ledge rule does not ask)
    float top{1e9f};     // ... else its top (absmax z): under the ledge rule's line, a ledge to climb, not a wall
};

// (sysprefs2, A Loco 11) Server: a big solid entity a wall jump kicks off as off a wall (vr_walljump_entities): a live
// player or monster, a solid pole (vr_pole_solid), a prop at least vr_walljump_prop_mass kg whose box is at least
// vr_walljump_prop_size units high and across.
[[nodiscard]] bool kicksOff(edict_s* e);

// (sysprefs2, A Loco 11) Server: `player`'s box from `start` to `end` against the world and the brush models
// (MOVE_NOMONSTERS), or the nearer entity kicksOff says yes to (MOVE_NORMAL); `met` says which.
[[nodiscard]] ::trace_t wallTrace(edict_s* player, const float* start, const float* end, WallMet& met);

// Client: QVR_SVC_WALLKICK (his own wall jump: the wall's facing).
void parseKick();
// The drawn body's leg (vr_avatar_legs.cpp solveLeg, his own body): `side` 0 the body's left, 1 its right; `hip` the
// thigh's top (world), `thigh`/`shin` the bones' lengths. The foot nearer the wall goes out to it and pushes off (moves
// `target` and `kneeDir`, sets `stretch`); false when this leg is not kicking.
[[nodiscard]] bool leg(int side, const glm::vec3& hip, float thigh, float shin, glm::vec3& target, glm::vec3& kneeDir, float& stretch);
// The kicking foot's sole to the wall: the toes' way `toes` and the share; 0: none.
[[nodiscard]] float footToes(int side, glm::vec3& toes);
// (walljumpdust) The kicking foot as drawn (the poser's, after its solve: `foot` the foot's joint, world), every
// body's: a puff of dust waiting for this body's kick is made at its sole once it meets the wall.
void footPosed(int side, const glm::vec3& foot);
// (walljumpdust) Client: QVR_SVC_PARTICLE2's Preset::WallDust (the server's point on the wall's face, the wall's
// facing, the motes and the kicker packed): the puff waits for the kicker's drawn foot (footPosed), else is made there.
void dustMessage(const glm::vec3& org, const glm::vec3& dir, int packed);
void init();      // vr_walljump_test, vr_walljump_debug's prints
void testFrame(); // vr_walljump_test's step, and the puffs of dust waiting, once a frame

} // namespace qvr::walljump
