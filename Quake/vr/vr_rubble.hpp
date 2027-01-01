// vr_rubble.hpp -- a crater's rubble (the carved world's explosions, vr_blastcarve.hpp): chunks of the carved wall's
// own stone thrown out of the crater -- falling at the world's gravity, bouncing off the level (worldtrace::move: the
// local server's carved world while hosting), tumbling, settling on the floor in persistent heaps or fading with vr_geomod_rubble_life
// -- and a puff of dust (particles' WallDust) over the crater. The client's own: no entities, no network; at most
// vr_geomod_rubble_max at once (the oldest go first). A settled piece on static world geometry rechecks its
// support only after nearby changes. Moving and unknown supports keep their regular probes.
//
// The chunks are alias models made in memory, one a texture ("progs/vr_rubble.mdl#<texture>", Mod_LoadModel's
// VR_DerivedModelFile): six irregular blocks (frames: each corner of a cube pushed about, its proportions varied), the
// skin the world texture's own pixels (the map's palette indices), each face a different patch of it at the world's
// texel size. Made at the first crater in that texture, then kept as any model.
#pragma once

#include <glm/vec3.hpp>
#include "q_defs.h"
#include "Zancle/Base/IntTypes.hpp"

namespace qvr
{
class WorldStep;
namespace carveview
{
struct Burst;
}
namespace savefx
{
struct Writer;
}
} // namespace qvr

namespace qvr::rubble
{
struct Activity
{
    int stacked{}, rolled{}, scattered{}, dropped{}, footsteps{};
};
[[nodiscard]] Activity activity();
void                   scatter(const glm::vec3& at);
void                   published(const carveview::Burst& hit);
void                   burst(const carveview::Burst& hit);

// `count` chunks of `texture` (one of the map's) thrown out of a crater whose opening is at `at`, its surface facing
// `normal`, `radius` its size; dust over it. The stream from `seed`. Nothing with vr_geomod_rubble 0 or no map.
void spawn(const char* texture, const glm::vec3& at, const glm::vec3& normal, float radius, int count, za::U32 seed);
// The chunks a crater of `radius` in `texture` throws: about a third of its radius, times vr_geomod_rubble_amount and
// the texture's debris mark (vr_geomodtex.hpp), at most 32.
[[nodiscard]] int countFor(const char* texture, float radius);
// drillfx: one small chunk of `texture` flung from `at` going `vel`, its entity's scale `size` (a block of 8 units at
// 1), its tumble from `seed`; no dust. Half a crater chunk's life. Nothing with vr_geomod_rubble 0 or no map.
void fling(const char* texture, const glm::vec3& at, const glm::vec3& vel, float size, za::U32 seed);
// drillfx: `texture`'s average colour (0..1, the map's palette; worked out once a map): false, no such texture.
bool colourOf(const char* texture, glm::vec3& out);
void forgetColours(); // (textweaks: a look changed) ... worked out again when next asked for

void step(const WorldStep& now); // the chunks thrown, settling and fading
void draw();                     // ... into the current seat's scene
void prepare();                  // a map's load: restore its piles, if saved
void saveFx(savefx::Writer& w);
void clear(); // every chunk gone now (Debug > Cheats' cleanups)

[[nodiscard]] int liveCount();   // chunks now
[[nodiscard]] int movingCount(); // ... of which not settled
[[nodiscard]] int thrownCount(); // thrown since the game started (the self-test)

// Mod_LoadModel (VR_DerivedModelFile): "progs/vr_rubble.mdl#<texture>"'s file, or null (another name, no such texture).
[[nodiscard]] byte* derivedFile(const char* name, unsigned int* path_id);
// Whether `name` is a rubble model's: made in memory, no file of it or of its skin anywhere (vr_modelload.cpp skips the
// external skins' and authored normal maps' lookups for it: 3 ms of a crater's first rubble of a texture, geomodperf2).
[[nodiscard]] bool        isModel(const char* name);
[[nodiscard]] const char* textureOf(const char* name); // its texture's name; null: not one

} // namespace qvr::rubble
