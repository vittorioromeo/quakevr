// vr_amb_moss.hpp -- hanging moss and roots (ambmoss, his request 2026-12-05; docs/vr-port/archive/ROUND26.md
// "ambmoss"): strands and clumps hanging from the undersides of ledges, ceilings, arch lips and beams of rock, brick,
// wood and dirt textures, sparse and clustered at the lips.
//
// - Placement (the grass's way): at a map's start the world's faces looking down (normal.z <= -0.35) whose texture is
//   marked (quakevr/ambient_moss.txt: name patterns, shipped with defaults; Auto: the debris's material of the name)
//   are indexed into 256-unit chunks, with their lips (an edge no coplanar face of the same plane shares: where the
//   face meets a wall or ends in the air). A chunk's strands are grown when it comes within reach of the view (nearest
//   first, a per-frame ms budget) and freed past it: clumps along each lip (vr_moss_spacing, kept by chance), most near
//   it (vr_moss_edge), a few across the face (vr_moss_inner); each strand's length checked against what is under it.
//   Deterministic: seeded by the map's name, the face's plane and texture, the chunk; the same on every client.
// - Drawn: one instanced draw a chunk (glprogs.moss), a ribbon a strand facing the eye, lit by the face's baked light
//   and its light styles and by the dynamic lights (a spot's cone); distance and frustum culled; Quake's chunky texels.
// - Alive: swaying with the grass's wind; pushed aside by you, monsters, props, ragdoll limbs, your hands and what they
//   hold (upright capsules in the uniform block, the nearest MOSS_MAX_PUSHERS round the moss in reach); cut by a blade
//   swung through it fast enough (the strand shortened, the piece falls); burnt by explosions and flames (charred,
//   shorter, an ember's glow; kept for the map: the burns re-applied when a chunk is grown again).
// - Settings: vr_moss (Off/Low/Medium/High: density, length, distance), Tunables > Graphics > Ambient > Moss.
//   Debug > Ambient > Moss: info, go to, marks, tests.
#pragma once

#include <glm/vec3.hpp>
#include "vr_burnfx.hpp"
#include "Zancle/Base/IntTypes.hpp"

struct qmodel_s;
namespace qvr::ambmoss
{
// Server only: check local placement around a fuse, independent of streamed client effects.
[[nodiscard]] bool serverContact(qmodel_s* world, const glm::vec3& at, const glm::vec3& source, float reach);


void init();      // its commands (once at client init)
void shutdown();  // its buffers freed (video shutdown)
void draw();      // the opaque scene pass (VR_DrawSceneOpaque, after the grass)
void testFrame(); // vr_moss_test's steps, once a host frame

// An explosion at `pos` (cl_tent.c, VR_MossBurn): the strands within vr_moss_burn_blast times `scale` burnt.
void burn(const glm::vec3& pos, float radius);
// A hitscan shot's line (vr_weaponfx.cpp parseTracer; cutburn): short-lived pushers where it goes through the moss, the
// strands flicked aside and swinging back (the moss is cut only by blades). The pushers made; all made since the map.
int                   shotLine(const glm::vec3& from, const glm::vec3& to);
[[nodiscard]] za::U32 gustsMade();
// geomodphys (vr_carvedecor.hpp): the strands left out because a carve took their ceiling, since the start.
[[nodiscard]] za::U32 carvedStrandsDropped();
// ... the live chunks' strands rooted within `r` of `p`: `all`, `shown` (not cut away; `first`: the first's root).
void strandsNear(const glm::vec3& p, float r, int& all, int& shown, glm::vec3* first = nullptr);

// vr_burnfx_test: the live strand nearest `from` that is whole, unburnt, over 10 units long and whose middle `ok`
// takes: its root and length (false: none); and how burnt the strand at `root` is (0..1).
[[nodiscard]] bool  pickStrand(const glm::vec3& from, bool (*ok)(const glm::vec3& at), glm::vec3& root, float& length);
[[nodiscard]] float strandBurn(const glm::vec3& root);
// burncost: seat `seat`'s view's last draw (vr_burnfx.hpp SeatDraw).
[[nodiscard]] burnfx::SeatDraw seatDraw(int seat);

// Debug > Ambient > Moss: its status lines (0 the map's strands, 1 the frame's, 2 the texture aimed at, 3 the file).
[[nodiscard]] const char* pageLine(int line);

// A texture's own line of quakevr/ambient_moss.txt (a pattern's is not its own); none: Auto, x1.
struct TextureMoss
{
    int   kind{0}; // 0 auto, 1 moss, 2 roots, 3 both, 4 never
    float density{1.f}, length{1.f};
};
[[nodiscard]] TextureMoss mossOf(const char* texture);
bool setMoss(const char* texture, const TextureMoss& m); // ... written (auto: removed); false: not written
// A test's own marks file under quakevr/ read and written from now on (a literal: kept by its pointer); null: the game's.
void useMarksFile(const char* file);

} // namespace qvr::ambmoss

namespace qvr::savefx
{
struct Writer;
struct Reader;
} // namespace qvr::savefx

namespace qvr::ambmoss
{
// savefx (vr_savefx.cpp): the burns kept for the map and the strands cut (kept for the map too: put back when their
// chunk is grown again with the same strands) into a saved game, and back (the moss's draw, on the loaded map: `shift`
// moves the saved cl.time to the loaded game's). loadFx false: the section was cut short.
void saveFx(savefx::Writer& w);
bool loadFx(savefx::Reader& r, float shift);
// vr_savefx_test: a hash of the burns and cuts kept, the live strands drawn cut, and damage done round the live chunks
// (`burns` burns at strands' roots, `cuts` strands cut through their middles; the number done).
[[nodiscard]] za::U64 savedHash();
[[nodiscard]] za::U32 cutStrandsLive();
int                   testDamage(int burns, int cuts);
} // namespace qvr::ambmoss
