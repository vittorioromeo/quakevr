// vr_decals.cpp -- see vr_decals.hpp.

#include "vr_gravity.hpp"
#include "q_types.h"
#include "cvar_type.h"
#include <stdlib.h>
#include "vr_random.hpp"
#include "vr_modelmetadata.hpp"
#include "vr_decals.hpp"
#include "vr_brushes.hpp"
#include "vr_geomod.hpp"
#include "cvars/vr_cvars_adgun.hpp"
#include "cvars/vr_cvars_gore.hpp"
#include "cvars/vr_cvars_misc_d.hpp"
#include "cvars/vr_cvars_misc_g.hpp"
#include "cvars/vr_cvars_misc_n.hpp"
#include "cvars/vr_cvars_misc_p.hpp"
#include "tunables/vr_tunables_drill.hpp"
#include "tunables/vr_tunables_misc_d.hpp"
#include "tunables/vr_tunables_misc_l.hpp"
#include "tunables/vr_tunables_ragdoll.hpp"
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/mat3x3.hpp>
#include <glm/mat4x4.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/matrix.hpp>
#include <glm/vector_relational.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "q_limits.h"
#include "sys.h"
#include "common.h"
#include "bspfile.h"
#include "mathlib.h"
#include "protocol.h"
#include "cmd.h"
#include "console.h"
#include "render.h"
#include "client.h"
#include "gl_model.h"
#include "world.h"
#include "image.h"
#include "glquake.h"
#include "host.h"
#include "Zancle/Base/Swap.hpp"
#include "vr_particles.hpp"
#include "vr_flatxhair.hpp"
#include "vr_gfx.hpp"
#include "r_passes.h"
#include "vr_bloodflow.hpp"
#include "vr_bloodstream.hpp"
#include "vr_gore.hpp"
#include "vr_gorestrands.hpp"
#include "vr_goresound.hpp"
#include "vr_hands.hpp"
#include "vr_jobs.hpp"
#include "vr_mem.hpp"
#include "vr_modellight.hpp"
#include "vr_permdecals.hpp"
#include "vr_profile.hpp"
#include "vr_protocol.hpp"
#include "vr_retro.hpp"
#include "vr_ring.hpp"
#include "vr_simd.hpp"
#include "vr_trace_client.hpp"

#include "Zancle/Algorithm/Sort.hpp"
#include "Zancle/Base/Ctzll.hpp"
#include "Zancle/Base/GetArraySize.hpp"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/Macros.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strncmp.hpp"
#include "Zancle/Container/AnkerlUnorderedDense.hpp"
#include "Zancle/Container/SmallVector.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Exp.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/Floor.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Pow.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "vr_geom.hpp"
#include "vr_api_core.h"
#include "vr_api_fs.h"
#include "vr_api_proto.h"
#include "vr_api_render.h"


namespace qvr::decals
{
namespace
{

// The vr_decal_stress command's lattice permutation counter (stress_f): file scope, not a function-local static.
unsigned stressSerial = 0;
// The vr_decal_carve_test command's lattice place counter (carveTest_f), and its last marks' middle, surface normal and
// way across (for its look).
unsigned  carveTestSerial = 0;
glm::vec3 carveTestCentre{0.f}, carveTestNormal{0.f}, carveTestAcross{0.f};

enum DecalsKind : int
{
    Blood,
    BloodDrop,
    Scorch,
    Hole,
    GlassWeb,
    // The gore's (vr_gore.cpp):
    Splatter, // a hit's spray: a blot and droplets flung along the cell's +x (the spray's way)
    Streak,   // runs of blood down a wall, from a blot at the cell's -x end to +x (down)
    Pool,     // a pool of blood, thick and dark
    Splotch,  // a gib's splat: a big blot with spikes and drops all round
    // The melee marks' (vr_decal_melee): a blunt blow's dent, a blade's groove (stretched along it), carved
    Scuff, // the surface crushed a little darker in the middle, its dust lighter round it
    // Bloody prints (vr_bloodprints.cpp), the gore's blood: a boot's sole (heel at the cell's -x, toes +x, its inner
    // side +y: a right boot seen from above), by strength (cells: strong, worn, faint); a hand's (wrist -x, fingers +x,
    // the thumb +y: a right hand seen from its back), strong and faint.
    Footprint,
    Handprint,
    Smear, // dragged/smeared blood streak along +x (corpses, gibs, props, boots, hands)
    Flow,  // crawling blood rivulet segment along +x, tapering into a teardrop head
    KindCount
};

// The gore's own kinds (Splatter to Splotch, prints, smears, flows): big, drawn by goreTexel / printTexel / smearTexel / flowTexel.
[[nodiscard]] constexpr bool goreKind(int kind)
{
    return (kind >= Splatter && kind <= Splotch) || kind == Footprint || kind == Handprint || kind == Smear || kind == Flow;
}

// The atlas: 8 x 5 cells of 256 texels (2048 x 1280 RGBA, mipmapped: 14 MB). Blood splats 0-5, drops 6-7, scorches
// 8-10, chips 11-14, glass 15, splatters 16-19, streaks 20-22, pools 23-25, splotches 26-28, scuffs 29-30, footprints
// 31-33, handprints 34-35, smears 36-37, flows 38-39.
constexpr int cellSize             = 256;
constexpr int cellsPerRow          = 8;
constexpr int cellRows             = 5;
constexpr int atlasWidth           = cellSize * cellsPerRow;
constexpr int atlasHeight          = cellSize * cellRows;
constexpr int firstCell[KindCount] = {0, 6, 8, 11, glassCell, 16, 20, 23, 26, 29, 31, 34, 36, 38};
constexpr int cellCount[KindCount] = {6, 2, 3, 4, 1, 4, 3, 3, 3, 2, 3, 2, 2, 2};
// Every kind has cells, contiguous, and they all fit in the atlas (buildAtlas writes each cell's texels; a cell past
// the last row would write past the image).
constexpr bool atlasCellsValid()
{
    for (int k = 0; k < KindCount; k++)
    {
        if (cellCount[k] < 1 || (k + 1 < KindCount && firstCell[k] + cellCount[k] != firstCell[k + 1]))
        {
            return false;
        }
    }
    return firstCell[KindCount - 1] + cellCount[KindCount - 1] <= cellsPerRow * cellRows;
}
static_assert(atlasCellsValid(), "decal atlas: a kind without cells, cells not contiguous, or no room: add a row");

// The chips are lit from the cell's +y (the decal's v, turned towards the light that reaches it),
// this high above the surface.
const glm::vec3 chipLight = glm::normalize(glm::vec3{0.f, 0.8f, 0.6f});

gfx::Texture atlas = 0;

// A corner of a decal's triangles: on a face of the world, where in the decal's cell (0..1).
struct Corner
{
    glm::vec3 pos;
    glm::vec2 uv;
};

// A plane of the part of the map's BSP that SolidNear copied, and what is on its two sides.
struct SolidNode
{
    glm::vec3 normal;
    float     dist;
    za::I32   child[2]; // another of them, or SolidNear::open or full
};

// An edge of a wall's face near a hole, and the way to the face from it (rimOutline).
struct RimEdge
{
    glm::vec3 a, b, side;
};
// The edges on one plane, whatever brush or texture their faces are of.
struct RimPlane
{
    glm::vec3                    normal;
    float                        dist;
    za::SmallVector<RimEdge, 16> edges;
};
// A part of an edge where the wall ends: no other face of its plane goes on there.
struct RimRun
{
    glm::vec3 centre, u, side;
    float     half;
    za::U32   plane;
    bool      laid = false; // by a strip of before
    bool      soon = false; // in a strip's place that is taken out: laid with the first
    enum class Is : za::U8
    {
        Unknown,
        Edge,
        None
    } is = Is::Unknown; // whether the wall is open beside it (rimTry)
};
// A hole's outline being made: found, tried and laid in turn, a frame's share at a time (rimWork).
struct RimJob
{
    glm::vec3            at;
    float                radius;
    qmodel_s*            world;
    double               now;
    za::Vector<RimPlane> planes;
    za::Vector<RimRun>   runs;
    za::SizeT            tried = 0, laid = 0; // the runs done so far
    enum class Step : za::U8
    {
        Find,
        Pair,
        Try,
        Lay,
        LayRest
    } step = Step::Find;

    [[nodiscard]] float reach() const
    {
        return radius * 1.85f + 3.f;
    }
    [[nodiscard]] float width() const
    {
        return za::clamp(radius * 0.44f, 4.f, 16.f);
    }
};

// A mark's buffers, laid on the world (the main thread's; the atlas's worker has its own).
struct DecalScratch
{
    za::Vector<glm::vec3> poly, clipped;      // a face's polygon cut to the mark (clipToWorld)
    za::Vector<Corner>    tris;               // brush entity triangles (addOnEntity)
    za::Vector<SolidNode> solidNodes;         // (SolidNear's)
    za::Vector<RimJob>    rims;               // the outlines being made, the oldest first (rimOutline)
    za::Vector<za::U32>   edgeWay, edgeOrder; // each edge's way, the edges by it (RimWays)
    za::Vector<za::U8>    gone;               // the marks an outline takes out of the ring
};
mem::Scratch<DecalScratch> decalsScratch{"decals"};

using ReachedFaces = za::SmallVector<za::U32, 8>;

constexpr float rimShape = 10.f; // carved perimeter, carve.z is the edge half-length
struct Decal
{
    glm::vec3 centre{}, u{}, v{}; // u, v: half extents on the surface (at its full size)
    int       cell{};
    double    born{};            // when it shows (a delayed one later than it was placed)
    float     grow      = 0.f;   // seconds it takes to spread to its full size (0: at once),
    float     growFrom  = 1.f;   // from this part of it
    bool      fromStart = false; // spreading from its -u end (a run down a wall), not its middle
    bool      explosion = false; // the initial explosion mark, before a physical crater can replace it
    float     darken    = 0.f;   // how much darker it gets as it spreads and dries
    glm::vec3 normal{0.f};       // the surface's it was laid on,
    float     depth = 0.f;       // how far from that plane a face takes it (0 after brush removal)
    // The world decal grid's buckets it is listed in (worldBuckets), for the grid whose first word is `bucketsMask` (0:
    // not made yet): a mark keeps its place, so only the new ones are hashed when the grid is made again.
    za::Vector<za::U32> buckets;
    za::U32             bucketsMask = 0;
    za::U32             rimSlot     = 0; // 1-based, survives compaction of the decal ring
    // The world faces it reaches (worldReachMark, questopt5-15), found for the reach base `reachOf` (0: not yet).
    ReachedFaces reach;
    za::U32      reachOf   = 0;
    int          brush     = 0;     // the runtime brush (vr_brushes.cpp) it lies on, by id (0: none; -1: more than one)
    bool         permTried = false; // the permanent layer has no face there or can't show it (it stays live)
    // Carved (vr_decal_carve; the shader's Decal.carve): its crater's depth in units (0: flat), radius in units, rim's
    // height over its depth, dark core's part of the radius + 2 x its shape (0 a pit, 1 a nail's hole, 2 a blast's).
    glm::vec4 carve{0.f};
    // The drill's pit (drillPit): the drill holding it (its key + 1; 0: none, or let go), and how much of its full
    // size (u, v, carve.y) and depth (carve.x) it is now, turned by pitSpin about its normal. Let go, it is made its
    // size for good (drillPitEnd).
    int   pit      = 0;
    float pitScale = 1.f, pitDeep = 1.f, pitSpin = 0.f;
};

// Oldest first (drawn in that order). World marks are projected in the shader. Only brush entities
// need a triangle buffer (EntityDecal).
Ring<Decal>         decals;
constexpr za::SizeT slotBuckets = 16; // ... the world grid's buckets it is listed in
int                 dropCount   = 0;  // the blood drops among them

[[nodiscard]] bool isDrop(const Decal& d)
{
    return d.cell >= firstCell[BloodDrop] && d.cell < firstCell[BloodDrop] + cellCount[BloodDrop];
}

bool      worldDirty = true;        // decals came or went since the world's shader had them (VR_DecalsFrame)
bool      pitsDirty  = false;       // seat-shared: a drill's pit grew or turned since (its record alone sent again)
za::SizeT pitFirst = 0, pitEnd = 0; // seat-shared: dirty record range, end exclusive
long long pitsLaid = 0;             // seat-shared: the drills' pits laid since start-up

void popOldest()
{
    worldDirty = true;
    dropCount -= isDrop(decals.front());
    decals.popFront();
}
int  addedThisFrame = 0;
int  addedFrame     = -1;
int  goreFrame      = -1;    // the host frame gore::frame last ran in
bool bloodLive      = false; // blood has been live since the map's marks were cleared (sheenShown)
long long bakedAtOnce = 0; // marks baked straight into the permanent layer (MarkOptions::bakeNow), never live (vr_decal_count)
long long pushedEver = 0; // seat-shared: the world's marks laid since start-up (laidCount)

// ---- The atlas ---------------------------------------------------------------------------------

thread_local unsigned rngState = 12345u; // (the atlas is made on a worker thread, and by vr_decal_atlas)

// The marks' own stream (a mark's turn, mirror and atlas cell; the main thread's): no longer the C library's rand,
// which the engine's effects share, so how many particles a frame drew leaves the marks as they were. Its tests
// restart it (markSeed) to make the same marks every run.
za::U32 markState = 0x2545F491u;
void    markSeed(const za::U32 seed)
{
    markState = seed != 0u ? seed : 1u;
}
[[nodiscard]] za::U32 markDraw()
{
    return vrand::xorshift32(markState);
}
[[nodiscard]] float frand()
{
    return vrand::lcg01(rngState);
}

[[nodiscard]] float hash(int i, int seed)
{
    unsigned h = static_cast<unsigned>(i) * 374761393u + static_cast<unsigned>(seed) * 668265263u;
    h          = (h ^ (h >> 13)) * 1274126177u;
    return static_cast<float>(h & 0xFFFF) / 65535.f;
}

// Smooth periodic noise round a circle (`a` in turns), 0..1.
[[nodiscard]] float ring(float a, int lobes, int seed)
{
    const float x = a * lobes;
    const int   i = static_cast<int>(za::floor(x));
    const float f = x - i;
    const float s = f * f * (3.f - 2.f * f);
    return hash(((i % lobes) + lobes) % lobes, seed) * (1.f - s) + hash((((i + 1) % lobes) + lobes) % lobes, seed) * s;
}

using geom::smoothstep;

// Smooth value noise over the plane, 0..1.
[[nodiscard]] float noise(glm::vec2 p, int seed)
{
    const int   x = static_cast<int>(za::floor(p.x)), y = static_cast<int>(za::floor(p.y));
    const float fx = p.x - x, fy = p.y - y;
    const float sx = fx * fx * (3.f - 2.f * fx), sy = fy * fy * (3.f - 2.f * fy);
    const auto h = [seed](int i, int j) { // (the lattice point mixed in unsigned arithmetic: it wraps)
        return hash(static_cast<int>(static_cast<unsigned>(i) * 7919u + static_cast<unsigned>(j) * 104729u), seed);
    };
    return (h(x, y) * (1.f - sx) + h(x + 1, y) * sx) * (1.f - sy) + (h(x, y + 1) * (1.f - sx) + h(x + 1, y + 1) * sx) * sy;
}

[[nodiscard]] float segmentDistance(glm::vec2 p, glm::vec2 a, glm::vec2 b, float& along)
{
    const glm::vec2 ab = b - a;
    along              = za::clamp(glm::dot(p - a, ab) / za::max(glm::dot(ab, ab), 1e-8f), 0.f, 1.f);
    return glm::length(p - a - ab * along);
}

struct Blob
{
    glm::vec2 c;
    float     r;
    glm::vec2 stretch; // elongation direction times its amount
};

// A chip's crack: a jagged line out from the crater, its width tapering from `width`.
struct Crack
{
    za::Vector<glm::vec2> points;
    float                 width;
};

// A chip's cracks and the flecks of debris round it (small blobs).
struct ChipShape
{
    za::Vector<Crack> cracks;
    za::Vector<Blob>  flecks;
};

// Fine radial splits joined by incomplete rings. Use one of the chip cells so the shader,
// the permanent layer and the memory cost of the atlas are unchanged. Random rotation on placement.
void glassWeb(za::Vector<Crack>& cracks)
{
    constexpr int spokes = 13;
    for (int i = 0; i < spokes; ++i)
    {
        const float     a = (i + 0.6f * frand()) * (6.2831853f / spokes);
        const glm::vec2 along{za::cos(a), za::sin(a)}, across{-along.y, along.x};
        Crack           line{{along * 0.17f}, 0.010f};
        for (int j = 0; j < 4; ++j)
        {
            const float distance = 0.35f + j * 0.165f + frand() * 0.12f;
            line.points.pushBack(along * distance + across * ((frand() - 0.5f) * 0.08f));
        }
        cracks.pushBack(ZA_MOVE(line));
    }
    for (int i = 0; i < spokes; ++i)
    {
        for (int j = 1; j <= 3; ++j)
        {
            if (frand() * 4.f > 4.f - j)
                continue;
            const auto a = cracks[i].points[j], b = cracks[(i + 1) % spokes].points[j];
            cracks.pushBack({{a, (a + b) * (0.44f + 0.10f * frand()), b}, 0.006f});
        }
    }
}

[[nodiscard]] glm::vec3 glassTexel(const ChipShape& shape, glm::vec2 p)
{
    float nearest = 1.f;
    for (const Crack& c : shape.cracks)
    {
        for (za::SizeT i = 1; i < c.points.size(); ++i)
        {
            float       t;
            const float d = segmentDistance(p, c.points[i - 1], c.points[i], t);
            nearest       = za::min(nearest, d - c.width);
        }
    }
    const float groove = smoothstep(0.002f, -0.003f, nearest);
    const float edge   = smoothstep(0.012f, 0.f, nearest);
    const auto  split  = glm::mix(glm::vec3{1.f}, glm::vec3{1.55f, 1.86f, 2.f}, edge);
    return glm::mix(glm::vec3{1.f},
                    glm::mix(split, glm::vec3{0.20f, 0.28f, 0.37f}, groove),
                    smoothstep(0.96f, 0.48f, glm::length(p)));
}

// A chip, variant `seed`: a crater knocked into the surface, its rim thrown up round it, cracks
// running out and a halo of dust and flecks. Its relief (the crater's depth, the rim's height, in
// cell units) is shaded by `chipLight`: the crater's far wall and the rim towards the light lit,
// the others in shadow. What the surface is multiplied by at `p` (-1..1), 0..2.
[[nodiscard]] glm::vec3 chipTexel(int seed, const ChipShape& shape, glm::vec2 p)
{
    const float radius = 0.2f + 0.05f * hash(1, seed); // the crater's

    // The crater's radius where `q` is, over it: a ragged hole.
    const auto relative = [&](glm::vec2 q)
    {
        const float a    = za::atan2(q.y, q.x) / 6.2831853f + 0.5f;
        const float edge = radius * (1.f + 0.22f * (ring(a, 7, seed) - 0.5f) + 0.12f * (ring(a, 19, seed + 1) - 0.5f));
        return glm::length(q) / edge;
    };
    const auto height = [&](glm::vec2 q)
    {
        const float rr = relative(q);
        float       h  = rr < 1.f ? -0.1f * (1.f - rr * rr) : 0.f;                  // the bowl
        h += 0.022f * za::exp(-(rr - 1.05f) * (rr - 1.05f) / 0.09f);                // the rim
        h += 0.012f * (noise(q * 26.f, seed + 2) - 0.5f) * za::max(0.f, 1.3f - rr); // broken, rough
        return h;
    };

    const float     e  = 1.5f / cellSize;
    const float     dx = (height(p + glm::vec2{e, 0.f}) - height(p - glm::vec2{e, 0.f})) / (2.f * e);
    const float     dy = (height(p + glm::vec2{0.f, e}) - height(p - glm::vec2{0.f, e})) / (2.f * e);
    const glm::vec3 n  = glm::normalize(glm::vec3{-dx, -dy, 1.f});
    const float     rr = relative(p);

    // Lit as the flat surface round it is lit: 1 where flat.
    float shade = za::max(0.f, glm::dot(n, chipLight)) / chipLight.z;
    // The crater's own shadow: its wall on the light's side hides the floor next to it.
    if (rr < 1.f)
    {
        const glm::vec2 dir = p / za::max(glm::length(p), 1e-4f);
        shade *= 1.f - 0.55f * smoothstep(-0.2f, 0.9f, dir.y) * (1.f - rr * rr);
    }
    // Deeper is darker (less of the light gets in), and the broken material inside darker still;
    // at the very bottom, the hole.
    float albedo = rr < 1.f ? 0.45f + 0.4f * rr * rr : 1.f;
    albedo *= smoothstep(0.12f, 0.4f, rr) * 0.9f + 0.1f;
    float f = albedo * glm::mix(1.f, shade, 0.9f);

    // The cracks: dark grooves, fading out along them.
    float crack = 0.f;
    for (const Crack& c : shape.cracks)
    {
        for (za::SizeT i = 0; i + 1 < c.points.size(); i++)
        {
            float       along = 0.f;
            const float d     = segmentDistance(p, c.points[i], c.points[i + 1], along);
            const float t     = (static_cast<float>(i) + along) / static_cast<float>(c.points.size() - 1);
            const float w     = c.width * (1.f - 0.85f * t);
            crack             = za::max(crack, smoothstep(w, w * 0.3f, d) * (1.f - 0.5f * t));
        }
    }
    f *= 1.f - 0.7f * crack * smoothstep(0.7f, 1.1f, rr);

    // Dust round it (lighter), flecks of debris (darker), fading out towards the cell's edge.
    const float a    = za::atan2(p.y, p.x) / 6.2831853f + 0.5f;
    const float r    = glm::length(p);
    const float halo = smoothstep(0.55f + 0.25f * ring(a, 11, seed + 3), 0.25f, r) * smoothstep(0.8f, 1.3f, rr);
    f *= 1.f + 0.16f * halo * noise(p * 9.f, seed + 4);
    float fleck = 0.f;
    for (const Blob& b : shape.flecks)
    {
        fleck = za::max(fleck, smoothstep(b.r, b.r * 0.4f, glm::length(p - b.c)));
    }
    f *= 1.f - 0.4f * fleck * smoothstep(1.1f, 1.5f, rr);

    // Slightly warm where it marks the surface: dust and the soot of the hit.
    const glm::vec3 tint = glm::mix(glm::vec3{1.f}, glm::vec3{1.03f, 1.f, 0.95f}, za::min(1.f, za::fabs(f - 1.f) * 3.f));
    return glm::clamp(f * tint, 0.f, 2.f);
}

// Coverage of a cell texel at `p` (-1..1): what `kind` variant `seed` covers, and its colour (what
// the surface is multiplied by).
void cellTexel(DecalsKind kind, int seed, const za::Vector<Blob>& blobs, glm::vec2 p, float& alpha, glm::vec3& color)
{
    const float r = glm::length(p);
    const float a = za::atan2(p.y, p.x) / 6.2831853f + 0.5f;
    switch (kind)
    {
        case Blood:
        case BloodDrop:
        {
            float cover = 0.f;
            if (kind == Blood)
            {
                const float edge = 0.38f + 0.16f * ring(a, 7, seed) + 0.06f * ring(a, 19, seed + 5);
                cover            = smoothstep(edge + 0.03f, edge - 0.03f, r);
            }
            for (const Blob& b : blobs)
            {
                glm::vec2       d       = p - b.c;
                const glm::vec2 axis    = glm::normalize(b.stretch + glm::vec2{1e-4f});
                const float     stretch = glm::length(b.stretch);
                d -= axis * glm::dot(d, axis) * (stretch / (1.f + stretch));
                cover = za::max(cover, smoothstep(b.r + 0.02f, b.r - 0.02f, glm::length(d)));
            }
            alpha = cover * (0.8f + 0.12f * noise(p * 14.f, seed) + 0.08f * noise(p * 45.f, seed + 1));
            // Darker, thicker in the middle.
            color = glm::mix(glm::vec3{0.3f, 0.015f, 0.012f}, glm::vec3{0.6f, 0.05f, 0.04f}, smoothstep(0.f, 0.7f, r));
            break;
        }
        case Scorch:
        {
            const float edge = 0.72f + 0.2f * ring(a, 9, seed) + 0.08f * (noise(p * 5.f, seed + 1) - 0.5f);
            const float soot = 0.55f * noise(p * 4.f, seed + 3) + 0.3f * noise(p * 11.f, seed + 4) +
                               0.15f * noise(p * 29.f, seed + 5);
            alpha            = smoothstep(edge, 0.1f, r) * za::clamp(0.35f + 0.85f * soot, 0.f, 1.f) * 0.95f;
            color            = glm::vec3{0.1f, 0.085f, 0.07f};
            break;
        }
        default:
            break; // chipTexel, goreTexel
    }
}

// A melee mark's scuff (Scuff; its carving does the rest): the surface crushed a little darker in the middle, dust a
// little lighter round it, mottled; nothing past its edge (what the surface is multiplied by).
[[nodiscard]] glm::vec3 scuffTexel(int seed, glm::vec2 p)
{
    const float r     = glm::length(p);
    const float grain = 0.6f * noise(p * 9.f, seed) + 0.4f * noise(p * 23.f, seed + 1);
    const float crush = smoothstep(0.55f, 0.f, r) * (0.08f + 0.1f * grain);
    const float dust  = smoothstep(0.85f, 0.5f, r) * smoothstep(0.15f, 0.5f, r) * 0.08f * grain;
    return glm::vec3{1.f - crush + dust};
}

// ---- The gore's marks: shapes by their signed distance (cell units, < 0 inside) ------------------

struct Ellipse
{
    glm::vec2 c, r;
};

// A capsule from `a` (radius `ra`) tapering to `b` (radius `rb`).
struct Capsule
{
    glm::vec2 a, b;
    float     ra, rb;
};

// A run down a wall: along +x from `x0` to `x1` about `y`, wavering, `width` across (half),
// narrowing to its end, where a drop swells.
struct Run
{
    float x0, x1, y, width, phase;
};

struct GoreShape
{
    za::Vector<Ellipse> ellipses;
    za::Vector<Capsule> capsules;
    za::Vector<Run>     runs;
    float               edge  = 0.f; // a ragged blot round the middle this big (0 none): splotches and pools
    int                 lobes = 9;
};

[[nodiscard]] float ellipseDistance(const Ellipse& e, glm::vec2 p)
{
    const glm::vec2 q = (p - e.c) / e.r;
    return (glm::length(q) - 1.f) * za::min(e.r.x, e.r.y);
}

[[nodiscard]] float goreDistance(const GoreShape& s, int seed, glm::vec2 p)
{
    float d = 10.f;
    if (s.edge > 0.f)
    {
        const float a    = za::atan2(p.y, p.x) / 6.2831853f + 0.5f;
        const float edge = s.edge * (1.f + 0.3f * (ring(a, s.lobes, seed) - 0.5f) +
                                     0.14f * (ring(a, 23, seed + 1) - 0.5f) + 0.05f * (ring(a, 61, seed + 2) - 0.5f));
        d                = glm::length(p) - edge;
    }
    for (const Ellipse& e : s.ellipses)
    {
        if (za::fabs(p.x - e.c.x) < e.r.x + 0.05f && za::fabs(p.y - e.c.y) < e.r.y + 0.05f)
        {
            d = za::min(d, ellipseDistance(e, p));
        }
    }
    for (const Capsule& c : s.capsules)
    {
        float       t    = 0.f;
        const float dist = segmentDistance(p, c.a, c.b, t);
        d                = za::min(d, dist - glm::mix(c.ra, c.rb, t));
    }
    for (const Run& r : s.runs)
    {
        if (p.x < r.x0 - 0.1f || p.x > r.x1 + 0.1f)
        {
            continue;
        }
        const float along  = za::clamp((p.x - r.x0) / za::max(r.x1 - r.x0, 1e-3f), 0.f, 1.f);
        const float y      = r.y + 0.025f * za::sin(p.x * 7.f + r.phase) + 0.012f * za::sin(p.x * 19.f + r.phase * 2.f);
        const float w      = r.width * (1.f - 0.4f * along);
        const float inside = za::max(r.x0 - p.x, p.x - r.x1); // < 0 between its ends
        d                  = za::min(d, za::max(za::fabs(p.y - y) - w, inside));
        // The drop at its end (the quad is stretched along x: short in x).
        d = za::min(d, ellipseDistance({{r.x1, y}, {w * 0.7f, w * 1.6f}}, p));
    }
    return d;
}

// A gore cell's shape, variant `seed` (frand seeded by it); `variant` is 0..cellCount[kind]-1.
[[nodiscard]] GoreShape goreShape(DecalsKind kind, int variant = 0)
{
    GoreShape s;
    switch (kind)
    {
        case Splatter:
        {
            // A blot where it struck (towards -x), a few lumps round it, then droplets flung along
            // +x in a fan, smaller and more drawn out the further they flew, some with a tail.
            const glm::vec2 core{-0.45f + 0.06f * frand(), (frand() - 0.5f) * 0.08f};
            s.ellipses.pushBack({core, {0.3f + 0.06f * frand(), 0.24f + 0.06f * frand()}});
            for (int i = 0; i < 5; i++)
            {
                const float a = frand() * 6.2831853f;
                s.ellipses.pushBack({core + glm::vec2{za::cos(a) * 0.24f + 0.1f, za::sin(a) * 0.2f},
                                     glm::vec2{0.09f + 0.07f * frand(), 0.08f + 0.06f * frand()}});
            }
            for (int i = 0; i < 46; i++)
            {
                const float     t   = za::pow(frand(), 0.8f);
                const float     ang = (frand() + frand() + frand() - 1.5f) * 0.55f;
                const glm::vec2 dir{za::cos(ang), za::sin(ang)};
                const glm::vec2 at = core + dir * (0.2f + t * 1.1f);
                if (za::fabs(at.x) > 0.9f || za::fabs(at.y) > 0.9f)
                {
                    continue;
                }
                const float r       = (0.07f * (1.f - t) + 0.014f) * (0.6f + 0.8f * frand());
                const float stretch = 1.f + 2.5f * t * frand();
                if (t > 0.2f && frand() < 0.55f)
                {
                    s.capsules.pushBack({at - dir * (0.05f + 0.22f * t), at, r * 0.3f, r});
                }
                // Drawn out along its flight (a rotated ellipse: a capsule of its length).
                s.capsules.pushBack({at - dir * r * (stretch - 1.f), at, r * 0.85f, r});
            }
            break;
        }
        case Streak:
        {
            // The quad is about three times as long (x) as it is wide (y): the blot at the top is
            // short in x, the runs' widths are across.
            s.ellipses.pushBack({{-0.8f, (frand() - 0.5f) * 0.1f}, {0.14f, 0.34f + 0.1f * frand()}});
            s.ellipses.pushBack({{-0.72f, (frand() - 0.5f) * 0.3f}, {0.08f, 0.16f}});
            const int runs = 2 + static_cast<int>(frand() * 3.f);
            for (int i = 0; i < runs; i++)
            {
                const float y = (static_cast<float>(i) + 0.5f) / runs * 0.56f - 0.28f + (frand() - 0.5f) * 0.08f;
                s.runs.pushBack({-0.78f, -0.35f + frand() * 1.15f, y, 0.025f + 0.045f * frand(), frand() * 6.28f});
            }
            break;
        }
        case Pool:
        {
            // Organic, multi-lobe pool (never a plain circle): irregular main mass, 3-4 protruding liquid fingers,
            // and scattered satellite drops around the rim.
            s.edge            = 0.48f;
            s.lobes           = 6 + static_cast<int>(frand() * 4.f);
            const int fingers = 3 + static_cast<int>(frand() * 3.f);
            for (int i = 0; i < fingers; i++)
            {
                const float     a = (static_cast<float>(i) + frand() * 0.7f) / fingers * 6.2831853f;
                const glm::vec2 dir{za::cos(a), za::sin(a)};
                const float     len = 0.56f + 0.28f * frand();
                const float     w0  = 0.14f + 0.08f * frand();
                const float     w1  = 0.06f + 0.06f * frand();
                s.capsules.pushBack({dir * 0.25f, dir * len, w0, w1});
                s.ellipses.pushBack({dir * (len + 0.02f), glm::vec2{w1 * 1.25f, w1 * (0.95f + 0.35f * frand())}});
            }
            for (int i = 0; i < 4; i++)
            {
                const float     a = frand() * 6.2831853f;
                const glm::vec2 dir{za::cos(a), za::sin(a)};
                s.ellipses.pushBack({dir * (0.42f + 0.16f * frand()), glm::vec2{0.12f + 0.1f * frand()}});
            }
            for (int i = 0; i < 16; i++)
            {
                const float a = frand() * 6.2831853f;
                s.ellipses.pushBack({glm::vec2{za::cos(a), za::sin(a)} * (0.72f + 0.18f * frand()),
                                     glm::vec2{0.012f + 0.028f * frand()}});
            }
            break;
        }
        case Footprint:
        {
            // A boot's sole, the cell stretched along it (vr_bloodprints.cpp's aspect, about 2.6): the heel block at
            // -x, a lighter waist along the outer side (-y), the forefoot widest at the ball, the toe rounded at +x,
            // its inner side (+y) further out.
            s.ellipses.pushBack({{-0.6f, -0.04f}, {0.26f, 0.66f}});
            s.ellipses.pushBack({{0.3f, 0.06f}, {0.48f, 0.8f}});
            s.ellipses.pushBack({{0.6f, 0.12f}, {0.24f, 0.64f}});
            s.capsules.pushBack({{-0.42f, -0.3f}, {0.02f, -0.26f}, 0.34f, 0.36f});
            break;
        }
        case Handprint:
        {
            // A hand pressed flat, the cell stretched along it (aspect about 1.7): the palm and its heel at -x, the
            // fingers out to +x (index at +y, little finger at -y), the thumb out to +y.
            s.ellipses.pushBack({{-0.36f, -0.06f}, {0.46f, 0.64f}});
            s.ellipses.pushBack({{-0.7f, -0.04f}, {0.2f, 0.5f}});
            s.capsules.pushBack({{0.1f, 0.46f}, {0.74f, 0.52f}, 0.15f, 0.14f});
            s.capsules.pushBack({{0.12f, 0.12f}, {0.86f, 0.14f}, 0.16f, 0.15f});
            s.capsules.pushBack({{0.1f, -0.22f}, {0.8f, -0.27f}, 0.15f, 0.14f});
            s.capsules.pushBack({{0.04f, -0.54f}, {0.58f, -0.66f}, 0.13f, 0.12f});
            s.capsules.pushBack({{-0.45f, 0.42f}, {-0.02f, 0.74f}, 0.16f, 0.14f});
            break;
        }
        case Splotch:
        {
            // A ragged central blot with sharp directional burst rays tapering into satellite droplets (impact/corpse spray).
            s.edge           = 0.28f;
            s.lobes          = 8 + static_cast<int>(frand() * 5.f);
            const int spikes = 11 + static_cast<int>(frand() * 7.f);
            for (int i = 0; i < spikes; i++)
            {
                const float     a = (static_cast<float>(i) + frand() * 0.75f) / spikes * 6.2831853f;
                const glm::vec2 dir{za::cos(a), za::sin(a)};
                const float     len = 0.45f + 0.46f * frand();
                const float     w   = 0.036f + 0.038f * frand();
                s.capsules.pushBack({dir * 0.16f, dir * len, w, w * 0.18f});
                // Satellite droplets continuing along the ray's ballistic path.
                const float tail = za::min(0.92f, len + 0.04f + 0.08f * frand());
                s.ellipses.pushBack({dir * tail, glm::vec2{w * (0.45f + 0.4f * frand())}});
                if (frand() < 0.5f && tail + 0.07f < 0.94f)
                {
                    s.ellipses.pushBack({dir * (tail + 0.06f), glm::vec2{w * 0.35f}});
                }
            }
            for (int i = 0; i < 36; i++)
            {
                const float a = frand() * 6.2831853f;
                s.ellipses.pushBack({glm::vec2{za::cos(a), za::sin(a)} * (0.35f + 0.57f * frand()),
                                     glm::vec2{0.008f + 0.026f * frand()}});
            }
            break;
        }
        case Flow:
        {
            // One stretch of a stream: its middle line leaves and ends on the cell's (y 0), as wide at both ends, and
            // round there, so that the next one's start covers its end exactly. (Until 2026-12-21 a teardrop cut flat
            // at its start: a run down a wall looked like a stack of blocks.) How wide it is: the mark's size.
            const float ph    = frand() * 6.2831853f;
            const float ph2   = frand() * 6.2831853f;
            const int   n     = 12;
            const auto  point = [&](int i)
            {
                const float t   = static_cast<float>(i) / static_cast<float>(n);
                const float mid = za::sin(t * 3.14159265f); // 0 at both ends
                return glm::vec3{(t * 2.f - 1.f) * flowCellEnd,
                                 mid * (0.075f * za::sin(t * 4.8f + ph) + 0.03f * za::sin(t * 10.5f + ph2)),
                                 flowCellRadius * (1.f + 0.16f * mid * za::sin(t * 7.3f + ph2))};
            };
            for (int i = 0; i < n; i++)
            {
                const glm::vec3 a = point(i), b = point(i + 1);
                s.capsules.pushBack({{a.x, a.y}, {b.x, b.y}, a.z, b.z});
            }
            break;
        }
        case Smear:
        {
            // Symmetric base capsule for smearTexel so chained smear segments tile seamlessly with zero head/tail banding.
            s.capsules.pushBack({{-0.76f, 0.f}, {0.76f, 0.f}, 0.42f, 0.42f});
            break;
        }
        default:
            break;
    }
    return s;
}

// What the surface is multiplied by at `p` (-1..1) for a gore cell: rich oxblood-crimson with fractal-perturbed
// crisp liquid edges, darker where thick (deep inside the shape), and a subtle meniscus rim.
[[nodiscard]] glm::vec3 goreTexel(DecalsKind kind, int seed, const GoreShape& s, glm::vec2 p)
{
    // Multi-octave organic edge displacement so pools/flows/splatters have craggy, believable liquid contours
    // instead of smooth geometric circles.
    const float edgeAmp = kind == Pool ? 0.065f : kind == Flow ? 0.042f : 0.022f;
    const float crag    = (noise(p * 7.5f, seed + 11) - 0.5f) * 0.6f + (noise(p * 19.f, seed + 17) - 0.5f) * 0.3f +
                          (noise(p * 43.f, seed + 23) - 0.5f) * 0.1f;
    const float d       = goreDistance(s, seed, p) + crag * edgeAmp;
    if (d > 0.018f)
    {
        return glm::vec3{1.f};
    }
    // Crisp liquid meniscus edge (tighter AA band than before).
    const float cover = smoothstep(0.008f, -0.008f, d);
    const float thick = smoothstep(0.f, kind == Pool ? -0.18f : kind == Flow ? -0.10f : -0.06f, d);
    const float rim   = smoothstep(-0.045f, -0.006f, d) * smoothstep(0.008f, -0.004f, d);
    const float alpha = cover * (0.88f + 0.08f * noise(p * 16.f, seed) + 0.04f * noise(p * 48.f, seed + 1));
    const glm::vec3 thin = kind == Pool || kind == Flow ? glm::vec3{0.66f, 0.026f, 0.018f} : glm::vec3{0.76f, 0.038f, 0.028f};
    const glm::vec3 deep = kind == Pool || kind == Flow ? glm::vec3{0.26f, 0.008f, 0.006f} : glm::vec3{0.34f, 0.012f, 0.009f};
    glm::vec3 color = glm::mix(thin, deep, thick * (0.72f + 0.28f * noise(p * 7.f, seed + 2)));
    // Slight darker coagulated meniscus right at the liquid boundary.
    color = glm::mix(color, deep * 0.85f, rim * 0.35f);
    return glm::mix(glm::vec3{1.f}, color, za::clamp(alpha, 0.f, 1.f));
}

// A dragged/smeared blood streak (Smear): symmetric longitudinal brush-drag striations with smooth feathering at
// BOTH ends (-x and +x) and uniform oxblood thickness across the core so chained segments merge seamlessly via min().
[[nodiscard]] glm::vec3 smearTexel(int seed, const GoreShape& s, glm::vec2 p)
{
    const float wobble = (noise(glm::vec2{p.x * 2.2f, p.y * 4.5f}, seed + 5) - 0.5f) * 0.10f;
    const float d      = goreDistance(s, seed, glm::vec2{p.x, p.y + wobble});
    if (d > 0.08f)
    {
        return glm::vec3{1.f};
    }
    const float     endFade  = smoothstep(0.92f, 0.42f, za::fabs(p.x));
    const float     envelope = smoothstep(0.06f, -0.14f, d) * endFade;
    const float     stria1   = noise(glm::vec2{p.x * 1.6f, p.y * 18.f}, seed + 1);
    const float     stria2   = noise(glm::vec2{p.x * 3.2f, p.y * 38.f}, seed + 2);
    const float     stria    = stria1 * 0.65f + stria2 * 0.35f;
    const float     edgeDist = za::clamp(za::fabs(p.y + wobble) / 0.44f, 0.f, 1.f);
    const float     thresh   = glm::mix(0.14f, 0.48f, edgeDist * edgeDist);
    const float     bands    = smoothstep(thresh - 0.12f, thresh + 0.12f, stria);
    const float     alpha    = za::clamp(envelope * bands * 0.90f, 0.f, 1.f);
    const float     thick    = smoothstep(0.f, -0.20f, d) * (1.f - 0.45f * edgeDist);
    const glm::vec3 color    = glm::mix(glm::vec3{0.58f, 0.024f, 0.018f}, glm::vec3{0.26f, 0.008f, 0.006f}, thick);
    return glm::mix(glm::vec3{1.f}, color, alpha);
}

// A print's texel (Footprint, Handprint), variant `variant` (0 the strongest; the later ones more worn): the gore's
// blood over its shape, a boot's tread across it, blotchy where it printed less, the worn ones in patches and lighter.
[[nodiscard]] glm::vec3 printTexel(DecalsKind kind, int variant, int seed, const GoreShape& s, glm::vec2 p)
{
    const float d = goreDistance(s, seed, p);
    if (d > 0.02f)
    {
        return glm::vec3{1.f};
    }
    float cover = smoothstep(0.015f, -0.015f, d);
    if (kind == Footprint)
    {
        // The tread: lugs across it, a slight chevron, and the waist printing less.
        const float t      = p.x * 6.5f + za::fabs(p.y) * 1.1f;
        const float groove = t - za::floor(t);
        cover *= 0.15f + 0.85f * smoothstep(0.12f, 0.22f, groove) * smoothstep(0.92f, 0.82f, groove);
        cover *= p.x > -0.36f && p.x < -0.1f ? 0.7f : 1.f;
    }
    // Blotchy, as a print is; worn ones in patches.
    const float blot = noise(p * 6.f, seed) * 0.6f + noise(p * 15.f, seed + 3) * 0.4f;
    const float keep = variant == 0 ? 0.12f : variant == 1 ? 0.38f : 0.55f;
    cover *= smoothstep(keep - 0.08f, keep + 0.08f, blot);
    const float     alpha = cover *
                            (variant == 0   ? 0.9f
                             : variant == 1 ? 0.75f
                                            : 0.6f) *
                            (0.85f + 0.15f * noise(p * 30.f, seed + 1));
    const float     thick = smoothstep(0.f, -0.12f, d) * (variant == 0 ? 1.f : 0.5f);
    const glm::vec3 color = glm::mix(glm::vec3{0.8f, 0.05f, 0.04f}, glm::vec3{0.42f, 0.02f, 0.015f}, thick);
    return glm::mix(glm::vec3{1.f}, color, za::clamp(alpha, 0.f, 1.f));
}

// A texel of what the surface is multiplied by, `f` (0..2 in each channel; 1 leaves it as it is),
// for the modulating blend (dst * (colour + 1 - alpha)), premultiplied: dimming by alpha, brightening
// by the colour. Linear in `f`, so that filtering and the fading vertex colour stay right.
void encode(glm::vec3 f, unsigned char* out)
{
    f                   = glm::clamp(f, 0.f, 2.f);
    const float     dim = za::max(0.f, 1.f - za::min(f.r, f.g, f.b));
    const glm::vec3 c   = f - 1.f + dim;
    for (int i = 0; i < 3; i++)
    {
        out[i] = static_cast<unsigned char>(za::clamp(c[i], 0.f, 1.f) * 255.f + 0.5f);
    }
    out[3] = static_cast<unsigned char>(za::clamp(dim, 0.f, 1.f) * 255.f + 0.5f);
}

jobs::Site atlasSite{"decal atlas"}; // (its parallelFor: vr_jobs_sites)

[[nodiscard]] za::Vector<unsigned char> buildAtlas()
{
    za::Vector<unsigned char> rgba(atlasWidth * atlasHeight * 4, 0);
    // The cells shared out among the game's threads (vr_jobs.hpp): each writes its own texels, its random numbers
    // seeded by its number (the thread's own generator): the same atlas whatever ran it.
    const int cells = firstCell[KindCount - 1] + cellCount[KindCount - 1];
    jobs::parallelFor(atlasSite,
                      static_cast<za::SizeT>(cells),
                      1,
                      [&](za::SizeT c0, za::SizeT c1)
    {
        for (int cell = static_cast<int>(c0); cell < static_cast<int>(c1); cell++)
        {
            int kind = KindCount - 1;
            while (cell < firstCell[kind])
            {
                kind--;
            }
            const int seed = cell * 131 + 7;
            rngState       = static_cast<unsigned>(seed);

            // A chip's cracks (a few, jagged, out from the crater's edge) and flecks.
            ChipShape          chip;
            za::Vector<Crack>& cracks = chip.cracks;
            if (kind == GlassWeb)
                glassWeb(cracks);
            if (kind == Hole)
            {
                for (int i = 0; i < 70; i++)
                {
                    const float ang  = frand() * 6.2831853f;
                    const float dist = 0.28f + 0.5f * frand() * frand();
                    chip.flecks.pushBack(
                        {glm::vec2{za::cos(ang), za::sin(ang)} * dist, 0.006f + frand() * 0.012f, glm::vec2{0.f}});
                }
                const int count = 3 + static_cast<int>(frand() * 4.f);
                for (int i = 0; i < count; i++)
                {
                    float       ang = (static_cast<float>(i) + 0.2f + frand() * 0.6f) / count * 6.2831853f;
                    glm::vec2   at  = glm::vec2{za::cos(ang), za::sin(ang)} * 0.18f;
                    Crack       c{{at}, 0.012f + frand() * 0.012f};
                    const float length = 0.25f + frand() * 0.45f;
                    const int   steps  = 4 + static_cast<int>(frand() * 3.f);
                    for (int s = 0; s < steps; s++)
                    {
                        ang += (frand() - 0.5f) * 0.9f;
                        at += glm::vec2{za::cos(ang), za::sin(ang)} * (length / steps);
                        c.points.pushBack(at);
                    }
                    cracks.pushBack(ZA_MOVE(c));
                    // Now and then a branch off its middle.
                    if (frand() < 0.4f)
                    {
                        const glm::vec2 from = cracks.back().points[cracks.back().points.size() / 2];
                        const float     b    = ang + (frand() < 0.5f ? -0.8f : 0.8f);
                        cracks.pushBack({{from, from + glm::vec2{za::cos(b), za::sin(b)} * (0.08f + frand() * 0.12f)},
                                         cracks.back().width * 0.6f});
                    }
                }
            }

            // Blood's satellite droplets and streaks (a drop cell: a few drops only).
            za::Vector<Blob> blobs;
            const int        count = kind == Blood ? 9 + static_cast<int>(frand() * 6) : kind == BloodDrop ? 4 : 0;
            for (int i = 0; i < count; i++)
            {
                const float     ang  = frand() * 6.2831853f;
                const float     dist = kind == Blood ? 0.45f + frand() * 0.45f : frand() * 0.55f;
                const glm::vec2 dir{za::cos(ang), za::sin(ang)};
                const float     streak = kind == Blood && frand() < 0.4f ? 1.f + frand() * 3.f : 0.f;
                blobs.pushBack(
                    {dir * dist, (kind == Blood ? 0.03f : 0.08f) + frand() * (kind == Blood ? 0.06f : 0.12f), dir * streak});
            }

            // The gore's shapes.
            const GoreShape gore = goreKind(kind) ? goreShape(static_cast<DecalsKind>(kind), cell - firstCell[kind])
                                                  : GoreShape{};

            const int ox = (cell % cellsPerRow) * cellSize, oy = (cell / cellsPerRow) * cellSize;
            for (int y = 0; y < cellSize; y++)
            {
                for (int x = 0; x < cellSize; x++)
                {
                    const glm::vec2 p{(x + 0.5f) / cellSize * 2.f - 1.f, (y + 0.5f) / cellSize * 2.f - 1.f};
                    glm::vec3       f{1.f};
                    if (kind == Hole)
                    {
                        f = chipTexel(seed, chip, p);
                    }
                    else if (kind == GlassWeb)
                    {
                        f = glassTexel(chip, p);
                    }
                    else if (kind == Footprint || kind == Handprint)
                    {
                        f = printTexel(static_cast<DecalsKind>(kind), cell - firstCell[kind], seed, gore, p);
                    }
                    else if (kind == Smear)
                    {
                        f = smearTexel(seed, gore, p);
                    }
                    else if (goreKind(kind))
                    {
                        f = goreTexel(static_cast<DecalsKind>(kind), seed, gore, p);
                    }
                    else if (kind == Scuff)
                    {
                        f = scuffTexel(seed, p);
                    }
                    else
                    {
                        float     alpha = 0.f;
                        glm::vec3 color{1.f};
                        cellTexel(static_cast<DecalsKind>(kind), seed, blobs, p, alpha, color);
                        f = glm::mix(glm::vec3{1.f}, color, za::clamp(alpha, 0.f, 1.f));
                    }
                    // Faded out to nothing at the cell's border: filtering (and the smaller
                    // mipmaps) must not reach the next cell.
                    const int edge = za::min(x, y, cellSize - 1 - x, cellSize - 1 - y);
                    f              = glm::mix(glm::vec3{1.f}, f, smoothstep(3.f, 14.f, static_cast<float>(edge)));
                    encode(f, &rgba[((oy + y) * atlasWidth + ox + x) * 4]);
                }
            }
        }
    });
    return rgba;
}

// The atlas's texels, made from start-up on the game's threads (decals::init): buildAtlas reads nothing but its
// arguments and constants, and the random numbers are the thread's own.
jobs::Future<za::Vector<unsigned char>> atlasTexels;

void makeAtlas()
{
    const double                    t0    = Sys_DoubleTime();
    const bool                      ahead = atlasTexels.valid();
    const za::Vector<unsigned char> rgba  = ahead ? atlasTexels.get() : buildAtlas();
    if (developer.value)
    {
        za::U32 hash = 2166136261u; // (FNV-1a: the same atlas whatever made it)
        for (const unsigned char t : rgba)
        {
            hash = (hash ^ t) * 16777619u;
        }
        Con_DPrintf("VR decals: the atlas %s (%.1f ms waited; texels %08x)\n",
                    ahead ? "made ahead" : "made now",
                    (Sys_DoubleTime() - t0) * 1e3,
                    hash);
    }
    atlas = gfx::createTexture(atlasWidth, atlasHeight, rgba.data(), true, "decal atlas");
}

// ---- Placing ----------------------------------------------------------------------------------

// The static world along `from` -> `to`: where, and its normal.
[[nodiscard]] int entityAlong(const glm::vec3& from, const glm::vec3& to, float fraction, trace_t& tr);

[[nodiscard]] bool hitWorld(const glm::vec3& from, const glm::vec3& to, glm::vec3& where, glm::vec3& normal, float& fraction)
{
    // With the permanent layer on, the brush models too: a mark on a door is baked into its faces.
    trace_t tr    = worldtrace::world(from, to, permdecals::on());
    bool    world = tr.fraction < 1.f && !tr.startsolid && !tr.allsolid;
    // A brush entity of its own file (or the map's, the permanent layer off) nearer: marked in its space (add).
    if (trace_t te; entityAlong(from, to, world ? tr.fraction : 1.f, te) > 0)
    {
        tr    = te;
        world = true;
    }
    // The boxes made in the game are the world's kind too (vr_brushes.cpp): the nearer of the two.
    glm::vec3 bw, bn;
    float     bf = 1.f;
    if (brushes::traceLine(from, to, bw, bn, bf) && (!world || bf < tr.fraction))
    {
        where    = bw;
        normal   = bn;
        fraction = bf;
        return true;
    }
    if (!world)
    {
        return false;
    }
    where    = worldtrace::endPos(tr);
    normal   = worldtrace::normal(tr);
    fraction = tr.fraction;
    return true;
}

// The nearest surface within `reach` of `org` (along `prefer` first, then down, then round).
[[nodiscard]] bool nearest(const glm::vec3& org, float reach, const glm::vec3& prefer, glm::vec3& where, glm::vec3& normal)
{
    const glm::vec3 dirs[] = {prefer, {0, 0, -1}, {1, 0, 0}, {-1, 0, 0}, {0, 1, 0}, {0, -1, 0}, {0, 0, 1}};
    float           best   = 2.f;
    for (const glm::vec3& d : dirs)
    {
        if (glm::dot(d, d) < 0.5f)
        {
            continue;
        }
        glm::vec3 w, n;
        float     f;
        if (hitWorld(org, org + glm::normalize(d) * reach, w, n, f) && f < best)
        {
            best   = f;
            where  = w;
            normal = n;
        }
    }
    return best <= 1.f;
}

// Keeps the part of `poly` on the inner side of the plane (dot(p, normal) <= dist) into `out`.
void clipPolygon(const za::Vector<glm::vec3>& poly, const glm::vec3& normal, float dist, za::Vector<glm::vec3>& out)
{
    out.clear();
    const za::SizeT n = poly.size();
    for (za::SizeT i = 0; i < n; i++)
    {
        const glm::vec3& a  = poly[i];
        const glm::vec3& b  = poly[(i + 1) % n];
        const float      da = glm::dot(a, normal) - dist, db = glm::dot(b, normal) - dist;
        if (da <= 0.f)
        {
            out.pushBack(a);
        }
        if ((da < 0.f && db > 0.f) || (da > 0.f && db < 0.f))
        {
            out.pushBack(a + (b - a) * (da / (da - db)));
        }
    }
}

constexpr za::SizeT maxCorners = 32 * 3; // a mark's triangles' corners at most: over very broken ground, the rest left out

// Face `s` of model `m` as a polygon, into `poly` (emptied first).
void facePolygon(const qmodel_t* m, const msurface_t* s, za::Vector<glm::vec3>& poly)
{
    poly.clear();
    for (int e = 0; e < s->numedges; e++)
    {
        const int          se = m->surfedges[s->firstedge + e];
        const unsigned int vi = se >= 0 ? m->edges[se].v[0] : m->edges[-se].v[1];
        const float*       p  = m->vertexes[vi].position;
        poly.pushBack({p[0], p[1], p[2]});
    }
}

// The same four clipping planes for every face reached by a mark. A surviving polygon
// would make a fan of n-2 triangles. Keep the old 32-triangle coverage limit on both paths.
struct DecalClip
{
    const glm::vec3 U, V;
    const float     hu, hv;
    const glm::vec3 sides[4];
    const float     distances[4];

    DecalClip(const Decal& d, float halfU, float halfV) :
        U(d.u / halfU),
        V(d.v / halfV),
        hu(halfU),
        hv(halfV),
        sides{U, -U, V, -V},
        distances{glm::dot(d.centre, U) + hu,
                  glm::dot(d.centre, -U) + hu,
                  glm::dot(d.centre, V) + hv,
                  glm::dot(d.centre, -V) + hv}
    {
    }

    [[nodiscard]] za::SizeT clip() const
    {
        auto& poly    = decalsScratch.poly;
        auto& clipped = decalsScratch.clipped;
        for (int k = 0; k < 4 && poly.size() >= 3; k++)
        {
            clipPolygon(poly, sides[k], distances[k], clipped);
            poly.swap(clipped);
        }
        return poly.size() >= 3 ? (poly.size() - 2) * 3 : 0;
    }

    void append(const Decal& d, const glm::vec3& sn, za::Vector<Corner>& tris) const
    {
        if (!clip())
        {
            return;
        }
        // Lift the fan off the face to avoid fighting it for depth.
        const auto corner = [&](const glm::vec3& p)
        {
            const glm::vec3 r = p - d.centre;
            return Corner{p + sn * 0.2f, {glm::dot(r, U) / hu * 0.5f + 0.5f, glm::dot(r, V) / hv * 0.5f + 0.5f}};
        };
        const auto& poly = decalsScratch.poly;
        for (za::SizeT k = 1; k + 1 < poly.size() && tris.size() < maxCorners; k++)
        {
            tris.pushBack(corner(poly[0]));
            tris.pushBack(corner(poly[k]));
            tris.pushBack(corner(poly[k + 1]));
        }
    }
};

// Does the footprint reach any world face? Also record the runtime brush it reaches
// (0 for none, -1 for several). Skip sky, liquids and fences.
[[nodiscard]] bool clipToWorld(Decal& d, bool blast)
{
    const glm::vec3 n     = d.normal;
    const float     depth = d.depth;
    d.brush               = 0;
    const qmodel_t* m     = cl.worldmodel;
    const float     hu = glm::length(d.u), hv = glm::length(d.v);
    if (!m || !m->nodes || hu <= 0.f || hv <= 0.f)
    {
        return false;
    }
    const glm::vec3        extent = glm::abs(d.u) + glm::abs(d.v) + glm::abs(n) * depth;
    const glm::vec3        lo = d.centre - extent, hi = d.centre + extent;
    za::Vector<glm::vec3>& poly = decalsScratch.poly;
    const DecalClip        footprint{d, hu, hv};
    za::SizeT              corners = 0;
    const mnode_t*         stack[256];
    int                    top = 0;
    stack[top++]               = m->nodes + m->hulls[0].firstclipnode;
    while (top > 0 && corners < maxCorners)
    {
        const mnode_t* node = stack[--top];
        if (node->contents < 0)
        {
            continue; // a leaf
        }
        const mplane_t* plane = node->plane;
        const glm::vec3 pn{plane->normal[0], plane->normal[1], plane->normal[2]};
        const float     side  = glm::dot(d.centre, pn) - plane->dist;
        const float     reach = glm::dot(extent, glm::abs(pn));
        if (side > reach)
        {
            stack[top++] = node->children[0];
            continue;
        }
        if (side < -reach)
        {
            stack[top++] = node->children[1];
            continue;
        }
        if (top + 2 <= 256)
        {
            stack[top++] = node->children[0];
            stack[top++] = node->children[1];
        }

        // The faces on this node's plane.
        for (unsigned int i = 0; i < node->numsurfaces && corners < maxCorners; i++)
        {
            const msurface_t* s = m->surfaces + node->firstsurface + i;
            if (s->flags & (SURF_DRAWSKY | SURF_DRAWTURB | SURF_DRAWFENCE | SURF_NOTEXTURE))
            {
                continue;
            }
            if (s->maxs[0] < lo.x || s->mins[0] > hi.x || s->maxs[1] < lo.y || s->mins[1] > hi.y || s->maxs[2] < lo.z ||
                s->mins[2] > hi.z)
            {
                continue;
            }
            const float     flip = (s->flags & SURF_PLANEBACK) ? -1.f : 1.f;
            const glm::vec3 sn   = geom::vec(s->plane->normal) * flip;
            const float     off  = glm::dot(d.centre, sn) - s->plane->dist * flip; // the centre in front of it (> 0)
            if (glm::dot(sn, n) < 0.5f || za::fabs(off) > depth)
            {
                continue;
            }
            facePolygon(m, s, poly);
            corners += footprint.clip();
        }
    }
    // A fast blast can promote the wall before its explosion effect arrives. Keep the scorch on the
    // original world face in that case. Binding it to a temporary piece loses it when the cut swaps
    // that piece out. Marks on interior faces, moving pieces and player-built boxes still follow them.
    const bool worldBlast = blast && corners > 0;
    // The boxes made in the game (vr_brushes.cpp): their faces in the footprint's box, as the world's.
    brushes::facesIn(lo,
                     hi,
                     [&](za::Span<const glm::vec3> face, const glm::vec3& sn, int id)
    {
        if (corners >= maxCorners || face.size() < 3 || glm::dot(sn, n) < 0.5f ||
            za::fabs(glm::dot(d.centre - face[0], sn)) > depth)
        {
            return;
        }
        poly.clear();
        for (const glm::vec3& p : face)
        {
            poly.pushBack(p);
        }
        const za::SizeT before = corners;
        corners += footprint.clip();
        if (corners > before)
        {
            if (worldBlast)
            {
                const brushes::Brush* b = brushes::find(id);
                if (b && geomod::isWorldPiece(b->group) && !geomod::isEntityPiece(b->group))
                {
                    return;
                }
            }
            d.brush = d.brush == 0 || d.brush == id ? id : -1;
        }
    });
    return corners > 0;
}

// ---- On brush entities (vr_decal_entities) ------------------------------------------------------

// The marks on a brush entity whose model is a file of its own (the firing range's spawn buttons and panels; one model
// for many entities, so the permanent layer, laid out on a model's faces, can't take them), or on one of the map's
// own (*n: doors, lifts) with that layer off: each cut out of the entity's faces in its own space, kept live and drawn
// where the entity is drawn, each frame (moving, turning with it). Flat: the carved relief is the world's shader's.
struct EntityDecal
{
    int                ent   = 0;
    const qmodel_t*    model = nullptr;
    Decal              d; // in the model's space
    za::Vector<Corner> tris;
};
constexpr za::SizeT     maxEntityDecals = 128;
Ring<EntityDecal>       entityDecals{maxEntityDecals};
za::Vector<gfx::Vertex> entityVertices, entityLocal; // (drawEntityDecals')

// Whether a mark on entity `e` is laid on it here (not the items' boxes, b_*.bsp; not the boxes made in the game,
// vr_brushes.cpp; not the map's own models while the permanent layer bakes them).
[[nodiscard]] bool markable(const entity_t& e)
{
    const qmodel_t* m = e.model;
    if (!vr_decal_entities.value || !m || m->type != mod_brush || m == cl.worldmodel || Mod_IsRuntimeBrush(m))
    {
        return false;
    }
    if (Mod_IsBspSubmodel(m))
    {
        return !permdecals::on();
    }
    return !modelmeta::has(m, modelmeta::Trait::AmmoBox);
}

// The markable brush entity along `from` -> `to` nearer than the world's `fraction` (1: none), or 0.
[[nodiscard]] int entityAlong(const glm::vec3& from, const glm::vec3& to, float fraction, trace_t& tr)
{
    if (!vr_decal_entities.value)
    {
        return 0;
    }
    int ent = 0;
    tr      = worldtrace::world(from, to, true, true, 0, 0, &ent);
    return ent > 0 && tr.fraction < fraction && !tr.startsolid && markable(cl_entities[ent]) ? ent : 0;
}

// Lays `d` (in model `m`'s space) on that model's faces, as clipToWorld on the world's.
void clipToModel(const Decal& d, const qmodel_t* m, za::Vector<Corner>& tris)
{
    tris.clear();
    const float hu = glm::length(d.u), hv = glm::length(d.v);
    if (hu <= 0.f || hv <= 0.f)
    {
        return;
    }
    const DecalClip footprint{d, hu, hv};
    const glm::vec3 extent = glm::abs(d.u) + glm::abs(d.v) + glm::abs(d.normal) * d.depth;
    const glm::vec3 lo = d.centre - extent, hi = d.centre + extent;
    for (int i = 0; i < m->nummodelsurfaces && tris.size() < maxCorners; i++)
    {
        const msurface_t* s = m->surfaces + m->firstmodelsurface + i;
        if (s->flags & (SURF_DRAWSKY | SURF_DRAWTURB | SURF_DRAWFENCE | SURF_NOTEXTURE))
        {
            continue;
        }
        if (s->maxs[0] < lo.x || s->mins[0] > hi.x || s->maxs[1] < lo.y || s->mins[1] > hi.y || s->maxs[2] < lo.z ||
            s->mins[2] > hi.z)
        {
            continue;
        }
        const float     flip = (s->flags & SURF_PLANEBACK) ? -1.f : 1.f;
        const glm::vec3 sn   = geom::vec(s->plane->normal) * flip;
        if (glm::dot(sn, d.normal) < 0.5f || za::fabs(glm::dot(d.centre, sn) - s->plane->dist * flip) > d.depth)
        {
            continue;
        }
        facePolygon(m, s, decalsScratch.poly);
        footprint.append(d, sn, tris);
    }
}

// Mark `d` (in the world's space) laid on brush entity `ent`, in its space: false if it found no face of it.
bool addOnEntity(int ent, const Decal& d)
{
    entity_t& e = cl_entities[ent];
    float     mat[16];
    VR_BModelMatrix(&e, mat);
    const glm::mat4 toModel = glm::inverse(glm::make_mat4(mat));
    const glm::mat3 turn{toModel};
    Decal           local = d;
    local.centre          = glm::vec3{toModel * glm::vec4{d.centre, 1.f}};
    local.u               = turn * d.u;
    local.v               = turn * d.v;
    local.normal          = glm::normalize(turn * d.normal);
    clipToModel(local, e.model, decalsScratch.tris);
    if (decalsScratch.tris.empty())
    {
        return false;
    }
    if (entityDecals.full())
    {
        entityDecals.popFront();
    }
    EntityDecal& slot = entityDecals.pushBack();
    slot.ent          = ent;
    slot.model        = e.model;
    slot.d            = ZA_MOVE(local);
    slot.tris.swap(decalsScratch.tris);
    return true;
}

// The direction along a surface at `where` (normal `n`) that the light lighting it comes from: the
// strongest of the map's lights in front of it that sees it (Quake's linear falloff, weighted by
// how squarely it faces it), else above (a wall; zero on a floor or a ceiling).
[[nodiscard]] glm::vec3 lightAlong(const glm::vec3& where, const glm::vec3& n)
{
    struct Candidate
    {
        float     weight;
        glm::vec3 pos;
    };
    Candidate best[4]{};
    for (const modellight::MapLight& l : modellight::mapLights())
    {
        const glm::vec3 d      = l.pos - where;
        const float     dist   = glm::length(d);
        const float     facing = dist > 1.f ? glm::dot(d, n) / dist : 0.f;
        const float     weight = (l.value - dist * za::max(l.scale, 0.01f)) * facing;
        if (facing <= 0.05f || weight <= best[3].weight)
        {
            continue;
        }
        int i = 3;
        for (; i > 0 && best[i - 1].weight < weight; i--)
        {
            best[i] = best[i - 1];
        }
        best[i] = {weight, l.pos};
    }
    for (const Candidate& c : best)
    {
        if (c.weight <= 0.f)
        {
            break;
        }
        glm::vec3 w, hn;
        float     f;
        if (hitWorld(where + n * 1.f, c.pos, w, hn, f))
        {
            continue; // it does not see it
        }
        const glm::vec3 d     = c.pos - where;
        const glm::vec3 along = d - n * glm::dot(d, n);
        if (glm::length(along) > 0.05f * glm::length(d))
        {
            return glm::normalize(along);
        }
    }
    const glm::vec3 up = glm::vec3{0.f, 0.f, 1.f} - n * n.z;
    return glm::length(up) > 0.3f ? glm::normalize(up) : glm::vec3{0.f};
}

// Mark `d` as the permanent layer bakes it (vr_permdecals.cpp): settled (spread to its full size, darkened).
[[nodiscard]] permdecals::Stamp stampOf(const Decal& d)
{
    return {d.centre, d.u, d.v, d.normal, d.depth, 1.f - d.darken, d.cell, 0};
}

// Whether the permanent layer shows mark `d` wherever it lies: on the world's own faces and the carved world's pieces'
// (vr_brush_upload.cpp's upload gives each its pages), not on a box made in the game nor a door's pieces (they move).
// (Until 2026-12-22 no mark on a piece was baked: round a crater a fight's blood stayed live for good, each pixel of
// the floor walking dozens of marks: about 3 ms of a frame on the Quest.)
[[nodiscard]] bool layerShows(const Decal& d)
{
    if (d.brush == 0)
    {
        return true;
    }
    const glm::vec3 extent = glm::abs(d.u) + glm::abs(d.v) + glm::abs(d.normal) * d.depth;
    bool            shows  = true;
    brushes::facesIn(d.centre - extent,
                     d.centre + extent,
                     [&](za::Span<const glm::vec3> face, const glm::vec3& sn, int id)
    {
        // (the faces clipToWorld laid it on)
        if (!shows || face.size() < 3 || glm::dot(sn, d.normal) < 0.5f ||
            za::fabs(glm::dot(d.centre - face[0], sn)) > d.depth)
        {
            return;
        }
        const brushes::Brush* b = brushes::find(id);
        shows                   = b && geomod::isWorldPiece(b->group) && !geomod::isEntityPiece(b->group) &&
                                  permdecals::pieceFaceShows(face, sn);
    });
    return shows;
}

// A live mark the ring lets go of (to the cap, a drop's limit, its life) before it was baked: baked as it would have
// settled with the permanent layer on, not lost.
void bakeEarly(const Decal& d)
{
    if (d.permTried || !permdecals::on() || !layerShows(d))
    {
        return;
    }
    (void)permdecals::bakeWorld(stampOf(d));
}

// Keep the newest marks up to the current cap. Reuse the slot's spatial index buffers.
void pushDecal(Decal&& d, int max)
{
    while (decals.size() >= static_cast<za::SizeT>(max))
    {
        bakeEarly(decals.front());
        popOldest();
    }
    if (decals.capacity() != static_cast<za::SizeT>(max))
    {
        decals.setCapacity(static_cast<za::SizeT>(max));
    }
    Decal& slot = decals.pushBack();
    pushedEver++;
    za::Vector<za::U32> bucketBuffer = ZA_MOVE(slot.buckets);
    slot.reach.clear();
    ReachedFaces reachBuffer = ZA_MOVE(slot.reach);
    slot                     = ZA_MOVE(d);
    slot.buckets             = ZA_MOVE(bucketBuffer);
    slot.buckets.clear();
    slot.reach       = ZA_MOVE(reachBuffer);
    slot.reachOf     = 0;
    slot.bucketsMask = 0;
    slot.rimSlot     = 0;
    dropCount += isDrop(slot);
    bloodLive  = bloodLive || permdecals::isBloodCell(slot.cell);
    worldDirty = true; // (the world's shader takes it in the next frame: in both eyes together)
}

// `carve`: carved (vr_decal_carve) as {its crater's depth in units (0 flat), radius over the mark's half size, rim's
// height over its depth, core + 2 x shape} (Decal::carve).
bool add(DecalsKind         kind,
         const glm::vec3&   where,
         const glm::vec3&   normal,
         float              size,
         const MarkOptions& o     = {},
         const glm::vec4&   carve = glm::vec4{0.f},
         bool               blast = false)
{
    QVR_PROFILE("decal add");
    const int max = static_cast<int>(vr_decal_max.value);
    if (!vr_decals.value || max <= 0 || !cl.worldmodel)
    {
        return false;
    }
    if (addedFrame != host_framecount)
    {
        addedFrame     = host_framecount;
        addedThisFrame = 0;
    }
    if (++addedThisFrame > 64)
    {
        return false; // a shotgun blast into a wall is enough at once (the gore spreads its own over frames)
    }

    // Not the same mark twice in one place (Quake's effect and Quake VR's for one hit).
    for (za::SizeT k = 0; k < decals.size() && k < 16; k++)
    {
        const Decal& e = decals[decals.size() - 1 - k];
        if (kind != GlassWeb && cl.time - e.born < 0.1 && glm::distance(e.centre, where) < 2.f && o.delay <= 0.f)
        {
            return false;
        }
    }

    const glm::vec3 n   = glm::normalize(normal);
    const glm::vec3 t0  = glm::normalize(glm::cross(n, za::fabs(n.z) < 0.9f ? glm::vec3{0, 0, 1} : glm::vec3{1, 0, 0}));
    const glm::vec3 t1  = glm::cross(n, t0);
    const float     ang = static_cast<float>(markDraw() % 6283u) * 0.001f;
    glm::vec3       u   = (t0 * za::cos(ang) + t1 * za::sin(ang));
    // Turned along `along` on the surface, if given (a spray's way, a run's down, a blade's groove).
    bool along = false;
    if (const glm::vec3 a = o.along - n * glm::dot(o.along, n);
        glm::length(a) > 0.1f * glm::length(o.along) && glm::length(a) > 1e-4f)
    {
        u     = glm::normalize(a);
        along = true;
    }
    glm::vec3 v = glm::cross(n, u) * (o.mirror ? -1.f : 1.f);
    if ((kind == Hole || carve.x > 0.f) && !along)
    {
        // Its relief lit from where the light comes from (v: the cell's lit side; a carved crater's guess at where the
        // baked light comes from, CarveAt); mirrored at random for variety (the light stays).
        if (const glm::vec3 lit = lightAlong(where, n); glm::dot(lit, lit) > 0.f)
        {
            v = lit;
            u = glm::cross(v, n) * (markDraw() & 1u ? 1.f : -1.f);
        }
    }
    // Laid on the world's faces under it, cut where they end (an edge, a corner): over a wall's
    // panels and recesses, the floor of an alcove, the steps of a stair. A run down a wall keeps
    // its top where it is.
    const bool  big   = goreKind(kind);
    const float halfV = size * 0.5f, halfU = halfV * za::max(0.25f, o.aspect);
    const int   variant = o.variant >= 0 ? za::min(o.variant, cellCount[kind] - 1)
                                         : static_cast<int>(markDraw() % static_cast<za::U32>(cellCount[kind]));
    Decal d{o.fromStart ? where + u * halfU : where, u * halfU, v * halfV, firstCell[kind] + variant, cl.time + o.delay};
    d.grow      = o.grow;
    d.growFrom  = za::clamp(o.growFrom, 0.f, 1.f);
    d.fromStart = o.fromStart;
    d.explosion = blast && !o.bakeNow;
    d.darken    = za::clamp(o.darken * (big ? za::clamp(vr_gore_decal_dark.value, 0.f, 2.f) : 1.f), 0.f, 0.9f);
    d.normal    = n;
    d.depth     = big ? za::clamp(halfV * 0.35f, 4.f, 12.f) : 3.f;
    d.carve     = carve.x > 0.f ? glm::vec4{carve.x, carve.y * halfV, carve.z, carve.w} : glm::vec4{0.f};
    // On a brush entity of its own file (or the map's, the permanent layer off): laid on it, in its space.
    trace_t onEnt;
    if (const int ent = entityAlong(where + n * 2.f, where - n * 3.f, 1.f, onEnt); ent > 0)
    {
        return addOnEntity(ent, d);
    }
    const bool onWorld = clipToWorld(d, blast);
    // With the permanent layer on, its part on the brush models (doors, lifts) baked when it shows (at once,
    // or after its delay), in their own space: the live marks are the static world's.
    int onModels = 0;
    if (permdecals::on())
    {
        if (!atlas)
        {
            makeAtlas();
        }
        onModels = permdecals::bakeEntities(stampOf(d), d.born); // (shown later: baked then)
    }
    if (!onWorld)
    {
        return onModels > 0;
    }
    // Straight into the permanent layer (MarkOptions::bakeNow): what bakeSettled does a tenth of a second later,
    // without the ring's grid made again as it comes and as it goes.
    if (o.bakeNow && permdecals::on() && d.brush == 0 && o.delay <= 0.f && d.carve.x <= 0.f &&
        permdecals::pendingPages() < za::max(1, static_cast<int>(vr_permdecal_bake_max.value)))
    {
        QVR_PROFILE("decal baked at once");
        if (permdecals::bakeWorld(stampOf(d)) > 0)
        {
            bakedAtOnce++;
            return true;
        }
    }
    // Drops (a steady drip from wounds, gibs and ceilings) take at most a quarter of the marks: the
    // oldest drop goes, not a splat or a pool (the others keep their order).
    if (kind == BloodDrop && dropCount >= za::max(16, max / 4))
    {
        for (za::SizeT k = 0; k < decals.size(); k++)
        {
            if (isDrop(decals[k]))
            {
                bakeEarly(decals[k]);
                worldDirty = true;
                decals.eraseAt(k);
                dropCount--;
                break;
            }
        }
    }
    pushDecal(ZA_MOVE(d), max);
    return true;
}

[[nodiscard]] float random(float lo, float hi)
{
    return lo + (hi - lo) * static_cast<float>(markDraw() % 1000u) * 0.001f;
}

// ---- Carved holes and craters (vr_decal_carve) -------------------------------------------------

// What hit the wall, as the carved marks tell them apart (Quake's temp entities, VR_DecalTempEntity; the QC's effects,
// fromEffect). The expansions' and Arcane Dimensions' weapons send the same ones.
enum class Impact
{
    Pellet,    // a shotgun's pellet, an enforcer's or a gunner's bullet (TE_GUNSHOT)
    Nail,      // a nail (TE_SPIKE)
    SuperNail, // a super nail (TE_SUPERSPIKE)
    LavaNail,  // Dissolution of Eternity's lava nails (TE_SPIKE, TE_SUPERSPIKE from a progs/lspike.mdl)
    LavaSuperNail,
    MonsterSpike, // a scrag's or a death knight's (TE_WIZSPIKE, TE_KNIGHTSPIKE)
    Blow,         // a melee blow, a stuck axe, the grapple (the QC's bullet puffs and sparks)
    Blast         // a rocket's, a grenade's (TE_EXPLOSION, TE_EXPLOSION2, the QC's explosions)
};

// Each's mark: its kind, size (and +- at random), its crater (depth in units, radius over the mark's half size, rim's
// height over its depth, dark core's part of the radius, shape: 0 a pit, 1 a nail's hole, 2 a blast's), and the damage
// cvar it grows with (as its square root, from that cvar's shipped value; none: nullptr).
struct ImpactShape
{
    DecalsKind    kind;
    float         size, jitter;
    float         depth, radius, rim, core, shape;
    const cvar_t* damage;
    float         shipped;
};

[[nodiscard]] ImpactShape impactShape(Impact what)
{
    switch (what)
    {
        case Impact::Pellet:
            return {Hole, 6.5f, 1.f, 0.9f, 0.46f, 0.32f, 0.3f, 0.f, &vr_dmg_shotgun, 5.f};
        case Impact::Nail:
            return {Hole, 7.f, 0.8f, 1.7f, 0.3f, 0.25f, 0.5f, 1.f, &vr_dmg_nail, 9.f};
        case Impact::SuperNail:
            return {Hole, 9.f, 1.f, 2.2f, 0.34f, 0.25f, 0.5f, 1.f, &vr_dmg_super_nail, 18.f};
        case Impact::LavaNail:
            return {Hole, 9.5f, 1.f, 2.f, 0.36f, 0.3f, 0.45f, 1.f, &vr_dmg_lava_nail, 15.f};
        case Impact::LavaSuperNail:
            return {Hole, 11.f, 1.f, 2.4f, 0.37f, 0.3f, 0.45f, 1.f, &vr_dmg_lava_nail, 15.f};
        case Impact::MonsterSpike:
            return {Hole, 8.f, 1.f, 1.6f, 0.34f, 0.25f, 0.45f, 1.f, nullptr, 1.f};
        case Impact::Blow:
            return {Hole, 7.f, 1.f, 0.6f, 0.42f, 0.35f, 0.2f, 0.f, nullptr, 1.f};
        case Impact::Blast:
            return {Scorch, 52.f, 8.f, 4.f, 0.46f, 0.4f, 0.f, 2.f, &vr_dmg_rocket, 100.f};
    }
    return {Hole, 6.5f, 1.f, 0.f, 0.f, 0.f, 0.f, 0.f, nullptr, 1.f};
}

// The melee marks laid lately (meleeEvent): the same blow's Quake effect (a gunshot's puff, sparks) leaves no pit of
// its own next to one, nor does the same blow (a held prop's knock: its physics hit too) a second mark.
struct RecentMelee
{
    glm::vec3 at{0.f};
    double    time = -1.0;
};
constexpr int recentMeleeCount = 8;
RecentMelee   recentMelee[recentMeleeCount];
int           recentMeleeNext = 0;

[[nodiscard]] bool meleeMarkNear(const glm::vec3& at, float within, double since)
{
    for (const RecentMelee& r : recentMelee)
    {
        if (r.time >= 0.0 && cl.time >= r.time && cl.time - r.time <= since && glm::distance(r.at, at) < within)
        {
            return true;
        }
    }
    return false;
}

// A mark of `what` laid at `where` (normal `normal`): carved, unless it is off (vr_decal_carve 0: Quake VR's flat
// marks, their sizes as before carving).
bool impactMark(Impact what, const glm::vec3& where, const glm::vec3& normal)
{
    const ImpactShape s       = impactShape(what);
    const bool        carving = vr_decal_carve.value != 0.f;
    if ((what == Impact::Pellet || what == Impact::Blow) && meleeMarkNear(where, 10.f, 0.25))
    {
        return false; // a melee blow's own mark is there (meleeEvent)
    }
    if (!carving)
    {
        const float size = s.kind == Scorch       ? random(44.f, 60.f)
                           : what == Impact::Blow ? random(6.f, 8.f)
                                                  : random(5.5f, 7.5f);
        return add(s.kind, where, normal, size, {}, glm::vec4{0.f}, what == Impact::Blast);
    }
    const float grows = s.damage ? za::clamp(za::sqrt(za::max(s.damage->value, 0.f) / s.shipped), 0.6f, 1.8f) : 1.f;
    const float wide  = za::clamp(vr_decal_carve_size.value, 0.5f, 2.f);
    const float size  = (s.size + random(-s.jitter, s.jitter)) * grows * wide;
    return add(s.kind,
               where,
               normal,
               size,
               {},
               glm::vec4{s.depth * grows, s.radius, s.rim, s.core + 2.f * s.shape},
               what == Impact::Blast);
}

// Where `what` at `org` (going along `dir`, may be zero) marks the world: a hit's on the surface nearest it, a blast's
// below it (else nearest).
void impactAt(Impact what, const glm::vec3& org, const glm::vec3& dir)
{
    glm::vec3       where, normal;
    const glm::vec3 back = glm::dot(dir, dir) > 1e-4f ? -glm::normalize(dir) : glm::vec3{0.f};
    if (what == Impact::Blast ? nearest(org, 64.f, glm::vec3{0, 0, -1}, where, normal)
                              : nearest(org, 6.f, back, where, normal))
    {
        (void)impactMark(what, where, normal);
    }
}

// ---- Melee marks (vr_decal_melee) ---------------------------------------------------------------

// What a melee blow on the world leaves (the QC's VR_Melee_WallMark; a prop's hard hit, sendMeleeMark).
enum class MeleeMark
{
    Blunt, // a round dent: the crowbar, a gun, a pommel, Mjolnir, a club, a fist holding a prop, a thrown prop
    Slash, // a long groove along the swing: a sword's blade, the chainsaw's bar
    Stab,  // a short one: a blade's point driven in
    Chop   // a shorter, wider and deeper one: an axe's head
};

// A melee blow's mark at `where` on the surface of normal `normal`: a dent, or a blade's groove along `line` (on the
// surface; none or straight in: any way), both bigger and deeper with the blow's `damage` (as its square root, 1 at 20).
bool meleeMark(MeleeMark kind, const glm::vec3& where, const glm::vec3& normal, const glm::vec3& line, float damage)
{
    const float grows = za::clamp(za::sqrt(za::max(damage, 1.f) / 20.f), 0.6f, 1.8f);
    MarkOptions o;
    if (kind == MeleeMark::Blunt)
    {
        // Shallow and round (a pellet's pit is 0.9 deep, 6.5 wide): its radius 0.48 of the mark's half size.
        const float size  = (12.f + random(-1.f, 1.f)) * grows * za::clamp(vr_decal_melee_blunt_size.value, 0.5f, 2.f);
        const float depth = 0.6f * grows * za::clamp(vr_decal_melee_blunt_depth.value, 0.f, 4.f);
        return add(Scuff, where, normal, size, o, glm::vec4{depth, 0.48f, 0.25f, 2.f * 3.f});
    }
    // The groove 0.6 of the mark's width across and of its length along, its length over its width the mark's aspect.
    const float width  = (kind == MeleeMark::Chop ? 5.f : 3.6f) * za::sqrt(grows) *
                         za::clamp(vr_decal_melee_slash_width.value, 0.5f, 2.f);
    const float length = (kind == MeleeMark::Stab   ? 7.f
                          : kind == MeleeMark::Chop ? 15.f
                                                    : 26.f) *
                         grows * za::clamp(vr_decal_melee_slash_length.value, 0.5f, 2.f) * random(0.85f, 1.15f);
    const float depth  = (kind == MeleeMark::Chop   ? 1.1f
                          : kind == MeleeMark::Stab ? 1.f
                                                    : 0.8f) *
                         grows * za::clamp(vr_decal_melee_slash_depth.value, 0.f, 4.f);
    o.along            = line;
    o.aspect           = za::max(1.f, length / width);
    return add(Scuff, where, normal, width, o, glm::vec4{depth, 0.6f, 0.2f, 2.f * 4.f});
}

// A nail's hit at `pos` from Dissolution of Eternity's lava nailguns: a lava nail (progs/lspike.mdl) seen near it in
// the last updates (the nail goes in the message that brings its hit).
[[nodiscard]] bool lavaNailNear(const glm::vec3& pos)
{
    for (int i = 1; i < cl.num_entities; i++)
    {
        const entity_t& e = cl_entities[i];
        if (e.model && e.msgtime >= cl.mtime[1] - 0.001 && !q_strcasecmp(e.model->name, "progs/lspike.mdl") &&
            glm::distance(geom::vec(e.origin), pos) < 160.f)
        {
            return true;
        }
    }
    return false;
}

// ---- Gibs' blood (VR_GibTrail) ----------------------------------------------------------------

// What a gib (or head) has done so far, by entity number.
struct Gib
{
    const qmodel_t* model = nullptr;
    double          seen  = 0.0;         // cl.time it was last drawn,
    glm::vec3       origin{0.f};         // and where
    double          msgTime = 0.0;       // the server message `velocity` is from
    glm::vec3       velocity{0.f};       // between its last two positions from the server
    bool            moving      = false; // `velocity` is known
    float           sinceTrail  = 0.f;   // units travelled since the last trail particles,
    float           sinceDrop   = 0.f;   // and since the last drop on the floor
    int             dropsLeft   = 0;     // a gib bleeds dry
    double          splatTime   = 0.0;   // its last splat
    double          stillSince  = 0.0;   // cl.time it stopped moving (0: moving)
    bool            restChecked = false; // looked under it since it stopped,
    bool            hanging     = false; // nothing under it (stuck to a ceiling or a wall, or held): it drips
    int             pools       = 0;     // pools left under it at rest (vr_gore)
};

ankerl::unordered_dense::map<int, Gib> gibs;
int                                    gibsPrunedFrame = 0;

// A ragdoll's limbs flung (limbTrail), by entity and limb: where each end was last drawn.
struct Limb
{
    glm::vec3 at{0.f};
    double    seen       = 0.0;
    float     sinceTrail = 0.f, sinceDrop = 0.f;
    int       dropsLeft = 0;
};
ankerl::unordered_dense::map<int, Limb> limbs;
int                                     limbsPrunedFrame = 0;
int limbsBled   = 0; // frames a ragdoll's limb bled a trail (limbTrail), since the engine started (vr_decal_count)
int limbsSpared = 0; // ... and frames one was flung as fast without bleeding: an unwounded live one's (vr_decal_count)
constexpr int   limbDrops      = 6;     // drops a limb leaves in all
constexpr float limbBleedSpeed = 150.f; // units/s: a limb flung faster than this bleeds a trail

// Hipnotic's bullet holes turned into chips (VR_BulletHoleSprite), by entity number: where they were.
ankerl::unordered_dense::map<int, glm::vec3> holes;
int                                          holesPrunedFrame = 0;

constexpr int   gibDrops        = 64;    // drops a gib leaves in all
constexpr float gibTrailSpacing = 5.f;   // units between trail particles (vr_gib_blood_trail 1)
constexpr float gibDropSpacing  = 20.f;  // and between drops
constexpr float gibSplatSpeed   = 150.f; // units/s it must go at, and its velocity turn, to splat

// Calls `f` every `spacing` units along `from` -> `to` (at most `max` times), `since` carrying the
// distance travelled since the last one over from call to call.
template <typename F>
void along(const glm::vec3& from, const glm::vec3& to, float spacing, float& since, int max, F&& f)
{
    const glm::vec3 d   = to - from;
    const float     len = glm::length(d);
    float           at  = za::max(0.f, spacing - since); // how far along the next one is
    int             n   = 0;
    while (at <= len && n < max)
    {
        f(from + d * (len > 0.f ? at / len : 0.f));
        at += spacing;
        n++;
    }
    since = n == max ? 0.f : len - (at - spacing);
}

// A drop on the floor under a gib at `org` (its blood falls straight down). `share`: the gib's size beside a usual
// one's (bloodflow::pieceShare: a brain chunk's drops are small).
void drip(const glm::vec3& org, float share = 1.f)
{
    const glm::vec3 o = org + glm::vec3{random(-2.f, 2.f), random(-2.f, 2.f), 0.f} * share;
    glm::vec3       where, normal;
    float           f;
    if (hitWorld(o, o - glm::vec3{0, 0, 128}, where, normal, f) && normal.z > 0.6f)
    {
        // Low over the floor (sliding, rolling, carried low) a smear; from higher, smaller drops. As
        // big as Quake's gibs call for (a gib is 10-30 units across).
        MarkOptions o;
        o.grow     = 0.14f;
        o.growFrom = 0.10f;
        add(BloodDrop, where, normal, (f * 128.f < 16.f ? random(12.f, 20.f) : random(8.f, 15.f)) * share, o);
    }
}

// A gib struck the world between `from` and `to` (its last two positions from the server), going
// at `oldVelocity`, turned by `change` (beyond gravity's): a splat where it hit (times `scale`), a spurt of blood.
void splat(const glm::vec3& from, const glm::vec3& to, const glm::vec3& oldVelocity, const glm::vec3& change, float scale)
{
    const float strength = glm::length(change);
    const float reach    = glm::distance(from, to) + 16.f; // a gib's box is about this big
    glm::vec3   where, normal;
    float       f;
    // The surface pushed it back along its normal, so it lies the other way (else ahead of it).
    if (!hitWorld(from, from - change / strength * reach, where, normal, f) &&
        !hitWorld(from, from + glm::normalize(oldVelocity) * reach, where, normal, f))
    {
        return;
    }
    // With the gore (vr_gore), a big splat, runs down a wall, drips from a ceiling.
    if (!gore::gibImpact(where, normal, strength, oldVelocity, scale))
    {
        MarkOptions o;
        o.grow     = 0.15f;
        o.growFrom = 0.10f;
        add(Blood, where, normal, za::clamp(16.f + strength * 0.03f, 16.f, 40.f) * scale, o);
    }

    // Quake VR's blood (Quake's own with vr_particles 0).
    vec3_t org, dir;
    for (int i = 0; i < 3; i++)
    {
        org[i] = where[i] + normal[i] * 2.f;
        dir[i] = normal[i] * 2.f;
    }
    R_RunParticleEffect(org, dir, 73, strength > 500.f ? 24 : 12);
}

} // namespace

void drop(const glm::vec3& org, float size)
{
    glm::vec3 where, normal;
    float     f;
    if (vr_decals.value && cl.worldmodel &&
        hitWorld(org + glm::vec3{0, 0, 2}, org - glm::vec3{0, 0, 16}, where, normal, f) && normal.z > 0.6f)
    {
        MarkOptions o;
        o.grow     = 0.12f;
        o.growFrom = 0.10f;
        add(BloodDrop, where, normal, size, o);
    }
}

bool sheenShown()
{
    return vr_gore_sheen.value > 0.f && vr_decals.value != 0.f && (bloodLive || permdecals::anyBlood());
}

bool place(Mark mark, const glm::vec3& where, const glm::vec3& normal, float size, const MarkOptions& o)
{
    constexpr DecalsKind kinds[] = {Blood, BloodDrop, Splatter, Streak, Pool, Splotch, Footprint, Handprint, Smear, Flow};
    const bool placed = vr_decals.value && cl.worldmodel && add(kinds[static_cast<int>(mark)], where, normal, size, o);
    if (placed && mark == Mark::Pool)
    {
        goresound::notePool(where, normal, size); // (wet underfoot: vr_goresound.cpp)
    }
    return placed;
}

int variants(Mark mark)
{
    constexpr DecalsKind kinds[] = {Blood, BloodDrop, Splatter, Streak, Pool, Splotch, Footprint, Handprint, Smear, Flow};
    return cellCount[kinds[static_cast<int>(mark)]];
}

bool trace(const glm::vec3& from, const glm::vec3& to, glm::vec3& where, glm::vec3& normal, float& fraction)
{
    return hitWorld(from, to, where, normal, fraction);
}

// ---- The drill's pit ------------------------------------------------------------------------------
// A carved mark that grows and turns while a drill holds its bit on a spot (vr_drillfx.cpp). Its record alone changes
// from frame to frame: the grid lists it once, at its full size.

[[nodiscard]] Decal* pitOf(const int key)
{
    for (za::SizeT k = decals.size(); k-- > 0;)
    {
        if (decals[k].pit == key + 1)
        {
            return &decals[k];
        }
    }
    return nullptr;
}

bool drillPit(const int        key,
              const glm::vec3& where,
              const glm::vec3& normal,
              const float      size,
              const float      depth,
              const float      progress,
              const float      spin)
{
    if (!vr_decals.value || !vr_decal_carve.value || !cl.worldmodel || size <= 0.f || depth <= 0.f)
    {
        drillPitEnd(key, false);
        return false;
    }
    Decal* d = pitOf(key);
    if (d && glm::distance(d->centre, where) > 0.5f)
    {
        drillPitEnd(key, false); // (another spot: the old one stays as it was left)
        d = nullptr;
    }
    if (!d)
    {
        // A steep-walled pit (a nail's hole's shape) over the middle 0.8 of the mark, a burr round it, its middle dark;
        // the mark itself a scuff: the surface crushed darker, its dust lighter round it.
        const long long before = pushedEver;
        if (!add(Scuff, where, normal, size, {}, glm::vec4{depth, 0.8f, 0.3f, 0.45f + 2.f * 1.f}) || pushedEver == before)
        {
            return false; // (no face of the world's there, or laid on a door: none)
        }
        d      = &decals.back();
        d->pit = key + 1;
        pitsLaid++;
    }
    d->pitScale = za::clamp(progress, 0.05f, 1.f);
    d->pitDeep  = za::clamp(progress, 0.05f, 1.f);
    d->pitSpin  = spin;
    pitsDirty   = true;
    return true;
}

void syncWorldDecal(za::SizeT k);

void drillPitEnd(const int key, const bool gone)
{
    for (za::SizeT k = decals.size(); k-- > 0;)
    {
        Decal& d = decals[k];
        if (d.pit != key + 1)
        {
            continue;
        }
        if (gone)
        {
            decals.eraseAt(k);
            worldDirty = true;
            return;
        }
        // Its size for good, as it was drawn: the grid's listing (at its full size) still holds it.
        const float     c = za::cos(d.pitSpin), s = za::sin(d.pitSpin);
        const glm::vec3 u = d.u, v = d.v;
        d.u = (u * c + v * s) * d.pitScale;
        d.v = (v * c - u * s) * d.pitScale;
        d.carve.x *= d.pitDeep;
        d.carve.y *= d.pitScale;
        d.pit      = 0;
        d.pitScale = d.pitDeep = 1.f;
        d.pitSpin              = 0.f;
        syncWorldDecal(k);
        return;
    }
}

int drillPits()
{
    int n = 0;
    for (za::SizeT k = 0; k < decals.size(); k++)
    {
        n += decals[k].pit != 0 ? 1 : 0;
    }
    return n;
}

long long drillPitsLaid()
{
    return pitsLaid;
}

bool carveTestSpot(glm::vec3& centre, glm::vec3& normal)
{
    centre = carveTestCentre;
    normal = carveTestNormal;
    return glm::dot(carveTestNormal, carveTestNormal) > 0.f;
}

bool drillPitNow(const int key, float& radius, float& depth, float& spin)
{
    const Decal* d = pitOf(key);
    if (!d)
    {
        return false;
    }
    radius = d->carve.y * d->pitScale;
    depth  = d->carve.x * d->pitDeep;
    spin   = d->pitSpin;
    return true;
}

// Where the original map is solid in a box: the part of its BSP that crosses the box, copied together without the splits
// that don't matter there. An outline asks thousands of times; from the map's root each is twenty nodes all over memory.
class SolidNear
{
public:
    static constexpr za::I32 open = -1, full = -2;

    SolidNear(qmodel_s* map, const glm::vec3& from, const glm::vec3& to) : world{map}, lo{from}, hi{to}
    {
        decalsScratch.solidNodes.clear();
        for (int a = 0; a < 3; ++a)
        {
            boxLo[a] = lo[a] - 1.f;
            boxHi[a] = hi[a] + 1.f;
        }
        root = take(map->nodes);
    }

    [[nodiscard]] bool operator()(glm::vec3 p) const
    {
        if (glm::any(glm::lessThan(p, lo)) || glm::any(glm::greaterThan(p, hi)))
            return Mod_PointInLeaf(&p.x, world)->contents == CONTENTS_SOLID;
        za::I32 at = root;
        while (at >= 0)
        {
            const SolidNode& n = decalsScratch.solidNodes[static_cast<za::SizeT>(at)];
            at                 = n.child[p.x * n.normal.x + p.y * n.normal.y + p.z * n.normal.z - n.dist > 0.f ? 0 : 1];
        }
        return at == full;
    }

private:
    qmodel_s* world;
    glm::vec3 lo, hi;
    float     boxLo[3], boxHi[3];
    za::I32   root;

    za::I32 take(mnode_t* node)
    {
        while (node->contents >= 0)
        {
            const int side = BoxOnPlaneSide(boxLo, boxHi, node->plane);
            if (side == 3)
                break;
            node = node->children[side == 1 ? 0 : 1];
        }
        if (node->contents < 0)
            return node->contents == CONTENTS_SOLID ? full : open;
        auto&           nodes = decalsScratch.solidNodes;
        const za::SizeT at    = nodes.size();
        const mplane_t& plane = *node->plane;
        nodes.pushBack({{plane.normal[0], plane.normal[1], plane.normal[2]}, plane.dist, {open, open}});
        const za::I32 front = take(node->children[0]), back = take(node->children[1]);
        if (front == back && front < 0) // (the same on both sides: no split; what was copied below it is gone too)
        {
            nodes.popBack();
            return front;
        }
        nodes[at].child[0] = front;
        nodes[at].child[1] = back;
        return static_cast<za::I32>(at);
    }
};

// A plane's edges sorted by the way they face: an edge has those that face it among few, not among all of them.
struct RimWays
{
    static constexpr int ways = 64; // 3.6 degrees each at least (two edges face each other within 2.6)
    const RimPlane&      plane;
    za::U32              first[ways + 1]{};

    explicit RimWays(const RimPlane& p) : plane{p}
    {
        auto& way   = decalsScratch.edgeWay;
        auto& order = decalsScratch.edgeOrder;
        way.resize(p.edges.size());
        order.resize(p.edges.size());
        const glm::vec3 x = p.edges[0].side, y = glm::cross(p.normal, x);
        for (za::SizeT i = 0; i < p.edges.size(); ++i)
        {
            // (round a square, not a circle: 0 to 4)
            const float s = glm::dot(p.edges[i].side, y), c = glm::dot(p.edges[i].side, x);
            const float part = s / (za::fabs(s) + za::fabs(c)),
                        turn = c < 0.f   ? 2.f - part
                               : s < 0.f ? 4.f + part
                                         : part;
            way[i]           = static_cast<za::U32>(turn * (ways / 4.f)) % ways;
            ++first[way[i] + 1];
        }
        for (int k = 0; k < ways; ++k)
            first[k + 1] += first[k];
        za::U32 next[ways];
        for (int k = 0; k < ways; ++k)
            next[k] = first[k];
        for (za::SizeT i = 0; i < p.edges.size(); ++i)
            order[next[way[i]]++] = static_cast<za::U32>(i);
    }

    // The edges on edge i's line that face it, in the order the faces came.
    void facing(za::SizeT i, za::SmallVector<za::U32, 16>& out) const
    {
        out.clear();
        const RimEdge& e    = plane.edges[i];
        const int      back = static_cast<int>(decalsScratch.edgeWay[i]) + ways / 2;
        for (int k = back - 1; k <= back + 1; ++k)
            for (za::U32 j = first[k % ways]; j < first[k % ways + 1]; ++j)
            {
                const za::U32  at = decalsScratch.edgeOrder[j];
                const RimEdge& o  = plane.edges[at];
                if (glm::abs(glm::dot(o.a - e.a, e.side)) <= 0.08f && glm::dot(e.side, o.side) <= -0.999f &&
                    glm::abs(glm::dot(o.a - e.a, plane.normal)) <= 0.08f)
                    out.pushBack(at);
            }
        za::insertionSort(out.begin(), out.end());
    }
};

// Whether old strip `d` still says what the runs found now say of its part from lo to hi (along its length, from its
// middle): that part is an edge as before, no more and no less. Those runs are then marked as laid.
[[nodiscard]] bool rimStillThere(za::Vector<RimRun>& runs, const Decal& d, const glm::vec3& u, float lo, float hi, float width)
{
    constexpr float same = 0.02f;
    if (hi - lo <= 0.1f) // (too short for an edge of its own)
        return true;
    if (glm::abs(d.carve.y - width) > 1e-3f)
        return false;
    const glm::vec3 side = d.v / d.carve.y;
    float           held = 0.f;
    for (int pass = 0; pass < 2; ++pass)
    {
        for (RimRun& r : runs)
        {
            const glm::vec3 to = r.centre - d.centre;
            if (r.laid || glm::abs(glm::dot(to, side)) > same || glm::abs(glm::dot(to, d.normal)) > same ||
                glm::dot(r.side, side) < 0.9999f || glm::dot(r.u, u) < 0.9999f)
                continue;
            const float middle = glm::dot(to, u);
            if (middle + r.half <= lo + same || middle - r.half >= hi - same)
                continue;
            if (middle - r.half < lo - same || middle + r.half > hi + same)
                return false; // (longer than it was)
            if (pass == 1)
                r.laid = true;
            else
                held += 2.f * r.half;
        }
        if (held < hi - lo - 2.f * same)
            return false;
    }
    return true;
}

// An outline's work is counted in units of about a third of a microsecond, not timed: the same on every machine.
constexpr int rimWork   = 480; // a frame's share (a common hole's outline is done in its first frame)
constexpr int rimStrips = 32;  // and the strips laid in a frame (each is baked in it too)

// A hole's faces and their edges in reach, by plane. Returns the work done.
int rimFind(RimJob& job)
{
    const auto&                  at     = job.at;
    auto&                        planes = job.planes;
    const float                  reach  = job.reach();
    const auto                   extent = glm::vec3{reach};
    const SolidNear              solid{job.world, at - extent, at + extent};
    int                          seen = 0;
    za::SmallVector<RimEdge, 16> near;
    brushes::facesIn(at - extent,
                     at + extent,
                     [&](za::Span<const glm::vec3> face, const glm::vec3& n, int)
    {
        ++seen;
        if (face.size() < 3 || glm::abs(glm::dot(face[0] - at, n)) > reach)
            return;
        glm::vec3 centre{};
        for (const auto& p : face)
            centre += p;
        centre /= static_cast<float>(face.size());
        // A cut face lies inside the original BSP. Only its exposed neighbour
        // carries a rim. Most faces here are cut ones.
        if (solid(centre + n * 0.06f) || !solid(centre - n * 0.06f))
            return;
        near.clear();
        auto a = face[face.size() - 1];
        for (const auto& b : face)
        {
            const float length = glm::length(b - a);
            if (length > 0.1f)
            {
                const auto  u     = (b - a) / length;
                const float along = glm::dot(at - a, u);
                const auto  off   = a + along * u - at;
                const float rr    = reach * reach - glm::dot(off, off);
                if (rr > 0.f)
                {
                    const float half = glm::sqrt(rr);
                    const float lo = za::max(0.f, along - half), hi = za::min(length, along + half);
                    if (hi - lo > 0.1f)
                    {
                        auto side = glm::cross(n, u);
                        if (glm::dot(centre - a, side) < 0.f)
                            side = -side;
                        near.pushBack({a + u * lo, a + u * hi, side});
                    }
                }
            }
            a = b;
        }
        // Group coplanar faces regardless of material or brush.
        if (near.empty())
            return;
        za::SizeT index = 0;
        while (index < planes.size() && (glm::dot(planes[index].normal, n) < 0.99999f ||
                                         glm::abs(glm::dot(face[0], planes[index].normal) - planes[index].dist) > 0.06f))
            ++index;
        if (index == planes.size())
            planes.pushBack(RimPlane{n, glm::dot(face[0], n), {}});
        for (const auto& edge : near)
            planes[index].edges.pushBack(edge);
    });
    return seen / 4;
}

// The parts of the edges where the wall ends. The front polygons of a cut can meet at T junctions. Subtract the
// overlapping parts of opposing edges before laying strips, so no internal seam becomes a crack.
int rimPair(RimJob& job)
{
    auto&           planes = job.planes;
    auto&           runs   = job.runs;
    const auto      extent = glm::vec3{job.reach()};
    const SolidNear solid{job.world, job.at - extent, job.at + extent};
    za::SizeT       count = 0;
    for (za::SizeT k = 0; k < planes.size(); ++k)
    {
        const auto&                   edges = planes[k].edges;
        const RimWays                 ways{planes[k]};
        za::SmallVector<glm::vec2, 8> parts;
        za::SmallVector<za::U32, 16>  facing;
        for (za::SizeT i = 0; i < edges.size(); ++i)
        {
            const auto& edge = edges[i];
            const auto  u    = glm::normalize(edge.b - edge.a);
            parts.clear();
            parts.pushBack({0.f, glm::length(edge.b - edge.a)});
            ways.facing(i, facing);
            for (const za::U32 other : facing)
            {
                const float a = glm::dot(edges[other].a - edge.a, u), b = glm::dot(edges[other].b - edge.a, u);
                const float lo = za::min(a, b), hi = za::max(a, b);
                for (za::SizeT j = parts.size(); j-- > 0;)
                {
                    const auto r = parts[j];
                    if (lo >= r.y || hi <= r.x)
                        continue;
                    if (lo > r.x)
                    {
                        parts[j].y = lo;
                        if (hi < r.y)
                            parts.pushBack({hi, r.y});
                    }
                    else if (hi < r.y)
                    {
                        parts[j].x = hi;
                    }
                    else
                    {
                        parts[j] = parts.back();
                        parts.popBack();
                    }
                }
            }
            for (const auto& r : parts)
                runs.pushBack(
                    {edge.a + u * ((r.x + r.y) * 0.5f), u, edge.side, (r.y - r.x) * 0.5f, static_cast<za::U32>(k)});
        }
    }
    for (const auto& plane : planes)
        count += plane.edges.size();
    // Reject the original outside of the wall.
    for (auto& r : runs)
        if (r.half < 0.11f || !solid(r.centre - r.side * 0.65f - planes[r.plane].normal * 0.04f))
            r.is = RimRun::Is::None;
    return static_cast<int>(count) / 3;
}

// Whether the wall is open beside a run: not at a seam against unpromoted world. Probe just beneath the skin. A deeper
// trace runs into the sloping floor of the very first pellet chip and rejects its rim.
int rimTry(RimRun& r, const glm::vec3& normal)
{
    if (r.is != RimRun::Is::Unknown)
        return 0;
    r.is              = RimRun::Is::None;
    const auto open   = r.centre - r.side * 0.65f;
    const auto inside = open - normal * 0.04f;
    // (A point still in the wall or in a piece of it ends the trace: most runs here, for a fraction of its cost.)
    if (worldtrace::clientContents(inside) == CONTENTS_SOLID)
        return 1;
    const auto tr = worldtrace::move(open + normal * 0.15f, {}, {}, inside, MOVE_NOMONSTERS);
    if (tr && !tr->startsolid && tr->fraction >= 1.f)
        r.is = RimRun::Is::Edge;
    return 6;
}

// The strips of before in the area looked at anew. One whose edge is as it was stays: nothing of it is laid,
// found or baked again. Of any other, the ends outside the area: a second shot beside the first may clip just one
// end of the first's edge. `look`: only the runs marked that are laid already.
void rimReplace(RimJob& job, bool look)
{
    const auto&               at    = job.at;
    auto&                     runs  = job.runs;
    const float               reach = job.reach(), width = job.width();
    za::SmallVector<Decal, 8> tails;
    auto&                     gone = decalsScratch.gone;
    gone.assign(decals.size(), za::U8{0});
    for (auto& r : runs)
        r.laid = false;
    bool any = false;
    for (za::SizeT i = decals.size(); i-- > 0;)
    {
        const auto& d = decals[i];
        if (d.carve.w != rimShape)
            continue;
        const auto  u     = glm::normalize(d.u);
        const float along = glm::dot(at - d.centre, u), half = d.carve.z;
        const auto  delta = d.centre + along * u - at;
        const float rr    = reach * reach - glm::dot(delta, delta);
        if (rr <= 0.f)
            continue;
        const float cut = glm::sqrt(rr);
        if (along - cut >= half || along + cut <= -half ||
            rimStillThere(runs, d, u, za::max(-half, along - cut), za::min(half, along + cut), width) || look)
            continue;
        const auto keep = [&](float lo, float hi)
        {
            const float length = (hi - lo) * 0.5f;
            if (length < 0.11f)
                return;
            Decal tail{d.centre + u * ((lo + hi) * 0.5f), u * (length + d.carve.y), d.v, d.cell, job.now};
            tail.normal    = d.normal;
            tail.depth     = d.depth;
            tail.carve     = d.carve;
            tail.carve.z   = length;
            tail.permTried = true;
            tails.pushBack(ZA_MOVE(tail));
        };
        keep(-half, along - cut);
        keep(along + cut, half);
        for (auto& r : runs)
            r.soon = r.soon || (glm::dot(job.planes[r.plane].normal, d.normal) > 0.999f &&
                                glm::distance(r.centre, d.centre) < r.half + half + width);
        gone[i] = 1;
        any     = true;
    }
    if (any)
    {
        decals.eraseIf([&](za::SizeT i) { return gone[i] != 0; });
        worldDirty = true;
    }
    for (auto& tail : tails)
        pushDecal(ZA_MOVE(tail), static_cast<int>(vr_decal_max.value));
}

void rimLay(const RimJob& job, const RimRun& r)
{
    const float width = job.width();
    Decal       d{r.centre, r.u * (r.half + width), r.side * width, firstCell[Scuff], job.now};
    d.normal    = job.planes[r.plane].normal;
    d.depth     = 0.45f;
    d.carve     = {width * 0.98f, width, r.half, rimShape};
    d.permTried = true; // The flat atlas has no representation for the relief.
    pushDecal(ZA_MOVE(d), static_cast<int>(vr_decal_max.value));
}

void rimReport(const RimJob& job)
{
    for (za::SizeT k = 0; k < job.planes.size(); ++k)
    {
        int laid = 0;
        for (const RimRun& r : job.runs)
            laid += r.plane == k && r.is == RimRun::Is::Edge && !r.laid;
        const auto& plane = job.planes[k];
        if (laid)
            Con_DPrintf("breach rim: %d strips from %d edges at %.1f %.1f %.1f radius %.1f plane %.2f %.2f %.2f\n",
                        laid,
                        static_cast<int>(plane.edges.size()),
                        job.at.x,
                        job.at.y,
                        job.at.z,
                        job.radius,
                        plane.normal.x,
                        plane.normal.y,
                        plane.normal.z);
    }
}

// One step of an outline. False: it is done.
bool rimStep(RimJob& job, int& work, int& strips)
{
    using Step = RimJob::Step;
    switch (job.step)
    {
        case Step::Find:
            work -= rimFind(job);
            job.step = Step::Pair;
            return true;
        case Step::Pair:
            work -= rimPair(job);
            rimReplace(job, true); // (what is there already needn't be tried)
            job.step = Step::Try;
            return true;
        case Step::Try:
            for (; job.tried < job.runs.size() && work > 0; ++job.tried)
                if (RimRun& r = job.runs[job.tried]; !r.laid)
                    work -= rimTry(r, job.planes[r.plane].normal);
            if (job.tried == job.runs.size())
                job.step = Step::Lay;
            return true;
        case Step::Lay: // the old strips go as the new ones come, those in their places first
        {
            rimReplace(job, false);
            int count = 0;
            for (RimRun& r : job.runs)
            {
                if (!r.laid) // (one whose strip went in the meantime)
                    work -= rimTry(r, job.planes[r.plane].normal);
                count += r.is == RimRun::Is::Edge && !r.laid;
            }
            rimReport(job);
            if (count > strips)
                for (RimRun& r : job.runs)
                    if (r.soon && r.is == RimRun::Is::Edge && !r.laid)
                    {
                        rimLay(job, r);
                        r.laid = true;
                        --strips;
                    }
            job.step = Step::LayRest;
            return true;
        }
        case Step::LayRest:
            for (; job.laid < job.runs.size(); ++job.laid)
            {
                const RimRun& r = job.runs[job.laid];
                if (r.is != RimRun::Is::Edge || r.laid)
                    continue;
                if (strips <= 0)
                    return true;
                rimLay(job, r);
                --strips;
            }
            return false;
    }
    return false;
}

// A short gouge straddles the cut. Only the surviving face shades its outer half.
void rimOutline(const glm::vec3& at, float radius, qmodel_s* world, double now)
{
    if (vr_decal_max.value >= 1.f && world)
        decalsScratch.rims.pushBack(RimJob{.at = at, .radius = radius, .world = world, .now = now});
}

// This frame's share of the outlines being made, the oldest first. A hole's strips come all at once or, for more than
// rimStrips, in the frames after: until then what was there stays.
void rimFrame()
{
    auto& rims = decalsScratch.rims;
    if (rims.empty())
        return;
    QVR_PROFILE("breach rim outline");
    int work = rimWork, strips = rimStrips;
    while (!rims.empty() && work > 0 && strips > 0)
        if (!rimStep(rims.front(), work, strips))
            rims.erase(rims.begin());
}

bool fracture(const glm::vec3& at, const glm::vec3& normal, float radius, bool glass, bool blast, double born)
{
    MarkOptions o;
    if (blast && !glass)
    {
        // The explosion mark can land on the unbroken wall or deep in the new
        // crater, depending on when the cut publishes. Replace that temporary
        // mark with one rim on the original plane. Leave other impacts alone.
        for (za::SizeT k = 0; k < decals.size() && k < 16; ++k)
        {
            const auto   i = decals.size() - 1 - k;
            const Decal& e = decals[i];
            if (!e.explosion || glm::abs(born - e.born) > 0.25 || glm::dot(normal, e.normal) < 0.35f)
                continue;
            const auto  delta = at - e.centre;
            const float depth = glm::dot(delta, normal);
            if (depth < -2.f || depth > radius * 1.3f || glm::length(delta - normal * depth) > 4.f)
                continue;
            o.along   = e.u;
            o.variant = e.cell - firstCell[Scorch];
            decals.eraseAt(i);
            worldDirty = true;
            break;
        }
    }
    o.bakeNow = true;
    return add(glass ? GlassWeb : Scorch, at, normal, za::min(224.f, radius * (glass ? 5.3f : 4.2f)), o, {}, true);
}

void chip(const glm::vec3& org)
{
    glm::vec3 where, normal;
    if (vr_decals.value && cl.worldmodel && nearest(org, 8.f, glm::vec3{0.f}, where, normal))
    {
        // Onto the surface straight under it (`nearest` looks along the axes only).
        glm::vec3 w, n;
        float     f;
        if (hitWorld(org + normal * 2.f, org - normal * 8.f, w, n, f))
        {
            where  = w;
            normal = n;
        }
        (void)impactMark(Impact::Pellet, where, normal);
    }
}

bool meleeEvent(const glm::vec3& org, const glm::vec3& dir, int preset, int count)
{
    if (preset != EventMeleeMark)
    {
        return false;
    }
    flatxhair::noteMeleeMark(org); // (vr_flat_xhair_probe: where the blow landed against the crosshair)
    if (!vr_decals.value || !vr_decal_melee.value || !vr_decal_carve.value || !cl.worldmodel)
    {
        return true; // (the blow's Quake effect leaves its pit, as before)
    }
    const int       kind   = za::clamp(count / 1000, 0, 3);
    const float     damage = static_cast<float>(count % 1000) * 0.25f;
    const glm::vec3 d      = glm::dot(dir, dir) > 1e-4f ? glm::normalize(dir) : glm::vec3{0.f};
    glm::vec3       where, normal;
    if (!nearest(org, 8.f, kind == 0 ? d : glm::vec3{0.f}, where, normal) || meleeMarkNear(where, 6.f, 0.15))
    {
        return true;
    }
    recentMelee[recentMeleeNext] = {where, cl.time};
    recentMeleeNext              = (recentMeleeNext + 1) % recentMeleeCount;
    (void)meleeMark(static_cast<MeleeMark>(kind), where, normal, kind == 0 ? glm::vec3{0.f} : d, damage);
    return true;
}

double nextScorch = 0.0; // fromEffect's flamethrower scorches: none before this (cl.time), a few a second at most
// fromEffect's Preset::AdFlameHit: where the last flameHitRing flames' scorches went (far away at first).
constexpr int flameHitRing  = 24;
constexpr int flameHitStack = 6;
glm::vec3 flameHits[flameHitRing]{glm::vec3{1e9f}, glm::vec3{1e9f}, glm::vec3{1e9f}, glm::vec3{1e9f}, glm::vec3{1e9f},
                                  glm::vec3{1e9f}, glm::vec3{1e9f}, glm::vec3{1e9f}, glm::vec3{1e9f}, glm::vec3{1e9f},
                                  glm::vec3{1e9f}, glm::vec3{1e9f}, glm::vec3{1e9f}, glm::vec3{1e9f}, glm::vec3{1e9f},
                                  glm::vec3{1e9f}, glm::vec3{1e9f}, glm::vec3{1e9f}, glm::vec3{1e9f}, glm::vec3{1e9f},
                                  glm::vec3{1e9f}, glm::vec3{1e9f}, glm::vec3{1e9f}, glm::vec3{1e9f}};
int       flameHitNext = 0;

// The live scorches among the newest 64 marks within `radius` of `where`, on a surface facing the same way
// (fromEffect's flamethrower scorches with the permanent layer off: a few a spot, darkening it, then no more).
[[nodiscard]] int liveScorchesAt(const glm::vec3& where, const glm::vec3& normal, float radius)
{
    int n = 0;
    for (za::SizeT k = 0; k < decals.size() && k < 64; k++)
    {
        const Decal& e = decals[decals.size() - 1 - k];
        if (e.cell >= firstCell[Scorch] && e.cell < firstCell[Scorch] + cellCount[Scorch] &&
            glm::dot(e.normal, normal) > 0.9f && glm::distance(e.centre, where) < radius)
        {
            n++;
        }
    }
    return n;
}

// Lightning striking a surface: a lasting burn, as the flamethrowers' (a ragged patch baked at once:
// archive/ROUND24.md, "Lightning burn marks"). A bolt held on a spot marks vr_lightning_burn_stack times there and no
// more, one every vr_lightning_burn_gap s at most, so a held beam doesn't fill the permanent layer. None in a liquid
// (under water), none on the sky.
double        nextBurn = 0.0;
constexpr int burnRing = 24;
glm::vec3     burnHits[burnRing]{glm::vec3{1e9f}, glm::vec3{1e9f}, glm::vec3{1e9f}, glm::vec3{1e9f}, glm::vec3{1e9f},
                                 glm::vec3{1e9f}, glm::vec3{1e9f}, glm::vec3{1e9f}, glm::vec3{1e9f}, glm::vec3{1e9f},
                                 glm::vec3{1e9f}, glm::vec3{1e9f}, glm::vec3{1e9f}, glm::vec3{1e9f}, glm::vec3{1e9f},
                                 glm::vec3{1e9f}, glm::vec3{1e9f}, glm::vec3{1e9f}, glm::vec3{1e9f}, glm::vec3{1e9f},
                                 glm::vec3{1e9f}, glm::vec3{1e9f}, glm::vec3{1e9f}, glm::vec3{1e9f}};
int           burnNext = 0;

[[nodiscard]] int worldContents(const glm::vec3& p)
{
    vec3_t          q{p.x, p.y, p.z};
    qmodel_t* const world = cl.worldmodel;
    return VR_LiquidContents(world, q, Mod_PointInLeaf(q, world)->contents); // (a teleporter: no liquid)
}

void lightningBurn(const glm::vec3& org, const glm::vec3& along)
{
    const float wide = vr_lightning_burn_size.value;
    if (wide <= 0.f || (cl.time < nextBurn && cl.time >= nextBurn - 1.0) || worldtrace::isLiquid(worldContents(org)))
    {
        return;
    }
    glm::vec3 where, normal;
    if (!nearest(org, 12.f, along, where, normal) || worldContents(where - normal * 2.f) == CONTENTS_SKY)
    {
        return;
    }
    const float size    = wide * random(0.8f, 1.25f);
    int         stacked = 0;
    for (const glm::vec3& p : burnHits)
    {
        stacked += glm::distance(p, where) < size * 0.4f ? 1 : 0;
    }
    if (stacked >= static_cast<int>(vr_lightning_burn_stack.value) ||
        (!permdecals::on() && liveScorchesAt(where, normal, size * 0.5f) >= 3))
    {
        return;
    }
    nextBurn           = cl.time + za::max(0.f, vr_lightning_burn_gap.value);
    burnHits[burnNext] = where;
    burnNext           = (burnNext + 1) % burnRing;
    const glm::vec3 t1 = glm::normalize(
        glm::cross(normal, glm::abs(normal.z) < 0.9f ? glm::vec3{0.f, 0.f, 1.f} : glm::vec3{1.f, 0.f, 0.f}));
    const glm::vec3 t2 = glm::cross(normal, t1);
    const float     a  = random(0.f, 6.2831853f);
    MarkOptions     o;
    o.bakeNow = true;
    o.along   = t1 * za::cos(a + 1.3f) + t2 * za::sin(a + 1.3f);
    o.aspect  = random(1.f, 1.6f);
    add(Scorch, where + (t1 * za::cos(a) + t2 * za::sin(a)) * (size * random(0.f, 0.3f)), normal, size, o);
}

void fromEffect(const glm::vec3& org, const glm::vec3& dir, particles::Preset preset, int count)
{
    using particles::Preset;
    if (!vr_decals.value || !cl.worldmodel)
    {
        return;
    }
    glm::vec3       where, normal;
    float           f;
    const glm::vec3 back = glm::dot(dir, dir) > 1e-4f ? -glm::normalize(dir) : glm::vec3{0.f};
    switch (preset)
    {
        case Preset::Blood: // a pool on the floor below, spatter on a wall near by
        {
            const float size = za::clamp(8.f + count * 0.4f, 8.f, 28.f);
            if (hitWorld(org, org - glm::vec3{0, 0, 160}, where, normal, f) && normal.z > 0.6f)
            {
                MarkOptions o;
                o.grow     = 0.16f;
                o.growFrom = 0.10f;
                add(Blood, where, normal, size * (0.8f + f * 0.6f), o); // the farther it falls, the wider it spreads
            }
            // (With the gore, its sprays mark the walls: vr_gore.cpp.)
            const float     a    = random(0.f, 6.2831853f);
            const glm::vec3 side = glm::dot(dir, dir) > 1e-4f ? glm::normalize(dir)
                                                              : glm::vec3{za::cos(a), za::sin(a), random(-0.3f, 0.2f)};
            if (gore::level() == 0 && hitWorld(org, org + glm::normalize(side) * 72.f, where, normal, f))
            {
                MarkOptions o;
                o.grow     = 0.16f;
                o.growFrom = 0.10f;
                add(Blood, where, normal, size * 0.7f, o);
            }
            break;
        }
        case Preset::BulletPuff: // a chip where it hit (the QC's: a melee blow, a stuck axe, the grapple)
        case Preset::Sparks:     // a melee blow on a wall
            impactAt(Impact::Blow, org, dir);
            break;
        case Preset::Explosion:
            impactAt(Impact::Blast, org, glm::vec3{0.f});
            break;
        case Preset::Lightning:
            lightningBurn(org, -back);
            break;
        case Preset::LavaSpike:
            if (nearest(org, 10.f, back, where, normal))
            {
                add(Scorch, where, normal, random(8.f, 14.f));
            }
            break;
        case Preset::AdFlame: // a flamethrower's flame licking a wall or floor: now and then a scorch (vr_adgun_fx_scorch)
        {
            // Cheap (archive/ROUND22.md, "Cheap scorch marks"): with the permanent layer, baked into it at once, never
            // live (MarkOptions::bakeNow: no live grid made again); without it, live, three a spot at most (darkened,
            // then none more there: the stream held on it makes the grid again only as it moves on).
            const float often = za::clamp(vr_adgun_fx_scorch.value, 0.f, 3.f);
            if (often > 0.f && (cl.time >= nextScorch || cl.time < nextScorch - 1.0) &&
                random(0.f, 1.f) < 0.12f * often && nearest(org, 12.f, -back, where, normal))
            {
                nextScorch = cl.time + 0.06 / often;
                if (permdecals::on() || liveScorchesAt(where, normal, 6.f) < 3)
                {
                    MarkOptions o;
                    o.bakeNow = true;
                    add(Scorch, where, normal, random(9.f, 15.f), o);
                }
            }
            break;
        }
        case Preset::AdFlameHit: // a flamethrower's flame spent on a wall, the floor or a brush: a scorch every time
        {
            // (The flames die on what they touch, so the stream's own scorches above, as they fly by close to a
            // surface, came only at a slant: archive/ROUND22.md, "Flamethrower scorches on every hit".) As big as the
            // flame's sprite; vr_adgun_fx_scorch under 1 the share of hits that mark, over it a little bigger. Baked at
            // once as above; with the layer off, three a spot at most. Each a little aside and drawn out (the stream's
            // spread: a ragged patch, not one disc stamped dark), and no more once a spot has flameHitStack of the last
            // flameHitRing (black already: held there, the stream marks again as it moves on).
            const float often = za::clamp(vr_adgun_fx_scorch.value, 0.f, 3.f);
            if (often > 0.f && (often >= 1.f || random(0.f, 1.f) < often) && nearest(org, 16.f, -back, where, normal))
            {
                const float size    = random(16.f, 26.f) * (0.85f + 0.15f * za::max(1.f, often));
                int         stacked = 0;
                for (const glm::vec3& p : flameHits)
                {
                    stacked += glm::distance(p, where) < size * 0.4f ? 1 : 0;
                }
                const glm::vec3 t1 = glm::normalize(
                    glm::cross(normal, glm::abs(normal.z) < 0.9f ? glm::vec3{0.f, 0.f, 1.f} : glm::vec3{1.f, 0.f, 0.f}));
                const glm::vec3 t2   = glm::cross(normal, t1);
                const float     a    = random(0.f, 6.2831853f);
                const glm::vec3 side = t1 * za::cos(a) + t2 * za::sin(a);
                if (stacked < flameHitStack && (permdecals::on() || liveScorchesAt(where, normal, size * 0.5f) < 3))
                {
                    flameHits[flameHitNext] = where;
                    flameHitNext            = (flameHitNext + 1) % flameHitRing;
                    MarkOptions o;
                    o.bakeNow = true;
                    o.along   = t1 * za::cos(a + 1.3f) + t2 * za::sin(a + 1.3f);
                    o.aspect  = random(1.f, 1.6f);
                    add(Scorch, where + side * (size * random(0.f, 0.3f)), normal, size, o);
                }
            }
            break;
        }
        default:
            break;
    }
}

// A decal's triangles as they are now (spreading, darkening, fading) into `out`.
void appendDecal(const EntityDecal& mark, double life, za::Vector<gfx::Vertex>& out)
{
    const Decal& d   = mark.d;
    const float  age = static_cast<float>(cl.time - d.born);
    if (age < 0.f)
    {
        return; // not there yet (blood flying to it)
    }
    constexpr float insetU = 0.5f / atlasWidth, insetV = 0.5f / atlasHeight;
    const float     a = za::clamp(static_cast<float>((life - age) / 5.0), 0.f, 1.f);
    // Spreading (a pool, a run down a wall; eased out: fast at first), and darkening as it does
    // (and dries).
    float s = 1.f;
    if (d.grow > 0.f)
    {
        const float t = 1.f - za::min(1.f, age / d.grow);
        s             = d.growFrom + (1.f - d.growFrom) * (1.f - t * t);
    }
    const float     dark = 1.f - d.darken * za::min(1.f, age / za::max(d.grow, 8.f));
    const glm::vec4 c{a * dark, a * dark, a * dark, a};
    const float     u0 = static_cast<float>(d.cell % cellsPerRow) / cellsPerRow + insetU;
    const float     v0 = static_cast<float>(d.cell / cellsPerRow) / cellRows + insetV;
    const glm::vec2 cellSpan{1.f / cellsPerRow - 2.f * insetU, 1.f / cellRows - 2.f * insetV};
    // Spreading: its triangles drawn in towards where it spreads from, along the surface (its
    // middle; a run's top, along u only).
    const glm::vec3 U = glm::normalize(d.u), V = glm::normalize(d.v);
    const glm::vec3 anchor = d.fromStart ? d.centre - d.u : d.centre;
    const float     scaleU = s, scaleV = d.fromStart ? 1.f : s;
    for (const Corner& k : mark.tris)
    {
        glm::vec3 p = k.pos;
        if (s < 1.f)
        {
            const glm::vec3 r  = p - anchor;
            const float     ru = glm::dot(r, U), rv = glm::dot(r, V);
            p = anchor + r - U * (ru * (1.f - scaleU)) - V * (rv * (1.f - scaleV));
        }
        out.pushBack({p, {u0 + k.uv.x * cellSpan.x, v0 + k.uv.y * cellSpan.y}, c});
    }
}

// The marks faded out (over their last five seconds) gone; vr_decal_life (5 at least).
double expire()
{
    const double life = za::max(5.f, vr_decal_life.value);
    // Perimeter strips share the FIFO cap but have no time limit. Compact
    // expired marks past them without changing the order of the survivors.
    za::SizeT end = 0;
    while (end < decals.size() && cl.time - decals[end].born > life)
        ++end;
    za::SizeT keep = end;
    while (end)
    {
        --end;
        const auto& d = decals[end];
        if (d.carve.w == rimShape)
        {
            if (--keep != end)
                za::genericSwap(decals[keep], decals[end]);
        }
        else
            bakeEarly(d);
    }
    while (keep > 0)
    {
        popOldest();
        --keep;
    }
    return life;
}

// ---- On the world's own surfaces -------------------------------------------------------------
// Drawn in the world's shader (shaders/world/decals.glsl), with or without retro textures (as meshes over it,
// vr_decals_world 0, until 2026-11-02; the brush entities' marks still are: drawEntityDecals).

// What the shader reads (Decal in shaders/world/decals.glsl): one a mark, in the ring's order.
struct WorldDecal
{
    glm::vec4 centre; // xyz, w its cell
    glm::vec4 u;      // a unit, w half its length
    glm::vec4 v;      // a unit, w half its width
    glm::vec4 n;      // its surface's normal, w its depth
    glm::vec4 time;   // when it shows (on worldClock's), grow, growFrom, darken (+2: from its start)
    glm::vec4 carve;  // Decal::carve
};
static_assert(sizeof(WorldDecal) == 96);
static_assert(cellsPerRow == 8 && cellRows == 5 && atlasWidth == 2048 && atlasHeight == 1280,
              "shaders/world/decals.glsl and the permanent layer's bake (vr_permdecals.cpp) have the atlas's layout");

// The grid they are found in (DecalGrid): cells hashed into buckets as the shader hashes them. A mark is listed in the
// buckets of the cells that reach its rectangle (at its full size, through the surface along its normal: where the shader
// can find a pixel in it), each once (its memberships: Decal::buckets).
// A pixel walks its cell's whole list, mostly to turn its marks down: the finest cells whose lists together stay short
// enough to be made and sent each frame of a fight (worldListedMax; a fight on the Quest, 100 marks: 2.3 ms of GPU for the
// walk in cells of 32 units, 1.1 in cells of 8). The grid's first word has the size: the buckets' mask + it << 24.
constexpr int     worldCells[]   = {8, 16, 32};
constexpr float   worldListedMax = 24576.f; // about 100 KB of lists
constexpr za::U32 worldMaskBits  = 0xffffffu;
// A bucket lists at most vr_decal_bucket_max marks (128 shipped; 255 at most: its header's length, 8 bits). Past that a
// mark is left out of every bucket it is in, not only the full one: newest first, a mark is listed only if each of its
// buckets has room. A pile of more marks than that on one cell loses its oldest whole, as the ring loses its oldest;
// never a cell-shaped hole in an older mark under newer ones (2026-10-11: the newest 64 of each bucket left square
// holes in the pools under a pile of gibs'). Each pixel of the world walks its bucket's whole list: a pile of 255 cost
// the frame rate where it was looked at (2026-10-12: vr_decal_bucket_max).
constexpr za::U32 worldBucketMarksMax = 255;
za::U32           worldBucketMarks    = worldBucketMarksMax; // the limit the last grid made was listed under

[[nodiscard]] za::U32 worldBucketLimit()
{
    return static_cast<za::U32>(
        za::clamp(static_cast<int>(vr_decal_bucket_max.value), 1, static_cast<int>(worldBucketMarksMax)));
}
// How far the parallax mapping can move a pixel along a surface (3 times its depth, vr_parallax_depth up to 4).
constexpr float worldReach = 12.f;

[[nodiscard]] za::U32 worldCellHash(int x, int y, int z)
{
    return (static_cast<za::U32>(x) * 73856093u) ^ (static_cast<za::U32>(y) * 19349663u) ^
           (static_cast<za::U32>(z) * 83492791u);
}

za::Vector<WorldDecal> worldDecals;
za::Vector<za::U32>    worldGrid;
// Reused scratch: stamp each bucket once per mark (its memberships kept in the mark: Decal::buckets).
za::Vector<za::U32> worldBucketStamp;
za::U32             worldStamp = 0;
// Reused scratch: whether each mark was listed in the last grid made (each of its buckets had room), by ring order.
za::Vector<za::U8> worldMarkListed;
za::U32            worldLeftOut = 0; // marks left out of the last grid made (a bucket of theirs full)
gfx::StorageBuffer worldDecalBuffer, worldGridBuffer;
double             worldClock  = 0.0; // cl.time the marks' times count from (the floats near 0)
long long          worldBuilds = 0;
int worldFrame = -1; // the host frame of the last view that drew the marks on the world (VR_DecalsFrame: its first view makes the grid)

// questopt5-15: the world's faces a live mark can reach, for the world's vertex shader (QVR_WORLD_VS_DECALREACH: a bit
// a vertex of the brush models' buffer, gl_VertexID's): elsewhere the shader's walk over the marks (DecalsAt, CarveAt)
// is skipped, a fixed cost on every pixel of the world once any mark is live (ad_magna's 6.7 ms of 19.5 on the Quest,
// questopt5-14).
za::Vector<za::U32> worldReachBase; // seat-shared: the world's grid's (every view's). This map's: 1 but on the world model's own faces' vertices
struct ReachBits
{
    za::Vector<za::U32> vertices; // the base, and the faces a listed mark reaches (the shader's)
    za::Vector<za::U32> surfaces; // those faces, a bit a surface of the map (VR_WorldMarkedSurfaces)
    za::Vector<za::U32> carved;   // faces that could meet a promoted box (VR_WorldCarvedSurfaces)
    unsigned            carveVersion{};
};
ReachBits           worldReachBits;       // seat-shared: the last grid's
za::Vector<za::U32> worldReachStamp;      // seat-shared: each world surface: the build that found a mark reaching it
za::U32             worldReachGen    = 0; // seat-shared: (worldReachStamp's)
za::U32            worldReachBaseGen = 0; // seat-shared: the base's generation (Decal::reachOf: its faces found for it)
const qmodel_t*    worldReachModel   = nullptr; // seat-shared: the map and vertex count the base was made for
za::SizeT          worldReachVerts   = 0;       // seat-shared: (as worldReachModel)
za::U32            worldReachFaces   = 0;       // seat-shared: the world faces the last grid reaches (the stats)
gfx::StorageBuffer worldReachBuffer;            // seat-shared: the world's grid's

// Half the box, along a mark's u, v and n, in which the shader can find a pixel in it: its rectangle (a carved one: 3 radii,
// CarveAt; one that turns, a drill's pit: its corners too), and along n as far as a face sloping 45 degrees from it goes.
[[nodiscard]] glm::vec3 worldBox(const WorldDecal& d, bool turns)
{
    float au = d.u.w * 1.002f + 0.05f, av = d.v.w * 1.002f + 0.05f;
    if (d.carve.x > 0.f && d.carve.w != rimShape)
    {
        const float el = d.carve.w > 7.5f ? za::max(d.u.w / za::max(d.v.w, 1e-3f), 1.f) : 1.f;
        au             = za::max(au, 3.f * d.carve.y * el);
        av             = za::max(av, 3.f * d.carve.y);
    }
    if (turns)
    {
        au = av = glm::length(glm::vec2{au, av});
    }
    return {au, av, d.n.w + za::max(worldReach, za::max(au, av))};
}

// About how many cells of `cell` units a mark of that box is listed in.
[[nodiscard]] float worldListed(const glm::vec3& box, float cell)
{
    const glm::vec3 n = box * (2.f / cell) + 1.f;
    return n.x * n.y * n.z;
}

// Mark `d`'s buckets (of cells of `cell` units) in first-cell order, each once, into `out`: those of the cells
// reaching its box (worldBox). The stamp table matches mask + 1.
void worldBuckets(const WorldDecal& d, const glm::vec3& box, float cell, za::U32 mask, za::Vector<za::U32>& out)
{
    if (++worldStamp == 0)
    {
        // Reusing generation 1 must not mistake an old stamp for this mark's membership.
        worldBucketStamp.assign(worldBucketStamp.size(), 0u);
        worldStamp = 1;
    }
    const glm::vec3  c{d.centre}, u{d.u}, v{d.v}, n{d.n};
    const glm::vec3  extent = glm::abs(u) * box.x + glm::abs(v) * box.y + glm::abs(n) * box.z + 0.25f;
    const glm::ivec3 lo{glm::floor((c - extent) * (1.f / cell))};
    const glm::ivec3 hi{glm::floor((c + extent) * (1.f / cell))};
    // A cell reaches the box unless its own (a little larger: the shader's rounding) projected on the mark's length,
    // width or normal misses it (the shader's own early-out, with room to spare).
    const float half   = cell * 0.5f + 0.25f;
    const float reachU = box.x + half * (za::fabs(u.x) + za::fabs(u.y) + za::fabs(u.z));
    const float reachV = box.y + half * (za::fabs(v.x) + za::fabs(v.y) + za::fabs(v.z));
    const float reachN = box.z + half * (za::fabs(n.x) + za::fabs(n.y) + za::fabs(n.z));
    for (int z = lo.z; z <= hi.z; z++)
    {
        for (int y = lo.y; y <= hi.y; y++)
        {
            // The row's cells that reach it, at once: a blast's mark has thousands.
            const glm::vec3 r    = glm::vec3{static_cast<float>(lo.x) + 0.5f,
                                             static_cast<float>(y) + 0.5f,
                                             static_cast<float>(z) + 0.5f} *
                                       cell -
                                   c;
            float           from = 0.f, to = static_cast<float>(hi.x - lo.x);
            const auto      keep = [&](const glm::vec3& axis, float reach)
            {
                const float at = glm::dot(r, axis), step = axis.x * cell;
                if (za::fabs(step) < 1e-4f)
                {
                    to = za::fabs(at) > reach ? -1.f : to;
                    return;
                }
                const float a = (-reach - at) / step, b = (reach - at) / step;
                from = za::max(from, za::min(a, b));
                to   = za::min(to, za::max(a, b));
            };
            keep(u, reachU);
            keep(v, reachV);
            keep(n, reachN);
            if (from > to)
            {
                continue;
            }
            for (int x = lo.x + static_cast<int>(glm::ceil(from)), end = lo.x + static_cast<int>(to); x <= end; x++)
            {
                const za::U32 b = worldCellHash(x, y, z) & mask;
                if (worldBucketStamp[b] != worldStamp)
                {
                    worldBucketStamp[b] = worldStamp;
                    out.pushBack(b);
                }
            }
        }
    }
}

// The vertices of the brush models' buffer (glvert_t's), as many as the world's vertex shader sees.
[[nodiscard]] za::SizeT worldReachVertexCount()
{
    return gl_bmodel_vbo_size / sizeof(glvert_t);
}

// Whether the base no longer fits the map or its vertices (a new map, the buffer made again): the grid made again then.
[[nodiscard]] bool worldReachStale()
{
    return worldReachModel != cl.worldmodel || worldReachVerts != worldReachVertexCount();
}

// The base: every vertex walks but the world model's own faces' (the brush entities' are not walked anyway, retro.w 0;
// the boxes made in the game keep their marks: always walked).
void worldReachMakeBase()
{
    const qmodel_t* m = cl.worldmodel;
    // The marks' faces are the map's: a buffer made again (a cut's new pieces) leaves them as they were found.
    if (worldReachModel != m || !m || worldReachStamp.size() != static_cast<za::SizeT>(m->numsurfaces))
        worldReachBaseGen = worldReachBaseGen + 1 == 0 ? 1 : worldReachBaseGen + 1;
    worldReachModel = m;
    worldReachVerts = worldReachVertexCount();
    worldReachBase.assign(za::max(za::SizeT{1}, (worldReachVerts + 31) / 32), ~0u);
    worldReachStamp.assign(m ? static_cast<za::SizeT>(m->numsurfaces) : 0u, 0u);
    worldReachGen = 0;
    if (!m)
    {
        return;
    }
    // (Its faces' vertices follow one another in the buffer: GL_BuildBModelVertexBuffer.)
    const int end = za::min(m->firstmodelsurface + m->nummodelsurfaces, m->numsurfaces);
    if (end <= m->firstmodelsurface || m->surfaces[m->firstmodelsurface].vbo_firstvert < 0)
    {
        return;
    }
    const msurface_t& last = m->surfaces[end - 1];
    za::SizeT         at   = static_cast<za::SizeT>(m->surfaces[m->firstmodelsurface].vbo_firstvert);
    const za::SizeT   stop = za::min(worldReachVerts, static_cast<za::SizeT>(last.vbo_firstvert + last.numedges));
    while (at < stop)
    {
        const za::SizeT bit = at & 31u, n = za::min(za::SizeT{32} - bit, stop - at);
        worldReachBase[at >> 5] &= ~((n == 32 ? ~0u : (1u << n) - 1u) << bit);
        at += n;
    }
}

// What a mark can reach, in the shader's own tests (DecalsAt, CarveAt) for a pixel p of a face (facing f, its point q
// under p, p = q + the parallax's shift): f.n >= 0.5; the mark's middle within n.w of the face's plane; p within its
// rectangle (u.w, v.w; a crater: 3 radii, its groove's length along u). Wider here: the parallax's shift (worldReach,
// as the grid's) and a unit's rounding on each. u, v and n are square (laid on the face: n its normal, u and v along it).
struct ReachQuery
{
    glm::vec3     c, u, v, n;
    float         nw, au, av;
    float         facing;       // f.n at least
    bool          rim;          // a hole's edge: BakedRim's tests, its depth along n and not along f
    float         lo[3], hi[3]; // the box any such q is in (the faces looked for in the BSP)
    ReachedFaces* out;

    // How much further from the mark's middle a face's plane may pass for leaning away from the mark's own.
    [[nodiscard]] float lean(float cosine) const
    {
        return rim ? za::sqrt(za::max(0.f, 1.f - cosine * cosine)) * (au + av) : 0.f;
    }
};

// Whether the faces on a plane (facing f or away from it) can be the query's: its tests, once for all of them.
[[nodiscard]] bool worldReachPlane(const mplane_t& plane, const ReachQuery& q)
{
    const glm::vec3 f{plane.normal[0], plane.normal[1], plane.normal[2]};
    const float     facing = za::fabs(glm::dot(f, q.n));
    return facing >= q.facing && za::fabs(glm::dot(q.c, f) - plane.dist) <= q.nw + 1.f + q.lean(facing);
}

void worldReachFace(za::U32 index, const ReachQuery& q)
{
    const msurface_t& s = cl.worldmodel->surfaces[index];
    glm::vec3         f{s.plane->normal[0], s.plane->normal[1], s.plane->normal[2]};
    float             d = s.plane->dist;
    if (s.flags & SURF_PLANEBACK)
    {
        f = -f;
        d = -d;
    }
    const float facing = glm::dot(f, q.n);
    if (facing < q.facing || za::fabs(glm::dot(q.c, f) - d) > q.nw + 1.f + q.lean(facing))
    {
        return;
    }
    const glm::vec3 lo{s.mins[0], s.mins[1], s.mins[2]}, hi{s.maxs[0], s.maxs[1], s.maxs[2]};
    const glm::vec3 r = (lo + hi) * 0.5f - q.c, h = (hi - lo) * 0.5f + 1.f;
    if (za::fabs(glm::dot(r, q.u)) > q.au + glm::dot(h, glm::abs(q.u)) ||
        za::fabs(glm::dot(r, q.v)) > q.av + glm::dot(h, glm::abs(q.v)))
    {
        return;
    }
    q.out->pushBack(index);
}

// The faces of the world's BSP in the query's box (those on the planes it straddles that `plane` lets through).
template <class Plane, class Visit>
void worldReachNode(mnode_t* node, float* lo, float* hi, const Plane& plane, const Visit& visit)
{
    const qmodel_t* m = cl.worldmodel;
    while (node && node->contents >= 0)
    {
        const int side = BoxOnPlaneSide(lo, hi, node->plane);
        if (side == 1)
        {
            node = node->children[0];
            continue;
        }
        if (side == 2)
        {
            node = node->children[1];
            continue;
        }
        for (unsigned i = 0, n = plane(*node->plane) ? node->numsurfaces : 0u; i < n; i++)
        {
            const unsigned at = node->firstsurface + i;
            if (static_cast<int>(at) < m->numsurfaces)
            {
                visit(at);
            }
        }
        worldReachNode(node->children[0], lo, hi, plane, visit);
        node = node->children[1];
    }
}

// Mark `w`'s faces into `out`: found once a mark (its place is kept), again only for a new base (a new map).
void worldReachMark(const WorldDecal& w, ReachedFaces& out)
{
    out.clear();
    constexpr float shift = worldReach + 4.f; // the parallax's shift along the face (the grid's reach, and more)
    ReachQuery      q{};
    q.out    = &out;
    q.c      = glm::vec3{w.centre};
    q.u      = glm::vec3{w.u};
    q.v      = glm::vec3{w.v};
    q.n      = glm::vec3{w.n};
    q.nw     = w.n.w;
    float au = w.u.w * 1.001f + 0.01f, av = w.v.w * 1.001f + 0.01f;
    if (w.carve.x > 0.f &&
        w.carve.w != rimShape) // CarveAt: within 3 radii (a groove: its length's way, times its length over its width)
    {
        const float el = w.carve.w > 7.5f ? za::max(w.u.w / za::max(w.v.w, 1e-3f), 1.f) : 1.f;
        au             = za::max(au, 3.f * w.carve.y * el);
        av             = za::max(av, 3.f * w.carve.y);
    }
    q.au = au + shift + 1.f;
    q.av = av + shift + 1.f;
    // q = c + a u + b v + t n: |a| <= au, |b| <= av, and the plane within n.w of c tilted 60 degrees at most:
    // |t| <= (n.w + 0.87 (|a| + |b|)) / 0.5 (with the faces' own test's slack); its box along the world's axes.
    // A hole's edge takes only faces within 8 degrees of its own plane (BakedRim): a far thinner box.
    q.rim             = w.carve.w == rimShape;
    q.facing          = q.rim ? 0.98f : 0.45f;
    const float     t = q.rim ? q.nw + 2.f + 0.2f * (q.au + q.av) : (q.nw + 1.f + 0.9f * (q.au + q.av)) / 0.45f + 1.f;
    const glm::vec3 half = glm::abs(q.u) * q.au + glm::abs(q.v) * q.av + glm::abs(q.n) * t + 1.f;
    for (int a = 0; a < 3; a++)
    {
        q.lo[a] = q.c[a] - half[a];
        q.hi[a] = q.c[a] + half[a];
    }
    worldReachNode(cl.worldmodel->nodes, q.lo, q.hi, [&](const mplane_t& plane) {
        return worldReachPlane(plane, q);
    }, [&](unsigned i) { worldReachFace(i, q); });
}

// The reach bits for the grid just listed: the base, and each listed mark's faces.
void worldReachBuild()
{
    QVR_PROFILE("decal reach");
    if (worldReachModel != cl.worldmodel || worldReachVerts != worldReachVertexCount())
    {
        worldReachMakeBase();
    }
    worldReachFaces = 0;
    worldReachBits.surfaces.assign((worldReachStamp.size() + 31) / 32, 0u);
    if (!cl.worldmodel || !cl.worldmodel->nodes)
    {
        worldReachBits.vertices.assign(worldReachBase.size(), ~0u);
        worldReachBits.surfaces.assign(worldReachBits.surfaces.size(), ~0u);
        gfx::upload(worldReachBuffer, worldReachBits.vertices.data(), worldReachBits.vertices.size() * sizeof(za::U32));
        return;
    }
    worldReachBits.vertices = worldReachBase;
    if (++worldReachGen == 0)
    {
        worldReachStamp.assign(worldReachStamp.size(), 0u);
        worldReachGen = 1;
    }
    const qmodel_t* m = cl.worldmodel;
    for (za::SizeT k = 0; k < worldDecals.size(); k++)
    {
        if (!worldMarkListed[k])
        {
            continue; // (in no bucket: never found)
        }
        Decal& d = decals[k];
        if (d.reachOf != worldReachBaseGen)
        {
            QVR_PROFILE("decal reach faces");
            worldReachMark(worldDecals[k], d.reach);
            d.reachOf = worldReachBaseGen;
        }
        for (const za::U32 index : d.reach)
        {
            if (index >= worldReachStamp.size() || worldReachStamp[index] == worldReachGen)
            {
                continue;
            }
            worldReachStamp[index] = worldReachGen;
            worldReachBits.surfaces[index >> 5] |= 1u << (index & 31u);
            worldReachFaces++;
            const msurface_t& s = m->surfaces[index];
            for (int e = 0; e < s.numedges; e++)
            {
                const za::SizeT at = static_cast<za::SizeT>(s.vbo_firstvert) + static_cast<za::SizeT>(e);
                if (s.vbo_firstvert >= 0 && at < worldReachVerts)
                {
                    worldReachBits.vertices[at >> 5] |= 1u << (at & 31u);
                }
            }
        }
    }
    gfx::upload(worldReachBuffer, worldReachBits.vertices.data(), worldReachBits.vertices.size() * sizeof(za::U32));
}

// The marks and their grid made again and uploaded (when marks came or went).
// Mark `d` as the shader reads it, at its full size (what the grid lists it by).
[[nodiscard]] WorldDecal worldRecord(const Decal& d)
{
    const float hu = glm::length(d.u), hv = glm::length(d.v);
    WorldDecal  w{};
    w.centre = {d.centre, d.carve.w == rimShape ? -1.f : static_cast<float>(d.cell)};
    w.u      = {hu > 0.f ? d.u / hu : glm::vec3{0.f}, za::max(hu, 1e-3f)};
    w.v      = {hv > 0.f ? d.v / hv : glm::vec3{0.f}, za::max(hv, 1e-3f)};
    w.n      = {d.normal, d.depth};
    w.time   = {static_cast<float>(d.born - worldClock), d.grow, d.growFrom, d.darken + (d.fromStart ? 2.f : 0.f)};
    w.carve  = d.carve;
    return w;
}

// A held pit's record as it is now (drillPit): smaller than its full size, which the grid lists it by (the shader
// looks no further than a record's own size), shallower, and turned about its normal.
void pitRecord(const Decal& d, WorldDecal& w)
{
    const float     c = za::cos(d.pitSpin), s = za::sin(d.pitSpin);
    const glm::vec3 u{w.u}, v{w.v};
    w.u       = {u * c + v * s, w.u.w * d.pitScale};
    w.v       = {v * c - u * s, w.v.w * d.pitScale};
    w.carve.x = d.carve.x * d.pitDeep;
    w.carve.y = d.carve.y * d.pitScale;
}

void dirtyPit(za::SizeT k)
{
    pitFirst = pitEnd ? za::min(pitFirst, k) : k;
    pitEnd   = za::max(pitEnd, k + 1);
}

void syncWorldDecal(za::SizeT k)
{
    if (worldDecals.size() == decals.size() && k < worldDecals.size())
    {
        worldDecals[k] = worldRecord(decals[k]);
        dirtyPit(k);
        pitsDirty = true;
    }
}

// The held pits' records made again and sent, the grid as it is (VR_DecalsFrame: a pit grew or turned).
void refreshPits()
{
    QVR_PROFILE("decal pits");
    if (worldDecals.size() != decals.size())
    {
        return; // (the grid is about to be made again)
    }
    for (za::SizeT k = 0; k < decals.size(); k++)
    {
        if (decals[k].pit != 0)
        {
            worldDecals[k] = worldRecord(decals[k]);
            pitRecord(decals[k], worldDecals[k]);
            dirtyPit(k);
        }
    }
    if (pitEnd && pitEnd <= worldDecals.size())
    {
        gfx::update(worldDecalBuffer,
                    worldDecals.data(),
                    pitFirst * sizeof(WorldDecal),
                    (pitEnd - pitFirst) * sizeof(WorldDecal));
    }
    pitEnd = 0;
}

// The blood atlas can only darken a surface. Instead bake the closest edge at
// each square unit of the wall, leaving its exact bevel and the eye ray to the
// shader. Each sparse tile belongs to one plane (including the back of a wall).
// Texels index stable strip slots. Moving a strip in the decal ring only updates the
// small slot -> live record table. Tiles on different planes can share a hash chain.
struct RimField
{
    struct Strip
    {
        WorldDecal                   mark{};
        za::SmallVector<za::U32, 16> touched;
    };
    za::Vector<Strip>   strips;
    za::Vector<za::U32> indices, words, order, spare, vacant;
    // Keep scores in pages so growing the field never copies the entire distance map.
    static constexpr za::U32      page = 32;
    za::Vector<za::Vector<float>> scores;
    static constexpr za::U32      absent   = 0xffffffffu;
    static constexpr int          side     = 16;
    static constexpr int          area     = side * side;
    static constexpr za::U32      buckets  = 2048;
    static constexpr za::U32      stride   = 4 + area / 2;
    static constexpr za::U32      maxTiles = 8192;

    bool stale[buckets]{};

    // Separate storage regions under one descriptor. The shader already resolves
    // tiles relative to a base word, with the live record table just before it.
    static constexpr za::U32 block = 8; // coalesce eight adjacent tiles per dirty bit
    bool                     dirty[maxTiles / block]{};
    bool                     changed = false;
    za::SizeT                base = 0, uploadedBytes = 0;


    void invalidate(Strip& s)
    {
        for (const auto hash : s.touched)
        {
            if (stale[hash])
                continue;
            stale[hash] = true;
            for (auto tile = words[hash]; tile; tile = words[tile])
                vacant.pushBack(tile);
            words[hash] = 0;
        }
        s.touched.clear();
    }

    float* distances(za::U32 tile)
    {
        const auto id = (tile - buckets) / stride;
        return scores[id / page].data() + (id % page) * area;
    }

    void bake(za::SizeT first, bool removed)
    {
        QVR_PROFILE("breach rim bake");
        using V = simd::Native;
        changed = true;
        if (words.empty())
            words.assign(buckets, 0u);
        // Replay surviving contributors in decal order only in invalidated buckets.
        // On append, compare just the new strips against the existing winners.
        for (za::SizeT k = removed ? 0 : first; k < order.size(); ++k)
        {
            const auto      i     = order[k];
            auto&           strip = strips[i];
            const auto&     d     = strip.mark;
            const glm::vec3 centre{d.centre}, n{d.n}, u{d.u}, v{d.v};
            const auto      a = glm::abs(n);
            const int       z = a.x >= a.y && a.x >= a.z ? 0 : a.y >= a.z ? 1 : 2;
            const int       x = (z + 1) % 3, y = (z + 2) % 3;
            const float     width = d.carve.y, half = d.carve.z;
            // Project the two axes once per strip instead of reconstructing a 3D point and
            // dividing by the plane normal at every texel.
            const float ux = u[x] - u[z] * n[x] / n[z], uy = u[y] - u[z] * n[y] / n[z];
            const float vx = v[x] - v[z] * n[x] / n[z], vy = v[y] - v[z] * n[y] / n[z];
            // How far from it (along the wall) a tile's middle can be and still have a texel of its.
            const float tileReach = width + 1.f + 11.5f / za::fabs(n[z]);
            // The same for a row of texels: how far its points' middle can be along and across.
            const float rowAlong = half + width + 1.f + 7.5f * za::fabs(ux), rowAcross = width + 1.f + 7.5f * za::fabs(vx);
            const V::F4 halves = V::set1(half), reaches = V::set1((width + 1.f) * (width + 1.f));
            const V::F4 square = V::set1(width * width), stepU = V::set1(ux), stepV = V::set1(vx);
            const auto  box = glm::abs(u) * half + glm::vec3{width + 1.f};
            const auto  lo = glm::ivec3{glm::floor(centre - box)}, hi = glm::ivec3{glm::ceil(centre + box)};
            for (int ty = lo[y] >> 4; ty <= hi[y] >> 4; ++ty)
                for (int tx = lo[x] >> 4; tx <= hi[x] >> 4; ++tx)
                {
                    const auto hash = worldCellHash(tx, ty, z) & (buckets - 1);
                    if (k < first && !stale[hash])
                        continue;
                    const float mx = static_cast<float>(tx * side + side / 2) - centre[x];
                    const float my = static_cast<float>(ty * side + side / 2) - centre[y];
                    const float ma = za::max(0.f, za::fabs(mx * ux + my * uy) - half), mc = mx * vx + my * vy;
                    if (ma * ma + mc * mc > tileReach * tileReach)
                        continue;
                    auto tile = words[hash];
                    for (; tile; tile = words[tile])
                    {
                        if (static_cast<int>(words[tile + 1]) != tx || static_cast<int>(words[tile + 2]) != ty)
                            continue;
                        const auto& anchor = strips[words[tile + 3]].mark;
                        if (glm::dot(glm::vec3{anchor.n}, n) > 0.99999f &&
                            glm::abs(glm::dot(centre - glm::vec3{anchor.centre}, n)) < 0.06f)
                            break;
                    }
                    float* costs   = tile ? distances(tile) : nullptr;
                    bool   written = false;
                    for (int py = za::max(lo[y], ty * side); py <= za::min(hi[y], ty * side + side - 1); ++py)
                    {
                        const float dy = py + 0.5f - centre[y];
                        if (za::fabs(mx * ux + dy * uy) > rowAlong || za::fabs(mx * vx + dy * vy) > rowAcross)
                            continue;
                        // The row's costs, four at a time.
                        float       cost[side];
                        int         in   = 0;
                        const V::F4 rowU = V::set1(dy * uy), rowV = V::set1(dy * vy);
                        for (int j = 0; j < side; j += 4)
                        {
                            float at[4];
                            for (int k4 = 0; k4 < 4; ++k4)
                                at[k4] = tx * side + j + k4 + 0.5f - centre[x];
                            const V::F4 dx     = V::loadu(at);
                            const V::F4 beyond = V::sub(V::abs(V::add(V::mul(dx, stepU), rowU)), halves);
                            const V::F4 along  = V::bitAnd(beyond, V::cmpGt(beyond, V::zero()));
                            const V::F4 across = V::add(V::mul(dx, stepV), rowV);
                            const V::F4 dist   = V::add(V::mul(along, along), V::mul(across, across));
                            V::storeu(cost + j, V::div(dist, square));
                            in |= V::signs(V::cmpNotGt(dist, reaches)) << j;
                        }
                        if (!in)
                            continue;
                        if (!tile)
                        {
                            if (!vacant.empty())
                            {
                                tile = vacant.back();
                                vacant.popBack();
                                for (za::U32 j = 4; j < stride; ++j)
                                    words[tile + j] = 0;
                            }
                            else
                            {
                                if (words.size() >= buckets + maxTiles * stride)
                                {
                                    words.clear(); // Extreme counts use the ordinary lists.
                                    return;
                                }
                                tile = static_cast<za::U32>(words.size());
                                words.resize(tile + stride, 0u);
                                if ((tile - buckets) / stride >= scores.size() * page)
                                    scores.emplaceBack().resize(area * page);
                            }
                            costs = distances(tile);
                            for (int j = 0; j < area; ++j)
                                costs[j] = 1e9f;
                            words[tile]     = words[hash];
                            words[hash]     = tile;
                            words[tile + 1] = static_cast<za::U32>(tx);
                            words[tile + 2] = static_cast<za::U32>(ty);
                            words[tile + 3] = static_cast<za::U32>(i);
                        }
                        float* const   best = costs + (py & 15) * side;
                        za::U32* const pair = words.data() + tile + 4 + (py & 15) * side / 2;
                        int            wins = 0;
                        for (int j = 0; j < side; j += 4)
                            wins |= V::signs(V::cmpLt(V::loadu(cost + j), V::loadu(best + j))) << j;
                        for (wins &= in; wins; wins &= wins - 1)
                        {
                            const int j     = static_cast<int>(ZA_CTZLL(static_cast<unsigned long long>(wins)));
                            written         = true;
                            best[j]         = cost[j];
                            const int shift = (j & 1) * 16;
                            pair[j / 2] = (pair[j / 2] & ~(65535u << shift)) | (static_cast<za::U32>(i + 1) << shift);
                        }
                    }
                    // Remember overlapping contributors even when all their texels lost.
                    // A later removal may expose them. Only upload changed winners.
                    if (tile && k >= first)
                        strip.touched.pushBack(hash);
                    if (written)
                        dirty[(tile - buckets) / stride / block] = true;
                }
        }
    }

    bool update(bool reference = false)
    {
        // Old strips stay in relative order. New edges and split tails are appended.
        // Invalidate before reusing a slot, since it can anchor an entire plane.
        order.clear();
        indices.assign(strips.size(), absent);
        for (za::SizeT k = 0; k < worldDecals.size(); ++k)
        {
            if (worldDecals[k].centre.w >= 0.f)
                continue;
            const auto slot = decals[k].rimSlot;
            if (!reference && !words.empty() && slot && slot <= strips.size())
            {
                auto        i = slot - 1;
                const auto& d = strips[i].mark;
                const auto& w = worldDecals[k];
                if (d.centre == w.centre && d.n == w.n && d.u == w.u && d.v == w.v && d.carve == w.carve)
                {
                    indices[i] = static_cast<za::U32>(k);
                    order.pushBack(i);
                    continue;
                }
            }
            // Any following strips also count as new if a record changed in place.
            break;
        }
        const auto first = order.size();
        spare.clear();
        bool removed = false;
        for (za::SizeT i = 0; i < strips.size(); ++i)
            if (indices[i] == absent)
            {
                if (!words.empty() && !strips[i].touched.empty())
                {
                    invalidate(strips[i]);
                    removed = true;
                }
                spare.pushBack(static_cast<za::U32>(i));
            }
        for (za::SizeT k = first ? indices[order.back()] + 1 : 0; k < worldDecals.size(); ++k)
        {
            if (worldDecals[k].centre.w >= 0.f)
                continue;
            const auto i = spare.empty() ? static_cast<za::U32>(strips.size()) : spare.back();
            if (spare.empty())
            {
                strips.emplaceBack();
                indices.pushBack(0);
            }
            else
                spare.popBack();
            strips[i].mark = worldDecals[k];
            strips[i].touched.clear();
            indices[i] = static_cast<za::U32>(k);
            order.pushBack(i);
            if (!reference)
                decals[k].rimSlot = i + 1;
        }
        if (order.empty() || order.size() > 65535)
            words.clear();
        else if (removed || first != order.size())
            bake(first, removed);
        if (removed)
            for (auto& b : stale)
                b = false;
        if (words.empty())
        {
            strips.clear();
            vacant.clear();
            indices.clear();
        }
        return !words.empty();
    }

    // Check decoded winners, since slot numbers and physical tile addresses can differ.
    bool matches(const RimField& other) const
    {
        if (words.empty() || other.words.empty() || order.size() != other.order.size())
            return false;
        for (za::U32 h = 0; h < buckets; ++h)
        {
            auto a = words[h], b = other.words[h];
            while (a && b)
            {
                if (words[a + 1] != other.words[b + 1] || words[a + 2] != other.words[b + 2] ||
                    indices[words[a + 3]] != other.indices[other.words[b + 3]])
                    return false;
                for (int p = 0; p < area; ++p)
                {
                    const auto shift = (p & 1) * 16;
                    const auto x     = (words[a + 4 + p / 2] >> shift) & 65535u;
                    const auto y     = (other.words[b + 4 + p / 2] >> shift) & 65535u;
                    if ((!x) != (!y) || (x && indices[x - 1] != other.indices[y - 1]))
                        return false;
                }
                a = words[a];
                b = other.words[b];
            }
            if (a || b)
                return false;
        }
        return true;
    }

    // Developer check only. Verify what the shader can reach, ignoring retired
    // tiles and unused space between the ordinary grid and the slot table.
    bool uploaded() const
    {
        if (!base || base + words.size() != worldGridBuffer.size / sizeof(za::U32))
            return false;
        za::Vector<za::U32> gpu(base + words.size());
        if (!qvk_read_buffer(gfx::range(worldGridBuffer), gpu.data()))
            return false;
        for (za::SizeT i = 0; i < worldGrid.size(); ++i)
            if (gpu[i] != worldGrid[i])
                return false;
        for (za::SizeT i = 0; i < indices.size(); ++i)
            if (gpu[base - 1 - i] != indices[i])
                return false;
        for (za::U32 h = 0; h < buckets; ++h)
        {
            if (gpu[base + h] != words[h])
                return false;
            for (auto tile = words[h]; tile; tile = words[tile])
                for (za::U32 i = 0; i < stride; ++i)
                    if (gpu[base + tile + i] != words[tile + i])
                        return false;
        }
        return true;
    }

    void uploadGrid()
    {
        auto&      buffer  = worldGridBuffer;
        const auto pointer = 2u + (worldGrid[0] & worldMaskBits);
        const auto prefix  = worldGrid.size();
        if (words.empty())
        {
            base = 0;
            if (!order.empty())
                worldGrid[pointer] = absent; // overflow uses the ordinary buckets
            uploadedBytes = prefix * sizeof(za::U32);
            gfx::upload(buffer, worldGrid.data(), uploadedBytes);
            return;
        }

        // Leave room for ordinary decal churn without relocating the tile region.
        const auto need = prefix + indices.size();
        bool       full = need > base;
        if (full)
            base = need + za::max<za::SizeT>(512, need / 4);
        worldGrid[pointer] = static_cast<za::U32>(base);

        // Allocate before submitting any subranges. If another view has already
        // bound the previous version, its storage must survive until retirement.
        const auto bytes = (base + words.size()) * sizeof(za::U32);
        if (bytes > buffer.capacity || buffer.readIn == qvk_frame_number())
        {
            const auto capacity = bytes > buffer.capacity ? bytes + bytes / 2 : buffer.capacity;
            gfx::destroy(buffer);
            buffer.capacity = capacity;
            buffer.buffer   = qvk_buffer_create("world decal grid", static_cast<za::U32>(capacity), nullptr);
            full            = true;
        }
        buffer.size      = bytes;
        uploadedBytes    = 0;
        const auto write = [&](za::SizeT offset, const za::U32* data, za::SizeT n)
        {
            qvk_buffer_write(buffer.buffer,
                             static_cast<za::U32>(offset * sizeof(za::U32)),
                             data,
                             static_cast<za::U32>(n * sizeof(za::U32)));
            uploadedBytes += n * sizeof(za::U32);
        };
        // Feed staging from the original arrays, even on growth. The unused
        // space before the reverse table never needs to be copied or uploaded.
        for (za::SizeT i = indices.size(); i-- > 0;)
            worldGrid.pushBack(indices[i]);
        write(0, worldGrid.data(), prefix);
        write(base - indices.size(), worldGrid.data() + prefix, indices.size());

        const auto blocks = (words.size() - buckets + stride * block - 1) / (stride * block);
        int        runs   = 0;
        if (changed && !full)
            for (za::SizeT k = 0; k < blocks; ++k)
                runs += dirty[k] && (!k || !dirty[k - 1]);
        if (full || runs > 16)
            write(base, words.data(), words.size());
        else if (changed)
        {
            write(base, words.data(), buckets);
            for (za::SizeT k = 0; k < blocks;)
            {
                if (!dirty[k])
                {
                    ++k;
                    continue;
                }
                const auto start = buckets + k * block * stride;
                while (k < blocks && dirty[k])
                    ++k;
                const auto end = za::min(words.size(), buckets + k * block * stride);
                write(base + start, words.data() + start, end - start);
            }
        }
        worldGrid.resize(prefix);
        if (changed)
            for (auto& bit : dirty)
                bit = false;
        changed = false;
    }
};
mem::Scratch<RimField> rimField{"breach rims"};

void buildWorld()
{
    QVR_PROFILE("decals on the world");
    worldBuilds++;
    worldClock = cl.time;
    {
        QVR_PROFILE("decal records");
        worldDecals.clear();
        for (za::SizeT k = 0; k < decals.size(); k++)
        {
            worldDecals.pushBack(worldRecord(decals[k]));
        }
    }

    const bool baked = rimField.update();
    // The finest cells whose lists fit (finer than the last grid's only with room to spare: each change of size lists
    // every mark again). Allow two buckets per estimated entry to limit unrelated marks read at each pixel.
    // Keep the last grid size while it still fits, within a factor of four.
    int   cell  = worldGrid.empty() ? worldCells[0] : static_cast<int>(worldGrid[0] >> 24);
    float cells = 0.f;
    {
        QVR_PROFILE("decal grid sizing");
        float listed[za::getArraySize(worldCells)]{};
        for (za::SizeT k = 0; k < worldDecals.size(); k++)
        {
            if (baked && worldDecals[k].centre.w < 0.f)
                continue;
            const glm::vec3 box = worldBox(worldDecals[k], decals[k].pit != 0);
            for (za::SizeT c = 0; c < za::getArraySize(worldCells); c++)
            {
                listed[c] += worldListed(box, static_cast<float>(worldCells[c]));
            }
        }
        za::SizeT c = 0;
        while (c + 1 < za::getArraySize(worldCells) &&
               listed[c] > (worldCells[c] < cell ? 0.5f * worldListedMax : worldListedMax))
        {
            c++;
        }
        cell  = worldCells[c];
        cells = listed[c];
    }
    za::U32 buckets = 256;
    while (static_cast<float>(buckets) < 2.f * cells && buckets < (1u << 20))
    {
        buckets <<= 1;
    }
    if (worldBucketStamp.size() > buckets && worldBucketStamp.size() <= 4 * buckets)
    {
        buckets = static_cast<za::U32>(worldBucketStamp.size());
    }
    const za::U32 mask  = buckets - 1;
    const za::U32 shape = mask | static_cast<za::U32>(cell) << 24;
    {
        QVR_PROFILE("decal grid count");
        // Newest first, a mark is listed if each of its buckets has room (its header counts the marks listed in it,
        // then holds its list's start and length: the prefix pass): in all of them, or none.
        // Reserve for the estimated list length. A rotated box can reach more cells.
        worldGrid.reserve(1 + buckets + buckets / 2);
        worldGrid.assign(1 + buckets, 0u);
        if (worldBucketStamp.size() != buckets)
        {
            worldBucketStamp.assign(buckets, 0u);
            worldStamp = 0;
        }
        worldMarkListed.assign(decals.size(), za::U8{0});
        worldLeftOut     = 0;
        worldBucketMarks = worldBucketLimit();
        for (za::SizeT k = decals.size(); k-- > 0;)
        {
            Decal& d = decals[k];
            if (baked && d.carve.w == rimShape)
            {
                worldMarkListed[k] = 2; // still needs surface reach, no per-pixel list
                continue;
            }
            if (d.bucketsMask != shape) // (new, or the grid's size changed)
            {
                // The reserved tail is unused until the prefix pass. Gather there first so the mark
                // can retain its exact list without repeatedly growing its own buffer during a burst.
                const auto start = worldGrid.size();
                worldBuckets(worldDecals[k], worldBox(worldDecals[k], d.pit != 0), static_cast<float>(cell), mask, worldGrid);
                d.buckets.assignRange(worldGrid.begin() + start, worldGrid.end());
                worldGrid.resize(start, 0u);
                d.bucketsMask = shape;
            }
            bool room = true;
            for (const za::U32 b : d.buckets)
            {
                room = room && worldGrid[1 + b] < worldBucketMarks;
            }
            if (!room)
            {
                worldLeftOut++;
                continue;
            }
            worldMarkListed[k] = 1;
            for (const za::U32 b : d.buckets)
            {
                worldGrid[1 + b]++;
            }
        }
    }
    // Each bucket's list: the marks listed in it, newest first.
    za::U32 total = 0;
    {
        QVR_PROFILE("decal grid prefix");
        worldGrid[0] = shape;
        for (za::U32 b = 0; b < buckets; b++)
        {
            const za::U32 n  = worldGrid[1 + b];
            worldGrid[1 + b] = total << 8; // (its length counted up as the fill lists its marks)
            total += n;
        }
        worldGrid.resize(2 + buckets + total, 0u);
    }
    {
        QVR_PROFILE("decal grid fill");
        // Newest first again: a bucket's header's length grows with each mark listed, to the length the prefix pass
        // gave its list (vr_decal_bucket_max at most, 255: its 8 bits).
        for (za::SizeT k = worldDecals.size(); k-- > 0;)
        {
            if (worldMarkListed[k] != 1)
            {
                continue;
            }
            for (const za::U32 b : decals[k].buckets)
            {
                za::U32& header                                          = worldGrid[1 + b];
                worldGrid[2 + buckets + (header >> 8) + (header & 255u)] = static_cast<za::U32>(k);
                header++;
            }
        }
    }
    worldReachBuild();
    for (za::SizeT k = 0; k < decals.size(); k++)
    {
        if (decals[k].pit != 0)
        {
            pitRecord(decals[k], worldDecals[k]); // (listed at its full size above; drawn as it is now)
        }
    }
    QVR_PROFILE("decal buffers upload");
    gfx::upload(worldDecalBuffer, worldDecals.data(), worldDecals.size() * sizeof(WorldDecal));
    rimField.uploadGrid();
}

int                permFrame = -1; // the host frame bakeSettled last ran in (VR_DecalBakes_Frame, on the main thread)
za::Vector<za::U8> bakedNow;       // (bakeSettled's: the marks gone from the ring this frame, by ring order)

// With the permanent layer on, the marks that have settled (shown, spread, darkened; a tenth of a second
// at least, for a hit's second effect to find its first: add; 8 s for blood that darkens as it dries) baked into it and
// gone from the ring, so that the live cap no longer limits what stays: those on the static world (those on the boxes
// made in the game stay live: theirs go with them, removeOn). The oldest first, vr_permdecal_bake_max pages a frame at
// most (the others stay live a frame or more). Then what was baked drawn into the layer's atlas. Once a frame, before
// the world draws.
void bakeSettled()
{
    if (permFrame == host_framecount)
    {
        return;
    }
    permFrame = host_framecount;
    if (!cl.worldmodel)
    {
        return;
    }
    const int restored = permdecals::restore(); // (a saved game's marks, once its map has loaded)
    if (restored != 0 && !atlas)
    {
        makeAtlas();
    }
    if (permdecals::on())
    {
        (void)permdecals::bakeDue(); // (the brush models' marks shown by now)
    }
    if (vr_decals.value && permdecals::on() && !decals.empty())
    {
        QVR_PROFILE("decals baked");
        if (!atlas)
        {
            makeAtlas();
        }
        const int       budget = za::max(1, static_cast<int>(vr_permdecal_bake_max.value));
        const za::SizeT n      = decals.size();
        bakedNow.assign(n, 0);
        za::SizeT gone = 0;
        // Carved marks (vr_decal_carve) stay live, the newest vr_decal_carve_max of them (the layer keeps no depth),
        // until they are older or would start to fade out (vr_decal_life): then baked flat as the others.
        const bool carving    = vr_decal_carve.value != 0.f;
        const int  carveMax   = za::max(0, static_cast<int>(vr_decal_carve_max.value));
        int        carvedLeft = 0; // the carved marks from here on, this one too
        if (carving)
        {
            for (za::SizeT i = 0; i < n; i++)
            {
                carvedLeft += decals[i].carve.x > 0.f ? 1 : 0;
            }
        }
        const double carveUntil = static_cast<double>(za::max(10.f, vr_decal_life.value)) - 6.0;
        for (za::SizeT i = 0; i < n; i++)
        {
            Decal&     d      = decals[i];
            const bool carved = carving && d.carve.x > 0.f;
            if (d.pit != 0 || d.carve.w == rimShape)
            {
                carvedLeft -= carved ? 1 : 0;
                continue; // (a drill holds it: it still grows)
            }
            if (carved && carvedLeft-- <= carveMax && cl.time - d.born < carveUntil)
            {
                continue;
            }
            // (A pool, and any other mark that darkens but blood, waits out its darkening; the world's shader has the rest
            // of the blood's darkening and drying done by then too, DecalsAt: no jump as it is baked.)
            // Bake non-pool marks into the permanent layer as soon as their grow-in finishes (instead of sitting in the
            // live ring for 8 full seconds), so heavy gore/flow/smearing never overflows vr_decal_max or vr_decal_bucket_max.
            const bool   isPool  = d.cell >= firstCell[Pool] && d.cell < firstCell[Pool] + cellCount[Pool];
            const bool   slow    = d.darken > 0.f && (isPool || !permdecals::isBloodCell(d.cell));
            const double settled = d.born + za::max(0.25f, d.grow, slow ? za::max(d.grow, 8.f) : 0.f);
            if (!d.permTried && cl.time >= settled && permdecals::pendingPages() < budget)
            {
                if (layerShows(d) && permdecals::bakeWorld(stampOf(d)) > 0)
                {
                    bakedNow[i] = 1;
                    gone++;
                    continue;
                }
                d.permTried = true; // (no face of the layer under it: it stays live)
            }
        }
        // Kept marks moved back over the gone ones (in order), the gone then off the front.
        if (gone > 0)
        {
            za::SizeT firstKept = n;
            for (za::SizeT i = n; i-- > 0;)
            {
                if (bakedNow[i])
                {
                    dropCount -= isDrop(decals[i]);
                    continue;
                }
                firstKept--;
                if (firstKept != i)
                {
                    za::genericSwap(decals[firstKept], decals[i]);
                }
            }
            for (za::SizeT i = 0; i < firstKept; i++)
            {
                decals.popFront();
            }
            worldDirty = true;
        }
    }
    if (atlas)
    {
        permdecals::flush(atlas);
    }
}

// The marks on brush entities, where each is drawn now (vr_decal_entities): the ones whose entity is gone or has
// another model dropped.
void drawEntityDecals()
{
    for (za::SizeT k = 0; k < entityDecals.size();)
    {
        const EntityDecal& m    = entityDecals[k];
        const bool         gone = m.ent <= 0 || m.ent >= cl.num_entities || cl_entities[m.ent].model != m.model;
        if (gone)
        {
            entityDecals.eraseAt(k);
            continue;
        }
        k++;
    }
    if (entityDecals.empty())
    {
        return;
    }
    if (!atlas)
    {
        makeAtlas();
    }
    // The layer on: they stay (as the baked marks), to the cap; off, they fade as the live marks.
    const double life = permdecals::on() ? 1e9 : za::max(5.f, vr_decal_life.value);
    entityVertices.clear();
    for (za::SizeT k = 0; k < entityDecals.size(); k++)
    {
        const EntityDecal& m = entityDecals[k];
        entity_t&          e = cl_entities[m.ent];
        float              mat[16];
        VR_BModelMatrix(&e, mat);
        const glm::mat4 toWorld = glm::make_mat4(mat);
        entityLocal.clear();
        appendDecal(m, life, entityLocal);
        for (gfx::Vertex& v : entityLocal)
        {
            v.pos = glm::vec3{toWorld * glm::vec4{v.pos, 1.f}};
            entityVertices.pushBack(v);
        }
    }
    if (!entityVertices.empty())
    {
        const gfx::State state{.shade      = gfx::Shade::Texture,
                               .blend      = gfx::Blend::Modulate,
                               .depthTest  = true,
                               .depthWrite = false,
                               .retro      = retro::categorySet(retro::Category::Decals)};
        gfx::draw(entityVertices, gfx::sceneViewProjection(), state, atlas);
    }
}

void draw()
{
    QVR_GPU_PROFILE("decals");
    if (!vr_decals.value)
    {
        return;
    }
    // The gore's work for the frame first (its marks, drips and pools: vr_gore.cpp), once.
    if (goreFrame != host_framecount)
    {
        goreFrame = host_framecount;
        gore::frame();
    }
    drawEntityDecals(); // (not in the world's shader: theirs move; the world's marks are in its shader,
                        // QVR_WORLD_FS_DECALS)
}

// What vr_decal_stress lays: splatters on the floor (its default), spreading pools on the floor, splatters on the wall
// ahead, runs spreading down it (every kind of the world's shader's paths, laid the same way each time: tests compare
// the images of two builds); pools stacked on a spot 96 units ahead (each 0.5 to 1 times the size, as gibs' pools
// piled up: decal_stack_test.sh), or pools and splatters in turn clustered round it (0.4 to 1 times the size, up to
// the size away: a gib's burst).
enum class Stress
{
    Splatter,
    Pool,
    Wall,
    Run,
    Stack,
    Cluster
};

// `count` marks of `kind` on the floor ahead of the player (or the wall ahead), `size` units across
// (vr_decal_stress): how many were made.
int stressMarks(int count, float size, Stress kind)
{
    vec3_t forward, right, up;
    AngleVectors(cl.viewangles, forward, right, up);
    const glm::vec3 f{forward[0], forward[1], 0.f}, r{right[0], right[1], 0.f};
    const auto&     e = cl_entities[cl.viewentity];
    const glm::vec3 origin{e.origin[0], e.origin[1], e.origin[2]};
    const bool      wall = kind == Stress::Wall || kind == Stress::Run;
    const bool      pile = kind == Stress::Stack || kind == Stress::Cluster;
    // The marks' turns and atlas cells the same each time (their stream restarted): what else drew from it (as many
    // times as frames came, or a chip somewhere) leaves them as they were
    markSeed(stressSerial * 2654435761u + 1u);
    int made = 0;
    for (int i = 0; i < count; i++)
    {
        // Permute the 64 x 64 lattice so that the newest marks cover the whole area (on a wall: 6 units apart across
        // it, 2 up it from 32 below the eyes).
        const unsigned  k      = (stressSerial++ * 109u) & 4095u;
        const glm::vec3 across = r * (6.f * (static_cast<float>(k >> 6u) - 31.5f));
        glm::vec3 from = wall ? origin + across + glm::vec3{0.f, 0.f, 2.f * static_cast<float>(k & 63u) - 32.f}
                              : origin + f * (64.f + 6.f * static_cast<float>(k & 63u)) + across + glm::vec3{0.f, 0.f, 24.f};
        float markSize = size;
        if (pile)
        {
            // (stacked: a few units apart, round the spot, as add takes one mark a place in a tenth of a second)
            const bool  stack = kind == Stress::Stack;
            const float turn = static_cast<float>(i) * 2.39996f, out = 2.5f + 0.25f * static_cast<float>(i);
            const float a = stack ? out * za::cos(turn) : random(-1.f, 1.f) * size;
            const float b = stack ? out * za::sin(turn) : random(-1.f, 1.f) * size;
            from          = origin + glm::normalize(f) * (96.f + a) + glm::normalize(r) * b + glm::vec3{0.f, 0.f, 24.f};
            markSize      = size * (stack ? random(0.5f, 1.f) : random(0.4f, 1.f));
        }
        const glm::vec3 to = wall ? from + glm::normalize(f) * 2048.f : from - glm::vec3{0.f, 0.f, 2048.f};
        glm::vec3       where, normal;
        float           fraction;
        if (!hitWorld(from, to, where, normal, fraction))
        {
            continue;
        }
        MarkOptions o;
        Mark        mark = Mark::Splatter;
        if (kind == Stress::Pool || kind == Stress::Stack || (kind == Stress::Cluster && (i & 1)))
        {
            mark       = Mark::Pool;
            o.grow     = 6.f;
            o.growFrom = 0.12f;
            o.darken   = 0.5f;
        }
        else if (kind == Stress::Run)
        {
            mark        = Mark::Streak;
            o.along     = glm::vec3{0.f, 0.f, -1.f};
            o.aspect    = 4.f;
            o.grow      = 3.f;
            o.growFrom  = 0.15f;
            o.fromStart = true;
            o.darken    = 0.3f;
        }
        made += place(mark, where, normal, markSize, o);
    }
    return made;
}

void carveTest_f()
{
    if (!cl.worldmodel)
    {
        Con_Printf("vr_decal_carve_test: enter a map first\n");
        return;
    }
    // The head (in VR; else the view as last drawn).
    const hands::State& hs = hands::current();
    glm::vec3           eye{r_refdef.vieworg[0], r_refdef.vieworg[1], r_refdef.vieworg[2]}, f, r, u;
    if (hs.valid)
    {
        eye = hs.head;
        hands::angleVectors(hs.headAngles, f, r, u);
    }
    else
    {
        vec3_t forward, right, up;
        AngleVectors(r_refdef.viewangles, forward, right, up);
        f = {forward[0], forward[1], forward[2]};
    }
    const char* what = Cmd_Argc() > 1 ? Cmd_Argv(1) : "";

    // The view moved to look at the last marks laid: head-on from `dist` along their surface's normal, or grazing (15
    // degrees over it, from their left), through setpos (and the mock headset's look, vr_mock_look).
    if (!q_strcasecmp(what, "look"))
    {
        if (glm::dot(carveTestNormal, carveTestNormal) == 0.f || cl.viewentity <= 0 || cl.viewentity >= cl.num_entities)
        {
            Con_Printf("vr_decal_carve_test look head|graze [dist]: lay some first\n");
            return;
        }
        const bool      graze = Cmd_Argc() > 2 && !q_strcasecmp(Cmd_Argv(2), "graze");
        const float     dist  = Cmd_Argc() > 3 ? za::clamp(Q_atof(Cmd_Argv(3)), 8.f, 1024.f) : 40.f;
        const glm::vec3 n = carveTestNormal, side = carveTestAcross;
        constexpr float s15 = 0.258819f, c15 = 0.965926f;
        // (head-on: 10 degrees from the normal, so that a floor's view keeps its yaw)
        const glm::vec3 to = carveTestCentre + (graze ? n * s15 - side * c15 : glm::normalize(n - side * 0.176f)) * dist;
        const glm::vec3 d     = glm::normalize(carveTestCentre - to);
        const float     yaw   = za::atan2(d.y, d.x) * (180.f / 3.14159265f);
        const float     pitch = -za::atan2(d.z, glm::length(glm::vec2{d.x, d.y})) * (180.f / 3.14159265f);
        const auto&     e     = cl_entities[cl.viewentity];
        const glm::vec3 o     = to - (eye - geom::vec(e.origin)); // (the eye's height over it)
        Cbuf_InsertText(va("vr_mock_look %.2f 0; setpos %.2f %.2f %.2f 0 %.2f 0\n", pitch, o.x, o.y, o.z, yaw));
        return;
    }

    const bool melee   = !q_strcasecmp(what, "melee"); // (the melee marks: vr_decal_melee)
    const int  lattice = melee ? 0 : za::clamp(atoi(what), 0, 64);
    glm::vec3  centre, n;
    float      fraction;
    if (!hitWorld(eye, eye + f * 1024.f, centre, n, fraction))
    {
        Con_Printf("vr_decal_carve_test: no surface ahead\n");
        return;
    }
    // On the surface: `up` its upward way (a floor's: away from the eye), `across` to the right.
    glm::vec3 upward       = za::fabs(n.z) < 0.7f ? glm::vec3{0.f, 0.f, 1.f} : f;
    upward                 = glm::normalize(upward - n * glm::dot(upward, n));
    const glm::vec3 across = glm::cross(upward, n);
    carveTestCentre        = centre;
    carveTestNormal        = n;
    carveTestAcross        = across;
    markSeed(carveTestSerial * 2654435761u + 7u);
    if (!q_strcasecmp(what, "pit"))
    {
        // The drill's pit (vr_drill_pit) as its drill lays it. `pit row`: five in a row 28 units apart, at 0, 25, 50,
        // 75 and 99% of the hold, each turned on from the last; `pit <progress 0..1> [spin, radians]`: one, changed
        // in place by the next call from the same view.
        const float size = 2.f * za::max(1.f, vr_drill_bore_radius.value) * za::clamp(vr_drill_pit_size.value, 0.1f, 1.f);
        const float depth = za::max(0.f, vr_drill_pit_depth.value);
        const float from  = za::clamp(vr_drill_pit_from.value, 0.05f, 1.f);
        const auto  pit   = [&](int key, float a, float progress, float spin)
        {
            const glm::vec3 p = centre + across * a;
            glm::vec3       where, normal;
            float           fr;
            if (hitWorld(p + n * 8.f, p - n * 16.f, where, normal, fr))
            {
                (void)drillPit(key, where, normal, size, depth, from + (1.f - from) * za::clamp(progress, 0.f, 1.f), spin);
            }
        };
        if (Cmd_Argc() > 2 && !q_strcasecmp(Cmd_Argv(2), "row"))
        {
            constexpr float steps[5]{0.f, 0.25f, 0.5f, 0.75f, 0.99f};
            for (int i = 0; i < 5; i++)
            {
                pit(-10 - i, static_cast<float>(i - 2) * 28.f, steps[i], static_cast<float>(i) * 0.9f);
            }
        }
        else
        {
            pit(-9, 0.f, Cmd_Argc() > 2 ? Q_atof(Cmd_Argv(2)) : 1.f, Cmd_Argc() > 3 ? Q_atof(Cmd_Argv(3)) : 0.f);
        }
        Con_Printf("vr_decal_carve_test pit: %d pits held, %lld laid\n", drillPits(), drillPitsLaid());
        return;
    }
    const auto at = [&](Impact kind, float a, float b)
    {
        const glm::vec3 p = centre + across * a + upward * b;
        glm::vec3       where, normal;
        float           fr;
        return hitWorld(p + n * 8.f, p - n * 16.f, where, normal, fr) && impactMark(kind, where, normal);
    };
    int made = 0;
    if (melee)
    {
        // (below)
    }
    else if (!q_strcasecmp(what, "blast"))
    {
        made += at(Impact::Blast, 0.f, 0.f); // (one blast's crater in the middle)
    }
    else if (lattice > 0)
    {
        // A lattice 12 units apart, 16 across, pellets, nails and super nails in turn, continued by the next call (each
        // call 64 at most: add's limit a frame).
        constexpr Impact kinds[] = {Impact::Pellet, Impact::Nail, Impact::SuperNail};
        for (int i = 0; i < lattice; i++, carveTestSerial++)
        {
            const float a = 12.f * (static_cast<float>(carveTestSerial % 16u) - 7.5f);
            const float b = 12.f * (static_cast<float>(carveTestSerial / 16u) - 6.f);
            made += at(kinds[carveTestSerial % 3u], a, b);
        }
    }
    else
    {
        // Pellets in a row, nails and super nails under them, lava nails under those, a blast's crater to the right.
        for (int i = 0; i < 5; i++)
        {
            made += at(Impact::Pellet, -36.f + 9.f * static_cast<float>(i), 14.f);
        }
        for (int i = 0; i < 3; i++)
        {
            made += at(Impact::Nail, -36.f + 10.f * static_cast<float>(i), 0.f);
        }
        for (int i = 0; i < 2; i++)
        {
            made += at(Impact::SuperNail, -4.f + 12.f * static_cast<float>(i), 0.f);
        }
        made += at(Impact::LavaNail, -32.f, -14.f);
        made += at(Impact::LavaSuperNail, -16.f, -14.f);
        made += at(Impact::Blast, 40.f, 0.f);
    }
    if (melee)
    {
        const auto blow = [&](MeleeMark kind, float a, float b, const glm::vec3& line, float damage)
        {
            const glm::vec3 p = centre + across * a + upward * b;
            glm::vec3       where, normal;
            float           fr;
            return hitWorld(p + n * 8.f, p - n * 16.f, where, normal, fr) && meleeMark(kind, where, normal, line, damage);
        };
        const char* only  = Cmd_Argc() > 2 ? Cmd_Argv(2) : "";
        const int   count = za::clamp(atoi(only), 0, 64);
        if (!q_strcasecmp(only, "blunt"))
        {
            // Dents of 10, 20 and 40 damage in a row (close-ups).
            for (int i = 0; i < 3; i++)
            {
                made += blow(MeleeMark::Blunt,
                             -14.f + 13.f * static_cast<float>(i) + 2.f * static_cast<float>(i * i),
                             0.f,
                             glm::vec3{0.f},
                             10.f * static_cast<float>(1 << i));
            }
        }
        else if (!q_strcasecmp(only, "slash"))
        {
            made += blow(MeleeMark::Slash, 0.f, 0.f, across + upward * 0.3f, 20.f); // one slash (close-ups)
        }
        else if (count > 0)
        {
            // A lattice of dents and slashes 20 units apart, 8 across, continued by the next call.
            for (int i = 0; i < count; i++, carveTestSerial++)
            {
                const float a = 20.f * (static_cast<float>(carveTestSerial % 8u) - 3.5f);
                const float b = 20.f * (static_cast<float>(carveTestSerial / 8u % 8u) - 3.5f);
                made += carveTestSerial % 2u ? blow(MeleeMark::Slash, a, b, across + upward * 0.4f, 20.f)
                                             : blow(MeleeMark::Blunt, a, b, glm::vec3{0.f}, 20.f);
            }
        }
        else
        {
            // Dents of 10, 20 and 40 damage over a slash across (20), a slanting one and an axe's chop (30) under it, a
            // stab and a slash up at the sides.
            for (int i = 0; i < 3; i++)
            {
                made += blow(MeleeMark::Blunt,
                             -16.f + 15.f * static_cast<float>(i) + 2.f * static_cast<float>(i * i),
                             14.f,
                             glm::vec3{0.f},
                             10.f * static_cast<float>(1 << i));
            }
            made += blow(MeleeMark::Slash, 0.f, 0.f, across, 20.f);
            made += blow(MeleeMark::Slash, -10.f, -14.f, across + upward, 20.f);
            made += blow(MeleeMark::Chop, 12.f, -14.f, across, 30.f);
            made += blow(MeleeMark::Stab, -26.f, 2.f, upward, 20.f);
            made += blow(MeleeMark::Slash, 28.f, -4.f, upward, 20.f);
        }
    }
    Con_Printf(
        "vr_decal_carve_test: %d marks laid round %.1f %.1f %.1f (normal %.2f %.2f %.2f), %.0f units ahead of %.1f %.1f "
        "%.1f along %.2f %.2f %.2f\n",
        made,
        centre.x,
        centre.y,
        centre.z,
        n.x,
        n.y,
        n.z,
        fraction * 1024.f,
        eye.x,
        eye.y,
        eye.z,
        f.x,
        f.y,
        f.z);
}

void stress_f()
{
    if (!cl.worldmodel || cl.viewentity <= 0 || cl.viewentity >= cl.num_entities)
    {
        Con_Printf("vr_decal_stress: enter a map first\n");
        return;
    }
    const int   count = Cmd_Argc() > 1 ? za::clamp(atoi(Cmd_Argv(1)), 1, 64) : 64;
    const float size  = Cmd_Argc() > 2 ? za::clamp(Q_atof(Cmd_Argv(2)), 1.f, 256.f) : 64.f;
    const char* name  = Cmd_Argc() > 3 ? Cmd_Argv(3) : "splatter";
    Stress      kind  = Stress::Splatter;
    if (!q_strcasecmp(name, "pool"))
    {
        kind = Stress::Pool;
    }
    else if (!q_strcasecmp(name, "wall"))
    {
        kind = Stress::Wall;
    }
    else if (!q_strcasecmp(name, "run"))
    {
        kind = Stress::Run;
    }
    else if (!q_strcasecmp(name, "stack"))
    {
        kind = Stress::Stack;
    }
    else if (!q_strcasecmp(name, "cluster"))
    {
        kind = Stress::Cluster;
    }
    else if (q_strcasecmp(name, "splatter"))
    {
        Con_Printf("vr_decal_stress [count] [size] [splatter|pool|wall|run|stack|cluster]: unknown kind %s\n", name);
        return;
    }
    const int made = stressMarks(count, size, kind);
    Con_DPrintf("vr_decal_stress: %d of %d marks, size %.0f, %s\n", made, count, size, name);
}

void at_f()
{
    if (Cmd_Argc() < 7 || !cl.worldmodel)
    {
        Con_Printf(
            "vr_decal_at x y z dx dy dz [blood|hole|scorch|pool] [size] [delay]: a mark where the line meets a surface "
            "(shown `delay` seconds later, as the gore's flying blood)\n");
        return;
    }
    const glm::vec3  from{Q_atof(Cmd_Argv(1)), Q_atof(Cmd_Argv(2)), Q_atof(Cmd_Argv(3))};
    const glm::vec3  dir{Q_atof(Cmd_Argv(4)), Q_atof(Cmd_Argv(5)), Q_atof(Cmd_Argv(6))};
    const char*      name = Cmd_Argc() > 7 ? Cmd_Argv(7) : "blood";
    const DecalsKind kind = !q_strcasecmp(name, "hole")     ? Hole
                            : !q_strcasecmp(name, "scorch") ? Scorch
                            : !q_strcasecmp(name, "pool")   ? Pool
                                                            : Blood;
    const float      size = Cmd_Argc() > 8 ? Q_atof(Cmd_Argv(8)) : 24.f;
    glm::vec3        where, normal;
    float            f;
    if (glm::dot(dir, dir) < 1e-6f || !hitWorld(from, from + glm::normalize(dir) * 512.f, where, normal, f))
    {
        Con_Printf("vr_decal_at: nothing there\n");
        return;
    }
    // Its turn and cell from its arguments (the marks' stream: the same mark each run, whatever ran before it).
    unsigned seed = 2166136261u;
    for (const char* c = Cmd_Args(); c && *c; c++)
    {
        seed = (seed ^ static_cast<unsigned char>(*c)) * 16777619u;
    }
    markSeed(seed);
    MarkOptions o;
    o.delay           = Cmd_Argc() > 9 ? za::max(0.f, static_cast<float>(Q_atof(Cmd_Argv(9)))) : 0.f;
    const bool made   = add(kind, where, normal, size, o);
    int        entity = 0;
    (void)worldtrace::world(from, from + glm::normalize(dir) * 512.f, true, true, 0, 0, &entity);
    Con_Printf("vr_decal_at: %s at %.1f %.1f %.1f (normal %.2f %.2f %.2f), entity %d (%s); %d marks on brush entities\n",
               made ? "laid" : "none",
               where.x,
               where.y,
               where.z,
               normal.x,
               normal.y,
               normal.z,
               entity,
               entity > 0 && cl_entities[entity].model ? cl_entities[entity].model->name : "-",
               static_cast<int>(entityDecals.size()));
}

void count_f()
{
    int kinds[KindCount]{};
    for (za::SizeT k = 0; k < decals.size(); k++)
    {
        const Decal& d    = decals[k];
        int          kind = KindCount - 1;
        while (kind > 0 && d.cell < firstCell[kind])
        {
            kind--;
        }
        kinds[kind]++;
    }
    int showing = 0, onBrushes = 0, carved = 0, nailShaped = 0, craters = 0, dents = 0, grooves = 0, rims = 0;
    for (za::SizeT k = 0; k < decals.size(); k++)
    {
        const Decal& d = decals[k];
        showing += d.depth > 0.f ? 1 : 0;
        onBrushes += d.depth > 0.f && d.brush != 0 ? 1 : 0;
        carved += d.carve.x > 0.f ? 1 : 0;
        nailShaped += d.carve.x > 0.f && d.carve.w >= 2.f && d.carve.w < 4.f ? 1 : 0;
        craters += d.carve.x > 0.f && d.carve.w >= 4.f && d.carve.w < 6.f ? 1 : 0;
        dents += d.carve.x > 0.f && d.carve.w >= 6.f && d.carve.w < 8.f ? 1 : 0;
        grooves += d.carve.x > 0.f && d.carve.w >= 8.f && d.carve.w < rimShape ? 1 : 0;
        rims += d.carve.w == rimShape ? 1 : 0;
    }
    Con_Printf(
        "%d decals: %d blood, %d drops, %d scorch, %d chips, %d splatters, %d streaks, %d pools, %d splotches, %d "
        "scuffs, %d footprints, %d handprints, %d smears, %d flows\n",
        static_cast<int>(decals.size()),
        kinds[Blood],
        kinds[BloodDrop],
        kinds[Scorch],
        kinds[Hole] + kinds[GlassWeb],
        kinds[Splatter],
        kinds[Streak],
        kinds[Pool],
        kinds[Splotch],
        kinds[Scuff],
        kinds[Footprint],
        kinds[Handprint],
        kinds[Smear],
        kinds[Flow]);
    Con_Printf(
        "%d carved (vr_decal_carve %g, style %g): %d pits, %d nail holes, %d blast craters, %d melee dents, %d "
        "blade grooves\n",
        carved,
        vr_decal_carve.value,
        vr_decal_carve_style.value,
        carved - nailShaped - craters - dents - grooves - rims,
        nailShaped,
        craters,
        dents,
        grooves);
    if (Cmd_Argc() > 1 && !q_strcasecmp(Cmd_Argv(1), "verify_rims"))
    {
        // Test the incremental bake against an independent rebuild of the same visible records.
        RimField   full;
        const bool match = full.update(true) && full.matches(rimField) && rimField.uploaded();
        Con_Printf("breach rim verification: %s\n", match ? "matched full bake" : "no match");
    }
    Con_Printf("%d breach rim strips\n", rims);
    if (rims)
        Con_Printf("breach rim tiles: %d strips in %d tiles\n",
                   static_cast<int>(rimField.order.size()),
                   rimField.words.empty()
                       ? 0
                       : static_cast<int>(
                             (rimField.words.size() - RimField::buckets) / RimField::stride - rimField.vacant.size()));
    Con_Printf(
        "decals laid: %d (%d on runtime brushes; the rest removed in place); %lld baked at once, never live "
        "(the flamethrowers' scorches)\n",
        showing,
        onBrushes,
        bakedAtOnce);
    Con_Printf("ragdoll limbs flung: %d frames bled a trail, %d spared (an unwounded live one's)\n", limbsBled, limbsSpared);
    Con_Printf("%d marks on brush entities (vr_decal_entities %g), %d vertices drawn for them last\n",
               static_cast<int>(entityDecals.size()),
               vr_decal_entities.value,
               static_cast<int>(entityVertices.size()));
    Con_Printf(
        "drawn in the world's shader, following its parallax (vr_parallax %g, depth %g, "
        "texture heights %s): %d marks, %d grid entries, made %lld times so far\n",
        vr_parallax.value,
        vr_parallax_depth.value,
        TexMgr_IndexedSmooth() ? "on" : "only replacement textures' (vr_texture_smooth 2 for Quake's)",
        static_cast<int>(worldDecals.size()),
        static_cast<int>(worldGridBuffer.size / sizeof(za::U32)),
        worldBuilds);
    za::U32 occupied = 0, full = 0, largest = 0, longest = 0;
    za::Vector<za::U32> counts; // each bucket's marks (all of them: the grid lists them while each of a mark's has room)
    counts.assign(worldGrid.empty() ? 0u : (worldGrid[0] & worldMaskBits) + 1u, 0u);
    for (za::SizeT k = 0; k < decals.size(); k++)
    {
        if (!worldGrid.empty() && decals[k].bucketsMask == worldGrid[0]) // (hashed for the last grid made)
        {
            for (const za::U32 b : decals[k].buckets)
            {
                counts[b]++;
            }
        }
    }
    for (za::SizeT b = 0; b < counts.size(); b++)
    {
        occupied += counts[b] > 0;
        full += counts[b] > worldBucketMarks;
        largest = za::max(largest, counts[b]);
        longest = za::max(longest, worldGrid[1 + b] & 255u);
    }
    const za::U32 listed = worldGrid.empty() ? 0u
                                             : static_cast<za::U32>(worldGrid.size()) - (worldGrid[0] & worldMaskBits) - 3u;
    Con_Printf(
        "world decal grid: cells of %d units, %d buckets, %u occupied, %u over %u marks (%u marks left out whole), %u the most "
        "in one, %u the longest list; %u listed (the cells reaching each mark); %.1f KB marks, %.1f KB grid\n",
        worldGrid.empty() ? 0 : static_cast<int>(worldGrid[0] >> 24),
        static_cast<int>(counts.size()),
        occupied,
        full,
        worldBucketMarks,
        worldLeftOut,
        largest,
        longest,
        listed,
        static_cast<double>(worldDecals.size() * sizeof(WorldDecal)) / 1024.0,
        static_cast<double>(worldGridBuffer.size) / 1024.0);
    Con_Printf("last world grid upload: %u bytes\\n", static_cast<unsigned>(rimField.uploadedBytes));
    const qmodel_t* wm = cl.worldmodel;
    Con_Printf("world decal reach: %u of %d world faces walk the marks\n", worldReachFaces, wm ? wm->nummodelsurfaces : 0);
    gore::count();
}

void atlas_f()
{
    // As the marks look on a mid grey wall: grey * (colour + 1 - alpha), the texels premultiplied.
    const za::Vector<unsigned char> rgba = buildAtlas();
    za::Vector<unsigned char>       out(static_cast<za::SizeT>(atlasWidth) * atlasHeight * 3);
    for (za::SizeT i = 0; i < out.size() / 3; i++)
    {
        const float dim = rgba[i * 4 + 3] / 255.f;
        for (int c = 0; c < 3; c++)
        {
            const float f  = rgba[i * 4 + c] / 255.f + 1.f - dim;
            out[i * 3 + c] = static_cast<unsigned char>(za::clamp(f * 0.6f, 0.f, 1.f) * 255.f + 0.5f);
        }
    }
    const char* name = "decal_atlas.png";
    if (Image_WritePNG(name, out.data(), atlasWidth, atlasHeight, 24, false))
    {
        Con_Printf("Wrote %s/%s (%d x %d cells: blood, drops, scorches, chips, splatters, streaks, pools, splotches)\n",
                   com_gamedir,
                   name,
                   cellsPerRow,
                   cellRows);
    }
}

void init()
{
    if (!atlasTexels.valid() && !atlas)
    {
        atlasTexels = jobs::async(buildAtlas);
    }
}

void prepare()
{
    if (!atlas && vr_decals.value)
    {
        makeAtlas();
    }
    // Reserve room for the spatial index of each world mark.
    const int max = static_cast<int>(vr_decal_max.value);
    if (vr_decals.value && max > 0)
    {
        if (decals.capacity() != static_cast<za::SizeT>(max))
        {
            decals.setCapacity(static_cast<za::SizeT>(max));
        }
        // Start with room for a short fight. Larger grids still grow with the number of cells in use.
        const za::SizeT marks   = za::min<za::SizeT>(decals.capacity(), 64);
        const za::SizeT buckets = 2 * marks * slotBuckets;
        holes.reserve(128); // Bullet sprites stay in the entity list independently of the decal ring.
        worldDecals.reserve(marks);
        worldMarkListed.reserve(marks);
        bakedNow.reserve(marks);
        worldBucketStamp.reserve(buckets);
        worldGrid.reserve(1 + buckets + buckets / 2);
        decalsScratch.tris.reserve(24);
        decals.forEachSlot([](Decal& d) { d.buckets.reserve(slotBuckets); });
    }
}

void clear()
{
    decals.clear();
    decalsScratch.rims.clear();
    entityDecals.clear();
    bloodLive  = false;
    dropCount  = 0;
    worldDirty = true;
    pitsDirty  = false;
    pitEnd     = 0;
    gibs.clear();
    holes.clear();
    worldReachBits.carved.clear();
    // What the spots marked have taken (a stack of scorches or burns, a blow just now), and the limbs seen, with them.
    for (glm::vec3& at : flameHits)
    {
        at = glm::vec3{1e9f};
    }
    for (glm::vec3& at : burnHits)
    {
        at = glm::vec3{1e9f};
    }
    for (RecentMelee& blow : recentMelee)
    {
        blow = RecentMelee{};
    }
    limbs.clear();
    gore::clear();
    permdecals::clear(); // (and those baked for good)
}

namespace
{
// Forgotten when the client's state is cleared (vr_mem.hpp's resets): the decals, gore and baked marks.
mem::Reset decalsClientStateReset{"decals", mem::ResetEvent::ClientWorld, mem::ResetPhase::State, &clear};
} // namespace

// A mark laid on brush `id` (one on several brushes: if its middle is in lo..hi).
[[nodiscard]] bool onBrush(const Decal& d, int id, const glm::vec3& lo, const glm::vec3& hi)
{
    return d.depth > 0.f &&
           (d.brush == id ||
            (d.brush == -1 && !glm::any(glm::lessThan(d.centre, lo)) && !glm::any(glm::greaterThan(d.centre, hi))));
}

int countOn(int id, const glm::vec3& lo, const glm::vec3& hi)
{
    int n = 0;
    for (za::SizeT k = 0; k < decals.size(); k++)
    {
        n += onBrush(decals[k], id, lo, hi) ? 1 : 0;
    }
    return n;
}

void removeOn(int id, const glm::vec3& lo, const glm::vec3& hi)
{
    for (za::SizeT k = 0; k < decals.size(); k++)
    {
        Decal& d = decals[k];
        if (!onBrush(d, id, lo, hi))
        {
            continue;
        }
        // Gone in place (its ring slot kept: the ring only loses its oldest): no area or depth.
        d.u = d.v = glm::vec3{0.f};
        d.depth   = 0.f;
        d.buckets.clear();
        d.bucketsMask = 0;
        d.reach.clear();
        d.reachOf  = 0;
        worldDirty = true;
    }
}

// Decals on the walls (vr_memstats).
int liveCount()
{
    return static_cast<int>(decals.size());
}

long long laidCountImpl()
{
    return pushedEver + bakedAtOnce;
}

void liveStamps(za::Vector<permdecals::Stamp>& out)
{
    out.clear();
    for (za::SizeT k = 0; k < decals.size(); k++)
    {
        const Decal& d = decals[k];
        if (!d.permTried && d.depth > 0.f && layerShows(d))
        {
            out.pushBack(stampOf(d));
        }
    }
}

// A ragdoll's limb (vr_ragdoll.cpp, every frame it is drawn: `key` its entity's and the limb's), its end at `at`: flung
// faster than limbBleedSpeed, it leaves a blood trail and drops on the floor as a gib does (vr_ragdoll_blood; the gibs'
// density, vr_gib_blood_trail; fewer drops).
void limbTrail(int key, const glm::vec3& at, bool bleeds)
{
    if (bloodflow::smearEnabled())
    {
        bloodflow::trackMover(bloodflow::moverKey(bloodflow::MoverKind::Limb, key), at, bleeds, 8.f);
    }
    if (!vr_ragdoll_blood.value || !vr_gib_blood.value || !cl.worldmodel)
    {
        return;
    }
    if (host_framecount - limbsPrunedFrame > 100 || host_framecount < limbsPrunedFrame)
    {
        limbsPrunedFrame = host_framecount;
        erase_if(limbs, [](const auto& kv) { return cl.time - kv.second.seen > 1.0 || cl.time < kv.second.seen; });
    }
    Limb&       l  = limbs[key];
    const float dt = static_cast<float>(cl.time - l.seen);
    if (dt > 0.25f || dt < 0.f || glm::distance(l.at, at) > 128.f)
    {
        l           = Limb{};
        l.at        = at;
        l.seen      = cl.time;
        l.dropsLeft = limbDrops;
        return;
    }
    const float travelled = glm::distance(l.at, at);
    const float density   = za::clamp(vr_gib_blood_trail.value, 0.f, 4.f);
    if (!bleeds && dt > 0.f && travelled / dt > limbBleedSpeed)
    {
        limbsSpared++;
    }
    else if (dt > 0.f && travelled > 0.01f && travelled / dt > limbBleedSpeed && density > 0.f)
    {
        const glm::vec3 dir = (at - l.at) / travelled;
        limbsBled++;
        if (particles::enabled())
        {
            along(l.at, at, 2.f * gibTrailSpacing / density, l.sinceTrail, 12, [&](const glm::vec3& p) {
                particles::spawn(p, dir, particles::Preset::BloodTrail, 1);
            });
        }
        if (vr_decals.value && l.dropsLeft > 0)
        {
            along(l.at,
                  at,
                  3.f * gibDropSpacing / density,
                  l.sinceDrop,
                  za::min(1, l.dropsLeft),
                  [&](const glm::vec3& p)
            {
                drip(p);
                l.dropsLeft--;
            });
        }
    }
    l.at   = at;
    l.seen = cl.time;
}

} // namespace qvr::decals

// cl_tent.c: Quake's own wall hits and explosions (vr_api.h's QVR_DECAL_TE_*), each its own carved mark.
extern "C" void VR_DecalTempEntity(int what, const float* pos)
{
    using namespace qvr::decals;
    if (!qvr::vr_decals.value || !cl.worldmodel)
    {
        return;
    }
    const glm::vec3 p{pos[0], pos[1], pos[2]};
    Impact          impact = Impact::Pellet;
    switch (what)
    {
        case QVR_DECAL_TE_EXPLOSION:
            impact = Impact::Blast;
            break;
        case QVR_DECAL_TE_SPIKE:
            impact = lavaNailNear(p) ? Impact::LavaNail : Impact::Nail;
            break;
        case QVR_DECAL_TE_SUPERSPIKE:
            impact = lavaNailNear(p) ? Impact::LavaSuperNail : Impact::SuperNail;
            break;
        case QVR_DECAL_TE_MONSTERSPIKE:
            impact = Impact::MonsterSpike;
            break;
        default:
            break;
    }
    impactAt(impact, p, glm::vec3{0.f});
}

// CL_RelinkEntities, every frame for each entity: Hipnotic's bullet holes (progs/s_bullet.spr, the
// QC leaves one where each bullet and nail hits the world) are low-resolution sprites; with
// decals on, each becomes a chip instead (once, when it first shows up) and the sprite is not
// drawn. Nonzero if it is not to be drawn.
extern "C" int VR_BulletHoleSprite(int ent)
{
    using namespace qvr;
    using namespace qvr::decals;

    const entity_t& e = cl_entities[ent];
    if (!e.model || e.model->type != mod_sprite || !modelmeta::is(e.model, modelmeta::Id::BulletDecal) ||
        !(cl.protocolflags & PRFL_QUAKEVR) || !vr_decals.value || !cl.worldmodel)
    {
        return 0;
    }

    // Forgotten when the slot holds something else.
    if (host_framecount - holesPrunedFrame > 100 || host_framecount < holesPrunedFrame)
    {
        holesPrunedFrame = host_framecount;
        erase_if(holes, [](const auto& kv) { // (ankerl's, by ADL: std::erase_if's for its maps)
            const qmodel_t* m = kv.first < cl.num_entities ? cl_entities[kv.first].model : nullptr;
            return !m || !modelmeta::is(m, modelmeta::Id::BulletDecal);
        });
    }

    const glm::vec3 o{e.origin[0], e.origin[1], e.origin[2]};
    const auto      it = holes.find(ent);
    if (it == holes.end() || glm::distance(it->second, o) > 0.5f)
    {
        holes[ent] = o;
        chip(o);
    }
    return 1;
}

// CL_RelinkEntities, every frame for each gib and head (flying, sliding, lying, carried): Quake VR's
// blood trail behind it while it moves, drops on the floor under it (a trail that stays), and a
// splat and a spurt of blood where it hits a wall or the floor. A hit is seen in the positions the
// server sends: the velocity between the last two turning more than gravity turns it. Nonzero if
// Quake VR's particles drew the trail (Quake's is not drawn then).
extern "C" int VR_GibTrail(int ent, int zombie)
{
    using namespace qvr;
    using namespace qvr::decals;
    QVR_PROFILE("gib trail");
    if (!vr_gib_blood.value || ent <= 0 || ent >= cl.num_entities || !cl.worldmodel)
    {
        return 0;
    }
    const entity_t& e = cl_entities[ent];
    const glm::vec3 o{e.origin[0], e.origin[1], e.origin[2]};
    const bool brain = modelmeta::has(e.model, modelmeta::Trait::GibBrain); // a brain chunk: small, a small gib's blood
    const float share = bloodflow::pieceShare(e, ent);
    if (bloodflow::smearEnabled())
    {
        // (The same mover as the bloodflow scan's, as wide: one smear, not one of each.)
        bloodflow::trackMover(bloodflow::moverKey(bloodflow::MoverKind::Entity, ent), o, true, 12.f, &e);
    }

    // Forgotten when not seen for a second.
    if (host_framecount - gibsPrunedFrame > 100 || host_framecount < gibsPrunedFrame)
    {
        gibsPrunedFrame = host_framecount;
        erase_if(gibs, [](const auto& kv) { return cl.time - kv.second.seen > 1.0 || cl.time < kv.second.seen; });
    }

    // A new one (or a new gib in the slot, or a teleport): from here.
    Gib& g = gibs[ent];
    if (g.model != e.model || cl.time - g.seen > 0.25 || cl.time < g.seen || glm::distance(g.origin, o) > 128.f)
    {
        g           = Gib{};
        g.model     = e.model;
        g.origin    = o;
        g.msgTime   = e.msgtime;
        g.dropsLeft = brain ? gibDrops / 4 : gibDrops;
        g.pools     = brain ? 2 : 0; // (none under a brain chunk)
    }

    // A new position from the server: its velocity since the one before, and whether the world
    // turned it (a bounce, a landing, a wall).
    const double dt = cl.mtime[0] - cl.mtime[1];
    if (e.msgtime != g.msgTime && dt > 0.001)
    {
        g.msgTime = e.msgtime;
        const glm::vec3 p0{e.msg_origins[0][0], e.msg_origins[0][1], e.msg_origins[0][2]};
        const glm::vec3 p1{e.msg_origins[1][0], e.msg_origins[1][1], e.msg_origins[1][2]};
        const glm::vec3 v = (p0 - p1) / static_cast<float>(dt);
        if (g.moving && glm::length(g.velocity) > gibSplatSpeed && cl.time - g.splatTime > 0.15)
        {
            const glm::vec3 change = v - (g.velocity - glm::vec3{0.f, 0.f, sv_gravity.value * static_cast<float>(dt)});
            if (glm::length(change) > gibSplatSpeed)
            {
                g.splatTime = cl.time;
                splat(p1, p0, g.velocity, change, za::max(0.4f, za::sqrt(share))); // (a small piece's splash is small)
            }
        }
        g.velocity = v;
        g.moving   = true;
    }

    // The trail, where it went since the last frame (a zombie's gibs bleed less).
    const float density   = za::clamp(vr_gib_blood_trail.value, 0.f, 4.f) * (zombie ? 0.5f : 1.f);
    const bool  ours      = particles::enabled();
    const float travelled = glm::distance(g.origin, o);
    if (density > 0.f && travelled > 0.01f)
    {
        if (g.moving && !zombie && glm::length(g.velocity) > 65.f)
        {
            bloodstream::gibTrailRibbon(ent, o, g.velocity);
        }
        const glm::vec3 dir = (o - g.origin) / travelled;
        if (ours)
        {
            along(g.origin, o, gibTrailSpacing / density, g.sinceTrail, 24, [&](const glm::vec3& p) {
                particles::spawn(p, dir, particles::Preset::BloodTrail, 1);
            });
        }
        if (vr_decals.value && g.dropsLeft > 0)
        {
            along(g.origin,
                  o,
                  gibDropSpacing / density,
                  g.sinceDrop,
                  za::min(4, g.dropsLeft),
                  [&](const glm::vec3& p)
            {
                drip(p, za::max(share, 0.15f));
                g.dropsLeft--;
            });
        }
    }

    gorestrands::moved(ent, e, o); // (pulled off what it lay on: strands)

    // At rest (vr_gore): a small pool spreads under it; hanging (nothing under it: stuck to a
    // ceiling or a wall, or held still), it drips.
    if (travelled < 0.05f && vr_decals.value && gore::level() > 0)
    {
        if (g.stillSince <= 0.0)
        {
            g.stillSince = cl.time;
        }
        if (!g.restChecked && cl.time - g.stillSince > 0.3)
        {
            g.restChecked = true;
            gorestrands::rested(ent, e, o);
            glm::vec3   where, normal;
            float       f;
            const float below = (e.model ? za::clamp(-e.model->mins[2], 4.f, 16.f) : 8.f) + 10.f;
            g.hanging         = !hitWorld(o, o - glm::vec3{0.f, 0.f, below}, where, normal, f);
            if (!g.hanging && normal.z > 0.7f && g.pools < 2)
            {
                g.pools++;
                gore::gibRest(where, normal);
            }
        }
        if (g.hanging)
        {
            gore::gibHanging(ent, o);
        }
    }
    else if (travelled >= 0.05f)
    {
        g.stillSince  = 0.0;
        g.restChecked = false;
        g.hanging     = false;
    }
    g.origin = o;
    g.seen   = cl.time;
    return ours;
}

// CL_RelinkEntities, an entity without a trail of Quake's: a brain chunk bleeds as a zombie's gib (its model has no
// trail flag: until 2026-12-21 it landed without a mark).
extern "C" void VR_BrainChunkTrail(int ent, const qmodel_t* m)
{
    if (m && m->type == mod_alias && qvr::modelmeta::has(m, qvr::modelmeta::Trait::GibBrain))
    {
        (void)VR_GibTrail(ent, 1);
    }
}

using namespace qvr;

// R_SetupView (each view): the marks on the world made again for its shader if they came or went (once), and its clock
// (DecalClock: x now on the marks' clock, y vr_decal_life, z 1: on).
extern "C" void VR_DecalsFrame(float clock[4])
{
    using namespace qvr::decals;
    clock[0] = clock[1] = clock[2] = clock[3] = 0.f;
    if (!vr_decals.value || !cl.worldmodel)
    {
        return;
    }
    // Made once a frame, in its first view, for every view of it: marks that come or go during the frame (blood
    // landing in the left eye's particles, the gore's frame in its decals::draw) show in both eyes together, from the
    // next frame (made again in the right eye, they showed there a frame before the left).
    const bool firstView = worldFrame != host_framecount;
    worldFrame           = host_framecount;
    const double life    = expire();
    if (firstView)
    {
        rimFrame();
    }
    if (qvr::decals::decals.empty())
    {
        return;
    }
    if (!atlas)
    {
        makeAtlas();
    }
    if (worldBucketLimit() != worldBucketMarks)
    {
        worldDirty = true; // (vr_decal_bucket_max changed: the grid listed again under it)
    }
    if (worldReachStale())
    {
        worldDirty = true; // (a new map, the vertices made again: the reach found again)
    }
    if (worldDirty && firstView)
    {
        worldDirty = false;
        pitsDirty  = false;
        pitEnd     = 0;
        buildWorld();
    }
    else if (pitsDirty && firstView)
    {
        pitsDirty = false;
        refreshPits();
    }
    if (!atlas || worldDecals.empty())
    {
        return;
    }
    clock[0] = static_cast<float>(cl.time - worldClock);
    clock[1] = static_cast<float>(life);
    // questopt5-14 (r_perf_off 16777216, a measure: the live marks not drawn): the world shader's walk skipped.
    // 2: with no permanent layer to bake them the marks stay live, and darken and dry in their own time (DecalsAt).
    clock[2] = (r_perf_mask & 16777216) ? 0.f : (permdecals::on() ? 1.f : 2.f);
    clock[3] = static_cast<float>(retro::categorySet(retro::Category::Decals)); // their retro set (0 none)
}

// Use the same BSP walk as live marks. A box can only cut a face on a plane
// it straddles. Include one unit of slack for rounding at brush boundaries.
extern "C" const unsigned* VR_WorldCarvedSurfaces(int words)
{
    using namespace qvr::decals;
    const int count = qvr::geomod::boxCount();
    if (!count)
        return nullptr;
    auto& bits = worldReachBits.carved;
    if (worldReachBits.carveVersion != qvr::geomod::version() || bits.size() != static_cast<za::SizeT>(words))
    {
        bits.assign(static_cast<za::SizeT>(words), 0u);
        for (int k = 0; k < count; ++k)
        {
            glm::vec3 lo, hi;
            qvr::geomod::box(k, lo, hi);
            lo -= 1.f;
            hi += 1.f;
            worldReachNode(cl.worldmodel->nodes,
                           &lo.x,
                           &hi.x,
                           [](const mplane_t&) { return true; },
                           [&](unsigned i)
            {
                const msurface_t& s = cl.worldmodel->surfaces[i];
                if (s.mins[0] <= hi.x && s.maxs[0] >= lo.x && s.mins[1] <= hi.y && s.maxs[1] >= lo.y &&
                    s.mins[2] <= hi.z && s.maxs[2] >= lo.z)
                    bits[i >> 5] |= 1u << (i & 31u);
            });
        }
        worldReachBits.carveVersion = qvr::geomod::version();
    }
    return bits.data();
}

// R_WorldMarkSplit (r_world_marksplit.c), after VR_DecalsFrame and VR_PermDecalsFrame: the map's faces with a mark on them,
// a bit a surface: those a live mark reaches (while they are drawn: DecalClock.z), those with a page baked (PermDecals.x).
extern "C" void VR_WorldMarkedSurfaces(unsigned* bits, int words)
{
    using namespace qvr::decals;
    if (r_framedata.decalclock[2] > 0.f)
    {
        const za::Vector<za::U32>& live = worldReachBits.surfaces;
        const bool                 fits = live.size() == static_cast<za::SizeT>(words); // (else: every face)
        for (int i = 0; i < words; i++)
        {
            bits[i] |= fits ? live[static_cast<za::SizeT>(i)] : ~0u;
        }
    }
    if (r_framedata.permdecals[0] > 0.f)
    {
        qvr::permdecals::markedFaces(bits, words);
    }
}

// R_SetupView: the carved marks' settings (DecalCarve, CarveAt in shaders/world/decals.glsl): the depth's multiplier
// (0: off, flat), the rim's, the most steps a ray takes + 128 x the style (vr_decal_carve_style: 0 smooth, 1 retro, 2
// faceted, 3 retro on retro textures' blocks, else smooth), the distance past which they are flat.
extern "C" void VR_DecalCarveFrame(float out[4])
{
    using namespace qvr;
    const bool on = vr_decal_carve.value != 0.f && vr_decals.value != 0.f;
    out[0]        = on ? za::clamp(vr_decal_carve_depth.value, 0.f, 4.f) : 0.f;
    out[1]        = za::clamp(vr_decal_carve_rim.value, 0.f, 4.f);
    const float style = vr_decal_carve_style.value < 0.f ? 3.f : za::clamp(za::floor(vr_decal_carve_style.value), 0.f, 2.f);
    out[2] = za::clamp(za::floor(vr_decal_carve_steps.value), 4.f, 64.f) + 128.f * style;
    out[3] = za::max(vr_decal_carve_fade.value, 16.f);
}

// R_SetupView: wet/glossy blood decal sheen (BloodSheen, shaders/world/world.frag): x permanent min sheen, y fresh max
// sheen, z seconds for live blood to settle from max to min, w enabled.
extern "C" void VR_BloodSheenFrame(float out[4])
{
    using namespace qvr;
    const float master = decals::sheenShown() ? za::clamp(vr_gore_sheen.value, 0.f, 2.f) : 0.f;
    if (master <= 0.f)
    {
        out[0] = out[1] = out[3] = 0.f;
        out[2]                   = 1.f;
        return;
    }
    out[0] = za::clamp(vr_gore_sheen_min.value, 0.f, 2.f) * master;
    out[1] = za::clamp(vr_gore_sheen_max.value, 0.f, 2.f) * master;
    out[2] = za::max(vr_gore_sheen_dry.value, 1.f);
    out[3] = 1.f;
}

// R_SetupView: how much the blood follows the textures' relief (BloodInfo.y, BloodRelief in shaders/world/world.frag).
extern "C" float VR_BloodReliefFrame(void)
{
    return za::clamp(vr_gore_relief.value, 0.f, 2.f);
}

// Once before the round's views, even if it includes portals or both eyes.
extern "C" void VR_DecalBakes_Frame(const r_view_t*, int)
{
    qvr::decals::bakeSettled();
}

extern "C" bool VR_Decals_Gather(r_view_t* v)
{
    using namespace qvr::decals;
    qvr::permdecals::gather(v->set);
    if (r_framedata.decalclock[2] > 0.f && !worldDecals.empty() && atlas)
    {
        v->set.storage[QVK_VS_DECALS]     = qvr::gfx::range(worldDecalBuffer);
        v->set.storage[QVK_VS_DECALGRID]  = qvr::gfx::range(worldGridBuffer);
        v->set.storage[QVK_VS_DECALREACH] = qvr::gfx::range(worldReachBuffer);
        v->set.image[QVK_VI_DECAL_ATLAS]  = atlas;
    }
    return false; // The world's draws read these. There is no separate scene pass.
}
