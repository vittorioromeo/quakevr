// vr_grasscut.hpp -- cutting the grass with a blade (grasscut; his words 2026-12-05: "Cutting the moss is really cool ...
// Could we do something similar for grass ...?"; docs/vr-port/archive/ROUND26.md, "grasscut").
//
// - A held blade (vr_grasshands.cpp bladeSweep: the test the hanging moss's cut shares) swept faster than
//   vr_grass_cut_speed through the grass cuts the blades it crosses: each 8-unit cell of the burn map (vr_grassburn.hpp)
//   its length passes through, between its place last frame and now, is cut down to the blade's height over the floor
//   there (at least vr_grass_cut_min; a lower cut there stays). The cut is kept for the map in the burn map's chunks (its
//   texture's green: the same read as the burn), so a grass chunk streamed away and back is cut again; not saved.
// - Flat screen: a blade's swing (axe, knife...) cuts along its blow's path (flatplay::strikePath) the grass under it
//   in front of you (vr_grass_cut_flat 1: at vr_grass_cut_flat_height where the blade passed over the blades).
// - The trees' boughs (vr_treeboughs.hpp) are cut by the same blades, swings and shots.
// - Clippings: some cut cells drop a piece of blade (at most vr_grass_cut_clippings): it tumbles and flutters down,
//   lies vr_grass_cut_clip_life seconds and shrinks away; drawn with the blades (grass_vertex_shader: its seed + 2).
//   Over a hole a carve made it falls to the hole's floor, one that lay there before the carve too (carvebits).
// - A soft swish (the grass's rustle, pitched up; vr_grass_cut_sound) at most every 0.15 s.
// - Client side, the local player's blades only: another client sees your cuts only where its own copy of your swing
//   cut too (the flat swing: never; nothing is sent).
// - Grows back over vr_grass_cut_regrow seconds (0: never, the default).
// - vr_grass_cut_test [map]: a blade's sweep through the grass checked (the cells it crossed cut to its height,
//   nothing outside, the lowest cut kept either way round, a slow blade or Off cutting nothing, the clippings falling,
//   lying and gone, the shader reading it, kept across a stream away and back); in flat screen mode a swing of the axe.
#pragma once

#include "Zancle/Base/IntTypes.hpp"

#include <glm/vec3.hpp>
#include <glm/vec4.hpp>

namespace qvr
{
class SeatCtx;
class SeatStep;
class WorldStep;
} // namespace qvr
namespace qvr::grass::cut
{

// A clipping as the grass draws it: GrassInstance's layout (vr_grass.cpp checks it), 72 bytes.
struct Blade
{
    glm::vec4 posHeight{0.f};  // xyz: its bottom end, w: its length (units)
    glm::vec4 normYaw{0.f};    // xyz: its axis (bottom to top), w: yaw (its width's way)
    glm::vec4 lightWidth{0.f}; // rgb: the light where it was cut, a: half its width
    glm::vec4 floorSeed{0.f};  // rgb: a colour, a: 2 + its seed (the shader's mark for a clipping)
    za::U16   lightStyles[4]{};
};
static_assert(sizeof(Blade) == 72, "a clipping is a grass blade's 72 bytes");

struct Stats
{
    za::U32 cells{0};       // cells cut (since the map's start)
    za::U32 sweeps{0};      // sweeps that cut something
    za::U32 flatSwings{0};  // flat screen swings that cut something
    za::U32 clippings{0};   // clippings now
    za::U32 falling{0};     // of those, still falling
    za::U32 spawned{0};     // clippings dropped (since the map's start)
    za::U32 refloored{0};   // clippings whose floor a carve took: they fell on into the hole
    float   lastSpeed{0.f}; // the fastest held blade seen last frame (units/s; 0 none)
    double  lastMs{0.0};    // the last frame's work
};

// Each seat's frame after the hands are posed (vr_view.cpp, after grasshands::frame): its held blades' sweeps, its flat
// screen swings; and with the world's step (else null) the clippings' fall.
void frame(const SeatStep& seat, const WorldStep* world);

// The blade from `a0`..`b0` (last frame) to `a1`..`b1` (now) moving at `vel`: the grass cells it crossed cut (the
// cells newly cut). Off (vr_grass, vr_grass_cut): nothing.
int sweep(const glm::vec3& a0, const glm::vec3& b0, const glm::vec3& a1, const glm::vec3& b1, const glm::vec3& vel);
// A shot's path from `from` to `to` (a hitscan pellet's tracer line, vr_weaponfx.cpp; a projectile's move this frame,
// frame()): a few of the grass cells it goes through low in the blades nicked (vr_grass_cut_shot of them, cut to its
// height; cutburn). The cells cut.
int shotLine(const glm::vec3& from, const glm::vec3& to);

// A bit of a tree's needles cut off at `at` by a blade moving at `vel` (vr_treeboughs.cpp): it falls and lies as the
// grass's clippings do, among them (so only where grass is drawn), and its cut swishes.
void dropBit(const glm::vec3& at, const glm::vec3& vel, float len, const glm::vec3& colour);

// The clippings to draw (vr_grass.cpp draw): `count` of them; null with none.
[[nodiscard]] const Blade* clippings(int& count);

[[nodiscard]] const Stats& stats();

// The test's: the clippings within `radius` of `at` (across), those lying, and of these how many lie on nothing solid.
void hovering(const glm::vec3& at, float radius, int& near, int& lying, int& over);

void init();      // its commands (vr_grass_cut_test, _here, _clear, _info, _bench)
void testFrame(); // vr_grass_cut_test's steps, once a host frame

} // namespace qvr::grass::cut
