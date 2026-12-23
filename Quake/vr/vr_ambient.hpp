// vr_ambient.hpp -- directional ambient light on models: an "ambient cube" (Half-Life 2 / Source).
//
// A model is lit by one brightness, the lightmap under it (R_LightPoint), so a monster beside a lit
// wall is as bright on both sides. Here rays from the model's middle (the hand, for held weapons)
// read the baked light of the surfaces around it (their lightmaps at the points hit, every light
// style, coloured; the sky and lava as bright), folded by cosine lobes into six colours, +X -X +Y -Y
// +Z -Z. They are divided by their average (so the model is as bright as before on the whole) and
// sent with the instance; the alias shader shades the (bumped) normal with them, n^2 weighted.
// Cached per entity: traced again when it moved or a moment passed, a few entities a frame, and
// faded from the last trace so that nothing pops; what the rays hit is kept and read again at the
// current light styles, so flickering lights flicker on the model as on the walls. ROUND17.md (removed 2026-10-06; git history).

#pragma once

#include <glm/vec3.hpp>
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "q_defs.h"
#include "render.h"

namespace qvr::ambient
{

// The six faces (+X -X +Y -Y +Z -Z) for the alias instance: xyz each face's light over the model's
// own (1 on average), [0].w how much the cube applies (0: off), [1].w how much of the model's
// directional shading (vr_modellight's) to keep.
// The game directory changed (VR_OnGameDirChanged): Mod_ResetAll reuses the models' slots for other models, and the
// files are another game's; the entities' cached light (and the world it was traced in).
void onGameDirChanged();

// A map's load: its light grid (vr_model_light_grid: probes that gather the same light, once, at the map's load; a
// model reads the eight round it instead of its own rays, and takes its brightness from them too, not from the floor
// under it). vr_ambient.cpp, "The light grid".
void prepareGrid();
// A hash of `world`'s light styles and lightmaps (the grid's key starts with it; vr_gatepicture.cpp).
[[nodiscard]] unsigned long long lightKey(const qmodel_s* world);
// The map's lit liquids (lava 0, slime 1, teleporters 2) light the models as they look (vr_textweaks.hpp, after a look
// is baked): a tint on the grid's readings, exactly 1 without a look. For the tests: the kinds that light a probe (a
// bit each) and the key the grid is kept on disk under.
void                             glowLooks();
[[nodiscard]] glm::vec3          glowTint(int kind);
[[nodiscard]] int                glowKinds();
[[nodiscard]] unsigned long long gridKey();
// The shipped cache's generation run (vr_prepare.cpp, -preparemaps): every grid built is written to the disk cache, not
// only one that took GRID_CACHE_SECONDS on this PC (a Quest takes 5-15x the PC's time; a faster exe skipped the file).
void setWriteEveryGrid(bool on);

void entityCube(const entity_t* e, const float modelMatrix[16], const void* aliashdr, bool enabled, float out[6][4]);

// aliaspool (vr_alias_jobs, vr_aliasprep.hpp): the light grid readings of R_DrawAliasModels' list run ahead on the job
// pool. gridPrepBegin (main thread): false when off; gridPrepEntity (any thread, one slot each): its slot's entity's.
[[nodiscard]] bool gridPrepBegin(za::SizeT count);
void               gridPrepEntity(za::SizeT slot, const entity_t* e);

// The light at a point for what is drawn beside the models (coils, ropes, gore, blood, impacts, smoke): what a model
// there is lit by, so that they don't differ. As R_LightPoint: `lightcolor` set, its brightness returned; where the
// grid has nothing (vr_model_light_grid 0, no probe in sight, a point in a wall) R_LightPoint's, with `cache`. A read
// for each 16 units a frame at most: as cheap as a cached R_LightPoint for a burst in one place.
int lightPoint(const glm::vec3& p, lightcache_t& cache);

// For a system with its own cache (the particles'): whether the grid is on, and one read (false: nothing there; `styled`:
// whether it moves with a light style). A read looks at the 8 probes round it, with lines to them near walls: 1-3 us.
[[nodiscard]] bool gridOn();
[[nodiscard]] bool gridLightAt(const glm::vec3& p, glm::vec3& out, bool* styled = nullptr);

// modellight: the probes round a world surface the game relit gathered again (vr_ambient.cpp, "modellight"), so models
// follow the walls' new light, faded in as the walls are. vr_worldrelight.cpp drives it: gridRelit when a surface's
// samples changed (`item`: its index in the world model), gridRelightStop before anything the jobs read changes (its
// own slices' stops), gridRelightFrame at the end of its frame (`relightBusy`: surfaces queued or being lit: the jobs
// wait), gridRelightDrop with its own state (another world).
void gridRelit(int item);
void gridRelightStop();
// carvefast5: ... within a bound (the clock's nanoseconds: jobs::deadlineIn): false if a job is still running then.
[[nodiscard]] bool gridRelightStopBy(za::I64 deadlineNs);
void               gridRelightFrame(bool relightBusy);
void               gridRelightDrop();
// Nothing waiting, gathering or fading.
[[nodiscard]] bool gridRelightIdle();
// Its jobs posted on the pool this frame (the self-test's: a world change made while they run).
[[nodiscard]] bool gridRelightJobsRunning();
struct GridRelightStats
{
    int    rounds{0}, roundProbes{0}, interrupted{0}; // rounds made, the last one's probes, rounds sent round again
    int    probes{0}, changed{0}, fading{0};          // probes gathered again, of them changed; fading now
    double poolMs{0.0}, mainMsWorst{0.0};             // the jobs' time; the main thread's worst frame
    double partMsWorst[4]{}; // ... each part's worst: the hand-over, the fades, the round's making, the jobs' start
    int    doneFrame{-1};    // the host frame the last round was handed over in
};
[[nodiscard]] const GridRelightStats& gridRelightStats();
void                                  gridRelightResetStats();
// The self-test's check (vr_lightfixtures_test models verify): the grid built anew from the samples as they are (no
// file read or written; kept), compared with what it was, probe by probe: those whose light differs by over a lightmap
// unit and 2% (the probes out of vr_model_light_grid_relight_reach that a relit surface's light reaches) and those
// exactly the same.
struct GridRelightCheck
{
    bool ok{false};
    int  probes{0}, differ{0}, exact{0};
};
[[nodiscard]] GridRelightCheck gridRelightVerify();

[[nodiscard]] za::SizeT gridBytes(); // the light grid (vr_memstats)

// Show Light Probes (vr_model_light_grid_show): the probes round the head and the eight a model reads, queued as lines.
void gridDebugDraw(const glm::vec3& head);

} // namespace qvr::ambient
