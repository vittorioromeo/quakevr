// vr_drillfx.hpp -- the drill's bit grinding a wall, as the client shows it (drillfx, docs/vr-port/archive/ROUND28.md
// "drillfx"; his words 2026-12-11: "it doesn't seem like there's any friction between the drill and the drilled
// surface, it looks like holes appear out of nowhere"). The server says a drill's bit grinds a wall (vr_drill.cpp: its
// weapon flags' QVR_WPNFLAG_DRILL_BORE, the avatars' gun looks for the other players'); here, each client frame, every
// drill seen grinding (your hands' and the other players' copies'), wherever its drawn bit meets the wall:
// - sparks (metal: many, bright; stone: fewer, orange; wood and dirt: none), dust and chips in the wall's own colours
//   (its texture's average, the material's tint), chips and small chunks of the wall (vr_rubble.hpp fling) flung off
//   the bit's turn, smoke that lingers, and a grinding glow where it bites;
// - all of it scaled by the wall's material (blastcarve::materialOf: its name, or its mark, vr_geomodtex.hpp) and how
//   hard the bit is pushed (how far its tip is past the face it met; flat: at least Press, Flat);
// - each carve of its hole (blastcarve::bore's sphere: vr_blastcarve.cpp, a remote client's replay through the cut's
//   record, vr_geomod_net.cpp) a burst of dust, chips and chunks that hides the hole's appearing;
// - your hands' drill shakes (chainsaw::shake adds handShake: ramped in and out, by the material and the push), both
//   controllers buzz (the bar's hand the stronger), the flat view shakes a little (flatView; never in a headset), and
//   the bit heats (the guns' barrel heat, vr_gunfx.hpp frictionHeat: it glows, lights and smokes as a hot barrel,
//   cooling once it stops; metal heats it faster). The other players' drills' bits heat the same on their copies.
// Settings: vr_drill_fx (all of it), vr_drill_shake_flat (Weapons > Weapon Effects > Drill); the numbers are tunables
// (Debug > Tunables > Weapons > Drill: vr_drill_fx_*, vr_drill_shake_*, vr_drill_haptic*, vr_drill_heat_*). At most
// vr_drill_fx_cap particles a second from all the drills (a budget refilled each frame); nothing allocated (the
// particles' pool, rubble's chunks).

#pragma once

#include <glm/vec3.hpp>
#include "Zancle/Base/IntTypes.hpp"

namespace qvr::view
{
struct ViewEntity;
}

namespace qvr::drillfx
{

// One drill seen grinding a wall this frame: its drawn entity, its weapon flags (the bore and metal bits), whose it is.
// `key`: 0, 1 your hands; else 2 + the other player's entity number x 2 + his hand.
struct Grinder
{
    const view::ViewEntity* ve{nullptr};
    int                     flags{0};
    int                     key{0};
    int                     player{0}; // (the other players': his entity; yours: 0)
    int                     hand{0};
};

// Once a client frame (vr_drill.cpp viewFrame): each drill grinding (`grinding`: its flags' bore bit) or not (its
// effects ramp out). Returns the particles and chunks it made this frame.
int grind(const Grinder& g, bool grinding, float dt);
// Once a client frame after the grinders: the budget refilled; the bits cooled; the stale ones forgotten.
void endFrame(float dt);

// drillburn s2: seconds a drill's bit is held on one spot of a wall of texture `tex` (`metalFlag`: the server's word
// with no texture known) before it gives: the material's time (vr_drill_hold_dirt, _wood, _stone, _metal) times
// Drilling Time (vr_drill_hold_time). The server's rule (vr_drill.cpp) and each client's strain below.
[[nodiscard]] float holdSeconds(const char* tex, bool metalFlag);
// How far a drill's spot is to giving as this client sees it, 0..1 (`player` 0: your hand `hand`'s; else that
// player's): the time its drawn bit has bitten the same spot of the wall over holdSeconds. 0 on a wall that never
// gives (a door, the world whole). The effects' amounts and the sound's strain (vr_drillsound.cpp) rise with it.
[[nodiscard]] float strainOf(int player, int hand);
// A carve of a drill's hole shown (its sphere: `centre`, `radius`, the wall's `normal` out of it, the wall's
// `texture`): its break sound and burst. The local game's (vr_blastcarve.cpp) and a remote client's live replay
// (vr_geomod_net.cpp).
void carved(const glm::vec3& centre, const glm::vec3& normal, float radius, const char* texture, za::U32 seed);

// A climbing fiend's claw driven into a wall at `at` (`n` out of it; vr_foeai_climb.cpp), `hard` 1 a pull's: dust rolling
// down it, bits and a few small chunks of the wall's own texture falling. No drill's settings but the particles' cap.
void claw(const glm::vec3& at, const glm::vec3& n, float hard);

// Your hand `hand`'s drill's shake while it grinds (added to its engine's: chainsaw::shake), `two` its two-handed
// share: a move (units) and a turn (degrees).
void handShake(int hand, float two, glm::vec3& pos, glm::vec3& angles);
// Flat play's view shaken while your drill grinds (VR_FlatViewLean; vr_drill_shake_flat): degrees added.
void flatView(glm::vec3& angles);

// What was made since the map started (vr_drill_test fx, mp_drill's remote client).
struct Stats
{
    int   frames{0};       // client frames a drill was seen grinding
    int   remoteFrames{0}; // ... another player's
    int   sparks{0}, dust{0}, chips{0}, smoke{0}, glow{0}, chunks{0};
    int   remoteMade{0};       // particles and chunks of the other players' drills
    int   bursts{0};           // carves' bursts
    int   burstMade{0};        // ... their particles and chunks
    int   haptics{0};          // controller buzzes
    int   capped{0};           // particles the budget refused
    float peakHeat{0.f};       // the hottest your bit got (0..1)
    float peakRemoteHeat{0.f}; // ... another player's (his copy's)
    float peakShake{0.f};      // the most your drill shook (mm)
    float peakFlat{0.f};       // the most flat play's view shook (degrees)
    float strength{0.f};       // the last grind's strength (the material times the push)
    int   material{-1};        // ... its material (0 metal, 1 stone, 2 wood, 3 dirt)
    int   pitFrames{0};        // drilldecal s1: frames a spot's pit was laid or grown (decals::drillPit)
    int   pitGone{0};          // ... pits taken away with the wall's face (the hole in their place)
    int   pitLeft{0};          // ... pits left as chipped marks (the bit moved off, let up)
    float pitAt[3]{};          // ... the last pit's place (mp_drill: the same on every client)
    float peakStrain{0.f};     // drillburn: the most a spot was strained (0..1)
    float gainLow{9.f};        // ... the least and the most the effects were scaled by it on a wall that gives
    float gainHigh{0.f};
};
[[nodiscard]] Stats& stats();
// A new map: everything forgotten.
void clear();

} // namespace qvr::drillfx
