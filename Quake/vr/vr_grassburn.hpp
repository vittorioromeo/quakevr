// vr_grassburn.hpp -- the grass's burn map (grassv2 phase C): fire burns the grass near it, and the burn stays (it
// never spreads). An explosion burns a circle on the floor under it, a flame on the floor (a burning body's, a fireball
// come to rest) a small one, lava's edges a band along them. Burnt grass is pressed down, blackened, shorter and barely
// moved by wind or bending (grass_vertex_shader); it may grow back slowly (vr_grass_burn_regrow, off by default).
//
// Stored sparsely: a chunk (256 units, vr_grass.cpp's) only once something burnt grass in it, 32 x 32 cells of 8 units,
// a byte each (the burns, and apart the lava edges' fixed ones). Each local view samples a lazy 1024 x 1024 RGBA8 window of
// 32 x 32 chunks round the view, a chunk always in the same 32 x 32 tile (toroidal: a chunk's tile is its key mod 32),
// so moving sends only the tiles of burnt chunks entering it (or a cleared tile its zeros); filtered (one bilinear read).
//
// Client-side, from what every client gets: the explosions' temp entities, the flame models seen, the map's lava. A
// cell keeps the most any burn gave it (max: the order of the events does not matter), regrowth ticks on the server's
// clock (cl.time): clients that saw the same events hold the same map. Kept in savegames (savefx: vr_savefx.cpp).

#pragma once

#include "Zancle/Base/IntTypes.hpp"

#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>

namespace qvr
{
class SeatCtx;
}

namespace qvr::grass::burnmap
{

inline constexpr float CHUNK = 256.f; // units a chunk across (vr_grass.cpp's CHUNK_SIZE)
inline constexpr int   CELLS = 32;    // cells across a chunk
inline constexpr float CELL  = CHUNK / static_cast<float>(CELLS);
inline constexpr int   SLOTS = 32; // chunks across the window (the texture: SLOTS * CELLS texels across)

struct Stats
{
    za::U32 chunks{0};      // chunks stored
    za::U32 fixedChunks{0}; // (with lava edges)
    za::U32 burntCells{0};  // cells burnt (at all)
    za::U32 lavaCells{0};   // cells burnt by lava edges (the fixed layer)
    za::U32 cutCells{0};    // grasscut: cells cut
    za::U32 blasts{0};      // explosions that burnt something (since the map's start)
    za::U32 flames{0};      // flame burns
    za::U32 uploads{0};     // tiles sent the last frame
    za::U32 uploadsTotal{0};
    za::U32 hotCells{0};   // drillburn: cells alight now (the fire on their blades: the map's blue)
    za::U32 hotTotal{0};   // ... since the map's start
    za::U32 hotWaiting{0}; // grassfire: of hotCells, those the fire's front has not reached yet
    za::U32 fireCells{0};  // ... cells the explosions' fires caught since the map's start
    za::U64 fireSum{0};    // ... each one's place and wait for the front, summed (in any order: vr_grass_fire_info)
    double  lavaMs{0.0};   // the lava edges' scan
};

// The grass's chunks (vr_grass.cpp): a burn is stored only in a chunk with grass faces.
using ChunkTest = bool (*)(int cx, int cy);
void setChunkTest(ChunkTest test);

// An explosion at `pos` (cl_tent.c, VR_GrassBurn): a circle of vr_grass_burn_blast units times `scale` burnt on the
// floor under it (smaller the higher it was; none under water or with no floor within the radius). True if it burnt.
bool blast(const glm::vec3& pos, float scale);
// A flame whose bottom is at `bottom`: a circle of `radius` burnt on the floor if it is within a few units under it.
bool flame(const glm::vec3& bottom, float radius);
// A circle burnt (strength 0..1 at its middle; `fixed`: the lava edges' layer, never regrown). True if a cell burnt more.
bool disc(const glm::vec2& centre, float radius, float strength, bool fixed);

// Once a frame (the grass's): the flames seen, the lava edges (on a new map), regrowth, the window round `view` and the
// tiles sent. `now`: cl.time.
void frame(const SeatCtx& ctx, const glm::vec3& view, double now);
// A later local view: expose the same cuts and burns without advancing fire or regrowth again.
void uploadWindow(const SeatCtx& ctx, const glm::vec3& view);

void clear();   // every burn gone (a new map)
void release(); // all seat textures freed (grass off, video shutdown); the burns kept

[[nodiscard]] unsigned  texture(const SeatCtx& ctx); // GLuint, 0 if none
[[nodiscard]] glm::vec4 uniform0(
    const SeatCtx& ctx); // x: units the texture spans, y: 1 live (2: shown, Debug), zw: the window's first chunk
[[nodiscard]] glm::vec4    uniform1(); // x: a burnt blade's height share, y: darkness, z: lean (radians), w: stillness
[[nodiscard]] const Stats& stats();
[[nodiscard]] za::U32      bytes();                  // CPU + GPU
[[nodiscard]] float        read(const glm::vec3& p); // the burn under p, 0..1, as the shader reads it (bilinear)
[[nodiscard]] za::U64      hash();                   // the stored burns and cuts (the same events: the same hash)

// grasscut (vr_grasscut.cpp): the cut layer, kept in the same chunks and texture (its green: one read for both). A cell
// keeps its lowest cut: the stub's height over the floor, 0 .. cutSpan() (the tallest blade's height now: a cell's
// stored share of it; uncut reads as cutSpan(), so the shader's bilinear read gives a cut's edge a slope).
[[nodiscard]] float cutSpan();
// The cell under `xy` cut down to `height` units over its floor (only on grass chunks; a lower cut there stays). True:
// lowered.
bool cut(const glm::vec2& xy, float height);
// The stub's height in the cell under `p` (its own, not filtered); -1: not cut.
[[nodiscard]] float cutAt(const glm::vec3& p);
void                clearCuts(); // every cut gone (the burns kept)
// The texture's tiles of the stored chunks in the window against the CPU's store (desktop GL: read back): the tiles
// that differ (-1: no texture), `compared` the stored chunks compared.
[[nodiscard]] int textureDiffers(int& compared);
[[nodiscard]] int textureDiffers(int& compared, const SeatCtx& ctx);

void init();      // its commands (vr_grass_burn_test, vr_grass_burn_here, vr_grass_burn_clear)
void testFrame(); // vr_grass_burn_test's steps, once a host frame

} // namespace qvr::grass::burnmap

namespace qvr::savefx
{
struct Writer;
struct Reader;
} // namespace qvr::savefx

namespace qvr::grass::burnmap
{
// savefx (vr_savefx.cpp): the burns' and cuts' layers of every stored chunk into a saved game, and back (after the
// client's clear: the lava edges are scanned again). loadFx false: the section was cut short (nothing kept).
void               saveFx(savefx::Writer& w);
bool               loadFx(savefx::Reader& r);
[[nodiscard]] bool empty(); // nothing burnt or cut by events (the lava edges' layer aside)
} // namespace qvr::grass::burnmap
