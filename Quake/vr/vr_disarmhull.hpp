// vr_disarmhull.hpp -- an armed humanoid's disarm volumes: convex hulls of what is drawn (archive/ROUND23.md, "Disarm volumes
// as hulls of the drawn triangles").
//
// His note (2026-10-31): the volumes were capsules off the weapon model's box (its local x the axis, half its larger
// cross side the radius: an axe's head made it twice the axe, a knight's sword whose blade is not its model's x got a
// near-sphere round half the body and an upright line across a level blade) and a hand line from its grip towards a
// shoulder guessed from its row (floating off the drawn hand). Now each volume is the convex hull of the triangles drawn:
// - the weapon: its model's triangles in their own space (held's drawn mesh: its frame's pose, the networked scale and
//   offset), the hull made once per mesh, placed each query where the weapon is drawn (hitreact::drawnWeapon: after
//   every client step; not drawn lately: the server's place);
// - the hand: the drawn body's vertices on its hand (and, apart, on its forearm: no part of the hand) (agarms::armPart: its skin's chain, not
//   the ragdoll rig's bones; the authored rig as drawn: drawnpose::armedMesh; a ragdoll's: ragdoll::skinnedVertices;
//   neither: none, never the animation frame's), made once a frame.
// One query (gap) for every user: shots (a path), melee strikes (a sweep, its own thickness) and body blows (a point),
// each with its own signed grow (units: each face moved out, or in, by it; 0 the hull itself).

#pragma once

#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/mat3x3.hpp>
#include "q_defs.h"
#include "edict.h"

#include "Zancle/Container/Vector.hpp"

#include <box3d/math_functions.h>

namespace qvr::disarmhull
{

struct Hull
{
    za::Vector<b3Vec3>    corners; // its corners (Box3D's quickhull, at most `budget` of them)
    za::Vector<glm::vec4> planes; // its faces (n, w): n.x <= w for every point it was made of (pushed out to hold them)
    za::Vector<glm::ivec2> edges; // corner pairs (drawing)
    float                  slack{0.f}; // the most a point lay outside the corners' hull (the planes pushed out by it)
    glm::vec3              lo{0.f}, hi{0.f}; // the points' box
    int                    points{0};        // how many it was made of
    bool                   ok{false};
};

// A hull where it is: world = origin + axes * local.
struct Placed
{
    const Hull* hull{nullptr};
    glm::mat3   axes{1.f};
    glm::vec3   origin{0.f};
};

// The hull of the points (none, or all in a plane: their box's).
void make(const glm::vec3* points, int count, Hull& out);

// The gap (units) between the path a..b (world; a point if a == b) and the hull grown by `grow` (signed: each face
// moved out by it; under 0 in). 0 or less: they meet; `along` (if given) the path's share where it first does (or its
// nearest point's, if they do not).
[[nodiscard]] float gap(const Placed& p, const glm::vec3& a, const glm::vec3& b, float grow, float* along = nullptr);

// Spheres (world centre, radius in w: a fist's) against the hull: the least of each one's gap (gap() of
// its centre less its radius; 0 or less: met), done as soon as one is `stopAt` near or nearer. With hitsOnly,
// a miss can return any value above stopAt. Diagnostic queries still measure the nearest miss.
[[nodiscard]] float spheresGap(const Placed& p, const za::Vector<glm::vec4>& spheres, float stopAt, bool hitsOnly = false);

// Armed humanoid's held weapon `p` as drawn now (its drawn model's hull, where drawn). False: no drawn surface.
[[nodiscard]] bool weapon(edict_t* p, Placed& out);

// Where a hand's hull came from: its body as drawn on the authored rig alive (drawnpose::armedMesh), its ragdoll's.
enum class HandSource : int
{
    None    = 0,
    Live    = 1,
    Ragdoll = 2,
};
// A hand's volume: two hulls, its hand and its forearm (agarms::armPart; one hull of both was a concave arm's hull, far
// larger than either: his note 2026-11-01 18:35). Only the hand counts as the hand (gap, boxGap, draw); the forearm is
// kept to tell a blow or a grab on it from one on the hand or the weapon beside it (his note 2026-12-24 20:45: "the
// actual hand only and the actual weapon only").
inline constexpr int handParts = 2; // 0 the hand, 1 its forearm
struct HandPlaced
{
    Placed part[handParts]; // (a part with no vertices: its hull null)
};
// Armed humanoid `g`'s hand on `side` (0 the main weapon's, 1 the left one's: agarms::ragdollGrip) and its forearm as
// drawn now (world); `source` (if given) where from, `inDraw` whether it was made while its frame drew it. False: no
// rig, not drawn lately (no hand volume: never its animation frame's).
[[nodiscard]] bool hand(edict_t* g, int side, HandPlaced& out, HandSource* source = nullptr, bool* inDraw = nullptr);
// ... for Show Disarm Volumes: also kept as drawn (disarmhull 23 / 24, the tests' check of what he sees).
[[nodiscard]] bool handShown(edict_t* g, int side, HandPlaced& out);
// gap() of the hand itself, never its forearm (its part[1]).
[[nodiscard]] float gap(const HandPlaced& h, const glm::vec3& a, const glm::vec3& b, float grow, float* along = nullptr);
// A broad test for gap(): no more than the gap of any path within the box lo..hi (world), the hull grown by `grow`
// (disarmhull 30 / 31 / 32: VR_AG_StrikeMeets' sweep skipped when its points' box is clear of both volumes).
[[nodiscard]] float boxGap(const Placed& p, const glm::vec3& lo, const glm::vec3& hi, float grow);
[[nodiscard]] float boxGap(const HandPlaced& h, const glm::vec3& lo, const glm::vec3& hi, float grow);

// The hull's edges grown by `grow` (Show Disarm Volumes).
void draw(const Placed& p, float grow, const glm::vec4& colour, float width);
// ... the hand's, its forearm not.
void draw(const HandPlaced& h, float grow, const glm::vec4& colour, float width);

// vector disarmhull(entity e, float what, vector a, vector b, float grow) (QC; vr_armedgrunt_shot.qc, _parry.qc...).
void PF_disarmhull();

} // namespace qvr::disarmhull
