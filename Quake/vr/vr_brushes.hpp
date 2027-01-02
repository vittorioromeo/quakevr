// vr_brushes.hpp -- runtime brushes (docs/vr-port/BRUSH_TOOL.md): convex brushes made in the game (the toolgun's Brush
// tool, the vr_brush_* commands) that are the map's own kind of geometry. Each is a server entity, `func_qvr_brush`
// (SOLID_BSP, MOVETYPE_PUSH), whose model `*qvrbrush/<id>` is a brush model made in memory from the brush's planes: its
// own planes, hull 0 as a chain of nodes (one a face, the last behind them all solid), hulls 1 and 2 as chains of the
// planes pushed out by Quake's boxes, its faces as surfaces with the map's textures. So everything that reads brush
// models meets it as it meets a door: Quake's collision (players stand and climb on it, monsters walk on it and can't
// see through it), Box3D's movers (props and ragdolls), the ledges (climbing, mantling), the toolgun's aim, traces. It is
// drawn by Ironwail's brush path from a slot of its own at the end of the brush buffers (r_brush.c's reserve): the world
// shader's light, dynamic lights and their shadows, decals, detail; its faces' lightmaps in a rectangle of its own, lit
// flat at once then baked in the game (vr_brushlight.cpp), or light.exe's after a full bake (vr_brushbake.cpp).
// Saved games keep the brushes (their `// qvrb` lines); brush files keep a map's (vr_brush_save / vr_brush_load).
//
// The brush is the truth, everything else is made from it: planes (outward normals and distances, world space) with
// each face's texture and its Valve 220 alignment, the same text as a .map's brush (toText / fromText), so a save's
// lines, a brush file, a duplicate, the network and a bake can all carry it as text. Any convex set of up to 16 planes
// (the tool's boxes, wedges, cylinders and pyramids, turned or not; hulls 1 and 2 with Quake 2's bevels).
//
// The model's name is per brush id (not per change): an id is reused after its brush goes, its model made again in
// place (the same qmodel_t: the precache list never fills), and the systems that keep things per model learn of the
// change (revision(): Box3D's mover hulls; the ledges and decals told).

#pragma once

#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/mat3x3.hpp>

#include "vr_lightfixtures.hpp"
#include "q_defs.h"
#include "gl_model.h"
#include "world.h"

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/String/String.hpp"
#include "Zancle/String/StringView.hpp"
#include "Zancle/Vocabulary/FunctionRef.hpp"
#include "Zancle/Vocabulary/Span.hpp"

namespace qvr::brushes
{
void               syncLayouts();
[[nodiscard]] bool trySyncLighting();
void               syncLighting(); // Join optional local lighting readers before changing collision or models.

constexpr const char* className   = "func_qvr_brush";
constexpr const char* modelPrefix = "*qvrbrush/"; // + the id
constexpr const char* groupPrefix = "*qvrgroup/"; // + the group's index + 1 (geomodcap2: a cell's world pieces)
constexpr int         maxFaces    = 16;           // a brush's planes (its lightmap strip has a texel each)
// A brush thinner than this on an axis is a sliver, of no volume (bounds, invalid). geomodslot: it was a unit, and a
// small carve's pieces round its hole thinner than that were dropped -- the wall's face gone in a slot the hole's width
// up and down it (the drill's bores); the pieces are made down to this (the world's own slivers' measure, geomod).
constexpr double minExtent = 1.0 / 32.0;

// One plane of a convex brush: its outward normal and distance (dot(p, normal) <= dist inside), world space; the
// texture by name (one of the map's), and its alignment as a Valve 220 .map writes it: the texture's s and t axes
// (world), their offsets in texels, the rotation (informative: the axes carry it) and the texels' scale.
struct Face
{
    glm::dvec3 normal{0.0, 0.0, 1.0};
    double     dist{0.0};
    char       texture[16]{};
    glm::dvec3 uAxis{1.0, 0.0, 0.0}, vAxis{0.0, -1.0, 0.0};
    double     uOffset{0.0}, vOffset{0.0};
    double     rotation{0.0};
    double     scaleU{1.0}, scaleV{1.0};
};

enum class Kind : int
{
    Solid, // (stage 1: the only one; detail, non-solid and clip later)
};

struct Brush
{
    int              id{0};    // stable while it lives (its model's name); 0: not made
    za::U32          rev{0};   // changed with each edit
    int              group{0}; // 0: alone (groups later)
    Kind             kind{Kind::Solid};
    za::Vector<Face> faces;
};

// ---------------------------------------------------------------------------------------------------------------------
// The brush itself.

// An axis-aligned box lo..hi, every face `texture`, aligned to the world (Quake's default axes).
[[nodiscard]] Brush box(const glm::dvec3& lo, const glm::dvec3& hi, const char* texture);

// The shapes the tool makes (vr_toolgun_brush_shape), each filling a box.
enum class Shape : int
{
    Box,
    Wedge,    // a ramp: its slope rising from the low end's bottom edge to the high end's top edge
    Cylinder, // a prism of `sides` faces round the up axis (its polygon stretched to the box)
    Pyramid,  // `sides` faces from the base's polygon to the top's middle
    Count
};
[[nodiscard]] const char* shapeName(Shape s);
[[nodiscard]] Shape       shapeFromName(const char* name); // a name or a number; Box if neither
// A `s` filling lo..hi: its up (the cylinder's and pyramid's axis, the wedge's height) along axis `upAxis` the way
// `upSign` (the base on the other side), the wedge rising along `riseAxis` the way `riseSign` (another axis); a
// cylinder or pyramid of `sides` (3..12) faces round it. Every face `texture`, aligned to the world.
[[nodiscard]] Brush shape(
    Shape             s,
    const glm::dvec3& lo,
    const glm::dvec3& hi,
    int               upAxis,
    double            upSign,
    int               riseAxis,
    double            riseSign,
    int               sides,
    const char*       texture);
// The turn of Quake's angles (pitch yaw roll, degrees) as a brush model's turn it (held::axesFromAngles(.., true)'s:
// columns forward, left, up), in doubles (a quarter turn exact).
[[nodiscard]] glm::dmat3 turnFromAngles(const glm::dvec3& angles);
// Turned by `r` (a rotation) about `pivot`. `lockTexture`: the textures turn with the faces (as they lay on them);
// else each face gets the world's alignment (Quake's default axes for its new way).
void rotate(Brush& b, const glm::dmat3& r, const glm::dvec3& pivot, bool lockTexture);
// Stretched from its bounds lo..hi to lo2..hi2 (each axis on its own; the textures stay where the world puts them).
void scaleTo(Brush& b, const glm::dvec3& lo, const glm::dvec3& hi, const glm::dvec3& lo2, const glm::dvec3& hi2);
// Each face's polygon (world space, clockwise seen from outside; faces without area left out), with its face's index.
void forEachPolygon(const Brush& b, za::FunctionRef<void(int face, const glm::dvec3* points, int count)> f);
// Whether every face's normal is one of the world's axes (a box, or a box's kin: the Resize handles move its faces).
[[nodiscard]] bool axial(const Brush& b);
// A face's Valve axes as Quake's default for its plane (the world's axis nearest its normal), offsets 0, scale 1.
void defaultAlignment(Face& f);
// Its polyhedron's bounds; false if it has no volume (fewer than four faces with area, or a side under minExtent).
[[nodiscard]] bool bounds(const Brush& b, glm::dvec3& lo, glm::dvec3& hi);
// Null if it is a brush that can be made, else why not.
[[nodiscard]] const char* invalid(const Brush& b);
// Moved by `delta` (its planes and its textures with it: the texture stays on the faces).
void translate(Brush& b, const glm::dvec3& delta);

// A face's numbers in one order (normal, dist, uAxis, vAxis, uOffset, vOffset, rotation, scaleU, scaleV): the exact
// lines below, the carved world's checksums and dumps (vr_geomod_net.cpp).
constexpr int faceNumberCount = 15;
void          faceNumbers(const Face& f, double (&v)[faceNumberCount]);
void          setFaceNumbers(Face& f, const double (&v)[faceNumberCount]);

// The .map text of a brush (Valve 220): a header comment (id, revision, group, kind), then "{", a line a face (three
// points on its plane, clockwise seen from outside, its texture, [ u ] [ v ] rotation scales), "}". After each face's
// line a comment "// qvrexact" with its numbers' bits (hex): fromText takes them over the points' plane when they
// agree with it (a saved game's carved pieces back to the bit, xplatmath; a hand edit of the points keeps the points).
void toText(const Brush& b, za::String& out);
// One brush from that text (the header comment optional; its id kept if there); false with `error` set if it isn't one.
bool fromText(za::StringView text, Brush& out, za::String& error);

// ---------------------------------------------------------------------------------------------------------------------
// The brushes of this map (the listen server's).

// Made (a new id, its entity spawned), returning the id; 0 if refused (said on the console: why). `wantId`: that id
// if it is free (undo, a saved game's brushes), else a new one.
int create(const Brush& b, int wantId = 0, bool hidden = false);
// geomodperf3: a brush made `hidden` (create) is shown: its entity gets its model and is linked (drawn, collided).
void show(int id);
// A count that changes with every brush made, changed (its shape) or removed (a gather's snapshot still current).
[[nodiscard]] za::U32 editSerial();
// skylight3: ... with every model made of the carved world's own pieces (geomod::isWorldPiece) or of a group of them:
// while it stays, what a line met among them holds (blocks' worldPieces).
[[nodiscard]] za::U32 worldPieceSerial();
[[nodiscard]] bool    hidden(int id);
// geomodquest: whether brush `id`'s slot holds its model (a hidden one's light is laid out on the job pool and its slot
// written over the frames: shown only once ready, so never drawn from nothing); true when nothing is drawn here.
[[nodiscard]] bool ready(int id);
// Start the hidden pieces' layouts. Small batches can upload before the tick's deadline.
void startHiddenLayouts(double until);
// Whether the client draws every group these pieces are in already: what changes them shows in this frame. Else the change
// waits for the server's tick, whose update brings the entity (a wall gone, its pieces not there yet, is seen through).
[[nodiscard]] bool drawnNow(const za::Vector<int>& ids);
// Publish the cut's draw commands before rendering if all its slots are already uploaded.
void publishReadyGroups();
// Every brush's light and slot made now (the pool's layouts waited for): a save's flush, a wait that went on too long.
void settle();
// ... only these brushes' (geomodcutpool: a crater's pieces waited for too long; the others' left to the frames).
void settle(const za::Vector<int>& ids);

// geomodquest: removes then creates (a cut's, a merge's) made in one frame, the made brushes prepared before over the
// frames: their models built (a budget a frame), their light laid out on the pool and their slots written (free slots:
// beside the brushes they replace). The ids are remove-all-then-create-each's: each made the lowest free id in order.
// A swap whose brushes changed meanwhile (editSerial), or that could not prepare one, makes them the plain way.
//
// carvefast2: a made brush's model built ahead on the job pool (the solve's job; the main thread's swapPrepare then
// only takes a slot for it). A build looks its faces' textures up; some are made at their first use (the bedrock's and
// the insides' built-ins, the ladders'): the main thread resolves the names the job can meet before it is posted
// (noteTextures: the gathered brushes' faces'; noteTexture: a cut's inside), and the job reads only that table. A name
// the table lacks: no model (empty), and the main thread builds it as before.
struct TextureTable
{
    struct Item
    {
        char       name[16]{};
        texture_s* texture{nullptr};
        texture_s* unlit{nullptr}; // skylight: its twin without the glow (a lamp's, if a fixture is dark: `dark`)
    };
    za::Vector<Item>                items;
    za::Vector<lightfixtures::Dark> dark; // skylight: the fixtures whose lights are out, as the main thread had them
};
void noteTexture(const char* name, TextureTable& t); // (main thread)
void noteTextures(const Brush& b, TextureTable& t);  // (main thread)
namespace detail
{
struct Built;
struct GroupsAhead;
struct LaidLight;
} // namespace detail
class Prebuilt
{
public:
    Prebuilt() = default;
    ~Prebuilt();
    Prebuilt(Prebuilt&& o) noexcept : light{o.light}, built{o.built}
    {
        o.built = nullptr;
        o.light = nullptr;
    }
    Prebuilt& operator=(Prebuilt&& o) noexcept;
    Prebuilt(const Prebuilt&)                     = delete;
    Prebuilt&          operator=(const Prebuilt&) = delete;
    detail::LaidLight* light{nullptr}; // optional seed for this build
    detail::Built*     built{nullptr}; // (owned; null: none)
};
// The brush's model, as the main thread would build it (any thread: pure data and the table).
[[nodiscard]] Prebuilt prebuild(const Brush& b, const TextureTable& t);

struct Swap
{
    za::Vector<int>   remove; // removed first, in order
    za::Vector<Brush> made;   // then made, in order
    // (carvefast2: each made's model built ahead, or empty; used only when there is one for each made)
    za::Vector<Prebuilt> built;
    // (swapBegin's: each made's id to be, 0 refused; its prepared brush's key, 0 none: made the plain way)
    za::Vector<int>     ids;
    za::Vector<za::U32> keys;
    za::Vector<int>     preferredSlots; // combined promotion only: staged allocation order, resolved by beginPrepared
    za::SizeT           next{0};
    za::U32             serial{0};
    int                 waited{0};
    double              waitFrom{0.0}; // (Sys_DoubleTime at its first wait: geomodcutpool)
    // carvefast4: the models of the groups its commit changes, merged on the job pool while its pieces are prepared
    // (owned; null: none, the commit merges them itself); aheadTried: asked for once its pieces were staged
    detail::GroupsAhead* ahead{nullptr};
    bool                 aheadTried{false};
    Swap() = default;
    ~Swap();
    Swap(const Swap&)            = delete;
    Swap& operator=(const Swap&) = delete;
};
// Its ids worked out (remove and made set); nothing prepared yet.
void swapBegin(Swap& s);
// Prepares within `budgetMs` (1e9 or more: all now); true when every made brush is ready to be made.
bool swapPrepare(Swap& s, double budgetMs, double until);
// The removes and creates made (prepared or not: without a swapBegin, the plain way); how many brushes were made.
int                swapCommit(Swap& s);
[[nodiscard]] bool drawnNow(const Swap& s); // (drawnNow above, of all it removes and makes)
// Install a completely staged set at preselected free ids. A stale or incomplete set is discarded by the caller.
bool beginPrepared(Swap& s);
bool publishPrepared(Swap& s);
// What it prepared let go (a swap given up).
void swapDrop(Swap& s);
// carvefast4: the groups' models a swap's commit took ready-made from the pool (used), those it had to merge itself
// though one was made ahead (missed: the group's parts were not the ones foreseen), and, while checking (aheadCheck:
// a test's; each taken model also merged the plain way and compared), the ones that differed.
struct AheadStats
{
    int used{0}, missed{0}, checked{0}, differed{0};
    int bounds{0}, boundsDiffered{0}; // (checking: the installed pieces whose bounds were taken from their model)
};
[[nodiscard]] AheadStats aheadStats();
void                     aheadCheck(bool on); // (also zeroes the stats)
// The last create, change or removal undone (this map's, up to 64 back); false: nothing to undo. Said on the console.
bool undo();
// Changed (its model made again in place, its entity moved to it); false if there is no such brush or it can't be made.
bool change(int id, const Brush& b);
// Removed with its entity.
bool                       remove(int id);
[[nodiscard]] const Brush* find(int id);
// Live registry only. Equivalent to find followed by bounds, null for a missing or degenerate brush.
[[nodiscard]] const Brush* findWithBounds(int id, glm::dvec3& lo, glm::dvec3& hi);
[[nodiscard]] int          ofEntity(int num); // the brush entity `num` is (0: none)
// ... a group's entity's (geomodcap2: a cell's world pieces): its piece nearest `at` (world space: a trace's end)
[[nodiscard]] int ofEntityAt(int num, const glm::vec3& at);
[[nodiscard]] int ofModel(const char* modelName); // the brush whose model is named so (0: none; no search)
[[nodiscard]] int entityOf(int id);               // its entity (0: none)
[[nodiscard]] int count();
// How many the map has room for at once (geomodcap): the budget's slots (vr_brush_budget_mb; the reserve grows to them
// as brushes come) and the models' lists' room (an id a model).
[[nodiscard]] int capacity();
// ... the least a platform's own budget gives (a Quest's, on a map with light directions).
[[nodiscard]] int smallestCapacity();
// geomodcap: the reserve drawn from here now (0: none drawn here), the most it may grow to, the ids the models' lists
// have room for, a slot's bytes, the lightmap's bytes, and the growths this map with their time (ms).
struct ReserveStats
{
    int    slots{0}, maxSlots{0}, modelRoom{0}, slotBytes{0};
    double lightmapBytes{0.0};
    int    grown{0};
    double grownMs{0.0}, rebuildMs{0.0}, slotsMs{0.0};
};
void reserveStats(ReserveStats& out);
// The light of brush `id`'s face `face` (its index in Brush::faces): the first style's mean over its luxels (0..255,
// a lightmap byte), and whether that is the bake's (else the flat light); false if it has no light laid yet.
bool faceLight(int id, int face, double& mean, bool& baked);
// geomodlights: the brushes whose bounds meet lo..hi baked again (a light there switched off: vr_lightfixtures.cpp).
void rebakeIn(const glm::vec3& lo, const glm::vec3& hi);
// carvefast3 (a test's; vr_brush_rebake check): once the bakes, the fades and the world's relight are done, every
// brush baked again as it is and waited for -- false while it waits (asked again each frame); true at the end: the
// bakes landed, those that came out other than the light their brush had (none, if the rebakes the carves asked for
// left none out), and a hash of every brush's light. With baking off, hash the existing light without queuing work.
[[nodiscard]] bool rebakeCheck(int& landed, int& changed, za::U32& lightHash);
// Each brush, in id order.
void forEach(za::FunctionRef<void(const Brush&)> f);
// lmcolour: the slots' light as drawn (the lightmap's copy, read back as the shader reads it: a map of 3+ styles in
// three channel taps) against each brush's own light, every style of every luxel; brushes written and settled (no
// fade under way). `slots` checked, `maps3` maps of 3+ styles among them, `bad` maps drawn otherwise.
struct SlotLightCheck
{
    int slots{0}, maps{0}, maps3{0}, bad{0};
};
SlotLightCheck checkSlotLight(bool print);

// The carved world's replication (vr_geomod_net.cpp). While a journal is set, each brush made is added to `made` (as
// made: its id in), each removed to `removed` (as it was), and the next made take `ids` in order (a remote client's
// replay: the server's ids; empty: their own). A replica (a remote client, no server here) makes brushes while
// setReplica is on: their models alone, no entity (the replica draws them).
struct Journal
{
    za::Vector<Brush> made;
    za::Vector<Brush> removed;
    za::Vector<int>   ids;
    za::SizeT         nextId{0};
};
// A slot of the brush buffers' reserve taken for another model drawn from it (the carved world's floods,
// vr_geomod_water.cpp; -1: none free) and let go; the epoch changes when every slot is emptied (a map's reset: what
// was taken before is free again, not to be let go).
[[nodiscard]] int     takeRenderSlot();
void                  freeRenderSlot(int slot);
[[nodiscard]] za::U32 slotEpoch();

void setJournal(Journal* j); // null: none
void setReplica(bool on);
// A brush's model and its origin (its model's space's place in the world); false: no such brush, or no model yet.
bool modelOf(int id, qmodel_t*& model, glm::vec3& origin);

// The map's textures a brush may use (the world's; no sky, liquids or animated frames past the first), and whether one is.
[[nodiscard]] int        textureCount();
[[nodiscard]] texture_t* textureAt(int i);
[[nodiscard]] bool       usableTexture(const texture_t* t);
// skylight: the brushes with a lamp's texture touching lo..hi made again, their textures only (a fixture there went
// dark or was lit again: vr_lightfixtures.hpp); how many. Main thread.
int retexture(const glm::vec3& lo, const glm::vec3& hi);
// ... and the brushes' drawn faces whose texture `wanted` picks (vr_light_fixtures: the ones without glow).
[[nodiscard]] int facesWith(bool (*wanted)(const texture_s*));
// Automatic geometry always uses the map fallback. Editor selections belong to individual callers.
[[nodiscard]] const char* defaultTexture();
class TextureChoice
{
    char selected[16]{};

public:
    [[nodiscard]] const char* name() const;
    void                      select(const char* texture);
};

// ---------------------------------------------------------------------------------------------------------------------
// Keeping them: a saved game's lines and the brush files (quakevr/brushes/<map>.brushes).
//
// The text of all of them (a brush file's): `// qvrbrushes 1 map <name> bsp <the map's planes' hash>`, then each
// brush's .map text (its header with its id). Plain text, hand-editable; a brush with no header gets a new id.
void allToText(za::String& out);
// Brushes from such a text (or any run of .map brushes): made (`replace`: the map's own removed first; their ids kept
// where free). The number made; `warning` set if the text is another map's (made all the same).
int fromAllText(za::StringView text, bool replace, za::String& warning);
// The lines a saved game keeps (`// qvrb ` and a line of allToText, after its model list: comments COM_Parse skips);
// empty without brushes. Valid until the next call (SaveData_Fill, the main thread).
[[nodiscard]] const char* saveLines();
// A saved game being loaded: its brush lines read (VR_ReadSaveInfo, before the old game ends), and its brushes made again
// once its entities are back (VR_OnLoadGame): each on its own entity (its model's name has its id), their ids kept.
void readSaveLines(const char* saveText);
void restoreAfterLoad();

// A brush as a .bsp keeps it (the full bake's submodels, vr_brushbake.cpp), world space: its faces with area in its
// model's order (plane, polygon clockwise seen from outside, texture axes as a texinfo's, the world texture's name),
// hulls 1 and 2's planes (its faces and bevels pushed out by Quake's boxes), its bounds. False: it has no volume.
struct BakeShape
{
    struct Surface
    {
        glm::dvec3             normal{0.0, 0.0, 1.0};
        double                 dist{0.0};
        za::Vector<glm::dvec3> poly;
        glm::dvec4             vecs[2]{};
        char                   texture[16]{};
    };
    za::Vector<Surface>    surfaces;
    za::Vector<glm::dvec4> hulls[2];
    glm::dvec3             lo{0.0}, hi{0.0};
};
bool bakeShape(const Brush& b, BakeShape& out);
// The hash a brush's baked light is kept under (its faces' planes, textures and alignment: its .map text's).
[[nodiscard]] unsigned long long bakeHash(const Brush& b);

// ---------------------------------------------------------------------------------------------------------------------
// The models (any thread that reads models: the main one).

[[nodiscard]] bool    isRuntime(const qmodel_t* model);
[[nodiscard]] za::U32 revision(const qmodel_t* model); // changes each time its model is made again (0: not one)
[[nodiscard]] bool    isGroup(const qmodel_t* model);  // geomoddraw: a group's model (`*qvrgroup/<n>`, below)
// geomodcap2: a group's model (`*qvrgroup/<n>`: the world pieces of a cell of the world as one model and one entity):
// each shown piece's hull 0 planes (outward, world space: the model's), a convex part each (Box3D's mover pieces).
// False: not a group's model.
bool forEachPart(const qmodel_t* model, za::FunctionRef<void(za::Span<const glm::dvec4> planes)> f);
// ... the groups' models with something to draw (a remote client's replica draws them: vr_geomod_net.cpp), and
// whether a brush is drawn through one (not by its own model).
void forEachGroupModel(za::FunctionRef<void(qmodel_t* model)> f);
// darksquare: changes each time what a group draws does (its pieces' commands written, after their vertices): a
// cached picture of the carved world (the map lights' world depth, vr_lighting.cpp) drawn again then. 0: not a group's.
[[nodiscard]] za::U32 groupDrawSerial(const qmodel_t* model);
// ... changes in a batch make the groups again once, at its end (a crater's pieces shown in one frame, a save's load).
struct GroupBatch
{
    GroupBatch();
    ~GroupBatch();
    GroupBatch(const GroupBatch&)            = delete;
    GroupBatch& operator=(const GroupBatch&) = delete;
};
// The game's own changes (a crater's pieces promoted, merged, cut; obsidian set): not the player's edits, so none of
// vr_brush_undo's steps while one of these lives.
struct GameEdit
{
    GameEdit();
    ~GameEdit();
    GameEdit(const GameEdit&)            = delete;
    GameEdit& operator=(const GameEdit&) = delete;
};
[[nodiscard]] bool gameEditing();
// carvefast: a crater's rebake marks held to its end (vr_blastcarve.cpp serverFrame). Its promote, merges and cut
// each change brushes, and each change marks every brush within vr_brush_bake_reach to bake again: held, they are
// marked once, when the crater is done (their bakes begun once, not begun again at each of its four changes). Off:
// what was held marked now.
void               holdRebakes(bool on);
[[nodiscard]] bool inGroup(int id);

// vr_hull's narrower box (vr_hull_width) against a brush entity: Quake 2's box against convex planes (the brush's and
// its axial bevels), in its model's space from `start` to `end`; Quake's trace (the 1/32 back-off). False: not a
// runtime brush's.
bool clipBox(const qmodel_t*  model,
             const glm::vec3& start,
             const glm::vec3& mins,
             const glm::vec3& maxs,
             const glm::vec3& end,
             trace_t&         trace);

// The client's brush faces whose box meets lo..hi (world space: the entities as drawn), as polygons (world space,
// clockwise seen from outside) with their outward normals and their brush's id: the decals laid on them.
void facesIn(const glm::vec3&                                                                       lo,
             const glm::vec3&                                                                       hi,
             za::FunctionRef<void(za::Span<const glm::vec3> poly, const glm::vec3& normal, int id)> f);
// Whether a brush other than `except` is in the way from `a` to `b` (the listen server's brushes where they are made:
// the bake's shadows).
// skylight3: worldPieces: only the carved world's own pieces (geomod::isWorldPiece: what is left of its brushes), no
// built or loose brush.
[[nodiscard]] bool blocks(const glm::vec3& a, const glm::vec3& b, int except, bool worldPieces = false);
// The nearest brush face along the line (the client's entities): where, its normal, how far along (0..1); false: none.
bool traceLine(const glm::vec3& start, const glm::vec3& end, glm::vec3& where, glm::vec3& normal, float& fraction);

// ---------------------------------------------------------------------------------------------------------------------
// Hooks.

void registerCommands();
void registerDiagCommands(); // vr_brush_selftest, vr_brush_trace (vr_brushes_diag.cpp)
// A new world (its mem::Reset, ResetEvent::ServerWorld): the brushes gone with the map.
void reset();
// An entity removed (vr_builtins.cpp onEdictFree): its brush goes with it.
void edictFreed(int num);
// Host frame before simulation. Restore map brushes and rebuild dirty group hulls even without a renderer.
void updateWorld();
// Only when drawing a client view. Upload changed slots and advance their lighting.
void updateView();

} // namespace qvr::brushes
