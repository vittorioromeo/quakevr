// vr_brushlight.hpp -- the runtime brushes' light (docs/vr-port/BRUSH_TOOL.md 3.4; vr_brushes.cpp): each face's lightmap
// laid out in its brush's rectangle of the lightmap (r_brush.c's reserve, QVR_BRUSH_SLOT_LMW x LMH), lit at once with
// the light the map has where the face is (one colour), then baked in the game, a few milliseconds a frame:
//
// - the map's light entities as Quake's and ericw-tools' light computes them ("light", "wait", "delay", "_color",
//   spotlights by "mangle" or "target", "_anglescale"), each traced from the luxel to the light through the world's hull 0
//   and the other brushes (their shadows); each light in its own lightstyle's map (up to four a face, as Quake's), so a
//   brush in a flickering room flickers with it and a switched light's share comes and goes with the switch;
// - the map's sunlight ("_sunlight", "_sun_mangle", "_sunlight_color"), traced to the sky, and its minimum ("light",
//   "_minlight");
// - what the map's own light has where the face is that its lights don't explain (bounce, the sky's dome, glowing
//   textures, a relit map's extras): the world's light under a point off the face's middle less the same lights' sum at
//   that spot of the floor, added to the face (vr_brush_bake_fill);
// - a crater's cut faces (inside the solid the map had: no light of the map's describes them), each luxel: the light
//   the crater's openings let in -- along 26 ways, the lit world surface where the map's solid ends, if the luxel sees
//   it; by each way's cosine to the face, plus a share thrown back by the crater's other faces -- where the lights'
//   own light is less (craterFill; times vr_brush_bake_fill). A luxel sees as much of the openings as its place
//   does, so neighbouring faces are lit alike. Made at every other luxel each way, the rest from those (fillFace);
// - a luxel whose point is in solid (under a neighbouring brush or the world: never seen itself) takes its lit
//   neighbours' light, so the lightmap's filter does not darken the lit ones beside it (spreadFace).
//
// The light directions (deluxemaps) are the lights' (weighted by what each gives), in the world shader's frame. A
// brush's bake is dropped if it changed meanwhile (its light serial), and made again when a brush near it changes (its
// shadows). The bake's light values are light.exe's halved (its rangescale: a lightmap byte of 128 is full light).
//
// geomodperf2: the bake runs on the job pool (up to vr_brush_bake_workers brushes at once, vr_brush_bake_ms each a
// frame), started by run() and stopped (sync) before anything it reads changes: the runtime brushes (vr_brushes.cpp's
// create, change, remove, reset), the carved world (vr_hull.cpp setCarved), the world itself (the resets). It reads the
// world's light with the light styles' averages taken on the main thread (R_LightPointStyles), never the globals.

#pragma once

#include <glm/vec3.hpp>
#include <glm/vec4.hpp>

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Container/SmallVector.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Vocabulary/FunctionRef.hpp"
#include "Zancle/Vocabulary/Span.hpp"
#include "vr_api_render.h"

namespace qvr::cells
{
struct Index;
}

namespace qvr::brushlight
{

constexpr int rectWidth = QVR_BRUSH_SLOT_LMW, rectHeight = QVR_BRUSH_SLOT_LMH;

// A face to light (world space): its plane (outward normal), its polygon, its texture's axes as a texinfo has them (s =
// dot(p, s.xyz) + s.w: the luxels lie on that grid, as Quake's).
struct Face
{
    glm::dvec3                     normal{0.0, 0.0, 1.0};
    double                         dist{0.0};
    za::SmallVector<glm::dvec3, 4> poly; // most faces copied to bake jobs are quads
    glm::dvec4                     s{1.0, 0.0, 0.0, 0.0}, t{0.0, -1.0, 0.0, 0.0};
};

// A face's lightmap in its brush's rectangle: w x h luxels a style, the styles side by side, `step` texture units
// apart, luxel (0, 0) at s0, t0.
struct Map
{
    int    x{0}, y{0}, w{1}, h{1};
    double step{16.0}, s0{0.0}, t0{0.0};
    za::U8 styles[4]{0, 255, 255, 255};
    int    numStyles{1};
};

// The lightmap and directions keep their slot's stride but only the rows
// occupied by the packed faces. A carved piece often uses very little of its slot.
struct Texels
{
    za::Vector<unsigned> light, lux;
    void                 allocate(za::Span<const Map> maps);
    [[nodiscard]] int    rows() const
    {
        return static_cast<int>(light.size() / rectWidth);
    }
    // carvefast3: a bake's: the world's surfaces (model items) whose light it read -- the fill's, and the ones a
    // carved world's piece lies on -- and worldrelight::changes() when it was queued. A surface relit since: the
    // brush is baked again (vr_brushes.cpp frame), so a carve's rebakes end as a full rebake would.
    za::Vector<int> worldReads;
    za::U32         worldStamp{0};
};

// The faces' maps laid out in the rectangle: their luxels vr_brush_luxel texture units apart (doubled until they all
// fit), each face's styles those of the map's lights that may reach it (0 first, up to four).
void layout(const za::Vector<Face>& faces, za::Vector<Map>& out);
void layout(const za::Vector<Face>& faces, za::Vector<Map>& out, double luxel);
// The map's lights read now (main thread): layout and flatLight may then run on the job pool (vr_brushes.cpp frame).
void prepare();
// The maps (their sizes and styles as they are) placed in the rectangle on shelves, the tallest first; false: no room.
bool pack(za::Vector<Map>& maps);
// The averages the lightstyles have (d_lightstylevalue's units: 'm' 264), taken on the main thread (cl_lightstyle is
// the client's): what the bake and a layout on the pool read.
struct StyleLevels
{
    int level[64]{}; // (MAX_LIGHTSTYLES)
};
[[nodiscard]] StyleLevels styleLevels();
// The light the map has where a face is, one colour (lightmap units): the world's light under a point 4 units off its
// middle (as a model there is lit), every lightstyle at its average (`styles`, taken before: a box made in a flickering
// room is neither left as bright nor as dark as the frame it was made in), shaded by its way (`shadeShare`:
// vr_brush_shade). Reads only the world (any thread): seed's light where no lightmap describes a face.
[[nodiscard]] glm::vec3 flatLight(const qmodel_t* world, const Face& f, const StyleLevels& styles, double shadeShare);
// geomodrelight2: the light a brush shows until its bake comes, each luxel from the map's lightmap round it (so a
// crater's pieces start as their surroundings look, and the bake's fade-in is small): where the face lies on a world
// surface (a carved world's uncut part), that surface's light there (the bake's own value); where the face is inside
// the compiled world's solid (the crater's cut faces), the light of the surfaces round that solid where the six axes
// leave it, nearer and in front weighing more; elsewhere flatLight. Styles as the maps have them; the bake's `shade`
// (groupShade) where the bake applies it. Reads only the world (any thread: the layouts on the job pool).
// `world`: the client's (the lightmaps, the render BSP), taken on the main thread: never cl on the pool, which is the
// seat the main thread has current meanwhile (modellight2).
void seed(const qmodel_t*         world,
          const za::Vector<Face>& faces,
          const za::Vector<Map>&  maps,
          const StyleLevels&      styles,
          double                  shadeShare,
          double                  shade,
          Texels&                 out);
// The bake's factor for a brush of `group` (a carved world's bedrock: vr_brush_bedrock_shade; else 1).
[[nodiscard]] double groupShade(int group);
// Texels `from` faded towards `to` by a/256, byte by byte, into `out` (n each): the relight's and the bake's fades.
void blendTexels(const unsigned* from, const unsigned* to, za::SizeT n, unsigned a, unsigned* out);
// lmcolour: the rectangle's texels as the world's shader reads them (R_FillSurfaceLightmap's layout): a map of one
// or two styles each style's RGB side by side, as the bake writes them (`light`); of three or four, three taps of
// `w` luxels: the styles' red, green and blue, a style a byte. `light` and `out`: n texels apiece, rectWidth per row.
// (Written as the bake has them, a map of 3+ styles drew its styles' colours as red, green and blue: rainbow squares.)
void drawnTexels(const za::Vector<Map>& maps, const unsigned* light, unsigned* out, za::SizeT n);
// darksquare (vr_brush_light check): a carved world's piece's face against the world surfaces it lies on: at every 4
// units of it, what its luxels (`light`, as the bake writes them) give there through the lightmap's filter and what the
// world's give, in each of its styles. Main thread.
struct WorldDiff
{
    int        faces{0};   // the faces on a world surface
    int        points{0};  // the points compared
    int        differ{0};  // ... more than 2 of 255 apart
    int        visible{0}; // ... more than 8
    int        turned{0};  // ... whose light comes from elsewhere (the light directions' texel there, by more than 8)
    double     worst{0.0}; // the most apart, where, and the two lights there
    glm::dvec3 at{0.0}, has{0.0}, want{0.0};
    za::U8     styles[4]{255, 255, 255, 255}; // ... and that surface's
};
void compareWorld(const Face& f, const Map& map, const unsigned* light, const unsigned* lux, WorldDiff& out);
// Whether a map of `maps` reads otherwise than the bake writes (3+ styles): drawnTexels needed.
[[nodiscard]] bool drawnDiffers(const za::Vector<Map>& maps);
// Style `st`'s RGB (0x00bbggrr) at luxel (i, k) of map `m` read from `drawn` (drawnTexels' layout), as the shader does.
[[nodiscard]] unsigned drawnStyle(const Map& m, const unsigned* drawn, int i, int k, int st);

// The bakes (the main thread; the listen server's world and the client's light).
// The bake takes ownership of the layout's faces. The brush still needs the maps for rendering.
// Brush `id` baked (again): `serial` handed back with the result (a stale one is
// the caller's to drop). Queued after the others (one already queued for it: replaced).
void queue(int id, za::U32 serial, za::Vector<Face>&& faces, const za::Vector<Map>& maps);

// The world surface `surf` (an msurface_t of `world`, a qmodel_t) holds p: within its polygon by `tol` units, p on its
// plane. (A carved world's piece takes the compiled lightmap where its face lies on one: vr_geomod.cpp.)
[[nodiscard]] bool surfaceHolds(const void* world, const void* surf, const glm::dvec3& p, double tol);

// The current world's surfaces in the cells (item i: the model's surface firstmodelsurface + i): made on the first call
// a world (main thread), read by any thread after.
[[nodiscard]] const cells::Index& worldSurfaces();
// Whether it is made for this world; if not, its build started on the job pool (adopted when ready, or at the next
// sync), false. Main thread.
[[nodiscard]] bool worldSurfacesReady();
// geomodrelight (vr_worldrelight.cpp): the carve's change to world surface `surf`'s light (an msurface_t of the current
// world). At each of its luxels (Quake's 16-unit grid from its texture's mins, placed as the bake places a brush's) and
// in each of its styles: the map's lights' and the sun's direct light through the carved world and the runtime brushes
// less the same through the compiled world, in lightmap bytes (RGB floats, styles x tmax x smax x 3). Only a line that
// crosses one of `boxes` (lo, hi pairs: the carve's) is traced, both ways: the others cannot have changed. Any thread,
// while nothing it reads changes (as the bake: sync); prepare() first. Resumable by luxels: from luxel `row`
// (row-major; 0: `out` made anew), `stop` asked before each; true once every luxel is done (`out` empty: a surface with
// no light of its own).
// carvefast5: sync that never waits long. The slices (the bake's, the world relight's, the light grid's) are asked to
// stop and given vr_brush_sync_ms to; true once all have and the surfaces' index is in (as after sync). False: one is
// still running -- its worker not scheduled by the OS, which no stop check in the slice can shorten (measured: every
// wait over 1 ms was a slice's thread off its CPU for 1-8 ms in the middle of a trace, never the slice's own work) --
// and its stop stays asked: the caller leaves what it was about to change for the next frame. Main thread.
[[nodiscard]] bool trySync();
// A test's (vr_geomodx_test late): `every` of `every` + 1 calls of trySync, in a fixed pseudo-random order, say "still
// running" at once (0: none; the counts start again); lateCounts: trySync's calls since, and how many said so (made
// to or not).
void setLate(int every);
void lateCounts(int& tries, int& late);
// skylight3: `had`, `made`: what the surface's luxels saw of the holes' lights at its last relight, and what they see
// now (SkySight, below; null: every line traced, nothing kept). `made` goes with `out` and `row` through a surface's
// slices; the caller keeps it once the surface is done and hands it back as `had` at the surface's next relight.
struct SkySight;
bool carveDelta(
    const void*                   surf,
    const za::Vector<glm::dvec3>& boxes,
    za::Vector<float>&            out,
    int&                          row,
    int&                          traces,
    za::FunctionRef<bool()>       stop,
    za::FunctionRef<bool()> abort, // (geomodperf4: asked between a luxel's lights: true, the luxel left undone at once)
    const SkySight*         had  = nullptr,
    SkySight*               made = nullptr);
// geomodlights2: carveDelta skips a line's carved-world trace where the compiled world blocks it outside every box (the
// same result); off: traced as before (the lightfixtures bench's A). Main thread, the relight stopped.
void setOutsideSkip(bool on);
// The map's minimum light (worldspawn "_minlight" / "light", its colour) in lightmap bytes: the compiler's floor of
// every style-0 luxel, which the world relight keeps (0: none). Main thread.
[[nodiscard]] glm::dvec3 minlightBytes();
// ... set (light units; tests), until the next map.
void setMinlight(const glm::dvec3& light);
void cancel(int id);
void clear(); // (a new world)
// The bakes done since the last call handed to `done` (in the queue's order), then the queued work started on the job
// pool for up to `ms` milliseconds (each of up to vr_brush_bake_workers brushes; without a pool: here, as before).
void run(double ms, za::FunctionRef<void(int id, za::U32 serial, Texels&& texels)> done);
// The pool's bake stopped and waited for (at once: it stops within a few luxels); its work kept for the next run().
// Called before anything the bake reads changes (main thread).
void              sync();
[[nodiscard]] int pending();
// carvefast3: brush `id`'s queued bake's Texels::worldStamp (worldrelight::changes() when it was queued); 0: none.
[[nodiscard]] za::U32 queuedStamp(int id);
// The map's lights as the bake has them (vr_brush_lights): how many, the sun, the minimum; with a point, the nearest
// few; `styled`: every one of a lightstyle.
void listLights(const glm::vec3* nearPoint, bool styled);
// The map's light `i` as the bake reads it (tests): its origin, its value ("light"), its style; false: no such light.
bool lightInfo(int i, glm::dvec3& origin, double& value, int& style);
// geomodlights (vr_lightfixtures.cpp): the map's lights (with the ones ericw's "_surface" templates made, `generated`,
// at world surface item `surface`; -1 for a light entity), whether switched off, how far each reaches (its value over
// half a lightmap byte, a little past).
struct LightView
{
    glm::dvec3 origin{0.0}, colour{1.0};
    double     value{0.0}, reach{0.0};
    int        style{0}, surface{-1};
    bool       off{false}, generated{false};
    bool       sky{false}; // skylight: a hole's soft light's slot (below): no fixture's, no map entity's
    double     dim{0.0};   // shootlights2: the share of it taken off (lit, its lamps partly shot out)
};
[[nodiscard]] int lightCount();
bool              lightView(int i, LightView& out);
// Light `i`'s compiled share at p facing n, unshadowed (lightmap bytes, at its style's 'm'); 0: none (tests).
[[nodiscard]] double lightShareAt(int i, const glm::dvec3& p, const glm::dvec3& n);
// Light `i` switched off or on: its share 0 in the bakes from now, its compiled light taken off the world surfaces
// carveDelta relights. Main thread, the bake and the relight stopped (sync), the map's lights read (prepare).
void setLightOff(int i, bool off);
// shootlights2: light `i` dimmed: `dim` (0-1) of it taken off as setLightOff takes all of it (0: lit as compiled);
// shootlights5: below 0 (to -3) brighter, -dim of it added (a texture's Light Strength over 1).
void setLightDim(int i, double dim);
// skylight: the soft light a roof holed to the sky throws into the room (vr_skyholes.hpp finds the holes): a few
// lights after the map's own, in no compiled light, added by the bakes and by carveDelta where their line is clear.
// skyLightFirst: the first one's index (-1: no world). setSkyLight: slot `k` lit (at `origin`: `value` light units at
// 128 units, falling by the square of the way, never over `cap`, nothing from `reach` on, and nothing where it would
// add under half of `least` lightmap units, eased out from `least`) or unused; main thread, the
// bake and the relight stopped, as setLightOff. skyKeys: the map's "_sunlight2" and "_sunlight" with their colours
// (0: it has none). skyOpened: whether the way straight up from `p`, in the compiled world's open space, meets the
// sky now and met a solid as compiled (skylight3: through the settled world -- the carved world and its pieces; a loose
// thing in the way is not asked about, so every client finds the same). skyRoof: the height where the compiled solid
// over `p` begins.
inline constexpr int skyLightSlots = 6;
// skylight3: what a world surface's luxels see of the holes' lights (carveDelta's `had` and `made`): per light, where
// it stood, the boxes there were (`boxes`: the list's length) and a byte a luxel -- its line to the light not asked
// about yet, clear as compiled (for good), blocked (until a box made later takes its witness point; none known: until
// one crosses it), or, its first solid in a box, open through the carve or blocked there (both until the world's pieces
// change). The settled world only -- the compiled world, the carved one, its pieces; no loose brush. The caller drops
// them all when the list of boxes is made again.
struct SkySight
{
    enum : za::U8
    {
        unknown = 0,
        clear   = 1,
        blocked = 2,
        opened  = 3,
        again   = 4, // (asked through the carve last time, the world's pieces changed since: asked so again)
        carved  = 5  // (blocked inside the boxes: by the carved world or a piece of it)
    };
    struct Light
    {
        bool               used{false};
        glm::dvec3         origin{0.0};
        za::U32            boxes{0}, since{0}; // (since: the boxes the luxels not yet done this time were asked with)
        za::U32            serial{0};          // the world pieces' count then (SkySight::pieces)
        za::Vector<za::U8> luxels;
        // (a blocked luxel's witness: a point of its line in the compiled world's solid outside every box, as its
        // share of the way to the light: blocked until a box made later takes that point; under 0: none known)
        za::Vector<float> witness;
    };
    Light lights[skyLightSlots];
    // (`made`'s, set by the caller before each call: brushes::worldPieceSerial as the main thread read it. What a
    // line met inside the boxes holds only while it is the same: a carve's pieces are in the way only once they are
    // built, a frame or two after its box, and a piece left without support goes with no box of its own.)
    za::U32 pieces{0};
};
[[nodiscard]] int skyLightFirst();
void setSkyLight(int k, bool on, const glm::dvec3& origin, double value, const glm::dvec3& colour, double cap, double reach, double least);
// Map-specific strength of light through newly opened ceilings (_vr_skyhole_gain, default 1).
[[nodiscard]] double skyHoleGain();
void                 skyKeys(double& sky, glm::dvec3& skyColour, double& sun, glm::dvec3& sunColour);
bool                 sunWay(glm::dvec3& toSun); // the way to the map's sun (or moon: "_sunlight"); false: it has none
[[nodiscard]] bool   sunSeen(const glm::dvec3& p); // ... nothing between p and the sky there (as the lightmaps have it)
[[nodiscard]] bool   skyOpened(const glm::dvec3& p);
// skylight3: the luxels' lines to the holes' lights asked about since the world began (vr_light_fixtures): for the
// first time; again because a box took the witness, because a box crossed a line without one, because the brushes
// changed since it was asked through the carve; those traced through the carve; of those, the ones found open.
inline constexpr int skyAskCounts = 6;
void                 skyAsked(int out[skyAskCounts]);
[[nodiscard]] double skyRoof(const glm::dvec3& p);

} // namespace qvr::brushlight
