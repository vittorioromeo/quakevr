#pragma once
#include "vr_geomod_water.hpp"
#include "vr_brushes_internal.hpp"
#include "bspfile.h"
#include "Zancle/Math/Clamp.hpp"
namespace qvr::geomodwater
{
using brushes::detail::Winding;
constexpr double riseSeconds = 0.8;
// A liquid met: its kind, surface height and look (one a kind and height: two pools at one height share it).
struct Source
{
    int        contents = CONTENTS_WATER;
    double     level    = 0.0;
    texture_t* tex      = nullptr;
    float      vecs[2][4]{};
};

// The flood's part a working out added: it rises/drains from zStart to level over `duration` seconds.
struct Rise
{
    double     t0 = 0.0, zStart = 0.0, level = 0.0, duration = riseSeconds;
    glm::dvec3 breach{0.0}; // its cells' middle that met the liquid, at the surface
    int        source  = 0;
    bool       settled = false;
    double     fxNext  = 0.0;
    int        fxCount = 0;
};

struct Surface
{
    Winding w;
    int     rise = 0;
    za::U64 key  = 0; // the flooded cell under it (its rise's, once applied)
};

[[nodiscard]] inline bool riseDone(const Rise& r, double now)
{
    const double dur = r.duration > 0.0 ? r.duration : riseSeconds;
    return r.settled || now - r.t0 >= dur;
}

// A rise's height by its time alone, settled or not (a settled one's: its level, its time over).
[[nodiscard]] inline double riseHeightTimed(const Rise& r, double now)
{
    const double dur = r.duration > 0.0 ? r.duration : riseSeconds;
    const double f   = za::clamp((now - r.t0) / dur, 0.0, 1.0);
    return r.zStart + (r.level - r.zStart) * f * f * (3.0 - 2.0 * f);
}

[[nodiscard]] inline double riseHeight(const Rise& r, double now)
{
    return r.settled ? r.level : riseHeightTimed(r, now);
}

// A flood's spill over its lip onto the map's own air (the level held there): splashes and sloshes for a while.
struct SpillFx
{
    glm::dvec3 at{0.0}, dir{0.0};
    double     level = 0.0, next = 0.0, until = 0.0;
    int        count = 0;
};

struct ObsidianBox
{
    glm::dvec3 lo{0.0}, hi{0.0};
};

// A visual waterfall / pouring stream falling from a breach, ledge spill, or Toolgun pour.
// Purely visual (no gameplay effect): rendered with the exact liquid texture & SURF_DRAWTURB shader.
struct Cascade
{
    glm::dvec3 top{0.0};
    double     zBot  = 0.0;
    double     width = 14.0;
    glm::dvec2 dir{0.0};
    int        source     = 0;
    double     t0         = 0.0;
    double     duration   = 2.2;
    bool       persistent = false;
    bool       injection  = false; // (fluidprop) a Toolgun pour's (else a pool's: shown only while the pool drains)
    bool spill = false; // (pourfalls) ... its water going over an edge on its way (else its fall from where it is poured)
    bool   poured = false; // (pourfalls) ... poured into since the floods worked out before: it plays now
    double fxNext = 0.0;
    float  owed   = 0.f; // (fluidflow) the rush's particles owed (the client's, flowEffects)
};

// (fluidflow) A flood's flow out of its pool through an opening in a wall (a breach between two rooms, level or
// lower): the liquid pours out of the opening's far face in an arc onto the floor or the liquid below, while the
// pool's level is over the opening's bottom and over the level it pours into. Purely visual: a sheet of the liquid
// (the client's, like a waterfall's ribbon, sideways) and a rush of particles in its colour.
struct Flow
{
    glm::dvec3 mouth{0.0};      // the opening's far face, middle (z: its bottom)
    glm::dvec2 dir{0.0};        // the way it pours (level, unit)
    double     top    = 0.0;    // the opening's top
    double     width  = 16.0;   // across it
    double     floorZ = 0.0;    // the floor it falls to (no liquid there)
    int        source = 0;      // its liquid's look
    glm::ivec3 poolRef{0};      // (solve) the pool's cell beside the breach: its rise found from it
    glm::ivec3 landRef{0};      // ... the floor's cell where it lands: the rise of the liquid there
    int        fromRise  = -1;  // (apply) the pool's rise (its level as it drains), -1: none
    int        fromDrain = -1;  // ... else the pool's drain sheet
    int        toRise    = -1;  // ... the rise of the liquid it pours into (-1: none: the floor)
    double     srcLevel  = 0.0; // the pool's level without a rise (an endless one's)
    double     t0        = 0.0; // when it began (its arc grows out of the opening)
    double     until     = 0.0; // shown until then at most (both rises done)
    float      owed      = 0.f; // (client) the rush's particles owed
};

// (fluidflow) A flow as it is now: the pool's level (head), the level it pours into, its strength (0: none) and the
// arc's start (the stream's bottom and top at the opening), speed out and where it lands.
struct FlowNow
{
    double head = 0.0, below = 0.0, strength = 0.0;
    double zLo = 0.0, zHi = 0.0, speed = 0.0, land = 0.0;
};
inline constexpr int    flowsDrawn  = 4;     // flows' sheets drawn at once (their runtime brush slots)
inline constexpr double flowGravity = 800.0; // the arc's (Quake's sv_gravity)

// A visual draining surface for a promoted pool that emptied completely into a lower room (e.g. floor breach).
// Smoothly lowers from zStart to zEnd over `duration` seconds, then disappears.
struct DrainSheet
{
    Winding w;
    double  zStart   = 0.0;
    double  zEnd     = 0.0;
    int     source   = 0;
    double  t0       = 0.0;
    double  duration = 2.0;
};

struct Scene
{
    za::Vector<SpillFx>     spills;
    za::Vector<Source>      sources;
    za::Vector<Rise>        rises;
    za::Vector<Surface>     surfaces;
    za::Vector<ObsidianBox> pendingObsidian;
    za::Vector<Cascade>     cascades;
    za::Vector<Flow>        flows;
    za::Vector<DrainSheet>  drainSheets;
    // (fluidflow) the client's rush: when last made, the particles allowed now (flowRateTotal a second), made in all,
    // the most in one second (flowReport)
    double fxLast = 0.0, fxSecond = 0.0;
    float  fxAllowed = 0.f;
    int    fxMade = 0, fxThisSecond = 0, fxMostSecond = 0, flowsShown = 0;
    // A view which uploads surfaces supplies cleanup for the same map-reset point.
    void (*releaseModels)() = nullptr;
    int        modelCount   = 0;
    bool       modelsStale  = false;
    bool       wakePending  = false;
    glm::dvec3 wakeLo{0.0}, wakeHi{0.0};
    // (fluidreact) the server's obsidian and steam so far (Stats' obsidian..splashes)
    int obsidianMade = 0, reactions = 0, steamBursts = 0, steamParticles = 0, steamMaxFrame = 0, splashes = 0;
};

// The solved surfaces and their disposable render slots share a map lifetime.
Scene&                scene();
[[nodiscard]] FlowNow flowNow(const Scene& s, const Flow& f, double now);
void                  updateFloods(bool carving);
void                  waterReport(int pending, int step, int (*hostedContents)(float*));
bool                  crossing(const qmodel_t*   world,
                               const glm::dvec3& from,
                               const glm::dvec3& delta,
                               double&           fraction,
                               int (*contentsAt)(const glm::vec3&));
} // namespace qvr::geomodwater
