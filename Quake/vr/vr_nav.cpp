// vr_nav.cpp -- navmesh pathfinding for walking monsters (vr_nav.hpp; docs/vr-port/NAVMESH.md).

#include "vr_nav.hpp"
#include <stdlib.h>
#include "q_types.h"
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/mat3x3.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include <glm/vector_relational.hpp>
#include <glm/gtc/constants.hpp>
#include "q_defs.h"
#include "sys.h"
#include "strl_fn.h"
#include "common.h"
#include "bspfile.h"
#include "mathlib.h"
#include "cmd.h"
#include "pr_comp.h"
#include "progs.h"
#include "server.h"
#include "console.h"
#include "gl_model.h"
#include "world.h"
#include "host.h"
#include "Zancle/Base/Macros.hpp"
#include "Zancle/Base/Strchr.hpp"
#include "vr_profile.h"

#include "vr_box3d.hpp"
#include "vr_brushes.hpp"
#include "vr_climbrope.hpp"
#include "cvars/vr_cvars_misc_n.hpp"
#include "vr_diskcache.hpp"
#include "vr_edictindex.hpp"
#include "vr_entref.hpp"
#include "vr_geom.hpp"
#include "vr_hull.hpp"
#include "vr_jobs.hpp"
#include "vr_mem.hpp"
#include "vr_lines.hpp"
#include "vr_navshaft.hpp"
#include "vr_geomod.hpp"
#include "vr_svtickprof.h"
#include "vr_portals.hpp"
#include "vr_progs.hpp"
#include "vr_srvrandom.hpp"
#include "vr_testkit.hpp"
#include "vr_trace_server.hpp"
#include "vr_api_progs.h"
#include "tunables/vr_tunables_misc_s.hpp"
#include "tunables/vr_tunables_nav.hpp"

#include "DetourCommon.h"
#include "DetourNavMesh.h"
#include "DetourNavMeshBuilder.h"
#include "DetourNavMeshQuery.h"
#include "DetourNode.h"
#include "Recast.h"

#include "Zancle/Algorithm/LowerBound.hpp"
#include "Zancle/Algorithm/Sort.hpp"
#include "Zancle/Algorithm/Unique.hpp"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/Memcmp.hpp"
#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strlen.hpp"
#include "Zancle/Base/Strncmp.hpp"
#include "Zancle/Base/Strstr.hpp"
#include "Zancle/Chrono/Clock.hpp"
#include "Zancle/Concurrency/Atomic.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Ceil.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Floor.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "Zancle/String/String.hpp"


namespace qvr::nav
{
void pathbench_f();  // (vr_nav_pathbench: by the chasers' path search, below)
void sharestats_f(); // (vr_nav_sharestats: by chaseSearch, below)

namespace
{

// Bumped whenever the build could make another mesh from the same input (the steps, their constants, the areas).
// 2: drop and lift links. 4: the narrow band (vr_nav_narrow; 3 its first try, drop links from the band). 5: teleporter
// links (5 their first try). 7: the lifts' shafts carved (areaShaft, NAVMESH.md 24).
constexpr unsigned navVersion  = 9; // exact Detour BV tree sizes
constexpr char     navMagic[5] = "QVNM";

// Detour's areas and flags. areaNarrow: the narrow band's dry floor (closer to walls and ledges than the clearance).
// areaShaft: a lift shaft's dry floor (vr_navshaft.hpp), areaShaftLive while the lift is up over it (vr_shaft_cost).
constexpr unsigned char  areaGround = 1, areaWater = 2, areaSlime = 3, areaLava = 4, areaDrop = 5, areaLift = 6,
                         areaNarrow = 7, areaTele = 8, areaShaft = 9, areaShaftLive = 10;
constexpr unsigned char  rcNarrowArea = 62; // (Recast's area of the band's spans, till the polygons get theirs)
constexpr unsigned char  rcShaftArea  = 61; // (... and of a shaft's floor's spans)
constexpr unsigned short flagWalk = 1, flagBlocked = 2, flagDrop = 4, flagLift = 8, flagTele = 16;

constexpr int maxPath    = 256;  // polygons in a monster's path
constexpr int maxCorners = 6;    // a path's straight corners looked at a step
constexpr int queryNodes = 4096; // Detour's search nodes per query

constexpr za::SizeT maxClasses = 32; // size classes a map can have

// Recast is y-up: Quake's (x, y, z) is Recast's (x, z, -y) (a turn, so the windings keep their sense).
glm::vec3 toRc(const glm::vec3& q)
{
    return {q.x, q.z, -q.y};
}

glm::vec3 fromRc(const float* r)
{
    // NOLINTNEXTLINE(clang-analyzer-security.ArrayBound): r is a Recast vec3 (3 floats)
    return {r[0], -r[2], r[1]};
}

double msSince(za::I64 t0)
{
    return static_cast<double>(za::Clock::nowNanoseconds() - t0) / 1e6;
}

// A lift's (func_plat's) or train's ride between two of its stops: the mover's origin at each, its bounds (its own
// space); `both`: either way (a lift), else a to b only (a train's leg).
struct Ride
{
    int       mover;
    glm::vec3 a, b, mins, maxs;
    bool      both;
};

// A teleporter a monster may use (a trigger_teleport, not players-only, with a destination): its trigger's edict and
// box (Quake's space), where a monster arrives (the destination's point: Quake's teleport puts its origin there);
// `walked`: a gate a monster walks through (portals::teleporterWalked: it must fit the aperture), else touching it
// teleports; `paired`: it comes out of another gate's face (portals::teleporterPaired).
struct Gate
{
    int       trigger;
    glm::vec3 lo, hi, dest;
    bool      walked, paired;
};

// The map's walls and floors as triangles (Recast's space), the walkable ones (Quake's floor rule) marked.
struct Geometry
{
    za::Vector<float>         verts;
    za::Vector<int>           tris;
    za::Vector<unsigned char> walkable;             // RC_WALKABLE_AREA or RC_NULL_AREA
    za::Vector<int>           triBrush;             // [triangle]: the brush (solids) it is a face of
    glm::vec3                 bmin{0.f}, bmax{0.f}; // Recast's space
    // The brushes themselves (Quake's space), each filled as solid in the heightfield (a face's triangles alone leave
    // the inside open: a floor under a func_wall or inside a clip brush would stay walkable), with their flat bounds
    // (x, y lo; x, y hi).
    za::Vector<glm::vec4>       planes;
    za::Vector<hull::NavBrush>  solids;
    za::Vector<hull::NavSub>    entitySubs; // the still brush entities at the map's origin: their submodel, first solid
    za::Vector<glm::vec4>       boxes;
    za::Vector<Ride>            rides;  // the lifts' and trains' rides (gatherRides)
    za::Vector<Gate>            gates;  // the teleporters (gatherGates)
    za::Vector<navshaft::Shaft> shafts; // the lifts' shafts (navshaft::shafts at the gather), carved as areaShaft
    float                       shaftMargin = -1.f; // (vr_shaft_margin at the gather; -1: vr_shaft 0, none carved)
    // The world model at the gather (sv.worldmodel then): the pool's tile builds read its contents (areaAt) through it,
    // never through the server's globals, which a map load changes; it lives until VR_OnClearMemory joins them.
    qmodel_t* world   = nullptr;
    za::U64   hash    = 0;
    int       brushes = 0, clipBrushes = 0, entityBrushes = 0;
    int       cutBrushes = 0; // (reaching beyond the world's box: cut to it, triangulate)
    double    ms         = 0.0;
};

// A tile's navmesh data (dtAlloc'ed: the navmesh frees it).
struct Tile
{
    int            x, y;
    unsigned char* data;
    int            size;
};

// A tile's polygons as Recast left them (the build's, until its data is made with its links).
struct TileSrc
{
    int               x, y;
    rcPolyMesh*       pmesh;
    rcPolyMeshDetail* dmesh;
};

// An off-mesh link (Recast's space): a drop off a ledge (areaDrop), a ride on a lift or train (areaLift, its ride's
// index plus one as the id) or a teleporter (areaTele, its gate's index plus one; a far link: DetourNavMesh.cpp's
// connectFarOffMeshLinks joins it to any tile).
struct Link
{
    float          pos[6];
    float          rad;
    unsigned char  dir, area;
    unsigned short flags;
    unsigned       id;
};

// The build's settings (settingsNow).
struct Settings
{
    float cs, ch, climb, slope, clearance;
    int   tile;
    float drops, dropMax, dropMaxBig, lifts; // (the links': vr_nav_drop, its heights, vr_nav_lifts)
    float narrow;      // (vr_nav_narrow: the narrow band's clearance, times the half width; 0 none)
    float teles;       // (vr_nav_teleports)
    float shaftMargin; // (vr_shaft_margin; -1: no shafts carved, vr_shaft 0)
};

// A prop's footprint cut out of the navmesh (props as obstacles): a convex outline (Quake's x, y) and its height's span.
constexpr int maxObstacleVerts = 16;
struct Obstacle
{
    float     xy[maxObstacleVerts * 2]{};
    int       count = 0;
    float     zlo = 0.f, zhi = 0.f;
    glm::vec2 lo{0.f}, hi{0.f}; // its outline's bounds
};

// One tile rebuilt with the props' obstacles on it (a batch's, on the pool): its tile, the obstacles reaching it and
// its links (as the mesh has them), and the job's data (null: nothing walkable left).
enum class TileResult
{
    failed,
    empty,
    built
};

struct ObstacleTile
{
    int                           x = 0, y = 0;
    za::SmallVector<za::SizeT, 4> obstacles; // indices into the batch snapshot
    Tile                          out{0, 0, nullptr, 0};
    double                        ms     = 0.0;
    TileResult                    result = TileResult::empty;
    bool                          carved = false,
                                  carveFlagged = false; // (geomodnav: built from the carved world; flagged by a carve for this batch)
};

// navshare: an unreachable foe's search, kept for the chasers after (chaseSearch). A partial search goes through every
// polygon the walker can reach (its island) and ends at the one nearest the foe; any chaser starting on that island
// heads there too, found by a short search to that polygon instead of going through the whole island again.
constexpr int shareSlots = 32;
struct ShareIsland
{
    const dtQueryFilter*  filt = nullptr;
    dtPolyRef             end = 0, best = 0; // the foe's polygon (unreachable), the island's polygon nearest it
    float                 endPt[3]{};        // the foe's point the search went for (Recast's space)
    za::U32               gen = 0;           // the class's gen it was made in
    double                at  = -1e30;       // when (server time)
    za::Vector<dtPolyRef> reach;             // the island's polygons, sorted
    za::U32               flood = 0;         // or the flood that holds them (Flood::id; 0: `reach`)
};

// Every polygon that can be reached from one, however many (reachyou; chaseSearch): made when a search ran out of
// Detour's nodes (ad_tears' islands have more polygons than queryNodes), so it couldn't tell whether the foe can be
// reached. A walker standing on one of them reaches at most these: a foe on none of them can't be reached by it. Kept
// while the class's gen is the same.
constexpr int floodSlots = 8;
struct Flood
{
    const dtQueryFilter*      filt = nullptr;
    za::U32                   id = 0, gen = 0; // (id 0: none)
    za::Vector<int>           base;            // [tile]: its first polygon's place in `in`
    za::Vector<unsigned char> in;              // [base[tile] + polygon]: reached
    za::Vector<dtPolyRef>     polys;           // the reached ones

    [[nodiscard]] bool has(const dtNavMesh& mesh, dtPolyRef ref) const
    {
        unsigned salt = 0, tile = 0, poly = 0;
        mesh.decodePolyId(ref, salt, tile, poly);
        return in[static_cast<za::SizeT>(base[tile]) + poly] != 0;
    }
};

struct BrushSet
{
    za::Vector<glm::vec4>      planes;
    za::Vector<hull::NavBrush> brushes;
};

// The carved world as the navmesh's tiles see it (geomodnav; vr_geomod.hpp): what a tile a carve's box reaches is built
// from in place of the map's own brushes there. `removed` [Geometry::solids index]: a world brush a box took a part of
// (its triangles and fill left out of such a tile); `set`: what stands in their place -- their pieces outside the boxes
// (hull::navCarved) and the world's runtime pieces inside them (the shown ones) -- triangulated on the pool by each
// class with its own slope (the job's localCarveGeo). Taken on the main thread when a batch needs a newer one.
struct CarveSrc
{
    za::U32                   gen = 0; // NavState::carveGen it was taken at (0: none)
    za::Vector<unsigned char> removed;
    BrushSet                  set;
};

// Separate writes while brush chunks are triangulated in parallel. Merge in input order.
struct TriChunk
{
    za::Vector<float>         verts;
    za::Vector<int>           tris;
    za::Vector<unsigned char> walkable;
    za::Vector<int>           triBrush;
    za::Vector<glm::vec4>     boxes;
    za::Vector<za::SizeT>     cut; // (the brushes cut to the world's box)
};

// Only accessed by the class's single in-flight obstacle job. Carve bins are indexed by batch slot,
// so carving a few tiles does not allocate two more grids of vectors on a large map.
struct CarveScratch
{
    Geometry                    geo;
    za::Vector<TriChunk>        chunks;
    za::Vector<za::Vector<int>> bins, brushBins;
};

// Only the nearest polygon and point depend solely on position, the active polygons
// and the query bounds. Keep path costs, timers and steering live on every call.
struct Projection
{
    const dtQueryFilter* filter = nullptr;
    za::U32              gen    = 0;
    float                climb  = 0.f;
    glm::vec3            at{};
    dtPolyRef            ref = 0;
    float                point[3]{};

    bool changed(const dtQueryFilter& f, za::U32 generation, const glm::vec3& pos, float step = 0.f)
    {
        if (filter == &f && gen == generation && at == pos && climb == step)
            return false;
        filter = &f;
        gen    = generation;
        at     = pos;
        climb  = step;
        ref    = 0;
        return true;
    }
};

// One size class: its monsters' radius (half width) and height, its navmesh and query.
struct NavClass
{
    // One entry per hull. Same-tick melee probes often repeat before either actor moves.
    struct ReachMemo
    {
        za::U64   frame = 0;
        za::U32   gen   = 0;
        glm::vec3 from{}, to{};
        float     result = -1.f;
    } lastReach;
    Projection lastTarget; // Walkers of this size often chase the same point.
    // Edict slots, not pointers. The bitmap prevents duplicate slots across respawns and class changes.
    za::Vector<int>    pathOwners;
    za::Vector<za::U8> tracked;
    float              radius = 0.f, height = 0.f;
    dtNavMesh*         mesh  = nullptr;
    dtNavMeshQuery*    query = nullptr;
    jobs::Future<void> job; // its build on the pool (pending)
    bool               pending   = false;
    bool               published = false;
    za::U64            due       = 0; // the server frame its build is taken on (jobClock; 0: when done)
    za::Vector<Tile>   built;         // the job's tiles, added on the main thread at its join
    dtNavMeshParams    params{};
    za::U64            key      = 0;
    double             ms       = 0.0; // the build's (or the file's read)
    double             joinMs   = 0.0; // its join on the main thread (the mesh made, the file written): a hitch if long
    bool               fromDisk = false, failed = false;
    int                polys = 0, tiles = 0, drops = 0, lifts = 0, teles = 0;
    za::SizeT          bytes = 0;
    za::Vector<dtPolyRef> blocked; // polygons a door or lift stands on (flagBlocked)
    za::Vector<dtPolyRef> boarding; // polygons lift links start from, never blocked (refreshMovers': made again with tilesGen)
    // refreshMovers' cache (questopt5-6): bumped whenever the mesh's polygons are made again (a new mesh, a tile rebuilt);
    // the boarding polygons and each mover's blocked ones are found again only when it (or the mover's box, or
    // vr_nav_climb) changed. moverHits[i]: state.movers[i]'s last query, its polygons moverRefs[first, first + count).
    struct MoverHit
    {
        int       num = -1;
        glm::vec3 lo{0.f}, hi{0.f};
        za::U32   first = 0, count = 0;
    };
    za::U32 tilesGen = 1, cacheGen = 0; // cacheGen: the tilesGen boarding and moverHits were made with (0: none)
    float   cacheClimb = 0.f;
    za::Vector<MoverHit>  moverHits;
    za::Vector<dtPolyRef> moverRefs, moverRefsNext;
    // navshare: bumped whenever what a walker can reach may have changed (the doors' and lifts' blocked polygons, the
    // teleporters' open state, a tile rebuilt or the mesh made again): the shared searches and the backoff key on it.
    za::U32     gen     = 1;
    za::U64     flagSum = 0;
    ShareIsland share[shareSlots];
    Flood       floods[floodSlots]; // (the oldest id's slot is taken for a new one)
    za::U32     floodId   = 0;      // the last one's
    double      floodTime = -1.0;   // when (server time; one a server frame at most)
    // The job's results, taken at its join: the mesh and its query, the cache file's data (its tiles' count, checksum).
    dtNavMesh*       jobMesh  = nullptr;
    dtNavMeshQuery*  jobQuery = nullptr;
    za::Vector<char> blob;
    unsigned         blobCount = 0, blobSum = 0;
    // Props as obstacles (runtime only: the cached file is the mesh without them). The settings it was made with (its
    // tiles are rebuilt with the same), per tile: changed since its last batch, its data before any obstacle (empty:
    // unchanged), its triangles and brushes (the batches' bins, made the first time a tile is rebuilt). One batch at a
    // time on the pool (obsJob: obsTiles), no sooner than obsAt.
    Settings                  settings{};
    int                       tilesX = 0, tilesY = 0;
    bool                      obsInit = false; // the marks there were when its mesh came made its first batch
    za::Vector<unsigned char> dirty;
    bool                      anyDirty = false; // a tile was marked since the last batch looked at them
    za::Vector<za::Vector<unsigned char>> original;
    za::Vector<za::Vector<Link>>          originalLinks;
    za::Vector<za::Vector<int>>           obsBins, obsBrushBins;
    za::Vector<unsigned char>             binned;
    jobs::Future<void>                    obsJob;
    bool                                  obsPending = false;
    za::Vector<ObstacleTile>              obsTiles;
    za::Vector<Obstacle>                  obsMarks; // each overlapping footprint copied once per batch
    CarveScratch                          carveScratch;
    za::Vector<int>                       obsIndex; // grid tile -> batch slot, -1 if absent
    double                                obsAt = 0.0, obsJobMs = 0.0;
    za::U64                               obsDue = 0; // the server frame the batch goes in on (jobClock; 0: when done)
    int obsBatches                               = 0; // batches started (its first lands on vr_nav_job_frames_first)
    // The carve (geomodnav), per tile: reached by a carve's box (its batches build it from the carved world and never
    // give its first data back), flagged by a carve since its last batch. The snapshot its batches build with (its
    // copy of NavState::carveSnap, taken at a batch's start), and that snapshot triangulated (on the pool, when
    // newer); the running batch's tiles a carve flagged.
    za::Vector<unsigned char> carved, carveDirty;
    CarveSrc                  carveSrc;
    int                       obsCarveTiles  = 0;
    double                    obsCarveSnapMs = 0.0;
};

// A monster's path.
enum class LinkPhase : int
{
    approach,
    traverse,
    leave
};
enum class StepAction : int
{
    walk,
    drop,
    wait
};

struct Agent
{
    int        klass = -1;
    EntRef     goal;
    Projection standing;
    double     repathAt = 0.0;
    // navshare's backoff: while its foe stays unreachable (the same foe polygon, the class's gen unchanged) each repath
    // waits twice as long as the last, up to vr_nav_unreach_backoff_max; repathBase is when the plain interval ends (a
    // sight check there), healthAt its health at the search (hurt: at once).
    int       unreachStreak = 0;
    za::U32   unreachGen    = 0;
    dtPolyRef unreachEnd    = 0;
    // The island's polygon nearest its unreachable foe that its path leads to, and the gen and filter it was found with
    // (chaseSearch: kept, not searched again, while they are the same; best 0: its foe was reached, or none).
    dtPolyRef                     pathBest     = 0;
    za::U32                       pathGen      = 0;
    const dtQueryFilter*          pathFilt     = nullptr;
    double                        repathBase   = 0.0;
    float                         healthAt     = 0.f;
    bool                          sightChecked = false;
    glm::vec3                     goalAt{0.f}; // the goal's feet when the path was found
    float                         endRc[3]{};  // the path's end (Recast's space)
    za::SmallVector<dtPolyRef, 8> path;
    float                         corners[maxCorners * 3]{};
    int                           cornerCount = 0, next = 0;
    double                        drawUntil = 0.0; // vr_nav_debug 2
    // A link under way (followLink): its polygon, kind (areaDrop, areaLift), ends (Quake's space), when it began, the
    // ride's stops (board, leave) and phase (0 boarding, 1 riding, 2 stepping off), whether it left the ground.
    dtPolyRef     link     = 0;
    unsigned char linkArea = 0;
    int           ride     = -1;
    LinkPhase     phase    = LinkPhase::approach;
    glm::vec3     linkFrom{0.f}, linkTo{0.f}, board{0.f}, leave{0.f};
    double        linkSince = 0.0, phaseSince = 0.0;
    bool          airborne = false;
    glm::vec3     teleAim{0.f},
        teleLast{0.f}; // a teleporter: where it walks (through the trigger's middle), where it last stood
    // A teleporter's opening (gateFace, at the link's start) and the walk into it (teleTarget, teleStuckSeconds):
    // where it last stood still since when, backing off till when, its last steer's time.
    glm::vec3 teleMid{0.f}, teleN{0.f}, teleT{0.f};
    float     teleHalfD = 0.f, teleHalfW = 0.f;
    bool      teleFaced = false;
    glm::vec3 teleStillAt{0.f};
    double    teleStillSince = 0.0, teleBackUntil = 0.0, teleSteerAt = 0.0;
    // vr_nav_debug 2: the whole plan's corners (more than the steer's maxCorners: through a teleporter and on), w the
    // link that corner begins: 0 none, -1 a drop or a ride, a teleporter its gate's index plus one.
    za::Vector<glm::vec4> drawPts;
    dtPolyRef             waitLink     = 0; // the lift link it waits at, since when
    double                waitSince    = 0.0;
    double                noLinksUntil = 0.0; // a link given up: plans without links till then
    StepAction            action       = StepAction::walk;
    int                   slot = -1, slotGoal = 0; // its approach slot round that goal (approach), claimed when
    double                slotAt = 0.0;
    // Its last steer (the crowd test's stall causes): why it returned (Why), where it stood, when, which way.
    int       why     = 0;
    bool      partial = false; // its path stops short of the goal (no way there on the mesh)
    glm::vec3 lastPos{0.f};
    double    lastAt  = -1.0;
    float     lastYaw = 0.f;
    // vr_nav_stuck_log: where it stood still since when, logged.
    glm::vec3 stuckAt{0.f};
    double    stuckSince  = -1.0;
    bool      stuckLogged = false;
};

// Why a steer returned what it did (the crowd test's causes).
enum Why : int
{
    whyNone,
    whyOffMesh, // its feet on no polygon: Quake's chase
    whyNoPath,  // no polygon at the goal, or no path: Quake's chase
    whyEnd,     // no corner left, or the goal straight ahead on the mesh: Quake's chase
    whyLink,    // following a drop or a ride
    whySteered, // a yaw toward the next corner
    whyCount
};

// A loose solid prop as the obstacles see it (by edict number): its pose at the last look, since when it rests, its
// mark (where it was marked: the mark goes when it moves on from there).
struct PropTrack
{
    bool      live = false, marked = false, small = false; // (small: looked at at rest, too small or light to block)
    glm::vec3 origin{0.f};
    double    stillSince = -1.0;
    glm::vec3 markOrigin{0.f};
    glm::mat3 markTurn{1.f};
    Obstacle  mark;
};

// A runtime brush as an obstacle (M3; DEFORMATION.md): keyed by the brush's id, its mark while the brush lives. Unlike
// a prop's, it is made and gone with the brush (brushes::create / change / remove), not looked for at rest.
struct BrushObstacle
{
    int      id = 0;
    Obstacle mark;
};

// The obstacles' counts (vr_nav_info, builtin navobstacles).
struct ObstacleStats
{
    int    batches = 0, tiles = 0, restored = 0, marks = 0, unmarks = 0, retries = 0;
    double jobMs = 0.0, worstJobMs = 0.0, applyMs = 0.0, worstApplyMs = 0.0;
};

// The carve's counts (geomodnav; vr_nav_info, builtin navobstacles 7..): the boxes met, the tiles they flagged (each
// class's, flagged anew), the tiles a batch rebuilt for them, the batches with any; the pool's time per such tile
// (each tile's build: in all, the worst), the snapshots' and the put-ins' main-thread time (the worst).
struct CarveStats
{
    int    boxes = 0, touched = 0, rebuilt = 0, batches = 0, notes = 0; // (notes: world pieces made, changed, removed)
    double noteMs = 0.0;                                                // ... their bounds and flags (main thread)
    double tileMs = 0.0, worstTileMs = 0.0, worstSnapMs = 0.0, worstApplyMs = 0.0;
    int    entityRemoved = 0; // (geomodwaterfix) static brush entities' brushes the latest snapshot's carve replaced
};

// A walker as the crowd's separation sees it (crowdNow: once a frame).
struct Crowd
{
    glm::vec3 pos;
    float     radius;
    int       num;
};

struct NavState
{
    Geometry                  geo;
    za::Vector<NavClass>      classes;
    za::Vector<int>           movers; // brush entities left out of the mesh: doors, lifts, trains (edict numbers)
    PerEdict<Agent>           agents;
    za::Vector<int>           slotClaimants;
    double                    moversAt = 0.0;
    za::Vector<char>          deferredSeen;   // the edicts classForDeferred classed this map (each once)
    bool                      ready  = false; // a map's geometry gathered
    int                       steers = 0, paths = 0, fallbacks = 0;
    int                       drops = 0, rides = 0, linkFails = 0; // links taken to their end, given up
    int                       teles = 0, telesBegun = 0;           // teleporters gone through, teleporter links begun
    int                       teleBackoffs = 0; // backed off a teleporter's opening (teleStuckSeconds)
    za::Vector<Crowd>         crowd;            // the live walkers, as of crowdAt
    double                    crowdAt = -1.0;
    za::Vector<PropTrack>     props;    // by edict number (refreshProps)
    za::Vector<BrushObstacle> brushObs; // runtime brushes as obstacles (M3), by brush id (addBrushObstacle)
    ObstacleStats             obs;
    // The carve (geomodnav): the geomod boxes the tiles were flagged for (lo, hi pairs) at geomod::version()
    // carveVersion; a count bumped with every change to the carved world (a box, a shown world piece made, changed or
    // removed); the latest snapshot (the batches copy it); each world piece's flat bounds by brush id (x, y lo; x, y
    // hi; x > z: none), so its old place is flagged when it changes or goes.
    za::Vector<glm::dvec3> carveBoxes;
    unsigned               carveVersion = ~0u;
    za::U32                carveGen     = 1;
    CarveSrc               carveSnap;
    za::Vector<glm::vec4>  pieceBounds;
    CarveStats             carve;
};

NavState navState;

// The pool jobs' landing frames (vr_nav_job_frames, vr_nav_build_frames): a job's result goes in on a fixed server
// frame after its start, never sooner, so the paths are the same whatever the CPU's load. One not done by then is
// waited for in a repeatable run only (srvrandom::repeatable); in a normal game it goes in when it is done. The server frames
// counted (countFrame), the jobs that went in after their frame in a normal game, and the deadlines that had to wait.
struct JobClock
{
    za::U64 frame  = 0;
    int     late   = 0;
    int     waits  = 0;
    double  waitMs = 0.0, worstWaitMs = 0.0;
    // For the jobs (any thread): `frame`, and whether the main thread waits for a class's build to drop it (the map's
    // end). Not for a props' batch's wait: the batch needs the workers then, not the build.
    za::Atomic<za::U64> jobFrame{0};
    za::Atomic<bool>    waiting{false};
};
JobClock jobClock;

dtQueryFilter filter;
dtQueryFilter filterNoLinks; // (a monster that gave a link up, for a while)
jobs::Site    brushSite{"nav brushes"};
jobs::Site    tileSite{"nav tiles"};

// ---------------------------------------------------------------------------------------------------------------------
// The geometry.

bool isMover(const char* klass)
{
    static constexpr const char* prefixes[] =
        {"func_door",
         "func_plat",
         "func_train",
         "func_button",
         "func_rotat",
         "func_bob",
         "func_elvtr",
         "func_movewall",
         "func_new_plat",
         "rotate_object",
         "door",
         "plat",
         "train"};
    for (const char* p : prefixes)
    {
        if (!ZA_STRNCMP(klass, p, ZA_STRLEN(p)))
        {
            return true;
        }
    }
    return false;
}

// The planes of every solid the mesh is made from: the world's brushes and clip brushes, and the brush entities that
// stand still (func_wall, breakables...) where they stand. Movers are listed apart.
void gatherSolids(BrushSet& set, za::Vector<int>& movers, Geometry& g)
{
    (void)hull::navSolids(0, true, set.planes, set.brushes);
    for (const hull::NavBrush& b : set.brushes)
    {
        g.clipBrushes += b.clip ? 1 : 0;
    }
    g.brushes = static_cast<int>(set.brushes.size());
    progs::forEachEdict(1,
                        [&](edict_t* e)
    {
        if (static_cast<int>(e->v.solid) != SOLID_BSP || !e->v.model)
        {
            return;
        }
        const char* model = PR_GetString(e->v.model);
        if (model[0] != '*')
        {
            return;
        }
        const char* klass = e->v.classname ? PR_GetString(e->v.classname) : "";
        if (isMover(klass))
        {
            movers.pushBack(NUM_FOR_EDICT(e));
            return;
        }
        if (e->v.angles[0] != 0.f || e->v.angles[1] != 0.f || e->v.angles[2] != 0.f)
        {
            return; // (a turned one: left out)
        }
        const za::SizeT first = set.brushes.size(), firstPlane = set.planes.size();
        if (!hull::navSolids(atoi(model + 1), false, set.planes, set.brushes))
        {
            return;
        }
        const glm::vec3 o = geom::vec(e->v.origin);
        for (za::SizeT i = firstPlane; i < set.planes.size(); ++i)
        {
            set.planes[i].w += glm::dot(glm::vec3{set.planes[i]}, o);
        }
        if (o == glm::vec3{0.f})
        {
            // (geomodwaterfix: a static one geomodents carves stands at the origin: its carve replaces its brushes)
            g.entitySubs.pushBack(hull::NavSub{atoi(model + 1), static_cast<int>(first)});
        }
        g.entityBrushes += static_cast<int>(set.brushes.size() - first);
    });
}

edict_t* findByTargetname(const char* name)
{
    edict_t* found = nullptr;
    progs::forEachEdict(1,
                        [&](edict_t* e)
    {
        if (!found && e->v.targetname && !ZA_STRCMP(PR_GetString(e->v.targetname), name))
        {
            found = e;
        }
    });
    return found;
}

// The lifts' and trains' rides (main thread, at the load), from the QC's fields: a func_plat between its bottom (pos2)
// and its top (pos1); a func_train from each stop on its path (a corner it waits at) to the next.
void gatherRides(const za::Vector<int>& movers, Geometry& g)
{
    g.rides.clear();
    const int pos1 = progs::fields().pos1, pos2 = progs::fields().pos2, wait = progs::fields().wait;
    for (const int num : movers)
    {
        edict_t* e = progs::edictAt(num);
        if (!e || e->free)
        {
            continue;
        }
        const char*     klass = e->v.classname ? PR_GetString(e->v.classname) : "";
        const glm::vec3 mins = geom::vec(e->v.mins), maxs = geom::vec(e->v.maxs);
        // (Quake's spawn functions rename them "plat" and "train".)
        if ((!ZA_STRCMP(klass, "plat") || !ZA_STRCMP(klass, "func_plat")) && pos1 >= 0 && pos2 >= 0)
        {
            const glm::vec3 top = progs::fieldVec(e, pos1), bottom = progs::fieldVec(e, pos2);
            if (top.z - bottom.z > 1.f)
            {
                g.rides.pushBack(Ride{num, bottom, top, mins, maxs, true});
            }
        }
        else if ((!ZA_STRCMP(klass, "train") || !ZA_STRCMP(klass, "func_train")) && e->v.target && wait >= 0)
        {
            za::Vector<glm::vec3>      stops;
            za::Vector<const edict_t*> corners;
            za::Vector<za::SizeT>      stopsBefore; // each corner's: the stops found before it
            za::SizeT                  back = 0; // the stop after the last one (a path into a loop: the loop's first)
            const char*                name = PR_GetString(e->v.target);
            for (int k = 0; k < 64 && name && name[0]; ++k)
            {
                edict_t*  corner = findByTargetname(name);
                za::SizeT seen   = 0;
                while (seen < corners.size() && corners[seen] != corner)
                {
                    ++seen;
                }
                if (!corner || seen < corners.size())
                {
                    back = corner ? stopsBefore[seen] : 0;
                    break;
                }
                corners.pushBack(corner);
                stopsBefore.pushBack(stops.size());
                if (progs::fieldFloat(corner, wait) > 0.f)
                {
                    stops.pushBack(geom::vec(corner->v.origin) - mins); // (train_next: the corner less its mins)
                }
                name = corner->v.target ? PR_GetString(corner->v.target) : nullptr;
            }
            for (za::SizeT k = 0; stops.size() >= 2 && k < stops.size(); ++k)
            {
                const za::SizeT next = k + 1 < stops.size() ? k + 1 : back;
                if (next < stops.size() && next != k) // (a loop with one stop, or none: no ride from the last)
                {
                    g.rides.pushBack(Ride{num, stops[k], stops[next], mins, maxs, false});
                }
            }
        }
    }
}

// The teleporters a monster may use (main thread, at the load): each trigger_teleport (and its variants) that is not
// players-only, with its destination (Quake's teleport_touch: the first entity named its target). One with a targetname
// is gated by its state at run time (refreshGates), not here: its links are closed while it is shut.
void gatherGates(Geometry& g)
{
    g.gates.clear();
    progs::forEachEdict(1,
                        [&](edict_t* e)
    {
        const char* klass = e->v.classname ? PR_GetString(e->v.classname) : "";
        if (ZA_STRNCMP(klass, "trigger_teleport", 16) != 0 || static_cast<int>(e->v.solid) != SOLID_TRIGGER ||
            !e->v.target || (static_cast<int>(e->v.spawnflags) & 1)) // (PLAYER_ONLY)
        {
            return;
        }
        const char*    target = PR_GetString(e->v.target);
        const edict_t* dest   = target[0] ? findByTargetname(target) : nullptr;
        if (!dest)
        {
            return;
        }
        g.gates.pushBack(Gate{NUM_FOR_EDICT(e),
                              geom::vec(e->v.absmin),
                              geom::vec(e->v.absmax),
                              geom::vec(dest->v.origin),
                              portals::teleporterWalked(NUM_FOR_EDICT(e)),
                              portals::teleporterPaired(NUM_FOR_EDICT(e))});
    });
}

// The world's box, a little beyond its bounds: no solid of the mesh reaches past it (worldBox).
constexpr float worldBoxMargin = 128.f;

// Each brush's faces as triangles (on the pool: brushes::forEachPolygon per brush, chunks merged in order). A brush
// that reaches beyond the world's box (one vr_hull recovered from an open leaf outside the map: old vrstart had faces
// 30,000 units out, which stretched the mesh's bounds past Recast's 16,382 units of height and lost the whole island)
// is cut to that box: its planes get the box's six, in the set too (fillSolids reads them), their faces never walkable.
void triangulate(BrushSet& set, Geometry& g, float slope, za::Vector<TriChunk>& outs)
{
    const float walkZ = za::cos(glm::radians(slope));
    glm::vec3   boxLo{-1e30f}, boxHi{1e30f};
    if (g.world)
    {
        boxLo = geom::vec(g.world->mins) - glm::vec3{worldBoxMargin};
        boxHi = geom::vec(g.world->maxs) + glm::vec3{worldBoxMargin};
    }
    const glm::vec4     boxPlanes[6] = {{1.f, 0.f, 0.f, boxHi.x},
                                        {-1.f, 0.f, 0.f, -boxLo.x},
                                        {0.f, 1.f, 0.f, boxHi.y},
                                        {0.f, -1.f, 0.f, -boxLo.y},
                                        {0.f, 0.f, 1.f, boxHi.z},
                                        {0.f, 0.f, -1.f, -boxLo.z}};
    constexpr za::SizeT chunk        = 256;
    const za::SizeT     n            = set.brushes.size();
    outs.resize((n + chunk - 1) / chunk);
    jobs::parallelFor(brushSite,
                      outs.size(),
                      1,
                      [&](za::SizeT begin, za::SizeT end)
    {
        brushes::Brush br;
        for (za::SizeT c = begin; c < end; ++c)
        {
            TriChunk& o = outs[c];
            o.verts.clear();
            o.tris.clear();
            o.walkable.clear();
            o.triBrush.clear();
            o.boxes.clear();
            o.cut.clear();
            for (za::SizeT i = c * chunk; i < za::min(n, (c + 1) * chunk); ++i)
            {
                const hull::NavBrush& b      = set.brushes[i];
                const za::SizeT       verts0 = o.verts.size(), tris0 = o.tris.size(), walkable0 = o.walkable.size();
                glm::vec4             box;
                for (int pass = 0; pass < 2; ++pass) // (the second: cut to the world's box)
                {
                    br.faces.clear();
                    const int faces = b.count + (pass ? 6 : 0);
                    for (int k = 0; k < faces; ++k)
                    {
                        const glm::vec4& p = k < b.count ? set.planes[static_cast<za::SizeT>(b.first + k)]
                                                         : boxPlanes[k - b.count];
                        brushes::Face    f;
                        f.normal = glm::dvec3{p.x, p.y, p.z};
                        f.dist   = p.w;
                        br.faces.pushBack(f);
                    }
                    box          = glm::vec4{1e30f, 1e30f, -1e30f, -1e30f};
                    bool outside = false;
                    brushes::forEachPolygon(br,
                                            [&](int face, const glm::dvec3* pts, int count)
                    {
                        const int base = static_cast<int>(o.verts.size() / 3);
                        for (int v = 0; v < count; ++v)
                        {
                            const glm::vec3 q{pts[v]};
                            outside = outside || glm::any(glm::lessThan(q, boxLo)) || glm::any(glm::greaterThan(q, boxHi));
                            box = glm::vec4{za::min(box.x, q.x), za::min(box.y, q.y), za::max(box.z, q.x), za::max(box.w, q.y)};
                            const glm::vec3 r = toRc(q);
                            o.verts.pushBack(r.x);
                            o.verts.pushBack(r.y);
                            o.verts.pushBack(r.z);
                        }
                        const bool walk = face < b.count && set.planes[static_cast<za::SizeT>(b.first + face)].z >= walkZ;
                        const unsigned char area = walk ? RC_WALKABLE_AREA : RC_NULL_AREA;
                        for (int v = 1; v + 1 < count; ++v)
                        {
                            o.tris.pushBack(base); // (Recast rasterises either winding: the areas are set here)
                            o.tris.pushBack(base + v);
                            o.tris.pushBack(base + v + 1);
                            o.walkable.pushBack(area);
                            o.triBrush.pushBack(static_cast<int>(i));
                        }
                    });
                    if (pass == 1)
                    {
                        o.cut.pushBack(i);
                    }
                    if (!outside || pass == 1)
                    {
                        break;
                    }
                    o.verts.resize(verts0); // (beyond the world's box: again, cut to it)
                    o.tris.resize(tris0);
                    o.walkable.resize(walkable0);
                    o.triBrush.resize(walkable0);
                }
                o.boxes.pushBack(box);
            }
        }
    });
    g.verts.clear();
    g.tris.clear();
    g.walkable.clear();
    g.triBrush.clear();
    g.boxes.clear();
    g.cutBrushes = 0;
    for (const TriChunk& o : outs)
    {
        const int base = static_cast<int>(g.verts.size() / 3);
        g.verts.emplaceBackRange(o.verts.data(), o.verts.size());
        for (const int t : o.tris)
        {
            g.tris.pushBack(base + t);
        }
        g.walkable.emplaceBackRange(o.walkable.data(), o.walkable.size());
        g.triBrush.emplaceBackRange(o.triBrush.data(), o.triBrush.size());
        g.boxes.emplaceBackRange(o.boxes.data(), o.boxes.size());
        for (const za::SizeT i : o.cut) // (its planes and the box's at the set's end: fillSolids cuts its columns the same)
        {
            hull::NavBrush& b     = set.brushes[i];
            const int       first = static_cast<int>(set.planes.size());
            for (int k = 0; k < b.count; ++k)
            {
                const glm::vec4 p = set.planes[static_cast<za::SizeT>(b.first + k)]; // (a copy: the push may move them)
                set.planes.pushBack(p);
            }
            for (const glm::vec4& p : boxPlanes)
            {
                set.planes.pushBack(p);
            }
            b.first = first;
            b.count += 6;
            ++g.cutBrushes;
        }
    }
    g.bmin = glm::vec3{1e30f};
    g.bmax = glm::vec3{-1e30f};
    for (za::SizeT i = 0; i + 2 < g.verts.size(); i += 3)
    {
        const glm::vec3 v{g.verts[i], g.verts[i + 1], g.verts[i + 2]};
        g.bmin = glm::min(g.bmin, v);
        g.bmax = glm::max(g.bmax, v);
    }
    za::U64 h = diskcache::fnvStart;
    h         = diskcache::wideHash(h, g.verts.data(), g.verts.size() * sizeof(float));
    h         = diskcache::wideHash(h, g.tris.data(), g.tris.size() * sizeof(int));
    h         = diskcache::wideHash(h, g.walkable.data(), g.walkable.size());
    g.hash    = h;
}

// The map's liquids into the geometry's hash (the disk cache's key): areaAt gives the polygons their areas from them, and
// no solid's face tells them apart (a pool's lava made water: the same triangles). A map without any keeps its hash.
void hashLiquids(Geometry& g)
{
    for (int i = 1; i <= g.world->numleafs; ++i)
    {
        const mleaf_t& leaf = g.world->leafs[i];
        if (leaf.contents <= CONTENTS_WATER && leaf.contents != CONTENTS_SKY)
        {
            const float v[] = {static_cast<float>(leaf.contents),
                               static_cast<float>(leaf.tele_liquid),
                               leaf.minmaxs[0],
                               leaf.minmaxs[1],
                               leaf.minmaxs[2],
                               leaf.minmaxs[3],
                               leaf.minmaxs[4],
                               leaf.minmaxs[5]};
            g.hash          = diskcache::fnv(g.hash, v, sizeof(v));
        }
    }
}

// ---------------------------------------------------------------------------------------------------------------------
// The build.

Settings settingsNow()
{
    return Settings{za::max(vr_nav_cell.value, 0.5f),
                    za::max(vr_nav_cell_height.value, 0.25f),
                    za::max(vr_nav_climb.value, 0.f),
                    vr_nav_slope.value,
                    za::max(vr_nav_clearance.value, 0.f),
                    za::max(static_cast<int>(vr_nav_tile.value), 8),
                    vr_nav_drop.value != 0.f ? 1.f : 0.f,
                    za::max(vr_nav_drop_max.value, 0.f),
                    za::max(vr_nav_drop_max_big.value, 0.f),
                    vr_nav_lifts.value != 0.f ? 1.f : 0.f,
                    za::max(vr_nav_narrow.value, 0.f),
                    vr_nav_teleports.value != 0.f ? 1.f : 0.f,
                    vr_shaft.value != 0.f ? za::max(vr_shaft_margin.value, 0.f) : -1.f};
}

// The lifts' shafts' floors marked areaShaft (after the erosion: what is left walkable) so each gets polygons of its
// own: the spans in its footprint widened by vr_shaft_margin and the class's radius (where its box would be in the
// shaft) whose floor lies under the lift's underside at its top.
void markShafts(rcContext& ctx, const Geometry& g, const rcConfig& cfg, rcCompactHeightfield& chf)
{
    if (g.shaftMargin < 0.f)
    {
        return;
    }
    const float grow  = g.shaftMargin + static_cast<float>(cfg.walkableRadius) * cfg.cs;
    const float climb = static_cast<float>(cfg.walkableClimb) * cfg.ch;
    for (const navshaft::Shaft& sh : g.shafts)
    {
        const float x0 = sh.lo.x - grow, y0 = sh.lo.y - grow, x1 = sh.hi.x + grow, y1 = sh.hi.y + grow;
        const float verts[12] = {x0, 0.f, -y0, x1, 0.f, -y0, x1, 0.f, -y1, x0, 0.f, -y1};
        rcMarkConvexPolyArea(&ctx, verts, 4, sh.zlo - climb - 2.f, sh.ztop - 2.f, rcShaftArea, chf);
    }
}

// (Any thread: the pool's tile builds. The gathered world's contents, never SV_PointContents' sv.worldmodel.)
unsigned char areaAt(const Geometry& g, const glm::vec3& q)
{
    const int c = g.world ? worldtrace::contentsOf(g.world, q) : CONTENTS_EMPTY;
    return c == CONTENTS_LAVA    ? areaLava
           : c == CONTENTS_SLIME ? areaSlime
           : c == CONTENTS_WATER ? areaWater
                                 : areaGround;
}

// The tile's brushes filled: each cell's column through a brush (at the cell's middle) a solid span, merged with the
// spans of its faces (a walkable top keeps its area).
void fillSolids(rcContext&                       ctx,
                const Geometry&                  g,
                const za::Vector<int>&           brushBin,
                const rcConfig&                  cfg,
                rcHeightfield&                   hf,
                const za::Vector<unsigned char>* removed = nullptr)
{
    for (const int bi : brushBin)
    {
        if (removed && static_cast<za::SizeT>(bi) < removed->size() && (*removed)[static_cast<za::SizeT>(bi)])
        {
            continue; // (carved: its pieces stand in its place, the carve's geometry)
        }
        const hull::NavBrush& b   = g.solids[static_cast<za::SizeT>(bi)];
        const glm::vec4&      box = g.boxes[static_cast<za::SizeT>(bi)];
        // Recast's x is Quake's x, its z Quake's -y.
        const int x0 = za::max(0, static_cast<int>(za::floor((box.x - cfg.bmin[0]) / cfg.cs)));
        const int x1 = za::min(cfg.width - 1, static_cast<int>(za::floor((box.z - cfg.bmin[0]) / cfg.cs)));
        const int z0 = za::max(0, static_cast<int>(za::floor((-box.w - cfg.bmin[2]) / cfg.cs)));
        const int z1 = za::min(cfg.height - 1, static_cast<int>(za::floor((-box.y - cfg.bmin[2]) / cfg.cs)));
        for (int z = z0; z <= z1; ++z)
        {
            for (int x = x0; x <= x1; ++x)
            {
                const float qx = cfg.bmin[0] + (static_cast<float>(x) + 0.5f) * cfg.cs;
                const float qy = -(cfg.bmin[2] + (static_cast<float>(z) + 0.5f) * cfg.cs);
                float       lo = -1e30f, hi = 1e30f;
                bool        out = false;
                for (int k = 0; k < b.count && !out; ++k)
                {
                    const glm::vec4& p    = g.planes[static_cast<za::SizeT>(b.first + k)];
                    const float      side = p.x * qx + p.y * qy;
                    if (za::abs(p.z) < 1e-4f)
                    {
                        out = side >= p.w;
                    }
                    else if (p.z > 0.f)
                    {
                        hi = za::min(hi, (p.w - side) / p.z);
                    }
                    else
                    {
                        lo = za::max(lo, (p.w - side) / p.z);
                    }
                }
                if (out || lo >= hi)
                {
                    continue;
                }
                const float top  = static_cast<float>(RC_SPAN_MAX_HEIGHT);
                const float smin = za::clamp(za::floor((lo - cfg.bmin[1]) / cfg.ch), 0.f, top);
                const float smax = za::clamp(za::ceil((hi - cfg.bmin[1]) / cfg.ch), 0.f, top);
                if (smax > smin)
                {
                    (void)rcAddSpan(&ctx,
                                    hf,
                                    x,
                                    z,
                                    static_cast<unsigned short>(smin),
                                    static_cast<unsigned short>(smax),
                                    RC_NULL_AREA,
                                    cfg.walkableClimb);
                }
            }
        }
    }
}

// One tile of a class's mesh: its triangles (bins), Recast's steps, Detour's data. False: nothing walkable there.
// The narrow band (`narrowRadius` voxels, under the clearance's cfg.walkableRadius; 0 none): eroded by the clearance, a
// place that only a gap a little wider than the box leads to (a stair's top two treads beside a tower's wall and over
// a drop: the arena's towers) was cut off. The spans the smaller erosion keeps and the clearance's took become the
// band's own area (their own regions and polygons, at vr_nav_narrow_cost), so a path keeps to the clearance where there
// is room and goes through the band only where nothing else leads (the box still collides with the real walls).
bool erodeWithBand(rcContext& ctx, int radius, int narrowRadius, rcCompactHeightfield& chf, za::Vector<unsigned char>& keep)
{
    if (narrowRadius <= 0 || narrowRadius >= radius)
    {
        return rcErodeWalkableArea(&ctx, radius, chf);
    }
    const auto n = static_cast<za::SizeT>(chf.spanCount);
    keep.clear();
    keep.emplaceBackRange(chf.areas, n);
    if (!rcErodeWalkableArea(&ctx, radius, chf))
    {
        return false;
    }
    for (za::SizeT i = 0; i < n; ++i)
    {
        const unsigned char eroded = chf.areas[i]; // (keep: the clearance's; chf: the original again)
        chf.areas[i]               = keep[i];
        keep[i]                    = eroded;
    }
    if (!rcErodeWalkableArea(&ctx, narrowRadius, chf))
    {
        return false;
    }
    for (za::SizeT i = 0; i < n; ++i)
    {
        if (chf.areas[i] != RC_NULL_AREA && keep[i] == RC_NULL_AREA)
        {
            chf.areas[i] = rcNarrowArea;
        }
    }
    return true;
}

// The props' obstacles cut out of the tile's floor before its erosion (so the clearance keeps the box off them as off a
// wall): the spans under each outline whose floor is under the prop's bottom by less than the class's height (its head
// would meet it) and under its top by more than a step (it can't step over it).
struct TileMarks
{
    const ObstacleTile&         tile;
    const za::Vector<Obstacle>& marks;
};

void markObstacles(rcContext& ctx, const TileMarks& obstacles, const rcConfig& cfg, rcCompactHeightfield& chf)
{
    const float height = static_cast<float>(cfg.walkableHeight) * cfg.ch,
                climb  = static_cast<float>(cfg.walkableClimb) * cfg.ch;
    for (const auto index : obstacles.tile.obstacles)
    {
        const Obstacle& o = obstacles.marks[index];
        float           verts[maxObstacleVerts * 3];
        for (int k = 0; k < o.count; ++k)
        {
            verts[k * 3]     = o.xy[k * 2];
            verts[k * 3 + 1] = 0.f;
            verts[k * 3 + 2] = -o.xy[k * 2 + 1];
        }
        const float hmin = o.zlo - height + cfg.ch, hmax = o.zhi - climb;
        if (hmax > hmin && o.count >= 3)
        {
            rcMarkConvexPolyArea(&ctx, verts, o.count, hmin, hmax, RC_NULL_AREA, chf);
        }
    }
}

// A tile built from the carved world (geomodnav): the carve's geometry (a CarveSrc triangulated, localCarveGeo:
// its bmin the map's, so binTiles bins it on the class's grid) and its bins for the tile; the map's brushes `removed`
// (its faces and fills) left out.
struct CarveTile
{
    const Geometry*                  geo      = nullptr;
    const za::Vector<int>*           bin      = nullptr;
    const za::Vector<int>*           brushBin = nullptr;
    const za::Vector<unsigned char>* removed  = nullptr;
};

// seat-shared: one scratch pair per navigation worker. A tile is finished before it starts another.
thread_local za::Vector<int>           tileTris;
thread_local za::Vector<unsigned char> tileAreas;

TileResult buildTile(const Geometry&        g,
                     const za::Vector<int>& bin,
                     const za::Vector<int>& brushBin,
                     const rcConfig&        base,
                     int                    narrowRadius,
                     int                    tx,
                     int                    ty,
                     TileSrc&               out,
                     const TileMarks*       obstacles = nullptr,
                     const CarveTile*       carve     = nullptr)
{
    rcConfig    cfg = base;
    const float tw  = static_cast<float>(cfg.tileSize) * cfg.cs;
    cfg.bmin[0]     = g.bmin.x + static_cast<float>(tx) * tw - static_cast<float>(cfg.borderSize) * cfg.cs;
    cfg.bmin[1]     = g.bmin.y;
    cfg.bmin[2]     = g.bmin.z + static_cast<float>(ty) * tw - static_cast<float>(cfg.borderSize) * cfg.cs;
    cfg.bmax[0]     = g.bmin.x + static_cast<float>(tx + 1) * tw + static_cast<float>(cfg.borderSize) * cfg.cs;
    cfg.bmax[1]     = g.bmax.y;
    cfg.bmax[2]     = g.bmin.z + static_cast<float>(ty + 1) * tw + static_cast<float>(cfg.borderSize) * cfg.cs;
    // Both meshes share these arrays. Erosion reuses the bytes after Recast has consumed the triangles.
    auto& tris  = tileTris;
    auto& areas = tileAreas;
    tris.clear();
    areas.clear();
    const za::SizeT count = bin.size() + (carve ? carve->bin->size() : 0);
    tris.reserve(count * 3);
    areas.reserve(count);
    const za::Vector<unsigned char>* removed = carve ? carve->removed : nullptr;
    const auto append = [&](const Geometry& geo, const za::Vector<int>& faces, const za::Vector<unsigned char>* skip)
    {
        for (const int t : faces)
        {
            const auto i = static_cast<za::SizeT>(t);
            if (skip)
            {
                const auto b = static_cast<za::SizeT>(geo.triBrush[i]);
                if (b < skip->size() && (*skip)[b])
                {
                    continue;
                }
            }
            tris.pushBack(geo.tris[i * 3]);
            tris.pushBack(geo.tris[i * 3 + 1]);
            tris.pushBack(geo.tris[i * 3 + 2]);
            areas.pushBack(geo.walkable[i]);
        }
    };
    append(g, bin, removed);
    const za::SizeT baseCount = areas.size();
    if (carve)
    {
        append(*carve->geo, *carve->bin, nullptr);
    }
    if (areas.empty())
        return TileResult::empty;
    TileResult            result = TileResult::failed;
    rcContext             ctx{false};
    bool                  ok    = false;
    rcHeightfield*        hf    = rcAllocHeightfield();
    rcCompactHeightfield* chf   = rcAllocCompactHeightfield();
    rcContourSet*         cset  = rcAllocContourSet();
    rcPolyMesh*           pmesh = rcAllocPolyMesh();
    rcPolyMeshDetail*     dmesh = rcAllocPolyMeshDetail();
    do
    {
        if (!hf || !chf || !cset || !pmesh || !dmesh)
        {
            break;
        }
        if (!rcCreateHeightfield(&ctx, *hf, cfg.width, cfg.height, cfg.bmin, cfg.bmax, cfg.cs, cfg.ch) ||
            (baseCount &&
             !rcRasterizeTriangles(&ctx,
                                   g.verts.data(),
                                   static_cast<int>(g.verts.size() / 3),
                                   tris.data(),
                                   areas.data(),
                                   static_cast<int>(baseCount),
                                   *hf,
                                   cfg.walkableClimb)) ||
            (areas.size() > baseCount &&
             !rcRasterizeTriangles(&ctx,
                                   carve->geo->verts.data(),
                                   static_cast<int>(carve->geo->verts.size() / 3),
                                   tris.data() + baseCount * 3,
                                   areas.data() + baseCount,
                                   static_cast<int>(areas.size() - baseCount),
                                   *hf,
                                   cfg.walkableClimb)))
        {
            break;
        }
        fillSolids(ctx, g, brushBin, cfg, *hf, removed);
        if (carve)
        {
            fillSolids(ctx, *carve->geo, *carve->brushBin, cfg, *hf);
        }
        rcFilterLowHangingWalkableObstacles(&ctx, cfg.walkableClimb, *hf);
        rcFilterLedgeSpans(&ctx, cfg.walkableHeight, cfg.walkableClimb, *hf);
        rcFilterWalkableLowHeightSpans(&ctx, cfg.walkableHeight, *hf);
        if (!rcBuildCompactHeightfield(&ctx, cfg.walkableHeight, cfg.walkableClimb, *hf, *chf))
        {
            break;
        }
        if (obstacles)
        {
            markObstacles(ctx, *obstacles, cfg, *chf);
        }
        if (!erodeWithBand(ctx, cfg.walkableRadius, narrowRadius, *chf, areas))
        {
            break;
        }
        markShafts(ctx, g, cfg, *chf);
        if (!rcBuildDistanceField(&ctx, *chf) ||
            !rcBuildRegions(&ctx, *chf, cfg.borderSize, cfg.minRegionArea, cfg.mergeRegionArea) ||
            !rcBuildContours(&ctx, *chf, cfg.maxSimplificationError, cfg.maxEdgeLen, *cset))
            break;
        if (!cset->nconts)
        {
            result = TileResult::empty;
            break;
        }
        if (!rcBuildPolyMesh(&ctx, *cset, cfg.maxVertsPerPoly, *pmesh))
            break;
        if (!pmesh->npolys)
        {
            result = TileResult::empty;
            break;
        }
        if (!rcBuildPolyMeshDetail(&ctx, *pmesh, *chf, cfg.detailSampleDist, cfg.detailSampleMaxError, *dmesh))
        {
            break;
        }
        // Each polygon's area by what fills the space over its middle (liquids cost more: vr_nav_*_cost).
        for (int i = 0; i < pmesh->npolys; ++i)
        {
            const unsigned short* p = &pmesh->polys[i * pmesh->nvp * 2];
            float                 mid[3]{0.f, 0.f, 0.f};
            int                   nv = 0;
            for (int k = 0; k < pmesh->nvp && p[k] != RC_MESH_NULL_IDX; ++k, ++nv)
            {
                const unsigned short* v = &pmesh->verts[p[k] * 3];
                mid[0] += pmesh->bmin[0] + static_cast<float>(v[0]) * pmesh->cs;
                mid[1] += pmesh->bmin[1] + static_cast<float>(v[1]) * pmesh->ch;
                mid[2] += pmesh->bmin[2] + static_cast<float>(v[2]) * pmesh->cs;
            }
            const float         inv = 1.f / static_cast<float>(za::max(nv, 1));
            const float         m[3]{mid[0] * inv, mid[1] * inv + 8.f, mid[2] * inv};
            const unsigned char rcArea = pmesh->areas[i];
            const unsigned char under  = rcArea == RC_WALKABLE_AREA || rcArea == rcNarrowArea || rcArea == rcShaftArea
                                             ? areaAt(g, fromRc(m))
                                             : 0;
            pmesh->areas[i]            = rcArea == rcNarrowArea && under == areaGround  ? areaNarrow
                                         : rcArea == rcShaftArea && under == areaGround ? areaShaft
                                                                                        : under;
            pmesh->flags[i]            = flagWalk;
        }
        ok = true;
    } while (false);
    rcFreeHeightField(hf);
    rcFreeCompactHeightfield(chf);
    rcFreeContourSet(cset);
    if (!ok)
    {
        rcFreePolyMesh(pmesh);
        rcFreePolyMeshDetail(dmesh);
        return result;
    }
    out = TileSrc{tx, ty, pmesh, dmesh};
    return TileResult::built;
}

// A tile's Detour data from its polygons, with its links (those starting in it). False: none made.
bool tileData(const TileSrc& t, const NavClass& c, const Settings& s, const za::Vector<Link>& links, Tile& out)
{
    const rcPolyMesh&       pm = *t.pmesh;
    const rcPolyMeshDetail& dm = *t.dmesh;
    dtNavMeshCreateParams   p{};
    p.verts            = pm.verts;
    p.vertCount        = pm.nverts;
    p.polys            = pm.polys;
    p.polyAreas        = pm.areas;
    p.polyFlags        = pm.flags;
    p.polyCount        = pm.npolys;
    p.nvp              = pm.nvp;
    p.detailMeshes     = dm.meshes;
    p.detailVerts      = dm.verts;
    p.detailVertsCount = dm.nverts;
    p.detailTris       = dm.tris;
    p.detailTriCount   = dm.ntris;
    za::SmallVector<float, 24>         verts;
    za::SmallVector<float, 4>          rads;
    za::SmallVector<unsigned char, 4>  dirs, areas;
    za::SmallVector<unsigned short, 4> flags;
    za::SmallVector<unsigned, 4>       ids;
    for (const Link& l : links)
    {
        verts.emplaceBackRange(l.pos, 6);
        rads.pushBack(l.rad);
        dirs.pushBack(l.dir);
        areas.pushBack(l.area);
        flags.pushBack(l.flags);
        ids.pushBack(l.id);
    }
    p.offMeshConVerts  = verts.data();
    p.offMeshConRad    = rads.data();
    p.offMeshConDir    = dirs.data();
    p.offMeshConAreas  = areas.data();
    p.offMeshConFlags  = flags.data();
    p.offMeshConUserID = ids.data();
    p.offMeshConCount  = static_cast<int>(links.size());
    p.walkableHeight   = c.height;
    p.walkableRadius   = c.radius;
    p.walkableClimb    = s.climb;
    p.tileX            = t.x;
    p.tileY            = t.y;
    p.tileLayer        = 0;
    ZA_MEMCPY(p.bmin, pm.bmin, sizeof(p.bmin));
    ZA_MEMCPY(p.bmax, pm.bmax, sizeof(p.bmax));
    p.cs                = pm.cs;
    p.ch                = pm.ch;
    p.buildBvTree       = true;
    unsigned char* data = nullptr;
    int            size = 0;
    if (!dtCreateNavMeshData(&p, &data, &size))
    {
        dtFree(data);
        return false;
    }
    out = Tile{t.x, t.y, data, size};
    return true;
}

// The tiles' grid for a mesh: Detour's refs hold a tile and a polygon in 22 bits.
struct Grid
{
    int tilesX = 0, tilesY = 0, tile = 0;
    int polyBits = 0;
};

Grid gridFor(const Geometry& g, const Settings& s)
{
    Grid grid;
    grid.tile = s.tile;
    for (;;)
    {
        const float tw          = static_cast<float>(grid.tile) * s.cs;
        grid.tilesX             = za::max(1, static_cast<int>(za::ceil((g.bmax.x - g.bmin.x) / tw)));
        grid.tilesY             = za::max(1, static_cast<int>(za::ceil((g.bmax.z - g.bmin.z) / tw)));
        const unsigned tiles    = dtNextPow2(static_cast<unsigned>(grid.tilesX * grid.tilesY));
        const int      tileBits = static_cast<int>(dtIlog2(tiles));
        if (tileBits <= 12 || grid.tile >= 1024)
        {
            grid.polyBits = za::min(22 - tileBits, 14);
            return grid;
        }
        grid.tile *= 2; // (a vast map: bigger tiles, so each keeps room for its polygons)
    }
}

dtNavMeshParams meshParams(const Geometry& g, const Settings& s, const Grid& grid)
{
    dtNavMeshParams p{};
    p.orig[0]    = g.bmin.x;
    p.orig[1]    = g.bmin.y;
    p.orig[2]    = g.bmin.z;
    p.tileWidth  = static_cast<float>(grid.tile) * s.cs;
    p.tileHeight = p.tileWidth;
    p.maxTiles   = grid.tilesX * grid.tilesY;
    p.maxPolys   = 1 << grid.polyBits;
    return p;
}

unsigned checksum(const char* p, za::SizeT n);

// A mesh's counts: its tiles, polygons, bytes and links (drops, lifts).
void countMesh(const dtNavMesh& mesh, NavClass& c)
{
    c.polys = c.tiles = c.drops = c.lifts = c.teles = 0;
    c.bytes                                         = 0;
    for (int i = 0; i < mesh.getMaxTiles(); ++i)
    {
        const dtMeshTile* tile = mesh.getTile(i);
        if (!tile || !tile->header)
        {
            continue;
        }
        ++c.tiles;
        c.bytes += static_cast<za::SizeT>(tile->dataSize);
        for (int p = 0; p < tile->header->polyCount; ++p)
        {
            const dtPoly& poly = tile->polys[p];
            const bool    con  = poly.getType() == DT_POLYTYPE_OFFMESH_CONNECTION;
            c.polys += con ? 0 : 1;
            c.drops += con && poly.getArea() == areaDrop ? 1 : 0;
            c.lifts += con && poly.getArea() == areaLift ? 1 : 0;
            c.teles += con && poly.getArea() == areaTele ? 1 : 0;
        }
    }
}

// The solids by tile, for the links' room checks.
struct BrushGrid
{
    const Geometry&                    g;
    const za::Vector<za::Vector<int>>& bins;
    int                                tilesX, tilesY;
    float                              tw;
};

// Whether a box (Quake's space) meets one of the solids (more than half a unit into it, by its planes: a little
// cautious beside a brush's edges).
bool boxInSolid(const BrushGrid& bg, const glm::vec3& lo, const glm::vec3& hi)
{
    const Geometry& g = bg.g;
    // Recast's x is Quake's x, its z Quake's -y.
    const int       x0  = za::max(0, static_cast<int>(za::floor((lo.x - g.bmin.x) / bg.tw)));
    const int       x1  = za::min(bg.tilesX - 1, static_cast<int>(za::floor((hi.x - g.bmin.x) / bg.tw)));
    const int       y0  = za::max(0, static_cast<int>(za::floor((-hi.y - g.bmin.z) / bg.tw)));
    const int       y1  = za::min(bg.tilesY - 1, static_cast<int>(za::floor((-lo.y - g.bmin.z) / bg.tw)));
    const glm::vec3 mid = (lo + hi) * 0.5f, half = (hi - lo) * 0.5f;
    for (int y = y0; y <= y1; ++y)
    {
        for (int x = x0; x <= x1; ++x)
        {
            for (const int bi : bg.bins[static_cast<za::SizeT>(y * bg.tilesX + x)])
            {
                const glm::vec4& box = g.boxes[static_cast<za::SizeT>(bi)];
                if (box.x > hi.x || box.z < lo.x || box.y > hi.y || box.w < lo.y)
                {
                    continue;
                }
                const hull::NavBrush& b  = g.solids[static_cast<za::SizeT>(bi)];
                bool                  in = b.count > 0;
                for (int k = 0; k < b.count && in; ++k)
                {
                    const glm::vec4& p     = g.planes[static_cast<za::SizeT>(b.first + k)];
                    const float      reach = za::abs(p.x) * half.x + za::abs(p.y) * half.y + za::abs(p.z) * half.z;
                    in                     = glm::dot(glm::vec3{p}, mid) - reach < p.w - 0.5f;
                }
                if (in)
                {
                    return true;
                }
            }
        }
    }
    return false;
}

// Whether a monster's box (half width r, height h, its feet `lift` over z) moves from a to b (flat) at height z
// without meeting a solid: boxes every half width along the way.
bool sweepClear(const BrushGrid& bg, const glm::vec2& a, const glm::vec2& b, float z, float lift, float r, float h)
{
    const float len   = glm::length(b - a);
    const int   steps = za::max(1, static_cast<int>(za::ceil(len / za::max(r * 0.5f, 2.f))));
    for (int i = 0; i <= steps; ++i)
    {
        const glm::vec2 p = a + (b - a) * (static_cast<float>(i) / static_cast<float>(steps));
        if (boxInSolid(bg, glm::vec3{p.x - r, p.y - r, z + lift}, glm::vec3{p.x + r, p.y + r, z + h}))
        {
            return false;
        }
    }
    return true;
}

// The tile index (in the build's grid) a point (Recast's space) is in; -1 outside.
int tileIndexOf(const dtNavMeshParams& p, int tilesX, int tilesY, const float* rc)
{
    const int x = static_cast<int>(za::floor((rc[0] - p.orig[0]) / p.tileWidth));
    const int y = static_cast<int>(za::floor((rc[2] - p.orig[2]) / p.tileHeight));
    return x < 0 || y < 0 || x >= tilesX || y >= tilesY ? -1 : y * tilesX + x;
}

// A link added to its start's tile, unless one already there starts and ends near it (a ledge's edges side by side).
void addLink(za::Vector<za::Vector<Link>>& links, int tile, const Link& l, float near)
{
    if (tile < 0)
    {
        return;
    }
    za::Vector<Link>& list = links[static_cast<za::SizeT>(tile)];
    for (const Link& o : list)
    {
        if (o.area == l.area && dtVdist(o.pos, l.pos) < near && dtVdist(o.pos + 3, l.pos + 3) < near * 1.5f)
        {
            return;
        }
    }
    list.pushBack(l);
}

// Drop links: from the middle of each mesh edge with nothing beyond it (a wall or a ledge), where the monster's box
// walks off unhindered and falls clear to a floor polygon below (more than a step down, at most the class's highest
// drop; not slime or lava).
void findDrops(const Geometry&               g,
               const Settings&               s,
               const NavClass&               c,
               const BrushGrid&              bg,
               const dtNavMesh&              mesh,
               const dtNavMeshQuery&         query,
               za::Vector<za::Vector<Link>>& links)
{
    const float maxDrop = c.height > 60.f ? s.dropMaxBig : s.dropMax;
    const float r = c.radius, h = c.height;
    const float out = r * s.clearance + r * 1.42f + 4.f; // past the mesh's edge till the box clears the ledge at any angle
    dtQueryFilter all;
    (void)g;
    for (int t = 0; t < mesh.getMaxTiles(); ++t)
    {
        const dtMeshTile* tile = mesh.getTile(t);
        if (!tile || !tile->header)
        {
            continue;
        }
        const int tileIndex = tile->header->y * bg.tilesX + tile->header->x;
        for (int p = 0; p < tile->header->polyCount; ++p)
        {
            const dtPoly& poly = tile->polys[p];
            // (Not from the narrow band: a link starts at the clearance's edge, where the box stands clear of the
            // ledge, as without the band; that edge's neighbour is a band polygon now.)
            if (poly.getType() != DT_POLYTYPE_GROUND || poly.getArea() == areaLava || poly.getArea() == areaSlime ||
                poly.getArea() == areaNarrow)
            {
                continue;
            }
            float cen[3]{0.f, 0.f, 0.f};
            for (int k = 0; k < poly.vertCount; ++k)
            {
                dtVadd(cen, cen, &tile->verts[poly.verts[k] * 3]);
            }
            dtVscale(cen, cen, 1.f / static_cast<float>(poly.vertCount));
            for (int k = 0; k < poly.vertCount; ++k)
            {
                const unsigned short nei = poly.neis[k];
                const bool toBand = nei != 0 && !(nei & DT_EXT_LINK) && tile->polys[nei - 1].getArea() == areaNarrow;
                if (nei != 0 && !toBand)
                {
                    continue;
                }
                const float* va = &tile->verts[poly.verts[k] * 3];
                const float* vb = &tile->verts[poly.verts[(k + 1) % poly.vertCount] * 3];
                const float  ex = vb[0] - va[0], ez = vb[2] - va[2];
                const float  len = za::sqrt(ex * ex + ez * ez);
                if (len < 8.f)
                {
                    continue;
                }
                float m[3];
                dtVlerp(m, va, vb, 0.5f);
                float nx = ez / len, nz = -ex / len;
                if (nx * (m[0] - cen[0]) + nz * (m[2] - cen[2]) < 0.f)
                {
                    nx = -nx;
                    nz = -nz;
                }
                const glm::vec3 mq = fromRc(m);
                const glm::vec2 dir{nx, -nz}; // (Quake's: Recast's z is Quake's -y)
                const glm::vec2 at{mq.x, mq.y}, beyond = at + dir * out;
                const float     top = mq.z;
                if (!sweepClear(bg, at, beyond, top, s.climb * 0.5f, r, h))
                {
                    continue;
                }
                // The first floor under the place beyond: a polygon right under it.
                const float probe[3]  = {beyond.x, top, -beyond.y};
                const float centre[3] = {beyond.x, top - (s.climb + maxDrop) * 0.5f, -beyond.y};
                const float ext[3]    = {2.f, (maxDrop - s.climb) * 0.5f + 2.f, 2.f};
                dtPolyRef   found[32];
                int         n = 0;
                if (dtStatusFailed(query.queryPolygons(centre, ext, &all, found, &n, 32)))
                {
                    continue;
                }
                float best = -1e30f;
                for (int i = 0; i < n; ++i)
                {
                    const dtMeshTile* lt = nullptr;
                    const dtPoly*     lp = nullptr;
                    float             closestPt[3];
                    bool              over = false;
                    if (dtStatusFailed(mesh.getTileAndPolyByRef(found[i], &lt, &lp)) || lp->getArea() == areaLava ||
                        lp->getArea() == areaSlime ||
                        dtStatusFailed(query.closestPointOnPoly(found[i], probe, closestPt, &over)) || !over)
                    {
                        continue;
                    }
                    const float drop = top - closestPt[1];
                    if (drop > s.climb + 2.f && drop <= maxDrop && closestPt[1] > best)
                    {
                        best = closestPt[1];
                    }
                }
                if (best < -1e29f || !sweepClear(bg, beyond, beyond, best, s.climb * 0.5f, r, top - best + h))
                {
                    continue;
                }
                Link l{};
                dtVcopy(l.pos, m);
                l.pos[3] = beyond.x;
                l.pos[4] = best;
                l.pos[5] = -beyond.y;
                l.rad    = s.cs * 2.f;
                l.dir    = 0;
                l.area   = areaDrop;
                l.flags  = flagWalk | flagDrop;
                l.id     = 0;
                addLink(links, tileIndex, l, 32.f);
            }
        }
    }
}

// The places beside a mover's footprint at a stop (its origin there) where a monster stands to board it: one on each
// side where the mesh comes within reach at the mover's top's height and the way onto it is clear.
void rideEnds(const Settings&        s,
              const NavClass&        c,
              const BrushGrid&       bg,
              const dtNavMeshQuery&  query,
              const Ride&            ride,
              const glm::vec3&       org,
              za::Vector<glm::vec3>& ends)
{
    ends.clear();
    const float     r = c.radius, top = org.z + ride.maxs.z;
    const glm::vec2 lo{org.x + ride.mins.x, org.y + ride.mins.y}, hi{org.x + ride.maxs.x, org.y + ride.maxs.y};
    const glm::vec2 mid         = (lo + hi) * 0.5f;
    const glm::vec2 sides[4][2] = {{{hi.x, mid.y}, {1.f, 0.f}},
                                   {{lo.x, mid.y}, {-1.f, 0.f}},
                                   {{mid.x, hi.y}, {0.f, 1.f}},
                                   {{mid.x, lo.y}, {0.f, -1.f}}};
    dtQueryFilter   all;
    const float     reach = r * s.clearance + 16.f;
    for (const auto& side : sides)
    {
        const glm::vec2 q      = side[0] + side[1] * (r * s.clearance + 8.f);
        const float     at[3]  = {q.x, top, -q.y};
        const float     ext[3] = {reach, s.climb + 8.f, reach};
        dtPolyRef       ref    = 0;
        float           near[3];
        if (dtStatusFailed(query.findNearestPoly(at, ext, &all, &ref, near)) || !ref)
        {
            continue;
        }
        const glm::vec3 nq   = fromRc(near);
        const glm::vec2 onto = side[0] - side[1] * za::min(r, glm::length(hi - lo) * 0.25f);
        if (za::abs(nq.z - top) > s.climb || !sweepClear(bg, glm::vec2{nq}, onto, top, s.climb * 0.5f, r, c.height))
        {
            continue;
        }
        ends.pushBack(nq);
    }
}

// Ride links: each ride's boarding places at one stop to those at the other (both ways for a lift).
void findRides(const Geometry&               g,
               const Settings&               s,
               const NavClass&               c,
               const BrushGrid&              bg,
               const dtNavMesh&              mesh,
               const dtNavMeshQuery&         query,
               za::Vector<za::Vector<Link>>& links)
{
    const dtNavMeshParams* p = mesh.getParams();
    za::Vector<glm::vec3>  ea, eb;
    for (za::SizeT ri = 0; ri < g.rides.size(); ++ri)
    {
        const Ride& ride = g.rides[ri];
        rideEnds(s, c, bg, query, ride, ride.a, ea);
        rideEnds(s, c, bg, query, ride, ride.b, eb);
        for (const glm::vec3& a : ea)
        {
            for (const glm::vec3& b : eb)
            {
                if (glm::length(a - b) < 32.f)
                {
                    continue;
                }
                Link            l{};
                const glm::vec3 ra = toRc(a), rb = toRc(b);
                dtVcopy(l.pos, &ra.x);
                dtVcopy(l.pos + 3, &rb.x);
                l.rad        = s.cs * 2.f;
                l.dir        = ride.both ? DT_OFFMESH_CON_BIDIR : 0;
                l.area       = areaLift;
                l.flags      = flagWalk | flagLift;
                l.id         = static_cast<unsigned>(ri) + 1;
                const int ta = tileIndexOf(*p, bg.tilesX, bg.tilesY, l.pos),
                          tb = tileIndexOf(*p, bg.tilesX, bg.tilesY, l.pos + 3);
                // (Detour joins a link's far end only to its start tile's neighbours.)
                if (ta >= 0 && tb >= 0 && za::abs(ta % bg.tilesX - tb % bg.tilesX) <= 1 &&
                    za::abs(ta / bg.tilesX - tb / bg.tilesX) <= 1)
                {
                    addLink(links, ta, l, 1.f);
                }
            }
        }
    }
}

// Teleporter links: from the mesh inside each gate's trigger (or where the mesh comes nearest it, the box then reaching
// into it) to the mesh under its destination, one way (a way back is another trigger's own link). Far links: their end
// is joined in whatever tile it lies (DetourNavMesh.cpp, connectFarOffMeshLinks), so a teleporter across the map is one
// step of a path as a drop or a ride is.
// A gate's link ends for a class (Recast's space): 0 found; 1 no mesh at the trigger, 2 the box can't reach into it or
// doesn't fit it, 3 no mesh at the destination (vr_nav_links prints why).
int teleEnds(const Settings& s, const NavClass& c, const dtNavMeshQuery& query, const Gate& gate, float* in, float* out)
{
    dtQueryFilter   all;
    const float     r    = c.radius;
    const glm::vec3 half = (gate.hi - gate.lo) * 0.5f;
    const glm::vec3 inRc = toRc(glm::vec3{(gate.lo.x + gate.hi.x) * 0.5f, (gate.lo.y + gate.hi.y) * 0.5f, gate.lo.z});
    const float inExt[3] = {half.x + r * s.clearance + 16.f, za::max(half.z, s.climb) + 16.f, half.y + r * s.clearance + 16.f};
    dtPolyRef inRef = 0;
    if (dtStatusFailed(query.findNearestPoly(&inRc.x, inExt, &all, &inRef, in)) || !inRef)
    {
        return 1;
    }
    // The box standing there must reach into the trigger (Quake's teleport: touching it is enough). A gate walked
    // through must fit it too: its bottom no more than a step over the floor there (a sill it can step onto), its top a
    // box's height over that, its wide side the box's width (a crate hatch, a gate over a jump: not for monsters; a
    // gate's trigger is its aperture). An unpaired one that doesn't is a touch link still:
    // the engine leaves the monster to Quake's teleport there (portals' monsterCanStepIn; e1m1's opening is 23 units
    // over the floor, archive/ROUND25.md "onewaytele").
    const glm::vec3 iq    = fromRc(in);
    const float     slack = r + 8.f;
    if (iq.x < gate.lo.x - slack || iq.x > gate.hi.x + slack || iq.y < gate.lo.y - slack || iq.y > gate.hi.y + slack ||
        iq.z + c.height <= gate.lo.z || iq.z >= gate.hi.z ||
        (gate.walked && gate.paired &&
         (gate.lo.z > iq.z + s.climb || gate.hi.z - za::max(gate.lo.z, iq.z) < c.height ||
          za::max(gate.hi.x - gate.lo.x, gate.hi.y - gate.lo.y) < r * 2.f)))
    {
        return 2;
    }
    // Where Quake's teleport puts the monster's origin; its feet a standing monster's 24 under (Quake's -24 mins).
    const glm::vec3 outRc     = toRc(gate.dest - glm::vec3{0.f, 0.f, 24.f});
    const float     outExt[3] = {r + 32.f, 64.f, r + 32.f};
    dtPolyRef       outRef    = 0;
    if (dtStatusFailed(query.findNearestPoly(&outRc.x, outExt, &all, &outRef, out)) || !outRef)
    {
        return 3;
    }
    return 0;
}

// A teleporter's opening as a walker coming from `from` meets it (Quake's space, flat): its trigger's middle (at from's
// height); faced: a thin trigger (one side under 0.6 of the other: set in a wall or a frame), n its normal into the
// trigger from from's side, t along its face, its half depth along n and half width along t; else (a pad, a cube) n
// straight at the middle from from.
struct GateFace
{
    glm::vec3 mid{0.f}, n{0.f}, t{0.f};
    float     halfD = 0.f, halfW = 0.f;
    bool      faced = false;
};

GateFace gateFace(const Gate& g, const glm::vec3& from)
{
    GateFace f;
    f.mid          = {(g.lo.x + g.hi.x) * 0.5f, (g.lo.y + g.hi.y) * 0.5f, from.z};
    const float ex = (g.hi.x - g.lo.x) * 0.5f, ey = (g.hi.y - g.lo.y) * 0.5f;
    f.faced = za::min(ex, ey) < za::max(ex, ey) * 0.6f;
    if (f.faced && ey < ex)
    {
        f.n     = {0.f, from.y < f.mid.y ? 1.f : -1.f, 0.f};
        f.t     = {1.f, 0.f, 0.f};
        f.halfD = ey;
        f.halfW = ex;
        return f;
    }
    if (f.faced)
    {
        f.n     = {from.x < f.mid.x ? 1.f : -1.f, 0.f, 0.f};
        f.t     = {0.f, 1.f, 0.f};
        f.halfD = ex;
        f.halfW = ey;
        return f;
    }
    glm::vec2 d{f.mid.x - from.x, f.mid.y - from.y};
    d       = glm::length(d) > 0.01f ? glm::normalize(d) : glm::vec2{1.f, 0.f};
    f.n     = {d.x, d.y, 0.f};
    f.t     = {-d.y, d.x, 0.f};
    f.halfD = f.halfW = za::min(ex, ey);
    return f;
}

void findTeles(const Geometry&               g,
               const Settings&               s,
               const NavClass&               c,
               const BrushGrid&              bg,
               const dtNavMesh&              mesh,
               const dtNavMeshQuery&         query,
               za::Vector<za::Vector<Link>>& links)
{
    const dtNavMeshParams* p = mesh.getParams();
    for (za::SizeT gi = 0; gi < g.gates.size(); ++gi)
    {
        const Gate& gate = g.gates[gi];
        float       in[3], out[3];
        if (teleEnds(s, c, query, gate, in, out) != 0)
        {
            continue;
        }
        Link l{};
        dtVcopy(l.pos, in);
        dtVcopy(l.pos + 3, out);
        l.rad   = s.cs * 2.f;
        l.dir   = 0;
        l.area  = areaTele;
        l.flags = flagWalk | flagTele;
        l.id    = static_cast<unsigned>(gi) + 1;
        addLink(links, tileIndexOf(*p, bg.tilesX, bg.tilesY, l.pos), l, 1.f);
    }
}

// The class's Recast settings (each tile's bounds are set by buildTile) and its narrow band's radius (voxels).
rcConfig classConfig(const Settings& s, const NavClass& c, const Grid& grid, int& narrowRadius)
{
    rcConfig cfg{};
    cfg.cs                 = s.cs;
    cfg.ch                 = s.ch;
    cfg.walkableSlopeAngle = s.slope;
    cfg.walkableHeight     = static_cast<int>(za::ceil(c.height / s.ch));
    cfg.walkableClimb      = static_cast<int>(za::floor(s.climb / s.ch));
    // Kept off walls and ledges by the box's reach at any angle (a square's corner: radius times up to 1.41), so a
    // path's corner never puts a box corner over a ledge (SV_CheckBottom) or into a slanted wall.
    cfg.walkableRadius = static_cast<int>(za::ceil(c.radius * s.clearance / s.cs));
    // ... and the narrow band's, closer (erodeWithBand).
    narrowRadius               = s.narrow > 0.f ? static_cast<int>(za::ceil(c.radius * s.narrow / s.cs)) : 0;
    cfg.maxEdgeLen             = static_cast<int>(48.f / s.cs);
    cfg.maxSimplificationError = 1.3f;
    cfg.minRegionArea          = static_cast<int>(rcSqr(24.f / s.cs));
    cfg.mergeRegionArea        = static_cast<int>(rcSqr(80.f / s.cs));
    cfg.maxVertsPerPoly        = DT_VERTS_PER_POLYGON;
    cfg.tileSize               = grid.tile;
    cfg.borderSize             = cfg.walkableRadius + 3;
    cfg.width                  = cfg.tileSize + cfg.borderSize * 2;
    cfg.height                 = cfg.width;
    cfg.detailSampleDist       = s.cs * 6.f;
    cfg.detailSampleMaxError   = s.ch;
    return cfg;
}

// Assign geometry to tiles including the border. A batch supplies a grid-to-bin index, -1 to skip.
// The full mesh uses the grid index directly. Only selected bins are appended to.
void binTiles(const Geometry&              g,
              const Grid&                  grid,
              const rcConfig&              cfg,
              const za::Vector<int>*       slots,
              za::Vector<za::Vector<int>>& bins,
              za::Vector<za::Vector<int>>& brushBins)
{
    const int   tilesX = grid.tilesX, tilesY = grid.tilesY;
    const float tw       = static_cast<float>(cfg.tileSize) * cfg.cs;
    const float border   = static_cast<float>(cfg.borderSize) * cfg.cs;
    const auto  slotOf   = [slots](int i) { return slots ? (*slots)[static_cast<za::SizeT>(i)] : i; };
    const int   triCount = static_cast<int>(g.walkable.size());
    for (int t = 0; t < triCount; ++t)
    {
        float lo[2]{1e30f, 1e30f}, hi[2]{-1e30f, -1e30f};
        for (int k = 0; k < 3; ++k)
        {
            const float* v = &g.verts[static_cast<za::SizeT>(g.tris[static_cast<za::SizeT>(t * 3 + k)] * 3)];
            lo[0]          = za::min(lo[0], v[0]);
            hi[0]          = za::max(hi[0], v[0]);
            lo[1]          = za::min(lo[1], v[2]);
            hi[1]          = za::max(hi[1], v[2]);
        }
        const int x0 = za::max(0, static_cast<int>(za::floor((lo[0] - border - g.bmin.x) / tw)));
        const int x1 = za::min(tilesX - 1, static_cast<int>(za::floor((hi[0] + border - g.bmin.x) / tw)));
        const int y0 = za::max(0, static_cast<int>(za::floor((lo[1] - border - g.bmin.z) / tw)));
        const int y1 = za::min(tilesY - 1, static_cast<int>(za::floor((hi[1] + border - g.bmin.z) / tw)));
        for (int y = y0; y <= y1; ++y)
        {
            for (int x = x0; x <= x1; ++x)
            {
                const int slot = slotOf(y * tilesX + x);
                if (slot >= 0)
                {
                    bins[static_cast<za::SizeT>(slot)].pushBack(t);
                }
            }
        }
    }
    for (za::SizeT b = 0; b < g.boxes.size(); ++b)
    {
        const glm::vec4& box = g.boxes[b];
        if (box.x > box.z)
        {
            continue; // (no faces)
        }
        const int x0 = za::max(0, static_cast<int>(za::floor((box.x - border - g.bmin.x) / tw)));
        const int x1 = za::min(tilesX - 1, static_cast<int>(za::floor((box.z + border - g.bmin.x) / tw)));
        const int y0 = za::max(0, static_cast<int>(za::floor((-box.w - border - g.bmin.z) / tw)));
        const int y1 = za::min(tilesY - 1, static_cast<int>(za::floor((-box.y + border - g.bmin.z) / tw)));
        for (int y = y0; y <= y1; ++y)
        {
            for (int x = x0; x <= x1; ++x)
            {
                const int slot = slotOf(y * tilesX + x);
                if (slot >= 0)
                {
                    brushBins[static_cast<za::SizeT>(slot)].pushBack(static_cast<int>(b));
                }
            }
        }
    }
}

// Whether a class's build in play is behind (any thread): `done` of its `tiles` claimed, its tiles started on frame
// `from`, taken on frame `due` (0: when done). Its tiles are to end by three quarters of those frames (its links are
// made after them); the first two frames are too few to tell. Behind at once when it is waited for.
bool buildBehind(za::SizeT done, za::SizeT tiles, za::U64 from, za::U64 due)
{
    if (jobClock.waiting.loadRelaxed())
    {
        return true;
    }
    const za::U64 now = jobClock.jobFrame.loadRelaxed();
    if (due == 0 || now < from + 3)
    {
        return false;
    }
    return now >= due || done * 3 * (due - from) < tiles * 4 * (now - from);
}

void freeTiles(za::Vector<Tile>& tiles);

// Both a cache hit and a fresh build insert the same final tiles in grid order. Replacing just
// the link tiles of a provisional mesh leaves different salts and different adjacency order.
bool assembleMesh(NavClass& c, dtNavMesh*& mesh, dtNavMeshQuery*& query)
{
    mesh    = dtAllocNavMesh();
    bool ok = mesh && dtStatusSucceed(mesh->init(&c.params));
    for (Tile& t : c.built)
    {
        if (!ok || !t.data)
            continue;
        ok = dtStatusSucceed(mesh->addTile(t.data, t.size, DT_TILE_FREE_DATA, 0, nullptr));
        if (ok)
            t.data = nullptr;
    }
    freeTiles(c.built);
    query = ok ? dtAllocNavMeshQuery() : nullptr;
    if (!query || dtStatusFailed(query->init(mesh, queryNodes)))
    {
        dtFreeNavMeshQuery(query);
        dtFreeNavMesh(mesh);
        query = nullptr;
        mesh  = nullptr;
        return false;
    }
    countMesh(*mesh, c);
    return true;
}

// The class's tiles built (any thread: the pool's job), into c.built. `share`: the part of the pool's workers its
// tiles take (1: all). A monster of a new size in play (fightstutter): its tiles on every worker took the cores of the
// main thread and the GL driver's, a frame of 17 to 48 ms; a part of them leaves both theirs. The tiles don't depend
// on who builds them; a build that falls behind its frame (a big map) gets the whole pool (buildBehind).
void buildClass(const Geometry& g, const Settings& s, NavClass& c, float share)
{
    const auto t0                            = za::Clock::nowNanoseconds();
    const Grid grid                          = gridFor(g, s);
    c.params                                 = meshParams(g, s, grid);
    int                         narrowRadius = 0;
    const rcConfig              cfg          = classConfig(s, c, grid, narrowRadius);
    const int                   tilesX = grid.tilesX, tilesY = grid.tilesY;
    const float                 tw = static_cast<float>(cfg.tileSize) * s.cs;
    za::Vector<za::Vector<int>> bins, brushBins;
    bins.resize(static_cast<za::SizeT>(tilesX * tilesY));
    brushBins.resize(bins.size());
    binTiles(g, grid, cfg, nullptr, bins, brushBins);
    za::Vector<TileSrc>       srcs;
    za::Vector<unsigned char> has;
    srcs.resize(bins.size(), TileSrc{0, 0, nullptr, nullptr});
    has.resize(bins.size(), 0);
    za::Vector<za::SizeT> todo; // the tiles with anything in them
    for (za::SizeT i = 0; i < bins.size(); ++i)
    {
        if (!bins[i].empty())
        {
            todo.pushBack(i);
        }
    }
    const auto build = [&](za::SizeT i)
    {
        const int x = static_cast<int>(i) % tilesX, y = static_cast<int>(i) / tilesX;
        has[i] = buildTile(g, bins[i], brushBins[i], cfg, narrowRadius, x, y, srcs[i]) == TileResult::built ? 1 : 0;
    };
    za::SizeT built = 0;
    if (share < 1.f)
    {
        const auto            lanes = static_cast<za::SizeT>(static_cast<float>(jobs::workers()) * share);
        const za::U64         from  = jobClock.jobFrame.loadRelaxed();
        za::Atomic<za::SizeT> next{0}; // (each claimed is built: those before it are too once the lanes end)
        jobs::parallelFor(tileSite,
                          za::max<za::SizeT>(lanes, 1),
                          1,
                          [&](za::SizeT, za::SizeT)
        {
            while (!buildBehind(next.loadRelaxed(), todo.size(), from, c.due))
            {
                const za::SizeT i = next.fetchAddRelaxed(1);
                if (i >= todo.size())
                {
                    return;
                }
                build(todo[i]);
            }
        });
        built = za::min(next.loadRelaxed(), todo.size());
    }
    jobs::parallelFor(tileSite,
                      todo.size() - built,
                      1,
                      [&](za::SizeT begin, za::SizeT end)
    {
        for (za::SizeT i = begin; i < end; ++i)
        {
            build(todo[built + i]);
        }
    });
    // The mesh without links, then the links found on it, then each tile with links made again with them.
    dtNavMesh*      mesh  = dtAllocNavMesh();
    dtNavMeshQuery* query = dtAllocNavMeshQuery();
    c.built.resize(srcs.size(), Tile{});
    bool                   ok = mesh && query && dtStatusSucceed(mesh->init(&c.params));
    const za::Vector<Link> none;
    for (za::SizeT i = 0; i < srcs.size() && ok; ++i)
    {
        Tile& t = c.built[i];
        // The temporary mesh borrows the tiles until link discovery finishes.
        if (has[i] && tileData(srcs[i], c, s, none, t))
            ok = dtStatusSucceed(mesh->addTile(t.data, t.size, 0, 0, nullptr));
    }
    ok = ok && dtStatusSucceed(query->init(mesh, queryNodes));
    za::Vector<za::Vector<Link>> links;
    if (ok)
    {
        links.resize(bins.size());
        const BrushGrid bg{g, brushBins, tilesX, tilesY, tw};
        if (s.drops != 0.f)
        {
            findDrops(g, s, c, bg, *mesh, *query, links);
        }
        if (s.lifts != 0.f)
        {
            findRides(g, s, c, bg, *mesh, *query, links);
        }
        if (s.teles != 0.f)
        {
            findTeles(g, s, c, bg, *mesh, *query, links);
        }
    }
    dtFreeNavMeshQuery(query);
    dtFreeNavMesh(mesh);
    c.blob.clear();
    c.blobCount    = 0;
    const auto put = [&c](const void* p, za::SizeT n) { c.blob.emplaceBackRange(static_cast<const char*>(p), n); };
    put(&c.params, sizeof(c.params));
    for (za::SizeT i = 0; i < srcs.size(); ++i)
    {
        TileSrc& src = srcs[i];
        Tile&    t   = c.built[i];
        if (ok && t.data)
        {
            if (!links[i].empty())
            {
                Tile withLinks{};
                if (tileData(src, c, s, links[i], withLinks))
                {
                    dtFree(t.data);
                    t = withLinks;
                }
                else
                    ok = false;
            }
            const int head[3] = {t.x, t.y, t.size};
            put(head, sizeof(head));
            put(t.data, static_cast<za::SizeT>(t.size));
            ++c.blobCount;
        }
        rcFreePolyMesh(src.pmesh);
        rcFreePolyMeshDetail(src.dmesh);
    }
    if (ok)
    {
        c.blobSum = checksum(c.blob.data(), c.blob.size());
        assembleMesh(c, c.jobMesh, c.jobQuery);
    }
    else
        freeTiles(c.built);
    c.ms = msSince(t0);
}

// ---------------------------------------------------------------------------------------------------------------------
// The disk cache: a class's mesh as its params and tiles; the file's second number a checksum of the rest.

za::String buildName()
{
    const unsigned parts[] = {navVersion, static_cast<unsigned>(DT_NAVMESH_VERSION)};
    return diskcache::buildOf(parts, 2);
}

za::U64 keyOf(const Geometry& g, const Settings& s, const NavClass& c)
{
    const float v[] = {s.cs,
                       s.ch,
                       s.climb,
                       s.slope,
                       static_cast<float>(s.tile),
                       c.radius,
                       c.height,
                       s.clearance,
                       s.drops,
                       s.dropMax,
                       s.dropMaxBig,
                       s.lifts,
                       s.narrow,
                       s.teles};
    za::U64     h   = diskcache::fnv(g.hash, v, sizeof(v));
    for (const Gate& t : g.gates)
    {
        const float w[] =
            {t.lo.x, t.lo.y, t.lo.z, t.hi.x, t.hi.y, t.hi.z, t.dest.x, t.dest.y, t.dest.z, t.walked ? 1.f : 0.f, t.paired ? 1.f : 0.f};
        h = diskcache::fnv(h, w, sizeof(w));
    }
    for (const Ride& r : g.rides)
    {
        const float w[] =
            {r.a.x, r.a.y, r.a.z, r.b.x, r.b.y, r.b.z, r.mins.x, r.mins.y, r.mins.z, r.maxs.x, r.maxs.y, r.maxs.z, r.both ? 1.f : 0.f};
        h = diskcache::fnv(h, w, sizeof(w));
    }
    h = diskcache::fnv(h, &s.shaftMargin, sizeof(s.shaftMargin));
    for (const navshaft::Shaft& sh : g.shafts)
    {
        const float w[] = {sh.lo.x, sh.lo.y, sh.hi.x, sh.hi.y, sh.zlo, sh.ztop};
        h               = diskcache::fnv(h, w, sizeof(w));
    }
    return h;
}

unsigned checksum(const char* p, za::SizeT n)
{
    const za::U64 h = diskcache::fnv(diskcache::fnvStart, p, n);
    return static_cast<unsigned>(h ^ (h >> 32));
}

void freeTiles(za::Vector<Tile>& tiles)
{
    for (Tile& t : tiles)
    {
        dtFree(t.data);
    }
    tiles.clear();
}

bool deserialise(const za::Vector<char>& in, unsigned count, NavClass& c)
{
    za::SizeT  at  = 0;
    const auto get = [&](void* p, za::SizeT n)
    {
        if (at + n > in.size())
        {
            return false;
        }
        ZA_MEMCPY(p, in.data() + at, n);
        at += n;
        return true;
    };
    if (!get(&c.params, sizeof(c.params)))
    {
        return false;
    }
    for (unsigned i = 0; i < count; ++i)
    {
        int head[3];
        if (!get(head, sizeof(head)) || head[2] <= 0 || at + static_cast<za::SizeT>(head[2]) > in.size())
        {
            freeTiles(c.built);
            return false;
        }
        auto* data = static_cast<unsigned char*>(dtAlloc(static_cast<za::SizeT>(head[2]), DT_ALLOC_PERM));
        if (!data)
        {
            freeTiles(c.built);
            return false;
        }
        ZA_MEMCPY(data, in.data() + at, static_cast<za::SizeT>(head[2]));
        at += static_cast<za::SizeT>(head[2]);
        c.built.pushBack(Tile{head[0], head[1], data, head[2]});
    }
    return at == in.size();
}

// ---------------------------------------------------------------------------------------------------------------------
// The pool jobs' deadlines (jobClock).

// The server frame a job started now lands on, `frames` after this one (0: none, when done).
za::U64 dueIn(float frames)
{
    return frames >= 1.f ? jobClock.frame + static_cast<za::U64>(frames) : 0;
}

// A props' batch's landing frames: a class's first (the map's props at its start, all its tiles' rebuilds at once: up
// to 0.5 s of the whole pool on ad_tears) vr_nav_job_frames_first, the rest vr_nav_job_frames (0: when done, both).
// geomodquest4: a later batch vr_nav_job_frames_tile more for each of its tiles (a blast's thrown props: 11-17 tiles,
// 9 ms each on the Quest's pool), and one with tiles a carve reached vr_nav_job_frames_carve more, plus
// vr_nav_job_frames_carve_tile more a carved tile (built from the carved world: 16-20 ms a tile there); the pool is
// busy with the blast's own jobs then. At 3 frames the main thread waited 16-150 ms for them. The batch's tiles alone
// decide it: the same on every machine.
float batchFrames(bool first, int tiles, int carvedTiles)
{
    const float frames = vr_nav_job_frames.value;
    if (frames < 1.f)
    {
        return frames;
    }
    if (first)
    {
        return za::max(frames, vr_nav_job_frames_first.value);
    }
    const float perTile = za::max(vr_nav_job_frames_tile.value, 0.f) * static_cast<float>(tiles);
    const float carve   = carvedTiles > 0
                              ? za::max(vr_nav_job_frames_carve.value, 0.f) +
                                    za::max(vr_nav_job_frames_carve_tile.value, 0.f) * static_cast<float>(carvedTiles)
                              : 0.f;
    return frames + perTile + carve;
}

// A class's build's landing frames: vr_nav_build_frames, one more per vr_nav_build_frames_tris of the map's triangles
// (a big map's builds take longer: ad_tears' 1.1-1.8 s). The map's geometry alone decides it (the same on every
// machine, whatever its load: the game stays deterministic); 0: when done.
float buildFrames(const Geometry& g)
{
    const float frames = vr_nav_build_frames.value;
    const float per    = vr_nav_build_frames_tris.value;
    if (frames < 1.f || per < 1.f)
    {
        return frames;
    }
    return frames + static_cast<float>(g.walkable.size() / static_cast<za::SizeT>(per));
}

// Whether a pending job's result goes in now: on its deadline frame, never sooner; no deadline: when done. Not done by
// its frame: waited for in a repeatable run (logged); in a normal game it goes in when it is done, the monsters using
// the mesh as it was meanwhile (fightstalls: the pool busy after a load, ad_tears' first props' batches held one frame
// 6 s on a Quest 3). A job not on the pool (built at once) goes in at once.
bool landsNow(jobs::Future<void>& job, za::U64 due, const char* what, const NavClass& c)
{
    if (!job.valid())
    {
        return true;
    }
    if (due == 0)
    {
        return job.ready();
    }
    if (jobClock.frame < due)
    {
        return false;
    }
    double waited = 0.0;
    if (!job.ready())
    {
        if (!srvrandom::repeatable())
        {
            return false;
        }
        const auto t0 = za::Clock::nowNanoseconds();
        job.wait();
        const double ms = msSince(t0);
        waited          = ms;
        ++jobClock.waits;
        jobClock.waitMs += ms;
        jobClock.worstWaitMs = za::max(jobClock.worstWaitMs, ms);
        Con_DPrintf("nav: job: class r%.0f h%.0f: %s not done by its frame: waited %.2f ms\n", c.radius, c.height, what, ms);
    }
    if (jobClock.frame > due && !srvrandom::repeatable())
    {
        ++jobClock.late;
        Con_DPrintf("nav: job: class r%.0f h%.0f: %s went in %d frames after its frame\n",
                    c.radius,
                    c.height,
                    what,
                    static_cast<int>(jobClock.frame - due));
    }
    if (VR_PerfRecording()) // the perf recorder: a job landing (its wait, if any)
    {
        VR_PerfEvent(VR_PERF_NAV, waited, what);
    }
    return true;
}

// ---------------------------------------------------------------------------------------------------------------------
// Classes.

void releaseClass(NavClass& c)
{
    if (c.pending)
    {
        jobClock.waiting.storeRelaxed(true);
        c.job.wait();
        jobClock.waiting.storeRelaxed(false);
        c.pending = false;
    }
    if (c.obsPending)
    {
        c.obsJob.wait();
        c.obsPending = false;
    }
    for (ObstacleTile& t : c.obsTiles)
    {
        dtFree(t.out.data);
        t.out.data = nullptr;
    }
    c.obsTiles.clear();
    freeTiles(c.built);
    dtFreeNavMeshQuery(c.query);
    dtFreeNavMesh(c.mesh);
    dtFreeNavMeshQuery(c.jobQuery);
    dtFreeNavMesh(c.jobMesh);
    c.query    = nullptr;
    c.mesh     = nullptr;
    c.jobQuery = nullptr;
    c.jobMesh  = nullptr;
    ++c.tilesGen;
}

void resetAll()
{
    for (NavClass& c : navState.classes)
    {
        releaseClass(c);
    }
    navState.classes.clear();
    navState.movers.clear();
    navState.agents.clear();
    navState.slotClaimants.clear();
    navState.props.clear();
    navState.brushObs.clear();
    navState.obs = ObstacleStats{};
    navState.carveBoxes.clear();
    navState.carveVersion = ~0u; // (looked at again: a saved game's boxes)
    ++navState.carveGen;
    navState.carveSnap = CarveSrc{};
    navState.pieceBounds.clear();
    navState.carve = CarveStats{};
    navState.ready = false;
}

void printClass(const NavClass& c);

// The tiles read from the disk cache made the class's mesh (main thread).
void finishClass(NavClass& c)
{
    ++c.gen;
    ++c.tilesGen;
    c.failed = !assembleMesh(c, c.mesh, c.query);
    printClass(c);
}

void printClass(const NavClass& c)
{
    Con_DPrintf("nav: class r%.0f h%.0f: %d tiles, %d polygons, %d drop, %d lift and %d teleporter links, %.1f KB, %s %.1f ms\n",
                c.radius,
                c.height,
                c.tiles,
                c.polys,
                c.drops,
                c.lifts,
                c.teles,
                static_cast<double>(c.bytes) / 1024.0,
                c.fromDisk ? "read" : "built",
                c.ms);
}

// A class's mesh from the disk cache, or built: on the pool (async) or now. Async, it is taken on its frame (c.due)
// read or built alike, so the game is the same with or without the file.
void startClass(za::SizeT index, bool async)
{
    NavClass& c            = navState.classes[index];
    c.due                  = async ? dueIn(buildFrames(navState.geo)) : 0;
    const Settings s       = settingsNow();
    c.settings             = s;
    const Grid grid        = gridFor(navState.geo, s);
    c.tilesX               = grid.tilesX;
    c.tilesY               = grid.tilesY;
    c.key                  = keyOf(navState.geo, s, c);
    const int        mode  = diskcache::modeOf(diskcache::Product::NavMesh);
    const za::String build = buildName();
    if (mode == 1)
    {
        const auto       t0    = za::Clock::nowNanoseconds();
        unsigned         count = 0, sum = 0;
        za::Vector<char> data;
        if (diskcache::read(diskcache::Product::NavMesh, build.cStr(), c.key, "nav", navMagic, count, sum, data, "navmesh"))
        {
            if (checksum(data.data(), data.size()) == sum && deserialise(data, count, c))
            {
                c.fromDisk = true;
                c.ms       = msSince(t0);
                diskcache::noteHit(diskcache::Product::NavMesh, data.size(), c.ms / 1000.0);
                finishClass(c);
                return;
            }
            freeTiles(c.built);
            diskcache::noteRejected(diskcache::Product::NavMesh);
        }
    }
    // (At a load all the workers: no frame to keep. The Quest's workers run below the main thread: jobs::workerNice.)
#ifdef __ANDROID__
    const float share = 1.f;
#else
    const float share = async && diskcache::inPlay() ? vr_nav_build_share.value : 1.f;
#endif
    const za::SizeT i   = index;
    const auto      run = [i, s, share]()
    {
        NavClass& k = navState.classes[i];
        buildClass(navState.geo, s, k, share);
    };
    c.fromDisk = false;
    c.pending  = true;
    if (async)
    {
        c.job = jobs::async(run);
        return;
    }
    run(); // (joined by its first use: readyClass)
}

// The class's build done: its mesh made, its file written (or compared). Main thread.
void joinClass(NavClass& c)
{
    if (!c.pending)
    {
        return;
    }
    if (c.job.valid())
    {
        c.job.get();
    }
    c.pending     = false;
    const auto tj = za::Clock::nowNanoseconds();
    // (The job made the mesh, its query and the file's data: only the file's write is left here.)
    c.mesh  = c.jobMesh;
    c.query = c.jobQuery;
    ++c.gen; // (navshare: a new mesh)
    ++c.tilesGen;
    c.jobMesh      = nullptr;
    c.jobQuery     = nullptr;
    c.failed       = !c.query;
    const int mode = diskcache::modeOf(diskcache::Product::NavMesh);
    if (mode != 0 && !c.failed)
    {
        const za::Vector<char>& data  = c.blob;
        const za::String        build = buildName();
        if (mode == 2)
        {
            unsigned         count = 0, oldSum = 0;
            za::Vector<char> old;
            if (diskcache::read(diskcache::Product::NavMesh, build.cStr(), c.key, "nav", navMagic, count, oldSum, old, "navmesh"))
            {
                const bool same = old.size() == data.size() && oldSum == c.blobSum &&
                                  !ZA_MEMCMP(old.data(), data.data(), data.size());
                diskcache::noteChecked(diskcache::Product::NavMesh, same, "navmesh");
            }
        }
        diskcache::write(diskcache::Product::NavMesh,
                         build.cStr(),
                         c.key,
                         "nav",
                         navMagic,
                         c.blobCount,
                         c.blobSum,
                         data.data(),
                         data.size());
    }
    c.blob = za::Vector<char>{};
    printClass(c);
    c.joinMs = msSince(tj);
}

// The class index for a monster's size (-1: none yet); `make`: added and its build started when missing.
int classFor(const edict_t* ent, bool make)
{
    float width = 0.f, height = 0.f;
    hull::moveSize(ent, width, height);
    const float step   = za::max(vr_nav_radius_step.value, 1.f);
    const float radius = za::ceil(width * 0.5f / step) * step;
    for (za::SizeT i = 0; i < navState.classes.size(); ++i)
    {
        if (navState.classes[i].radius == radius && navState.classes[i].height == height)
        {
            return static_cast<int>(i);
        }
    }
    // (Capacity reserved at the load: a job holds its class by index while others are added.)
    if (!make || !navState.ready || navState.classes.size() >= maxClasses)
    {
        return -1;
    }
    const za::SizeT index = navState.classes.size();
    navState.classes.emplaceBack();
    navState.classes[index].radius = radius;
    navState.classes[index].height = height;
    const bool async               = vr_nav_async.value != 0.f;
    startClass(index, async);
    if (!async)
    {
        joinClass(navState.classes[index]);
        navState.classes[index].published = true;
        navState.moversAt                 = 0.0;
    }
    return static_cast<int>(index);
}

bool walker(const edict_t* e)
{
    const int flags = static_cast<int>(e->v.flags);
    return (flags & FL_MONSTER) && !(flags & (FL_FLY | FL_SWIM)) && static_cast<int>(e->v.solid) == SOLID_SLIDEBOX;
}

// A map's walker waiting unseen for its trigger (MG_deferred: the native rulesets' delayed monsters, AD's on
// ad_sepulcher): its class made as the map loads, posed for the lookup with the box, solid and model it takes when it
// comes (set back after). Made at its trigger instead, the class's build took every worker of the pool for 300 ms
// (carryspike2: the main thread's own parallel work then ran alone, a 21 ms frame). The load's scan and refreshMovers'
// (the monsters defer a frame or two in: their start) ask it; each edict classed once a map.
void classForDeferred(edict_t* e)
{
    const progs::FieldOffsets& f = progs::fields();
    if (e->free || f.MG_deferred < 0 || f.MG_monster_mins < 0 || f.MG_monster_maxs < 0 || f.MG_monster_solid < 0 ||
        f.MG_monster_model < 0 || progs::fieldFloatOr(e, f.MG_deferred, 0.f) == 0.f)
    {
        return;
    }
    const za::SizeT num = static_cast<za::SizeT>(NUM_FOR_EDICT(e));
    if (navState.deferredSeen.size() <= num)
    {
        navState.deferredSeen.resize(static_cast<za::SizeT>(za::max(qcvm->max_edicts, static_cast<int>(num) + 1)), 0);
    }
    if (navState.deferredSeen[num])
    {
        return;
    }
    navState.deferredSeen[num] = 1;
    const entvars_t saved      = e->v;
    const glm::vec3 mins = progs::fieldVec(e, f.MG_monster_mins), maxs = progs::fieldVec(e, f.MG_monster_maxs);
    for (int k = 0; k < 3; k++)
    {
        e->v.mins[k] = mins[k];
        e->v.maxs[k] = maxs[k];
        e->v.size[k] = maxs[k] - mins[k];
    }
    e->v.solid       = progs::fieldFloat(e, f.MG_monster_solid);
    const char* name = PR_GetString(progs::fieldInt(e, f.MG_monster_model));
    for (int i = 1; name[0] && i < MAX_MODELS && sv.model_precache[i]; i++)
    {
        if (!ZA_STRCMP(sv.model_precache[i], name))
        {
            e->v.modelindex = static_cast<float>(i);
            break;
        }
    }
    // (FL_MONSTER comes with its start, at the trigger; a flier's FL_FLY too: one posed as a walker shares a walker's
    // size class, so it makes no class of its own in practice)
    e->v.flags = static_cast<float>(static_cast<int>(e->v.flags) | FL_MONSTER);
    if (walker(e) && classFor(e, false) < 0)
    {
        const int k = classFor(e, true);
        Con_DPrintf("nav: class %d made ahead for %s, waiting for its trigger\n", k, PR_GetString(e->v.classname));
    }
    e->v = saved;
}

// A class ready to answer (its build joined on its frame: landsNow).
NavClass* readyClass(int index)
{
    if (index < 0 || static_cast<za::SizeT>(index) >= navState.classes.size())
    {
        return nullptr;
    }
    NavClass& c = navState.classes[static_cast<za::SizeT>(index)];
    return c.published && c.query ? &c : nullptr;
}

// ---------------------------------------------------------------------------------------------------------------------
// Movers: the floor a door, lift or train stands on is blocked while it does.

void refreshProps(double now); // (below: props as obstacles)

// refreshMovers' runs since vr_nav_sharestats' last reset: their time, the movers' polygons found again or kept.
struct MoverStats
{
    int    runs = 0, queried = 0, kept = 0;
    double us = 0.0;
};
MoverStats moverStats; // seat-shared: the server's navigation (vr_nav_sharestats)

// Stream all batches. A fixed-size Detour query can succeed with DT_BUFFER_TOO_SMALL.
template <typename F>
void visitMoverPolys(NavClass& c, const float* mid, const float* ext, const dtQueryFilter& all, F visit)
{
    struct Visitor final : dtPolyQuery
    {
        F& fn;
        explicit Visitor(F& f) : fn(f)
        {
        }
        void process(const dtMeshTile* tile, dtPoly** polys, dtPolyRef* refs, int count) override
        {
            for (int i = 0; i < count; ++i)
                fn(tile, polys[i], refs[i]);
        }
    } visitor(visit);
    c.query->queryPolygons(mid, ext, &all, &visitor);
}

void refreshMovers()
{
    const double now = sv.qcvm.time;
    if (now < navState.moversAt)
    {
        return;
    }
    const double t0 = Sys_DoubleTime();
    ++moverStats.runs;
    navState.moversAt = now + static_cast<double>(za::max(vr_nav_movers.value, 0.02f));
    // (Meanwhile the classes of walkers spawned in play, built on the pool before they first chase.)
    progs::forEachEdict(1,
                        [](edict_t* e)
    {
        if (walker(e) && e->v.health > 0.f)
        {
            (void)classFor(e, true);
        }
        else
        {
            classForDeferred(e); // (and those waiting for their trigger: built now, not at it)
        }
    });
    refreshProps(now); // (and the props come to rest or moved on: props as obstacles)
    for (NavClass& c : navState.classes)
    {
        if (!c.published || !c.query) // (a mesh read from the disk whose query could not be made has none: a failed class)
        {
            continue;
        }
        for (const dtPolyRef r : c.blocked)
        {
            (void)c.mesh->setPolyFlags(r, flagWalk);
        }
        c.blocked.clear();
        // (The polygons a lift link starts from stay open: a plat up at its top is a column over the bottom floor, and
        // the boarding place beside it is where a walker waits for it to come down.) Found again only when the mesh's
        // polygons were made again, as each mover's polygons in the way, also when its box or vr_nav_climb changed
        // (questopt5-6: ad_sepulcher's 303 movers' queries were 0.7 of a 1.2 ms refresh on the PC; sv_perf_off 512:
        // none kept).
        const float climb = vr_nav_climb.value;
        if (c.cacheGen != c.tilesGen || c.cacheClimb != climb || (static_cast<int>(sv_perf_off.value) & 512))
        {
            c.cacheGen   = c.tilesGen;
            c.cacheClimb = climb;
            c.moverHits.clear();
            c.boarding.clear();
            for (int t = 0; t < c.mesh->getMaxTiles(); ++t)
            {
                const dtMeshTile* tile = static_cast<const dtNavMesh*>(c.mesh)->getTile(t);
                for (int k = 0; tile && tile->header && k < tile->header->offMeshConCount; ++k)
                {
                    const dtPoly& cp = tile->polys[tile->offMeshCons[k].poly];
                    for (unsigned l = cp.firstLink; cp.getArea() == areaLift && l != DT_NULL_LINK; l = tile->links[l].next)
                    {
                        if (tile->links[l].edge == 0)
                        {
                            c.boarding.pushBack(tile->links[l].ref);
                        }
                    }
                }
            }
        }
        const za::Vector<dtPolyRef>& boarding = c.boarding;
        c.moverHits.resize(navState.movers.size());
        c.moverRefsNext.clear();
        dtQueryFilter all;
        for (za::SizeT mi = 0; mi < navState.movers.size(); ++mi)
        {
            const int      num = navState.movers[mi];
            const edict_t* e   = progs::edictAt(num);
            if (!e || static_cast<int>(e->v.solid) != SOLID_BSP)
            {
                c.moverHits[mi].num = -1; // (its polygons not kept on: found again when it is back)
                continue;
            }
            const glm::vec3     lo = geom::vec(e->v.absmin), hi = geom::vec(e->v.absmax);
            NavClass::MoverHit& hit   = c.moverHits[mi];
            const za::U32       first = static_cast<za::U32>(c.moverRefsNext.size());
            if (hit.num == num && hit.lo == lo && hit.hi == hi)
            {
                // (the same polygons as its last query found: copied on)
                ++moverStats.kept;
                for (za::U32 i = 0; i < hit.count; ++i)
                {
                    c.moverRefsNext.pushBack(c.moverRefs[hit.first + i]);
                }
            }
            else
            {
                hit.num                = -1; // (made again below; none if its query fails, as before)
                const glm::vec3 mid    = toRc((lo + hi) * 0.5f);
                const float     ext[3] = {(hi.x - lo.x) * 0.5f + c.radius,
                                          (hi.z - lo.z) * 0.5f + c.height,
                                          (hi.y - lo.y) * 0.5f + c.radius};
                visitMoverPolys(c,
                                &mid.x,
                                ext,
                                all,
                                [&](const dtMeshTile* tile, const dtPoly* poly, dtPolyRef ref)
                {
                    float zlo = 1e30f, zhi = -1e30f;
                    for (int k = 0; k < poly->vertCount; ++k)
                    {
                        const float y = tile->verts[poly->verts[k] * 3 + 1];
                        zlo           = za::min(zlo, y);
                        zhi           = za::max(zhi, y);
                    }
                    // In the way: over the floor's step and under a monster's head.
                    bool board = false;
                    for (const dtPolyRef b : boarding)
                    {
                        board = board || b == ref;
                    }
                    if (!board && lo.z < zhi + c.height - 1.f && hi.z > zlo + climb)
                    {
                        c.moverRefsNext.pushBack(ref);
                    }
                });
                hit.num = num;
                hit.lo  = lo;
                hit.hi  = hi;
                ++moverStats.queried;
            }
            hit.first = first;
            hit.count = static_cast<za::U32>(c.moverRefsNext.size()) - first;
            for (za::U32 i = first; i < first + hit.count; ++i)
            {
                (void)c.mesh->setPolyFlags(c.moverRefsNext[i], flagWalk | flagBlocked);
                c.blocked.pushBack(c.moverRefsNext[i]);
            }
        }
        c.moverRefs.clear(); // (kept for the next refresh; its storage reused)
        c.moverRefs.emplaceBackRange(c.moverRefsNext.data(), c.moverRefsNext.size());
        // The lifts' shafts (vr_navshaft.hpp): their floor's polygons costed (areaShaftLive, vr_shaft_cost) while the
        // lift is up over them, so paths go round them, or in only for a goal there or a lift link.
        for (const navshaft::Shaft& sh : navState.geo.shafts)
        {
            const float     top    = vr_shaft.value != 0.f ? navshaft::liveTop(sh) : -1e30f;
            const float     grow   = za::max(navState.geo.shaftMargin, 0.f) + c.radius + 16.f;
            const glm::vec3 mid    = toRc(glm::vec3{(sh.lo + sh.hi) * 0.5f, (sh.zlo + sh.ztop) * 0.5f});
            const float     ext[3] = {(sh.hi.x - sh.lo.x) * 0.5f + grow,
                                      (sh.ztop - sh.zlo) * 0.5f + c.height,
                                      (sh.hi.y - sh.lo.y) * 0.5f + grow};
            visitMoverPolys(c,
                            &mid.x,
                            ext,
                            all,
                            [&](const dtMeshTile* tile, const dtPoly* poly, dtPolyRef ref)
            {
                if (poly->getArea() != areaShaft && poly->getArea() != areaShaftLive)
                    return;
                float zlo = 1e30f;
                for (int k = 0; k < poly->vertCount; ++k)
                {
                    zlo = za::min(zlo, tile->verts[poly->verts[k] * 3 + 1]);
                }
                const bool live = top > sh.zlo + 2.f && zlo < top - 2.f;
                (void)c.mesh->setPolyArea(ref, live ? areaShaftLive : areaShaft);
            });
        }
        // Teleporter links closed (flagBlocked) while their trigger is shut: one waiting to be fired (a targetname),
        // as Quake's teleport_touch has it (portals::teleporterOpen).
        // (navshare: what a walker can reach, summed: the blocked polygons and the teleporters' state; a change bumps gen.)
        za::U64 sum = diskcache::fnv(diskcache::fnvStart, c.blocked.data(), c.blocked.size() * sizeof(dtPolyRef));
        const dtNavMesh& cm = *c.mesh;
        for (int t = 0; t < cm.getMaxTiles(); ++t)
        {
            const dtMeshTile* tile = cm.getTile(t);
            for (int k = 0; tile && tile->header && k < tile->header->offMeshConCount; ++k)
            {
                const dtOffMeshConnection& con = tile->offMeshCons[k];
                if (tile->polys[con.poly].getArea() != areaTele)
                {
                    continue;
                }
                const za::SizeT gi = static_cast<za::SizeT>(con.userId) - 1;
                const edict_t* trig = gi < navState.geo.gates.size() ? progs::edictAt(navState.geo.gates[gi].trigger) : nullptr;
                const bool open = trig && portals::teleporterOpen(trig);
                sum             = diskcache::fnv(sum, &open, sizeof(open));
                (void)c.mesh->setPolyFlags(cm.getPolyRefBase(tile) | static_cast<dtPolyRef>(con.poly),
                                           open ? flagWalk | flagTele : flagWalk | flagTele | flagBlocked);
            }
        }
        if (sum != c.flagSum)
        {
            c.flagSum = sum;
            ++c.gen;
        }
    }
    moverStats.us += (Sys_DoubleTime() - t0) * 1e6;
}

// ---------------------------------------------------------------------------------------------------------------------
// Props as obstacles (vr_nav_props; NAVMESH.md 14): a loose solid prop (a crate, a barrel, an explosive box: Box3D's,
// not in a hand) that has rested vr_nav_prop_rest, wide and heavy enough, is cut out of every class's mesh. The tiles
// it reaches are built again from their own input with the obstacles on them, in batches on the pool (one per class at
// a time, no more often than vr_nav_prop_batch); its mark goes when it moves on from where it was marked, is taken up
// or goes, and a tile with none left gets its data back as it was. The cached file is the mesh without them.

// The convex outline of `pts` (Quake's x, y; sorted here) counter-clockwise (Andrew's monotone chain), at most
// maxObstacleVerts corners (a rounder one thinned: a little inside its outline).
using OutlinePoints = za::SmallVector<glm::vec2, 64>;
int outlineOf(OutlinePoints& pts, float* out)
{
    const za::SizeT n = pts.size();
    if (n < 3)
    {
        return 0; // (no outline; with no point at all the walk back from the last one would never end)
    }
    for (za::SizeT i = 1; i < n; ++i) // (a prop's few points: insertion sort)
    {
        const glm::vec2 p = pts[i];
        za::SizeT       j = i;
        for (; j > 0 && (pts[j - 1].x > p.x || (pts[j - 1].x == p.x && pts[j - 1].y > p.y)); --j)
        {
            pts[j] = pts[j - 1];
        }
        pts[j] = p;
    }
    za::SmallVector<glm::vec2, 129> h;
    h.resize(n * 2 + 1);
    const auto cross = [](const glm::vec2& o, const glm::vec2& a, const glm::vec2& b)
    { return (a.x - o.x) * (b.y - o.y) - (a.y - o.y) * (b.x - o.x); };
    za::SizeT k = 0;
    for (za::SizeT i = 0; i < n; ++i)
    {
        for (; k >= 2 && cross(h[k - 2], h[k - 1], pts[i]) <= 0.f; --k)
        {
        }
        h[k++] = pts[i];
    }
    for (za::SizeT i = n - 1, lower = k + 1; i-- > 0;)
    {
        for (; k >= lower && cross(h[k - 2], h[k - 1], pts[i]) <= 0.f; --k)
        {
        }
        h[k++] = pts[i];
    }
    const int count = static_cast<int>(k > 0 ? k - 1 : 0);
    const int keep  = za::min(count, maxObstacleVerts);
    for (int i = 0; i < keep; ++i)
    {
        const glm::vec2& p = h[static_cast<za::SizeT>(i * count / keep)];
        out[i * 2]         = p.x;
        out[i * 2 + 1]     = p.y;
    }
    return keep;
}

// A prop's obstacle from its shape where it lies (its pieces' points: box3d::propPoints); false if it should not block:
// no higher than a step (stepped over), narrower than vr_nav_prop_size across, lighter than vr_nav_prop_mass.
bool obstacleOf(int num, const box3d::ClimbBody& body, Obstacle& o)
{
    if (body.mass < vr_nav_prop_mass.value)
        return false;
    // Settling a room of props must not build the climbing hands' edge,
    // face and neighbour tables. Only the transformed vertices are needed.
    box3d::PropPoints points;
    box3d::propPoints(num, points);
    if (points.size() < 3)
        return false;
    OutlinePoints pts;
    pts.reserve(points.size());
    o.zlo = 1e30f;
    o.zhi = -1e30f;
    for (const glm::vec3& p : points)
    {
        const glm::vec3 w = body.turn * p + body.origin;
        pts.pushBack({w.x, w.y});
        o.zlo = za::min(o.zlo, w.z);
        o.zhi = za::max(o.zhi, w.z);
    }
    o.count = outlineOf(pts, o.xy);
    if (o.count < 3 || o.zhi - o.zlo <= vr_nav_climb.value)
    {
        return false;
    }
    // Its width across its narrower side: the least, over its edges, of how far its outline reaches from the edge.
    float narrow = 1e30f;
    o.lo = o.hi = {o.xy[0], o.xy[1]};
    for (int i = 0; i < o.count; ++i)
    {
        const glm::vec2 a{o.xy[i * 2], o.xy[i * 2 + 1]};
        const int       j   = (i + 1) % o.count;
        const glm::vec2 e   = glm::vec2{o.xy[j * 2], o.xy[j * 2 + 1]} - a;
        const float     len = glm::length(e);
        o.lo                = glm::min(o.lo, a);
        o.hi                = glm::max(o.hi, a);
        if (len < 1e-3f)
        {
            continue;
        }
        const glm::vec2 inward{-e.y / len, e.x / len};
        float           reach = 0.f;
        for (int k = 0; k < o.count; ++k)
        {
            reach = za::max(reach, glm::dot(glm::vec2{o.xy[k * 2], o.xy[k * 2 + 1]} - a, inward));
        }
        narrow = za::min(narrow, reach);
    }
    return narrow >= vr_nav_prop_size.value;
}

// A runtime brush's obstacle (M3; DEFORMATION.md): its convex footprint -- the hull of its faces' points (at most
// maxObstacleVerts corners, a rounder one thinned) -- and its height's span. False if it has no usable outline. Unlike
// a prop's, no size or mass filters: a brush is the map's own geometry, marked as it stands (markObstacles' height band
// leaves one too low to block unmarked, as a step is stepped over).
bool obstacleOfBrush(const brushes::Brush& b, Obstacle& o)
{
    OutlinePoints pts;
    o.zlo = 1e30f;
    o.zhi = -1e30f;
    brushes::forEachPolygon(b,
                            [&pts, &o](int /*face*/, const glm::dvec3* points, int count)
    {
        for (int i = 0; i < count; ++i)
        {
            pts.pushBack({static_cast<float>(points[i].x), static_cast<float>(points[i].y)});
            o.zlo = za::min(o.zlo, static_cast<float>(points[i].z));
            o.zhi = za::max(o.zhi, static_cast<float>(points[i].z));
        }
    });
    o.count = outlineOf(pts, o.xy);
    if (o.count < 3)
    {
        return false;
    }
    o.lo = o.hi = {o.xy[0], o.xy[1]};
    for (int i = 1; i < o.count; ++i)
    {
        const glm::vec2 p{o.xy[i * 2], o.xy[i * 2 + 1]};
        o.lo = glm::min(o.lo, p);
        o.hi = glm::max(o.hi, p);
    }
    return true;
}

// Marks the class's tile for its next batch (startObstacleBatch).
void markDirty(NavClass& c, int ti)
{
    c.dirty[static_cast<za::SizeT>(ti)] = 1;
    c.anyDirty                          = true;
}

// The class's tiles an obstacle's outline reaches (with the tiles' border: the clearance round it reaches into them).
// ... a flat box's (Quake's x, y lo..hi).
template <typename F>
void boxTiles(const NavClass& c, const glm::vec2& lo, const glm::vec2& hi, F&& fn)
{
    const Settings& s      = c.settings;
    const float     tw     = c.params.tileWidth;
    const float     border = (za::ceil(c.radius * s.clearance / s.cs) + 3.f) * s.cs;
    // Recast's x is Quake's x, its z Quake's -y.
    const int x0 = za::max(0, static_cast<int>(za::floor((lo.x - border - c.params.orig[0]) / tw)));
    const int x1 = za::min(c.tilesX - 1, static_cast<int>(za::floor((hi.x + border - c.params.orig[0]) / tw)));
    const int y0 = za::max(0, static_cast<int>(za::floor((-hi.y - border - c.params.orig[2]) / tw)));
    const int y1 = za::min(c.tilesY - 1, static_cast<int>(za::floor((-lo.y + border - c.params.orig[2]) / tw)));
    for (int y = y0; y <= y1; ++y)
    {
        for (int x = x0; x <= x1; ++x)
        {
            fn(y * c.tilesX + x);
        }
    }
}

template <typename F>
void obstacleTiles(const NavClass& c, const Obstacle& o, F&& fn)
{
    boxTiles(c, o.lo, o.hi, static_cast<F&&>(fn));
}

void dirtyFor(const Obstacle& o)
{
    for (NavClass& c : navState.classes)
    {
        if (c.obsInit)
        {
            obstacleTiles(c, o, [&c](int ti) { markDirty(c, ti); });
        }
    }
}

// ---------------------------------------------------------------------------------------------------------------------
// The carved world (geomodnav; NAVMESH.md 26): a carve's tiles built again from the carved world, in the props' batches.

// The tiles a change to the carved world reaches (a box, a world piece: Quake's x, y lo..hi), in each class: built from
// the carved world from now on, and in its next batch.
void flagCarveTile(NavClass& c, int ti)
{
    const auto i = static_cast<za::SizeT>(ti);
    if (!c.carveDirty[i])
    {
        c.carveDirty[i] = 1;
        ++navState.carve.touched;
    }
    c.carved[i] = 1;
    markDirty(c, ti);
}

void dirtyCarve(const glm::vec2& lo, const glm::vec2& hi)
{
    for (NavClass& c : navState.classes)
    {
        if (c.obsInit) // (else seeded from the boxes when its mesh is up)
        {
            boxTiles(c, lo, hi, [&c](int ti) { flagCarveTile(c, ti); });
        }
    }
}

// A world piece (a runtime brush of the carved world: vr_geomod.hpp) made, changed (`b` its new shape) or removed (`b`
// null): its old place's tiles and its new one's flagged. A hidden one (a crater's promote over frames) is only noted:
// it is shown with its box, whose version flags its tiles (refreshCarve).
void notePiece(int id, const brushes::Brush* b, const glm::vec3* knownLo = nullptr, const glm::vec3* knownHi = nullptr)
{
    if (id <= 0)
    {
        return;
    }
    za::Vector<glm::vec4>& pb = navState.pieceBounds;
    const auto             i  = static_cast<za::SizeT>(id);
    if (pb.size() <= i)
    {
        if (!b)
        {
            return; // (not a piece)
        }
        pb.resize(i + 1, glm::vec4{1.f, 0.f, 0.f, 0.f});
    }
    const auto t0 = za::Clock::nowNanoseconds();
    if (pb[i].x <= pb[i].z)
    {
        dirtyCarve({pb[i].x, pb[i].y}, {pb[i].z, pb[i].w});
        pb[i] = glm::vec4{1.f, 0.f, 0.f, 0.f};
        ++navState.carveGen;
    }
    glm::dvec3 lo, hi;
    if (b && knownLo && knownHi)
    {
        lo = glm::dvec3{*knownLo}; // (carvefast4: its model's: the floats the faces' bounds round to)
        hi = glm::dvec3{*knownHi};
    }
    if (b && ((knownLo && knownHi) || brushes::bounds(*b, lo, hi)))
    {
        pb[i] = glm::vec4{lo.x, lo.y, hi.x, hi.y};
        if (!brushes::hidden(id))
        {
            dirtyCarve({pb[i].x, pb[i].y}, {pb[i].z, pb[i].w});
            ++navState.carveGen;
        }
    }
    navState.carve.noteMs += msSince(t0);
    ++navState.carve.notes;
}

// The carve's boxes looked at (each server frame: cheap unless geomod's version moved): a box new since the last look,
// or gone (a load's boxes, a map's reset), flags its tiles.
void refreshCarve()
{
    const unsigned v = geomod::version();
    if (v == navState.carveVersion)
    {
        return;
    }
    navState.carveVersion              = v;
    const za::Vector<glm::dvec3>& now  = geomod::boxList();
    za::Vector<glm::dvec3>&       last = navState.carveBoxes;
    const auto has = [](const za::Vector<glm::dvec3>& list, const glm::dvec3& lo, const glm::dvec3& hi)
    {
        for (za::SizeT k = 0; k + 1 < list.size(); k += 2)
        {
            if (list[k] == lo && list[k + 1] == hi)
            {
                return true;
            }
        }
        return false;
    };
    // Matching leading pairs already occur in both sets. For the tails keep checking against the
    // whole opposite set, including that prefix, so duplicates and reordered saves behave as before.
    za::SizeT common = 0;
    while (common + 1 < now.size() && common + 1 < last.size() && now[common] == last[common] &&
           now[common + 1] == last[common + 1])
    {
        common += 2;
    }
    bool changed = false;
    for (za::SizeT k = common; k + 1 < now.size(); k += 2)
    {
        if (!has(last, now[k], now[k + 1]))
        {
            dirtyCarve(glm::vec2{now[k]}, glm::vec2{now[k + 1]});
            ++navState.carve.boxes;
            changed = true;
        }
    }
    for (za::SizeT k = common; k + 1 < last.size(); k += 2)
    {
        if (!has(now, last[k], last[k + 1]))
        {
            dirtyCarve(glm::vec2{last[k]}, glm::vec2{last[k + 1]});
            changed = true;
        }
    }
    last = now;
    if (changed)
    {
        ++navState.carveGen;
    }
}

// The carved world now (main thread, at a batch's start when the class's snapshot is older): the world brushes the
// boxes took parts of, their pieces outside the boxes, the shown world pieces inside them. Taken once for all classes.
void takeCarveSnap()
{
    CarveSrc& s = navState.carveSnap;
    if (s.gen == navState.carveGen)
    {
        return;
    }
    s.removed.clear();
    s.set.planes.clear();
    s.set.brushes.clear();
    (void)hull::navCarved(navState.geo.entitySubs, s.removed, s.set.planes, s.set.brushes);
    navState.carve.entityRemoved = 0;
    if (!navState.geo.entitySubs.empty()) // (in the mesh's order: the first's brushes the first entity's)
    {
        for (za::SizeT i = static_cast<za::SizeT>(navState.geo.entitySubs[0].first); i < s.removed.size(); ++i)
        {
            navState.carve.entityRemoved += s.removed[i] ? 1 : 0;
        }
    }
    brushes::forEach([](const brushes::Brush& b)
    {
        // (a ghost: a func_illusionary's piece, never solid)
        if (!geomod::isWorldPiece(b.group) || geomod::isGhostPiece(b.group) || brushes::hidden(b.id))
        {
            return;
        }
        CarveSrc& s = navState.carveSnap;
        s.set.brushes.pushBack(
            hull::NavBrush{static_cast<int>(s.set.planes.size()), static_cast<int>(b.faces.size()), false});
        for (const brushes::Face& f : b.faces)
        {
            s.set.planes.emplaceBack(glm::vec3{f.normal}, static_cast<float>(f.dist));
        }
    });
    s.gen = navState.carveGen;
}

void unmark(PropTrack& t)
{
    if (t.marked)
    {
        t.marked = false;
        dirtyFor(t.mark);
        ++navState.obs.unmarks;
    }
}

constexpr float poleObstacle = 8.f; // (ropes8a) units across a climbing pole's obstacle at least

// The props looked at (the movers' tick): each loose solid prop's rest, its mark made or taken off.
void refreshProps(double now)
{
    const bool on    = vr_nav_props.value != 0.f;
    const int  count = sv.qcvm.num_edicts;
    if (navState.props.size() < static_cast<za::SizeT>(count))
    {
        navState.props.resize(static_cast<za::SizeT>(count));
    }
    const float     moveOn    = za::max(vr_nav_prop_move.value, 0.f);
    constexpr float cosTurned = 0.9848f; // (10 degrees)
    for (za::SizeT n = 1; n < navState.props.size(); ++n)
    {
        PropTrack& t   = navState.props[n];
        const int  num = static_cast<int>(n);
        // (ropes8a) A climbing pole's box (vr_climbrope.cpp): an obstacle where it stands, at once, whatever its size
        // (a thin pole grown to at least poleObstacle across: a cell or two, eroded round by each class's clearance).
        if (glm::vec3 lo, hi; climbrope::solidBox(num, lo, hi))
        {
            const glm::vec3 mid = (lo + hi) * 0.5f;
            if (!on || (t.marked && (t.markOrigin != mid || t.mark.zhi != hi.z)))
            {
                unmark(t);
            }
            if (on && !t.marked)
            {
                const glm::vec2 h = glm::max(glm::vec2{hi.x - lo.x, hi.y - lo.y} * 0.5f, glm::vec2{poleObstacle * 0.5f});
                Obstacle o;
                o.lo = glm::vec2{mid.x, mid.y} - h;
                o.hi = glm::vec2{mid.x, mid.y} + h;
                const float xy[8] = {o.lo.x, o.lo.y, o.hi.x, o.lo.y, o.hi.x, o.hi.y, o.lo.x, o.hi.y}; // (counter-clockwise)
                for (int k = 0; k < 8; ++k)
                {
                    o.xy[k] = xy[k];
                }
                o.count      = 4;
                o.zlo        = lo.z;
                o.zhi        = hi.z;
                t.marked     = true;
                t.mark       = o;
                t.markOrigin = mid;
                dirtyFor(o);
                ++navState.obs.marks;
            }
            t.live = true;
            continue;
        }
        box3d::ClimbBody body;
        const bool       loose = on && progs::edictAt(num) && box3d::isBox3DProp(num) && box3d::climbBody(num, body);
        if (!loose)
        {
            unmark(t);
            t = PropTrack{};
            continue;
        }
        const bool moving = (!body.asleep && (glm::length(body.velocity) > 4.f || glm::length(body.spin) > 0.3f)) ||
                            (t.live && glm::length(body.origin - t.origin) > 1.f);
        t.live            = true;
        t.origin          = body.origin;
        if (moving)
        {
            t.stillSince = -1.0;
            t.small      = false;
        }
        else if (t.stillSince < 0.0)
        {
            t.stillSince = now;
        }
        if (t.marked)
        {
            const bool turned = glm::dot(t.markTurn[0], body.turn[0]) < cosTurned ||
                                glm::dot(t.markTurn[2], body.turn[2]) < cosTurned;
            if (glm::length(body.origin - t.markOrigin) <= moveOn && !turned)
            {
                continue;
            }
            unmark(t);
        }
        if (t.small || t.stillSince < 0.0 || now - t.stillSince < static_cast<double>(vr_nav_prop_rest.value))
        {
            continue;
        }
        Obstacle o;
        if (!obstacleOf(num, body, o))
        {
            t.small = true;
            continue;
        }
        t.marked     = true;
        t.mark       = o;
        t.markOrigin = body.origin;
        t.markTurn   = body.turn;
        dirtyFor(o);
        ++navState.obs.marks;
    }
}

// After tiles of class `ci` changed: walkers whose path crossed one find theirs again, the movers' flags are set again.
void afterTilesChanged(NavClass& c, int ci)
{
    za::SizeT kept = 0;
    for (const int n : c.pathOwners)
    {
        Agent* const found                   = navState.agents.find(n);
        c.tracked[static_cast<za::SizeT>(n)] = 0;
        if (!found || found->klass != ci)
        {
            continue;
        }
        Agent& a = *found;
        for (const dtPolyRef r : a.path)
        {
            if (!c.mesh->isValidPolyRef(r))
            {
                a.path.clear();
                a.repathAt = 0.0;
                break;
            }
        }
        if (!a.path.empty())
        {
            c.tracked[static_cast<za::SizeT>(n)] = 1;
            c.pathOwners[kept++]                 = n;
        }
    }
    c.pathOwners.resize(kept);
    navState.moversAt = 0.0;
}

constexpr int replaceFlags = DT_TILE_FREE_DATA | DT_TILE_QVR_REPLACE;

// Preserve the current tile and its reference on allocation or validation failure.
// The caller retains the original bytes until an insertion succeeds.
bool restoreTile(NavClass& c, za::SizeT ti, ObstacleStats& stats, decltype(&dtAlloc) allocate = dtAlloc)
{
    auto& orig = c.original[ti];
    auto* data = static_cast<unsigned char*>(allocate(orig.size(), DT_ALLOC_PERM));
    if (!data)
    {
        ++stats.retries;
        markDirty(c, static_cast<int>(ti));
        return false;
    }
    ZA_MEMCPY(data, orig.data(), orig.size());
    dtTileRef ref = 0;
    if (dtStatusFailed(c.mesh->addTile(data, static_cast<int>(orig.size()), replaceFlags, 0, &ref)))
    {
        dtFree(data);
        ++stats.retries;
        markDirty(c, static_cast<int>(ti));
        return false;
    }
    ++c.gen;
    ++c.tilesGen;
    // (Its polygons a mover blocked when it was kept are blocked in it still: the next refreshMovers' to clear.)
    const dtMeshTile* tile = static_cast<const dtNavMesh*>(c.mesh)->getTileByRef(ref);
    const dtPolyRef   base = c.mesh->getPolyRefBase(tile);
    for (int p = 0; p < tile->header->polyCount; ++p)
    {
        if (tile->polys[p].getType() == DT_POLYTYPE_GROUND && (tile->polys[p].flags & flagBlocked))
        {
            c.blocked.pushBack(base | static_cast<dtPolyRef>(p));
        }
    }
    orig = za::Vector<unsigned char>{};
    ++stats.restored;
    return true;
}

// A tile's links as the mesh has them (a tile rebuilt keeps its drops and rides).
void linksOf(const dtMeshTile& tile, za::Vector<Link>& out)
{
    for (int k = 0; k < tile.header->offMeshConCount; ++k)
    {
        const dtOffMeshConnection& con  = tile.offMeshCons[k];
        const dtPoly&              poly = tile.polys[con.poly];
        Link                       l{};
        ZA_MEMCPY(l.pos, con.pos, sizeof(l.pos));
        l.rad   = con.rad;
        l.dir   = (con.flags & DT_OFFMESH_CON_BIDIR) ? DT_OFFMESH_CON_BIDIR : 0;
        l.area  = poly.getArea();
        l.flags = poly.flags;
        l.id    = con.userId;
        out.pushBack(l);
    }
}

// A batch's tiles built (the pool's job): their bins made the first time, then each with its obstacles and links.
void runObstacleBatch(NavClass& c)
{
    const auto      t0           = za::Clock::nowNanoseconds();
    const Geometry& g            = navState.geo;
    const Settings& s            = c.settings;
    const Grid      grid         = gridFor(g, s);
    int             narrowRadius = 0;
    const rcConfig  cfg          = classConfig(s, c, grid, narrowRadius);
    // obsIndex is empty (-1) after scatter. Write directly into the permanent bins of newly touched tiles.
    auto& slots = c.obsIndex;
    bool  need  = false;
    for (const ObstacleTile& t : c.obsTiles)
    {
        const auto ti = static_cast<za::SizeT>(t.y * c.tilesX + t.x);
        if (!c.binned[ti])
        {
            slots[ti]    = static_cast<int>(ti);
            c.binned[ti] = 1;
            need         = true;
        }
    }
    if (need)
    {
        binTiles(g, grid, cfg, &slots, c.obsBins, c.obsBrushBins);
    }
    // The carve's geometry (geomodnav): filter the snapshot to brushes that can overlap the dirty tiles' XY box
    // (half-space separating-plane test) so each crater only triangulates local brushes instead of every carved brush
    // in the map.
    CarveScratch& scratch       = c.carveScratch;
    Geometry&     localCarveGeo = scratch.geo;
    int           carveMinX = c.tilesX, carveMaxX = -1, carveMinY = c.tilesY, carveMaxY = -1;
    for (za::SizeT i = 0; i < c.obsTiles.size(); ++i)
    {
        const ObstacleTile& t                               = c.obsTiles[i];
        slots[static_cast<za::SizeT>(t.y * c.tilesX + t.x)] = t.carved ? static_cast<int>(i) : -1;
        if (t.carved)
        {
            carveMinX = za::min(carveMinX, t.x);
            carveMaxX = za::max(carveMaxX, t.x);
            carveMinY = za::min(carveMinY, t.y);
            carveMaxY = za::max(carveMaxY, t.y);
        }
    }
    if (carveMaxX >= 0)
    {
        if (scratch.bins.size() < c.obsTiles.size())
        {
            scratch.bins.resize(c.obsTiles.size());
            scratch.brushBins.resize(c.obsTiles.size());
        }
        for (za::SizeT i = 0; i < c.obsTiles.size(); ++i)
        {
            scratch.bins[i].clear();
            scratch.brushBins[i].clear();
        }
        const float tw     = static_cast<float>(cfg.tileSize) * cfg.cs;
        const float border = static_cast<float>(cfg.borderSize) * cfg.cs;
        const float qMinX  = g.bmin.x + static_cast<float>(carveMinX) * tw - border - 2.f;
        const float qMaxX  = g.bmin.x + static_cast<float>(carveMaxX + 1) * tw + border + 2.f;
        const float qMinY  = -(g.bmin.z + static_cast<float>(carveMaxY + 1) * tw + border) - 2.f;
        const float qMaxY  = -(g.bmin.z + static_cast<float>(carveMinY) * tw - border) + 2.f;
        const float qMinZ  = g.world ? g.world->mins[2] - worldBoxMargin : -1e30f;
        const float qMaxZ  = g.world ? g.world->maxs[2] + worldBoxMargin : 1e30f;
        BrushSet    filtered;
        filtered.brushes.swap(localCarveGeo.solids);
        filtered.planes.swap(localCarveGeo.planes);
        filtered.brushes.clear();
        filtered.planes.clear();
        for (const hull::NavBrush& b : c.carveSrc.set.brushes)
        {
            bool outside = false;
            for (int k = 0; k < b.count; ++k)
            {
                const glm::vec4& p = c.carveSrc.set.planes[static_cast<za::SizeT>(b.first + k)];
                const float minVal = (p.x > 0.f ? p.x * qMinX : p.x * qMaxX) + (p.y > 0.f ? p.y * qMinY : p.y * qMaxY) +
                                     (p.z > 0.f ? p.z * qMinZ : p.z * qMaxZ);
                if (minVal > p.w + 0.01f)
                {
                    outside = true;
                    break;
                }
            }
            if (outside)
            {
                continue;
            }
            hull::NavBrush nb = b;
            nb.first          = static_cast<int>(filtered.planes.size());
            for (int k = 0; k < b.count; ++k)
            {
                filtered.planes.pushBack(c.carveSrc.set.planes[static_cast<za::SizeT>(b.first + k)]);
            }
            filtered.brushes.pushBack(nb);
        }
        localCarveGeo.world = g.world;
        triangulate(filtered, localCarveGeo, s.slope, scratch.chunks);
        localCarveGeo.planes = ZA_MOVE(filtered.planes);
        localCarveGeo.solids = ZA_MOVE(filtered.brushes);
        localCarveGeo.bmin   = g.bmin; // (binned and built on the map's grid)
        localCarveGeo.bmax   = g.bmax;
        binTiles(localCarveGeo, grid, cfg, &slots, scratch.bins, scratch.brushBins);
        for (const ObstacleTile& t : c.obsTiles)
            slots[static_cast<za::SizeT>(t.y * c.tilesX + t.x)] = -1;
    }
    // A volley can dirty dozens of tiles. On large pools, starting them all at once can
    // stall the foreground for a frame. Carved batches have a landing allowance per tile.
    // Group their work without changing the order of the results or their landing frame.
    constexpr int carveLanes = 8;
    const auto    tiles      = c.obsTiles.size();
    const za::SizeT chunk = c.obsCarveTiles > 0 && jobs::workers() > carveLanes ? (tiles + carveLanes - 1) / carveLanes : 1;
    jobs::parallelFor(tileSite,
                      tiles,
                      chunk,
                      [&](za::SizeT begin, za::SizeT end)
    {
        for (za::SizeT i = begin; i < end; ++i)
        {
            ObstacleTile& t  = c.obsTiles[i];
            const auto    t1 = za::Clock::nowNanoseconds();
            const auto    ti = static_cast<za::SizeT>(t.y * c.tilesX + t.x);
            TileSrc       src{t.x, t.y, nullptr, nullptr};
            CarveTile     carve;
            if (t.carved)
            {
                carve = CarveTile{&localCarveGeo, &scratch.bins[i], &scratch.brushBins[i], &c.carveSrc.removed};
            }
            const TileMarks marks{t, c.obsMarks};
            const bool      any = !c.obsBins[ti].empty() || (t.carved && !scratch.bins[i].empty());
            t.result = any ? buildTile(g, c.obsBins[ti], c.obsBrushBins[ti], cfg, narrowRadius, t.x, t.y, src, &marks, t.carved ? &carve : nullptr)
                           : TileResult::empty;
            if (t.result == TileResult::built)
            {
                if (!tileData(src, c, s, c.originalLinks[ti], t.out))
                    t.result = TileResult::failed;
                rcFreePolyMesh(src.pmesh);
                rcFreePolyMeshDetail(src.dmesh);
            }
            t.ms = msSince(t1);
        }
    });
    c.obsJobMs = msSince(t0);
}

// The batch done: its tiles into the mesh (main thread).
void applyObstacleBatch(NavClass& c, int ci)
{
    const auto t0 = za::Clock::nowNanoseconds();
    ++c.gen; // (navshare: the tiles' polygons made again)
    ++c.tilesGen;
    for (ObstacleTile& t : c.obsTiles)
    {
        const int ti = t.y * c.tilesX + t.x;
        if (t.result == TileResult::failed)
        {
            ++navState.obs.retries;
            markDirty(c, ti);
            continue;
        }
        if (!t.out.data)
        {
            if (const dtTileRef old = c.mesh->getTileRefAt(t.x, t.y, 0))
                (void)c.mesh->removeTile(old, nullptr, nullptr);
            continue;
        }
        if (dtStatusFailed(c.mesh->addTile(t.out.data, t.out.size, replaceFlags, 0, nullptr)))
        {
            dtFree(t.out.data);
            ++navState.obs.retries;
            markDirty(c, ti);
        }
        t.out.data = nullptr;
    }
    afterTilesChanged(c, ci);
    const double   apply = msSince(t0);
    ObstacleStats& st    = navState.obs;
    ++st.batches;
    st.tiles += static_cast<int>(c.obsTiles.size());
    st.jobMs += c.obsJobMs;
    st.worstJobMs = za::max(st.worstJobMs, c.obsJobMs);
    st.applyMs += apply;
    st.worstApplyMs = za::max(st.worstApplyMs, apply);
    Con_DPrintf("nav: props: class r%.0f h%.0f: %d tiles rebuilt in %.1f ms on the pool, put in in %.2f ms\n",
                c.radius,
                c.height,
                static_cast<int>(c.obsTiles.size()),
                c.obsJobMs,
                apply);
    if (c.obsCarveTiles > 0)
    {
        CarveStats& cs    = navState.carve;
        double      sum   = 0.0;
        double      worst = 0.0;
        for (const ObstacleTile& t : c.obsTiles)
        {
            if (t.carveFlagged)
            {
                sum += t.ms;
                worst = za::max(worst, t.ms);
            }
        }
        ++cs.batches;
        cs.rebuilt += c.obsCarveTiles;
        cs.tileMs += sum;
        cs.worstTileMs  = za::max(cs.worstTileMs, worst);
        cs.worstSnapMs  = za::max(cs.worstSnapMs, c.obsCarveSnapMs);
        cs.worstApplyMs = za::max(cs.worstApplyMs, apply);
        Con_DPrintf("nav: carve: class r%.0f h%.0f: %d tiles rebuilt (%d in the batch), %.2f ms a tile (worst %.2f)\n",
                    c.radius,
                    c.height,
                    c.obsCarveTiles,
                    static_cast<int>(c.obsTiles.size()),
                    sum / static_cast<double>(c.obsCarveTiles),
                    worst);
        Con_DPrintf("nav: carve: the batch %.1f ms on the pool; main thread: snapshot %.2f ms, put in %.2f ms\n",
                    c.obsJobMs,
                    c.obsCarveSnapMs,
                    apply);
    }
    c.obsCarveTiles  = 0;
    c.obsCarveSnapMs = 0.0;
    c.obsTiles.clear();
}

// The class's changed tiles: those with no obstacle left get their data back, the others go to the pool together.
void startObstacleBatch(NavClass& c, int ci, double now)
{
    c.obsTiles.clear();
    if (!c.anyDirty) // (asked by every steer: the tiles only looked through when one was marked)
    {
        return;
    }
    c.anyDirty = false;
    c.obsMarks.clear();
    for (za::SizeT ti = 0; ti < c.dirty.size(); ++ti)
    {
        if (c.dirty[ti])
        {
            c.dirty[ti]      = 0;
            c.obsIndex[ti]   = static_cast<int>(c.obsTiles.size());
            ObstacleTile& t  = c.obsTiles.emplaceBack();
            t.x              = static_cast<int>(ti) % c.tilesX;
            t.y              = static_cast<int>(ti) / c.tilesX;
            t.carved         = c.carved[ti] != 0;
            t.carveFlagged   = c.carveDirty[ti] != 0;
            c.carveDirty[ti] = 0;
        }
    }

    // Visit each footprint once, in the same prop then brush order within each tile. Only copy marks
    // reaching this batch. The live props can move while the worker is reading the snapshot.
    const auto scatter = [&](const Obstacle& mark)
    {
        const auto index = c.obsMarks.size();
        obstacleTiles(c,
                      mark,
                      [&](int k)
        {
            const int slot = c.obsIndex[static_cast<za::SizeT>(k)];
            if (slot >= 0)
            {
                if (index == c.obsMarks.size())
                    c.obsMarks.pushBack(mark);
                c.obsTiles[static_cast<za::SizeT>(slot)].obstacles.pushBack(index);
            }
        });
    };
    for (const PropTrack& p : navState.props)
        if (p.marked)
            scatter(p.mark);
    for (const BrushObstacle& bo : navState.brushObs)
        scatter(bo.mark);

    bool      restored = false;
    za::SizeT kept     = 0;
    for (ObstacleTile& t : c.obsTiles)
    {
        const int  x = t.x, y = t.y;
        const auto ti  = static_cast<za::SizeT>(y * c.tilesX + x);
        c.obsIndex[ti] = -1;
        if (t.obstacles.empty() && !t.carved) // (a carved tile is never given its first data back: built again)
        {
            if (!c.original[ti].empty())
            {
                restored |= restoreTile(c, ti, navState.obs);
            }
            continue;
        }
        // The tile as it was (and its links) kept the first time an obstacle or a carve reaches it.
        if (c.original[ti].empty())
        {
            const dtMeshTile* tile = static_cast<const dtNavMesh*>(c.mesh)->getTileAt(x, y, 0);
            if (tile && tile->header)
            {
                c.original[ti].emplaceBackRange(tile->data, static_cast<za::SizeT>(tile->dataSize));
                c.originalLinks[ti].clear();
                linksOf(*tile, c.originalLinks[ti]);
            }
            else if (!t.carved)
            {
                continue; // (nothing walkable there)
            }
            else
            {
                c.originalLinks[ti].clear(); // (a carve may open one there)
            }
        }
        // originalLinks belongs to this class and is unchanged until the job joins.
        c.obsCarveTiles += t.carveFlagged ? 1 : 0;
        if (&c.obsTiles[kept] != &t)
            c.obsTiles[kept] = ZA_MOVE(t);
        ++kept;
    }
    c.obsTiles.resize(kept);
    if (restored)
    {
        afterTilesChanged(c, ci);
    }
    if (c.obsTiles.empty())
    {
        return;
    }
    // The carved world as of now for the batch's carved tiles (the snapshot taken once for all classes, copied).
    for (const ObstacleTile& t : c.obsTiles)
    {
        if (t.carved)
        {
            if (c.carveSrc.gen != navState.carveGen)
            {
                const auto t0 = za::Clock::nowNanoseconds();
                takeCarveSnap();
                c.carveSrc       = navState.carveSnap;
                c.obsCarveSnapMs = msSince(t0);
            }
            break;
        }
    }
    c.obsAt      = now + static_cast<double>(za::max(vr_nav_prop_batch.value, 0.f));
    c.obsPending = true;
    c.obsDue     = dueIn(batchFrames(c.obsBatches == 0, static_cast<int>(c.obsTiles.size()), c.obsCarveTiles));
    ++c.obsBatches;
    const auto i = static_cast<za::SizeT>(ci);
    c.obsJob     = jobs::async([i]() { runObstacleBatch(navState.classes[i]); });
}

// Each class's batch joined on its frame (landsNow), the next started when due (main thread; each steer, the debug
// view, navobstacles).
void pollObstacles(double now)
{
    for (za::SizeT i = 0; i < navState.classes.size(); ++i)
    {
        NavClass& c = navState.classes[i];
        if (!c.published || !c.mesh || c.failed) // (a class read from the disk: from its frame too)
        {
            continue;
        }
        const auto ci = static_cast<int>(i);
        if (!c.obsInit)
        {
            const auto tiles = static_cast<za::SizeT>(c.tilesX * c.tilesY);
            c.dirty.resize(tiles, 0);
            c.original.resize(tiles);
            c.originalLinks.resize(tiles);
            c.obsBins.resize(tiles);
            c.obsBrushBins.resize(tiles);
            c.binned.resize(tiles, 0);
            c.obsIndex.resize(tiles, -1);
            c.carved.resize(tiles, 0);
            c.carveDirty.resize(tiles, 0);
            c.obsInit                           = true;
            const za::Vector<glm::dvec3>& boxes = navState.carveBoxes; // (a carve made before its mesh came)
            for (za::SizeT k = 0; k + 1 < boxes.size(); k += 2)
            {
                boxTiles(c, glm::vec2{boxes[k]}, glm::vec2{boxes[k + 1]}, [&c](int ti) { flagCarveTile(c, ti); });
            }
            for (const PropTrack& p : navState.props)
            {
                if (p.marked)
                {
                    obstacleTiles(c, p.mark, [&c](int ti) { markDirty(c, ti); });
                }
            }
            for (const BrushObstacle& bo : navState.brushObs)
            {
                obstacleTiles(c, bo.mark, [&c](int ti) { markDirty(c, ti); });
            }
        }
        if (c.obsPending)
        {
            if (!landsNow(c.obsJob, c.obsDue, "its props' batch", c))
            {
                continue;
            }
            c.obsJob.get();
            c.obsPending = false;
            applyObstacleBatch(c, ci);
        }
        if (now >= c.obsAt)
        {
            startObstacleBatch(c, ci, now);
        }
    }
}

// What's left to do: props coming to rest that may block, tiles waiting for their batch, batches on the pool.
int obstaclesPending()
{
    int n = 0;
    for (const PropTrack& p : navState.props)
    {
        n += p.live && !p.marked && !p.small ? 1 : 0;
    }
    for (const NavClass& c : navState.classes)
    {
        n += c.obsPending ? 1 : 0;
        for (const unsigned char d : c.dirty)
        {
            n += d;
        }
    }
    return n;
}

// The movers' and the props' tick, and the props' batches (main thread).
void tickWorld()
{
    {
        const SvProfNamedScope prof("nav refreshMovers");
        refreshMovers();
    }
    {
        const SvProfNamedScope prof("nav refreshCarve");
        refreshCarve();
    }
    const SvProfNamedScope prof("nav pollObstacles");
    pollObstacles(sv.qcvm.time);
}

void setCosts()
{
    filter.setIncludeFlags(flagWalk);
    filter.setExcludeFlags(flagBlocked);
    filter.setAreaCost(areaGround, 1.f);
    filter.setAreaCost(areaNarrow, za::max(vr_nav_narrow_cost.value, 1.f));
    filter.setAreaCost(areaWater, za::max(vr_nav_water_cost.value, 1.f));
    filter.setAreaCost(areaSlime, za::max(vr_nav_slime_cost.value, 1.f));
    filter.setAreaCost(areaLava, za::max(vr_nav_lava_cost.value, 1.f));
    filter.setAreaCost(areaDrop, za::max(vr_nav_drop_cost.value, 0.1f));
    filter.setAreaCost(areaLift, za::max(vr_nav_lift_cost.value, 0.1f));
    filter.setAreaCost(areaTele, za::max(vr_nav_tele_cost.value, 0.001f));
    filter.setAreaCost(areaShaft, 1.f);
    filter.setAreaCost(areaShaftLive, za::max(vr_shaft_cost.value, 1.f));
    filterNoLinks = filter;
    filterNoLinks.setExcludeFlags(flagBlocked | flagDrop | flagLift | flagTele);
}

glm::vec3 feet(const edict_t* e)
{
    return {e->v.origin[0], e->v.origin[1], e->v.origin[2] + e->v.mins[2]};
}

// ---------------------------------------------------------------------------------------------------------------------
// Commands.

// vr_nav_hash: FNV-1a hashes of each class's navmesh (its tiles' bytes: polygons, their flags as the movers and props
// left them, links) and of the monsters' paths (each agent's polygons, corners and link under way), bit for bit:
// determinism tests (two runs of the same script print the same; from agent/mp).
void hash_f()
{
    if (!navState.ready)
    {
        Con_Printf("vr_nav_hash: no map\n");
        return;
    }
    za::U64 mesh  = diskcache::fnvStart;
    int     tiles = 0;
    for (const NavClass& c : navState.classes)
    {
        if (!c.published || !c.mesh)
        {
            continue;
        }
        const dtNavMesh& m = *c.mesh;
        for (int i = 0; i < m.getMaxTiles(); ++i)
        {
            const dtMeshTile* tile = m.getTile(i);
            if (!tile || !tile->header)
            {
                continue;
            }
            mesh = diskcache::fnv(mesh, &i, sizeof(i));
            mesh = diskcache::fnv(mesh, tile->data, static_cast<za::SizeT>(tile->dataSize));
            tiles++;
        }
    }
    za::U64 paths  = diskcache::fnvStart;
    int     agents = 0;
    for (int n = 1; n < navState.agents.end(); ++n)
    {
        const Agent* const found = navState.agents.find(n);
        if (!found || found->klass < 0)
        {
            continue;
        }
        const Agent& a    = *found;
        const int    goal = a.goal.number();
        agents++;
        // (scalars one by one: no struct padding hashed)
        const auto number = static_cast<za::SizeT>(n);
        paths             = diskcache::fnv(paths, &number, sizeof(number));
        paths             = diskcache::fnv(paths, &goal, sizeof(goal));
        paths             = diskcache::fnv(paths, a.path.data(), a.path.size() * sizeof(dtPolyRef));
        paths             = diskcache::fnv(paths, a.corners, sizeof(float) * 3 * static_cast<za::SizeT>(a.cornerCount));
        paths             = diskcache::fnv(paths, &a.next, sizeof(a.next));
        paths             = diskcache::fnv(paths, &a.link, sizeof(a.link));
        paths             = diskcache::fnv(paths, &a.phase, sizeof(a.phase));
    }
    Con_Printf("vr_nav_hash: %d classes, %d tiles, mesh %016llx; %d agents, paths %016llx (%d found)\n",
               static_cast<int>(navState.classes.size()),
               tiles,
               static_cast<unsigned long long>(mesh),
               agents,
               static_cast<unsigned long long>(paths),
               navState.paths);
}

void info_f()
{
    if (!navState.ready)
    {
        Con_Printf("nav: no map\n");
        return;
    }
    const Geometry& g = navState.geo;
    Con_Printf("nav: %d brushes (%d clip, %d of still brush entities), %d triangles, gathered in %.1f ms; %d movers\n",
               g.brushes,
               g.clipBrushes,
               g.entityBrushes,
               static_cast<int>(g.walkable.size()),
               g.ms,
               static_cast<int>(navState.movers.size()));
    {
        const glm::vec3 lo = fromRc(&g.bmin.x), hi = fromRc(&g.bmax.x); // (y swaps ends: Recast's z is Quake's -y)
        const Grid      grid = gridFor(g, settingsNow());
        Con_Printf("nav: bounds %.0f %.0f %.0f to %.0f %.0f %.0f; grid %d x %d tiles of %d voxels; %d brushes cut to the world's box\n",
                   za::min(lo.x, hi.x),
                   za::min(lo.y, hi.y),
                   za::min(lo.z, hi.z),
                   za::max(lo.x, hi.x),
                   za::max(lo.y, hi.y),
                   za::max(lo.z, hi.z),
                   grid.tilesX,
                   grid.tilesY,
                   grid.tile,
                   g.cutBrushes);
    }
    for (za::SizeT i = 0; i < navState.classes.size(); ++i)
    {
        const NavClass& c      = navState.classes[i];
        int             narrow = 0; // (the narrow band's polygons: vr_nav_narrow)
        // A worker still owns its output. Even diagnostics must wait for publication.
        if (!c.published)
        {
            Con_Printf("nav: class %d: radius %.0f height %.0f: building\n", static_cast<int>(i), c.radius, c.height);
            continue;
        }
        if (c.mesh)
        {
            const dtNavMesh& m = *c.mesh;
            for (int t = 0; t < m.getMaxTiles(); ++t)
            {
                const dtMeshTile* tile = m.getTile(t);
                for (int p = 0; tile && tile->header && p < tile->header->polyCount; ++p)
                {
                    narrow += tile->polys[p].getArea() == areaNarrow ? 1 : 0;
                }
            }
        }
        Con_Printf(
            "nav: class %d: radius %.0f height %.0f: %s, %d tiles, %d polygons (%d narrow), %d drop, %d lift and %d teleporter "
            "links, %.1f KB, %s in %.1f ms (joined in %.1f ms), %d blocked\n",
            static_cast<int>(i),
            c.radius,
            c.height,
            c.failed ? "FAILED" : "ready",
            c.tiles,
            c.polys,
            narrow,
            c.drops,
            c.lifts,
            c.teles,
            static_cast<double>(c.bytes) / 1024.0,
            c.fromDisk ? "read" : "built",
            c.ms,
            c.joinMs,
            static_cast<int>(c.blocked.size()));
        // The polygons reachable from the first player's feet by the mesh's links (walks, drops, rides): a mesh that
        // misses an area shows it here (old vrstart: none of the island).
        const edict_t* pl = progs::placementPlayer(Cmd_LocalSeat());
        if (pl && c.query)
        {
            const glm::vec3 feet = toRc(glm::vec3{pl->v.origin[0], pl->v.origin[1], pl->v.origin[2] + pl->v.mins[2]});
            const float     ext[3]{32.f, 64.f, 32.f};
            dtQueryFilter   all;
            dtPolyRef       start = 0;
            float           near[3];
            int             reached = 0;
            if (dtStatusSucceed(c.query->findNearestPoly(&feet.x, ext, &all, &start, near)) && start)
            {
                const dtNavMesh& m = *c.mesh;
                za::Vector<int>  firstOf; // (each tile's first polygon in `seen`)
                firstOf.resize(static_cast<za::SizeT>(m.getMaxTiles()) + 1, 0);
                for (int t = 0; t < m.getMaxTiles(); ++t)
                {
                    const dtMeshTile* tile                 = m.getTile(t);
                    firstOf[static_cast<za::SizeT>(t) + 1] = firstOf[static_cast<za::SizeT>(t)] +
                                                             (tile && tile->header ? tile->header->polyCount : 0);
                }
                za::Vector<unsigned char> seen;
                seen.resize(static_cast<za::SizeT>(firstOf[firstOf.size() - 1]), 0);
                const auto slot = [&](dtPolyRef ref) -> unsigned char&
                { return seen[static_cast<za::SizeT>(firstOf[m.decodePolyIdTile(ref)]) + m.decodePolyIdPoly(ref)]; };
                za::Vector<dtPolyRef> open;
                open.pushBack(start);
                slot(start) = 1;
                while (!open.empty())
                {
                    const dtPolyRef ref = open.back();
                    open.popBack();
                    ++reached;
                    const dtMeshTile* tile = nullptr;
                    const dtPoly*     poly = nullptr;
                    m.getTileAndPolyByRefUnsafe(ref, &tile, &poly);
                    for (unsigned l = poly->firstLink; l != DT_NULL_LINK; l = tile->links[l].next)
                    {
                        const dtPolyRef to = tile->links[l].ref;
                        if (to && !slot(to))
                        {
                            slot(to) = 1;
                            open.pushBack(to);
                        }
                    }
                }
            }
            Con_Printf("nav: class %d: %d of %d polygons reachable from you\n", static_cast<int>(i), reached, c.polys);
        }
    }
    // The walkers now on the map by class (a class's first one named), and any without a class (none expected).
    za::Vector<int>         counts;
    za::Vector<const char*> names;
    counts.resize(navState.classes.size() + 1, 0);
    names.resize(navState.classes.size() + 1, "");
    {
        const progs::ServerVm vm;
        progs::forEachEdict(1,
                            [&](edict_t* e)
        {
            if (walker(e) && e->v.health > 0.f)
            {
                const int       k    = classFor(e, false);
                const za::SizeT slot = k < 0 ? navState.classes.size() : static_cast<za::SizeT>(k);
                names[slot] = counts[slot]++ == 0 && e->v.classname ? PR_GetString(e->v.classname) : names[slot];
            }
        });
    }
    for (za::SizeT i = 0; i < counts.size(); ++i)
    {
        if (counts[i] > 0)
        {
            Con_Printf("nav: %d walkers of class %s (%s...)\n",
                       counts[i],
                       i < navState.classes.size() ? va("%d", static_cast<int>(i)) : "NONE",
                       names[i]);
        }
    }
    Con_Printf(
        "nav: %d steers, %d paths found, %d left to Quake's chase; %d drops and %d rides taken, %d links given up; %d rides "
        "on the map\n",
        navState.steers,
        navState.paths,
        navState.fallbacks,
        navState.drops,
        navState.rides,
        navState.linkFails,
        static_cast<int>(g.rides.size()));
    int marked = 0;
    for (const PropTrack& p : navState.props)
    {
        marked += p.marked ? 1 : 0;
    }
    const ObstacleStats& st = navState.obs;
    Con_Printf(
        "nav: props: %d blocking now (%d marked, %d unmarked); %d batches, %d tiles rebuilt, %d restored, %d retries; pool %.1f ms "
        "(worst batch %.1f), main thread %.2f ms (worst %.2f); %d pending\n",
        marked,
        st.marks,
        st.unmarks,
        st.batches,
        st.tiles,
        st.restored,
        st.retries,
        st.jobMs,
        st.worstJobMs,
        st.applyMs,
        st.worstApplyMs,
        obstaclesPending());
    const CarveStats& cs = navState.carve;
    Con_Printf(
        "nav: carve: %d boxes met, %d tiles flagged, %d rebuilt in %d batches; pool %.2f ms a tile (worst %.2f); "
        "main thread: snapshot worst %.2f ms, put in worst %.2f ms, %d world pieces noted in %.2f ms\n",
        cs.boxes,
        cs.touched,
        cs.rebuilt,
        cs.batches,
        cs.rebuilt > 0 ? cs.tileMs / cs.rebuilt : 0.0,
        cs.worstTileMs,
        cs.worstSnapMs,
        cs.worstApplyMs,
        cs.notes,
        cs.noteMs);
    Con_Printf(
        "nav: jobs: server frame %llu; %d went in late, %d deadlines waited for (%.2f ms in all, worst %.2f): landing frames "
        "%.0f (props' batches; a class's first %.0f), %.0f (builds: %d triangles)\n",
        static_cast<unsigned long long>(jobClock.frame),
        jobClock.late,
        jobClock.waits,
        jobClock.waitMs,
        jobClock.worstWaitMs,
        static_cast<double>(batchFrames(false, 0, 0)),
        static_cast<double>(batchFrames(true, 0, 0)),
        static_cast<double>(buildFrames(navState.geo)),
        static_cast<int>(navState.geo.walkable.size()));
}

// Builtin navobstacles (vr_nav.hpp).
float obstacleInfo(int what)
{
    if (!sv.active || !navState.ready)
    {
        return 0.f;
    }
    tickWorld();
    if (what == 0)
    {
        return static_cast<float>(obstaclesPending());
    }
    if (what == 1)
    {
        int marked = 0;
        for (const PropTrack& p : navState.props)
        {
            marked += p.marked ? 1 : 0;
        }
        return static_cast<float>(marked);
    }
    const ObstacleStats& st = navState.obs;
    const CarveStats&    cs = navState.carve;
    return what == 2    ? static_cast<float>(st.batches)
           : what == 3  ? static_cast<float>(st.tiles + st.restored)
           : what == 4  ? static_cast<float>(st.jobMs)
           : what == 5  ? static_cast<float>(st.worstJobMs)
           : what == 6  ? static_cast<float>(st.worstApplyMs)
           : what == 7  ? static_cast<float>(cs.boxes)
           : what == 8  ? static_cast<float>(cs.touched)
           : what == 9  ? static_cast<float>(cs.rebuilt)
           : what == 10 ? static_cast<float>(cs.batches)
           : what == 11 ? static_cast<float>(cs.rebuilt > 0 ? cs.tileMs / cs.rebuilt : 0.0)
           : what == 12 ? static_cast<float>(cs.worstTileMs)
           : what == 13 ? static_cast<float>(cs.worstSnapMs)
           : what == 14 ? static_cast<float>(cs.worstApplyMs)
           : what == 15 ? static_cast<float>(cs.entityRemoved)
                        : 0.f;
}

#ifndef QVR_NO_TESTS
// Sweep a synthetic platform across the entire published mesh. Compare the streamed
// query to the independent tile inventory, including distinct floors at the same XY.
void largeMoverTest_f()
{
    NavClass* c = readyClass(0);
    if (!c || !c->mesh)
    {
        testkit::verdict("nav mover", 0, 1);
        return;
    }
    const dtNavMesh&      mesh = *c->mesh;
    za::Vector<dtPolyRef> expected, found;
    glm::vec3             lo{1e30f}, hi{-1e30f};
    for (int i = 0; i < mesh.getMaxTiles(); ++i)
    {
        const auto* tile = mesh.getTile(i);
        if (!tile->header)
            continue;
        lo              = glm::min(lo, geom::vec(tile->header->bmin));
        hi              = glm::max(hi, geom::vec(tile->header->bmax));
        const auto base = mesh.getPolyRefBase(tile);
        for (int j = 0; j < tile->header->polyCount; ++j)
        {
            const auto& p = tile->polys[j];
            if (p.getType() == DT_POLYTYPE_GROUND && p.flags)
                expected.pushBack(base | static_cast<dtPolyRef>(j));
        }
    }
    if (expected.size() <= 128)
    {
        Con_Printf("nav mover: needs a class with more than 128 polygons\n");
        testkit::verdict("nav mover", 0, 1);
        return;
    }
    const glm::vec3     mid = (lo + hi) * 0.5f, ext = (hi - lo) * 0.5f + 1.f;
    const dtQueryFilter all;
    dtPolyRef           bounded[128];
    int                 count     = 0;
    const dtStatus      status    = c->query->queryPolygons(&mid.x, &ext.x, &all, bounded, &count, 128);
    const bool          truncated = count == 128 && dtStatusDetail(status, DT_BUFFER_TOO_SMALL);
    visitMoverPolys(*c, &mid.x, &ext.x, all, [&](const dtMeshTile*, const dtPoly*, dtPolyRef ref) {
        found.pushBack(ref);
    });
    bool complete = expected.size() == found.size();
    if (complete)
    {
        za::quickSort(expected.data(), expected.data() + expected.size());
        za::quickSort(found.data(), found.data() + found.size());
        for (za::SizeT i = 0; i < found.size(); ++i)
            complete = complete && expected[i] == found[i];
    }
    Con_Printf("nav mover: bounded %d, streamed %d of %d polygons\n",
               count,
               static_cast<int>(found.size()),
               static_cast<int>(expected.size()));
    const int passed = truncated + complete;
    testkit::verdict("nav mover", passed, 2 - passed);
}

// Use a private mesh with a single slot. The live class, allocator and navigation deadlines
// never change. Reservations and failed inserts must leave the existing polygon usable.
void tileRetryTest_f()
{
    bool allocation = false, insertion = false, retry = false;
    for (const NavClass& live : navState.classes)
    {
        if (!live.published || !live.mesh || live.failed)
            continue;
        const dtNavMesh&  mesh   = *live.mesh;
        const dtMeshTile* sample = nullptr;
        for (int i = 0; i < mesh.getMaxTiles(); ++i)
        {
            const dtMeshTile* t = mesh.getTile(i);
            if (t->header && t->header->polyCount && t->header->layer == 0)
            {
                sample = t;
                break;
            }
        }
        if (!sample)
            continue;

        dtNavMesh local;
        auto      params = *mesh.getParams();
        params.maxTiles  = 1;
        if (dtStatusFailed(local.init(&params)))
            break;
        NavClass c;
        c.mesh = &local;
        c.dirty.resize(1, 0);
        c.original.resize(1);
        auto&         bytes = c.original[0];
        const auto    copy  = [&] { bytes.emplaceBackRange(sample->data, static_cast<za::SizeT>(sample->dataSize)); };
        ObstacleStats stats{};
        copy();
        if (!restoreTile(c, 0, stats))
            break;
        const auto      current  = [&] { return local.getTileRefAt(sample->header->x, sample->header->y, 0); };
        const dtTileRef old      = current();
        const auto      retained = [&]
        { return c.anyDirty && c.dirty[0] && !bytes.empty() && current() == old && local.isValidPolyRef(old); };
        copy();
        allocation = !restoreTile(c, 0, stats, [](za::SizeT, dtAllocHint) -> void* { return nullptr; }) &&
                     stats.retries == 1 && retained();
        c.anyDirty = false;
        c.dirty[0] = 0;
        bytes[0] ^= 1; // Detour rejects this replacement at its header check.
        insertion = !restoreTile(c, 0, stats) && stats.retries == 2 && retained();
        bytes[0] ^= 1;
        c.anyDirty = false;
        c.dirty[0] = 0;
        retry      = restoreTile(c, 0, stats) && stats.restored == 2 && !c.anyDirty && bytes.empty() &&
                     !local.isValidPolyRef(old) && local.isValidPolyRef(current());
        break;
    }
    const int passed = allocation + insertion + retry;
    Con_Printf("nav tileretry: allocation=%d insertion=%d retry=%d\n", allocation, insertion, retry);
    testkit::verdict("nav tileretry", passed, 3 - passed);
}
#endif

// vr_nav_cliptest: no navmesh polygon stands inside a clip brush (it would be a path through it). Ends on its verdict.
void cliptest_f()
{
    BrushSet set;
    if (!navState.ready || !hull::navSolids(0, true, set.planes, set.brushes))
    {
        Con_Printf("nav cliptest: no map\n");
        testkit::verdict("nav cliptest", 0, 1);
        return;
    }
    int clips = 0, inside = 0, polysChecked = 0;
    for (za::SizeT ci = 0; ci < navState.classes.size(); ++ci)
    {
        NavClass* c = readyClass(static_cast<int>(ci));
        if (!c)
        {
            continue;
        }
        for (int t = 0; t < c->mesh->getMaxTiles(); ++t)
        {
            const dtMeshTile* tile = static_cast<const dtNavMesh*>(c->mesh)->getTile(t);
            if (!tile || !tile->header)
            {
                continue;
            }
            for (int p = 0; p < tile->header->polyCount; ++p)
            {
                const dtPoly& poly = tile->polys[p];
                glm::vec3     mid{0.f};
                for (int k = 0; k < poly.vertCount; ++k)
                {
                    mid += fromRc(&tile->verts[poly.verts[k] * 3]);
                }
                mid /= static_cast<float>(za::max<int>(poly.vertCount, 1));
                mid.z += 1.f;
                ++polysChecked;
                for (const hull::NavBrush& b : set.brushes)
                {
                    if (!b.clip)
                    {
                        continue;
                    }
                    bool in = true;
                    for (int k = 0; k < b.count && in; ++k)
                    {
                        const glm::vec4& pl = set.planes[static_cast<za::SizeT>(b.first + k)];
                        in                  = glm::dot(glm::vec3{pl}, mid) < pl.w - 0.5f;
                    }
                    if (in && inside < 8)
                    {
                        Con_Printf("nav cliptest: class %d polygon at %.0f %.0f %.0f inside clip brush %d\n",
                                   static_cast<int>(ci),
                                   mid.x,
                                   mid.y,
                                   mid.z,
                                   static_cast<int>(&b - set.brushes.data()));
                    }
                    inside += in ? 1 : 0;
                }
            }
        }
    }
    for (const hull::NavBrush& b : set.brushes)
    {
        clips += b.clip ? 1 : 0;
    }
    Con_Printf("nav cliptest: %d clip brushes, %d polygons checked, %d inside one\n", clips, polysChecked, inside);
    if (polysChecked == 0)
    {
        Con_Printf("nav cliptest: no class ready (%d classes): a walker on the map, its build landed (vr_nav_async 0: at once)\n",
                   static_cast<int>(navState.classes.size()));
    }
    const bool pass = inside == 0 && polysChecked > 0;
    testkit::verdict("nav cliptest", pass ? 1 : 0, pass ? 0 : 1);
}

// vr_nav_toptest: each polygon over a clip brush's or a brush entity's top (where Quake's box, traced down, stops
// higher than a point does, or on a brush entity) stands within the climb of where the box stands. Ends on its verdict.
void toptest_f()
{
    if (!navState.ready)
    {
        Con_Printf("nav toptest: no map\n");
        testkit::verdict("nav toptest", 0, 1);
        return;
    }
    const progs::ServerVm vm;
    int                   tops = 0, off = 0, polysChecked = 0;
    float                 worst = 0.f;
    vec3_t                boxMins{-16.f, -16.f, -24.f}, boxMaxs{16.f, 16.f, 32.f}, zero{0.f, 0.f, 0.f};
    for (za::SizeT ci = 0; ci < navState.classes.size(); ++ci)
    {
        NavClass* c = readyClass(static_cast<int>(ci));
        if (!c)
        {
            continue;
        }
        for (int t = 0; t < c->mesh->getMaxTiles(); ++t)
        {
            const dtMeshTile* tile = static_cast<const dtNavMesh*>(c->mesh)->getTile(t);
            if (!tile || !tile->header)
            {
                continue;
            }
            const dtPolyRef base = c->mesh->getPolyRefBase(tile);
            for (int p = 0; p < tile->header->polyCount; ++p)
            {
                const dtPoly& poly = tile->polys[p];
                if (poly.getType() != DT_POLYTYPE_GROUND)
                {
                    continue;
                }
                float mid[3]{0.f, 0.f, 0.f};
                for (int k = 0; k < poly.vertCount; ++k)
                {
                    dtVadd(mid, mid, &tile->verts[poly.verts[k] * 3]);
                }
                dtVscale(mid, mid, 1.f / static_cast<float>(za::max<int>(poly.vertCount, 1)));
                float h = mid[1];
                (void)c->query->getPolyHeight(base | static_cast<dtPolyRef>(p), mid, &h);
                mid[1]            = h;
                const glm::vec3 q = fromRc(mid);
                ++polysChecked;
                vec3_t        from{q.x, q.y, q.z + 40.f}, to{q.x, q.y, q.z - 64.f}, pfrom{q.x, q.y, q.z + 16.f};
                const trace_t box = SV_Move(from, boxMins, boxMaxs, to, MOVE_NOMONSTERS, sv.qcvm.edicts);
                const trace_t pt  = SV_Move(pfrom, zero, zero, to, MOVE_NOMONSTERS, sv.qcvm.edicts);
                if (box.startsolid || box.allsolid || box.fraction >= 1.f)
                {
                    continue;
                }
                const float boxFloor   = box.endpos[2] + boxMins[2];
                const float pointFloor = pt.fraction < 1.f && !pt.startsolid ? pt.endpos[2] : -1e30f;
                const bool  entityTop  = box.ent && box.ent != sv.qcvm.edicts;
                if (!entityTop && pointFloor > boxFloor - 4.f)
                {
                    continue; // (the world's own floor: not a clip brush's top)
                }
                ++tops;
                const float d = za::abs(q.z - boxFloor);
                worst         = za::max(worst, d);
                if (d > vr_nav_climb.value)
                {
                    if (off < 8)
                    {
                        Con_Printf("nav toptest: class %d polygon at %.0f %.0f %.0f, %s top at %.0f (%+.0f)\n",
                                   static_cast<int>(ci),
                                   q.x,
                                   q.y,
                                   q.z,
                                   entityTop ? "an entity's" : "a clip brush's",
                                   boxFloor,
                                   q.z - boxFloor);
                    }
                    ++off;
                }
            }
        }
    }
    // The input itself: each clip brush's top (its most upward face at its middle) against where Quake's box stands there.
    int             clipTops = 0, clipOff = 0;
    const Geometry& g = navState.geo;
    for (za::SizeT bi = 0; bi < g.solids.size(); ++bi)
    {
        const hull::NavBrush& b   = g.solids[bi];
        const glm::vec4&      box = g.boxes[bi];
        if (!b.clip || box.x > box.z)
        {
            continue;
        }
        const float x = (box.x + box.z) * 0.5f, y = (box.y + box.w) * 0.5f;
        float       top = -1e30f, bestZ = 0.f;
        for (int k = 0; k < b.count; ++k)
        {
            const glm::vec4& pl = g.planes[static_cast<za::SizeT>(b.first + k)];
            if (pl.z > bestZ)
            {
                bestZ = pl.z;
                top   = (pl.w - pl.x * x - pl.y * y) / pl.z;
            }
        }
        if (bestZ < 0.7f)
        {
            continue;
        }
        vec3_t        from{x, y, top + 40.f}, to{x, y, top - 80.f};
        const trace_t tr = SV_Move(from, boxMins, boxMaxs, to, MOVE_NOMONSTERS, sv.qcvm.edicts);
        if (tr.startsolid || tr.allsolid || tr.fraction >= 1.f)
        {
            continue;
        }
        ++clipTops;
        const float d = top - (tr.endpos[2] + boxMins[2]);
        if (za::abs(d) >
            20.f) // (the centre space's 28 or 56; a narrow brush's box can stand a little higher on what is beside it)
        {
            if (clipOff < 8)
            {
                Con_Printf("nav toptest: clip brush %d at %.0f %.0f: top %.0f in the input, Quake's box stands at %.0f (%+.0f)\n",
                           static_cast<int>(bi),
                           x,
                           y,
                           top,
                           tr.endpos[2] + boxMins[2],
                           d);
            }
            ++clipOff;
        }
    }
    Con_Printf("nav toptest: %d clip brush tops in the open, %d off by more than 20 units\n", clipTops, clipOff);
    off += clipOff; // (none expected since the clip tops' fix)
    Con_Printf("nav toptest: %d polygons checked, %d on clip or entity tops, %d off by more than the climb (worst %.1f)\n",
               polysChecked,
               tops,
               off,
               static_cast<double>(worst));
    if (polysChecked == 0)
    {
        Con_Printf("nav toptest: no class ready (%d classes): a walker on the map, its build landed (vr_nav_async 0: at once)\n",
                   static_cast<int>(navState.classes.size()));
    }
    const bool pass = off == 0 && polysChecked > 0;
    testkit::verdict("nav toptest", pass ? 1 : 0, pass ? 0 : 1);
}

// vr_nav_links [class]: a class's links (its drops and rides), where they start and end.
void links_f()
{
    const progs::ServerVm vm; // (the triggers' targetnames)
    NavClass*             c = navState.ready ? readyClass(Cmd_Argc() > 1 ? atoi(Cmd_Argv(1)) : 0) : nullptr;
    if (!c || !c->mesh)
    {
        Con_Printf("nav links: no such class\n");
        return;
    }
    for (za::SizeT i = 0; i < navState.geo.rides.size(); ++i)
    {
        const Ride& r = navState.geo.rides[i];
        Con_Printf("nav ride %d: edict %d, %s, from %.0f %.0f %.0f to %.0f %.0f %.0f, bounds %.0f %.0f %.0f .. %.0f %.0f %.0f\n",
                   static_cast<int>(i) + 1,
                   r.mover,
                   r.both ? "both ways" : "one way",
                   r.a.x,
                   r.a.y,
                   r.a.z,
                   r.b.x,
                   r.b.y,
                   r.b.z,
                   r.mins.x,
                   r.mins.y,
                   r.mins.z,
                   r.maxs.x,
                   r.maxs.y,
                   r.maxs.z);
    }
    for (za::SizeT i = 0; i < navState.geo.gates.size(); ++i)
    {
        const Gate&                  t    = navState.geo.gates[i];
        const edict_t*               trig = progs::edictAt(t.trigger);
        float                        in[3], out[3];
        static constexpr const char* whys[] = {"linked",
                                               "no mesh at the trigger",
                                               "the box can't reach into it or doesn't fit it",
                                               "no mesh at the destination"};
        const int                    why    = teleEnds(settingsNow(), *c, *c->query, t, in, out);
        const glm::vec3              iq     = why == 0 || why == 2 ? fromRc(in) : glm::vec3{0.f};
        Con_Printf("nav teleporter %d: edict %d, %s, trigger %.0f %.0f %.0f .. %.0f %.0f %.0f to %.0f %.0f %.0f: %s (entry %.0f %.0f %.0f)\n",
                   static_cast<int>(i) + 1,
                   t.trigger,
                   trig && portals::teleporterOpen(trig) ? "open" : "shut",
                   t.lo.x,
                   t.lo.y,
                   t.lo.z,
                   t.hi.x,
                   t.hi.y,
                   t.hi.z,
                   t.dest.x,
                   t.dest.y,
                   t.dest.z,
                   whys[why],
                   iq.x,
                   iq.y,
                   iq.z);
    }
    const dtNavMesh* mesh = c->mesh;
    for (int t = 0; t < mesh->getMaxTiles(); ++t)
    {
        const dtMeshTile* tile = mesh->getTile(t);
        for (int k = 0; tile && tile->header && k < tile->header->offMeshConCount; ++k)
        {
            const dtOffMeshConnection& con = tile->offMeshCons[k];
            const glm::vec3            a = fromRc(&con.pos[0]), b = fromRc(&con.pos[3]);
            Con_Printf("nav link: %s %.0f %.0f %.0f -> %.0f %.0f %.0f\n",
                       tile->polys[con.poly].getArea() == areaDrop   ? "drop"
                       : tile->polys[con.poly].getArea() == areaTele ? va("teleporter %u", con.userId)
                                                                     : va("ride %u", con.userId),
                       a.x,
                       a.y,
                       a.z,
                       b.x,
                       b.y,
                       b.z);
        }
    }
}

// vr_nav_reachtest <name> <distance> <seconds> [drop|ride|tele|notele]: a test's end: passes when a walker comes within
// the distance of the player (and, with drop, ride or tele, after a link of that kind was taken to its end), fails
// after the seconds (game time). notele: passes when the seconds are up and no walker began a teleporter link, fails as
// one does. Prints its verdict line.
struct ReachTest
{
    za::String name;
    float      distance = 0.f;
    double     since = 0.0, until = 0.0;
    int        need = 0; // 1 a drop, 2 a ride
    za::String only;     // a classname: only that monster counts (the map's own are about too)
    bool       armed       = false;
    bool       wakePending = false; // a named monster not yet through its start-up (walkmonster_start_go) still to wake
};
ReachTest reachTest;
bool      teleTestNotes = false; // vr_nav_teletest under way: its walker's link steps printed as the reach test's are

// The named monsters woken onto the player (FoundTarget), seen or not: the scene's foe may start out of his sight. One
// not yet through its start-up (no FL_MONSTER: a scenario places it the same frame) is left for a later frame: waking
// it at once replaces its start-up think (no drop to the floor, no takedamage, no FL_MONSTER).
void wakeNamed()
{
    const progs::ServerVm vm;
    edict_t*              p     = progs::playerBySlot(0);
    const func_t          found = progs::findFunction("FoundTarget");
    if (!p || !found || !reachTest.wakePending)
    {
        reachTest.wakePending = false;
        return;
    }
    bool      waiting = false;
    const int oldSelf = pr_global_struct->self;
    progs::forEachEdict(1,
                        [&](edict_t* e)
    {
        if (e->v.health > 0.f && e->v.classname && !ZA_STRCMP(PR_GetString(e->v.classname), reachTest.only.cStr()) &&
            e->v.enemy != EDICT_TO_PROG(p))
        {
            if (!(static_cast<int>(e->v.flags) & FL_MONSTER) && sv.qcvm.time < reachTest.since + 2.0)
            {
                waiting = true;
                return;
            }
            e->v.enemy             = EDICT_TO_PROG(p);
            pr_global_struct->self = EDICT_TO_PROG(e);
            pr_global_struct->time = sv.qcvm.time;
            PR_ExecuteProgram(found);
        }
    });
    pr_global_struct->self = oldSelf;
    reachTest.wakePending  = waiting;
}

void reachtest_f()
{
    if (Cmd_Argc() < 4 || !sv.active)
    {
        Con_Printf("vr_nav_reachtest <name> <distance> <seconds> [drop|ride|tele|notele|any] [classname]\n");
        return;
    }
    reachTest.name     = Cmd_Argv(1);
    reachTest.distance = static_cast<float>(atof(Cmd_Argv(2)));
    reachTest.since    = sv.qcvm.time;
    reachTest.until    = sv.qcvm.time + atof(Cmd_Argv(3));
    const char* kind   = Cmd_Argc() > 4 ? Cmd_Argv(4) : "";
    reachTest.need     = !ZA_STRCMP(kind, "drop")     ? 1
                         : !ZA_STRCMP(kind, "ride")   ? 2
                         : !ZA_STRCMP(kind, "tele")   ? 3
                         : !ZA_STRCMP(kind, "notele") ? 4
                                                      : 0;
    reachTest.only     = Cmd_Argc() > 5 ? Cmd_Argv(5) : "";
    reachTest.armed    = true;
    navState.drops = navState.rides = navState.linkFails = navState.teles = navState.telesBegun = 0;
    reachTest.wakePending = reachTest.only[0] != '\0';
    wakeNamed(); // (those already started now, the rest as each finishes its start-up)
}

// (Each steer, the walker's; each server frame, none: its time-out, as a walker standing and shooting doesn't steer.)
void reachCheck(const edict_t* ent)
{
    if (!reachTest.armed)
    {
        return;
    }
    if (reachTest.wakePending && !ent)
    {
        wakeNamed();
    }
    const edict_t* p        = progs::playerBySlot(0);
    const bool     timedOut = sv.qcvm.time > reachTest.until;
    const char*    only     = reachTest.only.cStr();
    const bool     counts = ent && (!only[0] || (ent->v.classname && !ZA_STRCMP(only, PR_GetString(ent->v.classname))));
    const glm::vec3 at    = ent ? geom::vec(ent->v.origin) : glm::vec3{0.f};
    const char*     outcome = nullptr;
    bool            pass    = false;
    if (reachTest.need == 4) // notele: no teleporter link begun till the time is up
    {
        pass    = navState.telesBegun == 0;
        outcome = !pass ? "went for a teleporter" : timedOut ? "kept off the teleporters" : nullptr;
    }
    else
    {
        const bool linkDone = reachTest.need == 0 || (reachTest.need == 1   ? navState.drops > 0
                                                      : reachTest.need == 2 ? navState.rides > 0
                                                                            : navState.teles > 0);
        const bool near     = counts && p && glm::length(geom::vec(p->v.origin) - at) < reachTest.distance;
        pass                = near && linkDone;
        outcome             = pass ? "reached" : timedOut ? "timed out" : nullptr;
    }
    if (!outcome)
    {
        return;
    }
    reachTest.armed = false;
    Con_Printf(
        "%s: %s after %.1f s; %d drops, %d rides and %d teleporters taken (%d begun), %d links given up (it at %.0f %.0f %.0f, "
        "the player at %.0f %.0f %.0f)\n",
        reachTest.name.cStr(),
        outcome,
        sv.qcvm.time - reachTest.since,
        navState.drops,
        navState.rides,
        navState.teles,
        navState.telesBegun,
        navState.linkFails,
        at.x,
        at.y,
        at.z,
        p ? p->v.origin[0] : 0.f,
        p ? p->v.origin[1] : 0.f,
        p ? p->v.origin[2] : 0.f);
    testkit::verdict(reachTest.name.cStr(), pass ? 1 : 0, pass ? 0 : 1);
}

void rebuild_f()
{
    afterLoad();
}

// vr_nav_settle (a test script's wait: vr_waitprint on "nav: settled"): armed, each server frame after it looks at
// every class (its build taken in on its frame) and the props' and carve's batches, and prints "nav: settled" once
// every class's mesh is up and nothing is left to rebuild.
bool settleArmed = false; // seat-shared: the server's navmesh (one server)

void settle_f()
{
    settleArmed = true;
}

void settleTick()
{
    if (!settleArmed)
    {
        return;
    }
    for (za::SizeT i = 0; i < navState.classes.size(); ++i)
    {
        if (!navState.classes[i].failed && !readyClass(static_cast<int>(i)))
        {
            return;
        }
    }
    tickWorld();
    if (obstaclesPending() == 0)
    {
        settleArmed = false;
        Con_Printf("nav: settled (%d classes; carve: %d tiles flagged, %d rebuilt)\n",
                   static_cast<int>(navState.classes.size()),
                   navState.carve.touched,
                   navState.carve.rebuilt);
    }
}

} // namespace

// ---------------------------------------------------------------------------------------------------------------------

void crowdtest_f(); // (below, by the steering)
void teletest_f();  // (below, by the steering)

void init()
{
    navshaft::testInit();
    Cmd_AddCommand("vr_nav_info", info_f);
    Cmd_AddCommand("vr_nav_hash", hash_f);
    Cmd_AddCommand("vr_nav_pathbench", pathbench_f);
    Cmd_AddCommand("vr_nav_sharestats", sharestats_f);
#ifndef QVR_NO_TESTS
    Cmd_AddCommand("vr_nav_tileretry_test", tileRetryTest_f);
    Cmd_AddCommand("vr_nav_movertest", largeMoverTest_f);
#endif
    Cmd_AddCommand("vr_nav_cliptest", cliptest_f);
    Cmd_AddCommand("vr_nav_toptest", toptest_f);
    Cmd_AddCommand("vr_nav_links", links_f);
    Cmd_AddCommand("vr_nav_reachtest", reachtest_f);
    Cmd_AddCommand("vr_nav_crowdtest", crowdtest_f);
    Cmd_AddCommand("vr_nav_teletest", teletest_f);
    Cmd_AddCommand("vr_nav_rebuild", rebuild_f);
    Cmd_AddCommand("vr_nav_settle", settle_f);
}

// A runtime brush as a navmesh obstacle (M3; DEFORMATION.md; vr_nav.hpp): made when the brush is made or changed, gone
// when it is removed. Its mark's tiles are flagged -- the class's next batch rebuilds them, or gives them back as they
// were when no obstacle reaches them -- so a carve's hole opens the mesh and a chunk put back closes it. The mesh never
// holds the brush itself (its model is not the world's): the obstacle's cut is the whole of it.
void addBrushObstacle(const brushes::Brush& b, const glm::vec3* lo, const glm::vec3* hi)
{
    if (b.id <= 0)
    {
        return;
    }
    // (The carved world's pieces, vr_geomod.cpp, are the world's own geometry, not obstacles on top of it: the tiles
    // they reach are built again from the carved world, geomodnav.)
    if (geomod::isWorldPiece(b.group))
    {
        notePiece(b.id, &b, lo, hi);
        return;
    }
    Obstacle o;
    if (!obstacleOfBrush(b, o))
    {
        return; // (no usable footprint)
    }
    for (za::SizeT i = 0; i < navState.brushObs.size(); ++i) // (a change: the mark it replaces' tiles dirty too)
    {
        if (navState.brushObs[i].id == b.id)
        {
            dirtyFor(navState.brushObs[i].mark);
            navState.brushObs.erase(navState.brushObs.data() + i);
            break;
        }
    }
    BrushObstacle bo;
    bo.id   = b.id;
    bo.mark = o;
    navState.brushObs.pushBack(bo);
    dirtyFor(o);
    ++navState.obs.marks;
}

void removeBrushObstacle(int id)
{
    notePiece(id, nullptr); // (a world piece: its place flagged)
    for (za::SizeT i = 0; i < navState.brushObs.size(); ++i)
    {
        if (navState.brushObs[i].id == id)
        {
            dirtyFor(navState.brushObs[i].mark);
            navState.brushObs.erase(navState.brushObs.data() + i);
            ++navState.obs.unmarks;
            break;
        }
    }
}

void disarmTests(); // (below, with the tests)

void finishLoads()
{
    resetAll(); // (every class's build and props' batch joined, their results freed)
    navState.geo = Geometry{};
    disarmTests();
}

void finishBuilds()
{
    for (NavClass& c : navState.classes)
    {
        joinClass(c); // (its file written: the first use's join, now)
    }
}

void afterLoad()
{
    resetAll();
    if (!sv.active || !sv.worldmodel)
    {
        return;
    }
    // (M3) The runtime brushes already here -- a saved game's, a brush file's -- are not in the mesh (their models are
    // not the world's submodels): give each its obstacle now, so the tiles it reaches are cut once the classes build.
    // Ones made in play come through brushes::create's own call to addBrushObstacle.
    brushes::forEach([&](const brushes::Brush& b) { addBrushObstacle(b); });
    const progs::ServerVm vm; // (vr_nav_rebuild runs from the console)
    navshaft::afterLoad();    // (the lifts' shafts: carved into the mesh, and kept clear with vr_nav 0 too)
    const auto t0 = za::Clock::nowNanoseconds();
    Geometry&  g  = navState.geo;
    g             = Geometry{};
    g.world       = sv.worldmodel;
    BrushSet set;
    gatherSolids(set, navState.movers, g);
    gatherRides(navState.movers, g);
    gatherGates(g);
    g.shafts      = navshaft::shafts();
    g.shaftMargin = settingsNow().shaftMargin;
    {
        za::Vector<TriChunk> chunks;
        triangulate(set, g, vr_nav_slope.value, chunks);
    }
    hashLiquids(g);
    const float spanReach = static_cast<float>(RC_SPAN_MAX_HEIGHT) * settingsNow().ch;
    if (g.bmax.y - g.bmin.y > spanReach) // (Recast's spans hold 13 bits: anything higher is cut off the mesh)
    {
        Con_Printf("nav: %s is %.0f units tall: the mesh reaches only %.0f over its bottom\n",
                   sv.name,
                   static_cast<double>(g.bmax.y - g.bmin.y),
                   static_cast<double>(spanReach));
    }
    g.planes          = static_cast<za::Vector<glm::vec4>&&>(set.planes);
    g.solids          = static_cast<za::Vector<hull::NavBrush>&&>(set.brushes);
    g.ms              = msSince(t0);
    navState.ready    = !g.walkable.empty();
    navState.moversAt = 0.0;
    navState.deferredSeen.clear();
    navState.classes.reserve(maxClasses);
    if (!navState.ready)
    {
        return;
    }
    // The classes of the walkers the map spawned, their builds on the pool together.
    progs::forEachEdict(1,
                        [](edict_t* e)
    {
        if (walker(e))
        {
            (void)classFor(e, true);
        }
        else
        {
            classForDeferred(e); // (and those waiting for their trigger)
        }
    });
    Con_DPrintf("nav: %s: %d triangles from %d brushes in %.1f ms, %d size classes\n",
                sv.name,
                static_cast<int>(g.walkable.size()),
                g.brushes,
                g.ms,
                static_cast<int>(navState.classes.size()));
}

float yawTo(const glm::vec3& from, const glm::vec3& to)
{
    const float yaw = geom::yawOf(to - from);
    return yaw < 0.f ? yaw + 360.f : yaw;
}

float flatDist(const glm::vec3& a, const glm::vec3& b)
{
    return glm::length(glm::vec2{a.x - b.x, a.y - b.y});
}

glm::vec3 moverMiddle(const edict_t* m)
{
    return (geom::vec(m->v.absmin) + geom::vec(m->v.absmax)) * 0.5f;
}

// The mover stopped at that origin (a lift or train at one of its stops).
bool moverAt(const edict_t* m, const glm::vec3& org)
{
    return glm::length(geom::vec(m->v.origin) - org) < 2.f && glm::length(geom::vec(m->v.velocity)) < 1.f;
}

const edict_t* rideMover(int ride)
{
    if (ride < 0 || static_cast<za::SizeT>(ride) >= navState.geo.rides.size())
    {
        return nullptr;
    }
    const edict_t* m = progs::edictAt(navState.geo.rides[static_cast<za::SizeT>(ride)].mover);
    return m && !m->free && static_cast<int>(m->v.solid) == SOLID_BSP ? m : nullptr;
}

// vr_nav_crowdtest <seconds> [near] [dump]: every walker on the map woken onto the player; every half second each one's
// move sampled: a stall is a half second it moved under 8 units while farther than `near` (128) from him. A sample
// whose monster is busy (an attack, pain, a leap, knocked down, in the air) is left out. Each stall is given its cause
// (Cause, from the monster's state and its steers that half second) and logged (`navstall|<class>|<cause>|x|y|z`); the
// end prints a table of causes by monster type, the frames the "no chase" and "busy" ones were in, whether each walker
// had a whole path to him at the start, and the walkers, their stalls and how many came within `near` of him; it passes
// when every one did. `dump`: the walkers' classes' polygons logged too (`navpoly|...`, for a top-down heatmap).
enum Cause : int
{
    causeInSolid,    // its box in a wall (placed there): it cannot move at all
    causeIdle,       // waiting by design: standing, walking, the knight's pause, an armed one's taunt (vr_ag_hunt)
    causeInfight,    // after another monster (infighting: one struck another in the crowd)
    causeNoChase,    // after him, but no steer that half second (ai_run did something else: turned, gated, searched)
    causeOffMesh,    // its feet on no polygon: Quake's chase
    causeNoPath,     // no polygon at his feet, or no path: Quake's chase
    causeLink,       // on a drop or a ride
    causeEndBlocked, // the path handed to Quake's chase (him straight ahead, or none left), blocked
    causeUnreach,    // as above, its path stopping short of him (no way to him on the mesh)
    causeEndOther,   // as above, otherwise
    causeMonster,    // steered, its step blocked by another monster's box
    causeWall,       // steered, its step blocked by a wall or a brush entity
    causeLedge,      // steered, the way clear but walkmove refused (the ledge test)
    causeSlow,       // steered and moved, but under 8 units (back and forth)
    causeCount
};
constexpr const char* causeNames[causeCount] =
    {"insolid",
     "idle",
     "infight",
     "nochase",
     "offmesh",
     "nopath",
     "link",
     "end-blocked",
     "unreach",
     "end-other",
     "monster",
     "wall",
     "ledge",
     "slow"};

struct CrowdWin
{
    int steers = 0, steered = 0, blocked = 0;
    int whys[whyCount]{};
};

struct CrowdType
{
    const char* name;
    int         samples = 0, busy = 0, stalls = 0;
    int         busyAir = 0, busyKnock = 0; // (of busy: in the air, knocked down)
    int         causes[causeCount]{};
};

struct CrowdFrame
{
    const char* name;
    int         count;
};

struct CrowdTest
{
    bool                      armed = false, dump = false;
    double                    since = 0.0, until = 0.0, nextSample = 0.0;
    float                     near = 128.f;
    za::Vector<glm::vec4>     last; // by edict number: the last sample's place (w: 1 sampled)
    za::Vector<unsigned char> came, reachDone;
    za::Vector<CrowdWin>      win; // by edict number: its steers since the last sample
    za::Vector<CrowdType>     types;
    za::Vector<CrowdFrame>    noChaseFrames, busyFrames, idleFrames;
    za::Vector<unsigned char> member;  // by edict number: a walker alive at the start (those that came later left out)
    za::Vector<glm::vec4>     stallAt; // each stall's place (w: its Cause), drawn at vr_nav_debug 2
    int                       stalls = 0, samples = 0, busy = 0;
    int                       reachWhole = 0, reachShort = 0;
    float                     reachWorst = 0.f;
};
CrowdTest crowdTest;
bool      crowdDump  = false; // vr_nav_crowdtest dump: the next test's end logs the polygons
int       crowdWaits = 0;     // frames waited for a scene's monsters to start

const char* functionName(func_t f)
{
    return f > 0 && f < qcvm->progs->numfunctions ? PR_GetString(qcvm->functions[f].s_name) : "(none)";
}

void countFrame(za::Vector<CrowdFrame>& frames, const char* name)
{
    for (CrowdFrame& f : frames)
    {
        if (!ZA_STRCMP(f.name, name))
        {
            ++f.count;
            return;
        }
    }
    frames.pushBack(CrowdFrame{name, 1});
}

CrowdType& crowdType(const char* name)
{
    for (CrowdType& t : crowdTest.types)
    {
        if (!ZA_STRCMP(t.name, name))
        {
            return t;
        }
    }
    crowdTest.types.pushBack(CrowdType{name});
    return crowdTest.types.back();
}

// (Each steer while the crowd test runs: the last steer's outcome counted, now it has moved or not.)
void crowdNote(const edict_t* ent, Agent& a, const glm::vec3& pos, double now)
{
    const auto n = static_cast<za::SizeT>(NUM_FOR_EDICT(const_cast<edict_t*>(ent)));
    if (crowdTest.armed && n < crowdTest.win.size())
    {
        CrowdWin& w = crowdTest.win[n];
        ++w.steers;
        if (a.lastAt >= 0.0 && now - a.lastAt < 0.3)
        {
            w.whys[a.why] += 1;
            const bool moved = flatDist(pos, a.lastPos) > 0.5f;
            w.steered += a.why == whySteered ? 1 : 0;
            w.blocked += a.why == whySteered && !moved ? 1 : 0;
        }
    }
    a.lastPos = pos;
    a.lastAt  = now;
}

bool busyFrame(const char* f)
{
    constexpr const char* busy[] = {"atk",   "att",   "pain", "leap",  "die",  "death",  "dead",  "knock",
                                    "jump",  "shove", "slam", "smash", "stun", "melee",  "swing", "slice",
                                    "magic", "getup", "fall", "char",  "take", "agp_act"};
    for (const char* b : busy)
    {
        if (ZA_STRSTR(f, b))
        {
            return true;
        }
    }
    return false;
}

// Its box in a wall or a brush entity (a spot in a wall: it never moves).
bool inSolid(edict_t* e)
{
    const trace_t tr = SV_Move(e->v.origin, e->v.mins, e->v.maxs, e->v.origin, MOVE_NOMONSTERS, e);
    return tr.startsolid || tr.allsolid;
}

// In the air: off the ground with no floor right under its box (the armed humanoids walk without FL_ONGROUND).
bool airborne(edict_t* e)
{
    if ((static_cast<int>(e->v.flags) & FL_ONGROUND) || inSolid(e))
    {
        return false;
    }
    vec3_t down;
    VectorCopy(e->v.origin, down);
    down[2] -= 4.f;
    return SV_Move(e->v.origin, e->v.mins, e->v.maxs, down, MOVE_NOMONSTERS, e).fraction >= 1.f;
}

// Its box moved by `by` from where it stands: what it meets.
trace_t boxTrace(edict_t* e, const glm::vec3& by, const glm::vec3& from = glm::vec3{0.f})
{
    vec3_t s{e->v.origin[0] + from.x, e->v.origin[1] + from.y, e->v.origin[2] + from.z};
    vec3_t to{s[0] + by.x, s[1] + by.y, s[2] + by.z};
    return SV_Move(s, e->v.mins, e->v.maxs, to, MOVE_NORMAL, e);
}

// What a step of 8 units each way (0, 45 ... 315 degrees) would do, for the stuck log: the floor's rise there, then
// `ok`, `solid` (no room), `ledge` (over a step down) or `corner` (SV_CheckBottom: a corner of it hanging).
void stepsAround(edict_t* e, char* out, za::SizeT size)
{
    int at = 0;
    out[0] = 0;
    for (int k = 0; k < 8 && at < static_cast<int>(size) - 24; ++k)
    {
        const float     r   = glm::radians(static_cast<float>(k) * 45.f);
        const glm::vec3 to  = glm::vec3{glm::cos(r), glm::sin(r), 0.f} * 8.f;
        const float     up  = vr_nav_climb.value;
        const trace_t   tr  = boxTrace(e, glm::vec3{0.f, 0.f, -128.f}, to + glm::vec3{0.f, 0.f, up});
        const float     dz  = tr.endpos[2] - e->v.origin[2];
        const char*     how = tr.startsolid || tr.allsolid ? "solid" : dz < -up ? "ledge" : "ok";
        if (how[0] == 'o')
        {
            vec3_t was;
            VectorCopy(e->v.origin, was);
            VectorCopy(tr.endpos, e->v.origin);
            how = SV_CheckBottom(e) ? "ok" : "corner";
            VectorCopy(was, e->v.origin);
        }
        at += q_snprintf(out + at, size - static_cast<za::SizeT>(at), " %.0f:%s", dz, how);
    }
}

// What a stalled walker's step meets a little ahead along that yaw: 0 nothing, 1 a monster, 2 anything else.
int stepMeets(edict_t* e, float yaw)
{
    const float   r  = glm::radians(yaw);
    const trace_t tr = boxTrace(e, glm::vec3{glm::cos(r), glm::sin(r), 0.f} * 16.f);
    if (tr.fraction >= 1.f && !tr.allsolid && !tr.startsolid)
    {
        return 0;
    }
    return tr.ent && tr.ent != sv.qcvm.edicts && (static_cast<int>(tr.ent->v.flags) & FL_MONSTER) ? 1 : 2;
}

Cause stallCause(edict_t* e, const Agent* a, const CrowdWin& w, const edict_t* p)
{
    if (inSolid(e))
    {
        return causeInSolid;
    }
    const char* frame = functionName(e->v.think);
    if (p && e->v.enemy && e->v.enemy != EDICT_TO_PROG(p))
    {
        return causeInfight;
    }
    if (!p || !e->v.enemy || ZA_STRSTR(frame, "stand") || ZA_STRSTR(frame, "walk") || ZA_STRSTR(frame, "pause") ||
        ZA_STRSTR(frame, "hunt"))
    {
        countFrame(crowdTest.idleFrames, frame);
        return causeIdle;
    }
    if (w.steers == 0 || !a)
    {
        countFrame(crowdTest.noChaseFrames, frame);
        return causeNoChase;
    }
    if (w.whys[whyLink] > 0)
    {
        return causeLink;
    }
    if (w.blocked > 0)
    {
        const int meets = stepMeets(e, a->lastYaw);
        return meets == 1 ? causeMonster : meets == 2 ? causeWall : causeLedge;
    }
    if (w.steered > 0 && w.steered * 2 >= w.steers)
    {
        return causeSlow;
    }
    if (w.whys[whyOffMesh] > 0 && a->why == whyOffMesh)
    {
        return causeOffMesh;
    }
    if (w.whys[whyNoPath] > 0 && a->why == whyNoPath)
    {
        return causeNoPath;
    }
    if (a->partial)
    {
        return causeUnreach;
    }
    return stepMeets(e, e->v.angles[1]) != 0 ? causeEndBlocked : causeEndOther;
}

// The polygon a walker stands on: one within a step of its feet, else (its box held up by an edge, the mesh a little
// off) one within `reach` up or down. Without the first try, a grunt on the side of a stair's second step was put on
// the floor beside the stair, 30 under its feet: its path led straight there, over a ledge no step takes, and it stood.
bool startPoly(const NavClass& c, const float* at, float reach, const dtQueryFilter& filt, dtPolyRef* ref, float* pt)
{
    const float wide = c.radius + 16.f;
    for (const float up : {za::min(vr_nav_climb.value, reach), reach})
    {
        const float ext[3] = {wide, up, wide};
        *ref               = 0;
        if (dtStatusSucceed(c.query->findNearestPoly(at, ext, &filt, ref, pt)) && *ref)
        {
            return true;
        }
    }
    return false;
}

// Whether a walker has a whole path to him on its class's mesh (else how far short its path stops).
bool wholePath(const edict_t* e, const glm::vec3& him, float& gap, bool* limited = nullptr)
{
    gap         = 0.f;
    NavClass* c = readyClass(classFor(e, false));
    if (!c)
    {
        return false;
    }
    const glm::vec3 a = toRc(feet(e)), b = toRc(him);
    const float     goalExt[3] = {64.f, 96.f, 64.f};
    dtPolyRef       s = 0, g = 0;
    float           sp[3], gp[3];
    if (!startPoly(*c, &a.x, 32.f, filter, &s, sp) ||
        dtStatusFailed(c->query->findNearestPoly(&b.x, goalExt, &filter, &g, gp)) || !g)
    {
        gap = -1.f;
        return false;
    }
    dtPolyRef      buf[maxPath];
    int            n      = 0;
    const dtStatus status = c->query->findPath(s, g, sp, gp, &filter, buf, &n, maxPath);
    if (limited)
        *limited = dtStatusFailed(status) || dtStatusDetail(status, DT_OUT_OF_NODES | DT_BUFFER_TOO_SMALL);
    if (n > 0 && buf[n - 1] == g)
    {
        return true;
    }
    float end[3];
    (void)c->query->closestPointOnPoly(n > 0 ? buf[n - 1] : s, gp, end, nullptr);
    gap = glm::length(fromRc(end) - fromRc(gp));
    return false;
}

void dumpPolys()
{
    za::Vector<int> seen;
    progs::forEachEdict(1,
                        [&](edict_t* e)
    {
        const int klass = walker(e) ? classFor(e, false) : -1;
        NavClass* c     = readyClass(klass);
        for (const int k : seen)
        {
            c = k == klass ? nullptr : c;
        }
        if (!c)
        {
            return;
        }
        seen.pushBack(klass);
        for (int i = 0; i < c->mesh->getMaxTiles(); ++i)
        {
            const dtMeshTile* tile = static_cast<const dtNavMesh*>(c->mesh)->getTile(i);
            for (int k = 0; tile && tile->header && k < tile->header->polyCount; ++k)
            {
                const dtPoly& poly = tile->polys[k];
                if (poly.getType() == DT_POLYTYPE_OFFMESH_CONNECTION)
                {
                    continue;
                }
                char line[512];
                int  len = q_snprintf(line, sizeof(line), "navpoly|%d|%.0f", klass, static_cast<double>(c->radius));
                for (int v = 0; v < poly.vertCount && len < 440; ++v)
                {
                    const glm::vec3 q = fromRc(&tile->verts[poly.verts[v] * 3]);
                    len += q_snprintf(line + len,
                                      sizeof(line) - static_cast<za::SizeT>(len),
                                      "|%.0f %.0f %.0f",
                                      static_cast<double>(q.x),
                                      static_cast<double>(q.y),
                                      static_cast<double>(q.z));
                }
                Con_Printf("%s\n", line);
            }
        }
    });
}

void crowdtest_f()
{
    if (Cmd_Argc() == 2 && !ZA_STRCMP(Cmd_Argv(1), "dump"))
    {
        crowdDump = true; // (before a scene that runs the test)
        return;
    }
    if (Cmd_Argc() < 2)
    {
        Con_Printf("vr_nav_crowdtest <seconds> [near] [dump]; vr_nav_crowdtest dump: the next one dumps\n");
        return;
    }
    // A scene's map loads and its monsters start a few frames after they are placed (walkmonster_start_go): the test
    // waits a frame at a time till the server runs, none is still to start and there are walkers (at most 10 s of
    // frames: then it goes ahead with what there is).
    int walkers = 0, starting = 0;
    if (sv.active)
    {
        const progs::ServerVm vm;
        progs::forEachEdict(1,
                            [&](edict_t* e)
        {
            walkers += walker(e) && e->v.health > 0.f ? 1 : 0;
            starting += ZA_STRSTR(functionName(e->v.think), "monster_start_go") ? 1 : 0;
        });
    }
    if ((!sv.active || walkers == 0 || starting > 0) && crowdWaits < 720)
    {
        ++crowdWaits;
        Cbuf_InsertText(va("wait\nvr_nav_crowdtest %s %s %s\n",
                           Cmd_Argv(1),
                           Cmd_Argc() > 2 ? Cmd_Argv(2) : "128",
                           Cmd_Argc() > 3 ? Cmd_Argv(3) : "0"));
        return;
    }
    crowdWaits = 0;
    if (!sv.active)
    {
        return;
    }
    const progs::ServerVm vm;
    crowdTest            = CrowdTest{};
    crowdTest.armed      = true;
    crowdTest.since      = sv.qcvm.time;
    crowdTest.until      = sv.qcvm.time + atof(Cmd_Argv(1));
    crowdTest.nextSample = sv.qcvm.time + 0.5;
    crowdTest.near       = Cmd_Argc() > 2 ? static_cast<float>(atof(Cmd_Argv(2))) : 128.f;
    crowdTest.dump       = crowdDump || (Cmd_Argc() > 3 && atoi(Cmd_Argv(3)) != 0);
    const auto edicts    = static_cast<za::SizeT>(sv.qcvm.max_edicts);
    crowdTest.last.resize(edicts, glm::vec4{0.f});
    crowdTest.came.resize(edicts, 0);
    crowdTest.reachDone.resize(edicts, 0);
    crowdTest.win.resize(edicts, CrowdWin{});
    crowdTest.member.resize(edicts, 0);
    edict_t*     p     = progs::playerBySlot(0);
    const func_t found = progs::findFunction("FoundTarget");
    if (!p || !found)
    {
        return;
    }
    const int oldSelf = pr_global_struct->self;
    progs::forEachEdict(1,
                        [&](edict_t* e)
    {
        if (walker(e) && e->v.health > 0.f)
        {
            crowdTest.member[static_cast<za::SizeT>(NUM_FOR_EDICT(e))] = 1;
            e->v.enemy                                                 = EDICT_TO_PROG(p);
            pr_global_struct->self                                     = EDICT_TO_PROG(e);
            pr_global_struct->time                                     = sv.qcvm.time;
            PR_ExecuteProgram(found);
        }
    });
    pr_global_struct->self = oldSelf;
}

void crowdReport()
{
    Con_Printf("nav crowd causes: type samples busy stalls |");
    for (const char* c : causeNames)
    {
        Con_Printf(" %s", c);
    }
    Con_Printf("\n");
    for (const CrowdType& t : crowdTest.types)
    {
        Con_Printf("nav crowd causes: %s %d %d(air %d, down %d) %d |", t.name, t.samples, t.busy, t.busyAir, t.busyKnock, t.stalls);
        for (const int c : t.causes)
        {
            Con_Printf(" %d", c);
        }
        Con_Printf("\n");
    }
    for (const CrowdFrame& f : crowdTest.noChaseFrames)
    {
        Con_Printf("nav crowd nochase frame: %s %d\n", f.name, f.count);
    }
    for (const CrowdFrame& f : crowdTest.busyFrames)
    {
        Con_Printf("nav crowd busy frame: %s %d\n", f.name, f.count);
    }
    for (const CrowdFrame& f : crowdTest.idleFrames)
    {
        Con_Printf("nav crowd idle frame: %s %d\n", f.name, f.count);
    }
    Con_Printf("nav crowd paths at the start: %d whole, %d short (worst %.0f units short)\n",
               crowdTest.reachWhole,
               crowdTest.reachShort,
               static_cast<double>(crowdTest.reachWorst));
    if (crowdTest.dump)
    {
        crowdDump = false;
        dumpPolys();
    }
}

// (Each steer: the armed crowd test's samples and end.)
void crowdCheck()
{
    if (!crowdTest.armed || sv.qcvm.time < crowdTest.nextSample)
    {
        return;
    }
    crowdTest.nextSample    = sv.qcvm.time + 0.5;
    edict_t*        p       = progs::playerBySlot(0);
    const glm::vec3 him     = p ? geom::vec(p->v.origin) : glm::vec3{0.f};
    const int       knock   = progs::fields().vr_knockdown;
    int             walkers = 0, came = 0;
    progs::forEachEdict(1,
                        [&](edict_t* e)
    {
        const auto n = static_cast<za::SizeT>(NUM_FOR_EDICT(e));
        if (!walker(e) || e->v.health <= 0.f || n >= crowdTest.last.size() || !crowdTest.member[n])
        {
            return;
        }
        ++walkers;
        const glm::vec3 at = geom::vec(e->v.origin);
        if (!crowdTest.reachDone[n] && p)
        {
            float      gap         = 0.f;
            const bool whole       = wholePath(e, feet(p), gap);
            crowdTest.reachDone[n] = gap >= 0.f ? 1 : 0;
            crowdTest.reachWhole += whole && gap >= 0.f ? 1 : 0;
            crowdTest.reachShort += !whole && gap >= 0.f ? 1 : 0;
            crowdTest.reachWorst = za::max(crowdTest.reachWorst, gap);
        }
        const bool near   = glm::length(at - him) < crowdTest.near;
        crowdTest.came[n] = crowdTest.came[n] || near ? 1 : 0;
        came += crowdTest.came[n];
        glm::vec4& l = crowdTest.last[n];
        CrowdWin&  w = crowdTest.win[n];
        if (l.w > 0.f && !near)
        {
            CrowdType&  t     = crowdType(PR_GetString(e->v.classname));
            const char* frame = functionName(e->v.think);
            const bool  busy  = (knock >= 0 && progs::fieldFloat(e, knock) != 0.f) || airborne(e) || busyFrame(frame);
            if (busy)
            {
                ++t.busy;
                t.busyAir += airborne(e) ? 1 : 0;
                t.busyKnock += knock >= 0 && progs::fieldFloat(e, knock) != 0.f ? 1 : 0;
                ++crowdTest.busy;
                countFrame(crowdTest.busyFrames, frame);
            }
            else
            {
                ++t.samples;
                ++crowdTest.samples;
                if (glm::length(glm::vec3{l} - at) < 8.f)
                {
                    const Agent* a = navState.agents.find(e);
                    const Cause  c = stallCause(e, a, w, p);
                    ++t.stalls;
                    ++t.causes[c];
                    ++crowdTest.stalls;
                    crowdTest.stallAt.pushBack(glm::vec4{at, static_cast<float>(c)});
                    Con_Printf("navstall|%s|%s|%.0f|%.0f|%.0f\n",
                               t.name,
                               causeNames[c],
                               static_cast<double>(at.x),
                               static_cast<double>(at.y),
                               static_cast<double>(at.z));
                }
            }
        }
        l = glm::vec4{at, 1.f};
        w = CrowdWin{};
    });
    if (sv.qcvm.time < crowdTest.until && came < walkers)
    {
        return;
    }
    crowdTest.armed = false;
    crowdReport();
    Con_Printf(
        "nav crowd: %d walkers, %d of them came within %.0f of him in %.1f s; %d stalls in %d samples away from him "
        "(%d busy left out)\n",
        walkers,
        came,
        static_cast<double>(crowdTest.near),
        sv.qcvm.time - crowdTest.since,
        crowdTest.stalls,
        crowdTest.samples,
        crowdTest.busy);
    testkit::verdict("nav crowd", came == walkers && walkers > 0 ? 1 : 0, came == walkers && walkers > 0 ? 0 : 1);
}

// (While a reach test runs: the links' events, logged.)
void note(const char* what, const glm::vec3& pos)
{
    if (reachTest.armed || teleTestNotes || vr_nav_stuck_log.value > 0.f)
    {
        Con_Printf("nav: %.2f s: %s at %.0f %.0f %.0f\n", sv.qcvm.time - reachTest.since, what, pos.x, pos.y, pos.z);
    }
}

// A link done (the monster at its far end): its path found again from there.
float endLink(Agent& a)
{
    a.link     = 0;
    a.waitLink = 0;
    a.airborne = false;
    a.path.clear();
    return -1.f;
}

// A link given up: the monster plans without links for vr_nav_link_retry.
float giveUp(Agent& a, double now)
{
    ++navState.linkFails;
    a.noLinksUntil = now + static_cast<double>(za::max(vr_nav_link_retry.value, 0.f));
    return endLink(a);
}

// A walker going into a teleporter that stood still this long (seconds) backs off and lines up again (teleTarget).
constexpr double teleStuckSeconds = 0.5;

// Where a walker going into a teleporter heads this step. Stood still teleStuckSeconds (a box caught on the frame, a
// step refused): backs off out in front of the opening for a moment. A thin trigger (gateFace's faced): first to a
// point in front of the opening's middle (as far over as the box still fits it: its half width less the box's), then
// straight in along its normal and on through (a paired gate is walked through). Else straight through the trigger's
// middle from where it began (a pad), as before.
glm::vec3 teleTarget(Agent& a, const NavClass& c, const glm::vec3& pos, double now)
{
    // (A gap since the last steer, shooting or biting: standing then isn't being stuck.)
    if (flatDist(pos, a.teleStillAt) > 4.f || now - a.teleSteerAt > 0.25)
    {
        a.teleStillAt    = pos;
        a.teleStillSince = now;
    }
    else if (now - a.teleStillSince > teleStuckSeconds)
    {
        a.teleBackUntil  = now + 0.4;
        a.teleStillSince = now;
        a.phase          = LinkPhase::approach;
        ++navState.teleBackoffs;
        note("backing off the teleporter", pos);
    }
    a.teleSteerAt = now;
    const glm::vec2 rel{pos.x - a.teleMid.x, pos.y - a.teleMid.y};
    const glm::vec2 n{a.teleN.x, a.teleN.y}, t{a.teleT.x, a.teleT.y};
    const float     side = glm::dot(rel, t), front = -glm::dot(rel, n);
    const float     tol  = za::max(a.teleHalfW - c.radius - 2.f, 0.f);
    const float     over = glm::clamp(side, -tol, tol);
    const glm::vec3 mid{a.teleMid.x, a.teleMid.y, pos.z};
    if (now < a.teleBackUntil)
    {
        return mid + a.teleT * over - a.teleN * (a.teleHalfD + c.radius + 48.f);
    }
    if (!a.teleFaced)
    {
        return a.teleAim;
    }
    // Lined up (within the play the opening leaves the box), or already in the trigger's depth: straight in.
    if (za::abs(side) <= tol + 1.f || (front <= a.teleHalfD && za::abs(side) <= a.teleHalfW + c.radius))
    {
        a.phase = LinkPhase::traverse;
    }
    else if (a.phase == LinkPhase::traverse && za::abs(side) > tol + 12.f)
    {
        a.phase = LinkPhase::approach;
    }
    return a.phase == LinkPhase::traverse ? mid + a.teleT * over + a.teleN * (a.teleHalfD + 64.f)
                                          : mid + a.teleT * over - a.teleN * (a.teleHalfD + c.radius + 8.f);
}

// A link under way: a drop (walk off the ledge, fall, land) or a ride (onto the mover's middle while it is at this
// stop, stand till it stops at the other, step off toward the far end). The yaw; -1: done or given up (Quake's chase
// this frame, a new path the next).
float followLink(edict_t* ent, Agent& a, const NavClass& c, const glm::vec3& pos, double now)
{
    const bool onGround = (static_cast<int>(ent->v.flags) & FL_ONGROUND) != 0;
    if (a.linkArea == areaTele)
    {
        // Through: at the far end, or moved further than a step since the last steer (Quake's teleport, or a paired
        // gate walked through: vr_portals_monsters).
        if (glm::length(pos - a.linkTo) < c.radius + 64.f || glm::length(pos - a.teleLast) > 96.f)
        {
            note("through the teleporter", pos);
            ++navState.teles;
            return endLink(a);
        }
        a.teleLast = pos;
        if (now - a.linkSince > static_cast<double>(za::max(vr_nav_tele_time.value, 0.1f)))
        {
            note("teleporter given up", pos);
            return giveUp(a, now);
        }
        return yawTo(pos, teleTarget(a, c, pos, now));
    }
    if (a.linkArea == areaDrop)
    {
        if (!onGround)
        {
            if (!a.airborne)
            {
                note("over the ledge", pos);
            }
            a.airborne = true;
            a.action   = StepAction::wait;
            // Over the link's end: straight down (the floor there may be no wider than a stair).
            if ((a.linkTo.x - pos.x) * ent->v.velocity[0] + (a.linkTo.y - pos.y) * ent->v.velocity[1] <= 0.f)
            {
                ent->v.velocity[0] = ent->v.velocity[1] = 0.f;
            }
            return yawTo(pos, a.linkTo);
        }
        if (a.airborne) // (landed)
        {
            note("landed", pos);
            ent->v.velocity[0] = ent->v.velocity[1] = 0.f;
            ++navState.drops;
            return endLink(a);
        }
        if (now - a.linkSince > static_cast<double>(vr_nav_drop_time.value) ||
            flatDist(pos, a.linkFrom) > c.radius * 4.f + 32.f)
        {
            note("drop given up", pos);
            return giveUp(a, now);
        }
        a.action = StepAction::drop;
        return yawTo(pos, a.linkTo);
    }
    const edict_t* m    = rideMover(a.ride);
    const double   wait = static_cast<double>(za::max(vr_nav_lift_wait.value, 0.1f));
    if (!m || now - a.linkSince > wait * 3.0)
    {
        return giveUp(a, now);
    }
    const glm::vec3 mid     = moverMiddle(m);
    const bool      onMover = onGround && PROG_TO_EDICT(ent->v.groundentity) == m;
    if (a.phase == LinkPhase::approach)
    {
        if (!onMover && !moverAt(m, a.board))
        {
            a.link   = 0; // (it left before the monster was on: back to waiting for it)
            a.action = StepAction::wait;
            return yawTo(pos, mid);
        }
        // On: standing on it (not on the floor's lip over its edge: e1m3's lift sits under one at its top, and a knight
        // that stopped there stayed up as it went down and gave the ride up), near its middle.
        const float half = za::min(m->v.size[0], m->v.size[1]) * 0.5f;
        if (!onMover || flatDist(pos, mid) > za::max(4.f, za::min(16.f, half - c.radius - 4.f)))
        {
            return yawTo(pos, mid);
        }
        a.phase      = LinkPhase::traverse;
        a.phaseSince = now;
        note("on the lift", pos);
    }
    if (a.phase == LinkPhase::traverse)
    {
        if (moverAt(m, a.leave))
        {
            a.phase      = LinkPhase::leave;
            a.phaseSince = now;
            note("stepping off", pos);
            return yawTo(pos, a.linkTo);
        }
        if ((!onMover && onGround && !moverAt(m, a.board)) || (moverAt(m, a.board) && now - a.phaseSince > wait))
        {
            note("ride given up", pos);
            return giveUp(a, now); // (left behind, or the lift never set off)
        }
        a.action = StepAction::wait;
        return yawTo(pos, a.linkTo);
    }
    if (flatDist(pos, a.linkTo) <= za::max(vr_nav_corner_reached.value, 8.f) * 2.f || now - a.phaseSince > 3.0)
    {
        note("ride done", pos);
        ++navState.rides;
        return endLink(a);
    }
    return yawTo(pos, a.linkTo);
}

// The monster at a link's start (path corner i, the off-mesh link's; i + 1 its far end): a drop begins; a ride begins
// when its mover is at this stop, else the monster waits beside it (vr_nav_lift_wait at most).
float beginLink(edict_t* ent, Agent& a, const NavClass& c, const glm::vec3& pos, double now, dtPolyRef ref, int i)
{
    const dtMeshTile*          tile = nullptr;
    const dtPoly*              poly = nullptr;
    const dtOffMeshConnection* con  = c.mesh->getOffMeshConnectionByRef(ref);
    if (!con || dtStatusFailed(c.mesh->getTileAndPolyByRef(ref, &tile, &poly)))
    {
        return giveUp(a, now);
    }
    a.linkArea = poly->getArea();
    a.linkFrom = fromRc(&a.corners[i * 3]);
    a.linkTo   = fromRc(&a.corners[(i + 1) * 3]);
    a.airborne = false;
    a.phase    = LinkPhase::approach;
    if (a.linkArea == areaDrop)
    {
        a.link      = ref;
        a.linkSince = now;
        note("drop begins", pos);
        note("... from", a.linkFrom);
        note("... to", a.linkTo);
        return followLink(ent, a, c, pos, now);
    }
    if (a.linkArea == areaTele)
    {
        const za::SizeT gi = static_cast<za::SizeT>(con->userId) - 1;
        if (gi >= navState.geo.gates.size())
        {
            return giveUp(a, now);
        }
        // Into the trigger: on through its middle (its box touching it teleports it; a paired gate is walked through).
        const Gate&     gate = navState.geo.gates[gi];
        const glm::vec3 mid{(gate.lo.x + gate.hi.x) * 0.5f, (gate.lo.y + gate.hi.y) * 0.5f, pos.z};
        glm::vec2       dir{mid.x - pos.x, mid.y - pos.y};
        if (glm::length(dir) < 16.f)
        {
            const float yaw = glm::radians(ent->v.angles[1]);
            dir             = {glm::cos(yaw), glm::sin(yaw)};
        }
        dir              = glm::normalize(dir);
        a.teleAim        = mid + glm::vec3{dir.x, dir.y, 0.f} * 64.f;
        a.teleLast       = pos;
        const GateFace f = gateFace(gate, pos);
        a.teleMid        = f.mid;
        a.teleN          = f.n;
        a.teleT          = f.t;
        a.teleHalfD      = f.halfD;
        a.teleHalfW      = f.halfW;
        a.teleFaced      = f.faced;
        a.teleStillAt    = pos;
        a.teleStillSince = a.teleSteerAt = now;
        a.teleBackUntil                  = 0.0;
        a.link                           = ref;
        a.linkSince                      = now;
        ++navState.telesBegun;
        note("into the teleporter", pos);
        return followLink(ent, a, c, pos, now);
    }
    a.ride           = static_cast<int>(con->userId) - 1;
    const edict_t* m = rideMover(a.ride);
    if (!m)
    {
        return giveUp(a, now);
    }
    // Which stop is this one: the one whose standing place (its top's middle) is nearer.
    const Ride&     ride = navState.geo.rides[static_cast<za::SizeT>(a.ride)];
    const glm::vec3 lift{(ride.mins.x + ride.maxs.x) * 0.5f, (ride.mins.y + ride.maxs.y) * 0.5f, ride.maxs.z};
    const bool      atA = glm::length(ride.a + lift - a.linkFrom) <= glm::length(ride.b + lift - a.linkFrom);
    a.board             = atA ? ride.a : ride.b;
    a.leave             = atA ? ride.b : ride.a;
    if (moverAt(m, a.board))
    {
        a.link      = ref;
        a.linkSince = now;
        a.waitLink  = 0;
        note("boarding", pos);
        return followLink(ent, a, c, pos, now);
    }
    if (a.waitLink != ref)
    {
        a.waitLink  = ref;
        a.waitSince = now;
        note("waiting for the lift", pos);
    }
    // At a lift's top with the lift resting at its bottom: called up (QC VR_NAV_CallLift), as nothing else brings it
    // (Quake's plats rise only for one standing on them below).
    // Not while another walker waits at its bottom or is boarding there: it goes up with that one soon enough (one
    // killed there keeps its link: not counted).
    bool below = false;
    for (int k = 1; k < navState.agents.end() && !below; ++k)
    {
        const Agent* const o = navState.agents.find(k);
        if (o && o != &a && o->ride == a.ride && (o->link || o->waitLink) && o->board == a.leave)
        {
            const edict_t* e = progs::edictAt(k);
            below            = e && walker(e) && e->v.health > 0.f;
        }
    }
    if (ride.both && a.board == ride.b && moverAt(m, a.leave) && !below)
    {
        const func_t call = progs::findFunction("VR_NAV_CallLift");
        if (call)
        {
            const int oldSelf = pr_global_struct->self, oldOther = pr_global_struct->other;
            pr_global_struct->self  = EDICT_TO_PROG(const_cast<edict_t*>(m));
            pr_global_struct->other = EDICT_TO_PROG(ent);
            PR_ExecuteProgram(call);
            pr_global_struct->self  = oldSelf;
            pr_global_struct->other = oldOther;
            if (a.waitSince == now)
            {
                note("lift called up", pos);
            }
        }
    }
    if (now - a.waitSince > static_cast<double>(za::max(vr_nav_lift_wait.value, 0.1f)))
    {
        note("wait given up", pos);
        return giveUp(a, now);
    }
    a.action = StepAction::wait;
    return yawTo(pos, moverMiddle(m));
}

// The live walkers (their feet, half widths, numbers), gathered once a frame: the monsters alone looked at (the edict
// index's; ad_tears: ~700 of 8,800 edicts).
const za::Vector<Crowd>& crowdNow()
{
    if (navState.crowdAt != sv.qcvm.time)
    {
        navState.crowdAt = sv.qcvm.time;
        navState.crowd.clear();
        for (int i = edictindex::nextFlagged(0, FL_MONSTER); i; i = edictindex::nextFlagged(i, FL_MONSTER))
        {
            const edict_t* e = EDICT_NUM(i);
            if (walker(e) && e->v.health > 0.f)
            {
                navState.crowd.pushBack(Crowd{feet(e), e->v.size[0] * 0.5f, i});
            }
        }
    }
    return navState.crowd;
}

// Where a walker heads for its foe: a melee one (the QC's vr_nav_melee: no missile attack, a dog's leap, an armed one
// with no ranged weapon; else no th_missile) farther than vr_nav_slot_engage takes a slot on a
// ring round him (vr_nav_slots, vr_nav_slot_radius): its own (none other chasing him holds it), the free one nearest
// its bearing from him, kept while it stays free; others his feet.
glm::vec3 approach(edict_t* ent, const NavClass& c, Agent& a, int num, int goalNum, const glm::vec3& pos, const glm::vec3& goalPos, double now)
{
    const int  k     = za::min(static_cast<int>(vr_nav_slots.value), 32);
    const int  melee = progs::fields().vr_nav_melee, missile = progs::fields().th_missile;
    const bool isMelee = melee >= 0 ? progs::fieldFloat(ent, melee) != 0.f
                                    : missile >= 0 && progs::fieldInt(ent, missile) == 0;
    if (k <= 0 || !isMelee || flatDist(pos, goalPos) <= vr_nav_slot_engage.value)
    {
        a.slot = -1;
        return goalPos;
    }
    unsigned taken = 0;
    // Keep at most one recent claim per walker. Revalidate edict lifetimes as before.
    auto&     claims = navState.slotClaimants;
    za::SizeT kept   = 0;
    for (const int i : claims)
    {
        const Agent* const o = navState.agents.find(i);
        if (!o || i == num || o->slot < 0 || now - o->slotAt >= 0.5)
            continue;
        claims[kept++] = i;
        if (o->slot < k && o->slotGoal == goalNum)
        {
            taken |= 1u << static_cast<unsigned>(o->slot);
        }
    }
    claims.resize(kept);
    const float step = glm::two_pi<float>() / static_cast<float>(k);
    int pick = a.slotGoal == goalNum && a.slot >= 0 && a.slot < k && !(taken & (1u << static_cast<unsigned>(a.slot)))
                   ? a.slot
                   : -1;
    if (pick < 0)
    {
        const float bearing = glm::atan(pos.y - goalPos.y, pos.x - goalPos.x);
        const int   pref    = ((static_cast<int>(za::floor(bearing / step + 0.5f)) % k) + k) % k;
        for (int d = 0; d <= k / 2; ++d)
        {
            const int up = (pref + d) % k, down = (pref - d + k) % k;
            if (!(taken & (1u << static_cast<unsigned>(up))))
            {
                pick = up;
                break;
            }
            if (!(taken & (1u << static_cast<unsigned>(down))))
            {
                pick = down;
                break;
            }
        }
    }
    if (pick < 0)
    {
        a.slot = -1;
        return goalPos;
    }
    const float     angle = static_cast<float>(pick) * step;
    const glm::vec3 at    = goalPos + glm::vec3{glm::cos(angle), glm::sin(angle), 0.f} * vr_nav_slot_radius.value;
    // The slot is on his side: a straight walk on the mesh from him to it, else his feet. The bearing is the walker's
    // straight line to him, which through a teleporter points back at the gate: with him just past its exit, that slot
    // lay behind the exit's face, in the wall, and the path's end rounded to the mesh on the walker's own side of the
    // gate: a melee walker (a fist grunt, a dog) seeing him through the gate walked up to it and stood there facing
    // him, its run in place, for good (archive/ROUND25.md "telesight"). A slot in a wall he stands by does the same.
    const glm::vec3 goalRc = toRc(goalPos), atRc = toRc(at);
    const float     ext[3] = {c.radius + 16.f, 32.f, c.radius + 16.f};
    dtPolyRef       ref    = 0;
    float           from[3], t = 0.f, normal[3];
    dtPolyRef       visited[32];
    int             nv = 0;
    if (dtStatusFailed(c.query->findNearestPoly(&goalRc.x, ext, &filterNoLinks, &ref, from)) || !ref ||
        dtStatusFailed(c.query->raycast(ref, from, &atRc.x, &filterNoLinks, &t, normal, visited, &nv, 32)) || t < 1.f)
    {
        a.slot = -1;
        return goalPos;
    }
    a.slot     = pick;
    a.slotGoal = goalNum;
    a.slotAt   = now;
    claims.pushBack(num);
    return at;
}

// The yaw toward the path's next corner, its turn rounded (vr_nav_smooth: near the corner, already toward the one
// after) and kept apart from the walkers close by (vr_nav_separation: never turned back on its path).
// vr_nav_stuck_log (seconds; 0 off): a walker that has stood within 4 units that long while chasing is logged once
// (`navstuck|...`: where, its last steer's outcome, yaw and what a step that way meets, its next corners), so a stall's
// cause shows in a test's log (vr_arena_test 41's towers).
void stuckLog(edict_t* ent, Agent& a, const glm::vec3& pos, double now)
{
    const float after = vr_nav_stuck_log.value;
    if (after <= 0.f)
    {
        return;
    }
    if (a.stuckSince < 0.0 || glm::length(pos - a.stuckAt) > 4.f)
    {
        a.stuckAt     = pos;
        a.stuckSince  = now;
        a.stuckLogged = false;
        return;
    }
    if (a.stuckLogged || now - a.stuckSince < static_cast<double>(after))
    {
        return;
    }
    a.stuckLogged     = true;
    char corners[256] = "";
    int  at           = 0;
    for (int i = 0; i < a.cornerCount && at < 200; ++i)
    {
        const glm::vec3 q = fromRc(&a.corners[i * 3]);
        at += q_snprintf(corners + at, sizeof(corners) - static_cast<za::SizeT>(at), " (%.0f %.0f %.0f)", q.x, q.y, q.z);
    }
    char steps[256];
    stepsAround(ent, steps, sizeof(steps));
    const trace_t tr  = boxTrace(ent, glm::vec3{0.f, 0.f, -256.f});
    const float*  foe = PROG_TO_EDICT(ent->v.enemy)->v.origin;
    Con_Printf("navstuck|%s|%d|%.0f %.0f %.0f|why %d|yaw %.0f (facing %.0f) meets %d|next %d of%s|partial %d|path %d",
               PR_GetString(ent->v.classname),
               NUM_FOR_EDICT(const_cast<edict_t*>(ent)),
               pos.x,
               pos.y,
               pos.z,
               a.why,
               a.lastYaw,
               ent->v.angles[1],
               stepMeets(ent, a.lastYaw),
               a.next,
               corners,
               a.partial ? 1 : 0,
               static_cast<int>(a.path.size()));
    // (On the ground? Its frame, what is under it, its foe, the steps it could take.)
    Con_Printf("|ground %d|%s|on %s, %.1f under|foe %.0f %.0f %.0f|steps%s\n",
               (static_cast<int>(ent->v.flags) & FL_ONGROUND) != 0 ? 1 : 0,
               functionName(ent->v.think),
               tr.ent ? PR_GetString(tr.ent->v.classname) : "nothing",
               ent->v.origin[2] - tr.endpos[2],
               foe[0],
               foe[1],
               foe[2],
               steps);
}

// vr_nav_slide: the yaw along a wall standing in its way. Quake's walkmove doesn't slide: a step whose box meets a wall
// fails whole. The path's corners keep the clearance where there is room, but in the narrow band (a stair beside a
// tower's wall) a corner can lie nearer the wall than the box's half width: the yaw toward it runs the box into the
// wall, the side steps too, and the walker stood (vr_arena_test 41). The step is traced a step's height up (a stair's
// riser is stepped up, not slid along), world and brush entities only; a wall met (not a floor or a ceiling) turns the
// yaw along it, unless it stands nearly square across the way (then the corner is beyond it: as before).
float slideYaw(edict_t* ent, float yaw)
{
    if (vr_nav_slide.value == 0.f)
    {
        return yaw;
    }
    const float     r = glm::radians(yaw);
    const glm::vec3 dir{glm::cos(r), glm::sin(r), 0.f};
    const glm::vec3 start = geom::vec(ent->v.origin) + glm::vec3{0.f, 0.f, za::max(vr_nav_climb.value, 0.f)};
    const glm::vec3 end   = start + dir * 16.f;
    vec3_t          s, t;
    // NOLINTNEXTLINE(clang-analyzer-security.ArrayBound): start is a vec3 (3 floats)
    VectorCopy(&start.x, s);
    VectorCopy(&end.x, t);
    const trace_t tr = SV_Move(s, ent->v.mins, ent->v.maxs, t, MOVE_NOMONSTERS, ent);
    if (tr.fraction >= 1.f || tr.startsolid || tr.allsolid || za::abs(tr.plane.normal[2]) > 0.7f)
    {
        return yaw;
    }
    glm::vec3   n{tr.plane.normal[0], tr.plane.normal[1], 0.f};
    const float nl = glm::length(n);
    if (nl < 1e-3f)
    {
        return yaw;
    }
    n /= nl;
    const glm::vec3 along = dir - n * glm::dot(dir, n);
    const float     al    = glm::length(along);
    if (al < 0.25f) // (within about 15 degrees of square on)
    {
        return yaw;
    }
    const float slid = glm::degrees(glm::atan(along.y, along.x));
    return slid < 0.f ? slid + 360.f : slid;
}

float steerToward(const NavClass& c, const Agent& a, const glm::vec3& pos, int next, int nc, const unsigned char* flags, int num)
{
    glm::vec3   target = fromRc(&a.corners[next * 3]);
    const bool  link   = (flags[next] & DT_STRAIGHTPATH_OFFMESH_CONNECTION) != 0;
    const float smooth = vr_nav_smooth.value;
    if (smooth > 0.f && next + 1 < nc && !link)
    {
        const float     d     = flatDist(pos, target);
        const glm::vec3 after = fromRc(&a.corners[(next + 1) * 3]);
        const glm::vec2 dir{after.x - target.x, after.y - target.y};
        const float     len = glm::length(dir);
        if (d < smooth && len > 1.f)
        {
            const glm::vec2 on = dir / len * za::min(smooth - d, len * 0.5f);
            target += glm::vec3{on.x, on.y, 0.f};
        }
    }
    glm::vec2   want{target.x - pos.x, target.y - pos.y};
    const float wl = glm::length(want);
    if (wl < 0.01f)
    {
        return yawTo(pos, target);
    }
    want /= wl;
    const float sep = vr_nav_separation.value;
    if (sep > 0.f && !link)
    {
        glm::vec2 push{0.f};
        for (const Crowd& w : crowdNow())
        {
            if (w.num == num || za::abs(pos.z - w.pos.z) >= 48.f)
                continue;
            const glm::vec2 off{pos.x - w.pos.x, pos.y - w.pos.y};
            const float     d2    = glm::dot(off, off);
            const float     range = c.radius + w.radius + vr_nav_separation_range.value;
            if (range > 0.f && d2 > 0.0001f && d2 < range * range)
            {
                const float dist = glm::sqrt(d2);
                push += off / dist * (1.f - dist / range);
            }
        }
        const glm::vec2 sum = want + push * sep;
        const float     sl  = glm::length(sum);
        if (sl > 0.01f && glm::dot(sum / sl, want) > 0.f)
        {
            want = sum / sl;
        }
    }
    return yawTo(pos, pos + glm::vec3{want.x, want.y, 0.f});
}

// vr_nav_debug 2: the walker's whole plan from where it stands (up to drawCorners corners: on through a teleporter, a
// drop or a ride to the far side), each link's start marked with its kind (a teleporter its gate).
constexpr int drawCorners = 32;

void planToDraw(const NavClass& c, Agent& a, const float* startPt, int from)
{
    float         pts[drawCorners * 3];
    unsigned char flags[drawCorners];
    dtPolyRef     refs[drawCorners];
    int           n = 0;
    (void)c.query->findStraightPath(startPt,
                                    a.endRc,
                                    a.path.data() + from,
                                    static_cast<int>(a.path.size()) - from,
                                    pts,
                                    flags,
                                    refs,
                                    &n,
                                    drawCorners);
    a.drawPts.clear();
    for (int i = 0; i < n; ++i)
    {
        float                      w    = 0.f;
        const dtOffMeshConnection* con  = nullptr;
        const dtMeshTile*          tile = nullptr;
        const dtPoly*              poly = nullptr;
        if ((flags[i] & DT_STRAIGHTPATH_OFFMESH_CONNECTION) && refs[i] &&
            dtStatusSucceed(c.mesh->getTileAndPolyByRef(refs[i], &tile, &poly)))
        {
            con = c.mesh->getOffMeshConnectionByRef(refs[i]);
            w   = poly->getArea() == areaTele && con ? static_cast<float>(con->userId) : -1.f;
        }
        const glm::vec3 q = fromRc(&pts[i * 3]);
        a.drawPts.emplaceBack(q.x, q.y, q.z, w);
    }
}

// vr_nav_pathbench: the last searches' inputs, replayed by both ways (a ring).
struct PathAsk
{
    int       klass   = -1;
    bool      noLinks = false;
    dtPolyRef start = 0, end = 0;
    float     startPt[3]{}, endPt[3]{};
};
constexpr int pathAsks = 64;
struct PathBench
{
    PathAsk asks[pathAsks];
    int     next = 0, count = 0;
};
// seat-shared: the server's navigation (vr_nav_pathbench's recorded searches)
PathBench pathBench;

// A chaser's path search (steer's repath; qcbuiltins2): Detour's search done by findPathQvr (QVR,
// DetourNavMeshQuery.cpp), the same results bit for bit, faster: an unreachable foe (a shut door, a ledge) makes each
// search go through every polygon it can reach (~1,000 nodes in hip1m1's fight), and Detour's open list searched itself
// linearly for each node it updated. vr_nav_pathbench times both ways and checks they match.
dtStatus searchPath(const NavClass&      c,
                    int                  klass,
                    dtPolyRef            startRef,
                    dtPolyRef            endRef,
                    const float*         startPt,
                    const float*         endPt,
                    const dtQueryFilter& filt,
                    dtPolyRef*           out,
                    int*                 n)
{
    PathAsk& ask = pathBench.asks[pathBench.next];
    ask.klass    = klass;
    ask.noLinks  = &filt == &filterNoLinks;
    ask.start    = startRef;
    ask.end      = endRef;
    ZA_MEMCPY(ask.startPt, startPt, sizeof(ask.startPt));
    ZA_MEMCPY(ask.endPt, endPt, sizeof(ask.endPt));
    pathBench.next  = (pathBench.next + 1) % pathAsks;
    pathBench.count = za::min(pathBench.count + 1, pathAsks);
    return c.query->findPathQvr(startRef, endRef, startPt, endPt, &filt, out, n, maxPath);
}

// navshare (vr_nav_sharestats): the chasers' searches, counted and timed; the repaths' causes.
enum RepathWhy
{
    repathNew,   // no path yet, another class or goal, another approach slot
    repathTimer, // its interval (vr_nav_repath, or the backoff's) ran out
    repathMoved, // its foe moved vr_nav_repath_move from where the path led
    repathOff,   // it stands on none of its path's polygons
    repathMesh,  // backoff ended past its plain interval: the class's gen changed (a door, a lift, a tile)
    repathHurt,  // backoff ended past its plain interval: it was hurt
    repathSight, // backoff ended past its plain interval: it no longer sees its foe
    repathWhys
};
constexpr const char* repathWhyNames[repathWhys] = {"new", "timer", "moved", "off path", "mesh", "hurt", "sight"};
struct ShareStats
{
    int    full = 0, shared = 0, fellBack = 0, kept = 0, partial = 0;
    double fullUs = 0.0, sharedUs = 0.0;
    int    why[repathWhys]{};
    int    outOfNodes = 0; // searches that ran out of Detour's nodes (queryNodes)
    int    farOff     = 0; // ... of them, for a foe that can be reached all the same
    int    stayed     = 0; // no search: on its way to the same place already
    int    floods     = 0;
    double floodUs    = 0.0;
    int    backedOff  = 0; // repaths whose interval was lengthened
    int    frame0     = 0;
};
ShareStats shareStats; // seat-shared: the server's navigation (vr_nav_sharestats)

// Every polygon reached from `start` by the mesh's links under `filt` (Flood).
void makeFlood(NavClass& c, const dtQueryFilter& filt, dtPolyRef start)
{
    const double t0 = Sys_DoubleTime();
    Flood*       f  = &c.floods[0];
    for (Flood& o : c.floods)
    {
        if (o.id < f->id)
        {
            f = &o;
        }
    }
    const dtNavMesh& mesh = *c.mesh;
    f->filt               = &filt;
    f->id                 = ++c.floodId;
    f->gen                = c.gen;
    f->base.clear();
    f->base.reserve(static_cast<za::SizeT>(mesh.getMaxTiles()));
    int total = 0;
    for (int t = 0; t < mesh.getMaxTiles(); ++t)
    {
        const dtMeshTile* tile = mesh.getTile(t);
        f->base.pushBack(total);
        total += tile && tile->header ? tile->header->polyCount : 0;
    }
    f->in.clear();
    f->in.resize(static_cast<za::SizeT>(total), static_cast<unsigned char>(0));
    f->polys.clear();
    f->polys.reserve(static_cast<za::SizeT>(za::min(total, queryNodes)));
    const auto reach = [&](dtPolyRef ref)
    {
        unsigned salt = 0, tile = 0, poly = 0;
        mesh.decodePolyId(ref, salt, tile, poly);
        unsigned char& in = f->in[static_cast<za::SizeT>(f->base[tile]) + poly];
        if (!in)
        {
            in = 1;
            f->polys.pushBack(ref);
        }
    };
    reach(start);
    for (za::SizeT i = 0; i < f->polys.size(); ++i) // (it grows as they are found)
    {
        const dtMeshTile* tile = nullptr;
        const dtPoly*     poly = nullptr;
        mesh.getTileAndPolyByRefUnsafe(f->polys[i], &tile, &poly);
        for (unsigned l = poly->firstLink; l != DT_NULL_LINK; l = tile->links[l].next)
        {
            const dtPolyRef to = tile->links[l].ref;
            if (!to)
            {
                continue;
            }
            const dtMeshTile* toTile = nullptr;
            const dtPoly*     toPoly = nullptr;
            mesh.getTileAndPolyByRefUnsafe(to, &toTile, &toPoly);
            if ((toPoly->flags & filt.getIncludeFlags()) != 0 && (toPoly->flags & filt.getExcludeFlags()) == 0)
            {
                reach(to);
            }
        }
    }
    ++shareStats.floods;
    shareStats.floodUs += (Sys_DoubleTime() - t0) * 1e6;
}

// The flood a walker on `start` stands in (null: none made since the mesh last changed).
const Flood* floodAt(const NavClass& c, const dtQueryFilter& filt, dtPolyRef start)
{
    for (const Flood& f : c.floods)
    {
        if (f.id && f.gen == c.gen && f.filt == &filt && f.has(*c.mesh, start))
        {
            return &f;
        }
    }
    return nullptr;
}

const Flood* floodById(const NavClass& c, za::U32 id)
{
    for (const Flood& f : c.floods)
    {
        if (f.id == id)
        {
            return &f;
        }
    }
    return nullptr;
}

// The flood's polygon nearest a point, as a search would find it (by the middles of the edges it is entered by).
dtPolyRef floodNearest(const NavClass& c, const Flood& f, const float* pt)
{
    dtPolyRef best  = 0;
    float     bestD = 1e30f;
    for (const dtPolyRef ref : f.polys)
    {
        const dtMeshTile* tile = nullptr;
        const dtPoly*     poly = nullptr;
        c.mesh->getTileAndPolyByRefUnsafe(ref, &tile, &poly);
        if (poly->getType() == DT_POLYTYPE_OFFMESH_CONNECTION)
        {
            continue;
        }
        for (int k = 0; k < poly->vertCount; ++k)
        {
            if (!poly->neis[k])
            {
                continue;
            }
            const float* a = &tile->verts[poly->verts[k] * 3];
            const float* b = &tile->verts[poly->verts[(k + 1) % poly->vertCount] * 3];
            float        mid[3];
            dtVlerp(mid, a, b, 0.5f);
            const float d = dtVdistSqr(mid, pt);
            if (d < bestD)
            {
                bestD = d;
                best  = ref;
            }
        }
    }
    return best;
}

// The oldest shared search's slot.
ShareIsland& shareSlot(NavClass& c)
{
    ShareIsland* slot = &c.share[0];
    for (ShareIsland& s : c.share)
    {
        if (s.at < slot->at)
        {
            slot = &s;
        }
    }
    return *slot;
}

// The rest of a walker's path from where it stands, when it still leads to `best` (false: search again). One cut short,
// by the nodes or by maxPath: while a good part of it is still ahead.
bool keepWay(const Agent& a, dtPolyRef startRef, dtPolyRef best, dtPolyRef* out, int* n)
{
    const int size = static_cast<int>(a.path.size());
    int       from = 0;
    while (from < size && a.path[static_cast<za::SizeT>(from)] != startRef)
    {
        ++from;
    }
    const int left = size - from;
    if (left <= 0 || (a.path[static_cast<za::SizeT>(size - 1)] != best && left <= maxPath / 8))
    {
        return false;
    }
    ZA_MEMCPY(out, a.path.data() + from, sizeof(dtPolyRef) * static_cast<za::SizeT>(left));
    *n = left;
    ++shareStats.stayed;
    return true;
}

// A chaser's search (steer's repath): an unreachable foe's search (partial: it went through the whole
// island) is kept as its island and the island's polygon nearest the foe (ShareIsland); a chaser after it starting on
// that island, for the same foe polygon and point (within vr_nav_repath_move, the move a path is already allowed to lag
// by) and the class's gen unchanged, searches only to that polygon: a search that ends there instead of exhausting the
// island. It heads to the same polygon (the island's nearest to the foe), by the cheapest way there; its own exhaustive
// search could differ only in ties of which polygon is nearest (a polygon's place in a search is the middle of the
// edge it was first reached by, so near-equal polygons can swap) and in the way to it between equal-cost corridors
// (navshare measured them the same). If that polygon can't be reached from its start (a one-way drop between), its own
// full search runs.
// An island of more polygons than Detour has nodes (ad_tears) is never gone through by a search: it ends with the
// nodes, not knowing whether the foe can be reached, and was made again by every chaser. The first such search now has
// the island flooded (makeFlood); a foe outside the flood is known unreachable, and its chasers share the flood's
// polygon nearest it (floodNearest) as those of a small island do. A short search that runs out of nodes itself is
// taken as it is (its way as far as the nodes go, as a whole one's was).
// A chaser already on its way to that polygon keeps the rest of its path: every part of a cheapest way is the cheapest.
dtStatus chaseSearch(NavClass&            c,
                     Agent&               a,
                     int                  klass,
                     dtPolyRef            startRef,
                     dtPolyRef            endRef,
                     const float*         startPt,
                     const float*         endPt,
                     const dtQueryFilter& filt,
                     dtPolyRef*           out,
                     int*                 n)
{
    const double    t0       = Sys_DoubleTime();
    const double    now      = sv.qcvm.time;
    const float     tol      = za::max(vr_nav_repath_move.value, 0.f);
    const double    maxAge   = 4.0 * static_cast<double>(za::max(vr_nav_repath.value, 0.05f));
    const dtPolyRef wasBest  = a.pathGen == c.gen && a.pathFilt == &filt ? a.pathBest : 0;
    a.pathBest               = 0;
    a.pathGen                = c.gen;
    a.pathFilt               = &filt;
    const Flood* const flood = floodAt(c, filt, startRef);
    if (flood && !flood->has(*c.mesh, endRef))
    {
        bool known = false;
        for (const ShareIsland& s : c.share)
        {
            known = known || (s.flood == flood->id && s.end == endRef && now - s.at <= maxAge && now >= s.at &&
                              dtVdist(s.endPt, endPt) <= tol);
        }
        const dtPolyRef best = known ? 0 : floodNearest(c, *flood, endPt);
        if (best)
        {
            ShareIsland& slot = shareSlot(c);
            slot.reach.clear();
            slot.filt  = &filt;
            slot.end   = endRef;
            slot.best  = best;
            slot.gen   = c.gen;
            slot.at    = now;
            slot.flood = flood->id;
            ZA_MEMCPY(slot.endPt, endPt, sizeof(slot.endPt));
            ++shareStats.kept;
        }
    }
    for (ShareIsland& s : c.share)
    {
        if (s.filt != &filt || s.end != endRef || s.gen != c.gen || now - s.at > maxAge || now < s.at ||
            dtVdist(s.endPt, endPt) > tol)
        {
            continue;
        }
        if (s.flood)
        {
            const Flood* const f = floodById(c, s.flood);
            if (!f || !f->has(*c.mesh, startRef))
            {
                continue;
            }
        }
        const dtPolyRef* it = za::lowerBound(s.reach.data(), s.reach.data() + s.reach.size(), startRef);
        if (!s.flood && (it == s.reach.data() + s.reach.size() || *it != startRef))
        {
            continue;
        }
        if (wasBest == s.best && keepWay(a, startRef, s.best, out, n))
        {
            a.pathBest = s.best;
            return DT_SUCCESS | DT_PARTIAL_RESULT;
        }
        dtStatus status = DT_SUCCESS;
        if (startRef == s.best)
        {
            out[0] = startRef;
            *n     = 1;
        }
        else
        {
            // (Aimed at the point of that polygon nearest the foe, where its path ends anyway: a heuristic that
            // leads straight there, so the search stays near the way.)
            float bestPt[3];
            (void)c.query->closestPointOnPoly(s.best, endPt, bestPt, nullptr);
            status = searchPath(c, klass, startRef, s.best, startPt, bestPt, filt, out, n);
        }
        const bool outOfNodes = dtStatusDetail(status, DT_OUT_OF_NODES);
        shareStats.outOfNodes += outOfNodes ? 1 : 0;
        if (*n > 0 && (out[*n - 1] == s.best || (s.flood && outOfNodes)))
        {
            a.pathBest = s.best;
            ++shareStats.shared;
            shareStats.sharedUs += (Sys_DoubleTime() - t0) * 1e6;
            return (status & ~DT_STATUS_DETAIL_MASK) | DT_PARTIAL_RESULT;
        }
        ++shareStats.fellBack;
        break;
    }
    if (wasBest == endRef && keepWay(a, startRef, endRef, out, n))
    {
        a.pathBest = endRef;
        return DT_SUCCESS | DT_PARTIAL_RESULT;
    }
    const dtStatus status  = searchPath(c, klass, startRef, endRef, startPt, endPt, filt, out, n);
    const bool     partial = dtStatusDetail(status, DT_PARTIAL_RESULT) && *n > 0;
    shareStats.partial += partial ? 1 : 0;
    if (partial && dtStatusDetail(status, DT_OUT_OF_NODES))
    {
        ++shareStats.outOfNodes;
        if (!flood && c.floodTime != now)
        {
            c.floodTime = now;
            makeFlood(c, filt, startRef);
        }
        const Flood* const f = flood ? flood : floodAt(c, filt, startRef);
        if (f && f->has(*c.mesh, endRef)) // (farther than the nodes go: this much of the way is walked first)
        {
            ++shareStats.farOff;
            a.pathBest = endRef;
        }
    }
    // Exhaustive (partial, the pool not run out): every node the search made is a polygon of the island.
    if (partial && !dtStatusDetail(status, DT_OUT_OF_NODES) && out[*n - 1] != endRef)
    {
        ShareIsland* const slot = &shareSlot(c);
        slot->flood             = 0;
        const dtNodePool& pool  = *c.query->getNodePool();
        slot->reach.clear();
        const auto nodes = static_cast<za::SizeT>(pool.getNodeCount());
        if (nodes > slot->reach.capacity())
            slot->reach.reserve(za::max(nodes, slot->reach.capacity() * 2));
        for (int i = 1; i <= pool.getNodeCount(); ++i)
        {
            slot->reach.pushBack(pool.getNodeAtIdx(static_cast<unsigned>(i))->id);
        }
        za::quickSort(slot->reach.data(), slot->reach.data() + slot->reach.size());
        slot->reach.resize(static_cast<za::SizeT>(
            za::unique(slot->reach.data(), slot->reach.data() + slot->reach.size()) - slot->reach.data()));
        slot->filt = &filt;
        slot->end  = endRef;
        slot->best = out[*n - 1];
        ZA_MEMCPY(slot->endPt, endPt, sizeof(slot->endPt));
        slot->gen  = c.gen;
        slot->at   = now;
        a.pathBest = slot->best;
        ++shareStats.kept;
    }
    ++shareStats.full;
    shareStats.fullUs += (Sys_DoubleTime() - t0) * 1e6;
    return status;
}

// vr_nav_sharestats [reset]: the chasers' searches since the last reset (navshare): how many a frame, full or shared,
// their time and the repaths' causes.
void sharestats_f()
{
    ShareStats&  s        = shareStats;
    const double frames   = static_cast<double>(za::max(host_framecount - s.frame0, 1));
    const double searches = static_cast<double>(s.full + s.shared);
    Con_Printf(
        "vr_nav_sharestats: %.0f frames, %.2f searches a frame (%d full, %d of them partial; %d shared, %d fell "
        "back; %d islands kept); full %.1f us each, shared %.1f us each; %.4f ms a frame\n",
        frames,
        searches / frames,
        s.full,
        s.partial,
        s.shared,
        s.fellBack,
        s.kept,
        s.fullUs / static_cast<double>(za::max(s.full, 1)),
        s.sharedUs / static_cast<double>(za::max(s.shared, 1)),
        (s.fullUs + s.sharedUs) / 1000.0 / frames);
    Con_Printf(
        "vr_nav_sharestats: %d searches out of nodes (%d for a foe that can be reached); %d kept their way; %d floods, %.1f us "
        "each\n",
        s.outOfNodes,
        s.farOff,
        s.stayed,
        s.floods,
        s.floodUs / static_cast<double>(za::max(s.floods, 1)));
    if (!navState.ready)
    {
        return;
    }
    int                   chasing = 0, near[3]{};
    const progs::ServerVm vm;
    progs::forEachEdict(1,
                        [&](edict_t* e)
    {
        if (walker(e) && e->v.enemy && e->v.health > 0.f)
        {
            const float d = glm::length(feet(e) - feet(PROG_TO_EDICT(e->v.enemy)));
            ++chasing;
            near[0] += d < 256.f ? 1 : 0;
            near[1] += d < 512.f ? 1 : 0;
            near[2] += d < 1024.f ? 1 : 0;
        }
    });
    Con_Printf("vr_nav_sharestats: %d walkers after a foe: %d within 256 of it, %d within 512, %d within 1024\n",
               chasing,
               near[0],
               near[1],
               near[2]);
    Con_Printf("vr_nav_sharestats: repaths by cause:");
    for (int i = 0; i < repathWhys; ++i)
    {
        Con_Printf(" %s %d", repathWhyNames[i], s.why[i]);
    }
    Con_Printf("; %d intervals backed off\n", s.backedOff);
    const MoverStats& m = moverStats;
    Con_Printf("vr_nav_sharestats: movers refreshed %d times, %.1f us each; movers' polygons found %d, kept %d\n",
               m.runs,
               m.us / static_cast<double>(za::max(m.runs, 1)),
               m.queried,
               m.kept);
    Con_Printf("vr_nav_sharestats: classes' gen:");
    for (const NavClass& c : navState.classes)
    {
        Con_Printf(" %u", c.gen);
    }
    Con_Printf("\n");
    if (Cmd_Argc() > 1 && !q_strcasecmp(Cmd_Argv(1), "reset"))
    {
        s          = ShareStats{};
        moverStats = MoverStats{};
        s.frame0   = host_framecount;
        Con_Printf("vr_nav_sharestats: reset\n");
    }
}

// vr_nav_pathbench [times]: the last 64 chasers' path searches (as the mesh is now) run `times` times each (default 20)
// by Detour's findPath and by findPathQvr: the time a search each way and whether every result matched (a timing aid
// with no game noise).
void pathbench_f()
{
    if (!navState.ready || pathBench.count == 0)
    {
        Con_Printf("vr_nav_pathbench: no searches yet (a map with chasing walkers)\n");
        return;
    }
    const int times = Cmd_Argc() > 1 ? za::max(Q_atoi(Cmd_Argv(1)), 1) : 20;
    double    ms[2] = {0.0, 0.0};
    int       ran = 0, differed = 0, partial = 0;
    long long nodes = 0;
    for (int k = 0; k < pathBench.count; ++k)
    {
        const PathAsk& ask = pathBench.asks[k];
        NavClass*      c   = readyClass(ask.klass);
        if (!c || !c->mesh->isValidPolyRef(ask.start) || !c->mesh->isValidPolyRef(ask.end))
        {
            continue;
        }
        const dtQueryFilter& filt = ask.noLinks ? filterNoLinks : filter;
        dtPolyRef            out[2][maxPath];
        int                  n[2]      = {0, 0};
        dtStatus             status[2] = {0, 0};
        for (int way = 0; way < 2; ++way)
        {
            const double t0 = Sys_DoubleTime();
            for (int r = 0; r < times; ++r)
            {
                status[way] = way == 0
                                  ? c->query->findPath(ask.start, ask.end, ask.startPt, ask.endPt, &filt, out[0], &n[0], maxPath)
                                  : c->query->findPathQvr(ask.start, ask.end, ask.startPt, ask.endPt, &filt, out[1], &n[1], maxPath);
            }
            ms[way] += (Sys_DoubleTime() - t0) * 1000.0;
        }
        nodes += c->query->getNodePool()->getNodeCount();
        partial += dtStatusDetail(status[0], DT_PARTIAL_RESULT) ? 1 : 0;
        differed += status[0] != status[1] || n[0] != n[1] ||
                            ZA_MEMCMP(out[0], out[1], sizeof(dtPolyRef) * static_cast<za::SizeT>(n[0])) != 0
                        ? 1
                        : 0;
        ++ran;
    }
    const double per = static_cast<double>(za::max(ran * times, 1));
    Con_Printf(
        "vr_nav_pathbench: %d searches x %d (%d partial, %.0f nodes each): findPath %.1f us, findPathQvr %.1f us "
        "(%.2fx); %d differed\n",
        ran,
        times,
        partial,
        static_cast<double>(nodes) / static_cast<double>(za::max(ran, 1)),
        ms[0] * 1000.0 / per,
        ms[1] * 1000.0 / per,
        ms[1] > 0.0 ? ms[0] / ms[1] : 0.0,
        differed);
}

float steer(edict_t* ent, edict_t* goal)
{
    if (vr_nav.value == 0.f || !sv.active || !navState.ready || !ent || !goal || !walker(ent))
    {
        return -1.f;
    }
    ++navState.steers;
    NavClass* c = readyClass(classFor(ent, true));
    if (!c)
    {
        ++navState.fallbacks;
        return -1.f;
    }
    tickWorld();
    setCosts();
    const int       num   = NUM_FOR_EDICT(ent);
    Agent&          a     = navState.agents.of(ent); // (afresh when another monster took its number)
    const int       klass = static_cast<int>(c - navState.classes.data());
    const glm::vec3 pos = feet(ent), goalPos = feet(goal);
    const double    now = sv.qcvm.time;
    if (a.klass >= 0 && a.klass != klass)
        a = Agent{}; // links, refs and backoff belong to one mesh
    a.action = StepAction::walk;
    reachCheck(ent);
    crowdCheck();
    crowdNote(ent, a, pos, now);
    stuckLog(ent, a, pos, now);
    if (a.link)
    {
        if (a.klass == klass)
        {
            a.why       = whyLink;
            a.drawUntil = now + 1.0; // (its plan still drawn while it follows the link)
            return followLink(ent, a, *c, pos, now);
        }
        a.link = 0;
    }
    const dtQueryFilter& filt       = now < a.noLinksUntil ? filterNoLinks : filter;
    const int            goalNum    = NUM_FOR_EDICT(goal);
    const int            slotBefore = a.slot;
    const glm::vec3      aim        = approach(ent, *c, a, num, goalNum, pos, goalPos, now);
    const glm::vec3      startRc = toRc(pos), goalRc = toRc(aim);
    Projection&          standing = a.standing;
    const bool           moved    = standing.changed(filt, c->gen, startRc, vr_nav_climb.value);
    if ((moved || a.klass != klass) && !startPoly(*c, &startRc.x, 32.f, filt, &standing.ref, standing.point))
        standing.ref = 0;
    const dtPolyRef startRef = standing.ref;
    const float*    startPt  = standing.point;
    if (!startRef)
    {
        a.why = whyOffMesh;
        a.path.clear();
        ++navState.fallbacks;
        return -1.f;
    }
    int why = a.klass != klass || a.goal != EntRef{goal} || a.path.empty() || a.slot != slotBefore ? repathNew
              : glm::length(goalPos - a.goalAt) > vr_nav_repath_move.value                         ? repathMoved
              : now >= a.repathAt                                                                  ? repathTimer
                                                                                                   : -1;
    // navshare's backoff ended at once: the mesh changed (a door opened, a lift moved), it was hurt, or (once its plain
    // interval is over) it no longer sees its foe. It is back on its plain interval: it repaths now if that is over,
    // else when it ends (never sooner than without the backoff).
    if (why < 0 && a.unreachStreak > 0)
    {
        int cut = -1;
        if (c->gen != a.unreachGen)
        {
            cut = repathMesh;
        }
        else if (ent->v.health < a.healthAt)
        {
            cut = repathHurt;
        }
        else if (now >= a.repathBase && !a.sightChecked)
        {
            a.sightChecked = true;
            vec3_t eye, to;
            VectorAdd(ent->v.origin, ent->v.view_ofs, eye);
            VectorAdd(goal->v.origin, goal->v.view_ofs, to);
            if (SV_Move(eye, vec3_origin, vec3_origin, to, MOVE_NOMONSTERS, ent).fraction < 1.f)
            {
                cut = repathSight;
            }
        }
        if (cut >= 0)
        {
            a.unreachStreak = 0;
            a.unreachEnd    = 0;
            a.repathAt      = a.repathBase;
            why             = now >= a.repathBase ? cut : -1;
        }
    }
    int from = 0;
    if (why < 0)
    {
        from = -1;
        for (za::SizeT i = 0; i < a.path.size(); ++i)
        {
            if (a.path[i] == startRef)
            {
                from = static_cast<int>(i);
                break;
            }
        }
        why  = from < 0 ? repathOff : -1;
        from = za::max(from, 0);
    }
    if (why >= 0)
    {
        ++shareStats.why[why];
        const float goalExt[3] = {64.f, 96.f, 64.f};
        Projection& target     = c->lastTarget;
        if (target.changed(filt, c->gen, goalRc) &&
            dtStatusFailed(c->query->findNearestPoly(&goalRc.x, goalExt, &filt, &target.ref, target.point)))
            target.ref = 0;
        const dtPolyRef endRef = target.ref;
        if (!endRef)
        {
            a.why = whyNoPath;
            a.path.clear();
            ++navState.fallbacks;
            return -1.f;
        }
        float endPt[3]; // A partial path can move its end. Preserve the shared projection.
        ZA_MEMCPY(endPt, target.point, sizeof(endPt));
        dtPolyRef buf[maxPath];
        int       n = 0;
        (void)chaseSearch(*c, a, klass, startRef, endRef, startPt, endPt, filt, buf, &n);
        a.path.clear();
        a.path.emplaceBackRange(buf, static_cast<za::SizeT>(n));
        const auto index = static_cast<za::SizeT>(num);
        if (index >= c->tracked.size())
            c->tracked.resize(index + 1, 0);
        if (!c->tracked[index])
        {
            c->tracked[index] = 1;
            c->pathOwners.pushBack(num);
        }
        a.partial = n > 0 && buf[n - 1] != endRef;
        if (a.partial)
        {
            (void)c->query->closestPointOnPoly(buf[n - 1], endPt, endPt, nullptr); // (partial: as near as it gets)
        }
        ZA_MEMCPY(a.endRc, endPt, sizeof(a.endRc));
        a.klass  = klass;
        a.goal   = EntRef{goal};
        a.goalAt = goalPos;
        // Staggered: each monster's interval a little longer or shorter by its number.
        const float jitter = 0.75f + 0.5f * static_cast<float>((num * 37) % 64) / 64.f;
        const float base   = za::max(vr_nav_repath.value, 0.05f) * jitter;
        a.repathBase       = now + static_cast<double>(base);
        a.repathAt         = a.repathBase;
        // navshare's backoff: the same unreachable foe polygon again, the mesh unchanged: twice the last wait (up to
        // vr_nav_unreach_backoff_max; never under the plain interval). Anything else starts it again.
        const float backoffMax = vr_nav_unreach_backoff_max.value;
        if (a.partial && backoffMax > base)
        {
            a.unreachStreak  = a.unreachEnd == endRef && a.unreachGen == c->gen ? za::min(a.unreachStreak + 1, 8) : 0;
            a.unreachEnd     = endRef;
            a.unreachGen     = c->gen;
            a.healthAt       = ent->v.health;
            a.sightChecked   = false;
            const float wait = za::min(base * static_cast<float>(1 << a.unreachStreak), backoffMax);
            a.repathAt       = now + static_cast<double>(wait);
            shareStats.backedOff += a.unreachStreak > 0 ? 1 : 0;
        }
        else
        {
            a.unreachStreak = 0;
            a.unreachEnd    = 0;
        }
        from = 0;
        ++navState.paths;
    }
    if (a.path.empty())
    {
        a.why = whyNoPath;
        ++navState.fallbacks;
        return -1.f;
    }
    unsigned char flags[maxCorners];
    dtPolyRef     refs[maxCorners];
    int           nc = 0;
    (void)c->query->findStraightPath(startPt,
                                     a.endRc,
                                     a.path.data() + from,
                                     static_cast<int>(a.path.size()) - from,
                                     a.corners,
                                     flags,
                                     refs,
                                     &nc,
                                     maxCorners);
    a.cornerCount = nc;
    a.drawUntil   = now + 1.0;
    if (vr_nav_debug.value >= 2.f)
    {
        planToDraw(*c, a, startPt, from);
    }
    else
    {
        a.drawPts.clear();
    }
    // The first corner not yet reached (the first is where it stands).
    const float reached = za::max(vr_nav_corner_reached.value, 1.f);
    int         next    = -1;
    for (int i = 0; i < nc; ++i)
    {
        const glm::vec3 q = fromRc(&a.corners[i * 3]);
        if (glm::length(glm::vec2{q.x - pos.x, q.y - pos.y}) > reached)
        {
            next = i;
            break;
        }
    }
    a.next = next;
    // A teleporter's link begins a box's width before its start: the trigger takes the walker as its box touches it,
    // often before it reaches the corner (the trigger is wider than the mesh's way into it).
    if (next >= 0 && next + 1 < nc && (flags[next] & DT_STRAIGHTPATH_OFFMESH_CONNECTION) &&
        flatDist(pos, fromRc(&a.corners[next * 3])) < c->radius * 2.f + 32.f)
    {
        const dtMeshTile* tile = nullptr;
        const dtPoly*     poly = nullptr;
        if (dtStatusSucceed(c->mesh->getTileAndPolyByRef(refs[next], &tile, &poly)) && poly->getArea() == areaTele)
        {
            a.klass = klass;
            a.why   = whyLink;
            return beginLink(ent, a, *c, pos, now, refs[next], next);
        }
    }
    // At a link's start (a corner reached that begins one): the drop or ride begins (or the wait for the lift).
    for (int i = 0; i < (next < 0 ? nc : next); ++i)
    {
        if ((flags[i] & DT_STRAIGHTPATH_OFFMESH_CONNECTION) && i + 1 < nc)
        {
            a.klass = klass;
            a.why   = whyLink;
            return beginLink(ent, a, *c, pos, now, refs[i], i);
        }
    }
    a.waitLink = 0;
    // None left, or the goal straight ahead on the mesh: Quake's own chase (its melee range, its dodges). A slot
    // straight ahead is still walked to. Also when the path's end is only the mesh's nearest point to an aim off it
    // (him beside a button or door, whose polygons are blocked whole; a slot over such a floor) and the walker already
    // stands as near the aim as that end or nearer (off the mesh's eroded edge): steering back onto the mesh would only
    // turn it away from him, back and forth at the edge (vr_agrunt_test 12 by vrtesthall's buttons, 2026-11-12).
    const float endGap  = flatDist(fromRc(a.endRc), aim);
    const bool  pastEnd = endGap > c->radius + 16.f && flatDist(pos, aim) <= endGap + reached;
    if (next < 0 || pastEnd || ((flags[next] & DT_STRAIGHTPATH_END) && a.slot < 0))
    {
        a.why = whyEnd;
        ++navState.fallbacks;
        return -1.f;
    }
    a.why     = whySteered;
    a.lastYaw = slideYaw(ent, steerToward(*c, a, pos, next, nc, flags, num));
    // A raised lift's shaft a step ahead that it has no reason to go into (its path through it, or to a lift link that
    // starts at its edge): it stands at the edge, outside the margin, till the lift comes down (vr_navshaft.hpp).
    const float     r   = glm::radians(a.lastYaw);
    const glm::vec3 org = geom::vec(ent->v.origin);
    if (navshaft::blocks(ent, org + glm::vec3{glm::cos(r), glm::sin(r), 0.f} * 16.f) >= 0 && navshaft::blocks(ent, org) < 0)
    {
        a.action = StepAction::wait;
    }
    return a.lastYaw;
}

int action(const edict_t* ent)
{
    const Agent* const a = navState.agents.find(ent);
    return a ? static_cast<int>(a->action) : 0;
}

bool wantsRide(const edict_t* ent, const edict_t* mover)
{
    const Agent* const found = navState.agents.find(ent);
    if (!found || !mover)
    {
        return false;
    }
    const Agent& a = *found;
    return (a.link || a.waitLink) && a.linkArea == areaLift && a.phase < LinkPhase::leave && a.ride >= 0 &&
           rideMover(a.ride) == mover && moverAt(mover, a.board);
}

float obstacles(int what)
{
    return obstacleInfo(what);
}

float reach(edict_t* ent, edict_t* goal)
{
    if (vr_nav.value == 0.f || !sv.active || !navState.ready || !ent || !goal || !walker(ent))
        return -1.f;
    const int klass = classFor(ent, true);
    tickWorld();
    NavClass* c = readyClass(klass);
    if (!c)
        return -1.f;
    const glm::vec3 from = feet(ent), to = feet(goal);
    auto&           memo = c->lastReach;
    if (memo.frame == jobClock.frame && memo.gen == c->gen && memo.from == from && memo.to == to)
        return memo.result;
    setCosts();
    float      gap     = 0.f;
    bool       limited = false;
    const bool whole   = wholePath(ent, to, gap, &limited);
    memo               = {jobClock.frame, c->gen, from, to, whole ? 1.f : limited ? -1.f : 0.f};
    return memo.result;
}

int followPath(const edict_t* self, const glm::vec3& from, const glm::vec3& to, PathCorner* out, int max, bool& partial, bool doors)
{
    partial = false;
    if (vr_nav.value == 0.f || !sv.active || !navState.ready || !self || max < 2)
    {
        return -1;
    }
    NavClass* c = readyClass(classFor(self, true));
    if (!c)
    {
        return -1;
    }
    tickWorld();
    setCosts();
    // A player opens a door by walking at it: the polygons a door stands on are walked (a lift's too: he rides it).
    dtQueryFilter filt = filter;
    if (doors)
        filt.setExcludeFlags(0);
    const glm::vec3 startRc = toRc(from), goalRc = toRc(to);
    const float     goalExt[3] = {64.f, 96.f, 64.f};
    dtPolyRef       startRef = 0, endRef = 0;
    float           startPt[3], endPt[3];
    if (!startPoly(*c, &startRc.x, 48.f, filt, &startRef, startPt) ||
        dtStatusFailed(c->query->findNearestPoly(&goalRc.x, goalExt, &filt, &endRef, endPt)) || !endRef)
    {
        return 0;
    }
    dtPolyRef polys[maxPath];
    int       n = 0;
    (void)c->query->findPath(startRef, endRef, startPt, endPt, &filt, polys, &n, maxPath);
    if (n <= 0)
    {
        return 0;
    }
    partial = polys[n - 1] != endRef;
    if (partial)
    {
        (void)c->query->closestPointOnPoly(polys[n - 1], endPt, endPt, nullptr);
    }
    constexpr int maxStraight = 32;
    float         pts[maxStraight * 3];
    unsigned char flags[maxStraight];
    dtPolyRef     refs[maxStraight];
    int           nc = 0;
    (void)c->query->findStraightPath(startPt, endPt, polys, n, pts, flags, refs, &nc, za::min(maxStraight, max));
    int count = 0;
    for (int i = 0; i < nc && count < max; ++i)
    {
        PathCorner& pc                  = out[count++];
        pc.at                           = fromRc(&pts[i * 3]);
        pc.link                         = LinkKind::none;
        const dtMeshTile*          tile = nullptr;
        const dtPoly*              poly = nullptr;
        const dtOffMeshConnection* con  = nullptr;
        if (!(flags[i] & DT_STRAIGHTPATH_OFFMESH_CONNECTION) || !refs[i] || i + 1 >= nc ||
            dtStatusFailed(c->mesh->getTileAndPolyByRef(refs[i], &tile, &poly)) ||
            !(con = c->mesh->getOffMeshConnectionByRef(refs[i])))
        {
            continue;
        }
        // A link's start: what it is, and where the walk goes on from it (a teleporter's trigger, a lift's middle).
        const unsigned char area = poly->getArea();
        pc.link           = area == areaTele ? LinkKind::tele : area == areaLift ? LinkKind::ride : LinkKind::drop;
        const za::SizeT k = static_cast<za::SizeT>(con->userId) - 1;
        if (count < max && pc.link == LinkKind::tele && k < navState.geo.gates.size())
        {
            const Gate& g = navState.geo.gates[k];
            out[count++]  = {{(g.lo.x + g.hi.x) * 0.5f, (g.lo.y + g.hi.y) * 0.5f, pc.at.z}, LinkKind::tele};
        }
        else if (count < max && pc.link == LinkKind::ride)
        {
            const edict_t* m = rideMover(static_cast<int>(k));
            if (m)
            {
                const glm::vec3 mid = moverMiddle(m);
                out[count++]        = {{mid.x, mid.y, m->v.absmax[2]}, LinkKind::ride};
            }
        }
    }
    return count;
}

// vr_nav_teletest <name> <classnames> <gates|all> [angles] [distance] [seconds]: the teleporter walk-in metric. For each
// classname listed (comma-separated: the scene's walker of each, the last spawned), each gate listed (vr_nav_links'
// numbers, comma-separated, or all) and each of `angles` approaches (spread over 140 degrees in front of a thin
// trigger, round a pad), the walker is put `distance` (192) from the link's entry (nearer if that is off the mesh or
// out of sight of it), woken onto the player (standing past the destinations: the scene's start) and timed till it is
// through a teleporter, `seconds` (8) at most. Every other monster is held (not solid, not thinking) meanwhile. Stuck:
// the time it stood (moved under 8 units in a quarter second) by the trigger (within its box's width plus 64); a trial
// passes when it went through in time, stuck under 0.5 s. A `navtt|...` line a trial, a summary, the verdict line.
// [spread]: the approaches' spread in degrees (140; 170: along the wall nearly). [notes] 1: its link's steps (`nav: ...`)
// and a `navtt-step|...` line every quarter second (where, why, link, phase). [past] 1: the player is put past each trial's
// own destination (out of it the way Quake's teleport faces you, 64-160 on, on the mesh) instead of staying at the scene's
// start: a map with gates both ways (dm5) had him by one gate's own entry, so its walkers just ran at him. [past] 2: just
// past it (48 on), as if he walked there: the walker sees him through the gate, no trail through it (nav_tele_sight).
// The trial line's `sight`: the quarter-second samples the walker saw him through a gate (.vr_ai_gate).
struct TeleTest
{
    za::String      name;
    bool            armed = false;
    int             past  = 0; // 1 past the destination, 2 just past it in the walker's sight (placePastGate)
    za::Vector<int> walkers, gates;
    int             angles   = 5;
    float           distance = 192.f, seconds = 8.f, spread = 140.f;
    int             trial = -1, active = 0;
    double          since = 0.0, waitSince = -1.0, sampleTime = 0.0;
    glm::vec3       sampleAt{0.f};
    float           stuck = 0.f, angle = 0.f, dist = 0.f;
    int             telesAt = 0, begunAt = 0, backoffsAt = 0, backoffsStart = 0;
    double          startAt = 0.0; // (the scene's monsters started first: their delayed start functions, then held)
    bool            held    = false;
    int             trials = 0, through = 0, passed = 0, timedOut = 0, stuckTrials = 0, skipped = 0, untracked = 0;
    int walkedAt = 0, teleportedAt = 0, walked = 0, teleported = 0; // walked through the gate / Quake's teleport (portals)
    int seen = 0, seenTrials = 0; // quarter-second samples its walker saw him through a gate (.vr_ai_gate); trials with any
    glm::vec3 lastPos{0.f};
    double    timeSum = 0.0, timeWorst = 0.0, stuckSum = 0.0;
};
TeleTest teleTest;

void holdMonster(edict_t* e)
{
    e->v.nextthink = sv.qcvm.time + 1e6f;
    VR_EdictIndex_Thinks(e); // (SV_Physics's awake edicts)
    e->v.solid = SOLID_NOT;
    VectorCopy(vec3_origin, e->v.velocity);
    SV_LinkEdict(e, false);
}

void teletest_f()
{
    if (Cmd_Argc() < 4 || !sv.active || !navState.ready)
    {
        Con_Printf(
            "vr_nav_teletest <name> <classname[,classname...]> <gate[,gate...]|all> [angles 5] [distance 192] [seconds 8] [notes 0] [spread 140] [past 0]\n");
        return;
    }
    const progs::ServerVm vm;
    teleTest          = TeleTest{};
    teleTest.name     = Cmd_Argv(1);
    teleTest.angles   = Cmd_Argc() > 4 ? za::max(atoi(Cmd_Argv(4)), 1) : 5;
    teleTest.distance = Cmd_Argc() > 5 ? static_cast<float>(atof(Cmd_Argv(5))) : 192.f;
    teleTest.seconds  = Cmd_Argc() > 6 ? static_cast<float>(atof(Cmd_Argv(6))) : 8.f;
    // (Comma-separated: a classname's walker, the last spawned of it; a gate's index.)
    char list[256];
    q_strlcpy(list, Cmd_Argv(2), sizeof(list));
    for (char* s = list; s && *s;)
    {
        char* comma = ZA_STRCHR(s, ',');
        if (comma)
        {
            *comma = 0;
        }
        int last = 0;
        progs::forEachEdict(1,
                            [&](edict_t* e)
        {
            if (e->v.health > 0.f && e->v.classname && !ZA_STRCMP(PR_GetString(e->v.classname), s) &&
                (static_cast<int>(e->v.flags) & FL_MONSTER))
            {
                last = NUM_FOR_EDICT(e);
            }
        });
        if (last)
        {
            teleTest.walkers.pushBack(last);
        }
        else
        {
            Con_Printf("vr_nav_teletest: no %s\n", s);
        }
        s = comma ? comma + 1 : nullptr;
    }
    if (!ZA_STRCMP(Cmd_Argv(3), "all"))
    {
        for (za::SizeT i = 0; i < navState.geo.gates.size(); ++i)
        {
            teleTest.gates.pushBack(static_cast<int>(i));
        }
    }
    else
    {
        q_strlcpy(list, Cmd_Argv(3), sizeof(list));
        for (char* s = list; s && *s;)
        {
            const int g = atoi(s) - 1;
            if (g >= 0 && static_cast<za::SizeT>(g) < navState.geo.gates.size())
            {
                teleTest.gates.pushBack(g);
            }
            char* comma = ZA_STRCHR(s, ',');
            s           = comma ? comma + 1 : nullptr;
        }
    }
    teleTest.startAt       = sv.qcvm.time + 1.0;
    teleTest.armed         = true;
    teleTest.backoffsStart = navState.teleBackoffs;
    teleTestNotes          = Cmd_Argc() > 7 && atoi(Cmd_Argv(7)) != 0;
    teleTest.spread        = Cmd_Argc() > 8 ? static_cast<float>(atof(Cmd_Argv(8))) : 140.f;
    teleTest.past          = Cmd_Argc() > 9 ? atoi(Cmd_Argv(9)) : 0;
    Con_Printf("vr_nav_teletest %s: %d walkers, %d gates, %d angles\n",
               teleTest.name.cStr(),
               static_cast<int>(teleTest.walkers.size()),
               static_cast<int>(teleTest.gates.size()),
               teleTest.angles);
}

// [past]: the player put past the gate's destination: out of the link's end (`outRc`) the way Quake's teleport faces
// him (the destination's mangle), 160 on, nearer if that is off the mesh, in a wall or in a trigger; left where he is
// if none. `sight` (past 2): just past it instead (48 on, farther if that won't do: within a melee walker's slot ring
// of the gate), and he didn't come through the teleporter (no trail through it for the stealth AI): the walker sees him
// through the gate and chases him by sight (nav_tele_sight).
void placePastGate(edict_t* p, const NavClass& c, const Gate& gate, const float* outRc, bool sight)
{
    edict_t*  trigger = EDICT_NUM(gate.trigger);
    edict_t*  dest    = trigger->v.target ? findByTargetname(PR_GetString(trigger->v.target)) : nullptr;
    const int mangle  = progs::fields().mangle;
    const float yaw = glm::radians(dest ? (mangle >= 0 ? progs::fieldFloat(dest, mangle + 1) : dest->v.angles[1]) : 0.f);
    const glm::vec3 end       = fromRc(outRc), fwd{glm::cos(yaw), glm::sin(yaw), 0.f};
    const float     extent[3] = {24.f, 64.f, 24.f};
    dtQueryFilter   all;
    for (int k = 0; k < 4; ++k)
    {
        const float     d      = sight ? 48.f + 32.f * static_cast<float>(k) : 160.f - 32.f * static_cast<float>(k);
        const glm::vec3 wantRc = toRc(end + fwd * d);
        dtPolyRef       ref    = 0;
        float           near[3];
        if (dtStatusFailed(c.query->findNearestPoly(&wantRc.x, extent, &all, &ref, near)) || !ref)
        {
            continue;
        }
        const glm::vec3 q = fromRc(near);
        vec3_t          o;
        const glm::vec3 org = q + glm::vec3{0.f, 0.f, 1.f - p->v.mins[2]};
        // NOLINTNEXTLINE(clang-analyzer-security.ArrayBound): org is a vec3 (3 floats)
        VectorCopy(&org.x, o);
        const trace_t fit = SV_Move(o, p->v.mins, p->v.maxs, o, MOVE_NOMONSTERS, p);
        bool          ok  = flatDist(q, end + fwd * d) < 24.f && !fit.startsolid && !fit.allsolid;
        for (const Gate& other : navState.geo.gates)
        {
            const glm::vec3 lo = org + geom::vec(p->v.mins) - 8.f, hi = org + geom::vec(p->v.maxs) + 8.f;
            ok = ok && !(lo.x < other.hi.x && hi.x > other.lo.x && lo.y < other.hi.y && hi.y > other.lo.y &&
                         lo.z < other.hi.z && hi.z > other.lo.z);
        }
        if (ok)
        {
            VectorCopy(o, p->v.origin);
            VectorCopy(vec3_origin, p->v.velocity);
            SV_LinkEdict(p, false);
            // (As teleport_touch tells the stealth AI: his trail goes through this teleporter, so the walker woken onto
            // him unseen follows it, vr_stealth_chase_tele, rather than hunting where he was last seen.)
            const func_t fn = sight ? 0 : progs::findFunction("VR_Stealth_Teleported");
            if (fn)
            {
                const progs::ServerVm vm;
                const int             oldSelf = pr_global_struct->self;
                pr_global_struct->time        = sv.qcvm.time;
                G_INT(OFS_PARM0)              = EDICT_TO_PROG(p);
                G_INT(OFS_PARM1)              = EDICT_TO_PROG(trigger);
                PR_ExecuteProgram(fn);
                pr_global_struct->self = oldSelf;
            }
            return;
        }
    }
}

// The next trial's walker placed and woken (false: none to place this trial, or its class still building).
bool teleTrialStart()
{
    TeleTest&   t         = teleTest;
    const int   perWalker = static_cast<int>(t.gates.size()) * t.angles;
    edict_t*    e         = EDICT_NUM(t.walkers[static_cast<za::SizeT>(t.trial / perWalker)]);
    const Gate& gate      = navState.geo.gates[static_cast<za::SizeT>(
        t.gates[static_cast<za::SizeT>((t.trial / t.angles) % static_cast<int>(t.gates.size()))])];
    const int   k         = t.trial % t.angles;
    const char* klass     = PR_GetString(e->v.classname);
    NavClass*   c         = readyClass(classFor(e, true));
    if (!c)
    {
        if (t.waitSince < 0.0)
        {
            t.waitSince = sv.qcvm.time;
        }
        if (sv.qcvm.time - t.waitSince < 30.0)
        {
            return false; // (its class's mesh still building)
        }
    }
    t.waitSince = -1.0;
    float     in[3], out[3];
    const int why = c ? teleEnds(settingsNow(), *c, *c->query, gate, in, out) : 9;
    if (why != 0 || e->v.health <= 0.f)
    {
        Con_Printf("navtt|%s|gate %d|skipped (%s %d)\n",
                   klass,
                   static_cast<int>(&gate - navState.geo.gates.data()) + 1,
                   why == 9   ? "no mesh"
                   : why != 0 ? "no link for it: vr_nav_links reason"
                              : "dead",
                   why);
        ++t.skipped;
        return false;
    }
    const glm::vec3 entry = fromRc(in);
    const GateFace  f     = gateFace(gate, entry);
    t.angle = f.faced
                  ? (t.angles > 1 ? -0.5f * t.spread + t.spread * static_cast<float>(k) / static_cast<float>(t.angles - 1)
                                  : 0.f)
                  : 360.f * static_cast<float>(k) / static_cast<float>(t.angles);
    const float     ar = glm::radians(t.angle);
    const glm::vec2 back{-f.n.x, -f.n.y};
    const glm::vec2 dir{back.x * glm::cos(ar) - back.y * glm::sin(ar), back.x * glm::sin(ar) + back.y * glm::cos(ar)};
    const float     extent[3] = {24.f, 64.f, 24.f};
    dtQueryFilter   all;
    bool            placed = false;
    glm::vec3       org{0.f};
    for (int tries = 0; tries < 4 && !placed; ++tries)
    {
        t.dist                 = t.distance * (1.f - 0.2f * static_cast<float>(tries));
        const glm::vec3 want   = entry + glm::vec3{dir.x, dir.y, 0.f} * t.dist;
        const glm::vec3 wantRc = toRc(want);
        dtPolyRef       ref    = 0;
        float           near[3];
        if (dtStatusFailed(c->query->findNearestPoly(&wantRc.x, extent, &all, &ref, near)) || !ref)
        {
            continue;
        }
        const glm::vec3 q = fromRc(near);
        org               = q + glm::vec3{0.f, 0.f, 1.f - e->v.mins[2]};
        vec3_t o, eye, to;
        // NOLINTNEXTLINE(clang-analyzer-security.ArrayBound): org is a vec3 (3 floats)
        VectorCopy(&org.x, o);
        const trace_t   fit  = SV_Move(o, e->v.mins, e->v.maxs, o, MOVE_NOMONSTERS, e);
        const glm::vec3 from = q + glm::vec3{0.f, 0.f, 24.f}, at = entry + glm::vec3{0.f, 0.f, 24.f};
        VectorCopy(&from.x, eye);
        VectorCopy(&at.x, to);
        const trace_t sight = SV_Move(eye, vec3_origin, vec3_origin, to, MOVE_NOMONSTERS, e);
        placed              = flatDist(q, want) < 24.f && !fit.startsolid && !fit.allsolid && sight.fraction >= 1.f;
        for (const Gate& other : navState.geo.gates) // (not in a teleporter's trigger: it would go at once)
        {
            const glm::vec3 lo = org + geom::vec(e->v.mins) - 8.f, hi = org + geom::vec(e->v.maxs) + 8.f;
            placed = placed && !(lo.x < other.hi.x && hi.x > other.lo.x && lo.y < other.hi.y && hi.y > other.lo.y &&
                                 lo.z < other.hi.z && hi.z > other.lo.z);
        }
    }
    if (!placed)
    {
        Con_Printf("navtt|%s|gate %d|angle %.0f|skipped (no floor in sight of the entry)\n",
                   klass,
                   static_cast<int>(&gate - navState.geo.gates.data()) + 1,
                   t.angle);
        ++t.skipped;
        return false;
    }
    navState.agents.of(e) = Agent{};
    VectorCopy(&org.x, e->v.origin);
    VectorCopy(vec3_origin, e->v.velocity);
    e->v.angles[1] = yawTo(org, entry);
    e->v.solid     = SOLID_SLIDEBOX;
    SV_LinkEdict(e, true);
    edict_t* p = progs::playerBySlot(0);
    if (p && t.past)
    {
        placePastGate(p, *c, gate, out, t.past == 2);
    }
    const func_t found = progs::findFunction("FoundTarget");
    if (p && found)
    {
        const progs::ServerVm vm;
        const int             oldSelf = pr_global_struct->self;
        e->v.enemy                    = EDICT_TO_PROG(p);
        pr_global_struct->self        = EDICT_TO_PROG(e);
        pr_global_struct->time        = sv.qcvm.time;
        PR_ExecuteProgram(found);
        pr_global_struct->self = oldSelf;
    }
    e->v.nextthink = za::min(e->v.nextthink, static_cast<float>(sv.qcvm.time) + 0.1f);
    t.active       = NUM_FOR_EDICT(e);
    t.since = t.sampleTime = sv.qcvm.time;
    t.sampleAt = t.lastPos = feet(e);
    t.stuck                = 0.f;
    t.seen                 = 0;
    t.telesAt              = navState.teles;
    t.begunAt              = navState.telesBegun;
    t.backoffsAt           = navState.teleBackoffs;
    portals::monsterCrossings(t.walkedAt, t.teleportedAt);
    return true;
}

// The world going (finishLoads): a test still running ends unreported (its walkers' edict numbers, gate indices and
// the server's time are the old map's; a scene's runall moves on before nav_tele_metric's trials end).
void disarmTests()
{
    const auto drop = [](bool& armed, const za::String& name)
    {
        if (armed)
        {
            Con_Printf("nav: %s: abandoned at the map change\n", name.cStr());
            armed = false;
        }
    };
    drop(reachTest.armed, reachTest.name);
    drop(teleTest.armed, teleTest.name);
    if (crowdTest.armed)
    {
        Con_Printf("nav: crowdtest: abandoned at the map change\n");
        crowdTest.armed = false;
    }
}

void teleTestTick()
{
    TeleTest& t = teleTest;
    if (!t.armed)
    {
        return;
    }
    const int total = static_cast<int>(t.walkers.size() * t.gates.size()) * t.angles;
    if (sv.qcvm.time < t.startAt)
    {
        return;
    }
    if (!t.held)
    {
        t.held = true;
        progs::forEachEdict(1,
                            [](edict_t* e)
        {
            if ((static_cast<int>(e->v.flags) & FL_MONSTER) && e->v.health > 0.f)
            {
                holdMonster(e);
            }
        });
    }
    if (!t.active)
    {
        if (t.waitSince < 0.0)
        {
            ++t.trial;
        }
        if (t.trial >= total)
        {
            t.armed       = false;
            teleTestNotes = false;
            Con_Printf(
                "teletest %s: %d trials (%d skipped): %d through (%d without its link; mean %.2f s, worst %.2f s), "
                "%d timed out; %d stuck (stood 0.5 s or more by a trigger; %.1f s in all), %d back-offs; "
                "%d walked through the gate, %d by Quake's teleport; %d saw him through a gate\n",
                t.name.cStr(),
                t.trials,
                t.skipped,
                t.through,
                t.untracked,
                t.through ? t.timeSum / t.through : 0.0,
                t.timeWorst,
                t.timedOut,
                t.stuckTrials,
                t.stuckSum,
                navState.teleBackoffs - t.backoffsStart,
                t.walked,
                t.teleported,
                t.seenTrials);
            testkit::verdict(t.name.cStr(), t.passed, t.trials - t.passed);
            return;
        }
        (void)teleTrialStart();
        return;
    }
    edict_t*        e    = EDICT_NUM(t.active);
    const NavClass* c    = readyClass(classFor(e, false));
    const glm::vec3 pos  = feet(e);
    const Gate&     gate = navState.geo.gates[static_cast<za::SizeT>(
        t.gates[static_cast<za::SizeT>((t.trial / t.angles) % static_cast<int>(t.gates.size()))])];
    const double    now  = sv.qcvm.time;
    if (now - t.sampleTime >= 0.25)
    {
        const float r  = c ? c->radius : 16.f;
        const float gx = za::max(za::max(gate.lo.x - pos.x, pos.x - gate.hi.x), 0.f);
        const float gy = za::max(za::max(gate.lo.y - pos.y, pos.y - gate.hi.y), 0.f);
        if (flatDist(pos, t.sampleAt) < 8.f && glm::length(glm::vec2{gx, gy}) < r * 2.f + 64.f)
        {
            t.stuck += static_cast<float>(now - t.sampleTime);
        }
        t.sampleAt   = pos;
        t.sampleTime = now;
        t.seen += progs::fieldFloatOr(e, progs::fields().vr_ai_gate, 0.f) > 0.f ? 1 : 0;
        if (teleTestNotes)
        {
            // (why 0 / no agent: not steering by the navmesh: Quake's own chase, or a goal other than its enemy, such
            // as the stealth AI's trail marker.)
            const Agent    none{};
            const Agent*   kept = navState.agents.find(static_cast<int>(t.active));
            const Agent&   a    = kept ? *kept : none;
            const edict_t* goal = PROG_TO_EDICT(e->v.goalentity);
            Con_Printf("navtt-step|%.2f|%.0f %.0f %.0f|why %d|link %d|phase %d|yaw %.0f|next %d of %d|think %.2f|goal %s %.0f %.0f %.0f\n",
                       now - t.since,
                       pos.x,
                       pos.y,
                       pos.z,
                       a.why,
                       a.link ? static_cast<int>(a.linkArea) : 0,
                       static_cast<int>(a.phase),
                       a.lastYaw,
                       a.next,
                       a.cornerCount,
                       e->v.nextthink - static_cast<float>(now),
                       e->v.goalentity == e->v.enemy ? "enemy"
                       : goal->v.classname           ? PR_GetString(goal->v.classname)
                                                     : "-",
                       goal->v.origin[0],
                       goal->v.origin[1],
                       goal->v.origin[2]);
        }
    }
    // Through: its link followed to the end, or teleported all the same (a jump of more than 64 in a frame: the trigger
    // took it before it began the link, or after it gave it up).
    const bool jumped  = flatDist(pos, t.lastPos) > 64.f;
    t.lastPos          = pos;
    const bool through = navState.teles > t.telesAt || jumped;
    if (!through && now - t.since < static_cast<double>(t.seconds) && e->v.health > 0.f)
    {
        return;
    }
    if (jumped && navState.telesBegun == t.begunAt)
    {
        ++t.untracked;
    }
    const double took = now - t.since;
    ++t.trials;
    t.through += through ? 1 : 0;
    t.timedOut += through ? 0 : 1;
    t.timeSum += through ? took : 0.0;
    t.timeWorst = through ? za::max(t.timeWorst, took) : t.timeWorst;
    t.stuckTrials += t.stuck >= 0.5f ? 1 : 0;
    t.stuckSum += static_cast<double>(t.stuck);
    t.passed += through && t.stuck < 0.5f ? 1 : 0;
    t.seenTrials += t.seen > 0 ? 1 : 0;
    int walkedNow = 0, teleportedNow = 0;
    portals::monsterCrossings(walkedNow, teleportedNow);
    const char* how = teleportedNow != t.teleportedAt ? "teleport" : walkedNow != t.walkedAt ? "walked" : "-";
    t.walked += walkedNow != t.walkedAt && teleportedNow == t.teleportedAt ? 1 : 0;
    t.teleported += teleportedNow != t.teleportedAt ? 1 : 0;
    // (sight: the quarter-second samples it saw him through a gate, vr_portal_ai.qc's .vr_ai_gate)
    Con_Printf("navtt|%s|gate %d|angle %.0f|dist %.0f|%s %.2f s|%s|stuck %.2f s|back-offs %d|sight %d|at %.0f %.0f %.0f\n",
               PR_GetString(e->v.classname),
               static_cast<int>(&gate - navState.geo.gates.data()) + 1,
               t.angle,
               t.dist,
               through ? "through" : "NOT through",
               took,
               how,
               t.stuck,
               navState.teleBackoffs - t.backoffsAt,
               t.seen,
               pos.x,
               pos.y,
               pos.z);
    holdMonster(e);
    t.active = 0;
}

void countFrame()
{
    ++jobClock.frame;
    jobClock.jobFrame.storeRelaxed(jobClock.frame);
}

void serverFrame()
{
    navshaft::testFrame(); // (vr_shaft_crushtest under way: with vr_nav 0 too)
    if (vr_nav.value != 0.f && sv.active && navState.ready)
    {
        // Publish builds and cache hits at the same server boundary, before any mover or tile work.
        for (NavClass& c : navState.classes)
        {
            if (c.published || jobClock.frame < c.due || (c.pending && !landsNow(c.job, c.due, "its build", c)))
                continue;
            joinClass(c);
            c.published       = true;
            navState.moversAt = 0.0;
        }
        tickWorld();
        // (The reach test each frame too: a walker biting or shooting him doesn't steer.)
        if (reachTest.armed && !reachTest.only.empty())
        {
            progs::forEachEdict(1,
                                [](edict_t* e)
            {
                if (reachTest.armed && e->v.health > 0.f && e->v.classname &&
                    !ZA_STRCMP(PR_GetString(e->v.classname), reachTest.only.cStr()))
                {
                    reachCheck(e);
                }
            });
        }
        reachCheck(nullptr);
        teleTestTick();
        settleTick();
    }
}

void debugDraw(const glm::vec3& view)
{
    if (vr_nav_debug.value == 0.f || !sv.active || !navState.ready || navState.classes.empty())
    {
        return;
    }
    const progs::ServerVm vm; // (the view's draws run with the client's VM current)
    // Which class: the setting's, else the nearest walker's.
    int klass = static_cast<int>(vr_nav_debug_class.value);
    if (klass < 0)
    {
        float best = 1e30f;
        klass      = 0;
        progs::forEachEdict(1,
                            [&](edict_t* e)
        {
            if (walker(e))
            {
                const float d = glm::length(geom::vec(e->v.origin) - view);
                const int   k = classFor(e, false);
                if (k >= 0 && d < best)
                {
                    best  = d;
                    klass = k;
                }
            }
        });
    }
    NavClass* c = readyClass(klass);
    if (!c)
    {
        return;
    }
    const float     range = vr_nav_debug_range.value;
    const glm::vec3 lift{0.f, 0.f, 2.f};
    // The props cut out of the mesh: each one's outline at its foot and its top, joined at the corners (purple).
    const glm::vec4 purple{0.75f, 0.3f, 1.f, 1.f};
    for (const PropTrack& p : navState.props)
    {
        if (!p.marked || glm::length(p.markOrigin - view) > range)
        {
            continue;
        }
        const Obstacle& o = p.mark;
        for (int k = 0; k < o.count; ++k)
        {
            const int       j = (k + 1) % o.count;
            const glm::vec3 a{o.xy[k * 2], o.xy[k * 2 + 1], o.zlo + 2.f}, b{o.xy[j * 2], o.xy[j * 2 + 1], o.zlo + 2.f};
            const glm::vec3 up{0.f, 0.f, o.zhi - o.zlo};
            lines::sceneLine(a, b, 2.f, purple, purple);
            lines::sceneLine(a + up, b + up, 1.5f, purple, purple);
            lines::sceneLine(a, a + up, 1.f, purple, purple);
        }
    }
    // The runtime brushes' obstacles (M3), drawn as the props' are: the footprints cut out of the mesh (green, to tell
    // them from the props' purple).
    const glm::vec4 brushGreen{0.35f, 0.95f, 0.45f, 1.f};
    for (const BrushObstacle& bo : navState.brushObs)
    {
        const Obstacle& o = bo.mark;
        const glm::vec3 mid{(o.lo.x + o.hi.x) * 0.5f, (o.lo.y + o.hi.y) * 0.5f, (o.zlo + o.zhi) * 0.5f};
        if (glm::length(mid - view) > range)
        {
            continue;
        }
        for (int k = 0; k < o.count; ++k)
        {
            const int       j = (k + 1) % o.count;
            const glm::vec3 a{o.xy[k * 2], o.xy[k * 2 + 1], o.zlo + 2.f}, b{o.xy[j * 2], o.xy[j * 2 + 1], o.zlo + 2.f};
            const glm::vec3 up{0.f, 0.f, o.zhi - o.zlo};
            lines::sceneLine(a, b, 2.f, brushGreen, brushGreen);
            lines::sceneLine(a + up, b + up, 1.5f, brushGreen, brushGreen);
            lines::sceneLine(a, a + up, 1.f, brushGreen, brushGreen);
        }
    }
    for (int t = 0; t < c->mesh->getMaxTiles(); ++t)
    {
        const dtMeshTile* tile = static_cast<const dtNavMesh*>(c->mesh)->getTile(t);
        if (!tile || !tile->header)
        {
            continue;
        }
        const glm::vec3 tlo = fromRc(tile->header->bmin), thi = fromRc(tile->header->bmax);
        const glm::vec3 near = glm::clamp(view, glm::min(tlo, thi), glm::max(tlo, thi));
        if (glm::length(near - view) > range)
        {
            continue;
        }
        const dtPolyRef base = c->mesh->getPolyRefBase(tile);
        for (int p = 0; p < tile->header->polyCount; ++p)
        {
            const dtPoly& poly = tile->polys[p];
            if (poly.getType() != DT_POLYTYPE_GROUND || poly.vertCount < 3)
            {
                continue;
            }
            const glm::vec3 v0 = fromRc(&tile->verts[poly.verts[0] * 3]) + lift;
            if (glm::length(v0 - view) > range)
            {
                continue;
            }
            unsigned short f = 0;
            (void)c->mesh->getPolyFlags(base | static_cast<dtPolyRef>(p), &f);
            const unsigned char area = poly.getArea();
            glm::vec4 col = (f & flagBlocked)    ? glm::vec4{0.9f, 0.1f, 0.1f, 0.45f}
                            : area == areaWater  ? glm::vec4{0.1f, 0.3f, 0.9f, 0.4f}
                            : area == areaSlime  ? glm::vec4{0.3f, 0.9f, 0.1f, 0.4f}
                            : area == areaLava   ? glm::vec4{1.f, 0.5f, 0.05f, 0.45f}
                            : area == areaNarrow ? glm::vec4{0.85f, 0.85f, 0.2f, 0.3f}
                            : area == areaShaftLive ? glm::vec4{0.95f, 0.3f, 0.6f, 0.45f} // (a raised lift's shaft: pink)
                            : area == areaShaft ? glm::vec4{0.6f, 0.4f, 0.8f, 0.3f}
                                                : glm::vec4{0.1f, 0.75f, 0.7f, 0.3f};
            const glm::vec4 edge{col.r * 0.5f, col.g * 0.5f, col.b * 0.5f, 0.9f};
            glm::vec3       prev = fromRc(&tile->verts[poly.verts[poly.vertCount - 1] * 3]) + lift;
            for (int k = 0; k < poly.vertCount; ++k)
            {
                const glm::vec3 v = fromRc(&tile->verts[poly.verts[k] * 3]) + lift;
                if (k >= 2)
                {
                    lines::triangle(v0, fromRc(&tile->verts[poly.verts[k - 1] * 3]) + lift, v, col);
                }
                lines::sceneLine(prev, v, 0.8f, edge, edge);
                prev = v;
            }
        }
        // Its links: a drop orange (out over the ledge, then down), a lift's or train's ride magenta.
        for (int k = 0; k < tile->header->offMeshConCount; ++k)
        {
            const dtOffMeshConnection& con = tile->offMeshCons[k];
            const glm::vec3            a = fromRc(&con.pos[0]) + lift, b = fromRc(&con.pos[3]) + lift;
            if (glm::length(a - view) > range)
            {
                continue;
            }
            if (tile->polys[con.poly].getArea() == areaDrop)
            {
                const glm::vec4 orange{1.f, 0.55f, 0.1f, 1.f};
                const glm::vec3 over{b.x, b.y, a.z};
                lines::sceneLine(a, over, 2.f, orange, orange);
                lines::sceneLine(over, b, 2.f, orange, orange);
            }
            else if (tile->polys[con.poly].getArea() == areaTele)
            {
                // A teleporter's: a cyan post at its entry and at its destination, a thin line between (across the map).
                const glm::vec4 cyan{0.1f, 0.9f, 0.95f, 1.f};
                const glm::vec3 up{0.f, 0.f, 48.f};
                lines::sceneLine(a, a + up, 3.f, cyan, cyan);
                lines::sceneLine(b, b + up, 3.f, cyan, cyan);
                lines::sceneLine(a + up, b + up, 1.f, cyan, cyan);
            }
            else
            {
                const glm::vec4 magenta{0.9f, 0.2f, 0.9f, 1.f};
                lines::sceneLine(a, b, 3.f, magenta, magenta);
            }
        }
    }
    if (vr_nav_debug.value < 2.f)
    {
        return;
    }
    const glm::vec4 yellow{1.f, 0.9f, 0.1f, 1.f}, white{1.f, 1.f, 1.f, 1.f}, cyan{0.1f, 0.9f, 0.95f, 1.f};
    for (int n = 1; n < navState.agents.end(); ++n)
    {
        const Agent* const found = navState.agents.find(n);
        if (!found || found->drawUntil < sv.qcvm.time || found->cornerCount < 2)
        {
            continue;
        }
        const Agent&    a = *found;
        const glm::vec3 up{0.f, 0.f, 6.f};
        // Its whole plan (planToDraw): yellow on the mesh and along drops and rides; a teleporter's yellow to the
        // trigger's middle (where it walks in), then a dashed cyan jump to the destination, yellow on from there.
        for (za::SizeT i = 0; i + 1 < a.drawPts.size(); ++i)
        {
            const glm::vec3 p = glm::vec3{a.drawPts[i]} + up, q = glm::vec3{a.drawPts[i + 1]} + up;
            const int       gi = static_cast<int>(a.drawPts[i].w) - 1;
            if (gi < 0 || static_cast<za::SizeT>(gi) >= navState.geo.gates.size())
            {
                lines::sceneLine(p, q, 2.f, yellow, yellow);
                continue;
            }
            const Gate&     g = navState.geo.gates[static_cast<za::SizeT>(gi)];
            const glm::vec3 mid{(g.lo.x + g.hi.x) * 0.5f, (g.lo.y + g.hi.y) * 0.5f, p.z};
            lines::sceneLine(p, mid, 2.f, yellow, yellow);
            const glm::vec3 jump   = q - mid;
            const float     len    = glm::length(jump);
            const int       dashes = za::clamp(static_cast<int>(len / 24.f), 1, 256);
            for (int k = 0; k < dashes; ++k)
            {
                const float t0 = static_cast<float>(k) / static_cast<float>(dashes);
                const float t1 = (static_cast<float>(k) + 0.55f) / static_cast<float>(dashes);
                lines::sceneLine(mid + jump * t0, mid + jump * t1, 2.f, cyan, cyan);
            }
        }
        if (a.drawPts.empty())
        {
            for (int i = 0; i + 1 < a.cornerCount; ++i)
            {
                lines::sceneLine(fromRc(&a.corners[i * 3]) + up, fromRc(&a.corners[(i + 1) * 3]) + up, 2.f, yellow, yellow);
            }
        }
        if (a.next >= 0)
        {
            const glm::vec3 n = fromRc(&a.corners[a.next * 3]) + up;
            lines::sceneLine(n, n + glm::vec3{0.f, 0.f, 24.f}, 3.f, white, white);
        }
    }
    // The crowd test's stalls (this one's or the last one's): a post by cause, red another monster in the way, blue a
    // wall, green a ledge, black in a wall, purple no chase, grey the rest.
    for (const glm::vec4& s : crowdTest.stallAt)
    {
        const int       c   = static_cast<int>(s.w);
        const glm::vec4 col = c == causeMonster   ? glm::vec4{1.f, 0.1f, 0.1f, 1.f}
                              : c == causeWall    ? glm::vec4{0.2f, 0.4f, 1.f, 1.f}
                              : c == causeLedge   ? glm::vec4{0.1f, 0.9f, 0.1f, 1.f}
                              : c == causeInSolid ? glm::vec4{0.f, 0.f, 0.f, 1.f}
                              : c == causeNoChase ? glm::vec4{0.6f, 0.2f, 0.9f, 1.f}
                                                  : glm::vec4{0.6f, 0.6f, 0.6f, 1.f};
        const glm::vec3 p{s};
        lines::sceneLine(p, p + glm::vec3{0.f, 0.f, 48.f}, 4.f, col, col);
    }
}

za::SizeT geometryBytes()
{
    return mem::memberBytes(navState.geo);
}

} // namespace qvr::nav
