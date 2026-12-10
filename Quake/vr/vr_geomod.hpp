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
// outer wall ends in a bedrock surface (a dark rock texture, drawn darker still: the bake's vr_brush_bedrock_shade),
// never the void; every wall a room faces is breakable. Past the map's box (the world model's bounds) nothing is
// carved (geomodvoid): a region's part outside it is all bedrock, made where no world brush is, so a tunnel dug toward
// the map's edge ends on bedrock there. The sky's brushes are never promoted. The pieces are sent to
// every client past the PVS (a piece behind a wall or inside the compiled world's solid is in no PVS: the crater's back
// went missing). The map keeps its PVS, opened through the boxes (vr_geomod_vis.cpp): a view in a crater sees what
// its open leaves see, a room sees the room behind a hole. Saved games keep the boxes (their `// qvrgeo` lines; the
// pieces are runtime brushes, which saves keep already). A map change empties it. The navmesh opens through a carve
// (vr_nav.cpp: the tiles a box reaches rebuilt from the carved world, NAVMESH.md 26). Explosions, debris: DEFORMATION.md.

#pragma once

#include <glm/vec3.hpp>

#include "Zancle/Container/Vector.hpp"

struct texture_s; // (gl_model.h)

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
    int    promoted = 0;   // world brushes met (each made as pieces, or already promoted there)
    int    pieces   = 0;   // runtime brushes made
    int    bedrock  = 0;   // ... of which bedrock
    int    sky      = 0;   // world brushes left as they are (the sky's)
    double ms       = 0.0; // the main thread's (over its frames)
    int    frames   = 1;   // the frames its brushes took (advance)
};

// The world in lo..hi promoted (the part not promoted before: overlapping boxes compose). False, with nothing changed:
// no local game, the box limit, or the map has no room for the brushes (said on the console).
bool promote(const glm::dvec3& lo, const glm::dvec3& hi, PromoteStats& st);

// The same in frames (geomodperf3: a crater's, vr_blastcarve.cpp). stage: its pieces (and the collision's carve after
// it: hull::postCarved) made on the job pool, the frames going on; false: refused, as promote. advance, each frame
// after: false while the pool works, then the pieces made as brushes, hidden (brushes::create's `hidden`), until
// `budgetMs` of them a frame; in the frame the last is made they are shown and the box applied at once (the renderer's
// discard, the collision, the PVS openings, the record): true, `ok` whether it carved, `st` filled. Then the same
// pieces as promote's, with the same ids when no other brush is made meanwhile. One at a time (a stage drops the last).
bool               stage(const glm::dvec3& lo, const glm::dvec3& hi);
bool               advance(double budgetMs, PromoteStats& st, bool& ok);
[[nodiscard]] bool staging();
// A staged promote dropped (its job joined; `removePieces`: its hidden pieces removed, else left to the world's reset).
void cancelStaged(bool removePieces = false);

// Each server frame while explosions carve (vr_blastcarve.cpp): the map's classification of its brushes (bedrock, sky)
// started on the pool if not made yet, so the map's first blast does not wait for it (0.8 s on vrstart).
void prepare();

// The destructible world's switch (vr_geomod, experimental, off by default; geomodflag): off, nothing carves anew (an
// explosion, a carve command), the map's brushes are not classified and no carve record goes to remote clients -- the
// game as 1.1. The carved world's hooks (collision, PVS, the renderer's discard, Box3D, the shadows, the decor) are
// driven by the boxes alone, so with none they cost nothing; a saved game's boxes are restored either way.
[[nodiscard]] bool enabled();
// Whether the map's classification is made or on its way (prepare; the self-test's "nothing at map start" check).
[[nodiscard]] bool classified();

// The promoted boxes (the renderer's discard: vr_geomod_draw.cpp's buffer), and a count that changes with them.
[[nodiscard]] int      boxCount();
void                   box(int i, glm::vec3& lo, glm::vec3& hi);
[[nodiscard]] unsigned version();
// The boxes as lo, hi pairs, and the boxes set to a list (each world brush meeting one promoted again, the collision's
// carve made again): a remote client's replica (vr_geomod_net.cpp: its rollback, the server's pieces taken as they are)
// and a saved game's load.
[[nodiscard]] const za::Vector<glm::dvec3>& boxList();
void                                        setBoxes(const za::Vector<glm::dvec3>& boxes);
// The world brushes the boxes promoted (hull::worldSolid's indices; the floods' surfaces, vr_geomod_water.cpp).
[[nodiscard]] const za::Vector<int>& promotedList();

// Whether one of the sky's brushes meets lo..hi (an explosion carves no wall with sky in it: vr_blastcarve.cpp).
[[nodiscard]] bool skyIn(const glm::dvec3& lo, const glm::dvec3& hi);

// The texture of the surface at `at` facing `normal` (out of the solid): a runtime brush's face there (a promoted
// piece, a chunk), else the world's own surface; false (out empty): none (geomodkinds: the wall's material).
bool textureAt(const glm::dvec3& at, const glm::dvec3& normal, char (&out)[16]);

// A world brush's kind (the classification: 0 breakable, 1 bedrock, 2 the sky's; -1 none), by its index.
[[nodiscard]] int kindOf(int worldBrush);

// Saved games: `prefix` (the brushes' lines) and the boxes' lines after it, valid until the next call; the boxes read
// before a load (readSaveLines) and set again after it (restoreAfterLoad, after the brushes').
[[nodiscard]] const char* saveLines(const char* prefix);
void                      readSaveLines(const char* text);
void                      restoreAfterLoad();

// The bedrock's look (vr_geomod_rock.cpp): every bedrock piece's face takes bedrockTexture(), aligned to the world
// (Quake's default axes: no stretch on a cut face) -- vr_geomod_bedrock_texture if the map has a usable texture so
// named, else the built-in rock (rockName: a dark tileable stone made at load, no id asset; mipmapped, with the
// world's normal map from its heights). rockTexture: the built-in for the brushes' models (vr_brushes_model.cpp's
// worldTexture: a name no map has), uploaded when the texture manager lacks it; null for another name.
inline constexpr const char* rockName = "qvrbedrock";
[[nodiscard]] const char*    bedrockTexture();
[[nodiscard]] ::texture_s*   rockTexture(const char* name);

// The visibility through the carve (vr_geomod_vis.cpp; the hooks: SV_FatPVS, PF_newcheckclient, R_ChooseVis and
// SV_WriteEntitiesToClient through vr_api_content.h / vr_api_render.h). Its openings (the boxes that meet), their open
// leaves and the cost of making them (at the first view after a carve).
struct VisStats
{
    int    openings = 0, leaves = 0;
    double ms = 0.0;
};
[[nodiscard]] VisStats visStats();

// vr_geomod_test (the self-test), vr_geomod_dump.
void registerCommands();

} // namespace qvr::geomod
