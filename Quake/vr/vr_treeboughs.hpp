// vr_treeboughs.hpp -- the trees' boughs (the hub's pines; vr_treesway.hpp finds them) answer to you as the grass does
// (his voice note 2026-12-20: "make it possible to burn the tree leaves and interact with them in a similar way to what
// we do with the grass, so use the same sort of effects and behaviour"). No new geometry, no new layer: a bough is the
// cut-out faces it always was.
//
// - Pushed: your hands and what they hold (grasshands::visitPoints), your body, the other bodies and props
//   (growth::visitBodies) push a bough out of their way about its root; it springs back and swings out. A blast or a
//   shot shakes the trees near it (grass::addImpulse's). It rustles as the grass does.
// - Cut: the grass's blades, swings and shots (vr_grasscut.cpp) cut the needles they pass; bits fall (cut::dropBit).
//   The bough's stem stays.
// - Burnt: what burns grass and moss (vr_hotsources.hpp: a torch, the flamethrower, fireballs, flares, lava nails, a
//   burning body; the lighter; blasts) sets needles alight. The fire goes along the bough and from bough to bough,
//   mostly upward (vr_tree_burn_spread: several times slower than in grass), with the grass's own look
//   (QvrFireClock, QvrFireLight), crackle, smoke and embers (burnfx), and leaves bare charred twigs. It lights what is
//   round it (blazes()).
// - Its limit: a fire never leaves the tree it was lit on, and at most MOST_ALIGHT cells burn at once (more wait). A
//   flame that never moved (a brazier, a torch on its wall) lights no tree. Rain: as the grass, it doesn't mind.
// - Kept for the map and in a saved game (savefx), a fire with how far it is; a map's load brings the trees back.
//   Client side, nothing sent.
// - How: each bough's picture is a tile of SIDE x SIDE cells (burnt, cut, how far its fire is), made the first time
//   something touches the bough; its push is a vector. Both are read by a world program of their own
//   (world_boughs), drawn with only while any bough is pushed, cut or burnt: untouched trees cost no GPU time.
// - Only what is drawn moves, as with the wind: the baked and dynamic shadows and the rain's shelter stay as at rest.
#pragma once

#if defined(QVR_SERVER_TU) || defined(QVR_SHARED_TU)
    #error "The trees' boughs belong to the client"
#endif

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Vocabulary/Span.hpp"

#include <glm/vec2.hpp>
#include <glm/vec3.hpp>

struct r_view_s;
namespace qvr
{
class SeatCtx;
class WorldStep;
} // namespace qvr
namespace qvr::savefx
{
struct Writer;
struct Reader;
} // namespace qvr::savefx

namespace qvr::treeboughs
{

inline constexpr int SIDE        = 16; // a bough's cells along each side of its picture
inline constexpr int CELLS       = SIDE * SIDE;
inline constexpr int MOST_ALIGHT = 6000; // cells burning at once, all the trees'

// Whether this map's trees have boughs to touch (false with vr_tree_touch 0).
[[nodiscard]] bool any();

void prepare(); // at a map's load: the boughs, their trees, a saved game's marks, the burn tiles
void shutdown();
bool gather(r_view_s& view);                           // the fenced world's map and uniforms for touched boughs
void frame(const WorldStep& step, const SeatCtx& ctx); // the hands posed and the blades swept

// A blade from `a0`..`b0` to `a1`..`b1` moving at `vel`; a shot's line, nicking `share` of the cells it passes; the
// needles within `radius` of `at` set alight. Each: the cells newly cut or lit.
int cut(const glm::vec3& a0, const glm::vec3& b0, const glm::vec3& a1, const glm::vec3& b1, const glm::vec3& vel);
int shot(const glm::vec3& from, const glm::vec3& to, float share);
int burn(const glm::vec3& at, float radius, bool blast = false); // (a blast's circle catches as fast as grass)
int burnLine(const glm::vec3& from, const glm::vec3& to, float radius, bool blast = false);
// A blast or a hit at `pos`: the boughs within `radius` thrown away from it.
void shake(const glm::vec3& pos, float radius, float strength);

void               saveFx(savefx::Writer& w);
[[nodiscard]] bool loadFx(savefx::Reader& r);

// A burning tree's light (vr_emissive.cpp casts it): its fire's two halves, one each side of the trunk, so that each is
// out in the open and the trunk is lit from both. `heat` 0..1: grows with the needles well alight, dies with them.
struct Blaze
{
    int       tree{-1};
    glm::vec2 middle{0.f}, axis{1.f, 0.f}; // the trunk's; the way to the first half
    glm::vec3 at[2]{};
    float     heat[2]{};
    float     age{0.f}; // s since it was lit, or loaded
};
[[nodiscard]] za::Span<const Blaze> blazes();

struct Stats
{
    int    boughs{0}, trees{0};
    int    moving{0};                // boughs away from their rest now
    int    touched{0};               // boughs with a grid (cut, burnt or pushed since the load)
    int    cut{0}, burnt{0};         // cells, since the load
    int    alight{0};                // cells now
    float  pushed{0.f};              // the farthest bough's push now (of its length)
    bool   live{false};              // drawn with the boughs' own program
    int    bodyViews{0};             // the last step's bodies: the local seats' views they were taken from
    int    bodiesShared{0};          // ... and those passed over as told already (another seat's view had them)
    double lastMs{0.0}, mostMs{0.0}; // frame()
    double readyMs{0.0};   // the boughs' cells made ahead of their first touch: the time, over this many frames
    int    readyFrames{0}; // (makeReady, from the load or vr_tree_fresh on)
};
[[nodiscard]] const Stats& stats();

// What the test and the scenes ask (vr_treeboughs_test.cpp).
struct BoughInfo
{
    glm::vec3 root{0.f}, tip{0.f}, middle{0.f}; // the middle: an opaque cell's, where it is drawn now without the wind
    int       tree{-1};
    float     push{0.f};
    int       opaque{0}, cut{0}, burnt{0}, alight{0};
};
[[nodiscard]] int       count();
[[nodiscard]] BoughInfo info(int bough);
[[nodiscard]] za::U32   hash();                   // of every cell cut and burnt
void                    fresh();                  // every bough as at the load
void testBody(const glm::vec3& at, float radius); // a pretend body held there (radius 0: none), till the map goes
[[nodiscard]] int textureDiffers(); // the tiles in the texture that differ from the cells (read back; -1: no texture)

void init();
void testFrame();

} // namespace qvr::treeboughs
