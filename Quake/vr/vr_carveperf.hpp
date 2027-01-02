// vr_carveperf.hpp -- what the carved world's work costs a frame (docs/vr-port/DEFORMATION.md, "geomodperf"): each
// step of an explosion's crater and of the brushes it makes (promote, merge, cut, the models, the slots' upload, the
// light) timed into the frame it ran in. A step's scope is also a profiler scope ("carve ..."; the profiler's "carved
// world" system, its hitch log). `vr_geomod_perf [frames]` (Debug > World and Physics) prints the recent frames that
// did carve work, with the frame's own CPU time; the perf test (vr_geomodx_test perf...) reads the worst of them.
#pragma once

#include "Zancle/Base/IntTypes.hpp"

namespace qvr::carveperf
{

enum class Step : za::U8
{
    Promote,  // the world's brushes round a crater made runtime brushes (vr_geomod.cpp promote, less its creates)
    Merge,    // the pieces merged (vr_blastcarve.cpp mergeAround)
    Cut,      // the crater's CSG (vr_deform.cpp carve, less its creates)
    Create,   // brushes made, changed or removed: their models built, their entities placed (vr_brushes.cpp)
    Upload,   // brushes' slots written: vertices, indices, commands, lightmap texels (vr_brushes.cpp upload)
    Light,    // brushes' light laid out (on the job pool: the main thread's part, its wait when one is; geomodquest)
    Lightmap, // brushes' lightmap texels written into the lightmap texture (vr_brushes.cpp upload; geomodquest)
    Bake,     // the brush light's bake, its slice a frame (vr_brushlight.cpp run)
    Rubble,   // the crater's rubble thrown (vr_rubble.cpp spawn)
    Blast,    // a blast's surface found, its crater planned (vr_blastcarve.cpp blast, in T_RadiusDamage)
    Classify, // the map's world brushes sorted: breakable, bedrock, sky (vr_geomod.cpp classify, once a map)
    Relight,  // the world's own light round a carve: jobs handed over and started, faces faded in (vr_worldrelight.cpp)
    Wait, // geomodperf4: the main thread waiting for the pool's light work (bake, world relight, surface index) to stop
    Body, // carvefast3: a brush mover's Box3D body made again (a group a carve changed: vr_box3d_props.cpp sync)
    Count
};

// Times the rest of the enclosing block into `step` (a nested one's time counts in both, the frame's total once).
class Scope
{
public:
    explicit Scope(Step step);
    ~Scope();
    Scope(const Scope&)            = delete;
    Scope& operator=(const Scope&) = delete;

private:
    za::I64 start_;
    Step    step_;
};

struct Frame
{
    unsigned long long serial{0}; // the profiler's frame serial (profile::nextFrameSerial while it ran)
    double             ms[static_cast<int>(Step::Count)]{};
    double             totalMs{0.0}; // the outermost scopes' time (nothing counted twice)
};

// carvefast: the job pool's time on the carved world's work (any thread; the main thread's scopes are the steps').
enum class Pool : za::U8
{
    Promote, // a staged crater's pieces made (vr_geomod.cpp stage's job)
    Merge,   // vr_blastcarve.cpp mergeSolve
    Cut,     // vr_deform.cpp cutSolve
    Layout,  // the pieces' light laid out (vr_brushes.cpp postLayouts)
    Bake,    // vr_brushlight.cpp bakeWork
    Relight, // vr_worldrelight.cpp work
    Hull,    // vr_hull.cpp makeCarved
    Box3d,   // vr_box3d_carve.cpp's chunks
    Group,   // carvefast4: a swap's groups' models merged ahead (vr_brushes.cpp aheadStart)
    Count
};

class PoolScope
{
public:
    explicit PoolScope(Pool pool);
    ~PoolScope();
    PoolScope(const PoolScope&)            = delete;
    PoolScope& operator=(const PoolScope&) = delete;

private:
    za::I64 start_;
    Pool    pool_;
};

// carvefast5: what was left for the next frame because the pool's light work had not stopped in time
// (brushlight::trySync), counted for the window (vr_geomod_perf sum: carveperf_put_off).
enum class PutOff : za::U8
{
    Light, // the frame's light step (vr_brushes.cpp frame)
    Carve, // a crater's step (vr_blastcarve.cpp step)
    Count
};
void putOff(PutOff what);
// carveislands: a cut's islands (vr_carveislands.hpp): those it took away, their pieces, those it left, counted for
// the window (vr_geomod_perf sum: carveperf_islands).
void islands(int taken, int pieces, int left);

[[nodiscard]] const char* stepName(Step step);
// The `back`th newest frame with carve work (0 the newest); false past the oldest kept.
[[nodiscard]] bool frame(int back, Frame& out);
// The worst frame's total since frame serial `since` (and that frame); 0 when none.
[[nodiscard]] double worstSince(unsigned long long since, Frame* worst = nullptr);
// A finished frame's own CPU time (the profiler's history: vr_profile.hpp frameSample), -1 when not kept.
[[nodiscard]] double frameCpu(unsigned long long serial);
void                 registerCommands();

} // namespace qvr::carveperf

namespace qvr::carve
{
// The carve runs in a frame between two server ticks while one of these lives: nothing waits for the pool there, the
// next frame comes soon.
struct BetweenTicks
{
    BetweenTicks();
    ~BetweenTicks();
    BetweenTicks(const BetweenTicks&)            = delete;
    BetweenTicks& operator=(const BetweenTicks&) = delete;
};
[[nodiscard]] bool betweenTicks();
void               leaveToTick(); // a step that can't be made there
[[nodiscard]] bool tickIsDue();   // whether one was left to this tick (told once)

// Work that can wait a frame, off the frames a server tick makes the longest: at 360 a second four in five have none.
void               noteSpareFrame(); // this frame has no tick (VR_BetweenTicks)
[[nodiscard]] bool tickFrame();      // this one has, and those round it have not (false where every frame has one)
} // namespace qvr::carve

#define QVR_CARVE_PERF(step)                                                  \
    const ::qvr::carveperf::Scope QVR_CARVE_PERF_JOIN(qvrCarvePerf, __LINE__) \
    {                                                                         \
        ::qvr::carveperf::Step::step                                          \
    }
#define QVR_CARVE_PERF_JOIN2(a, b) a##b
#define QVR_CARVE_PERF_JOIN(a, b)  QVR_CARVE_PERF_JOIN2(a, b)
