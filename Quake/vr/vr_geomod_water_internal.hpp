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

[[nodiscard]] inline double riseHeight(const Rise& r, double now)
{
    if (r.settled)
    {
        return r.level;
    }
    const double dur = r.duration > 0.0 ? r.duration : riseSeconds;
    const double f   = za::clamp((now - r.t0) / dur, 0.0, 1.0);
    return r.zStart + (r.level - r.zStart) * f * f * (3.0 - 2.0 * f);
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
    double     fxNext     = 0.0;
};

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
    za::Vector<DrainSheet>  drainSheets;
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
Scene& scene();
void   updateFloods(bool carving);
void   waterReport(int pending, int step, int (*hostedContents)(float*));
bool   crossing(const qmodel_t*   world,
                const glm::dvec3& from,
                const glm::dvec3& delta,
                double&           fraction,
                int (*contentsAt)(const glm::vec3&));
} // namespace qvr::geomodwater
