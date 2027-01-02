// vr_blastcarve.hpp -- the carved world's explosions (Path 3 stage C, docs/vr-port/DEFORMATION.md): every blast the game
// routes through T_RadiusDamage (a rocket's, a grenade's, an exploding box's, a monster's) next to a wall, floor or
// ceiling of the map's own -- or the destructible chunks, or a crater's own pieces -- carves a rough crater there
// (vr_geomod_explosions; its radius from the blast's damage times vr_geomod_explosion_scale, its kind's strength and
// its wall's material's multiplier -- vr_blastkinds.hpp -- clamped). Never in a wall
// with sky in it, nor on a door, lift or other brush model (the blast's surface is one of theirs: nothing).
//
// The crater is convex (the CSG's one tool, vr_deform.cpp): a polyhedron of 14-26 facets round a sphere squashed
// along the surface's normal, turned at random and its facets pushed in and out (vr_geomod_roughness) -- broken rock,
// not a polished ball -- all from a seed of the blast's place, so the same blast makes the same pieces (a replay, a
// test; saved games and multiplayer clients get the pieces themselves). Fewer facets for small blasts: fewer pieces.
//
// The work is spread over frames: a blast is queued (T_RadiusDamage carves nothing while the game walks its entities),
// the server promotes the world around it, merges the pieces and cuts the crater. Small jobs can advance in the same
// tick. Rubble follows the cut on the next tick (vr_rubble.hpp: chunks of the carved face's texture, dust).
// A carve is all or none: with fewer than vr_geomod_blast_reserve brush slots free, or the map's carved boxes
// all used, the blast carves nothing (the old craters stay: never undone to make room).
#pragma once

#include <glm/vec3.hpp>

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Container/Vector.hpp"
#include "edict.h"
#include "vr_blastkinds.hpp"
#include "vr_deform.hpp"

namespace qvr::blastcarve
{
inline constexpr double standOff = 0.2; // blast centre's distance out from the face, in radii

// The facets make the cut. The enclosing shape selects candidate brushes for local and network replay.
struct Plan
{
    deform::Carve                  shape;
    za::Vector<deform::FacetPlane> facets;
    glm::dvec3                     lo{}, hi{}; // actual bounds to promote around the facets
    glm::dvec3                     centre{0.0};
    glm::dvec3                     normal{0.0, 0.0, 1.0}; // the surface's, out of it
    double                         radius{0.0};           // the crater's nominal radius
    za::U32                        seed{0};
    char                           texture[16]{}; // actual contact, before promotion can replace the face
    bool                           struck{};      // by a monster's fists: carveview::Effect::Blow
};

// The crater of a blast whose surface point is `hit` (facing `normal`): deterministic in its arguments.
[[nodiscard]] Plan plan(const glm::dvec3&    hit,
                        const glm::dvec3&    normal,
                        double               radius,
                        double               roughness,
                        Material             material = Material::Unknown,
                        const brushes::Face& face     = {});

// A chip or a shot along a line into a wall. Depth is along the ray. A breach flares toward its exit.
[[nodiscard]] Plan chip(
    const glm::dvec3&    hit,
    const glm::dvec3&    normal,
    const glm::dvec3&    direction,
    double               radius,
    double               depth,
    bool                 through,
    double               roughness,
    Material             material,
    const brushes::Face& face);

// The crater radius a blast of `damage` gets (vr_geomod_explosion_scale, its kind's strength and its wall's material:
// vr_blastkinds.hpp; clamped by the tunables); 0: too small.
[[nodiscard]] double radiusFor(float damage, Kind kind = Kind::Other, Material material = Material::Unknown);

// What a blast did.
enum class Outcome : int
{
    Queued,     // a crater on its way
    Off,        // vr_geomod_explosions 0 (or no local game)
    Small,      // its radius under vr_geomod_blast_radius_min
    NoSurface,  // no wall, floor or ceiling within its reach
    BrushModel, // its surface a door's, lift's or other brush model's
    Sky,        // a wall with sky in it
    Full,       // fewer than vr_geomod_blast_reserve brush slots free, or the carved boxes all used
    Count
};
[[nodiscard]] const char* outcomeName(Outcome o);

// Where a blast came from (geomodkinds): its kind (Count: read off the inflictor, kindOf), whether through Arcane
// Dimensions' own radius damage (its unknown blasts AdOther), and its centre when not the inflictor's origin (AD's
// brush-model inflictors: their middle).
struct Source
{
    Kind      kind{Kind::Count};
    bool      ad{false};
    bool      hasOrigin{false};
    glm::vec3 origin{0.f};
};

// T_RadiusDamage's blast: at its `inflictor` (its origin, the way it flew: its velocity), `damage`; `ignore` the
// entity it hit (a rocket's `other`; the world, or null). Off (vr_geomod 0, or vr_geomod_explosions 0): nothing is
// carved. The server's VM current.
Outcome blast(edict_t* inflictor, float damage, const edict_t* ignore, const Source& from = {});

// The world pieces meeting lo..hi merged where two make one convex brush with the same looks (the originals removed,
// the merged made); how many brushes fewer. A crater's step before its cut (carvefast6: the merge after it is the
// cut's own, cutMergeIn); a remote client's replay of it (vr_geomod_net.cpp).
int mergeIn(const glm::dvec3& lo, const glm::dvec3& hi);

// carvefast6: a crater's cut and the merge of its pieces as one edit: the chunks `s` reaches cut by `facets`
// (deform's cut), their pieces merged in memory with the world pieces round them (mergeIn's rule, the box `s`'s
// bounds and 16 units), then the chunks and the pieces merged away removed and the pieces left made, at once. How
// many chunks were cut; `made` the brushes made (-1: refused, they would not fit). A crater's cut step; a remote
// client's replay of it (vr_geomod_net.cpp).
// carveislands: the pieces the cut leaves hanging in the air (vr_carveislands.hpp: islands the carve made, within
// vr_geomod_island_max) go in the same edit -- never made, or removed with the chunks; `debris`: they fall as rubble
// chunks here (a remote client's own, as the crater's rubble; the server's are thrown in the crater's last step).
int cutMergeIn(const deform::Carve& s, const za::Vector<deform::FacetPlane>& facets, int& made, bool debris = false);

// Queue a staged weapon cut. The spot owns the shot until its cut is refused or published.
[[nodiscard]] Outcome wound(Plan&& plan, int spot);

// The drill's round hole (vr_drill.cpp, drill6): a polyhedron of even facets tangent to the sphere of `radius` round
// `centre` (turned by a seed of the place: deterministic), `normal` the wall's (out of it). Queued and carved as a
// blast's crater, over frames (promote, merge, cut, merge), without its rubble (the drill throws its own chips).
// Queued, or Off, Sky or Full as a blast.
[[nodiscard]] Plan sphere(const glm::dvec3& centre, const glm::dvec3& normal, double radius);
Outcome            bore(const glm::dvec3& centre, const glm::dvec3& normal, double radius, bool woodOnly = false);

// Once a server frame (VR_ServerFrameEnd): advance the active crater. After rubble, start the next queued promotion.
void serverFrame();
// A frame with no server tick (the screen faster than the server's 72 Hz): the craters' steps taken in these, where
// there is time; a tick's frame takes one only if none of them could (serverFrame).
void betweenTicks();
// Every queued crater carved now (the self-test; a save, VR_GeomodBeforeSave: geomodsave).
void flush();
// The quit (VR_ServerShutdown): a crater under way let go while the brushes its staged pieces are in and the pool its
// job runs on are still there (left to the statics' end, vr_brushes.cpp's could be gone first).
void shutdown();
// Craters queued, not done yet (the perf test waits on none).
[[nodiscard]] int pending();
// The first queued crater's step (0 Stage .. 4 Rubble: vr_blastcarve.cpp's Step); -1: none queued (the save test's).
[[nodiscard]] int pendingStep();

struct Stats
{
    int    outcomes[static_cast<int>(Outcome::Count)]{};
    int    carved   = 0;                    // craters cut
    int    refused  = 0;                    // promoted or cut refused (did not fit): should stay 0 (the reserve)
    int    pieces   = 0;                    // brushes the last crater's promote + cut made
    int    promoted = 0, cut = 0, made = 0; // since the reset: pieces promoted, brushes cut, the pieces made for them
    int    merged    = 0;                   // since the reset: brushes fewer by merging the promoted pieces
    double promoteMs = 0.0, mergeMs = 0.0, cutMs = 0.0; // the last crater's steps
    double worstMs = 0.0;                               // the slowest step since the stats were reset
    // geomodperf3: the most server frames from a blast to its hole (the cut shown) since the reset, the last one's, and
    // the cuts and merges whose pool work was done again on the main thread (a brush changed meanwhile).
    int holeFrames = 0, lastHoleFrames = 0, redone = 0;
    // questr29: the same on the wall clock (ms from the blast queued to its cut's commit: the most, the last), and the
    // sums over the holes since the reset (their means: the perf test's line; a headset's frames are not 1/72 s each)
    double holeMs = 0.0, lastHoleMs = 0.0, holeMsSum = 0.0;
    int    holeFramesSum = 0, holes = 0;
    // carveislands: since the reset: the islands the cuts took away, their pieces, and the islands left (too big, or
    // hanging before the carve)
    int islands = 0, islandPieces = 0, islandsLeft = 0;
    // geomodkinds: the last blast that found its surface -- its kind, its wall's texture and material, its radius.
    Kind     lastKind{Kind::Other};
    Material lastMaterial{Material::Unknown};
    char     lastTexture[16]{};
    double   lastRadius = 0.0;
};
[[nodiscard]] const Stats& stats();
void                       resetStats();

// The last crater cut (its plan; false: none yet this map) -- the self-test's.
bool lastPlan(Plan& out);

} // namespace qvr::blastcarve
