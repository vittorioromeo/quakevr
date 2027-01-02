// vr_deform.hpp -- the Red Faction-like world-deformation experiment (path 1): destructible geometry is fine
// `func_qvr_brush` chunks (vr_brushes.hpp). vr_test_chunkwall raises a wall of them; the vr_test_carve_* commands
// subtract a shape (sphere, capsule, cylinder) from the chunks near the crosshair. Removing a chunk drops its
// entity, and with it its collision, its reserved-slot draw and its baked light, so the hole is real (walk and
// shoot through it) and visible, and the neighbours relight through it. The navmesh (M3) and vis (M4) come later.
// Path 3 (vr_geomod.hpp): vr_test_carve_world carves the map's own walls -- their brushes promoted to runtime ones
// around the shape first, then cut as the chunks are. docs/vr-port/DEFORMATION.md.
#pragma once

#include <glm/vec3.hpp>

#include "Zancle/Container/Vector.hpp"
#include "vr_brushes.hpp"

namespace qvr::deform
{

// Registers the experiment's commands: vr_test_chunkwall, vr_test_carve_sphere, vr_test_carve_capsule,
// vr_test_carve_cylinder, vr_test_carve_world. The carves refuse, saying so, while the destructible world is off
// (vr_geomod 0, geomod::enabled). (The explosions' carve: vr_blastcarve.hpp, the chunks cut with the world.)
void registerCommands();

// ---------------------------------------------------------------------------------------------------------------------
// The carve shapes and the CSG (DEFORMATION.md Â§4), shared with the carved world (vr_geomod.cpp).

enum class ShapeKind
{
    Sphere,
    Capsule,   // a segment swept by a radius: round ends
    Cylinder,  // the same segment, flat ends
    Courses,   // six planes around a brick opening and three for each narrower course
    Splinters, // a tapered octagon, with two planes per attached wood or glass fragment
    Taper      // a chip or puncture with two caps parallel to the struck face
};

// A shape: a spine (a point for a sphere, a segment for a capsule/cylinder) and a radius.
struct Carve
{
    ShapeKind  kind = ShapeKind::Sphere;
    glm::dvec3 a{0.0}; // spine start (sphere: the centre)
    glm::dvec3 b{0.0}; // spine end (sphere: equal to a)
    double     radius{0.0};
    bool       woodOnly{false}; // chainsaw: filter every chunk, including a retry after a brush edit
};

// A convex shape's facet: its outward unit normal and distance (dot(x, n) <= d inside).
struct FacetPlane
{
    glm::dvec3 n{0.0, 0.0, 1.0};
    double     d{0.0};
};

// The shape's facet planes: `detail` the icosphere frequency for the sphere and capsule (20*detail^2 faces), the
// cylinder's sides detail*6 (6..40) and its two ends.
[[nodiscard]] za::Vector<FacetPlane> shapeFacets(const Carve& s, int detail);
// The shape's bounds (world space).
void shapeBounds(const Carve& s, glm::dvec3& lo, glm::dvec3& hi);
// The convex brush b cut by the plane (n, d), the part where dot(x, n) <= d kept: its faces that still meet that side,
// plus the cut face (texture `tex`, the world's alignment) when the plane passed through. Empty if none is left. A
// plane within cutSnap of b's side (grazing it, or past it by less) leaves b whole (or empty): no slab of no volume.
// Pass an empty brush in outside for the other half. It must be distinct from the input.
constexpr double             cutSnap = 1.0 / 256.0;
[[nodiscard]] brushes::Brush clipKeepInside(
    const brushes::Brush& b,
    const glm::dvec3&     n,
    double                d,
    const char*           tex,
    const glm::dvec3*     grain   = nullptr,
    brushes::Brush*       outside = nullptr);
// Append pieces that fit the brush plane budget. Discard the result on failure.
[[nodiscard]] bool fitFaces(brushes::Brush b, const char* tex, za::Vector<brushes::Brush>& out, int depth = 0);
// "chunk \ shape" as disjoint convex brushes. Cut faces get `tex`.
[[nodiscard]] za::Vector<brushes::Brush> decomposeChunk(const brushes::Brush&         chunk,
                                                        const za::Vector<FacetPlane>& facets,
                                                        const char*                   tex,
                                                        ShapeKind                     profile = ShapeKind::Sphere);

// The world's own walls carved (Path 3, vr_geomod.hpp): the world brushes around the shape promoted to runtime brushes
// (vr_geomod's promote), then every runtime brush the shape reaches cut (the bedrock pieces left whole).
struct WorldCarveStats
{
    int    promoted  = 0; // world brushes promoted (pieces made from them, then)
    int    pieces    = 0; // ... the runtime brushes made by the promotion
    int    bedrock   = 0; // ... of which bedrock (the void the map's walls enclose: drawn, never cut)
    int    cut       = 0; // runtime brushes the shape cut
    int    made      = 0; // ... the brushes made in their place (-1: refused, they did not fit: nothing cut)
    double promoteMs = 0.0, cutMs = 0.0;
};
// False (nothing changed) without a local game, or when the promotion was refused (said on the console). The self-test
// takes the two steps apart (`promoteStep`, `cutStep`), as the explosions do (one a frame: vr_blastcarve.cpp).
// `facets`: the cut's polyhedron instead of shapeFacets(s, detail) (an explosion's rough crater), within `s`'s bounds.
bool carveWorld(const Carve&                  s,
                int                           detail,
                WorldCarveStats&              st,
                bool                          promoteStep = true,
                bool                          cutStep     = true,
                const za::Vector<FacetPlane>* facets      = nullptr);

// geomodperf3: the world carve's two steps in parts, for an explosion's crater over frames (vr_blastcarve.cpp).
// promoteBox: the region carveWorld promotes (geomod::stage's). The cut: cutGather (main thread: the runtime brushes
// the shape reaches, copied), cutSolve (any thread: their pieces, on the job pool), cutApply (main thread: the chunks
// removed and the pieces made, all or none, recorded for the remote clients; gathered and solved again there if a brush
// changed since the gather). carveWorld's cut is the three at once: the same pieces, the same ids.
void snapPromotion(glm::dvec3& lo, glm::dvec3& hi);
void promoteBox(const Carve& s, glm::dvec3& lo, glm::dvec3& hi);
struct CutWork
{
    bool                                   insides{};
    ShapeKind                              profile{};
    za::Vector<brushes::Brush>             chunks;       // the brushes the shape reaches (copies)
    za::Vector<za::Vector<brushes::Brush>> pieces;       // [chunk]: its pieces (cutSolve's)
    char                                   fallback[16]; // (a chunk without faces: the current texture)
    za::U32                                serial{0};    // brushes::editSerial() at the gather
    // carvefast2: the textures the pieces can take (the gather's, main thread), and each piece's model built on the
    // pool (cutSolve's with `prebuild`: [chunk][piece]; empty: built on the main thread)
    brushes::TextureTable                     textures;
    za::Vector<za::Vector<brushes::Prebuilt>> built;
    brushes::Swap                             swap; // the chunks removed, the pieces made (cutSwap's)
    bool                                      swapSet{false};
};
void               cutGather(const Carve& s, CutWork& w);
[[nodiscard]] bool cutReaches(const Carve& s, const glm::dvec3& lo, const glm::dvec3& hi);
void               cutSolve(const za::Vector<FacetPlane>& facets, CutWork& w, bool prebuild = false);
int                cutApply(const Carve& s, const za::Vector<FacetPlane>& facets, CutWork& w, int& piecesOut);
// geomodquest: cutApply in two parts, the pieces prepared between them (brushes::swapBegin, swapPrepare): cutSwap sets
// the swap (false: refused, the pieces would not fit: said), cutCommit makes it (gathered, solved and set again first
// if a brush changed since; piecesOut -1: refused then) and returns the chunks cut.
bool cutSwap(const Carve& s, const za::Vector<FacetPlane>& facets, CutWork& w);
int  cutCommit(const Carve& s, const za::Vector<FacetPlane>& facets, CutWork& w, int& piecesOut);

// The last vr_test_carve_world's shape and the point it was aimed at (the crosshair's: crosshair::target); false: none
// this session (the self-test's aim phase).
bool lastWorldCarve(Carve& s, glm::dvec3& aimedAt);

} // namespace qvr::deform
