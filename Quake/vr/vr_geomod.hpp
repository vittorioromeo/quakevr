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
struct qmodel_s;  // (gl_model.h)
struct edict_s;   // (progs.h)

namespace qvr::brushes
{
struct Face;
}

namespace qvr::geomod
{
[[nodiscard]] bool visibleInOpening(const struct qmodel_s* world,
                                    const unsigned char*   pvs,
                                    const glm::vec3&       lo,
                                    const glm::vec3&       hi);
// One bit of VR_GeomodFatPVS's row: whether the PVS `pvs` (`bytes`) of a view at `org`, opened through the carve, has
// the PVS bit `bit`; the same answer without making the row (PF_pvsvisible: a stealth noise's listeners, one bit each).
[[nodiscard]] bool fatPvsHas(const struct qmodel_s* world, const unsigned char* pvs, int bytes, const glm::vec3& org, int bit);

// The promoted pieces' brush groups (vr_brushes.hpp's Brush::group): breakable, bedrock (the void: left whole by
// every carve, drawn darker), and the reinforced core (geomodprotect, "Protected progression" below: left whole, lit as
// the rest).
inline constexpr int worldGroup   = 0x47454f00;
inline constexpr int bedrockGroup = 0x47454f01;
inline constexpr int coreGroup    = 0x47454f02;
// geomodents ("Static brush entities" below): a static brush entity's pieces, its submodel's number in the group (they
// are its: removed with it, merged only with each other), with its reinforced core's and func_illusionary's marks (a
// ghost piece is drawn and cut, never solid: its entity is SOLID_NOT).
inline constexpr int        entityGroupBase = 0x47460000;
inline constexpr int        entityCoreBit   = 0x2000;
inline constexpr int        entityGhostBit  = 0x4000;
inline constexpr int        entitySubMask   = 0x1fff;
[[nodiscard]] constexpr int entityGroup(int sub, bool core, bool ghost)
{
    return entityGroupBase | (sub & entitySubMask) | (core ? entityCoreBit : 0) | (ghost ? entityGhostBit : 0);
}
[[nodiscard]] constexpr bool isEntityPiece(int group)
{
    return (group & ~0xffff) == entityGroupBase;
}
[[nodiscard]] constexpr int entityPieceSub(int group)
{
    return isEntityPiece(group) ? group & entitySubMask : 0;
}
// Drawn, never solid (a func_illusionary's piece: the contents, the navmesh and the collision leave it out).
[[nodiscard]] constexpr bool isGhostPiece(int group)
{
    return isEntityPiece(group) && (group & entityGhostBit) != 0;
}
[[nodiscard]] constexpr bool isWorldPiece(int group)
{
    return group == worldGroup || group == bedrockGroup || group == coreGroup || isEntityPiece(group);
}
// A piece no carve cuts (vr_deform.cpp's cut leaves it whole).
[[nodiscard]] constexpr bool isUncarvable(int group)
{
    return group == bedrockGroup || group == coreGroup || (isEntityPiece(group) && (group & entityCoreBit) != 0);
}

// The most promoted boxes a map holds (a carve past them is refused). geomodcap: was 64 (the world's shaders tested
// every box a fragment); the shaders test only the boxes of a fragment's grid cell now (vr_geomod_draw.cpp).
inline constexpr int maxBoxes = 4096;

struct PromoteStats
{
    int    promoted = 0;   // world brushes met (each made as pieces, or already promoted there)
    int    pieces   = 0;   // runtime brushes made
    int    bedrock  = 0;   // ... of which bedrock
    int    core     = 0;   // ... of which reinforced core (geomodprotect)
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
struct Preview;
bool stage(const glm::dvec3& lo, const glm::dvec3& hi, Preview* preview = nullptr);
// Its job waited for, its result kept; whether a preview's job still runs. The renderer asks too, so both go through
// the server's registered operations (geomodnet::WorldOps): client code never links to the server's module.
void               joinStage();
[[nodiscard]] bool previewRunning();
// ... the server's own, those operations. `retiring`: a preview about to go, no longer the job's.
void               joinStaged(Preview* retiring = nullptr);
[[nodiscard]] bool stagedPreviewRunning();
// Local rocket in flight. These jobs make no visible edits. Accept only on an exact impact.
bool               predictPromotion(const glm::dvec3& lo, const glm::dvec3& hi, Preview& preview);
bool               acceptPromotion(Preview& preview);
void               discardPrediction();
bool               advance(double budgetMs, PromoteStats& st, bool& ok, double until = 0.0);
[[nodiscard]] bool staging();
// A staged promote dropped (its job joined; `removePieces`: its hidden pieces removed, else left to the world's reset).
void cancelStaged(bool removePieces = false);

// Each server frame while explosions carve (vr_blastcarve.cpp): the map's classification of its brushes (bedrock, sky)
// started on the pool if not made yet, so the map's first blast does not wait for it (0.8 s on vrstart).
void prepare();
// prepare's job finished (the server's world about to go: the job reads it). questfinal: a scenario set vr_geomod on in
// the hub, whose classification was still running as the next map shut its server down.
void finishLoads();
// The running jobs that read the hull's brushes (a staged promote's, the classification) waited for, their results
// kept: before those lists grow (vr_hull.cpp subOf: an external model's brushes).
void joinHullReaders();

// The destructible world's switch (vr_geomod, experimental, Normal by default; geomodflag): off, nothing carves anew
// (an explosion, a carve command), the map's brushes are not classified and no carve record goes to remote clients --
// the game as 1.1. The carved world's hooks (collision, PVS, the renderer's discard, Box3D, the shadows, the decor) are
// driven by the boxes alone, so with none they cost nothing; a saved game's boxes are restored either way.
[[nodiscard]] bool enabled();
// Unrestricted (vr_geomod 2, named Extreme until volname; geomodprotect2; his words 2026-12-11: "destroy pretty much
// anything, even locked doors. There will be no reinforced concrete"): no protection zones (protectedZones empty
// whatever vr_geomod_protect says), and doors that need a key and secret doors come off as the others
// (vr_geomoddoors.cpp). What stays: the bedrock round the void (a carve never opens the map to the outside), the sky's
// walls, the lifts', trains' and buttons' own brush models (movers, never carved), doors too small, too big or no
// upright panel (geomoddoors' rules). A rule (QVR_RULE): a remote client replays the host's carves with the host's
// mode.
[[nodiscard]] bool extreme();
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
bool textureAt(const glm::dvec3& at, const glm::dvec3& normal, char (&out)[16], brushes::Face* alignment);
// True when the BSP's wood grain runs along the vertical texture coordinate.
[[nodiscard]] bool verticalGrain(const char* texture);
inline bool        textureAt(const glm::dvec3& at, const glm::dvec3& normal, char (&out)[16])
{
    return textureAt(at, normal, out, nullptr);
}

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
// coreName: the reinforced core's built-in (geomodprotect, made the same way, rockTexture gives it too): grey poured
// concrete with rusty rebar exposed in a mesh, given to a core piece's cut faces.
inline constexpr const char* rockName = "qvrbedrock";
inline constexpr const char* coreName = "qvrconcretecore";
[[nodiscard]] const char*    bedrockTexture();
[[nodiscard]] ::texture_s*   rockTexture(const char* name);

// The walls' insides (geomodinsides, his words 2026-12-11: "a dedicated texture for the wall's insides ... on a
// per-material basis"): a face a cut makes inside a wall (a crater's, the promote's box and splits: vr_deform.cpp
// cutSolve, vr_geomod.cpp piecesOf) takes insideTexture(the wall's texture), world-aligned; the wall's own faces keep
// theirs. The mapping is data: quakevr/data/geomod_insides.txt, read at each map's load (loadMaterials) -- `texture
// <glob> <inside>` and `material <name> <inside>` rules (the wall's material: blastcarve::materialOf), the first
// that matches wins; an inside is a built-in below (metal: dark brushed steel plates with rivets; wood: raw splintered
// timber; stone: a broken stone core; brick: broken brick courses; concrete: grey aggregate; dirt: soil), `rock` (the bedrock's),
// `wall` (the wall's own: as before) or a texture of the map's. Each built-in tiles at 128, a texel a unit, made at
// load in the Quake palette (no id asset; rockTexture gives them; mipmapped, the heights' normal map).
// vr_geomod_insides 0 (World > Destructible World, a rule: a client replays the host's carves): every cut face the
// wall's texture, as before. An inside's own name (and the bedrock's, the core's) maps to itself: cut again, the same.
// carvetex (his words 2026-12-12: "the 'dirt' inner carving texture looks more like rocks than dirt"): `dirt`, dark
// fine-grained soil with clods, a few pebbles and root hairs -- what the ground's material shows (it was the bedrock's
// rock). Each built-in's look is tuned live (Debug > Tunables, "Carve Look"): its brightness, contrast, saturation,
// relief (its bumps and its parallax depth) and size on the faces -- vr_geomod_look_<inside>_*, applied by the world
// shader's call (VR_GeomodCallLook: r_world.c's R_BModelCallCache; no texture is made again).
inline constexpr int         insideCount = 6;
inline constexpr const char* insideNames[insideCount] =
    {"qvrinmetal", "qvrinwood", "qvrinstone", "qvrinbrick", "qvrinconcrete", "qvrindirt"};
inline constexpr int builtinTextureMax = 2 + insideCount; // the bedrock, the core, the insides
// `wall` itself when no rule gives another (or it is null or empty). Pure: any thread (the carves' pool).
[[nodiscard]] const char* insideTexture(const char* wall);
[[nodiscard]] const char* insideTexture(const char* wall, bool enabled); // worker uses the gathered setting

// Read once before server spawn or when loading a remote replica, before publishing any carve work.
void               loadMaterials();
[[nodiscard]] bool usesInside(const char* name);

// geomodcutpool: the built-ins (the bedrock, the core, the insides the rules use) made and uploaded at the map's load
// when carving is on (VR_NewMap's prewarm), not by the first piece that takes one: 8-15 ms of that piece's build, the
// promote's frame on vrstart.
void prepareRock();
// geomodbatch: the built-ins made so far (their texture loaded), into `out` (builtinTextureMax at most): the world's
// texture arrays take them too (vr_worldarrays.cpp), so that the pieces' cut faces merge into the world's draws on the
// bound path.
[[nodiscard]] int madeRockTextures(::texture_s* out[builtinTextureMax]);
// insidesgrunge: every built-in written to a PNG at `path` (a row each: its colours, lit by its relief two ways, its
// heights; vr_geomodx_test insidesdump), made if not yet. Main thread.
bool dumpBuiltins(const char* path);

// Protected progression (geomodprotect, his words 2026-12-10: "geometry within distance of those elements ... has a
// destructible surface layer, but an indestructible unique-looking reinforced concrete or steel texture underneath";
// vr_geomod_protect, on by default; World > Destructible World). The map's progression elements (protectZones: key
// doors, secret doors, lifts and trains with the whole of the way they go, buttons, the episode and boss gates) each
// make a zone: its box grown by vr_geomod_protect_radius (an upright panel's -- a door, button, gate -- only by
// vr_geomod_protect_across through its own wall: geomodprotect2). A breakable world brush's part inside a zone carves
// only to vr_geomod_protect_depth under the brush's ORIGINAL faces toward open space (sampled as the classification
// samples); past that is the reinforced core: its own pieces (coreGroup, coreName's look), never cut, saved and sent as
// the others. A wall thinner than twice the depth keeps a core at a smaller depth (halved until one is left; a wall too
// thin even for that is all core, its faces as they were). So a blast strips the surface layer and never opens a hole
// there. The zones come from the world model's entity lump (its classnames and keys, the submodels' boxes): the same on
// a server and on a remote client replaying the carve. The movers themselves are brush models, never carved.
enum class ProtectKind : int
{
    KeyDoor,    // func_door with a key (spawnflags 8 gold, 16 silver; AD's customkey), its slide included
    SecretDoor, // func_door_secret, its way (aside or down, then along)
    Lift,       // func_plat, its way down ("height", else its height less 8)
    Train,      // func_train, every path corner it stops at
    Button,     // func_button, its press included
    Gate,       // func_episodegate, func_bossgate
    Count
};
[[nodiscard]] const char* protectKindName(ProtectKind k);
struct ProtectZone
{
    glm::dvec3  lo{0.0}, hi{0.0}; // grown by the radius
    ProtectKind kind{ProtectKind::KeyDoor};
    int         model{0}; // its submodel (*N)
};
// The zones of `world` (null: none), each element's box grown by `radius` (main thread: the lump's parse).
void protectZones(const ::qmodel_s* world, double radius, za::Vector<ProtectZone>& out);
// The zones this map's carves keep to now (empty with vr_geomod_protect 0), made on first use and again when the
// settings change.
[[nodiscard]] const za::Vector<ProtectZone>& protectedZones();
// The self-test's probe: the world brush holding `p`, its kind, its faces toward open space, whether thin, the depth
// its core is pushed in by (-1: none) and the zones it meets, on the console.
void protectProbe(const glm::dvec3& p);

// Static brush entities (geomodents, his go 2026-12-10: "Would be nice if this was possible"): a brush entity that
// never moves and is never toggled carves as the world does. The list (staticEntities, from the entity lump: the same
// on a server and a remote client): func_wall and func_illusionary (id1, the mission packs and Arcane Dimensions; AD's
// func_detail_* and func_group are merged into the world by its compiler: world brushes already) with no targetname
// (a targetname lets the game use it: id1's func_wall frame switch, AD's entity states, killtarget), no see-through
// "alpha", no "origin". Not on it: doors, plats, trains, buttons, func_episodegate/func_bossgate (the gates: QC removes
// them), func_breakable (AD's own break), func_togglewall, func_skill. At a carve the entity must still be there as
// it spawned (the server: its edict at the origin, unturned, frame 0, solid or not as its class; a remote client: seen
// so), or have been made static (makestatic: id1's func_illusionary, AD's static walls: drawn, never solid).
// Their brushes (their submodel's solid leaves, hull::subSolids) promote and cut as the world's: the same box, the
// same looks (their own surfaces'), protection zones and cores; never bedrock. The pieces are the entity's
// (entityGroup): QC removing it removes them (serverFrame). Inside a box the entity's own model gives way as the
// world's does: its faces discarded (the renderer: carvedModelDrawn), its collision its brushes less the boxes
// (VR_GeomodClipEntity). A func_illusionary's pieces are ghosts: drawn and cut, never solid.
struct StaticEntity
{
    int  model{0};     // its submodel (*N)
    bool ghost{false}; // func_illusionary
};
// The list of `world` (null: none; main thread: the lump's parse).
void staticEntities(const ::qmodel_s* world, za::Vector<StaticEntity>& out);
// Whether entity `num` (a server edict) is a static brush entity carves take now (an explosion's surface on it is
// carved: vr_blastcarve.cpp).
[[nodiscard]] bool carvableEntity(int num);
// Whether entity `num` is a runtime brush that a carve cuts: not the bedrock, nor a protected wall's core.
[[nodiscard]] bool carvablePiece(int num);
// Whether a drawn brush entity (the client's: its model, origin, angles, frame, alpha) is a static brush entity whose
// faces give way inside the boxes (r_world.c, through VR_GeomodCarvedBModel). Main thread.
[[nodiscard]] bool carvedModelDrawn(const ::qmodel_s* model, const float* origin, const float* angles, int frame, int alpha);
// Submodel `sub`'s pieces now: solid and ghost (the self-test).
void entityPieces(int sub, int& pieces, int& ghosts);
// Each server frame (vr_blastcarve.cpp's): a static brush entity QC removed takes its pieces with it.
void serverFrame();

// The hub's pines have solid trunks but decorative crowns. A gap across
// the trunk releases everything rooted above it. Shared by host and replica.
struct Pine
{
    glm::vec3 lo{}, hi{};
    float     split{1e30f};
    bool      removed{};
};
[[nodiscard]] const za::Vector<Pine>& hubPines();
void                                  fellPines();
// PF_makestatic (through VR_GeomodNoteStatic): a static entity made of `ent` (its model kept: a static brush entity's).
void noteStatic(const ::edict_s* ent);

// The visibility through the carve (vr_geomod_vis.cpp; the hooks: SV_FatPVS, PF_newcheckclient, R_ChooseVis and
// SV_WriteEntitiesToClient through vr_api_content.h / vr_api_render.h). Its openings (the boxes that meet), their open
// leaves and the cost of making them (at the first view after a carve).
struct VisStats
{
    int    openings = 0, leaves = 0;
    double ms = 0.0;
};
[[nodiscard]] VisStats visStats();
// How many of the map's leaves' PVS, read straight from the compressed rows, differ from Mod_LeafPVS's (the self-test's).
[[nodiscard]] int leafPvsWrong();
// One non-solid BSP leaf of the opening containing p (1-based, 0 if none). Main thread.
[[nodiscard]] int openingLeafAt(const glm::vec3& p);

// vr_geomod_test (the self-test), vr_geomod_dump.
void registerCommands();

// For the tests (vr_geomod_test.cpp): the gaps seen from a crater whose spine runs a to b -- rays from its open points
// (at fifths) in 128 directions that stop on nothing drawn (the void, or the far rooms through an undrawn face);
// `rays`: those cast; `first`: where the first gap's ray stopped. `pass`: the entity the rays ignore. Counted: the gaps
// within `within` units of the ray's start (a carve's own: the map's, far off, are not its doing).
[[nodiscard]] int craterGaps(const glm::dvec3& a, const glm::dvec3& b, edict_s* pass, double within, int& rays, glm::dvec3& first);

} // namespace qvr::geomod
