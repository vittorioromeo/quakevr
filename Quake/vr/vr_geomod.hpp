// vr_geomod.hpp -- the carved world, Path 3 stage A (docs/vr-port/DEFORMATION.md, "Path 3"): Red Faction-like carving
// of a map's OWN geometry. A carve at a shape first promotes the world around it: every world solid-leaf brush
// (vr_hull.hpp's worldSolid: hull 0's solid leaves as convex brushes) meeting a box round the shape is clipped to the
// box and made as runtime brushes (vr_brushes.hpp: func_qvr_brush, each face the texture and alignment of the world
// face it came from); then the shape is cut out of the runtime brushes as Path 1's chunks are (vr_deform.cpp's CSG), so
// the crater has real inner faces. Inside a promoted box the world gives way to them: the renderer discards the world's
// own faces there (the world-holes buffer's boxes: QVR_WORLD_HOLES_DISCARD), and the world's traces and contents that
// reach a box meet the world's brushes less the promoted ones (hull::setCarved; world.c's SV_Move and
// SV_PointContents). Bedrock: the void's own leaves (hull 0's solid outside the rooms, flood-filled from those reaching
// the map's bounds through solid that touches no open space) are promoted and drawn but never cut, so a carve into an
// outer wall ends in a bedrock surface (drawn darker: the bake's vr_brush_bedrock_shade), never the void; every wall
// a room faces is breakable. The sky's brushes are never promoted. The pieces are sent to every client past the PVS
// (a piece behind a wall or inside the compiled world's solid is in no PVS: the crater's back went missing).
// Saved games keep the boxes (their `// qvrgeo` lines; the pieces are runtime brushes, which saves keep already). A map
// change empties it. Stage B/C (PVS merge, the navmesh opened through a crater, explosions, debris): DEFORMATION.md.

#pragma once

#include <glm/vec3.hpp>

namespace qvr::geomod
{

// The promoted pieces' brush groups (vr_brushes.hpp's Brush::group): breakable, and bedrock (the void: left whole by
// every carve, drawn darker).
inline constexpr int         worldGroup   = 0x47454f00;
inline constexpr int         bedrockGroup = 0x47454f01;
[[nodiscard]] constexpr bool isWorldPiece(int group)
{
    return group == worldGroup || group == bedrockGroup;
}

// The most promoted boxes a map holds (a carve past them is refused).
inline constexpr int maxBoxes = 64;

struct PromoteStats
{
    int    promoted = 0; // world brushes met (each made as pieces, or already promoted there)
    int    pieces   = 0; // runtime brushes made
    int    bedrock  = 0; // ... of which bedrock
    int    sky      = 0; // world brushes left as they are (the sky's)
    double ms       = 0.0;
};

// The world in lo..hi promoted (the part not promoted before: overlapping boxes compose). False, with nothing changed:
// no local game, the box limit, or the map has no room for the brushes (said on the console).
bool promote(const glm::dvec3& lo, const glm::dvec3& hi, PromoteStats& st);

// The promoted boxes (the renderer's discard: vr_worldholes.cpp's buffer), and a count that changes with them.
[[nodiscard]] int      boxCount();
void                   box(int i, glm::vec3& lo, glm::vec3& hi);
[[nodiscard]] unsigned version();

// Whether one of the sky's brushes meets lo..hi (an explosion carves no wall with sky in it: vr_blastcarve.cpp).
[[nodiscard]] bool skyIn(const glm::dvec3& lo, const glm::dvec3& hi);

// A world brush's kind (the classification: 0 breakable, 1 bedrock, 2 the sky's; -1 none), by its index.
[[nodiscard]] int kindOf(int worldBrush);

// Saved games: `prefix` (the brushes' lines) and the boxes' lines after it, valid until the next call; the boxes read
// before a load (readSaveLines) and set again after it (restoreAfterLoad, after the brushes').
[[nodiscard]] const char* saveLines(const char* prefix);
void                      readSaveLines(const char* text);
void                      restoreAfterLoad();

// vr_geomod_test (the self-test), vr_geomod_dump.
void registerCommands();

} // namespace qvr::geomod
