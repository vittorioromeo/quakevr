// vr_flatlegsweep.hpp -- flatscreen play's crouched leg sweep (sweepkick; his words 2026-12-01: "Kicking while crouched
// should perform a new move, a leg sweep kick. One of the legs should quickly go out in front of the player near floor
// height, and horizontally sweep. Enemies caught in the sweep will be affected with the same effect as a VR leg sweep
// with a weapon, taking account of the direction the kick comes from"; FLATPLAY.md, "The leg sweep").
//
// Crouched, the kick key (vr_flat_key_kick; flatkick::press hands it over) sweeps instead of kicking: the sweeping leg
// goes out to the arc's start near the floor, sweeps level across it, holds and comes back under the body; the other
// foot slides back and out, the trunk leans over and turns with the foot, the hands go down and counter-swing, the view
// tips, drops, turns and rolls with it. As the sweep starts the game is told (impulse 113, weapons.cpp: gameStart): the
// stamina paid (the front kick's times vr_flat_legsweep_stamina) and the same arc swept on the server's clock
// (serverFrame): a humanoid whose lower legs the leg meets is knocked down as the headset's leg sweep does
// (foegrab::sweepDown: its feet along the sweep, its top over the other way), by its tier: a normal one (up to
// vr_flat_legsweep_big_mass kg) at vr_flat_legsweep_chance, a big one (death knights, ogres, mummies) at that times
// _big_chance with _big_strength of the topple, none past _max_mass or without humanoid legs (the shambler, fiends,
// dogs). Every part is a Leg Sweep tunable (Tunables > Flatscreen > Leg Sweep).
#pragma once

#include <glm/vec3.hpp>

struct edict_s;

namespace qvr::hands
{
struct State;
}

namespace qvr::flatlegsweep
{

// vr_flat_legsweep_now, vr_flat_legsweep_report, vr_flat_legsweep_test (Debug).
void init();

// Whether the kick key sweeps now (flatkick::press: the sweep on, crouched, or a sweep running).
[[nodiscard]] bool wanted();

// The kick key's press while wanted(): a sweep starts unless one runs, it cools down or a state stops it.
void press(const char* from);

// Both sticks open the menu. Cancel a pending kick before its impact.
void               cancelPress(double seconds);
[[nodiscard]] bool busy();

// Once a frame from flatplay::frame (`on`: the mode runs): the sweep stepped, the game told as the sweep starts.
void frame(bool on);

// After the rest of flatplay's pose: both hands down, forward and counter-swung by the sweep's share.
void apply(hands::State& s);

// The drawn body's legs (vr_avatar_legs.cpp solveLeg, his own body only), as flatkick::leg: the sweeping leg's ankle
// `target` out on the arc near the floor, its `kneeDir` up, its `stretch`; true for the sweeping leg. The other leg's
// `target` slid back and out (false: it is not the sweeping one).
[[nodiscard]] bool leg(int              side,
                       const glm::vec3& hip,
                       float            thigh,
                       float            shin,
                       const glm::vec3& fwd,
                       const glm::vec3& left,
                       glm::vec3&       target,
                       glm::vec3&       kneeDir,
                       float&           stretch);
// The sweeping leg as solved (the report and the test: the foot's height, its angles, its reach, its place on the view).
void legPosed(int side, const glm::vec3& hip, const glm::vec3& knee, const glm::vec3& foot, float thigh, float shin);
// The sweeping foot's toes (up off the leg's line by vr_flat_legsweep_toes_up) and that turn's share; 0: none.
[[nodiscard]] float footToes(int side, const glm::vec3& shinDir, glm::vec3& toes);

// The trunk's lean (degrees forward about the body's left) and turn (degrees about up, positive to the left),
// vr_avatar.cpp's solveTorso; false when no sweep runs.
[[nodiscard]] bool torso(float& lean, float& twist);

// The view's share (VR_FlatViewLean): `angles` += pitch, yaw, roll; `shift` the eye's move in the world.
void view(float yaw, glm::vec3& angles, glm::vec3& shift);

// Server (the game's impulse 113, self `player`, flat play): the sweep starts: its stamina paid, its arc swept from now.
void gameStart(edict_s* player);
// The leg of the sweep `player` just began at `share` (0..1) of its arc: from under him out to the foot. False: no
// sweep, or a tracked one (his own boot goes where it goes).
[[nodiscard]] bool legAt(edict_s* player, float share, glm::vec3& from, glm::vec3& to);
// Server, VR_ServerFrameEnd (`worldRan`: not paused): each sweeping player's leg swept on to where it is now.
void serverFrame(bool worldRan);

// The game's sweeps (the server's; the test and the report read it).
struct GameReport
{
    int   sweeps{0};    // gameStart calls
    int   swooshes{0};  // ... each one's swoosh, hit or miss
    int   missed{0};    // ... sweeps that met nothing by their end
    float stamina{0.f}; // the stamina the last one asked
    float paid{1.f};    // the share of it paid (short of stamina: less likely to sweep down)
    int   contacts{0};  // the legs met (each one once a sweep)
    int   downs{0};     // ... knocked down (the training dummy counts)
    int   last{0};      // the last met: its edict
    int   tier{0};      // ... its tier: 0 none (unswept), 1 normal, 2 big
    float mass{0.f};    // ... its mass (kg)
    float chance{0.f};  // ... its chance to go down
    float damage{0.f};  // ... the damage dealt
    int   wounds{0};    // ... the wound events its hit sent (kicks: a blunt hit, none)
    float result{0.f}; // ... the sweep's result (foegrab::sweepDown: 1 down, 2 the dummy, -2 it can't be now; 0 kept its feet)
    glm::vec3 along{0.f}; // ... the way the foot went through its legs (level)
    float     angle{0.f}; // ... the foot's angle from his facing there (degrees, left positive)
};


} // namespace qvr::flatlegsweep
