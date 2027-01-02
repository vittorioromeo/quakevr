// vr_geomod_water.hpp -- the carved world's floods (geomodwater; docs/vr-port/DEFORMATION.md, "Path 3", floods): a
// crater (vr_geomod.cpp, vr_blastcarve.cpp) that breaks into a liquid (water, slime, lava: the map's liquid leaves)
// fills with it, the part connected to it below that liquid's surface. The flood is worked out from the carved world
// alone, so a server, a remote client's replica (vr_geomod_net.cpp) and a saved game's load all have the same one with
// nothing sent or saved: the carved space (inside the promoted boxes, solid as the map was compiled, in no world piece)
// on a grid of 8-unit cells, flooded from each cell that meets a liquid, through the carved cells whose middle is below
// that liquid's surface (the height its compiled contents reach over the breach). A point is the liquid's where its
// cell is flooded (or, solid as compiled, a flooded cell's neighbour) and it is below the surface: the server's
// contents (swimming, waterlevel, slime and lava's damage), the clients' prediction and their view (the underwater fog,
// tint and warp). Its surface is drawn at the liquid's height with the liquid's own texture and alignment: the
// promoted world brushes' sections at that height less the world pieces' (the crater's exact outline), both ways up,
// as brush models in runtime brush slots (vr_brushes.cpp), drawn by the brush models' liquid pass. A new flood rises
// from its lowest cell to the surface over riseSeconds (its contents with it), the server splashing at the breach with
// the water's sloshing sounds while it rises; a saved game's comes back settled. A flood whose carved space meets the
// map's own air below the surface (a wall blasted through into a lower room) runs out there: a finite pool's water goes
// down to that lip, the lowest such opening's bottom, and the rest of it lies in the lower room; an endless one's (an
// ocean) fills the room up to its own level. The liquid spills over the lip (splashes and sloshes for a few seconds).
// Worked out on the job pool from lists taken on the main thread when the carved world changed (the boxes,
// the promoted brushes' faces, the world pieces), applied a frame or more later (the rise hides it; a loaded game's at
// once): the same lists, the same floods, on the server and every replica. Without a liquid in a promoted box nothing
// is done (a box's liquid test, the map's BSP walked over it). (geomodwater3) A liquid roofed where it is met (a floor
// sunk into a pool: its compiled top is the floor's underside) has its nearest open surface's level, so a floor blasted
// through over it fills to the pool's surface; a floor whose underside is the liquid's top (lids) gets that surface
// drawn in its crater, nothing flooded.

#pragma once

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/String/String.hpp"

#include <glm/vec2.hpp>
#include <glm/vec3.hpp>

struct qmodel_s;
struct texture_s;

namespace qvr
{
class WorldStep;
}

namespace qvr::geomodwater
{

// Server frame end (vr_server.cpp): the floods worked out again after the carved world changed; the rising floods'
// splashes and sounds (sent to every client).
void serverFrame();
// A drawn frame (vr_view.cpp): a remote client's floods worked out again and the surfaces' models made; then added to
// the current seat's scene.
void step(const WorldStep& now, bool hasWorld);
void addToScene();

// The liquid a flood has at p (`c`: the carved world's contents there -- CONTENTS_EMPTY in a crater, or the compiled
// leaf's CONTENTS_SOLID for a view in one: VR_LiquidContents), else `c`. Cheap without a flood.
[[nodiscard]] int  contents(const float* p, int c);
[[nodiscard]] bool mayAffectColumn(float x, float y, float zlo, float zhi);
// ... and a box (mayAffectColumn for each of its columns: Box3D's one check for a whole ragdoll).
[[nodiscard]] bool mayAffectBox(const glm::vec3& lo, const glm::vec3& hi);
[[nodiscard]] int  settledContents(const float* p, int c);

// Whether a compiled BSP liquid surface at `p` belongs to a promoted finite pool now drawn dynamically.
[[nodiscard]] bool suppressedPoint(const glm::vec3& p);

// Server liquidEntry: shorten the segment's first crossing fraction to a nearer flood surface, if any.
// The compiled BSP cannot see the air and liquid inside a carved solid.
[[nodiscard]] bool surfaceCrossing(const glm::dvec3& from, const glm::dvec3& delta, double& fraction);

void finishLoads(); // Join the flood solver before releasing its source world.
// A saved game's carved world back (vr_geomod.cpp restoreAfterLoad): the next floods worked out are settled (no rise).
void settleNext();
// The brush buffers made again (VR_RuntimeBrushesUpload): the surfaces' slots written again.
void reupload();
// Whether `m` is a flood surface's model (the runtime brushes' own passes leave it out as theirs).
[[nodiscard]] bool isFloodModel(const struct qmodel_s* m);

// (geomodwater2) The settled floods' surface polygons for the liquids' wave mesh (vr_water.cpp syncFloods): one way
// up each (the mesh adds the other), at the liquid's level, with its texture and its rise; meshGeneration changes each
// time they do (a working out applied, a rise settled, a reset), meshEpoch each time the rises are numbered anew.
struct MeshFace
{
    za::Vector<glm::vec3> poly;
    const ::texture_s*    tex         = nullptr;
    int                   contents    = 0;
    int                   rise        = 0;   // >= 0: state.rises[rise]; <= -2: state.drainSheets[-(rise + 2)]
    int                   openingLeaf = 0;   // a PVS leaf for the entire carved opening, even deep in compiled solid
    float                 zMin        = 0.f; // lowest Z of this rise/drain transition (for PVS leaf gathering)
    float                 zMax        = 0.f; // highest Z of this rise/drain transition
};
void meshFaces(za::Vector<MeshFace>& out);
// One number for all the wave mesh takes of the floods, `faces` its meshFaces: the same number, the same mesh. 0: not
// told (a pool's cells drained by a carve, suppressedPoint: never the same as another).
[[nodiscard]] za::U64 meshKey(const za::Vector<MeshFace>& faces);
// Current vertical offset (units) of a flood rise (>= 0) or drain sheet (<= -2) relative to its mesh geometry.
// Sets *visible = false when an ephemeral drain sheet has finished draining.
[[nodiscard]] float   riseOffset(int rise, bool* visible = nullptr);
[[nodiscard]] za::U32 meshGeneration();
[[nodiscard]] za::U32 volumeGeneration();
// Where contents() changed between two moments with the same flooded cells (the same meshGeneration): for each rise under
// way at `from`, the floods' box (and the cells beside it, which answer for its edges) between the surface's two heights.
struct PassedBox
{
    glm::vec3 lo{0.f}, hi{0.f};
};
void                  passedSince(double from, double to, za::Vector<PassedBox>& out);
[[nodiscard]] za::U32 meshEpoch();
[[nodiscard]] bool    bounds(glm::vec3& lo, glm::vec3& hi);

// Inject a finite volume of liquid (CONTENTS_WATER, CONTENTS_SLIME, CONTENTS_LAVA) at `at` (Toolgun Liquid mode).
void inject(const glm::vec3& at, int contents, int volumeCells);
void clearInjections();

struct SavedInjection
{
    glm::ivec3 seed{0};
    int        contents = 0;
    int        volume   = 0;
};
void                  appendSaveLines(za::String& out);
void                  readSaveLines(const char* text);
void                  restoreAfterLoad();
[[nodiscard]] za::U32 injectionSerial();
void                  snapshotInjections(za::Vector<SavedInjection>& out);
void                  setInjections(const za::Vector<SavedInjection>& in);

struct Stats
{
    int     floods   = 0;   // the liquids flooding (a surface height and kind each)
    int     cells    = 0;   // flooded cells
    int     polys    = 0;   // surface polygons (one way up)
    int     models   = 0;   // surface models (their slots)
    int     rising   = 0;   // floods still rising
    double  riseTop  = 0.0; // the greatest height a surface has eased from
    int     builds   = 0;   // times worked out (a carve that changed the world)
    double  ms       = 0.0; // the last working out's cost on the main thread (its lists taken, its result applied)
    double  gatherMs = 0.0; // ... of it, its lists taken (the rest: applied)
    double  jobMs    = 0.0; // ... on the job pool (the cells, their lips, the surfaces)
    int     spills   = 0;   // floods held at a lip (their crater open to the map's own air below the surface)
    double  lip      = 0.0; // the last of them's: where its pool stands now beside the breach (emptied there: its lip)
    za::U32 hash     = 0;   // the flooded cells, their liquid and height (the same on every machine)
    // (fluidreact) Where water or slime met lava: the obsidian boxes made (runtime brushes), the reactions (workings
    // out that made some), their steam bursts and particles (the most in one server frame), and the splashes sent.
    int obsidian = 0, reactions = 0, steamBursts = 0, steamParticles = 0, steamMaxFrame = 0, splashes = 0;
    // ... the last working out's: the basins (lava, cool), the touching cells, their lava and cool sources, the
    // contacts and the cells set to obsidian (its first pass); counted while `vr_geomod_water trace` is on
    int  react[9]{};
    char reactWhy[512]{};
};
[[nodiscard]] Stats stats();
// (fluidreact) A reaction's steam: at most this many bursts (one each place the liquids met), this many particles in all.
inline constexpr int steamBurstsCap = 3;
inline constexpr int steamCap       = 96;

// (fluidreact) The flooded cells by liquid, and those whose map liquid reacts with theirs (lava where the map had water
// or slime, water or slime where it had lava: one liquid overrunning the other's basin; never, once they're sealed).
struct KindCounts
{
    int       water = 0, slime = 0, lava = 0, overrun = 0;
    glm::vec3 at{0.f};                   // the first overrun cell's middle
    bool      from = false, air = false; // ... a pool's own cell, flooded as air's
};
[[nodiscard]] KindCounts kindCounts();

// (fluidprop) The flooded cells by liquid and surface height (`vr_geomod_water pools`, the propagation tests):
// cells, the liquid in them (in cells: a cell under its surface whole, the top one its part), those from a promoted
// pool, and the promoted pools' cells drained (their compiled liquid now empty).
struct PoolStat
{
    int    contents = 0;
    double level    = 0.0;
    int    cells    = 0;
    int    fromPool = 0;
    double volume   = 0.0;
    double zLo = 0.0, zHi = 0.0; // the cells' lowest bottom and highest top
};
struct PoolStats
{
    za::Vector<PoolStat> pools;
    int                  promoted = 0; // promoted pool cells (finite: drained or moved)
    int                  drained  = 0; // ... of them, empty now
    int                  cascades = 0; // waterfalls showing
    double               volume   = 0.0;
};
[[nodiscard]] PoolStats poolStats();

// (fluidflow) The floods' flows now (vr_geomodwater_test `flowwatch`): the flows pouring out of an opening (the first
// one's mouth, way, where it lands, strength 0..1, liquid), the waterfalls showing, the rush's particles made in all
// and the most in one second, the flows' sheets drawn last frame; the first waterfall's top and bottom.
struct FlowReport
{
    int        flows = 0, falls = 0, kind = 0;
    glm::dvec3 mouth{0.0}, landing{0.0}, fallTop{0.0};
    glm::dvec2 dir{0.0};
    double     strength = 0.0, fallBot = 0.0;
    int        made = 0, mostASecond = 0, sheetsDrawn = 0;
};
[[nodiscard]] FlowReport flowReport();
// The waterfalls showing now, each one's top (vr_geomodwater_test `poolcheck fallat`).
void fallsNow(za::Vector<glm::dvec3>& out);
// (fluidflow) The rush of particles along a flow or a waterfall: at most flowRate a second a stream (at its strongest),
// flowRateTotal a second in all (vr_geomod_water_client.cpp flowEffects).
inline constexpr float flowRate      = 120.f;
inline constexpr float flowRateTotal = 240.f;

// (floodtime) What the floods cost, a carve at a time (`vr_geomod_water cost [on|off|clear]`): each timed step's ms
// added to the carve under way (Gather begins one). Main thread: Gather, Apply, Models, MeshTake, MeshSwap; the pool:
// Job, MeshBuild (a job run by the main thread -- a loaded game's, one no worker took -- still counts as the pool's).
enum class CostStep : za::U8
{
    Gather,    // the lists taken for the job
    Apply,     // the job's floods made the world's
    Models,    // the rising surfaces' models made and uploaded
    MeshTake,  // the settled surfaces copied for the wave mesh's build
    MeshSwap,  // the wave mesh's new buffers made, the old freed
    Job,       // the cells, lips and surfaces worked out
    MeshBuild, // the wave mesh made again
    // (astrawater) Parts of Apply, not added to the sums again:
    ApplyCells,   // the new cells' rises: the old cells', a moved level's found
    ApplyBrushes, // the solid brushes near the floods hashed
    Count
};
void               costAdd(CostStep step, double ms, int cells = 0, int polys = 0);
[[nodiscard]] bool floodsDisabled();
[[nodiscard]] bool handleCostCommand();

void registerCommands();     // vr_geomod_water (the stats and hash)
void registerTestCommands(); // vr_geomodwater_test (vr_geomodwater_test.cpp)

} // namespace qvr::geomodwater
