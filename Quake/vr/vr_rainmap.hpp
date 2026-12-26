// vr_rainmap.hpp -- where the rain falls: a height map made at a map's load, only on a map with rain (vr_weather.hpp).
//
// - The way: the map is laid out along the fall, not straight down. A drop falling at a slope `s` (units across for each
//   unit down) keeps p.xy + s * p.z the same all the way, so that is the map's coordinate: a slanted rain drives in under
//   a roof's edge by just what it would. Another slope (the studio's slider) is another map, made again.
// - A cell: up to two stretches of rain, each from the sky's face down to the first solid or liquid (two: a lower yard
//   under a higher one). Four 16-bit numbers; the lowest bit of a stretch's end says liquid. Cells of vr_rain_cell units
//   (8), larger on a map too wide for CELLS_MOST. The BSP is walked on the job pool, by tiles.
//   A tile of columns first takes the part of the BSP it can meet, then a smaller tile in it its part of that, and the
//   columns walk what is left: the same cells as from the whole tree (bakeDiffers), several times sooner.
//   The job starts early in the load and nobody waits for it; done late, its light is read over the next frames and the
//   rain starts then.
// - The boughs: a func_illusionary's cut-out faces (the hub's pines) stop most of the rain, some comes through
//   (vr_rain_boughs); they are no roof to the sounds. A bough blown off still keeps its rain off.
// - What moves: the brush entities (doors, lifts, func_walls, breakables) are put in once they are known, and again
//   where one came to rest elsewhere or went; a carve (vr_geomod.hpp) marks the cells under its boxes and pieces. Those
//   cells are traced again a few a frame (vr_rain_budget). Not covered: a thing while it moves (a door lets the rain in
//   when it has stopped), and what is no brush: monsters, boxes, you.
// - The light: a coarse grid of the baked light the models are lit by (ambient::lightPoint), near the ground and well
//   above it, for the drops; read again a few points a frame, so a lamp shot out goes dark in the rain too.
#pragma once

#include "vk/qvk.h"
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>

namespace qvr::rainmap
{

struct Stats
{
    int    nx{0}, ny{0};
    float  cell{0.f};
    double bakeMs{0.0};    // the job's time, from its start to its end
    double lightMs{0.0};   // the light's, on the main thread
    double mainMs{0.0};    // ... what else the main thread did for it
    int    open{0};        // cells it rains in
    int    boughs{0};      // ... whose rain a bough stops
    int    waiting{0};     // cells to trace again
    int    retraced{0};    // ... so far this map
    double frameMs{0.0};   // the last frame's work on them
    double worstMs{0.0};   // ... the worst since the load
    int    slowFrames{0};  // ... the frames it took over a ms
    double worstPart[3]{}; // ... its parts: the carves' cells, the brush entities, the traces
};

// Made for this map with the rain falling at `slope`; nothing without a sky. `now`: here and at once; else by a job,
// and ready() once frame() has taken it in.
void bake(const glm::vec2& slope, bool now);
// (at a load, once the light can be asked for: a job done by then taken in with all its light)
void                       lightIfMade();
void                       release();
[[nodiscard]] bool         ready();
[[nodiscard]] const Stats& stats();
[[nodiscard]] glm::vec2    slope();
[[nodiscard]] glm::vec3    skyLight(); // the light over the open ground, on the whole (1: Quake's full light)
// p moved across to the middle of the fall of its cell: where the map asked (the test's).
[[nodiscard]] glm::vec3 cellMiddle(const glm::vec3& p);
// Once a host frame: what changed, traced again.
void frame();
// Everything waiting done now (the test's).
void finish();

// The stretch of rain at (or first below) p: false when no rain falls there at all. `liquid`: it ends on a liquid.
struct Fall
{
    float top{0.f}, bottom{0.f};
    bool  liquid{false};
};
[[nodiscard]] bool fallAt(const glm::vec3& p, Fall& out);
// Whether rain falls through p.
[[nodiscard]] bool rainsAt(const glm::vec3& p);
// Whether a tree's bough is what keeps the rain off p.
[[nodiscard]] bool underBoughs(const glm::vec3& p);
// The cells that come out otherwise from the tiles than column by column from the whole BSP (the test's: 0).
[[nodiscard]] int bakeDiffers();
// The cells whose reach (what the wet ground's shader skips its closer look by) leaves out a cell near them (the test's: 0).
[[nodiscard]] int reachWrong();
// The first rained-on place straight above p within `reach` (a roof over your head, no bough): false: none.
[[nodiscard]] bool roofAbove(const glm::vec3& p, float reach, glm::vec3& at);

// The rain map (the cells, then their reach) goes in the view. Its light goes in the drops' draw block.
// A gather uploads changed cells before the pass. Every eye, portal and seat uses the same grid.
struct Binding
{
    qvk_tex   cells{}, light{};
    glm::vec4 map{0.f};  // xy its corner, z one over a cell, w units a height step
    glm::vec4 dims{0.f}; // xy cells, zw light points
};
void                         upload();
[[nodiscard]] const Binding& textures();

} // namespace qvr::rainmap
