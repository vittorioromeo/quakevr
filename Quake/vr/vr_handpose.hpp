// vr_handpose.hpp -- where the tracked hands end up in the world: collision with the level
// (hands and weapon muzzles), and the weight of what they hold (its spring: vr_weight.cpp).

#pragma once

#include <glm/vec3.hpp>
#include "vr_hands.hpp"

namespace qvr::handpose
{

// Before two-handed aiming: collisions. `turnYaw` is the play space's.
void resolvePositions(hands::State& s, float turnYaw);

// After two-handed aiming: the weight (what each hand holds, through its spring; vr_weight.cpp).
void weightDirections(hands::State& s, float turnYaw);

// Whether the weapon in `hand` is pushed back by a wall (no two-handed grip then).
[[nodiscard]] bool gunColliding(int hand);

// How far this frame's resolvePositions moved `hand` (out of the walls, with what it holds; vr_debug_hand_offset).
#if !defined(QVR_SERVER_TU) && !defined(QVR_SHARED_TU)
[[nodiscard]] glm::vec3 wallPush(int hand);
#endif

// crouchfps: while one lives, the lines gunBack, gunDepth, gunFloorDepth and the point depths below trace are kept,
// and the same line (both ends bit for bit) asked again is what it met the first time, not traced again. A wall
// search (vr_flatsight.cpp wallSearch) looks at the weapon where it stands three times over (the slide's look, the
// way back's first round, the tilt's look before it turns: 2 of a free hand's 3 looks are the same lines) and again
// at the same places from its steps. Nothing in the world may move while one lives: a search's own scope, no longer.
class LineMemo
{
public:
    LineMemo();
    ~LineMemo();
    LineMemo(const LineMemo&)            = delete;
    LineMemo& operator=(const LineMemo&) = delete;
};

// Flatscreen play's stop (vr_flatsight.cpp): how far the weapon in `hand`, at `pos` turned to `rot` with its muzzle `muzzle`
// from the hand, must go along `way` (a unit vector, into the body) for the lines from `from` (his head: clear) to its
// points to meet no surface, at most `most`. The same points, traces and margin as the headset's stop, along a set way
// rather than the least way out: the hand's place in the view is the pose's, and a slide along a wall takes it off it.
// `margin` (units; flatscreen play's vr_flat_wall_margin): a wall (not a floor or a ceiling) must also be this far off
// each point, the hand's own included, so the weapon and the hand on it stop short of the wall, not on it (0: as above).
[[nodiscard]] float gunBack(
    int              hand,
    const glm::vec3& from,
    const glm::vec3& pos,
    const glm::vec3& rot,
    const glm::vec3& muzzle,
    const glm::vec3& way,
    float            most,
    float            margin);

// The same weapon's points, as they stand: how deep the deepest is past the first wall on the line from `from` to it
// (0: all clear; floors and ceilings not counted). Flatscreen play's muzzle tilt at a wall (vr_flatsight.cpp, pushBack)
// tries its angles with it. A point counts `margin` deeper (`handMargin` for the hand's own point), so one that short
// of a wall counts as in it. `normal` (if given): the deepest point's wall's normal, out of it (left as it was when all
// is clear). `stopPast` (crouchfps): a search's step that asks only whether the weapon is deeper than this stops at the
// first point that is (the one that was at the last such step first), and the depth is then that point's, not the
// deepest; no deeper than `stopPast`, the depth is the deepest's as ever. In a wall each step cost every point's lines
// (a crouch in a carved hole with a gun in each hand: 2,300 lines a pose, three poses a frame walking).
inline constexpr float gunDepthWhole = 1e30f; // stopPast: every point (the deepest's depth)
[[nodiscard]] float    gunDepth(
    int              hand,
    const glm::vec3& from,
    const glm::vec3& pos,
    const glm::vec3& rot,
    const glm::vec3& muzzle,
    float            margin,
    float            handMargin,
    glm::vec3*       normal   = nullptr,
    float            stopPast = gunDepthWhole);

// The same weapon's points against floors only (a surface whose normal's up is more than gunDepth's wall limit): how
// deep the deepest is under the first floor on the line from `from` to it, counted `margin` deeper (0: all `margin` or
// more over it). Flatscreen play lying down: the gun laid flush on the floor (vr_flatsight.cpp, vr_flat_prone_floor).
// `deepest` (if given): that point off the hand (world axes; the hand itself is 0, the muzzle `muzzle`), for the
// status. `stopPast`: as gunDepth's.
[[nodiscard]] float gunFloorDepth(
    int              hand,
    const glm::vec3& from,
    const glm::vec3& pos,
    const glm::vec3& rot,
    const glm::vec3& muzzle,
    float            margin,
    glm::vec3*       deepest  = nullptr,
    float            stopPast = gunDepthWhole);

// The same weapon's points: the nearest's distance from `eye` (units), and (with `s`) the deepest one's depth in his torso
// (`torsoDepth`, units, 0 out; flatplay::torsoGap). No traces.
[[nodiscard]] float gunNearest(
    int                 hand,
    const glm::vec3&    eye,
    const glm::vec3&    pos,
    const glm::vec3&    rot,
    const glm::vec3&    muzzle,
    const hands::State* s          = nullptr,
    float*              torsoDepth = nullptr);

// One point (an empty hand), the same way: how deep it is past the first wall on the line from `from` to it, counted
// `margin` deeper (0: clear; floors and ceilings not counted). Flatscreen play's free hand at a wall (vr_flatsight.cpp).
[[nodiscard]] float pointWallDepth(const glm::vec3& from, const glm::vec3& point, float margin);

// And past the first surface of any kind, floors and ceilings too (each `margin` deeper): a flat punch or shove
// stopping on the floor as on a wall (his words 2026-11-28: crouched, aiming down, the fists went through the floor;
// vr_flatplay.cpp handOffWall).
[[nodiscard]] float pointSurfaceDepth(const glm::vec3& from, const glm::vec3& point, float margin);

// vr_gun_wall_depth: each hand's weapon as drawn last frame (held or carried), how far into the level it goes (its
// model's points past the surfaces the lines from the hand to them meet), and how far the walls held the hand out.
void gunWallDepth_f();

void reset();

} // namespace qvr::handpose
