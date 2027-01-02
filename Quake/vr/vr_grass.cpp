// vr_grass.cpp -- procedural 3D Quake-style instanced grass & underwater kelp with real-time bending.

#include "vr_cache_hash.hpp"
#include "vr_body_queries.hpp"
#include "vr_grass.hpp"
#include "vr_textweaks.hpp"
#include "vr_carve_budget.hpp"
#include "vr_carvedecor.hpp"
#include "vr_geomod.hpp"
#include "vr_portals.hpp"
#include "vr_grassbend.hpp"
#include "vr_grasshands.hpp"
#include "vr_treeboughs.hpp"
#include "vr_grassviews.hpp"
#include "vr_grasssound.hpp"
#include "vr_weather.hpp"
#include "vr_players_iter.hpp"
#include "vr_seat_dispatch.hpp"
#include "vr_grassburn.hpp"
#include "vr_burnfx.hpp"
#include "vr_grasscut.hpp"
#include "vr_grasssurf.hpp"
#include "vr_grassslide_test.hpp"
#include "vr_flatmove.hpp"
#include "vr_mpavatar.hpp"
#include "vr_avatar.hpp"
#include "vr_slide.hpp"

#include "Zancle/Algorithm/Sort.hpp"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/Memcmp.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Concurrency/Atomic.hpp"
#include "Zancle/Container/AnkerlUnorderedDense.hpp"
#include "Zancle/Container/Array.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/Floor.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Pow.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "Zancle/String/String.hpp"

#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/mat4x4.hpp>
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>

#include <stdio.h>

#include "client.h"
#include "cmd.h"
#include "console.h"
#include "gl_model.h"
#include "gl_texmgr.h"
#include "glquake.h"
#include "qvk_programs.h"
#include "r_passes.h"
#include "host.h"
#include "render.h"
#include "sys.h"
#include "world.h"

#include "cvars/vr_cvars_misc_b.hpp"
#include "cvars/vr_cvars_misc_g.hpp"
#include "tunables/vr_tunables_grass.hpp"
#include "vr_api_render.h"
#ifndef QVR_RELEASE
    #include "vr_tunables_api.hpp"
#endif
#include "vr_box3d.hpp"
#include "vr_debris.hpp"
#include "vr_engine_render.hpp"
#include "keys.h"
#include "vr_files.hpp"
#include "vr_geom.hpp"
#include "vr_grassmarks.hpp"
#include "vr_hand.hpp"
#include "vr_hands.hpp"
#include "vr_lighting.hpp"
#include "vr_main.hpp"
#include "vr_physsound.hpp"
#include "vr_mem.hpp"
#include "vr_profile.hpp"
#include "vr_testkit.hpp"
#include "vr_hash.hpp"
#include "vr_jobs.hpp"

namespace qvr::grass
{
namespace
{

// Minimum floor normal Z (~45.5 deg max slope) so vertical walls, ceilings and steep ledges never sprout grass.
constexpr float MIN_FLOOR_NORMAL_Z = 0.70f;
// Coarse world-space XY chunk size in Quake units for frustum & distance culling.
constexpr float CHUNK_SIZE = 256.f;
// Grass streamed round the view (grassstream): chunks grown out to Grass Distance and this margin, freed a chunk past
// it; a frame's growing kept to this budget (ms; at least one chunk a frame), except the chunks this near the view:
// only the one under it (a teleport grows the rest a chunk or so a frame, nearest first: no 10+ ms hitch in VR).
// A chunk's blades are capped (a safety net: a 256 x 256 chunk of turf is about 3k).
constexpr float   STREAM_MARGIN    = 128.f;
constexpr double  STREAM_BUDGET_MS = 1.0;
constexpr float   STREAM_NOW       = 0.f;
constexpr za::U32 MAX_CHUNK_BLADES = 1u << 18;
// The blades grow in tufts (vr_grass_clump blades fanning out of one root), vr_grass_spacing apart on average at
// vr_grass_density 1, in patches with bare floor between (vr_grass_bare: value noise BARE_CELL_SPACINGS spacings wide).
constexpr float BARE_CELL_SPACINGS = 3.5f;
// A tuft's blades root within this share of the blade width of its middle.
constexpr float TUFT_SPREAD = 0.45f;
// Underwater-only seabed textures are slightly sparser than lush land turf.
constexpr float UNDERWATER_SEABED_DENSITY_SCALE = 0.55f;
// Kelp grows in patches on a fraction of the water floor, thinner than land grass (e2m3 had 42.9k kelp blades
// of 45.7k, a carpet over every submerged rock): patches of value noise KELP_PATCH_CELL wide, kelp where the noise
// is above KELP_PATCH_CUT (about a quarter of the floor), and KELP_KEEP of those blades.
constexpr float KELP_PATCH_CELL = 112.f;
constexpr float KELP_PATCH_CUT  = 0.62f;
constexpr float KELP_KEEP       = 0.55f;
// Swamp, bog and mud floors (id's wswamp*) sparser than turf: SWAMP_KEEP of their blades.
constexpr float SWAMP_KEEP = 0.45f;
// Grout weeds (grassgrout): in clusters along the lines (value noise this wide, units; the weeds' odds up to
// GROUT_CLUSTER_MOST times inside one), with bare runs where another noise GROUT_BARE_CELL wide is under GROUT_BARE_CUT.
constexpr float GROUT_CLUSTER_CELL = 14.f;
constexpr float GROUT_CLUSTER_MOST = 2.5f;
constexpr float GROUT_BARE_CELL    = 56.f;
constexpr float GROUT_BARE_CUT     = 0.5f;
// vr_grass_grout_show (Debug > Grass: Grout Mask): a stub on every grout-line texel this near the player, lit magenta.
constexpr float GROUT_SHOW_RADIUS = 160.f;

// The tunables and cvars a build reads (buildShape): one changed, the grass is built again.
constexpr za::SizeT SHAPE_COUNT = 18;
// grassunder: a blade's room-over line starts this far over its root (along the floor's normal: off its own floor).
constexpr float COVER_START = 1.f;

constexpr int MAX_IMPULSES      = 16;
constexpr int GRASS_MAX_DLIGHTS = 16;
// A blade's segments at vr_grass_quality 0 (Low); each quality step adds one. The bend curves the whole blade.
constexpr int MIN_SEGMENTS = 2;
// Your body's half width (units round your origin: a player's hull, 16 each way): your feet's spread and size.
constexpr float PLAYER_FOOTPRINT = 16.f;

// How far the grass is drawn (Grass Distance).
[[nodiscard]] float drawDistance()
{
    return za::clamp(vr_grass_distance.value, 250.f, 3600.f);
}

// A blade: 72 bytes, shaders/ambient/grass.vert's 5 instanced attributes (in_posHeight, in_normYaw, in_lightWidth,
// in_floorSeed, in_lightStyles).
struct GrassInstance
{
    glm::vec4 posHeight{0.f}; // xyz: root world pos, w: base blade height
    glm::vec4 normYaw{0.f};   // xyz: outward floor normal, w: yaw (radians; its forward splays out of the tuft)
    glm::vec4 lightWidth{0.f}; // rgb: the floor's lightmap, its styles at 1, a: +half width (land) or -half width (underwater)
    glm::vec4 floorSeed{
        0.f}; // rgb: the floor texel's colour under its tuft, a: the blade's random seed [0, 1), its rank in it (seedWithRank)
    // grassshade: the floor sample's light styles, each style * 256 + its share of the light (0-255; all 0: no
    // styles, the light as it is). The shader scales lightWidth.rgb by the styles' current values (GrassLightStyles).
    za::U16 lightStyles[4]{};
};
static_assert(sizeof(GrassInstance) == 72, "GrassInstance must be 72 bytes (no padding: its bytes are hashed)");
// grasscut: a clipping is drawn as a blade (vr_grasscut.hpp cut::Blade)
static_assert(sizeof(cut::Blade) == sizeof(GrassInstance) &&
                  offsetof(cut::Blade, lightStyles) == offsetof(GrassInstance, lightStyles),
              "a clipping is laid out as a blade");

// A chunk grown and kept while the view is near it (grassstream): its blades in their own buffer.
// Far grass (grassfar): each blade has a rank (0..1): past vr_grass_thin_start only the ranks under a share that falls
// with the distance stand, each blade shrinking into the ground at a distance of its own (GrassSize in the shaders),
// and a chunk's buffer holds its blades in rank order: a far chunk draws its first ones only (thinning::count). A
// tuft's ranks are spread evenly, so every tuft thins before any is gone.
namespace thinning
{
constexpr za::U32 STEPS      = 64;     // a chunk's counts: how many blades have a rank under i / STEPS
constexpr float   FADE_START = 0.8f;   // the last blades end over the reach's last fifth
constexpr float   PACK       = 1024.f; // (the shader's fract(seed * 1024))

// A blade's seed [0, 1) with its rank [0, 1) in its low part (no attribute of its own).
[[nodiscard]] float seedWithRank(const float seed, const float rank)
{
    return (za::floor(seed * PACK) + za::clamp(rank, 0.f, 0.998f)) / PACK;
}

[[nodiscard]] float rankOf(const GrassInstance& b)
{
    const float r = b.floorSeed.a * PACK;
    return r - za::floor(r);
}

// The rank of blade `k` of a tuft's `blades` (`turn`: the tuft's own random share): every other blade first, so the
// ones left still fan out all round.
[[nodiscard]] float tuftRank(const int k, const int blades, const float turn)
{
    const int at = (k & 1) != 0 ? (blades + 1) / 2 + k / 2 : k / 2;
    return (static_cast<float>(at) + turn) / static_cast<float>(blades);
}

// Where the thinning starts and its power (vr_grass_thin_power 0: never, a start past any grass).
[[nodiscard]] float power()
{
    return vr_grass_thin_power.value > 0.f ? za::min(vr_grass_thin_power.value, 8.f) : 1.f;
}

[[nodiscard]] float start()
{
    return vr_grass_thin_power.value > 0.f ? za::max(vr_grass_thin_start.value, 1.f) : 1e6f;
}

// The share of the blades standing `dist` from the eye (1 and over: all of them; the shaders' GrassSize).
[[nodiscard]] float share(const float dist)
{
    return za::pow(start() / za::max(dist, 1.f), power());
}

// A blade's size `dist` from the eye (0: not there, 1 whole): the shaders' GrassSize (shaders/ambient/grass_thin.glsl).
[[nodiscard]] float size(const GrassInstance& b, const float dist)
{
    const auto  smooth = [](const float x) { return x * x * (3.f - 2.f * x); };
    const float reach  = drawDistance();
    const float fade   = reach * FADE_START;
    const float turn   = b.floorSeed.a * 37.31f;
    const float end    = fade + (reach - fade) * (0.4f + 0.6f * (turn - za::floor(turn)));
    const float out    = za::clamp((dist - (end - 0.4f * (reach - fade))) / (0.4f * (reach - fade)), 0.f, 1.f);
    const float up     = za::clamp((share(dist) / za::max(rankOf(b), 0.0001f) - 1.f) / 0.35f, 0.f, 1.f);
    return smooth(up) * (1.f - smooth(out));
}

// How much wider the blades standing at `dist` are.
[[nodiscard]] float wide(const float dist)
{
    return za::clamp(1.175f / za::max(share(dist), 0.001f), 1.f, za::clamp(vr_grass_thin_wide.value, 1.f, 16.f));
}
} // namespace thinning

struct GrassChunk
{
    glm::vec3  mins{0.f};
    glm::vec3  maxs{0.f};
    za::U32    count{0};
    qvk_buffer vbo{};                         // (none: no blades grew on it)
    za::U32    ranked[thinning::STEPS + 1]{}; // its first blades with a rank under i / STEPS (grassfar)
    za::I32    cx{0};                         // its key
    za::I32    cy{0};
};

// The streaming's numbers (vr_grass_info, vr_grass_stream_test).
struct StreamStats
{
    double  lastMs{0.0};      // the last frame's streaming (frees and grows)
    double  mostMs{0.0};      // the most of any frame since the build (or vr_grass_stream_test's start)
    double  mostChunkMs{0.0}; // the slowest chunk grown
    int     lastGrown{0};
    int     lastFreed{0};
    za::U32 grown{0}; // since the build
    za::U32 freed{0};
    int     waiting{0};    // chunks in reach not grown yet (the budget spent)
    za::U32 mostBlades{0}; // the most blades kept at once
    int     mostChunks{0}; // the most chunks kept at once
};

// Mirrors GrassUBO in shaders/ambient/grass.glsl.
struct alignas(16) GrassUbo
{
    glm::vec4 params0{0.f}; // x: time, y: windStrength, z: maxDist, w: heightScale
    glm::vec4 params1{0.f}; // x: fadeStart, y: segments, zw: 0
    glm::vec4 params2{0.f}; // x: numDlights, y: interactOn, z: bend strength, w: lean scale
    glm::vec4 params3{0.f}; // x: gust speed, y: texel size, z: most bend (radians), w: 0
    glm::vec4 look0{0.f};   // x: desaturation, y: brightness, z: tip brightness, w: root brightness
    glm::vec4 look1{0.f};   // x: floor colour mix, y: mottling, z: dark specks, w: contact shading (grassshade)
    glm::vec4 thin{0.f}; // the far grass: x: thins past this, y: how fast (a power), z: blades at most this wide, w: 0
    glm::vec4 params4{0.f}; // x: crushed blade's angle (radians, 0 off), y: the bend's share at the root, zw: 0
    glm::vec4 map0{0.f};    // the bend map (vr_grassbend.cpp): x: texel size, y: texels across, zw: its centre cell
    glm::vec4 map1{0.f};    // x, y: its bends fade out between these distances from its centre, z: spring, w: shown
    glm::vec4 burn0{0.f};   // the burn map (vr_grassburn.cpp uniform0): x: units across, y: live (2 shown), zw: window
    glm::vec4 burn1{0.f};   // x: a burnt blade's height share, y: darkness, z: lean (radians), w: stillness
    glm::vec4 dlightPosRad[GRASS_MAX_DLIGHTS]{};
    glm::vec4 dlightColor[GRASS_MAX_DLIGHTS]{};   // w: the share its shadow lets through
    glm::vec4 dlightSpot[GRASS_MAX_DLIGHTS]{};    // gpulight_t's spot (VR_DlightShadow; zero: a point light)
    glm::vec4 dlightShadow[GRASS_MAX_DLIGHTS]{};  // its shadow tile: xy origin, z size (0: none), w a spot's spread
    glm::vec4 lightStyles[MAX_LIGHTSTYLES / 4]{}; // grassshade: the light styles' values now (r_lightbuffer's), 4 a vec4
};
static_assert(MAX_LIGHTSTYLES % 4 == 0, "GrassUbo packs the light styles 4 a vec4");

// grassshade: the grass shadow passes' last frame (vr_grass_info; grassshade2: every light's tiles summed)
struct ShadowPass
{
    int      frame{-1};
    unsigned blades{0}; // sent (those past the reach dropped in the shader), the frame's tiles summed
    int      chunks{0};
    int      lights{0}; // lights with grass in their tiles that frame
    int      tiles{0};  // tiles drawn (a spot light's one, a point light's cube faces)
    unsigned passes{0}; // since the start
    // (the grass's uniform block, uploaded once a frame for every tile)
    uint64_t  uboFrame{0};
    int       uboSeat{-1};
    qvk_range ubo{};
    qvk_range wind{};
    glm::vec3 eye{};
};
ShadowPass shadowPass; // seat-shared: the one shadow atlas of the device

// vr_grass_shadow_bench [frames] [mode] (grassshade): the frame's wall time with vr_grass_shadows off, then on (the
// setting's mode, or `mode`: 1 Flashlight, 2 All lights), and the passes' GPU time a frame (ShadowTimer: each tile's
// pass timed, the frame's summed). A real-time measure: run it with the real clock (run.sh -RealTime), lights on grass.
constexpr int SHADOW_QUERIES = 64; // tiles timed a frame (more: untimed)
struct ShadowBench
{
    int    step{0}; // 0 off, 1 warm (off), 2 measure (off), 3 warm (on), 4 measure (on)
    int    frames{0};
    int    want{600};
    int    mode{1};
    double last{0.0};
    double offMs{0.0};
    double onMs{0.0};
    double gpuMs{0.0};
    int    gpuSamples{0}; // frames timed
    bool   measuring{false};
    struct Timers
    {
        qvk_query queries[SHADOW_QUERIES]{};
        int       count{};
        int       frame{-1};
    } pending[4];       // the measurements can take three frames
    double blades{0.0}; // sent, summed over the measured frames
    double lights{0.0};
    double tiles{0.0};
    int    force{-1}; // Grass Shadows forced off (0) or to a mode (1, 2) while it runs; -1 the setting
};
ShadowBench shadowBench; // seat-shared: one bench of the device

struct Impulse
{
    glm::vec3 pos{0.f};
    float     maxRadius{120.f};
    float     strength{1.f};
    float     speed{380.f};
    float     ringWidth{48.f};
    float     age{0.f};
    float     duration{1.4f}; // seconds the flattened grass takes to spring back after the ring passes
};

// A matched texture's tally for vr_grass_info (the names the scan matched, with their surface and blade counts).
struct MatchedTexture
{
    const texture_t* tex{nullptr};
    za::U32          surfaces{0};
    za::U32          blades{0};
    bool             underwaterOnly{false};
};

// How grass grows on a texture (grassgrout): turf, kelp only, weeds in its grout lines, or nothing.
// A texture's kind this map, its mark and why (Debug > Grass), its grout mask (Grout, or a band on Grass).
struct TextureKind
{
    const texture_t* tex{nullptr};
    SurfaceKind      kind{SurfaceKind::None};
    TextureMark      mark{};
    bool             marked{false};
    char             why[96]{};
    GroutMask        mask{};
};

// A chunk drawn in a view (its state.chunks index) and how many of its blades (grassfar: a far one's first).
struct DrawnChunk
{
    za::U32 chunk{0};
    za::U32 blades{0};
};

struct GrassView
{
    GrassUbo ubo{};
    int      streamFrame{-1};
    int      uboFrame{-1};
    int      shadowPass{-1};
};

struct GrassProbe
{
    qvk_query stats{}, samples{};
    glm::vec3 eye{};
    int       eyes{}, chunks{}, farChunks{}, outChunks{};
    za::U32   blades{};
};

struct GrassState
{
    int                        liveBuffers{0}; // buffers made minus retired (vr_grass_test: the kept chunks')
    za::Vector<GrassChunk>     chunks;         // the chunks kept (grown near the view: grassstream)
    za::U32                    liveBlades{0};  // their blades
    StreamStats                stream;
    bool                       streamAll{false}; // (a build's first frame: every chunk in reach grown at once)
    int                        streamAllFrame{-1};
    int                        streamFrame{-1};
    za::U64                    wholeHashAll{0};   // (its chunks' hashes in order: the same grass every run)
    bool                       wholeGrown{false}; // the whole map grown on the CPU (growWhole: the counts below)
    za::U32                    totalInstances{0}; // (the whole map's: growWhole)
    za::U32                    underwaterInstances{0};
    za::U32                    matchedSurfaces{0};
    za::U32                    rejectedSlopeSurfaces{0};
    za::Vector<MatchedTexture> matchedTextures;
    glm::vec3                  sampleLandPos{0.f};
    glm::vec3                  sampleWaterPos{0.f};
    bool                       hasLandSample{false};
    bool                       hasWaterSample{false};
    glm::vec3                  sampleGroutPos{0.f}; // (vr_grass_goto grout: amid the chunk with the most grout weeds)
    bool                       hasGroutSample{false};
    double                     lastBuildMs{0.0};
    const qmodel_t*            builtModel{nullptr};
    int                        builtWorldGen{-1};
    float                      builtDensity{-1.f};
    za::Array<float, SHAPE_COUNT> builtShape{}; // the tunables the build read (buildShape): changed, it rebuilds
    za::Vector<TextureKind>       kinds;        // this map's textures' kinds (grassgrout; cleared with the model)
    za::U32                       groutBlades{0};
    za::U32                       groutSurfaces{0};
    za::U32                       landTufts{0}; // tufts and their blades on land (vr_grass_test: blades per tuft)
    za::U32                       landBlades{0};
    za::U32                       coveredWhole{0}; // grassunder: the blades the whole map left out for want of room
    za::String                    builtMapName;
    int                           builds{0};
    float                         landArea{0.f};

    // vr_grass_test: the built blades kept on the CPU (with their surface) while a test runs, to check each one.
    bool                      keepCpuCopy{false};
    za::Vector<GrassInstance> cpuInstances;
    za::Vector<int>           cpuSurfaces;
    za::Vector<za::U8>        cpuGrout;     // (1: a grout weed)
    za::U32                   drawCalls{0}; // grass::draw calls that reached the draw (vr_grass_test: none while off)

    za::Array<Impulse, MAX_IMPULSES>   impulses{};
    int                                impulseCount{0};
    za::Array<glm::vec3, MAX_IMPULSES> shotHits{};
    int                                shotFrame{-1}, shotCount{0};
    double                             lastUpdateTime{0.0};

    // vr_grass_walk: an unseen walker crossing the grass ahead of you (a player's bend and wake), to watch the bend
    glm::vec3 walkerPos{0.f};
    glm::vec3 walkerVel{0.f};
    float     walkerLeft{0.f}; // seconds it walks on (0: none)

    int uboFrame{-1};
    int slotRefills{0};        // ... filled again for a later view (vr_grass_info)
    int slotRefillsChanged{0}; // ... and found other lights or tiles than the frame's first view's
    seat::PerSeat<GrassView, seat::Lifetime::Managed, seat::Replication::Local> views;
    int                    lastSplats{0}; // the bend map's shapes splatted the last frame
    int                    lastActiveImpulses{0};
    double                 lastBendNow{-1.0};
    glm::vec3              lastBendCam{0.f};
    int                    lastDrawnChunks{0};
    za::U32                lastDrawnInstances{0};
    za::Vector<DrawnChunk> drawnChunkList; // (scratch: this view's chunks drawn: drawContact's)
    double                 lastDrawMs{0.0};
    double                 updateMs{};
    qvk_range              block{};
    qvk_block_grass        params{};
    bool                   commandsRegistered{false};

    // vr_grass_probe / vr_grass_test: the next draws counted on the GPU (vertex shader runs, triangles, fragments,
    // samples kept): proof the blades reach the eye image, not only that a draw was issued.
    GrassProbe probes[16]{};
    int        pendingProbes{};
    int        visibleDraws{};
    int        probeFrames{0};
    bool       probePrint{false};
    za::U64    probeSamples{0}; // samples kept, summed over the probed draws
    int        probeDraws{0};   // probed draws done
};

// seat-shared: world grass geometry, GPU VBO, bend trail and combat impulses are shared across splitscreen seats.
GrassState state;

[[nodiscard]] GrassUbo& currentUbo()
{
    return state.views.get(seat::currentCtx()).ubo;
}

// `needle` in `haystack`, case aside (ASCII); false for a null or empty one.
[[nodiscard]] bool containsCI(const char* haystack, const char* needle)
{
    return haystack && needle && needle[0] && q_strcasestr(haystack, needle);
}

// Fast deterministic 32-bit hash -> [0, 1).
[[nodiscard]] float hashFloat(za::U32 seed)
{
    return static_cast<float>(hashU32(seed) & 0x00ffffffu) * (1.f / 16777216.f);
}

// Smooth value noise in [0, 1) over the floor plane, cells `cell` units wide: the kelp's patches.
[[nodiscard]] float patchNoise(const float x, const float y, const float cell, const za::U32 seed)
{
    const float fx       = x / cell;
    const float fy       = y / cell;
    const float ix       = za::floor(fx);
    const float iy       = za::floor(fy);
    float       tx       = fx - ix;
    float       ty       = fy - iy;
    tx                   = tx * tx * (3.f - 2.f * tx);
    ty                   = ty * ty * (3.f - 2.f * ty);
    const za::U32 cx     = static_cast<za::U32>(static_cast<za::I32>(ix));
    const za::U32 cy     = static_cast<za::U32>(static_cast<za::I32>(iy));
    auto          corner = [&](const za::U32 dx, const za::U32 dy)
    { return hashFloat((cx + dx) * 73856093u ^ (cy + dy) * 19349663u ^ seed); };
    const float a = corner(0u, 0u) + (corner(1u, 0u) - corner(0u, 0u)) * tx;
    const float b = corner(0u, 1u) + (corner(1u, 1u) - corner(0u, 1u)) * tx;
    return a + (b - a) * ty;
}

// The build's shape tunables now (clamped as the build uses them): a change rebuilds the grass (draw).
// Grout Weeds' levels (vr_grass_grout 0..3: Off, Low, Medium, High): the weeds' density, times.
constexpr float GROUT_LEVELS[4] = {0.f, 0.5f, 1.f, 1.75f};

[[nodiscard]] float groutLevel()
{
    return GROUT_LEVELS[za::clamp(static_cast<int>(vr_grass_grout.value), 0, 3)];
}

[[nodiscard]] za::Array<float, SHAPE_COUNT> buildShape()
{
    const float hMin = za::clamp(vr_grass_blade_min.value, 0.5f, 64.f);
    return za::Array<float, SHAPE_COUNT>{{
        za::clamp(vr_grass_clump.value, 1.f, 32.f),
        za::clamp(vr_grass_spacing.value, 3.f, 128.f),
        za::clamp(vr_grass_bare.value, 0.f, 0.95f),
        za::clamp(vr_grass_blade_width.value, 0.25f, 20.f),
        hMin,
        za::clamp(vr_grass_blade_max.value, hMin, 96.f),
        // grassgrout: the grout weeds' tunables, their level and the texture marks' generation
        za::clamp(vr_grass_grout_density.value, 0.f, 1.f),
        za::clamp(vr_grass_grout_height.value, 0.5f, 48.f),
        za::clamp(vr_grass_grout_width.value, 0.25f, 12.f),
        za::clamp(vr_grass_grout_band.value, 0.f, 1.f),
        za::clamp(vr_grass_grout_cross.value, 0.f, 16.f),
        za::clamp(vr_grass_grout_auto.value, 0.f, 2.f),
        groutLevel(),
        static_cast<float>(marksGeneration()),
        vr_grass_grout_show.value != 0.f ? 1.f : 0.f,
        // grassunder: the room over a blade
        za::clamp(vr_grass_cover.value, 0.f, 4.f),
        za::clamp(vr_grass_cover_lean.value, 0.f, 2.f),
        // textweaks: the blades take the ground's colours (last: the build reads the others by their place)
        static_cast<float>(textweaks::settledGeneration()),
    }};
}

[[nodiscard]] bool sameShape(const za::Array<float, SHAPE_COUNT>& a, const za::Array<float, SHAPE_COUNT>& b)
{
    for (za::SizeT i = 0; i < SHAPE_COUNT; ++i)
    {
        if (za::fabs(a[i] - b[i]) > 1e-4f)
        {
            return false;
        }
    }
    return true;
}

// A point's texture coordinates on a face (its texinfo's vecs: texels).
[[nodiscard]] glm::vec2 texelCoords(const msurface_t* surf, const glm::vec3& p)
{
    const float (*v)[4] = surf->texinfo->vecs;
    return glm::vec2{p.x * v[0][0] + p.y * v[0][1] + p.z * v[0][2] + v[0][3],
                     p.x * v[1][0] + p.y * v[1][1] + p.z * v[1][2] + v[1][3]};
}

// The point on a face's plane (normal n, n . p = dist) at texture coordinates (s, t): the texinfo's vecs inverted with
// the plane (Cramer's rule). False if the texture's axes are along the normal (no such point).
[[nodiscard]] bool pointAtTexel(const msurface_t* surf,
                                const glm::vec3&  n,
                                const float       dist,
                                const float       s,
                                const float       t,
                                glm::vec3&        out)
{
    const float (*v)[4] = surf->texinfo->vecs;
    const glm::vec3 a{v[0][0], v[0][1], v[0][2]};
    const glm::vec3 b{v[1][0], v[1][1], v[1][2]};
    const float     det = glm::dot(a, glm::cross(b, n));
    if (za::fabs(det) < 1e-8f)
    {
        return false;
    }
    const glm::vec3 r{s - v[0][3], t - v[1][3], dist};
    // rows a, b, n; columns of the inverse: cross(b, n), cross(n, a), cross(a, b), over det
    out = (glm::cross(b, n) * r.x + glm::cross(n, a) * r.y + glm::cross(a, b) * r.z) / det;
    return true;
}

// Inside a convex face's polygon (its outward normal n), within `slack` units of its edges.
[[nodiscard]] bool insidePoly(const za::Vector<glm::vec3>& poly, const glm::vec3& n, const glm::vec3& p, const float slack)
{
    bool outPos = false; // outside an edge if the face winds one way
    bool outNeg = false; // or the other
    for (za::SizeT i = 0; i < poly.size(); ++i)
    {
        const glm::vec3& a    = poly[i];
        const glm::vec3& b    = poly[(i + 1) % poly.size()];
        const glm::vec3  edge = b - a;
        const float      len  = glm::length(edge);
        if (len < 1e-4f)
        {
            continue;
        }
        // (the inside is where cross(edge, p - a) points the same way along n for every edge, whichever way the face
        // winds: both tried)
        const float side = glm::dot(glm::cross(edge, p - a), n) / len;
        outPos           = outPos || side < -slack;
        outNeg           = outNeg || side > slack;
        if (outPos && outNeg)
        {
            return false;
        }
    }
    return true;
}

[[nodiscard]] za::U8 maskAt(const GroutMask& m, const glm::vec2& st)
{
    if (!m.valid || m.w <= 0 || m.h <= 0)
    {
        return 0;
    }
    int x = static_cast<int>(za::floor(st.x)) % m.w;
    int y = static_cast<int>(za::floor(st.y)) % m.h;
    x += x < 0 ? m.w : 0;
    y += y < 0 ? m.h : 0;
    return m.line[static_cast<za::SizeT>(y * m.w + x)];
}

[[nodiscard]] float maskHeightAt(const GroutMask& m, const glm::vec2& st)
{
    if (!m.valid || m.w <= 0 || m.h <= 0)
    {
        return 1.f;
    }
    int x = static_cast<int>(za::floor(st.x)) % m.w;
    int y = static_cast<int>(za::floor(st.y)) % m.h;
    x += x < 0 ? m.w : 0;
    y += y < 0 ? m.h : 0;
    return static_cast<float>(m.height[static_cast<za::SizeT>(y * m.w + x)]) * (1.f / 255.f);
}

// The band a texture's kind uses: its mark's, else the grout's default (vr_grass_grout_band) or the whole surface (1).
[[nodiscard]] float kindBand(const TextureKind& k)
{
    if (k.mark.band >= 0.f)
    {
        return k.mark.band;
    }
    return k.kind == SurfaceKind::Grout ? za::clamp(vr_grass_grout_band.value, 0.f, 1.f) : 1.f;
}

// This map's kind for texture tx (state.kinds, made at its first use in a build): its mark (grass_textures.txt) first,
// then the name rules (grass words: turf; seabed words: kelp), then the grout grid's score (a tile or brick floor's
// lines), names of metal, tech, wood, lights and the like never taking grout. Its index in state.kinds.
[[nodiscard]] int textureKindIndex(const texture_t* tx)
{
    for (za::SizeT i = 0; i < state.kinds.size(); ++i)
    {
        if (state.kinds[i].tex == tx)
        {
            return static_cast<int>(i);
        }
    }
    state.kinds.pushBack(TextureKind{});
    TextureKind& k = state.kinds.back();
    k.tex          = tx;
    if (const TextureMark* m = findMark(tx->name))
    {
        k.mark   = *m;
        k.marked = true;
    }
    const SurfaceKind byName = classifyTextureName(tx->name);
    switch (k.mark.kind)
    {
        case Mark::Grass:
            k.kind = SurfaceKind::LandGrass;
            q_snprintf(k.why, sizeof(k.why), "marked Grass in %s", marksName());
            break;
        case Mark::Grout:
            k.kind = SurfaceKind::Grout;
            q_snprintf(k.why, sizeof(k.why), "marked Grout in %s", marksName());
            break;
        case Mark::Never:
            k.kind = SurfaceKind::None;
            q_snprintf(k.why, sizeof(k.why), "marked Never in %s", marksName());
            break;
        case Mark::Auto:
            if (byName == SurfaceKind::LandGrass)
            {
                k.kind = byName;
                q_snprintf(k.why, sizeof(k.why), "Auto: a grass name");
            }
            else if (const char* word = groutExcludedWord(tx->name))
            {
                k.kind = byName;
                q_snprintf(k.why,
                           sizeof(k.why),
                           "Auto: \"%s\" in its name: %s",
                           word,
                           byName == SurfaceKind::UnderwaterOnly ? "kelp under water" : "nothing");
            }
            else
            {
                makeGroutMask(tx, k.mark.band >= 0.f ? k.mark.band : za::clamp(vr_grass_grout_band.value, 0.f, 1.f), k.mask);
                const float need = za::clamp(vr_grass_grout_auto.value, 0.f, 2.f);
                k.kind           = k.mask.score >= need ? SurfaceKind::Grout : byName;
                q_snprintf(k.why,
                           sizeof(k.why),
                           "Auto: grid score %.2f %s %.2f%s",
                           k.mask.score,
                           k.mask.score >= need ? ">=" : "<",
                           need,
                           k.kind == SurfaceKind::Grout            ? ": grout"
                           : byName == SurfaceKind::UnderwaterOnly ? ": kelp under water"
                                                                   : "");
            }
            break;
    }
    const float band = kindBand(k);
    if ((k.kind == SurfaceKind::Grout || (k.kind == SurfaceKind::LandGrass && (band < 1.f || k.mark.low > 0.f))) &&
        (!k.mask.valid || za::fabs(k.mask.band - band) > 1e-4f))
    {
        makeGroutMask(tx, band, k.mask);
    }
    return static_cast<int>(state.kinds.size() - 1);
}

// Whether texture tx's kind is turf, read only (gemrev 1.1): its state.kinds entry, else textureKindIndex's own rules
// for turf (a Grass mark, or an Auto mark and a grass name), which never need the grout grid. For the frame's queries
// (densityAt from the step sounds): no state.kinds entry added (a reference into it held by a caller stays valid) and
// no grout mask made (an image read and filtered on the main thread) for a texture the build never indexed.
[[nodiscard]] bool isTurfTexture(const texture_t* tx)
{
    for (const TextureKind& k : state.kinds)
    {
        if (k.tex == tx)
        {
            return k.kind == SurfaceKind::LandGrass;
        }
    }
    return surf::turf(tx);
}

// Samples the surface's underlying 8-bit BSP miptex texel RGB (in 0..1) directly from (texture_t + 1) via d_8to24table.
// 100% CPU, zero I/O, Returns false if texel memory is unavailable.
[[nodiscard]] bool sampleSurfaceTexel(const qmodel_t* model, const msurface_t* surf, const glm::vec3& pos, glm::vec3& outRgb)
{
    const texture_t* tx = surf::texture(model, surf);
    if (!tx || tx->width == 0 || tx->height == 0 || tx->width > 1024 || tx->height > 1024)
    {
        return false;
    }
    if (!tx->gltexture || tx->gltexture == notexture)
    {
        return false;
    }
    const float s  = pos.x * surf->texinfo->vecs[0][0] + pos.y * surf->texinfo->vecs[0][1] +
                     pos.z * surf->texinfo->vecs[0][2] + surf->texinfo->vecs[0][3];
    const float t  = pos.x * surf->texinfo->vecs[1][0] + pos.y * surf->texinfo->vecs[1][1] +
                     pos.z * surf->texinfo->vecs[1][2] + surf->texinfo->vecs[1][3];
    const int   w  = static_cast<int>(tx->width);
    const int   h  = static_cast<int>(tx->height);
    int         ix = static_cast<int>(za::floor(s)) % w;
    int         iy = static_cast<int>(za::floor(t)) % h;
    if (ix < 0)
    {
        ix += w;
    }
    if (iy < 0)
    {
        iy += h;
    }
    const byte*   pixels = reinterpret_cast<const byte*>(tx + 1);
    const byte    idx    = pixels[iy * w + ix];
    const za::U32 rgba   = d_8to24table[idx];
    outRgb.r             = static_cast<float>(rgba & 0xffu) * (1.f / 255.f);
    outRgb.g             = static_cast<float>((rgba >> 8) & 0xffu) * (1.f / 255.f);
    outRgb.b             = static_cast<float>((rgba >> 16) & 0xffu) * (1.f / 255.f);
    if (textweaks::Transform look; textweaks::transformOf(tx, look)) // (the ground as it looks)
    {
        outRgb = textweaks::apply(look, outRgb);
    }
    return true;
}

// grassshade: a tuft's light styles for GrassInstance::lightStyles: each style * 256 + its share of the light (0-255,
// the shares summing to 255). A style past MAX_LIGHTSTYLES (the world reads 1 for it) is left out: the shader gives
// the share no slot takes the level 1. No light at all: the first style takes it all (dark at any level).
void packLightStyles(const msurface_t* surf, int maps, const float* share, float total, za::U16* outStyles)
{
    int q[MAXLIGHTMAPS]{};
    int sum     = 0;
    int biggest = 0;
    for (int i = 0; i < maps; ++i)
    {
        q[i] = total > 0.f ? static_cast<int>(share[i] / total * 255.f + 0.5f) : (i == 0 ? 255 : 0);
        sum += q[i];
        biggest = q[i] > q[biggest] ? i : biggest;
    }
    if (maps > 0)
    {
        q[biggest] = za::clamp(q[biggest] + 255 - sum, 0, 255); // (the rounding's remainder)
    }
    for (int i = 0; i < 4; ++i)
    {
        const int style = i < maps ? surf->styles[i] : 0;
        outStyles[i]    = (i < maps && style < MAX_LIGHTSTYLES) ? static_cast<za::U16>(style * 256 + q[i]) : 0;
    }
}

// A face with no lightmap (lightofs -1, unlit: the world draws it black): the light at the point instead (R_LightPoint:
// the lit face under it, else nothing; the styles at their levels now), so its blades are as dark as their corner. A map
// with no light data at all is drawn fullbright: 0.85 there (ambmoss: the old 0.85 lit blades in pitch-dark corners).
[[nodiscard]] glm::vec3 unlitFaceLight(const glm::vec3& pos)
{
    if (!cl.worldmodel || !cl.worldmodel->lightdata)
    {
        return glm::vec3{0.85f};
    }
    vec3_t       p{pos.x, pos.y, pos.z + 2.f};
    lightcache_t cache{};
    vec3_t       color{};
    (void)R_LightPointColor(p, 0.f, &cache, color); // (not the global lightcolor: grown on the job pool too)
    return glm::clamp(glm::vec3{color[0], color[1], color[2]} * (1.f / 128.f), glm::vec3{0.06f}, glm::vec3{2.2f});
}

// Fast direct bilinear sample of the surface's baked lightmap (including .lit RGB), every light style at its full
// level (1): the shader scales each style's share by its level now (outStyles, packLightStyles). The shader's light
// matches Quake's world shader brightness (1.0 = full standard light, ~0.08 minimum ambient floor).
// Each of a lit face's lightmap styles' light at `pos` (bilinear, at its full level: 1); the number of styles. (Its
// surf, texinfo and samples there.)
[[nodiscard]] int styleLights(const msurface_t* surf, const glm::vec3& pos, glm::vec3 (&out)[MAXLIGHTMAPS])
{
    const float s = pos.x * surf->texinfo->vecs[0][0] + pos.y * surf->texinfo->vecs[0][1] +
                    pos.z * surf->texinfo->vecs[0][2] + surf->texinfo->vecs[0][3];
    const float t = pos.x * surf->texinfo->vecs[1][0] + pos.y * surf->texinfo->vecs[1][1] +
                    pos.z * surf->texinfo->vecs[1][2] + surf->texinfo->vecs[1][3];

    const int   ds   = za::clamp(static_cast<int>(s) - surf->texturemins[0], 0, static_cast<int>(surf->extents[0]));
    const int   dt   = za::clamp(static_cast<int>(t) - surf->texturemins[1], 0, static_cast<int>(surf->extents[1]));
    const int   smax = (surf->extents[0] >> 4) + 1;
    const int   tmax = (surf->extents[1] >> 4) + 1;
    const int   sx0  = za::clamp(ds >> 4, 0, smax - 1);
    const int   ty0  = za::clamp(dt >> 4, 0, tmax - 1);
    const int   sx1  = za::min(sx0 + 1, smax - 1);
    const int   ty1  = za::min(ty0 + 1, tmax - 1);
    const float fx   = static_cast<float>(ds & 15) * (1.f / 16.f);
    const float fy   = static_cast<float>(dt & 15) * (1.f / 16.f);

    const int   mapStride = smax * tmax * 3;
    const byte* base      = surf->samples;
    int         maps      = 0;
    for (; maps < MAXLIGHTMAPS && surf->styles[maps] != 255; ++maps)
    {
        const byte*     p00 = base + (ty0 * smax + sx0) * 3;
        const byte*     p01 = base + (ty0 * smax + sx1) * 3;
        const byte*     p10 = base + (ty1 * smax + sx0) * 3;
        const byte*     p11 = base + (ty1 * smax + sx1) * 3;
        const glm::vec3 top = glm::vec3{p00[0], p00[1], p00[2]} * (1.f - fx) + glm::vec3{p01[0], p01[1], p01[2]} * fx;
        const glm::vec3 bot = glm::vec3{p10[0], p10[1], p10[2]} * (1.f - fx) + glm::vec3{p11[0], p11[1], p11[2]} * fx;
        out[maps]           = (top * (1.f - fy) + bot * fy) * (1.f / 128.f);
        base += mapStride;
    }
    return maps;
}

[[nodiscard]] glm::vec3 sampleSurfaceLightmap(const msurface_t* surf, const glm::vec3& pos, za::U16* outStyles)
{
    outStyles[0] = outStyles[1] = outStyles[2] = outStyles[3] = 0;
    if (!surf || !surf->texinfo)
    {
        return glm::vec3{0.85f};
    }
    if (!surf->samples)
    {
        return unlitFaceLight(pos);
    }
    glm::vec3 light[MAXLIGHTMAPS];
    glm::vec3 rgb{0.f};
    float     share[MAXLIGHTMAPS]{}; // each style's light (r + g + b)
    float     total = 0.f;

    // grassshade: each style's map at its full level (1); the shader scales each by its style's level now, as the
    // world's lightmap does (the styles' shares of the light in outStyles)
    const int maps = styleLights(surf, pos, light);
    for (int i = 0; i < maps; ++i)
    {
        rgb += light[i];
        share[i] = light[i].r + light[i].g + light[i].b;
        total += share[i];
    }
    packLightStyles(surf, maps, share, total, outStyles);
    return glm::clamp(rgb, glm::vec3{0.06f}, glm::vec3{2.2f}); // (the shader clamps again after the styles)
}

struct ChunkKey
{
    za::I32 cx{0};
    za::I32 cy{0};
    bool    operator==(const ChunkKey&) const = default;
};

using cachekey::ChunkKeyHash;
static_assert(ChunkKeyHash{}(ChunkKey{.cx = -1, .cy = 2}) == 0x9fa38c81b97c4899ull);

[[nodiscard]] ChunkKey chunkOf(const float x, const float y)
{
    return ChunkKey{static_cast<za::I32>(za::floor(x / CHUNK_SIZE)), static_cast<za::I32>(za::floor(y / CHUNK_SIZE))};
}

// The map's grass faces (grassstream): every eligible floor face, found once a build (the scan, cheap), and the faces
// over each chunk. A chunk's blades are grown from these alone (growChunk): the same blades whichever chunks are grown.
struct GrassFace
{
    int                   surfIdx{0};
    SurfaceKind           kind{SurfaceKind::None};
    int                   texSlot{-1}; // its state.matchedTextures entry
    float                 keep{1.f};   // the share of its land blades kept (swamp floors sparser)
    int                   kindIdx{-1}; // its texture's state.kinds entry
    glm::vec3             n{0.f, 0.f, 1.f};
    glm::vec2             lo{0.f}; // its xy bounds
    glm::vec2             hi{0.f};
    za::U32               seed{0}; // its tufts' grid: the map, its texture, its plane (coplanar faces share one grid)
    za::Vector<glm::vec3> poly;
};

// The shape a build grows (buildShape, read once a build: every chunk grown with the same).
struct GrowParams
{
    float clump{7.f};
    float spacing{12.f};
    float bare{0.f};
    float bladeW{0.5f}; // (half widths: the shader puts the edges at +-W)
    float hMin{1.f};
    float hMax{1.f};
    float tuftsPerArea{0.f}; // (on the floor's own plane, before a texture's mark)
    float cover{0.f};        // grassunder: the room over a blade, times its height (0: none needed)
    float coverLean{0.f};    // grassunder: that room's top out the way the blade splays, times its height
};

// grassunder: a static brush model over the floor (func_wall, func_illusionary, a door where the map puts it): its hull
// 0 head node in the world's hull 0 and its bounds. The grass needs room under these as under the world's own geometry.
struct CoverModel
{
    int       headnode{0};
    glm::vec3 lo{0.f};
    glm::vec3 hi{0.f};
};

struct GrassIndex
{
    za::Vector<GrassFace>                                                     faces;
    za::Vector<CoverModel>                                                    covers; // grassunder
    ankerl::unordered_dense::map<ChunkKey, za::Vector<za::U32>, ChunkKeyHash> chunkFaces;
    za::Vector<ChunkKey>                                                      keys; // (sorted: y, then x)
    GrowParams                                                                grow;
    ankerl::unordered_dense::map<ChunkKey, za::U32, ChunkKeyHash>             live; // a kept chunk's state.chunks index
    ankerl::unordered_dense::map<ChunkKey, za::U64, ChunkKeyHash> wholeHash;        // each chunk's hash in growWhole
};

// seat-shared: the world's grass faces, as the grass geometry.
GrassIndex grassIndex;

// A chunk with grass faces this build (the burn map keeps burns only there: vr_grassburn.cpp).
[[nodiscard]] bool hasGrassChunk(const int cx, const int cy)
{
    return grassIndex.chunkFaces.find(ChunkKey{cx, cy}) != grassIndex.chunkFaces.end();
}


// A blade as grown, with its face's surface and texture (the build's counts, vr_grass_test's checks).
struct BuiltBlade
{
    GrassInstance inst;
    int           surf{0};
    int           texSlot{-1};
    bool          grout{false};
    bool          masked{false};    // roots required for grout, texture bands and kelp-only surfaces
    bool          tuftStart{false}; // the first blade of a land tuft (the tufts' count)
};

// A chunk in reach not grown yet, its distance (streamChunks: nearest first).
struct WantedChunk
{
    ChunkKey key;
    float    dist{0.f};
};

// Scratch for growing chunks (kept between frames: no allocation a frame).
struct GrowScratch
{
    za::Vector<BuiltBlade>    blades;
    za::Vector<GrassInstance> packed;
    za::Vector<za::U32>       order; // (keepChunk: a chunk's blades by rank)
    za::Vector<WantedChunk>   wanted;
    za::U32                   landCells{0}; // grid cells on turf faces grown (growWhole's: the density's proof)
    // the chunks grown on the job pool (growChunksInPieces): their keys, each one's blades and its time
    za::Vector<ChunkKey>               aheadKeys;
    za::Vector<za::Vector<BuiltBlade>> ahead;
    za::Vector<double>                 aheadMs;
};

// seat-shared: scratch.
GrowScratch growScratch;

// geomodphys (vr_carvedecor.hpp): a kept chunk's buffer holds only the blades whose floor is still there (checked
// again when the boxes or the brushes change: the crater's cut comes after its box).
// grassblast: every kept chunk keeps all its blades on the CPU (72 bytes each: as much again as its buffer), so a
// carve never grows a chunk again (it did at a chunk's first carve: the whole chunk, on the frame of the blast), and
// which of them are left out (`gone`: empty while none is), so a carve checks only the blades in the cells that
// changed. seat-shared: the grass geometry's.
// Short lists by cut cell. Only sparse growth needs them. A tuft's centre owns the
// chunk, so its roots may fall just across an edge. Hash world cells, not centres.
constexpr za::U32     cutBuckets = 256;
[[nodiscard]] za::U32 cutBucket(int gx, int gy)
{
    return (static_cast<za::U32>(gx) + 37u * static_cast<za::U32>(gy)) % cutBuckets;
}
struct CutLink
{
    za::U32 index;
    za::U32 next;
};
struct ChunkBlades
{
    za::Vector<CutLink>       roots; // first cutBuckets entries are heads, zero ends a list
    za::Vector<GrassInstance> all;
    za::Vector<za::U8>        gone;         // per blade: left out of the buffer (empty: none)
    za::U32                   goneCount{0}; // how many
    za::Vector<za::U32>       waiting; // blades a carve came near: their floors looked at again over the next frames
    za::Vector<za::U8>        asked;   // per blade: in `waiting` (empty: none is)
    bool                      changed{false}; // a blade's floor went or came back, the buffer not written again yet
};
constexpr double CARVE_MS = 0.25; // the most a frame gives the floors looked at again (carve::smallShare)
ankerl::unordered_dense::map<ChunkKey, ChunkBlades, ChunkKeyHash> chunkBlades; // seat-shared: the geometry's
cells::Subscriber carveCells{"grass", cells::KindBox | cells::KindBrush, 8.f}; // seat-shared: as chunkBlades
cells::Taken      carveTaken;                                                  // seat-shared: carveRefresh's scratch
za::U64           carvedDropped = 0;                                           // seat-shared: blades left out
za::U64           carvedBack    = 0; // seat-shared: blades shown again (their floor back: an undo)
// carveRefresh's calls with every cell changed (a replica's boxes set at once: a rollback) that met kept chunks.
int carveAllKept = 0; // seat-shared: as carvedDropped

// carveRefresh's scratch: the bounds of the carved boxes and of the changes on the chunk being checked.
struct CarveScratch
{
    za::Vector<glm::vec3> boxes; // lo, hi, lo, hi...
    za::Vector<glm::vec3> changes;
    bool                  waiting{false}; // (kept: a chunk has floors to look at again or its buffer to write)
};
CarveScratch carveScratch; // seat-shared: scratch

// grassblast: what carveRefresh's last calls did and cost (vr_grass_info's "carve refresh" lines, oldest first).
struct CarveStat
{
    int     frame{0};   // host_framecount
    bool    all{false}; // every cell changed (the boxes set at once), not a list of them
    int     live{0};    // chunks kept
    int     met{0};     // chunks a changed cell reached, with a box on them or blades left out
    int     uploads{0}; // buffers written again (a blade's floor went or came back)
    za::U32 blades{0};  // the met chunks' blades
    za::U32 checked{0}; // of them in a changed cell and in a box: their floor looked up
    double  checkMs{0.0};
    double  uploadMs{0.0};
    double  totalMs{0.0}; // the call (the rest: the chunks walked, the cells met)
};
constexpr int CARVE_STATS = 64;
CarveStat     carveStats[CARVE_STATS]; // seat-shared: a ring
int           carveStatCount = 0;      // seat-shared: calls so far
int           carveStatShown = 0;      // seat-shared: of them printed (vr_grass_info prints the new ones)

void releaseGpuBuffers()
{
    chunkBlades.clear();
    for (GrassChunk& c : state.chunks)
    {
        if (c.vbo.id)
        {
            qvk_buffer_destroy(&c.vbo);
            --state.liveBuffers;
        }
    }
    state.chunks.clear();
    state.chunks.shrinkToFit();
    grassIndex.live.clear();
    grassIndex.wholeHash.clear();
    state.liveBlades = 0;
    state.wholeGrown = false;
    state.matchedTextures.clear();
    state.cpuInstances.clear();
    state.cpuSurfaces.clear();
    state.cpuGrout.clear();
    state.lastDrawnChunks       = 0;
    state.lastDrawnInstances    = 0;
    state.totalInstances        = 0;
    state.underwaterInstances   = 0;
    state.matchedSurfaces       = 0;
    state.rejectedSlopeSurfaces = 0;
    state.hasLandSample         = false;
    state.hasWaterSample        = false;
    state.hasGroutSample        = false;
}

// The build's index of the map's faces and texture kinds dropped (gemrev 1.2): a kind's texture_t lives in its map's
// hunk, freed at the next map, so none is kept past a build's own map (vr_grass off at a map's start, shutdown).
void releaseWorldIndex()
{
    grassIndex.faces.clear();
    grassIndex.faces.shrinkToFit();
    grassIndex.covers.clear();
    grassIndex.chunkFaces.clear();
    grassIndex.keys.clear();
    state.kinds.clear();
}

// A point's leaf 2 units over the floor: usable (not solid, lava, slime or sky), and water or not.
[[nodiscard]] bool rootLeaf(const qmodel_t* model, const glm::vec3& p, const glm::vec3& n, bool& isWater)
{
    vec3_t         probe{p.x + n.x * 2.f, p.y + n.y * 2.f, p.z + n.z * 2.f};
    const mleaf_t* leaf = Mod_PointInLeaf(probe, const_cast<qmodel_t*>(model));
    isWater             = leaf && leaf->contents == CONTENTS_WATER;
    return leaf && leaf->contents != CONTENTS_SOLID && leaf->contents != CONTENTS_LAVA &&
           leaf->contents != CONTENTS_SLIME && leaf->contents != CONTENTS_SKY;
}

// grassunder: the blades a growth left out for want of room over them (the whole map's: growWhole; the chunks are grown
// on the job pool, so counted atomically). seat-shared: the grass geometry's own tally.
za::Atomic<za::U32> coveredBlades{0};

// grassunder: the line a..b in `model`'s hull 0 from head node `head` meets something solid (or starts in it).
[[nodiscard]] bool hullLineHits(const qmodel_t* model, const int head, const glm::vec3& a, const glm::vec3& b)
{
    vec3_t  start{a.x, a.y, a.z};
    vec3_t  end{b.x, b.y, b.z};
    trace_t tr{};
    tr.fraction = 1.f;
    tr.allsolid = true;
    VectorCopy(end, tr.endpos);
    hull_t* hull = const_cast<hull_t*>(&model->hulls[0]);
    SV_RecursiveHullCheck(hull, head, 0.f, 1.f, start, end, &tr);
    return tr.startsolid || tr.allsolid || tr.fraction < 1.f;
}

// grassunder: the node of `model`'s hull 0 a box lo..hi lies in (from `num` down while the box is on one side of the
// node's plane: the first it straddles), or the contents (negative) of the one leaf it is in. Every line in the box is
// traced the same from there as from the hull's head, without the walk down the planes they share.
[[nodiscard]] int hullBoxNode(const qmodel_t* model, int num, const glm::vec3& lo, const glm::vec3& hi)
{
    const hull_t&   hull = model->hulls[0];
    const glm::vec3 mid  = (lo + hi) * 0.5f;
    const glm::vec3 half = (hi - lo) * 0.5f;
    while (num >= 0)
    {
        const mclipnode_t* node  = hull.clipnodes + num;
        const mplane_t*    plane = hull.planes + node->planenum;
        const float c = plane->normal[0] * mid.x + plane->normal[1] * mid.y + plane->normal[2] * mid.z - plane->dist;
        const float r = za::fabs(plane->normal[0]) * half.x + za::fabs(plane->normal[1]) * half.y +
                        za::fabs(plane->normal[2]) * half.z;
        if (c - r >= 0.f)
        {
            num = node->children[0];
        }
        else if (c + r < 0.f)
        {
            num = node->children[1];
        }
        else
        {
            return num;
        }
    }
    return num;
}

// grassunder: the line a..b meets the world's geometry (traced from `worldNode`: its hull 0's head, or a node or leaf
// the line lies in, hullBoxNode) or a static brush model's (the build's covers).
[[nodiscard]] bool coverLineHits(const qmodel_t* model, const int worldNode, const glm::vec3& a, const glm::vec3& b)
{
    if (worldNode < 0 ? (worldNode == CONTENTS_SOLID || worldNode == CONTENTS_SKY) : hullLineHits(model, worldNode, a, b))
    {
        return true;
    }
    const glm::vec3 lo = glm::min(a, b);
    const glm::vec3 hi = glm::max(a, b);
    for (const CoverModel& c : grassIndex.covers)
    {
        if (hi.x >= c.lo.x && lo.x <= c.hi.x && hi.y >= c.lo.y && lo.y <= c.hi.y && hi.z >= c.lo.z && lo.z <= c.hi.z &&
            hullLineHits(model, c.headnode, a, b))
        {
            return true;
        }
    }
    return false;
}

// grassunder: room for a blade `h` tall rooted at `root` on a floor of normal `n`, splaying out along `out`: from just
// over the root (COVER_START), neither its line straight up vr_grass_cover of its height (its lower part stands nearly
// upright: a floor over it) nor its line up there and out vr_grass_cover_lean of it (its tip: a wall beside it) meets
// the world's geometry or a static brush model's (a hut's floor or a bridge over the turf). Props and other entities
// are not looked at: grass still grows under them. `worldNode`: where the world's lines are traced from
// (coverLineHits). Reads only the world and the build's index (the job pool's growth).
[[nodiscard]] bool roomOver(const qmodel_t*  model,
                            const int        worldNode,
                            const glm::vec3& root,
                            const glm::vec3& n,
                            const glm::vec3& out,
                            const float      h)
{
    const GrowParams& P = grassIndex.grow;
    if (P.cover <= 0.f)
    {
        return true;
    }
    const glm::vec3 a   = root + n * COVER_START;
    const glm::vec3 up  = root + n * za::max(h * P.cover, COVER_START + 0.5f);
    const bool      hit = coverLineHits(model, worldNode, a, up) ||
                          (P.coverLean > 0.f && coverLineHits(model, worldNode, a, up + out * (h * P.coverLean)));
    if (hit)
    {
        coveredBlades.fetchAddRelaxed(1u);
    }
    return !hit;
}

// A blade's splay direction on a floor of normal `n` at `yaw` (shaders/ambient/grass.vert's bladeFwd: cross(normal, right)).
[[nodiscard]] glm::vec3 bladeForward(const glm::vec3& n, const float yaw)
{
    const glm::vec3 rawRight{za::cos(yaw), za::sin(yaw), 0.f};
    const glm::vec3 right = glm::normalize(rawRight - n * glm::dot(rawRight, n));
    return glm::normalize(glm::cross(n, right));
}

// grassunder: the map's static brush models (its entity lump's func_wall, func_illusionary, doors and the gates where
// the map puts them; not ones built round an origin of their own, which turn) whose bounds reach over a grass face, for
// roomOver. Once a build, on the main thread (COM_Parse).
void indexCovers(const qmodel_t* model)
{
    grassIndex.covers.clear();
    const char* data = model->entities;
    if (!data || !model->submodels || grassIndex.faces.empty())
    {
        return;
    }
    glm::vec3 grassLo{1e9f}, grassHi{-1e9f};
    for (const GrassFace& f : grassIndex.faces)
    {
        for (const glm::vec3& p : f.poly)
        {
            grassLo = glm::min(grassLo, p);
            grassHi = glm::max(grassHi, p);
        }
    }
    char classname[64]{};
    while ((data = COM_Parse(data)) && com_token[0] == '{')
    {
        classname[0]   = '\0';
        int  sub       = -1;
        bool hasOrigin = false;
        while ((data = COM_Parse(data)) && com_token[0] != '}')
        {
            char key[64];
            q_strlcpy(key, com_token, sizeof(key));
            if (!(data = COM_Parse(data)))
            {
                break;
            }
            if (!ZA_STRCMP(key, "classname"))
            {
                q_strlcpy(classname, com_token, sizeof(classname));
            }
            else if (!ZA_STRCMP(key, "model") && com_token[0] == '*')
            {
                sub = Q_atoi(com_token + 1);
            }
            else if (!ZA_STRCMP(key, "origin"))
            {
                float o[3]{};
                hasOrigin = sscanf(com_token, "%f %f %f", &o[0], &o[1], &o[2]) == 3 &&
                            (o[0] != 0.f || o[1] != 0.f || o[2] != 0.f);
            }
        }
        if (!data)
        {
            break;
        }
        const bool still = !ZA_STRCMP(classname, "func_wall") || !ZA_STRCMP(classname, "func_illusionary") ||
                           !ZA_STRCMP(classname, "func_door") || !ZA_STRCMP(classname, "func_door_secret") ||
                           !ZA_STRCMP(classname, "func_episodegate") || !ZA_STRCMP(classname, "func_bossgate");
        if (!still || hasOrigin || sub <= 0 || sub >= model->numsubmodels)
        {
            continue;
        }
        const dmodel_t& dm = model->submodels[sub];
        const glm::vec3 lo{dm.mins[0], dm.mins[1], dm.mins[2]};
        const glm::vec3 hi{dm.maxs[0], dm.maxs[1], dm.maxs[2]};
        if (hi.x < grassLo.x || lo.x > grassHi.x || hi.y < grassLo.y || lo.y > grassHi.y || hi.z < grassLo.z)
        {
            continue;
        }
        grassIndex.covers.pushBack(CoverModel{dm.headnode[0], lo - glm::vec3{1.f}, hi + glm::vec3{1.f}});
    }
}

// A chunk's xy rectangle, half open: [x0, x1) x [y0, y1).
struct ChunkRect
{
    float x0{0.f}, y0{0.f}, x1{0.f}, y1{0.f};

    [[nodiscard]] bool holds(const glm::vec3& p) const
    {
        return p.x >= x0 && p.x < x1 && p.y >= y0 && p.y < y1;
    }
};

// jobpool2: the rows of a face's grid one piece of its growth covers (tufts: its cell rows j; grout: its texel rows t),
// [from, to); `first`: the piece that also makes the band stubs ahead of the tufts. A face grown in pieces of
// consecutive rows, their lists joined in order, is the face grown whole (the rows are its loops' outer loop).
struct RowSpan
{
    int  from{INT_MIN};
    int  to{INT_MAX};
    bool first{true};
};

[[nodiscard]] ChunkRect rectOf(const ChunkKey& k)
{
    const float x0 = static_cast<float>(k.cx) * CHUNK_SIZE;
    const float y0 = static_cast<float>(k.cy) * CHUNK_SIZE;
    return ChunkRect{x0, y0, x0 + CHUNK_SIZE, y0 + CHUNK_SIZE};
}

// The texel range (s, t) of a face over a chunk's rectangle (clipped to the face's bounds and extents): its four
// corners on the face's plane through the texinfo (affine: the range is theirs). False if none.
[[nodiscard]] bool texelRange(const GrassFace& f, const msurface_t* surf, const ChunkRect& r, int& s0, int& s1, int& t0, int& t1)
{
    const float ax = za::max(r.x0, f.lo.x), bx = za::min(r.x1, f.hi.x);
    const float ay = za::max(r.y0, f.lo.y), by = za::min(r.y1, f.hi.y);
    if (ax > bx || ay > by)
    {
        return false;
    }
    const float dist = glm::dot(f.n, f.poly[0]);
    glm::vec2   lo{1e30f}, hi{-1e30f};
    for (int c = 0; c < 4; ++c)
    {
        const float     x  = (c & 1) ? bx : ax;
        const float     y  = (c & 2) ? by : ay;
        const glm::vec2 st = texelCoords(surf, glm::vec3{x, y, (dist - f.n.x * x - f.n.y * y) / za::max(f.n.z, 1e-3f)});
        lo                 = glm::min(lo, st);
        hi                 = glm::max(hi, st);
    }
    s0 = za::max(static_cast<int>(za::floor(lo.x)) - 1, surf->texturemins[0]);
    s1 = za::min(static_cast<int>(za::floor(hi.x)) + 2, surf->texturemins[0] + surf->extents[0]);
    t0 = za::max(static_cast<int>(za::floor(lo.y)) - 1, surf->texturemins[1]);
    t1 = za::min(static_cast<int>(za::floor(hi.y)) + 2, surf->texturemins[1] + surf->extents[1]);
    return s0 < s1 && t0 < t1;
}

// Grout weeds (grassgrout): on the face's texels that are grout lines (its mask through the texinfo's vecs, wrapping
// as the texture repeats: exact at any scale, offset or rotation), a weed now and then: in clusters along the lines
// (value noise GROUT_CLUSTER_CELL wide), with long bare runs (GROUT_BARE_CELL), more near crossings
// (vr_grass_grout_cross); each weed's blades rooted inside its texel, thinner and shorter than turf. Land only. The
// chunk's: the texels whose middle is in it.
void growGrout(const qmodel_t*         m,
               const GrassFace&        f,
               const ChunkRect&        r,
               const za::U32           room,
               za::Vector<BuiltBlade>& out,
               const RowSpan&          rows = RowSpan{})
{
    const msurface_t*  surf     = &m->surfaces[f.surfIdx];
    const TextureKind& tk       = state.kinds[static_cast<za::SizeT>(f.kindIdx)];
    const GroutMask&   mask     = tk.mask;
    const float        perTexel = za::clamp(vr_grass_grout_density.value, 0.f, 1.f) * groutLevel() * tk.mark.density;
    if (!mask.valid || perTexel <= 0.f || f.poly.size() < 3)
    {
        return;
    }
    const float (*v)[4] = surf->texinfo->vecs;
    const float lenS    = glm::length(glm::vec3{v[0][0], v[0][1], v[0][2]});
    const float lenT    = glm::length(glm::vec3{v[1][0], v[1][1], v[1][2]});
    if (lenS < 1e-4f || lenT < 1e-4f)
    {
        return;
    }
    int sMin = 0, sMax = 0, tMin = 0, tMax = 0;
    if (!texelRange(f, surf, r, sMin, sMax, tMin, tMax))
    {
        return;
    }
    const glm::vec3&             n        = f.n;
    const za::Vector<glm::vec3>& facePoly = f.poly;
    // (a texel's size in units: the weeds per unit of line the same at any texture scale)
    const float     pTexel  = perTexel * za::clamp(za::sqrt(1.f / (lenS * lenT)), 0.25f, 4.f);
    const float     dist    = glm::dot(facePoly[0], n);
    const float     crossX  = za::clamp(vr_grass_grout_cross.value, 0.f, 16.f);
    const float     hMax    = za::clamp(vr_grass_grout_height.value, 0.5f, 48.f) * tk.mark.height;
    const float     halfW   = za::clamp(vr_grass_grout_width.value, 0.25f, 12.f) * 0.5f;
    const glm::vec3 refAxis = za::fabs(n.x) < 0.9f ? glm::vec3{1.f, 0.f, 0.f} : glm::vec3{0.f, 1.f, 0.f};
    const glm::vec3 axisU   = glm::normalize(refAxis - n * glm::dot(refAxis, n));
    const glm::vec3 axisV   = glm::cross(n, axisU);
    za::U32         made    = 0;
    // (vr_grass_grout_show: the mask itself near the player, a short magenta stub on each line texel)
    const bool      show    = vr_grass_grout_show.value != 0.f;
    const bool      haveEye = cl.viewentity > 0 && cl.viewentity < cl.num_entities;
    const glm::vec3 eye     = haveEye ? glm::vec3{cl_entities[cl.viewentity].origin[0],
                                                  cl_entities[cl.viewentity].origin[1],
                                                  cl_entities[cl.viewentity].origin[2]}
                                      : glm::vec3{0.f};
    const int       tFrom   = za::max(tMin, rows.from);
    const int       tTo     = za::min(tMax, rows.to);
    for (int t = tFrom; t < tTo && made < room; ++t)
    {
        for (int s = sMin; s < sMax && made < room; ++s)
        {
            const za::U8 line = maskAt(mask, glm::vec2{static_cast<float>(s) + 0.5f, static_cast<float>(t) + 0.5f});
            if (!line)
            {
                continue;
            }
            glm::vec3 mid{0.f};
            if (!pointAtTexel(surf, n, dist, static_cast<float>(s) + 0.5f, static_cast<float>(t) + 0.5f, mid) ||
                !r.holds(mid) || !insidePoly(facePoly, n, mid, 0.f))
            {
                continue;
            }
            if (show && haveEye && glm::length(mid - eye) <= GROUT_SHOW_RADIUS)
            {
                GrassInstance inst{};
                inst.posHeight  = glm::vec4{mid, line == 2 ? 2.f : 1.2f}; // (taller at crossings)
                inst.normYaw    = glm::vec4{n, 0.f};
                inst.lightWidth = glm::vec4{6.f, 0.f, 6.f, 0.3f};
                inst.floorSeed  = glm::vec4{0.3f, 0.1f, 0.3f, 0.f};
                out.pushBack(BuiltBlade{inst, f.surfIdx, -1, false, false});
                ++made; // (the weeds grow too: on the stubs, the lines)
            }
            const za::U32 seed = static_cast<za::U32>(f.surfIdx) * 73856093u ^ static_cast<za::U32>(s) * 19349663u ^
                                 static_cast<za::U32>(t) * 83492791u;
            const float   p    = pTexel * (line == 2 ? crossX : 1.f);
            const float   roll = hashFloat(seed);
            if (roll >= p * GROUT_CLUSTER_MOST)
            {
                continue;
            }
            if (patchNoise(mid.x, mid.y, GROUT_BARE_CELL, 0x62617273u) < GROUT_BARE_CUT)
            {
                continue;
            }
            const float c = za::clamp((patchNoise(mid.x, mid.y, GROUT_CLUSTER_CELL, 0x67726f75u) - 0.35f) / 0.4f, 0.f, 1.f);
            if (roll >= p * GROUT_CLUSTER_MOST * c * c * (3.f - 2.f * c))
            {
                continue;
            }
            bool water = false;
            if (!rootLeaf(m, mid, n, water) || water)
            {
                continue;
            }
            // (the floor's colour round the weed: its tiles', not the dark grout's)
            glm::vec3 floorRgb{0.30f, 0.28f, 0.15f};
            glm::vec3 sum{0.f};
            float     got = 0.f;
            for (int q = 0; q < 4; ++q)
            {
                glm::vec3 rgb{0.f};
                if (sampleSurfaceTexel(m, surf, mid + (q & 1 ? axisU : axisV) * (q & 2 ? -5.f : 5.f), rgb))
                {
                    sum += rgb;
                    got += 1.f;
                }
            }
            if (got > 0.f)
            {
                floorRgb = sum / got;
            }
            za::U16         lmStyles[4]{};
            const glm::vec3 lm     = sampleSurfaceLightmap(surf, mid, lmStyles);
            const int       blades = 1 + (hashFloat(seed + 1u) < 0.45f ? 1 : 0) + (hashFloat(seed + 2u) < 0.2f ? 1 : 0);
            const float     weedH  = hMax * (0.45f + 0.55f * hashFloat(seed + 3u));
            for (int k = 0; k < blades && made < room; ++k)
            {
                const za::U32 sk = seed ^ (static_cast<za::U32>(k + 1) * 2654435761u);
                // rooted inside its texel (within 0.4 of a texel of its middle, both ways)
                const float js = static_cast<float>(s) + 0.5f + (hashFloat(sk + 1u) - 0.5f) * 0.8f;
                const float jt = static_cast<float>(t) + 0.5f + (hashFloat(sk + 2u) - 0.5f) * 0.8f;
                glm::vec3   root{0.f};
                bool        rootWater = false;
                if (!pointAtTexel(surf, n, dist, js, jt, root) || !insidePoly(facePoly, n, root, 0.f) ||
                    !rootLeaf(m, root, n, rootWater) || rootWater)
                {
                    continue;
                }
                const float weedBladeH = weedH * (0.6f + 0.4f * hashFloat(sk + 3u));
                const float weedYaw    = hashFloat(sk + 4u) * 6.2831853f;
                if (!roomOver(m, m->hulls[0].firstclipnode, root, n, bladeForward(n, weedYaw), weedBladeH)) // (grassunder)
                {
                    continue;
                }
                GrassInstance inst{};
                inst.posHeight  = glm::vec4{root - n * 0.35f, weedBladeH};
                inst.normYaw    = glm::vec4{n, weedYaw};
                inst.lightWidth = glm::vec4{lm, halfW * (0.75f + 0.5f * hashFloat(sk + 5u))};
                inst.floorSeed  = glm::vec4{floorRgb, thinning::seedWithRank(hashFloat(sk + 6u), hashFloat(sk + 7u))};
                for (int i = 0; i < 4; ++i)
                {
                    inst.lightStyles[i] = lmStyles[i];
                }
                out.pushBack(BuiltBlade{inst, f.surfIdx, f.texSlot, true, true, false});
                ++made;
            }
        }
    }
}

// (vr_grass_grout_show on a Grass mark with a band, grassmarks: a short green stub on each texel within
// GROUT_SHOW_RADIUS whose height is in the band, low..band: where its tufts may grow)
void bandStubs(const qmodel_t*         m,
               const GrassFace&        f,
               const ChunkRect&        r,
               const float             band,
               const float             low,
               const za::U32           room,
               za::Vector<BuiltBlade>& out)
{
    const msurface_t*  surf    = &m->surfaces[f.surfIdx];
    const TextureKind& tk      = state.kinds[static_cast<za::SizeT>(f.kindIdx)];
    const bool         haveEye = cl.viewentity > 0 && cl.viewentity < cl.num_entities;
    int                sMin = 0, sMax = 0, tMin = 0, tMax = 0;
    if (!tk.mask.valid || !haveEye || f.poly.size() < 3 || !texelRange(f, surf, r, sMin, sMax, tMin, tMax))
    {
        return;
    }
    const glm::vec3 eye{cl_entities[cl.viewentity].origin[0],
                        cl_entities[cl.viewentity].origin[1],
                        cl_entities[cl.viewentity].origin[2]};
    const float     dist  = glm::dot(f.poly[0], f.n);
    za::U32         stubs = 0;
    for (int t = tMin; t < tMax; ++t)
    {
        for (int s = sMin; s < sMax; ++s)
        {
            if (stubs >= room)
            {
                return;
            }
            const glm::vec2 st{static_cast<float>(s) + 0.5f, static_cast<float>(t) + 0.5f};
            const float     h = maskHeightAt(tk.mask, st);
            glm::vec3       at{0.f};
            if (h > band || h < low || !pointAtTexel(surf, f.n, dist, st.x, st.y, at) || !r.holds(at) ||
                !insidePoly(f.poly, f.n, at, 0.f) || glm::length(at - eye) > GROUT_SHOW_RADIUS)
            {
                continue;
            }
            GrassInstance inst{};
            inst.posHeight  = glm::vec4{at, 1.2f};
            inst.normYaw    = glm::vec4{f.n, 0.f};
            inst.lightWidth = glm::vec4{0.f, 6.f, 0.f, 0.3f};
            inst.floorSeed  = glm::vec4{0.1f, 0.3f, 0.1f, 0.f};
            out.pushBack(BuiltBlade{inst, f.surfIdx, -1, false, false});
            ++stubs;
        }
    }
}

// A face's tufts in one chunk (grassstream): on a world-aligned jittered grid over the floor's xy, one cell per tuft
// at the face's density (its cells the smaller on a slope: the same tufts per unit of floor), each cell's point hashed
// from the face's grid seed and the cell; kept where it is on the face and in the chunk. So a chunk grows alone
// exactly as in the whole map, and the same on every machine.
void growTufts(const qmodel_t*         model,
               const GrassFace&        f,
               const ChunkRect&        r,
               const za::U32           room,
               za::Vector<BuiltBlade>& out,
               za::U32&                landCells,
               const RowSpan&          rows = RowSpan{})
{
    const GrowParams&  P    = grassIndex.grow;
    const msurface_t*  surf = &model->surfaces[f.surfIdx];
    const TextureKind& tk   = state.kinds[static_cast<za::SizeT>(f.kindIdx)];
    const glm::vec3&   n    = f.n;
    // (a Grass mark's band: tufts only on texels between its low and its band)
    const float band   = kindBand(tk);
    const float low    = f.kind == SurfaceKind::LandGrass ? tk.mark.low : 0.f;
    const bool  banded = band < 1.f || low > 0.f;
    za::U32     made   = 0;
    if (banded && vr_grass_grout_show.value != 0.f && rows.first)
    {
        const za::SizeT before = out.size();
        bandStubs(model, f, r, band, low, room, out);
        made += static_cast<za::U32>(out.size() - before);
    }
    const float surfaceTufts = P.tuftsPerArea * tk.mark.density *
                               ((f.kind == SurfaceKind::UnderwaterOnly) ? UNDERWATER_SEABED_DENSITY_SCALE : 1.f);
    const float ax = za::max(r.x0, f.lo.x), bx = za::min(r.x1, f.hi.x);
    const float ay = za::max(r.y0, f.lo.y), by = za::min(r.y1, f.hi.y);
    if (surfaceTufts <= 0.f || n.z <= 0.f || ax > bx || ay > by)
    {
        return;
    }
    const float cell = 1.f / za::sqrt(surfaceTufts / n.z); // (xy cells: a sloped face's floor is n.z of its xy)
    const int   i0   = static_cast<int>(za::floor(ax / cell));
    const int   i1   = static_cast<int>(za::floor(bx / cell));
    const int   j0   = static_cast<int>(za::floor(ay / cell));
    const int   j1   = static_cast<int>(za::floor(by / cell));
    const float dist = glm::dot(n, f.poly[0]);

    // The floor's own plane axes (a tuft's blades spread on it).
    const glm::vec3 refAxis = za::fabs(n.x) < 0.9f ? glm::vec3{1.f, 0.f, 0.f} : glm::vec3{0.f, 1.f, 0.f};
    const glm::vec3 axisU   = glm::normalize(refAxis - n * glm::dot(refAxis, n));
    const glm::vec3 axisV   = glm::cross(n, axisU);

    const int jFrom = za::max(j0, rows.from);
    const int jTo   = za::min(j1, rows.to == INT_MAX ? INT_MAX : rows.to - 1); // (inclusive)
    for (int j = jFrom; j <= jTo && made < room; ++j)
    {
        for (int i = i0; i <= i1 && made < room; ++i)
        {
            const za::U32 s0 = hashU32(f.seed ^ static_cast<za::U32>(i) * 73856093u ^ static_cast<za::U32>(j) * 19349663u);
            const float     x = (static_cast<float>(i) + hashFloat(s0 + 21u)) * cell;
            const float     y = (static_cast<float>(j) + hashFloat(s0 + 22u)) * cell;
            const glm::vec3 pos{x, y, (dist - n.x * x - n.y * y) / n.z};
            if (!r.holds(pos) || !insidePoly(f.poly, n, pos, 0.f))
            {
                continue;
            }
            landCells += f.kind == SurfaceKind::LandGrass ? 1u : 0u;
            if (banded)
            {
                const float h = maskHeightAt(tk.mask, texelCoords(surf, pos));
                if (h > band || h < low)
                {
                    continue;
                }
            }

            bool isWater = false;
            if (!rootLeaf(model, pos, n, isWater))
            {
                continue;
            }
            if (!isWater && f.kind == SurfaceKind::UnderwaterOnly)
            {
                continue;
            }
            // Kelp only in its patches and thinner; land tufts in patches with bare floor between; swamp floors
            // sparser.
            if (isWater ? (patchNoise(pos.x, pos.y, KELP_PATCH_CELL, 0x6b656c70u) < KELP_PATCH_CUT ||
                           hashFloat(s0 + 11u) > KELP_KEEP)
                        : (hashFloat(s0 + 11u) > f.keep ||
                           patchNoise(pos.x, pos.y, P.spacing * BARE_CELL_SPACINGS, 0x62617265u) < P.bare))
            {
                continue;
            }

            // The floor texel's colour under the tuft (the blades' colour family) and how mossy it is.
            glm::vec3 floorRgb{0.30f, 0.28f, 0.15f};
            float     greenBias = 1.f;
            if (sampleSurfaceTexel(model, surf, pos, floorRgb))
            {
                // (the floor's colour round the tuft, not one speck's: four more texels 6 units out)
                glm::vec3 sum = floorRgb;
                float     got = 1.f;
                for (int q = 0; q < 4; ++q)
                {
                    const glm::vec3 off = (q & 1 ? axisU : axisV) * (q & 2 ? -6.f : 6.f);
                    glm::vec3       rgb{0.f};
                    if (sampleSurfaceTexel(model, surf, pos + off, rgb))
                    {
                        sum += rgb;
                        got += 1.f;
                    }
                }
                floorRgb          = sum / got;
                const float maxRB = za::max(floorRgb.r, floorRgb.b);
                const float luma  = floorRgb.r * 0.299f + floorRgb.g * 0.587f + floorRgb.b * 0.114f;
                // On mixed mossy-stone textures (like ground1_6), greener/earthy texels grow taller tufts.
                const float mossy = za::clamp((floorRgb.g - floorRgb.b) * 2.5f + (0.45f - luma) * 0.5f, -0.35f, 0.55f);
                greenBias         = za::clamp(0.85f + mossy, 0.55f, 1.35f);
                // Bright neutral grey stone specks thin out so grass clusters in crevices and moss.
                if (!isWater && luma > 0.42f && (floorRgb.g - maxRB) < 0.03f)
                {
                    if (hashFloat(s0 + 9u) > 0.52f)
                    {
                        continue;
                    }
                    greenBias *= 0.72f;
                }
            }
            za::U16         lmStyles[4]{};
            const glm::vec3 lm = sampleSurfaceLightmap(surf, pos, lmStyles);

            // The tuft: its height (most short), its blades (5-9 at clump 7) fanning out of the middle.
            const float tuftH      = tk.mark.height *
                                     (isWater ? (14.f + hashFloat(s0 + 3u) * 18.f) * za::clamp(greenBias, 0.75f, 1.25f)
                                              : (P.hMin + (P.hMax - P.hMin) * hashFloat(s0 + 3u) * hashFloat(s0 + 6u)) *
                                                    za::clamp(greenBias, 0.7f, 1.2f));
            const float meanBlades = isWater ? za::max(2.f, P.clump * 0.45f) : P.clump;
            const int   blades = za::max(1, static_cast<int>(meanBlades * (0.6f + 0.8f * hashFloat(s0 + 4u)) + 0.5f));
            const float turn   = hashFloat(s0 + 5u) * 6.2831853f;
            const float halfW  = isWater ? P.bladeW * 0.6f : P.bladeW;
            bool        first  = !isWater;
            // grassunder: the box round every blade's room-over lines (along the normal from COVER_START to the
            // tuft's height, plus a reach on the floor's plane: its roots' spread and its splay; such a reach spans
            // sqrt(1 - n_i^2) of itself on axis i): in one open leaf of the world and clear of the static brush models,
            // no blade is looked at on its own; else its blades' lines traced from the node the box is in
            bool roomy     = P.cover <= 0.f;
            int  worldNode = model->hulls[0].firstclipnode;
            if (!roomy)
            {
                const float     reach = halfW * 2.f * TUFT_SPREAD + tuftH * P.coverLean + 0.5f;
                const float     top   = za::max(tuftH * P.cover, COVER_START + 0.5f);
                const glm::vec3 span  = reach * glm::vec3{za::sqrt(za::max(1.f - n.x * n.x, 0.f)),
                                                          za::sqrt(za::max(1.f - n.y * n.y, 0.f)),
                                                          za::sqrt(za::max(1.f - n.z * n.z, 0.f))} +
                                        glm::vec3{0.1f};
                const glm::vec3 lo    = glm::min(pos + n * COVER_START, pos + n * top) - span;
                const glm::vec3 hi    = glm::max(pos + n * COVER_START, pos + n * top) + span;
                worldNode             = hullBoxNode(model, worldNode, lo, hi);
                roomy                 = worldNode < 0 && worldNode != CONTENTS_SOLID && worldNode != CONTENTS_SKY;
                for (za::SizeT c = 0; c < grassIndex.covers.size() && roomy; ++c)
                {
                    const CoverModel& cm = grassIndex.covers[c];
                    roomy = hi.x < cm.lo.x || lo.x > cm.hi.x || hi.y < cm.lo.y || lo.y > cm.hi.y || hi.z < cm.lo.z ||
                            lo.z > cm.hi.z;
                }
            }
            for (int k = 0; k < blades && made < room; ++k)
            {
                const za::U32   sk  = s0 ^ (static_cast<za::U32>(k + 1) * 2654435761u);
                const float     ang = turn + 6.2831853f * (static_cast<float>(k) + 0.7f * (hashFloat(sk + 1u) - 0.5f)) /
                                                 static_cast<float>(blades);
                const float     ca  = za::cos(ang);
                const float     sa  = za::sin(ang);
                const glm::vec3 outV = axisU * ca + axisV * sa; // splaying out of the tuft
                const glm::vec3 root = pos + outV * (halfW * 2.f * TUFT_SPREAD * (0.25f + 0.75f * hashFloat(sk + 2u)));
                bool            bladeWater = false;
                if (!rootLeaf(model, root, n, bladeWater) || bladeWater != isWater)
                {
                    continue;
                }
                // yaw: the blade's forward (the shader's bladeFwd = cross(normal, right)) points out of the tuft
                const float   yaw = ang - 1.5707963f;
                GrassInstance inst{};
                const float   h = tuftH * (0.6f + 0.4f * hashFloat(sk + 3u));
                const float   w = halfW * (0.75f + 0.5f * hashFloat(sk + 4u));
                if (!roomy &&
                    !roomOver(model, worldNode, root, n, outV, h)) // (grassunder: no blade poking up through a floor over it)
                {
                    continue;
                }
                // Sink root 0.35 units into floor so slopes never show floating roots.
                inst.posHeight  = glm::vec4{root - n * 0.35f, h};
                inst.normYaw    = glm::vec4{n, yaw};
                inst.lightWidth = glm::vec4{lm, isWater ? -w : w};
                inst.floorSeed  = glm::vec4{floorRgb,
                                            thinning::seedWithRank(hashFloat(sk + 5u),
                                                                   thinning::tuftRank(k, blades, hashFloat(s0 + 12u)))};
                for (int i = 0; i < 4; ++i)
                {
                    inst.lightStyles[i] = lmStyles[i];
                }
                out.pushBack(
                    BuiltBlade{inst, f.surfIdx, f.texSlot, false, banded || f.kind == SurfaceKind::UnderwaterOnly, first});
                first = false;
                ++made;
            }
        }
    }
}

// One chunk's blades, from the faces over it (its tufts centred in it; a few blades of an edge tuft stray a unit out);
// the turf grid cells it went through added to `landCells`. Reads only the index, the kinds and the world: chunks are
// grown on the job pool at once (streamChunks), each into its own list.
void growChunk(const qmodel_t* model, const ChunkKey& key, const za::U32 room, za::Vector<BuiltBlade>& out, za::U32& landCells)
{
    out.clear();
    const auto it = grassIndex.chunkFaces.find(key);
    if (it == grassIndex.chunkFaces.end())
    {
        return;
    }
    const ChunkRect r = rectOf(key);
    for (const za::U32 fi : it->second)
    {
        const GrassFace& f    = grassIndex.faces[fi];
        const za::U32    have = static_cast<za::U32>(out.size());
        if (have >= room)
        {
            break;
        }
        if (f.kind == SurfaceKind::Grout)
        {
            growGrout(model, f, r, room - have, out);
        }
        else
        {
            growTufts(model, f, r, room - have, out, landCells);
        }
    }
}

// The map's grass faces (the scan): pass 1 of a build. Every eligible face, its area (the cap's), its texture's tally
// and the chunks its xy bounds touch.
void indexFaces(const qmodel_t* model, double& landArea)
{
    grassIndex.faces.clear();
    grassIndex.chunkFaces.clear();
    grassIndex.keys.clear();
    landArea              = 0.0; // (turf textures' faces: the build line's blades per area)
    const za::U32 mapSeed = static_cast<za::U32>(
        debris::hashString(state.builtMapName.empty() ? "" : state.builtMapName.cStr()));

    za::Vector<glm::vec3> poly;
    // The world's own faces only (not its brush entities': doors, lifts and func_walls move or vanish).
    const int firstSurf = za::max(model->firstmodelsurface, 0);
    const int lastSurf  = za::min(firstSurf + model->nummodelsurfaces, model->numsurfaces);
    for (int i = firstSurf; i < lastSurf; ++i)
    {
        const msurface_t* surf = &model->surfaces[i];
        if (surf->flags & (SURF_DRAWSKY | SURF_DRAWTURB | SURF_DRAWTILED | SURF_DRAWBACKGROUND))
        {
            continue;
        }
        const texture_t* tx = surf::texture(model, surf);
        if (!tx || !surf->plane)
        {
            continue;
        }
        if (tx->type == TEXTYPE_SKY || TEXTYPE_ISLIQUID(tx->type) || tx->type == TEXTYPE_CUTOUT)
        {
            continue;
        }
        const glm::vec3 n = surf::outwardNormal(surf);
        if (n.z < MIN_FLOOR_NORMAL_Z)
        {
            if (classifyTextureName(tx->name) != SurfaceKind::None)
            {
                ++state.rejectedSlopeSurfaces;
            }
            continue;
        }
        const int         kindIdx = textureKindIndex(tx);
        const SurfaceKind kind    = state.kinds[static_cast<za::SizeT>(kindIdx)].kind;
        if (kind == SurfaceKind::None || (kind == SurfaceKind::Grout && groutLevel() <= 0.f))
        {
            continue;
        }
        surf::polygon(model, surf, poly);
        if (poly.size() < 3)
        {
            continue;
        }
        float area = 0.f;
        for (za::SizeT v = 1; v + 1 < poly.size(); ++v)
        {
            area += 0.5f * glm::length(glm::cross(poly[v] - poly[0], poly[v + 1] - poly[0]));
        }
        if (area < 4.f)
        {
            continue;
        }
        landArea += kind == SurfaceKind::LandGrass ? static_cast<double>(area) : 0.0;
        int texSlot = -1;
        for (za::SizeT m = 0; m < state.matchedTextures.size(); ++m)
        {
            if (state.matchedTextures[m].tex == tx)
            {
                texSlot = static_cast<int>(m);
                break;
            }
        }
        if (texSlot < 0)
        {
            texSlot = static_cast<int>(state.matchedTextures.size());
            state.matchedTextures.pushBack(MatchedTexture{tx, 0, 0, kind == SurfaceKind::UnderwaterOnly});
        }
        ++state.matchedTextures[static_cast<za::SizeT>(texSlot)].surfaces;
        const bool swampy = containsCI(tx->name, "swamp") || containsCI(tx->name, "bog") || containsCI(tx->name, "mud");
        state.groutSurfaces += kind == SurfaceKind::Grout ? 1u : 0u;

        GrassFace f{};
        f.surfIdx = i;
        f.kind    = kind;
        f.texSlot = texSlot;
        f.keep    = swampy ? SWAMP_KEEP : 1.f;
        f.kindIdx = kindIdx;
        f.n       = n;
        f.lo      = glm::vec2{1e30f};
        f.hi      = glm::vec2{-1e30f};
        for (const glm::vec3& pv : poly)
        {
            f.lo = glm::min(f.lo, glm::vec2{pv});
            f.hi = glm::max(f.hi, glm::vec2{pv});
        }
        const za::U32 planeIdx = static_cast<za::U32>(surf->plane - model->planes) * 2u +
                                 ((surf->flags & SURF_PLANEBACK) ? 1u : 0u);
        f.seed = hashU32(mapSeed ^ static_cast<za::U32>(debris::hashString(tx->name)) ^ hashU32(planeIdx + 0x9e3779b9u));
        f.poly           = poly;
        const za::U32 fi = static_cast<za::U32>(grassIndex.faces.size());
        grassIndex.faces.pushBack(static_cast<GrassFace&&>(f));

        const ChunkKey a = chunkOf(grassIndex.faces[fi].lo.x, grassIndex.faces[fi].lo.y);
        const ChunkKey b = chunkOf(grassIndex.faces[fi].hi.x, grassIndex.faces[fi].hi.y);
        for (za::I32 cy = a.cy; cy <= b.cy; ++cy)
        {
            for (za::I32 cx = a.cx; cx <= b.cx; ++cx)
            {
                grassIndex.chunkFaces[ChunkKey{cx, cy}].pushBack(fi);
            }
        }
    }
    for (const auto& [key, list] : grassIndex.chunkFaces)
    {
        grassIndex.keys.pushBack(key);
    }
    za::quickSort(grassIndex.keys.begin(), grassIndex.keys.end(), [](const ChunkKey& p, const ChunkKey& q) {
        return p.cy != q.cy ? p.cy < q.cy : p.cx < q.cx;
    });
}

[[nodiscard]] const GrassInstance& instanceOf(const BuiltBlade& b)
{
    return b.inst;
}
[[nodiscard]] const GrassInstance& instanceOf(const GrassInstance& b)
{
    return b;
}

// A chunk's blades' hash (FNV-1a over each one's instance bytes, summed: a kept chunk holds them in rank order): grown
// alone or in the whole map, the same (T: BuiltBlade, or the GrassInstance a kept chunk holds of each).
template <typename T>
[[nodiscard]] za::U64 bladesHash(const za::Vector<T>& list)
{
    za::U64 sum = 0;
    for (const T& b : list)
    {
        za::U64     h     = 1469598103934665603ull;
        const auto* bytes = reinterpret_cast<const unsigned char*>(&instanceOf(b));
        for (za::SizeT i = 0; i < sizeof(GrassInstance); ++i)
        {
            h = (h ^ bytes[i]) * 1099511628211ull;
        }
        sum += h;
    }
    return sum;
}

// A chunk's bounds and count from its blades.
[[nodiscard]] GrassChunk chunkFromBlades(const ChunkKey& key, const za::Vector<BuiltBlade>& list, za::U32& masked)
{
    GrassChunk c{};
    c.cx    = key.cx;
    c.cy    = key.cy;
    c.count = static_cast<za::U32>(list.size());
    c.mins  = glm::vec3{1e9f};
    c.maxs  = glm::vec3{-1e9f};
    for (const BuiltBlade& blade : list)
    {
        masked += blade.masked ? 1u : 0u;
        const glm::vec3 p{blade.inst.posHeight};
        // (the tallest blade, height x2 at vr_grass_height 2, bent over: its reach)
        const float pad = blade.inst.posHeight.w * 2.0f + 8.f;
        c.mins          = glm::min(c.mins, p - glm::vec3{pad, pad, 4.f});
        c.maxs          = glm::max(c.maxs, p + glm::vec3{pad, pad, pad});
    }
    return c;
}

// How far (xy) a point is from a chunk's square.
[[nodiscard]] float chunkDistance(const ChunkKey& k, const glm::vec3& p)
{
    const ChunkRect r  = rectOf(k);
    const float     dx = za::max(za::max(r.x0 - p.x, p.x - r.x1), 0.f);
    const float     dy = za::max(za::max(r.y0 - p.y, p.y - r.y1), 0.f);
    return za::sqrt(dx * dx + dy * dy);
}

// geomodphys: whether a carved box meets the chunk's square (any height; an edge tuft's blades stray a little out).
[[nodiscard]] bool chunkCarved(const ChunkKey& key)
{
    const ChunkRect r = rectOf(key);
    return carvedecor::boxesMeet(glm::vec3{r.x0 - 8.f, r.y0 - 8.f, -1e9f}, glm::vec3{r.x1 + 8.f, r.y1 + 8.f, 1e9f});
}

// Whether `p` is in one of the boxes (lo, hi pairs).
[[nodiscard]] bool inBounds(const za::Vector<glm::vec3>& boxes, const glm::vec3& p)
{
    for (za::SizeT k = 0; k + 1 < boxes.size(); k += 2)
    {
        const glm::vec3& lo = boxes[k];
        const glm::vec3& hi = boxes[k + 1];
        if (p.x >= lo.x && p.y >= lo.y && p.z >= lo.z && p.x <= hi.x && p.y <= hi.y && p.z <= hi.z)
        {
            return true;
        }
    }
    return false;
}

// The boxes on a chunk's square, grown by the check's reach, into carveScratch.boxes.
void boxesOn(const glm::vec3& rlo, const glm::vec3& rhi)
{
    carveScratch.boxes.clear();
    for (int i = 0, n = geomod::boxCount(); i < n; ++i)
    {
        glm::vec3 lo, hi;
        geomod::box(i, lo, hi);
        if (lo.x <= rhi.x && hi.x >= rlo.x && lo.y <= rhi.y && hi.y >= rlo.y)
        {
            carveScratch.boxes.pushBack(lo - 4.f);
            carveScratch.boxes.pushBack(hi + 4.f);
        }
    }
}

// Blade `i` left out or shown again. Whether that is another answer than before.
bool setGone(ChunkBlades& blades, const za::SizeT i, const bool gone)
{
    const bool was = !blades.gone.empty() && blades.gone[i] != 0;
    if (gone == was)
    {
        return false;
    }
    if (blades.gone.empty())
    {
        blades.gone.resize(blades.all.size(), 0);
    }
    blades.gone[i] = gone ? 1 : 0;
    blades.goneCount += gone ? 1u : 0u;
    blades.goneCount -= gone ? 0u : 1u;
    carvedDropped += gone ? 1u : 0u;
    carvedBack += gone ? 0u : 1u;
    if (blades.goneCount == 0)
    {
        blades.gone.clear();
    }
    return true;
}

[[nodiscard]] bool floorGone(const GrassInstance& b)
{
    return carvedecor::supportGone(glm::vec3{b.posHeight}, -glm::vec3{b.normYaw});
}

// A new chunk's blades checked against the carved world: `gone` set for each whose floor is no longer there (the solid
// 2 units under the root, into the floor: carvedecor::supportGone). Only a blade in a carved box can have lost it (a
// carve changes nothing outside its box; the boxes' bounds grown by the check's reach).
void checkCarved(const ChunkKey& key, ChunkBlades& blades)
{
    const ChunkRect r = rectOf(key);
    boxesOn(glm::vec3{r.x0 - 8.f, r.y0 - 8.f, -1e9f}, glm::vec3{r.x1 + 8.f, r.y1 + 8.f, 1e9f});
    for (za::SizeT i = 0; i < blades.all.size(); ++i)
    {
        if (inBounds(carveScratch.boxes, glm::vec3{blades.all[i].posHeight}))
        {
            (void)setGone(blades, i, floorGone(blades.all[i]));
        }
    }
}

// The blades of a kept chunk a change may have taken the floor of (or given it back), to be checked: those in the
// changed bounds and in a carved box, or left out till now.
void askAgain(const ChunkKey& key, ChunkBlades& blades, const cells::Taken& taken)
{
    const ChunkRect r = rectOf(key);
    const glm::vec3 rlo{r.x0 - 8.f, r.y0 - 8.f, -1e9f};
    const glm::vec3 rhi{r.x1 + 8.f, r.y1 + 8.f, 1e9f};
    boxesOn(rlo, rhi);
    carveScratch.changes.clear();
    for (za::SizeT k = 0; k + 1 < taken.boxes.size(); k += 2)
    {
        const glm::vec3 &lo = taken.boxes[k], &hi = taken.boxes[k + 1];
        if (lo.x <= rhi.x && hi.x >= rlo.x && lo.y <= rhi.y && hi.y >= rlo.y)
        {
            carveScratch.changes.pushBack(lo);
            carveScratch.changes.pushBack(hi);
        }
    }
    for (za::SizeT i = 0; i < blades.all.size(); ++i)
    {
        const glm::vec3 p{blades.all[i].posHeight};
        if ((!taken.all && !inBounds(carveScratch.changes, p)) ||
            (!inBounds(carveScratch.boxes, p) && (blades.gone.empty() || blades.gone[i] == 0)))
        {
            continue;
        }
        if (blades.asked.empty())
        {
            blades.asked.resize(blades.all.size(), 0);
        }
        if (!blades.asked[i])
        {
            blades.asked[i] = 1;
            blades.waiting.pushBack(static_cast<za::U32>(i));
        }
    }
}

// The waiting blades' floors looked up until `until` (Sys_DoubleTime; a few at least). Whether all are done. `checked`:
// counts them.
bool checkWaiting(ChunkBlades& blades, const double until, za::U32& checked)
{
    for (za::U32 n = 1; !blades.waiting.empty(); ++n)
    {
        const za::U32 i = blades.waiting.back();
        blades.waiting.popBack();
        blades.asked[i] = 0;
        blades.changed  = setGone(blades, i, floorGone(blades.all[i])) || blades.changed;
        ++checked;
        if (n % 16 == 0 && !blades.waiting.empty() && Sys_DoubleTime() >= until)
        {
            return false;
        }
    }
    blades.asked.clear();
    return true;
}

// ... its blades that are not left out, into `shown` (the buffer's).
void packShown(const ChunkBlades& blades, za::Vector<GrassInstance>& shown)
{
    shown.clear();
    shown.reserve(blades.all.size() - blades.goneCount);
    for (za::SizeT i = 0; i < blades.all.size(); ++i)
    {
        if (blades.gone.empty() || blades.gone[i] == 0)
        {
            shown.pushBack(blades.all[i]);
        }
    }
}

// Which of thinning::STEPS steps of rank a blade is in.
[[nodiscard]] za::U32 rankStep(const GrassInstance& b)
{
    return za::min(static_cast<za::U32>(thinning::rankOf(b) * static_cast<float>(thinning::STEPS)), thinning::STEPS - 1);
}

// A chunk's counts by rank, from the blades in its buffer.
template <typename T>
void countRanks(GrassChunk& c, const za::Vector<T>& shown)
{
    for (za::U32& n : c.ranked)
    {
        n = 0;
    }
    for (const T& b : shown)
    {
        ++c.ranked[rankStep(instanceOf(b)) + 1];
    }
    for (za::U32 i = 1; i <= thinning::STEPS; ++i)
    {
        c.ranked[i] += c.ranked[i - 1];
    }
}

// How many of a chunk's blades can stand `dist` from the eye: its first ones.
[[nodiscard]] za::U32 standing(const GrassChunk& c, const float dist)
{
    const float share = thinning::share(dist);
    return share >= 1.f ? c.count : c.ranked[static_cast<za::U32>(share * static_cast<float>(thinning::STEPS)) + 1];
}

// A carved floor may replace the chunk after the shadow atlas has used its old blades.
void uploadBlades(GrassChunk& chunk, const za::Vector<GrassInstance>& shown)
{
    if (chunk.vbo.id)
    {
        qvk_buffer_destroy(&chunk.vbo);
        --state.liveBuffers;
    }
    if (!shown.empty())
    {
        chunk.vbo = qvk_buffer_create("vr_grass chunk",
                                      static_cast<uint32_t>(shown.size() * sizeof(GrassInstance)),
                                      shown.data());
        ++state.liveBuffers;
    }
}

// A kept chunk freed (its buffer deleted; the last one takes its place).
void freeChunk(const za::SizeT i)
{
    GrassChunk& c = state.chunks[i];
    if (c.vbo.id)
    {
        qvk_buffer_destroy(&c.vbo);
        --state.liveBuffers;
    }
    state.liveBlades -= c.count;
    grassIndex.live.erase(ChunkKey{c.cx, c.cy});
    chunkBlades.erase(ChunkKey{c.cx, c.cy});
    if (i + 1 != state.chunks.size())
    {
        state.chunks[i]                                                   = state.chunks.back();
        grassIndex.live[ChunkKey{state.chunks[i].cx, state.chunks[i].cy}] = static_cast<za::U32>(i);
    }
    state.chunks.popBack();
    ++state.stream.freed;
}

// A chunk grown (`blades`, in `growMs`) kept: its blades in a buffer of their own (none if nothing grew: kept, not
// grown again).
void keepChunk(const ChunkKey& key, const za::Vector<BuiltBlade>& blades, const double growMs)
{
    const double t0     = Sys_DoubleTime();
    za::U32      masked = 0;
    GrassChunk   c      = chunkFromBlades(key, blades, masked);
    ChunkBlades& kept   = chunkBlades[key]; // (grassblast: all its blades stay here)
    kept.all.clear();
    kept.all.reserve(c.count);
    kept.roots.clear();
    if (masked)
    {
        kept.roots.reserve(cutBuckets + masked);
        kept.roots.resize(cutBuckets, CutLink{});
    }
    // grassfar: in rank order (counted by step first: each step's first place, then each blade to its own)
    countRanks(c, blades);
    za::U32 place[thinning::STEPS];
    ZA_MEMCPY(place, c.ranked, sizeof(place));
    growScratch.order.resize(blades.size());
    for (za::SizeT i = 0; i < blades.size(); ++i)
    {
        growScratch.order[place[rankStep(blades[i].inst)]++] = static_cast<za::U32>(i);
    }
    for (const za::U32 i : growScratch.order)
    {
        const BuiltBlade& b = blades[i];
        if (b.masked)
        {
            const auto& p      = b.inst.posHeight;
            const auto  bucket = cutBucket(static_cast<int>(za::floor(p.x / burnmap::CELL)),
                                           static_cast<int>(za::floor(p.y / burnmap::CELL)));
            const auto  node   = static_cast<za::U32>(kept.roots.size());
            kept.roots.pushBack(CutLink{static_cast<za::U32>(kept.all.size()), kept.roots[bucket].next});
            kept.roots[bucket].next = node;
        }
        kept.all.pushBack(b.inst);
    }
    kept.gone.clear();
    kept.goneCount = 0;
    kept.waiting.clear();
    kept.asked.clear();
    kept.changed                           = false;
    const za::Vector<GrassInstance>* shown = &kept.all;
    if (chunkCarved(key))
    {
        checkCarved(key, kept);
    }
    if (kept.goneCount > 0)
    {
        // (geomodphys: the blades whose floor is gone left out of the buffer)
        packShown(kept, growScratch.packed);
        shown   = &growScratch.packed;
        c.count = static_cast<za::U32>(shown->size());
        countRanks(c, *shown);
    }
    if (c.count > 0)
    {
        uploadBlades(c, *shown);
    }
    grassIndex.live[key] = static_cast<za::U32>(state.chunks.size());
    state.chunks.pushBack(c);
    state.liveBlades += c.count;
    ++state.stream.grown;
    state.stream.mostChunkMs = za::max(state.stream.mostChunkMs, growMs + (Sys_DoubleTime() - t0) * 1000.0);
}

// jobpool2: chunks grown in pieces on the job pool: each face of each chunk, in runs of PIECE_ROWS rows of its grid
// (growTufts' cell rows, growGrout's texel rows: its loops' outer loop), each piece into its own list; a chunk's lists
// joined in face and row order are the chunk grown whole (growChunk), the same blades in the same order. One big chunk
// (vrstart's, ~20 ms: vr_grass_stream_test's slowest) is so spread over the cores, not only many chunks at once. A
// chunk whose pieces together pass its room (MAX_CHUNK_BLADES: a piece grows with all of it) is grown again whole here:
// the cap's cut-off is growChunk's.
constexpr int PIECE_ROWS = 4; // rows a piece
// A call whose pieces weigh less than this (a tuft cell 100, a grout texel 1: ~2 and ~0.02 us each on a desktop CPU,
// vrstart and e1m4) runs them on the caller: ~0.3 ms, past which the split (20-40 us to start a helper) pays.
constexpr za::U64 SPLIT_WORK = 15000;

struct GrowPiece
{
    za::U32 chunk{0}; // (the call's keys' index)
    za::U32 face{0};  // (grassIndex.faces)
    RowSpan rows;
};

// The pieces of a call, each one's blades and CPU time (kept between calls: no allocation a streamed chunk).
struct PieceScratch
{
    za::Vector<GrowPiece>              pieces;
    za::Vector<za::Vector<BuiltBlade>> blades;
    za::Vector<double>                 ms;
    za::Vector<za::SizeT>              total; // (each chunk's blades: within its room?)
};
// seat-shared: scratch.
PieceScratch pieceScratch;

// The rows [lo, hi) and the columns of face f's grid over the chunk (as growTufts and growGrout loop them); false if
// none. (Planning only: the first piece starts at INT_MIN and the last ends at INT_MAX, so the pieces cover every row
// whatever this says.)
[[nodiscard]] bool faceRows(const qmodel_t* model, const GrassFace& f, const ChunkRect& r, int& lo, int& hi, int& cols)
{
    const msurface_t* surf = &model->surfaces[f.surfIdx];
    if (f.kind == SurfaceKind::Grout)
    {
        int s0 = 0, s1 = 0, t0 = 0, t1 = 0;
        if (f.poly.size() < 3 || !texelRange(f, surf, r, s0, s1, t0, t1))
        {
            return false;
        }
        lo   = t0;
        hi   = t1;
        cols = s1 - s0;
        return true;
    }
    const TextureKind& tk           = state.kinds[static_cast<za::SizeT>(f.kindIdx)];
    const float        surfaceTufts = grassIndex.grow.tuftsPerArea * tk.mark.density *
                                      ((f.kind == SurfaceKind::UnderwaterOnly) ? UNDERWATER_SEABED_DENSITY_SCALE : 1.f);
    const float        ax = za::max(r.x0, f.lo.x), bx = za::min(r.x1, f.hi.x);
    const float        ay = za::max(r.y0, f.lo.y), by = za::min(r.y1, f.hi.y);
    if (surfaceTufts <= 0.f || f.n.z <= 0.f || ax > bx || ay > by)
    {
        return false;
    }
    const float cell = 1.f / za::sqrt(surfaceTufts / f.n.z);
    lo               = static_cast<int>(za::floor(ay / cell));
    hi               = static_cast<int>(za::floor(by / cell)) + 1;
    cols             = static_cast<int>(za::floor(bx / cell)) - static_cast<int>(za::floor(ax / cell)) + 1;
    return true;
}

jobs::Site piecesSite{"grass chunk pieces"}; // seat-shared: the call site's counters (vr_jobs_sites)

// Chunks keys[0..count) grown into lists[0..count), the CPU milliseconds each took into ms[0..count).
void growChunksInPieces(const qmodel_t*                     model,
                        const ChunkKey*                     keys,
                        const za::SizeT                     count,
                        za::Vector<za::Vector<BuiltBlade>>& lists,
                        za::Vector<double>&                 ms)
{
    za::Vector<GrowPiece>& pieces = pieceScratch.pieces;
    pieces.clear();
    za::U64 work = 0;
    for (za::SizeT c = 0; c < count; ++c)
    {
        const auto it = grassIndex.chunkFaces.find(keys[c]);
        if (it == grassIndex.chunkFaces.end())
        {
            continue;
        }
        const ChunkRect r = rectOf(keys[c]);
        for (const za::U32 fi : it->second)
        {
            int        lo = 0, hi = 0, cols = 0;
            const bool grows = faceRows(model, grassIndex.faces[fi], r, lo, hi, cols);
            if (grows && hi > lo) // (a small face's work counted too: many of them split as well, gemrev4 4.4)
            {
                work += static_cast<za::U64>(hi - lo) * static_cast<za::U64>(za::max(cols, 1)) *
                        (grassIndex.faces[fi].kind == SurfaceKind::Grout ? 1u : 100u);
            }
            if (!grows || hi - lo <= PIECE_ROWS)
            {
                pieces.pushBack(GrowPiece{static_cast<za::U32>(c), fi, RowSpan{}}); // (whole: also a face growing none)
                continue;
            }
            for (int from = lo; from < hi; from += PIECE_ROWS)
            {
                const int to = from + PIECE_ROWS >= hi ? INT_MAX : from + PIECE_ROWS;
                pieces.pushBack(
                    GrowPiece{static_cast<za::U32>(c), fi, RowSpan{from == lo ? INT_MIN : from, to, from == lo}});
            }
        }
    }
    za::Vector<za::Vector<BuiltBlade>>& made = pieceScratch.blades;
    if (made.size() < pieces.size())
    {
        made.resize(pieces.size());
    }
    pieceScratch.ms.resize(pieces.size());
    jobs::parallelFor(piecesSite,
                      pieces.size(),
                      1,
                      [&](const za::SizeT begin, const za::SizeT end)
    {
        for (za::SizeT p = begin; p < end; ++p)
        {
            const double            t0   = Sys_DoubleTime();
            const GrowPiece&        g    = pieces[p];
            const GrassFace&        f    = grassIndex.faces[g.face];
            const ChunkRect         r    = rectOf(keys[g.chunk]);
            za::Vector<BuiltBlade>& list = made[p];
            list.clear();
            za::U32 landCells = 0;
            if (f.kind == SurfaceKind::Grout)
            {
                growGrout(model, f, r, MAX_CHUNK_BLADES, list, g.rows);
            }
            else
            {
                growTufts(model, f, r, MAX_CHUNK_BLADES, list, landCells, g.rows);
            }
            pieceScratch.ms[p] = (Sys_DoubleTime() - t0) * 1000.0;
        }
    },
                      pieces.size() > 1 && work >= SPLIT_WORK);
    lists.resize(count);
    ms.resize(count);
    for (za::SizeT c = 0; c < count; ++c)
    {
        lists[c].clear();
        ms[c] = 0.0;
    }
    za::Vector<za::SizeT>& total = pieceScratch.total;
    total.clear();
    total.resize(count, 0);
    for (za::SizeT p = 0; p < pieces.size(); ++p)
    {
        total[pieces[p].chunk] += made[p].size();
        ms[pieces[p].chunk] += pieceScratch.ms[p];
    }
    for (za::SizeT c = 0; c < count; ++c)
    {
        lists[c].reserve(za::min(total[c], static_cast<za::SizeT>(MAX_CHUNK_BLADES)));
    }
    for (za::SizeT p = 0; p < pieces.size(); ++p)
    {
        const za::U32 c = pieces[p].chunk;
        if (total[c] <= MAX_CHUNK_BLADES)
        {
            for (const BuiltBlade& b : made[p])
            {
                lists[c].pushBack(b);
            }
        }
    }
    for (za::SizeT c = 0; c < count; ++c)
    {
        if (total[c] > MAX_CHUNK_BLADES)
        {
            za::U32 landCells = 0;
            growChunk(model, keys[c], MAX_CHUNK_BLADES, lists[c], landCells);
        }
    }
}

// A chunk grown (in pieces) and kept.
void makeChunk(const qmodel_t* model, const ChunkKey& key)
{
    const double t0 = Sys_DoubleTime();
    growChunksInPieces(model, &key, 1, growScratch.ahead, growScratch.aheadMs);
    keepChunk(key, growScratch.ahead[0], (Sys_DoubleTime() - t0) * 1000.0);
}

// jobpool: the chunks a frame grows at once (streamChunks' first `count` wanted: the one under the view, or all of
// them) grown on the job pool (in pieces: jobpool2), then kept in order on this thread (the buffers: Vulkan). The same
// blades, chunks and order as one at a time; the lists freed after (a teleport's or a build's: not every frame).
void makeChunksAtOnce(const qmodel_t* model, const za::SizeT count)
{
    za::Vector<ChunkKey>& keys = growScratch.aheadKeys;
    keys.clear();
    for (za::SizeT i = 0; i < count; ++i)
    {
        keys.pushBack(growScratch.wanted[i].key);
    }
    growChunksInPieces(model, keys.data(), count, growScratch.ahead, growScratch.aheadMs);
    for (za::SizeT i = 0; i < count; ++i)
    {
        keepChunk(keys[i], growScratch.ahead[i], growScratch.aheadMs[i]);
    }
    growScratch.ahead.clear();
    pieceScratch.blades.clear();
}

// geomodphys: the boxes or the brushes changed (carvedecor::changed): each kept chunk they reach has its blades'
// floors checked again and, if a blade's went (or came back: a box removed), its buffer written again, over as many frames
// as that takes (CARVE_MS).
// worldcells: only the chunks whose blades a change reaches (vr_worldcells.hpp; was every chunk under any box).
// grassblast: use the blades every chunk keeps. Check only blades in the changed bounds and in a box.
void carveRefresh()
{
    const bool changes = cells::take(carveCells, carveTaken);
    if (!changes && !carveScratch.waiting)
    {
        return;
    }
    QVR_PROFILE("grass carved");
    const double tStart              = Sys_DoubleTime();
    CarveStat&   st                  = carveStats[carveStatCount++ % CARVE_STATS];
    st                               = CarveStat{};
    st.frame                         = host_framecount;
    st.live                          = static_cast<int>(state.chunks.size());
    st.all                           = carveTaken.all;
    za::Vector<GrassInstance>& shown = growScratch.packed;
    for (GrassChunk& c : state.chunks)
    {
        const ChunkKey key{c.cx, c.cy};
        if (!changes || !carveTaken.meets(c.mins - 8.f, c.maxs + 8.f))
        {
            continue; // (no change near its blades: they are as they were; also a hole on another floor than theirs)
        }
        const auto it = chunkBlades.find(key);
        if (it == chunkBlades.end() || it->second.all.empty() || (it->second.goneCount == 0 && !chunkCarved(key)))
        {
            continue; // (no blades, or no box on it and none of its blades left out)
        }
        ++st.met;
        st.blades += static_cast<za::U32>(it->second.all.size());
        askAgain(key, it->second, carveTaken);
    }
    // The floors looked up and the buffers written, a share of each frame until all are (a load's at once: no blade
    // seen standing over a hole it was saved without).
    const double until   = st.all ? 1e300 : tStart + carve::smallShare(CARVE_MS) * 0.001;
    bool         wrote   = false;
    carveScratch.waiting = false;
    for (GrassChunk& c : state.chunks)
    {
        const auto it = chunkBlades.find(ChunkKey{c.cx, c.cy});
        if (it == chunkBlades.end() || (it->second.waiting.empty() && !it->second.changed))
        {
            continue;
        }
        ChunkBlades& blades = it->second;
        const double tCheck = Sys_DoubleTime();
        const bool   asked  = !blades.waiting.empty();
        const bool   done   = checkWaiting(blades, until, st.checked);
        const double tWrite = Sys_DoubleTime();
        st.checkMs += (tWrite - tCheck) * 1000.0;
        if (!done || (blades.changed && (asked || wrote) && tWrite >= until))
        {
            carveScratch.waiting = true; // (the rest, or its buffer, in the next frame)
            break;
        }
        if (!blades.changed)
        {
            continue;
        }
        blades.changed = false;
        wrote          = true;
        ++st.uploads;
        packShown(blades, shown);
        state.liveBlades += static_cast<za::U32>(shown.size());
        state.liveBlades -= c.count;
        c.count = static_cast<za::U32>(shown.size());
        countRanks(c, shown);
        uploadBlades(c, shown);
        st.uploadMs += (Sys_DoubleTime() - tWrite) * 1000.0;
    }
    st.totalMs = (Sys_DoubleTime() - tStart) * 1000.0;
    carveAllKept += st.all && st.met > 0 ? 1 : 0;
    cells::noteRebuilt(carveCells, st.met);
}

// Grass streamed round the view (grassstream): the chunks within Grass Distance (and a margin) grown, nearest first,
// in all directions, a frame's growing kept to STREAM_BUDGET_MS (the chunks within STREAM_NOW of the view at once: a
// teleport); the chunks past the margin and a chunk more (no grow/free flicker at an edge) freed. `all`: every chunk
// in reach now (a build's first frame, the tests).
void streamChunks(const SeatCtx& ctx, const bool all)
{
    const auto*      model   = ctx.client().worldmodel;
    const auto&      view    = ctx.eye();
    const double     t0      = Sys_DoubleTime();
    const float      maxDist = drawDistance();
    const float      loadR   = maxDist + STREAM_MARGIN;
    const float      freeR   = loadR + CHUNK_SIZE;
    const OtherViews others{ctx};
    int              freed = 0;
    for (za::SizeT i = state.chunks.size(); i-- > 0;)
    {
        const ChunkKey key{state.chunks[i].cx, state.chunks[i].cy};
        if (chunkDistance(key, view) > freeR && !others.nearChunk(key, freeR, chunkDistance))
        {
            freeChunk(i);
            ++freed;
        }
    }
    growScratch.wanted.clear();
    const ChunkKey a = chunkOf(view.x - loadR, view.y - loadR);
    const ChunkKey b = chunkOf(view.x + loadR, view.y + loadR);
    for (za::I32 cy = a.cy; cy <= b.cy; ++cy)
    {
        for (za::I32 cx = a.cx; cx <= b.cx; ++cx)
        {
            const ChunkKey k{cx, cy};
            const float    d = chunkDistance(k, view);
            if (d <= loadR && grassIndex.live.find(k) == grassIndex.live.end() &&
                grassIndex.chunkFaces.find(k) != grassIndex.chunkFaces.end())
            {
                growScratch.wanted.pushBack(WantedChunk{k, d});
            }
        }
    }
    za::quickSort(growScratch.wanted.begin(), growScratch.wanted.end(), [](const WantedChunk& p, const WantedChunk& q) {
        return p.dist < q.dist;
    });
    // (the chunks grown whatever the budget, nearest first: two or more on the job pool at once)
    za::SizeT atOnce = 0;
    while (atOnce < growScratch.wanted.size() && (all || growScratch.wanted[atOnce].dist <= STREAM_NOW))
    {
        ++atOnce;
    }
    int grown = 0;
    if (atOnce > 1)
    {
        makeChunksAtOnce(model, atOnce);
        grown = static_cast<int>(atOnce);
    }
    for (za::SizeT i = static_cast<za::SizeT>(grown); i < growScratch.wanted.size(); ++i)
    {
        const WantedChunk& w = growScratch.wanted[i];
        if (!all && w.dist > STREAM_NOW && grown > 0 && (Sys_DoubleTime() - t0) * 1000.0 >= STREAM_BUDGET_MS)
        {
            break;
        }
        makeChunk(model, w.key);
        ++grown;
    }
    StreamStats& s = state.stream;
    s.lastGrown    = grown;
    s.lastFreed    = freed;
    s.waiting      = static_cast<int>(growScratch.wanted.size()) - grown;
    s.lastMs       = (Sys_DoubleTime() - t0) * 1000.0;
    s.mostMs       = all ? s.mostMs : za::max(s.mostMs, s.lastMs);
    s.mostBlades   = za::max(s.mostBlades, state.liveBlades);
    s.mostChunks   = za::max(s.mostChunks, static_cast<int>(state.chunks.size()));
}

// The whole map grown on the CPU (no buffers): its counts (vr_grass_info, the marks page), the samples (vr_grass_goto)
// and, for the tests, every blade kept with its surface (vr_grass_test) and each chunk's hash (vr_grass_stream_test).
void growWhole(const qmodel_t* model)
{
    const double t0 = Sys_DoubleTime();
    state.cpuInstances.clear();
    state.cpuSurfaces.clear();
    state.cpuGrout.clear();
    grassIndex.wholeHash.clear();
    for (MatchedTexture& m : state.matchedTextures)
    {
        m.blades = 0;
    }
    state.totalInstances      = 0;
    state.underwaterInstances = 0;
    state.groutBlades         = 0;
    state.landTufts           = 0;
    state.landBlades          = 0;
    state.hasLandSample       = false;
    state.hasWaterSample      = false;
    state.hasGroutSample      = false;
    state.wholeGrown          = true;
    state.wholeHashAll        = 1469598103934665603ull;
    growScratch.landCells     = 0;
    coveredBlades.storeRelaxed(0u);
    za::U32 bestLand = 0, bestGrout = 0, bestWater = 0;
    for (const ChunkKey& key : grassIndex.keys)
    {
        za::Vector<BuiltBlade>& list = growScratch.blades;
        growChunk(model, key, MAX_CHUNK_BLADES, list, growScratch.landCells);
        if (list.empty())
        {
            continue;
        }
        grassIndex.wholeHash[key] = bladesHash(list);
        za::U32 land = 0, grout = 0;
        for (const BuiltBlade& blade : list)
        {
            const GrassInstance& inst = blade.inst;
            if (state.keepCpuCopy)
            {
                state.cpuInstances.pushBack(inst);
                state.cpuSurfaces.pushBack(blade.surf);
                state.cpuGrout.pushBack(blade.grout ? 1 : 0);
            }
            if (blade.texSlot >= 0)
            {
                ++state.matchedTextures[static_cast<za::SizeT>(blade.texSlot)].blades;
            }
            const bool isLand = inst.lightWidth.a > 0.f;
            land += isLand ? 1u : 0u;
            grout += blade.grout ? 1u : 0u;
            state.underwaterInstances += isLand ? 0u : 1u;
            state.groutBlades += blade.grout ? 1u : 0u;
            if (isLand && !blade.grout && blade.texSlot >= 0)
            {
                state.landTufts += blade.tuftStart ? 1u : 0u;
                ++state.landBlades;
            }
        }
        state.totalInstances += static_cast<za::U32>(list.size());
        state.wholeHashAll = (state.wholeHashAll ^ grassIndex.wholeHash[key]) * 1099511628211ull;

        // The samples (vr_grass_goto, vr_grass_test): a blade amid the chunk with the most grass (and kelp).
        const za::U32 water = static_cast<za::U32>(list.size()) - land;
        for (int kind = 0; kind < 2; ++kind)
        {
            const za::U32 have = kind == 0 ? land : water;
            za::U32&      best = kind == 0 ? bestLand : bestWater;
            if (have <= best)
            {
                continue;
            }
            best         = have;
            za::U32 seen = 0;
            for (const BuiltBlade& blade : list)
            {
                if ((blade.inst.lightWidth.a > 0.f) == (kind == 0) && seen++ == have / 2)
                {
                    (kind == 0 ? state.sampleLandPos : state.sampleWaterPos) = glm::vec3{blade.inst.posHeight};
                    (kind == 0 ? state.hasLandSample : state.hasWaterSample) = true;
                    break;
                }
            }
        }
        if (grout > bestGrout)
        {
            bestGrout    = grout;
            za::U32 seen = 0;
            for (const BuiltBlade& blade : list)
            {
                if (blade.grout && seen++ == grout / 2)
                {
                    state.sampleGroutPos = glm::vec3{blade.inst.posHeight};
                    state.hasGroutSample = true;
                    break;
                }
            }
        }
    }
    const double ms    = (Sys_DoubleTime() - t0) * 1000.0;
    state.coveredWhole = coveredBlades.loadRelaxed();
    Con_DPrintf(
        "vr_grass: whole map grown: %u blades (%u underwater, %u left out under cover) in %zu chunks, %.1f ms; land turf "
        "%u tufts %u blades on %.0f sq u: %.4f a sq u; its grid %u cells, %.5f a sq u (Density / Spacing^2 %.5f)\n",
        state.totalInstances,
        state.underwaterInstances,
        state.coveredWhole,
        static_cast<size_t>(grassIndex.wholeHash.size()),
        ms,
        state.landTufts,
        state.landBlades,
        state.landArea,
        state.landArea > 0.f ? static_cast<float>(state.landBlades) / state.landArea : 0.f,
        growScratch.landCells,
        state.landArea > 0.f ? static_cast<float>(growScratch.landCells) / state.landArea : 0.f,
        grassIndex.grow.tuftsPerArea);
}

// The whole map's counts and samples, grown if not yet this build.
void ensureWhole()
{
    if (!state.wholeGrown && state.builtModel && state.builtModel == cl.worldmodel)
    {
        growWhole(state.builtModel);
    }
}

// A build (grassstream): the map's grass faces found and indexed (pass 1), its chunks then grown round the view as it
// moves (streamChunks: the first frame every chunk in reach). The whole map is grown on the CPU only for the tests,
// vr_grass_goto and the counts (growWhole).
void buildForWorld(const qmodel_t* model)
{
    const double t0 = Sys_DoubleTime();
    releaseGpuBuffers();
    releaseWorldIndex(); // (marks, bands and the grout tunables may have changed: every texture's kind made again)
    state.groutBlades   = 0;
    state.groutSurfaces = 0;
    state.stream        = StreamStats{};
    state.streamAll     = true;

    const float density = za::clamp(vr_grass_density.value, 0.2f, 2.5f);
    state.builtModel    = model;
    state.builtWorldGen = worldGeneration();
    state.builtDensity  = density;
    state.builtMapName  = (model && model->name[0]) ? za::String{model->name} : za::String{};
    ++state.builds;

    if (!model || model->type != mod_brush || !model->surfaces || model->numsurfaces <= 0)
    {
        state.lastBuildMs = (Sys_DoubleTime() - t0) * 1000.0;
        return;
    }

    // Pass 1: the eligible faces (grassstream: no cap on the whole map's blades; the same density on any map, only the
    // chunks round the view kept).
    double landArea = 0.0;
    indexFaces(model, landArea);
    state.matchedSurfaces = static_cast<za::U32>(grassIndex.faces.size());

    // Tufts per area: density / spacing^2; blades per tuft: vr_grass_clump on average (bare patches thin it more).
    const za::Array<float, SHAPE_COUNT> shape = buildShape();
    GrowParams&                         P     = grassIndex.grow;
    P.clump                                   = shape[0];
    P.spacing                                 = shape[1];
    P.bare                                    = shape[2];
    P.bladeW                                  = shape[3] * 0.5f;
    P.hMin                                    = shape[4];
    P.hMax                                    = shape[5];
    P.tuftsPerArea                            = density / (P.spacing * P.spacing);
    P.cover                                   = shape[15];
    P.coverLean                               = shape[16];
    indexCovers(model);
    state.builtShape     = shape;
    state.landArea       = static_cast<float>(landArea);
    state.lastBuildMs    = (Sys_DoubleTime() - t0) * 1000.0;
    za::SizeT indexBytes = grassIndex.faces.size() * sizeof(GrassFace);
    for (const GrassFace& f : grassIndex.faces)
    {
        indexBytes += f.poly.size() * sizeof(glm::vec3);
    }
    Con_DPrintf("vr_grass: indexed %u surfaces (%u steep/wall rejected) over %zu chunks (%.2f MB) in %.1f ms\n",
                state.matchedSurfaces,
                state.rejectedSlopeSurfaces,
                static_cast<size_t>(grassIndex.keys.size()),
                static_cast<double>(indexBytes) / (1024.0 * 1024.0),
                state.lastBuildMs);
    if (state.keepCpuCopy)
    {
        growWhole(model); // (the tests: every blade checked)
    }
}

// 0 at or below 0, 1 at or above 1, smooth between.
// The bend map's fade (vr_grassbend.cpp): a body's crush holds out to its start from the view and is gone by its end
// (inside the map's window; Grass Distance's own fade is nearer by default). vr_grass_walkaway and vr_grass_test
// check the blade against it.
[[nodiscard]] glm::vec2 crushFadeSpan()
{
    return bendmap::fadeSpan();
}

// Whether a bender at `pos` reaching `reach` round it touches any grass chunk (its blades' heights above it): one over
// bare floor bends nothing and is not splatted.
[[nodiscard]] bool nearGrass(const glm::vec3& pos, const float reach)
{
    constexpr float BLADE_REACH = 48.f; // (a blade leans this far over at most; its tip this high over its chunk)
    const float     r           = reach + BLADE_REACH;
    for (const GrassChunk& c : state.chunks)
    {
        if (pos.x > c.mins.x - r && pos.x < c.maxs.x + r && pos.y > c.mins.y - r && pos.y < c.maxs.y + r &&
            pos.z > c.mins.z - r && pos.z < c.maxs.z + BLADE_REACH + r)
        {
            return true;
        }
    }
    return false;
}

// The live crush angle (degrees, vr_grass_crush): the tests' "lies flat" limits follow it (his tunables move it).
[[nodiscard]] float crushDegrees()
{
    return za::clamp(vr_grass_crush.value, 0.f, 88.f);
}

// How a model stands on the grass (grassv2): two feet, four, or one footprint (items, gibs, heads, anything else).
enum class Gait : za::U8
{
    Footprint,
    Biped,
    Quadruped,
};

[[nodiscard]] Gait gaitOf(const qmodel_t* m)
{
    if (containsCI(m->name, "dog"))
    {
        return Gait::Quadruped;
    }
    constexpr const char* BIPEDS[] =
        {"player", "soldier", "enforcer", "knight", "ogre", "shambler", "zombie", "demon", "shalrath", "boss"};
    for (const char* b : BIPEDS)
    {
        if (containsCI(m->name, b))
        {
            return Gait::Biped;
        }
    }
    return Gait::Footprint;
}

// The frame's splats (vr_grass_info, vr_grass_test).
struct SplatCount
{
    int shapes{0};
    int walkers{0};
    int bodies{0};
    int rings{0};
    int hands{0};
};

// A walker's bend: its legs' push round it (pushRadius, no crush) and a crush circle under each foot (vr_grass_foot,
// times its size: halfWidth over a player's 16); its feet across its yaw (`yaw` degrees), a quadruped's fore and aft
// too. Footprint: one crush circle of its half width (crushReach times) under its middle instead.
void splatWalker(const glm::vec3& bottom,
                 const glm::vec2& vel,
                 const float      yaw,
                 const float      halfWidth,
                 const Gait       gait,
                 const float      pushRadius,
                 const float      dur,
                 const float      crushReach,
                 SplatCount&      n)
{
    ++n.walkers;
    if (gait == Gait::Footprint)
    {
        const float foot = 0.5f * za::clamp(halfWidth, 4.f, 40.f) * crushReach;
        bendmap::splatCircle(bendmap::Circle{bottom, vel, pushRadius, 1.f, foot, 1.f, dur, true, halfWidth});
        return;
    }
    bendmap::splatCircle(bendmap::Circle{bottom, vel, pushRadius, 1.f, 0.f, 0.f, dur});
    const float foot = za::clamp(vr_grass_foot.value, 0.f, 64.f) * za::clamp(halfWidth / 16.f, 0.6f, 2.5f) * crushReach;
    if (foot <= 0.f)
    {
        return;
    }
    const float     a = yaw * (3.14159265f / 180.f);
    const glm::vec3 fwd{za::cos(a), za::sin(a), 0.f};
    const glm::vec3 right{fwd.y, -fwd.x, 0.f};
    // Keep the paired foot pads under the stance even when their radius is small.
    const float spread = gait == Gait::Biped ? za::min(halfWidth * 0.4f, foot * 0.72f) : halfWidth * 0.4f;
    if (gait == Gait::Biped)
    {
        bendmap::splatCircle(bendmap::Circle{bottom + right * spread, vel, 0.f, 0.f, foot, 1.f, dur});
        bendmap::splatCircle(bendmap::Circle{bottom - right * spread, vel, 0.f, 0.f, foot, 1.f, dur});
        return;
    }
    for (int i = 0; i < 4; ++i)
    {
        const float     side = (i & 1) ? 0.8f : -0.8f;
        const float     fore = (i & 2) ? 0.9f : -0.9f;
        const glm::vec3 at   = bottom + right * (spread * side) + fwd * (halfWidth * fore);
        bendmap::splatCircle(bendmap::Circle{at, vel, 0.f, 0.f, foot, 1.f, dur});
    }
}

// Put a player's pads under the drawn soles, even when their head leans away.
// Hidden rigs, demos and stale poses after a teleport keep the paired stance.
void splatPlayer(int player, const glm::vec3& feet, const glm::vec2& v, float yaw, float radius, float dur, float crushReach, SplatCount& n)
{
    avatar::Skeleton rig;
    const bool       posed = player == 0 ? avatar::skeleton(rig) : mpavatar::drawnSkeleton(player, rig);
    glm::vec3        sole[2];
    bool             usable = posed && rig.legs;
    for (int i = 0; usable && i < 2; ++i)
    {
        // The ankle is a quarter of the sole's length from the heel (bloodprints).
        sole[i]           = rig.ankle[i] + (rig.toe[i] - rig.ankle[i]) / 3.f;
        sole[i].z         = rig.ankle[i].z - rig.sole[i];
        const glm::vec3 d = sole[i] - feet;
        usable            = glm::dot(d, d) < 48.f * 48.f;
    }
    if (!usable)
    {
        splatWalker(feet, v, yaw, PLAYER_FOOTPRINT, Gait::Biped, radius, dur, crushReach, n);
        return;
    }
    ++n.walkers;
    const float foot = za::clamp(vr_grass_foot.value, 0.f, 64.f) * crushReach;
    for (const glm::vec3& at : sole)
    {
        const float pressure = 1.f - geom::smoothstep(1.5f, 5.f, at.z - feet.z);
        bendmap::splatCircle(bendmap::Circle{at, v, radius, 0.8f, foot, pressure, dur, true});
    }
}

// Optional torso pressure for players who turn it back on.
constexpr float BODY_EYE_HEIGHT = 36.f;
// Lying flat: your body's length on the grass behind your head (units).
constexpr float BODY_LYING_LENGTH = 56.f;

// grassslide: sliding, your body down on the grass along the slide's way (`vel`; still: `yaw`) -- a band `radius` a
// side from vr_grass_slide_length's 0.4 behind your feet to its 0.6 ahead (the legs first, the trunk leant back),
// pushed along the way and crushed vr_grass_slide_crush, springing back over vr_grass_slide_recover once you are past
// (longer than a foot's: the trail stays flattened behind you). A row a frame: at a slide's speed (8 u a frame at 72
// Hz, 30 at 20 Hz) each frame's row overlaps the last, so the trail has no gaps. Returns the circles splatted.
int splatSlide(const glm::vec3& feet, const glm::vec2& vel, const float yaw, const float radius, const float crushReach)
{
    const float     a     = yaw * (3.14159265f / 180.f);
    const glm::vec2 dir   = glm::dot(vel, vel) > 1.f ? glm::normalize(vel) : glm::vec2{za::cos(a), za::sin(a)};
    const float     len   = za::clamp(vr_grass_slide_length.value, 0.f, 160.f) * za::max(crushReach, 0.25f);
    const float     crush = za::clamp(vr_grass_slide_crush.value, 0.f, 1.f);
    const float     dur   = za::clamp(vr_grass_slide_recover.value, 0.05f, 20.f);
    const int       steps = 1 + static_cast<int>(len / za::max(radius * 0.75f, 4.f));
    for (int i = 0; i <= steps; ++i)
    {
        const float     along = len * (static_cast<float>(i) / static_cast<float>(steps) - 0.4f);
        const glm::vec3 at    = feet + glm::vec3{dir * along, 0.f};
        bendmap::splatCircle(bendmap::Circle{at, vel, radius * 1.5f, 1.f, radius, crush, dur});
    }
    return steps + 1;
}

// grassshade: the light styles' levels now (the world's, r_lightbuffer: 1 for 'm'; r_fullbright's style 0 at 1),
// 4 a vec4, for GrassInstance::lightStyles.
void fillLightStyles(GrassUbo& ubo)
{
    for (int i = 0; i < MAX_LIGHTSTYLES; ++i)
    {
        ubo.lightStyles[i / 4][i % 4] = r_lightbuffer.lightstyles[i];
    }
}

void pileSplat(); // (vr_grass_test's still pile: below)
void fillDlights(GrassUbo& ubo);

// Box3D's broad radius includes six extra units (nine on a ragdoll limb).
// Use the physical footprint with enough margin for the four-unit bend grid.
[[nodiscard]] float propRadius(float broad, float footprint)
{
    return 0.5f * za::min(broad, za::max(3.f, footprint + 1.f)) * za::clamp(vr_grass_bend_prop.value, 0.f, 6.f);
}

void updateFrameUbo(const SeatCtx& ctx, const bool first)
{
    const double now = ctx.client().time > 0.0 ? ctx.client().time : realtime;
    float        dt  = static_cast<float>(now - state.lastUpdateTime);
    if (dt < 0.f || dt > 0.25f)
    {
        dt = 0.016f;
    }
    if (first)
    {
        state.lastUpdateTime = now;

        // Advance impulses & remove expired ones
        int writeIdx = 0;
        for (int i = 0; i < state.impulseCount; ++i)
        {
            Impulse& imp = state.impulses[static_cast<za::SizeT>(i)];
            imp.age += dt;
            if (imp.age * imp.speed < imp.maxRadius)
            {
                if (writeIdx != i)
                {
                    state.impulses[static_cast<za::SizeT>(writeIdx)] = imp;
                }
                ++writeIdx;
            }
        }
        state.impulseCount = writeIdx;
    }
    else
    {
        dt = 0.f;
    }
    const glm::vec3 camPos   = ctx.eye(); // (a gate's view drawn first: its camera's, seatviews)
    const float     maxDist  = drawDistance();
    const int       quality  = za::clamp(static_cast<int>(vr_grass_quality.value), 0, 2);
    const int       segments = quality + MIN_SEGMENTS; // 2 (Low), 3 (Medium), 4 (High)
    const bool      interact = (vr_grass_interact.value != 0.f);
    const float     windStr  = weather::windStrength(za::clamp(vr_grass_wind.value, 0.f, 2.5f)); // (a map's own)
    const float     hScale   = za::clamp(vr_grass_height.value, 0.4f, 2.0f);
    const float     spring   = za::clamp(vr_grass_spring.value, 0.f, 1.f);

    GrassUbo& ubo = state.views.get(ctx).ubo;
    ubo.params0   = glm::vec4{static_cast<float>(now), windStr, maxDist, hScale};
    ubo.params1   = glm::vec4{maxDist * thinning::FADE_START, static_cast<float>(segments), burnmap::cutSpan(), 0.f};
    ubo.thin    = glm::vec4{thinning::start(), thinning::power(), za::clamp(vr_grass_thin_wide.value, 1.f, 16.f), 0.f};
    ubo.params2 = glm::vec4{0.f,
                            interact ? 1.f : 0.f,
                            za::clamp(vr_grass_bend.value, 0.f, 8.f),
                            za::clamp(vr_grass_lean.value, 0.f, 5.f)};
    ubo.params3 = glm::vec4{za::clamp(vr_grass_gust.value, 0.f, 10.f),
                            za::clamp(vr_grass_texel.value, 0.f, 8.f),
                            za::clamp(vr_grass_bend_max.value, 0.f, 180.f) * (3.14159265f / 180.f),
                            weather::windCode()};
    ubo.look0   = glm::vec4{za::clamp(vr_grass_desat.value, 0.f, 1.f),
                            za::clamp(vr_grass_bright.value, 0.f, 5.f),
                            za::clamp(vr_grass_tip.value, 0.f, 4.f),
                            za::clamp(vr_grass_root.value, 0.f, 3.f)};
    ubo.look1   = glm::vec4{za::clamp(vr_grass_floor_mix.value, 0.f, 1.f),
                            za::clamp(vr_grass_mottle.value, 0.f, 1.f),
                            za::clamp(vr_grass_speckle.value, 0.f, 1.f),
                            za::clamp(vr_grass_contact.value, 0.f, 1.f)}; // (grassshade: contact shading)
    ubo.params4 = glm::vec4{za::clamp(vr_grass_crush.value, 0.f, 88.f) * (3.14159265f / 180.f),
                            za::clamp(vr_grass_bend_root.value, 0.f, 1.f),
                            burnfx::fireGlow(), // (drillburn s3: the fire's glow on burning blades)
                            0.f};

    // The bend map (grassv2): every bender splatted as shapes, what they leave springing back by its own age (no slots:
    // every one near grass in the map's window counts, out to its edge).
    // Throttle updates above ~77 Hz when no blast has just begun and the camera hasn't shifted a tile (the GPU shader
    // smoothly decays existing bends with `now`; a blast's ring goes out in the same steps as at a headset's 72 Hz).
    const bool runBends = interact && (state.lastBendNow < 0.0 || now < state.lastBendNow ||
                                       (now - state.lastBendNow) >= 0.013 || state.impulseCount > state.lastActiveImpulses ||
                                       glm::distance(camPos, state.lastBendCam) >= 32.f || !first);
    SplatCount n;
    if (runBends)
    {
        state.lastBendNow = now;
        state.lastBendCam = camPos;
        QVR_PROFILE("grass bends");
        bendmap::frameBegin(camPos, static_cast<float>(now), spring);
        const glm::vec2 fade       = bendmap::fadeSpan();
        const float     gather     = fade.y + 64.f;
        const float     gather2    = gather * gather;
        const float     crushReach = za::clamp(vr_grass_crush_radius.value, 0.f, 4.f);
        const float     dur        = za::clamp(vr_grass_recover.value, 0.05f, 20.f);
        auto            wanted     = [&](const glm::vec3& pos, const float reach)
        {
            const glm::vec3 d = pos - camPos;
            return glm::dot(glm::vec2{d}, glm::vec2{d}) <= gather2 && nearGrass(pos, reach);
        };

        // Local player feet. Slides always have a trail, torso pressure is opt-in.
        const bool hasPlayer = ctx.viewEntity() > 0 && ctx.viewEntity() < ctx.client().num_entities;
        glm::vec3  playerFeet{0.f};
        if (hasPlayer)
        {
            const entity_t& pe = ctx.entities()[ctx.viewEntity()];
            playerFeet         = glm::vec3{pe.origin[0], pe.origin[1], pe.origin[2] - 24.f};
            const glm::vec2 v{ctx.client().velocity[0], ctx.client().velocity[1]};
            const float     playerRad = za::clamp(vr_grass_bend_player.value, 0.f, 256.f);
            const float     yaw       = ctx.client().viewangles[YAW];
            if (wanted(playerFeet, za::max(playerRad, PLAYER_FOOTPRINT)))
            {
                splatPlayer(0, playerFeet, v, yaw, playerRad, dur, crushReach, n);
                const float eyeUp  = camPos.z - playerFeet.z;
                const float bodyR  = za::clamp(vr_grass_body.value, 0.f, 64.f) * crushReach;
                const float slideR = za::clamp(vr_grass_slide_width.value, 0.f, 128.f) * 0.5f * crushReach;
                if (slideR > 0.f && (flatmove::sliding() || slide::headsetSliding()))
                {
                    n.bodies += splatSlide(playerFeet, v, yaw, slideR, crushReach);
                }
                else if (eyeUp < BODY_EYE_HEIGHT && bodyR > 0.f)
                {
                    // (crouched: a circle under you; lying: a row of them from your head back along your body)
                    const float     lie = za::clamp((BODY_EYE_HEIGHT - eyeUp) / 24.f, 0.f, 1.f);
                    const float     a   = yaw * (3.14159265f / 180.f);
                    const glm::vec3 back{-za::cos(a), -za::sin(a), 0.f};
                    const glm::vec3 head{camPos.x, camPos.y, playerFeet.z};
                    const float     len   = BODY_LYING_LENGTH * lie;
                    const int       steps = 1 + static_cast<int>(len / za::max(bodyR, 4.f));
                    for (int i = 0; i <= steps; ++i)
                    {
                        const glm::vec3 at = lie > 0.f
                                                 ? head + back * (len * static_cast<float>(i) / static_cast<float>(steps))
                                                 : playerFeet;
                        bendmap::splatCircle(bendmap::Circle{at, v, bodyR * 1.5f, 1.f, bodyR, 1.f, dur});
                        ++n.bodies;
                        if (lie <= 0.f)
                        {
                            break;
                        }
                    }
                }
            }
        }

        // Your hands and what they hold (vr_grasshands.cpp): a push round each, a little crush pressed down
        n.hands = grasshands::splat(ctx);

        // vr_grass_walk's walker: a player's two feet and push crossing the view
        if (state.walkerLeft > 0.f)
        {
            state.walkerLeft -= dt;
            state.walkerPos += state.walkerVel * dt;
            const float rad = za::clamp(vr_grass_bend_player.value, 0.f, 256.f);
            const float yaw = za::atan2(state.walkerVel.y, state.walkerVel.x) * 57.29578f;
            splatWalker(state.walkerPos, glm::vec2{state.walkerVel}, yaw, PLAYER_FOOTPRINT, Gait::Biped, rad, dur, crushReach, n);
        }

        // Visible client entities: monsters, remote players, items, low-flying projectiles (rockets, grenades, nails)
        {
            QVR_PROFILE("grass bends: entities");
            for (int i = 0; i < ctx.visibleCount(); ++i)
            {
                const entity_t* e = ctx.visible(i);
                if (!e || !e->model || e == &ctx.entities()[ctx.viewEntity()])
                {
                    continue;
                }
                if (e->model->type == mod_brush)
                {
                    continue;
                }
                // Only the server's entities and the map's static ones are bodies. An entity the client made to draw a
                // part of one (your VR body's limbs and shoulder joins, armour shells, a ragdoll's skin, a bolt's
                // segments) is not a body of its own: its owner bends the grass, or its limbs do (the bodies below).
                // (grassvr, 2026-12-12: the shoulder joins' generated model has a made-up box, 128 units each way, so
                // it was a walker 128 wide standing 94 units under your feet. Its full crush took every texel round
                // you for its own height: neither your feet nor your hands bent a blade within 55 units of you, and a
                // jump crushed the grass round you while that box rose to the floor. vr_grass_test's 6 "known" fails.)
                if (!(e >= ctx.entities() && e < ctx.entities() + ctx.client().num_entities) &&
                    !(e >= ctx.statics() && e < ctx.statics() + MAX_STATIC_ENTITIES))
                {
                    continue;
                }
                if (e > ctx.entities() && e <= ctx.entities() + ctx.client().maxclients)
                {
                    continue; // (a player: his feet, in the players' pass below)
                }
                const glm::vec3 p{e->origin[0], e->origin[1], e->origin[2]};
                // (its speed between its last two updates: the same all the way between them; from the lerped origin it
                // grew from 0 after each update, turning the push 10 times a second)
                const float msgDt = za::max(static_cast<float>(ctx.client().mtime[0] - ctx.client().mtime[1]), 0.01f);
                const glm::vec2 v{
                    (e->msg_origins[0][0] - e->msg_origins[1][0]) / msgDt,
                    (e->msg_origins[0][1] - e->msg_origins[1][1]) / msgDt,
                };
                const float halfW = za::max(e->model->maxs[0] - e->model->mins[0], e->model->maxs[1] - e->model->mins[1]) *
                                    0.5f;
                // A shot (a trail-leaving model: rocket, grenade, tracer; or a small fast one: a nail) bends
                // vr_grass_bend_projectile round it; anything else (monsters, players, items) by its size.
                const bool trails = (e->model->flags & (EF_ROCKET | EF_GRENADE | EF_TRACER | EF_TRACER2 | EF_TRACER3)) != 0;
                const bool  shot = trails || (halfW < 8.f && glm::dot(v, v) > 150.f * 150.f);
                const float rad  = shot ? za::clamp(vr_grass_bend_projectile.value, 0.f, 256.f)
                                        : za::clamp(halfW + 8.f, 14.f, 44.f) *
                                              za::clamp(vr_grass_bend_monster.value, 0.f, 6.f);
                if (rad < 0.5f)
                {
                    continue;
                }
                // Its bottom (a shot's middle)
                const glm::vec3 footPos{p.x, p.y, shot ? p.z : p.z + e->model->mins[2]};
                // You, your body and what you hold and wear (hands, weapons, holsters: by you, at or above your feet)
                // are the player's bend: as more benders they pushed against it.
                const glm::vec2 fromYou{footPos.x - playerFeet.x, footPos.y - playerFeet.y};
                if (hasPlayer && glm::dot(fromYou, fromYou) < 48.f * 48.f && footPos.z > playerFeet.z - 8.f)
                {
                    continue;
                }
                if (!wanted(footPos, rad))
                {
                    continue;
                }
                if (shot)
                {
                    bendmap::splatCircle(bendmap::Circle{footPos, v, rad, 1.f, 0.f, 0.f, dur});
                    continue;
                }
                const Gait gait = gaitOf(e->model);
                // Loose items have no legs outside their model. Drop the monster's extra eight units.
                const float touch = gait == Gait::Footprint ? 0.5f * za::clamp(halfW + 1.f, 3.f, 44.f) *
                                                                  za::clamp(vr_grass_bend_monster.value, 0.f, 6.f)
                                                            : rad;
                splatWalker(footPos, v, e->angles[YAW], halfW, gait, touch, dur, crushReach, n);
            }
        }

        // Bodies and slides share the same PVS pass, including players drawn as avatar parts.
        if (ctx.client().maxclients > 1)
        {
            const float playerRad = za::clamp(vr_grass_bend_player.value, 0.f, 256.f);
            const float slideR    = za::clamp(vr_grass_slide_width.value, 0.f, 128.f) * 0.5f * crushReach;
            forEachVisiblePlayer(ctx,
                                 [&](const PlayerSample& p)
            {
                if (p.entNum == ctx.viewEntity())
                {
                    return;
                }
                const glm::vec2 v{p.velocity};
                if (wanted(p.feet, za::max(playerRad, PLAYER_FOOTPRINT)))
                {
                    splatPlayer(p.entNum, p.feet, v, p.entity.angles[YAW], playerRad, dur, crushReach, n);
                }
                if (slideR > 0.f && p.entity.model && p.avatar && p.avatar->sliding &&
                    (p.avatar->moves & mpavatar::avatarOnGround) != 0 &&
                    wanted(p.feet, slideR + za::clamp(vr_grass_slide_length.value, 0.f, 160.f)))
                {
                    n.bodies += splatSlide(p.feet, v, p.entity.angles[YAW], slideR, crushReach);
                }
            });
        }

        // Box3D physics props, corpses & ragdoll limbs (head, torso, pelvis, thighs...: each its own body): a footprint
        // each, by its bottom (a crate on the grass crushes it)
        {
            QVR_PROFILE("grass bends: bodies");
            const float brushSpeed = za::max(vr_grass_sound_hand_speed.value, 1.f);
            const bool  listen     = first && vr_grass_sound.value != 0.f && vr_grass_sound_others.value != 0.f;
            float       nearest    = gather2;
            float       speed2     = 0.f;
            glm::vec3   brushAt{};
            bodyview::local()
                .forEachNearbyBody(camPos,
                                   gather,
                                   [&](const glm::vec3& pos, float radius, const glm::vec3& vel, float footprint, float halfHeight)
            {
                radius = propRadius(radius, footprint);
                const glm::vec3 bottom{pos.x, pos.y, pos.z - halfHeight};
                if (radius < 0.5f || !wanted(bottom, za::max(radius, footprint * 0.6f)))
                {
                    return;
                }
                bendmap::splatCircle(
                    bendmap::Circle{bottom, glm::vec2{vel}, radius, 1.f, footprint * 0.5f * crushReach, 1.f, dur, true});
                ++n.bodies;
                // Keep one close moving body for the listener. No extra scan of
                // the physics world and no rustle per limb in a pile.
                const float speed = glm::dot(vel, vel);
                if (listen && speed >= brushSpeed * brushSpeed)
                {
                    const glm::vec3 d        = bottom - camPos;
                    const float     distance = glm::dot(d, d);
                    float           floorZ   = 0.f;
                    if (distance < nearest && turfBelow(bottom, burnmap::cutSpan(), floorZ))
                    {
                        nearest = distance;
                        speed2  = speed;
                        brushAt = bottom;
                    }
                }
            });
            if (speed2 > 0.f)
            {
                grasssound::brush(0, 0, brushAt, glm::sqrt(speed2), now, dt);
            }
        }

        // Blasts: each one's front as a ring while it goes out (the grass it passed springs back over vr_grass_blast_time)
        for (int i = 0; i < state.impulseCount; ++i)
        {
            const Impulse& imp = state.impulses[static_cast<za::SizeT>(i)];
            // The ring already fades by distance. Its travel is independent of recovery time, so even
            // short-lived marks reach the grass beyond the scorched patch.
            bendmap::splatRing(imp.pos, imp.age * imp.speed, imp.ringWidth, imp.maxRadius, imp.strength, imp.duration);
            ++n.rings;
        }
        pileSplat(); // (vr_grass_test's still pile)
        QVR_PROFILE("grass bends: map (frameEnd)");
        bendmap::frameEnd();
    }
    n.shapes                 = static_cast<int>(bendmap::stats().shapes);
    state.lastSplats         = n.shapes;
    state.lastActiveImpulses = interact ? state.impulseCount : 0;
    const glm::vec2 fade     = bendmap::fadeSpan();
    ubo.map0                 = bendmap::uniform0();
    ubo.map1                 = glm::vec4{fade.x, fade.y, spring, vr_grass_map_show.value != 0.f ? 1.f : 0.f};
    // The burn map (grassburn): the flames seen, lava edges, regrowth, its window round you sent
    {
        QVR_PROFILE("grass burns");
        if (first)
        {
            burnmap::frame(ctx, camPos, now);
        }
        else
        {
            burnmap::uploadWindow(ctx, camPos);
        }
    }
    ubo.burn0 = burnmap::uniform0(ctx);
    ubo.burn1 = burnmap::uniform1();

    fillLightStyles(ubo);
}

// Up to GRASS_MAX_DLIGHTS nearest active dynamic lights for live grass illumination, with their shadow slots: filled
// with the frame's UBO, and again for a view after another shadow pass (shadowonce: a splitscreen seat's own pass, its
// client's lights round its camera; the slots of the pass its views sample).
void fillDlights(GrassUbo& ubo)
{
    const glm::vec3 camPos  = portals::cameraOrigin();
    const float     maxDist = drawDistance();
    // The lights that reach the live grass, in their slots' order; past GRASS_MAX_DLIGHTS of them the one that starts
    // farthest from the camera gives its place up (`gap`: from the camera to its sphere).
    int   slots[GRASS_MAX_DLIGHTS];
    float gap[GRASS_MAX_DLIGHTS];
    int   near = 0;
    for (int i = 0; i < MAX_DLIGHTS; ++i)
    {
        const dlight_t& dl = cl_dlights[i];
        if (dl.die < cl.time || dl.radius <= 1.f)
        {
            continue;
        }
        const glm::vec3 d = glm::vec3{dl.origin[0], dl.origin[1], dl.origin[2]} - camPos;
        if (glm::dot(d, d) > (maxDist + dl.radius) * (maxDist + dl.radius))
        {
            continue;
        }
        const float g = glm::length(d) - dl.radius;
        if (near == GRASS_MAX_DLIGHTS)
        {
            int far = 0;
            for (int k = 1; k < near; ++k)
            {
                far = gap[k] > gap[far] ? k : far;
            }
            if (g >= gap[far])
            {
                continue;
            }
            for (int k = far + 1; k < near; ++k)
            {
                slots[k - 1] = slots[k];
                gap[k - 1]   = gap[k];
            }
            --near;
        }
        slots[near] = i;
        gap[near++] = g;
    }
    for (int dlCount = 0; dlCount < near; ++dlCount)
    {
        const int       i  = slots[dlCount];
        const dlight_t& dl = cl_dlights[i];
        const glm::vec3 p{dl.origin[0], dl.origin[1], dl.origin[2]};
        // Its cone and shadow as the world gets them (a spot light, the flashlight, lights only its cone)
        gpulight_t gpu{};
        VR_DlightShadow(i, &gpu);
        ubo.dlightPosRad[dlCount] = glm::vec4{p, dl.radius};
        ubo.dlightColor[dlCount]  = glm::vec4{dl.color[0], dl.color[1], dl.color[2], gpu.shadow2[1]};
        ubo.dlightSpot[dlCount]   = glm::vec4{gpu.spot[0], gpu.spot[1], gpu.spot[2], gpu.spot[3]};
        ubo.dlightShadow[dlCount] = lighting::shadowAtlasTexture() != 0
                                        ? glm::vec4{gpu.shadow[0], gpu.shadow[1], gpu.shadow[2], gpu.shadow2[0]}
                                        : glm::vec4{0.f};
    }
    ubo.params2.x = static_cast<float>(near);
}

// ---- The textures' marks (grassmarks; the Texture Tweaks window) --------------------------------------------------

// This map's kind of the texture named `name` (state.kinds: the last build's), nullptr if no floor of it was seen.
[[nodiscard]] const TextureKind* kindNamed(const char* name)
{
    for (const TextureKind& k : state.kinds)
    {
        if (k.tex && !q_strcasecmp(k.tex->name, name))
        {
            return &k;
        }
    }
    return nullptr;
}

// The blades the last build grew on texture `name` (turf, kelp and grout weeds).
[[nodiscard]] za::U32 bladesNamed(const char* name)
{
    ensureWhole(); // (the whole map's counts)
    za::U32 n = 0;
    for (const MatchedTexture& m : state.matchedTextures)
    {
        n += (m.tex && !q_strcasecmp(m.tex->name, name)) ? m.blades : 0u;
    }
    return n;
}

// vr_grass_marks_reload: the marks file read again (edited by hand).
void marksReload_f()
{
    reloadMarks();
    Con_Printf("vr_grass_marks_reload: %d marks from %s\n", markCount(), marksName());
}

// vr_grass_mark <texture> <auto|grass|grout|never> [band b] [low l] [density d] [height h]: a texture marked from the
// console (as a line of the file; auto with nothing else removes it).
void mark_f()
{
    if (Cmd_Argc() < 3)
    {
        Con_Printf("vr_grass_mark <texture> <auto|grass|grout|never> [band b] [low l] [density d] [height h]\n");
        return;
    }
    TextureMark m{};
    bool        known = false;
    for (int k = 0; k < 4; ++k)
    {
        if (!q_strcasecmp(Cmd_Argv(2), markKindName(static_cast<Mark>(k))))
        {
            m.kind = static_cast<Mark>(k);
            known  = true;
        }
    }
    if (!known)
    {
        Con_Printf("vr_grass_mark: %s is not auto, grass, grout or never\n", Cmd_Argv(2));
        return;
    }
    for (int i = 3; i + 1 < Cmd_Argc(); i += 2)
    {
        const char* key = Cmd_Argv(i);
        const float v   = static_cast<float>(Q_atof(Cmd_Argv(i + 1)));
        m.band          = !q_strcasecmp(key, "band") ? za::clamp(v, 0.f, 1.f) : m.band;
        m.low           = !q_strcasecmp(key, "low") ? za::clamp(v, 0.f, 1.f) : m.low;
        m.density       = !q_strcasecmp(key, "density") ? za::clamp(v, 0.f, 8.f) : m.density;
        m.height        = !q_strcasecmp(key, "height") ? za::clamp(v, 0.1f, 4.f) : m.height;
    }
    const bool ok = setMark(Cmd_Argv(1), m);
    Con_Printf("vr_grass_mark: %s %s%s\n", Cmd_Argv(1), markKindName(m.kind), ok ? "" : " (NOT written)");
}

// vr_grass_grout_mask [texture]: each grout texture's mask as text rows ("groutmask <name> <row> <texels>": '#' a
// line texel, '+' a crossing, '.' none), to lay over the texture (a script, or by eye).
void groutMask_f()
{
    const char* only = Cmd_Argc() > 1 ? Cmd_Argv(1) : nullptr;
    char        row[1025];
    for (const TextureKind& k : state.kinds)
    {
        if (!k.tex || !k.mask.valid || (only && q_strcasecmp(only, k.tex->name)) || (!only && k.kind != SurfaceKind::Grout))
        {
            continue;
        }
        for (int y = 0; y < k.mask.h; ++y)
        {
            const int w = za::min(k.mask.w, 1024);
            for (int x = 0; x < w; ++x)
            {
                const za::U8 l = k.mask.line[static_cast<za::SizeT>(y * k.mask.w + x)];
                row[x]         = l == 2 ? '+' : l ? '#' : '.';
            }
            row[w] = '\0';
            Con_Printf("groutmask %s %d %s\n", k.tex->name, y, row);
        }
    }
}

void info_f()
{
    ensureWhole(); // (the whole map's counts: grown on the CPU once a build)
    Con_Printf(
        "vr_grass_info: dynamic lights' shadow slots filled again for a view after another seat's shadow pass: %d "
        "times, %d with other slots\n",
        state.slotRefills,
        state.slotRefillsChanged);
    {
        const StreamStats& s = state.stream;
        Con_Printf(
            "vr_grass_info: streamed: %zu chunks kept of %zu (%u blades, %.2f MB; most %d chunks, %u blades, "
            "%.2f MB), %u grown, %u freed; last frame %d grown, %d freed, %d waiting, %.3f ms; most a frame %.3f "
            "ms, slowest chunk %.3f ms\n",
            static_cast<size_t>(state.chunks.size()),
            static_cast<size_t>(grassIndex.keys.size()),
            state.liveBlades,
            static_cast<double>(state.liveBlades) * sizeof(GrassInstance) / (1024.0 * 1024.0),
            s.mostChunks,
            s.mostBlades,
            static_cast<double>(s.mostBlades) * sizeof(GrassInstance) / (1024.0 * 1024.0),
            s.grown,
            s.freed,
            s.lastGrown,
            s.lastFreed,
            s.waiting,
            s.lastMs,
            s.mostMs,
            s.mostChunkMs);
    }
    const int carveFrom = za::max(carveStatShown, carveStatCount - CARVE_STATS);
    carveStatShown      = carveStatCount;
    for (int i = carveFrom; i < carveStatCount; ++i)
    {
        const CarveStat& c = carveStats[i % CARVE_STATS];
        Con_Printf(
            "vr_grass_info: carve refresh %d (frame %d%s): %d of %d chunks met (%u blades, %u floors checked, "
            "%.3f ms), %d buffers written (%.3f ms); %.3f ms in all\n",
            i + 1,
            c.frame,
            c.all ? ", every cell" : "",
            c.met,
            c.live,
            c.blades,
            c.checked,
            c.checkMs,
            c.uploads,
            c.uploadMs,
            c.totalMs);
    }
    Con_Printf(
        "vr_grass_info: enabled=%d map=%s chunks=%zu instances=%u (underwater=%u) whole_map_bytes=%zu surfaces=%u "
        "(slope_rejected=%u) build=%.2fms splats=%d impulses=%d last_draw=%d chunks / %u instances (%.3fms)\n",
        vr_grass.value != 0.f ? 1 : 0,
        state.builtMapName.empty() ? "<none>" : state.builtMapName.cStr(),
        static_cast<size_t>(grassIndex.wholeHash.size()),
        state.totalInstances,
        state.underwaterInstances,
        static_cast<size_t>(state.totalInstances * sizeof(GrassInstance)),
        state.matchedSurfaces,
        state.rejectedSlopeSurfaces,
        state.lastBuildMs,
        state.lastSplats,
        state.lastActiveImpulses,
        state.lastDrawnChunks,
        state.lastDrawnInstances,
        state.lastDrawMs);
    {
        const bendmap::Stats& b = bendmap::stats();
        Con_Printf(
            "vr_grass_info: bend map %dx%d of %.0f u (%.0f u across), %u texels bent now, %.1f MB; last frame %u "
            "shapes (%u still, skipped; %u still but splatted with ones overlapping them), %u texels written, %u uploads (%u bytes), %u cleared, %.3f ms\n",
            bendmap::SIZE,
            bendmap::SIZE,
            static_cast<double>(bendmap::TEXEL),
            static_cast<double>(bendmap::TEXEL * bendmap::SIZE),
            bendmap::activeTexels(),
            static_cast<double>(bendmap::bytes()) / (1024.0 * 1024.0),
            b.shapes,
            b.skipped,
            b.pulled,
            b.writtenTexels,
            b.uploadCalls,
            b.uploadBytes,
            b.clearedTexels,
            b.splatMs);
    }
    {
        const burnmap::Stats& u = burnmap::stats();
        Con_Printf(
            "vr_grass_info: burn map %u chunks (%u with lava edges), %u cells burnt (%u by lava, scanned in "
            "%.2f ms), %.2f MB; %u blasts and %u flame burns this map; %u tiles sent last frame (%u in all)\n",
            u.chunks,
            u.fixedChunks,
            u.burntCells,
            u.lavaCells,
            u.lavaMs,
            static_cast<double>(burnmap::bytes()) / (1024.0 * 1024.0),
            u.blasts,
            u.flames,
            u.uploads,
            u.uploadsTotal);
    }
    Con_Printf(
        "vr_grass_info: grass shadows %s: last frame %d (now %d): %d lights, %d tiles, %u blades sent in %d chunks; "
        "%u tiles in all\n",
        shadowMode() >= 2 ? "all lights" : (shadowMode() == 1 ? "flashlight" : "off"),
        shadowPass.frame,
        host_framecount,
        shadowPass.lights,
        shadowPass.tiles,
        shadowPass.blades,
        shadowPass.chunks,
        shadowPass.passes);
    for (const MatchedTexture& m : state.matchedTextures)
    {
        Con_Printf("vr_grass_info:   texture %s: %u surfaces, %u blades%s\n",
                   m.tex ? m.tex->name : "?",
                   m.surfaces,
                   m.blades,
                   m.underwaterOnly ? " (underwater only)" : "");
    }
    Con_Printf("vr_grass_info: grout weeds %u blades on %u surfaces (Grout Weeds %d)\n",
               state.groutBlades,
               state.groutSurfaces,
               static_cast<int>(vr_grass_grout.value));
    // Each texture's kind and why; a grout mask's grid score and its line texels' share.
    for (const TextureKind& k : state.kinds)
    {
        if (k.kind == SurfaceKind::None && !k.marked)
        {
            continue;
        }
        Con_Printf("vr_grass_info:   kind %s: %s (%s)%s score %.2f lines %.1f%% mask %dx%d%s\n",
                   k.tex ? k.tex->name : "?",
                   k.kind == SurfaceKind::Grout       ? "grout"
                   : k.kind == SurfaceKind::LandGrass ? "grass"
                   : k.kind == SurfaceKind::None      ? "never"
                                                      : "underwater",
                   k.why,
                   k.marked ? " marked" : "",
                   static_cast<double>(k.mask.score),
                   static_cast<double>(k.mask.share * 100.f),
                   k.mask.w,
                   k.mask.h,
                   k.mask.valid ? (k.mask.relief ? " relief" : " pixels") : " none");
    }
    if (state.hasLandSample)
    {
        Con_Printf("vr_grass_info: sample_land=(%.0f %.0f %.0f)\n",
                   state.sampleLandPos.x,
                   state.sampleLandPos.y,
                   state.sampleLandPos.z);
    }
    if (state.hasWaterSample)
    {
        Con_Printf("vr_grass_info: sample_water=(%.0f %.0f %.0f)\n",
                   state.sampleWaterPos.x,
                   state.sampleWaterPos.y,
                   state.sampleWaterPos.z);
    }
}

// The shader's interactive bend (shaders/ambient/grass.vert's bend map read) on the CPU, from this frame's bend map and
// uniform block: vr_grass_test checks the blades by the player bend and the far ones do not.

// A blade's interactive bend: the push (radians, a direction on the floor) and the crush on it (0..1, and its spring
// past upright, <= 0).
struct BladeBend
{
    glm::vec2 push{0.f};
    float     crushOn{0.f};
    float     crushBack{0.f};
};

[[nodiscard]] BladeBend interactiveBendAt(const glm::vec3& root, const float height)
{
    // (shaders/ambient/grass.vert's bend map read, the same steps)
    const GrassUbo& u = currentUbo();
    BladeBend       out;
    if (u.params2.y < 0.5f)
    {
        return out;
    }
    const bendmap::Texel t = bendmap::read(root, u.map1.z);
    if (t.age < 0.f)
    {
        return out;
    }
    const float up    = root.z - t.bottomZ;
    const float reach = za::max(za::fabs(t.reach), 8.f);
    const bool  tips  = t.reach < 0.f && up <= 0.f;
    const float limit = tips ? height : reach * (up > 0.f ? 1.1f : 1.6f);
    if (za::fabs(up) >= limit)
    {
        return out;
    }
    const glm::vec2 mid      = (glm::vec2{u.map0.z, u.map0.w} + 0.5f) * u.map0.x;
    const float     vertical = 1.f - geom::smoothstep(tips ? height * 0.65f : (up > 0.f ? 0.8f * reach : 1.15f * reach),
                                                      limit,
                                                      za::fabs(up));
    const float     fade = vertical * (1.f - geom::smoothstep(u.map1.x, u.map1.y, glm::length(glm::vec2{root} - mid)));
    out.push             = t.push * (fade * u.params2.z);
    const float onTop    = 1.f - geom::smoothstep(height * 0.5f, height, -up);
    const float c        = t.crush * fade * onTop;
    out.crushOn          = za::max(c, 0.f);
    out.crushBack        = za::min(c, 0.f);
    return out;
}
[[nodiscard]] float interactiveBend(const glm::vec3& root)
{
    return glm::length(interactiveBendAt(root, 16.f).push);
}

// The most a spine's segment turns from upright (radians): 88 degrees, lying on the floor, never into it.
constexpr float SEGMENT_MOST = 1.536f;

// The shape of the spine (shaders/ambient/grass.vert's).
struct SpineShape
{
    float rootShare{0.45f}; // the push's share at the root (the rest grows up the blade)
    float mostBend{2.f};    // radians: a segment turns at most this (and SEGMENT_MOST)
    float crushAngle{0.f};  // radians: a crushed blade's line from upright (0: no crush)
};

// A blade's spine (shaders/ambient/grass.vert's, on the CPU, without its own lean; the push and the crush the same
// way): `segments` equal segments, the one at s (its middle: 0 root .. 1 tip) turned by push * (rootShare + (1 -
// rootShare) * s): leaning over from the root and curving on up, its length kept; crushed (crushOn), toward a line
// crushAngle off upright. Rows 0..segments into `rows` (x along the bend, y up the floor's normal).
void bladeSpine(const float       height,
                const float       push,
                const float       crushOn,
                const float       crushBack,
                const SpineShape& shape,
                const int         segments,
                glm::vec2*        rows)
{
    const float kOn    = shape.crushAngle > 0.f ? za::clamp(crushOn, 0.f, 1.f) : 0.f;
    const float kBack  = shape.crushAngle > 0.f ? crushBack : 0.f;
    const float cap    = za::min(za::max(shape.mostBend, shape.crushAngle * kOn), SEGMENT_MOST);
    const float segLen = height / static_cast<float>(segments);
    rows[0]            = glm::vec2{0.f};
    for (int k = 0; k < segments; ++k)
    {
        const float s     = (static_cast<float>(k) + 0.5f) / static_cast<float>(segments);
        const float share = shape.rootShare + (1.f - shape.rootShare) * s;
        float       tilt  = push * share;
        tilt              = tilt + (shape.crushAngle - tilt) * kOn + shape.crushAngle * kBack * share;
        const float ang   = za::clamp(tilt, -cap, cap);
        rows[k + 1]       = rows[k] + glm::vec2{za::sin(ang), za::cos(ang)} * segLen;
    }
}

// This frame's spine shape (the uniform block's).
[[nodiscard]] SpineShape currentShape()
{
    return SpineShape{currentUbo().params4.y, currentUbo().params3.z, currentUbo().params4.x};
}

// A blade's angle from upright (degrees), root to tip, by this frame's bend at `root` (`height` tall, no lean).
[[nodiscard]] float bladeAngleAt(const glm::vec3& root, const float height)
{
    constexpr int   SEGS = MIN_SEGMENTS + 2;
    const BladeBend b    = interactiveBendAt(root, height);
    glm::vec2       rows[SEGS + 1];
    // The signed push and the flattened spine both reverse on the spring return.
    const float push = b.crushBack < 0.f ? -glm::length(b.push) : glm::length(b.push);
    bladeSpine(height, push, b.crushOn, b.crushBack, currentShape(), SEGS, rows);
    return za::atan2(rows[SEGS].x, rows[SEGS].y) * 57.29578f;
}

// vr_grass_bend_info (Debug > Grass; vr_grass_test prints it when a bend check fails): where the bend map is against
// you, and each step from its texel under `at` to the blade's angle there, so a blade that does not bend says why.
void bendInfoLines(const char* who, const glm::vec3& at)
{
    const GrassUbo&      u   = currentUbo();
    const glm::vec2      mid = (glm::vec2{u.map0.z, u.map0.w} + 0.5f) * u.map0.x;
    const bendmap::Texel t   = bendmap::read(at, u.map1.z);
    const BladeBend      b   = interactiveBendAt(at, 16.f);
    const SpineShape     s   = currentShape();
    Con_Printf(
        "%s: bend map centre %.0f %.0f (%.0f units from %.0f %.0f %.0f; it fades %.0f..%.0f), interact %.0f, "
        "bend %.2f, crush angle %.1f deg, most bend %.1f deg, root share %.2f, %d shapes (%u still skipped)\n",
        who,
        mid.x,
        mid.y,
        glm::length(glm::vec2{at} - mid),
        at.x,
        at.y,
        at.z,
        u.map1.x,
        u.map1.y,
        u.params2.y,
        u.params2.z,
        s.crushAngle * 57.29578f,
        s.mostBend * 57.29578f,
        s.rootShare,
        static_cast<int>(bendmap::stats().shapes),
        bendmap::stats().skipped);
    Con_Printf(
        "%s: its texel there: age %.3f s, push %.2f %.2f, crush %.2f, bottom %.1f (the blade's root %.1f over it), "
        "reach %.1f -> push %.2f rad, crush %.2f, the blade %.1f deg from upright\n",
        who,
        t.age,
        t.push.x,
        t.push.y,
        t.crush,
        t.bottomZ,
        at.z - t.bottomZ,
        t.reach,
        glm::length(b.push),
        b.crushOn,
        bladeAngleAt(at, 16.f));
    bendmap::printShapesOver(who, at);
}

void bendInfo_f()
{
    if (cls.signon != SIGNONS || cl.viewentity <= 0 || cl.viewentity >= cl.num_entities)
    {
        Con_Printf("vr_grass_bend_info: no map\n");
        return;
    }
    const entity_t& pe = cl_entities[cl.viewentity];
    bendInfoLines("vr_grass_bend_info", glm::vec3{pe.origin[0], pe.origin[1], pe.origin[2] - 24.f});
}

// vr_grass_trace: a blade's bend angle every frame while vr_grass_walk's walker passes it (the bend's smoothness).
constexpr float TRACE_HEIGHT = 16.f; // the traced blade's height (no lean of its own)
// vr_grass_test: the most a frame's move may differ from the frame before's (degrees; with the test's own tunables, at a
// walk: well under). A crate landing back on a blade jolts it without a stair step (spike 4 deg), so this is the check.
constexpr float TRACE_MOST_JOLT = 8.f;

// A frame's moves (degrees), the last three: the most one stood out from both its neighbours.
struct SpikeMeter
{
    float s1{0.f}; // the move before last
    float s2{0.f}; // the last move
    int   moves{0};
    float most{0.f};

    void add(const float step)
    {
        if (moves >= 2)
        {
            most = za::max(most, za::fabs(s2) - 2.f * za::max(za::fabs(s1), za::fabs(step)));
        }
        s1 = s2;
        s2 = step;
        ++moves;
    }
};

struct GrassTrace
{
    bool       active{false};
    bool       print{true}; // every frame's angle printed (vr_grass_test: only the verdict)
    glm::vec3  root{0.f};
    int        frames{0};
    float      prev{0.f};
    float      prevStep{0.f};
    float      peak{0.f};     // degrees: its most bend
    float      mostStep{0.f}; // degrees: the most it moved in a frame
    float      mostJolt{0.f}; // degrees: the most a frame's move differed from the frame before's
    SpikeMeter spikes;        // a frame's move standing out from both its neighbours' (a stair step)
    float      tail{0.f};     // seconds since the walker stopped
    bool       done{false};
};

// seat-shared: a debug trace of the shared grass.
GrassTrace grassTrace;

// The traced blade's angle from upright (degrees): its root to its tip.
[[nodiscard]] float traceAngle(const glm::vec3& root)
{
    return bladeAngleAt(root, TRACE_HEIGHT);
}

// Each frame's uniform block: the traced blade's angle and its steps.
void traceStep(const float dt)
{
    GrassTrace& t = grassTrace;
    if (!t.active)
    {
        return;
    }
    const float a    = traceAngle(t.root);
    const float step = a - t.prev;
    if (t.frames > 0)
    {
        t.mostStep = za::max(t.mostStep, za::fabs(step));
    }
    if (t.frames > 1)
    {
        t.mostJolt = za::max(t.mostJolt, za::fabs(step - t.prevStep));
    }
    if (t.frames > 0)
    {
        t.spikes.add(step);
    }
    t.peak     = za::max(t.peak, a);
    t.prevStep = step;
    t.prev     = a;
    if (t.print)
    {
        Con_Printf("vr_grass_trace: %d %.2f\n", t.frames, a);
    }
    ++t.frames;
    if (state.walkerLeft <= 0.f)
    {
        t.tail += dt;
    }
    // (done once the walker has gone and its wake stood up again)
    if (t.tail > za::clamp(vr_grass_recover.value, 0.05f, 20.f) + 0.2f)
    {
        t.active = false;
        t.done   = true;
        Con_Printf(
            "vr_grass_trace: done, %d frames, most bend %.1f deg, most in a frame %.2f deg, most jolt %.2f deg, "
            "most spike %.2f deg\n",
            t.frames,
            t.peak,
            t.mostStep,
            t.mostJolt,
            t.spikes.most);
    }
}

// The trace started: vr_grass_walk's walker (80 ahead, left to right), the blade `offset` beyond its path halfway.
void startTrace(const float speed, const float offset, const bool print)
{
    const entity_t& pe  = cl_entities[cl.viewentity];
    const float     yaw = r_refdef.viewangles[YAW] * (3.14159265f / 180.f);
    const glm::vec2 fwd{za::cos(yaw), za::sin(yaw)};
    grassTrace       = GrassTrace{};
    grassTrace.print = print;
    grassTrace.root  = glm::vec3{glm::vec2{pe.origin[0], pe.origin[1]} + fwd * (80.f + offset), pe.origin[2] - 24.f};
    Cbuf_InsertText(va("vr_grass_walk %g\n", static_cast<double>(speed)));
    grassTrace.active = true;
}

// vr_grass_lift: a blade crushed by you or a crate, then the crush lifted straight up or removed (grasslift): its
// angle every frame from the lift till it stands, and how fast it rose (before grasslift: up within a frame or two).
enum class LiftKind : za::U8
{
    None,
    Jump,   // you, standing on the grass, jump on the spot (the blade 6 ahead of your middle)
    Crate,  // a crate dropped 64 ahead, once still, tossed straight up (vr_physics_fling, 400 u/s up)
    Remove, // the same crate, once still, removed (vr_scene_clean props: as a gib or a ragdoll removed)
};

constexpr int LIFT_HOLD_FRAMES = 8;
constexpr int LIFT_JUMP_HOLD   = 12; // frames the jump is held             // frames the crush has held before the lift
// The blade counts as crushed past this share of vr_grass_crush (60 of 84 before), standing again under this one.
constexpr float LIFT_CRUSHED_SHARE = 0.8f;
constexpr float LIFT_UP_SHARE      = 0.35f;
constexpr int   LIFT_MARKS[4]      = {2, 4, 8, 16}; // frames after the lift its angle is reported
// vr_grass_test: the share of its crush a lifted blade keeps 4 frames after the lift (a wake's spring-back: most of it)
constexpr float LIFT_HELD_SHARE = 0.6f;

struct GrassLift
{
    LiftKind   kind{LiftKind::None};
    bool       print{true};
    bool       lifted{false}; // the lift sent (else: waiting for the crush to hold)
    int        held{0};       // (not lifted) frames the crush has held
    int        frames{0};     // frames since the lift
    glm::vec3  root{0.f};
    bool       hasRoot{false};
    float      crushed{0.f}; // degrees: the angle just before the lift
    float      marks[4]{};   // degrees: at LIFT_MARKS frames after it
    int        upAfter{-1};  // frames after the lift till under LIFT_UP (-1: never)
    float      least{90.f};
    float      prev{0.f};
    float      prevStep{0.f};
    float      mostJolt{0.f};
    SpikeMeter spikes;
    float      tail{0.f}; // seconds since the lift
    bool       done{false};
};

// seat-shared: a debug trace of the shared grass.
GrassLift grassLift;

[[nodiscard]] const char* liftName(const LiftKind k)
{
    return k == LiftKind::Jump ? "jump" : k == LiftKind::Crate ? "crate" : "remove";
}

// The crate's root (nearest still body with a footprint within 160 of your feet): false while none lies still.
[[nodiscard]] bool liftCrateRoot(glm::vec3& root)
{
    const entity_t& pe = cl_entities[cl.viewentity];
    const glm::vec3 feet{pe.origin[0], pe.origin[1], pe.origin[2] - 24.f};
    bool            found = false, still = false;
    glm::vec3       bottom{0.f};
    float           best = 1e30f;
    bodyview::local().forEachNearbyBody(feet,
                                        160.f,
                                        [&](const glm::vec3& pos, float, const glm::vec3& vel, float footprint, float halfHeight)
    {
        const float d2 = glm::dot(glm::vec2{pos - feet}, glm::vec2{pos - feet});
        if (footprint > 8.f && d2 < best)
        {
            best   = d2;
            found  = true;
            still  = glm::length(vel) < 2.f;
            bottom = glm::vec3{pos.x, pos.y, pos.z - halfHeight};
        }
    });
    // (on the floor you stand on: its root there)
    root = glm::vec3{bottom.x, bottom.y, za::fabs(bottom.z - feet.z) < 24.f ? feet.z : bottom.z};
    return found && still;
}

void startLift(const LiftKind kind, const bool print)
{
    grassLift       = GrassLift{};
    grassLift.kind  = kind;
    grassLift.print = print;
    if (kind != LiftKind::Jump && !liftCrateRoot(grassLift.root))
    {
        Cbuf_AddText("vr_physics_spawn vr_crate 64\n"); // (none lying here yet)
    }
}

// The traced blade's root before the lift (you: 6 ahead of your middle; else the crate's): false while it has none.
[[nodiscard]] bool liftRoot(const LiftKind kind, glm::vec3& root)
{
    if (kind != LiftKind::Jump)
    {
        return liftCrateRoot(root);
    }
    if (cl.viewentity <= 0 || cl.viewentity >= cl.num_entities)
    {
        return false;
    }
    const entity_t& pe  = cl_entities[cl.viewentity];
    const float     yaw = r_refdef.viewangles[YAW] * (3.14159265f / 180.f);
    root = glm::vec3{pe.origin[0] + za::cos(yaw) * 6.f, pe.origin[1] + za::sin(yaw) * 6.f, pe.origin[2] - 24.f};
    return true;
}

// Each frame's uniform block: wait for the crush to hold, lift it, then trace the blade till it stands.
void liftStep(const float dt)
{
    GrassLift& l = grassLift;
    if (l.kind == LiftKind::None || l.done)
    {
        return;
    }
    if (!l.lifted)
    {
        l.hasRoot     = liftRoot(l.kind, l.root);
        const float a = l.hasRoot ? bladeAngleAt(l.root, TRACE_HEIGHT) : 0.f;
        l.held        = a > crushDegrees() * LIFT_CRUSHED_SHARE ? l.held + 1 : 0;
        if (l.held >= LIFT_HOLD_FRAMES)
        {
            l.lifted  = true;
            l.crushed = a;
            l.prev    = a;
            Cbuf_AddText(l.kind == LiftKind::Jump    ? "+jump\n"
                         : l.kind == LiftKind::Crate ? "vr_physics_fling vr_crate 0 0 400\n"
                                                     : "vr_scene_clean props\n");
            if (l.print)
            {
                Con_Printf("vr_grass_lift: %s, the blade at %.0f %.0f %.0f crushed at %.1f deg\n",
                           liftName(l.kind),
                           l.root.x,
                           l.root.y,
                           l.root.z,
                           a);
            }
        }
        return;
    }
    // (held a while: one jump all the same, landing long after)
    if (l.kind == LiftKind::Jump && l.frames == LIFT_JUMP_HOLD)
    {
        Cbuf_AddText("-jump\n");
    }
    ++l.frames;
    l.tail += dt;
    const float a    = bladeAngleAt(l.root, TRACE_HEIGHT);
    const float step = a - l.prev;
    if (l.frames > 1)
    {
        l.mostJolt = za::max(l.mostJolt, za::fabs(step - l.prevStep));
    }
    l.spikes.add(step);
    l.prevStep = step;
    l.prev     = a;
    l.least    = za::min(l.least, a);
    for (int i = 0; i < 4; ++i)
    {
        l.marks[i] = l.frames == LIFT_MARKS[i] ? a : l.marks[i];
    }
    if (l.upAfter < 0 && a < crushDegrees() * LIFT_UP_SHARE)
    {
        l.upAfter = l.frames;
    }
    if (l.print)
    {
        Con_Printf("vr_grass_lift: %d %.2f\n", l.frames, a);
    }
    if (l.tail > za::clamp(vr_grass_recover.value, 0.05f, 20.f) + 0.2f)
    {
        l.done = true;
        Con_Printf(
            "vr_grass_lift: done (%s), crushed %.1f deg; after the lift %.1f %.1f %.1f %.1f deg at 2/4/8/16 "
            "frames, under %.0f deg after %d frames, least %.1f deg, most jolt %.2f deg, most spike %.2f deg\n",
            liftName(l.kind),
            l.crushed,
            l.marks[0],
            l.marks[1],
            l.marks[2],
            l.marks[3],
            crushDegrees() * LIFT_UP_SHARE,
            l.upAfter,
            l.least,
            l.mostJolt,
            l.spikes.most);
    }
}

// vr_grass_walkaway [speed]: a crate dropped 64 ahead crushing the grass, then you walk straight away from it (a
// setpos a frame, a walker at your feet leaving your wake): the blade under it against your distance, till past the
// crush's end (grasscrush: it holds, then fades over the outer quarter of Crush: Distance). (Debug menu.)
constexpr int   WALKAWAY_HOLD_FRAMES = 8;    // frames the crush has held before the walk
constexpr float WALKAWAY_HELD_SHARE  = 0.9f; // the blade "holds" its crush while at this share of it
constexpr float WALKAWAY_UP          = 2.f;  // degrees: the blade stands again
constexpr float WALKAWAY_PAST        = 96.f; // units past the crush's end the walk goes on

struct GrassWalkaway
{
    bool      active{false};
    bool      print{true};
    bool      walking{false};
    int       held{0};
    glm::vec3 root{0.f};
    glm::vec2 dir{0.f};   // away from the crate
    glm::vec3 start{0.f}; // your origin as the walk began
    float     speed{320.f};
    float     walked{0.f};
    float     crushed{0.f}; // degrees: the angle as the walk began
    float     prev{0.f};
    float     heldTo{0.f};   // units: the farthest the blade still held its crush
    float     upAt{-1.f};    // units: the nearest it stood again (-1: never)
    float     mostRise{0.f}; // degrees: the most it rose in a frame
    int       frames{0};
    bool      done{false};
};

// seat-shared: a debug trace of the shared grass.
GrassWalkaway grassWalkaway;

void startWalkaway(const float speed, const bool print)
{
    grassWalkaway        = GrassWalkaway{};
    grassWalkaway.speed  = za::clamp(speed, 40.f, 2000.f);
    grassWalkaway.print  = print;
    grassWalkaway.active = true;
    glm::vec3 root{0.f};
    if (!liftCrateRoot(root))
    {
        Cbuf_AddText("vr_physics_spawn vr_crate 64\n"); // (none lying here yet)
    }
}

void walkawayEnd()
{
    GrassWalkaway& w     = grassWalkaway;
    w.active             = false;
    w.done               = true;
    state.walkerLeft     = 0.f;
    const glm::vec2 span = crushFadeSpan();
    Con_Printf(
        "vr_grass_walkaway: done (fade), crushed %.1f deg; held to %.0f u, stood again at %.0f u (the fade: %.0f to "
        "%.0f u), most rise in a frame %.2f deg, %d frames\n",
        w.crushed,
        w.heldTo,
        w.upAt,
        span.x,
        span.y,
        w.mostRise,
        w.frames);
}

// Each frame's uniform block: wait for the crate's crush to hold, then walk away a step and trace the blade.
void walkawayStep(const float dt)
{
    GrassWalkaway& w = grassWalkaway;
    if (!w.active || cl.viewentity <= 0 || cl.viewentity >= cl.num_entities || !cl.worldmodel)
    {
        return;
    }
    const entity_t& pe = cl_entities[cl.viewentity];
    const glm::vec3 you{pe.origin[0], pe.origin[1], pe.origin[2]};
    if (!w.walking)
    {
        const bool  has = liftCrateRoot(w.root);
        const float a   = has ? bladeAngleAt(w.root, TRACE_HEIGHT) : 0.f;
        w.held          = a > crushDegrees() * LIFT_CRUSHED_SHARE ? w.held + 1 : 0;
        if (w.held < WALKAWAY_HOLD_FRAMES)
        {
            return;
        }
        // Away along the axis with the most map room beyond the crate (a long walk; noclip goes through walls).
        const float     room[4] = {cl.worldmodel->maxs[0] - w.root.x,
                                   w.root.x - cl.worldmodel->mins[0],
                                   cl.worldmodel->maxs[1] - w.root.y,
                                   w.root.y - cl.worldmodel->mins[1]};
        const glm::vec2 axes[4] = {{1.f, 0.f}, {-1.f, 0.f}, {0.f, 1.f}, {0.f, -1.f}};
        int             best    = 0;
        for (int i = 1; i < 4; ++i)
        {
            best = room[i] > room[best] ? i : best;
        }
        w.dir     = axes[best];
        w.start   = glm::vec3{w.root.x, w.root.y, you.z};
        w.walking = true;
        w.crushed = a;
        w.prev    = a;
        if (w.print)
        {
            Con_Printf("vr_grass_walkaway: the blade at %.0f %.0f %.0f crushed at %.1f deg; walking away at %.0f u/s\n",
                       w.root.x,
                       w.root.y,
                       w.root.z,
                       a,
                       w.speed);
        }
        return;
    }
    // (your distance as the grass sees it: the crate's bottom to your eyes)
    const glm::vec3 eye{r_refdef.vieworg[0], r_refdef.vieworg[1], r_refdef.vieworg[2]};
    const float     d = glm::length(eye - w.root);
    const float     a = bladeAngleAt(w.root, TRACE_HEIGHT);
    ++w.frames;
    w.mostRise = za::max(w.mostRise, w.prev - a);
    w.prev     = a;
    if (a >= w.crushed * WALKAWAY_HELD_SHARE)
    {
        w.heldTo = d;
    }
    if (w.upAt < 0.f && a < WALKAWAY_UP)
    {
        w.upAt = d;
    }
    if (w.print)
    {
        const BladeBend bb = interactiveBendAt(w.root, TRACE_HEIGHT);
        Con_Printf("vr_grass_walkaway: %.0f %.2f (%d shapes; push %.2f, crush %.2f)\n",
                   d,
                   a,
                   state.lastSplats,
                   glm::length(bb.push),
                   bb.crushOn);
    }
    if (d > crushFadeSpan().y + WALKAWAY_PAST || w.frames > 2000)
    {
        walkawayEnd();
        return;
    }
    // A step on, and the walker (your wake) at your feet.
    w.walked += w.speed * dt;
    const glm::vec2 to = glm::vec2{w.start} + w.dir * (w.walked + 64.f);
    Cbuf_AddText(va("setpos %.1f %.1f %.1f\n", to.x, to.y, w.start.z));
    state.walkerPos  = glm::vec3{to, w.start.z - 24.f};
    state.walkerVel  = glm::vec3{w.dir * w.speed, 0.f};
    state.walkerLeft = 0.5f;
}

// vr_grass_bendwatch [frames] [radius] (grassjit): once every physics body (props, corpses, ragdoll limbs) within
// `radius` of you lies still, the blade at each one's bottom watched for `frames` frames: how much its angle and push
// move frame to frame. Bodies lying still leave a steady crush (before grassjit a ragdoll's limbs, refreshed at
// different frames, fought over their texels: the blades jittered every frame). (Debug menu.)
constexpr int   BENDWATCH_POINTS  = 32;
constexpr int   BENDWATCH_RING    = 12;    // the worst point's last angles printed
constexpr float BENDWATCH_MOVED   = 0.5f;  // degrees: a frame's change counted as a move
constexpr float BENDWATCH_STILL   = 2.f;   // u/s: a body this slow lies still
constexpr int   BENDWATCH_SETTLE  = 36;    // frames every body has lain still before the watch
constexpr int   BENDWATCH_GIVE_UP = 2160;  // frames waiting for them to settle (a safety net: "timed out")
constexpr float BENDWATCH_NEAR    = 24.f;  // units: a moving body stirs the blades within its reach and this (xy)
constexpr float BENDWATCH_STEADY  = 0.05f; // degrees: the most a still pile's blade may move in a frame (vr_grass_test)
// vr_grass_bendwatch: the most reversals one blade may make with no body by it moving (a move over BENDWATCH_MOVED one
// way, the next frame's the other: jitter; a blade springing back once its body has gone moves smoothly, its swings'
// turns slow): none, or one or two as a pile settles.
constexpr int BENDWATCH_MOST_REVERSALS = 2;

struct BendWatchPoint
{
    glm::vec3                        root{0.f};
    float                            angle{0.f};
    glm::vec2                        push{0.f};
    float                            mostStep{0.f}; // degrees: the angle's most change in a frame
    float                            mostPush{0.f}; // radians: the push's most change in a frame
    float                            lastStep{0.f}; // degrees, signed: its last counted change
    int                              reversals{0};  // a move one way then the other the next frame (jitter)
    bool                             stirred{false};
    int                              mostAt{0}; // the frame of its most change, and its angle before it
    float                            mostFrom{0.f};
    int                              moves{0}; // frames it moved more than BENDWATCH_MOVED
    za::Array<float, BENDWATCH_RING> last{};   // its last angles (a ring)
};

struct GrassBendWatch
{
    bool                                        active{false};
    bool                                        watching{false};
    bool                                        timedOut{false};
    int                                         printLeft{0}; // moves still to print (`print`: each move's texel)
    int                                         want{288};
    int                                         frames{0};
    int                                         still{0};
    int                                         waited{0};
    float                                       radius{200.f};
    int                                         bodies{0};
    int                                         count{0};
    za::Array<BendWatchPoint, BENDWATCH_POINTS> points{};
    float                                       bodySpeed{0.f};   // the bodies' most speed while watched
    int                                         stirredFrames{0}; // blade frames not counted (a body by it moving)
    double                                      splatMs{0.0};     // the bend map's cost over the watch (its sums)
    double                                      written{0.0};
    double                                      uploaded{0.0};
    float                                       mostStep{0.f}; // the result (vr_grass_test reads it)
    float                                       mostPush{0.f};
    int                                         moves{0};
    int                                         mostReversals{0}; // one blade's
    int                                         reversals{0};
};

// seat-shared: a debug watch of the shared grass.
GrassBendWatch bendWatch;

// The watched blade's angle (degrees) and push at `root` now.
void bendWatchSample(const glm::vec3& root, float& angle, glm::vec2& push)
{
    angle = bladeAngleAt(root, TRACE_HEIGHT);
    push  = interactiveBendAt(root, TRACE_HEIGHT).push;
}

// A watched blade's frame (`frame` from 0): its moves since the last.
// `stirred`: a body by it moved this frame or the last (its moves not counted: the grass follows the body).
void bendWatchTrack(BendWatchPoint& p, const int frame, const bool stirred)
{
    float     angle;
    glm::vec2 push;
    bendWatchSample(p.root, angle, push);
    const float step                                       = za::fabs(angle - p.angle);
    p.last[static_cast<za::SizeT>(frame % BENDWATCH_RING)] = angle;
    if (stirred || p.stirred)
    {
        p.stirred  = stirred;
        p.angle    = angle;
        p.push     = push;
        p.lastStep = 0.f;
        return;
    }
    if (step > p.mostStep)
    {
        p.mostAt   = frame;
        p.mostFrom = p.angle;
    }
    p.mostStep = za::max(p.mostStep, step);
    p.mostPush = za::max(p.mostPush, glm::length(push - p.push));
    p.moves += step > BENDWATCH_MOVED ? 1 : 0;
    const float signedStep = angle - p.angle;
    p.reversals += (step > BENDWATCH_MOVED && za::fabs(p.lastStep) > BENDWATCH_MOVED && signedStep * p.lastStep < 0.f) ? 1 : 0;
    p.lastStep = signedStep;
    if (step > BENDWATCH_MOVED && bendWatch.printLeft > 0)
    {
        --bendWatch.printLeft;
        const bendmap::Texel  t = bendmap::read(p.root, currentUbo().map1.z);
        const bendmap::Stats& b = bendmap::stats();
        Con_Printf(
            "vr_grass_bendwatch: frame %d, the blade at %.0f %.0f: %.1f -> %.1f deg; its texel crush %.2f bottom "
            "%.1f push %.2f %.2f age %.3f; the frame's shapes %u (%u skipped, %u pulled in)\n",
            frame,
            p.root.x,
            p.root.y,
            p.angle,
            angle,
            static_cast<double>(t.crush),
            static_cast<double>(t.bottomZ),
            static_cast<double>(t.push.x),
            static_cast<double>(t.push.y),
            static_cast<double>(t.age),
            b.shapes,
            b.skipped,
            b.pulled);
    }
    p.angle = angle;
    p.push  = push;
}

// vr_grass_test (grassjit): a still pile of overlapping crushers at different heights (a ragdoll's limbs lying on the
// grass and on each other), each first splatted a frame or two after the last (their refreshes out of step, as a
// ragdoll's limbs come to rest at different moments). Once all lie there, the blades under them must hold still.
constexpr int PILE_SHAPES = 8;
constexpr int PILE_EVERY  = 2;   // frames between one shape's first splat and the next's
constexpr int PILE_SETTLE = 36;  // frames after the last before the watch (past the bend map's hold)
constexpr int PILE_WATCH  = 144; // frames watched
constexpr int PILE_POINTS = PILE_SHAPES + 4;

struct GrassPile
{
    bool                                   active{false};
    bool                                   done{false};
    glm::vec3                              at{0.f}; // the pile's middle on the floor
    float                                  dur{1.f};
    int                                    frames{0};
    za::Array<BendWatchPoint, PILE_POINTS> points{};
    float                                  mostStep{0.f};
    float                                  mostPush{0.f};
    int                                    moves{0};
    int                                    reversals{0};
    float                                  crushed{0.f}; // degrees: the blade under the first shape as the watch began
};

// seat-shared: vr_grass_test's pile (the shared grass).
GrassPile grassPile;

// The pile's shape i: its bottom (on the floor or on the limbs under it).
[[nodiscard]] glm::vec3 pileShapeAt(const int i)
{
    constexpr float LIFT[PILE_SHAPES] = {0.f, 6.f, 2.f, 9.f, 4.f, 12.f, 1.f, 7.f};
    return grassPile.at + glm::vec3{static_cast<float>(i) * 6.f - 21.f,
                                    static_cast<float>(i % 3) * 5.f - 5.f,
                                    LIFT[static_cast<za::SizeT>(i)]};
}

// Inside the bend map's frame: the shapes laid so far splatted (still).
void pileSplat()
{
    if (!grassPile.active)
    {
        return;
    }
    const int shown = za::min(PILE_SHAPES, grassPile.frames / PILE_EVERY + 1);
    for (int i = 0; i < shown; ++i)
    {
        bendmap::splatCircle(bendmap::Circle{pileShapeAt(i), glm::vec2{0.f}, 10.f, 1.f, 6.f, 1.f, grassPile.dur});
    }
}

// After the frame's splats: once all lie there and have settled, the blades under them watched.
void pileStep()
{
    GrassPile& p = grassPile;
    if (!p.active)
    {
        return;
    }
    constexpr int WATCH_FROM = PILE_SHAPES * PILE_EVERY + PILE_SETTLE;
    const int     f          = p.frames++;
    if (f < WATCH_FROM)
    {
        return;
    }
    if (f == WATCH_FROM)
    {
        for (int i = 0; i < PILE_POINTS; ++i)
        {
            BendWatchPoint& w = p.points[static_cast<za::SizeT>(i)];
            w                 = BendWatchPoint{};
            const glm::vec3 a = pileShapeAt(i % PILE_SHAPES);
            const glm::vec3 b = pileShapeAt((i + 1) % PILE_SHAPES);
            w.root            = i < PILE_SHAPES ? a : (a + b) * 0.5f;
            w.root.z          = p.at.z;
            bendWatchSample(w.root, w.angle, w.push);
        }
        p.crushed = p.points[0].angle;
        return;
    }
    for (int i = 0; i < PILE_POINTS; ++i)
    {
        BendWatchPoint& w = p.points[static_cast<za::SizeT>(i)];
        bendWatchTrack(w, f - WATCH_FROM, false);
        p.mostStep = za::max(p.mostStep, w.mostStep);
        p.mostPush = za::max(p.mostPush, w.mostPush);
    }
    if (f >= WATCH_FROM + PILE_WATCH)
    {
        for (const BendWatchPoint& w : p.points)
        {
            p.moves += w.moves;
            p.reversals += w.reversals;
        }
        p.active = false;
        p.done   = true;
    }
}

void startPile(const glm::vec3& at)
{
    grassPile        = GrassPile{};
    grassPile.at     = at;
    grassPile.dur    = za::clamp(vr_grass_recover.value, 0.05f, 20.f);
    grassPile.active = true;
}

void bendWatchEnd()
{
    GrassBendWatch& w = bendWatch;
    w.active          = false;
    int worst         = -1;
    for (int i = 0; i < w.count; ++i)
    {
        const BendWatchPoint& p = w.points[static_cast<za::SizeT>(i)];
        w.mostStep              = za::max(w.mostStep, p.mostStep);
        w.mostPush              = za::max(w.mostPush, p.mostPush);
        w.moves += p.moves;
        w.mostReversals = za::max(w.mostReversals, p.reversals);
        w.reversals += p.reversals;
        if (worst < 0 || p.mostStep > w.points[static_cast<za::SizeT>(worst)].mostStep)
        {
            worst = i;
        }
    }
    if (worst >= 0 && w.frames > 0)
    {
        const BendWatchPoint& p                         = w.points[static_cast<za::SizeT>(worst)];
        char                  ring[BENDWATCH_RING * 10] = {};
        int                   len                       = 0;
        for (int k = 0; k < BENDWATCH_RING && len < static_cast<int>(sizeof(ring)) - 10; ++k)
        {
            len += q_snprintf(ring + len,
                              sizeof(ring) - static_cast<za::SizeT>(len),
                              " %.1f",
                              static_cast<double>(p.last[static_cast<za::SizeT>((w.frames + k) % BENDWATCH_RING)]));
        }
        Con_Printf(
            "vr_grass_bendwatch: the worst blade at %.0f %.0f %.0f: most %.2f deg a frame (frame %d, from %.1f deg), "
            "%d moves; its last angles%s\n",
            p.root.x,
            p.root.y,
            p.root.z,
            p.mostStep,
            p.mostAt,
            p.mostFrom,
            p.moves,
            ring);
    }
    const bool steady = !w.timedOut && w.count > 0 && w.mostReversals <= BENDWATCH_MOST_REVERSALS;
    Con_Printf(
        "vr_grass_bendwatch: %s: %d blades under %d bodies, %d frames: most %.2f deg a frame (push %.3f), %d "
        "moves over %.1f deg, %d back and forth (one blade's most %d); the bodies' most speed %.1f u/s (%d blade frames by a moving body not counted); the bend map a frame: %.3f ms, %.0f texels written, %.1f KB sent\n",
        w.timedOut ? "timed out" : (w.count == 0 ? "no bodies" : (steady ? "steady" : "JITTER")),
        w.count,
        w.bodies,
        w.frames,
        w.mostStep,
        w.mostPush,
        w.moves,
        BENDWATCH_MOVED,
        w.reversals,
        w.mostReversals,
        w.bodySpeed,
        w.stirredFrames,
        w.frames > 0 ? w.splatMs / w.frames : 0.0,
        w.frames > 0 ? w.written / w.frames : 0.0,
        w.frames > 0 ? w.uploaded / w.frames / 1024.0 : 0.0);
}

// Each frame's uniform block: wait for the bodies to lie still, pick the blades at their bottoms, then watch them.
void bendWatchStep()
{
    GrassBendWatch& w = bendWatch;
    if (!w.active || cl.viewentity <= 0 || cl.viewentity >= cl.num_entities)
    {
        return;
    }
    const entity_t& pe = cl_entities[cl.viewentity];
    const glm::vec3 feet{pe.origin[0], pe.origin[1], pe.origin[2] - 24.f};
    float           speed = 0.f;
    int             n     = 0;
    bodyview::local().forEachNearbyBody(feet,
                                        w.radius,
                                        [&](const glm::vec3&, float, const glm::vec3& vel, const float footprint, float)
    {
        if (footprint > 0.f)
        {
            speed = za::max(speed, glm::length(vel));
            ++n;
        }
    });
    if (!w.watching)
    {
        w.still = (n > 0 && speed < BENDWATCH_STILL) ? w.still + 1 : 0;
        if (++w.waited > BENDWATCH_GIVE_UP)
        {
            w.timedOut = true;
            bendWatchEnd();
            return;
        }
        if (w.still < BENDWATCH_SETTLE)
        {
            return;
        }
        // The blades: one at each body's bottom, on the floor under the bodies there (the lowest bottom within 24 u).
        za::Array<glm::vec3, BENDWATCH_POINTS> bottoms{};
        int                                    nb = 0;
        bodyview::local()
            .forEachNearbyBody(feet,
                               w.radius,
                               [&](const glm::vec3& pos, float, const glm::vec3&, const float footprint, const float half)
        {
            if (footprint > 0.f && nb < BENDWATCH_POINTS)
            {
                bottoms[static_cast<za::SizeT>(nb++)] = glm::vec3{pos.x, pos.y, pos.z - half};
            }
        });
        w.bodies = nb;
        w.count  = nb;
        for (int i = 0; i < nb; ++i)
        {
            BendWatchPoint& p = w.points[static_cast<za::SizeT>(i)];
            p                 = BendWatchPoint{};
            p.root            = bottoms[static_cast<za::SizeT>(i)];
            for (int j = 0; j < nb; ++j)
            {
                const glm::vec3& o = bottoms[static_cast<za::SizeT>(j)];
                if (glm::length(glm::vec2{o - p.root}) < 24.f)
                {
                    p.root.z = za::min(p.root.z, o.z);
                }
            }
            bendWatchSample(p.root, p.angle, p.push);
        }
        w.watching = true;
        Con_Printf("vr_grass_bendwatch: %d bodies lie still: watching the blades under them for %d frames\n", nb, w.want);
        return;
    }
    w.bodySpeed = za::max(w.bodySpeed, speed);
    {
        const bendmap::Stats& b = bendmap::stats();
        w.splatMs += b.splatMs;
        w.written += b.writtenTexels;
        w.uploaded += b.uploadBytes;
    }
    // (a blade a moving body is near: not counted this frame and the next)
    za::Array<bool, BENDWATCH_POINTS> stirred{};
    bodyview::local()
        .forEachNearbyBody(feet,
                           w.radius + 64.f,
                           [&](const glm::vec3& pos, const float radius, const glm::vec3& vel, const float footprint, float)
    {
        if (footprint <= 0.f || glm::length(vel) < BENDWATCH_STILL)
        {
            return;
        }
        // (its push's reach and its crush's, as updateFrameUbo splats it, and a margin)
        const float reach = za::max(propRadius(radius, footprint),
                                    footprint * 0.5f * za::clamp(vr_grass_crush_radius.value, 0.f, 4.f) * 1.2f) +
                            BENDWATCH_NEAR;
        for (int i = 0; i < w.count; ++i)
        {
            if (glm::length(glm::vec2{pos - w.points[static_cast<za::SizeT>(i)].root}) < reach)
            {
                stirred[static_cast<za::SizeT>(i)] = true;
            }
        }
    });
    for (int i = 0; i < w.count; ++i)
    {
        bendWatchTrack(w.points[static_cast<za::SizeT>(i)], w.frames, stirred[static_cast<za::SizeT>(i)]);
        w.stirredFrames += stirred[static_cast<za::SizeT>(i)] ? 1 : 0;
    }
    if (++w.frames >= w.want)
    {
        bendWatchEnd();
    }
}

void startBendWatch(const int frames, const float radius)
{
    bendWatch        = GrassBendWatch{};
    bendWatch.want   = za::clamp(frames, 2, 72 * 120);
    bendWatch.radius = za::clamp(radius, 16.f, 2000.f);
    bendWatch.active = true;
}

// vr_grass_bendwatch [frames] [radius] [print]: see startBendWatch (Debug menu); `print`: that many moves printed.
void bendWatch_f()
{
    startBendWatch(Cmd_Argc() > 1 ? Q_atoi(Cmd_Argv(1)) : 288,
                   Cmd_Argc() > 2 ? static_cast<float>(Q_atof(Cmd_Argv(2))) : 200.f);
    bendWatch.printLeft = Cmd_Argc() > 3 ? za::clamp(Q_atoi(Cmd_Argv(3)), 0, 200) : 0;
}

// vr_grass_test / vr_grass_scan: a sequence of maps, each step run once its map is in and drawn a few frames.
enum class TestKind : za::U8
{
    None,
    Test,
    Scan,
};

enum class TestPhase : za::U8
{
    LoadMap,   // the map command sent: waiting for the signon and a few drawn frames
    Placed,    // (grass map) setpos onto a blade: waiting for the player there
    Blast,     // (grass map) an impulse at the feet: checked next frame
    Walk,      // (last grass map) vr_grass_trace's walker passing a blade: its bend each frame, till it stands again
    Crate,     // (last grass map) a crate dropped ahead: waiting for it to lie still on the grass
    Lift,      // (last grass map) the crate tossed straight up: the blade under it traced till it springs back
    WalkAway,  // (last grass map) a crate's crush traced as you walk away from it, past Crush: Distance
    Pile,      // (last grass map) a still pile of crushers laid over a few frames: the blades under it watched
    TurnOff,   // vr_grass 0: waiting two frames
    TurnOn,    // vr_grass 1: waiting for the rebuild
    Shape,     // vr_grass_clump 3 (a tunable, live): waiting for the rebuild
    ShapeBack, // vr_grass_clump back to its default: waiting for the rebuild
    Done,
};

constexpr int TEST_SETTLE_FRAMES = 4;    // drawn frames after the signon before a map's checks (the prewarm, a draw)
constexpr int TEST_GIVE_UP       = 3000; // frames any one step may wait (a safety net: reported as "timed out")
constexpr int TEST_PROBE_DRAWS   = 2;    // grass draws counted on the GPU standing in the grass (one an eye)
// A blade under you, the walker or a crate lies at vr_grass_crush (Crush: Flatness, his tunables'): at least this share.
constexpr float TEST_FLAT_SHARE = 0.9f;

struct GrassTest
{
    TestKind               kind{TestKind::None};
    TestPhase              phase{TestPhase::LoadMap};
    za::Vector<za::String> maps;
    za::Vector<za::U8>     expectGrass;
    za::SizeT              mapIdx{0};
    int                    frames{0};  // frames this step has waited
    int                    settled{0}; // frames drawn in game since the step's condition began to hold
    testkit::Tally         tally;
    za::U32                firstGrassCount{0};
    za::U64                firstHash{0};
    int                    buildsBefore{0}; // state.builds when a shape tunable was changed
    float     savedClump{0.f}; // vr_grass_clump before the test changed it (and whether it was off default)
    bool      clumpChanged{false};
    glm::vec3 target{0.f};
    float     savedGrass{1.f};
    int       stillFrames{0}; // (Crate) frames the crate has lain still
};

// seat-shared: one test at a time, the local game's (it loads maps).
GrassTest grassTest;

// vr_grass_test runs with the bend and crush values its limits were measured at (the defaults before his of
// 2026-12-05), his own put back as it ends: he is still tuning them ("adjust or ignore the grass tests").
struct TestTunable
{
    const Tunable* tunable;
    const char*    value;
};
const TestTunable TEST_TUNABLES[9] = {
    {&vr_grass_bend, "1.75"},
    {&vr_grass_bend_max, "120"},
    {&vr_grass_bend_player, "36"},
    {&vr_grass_foot, "9"}, // the reference walker crosses 12 units beside the test blade
    {&vr_grass_spring, "0.25"},
    {&vr_grass_bend_root, "0.45"},
    {&vr_grass_crush, "84"},
    {&vr_grass_grout_density, "0.02"}, // (grassgrout3: start's grout weeds at Low)
    {&vr_grass_grout_auto, "0.55"},
};
constexpr za::SizeT TEST_TUNABLE_COUNT = 9;
// The test's Grout Weeds level (vr_grass_grout: Low), his put back as it ends.
constexpr const char* TEST_GROUT_LEVEL = "1";

struct TestTunablesSaved
{
    za::Array<za::String, TEST_TUNABLE_COUNT> values; // "" where at its default
    za::String                                grout;  // his vr_grass_grout
    bool                                      set{false};
};

// seat-shared: his values while vr_grass_test runs (TEST_TUNABLES).
TestTunablesSaved testSaved;

// (a release build's tunables are its defaults, fixed: the test's limits follow the crush angle there)
void testSetTunables()
{
#ifndef QVR_RELEASE
    for (za::SizeT i = 0; i < TEST_TUNABLE_COUNT; ++i)
    {
        const int id        = tunableIndex(TEST_TUNABLES[i].tunable->name);
        testSaved.values[i] = tunableChanged(id) ? za::String{TEST_TUNABLES[i].tunable->string} : za::String{};
        tunableSet(id, TEST_TUNABLES[i].value);
    }
#endif
    testSaved.grout = za::String{vr_grass_grout.string};
    Cvar_SetQuick(&vr_grass_grout, TEST_GROUT_LEVEL);
    testSaved.set = true;
}

void testRestoreTunables()
{
#ifndef QVR_RELEASE
    for (za::SizeT i = 0; i < TEST_TUNABLE_COUNT && testSaved.set; ++i)
    {
        const int id = tunableIndex(TEST_TUNABLES[i].tunable->name);
        if (testSaved.values[i].empty())
        {
            tunableReset(id);
        }
        else
        {
            tunableSet(id, testSaved.values[i].cStr());
        }
    }
#endif
    if (testSaved.set)
    {
        Cvar_SetQuick(&vr_grass_grout, testSaved.grout.cStr());
    }
    testSaved.set = false;
}

constexpr const char* TEST_NAME = "vr_grass_test";
// grassunder: the fewest blades vrstart leaves out under its hut's floor and its bridges' ends (it left out 2720 at
// the test's tunables when this was written: the check fails if the room over the blades stops being looked at).
constexpr za::U32 COVER_TEST_LEAST = 1500u;

void testCheck(const bool ok, const char* what)
{
    grassTest.tally.check(ok, TEST_NAME, what);
    if (ok)
    {
        Con_Printf("%s: PASS %s\n", TEST_NAME, what);
    }
}

void testStartMap()
{
    grassTest.phase   = TestPhase::LoadMap;
    grassTest.frames  = 0;
    grassTest.settled = 0;
    Cbuf_AddText(va("map %s\n", Cmd_Quote(grassTest.maps[grassTest.mapIdx].cStr())));
}

void testFinish()
{
    state.keepCpuCopy = false;
    state.cpuInstances.clear();
    state.cpuSurfaces.clear();
    grassPile.active = false; // (a give-up mid-pile)
    testRestoreTunables();
    if (grassTest.kind == TestKind::Test)
    {
        grassTest.tally.verdict(TEST_NAME);
    }
    else
    {
        Con_Printf("vr_grass_scan: done, %d maps\n", static_cast<int>(grassTest.maps.size()));
    }
    grassTest.kind  = TestKind::None;
    grassTest.phase = TestPhase::Done;
}

// Every built blade checked against the rules of the scan: a world face, a floor (normal.z >= MIN_FLOOR_NORMAL_Z) of a
// matched texture, never sky or liquid, its root's leaf not solid, lava, slime or sky; kelp exactly where it is water.
void testCheckBlades(const char* map)
{
    const qmodel_t* model    = cl.worldmodel;
    za::U32         notWorld = 0, steep = 0, badTex = 0, badLeaf = 0, kelpMismatch = 0, covered = 0;
    for (za::SizeT i = 0; i < state.cpuInstances.size(); ++i)
    {
        const GrassInstance& inst = state.cpuInstances[i];
        const int            si   = state.cpuSurfaces[i];
        if (si < model->firstmodelsurface || si >= model->firstmodelsurface + model->nummodelsurfaces)
        {
            ++notWorld;
            continue;
        }
        const msurface_t* surf = &model->surfaces[si];
        if (surf::outwardNormal(surf).z < MIN_FLOOR_NORMAL_Z || inst.normYaw.z < MIN_FLOOR_NORMAL_Z)
        {
            ++steep;
        }
        const texture_t* tx = surf::texture(model, surf);
        if (!tx || (surf->flags & (SURF_DRAWSKY | SURF_DRAWTURB)) || tx->type == TEXTYPE_SKY || TEXTYPE_ISLIQUID(tx->type) ||
            (classifyTextureName(tx->name) == SurfaceKind::None && !state.cpuGrout[i])) // (grout: testCheckGrout)
        {
            ++badTex;
        }
        vec3_t         probe{inst.posHeight.x + inst.normYaw.x * 2.35f,
                             inst.posHeight.y + inst.normYaw.y * 2.35f,
                             inst.posHeight.z + inst.normYaw.z * 2.35f};
        const mleaf_t* leaf = Mod_PointInLeaf(probe, const_cast<qmodel_t*>(model));
        const int      c    = leaf ? leaf->contents : CONTENTS_SOLID;
        if (c == CONTENTS_SOLID || c == CONTENTS_LAVA || c == CONTENTS_SLIME || c == CONTENTS_SKY)
        {
            ++badLeaf;
        }
        if ((inst.lightWidth.a < 0.f) != (c == CONTENTS_WATER))
        {
            ++kelpMismatch;
        }
        // grassunder: straight up over it (its own height, the cover's share; a little short of the line roomOver drew,
        // which also leans): nothing of the world's or a static brush model's
        const glm::vec3 n{inst.normYaw};
        const glm::vec3 root = glm::vec3{inst.posHeight} + n * 0.35f;
        const float     up   = inst.posHeight.w * grassIndex.grow.cover * 0.95f;
        if (up > COVER_START + 0.5f)
        {
            covered += coverLineHits(model, model->hulls[0].firstclipnode, root + n * COVER_START, root + n * up) ? 1u : 0u;
        }
    }
    testCheck(notWorld == 0, va("%s: every blade on a world face (%u on a brush entity's)", map, notWorld));
    testCheck(steep == 0, va("%s: no blade on a wall or steep slope (%u)", map, steep));
    testCheck(badTex == 0, va("%s: no blade on sky, liquid or an unmatched texture (%u)", map, badTex));
    testCheck(badLeaf == 0, va("%s: no blade rooted in solid, lava, slime or sky (%u)", map, badLeaf));
    testCheck(kelpMismatch == 0, va("%s: kelp exactly on the submerged blades (%u mismatched)", map, kelpMismatch));
    testCheck(covered == 0,
              va("%s: no blade under a floor, bridge or ledge lower than it (%u; %u left out, %d static brush models)",
                 map,
                 covered,
                 state.coveredWhole,
                 static_cast<int>(grassIndex.covers.size())));
}

// texel (s, t) -> world through a face's texinfo (pointAtTexel) and back: exact at any texture rotation, scale or
// offset (a made-up face per case; the start map's grout faces are all plain).
void testCheckTexelMapping()
{
    struct Case
    {
        float deg, scaleS, scaleT, offS, offT;
    };
    constexpr Case CASES[] = {{0.f, 1.f, 1.f, 0.f, 0.f},
                              {30.f, 1.f, 1.f, 17.f, -5.f},
                              {45.f, 0.5f, 0.5f, 3.f, 9.f},
                              {-60.f, 2.f, 1.f, -40.f, 22.f},
                              {90.f, 0.25f, 3.f, 1.5f, 0.25f}};
    float          worst   = 0.f;
    for (const Case& c : CASES)
    {
        const float r = c.deg / 57.29578f;
        mtexinfo_t  ti{};
        msurface_t  surf{};
        const float cs = za::cos(r), sn = za::sin(r);
        ti.vecs[0][0] = cs / c.scaleS;
        ti.vecs[0][1] = sn / c.scaleS;
        ti.vecs[0][3] = c.offS;
        ti.vecs[1][0] = -sn / c.scaleT;
        ti.vecs[1][1] = cs / c.scaleT;
        ti.vecs[1][3] = c.offT;
        surf.texinfo  = &ti;
        const glm::vec3 n{0.f, 0.f, 1.f};
        for (int k = 0; k < 16; ++k)
        {
            const float s = -50.f + 13.7f * static_cast<float>(k);
            const float t = 31.f - 7.3f * static_cast<float>(k);
            glm::vec3   p{0.f};
            if (!pointAtTexel(&surf, n, 64.f, s, t, p))
            {
                worst = 99.f;
                continue;
            }
            const float bs = p.x * ti.vecs[0][0] + p.y * ti.vecs[0][1] + p.z * ti.vecs[0][2] + ti.vecs[0][3];
            const float bt = p.x * ti.vecs[1][0] + p.y * ti.vecs[1][1] + p.z * ti.vecs[1][2] + ti.vecs[1][3];
            worst          = za::max(worst, za::max(za::fabs(bs - s), za::max(za::fabs(bt - t), za::fabs(p.z - 64.f))));
        }
    }
    testCheck(worst < 0.01f,
              va("grout: a texel's point on a rotated, scaled or offset face maps back to that texel (worst %.4f texels)",
                 static_cast<double>(worst)));
}

// grassgrout3: every grout weed rooted within half a texel of a grout-line texel of its face's mask (its root back to
// texels through the face's texinfo); grout weeds only on Grout textures, an unmarked one's grid score past
// vr_grass_grout_auto, never one of the excluded names (metal, tech, wood...).
void testCheckGrout(const char* map, const bool expectSome)
{
    const qmodel_t* model  = cl.worldmodel;
    za::U32         blades = 0, off = 0, wrongKind = 0, oddFaces = 0;
    float           worst  = 0.f;
    int             lastSi = -1;
    for (za::SizeT i = 0; i < state.cpuInstances.size(); ++i)
    {
        if (!state.cpuGrout[i])
        {
            continue;
        }
        ++blades;
        const int          si   = state.cpuSurfaces[i];
        const msurface_t*  surf = &model->surfaces[si];
        const texture_t*   tx   = surf::texture(model, surf);
        const TextureKind* tk   = nullptr;
        for (const TextureKind& k : state.kinds)
        {
            tk = k.tex == tx ? &k : tk;
        }
        if (!tk || tk->kind != SurfaceKind::Grout || !tk->mask.valid)
        {
            ++wrongKind;
            continue;
        }
        const float (*v)[4] = surf->texinfo->vecs;
        if (si != lastSi)
        {
            lastSi                  = si;
            const float a           = glm::length(glm::vec3{v[0][0], v[0][1], v[0][2]});
            const float b           = glm::length(glm::vec3{v[1][0], v[1][1], v[1][2]});
            const bool  axisAligned = (za::fabs(v[0][0]) < 1e-3f || za::fabs(v[0][1]) < 1e-3f);
            oddFaces += (za::fabs(a - 1.f) > 0.01f || za::fabs(b - 1.f) > 0.01f || !axisAligned) ? 1u : 0u;
        }
        const GrassInstance& inst = state.cpuInstances[i];
        const glm::vec3      root = glm::vec3{inst.posHeight} + glm::vec3{inst.normYaw} * 0.35f;
        const float          s    = root.x * v[0][0] + root.y * v[0][1] + root.z * v[0][2] + v[0][3];
        const float          t    = root.x * v[1][0] + root.y * v[1][1] + root.z * v[1][2] + v[1][3];
        float                best = 99.f;
        for (int dy = -1; dy <= 1; ++dy)
        {
            for (int dx = -1; dx <= 1; ++dx)
            {
                const float ts = za::floor(s) + static_cast<float>(dx);
                const float tt = za::floor(t) + static_cast<float>(dy);
                if (!maskAt(tk->mask, glm::vec2{ts + 0.5f, tt + 0.5f}))
                {
                    continue;
                }
                const float ds = za::max(0.f, za::max(ts - s, s - (ts + 1.f)));
                const float dt = za::max(0.f, za::max(tt - t, t - (tt + 1.f)));
                best           = za::min(best, za::sqrt(ds * ds + dt * dt));
            }
        }
        off += best > 0.5f ? 1u : 0u;
        worst = za::max(worst, best);
    }
    za::U32     badAuto = 0, badName = 0;
    const float need = za::clamp(vr_grass_grout_auto.value, 0.f, 2.f);
    for (const TextureKind& k : state.kinds)
    {
        badAuto += (k.kind == SurfaceKind::Grout && !k.marked && k.mask.score < need) ? 1u : 0u;
        badName += (k.kind == SurfaceKind::Grout && !k.marked && k.tex && groutExcludedWord(k.tex->name)) ? 1u : 0u;
    }
    testCheck(!expectSome || blades > 0,
              va("%s: grout weeds grow in the tiled floors' lines (%u blades, Grout Weeds %s)",
                 map,
                 blades,
                 vr_grass_grout.string));
    testCheck(off == 0,
              va("%s: every grout weed within half a texel of a grout-line texel (%u off; farthest %.2f texels; %u faces "
                 "rotated or scaled)",
                 map,
                 off,
                 static_cast<double>(worst > 98.f ? -1.f : worst),
                 oddFaces));
    testCheck(wrongKind == 0, va("%s: grout weeds only on Grout textures (%u on others)", map, wrongKind));
    testCheck(badAuto == 0 && badName == 0,
              va("%s: an unmarked texture grows grout weeds only past the grid score, never an excluded name (%u under, "
                 "%u excluded)",
                 map,
                 badAuto,
                 badName));
}

void testMapReady()
{
    const char* map = grassTest.maps[grassTest.mapIdx].cStr();
    if (grassTest.kind == TestKind::Scan)
    {
        info_f();
        Con_Printf("vr_grass_scan: %s instances=%u underwater=%u textures=%d\n",
                   map,
                   state.totalInstances,
                   state.underwaterInstances,
                   static_cast<int>(state.matchedTextures.size()));
        ++grassTest.mapIdx;
        if (grassTest.mapIdx >= grassTest.maps.size())
        {
            testFinish();
            return;
        }
        testStartMap();
        return;
    }

    {
        int withBlades = 0;
        for (const GrassChunk& c : state.chunks)
        {
            withBlades += c.vbo.id ? 1 : 0;
        }
        testCheck(state.liveBuffers == withBlades,
                  va("%s: a grass buffer for each kept chunk with blades, no more (%d buffers, %d chunks)",
                     map,
                     state.liveBuffers,
                     withBlades));
    }
    if (grassTest.expectGrass[grassTest.mapIdx] == 2)
    {
        testCheckBlades(map);
        testCheckGrout(map, true);
        ++grassTest.mapIdx;
        testStartMap();
        return;
    }
    if (grassTest.expectGrass[grassTest.mapIdx] == 3)
    {
        // grassunder: the turf runs on under the hut's raised floor and the bridges' ends; their blades left out
        testCheckBlades(map);
        testCheck(state.totalInstances > 0 && state.coveredWhole >= COVER_TEST_LEAST,
                  va("%s: grass grown (%u blades), none where a floor over it is lower than it (%u left out, at least %u)",
                     map,
                     state.totalInstances,
                     state.coveredWhole,
                     COVER_TEST_LEAST));
        ++grassTest.mapIdx;
        testStartMap();
        return;
    }
    if (!grassTest.expectGrass[grassTest.mapIdx])
    {
        testCheck(state.totalInstances == 0 && state.liveBuffers == 0,
                  va("%s: no grass and no buffer on a map without grassy floors (%u blades)", map, state.totalInstances));
        ++grassTest.mapIdx;
        testStartMap();
        return;
    }

    testCheck(state.totalInstances > 0,
              va("%s: grass built (%u blades, %u underwater, %d textures)",
                 map,
                 state.totalInstances,
                 state.underwaterInstances,
                 static_cast<int>(state.matchedTextures.size())));
    testCheck(state.cpuInstances.size() == state.totalInstances,
              va("%s: the blades kept for the checks (%zu)", map, static_cast<size_t>(state.cpuInstances.size())));
    if (grassTest.firstGrassCount == 0)
    {
        grassTest.firstGrassCount = state.totalInstances;
        grassTest.firstHash       = state.wholeHashAll;
    }
    else
    {
        testCheck(state.totalInstances == grassTest.firstGrassCount && state.wholeHashAll == grassTest.firstHash,
                  va("%s again: the same blades (%u, first %u; hash %016llx, first %016llx)",
                     map,
                     state.totalInstances,
                     grassTest.firstGrassCount,
                     static_cast<unsigned long long>(state.wholeHashAll),
                     static_cast<unsigned long long>(grassTest.firstHash)));
    }
    testCheckBlades(map);
    testCheckGrout(map, false);
    {
        // Tufts, not a carpet: about vr_grass_clump blades each (a few dropped by a wall or the water's edge).
        const float clump = buildShape()[0];
        const float per = state.landTufts ? static_cast<float>(state.landBlades) / static_cast<float>(state.landTufts) : 0.f;
        testCheck(state.landTufts > 0 && per > clump * 0.6f && per < clump * 1.3f,
                  va("%s: the grass grows in tufts (%u tufts, %.1f blades each, clump %.0f)", map, state.landTufts, per, clump));
    }

    if (!state.hasLandSample)
    {
        testCheck(false, va("%s: a land blade to stand on", map));
        ++grassTest.mapIdx;
        testStartMap();
        return;
    }
    // Stand on the first land blade (the player's origin is 24 above its feet).
    grassTest.target = state.sampleLandPos;
    Cbuf_AddText(va("setpos %.1f %.1f %.1f\n", grassTest.target.x, grassTest.target.y, grassTest.target.z + 25.f));
    grassTest.phase   = TestPhase::Placed;
    grassTest.frames  = 0;
    grassTest.settled = 0;
}

// A root inside this frame's bend emitters (a rock, prop or monster on it): not a blade far from every bend.
[[nodiscard]] bool underEmitter(const glm::vec3& root)
{
    return bendmap::read(root, currentUbo().map1.z).age >= 0.f; // (a bend map texel with a mark on it)
}

// The grass blade nearest `p` among the kept ones, and one at least `minDist` away (in the plane) with no bend
// emitter on it: their roots.
void nearAndFarBlades(const glm::vec3& p, const float minDist, glm::vec3& nearRoot, glm::vec3& farRoot, bool& hasFar)
{
    float best = 1e30f;
    hasFar     = false;
    for (const GrassInstance& inst : state.cpuInstances)
    {
        const glm::vec3 r{inst.posHeight};
        const glm::vec2 d{r.x - p.x, r.y - p.y};
        const float     d2 = glm::dot(d, d);
        if (d2 < best && za::fabs(r.z - p.z) < 16.f)
        {
            best     = d2;
            nearRoot = r;
        }
        if (!hasFar && d2 > minDist * minDist && d2 < (minDist + 400.f) * (minDist + 400.f) && !underEmitter(r))
        {
            farRoot = r;
            hasFar  = true;
        }
    }
}

void testPlaced()
{
    const char*     map = grassTest.maps[grassTest.mapIdx].cStr();
    const entity_t& pe  = cl_entities[cl.viewentity];
    const glm::vec3 feet{pe.origin[0], pe.origin[1], pe.origin[2] - 24.f};
    testCheck(glm::length(glm::vec2{feet - grassTest.target}) < 48.f,
              va("%s: the player stands in the grass (%.0f %.0f %.0f)", map, feet.x, feet.y, feet.z));
    testCheck(state.lastDrawnInstances > 0,
              va("%s: grass drawn around the player (%d chunks, %u blades)", map, state.lastDrawnChunks, state.lastDrawnInstances));
    // The program must run and keep samples in the eye image.
    testCheck(state.visibleDraws > 0, "the grass program drew visible blades");
    testCheck(state.probeDraws >= TEST_PROBE_DRAWS && state.probeSamples > 1000u,
              va("%s: the blades reach the eye image (%llu samples in %d draws)",
                 map,
                 static_cast<unsigned long long>(state.probeSamples),
                 state.probeDraws));
    glm::vec3 nearRoot{0.f}, farRoot{0.f};
    bool      hasFar = false;
    nearAndFarBlades(feet, 200.f, nearRoot, farRoot, hasFar);
    // (its whole lean: pushed aside or crushed. The sample blade is right under your middle, where the feet's pushes
    // cancel and the crush lays it down)
    const float nearBend = bladeAngleAt(nearRoot, 16.f) * (3.14159265f / 180.f);
    testCheck(state.lastSplats > 0 && nearBend > 0.3f,
              va("%s: the blade at the feet bends (%.2f rad, %d shapes splatted)", map, nearBend, state.lastSplats));
    {
        // Standing on a tuft presses it nearly flat (grassbend: "almost go flat when there's something on top of it").
        const float underFeet = bladeAngleAt(glm::vec3{feet.x, feet.y, nearRoot.z}, 16.f);
        testCheck(underFeet > crushDegrees() * TEST_FLAT_SHARE,
                  va("%s: the blade under your feet lies crushed (%.1f deg; Crush: Flatness %.0f)",
                     map,
                     underFeet,
                     crushDegrees()));
        if (nearBend <= 0.3f || underFeet <= crushDegrees() * TEST_FLAT_SHARE)
        {
            bendInfoLines("vr_grass_test: (why)", glm::vec3{feet.x, feet.y, nearRoot.z});
        }
    }
    if (hasFar)
    {
        const float farBend = interactiveBend(farRoot);
        // (on failure: what its bend map texel holds)
        const bendmap::Texel ft = bendmap::read(farRoot, currentUbo().map1.z);
        testCheck(farBend < 0.05f,
                  va("%s: a blade 200+ away does not (%.2f at %.0f %.0f %.0f; its texel age %.2f crush %.2f)",
                     map,
                     farBend,
                     farRoot.x,
                     farRoot.y,
                     farRoot.z,
                     static_cast<double>(ft.age),
                     static_cast<double>(ft.crush)));
    }
    {
        // No slots (grassv2): 160 crushing bodies at once, 40 units apart behind you out to 900 units, each holds its
        // crush (the emitter slots kept 64, the crushers 40; a ragdoll is 8 or more).
        constexpr int   GRID            = 160;
        const glm::vec3 behind          = glm::vec3{feet.x - 300.f, feet.y, feet.z};
        int             holding         = 0;
        float           farthest        = 0.f;
        int             firstShort      = -1; // (on failure: the first one short of its crush, what its texel holds)
        float           firstShortCrush = 0.f, firstShortAge = 0.f;
        for (int i = 0; i < GRID; ++i)
        {
            const glm::vec3 at = behind +
                                 glm::vec3{-40.f * static_cast<float>(i % 16), 40.f * static_cast<float>(i / 16) - 200.f, 0.f};
            bendmap::splatCircle(bendmap::Circle{at, glm::vec2{0.f}, 0.f, 0.f, 12.f, 1.f, 1.8f});
        }
        for (int i = 0; i < GRID; ++i)
        {
            const glm::vec3 at = behind +
                                 glm::vec3{-40.f * static_cast<float>(i % 16), 40.f * static_cast<float>(i / 16) - 200.f, 0.f};
            const bendmap::Texel t = bendmap::read(at, 0.f);
            if (t.crush > 0.99f)
            {
                ++holding;
                farthest = za::max(farthest, glm::length(glm::vec2{at - feet}));
            }
            else if (firstShort < 0)
            {
                firstShort      = i;
                firstShortCrush = t.crush;
                firstShortAge   = t.age;
            }
        }
        testCheck(holding == GRID,
                  va("%s: %d crushing bodies at once all hold their crush (%d; the farthest %.0f u away; no slots; the first "
                     "short %d: crush %.2f age %.3f)",
                     map,
                     GRID,
                     holding,
                     farthest,
                     firstShort,
                     static_cast<double>(firstShortCrush),
                     static_cast<double>(firstShortAge)));
    }
    // A rocket's blast at the feet: its ring bends the blades it reaches.
    addImpulse(feet, 180.f, 1.8f);
    // A tight spread and its impact messages, then a pellet in a different patch.
    const glm::vec3 target = feet + glm::vec3{256.f, 0.f, 0.f};
    const int       before = state.impulseCount;
    for (int i = 0; i < 12; ++i)
    {
        const glm::vec3 hit = target + glm::vec3{0.f, static_cast<float>(i), 0.f};
        shotImpact(hit - glm::vec3{4.f, 0.f, 0.f});
        shotImpact(hit);
    }
    testCheck(state.impulseCount == before + 1, "overlapping pellets and tracer ends share one ripple");
    shotImpact(target + glm::vec3{0.f, 80.f, 0.f});
    testCheck(state.impulseCount == before + 2, "a distant pellet makes its own ripple");
    grassTest.phase  = TestPhase::Blast;
    grassTest.frames = 0;
}

void testBlast()
{
    const char* map = grassTest.maps[grassTest.mapIdx].cStr();
    testCheck(state.lastActiveImpulses > 0, va("%s: the blast's ring uploaded (%d)", map, state.lastActiveImpulses));
    // A point on the ring now (its front splatted into the bend map this frame) bends outward.
    const Impulse&  imp = state.impulses[0];
    const glm::vec4 ip{imp.pos, imp.age * imp.speed};
    const glm::vec3 onRing{ip.x + za::max(ip.w, 1.f), ip.y, ip.z};
    const float     ringBend = state.lastActiveImpulses > 0 ? interactiveBend(onRing) : 0.f;
    testCheck(ringBend > 0.5f, va("%s: grass on the blast's ring bends (%.2f at %.0f)", map, ringBend, ip.w));

    ++grassTest.mapIdx;
    if (grassTest.mapIdx < grassTest.maps.size())
    {
        testStartMap();
        return;
    }
    // Then (the blast over) a walker passes a blade 12 beside its path at a walk (crushing it): its bend each frame,
    // till it stands.
    grassTrace        = GrassTrace{};
    grassTest.phase   = TestPhase::Walk;
    grassTest.frames  = 0;
    grassTest.settled = 0;
}

// The walker gone and the blade standing again: its bend moved smoothly every frame (no stair steps).
void testWalked()
{
    const GrassTrace& t = grassTrace;
    testCheck(t.peak > crushDegrees() * TEST_FLAT_SHARE && t.prev < 2.f,
              va("the walker's crush laid the blade down and it stood again (most %.1f deg, last %.1f deg, %d frames)",
                 t.peak,
                 t.prev,
                 t.frames));
    // (a stair step stands out from the frames round it by its whole size: 16.5 deg before grassbend)
    testCheck(t.mostJolt < TRACE_MOST_JOLT,
              va("the bend moves smoothly each frame (most spike %.2f deg; most jolt %.2f deg, most in a frame %.2f deg)",
                 t.spikes.most,
                 t.mostJolt,
                 t.mostStep));
    // A crate dropped 64 ahead onto the grass.
    Cbuf_AddText("vr_physics_spawn vr_crate 64\n");
    grassTest.phase       = TestPhase::Crate;
    grassTest.frames      = 0;
    grassTest.stillFrames = 0;
}

// The crate lying still: the blade under its middle lies nearly flat.
void testCrate()
{
    const entity_t& pe = cl_entities[cl.viewentity];
    const glm::vec3 feet{pe.origin[0], pe.origin[1], pe.origin[2] - 24.f};
    bool            found = false, still = false;
    glm::vec3       bottom{0.f};
    float           best = 1e30f;
    bodyview::local().forEachNearbyBody(feet,
                                        160.f,
                                        [&](const glm::vec3& pos, float, const glm::vec3& vel, float footprint, float halfHeight)
    {
        const float d2 = glm::dot(glm::vec2{pos - feet}, glm::vec2{pos - feet});
        if (footprint > 8.f && d2 < best)
        {
            best   = d2;
            found  = true;
            still  = glm::length(vel) < 2.f;
            bottom = glm::vec3{pos.x, pos.y, pos.z - halfHeight};
        }
    });
    grassTest.stillFrames = (found && still) ? grassTest.stillFrames + 1 : 0;
    if (grassTest.stillFrames < 10)
    {
        return;
    }
    // (the root: the nearest real blade's floor under the crate, else your own floor)
    float rootZ = feet.z, rootD2 = 24.f * 24.f;
    for (const GrassInstance& inst : state.cpuInstances)
    {
        const glm::vec2 d{inst.posHeight.x - bottom.x, inst.posHeight.y - bottom.y};
        if (glm::dot(d, d) < rootD2 && za::fabs(inst.posHeight.z - bottom.z) < 24.f)
        {
            rootD2 = glm::dot(d, d);
            rootZ  = inst.posHeight.z;
        }
    }
    const float crushed = bladeAngleAt(glm::vec3{bottom.x, bottom.y, rootZ}, 16.f);
    testCheck(crushed > crushDegrees() * TEST_FLAT_SHARE,
              va("a crate on the grass presses the blade under it flat (%.1f deg; its bottom %.1f over the floor)",
                 crushed,
                 bottom.z - rootZ));
    // Then the crate tossed straight up off the grass, then (landed and still) removed (grasslift). (Your jump: by hand,
    // vr_grass_lift jump: the test's setpos leaves you in noclip, and walking again put you back at the map's start.)
    startLift(LiftKind::Crate, true);
    grassTest.phase  = TestPhase::Lift;
    grassTest.frames = 0;
}

// A crush lifted (the crate tossed straight up, your jump, the crate removed): the blade under it springs back as a
// wake does, smoothly, from a crush point left where it was (before grasslift it rose within a frame or two).
void testLifted()
{
    const GrassLift& l    = grassLift;
    const char*      what = l.kind == LiftKind::Jump    ? "you jump on the spot"
                            : l.kind == LiftKind::Crate ? "a crate tossed straight up"
                                                        : "a crate removed";
    testCheck(l.crushed > crushDegrees() * LIFT_CRUSHED_SHARE && l.marks[1] > l.crushed * LIFT_HELD_SHARE &&
                  (l.upAfter < 0 || l.upAfter > LIFT_MARKS[1]),
              va("%s off the grass: the crushed blade springs back from the bend map, not up at once (%.1f deg crushed; "
                 "%.1f / %.1f / %.1f deg 2/4/8 frames after; under %.0f deg after %d frames)",
                 what,
                 l.crushed,
                 l.marks[0],
                 l.marks[1],
                 l.marks[2],
                 crushDegrees() * LIFT_UP_SHARE,
                 l.upAfter));
    testCheck(l.mostJolt < TRACE_MOST_JOLT,
              va("%s: the blade springs back smoothly (most spike %.2f deg; most jolt %.2f deg)", what, l.spikes.most, l.mostJolt));
    if (l.kind != LiftKind::Remove)
    {
        startLift(LiftKind::Remove, true);
        grassTest.frames = 0;
        return;
    }
    // Then a crate's crush as you walk away from it (grasscrush).
    startWalkaway(320.f, false);
    grassTest.phase  = TestPhase::WalkAway;
    grassTest.frames = 0;
}

// Walked away from a crate: its blade held its crush to the fade's start, then rose smoothly and stood by its end.
void testWalkedAway()
{
    const GrassWalkaway& w    = grassWalkaway;
    const glm::vec2      span = crushFadeSpan();
    testCheck(w.crushed > crushDegrees() * LIFT_CRUSHED_SHARE && w.heldTo >= span.x - 8.f,
              va("walking away from a crate: its crushed blade holds its crush out to the fade's start (%.1f deg crushed, "
                 "held to %.0f u; the fade %.0f to %.0f u)",
                 w.crushed,
                 w.heldTo,
                 span.x,
                 span.y));
    testCheck(w.upAt > span.x && w.upAt <= span.y + 8.f && w.mostRise < w.crushed * 0.1f,
              va("walking away: the crush fades smoothly and is gone by the fade's end (stood at %.0f u, most rise in a "
                 "frame %.2f deg)",
                 w.upAt,
                 w.mostRise));
    // Then a still pile of crushers 96 ahead (grassjit).
    const entity_t& pe = cl_entities[cl.viewentity];
    startPile(glm::vec3{pe.origin[0] + 96.f, pe.origin[1], pe.origin[2] - 24.f});
    grassTest.phase  = TestPhase::Pile;
    grassTest.frames = 0;
}

// A still pile of crushers laid out of step (a ragdoll's limbs): the blades under it crushed and holding still.
void testPiled()
{
    const GrassPile& p = grassPile;
    testCheck(p.crushed > crushDegrees() * TEST_FLAT_SHARE,
              va("a still pile of crushers (a ragdoll's limbs) presses the blade under it flat (%.1f deg)", p.crushed));
    testCheck(p.mostStep <= BENDWATCH_STEADY,
              va("the blades under a still pile hold still (most %.2f deg a frame, push %.3f; %d moves over %.1f deg in "
                 "%d frames, %d back and forth)",
                 p.mostStep,
                 p.mostPush,
                 p.moves,
                 BENDWATCH_MOVED,
                 PILE_WATCH,
                 p.reversals));
    // Last: turned off, nothing kept; on again, the same grass.
    grassTest.savedGrass = vr_grass.value;
    Cvar_SetValueQuick(&vr_grass, 0.f);
    grassTest.phase   = TestPhase::TurnOff;
    grassTest.frames  = 0;
    grassTest.settled = 0;
}

void test_f()
{
    if (grassTest.kind != TestKind::None)
    {
        Con_Printf("%s: already running\n", TEST_NAME);
        return;
    }
    const bool scan = !q_strcasecmp(Cmd_Argv(0), "vr_grass_scan");
    grassTest       = GrassTest{};
    grassTest.kind  = scan ? TestKind::Scan : TestKind::Test;
    if (scan)
    {
        for (int i = 1; i < Cmd_Argc(); ++i)
        {
            grassTest.maps.pushBack(za::String{Cmd_Argv(i)});
            grassTest.expectGrass.pushBack(1);
        }
        if (grassTest.maps.empty())
        {
            Con_Printf("usage: vr_grass_scan <map> [map...]: each map's matched textures and blades\n");
            grassTest.kind = TestKind::None;
            return;
        }
    }
    else
    {
        // vr_grass_test [grassy map] [map without grass]: grassy, plain, grassy again (three map changes), then off/on.
        const char* grassy = Cmd_Argc() > 1 ? Cmd_Argv(1) : "e1m3";
        const char* plain  = Cmd_Argc() > 2 ? Cmd_Argv(2) : "e1m7"; // (start has kelp)
        testSetTunables();
        grassTest.maps.pushBack(za::String{grassy});
        grassTest.expectGrass.pushBack(1);
        grassTest.maps.pushBack(za::String{"start"}); // (grassgrout3: its tiled floors' grout weeds checked)
        grassTest.expectGrass.pushBack(2);
        grassTest.maps.pushBack(za::String{"vrstart"}); // (grassunder: none under the hut's floor and the bridges)
        grassTest.expectGrass.pushBack(3);
        grassTest.maps.pushBack(za::String{plain});
        grassTest.expectGrass.pushBack(0);
        grassTest.maps.pushBack(za::String{grassy});
        grassTest.expectGrass.pushBack(1);

        // The texture rules on their own.
        testCheck(classifyTextureName("grass1") == SurfaceKind::LandGrass, "grass1: grass");
        testCheck(classifyTextureName("moss_floor01") == SurfaceKind::LandGrass, "moss_floor01: grass");
        testCheck(classifyTextureName("wgrnd1_6") == SurfaceKind::LandGrass, "wgrnd1_6 (e1m4's mossy ground): grass");
        testCheck(classifyTextureName("sand_bed") == SurfaceKind::UnderwaterOnly, "sand_bed: under water only");
        testCheck(classifyTextureName("metal1_1") == SurfaceKind::None, "metal1_1: none");
        testCheck(classifyTextureName("*water0") == SurfaceKind::None, "*water0: none");
        testCheck(classifyTextureName("sky1") == SurfaceKind::None, "sky1: none");
        testCheck(classifyTextureName("clip") == SurfaceKind::None, "clip: none");
        testCheckTexelMapping();

        // A pushed blade leans over from its root and curves on up (grassbend: "the bending seems to mostly affect the
        // upper part of the blades"): pushed 80 degrees, its length kept, its root segment tilted at least 40% of the
        // push, each segment past the one under it, the tip short of the floor.
        constexpr int    SEGS = MIN_SEGMENTS + 2;
        const SpineShape shape{0.45f, 2.09f, 84.f / 57.29578f};
        {
            constexpr float PUSH = 1.4f;
            glm::vec2       rows[SEGS + 1];
            bladeSpine(10.f, PUSH, 0.f, 0.f, shape, SEGS, rows);
            float length = 0.f, rootAng = 0.f, prevAng = -1.f;
            bool  growing = true;
            for (int k = 0; k < SEGS; ++k)
            {
                const glm::vec2 seg = rows[k + 1] - rows[k];
                length += glm::length(seg);
                const float ang = za::atan2(seg.x, seg.y);
                rootAng         = k == 0 ? ang : rootAng;
                growing         = growing && ang > prevAng;
                prevAng         = ang;
            }
            testCheck(za::fabs(length - 10.f) < 0.01f && growing && rootAng > PUSH * 0.4f && prevAng < SEGMENT_MOST + 0.001f,
                      va("a pushed blade leans from its root and curves on up (length %.2f of 10, root segment %.0f%% of "
                         "the push, tip at %.0f deg, growing to the tip %d)",
                         length,
                         rootAng / PUSH * 100.f,
                         prevAng * 57.29578f,
                         growing ? 1 : 0));
        }
        // Crushed (something on it): nearly flat, its length kept, never into the floor, even past the most bend.
        {
            glm::vec2 rows[SEGS + 1];
            bladeSpine(10.f, 0.3f, 1.f, 0.f, SpineShape{0.45f, 0.5f, 84.f / 57.29578f}, SEGS, rows);
            const float chord  = za::atan2(rows[SEGS].x, rows[SEGS].y) * 57.29578f;
            bool        inside = true;
            for (int k = 1; k <= SEGS; ++k)
            {
                inside = inside && rows[k].y > 0.f;
            }
            testCheck(chord > 80.f && chord < 88.5f && inside,
                      va("a crushed blade lies nearly flat, above the floor (%.1f deg from upright, most bend 29)", chord));
        }
        if (vr_grass.value == 0.f)
        {
            Cvar_SetValueQuick(&vr_grass, 1.f);
        }
    }
    state.keepCpuCopy = true;
    testStartMap();
}

// ---- vr_grass_marks_test [verify] (grassmarks): marks on start's grout floor (vr_grass_mark) -----------------------
//
// Its own marks file, emptied: the floor's texture set to Never, Grout (density x2, then height x2), Grass (turf), a Grass
// band 0..0.3 and 0.31..1 (the two share the turf), then Grout density 1.5 left in the file. `verify` (a fresh game: the
// restart) finds that mark read at the map's start and removes it. Ends on "vr_grass_marks_test: N passed, M failed".

enum class MarksStep : za::U8
{
    Off,
    Load,   // the map: waiting for its build
    Change, // a mark set: waiting for the rebuild
};

struct MarksTest
{
    MarksStep      step{MarksStep::Off};
    bool           verify{false};
    int            stage{0};
    int            frames{0};
    int            settled{0};
    int            buildsBefore{0};
    testkit::Tally tally;
    char           tex[32]{};
    za::U32        base{0}, grassAll{0}, bandLow{0};
    float          baseTallest{0.f};
    za::String     savedFile, savedGrass, savedGrout;
};
// seat-shared: one test at a time, the local game's.
MarksTest marksTest;

constexpr const char* MARKS_TEST      = "vr_grass_marks_test";
constexpr const char* MARKS_TEST_FILE = "grass_textures_test.txt";

void marksCheck(const bool ok, const char* what)
{
    marksTest.tally.check(ok, MARKS_TEST, what);
    if (ok)
    {
        Con_Printf("%s: PASS %s\n", MARKS_TEST, what);
    }
}

// The tallest grout weed the build grew on the test's texture (its blades' heights, kept on the CPU).
[[nodiscard]] float tallestOnTex()
{
    float most = 0.f;
    for (za::SizeT i = 0; i < state.cpuInstances.size() && i < state.cpuSurfaces.size(); ++i)
    {
        const int s = state.cpuSurfaces[i];
        if (s >= 0 && s < cl.worldmodel->numsurfaces && surf::texture(cl.worldmodel, &cl.worldmodel->surfaces[s]) &&
            !q_strcasecmp(surf::texture(cl.worldmodel, &cl.worldmodel->surfaces[s])->name, marksTest.tex))
        {
            most = za::max(most, state.cpuInstances[i].posHeight.w);
        }
    }
    return most;
}

void marksFinish()
{
    marksTest.tally.verdict(MARKS_TEST);
    Cvar_SetQuick(&vr_grass_marks_file, marksTest.savedFile.cStr());
    Cvar_SetQuick(&vr_grass, marksTest.savedGrass.cStr());
    Cvar_SetQuick(&vr_grass_grout, marksTest.savedGrout.cStr());
    reloadMarks();
    state.keepCpuCopy = grassTest.kind != TestKind::None;
    marksTest.step    = MarksStep::Off;
}

// The texture marked (vr_grass_mark's words after its name); the next step waits for the rebuild it causes.
void marksSet(const char* mark)
{
    Cbuf_AddText(va("vr_grass_mark %s %s\n", marksTest.tex, mark));
    marksTest.buildsBefore = state.builds;
    marksTest.step         = MarksStep::Change;
    marksTest.frames       = 0;
    marksTest.settled      = 0;
}

void marksPicked(const char* texture)
{
    q_strlcpy(marksTest.tex, texture, sizeof(marksTest.tex));
    const TextureKind* k = kindNamed(texture);
    marksCheck(k && k->kind == SurfaceKind::Grout && !k->marked, va("it is Auto grout: %s", k ? k->why : "no kind"));
    marksTest.base        = bladesNamed(texture);
    marksTest.baseTallest = tallestOnTex();
    marksCheck(marksTest.base > 0, va("its weeds: %u, tallest %.1f", marksTest.base, marksTest.baseTallest));
    marksTest.stage = 1;
    marksSet("never");
}

// The map built: verify's checks, or the grout floor's texture marked.
void marksMapReady()
{
    if (marksTest.verify)
    {
        const TextureKind* k = kindNamed(marksTest.tex);
        marksCheck(k && k->kind == SurfaceKind::Grout && k->marked && za::fabs(k->mark.density - 1.5f) < 0.01f,
                   va("after a restart %s is read from the file at the map's start: %s (density %.2f)",
                      marksTest.tex,
                      k ? k->why : "not on start",
                      k ? k->mark.density : 0.f));
        marksCheck(bladesNamed(marksTest.tex) > 0, va("its grout weeds grow (%u)", bladesNamed(marksTest.tex)));
        setMark(marksTest.tex, TextureMark{});
        reloadMarks();
        marksCheck(markCount() == 0, va("Auto removes its line: %d marks left in the file", markCount()));
        marksFinish();
        return;
    }
    if (!state.hasGroutSample)
    {
        marksCheck(false, "start has grout weeds to aim at (Grout Weeds Low)");
        marksFinish();
        return;
    }
    const glm::vec3 up{0.f, 0.f, 32.f};
    const msurface_t* s = physsound::surfaceOnSegment(cl.worldmodel, state.sampleGroutPos + up, state.sampleGroutPos - up);
    const texture_t* tx = s ? surf::texture(cl.worldmodel, s) : nullptr;
    marksCheck(tx && surf::outwardNormal(s).z > 0.7f, va("the floor under the weeds: %s", tx ? tx->name : "none"));
    if (!tx)
    {
        marksFinish();
        return;
    }
    marksPicked(tx->name);
}

// A mark's change rebuilt: the stage's checks, then the next stage's mark.
void marksChanged()
{
    const za::U32      n    = bladesNamed(marksTest.tex);
    const TextureKind* k    = kindNamed(marksTest.tex);
    const TextureMark* m    = findMark(marksTest.tex);
    const char*        tex  = marksTest.tex;
    const float        base = static_cast<float>(za::max(marksTest.base, 1u));
    switch (marksTest.stage)
    {
        case 1:
            marksCheck(n == 0 && m && m->kind == Mark::Never && markCount() == 1,
                       va("Never: %s grows nothing (%u blades), one mark in the file (%d)", tex, n, markCount()));
            marksCheck(k && k->marked && k->kind == SurfaceKind::None, va("its kind says why: %s", k ? k->why : "none"));
            marksTest.stage = 2;
            marksSet("grout density 2");
            return;
        case 2:
            marksCheck(n >= base * 1.6f && n <= base * 2.4f,
                       va("Grout density x2: %u weeds (x%.2f of %u)", n, static_cast<float>(n) / base, marksTest.base));
            marksTest.stage = 3;
            marksSet("grout height 2");
            return;
        case 3:
        {
            const float tallest = tallestOnTex();
            // (grassunder: the taller weeds need more room over them, so a few under a ledge are left out)
            marksCheck(n <= marksTest.base && static_cast<float>(n) >= static_cast<float>(marksTest.base) * 0.9f &&
                           tallest >= marksTest.baseTallest * 1.8f && tallest <= marksTest.baseTallest * 2.2f,
                       va("Grout height x2: the same weeds but those now too tall for the room over them (%u of %u), the "
                          "tallest %.1f (was %.1f)",
                          n,
                          marksTest.base,
                          tallest,
                          marksTest.baseTallest));
            marksTest.stage = 4;
            marksSet("grass");
            return;
        }
        case 4:
            marksTest.grassAll = n;
            marksCheck(k && k->kind == SurfaceKind::LandGrass && n > 0 && m && m->band < 0.f,
                       va("Grass: turf on it (%u blades), no band of its own", n));
            marksTest.stage = 5;
            marksSet("grass band 0.3");
            return;
        case 5:
            marksTest.bandLow = n;
            marksCheck(n > 0 && n < marksTest.grassAll && m && za::fabs(m->band - 0.3f) < 1e-3f,
                       va("Grass band 0..0.30: %u of its %u blades (the low texels)", n, marksTest.grassAll));
            marksTest.stage = 6;
            marksSet("grass band 1 low 0.31");
            return;
        case 6:
        {
            const za::U32 sum = marksTest.bandLow + n;
            const float   all = static_cast<float>(za::max(marksTest.grassAll, 1u));
            marksCheck(n > 0 && n < marksTest.grassAll && za::fabs(static_cast<float>(sum) - all) <= all * 0.1f,
                       va("Grass band 0.31..1: %u blades; with 0..0.30's %u they are its %u (%u)",
                          n,
                          marksTest.bandLow,
                          marksTest.grassAll,
                          sum));
            marksTest.stage = 9;
            marksSet("grout density 1.5");
            return;
        }
        case 9:
            reloadMarks(); // (the file read back: what a restart reads)
            m = findMark(tex);
            marksCheck(m && m->kind == Mark::Grout && za::fabs(m->density - 1.5f) < 0.01f && m->band < 0.f && m->low == 0.f,
                       va("Grout density 1.5 read back from %s: %s density %.2f band %.2f low %.2f",
                          marksName(),
                          m ? markKindName(m->kind) : "none",
                          m ? m->density : 0.f,
                          m ? m->band : 0.f,
                          m ? m->low : 0.f));
            marksCheck(n >= base * 1.2f && n <= base * 1.8f,
                       va("and its weeds x%.2f (%u of %u)", static_cast<float>(n) / base, n, marksTest.base));
            Con_Printf("%s: now restart the game and run \"%s verify\" (the mark read at the map's start)\n",
                       MARKS_TEST,
                       MARKS_TEST);
            marksFinish();
            return;
        default:
            marksCheck(false, va("stage %d unknown", marksTest.stage));
            marksFinish();
            return;
    }
}

void marksTestFrame()
{
    if (marksTest.step == MarksStep::Off)
    {
        return;
    }
    if (++marksTest.frames > TEST_GIVE_UP)
    {
        marksCheck(false, va("step %d stage %d timed out", static_cast<int>(marksTest.step), marksTest.stage));
        marksFinish();
        return;
    }
    const bool inGame = cls.state == ca_connected && cls.signon == SIGNONS && cl.worldmodel;
    switch (marksTest.step)
    {
        case MarksStep::Load:
        {
            const bool built  = inGame && !q_strcasecmp(cl.mapname, "start") &&
                                state.builtWorldGen == worldGeneration() && state.builtModel == cl.worldmodel;
            marksTest.settled = built ? marksTest.settled + 1 : 0;
            if (marksTest.settled >= TEST_SETTLE_FRAMES)
            {
                marksMapReady();
            }
            break;
        }
        case MarksStep::Change:
            marksTest.settled = state.builds > marksTest.buildsBefore ? marksTest.settled + 1 : 0;
            if (marksTest.settled >= 2)
            {
                marksChanged();
            }
            break;
        case MarksStep::Off:
            break;
    }
}

void marksTest_f()
{
    if (marksTest.step != MarksStep::Off)
    {
        Con_Printf("%s: already running\n", MARKS_TEST);
        return;
    }
    marksTest            = MarksTest{};
    marksTest.verify     = Cmd_Argc() > 1 && !q_strcasecmp(Cmd_Argv(1), "verify");
    marksTest.savedFile  = za::String{vr_grass_marks_file.string};
    marksTest.savedGrass = za::String{vr_grass.string};
    marksTest.savedGrout = za::String{vr_grass_grout.string};
    Cvar_SetQuick(&vr_grass_marks_file, MARKS_TEST_FILE);
    if (!marksTest.verify)
    {
        (void)files::writeText(marksWritePath(), "# vr_grass_marks_test's marks (written and emptied by the test)\n");
    }
    reloadMarks();
    if (marksTest.verify)
    {
        if (markCount() != 1)
        {
            marksCheck(false,
                       va("%s holds the first run's one mark (%d): run %s first", marksName(), markCount(), MARKS_TEST));
            marksFinish();
            return;
        }
        q_strlcpy(marksTest.tex, markNameAt(0), sizeof(marksTest.tex));
    }
    Cvar_SetQuick(&vr_grass, "1");
    Cvar_SetQuick(&vr_grass_grout, "1");
    state.keepCpuCopy = true;
    marksTest.step    = MarksStep::Load;
    Cbuf_AddText("map start\n");
}

// ---- grassshade: the grass follows the light styles, as the floor's lightmap -----------------------------------------

// A blade's light now, as shaders/ambient/grass.vert's GrassStyledLight: its base light scaled by its styles' levels.
[[nodiscard]] glm::vec3 styledLight(const GrassInstance& inst)
{
    const glm::vec3 base{inst.lightWidth};
    float           total = 0.f, level = 0.f;
    for (const za::U16 packed : inst.lightStyles)
    {
        const int   style = packed >> 8;
        const float w     = static_cast<float>(packed & 0xffu) * (1.f / 255.f);
        total += w;
        level += w * r_lightbuffer.lightstyles[style];
    }
    if (total <= 0.f)
    {
        return base;
    }
    return glm::clamp(base * (level + za::max(1.f - total, 0.f)), glm::vec3{0.06f}, glm::vec3{2.2f});
}

// The floor's lightmap at `pos` now (each style's map at its level, as the world's): the old build-time sample's maths.
[[nodiscard]] glm::vec3 floorLightNow(const msurface_t* surf, const glm::vec3& pos)
{
    if (!surf || !surf->texinfo)
    {
        return glm::vec3{0.85f}; // (sampleSurfaceLightmap's, no styles)
    }
    if (!surf->samples)
    {
        return unlitFaceLight(pos);
    }
    glm::vec3 light[MAXLIGHTMAPS];
    glm::vec3 rgb{0.f};
    const int maps = styleLights(surf, pos, light); // (sampleSurfaceLightmap's maths: gemrev cleanup)
    for (int i = 0; i < maps; ++i)
    {
        const int   style = surf->styles[i];
        const float level = style < MAX_LIGHTSTYLES ? r_lightbuffer.lightstyles[style] : 1.f;
        rgb += light[i] * level;
    }
    return glm::clamp(rgb, glm::vec3{0.06f}, glm::vec3{2.2f});
}

// vr_grass_style_test [map] (grassshade; default e1m3): every blade carries its floor's light styles (their shares
// summing to the whole); the light style most of the map's grass sits under (past style 0, the map's own light) is
// set dark ('a') then bright ('z') on the client: the blade under the most of it follows the floor's lightmap under
// it both times (its light as the shader's, from the levels the shader gets), darker at 'a' than at 'z'.
constexpr const char* STYLE_TEST = "vr_grass_style_test";

enum class StyleStep : za::U8
{
    Off,
    Load,
    Dark,
    Bright,
};

struct StyleTest
{
    StyleStep      step{StyleStep::Off};
    testkit::Tally tally;
    za::String     map;
    za::String     savedGrass;
    za::String     savedStyle; // (the style's pattern before the test: restored at its end)
    int            frames{0};
    int            settled{0};
    int            style{0};
    za::SizeT      blade{0};
    glm::vec3      dark{0.f};
};

// seat-shared: a test run of the shared grass.
StyleTest styleTest;

void styleCheck(const bool ok, const char* what)
{
    styleTest.tally.check(ok, STYLE_TEST, what);
    if (ok)
    {
        Con_Printf("%s: PASS %s\n", STYLE_TEST, what);
    }
}

void styleFinish()
{
    StyleTest& t = styleTest;
    if (t.step == StyleStep::Dark || t.step == StyleStep::Bright)
    {
        CL_SetLightstyle(t.style, t.savedStyle.cStr());
    }
    Cvar_SetQuick(&vr_grass, t.savedGrass.cStr());
    state.keepCpuCopy = false;
    t.tally.verdict(STYLE_TEST);
    t.step = StyleStep::Off;
}

// Every blade's styles its floor's (in order, the shares summing to 255); the style under the most grass picked.
void styleSurvey()
{
    StyleTest& t = styleTest;
    ensureWhole();
    const qmodel_t* m = state.builtModel;
    int             perStyle[MAX_LIGHTSTYLES]{};
    za::SizeT       wrong = 0, styled = 0;
    for (za::SizeT i = 0; i < state.cpuInstances.size(); ++i)
    {
        const GrassInstance& inst = state.cpuInstances[i];
        const msurface_t*    surf = m->surfaces + state.cpuSurfaces[i];
        int                  sum  = 0;
        bool                 ok   = true;
        for (int k = 0; k < 4; ++k)
        {
            const int style = inst.lightStyles[k] >> 8;
            sum += inst.lightStyles[k] & 0xff;
            const bool has = k < MAXLIGHTMAPS && surf->styles[k] != 255 && surf->styles[k] < MAX_LIGHTSTYLES;
            ok             = ok && (has ? style == surf->styles[k] : inst.lightStyles[k] == 0);
            if (has && style != 0 && (inst.lightStyles[k] & 0xff) > 0)
            {
                ++perStyle[style];
            }
        }
        ok = ok && (!surf->samples || sum == 255);
        wrong += ok ? 0 : 1;
        styled += (inst.lightStyles[1] & 0xff) > 0 || (inst.lightStyles[0] >> 8) != 0 ? 1 : 0;
    }
    styleCheck(!state.cpuInstances.empty() && wrong == 0,
               va("every blade carries its floor's light styles, their shares summing to the whole (%zu blades, %zu "
                  "under a switched or flickering light, %zu wrong)",
                  static_cast<size_t>(state.cpuInstances.size()),
                  static_cast<size_t>(styled),
                  static_cast<size_t>(wrong)));
    for (int s = 1; s < MAX_LIGHTSTYLES; ++s)
    {
        if (perStyle[s] > 0)
        {
            Con_Printf("%s: style %d under %d blades (\"%s\")\n", STYLE_TEST, s, perStyle[s], cl_lightstyle[s].map);
        }
        t.style = perStyle[s] > perStyle[t.style] ? s : t.style;
    }
    // (none past style 0: the map's own light, which every floor has)
    float best = -1.f;
    for (za::SizeT i = 0; i < state.cpuInstances.size(); ++i)
    {
        if (state.cpuInstances[i].lightWidth.a <= 0.f)
        {
            continue; // (land grass only: as the floor seen above water)
        }
        for (const za::U16 packed : state.cpuInstances[i].lightStyles)
        {
            const float share = (packed >> 8) == t.style
                                    ? static_cast<float>(packed & 0xff) *
                                          glm::dot(glm::vec3{state.cpuInstances[i].lightWidth}, glm::vec3{1.f})
                                    : -1.f;
            if (share > best)
            {
                best    = share;
                t.blade = i;
            }
        }
    }
    if (state.cpuInstances.empty())
    {
        styleFinish();
        return;
    }
    const glm::vec3 root{state.cpuInstances[t.blade].posHeight};
    Con_Printf("%s: style %d (\"%s\"), the blade at %.0f %.0f %.0f\n",
               STYLE_TEST,
               t.style,
               cl_lightstyle[t.style].map,
               root.x,
               root.y,
               root.z);
    t.savedStyle = za::String{cl_lightstyle[t.style].map};
    CL_SetLightstyle(t.style, "a");
    t.step    = StyleStep::Dark;
    t.settled = 0;
}

// At the style's level `level` (held two frames): the blade's light as the floor's under it.
[[nodiscard]] bool styleAt(const float level, const char* name, glm::vec3& out)
{
    StyleTest& t = styleTest;
    t.settled    = za::fabs(r_lightbuffer.lightstyles[t.style] - level) < 0.005f ? t.settled + 1 : 0;
    if (t.settled < 2)
    {
        return false;
    }
    const GrassInstance& inst  = state.cpuInstances[t.blade];
    const msurface_t*    surf  = state.builtModel->surfaces + state.cpuSurfaces[t.blade];
    const glm::vec3      grass = styledLight(inst);
    // (the blade's light was sampled at its tuft, the floor here at its root: up to a few % apart; the shares' colour
    // a share of the whole light, not by channel)
    const glm::vec3 floor = floorLightNow(surf, glm::vec3{inst.posHeight});
    const float     diff  = glm::length(grass - floor);
    styleCheck(diff <= 0.06f + 0.08f * glm::length(floor),
               va("at '%s' (level %.2f) the blade's light %.3f %.3f %.3f, the floor's %.3f %.3f %.3f",
                  name,
                  static_cast<double>(level),
                  grass.r,
                  grass.g,
                  grass.b,
                  floor.r,
                  floor.g,
                  floor.b));
    out = grass;
    return true;
}

void styleTestFrame()
{
    StyleTest& t = styleTest;
    if (t.step == StyleStep::Off)
    {
        return;
    }
    if (++t.frames > 3000)
    {
        styleCheck(false, va("step %d timed out", static_cast<int>(t.step)));
        styleFinish();
        return;
    }
    const bool inGame = cls.state == ca_connected && cls.signon == SIGNONS && cl.worldmodel;
    switch (t.step)
    {
        case StyleStep::Load:
        {
            const bool built = inGame && !q_strcasecmp(cl.mapname, t.map.cStr()) && state.builtModel == cl.worldmodel &&
                               state.builtWorldGen == worldGeneration();
            t.settled        = built ? t.settled + 1 : 0;
            if (t.settled >= TEST_SETTLE_FRAMES)
            {
                styleSurvey();
            }
            break;
        }
        case StyleStep::Dark:
            if (styleAt(0.f, "a", t.dark))
            {
                CL_SetLightstyle(t.style, "z");
                t.step    = StyleStep::Bright;
                t.settled = 0;
            }
            break;
        case StyleStep::Bright:
        {
            glm::vec3 bright{0.f};
            if (styleAt(25.f * 22.f / 256.f, "z", bright))
            {
                styleCheck(glm::dot(bright, glm::vec3{1.f}) > glm::dot(t.dark, glm::vec3{1.f}) * 1.5f + 0.05f,
                           va("the blade brighter at 'z' than at 'a' (%.3f against %.3f, r+g+b)",
                              glm::dot(bright, glm::vec3{1.f}),
                              glm::dot(t.dark, glm::vec3{1.f})));
                styleFinish();
            }
            break;
        }
        case StyleStep::Off:
            break;
    }
}

void styleTest_f()
{
    if (styleTest.step != StyleStep::Off)
    {
        Con_Printf("%s: already running\n", STYLE_TEST);
        return;
    }
    styleTest            = StyleTest{};
    styleTest.map        = za::String{Cmd_Argc() > 1 ? Cmd_Argv(1) : "e1m3"};
    styleTest.savedGrass = za::String{vr_grass.string};
    Cvar_SetQuick(&vr_grass, "1");
    state.keepCpuCopy = true;
    styleTest.step    = StyleStep::Load;
    Cbuf_AddText(va("map %s\n", Cmd_Quote(styleTest.map.cStr())));
}

constexpr int SHADOW_BENCH_WARM = 60; // frames before each half's measure (the change settled)

void shadowBenchFrame()
{
    ShadowBench& b = shadowBench;
    if (b.step == 0)
    {
        return;
    }
    bool pending = false;
    for (auto& timers : b.pending)
    {
        if (!timers.count)
        {
            continue;
        }
        uint64_t out[4]{};
        if (!qvk_query_done(timers.queries[timers.count - 1], out))
        {
            pending = true;
            continue;
        }
        for (int i = 0; i < timers.count; ++i)
        {
            if (qvk_query_done(timers.queries[i], out))
            {
                b.gpuMs += static_cast<double>(out[0]) * 1e-6;
            }
        }
        ++b.gpuSamples;
        timers.count = 0;
    }
    const double now = Sys_DoubleTime();
    const double ms  = (now - b.last) * 1000.0;
    b.last           = now;
    if (b.step < 5)
    {
        ++b.frames;
        if (b.step == 2 || b.step == 4)
        {
            (b.step == 2 ? b.offMs : b.onMs) += ms;
        }
        const int length = (b.step == 1 || b.step == 3) ? SHADOW_BENCH_WARM : b.want;
        if (b.frames < length)
        {
            return;
        }
        b.frames = 0;
        ++b.step;
        if (b.step == 3)
        {
            b.force = b.mode;
        }
        b.measuring = b.step == 4;
    }
    if (b.step == 5 && !pending)
    {
        const double off = b.offMs / b.want, on = b.onMs / b.want;
        const double gpu = b.gpuSamples > 0 ? b.gpuMs / b.gpuSamples : -1.0;
        Con_Printf(
            "vr_grass_shadow_bench: done: a frame %.3f ms with Grass Shadows off, %.3f ms %s (%+.3f); the passes "
            "%.3f ms GPU a frame (%d frames timed; -1: none), a frame %.1f lights, %.1f tiles, %.0f blades sent (radius "
            "%.0f, share %.2f, lights cap %.0f)\n",
            off,
            on,
            b.mode >= 2 ? "All lights" : "Flashlight",
            on - off,
            gpu,
            b.gpuSamples,
            b.lights / b.want,
            b.tiles / b.want,
            b.blades / b.want,
            static_cast<double>(vr_grass_shadow_radius.value),
            static_cast<double>(vr_grass_shadow_fraction.value),
            static_cast<double>(vr_grass_shadow_lights.value));
        b.force = -1;
        b.step  = 0;
    }
}

void shadowBench_f()
{
    ShadowBench& b = shadowBench;
    if (b.step != 0)
    {
        Con_Printf("vr_grass_shadow_bench: already running\n");
        return;
    }
    b      = ShadowBench{};
    b.want = Cmd_Argc() > 1 ? za::clamp(Q_atoi(Cmd_Argv(1)), 30, 20000) : 600;
    b.mode = Cmd_Argc() > 2 ? za::clamp(Q_atoi(Cmd_Argv(2)), 1, 2)
                            : za::clamp(static_cast<int>(vr_grass_shadows.value), 1, 2);

    b.step  = 1;
    b.last  = Sys_DoubleTime();
    b.force = 0;
    Con_Printf("vr_grass_shadow_bench: %d frames off, then %d on (a real clock run: -RealTime)\n", b.want, b.want);
}

// vr_grass_shadow_testlights [count] [radius] [height] [ahead] (grassshade2, Debug > Grass): `count` (3) lasting point
// lights of `radius` (350, an explosion's) `height` (48) units over the floor ahead of you, 96 units apart across your
// view, for Grass Shadows' All Lights and its bench (vr_test_dlights' lights decay as an explosion's); 0 removes them.
constexpr int TEST_LIGHT_KEY = -31000; // (their keys: this and down; the VR code's negative keys, none of its kinds')
constexpr int TEST_LIGHT_MAX = 8;

void shadowTestLights_f()
{
    const int   count  = Cmd_Argc() > 1 ? za::clamp(Q_atoi(Cmd_Argv(1)), 0, TEST_LIGHT_MAX) : 3;
    const float radius = Cmd_Argc() > 2 ? za::clamp(static_cast<float>(Q_atof(Cmd_Argv(2))), 32.f, 1000.f) : 350.f;
    const float height = Cmd_Argc() > 3 ? za::clamp(static_cast<float>(Q_atof(Cmd_Argv(3))), 4.f, 400.f) : 48.f;
    const float ahead  = Cmd_Argc() > 4 ? za::clamp(static_cast<float>(Q_atof(Cmd_Argv(4))), -400.f, 1000.f) : 140.f;
    for (dlight_t& d : cl_dlights)
    {
        if (d.key <= TEST_LIGHT_KEY && d.key > TEST_LIGHT_KEY - TEST_LIGHT_MAX)
        {
            d.die    = 0.f;
            d.radius = 0.f;
        }
    }
    if (count == 0 || !cl.worldmodel)
    {
        Con_Printf("vr_grass_shadow_testlights: removed\n");
        return;
    }
    vec3_t fwd, right, up;
    AngleVectors(vec3_t{0.f, cl.viewangles[YAW], 0.f}, fwd, right, up);
    for (int i = 0; i < count; ++i)
    {
        const float     across = (static_cast<float>(i) - static_cast<float>(count - 1) * 0.5f) * 96.f;
        const glm::vec3 at{r_refdef.vieworg[0] + fwd[0] * ahead + right[0] * across,
                           r_refdef.vieworg[1] + fwd[1] * ahead + right[1] * across,
                           r_refdef.vieworg[2]};
        // (the floor under it: the first surface down from the eyes' height)
        float             floorZ = at.z - 56.f;
        const msurface_t* s      = physsound::surfaceOnSegment(cl.worldmodel, at, at - glm::vec3{0.f, 0.f, 512.f});
        if (s && s->plane && za::fabs(s->plane->normal[2]) > 0.1f)
        {
            const mplane_t& pl = *s->plane;
            floorZ             = (pl.dist - pl.normal[0] * at.x - pl.normal[1] * at.y) / pl.normal[2];
        }
        dlight_t* dl  = CL_AllocDlight(TEST_LIGHT_KEY - i);
        dl->origin[0] = at.x;
        dl->origin[1] = at.y;
        dl->origin[2] = floorZ + height;
        dl->radius    = radius;
        dl->die       = static_cast<float>(cl.time + 100000.0);
        dl->decay     = 0.f;
        dl->minlight  = 0.f;
        dl->color[0]  = 3.f; // (an explosion's warm colour, a little softer)
        dl->color[1]  = 1.6f;
        dl->color[2]  = 0.5f;
    }
    Con_Printf("vr_grass_shadow_testlights: %d of radius %.0f, %.0f over the floor\n",
               count,
               static_cast<double>(radius),
               static_cast<double>(height));
}

// vr_grass_lightstyle <style> [pattern] (grassshade, Debug): prints a light style's pattern, or sets it on the client
// till the server sends it again (a map's switch, a load): "a" dark, "m" normal, "z" double,
// "mmamammmmammamamaaamammma" a flicker. To see the grass and the floor under it follow it.
void lightstyle_f()
{
    if (Cmd_Argc() < 2)
    {
        Con_Printf("vr_grass_lightstyle <style 0-%d> [pattern a-z]\n", MAX_LIGHTSTYLES - 1);
        return;
    }
    const int style = Q_atoi(Cmd_Argv(1));
    if (style < 0 || style >= MAX_LIGHTSTYLES)
    {
        Con_Printf("vr_grass_lightstyle: style %d out of 0-%d\n", style, MAX_LIGHTSTYLES - 1);
        return;
    }
    if (Cmd_Argc() > 2)
    {
        CL_SetLightstyle(style, Cmd_Argv(2));
    }
    Con_Printf("vr_grass_lightstyle %d \"%s\" (level now %.2f)\n",
               style,
               cl_lightstyle[style].map,
               static_cast<double>(r_lightbuffer.lightstyles[style]));
}

// vr_grass_stream_test [map] [speed] (grassstream): you run straight across the map's grass (default vrstart, 640 u/s,
// a step a frame); each frame the grass within Grass Distance must be there, the streaming's time kept small, the
// chunks kept bounded; at the end every kept chunk the same as grown in the whole map, the buffers the kept chunks'.
constexpr const char* STREAM_TEST = "vr_grass_stream_test";
// (the most a frame may spend streaming: a hitch past this; the budget is STREAM_BUDGET_MS and a chunk)
constexpr double STREAM_TEST_MOST_MS = 6.0;

enum class StreamStep : za::U8
{
    Off,
    Load,
    Run,
    Settle,
};

struct StreamTest
{
    StreamStep     step{StreamStep::Off};
    testkit::Tally tally;
    za::String     map;
    float          speed{640.f};
    int            frames{0};
    int            settled{0};
    glm::vec3      from{0.f};
    glm::vec2      dir{0.f};
    float          length{0.f};
    float          walked{0.f};
    bool           started{false};
    int            missingFrames{0}; // frames a chunk within Grass Distance (less a margin) was not kept
    int            mostMissing{0};
    double         lastT{0.0};
    double         mostFrameMs{0.0}; // (wall clock between frames: a fast-mode run's, not a real frame's)
    za::String     savedGrass;
};

// seat-shared: a test run of the shared grass.
StreamTest streamTest;

void streamCheck(const bool ok, const char* what)
{
    streamTest.tally.check(ok, STREAM_TEST, what);
    if (ok)
    {
        Con_Printf("%s: PASS %s\n", STREAM_TEST, what);
    }
}

void streamFinish()
{
    Cvar_SetQuick(&vr_grass, streamTest.savedGrass.cStr());
    streamTest.tally.verdict(STREAM_TEST);
    streamTest.step = StreamStep::Off;
}

// The chunks with grass faces within `reach` of `p` not kept now.
[[nodiscard]] int missingChunks(const glm::vec3& p, const float reach)
{
    int            n = 0;
    const ChunkKey a = chunkOf(p.x - reach, p.y - reach);
    const ChunkKey b = chunkOf(p.x + reach, p.y + reach);
    for (za::I32 cy = a.cy; cy <= b.cy; ++cy)
    {
        for (za::I32 cx = a.cx; cx <= b.cx; ++cx)
        {
            const ChunkKey k{cx, cy};
            n += (chunkDistance(k, p) <= reach && grassIndex.chunkFaces.find(k) != grassIndex.chunkFaces.end() &&
                  grassIndex.live.find(k) == grassIndex.live.end())
                     ? 1
                     : 0;
        }
    }
    return n;
}

// The run's line: through the middle of the land grass's bounds along their longer side, end to end.
void streamStartRun()
{
    StreamTest& t = streamTest;
    glm::vec2   lo{1e30f}, hi{-1e30f};
    for (const GrassFace& f : grassIndex.faces)
    {
        if (f.kind == SurfaceKind::LandGrass)
        {
            lo = glm::min(lo, f.lo);
            hi = glm::max(hi, f.hi);
        }
    }
    ensureWhole(); // (the whole map's chunks' hashes; the land sample's height for the run)
    if (lo.x > hi.x || !state.hasLandSample)
    {
        streamCheck(false, va("%s: land grass to run across", t.map.cStr()));
        streamFinish();
        return;
    }
    {
        // jobpool2: every chunk of the map grown in pieces on the job pool, each the same as grown whole
        za::U32 differ = 0, pieced = 0;
        for (const ChunkKey& key : grassIndex.keys)
        {
            growChunksInPieces(state.builtModel, &key, 1, growScratch.ahead, growScratch.aheadMs);
            const za::Vector<BuiltBlade>& list = growScratch.ahead[0];
            const auto                    it   = grassIndex.wholeHash.find(key);
            const bool ok = list.empty() ? it == grassIndex.wholeHash.end()
                                         : (it != grassIndex.wholeHash.end() && it->second == bladesHash(list));
            differ += ok ? 0u : 1u;
            pieced += list.empty() ? 0u : 1u;
        }
        streamCheck(differ == 0 && pieced > 0,
                    va("%s: every chunk grown in pieces on the job pool as grown whole (%u with grass, %u differ, %u "
                       "pieces in the last)",
                       t.map.cStr(),
                       pieced,
                       differ,
                       static_cast<unsigned>(pieceScratch.pieces.size())));
    }
    const glm::vec2 mid = (lo + hi) * 0.5f;
    const bool      inX = hi.x - lo.x >= hi.y - lo.y;
    t.dir               = inX ? glm::vec2{1.f, 0.f} : glm::vec2{0.f, 1.f};
    t.length            = inX ? hi.x - lo.x : hi.y - lo.y;
    t.from              = glm::vec3{inX ? lo.x : mid.x, inX ? mid.y : lo.y, state.sampleLandPos.z + 48.f};
    t.walked            = 0.f;
    t.step              = StreamStep::Run;
    t.frames            = 0;
    t.lastT             = Sys_DoubleTime();
    Cbuf_AddText(va("setpos %.1f %.1f %.1f\n", t.from.x, t.from.y, t.from.z));
    // (the run's own numbers: the first frame there grows the chunks round it at once, a teleport)
    state.stream.mostMs      = 0.0;
    state.stream.mostChunkMs = 0.0;
    state.stream.mostBlades  = 0;
    state.stream.mostChunks  = 0;
    state.stream.grown       = 0;
    state.stream.freed       = 0;
    Con_Printf("%s: running %.0f u across %s from %.0f %.0f %.0f at %.0f u/s\n",
               STREAM_TEST,
               t.length,
               t.map.cStr(),
               t.from.x,
               t.from.y,
               t.from.z,
               t.speed);
}

void streamTestFrame()
{
    StreamTest& t = streamTest;
    if (t.step == StreamStep::Off)
    {
        return;
    }
    if (++t.frames > 20000)
    {
        streamCheck(false, va("step %d timed out", static_cast<int>(t.step)));
        streamFinish();
        return;
    }
    const bool inGame = cls.state == ca_connected && cls.signon == SIGNONS && cl.worldmodel;
    switch (t.step)
    {
        case StreamStep::Load:
        {
            const bool built = inGame && !q_strcasecmp(cl.mapname, t.map.cStr()) && state.builtModel == cl.worldmodel &&
                               state.builtWorldGen == worldGeneration() && state.streamFrame == host_framecount;
            t.settled        = built ? t.settled + 1 : 0;
            if (t.settled >= TEST_SETTLE_FRAMES)
            {
                streamStartRun();
            }
            break;
        }
        case StreamStep::Run:
        {
            const double now = Sys_DoubleTime();
            if (!t.started)
            {
                // (the teleport to the start: there, and every chunk round it grown, before the run and its checks)
                const glm::vec2 d{r_refdef.vieworg[0] - t.from.x, r_refdef.vieworg[1] - t.from.y};
                t.started = glm::dot(d, d) < 16.f * 16.f && state.stream.waiting == 0 &&
                            state.streamFrame == host_framecount;
                t.lastT   = now;
                if (t.started)
                {
                    state.stream.mostMs      = 0.0;
                    state.stream.mostChunkMs = 0.0;
                }
                break;
            }
            {
                t.mostFrameMs = za::max(t.mostFrameMs, (now - t.lastT) * 1000.0);
                // (the view a frame behind the step: what the grass streamed round)
                const glm::vec3 view{r_refdef.vieworg[0], r_refdef.vieworg[1], r_refdef.vieworg[2]};
                const float     reach   = drawDistance() - 64.f;
                const int       missing = missingChunks(view, reach);
                t.missingFrames += missing > 0 ? 1 : 0;
                t.mostMissing = za::max(t.mostMissing, missing);
            }
            t.lastT = now;
            t.walked += t.speed / 72.f; // (a step a frame: fast mode's frames are 1/72 s)
            const glm::vec2 at = glm::vec2{t.from} + t.dir * za::min(t.walked, t.length);
            Cbuf_AddText(va("setpos %.1f %.1f %.1f\n", at.x, at.y, t.from.z));
            if (t.walked >= t.length)
            {
                t.step    = StreamStep::Settle;
                t.settled = 0;
            }
            break;
        }
        case StreamStep::Settle:
        {
            t.settled = state.stream.waiting == 0 ? t.settled + 1 : 0;
            if (t.settled < 2)
            {
                break;
            }
            const StreamStats& s       = state.stream;
            const float        maxDist = drawDistance();
            const float        span    = (maxDist + STREAM_MARGIN + CHUNK_SIZE) / CHUNK_SIZE;
            const int          bound   = static_cast<int>((2.f * span + 2.f) * (2.f * span + 2.f));
            streamCheck(t.missingFrames == 0,
                        va("the grass within Grass Distance was there every frame of the run (%d frames short, at "
                           "most %d chunks)",
                           t.missingFrames,
                           t.mostMissing));
            streamCheck(s.grown > 0 && s.freed > 0,
                        va("chunks grown ahead and freed behind (%u grown, %u freed)", s.grown, s.freed));
            streamCheck(s.mostChunks <= bound,
                        va("the chunks kept bounded (most %d, bound %d; most %u blades, %.2f MB)",
                           s.mostChunks,
                           bound,
                           s.mostBlades,
                           static_cast<double>(s.mostBlades) * sizeof(GrassInstance) / (1024.0 * 1024.0)));
            streamCheck(s.mostMs < STREAM_TEST_MOST_MS,
                        va("no hitch: the most a frame spent streaming %.3f ms (limit %.1f; the budget %.1f, the "
                           "slowest chunk %.3f ms; the most between frames %.1f ms)",
                           s.mostMs,
                           STREAM_TEST_MOST_MS,
                           STREAM_BUDGET_MS,
                           s.mostChunkMs,
                           t.mostFrameMs));
            int same = 0, differ = 0, buffers = 0;
            for (const GrassChunk& c : state.chunks)
            {
                const ChunkKey key{c.cx, c.cy};
                const auto     it   = grassIndex.wholeHash.find(key);
                const auto     kept = chunkBlades.find(key);
                const bool     ok   = c.count == 0 ? it == grassIndex.wholeHash.end()
                                                   : (it != grassIndex.wholeHash.end() && kept != chunkBlades.end() &&
                                                      it->second == bladesHash(kept->second.all));
                (ok ? same : differ)++;
                buffers += c.vbo.id ? 1 : 0;
            }
            streamCheck(differ == 0 && same > 0,
                        va("each kept chunk grown alone is the whole map's (%d the same, %d differ)", same, differ));
            streamCheck(state.liveBuffers == buffers,
                        va("a buffer for each kept chunk with blades, no more (%d buffers, %d chunks)",
                           state.liveBuffers,
                           buffers));
            Con_Printf("%s: %s whole map %u blades in %zu chunks, hash %016llx\n",
                       STREAM_TEST,
                       t.map.cStr(),
                       state.totalInstances,
                       static_cast<size_t>(grassIndex.wholeHash.size()),
                       static_cast<unsigned long long>(state.wholeHashAll));
            streamFinish();
            break;
        }
        case StreamStep::Off:
            break;
    }
}

constexpr const char* FAR_TEST = "vr_grass_far_test";

// vr_grass_far_test (grassfar): on the map you are on, the grass kept round you (grown whole), without a picture: no
// blade that stands is left out of its chunk's draw, near grass is whole, far grass covers its ground nearly as the
// near does, and on a walk of 600 units the grass past 600 units neither jumps nor any blade of it pops in.
void farTest(const SeatCtx& ctx, testkit::Tally& tally)
{
    const auto check = [&](const bool ok, const char* what)
    {
        Con_Printf("%s: %s: %s\n", FAR_TEST, ok ? "PASS" : "FAIL", what);
        tally.check(ok);
    };
    const glm::vec3 from = ctx.eye();
    const float     yaw  = ctx.client().viewangles[YAW] * (3.14159265f / 180.f);
    const glm::vec3 dir{za::cos(yaw), za::sin(yaw), 0.f};

    // The blades of each kept chunk past its drawn ones, at the distances its nearest point can be.
    za::U32 blades = 0, lost = 0, sent = 0;
    for (const GrassChunk& c : state.chunks)
    {
        const auto kept = chunkBlades.find(ChunkKey{c.cx, c.cy});
        if (kept == chunkBlades.end() || kept->second.goneCount != 0)
        {
            continue;
        }
        const auto& all     = kept->second.all;
        const float nearest = glm::distance(glm::clamp(from, c.mins, c.maxs), from);
        const auto  drawn   = nearest > drawDistance() ? 0u : standing(c, nearest);
        blades += static_cast<za::U32>(all.size());
        sent += drawn;
        for (za::SizeT i = drawn; i < all.size(); ++i)
        {
            lost += thinning::size(all[i], glm::distance(glm::vec3{all[i].posHeight}, from)) > 0.001f ? 1u : 0u;
        }
    }
    check(blades > 0 && lost == 0,
          va("every standing blade is drawn (%u of %u sent, %u standing ones left out)", sent, blades, lost));

    // The share of the blades' own area standing by distance (each blade's height x width, its size and widening).
    const auto cover = [&](const float dist)
    {
        double area = 0.0, whole = 0.0;
        for (const GrassChunk& c : state.chunks)
        {
            if (const auto kept = chunkBlades.find(ChunkKey{c.cx, c.cy}); kept != chunkBlades.end())
            {
                for (const GrassInstance& b : kept->second.all)
                {
                    const float full = b.posHeight.w * za::fabs(b.lightWidth.a);
                    const float at   = thinning::size(b, dist);
                    whole += full;
                    area += full * at * (0.5f + 0.5f * at) * thinning::wide(dist);
                }
            }
        }
        return whole > 0.0 ? static_cast<float>(area / whole) : 0.f;
    };
    const float at200 = cover(200.f), at600 = cover(600.f), at1000 = cover(1000.f), at1600 = cover(1600.f);
    check(at200 > 0.999f, va("near grass is whole (%.3f of it 200 units off)", at200));
    check(at600 > 0.75f && at1000 > 0.45f && at1600 > 0.2f,
          va("far grass covers its ground (%.2f of the near's 600 units off, %.2f at 1000, %.2f at 1600)", at600, at1000, at1600));

    // The walk: each step (an eighth of a second at a run) the grass past 600 units, as big as it looks.
    constexpr float STEP = 8.f;
    double          last = -1.0, mostJump = 0.0;
    float           mostBlade = 0.f;
    for (float gone = 0.f; gone <= 600.f; gone += STEP)
    {
        const glm::vec3 eye = from + dir * gone;
        double          sum = 0.0;
        for (const GrassChunk& c : state.chunks)
        {
            const auto kept = chunkBlades.find(ChunkKey{c.cx, c.cy});
            if (kept == chunkBlades.end())
            {
                continue;
            }
            for (const GrassInstance& b : kept->second.all)
            {
                const glm::vec3 root{b.posHeight};
                const float     dist = glm::distance(root, eye);
                if (dist < 600.f)
                {
                    continue;
                }
                const float size = thinning::size(b, dist);
                mostBlade = za::max(mostBlade, za::fabs(size - thinning::size(b, glm::distance(root, eye + dir * STEP))));
                sum += b.posHeight.w * za::fabs(b.lightWidth.a) * size * (0.5f + 0.5f * size) * thinning::wide(dist) /
                       (dist * dist);
            }
        }
        if (last > 0.0)
        {
            mostJump = za::max(mostJump, za::fabs(sum - last) / last);
        }
        last = sum;
    }
    check(mostJump < 0.03,
          va("a walk of 600 units, a step of %.0f: the far grass changes by at most %.2f%% a step", STEP, mostJump * 100.0));
    check(mostBlade < 0.2f, va("... and no blade of it by more than %.2f of its size", mostBlade));
}

void farTest_f()
{
    testkit::Tally tally;
    seat::forEachLocalSeat([&](const SeatCtx& ctx) { farTest(ctx, tally); });
    tally.verdict(FAR_TEST);
}

void streamTest_f()
{
    if (streamTest.step != StreamStep::Off)
    {
        Con_Printf("%s: already running\n", STREAM_TEST);
        return;
    }
    streamTest            = StreamTest{};
    streamTest.map        = za::String{Cmd_Argc() > 1 ? Cmd_Argv(1) : "vrstart"};
    streamTest.speed      = Cmd_Argc() > 2 ? za::clamp(static_cast<float>(Q_atof(Cmd_Argv(2))), 40.f, 4000.f) : 640.f;
    streamTest.savedGrass = za::String{vr_grass.string};
    Cvar_SetQuick(&vr_grass, "1");
    streamTest.step = StreamStep::Load;
    Cbuf_AddText(va("map %s\n", Cmd_Quote(streamTest.map.cStr())));
}

} // namespace

// Read complete draws only. The queries remain in flight over several frames and never stall the eye.
static void finishProbes()
{
    int pending = 0;
    for (int i = 0; i < state.pendingProbes; ++i)
    {
        const GrassProbe& p = state.probes[i];
        uint64_t          stats[4]{}, samples[4]{};
        if (!qvk_query_done(p.samples, samples) || !qvk_query_done(p.stats, stats))
        {
            state.probes[pending++] = p;
            continue;
        }
        state.probeSamples += samples[0];
        ++state.probeDraws;
        state.visibleDraws += samples[0] != 0 ? 1 : 0;
        if (state.probePrint)
        {
            Con_Printf(
                "vr_grass_probe: %d eyes at (%.0f %.0f %.0f): %d chunks (%d far, %d out of view), %u blades: "
                "%llu vertex runs, %llu triangles, %llu fragments, %llu samples\n",
                p.eyes,
                p.eye.x,
                p.eye.y,
                p.eye.z,
                p.chunks,
                p.farChunks,
                p.outChunks,
                p.blades,
                static_cast<unsigned long long>(stats[0]),
                static_cast<unsigned long long>(stats[1]),
                static_cast<unsigned long long>(stats[2]),
                static_cast<unsigned long long>(samples[0]));
        }
    }
    state.pendingProbes = pending;
}

void testFrame()
{
    finishProbes();
    marksTestFrame();
    streamTestFrame();
    styleTestFrame();
    shadowBenchFrame();
    burnmap::testFrame();
    cut::testFrame();
    slidetest::frame();
    if (grassTest.kind == TestKind::None)
    {
        return;
    }
    const bool inGame = cls.state == ca_connected && cls.signon == SIGNONS && cl.worldmodel && cl.viewentity > 0 &&
                        cl.viewentity < cl.num_entities;
    if (++grassTest.frames > TEST_GIVE_UP)
    {
        if (grassTest.kind == TestKind::Test)
        {
            testCheck(false,
                      va("step %d of map %d timed out", static_cast<int>(grassTest.phase), static_cast<int>(grassTest.mapIdx)));
        }
        testFinish();
        return;
    }
    switch (grassTest.phase)
    {
        case TestPhase::LoadMap:
        {
            const bool onMap  = inGame && !q_strcasecmp(cl.mapname, grassTest.maps[grassTest.mapIdx].cStr()) &&
                                state.builtWorldGen == worldGeneration();
            grassTest.settled = onMap ? grassTest.settled + 1 : 0;
            if (grassTest.settled >= TEST_SETTLE_FRAMES)
            {
                testMapReady();
            }
            break;
        }
        case TestPhase::Placed:
        {
            // (the player's entity read only in game: cl.viewentity checked first; gemrev low)
            const entity_t* pe = inGame ? &cl_entities[cl.viewentity] : nullptr;
            const glm::vec2 d  = pe ? glm::vec2{pe->origin[0] - grassTest.target.x, pe->origin[1] - grassTest.target.y}
                                    : glm::vec2{1e9f};
            grassTest.settled  = (pe && glm::dot(d, d) < 48.f * 48.f) ? grassTest.settled + 1 : 0;
            if (grassTest.settled == TEST_SETTLE_FRAMES)
            {
                // There: the next draws counted on the GPU (the blades' samples kept in the eye image).
                probeStart(TEST_PROBE_DRAWS);
            }
            if (grassTest.settled > TEST_SETTLE_FRAMES && state.probeFrames == 0 && !state.pendingProbes)
            {
                testPlaced();
            }
            break;
        }
        case TestPhase::Blast:
            if (grassTest.frames >= 2) // (the next drawn frame's uniform block holds the blast)
            {
                testBlast();
            }
            break;
        case TestPhase::Walk:
            if (grassTest.settled == 0 && state.impulseCount == 0)
            {
                startTrace(160.f, 12.f, false);
                grassTest.settled = 1;
            }
            if (grassTrace.done)
            {
                testWalked();
            }
            break;
        case TestPhase::Crate:
            testCrate();
            break;
        case TestPhase::Lift:
            if (grassLift.done)
            {
                testLifted();
            }
            break;
        case TestPhase::WalkAway:
            if (grassWalkaway.done)
            {
                testWalkedAway();
            }
            break;
        case TestPhase::Pile:
            if (grassPile.done)
            {
                testPiled();
            }
            break;
        case TestPhase::TurnOff:
            if (++grassTest.settled >= 2)
            {
                testCheck(state.liveBuffers == 0 && state.chunks.empty() && state.totalInstances == 0,
                          va("vr_grass 0: nothing kept (%d buffers, %u blades)", state.liveBuffers, state.totalInstances));
                Cvar_SetValueQuick(&vr_grass, grassTest.savedGrass != 0.f ? grassTest.savedGrass : 1.f);
                grassTest.phase   = TestPhase::TurnOn;
                grassTest.frames  = 0;
                grassTest.settled = 0;
            }
            break;
        case TestPhase::TurnOn:
            if (state.builtModel == cl.worldmodel && ++grassTest.settled >= 2)
            {
                testCheck(state.totalInstances == grassTest.firstGrassCount,
                          va("vr_grass 1: the same grass again (%u blades, %d buffers)",
                             state.totalInstances,
                             state.liveBuffers));
#ifndef QVR_RELEASE
                // The Grass tunables are live: smaller tufts rebuild the grass at once.
                grassTest.buildsBefore = state.builds;
                grassTest.savedClump   = vr_grass_clump.value;
                grassTest.clumpChanged = tunableChanged(tunableIndex("vr_grass_clump"));
                tunableSet(tunableIndex("vr_grass_clump"), "3");
                grassTest.phase   = TestPhase::Shape;
                grassTest.frames  = 0;
                grassTest.settled = 0;
#else
                testFinish();
#endif
            }
            break;
#ifndef QVR_RELEASE
        case TestPhase::Shape:
            if (state.builds > grassTest.buildsBefore && ++grassTest.settled >= 2)
            {
                const float per = state.landTufts
                                      ? static_cast<float>(state.landBlades) / static_cast<float>(state.landTufts)
                                      : 0.f;
                testCheck(state.totalInstances < grassTest.firstGrassCount && per < 4.5f,
                          va("vr_grass_clump 3: rebuilt live with smaller tufts (%u blades of %u, %.1f a tuft)",
                             state.totalInstances,
                             grassTest.firstGrassCount,
                             per));
                grassTest.buildsBefore = state.builds;
                if (grassTest.clumpChanged)
                {
                    tunableSet(tunableIndex("vr_grass_clump"), va("%g", static_cast<double>(grassTest.savedClump)));
                }
                else
                {
                    tunableReset(tunableIndex("vr_grass_clump"));
                }
                grassTest.phase   = TestPhase::ShapeBack;
                grassTest.frames  = 0;
                grassTest.settled = 0;
            }
            break;
        case TestPhase::ShapeBack:
            if (state.builds > grassTest.buildsBefore && ++grassTest.settled >= 2)
            {
                testCheck(state.totalInstances == grassTest.firstGrassCount,
                          va("vr_grass_clump back: the same grass again (%u blades)", state.totalInstances));
                testFinish();
            }
            break;
#else
        case TestPhase::Shape:
        case TestPhase::ShapeBack:
            break;
#endif
        case TestPhase::Done:
            break;
    }
}

namespace
{
// vr_grass_goto [land|water]: you stand on this map's first grass blade (or kelp), to look at it (Debug menu).
// vr_grass_probe [draws]: the next draws (default 4) counted on the GPU and printed (vertex shader runs, triangles,
// fragment shader runs, samples kept): blades that reach the image keep samples.
void probe_f()
{
    probeStart(Cmd_Argc() > 1 ? Q_atoi(Cmd_Argv(1)) : 4);
    state.probePrint = true;
}

// vr_grass_blast_ring [radius]: a rocket's blast ring (vr_grass_interact) on the floor 96 ahead of you, to see it
// flatten the grass (Debug menu).
void blast_f()
{
    if (cl.viewentity <= 0 || cl.viewentity >= cl.num_entities)
    {
        return;
    }
    const entity_t& pe     = cl_entities[cl.viewentity];
    const float     yaw    = r_refdef.viewangles[YAW] * (3.14159265f / 180.f); // (the eyes' view)
    const float     radius = Cmd_Argc() > 1 ? static_cast<float>(Q_atof(Cmd_Argv(1))) : 180.f;
    const glm::vec3 at{pe.origin[0] + za::cos(yaw) * 96.f, pe.origin[1] + za::sin(yaw) * 96.f, pe.origin[2] - 24.f};
    addImpulse(at, radius, 1.8f);
    Con_Printf("vr_grass_blast_ring: a ring of %.0f at (%.0f %.0f %.0f)\n", radius, at.x, at.y, at.z);
}

// vr_grass_walk [speed]: an unseen walker crosses the grass 80 ahead of you, left to right (160 units at 160 u/s by
// default): its bend and the wake springing back behind it, seen from aside (Debug menu).
void walk_f()
{
    if (cl.viewentity <= 0 || cl.viewentity >= cl.num_entities)
    {
        return;
    }
    const entity_t& pe = cl_entities[cl.viewentity];
    const float yaw = r_refdef.viewangles[YAW] * (3.14159265f / 180.f); // (the eyes' view: VR looks round with the head)
    const float     speed = Cmd_Argc() > 1 ? za::clamp(static_cast<float>(Q_atof(Cmd_Argv(1))), 10.f, 1000.f) : 160.f;
    const glm::vec2 fwd{za::cos(yaw), za::sin(yaw)};
    const glm::vec2 right{fwd.y, -fwd.x};
    const glm::vec2 start = glm::vec2{pe.origin[0], pe.origin[1]} + fwd * 80.f - right * 80.f;
    state.walkerPos       = glm::vec3{start, pe.origin[2] - 20.f};
    state.walkerVel       = glm::vec3{right * speed, 0.f};
    state.walkerLeft      = 160.f / speed;
    Con_Printf("vr_grass_walk: a walker crosses 80 ahead at %.0f u/s\n", speed);
}

// vr_grass_trace [speed] [offset]: vr_grass_walk's walker, and the bend of a blade `offset` (default 12) beside its
// path halfway printed every frame, then the most it moved in a frame and its most jolt (Debug menu).
void trace_f()
{
    if (cl.viewentity <= 0 || cl.viewentity >= cl.num_entities)
    {
        return;
    }
    const float speed  = Cmd_Argc() > 1 ? static_cast<float>(Q_atof(Cmd_Argv(1))) : 160.f;
    const float offset = Cmd_Argc() > 2 ? static_cast<float>(Q_atof(Cmd_Argv(2))) : 12.f;
    startTrace(speed, offset, true);
}

// vr_grass_lift <jump | crate | remove>: a blade crushed under you (jump: you jump on the spot) or under a crate
// dropped 64 ahead (crate: tossed straight up; remove: removed, as a gib or a ragdoll), its angle printed every frame
// from the lift till it stands, then how fast it rose (the bend map's texel springs back on its own). (Debug menu.)
void lift_f()
{
    if (cl.viewentity <= 0 || cl.viewentity >= cl.num_entities || Cmd_Argc() < 2)
    {
        Con_Printf("usage: vr_grass_lift <jump | crate | remove>\n");
        return;
    }
    const char*    what = Cmd_Argv(1);
    const LiftKind kind = !q_strcasecmp(what, "jump")     ? LiftKind::Jump
                          : !q_strcasecmp(what, "crate")  ? LiftKind::Crate
                          : !q_strcasecmp(what, "remove") ? LiftKind::Remove
                                                          : LiftKind::None;
    if (kind == LiftKind::None)
    {
        Con_Printf("usage: vr_grass_lift <jump | crate | remove>\n");
        return;
    }
    startLift(kind, true);
}

// vr_grass_walkaway [speed]: see startWalkaway (Debug menu).
void walkaway_f()
{
    if (cl.viewentity <= 0 || cl.viewentity >= cl.num_entities)
    {
        return;
    }
    const float speed = Cmd_Argc() > 1 ? static_cast<float>(Q_atof(Cmd_Argv(1))) : 320.f;
    startWalkaway(speed > 0.f ? speed : 320.f, true); // (grassv2: no "old" any more: the bend map has no slots)
}

void goto_f()
{
    ensureWhole(); // (the samples: the whole map grown on the CPU once a build)
    const bool water = Cmd_Argc() > 1 && !q_strcasecmp(Cmd_Argv(1), "water");
    if (Cmd_Argc() > 1 && !q_strcasecmp(Cmd_Argv(1), "grout"))
    {
        if (!state.hasGroutSample)
        {
            Con_Printf("vr_grass_goto: no grout weeds on this map (Grout Weeds on, a map with tiled floors)\n");
            return;
        }
        const glm::vec3& g = state.sampleGroutPos;
        Cbuf_InsertText(va("setpos %.1f %.1f %.1f\n", g.x, g.y, g.z + 25.f));
        return;
    }
    if (!(water ? state.hasWaterSample : state.hasLandSample))
    {
        Con_Printf("vr_grass_goto: no %s on this map (vr_grass 1, a map with grassy floors)\n", water ? "kelp" : "grass");
        return;
    }
    const glm::vec3& p = water ? state.sampleWaterPos : state.sampleLandPos;
    // (inserted: run now, before the rest of a script; added, it ran after the script's end and never moved the view)
    Cbuf_InsertText(va("setpos %.1f %.1f %.1f\n", p.x, p.y, p.z + 25.f));
}
void carveCheck_f()
{
    int chunks = 0, blades = 0, gone = 0, differ = 0;
    carveCheck(chunks, blades, gone, differ);
    Con_Printf(
        "vr_grass_carve_check: %d chunks, %d blades, %d left out (their floor carved away), %d differ from a "
        "plain check of every blade; %d refreshes of every cell met kept chunks, %llu blades shown again\n",
        chunks,
        blades,
        gone,
        differ,
        carveAllKept,
        static_cast<unsigned long long>(carvedBack));
}

} // namespace

void init()
{
    if (state.commandsRegistered)
    {
        return;
    }
    state.commandsRegistered = true;
    Cmd_AddCommand("vr_grass_info", info_f);
    Cmd_AddCommand("vr_grass_bend_info", bendInfo_f); // the bend map against you, its texel under your feet
    Cmd_AddCommand("vr_grass_carve_check", carveCheck_f);
    Cmd_AddCommand("vr_grass_grout_mask", groutMask_f); // vr_grass_grout_mask [texture]: the grout masks as text rows
    Cmd_AddCommand("vr_grass_goto", goto_f);            // vr_grass_goto [land|water]
    Cmd_AddCommand("vr_grass_test", test_f);            // vr_grass_test [grassy map] [map without grass]
    Cmd_AddCommand("vr_grass_scan", test_f);        // vr_grass_scan <map...>: each map's matched textures and blades
    Cmd_AddCommand("vr_grass_blast_ring", blast_f); // [radius]: a blast 96 ahead (vr_grass_blast is the strength tunable)
    Cmd_AddCommand("vr_grass_walk", walk_f);        // vr_grass_walk [speed]: a walker crossing the grass ahead of you
    Cmd_AddCommand("vr_grass_probe", probe_f);      // vr_grass_probe [draws]: the next draws' GPU counters printed
    Cmd_AddCommand("vr_grass_trace", trace_f);      // vr_grass_trace [speed] [offset]: a blade's bend each frame
    Cmd_AddCommand("vr_grass_walkaway", walkaway_f);   // vr_grass_walkaway [speed]: a crate's crush walked away from
    Cmd_AddCommand("vr_grass_lift", lift_f);           // vr_grass_lift <jump | crate | remove> [off]: a crush lifted
    Cmd_AddCommand("vr_grass_bendwatch", bendWatch_f); // vr_grass_bendwatch [frames] [radius]: still bodies' blades
#ifndef __ANDROID__
    // Read back on request only. Each view's UBO is also the one used by its shadow pass.
    Cmd_AddCommand("vr_grass_burn_verify",
                   []
    {
        seat::forEachLocalSeat([](const SeatCtx& ctx)
        {
            const int i = ctx.index();
            if (!burnmap::texture(ctx))
            {
                Con_Printf("vr_grass_burn_verify: seat %d has no burn texture\n", i + 1);
                return;
            }
            const glm::vec4& u         = state.views.get(ctx).ubo.burn0;
            const glm::vec4  window    = burnmap::uniform0(ctx);
            int              compared  = 0;
            const int        different = burnmap::textureDiffers(compared, ctx);
            Con_Printf("vr_grass_burn_verify: seat %d window %.0f %.0f, %d populated tiles, %d differ, UBO %s\n",
                       i + 1,
                       window.z,
                       window.w,
                       compared,
                       different,
                       u.z == window.z && u.w == window.w ? "matches" : "MISMATCH");
        });
    });
#endif
    Cmd_AddCommand("vr_grass_bend_verify", [] {         // vr_grass_bend_verify [frames]: the bands against one pass
        const int frames = Cmd_Argc() > 1 ? Q_atoi(Cmd_Argv(1)) : 300;
        Con_Printf("vr_grass_bend_verify: the next %d frames' bend map splats checked\n", za::max(frames, 1));
        bendmap::verify(frames);
    });
    Cmd_AddCommand("vr_grass_mark", mark_f); // vr_grass_mark <texture> <auto|grass|grout|never> [band b] ...
    Cmd_AddCommand("vr_grass_marks_reload", marksReload_f); // quakevr/grass_textures.txt read again
    Cmd_AddCommand("vr_grass_marks_test", marksTest_f);     // vr_grass_marks_test [verify]
    Cmd_AddCommand("vr_grass_far_test", farTest_f);         // on this map, where you stand (grassfar)
    Cmd_AddCommand("vr_grass_stream_test", streamTest_f);   // vr_grass_stream_test [map] [speed]
    Cmd_AddCommand("vr_grass_style_test", styleTest_f);     // vr_grass_style_test [map] (grassshade)
    Cmd_AddCommand("vr_grass_lightstyle", lightstyle_f);    // vr_grass_lightstyle <style> [pattern] (grassshade)
    Cmd_AddCommand("vr_grass_shadow_bench", shadowBench_f); // vr_grass_shadow_bench [frames] [mode] (grassshade)
    Cmd_AddCommand("vr_grass_shadow_testlights", shadowTestLights_f); // [count] [radius] [height] [ahead] (grassshade2)
    burnmap::init();
    burnmap::setChunkTest(&hasGrassChunk); // (burns kept only where grass grows)
    cut::init();
    slidetest::init();
}

void prepare()
{
    init();
    reloadMarks(); // (a map's start: quakevr/grass_textures.txt read again, edited by hand or from another game)
    if (vr_grass.value == 0.f)
    {
        releaseGpuBuffers();
        releaseWorldIndex();
        state.builtModel    = nullptr;
        state.builtWorldGen = -1;
        state.builtDensity  = -1.f;
        return;
    }
    buildForWorld(cl.worldmodel);
}

void shutdown()
{
    releaseGpuBuffers();
    releaseWorldIndex();
    state.pendingProbes = 0;
    shadowBench         = ShadowBench{};
    shadowPass          = ShadowPass{};
    state.probeFrames   = 0;
    state.builtModel    = nullptr;
    state.builtWorldGen = -1;
    state.builtDensity  = -1.f;
    state.impulseCount  = 0;
    bendmap::release();
    burnmap::release();
}

namespace
{
// The client's state cleared (a new map, a disconnect): the blasts and the wake trail belong to the old one.
void clientReset(const SeatCtx& ctx)
{
    state.views.get(ctx) = {};
    bendmap::clear(ctx);
}
void worldReset()
{
    grasshands::resetRemote();
    state.impulseCount   = 0;
    state.shotFrame      = -1;
    state.uboFrame       = -1;
    state.lastUpdateTime = 0.0;
    state.walkerLeft     = 0.f;
}
mem::Reset worldResetHook{"grass", mem::ResetEvent::ClientWorld, mem::ResetPhase::State, &worldReset}; // seat-shared: registration
// seat-shared: a registration, not state.
mem::Reset clientStateReset{"grass", mem::ResetEvent::ClientState, mem::ResetPhase::State, &clientReset};
} // namespace

namespace
{
static constexpr float BURNT_SOUND_DROP = 0.6f; // a fully burnt cell's grass: 40% of its sound

// Whether the turf under `p` (its floor at `floorZ`) is what `p` stands over (grassshade2): the first world surface
// straight down from `p` (or from just over the floor) to just under it must be a grass texture's. A metal floor laid
// over a turf face (vrfiringrange: its grass terrain runs on under the walkways, a few units lower), the edge of the
// floor beside the turf (the 4 units of slack) or a ledge between are not grass: nothing grows there to hear.
[[nodiscard]] bool turfUncovered(const glm::vec3& p, const float floorZ)
{
    const glm::vec3   from{p.x, p.y, za::max(p.z, floorZ) + 1.f};
    const glm::vec3   to{p.x, p.y, floorZ - 1.f};
    const msurface_t* hit = physsound::surfaceOnSegment(cl.worldmodel, from, to);
    if (!hit)
    {
        return false; // (past the face's edge, over a drop)
    }
    const texture_t* tx = surf::texture(cl.worldmodel, hit);
    if (!tx)
    {
        return false;
    }
    return isTurfTexture(tx);
}

// densityAt's body; `cover` false: without turfUncovered (the sweep's count of what it silences).
[[nodiscard]] float densityUnder(const glm::vec3& p, const float above, const bool cover)
{
    if (vr_grass.value == 0.f || !cl.worldmodel || grassIndex.faces.empty())
    {
        return 0.f;
    }
    const auto it = grassIndex.chunkFaces.find(chunkOf(p.x, p.y));
    if (it == grassIndex.chunkFaces.end())
    {
        return 0.f;
    }
    float most = 0.f;
    for (const za::U32 fi : it->second)
    {
        const GrassFace& f = grassIndex.faces[fi];
        if (f.n.z <= 0.f || p.x < f.lo.x - 4.f || p.x > f.hi.x + 4.f || p.y < f.lo.y - 4.f || p.y > f.hi.y + 4.f ||
            f.kindIdx < 0 || static_cast<za::SizeT>(f.kindIdx) >= state.kinds.size())
        {
            continue;
        }
        const glm::vec3 floor{p.x, p.y, (glm::dot(f.n, f.poly[0]) - f.n.x * p.x - f.n.y * p.y) / f.n.z};
        const float     up = p.z - floor.z;
        if (up < -6.f || up > above || !insidePoly(f.poly, f.n, floor, 4.f))
        {
            continue;
        }
        // (turf only: a tiled floor's few grout weeds are not grass to walk through)
        if (f.kind == SurfaceKind::LandGrass && (!cover || turfUncovered(p, floor.z)))
        {
            const TextureKind& tk   = state.kinds[static_cast<za::SizeT>(f.kindIdx)];
            const float        band = kindBand(tk);
            most = za::max(most, tk.mark.density * f.keep * za::clamp(band - tk.mark.low, 0.15f, 1.f));
        }
    }
    if (most > 0.f)
    {
        // (under water: kelp, not grass; the water's own sounds)
        vec3_t    at{p.x, p.y, p.z + 2.f};
        const int contents = Mod_PointInLeaf(at, cl.worldmodel)->contents;
        if (contents == CONTENTS_WATER || contents == CONTENTS_SLIME || contents == CONTENTS_LAVA)
        {
            return 0.f;
        }
        // (burnt grass is pressed down and short: quieter, still a crunch: grassshade2)
        most *= 1.f - BURNT_SOUND_DROP * za::clamp(burnmap::read(p), 0.f, 1.f);
    }
    return za::clamp(most, 0.f, 4.f);
}
} // namespace

float densityAt(const glm::vec3& p, const float above, const bool cover)
{
    return densityUnder(p, above, cover);
}

BareFloorSweep sweepBareFloors(const float above)
{
    BareFloorSweep  out{};
    const qmodel_t* model = cl.worldmodel;
    if (!model || grassIndex.faces.empty() || model->type != mod_brush)
    {
        return out;
    }
    constexpr float       step = 16.f;
    za::Vector<glm::vec3> poly;
    const int             firstSurf = za::max(model->firstmodelsurface, 0);
    const int             lastSurf  = za::min(firstSurf + model->nummodelsurfaces, model->numsurfaces);
    for (int i = firstSurf; i < lastSurf; ++i)
    {
        const msurface_t* surf = &model->surfaces[i];
        const texture_t*  tx   = surf::texture(model, surf);
        if ((surf->flags & (SURF_DRAWSKY | SURF_DRAWTURB)) || !tx || !surf->plane || tx->type == TEXTYPE_SKY ||
            TEXTYPE_ISLIQUID(tx->type))
        {
            continue;
        }
        const glm::vec3 n = surf::outwardNormal(surf);
        const int       k = textureKindIndex(tx);
        if (n.z < MIN_FLOOR_NORMAL_Z || k < 0)
        {
            continue;
        }
        const bool turf = state.kinds[static_cast<za::SizeT>(k)].kind == SurfaceKind::LandGrass;
        surf::polygon(model, surf, poly);
        if (poly.size() < 3)
        {
            continue;
        }
        glm::vec2 lo{1e30f}, hi{-1e30f};
        for (const glm::vec3& v : poly)
        {
            lo = glm::min(lo, glm::vec2{v});
            hi = glm::max(hi, glm::vec2{v});
        }
        const float d = glm::dot(n, poly[0]);
        for (float x = za::floor(lo.x / step) * step + step * 0.5f; x < hi.x; x += step)
        {
            for (float y = za::floor(lo.y / step) * step + step * 0.5f; y < hi.y; y += step)
            {
                const glm::vec3 pt{x, y, (d - n.x * x - n.y * y) / n.z};
                // (8 units in: the floor's own middle, not its edge by the turf)
                if (!insidePoly(poly, n, pt, -8.f))
                {
                    continue;
                }
                const glm::vec3 feet = pt + glm::vec3{0.f, 0.f, 1.f};
                if (turf)
                {
                    ++out.turfChecked;
                    if (densityUnder(feet, above, false) > 0.f && densityUnder(feet, above, true) <= 0.f)
                    {
                        ++out.turfSilenced;
                        bool water = false;
                        out.turfGrownSilenced += rootLeaf(model, pt, n, water); // (blades grow there: shown)
                    }
                    continue;
                }
                ++out.checked;
                if (densityUnder(feet, above, false) > 0.f)
                {
                    ++out.overTurf;
                }
                if (densityUnder(feet, above, true) > 0.f && out.grassy++ == 0)
                {
                    out.firstAt = pt;
                    q_strlcpy(out.firstTex, tx->name, sizeof(out.firstTex));
                }
            }
        }
    }
    return out;
}

bool turfBelow(const glm::vec3& p, const float above, float& floorZ, bool* sparse)
{
    if (vr_grass.value == 0.f || !cl.worldmodel || grassIndex.faces.empty())
    {
        return false;
    }
    const auto it = grassIndex.chunkFaces.find(chunkOf(p.x, p.y));
    if (it == grassIndex.chunkFaces.end())
    {
        return false;
    }
    bool found = false;
    for (const za::U32 fi : it->second)
    {
        const GrassFace& f = grassIndex.faces[fi];
        if (f.n.z <= 0.f || p.x < f.lo.x - 4.f || p.x > f.hi.x + 4.f || p.y < f.lo.y - 4.f || p.y > f.hi.y + 4.f)
        {
            continue;
        }
        const glm::vec3 floor{p.x, p.y, (glm::dot(f.n, f.poly[0]) - f.n.x * p.x - f.n.y * p.y) / f.n.z};
        const float     up = p.z - floor.z;
        if (up < -6.f || up > above || (found && floor.z <= floorZ) || !insidePoly(f.poly, f.n, floor, 4.f))
        {
            continue;
        }
        if (sparse)
        {
            const auto& tk = state.kinds[static_cast<za::SizeT>(f.kindIdx)];
            // Kelp-only textures also appear on dry floors. Require an actual grown root there.
            *sparse = f.kind == SurfaceKind::UnderwaterOnly || f.kind == SurfaceKind::Grout ||
                      (f.kind == SurfaceKind::LandGrass && (kindBand(tk) < 1.f || tk.mark.low > 0.f));
        }
        floorZ = floor.z;
        found  = true;
    }
    return found;
}

bool cutBlade(const glm::vec3& p, float floorZ, float height, glm::vec4& blade)
{
    const int       gx     = static_cast<int>(za::floor(p.x / burnmap::CELL));
    const int       gy     = static_cast<int>(za::floor(p.y / burnmap::CELL));
    const auto      bucket = cutBucket(gx, gy);
    constexpr float reach  = burnmap::CELL * 0.5f;
    // Include neighbouring chunks for roots offset from their tuft centres.
    const auto  lo    = chunkOf(p.x - 2.f * reach, p.y - 2.f * reach);
    const auto  hi    = chunkOf(p.x + 2.f * reach, p.y + 2.f * reach);
    const float scale = za::clamp(vr_grass_height.value, 0.4f, 2.f);
    float       best  = height;
    for (int y = lo.cy; y <= hi.cy; ++y)
        for (int x = lo.cx; x <= hi.cx; ++x)
        {
            const auto it = chunkBlades.find(ChunkKey{x, y});
            if (it == chunkBlades.end() || it->second.roots.empty())
                continue;
            const auto& c = it->second;
            for (auto i = c.roots[bucket].next; i; i = c.roots[i].next)
            {
                const auto id = c.roots[i].index;
                if (!c.gone.empty() && c.gone[id])
                    continue;
                const auto& b = c.all[id];
                const auto& r = b.posHeight;
                if (r.w * scale <= best || za::floor(r.x / burnmap::CELL) != gx || za::floor(r.y / burnmap::CELL) != gy)
                    continue;
                const glm::vec3 n{b.normYaw};
                const auto      root = glm::vec3{r} + n * 0.35f;
                const glm::vec3 d    = root - glm::vec3{p.x, p.y, floorZ};
                if (za::fabs(glm::dot(n, d)) > 0.5f || d.x * d.x + d.y * d.y > reach * reach)
                    continue;
                // Match grass.vert: a scorch in the same XY cell never shortens submerged blades.
                const float burn = b.lightWidth.a < 0.f ? 0.f : burnmap::read(root);
                const float h    = r.w * scale * (1.f - burn * (1.f - burnmap::uniform1().x));
                if (h > best)
                {
                    blade = glm::vec4{root, h};
                    best  = h;
                }
            }
        }
    return best > height;
}

bool cutReachesTurf(const glm::vec3& p, const float floorZ)
{
    // Match growth's cover test. A sweep can dip through a thin walkway, so test the root
    // even for samples at or below ground level.
    const glm::vec3 root{p.x, p.y, floorZ + COVER_START};
    const glm::vec3 tip{p.x, p.y, za::max(p.z, root.z + 0.5f)};
    const qmodel_t* model = state.builtModel;
    return model && !coverLineHits(model, model->hulls[0].firstclipnode, root, tip);
}

bool groutCutPair(glm::vec3& bare, glm::vec3& weed)
{
    // Test only. Inspect the render instances directly, independently of the cut lookup.
    for (const auto& [key, chunk] : chunkBlades)
    {
        const auto faces = grassIndex.chunkFaces.find(key);
        if (faces == grassIndex.chunkFaces.end() || chunk.all.empty())
            continue;
        const auto r = rectOf(key);
        for (auto index : faces->second)
        {
            const auto& face = grassIndex.faces[index];
            if (face.kind != SurfaceKind::Grout || face.n.z < 0.99999f)
                continue;
            const float z     = face.poly[0].z;
            bool        found = false;
            for (const auto& b : chunk.all)
            {
                const glm::vec3 root{b.posHeight};
                if (b.lightWidth.a > 0.f && b.posHeight.w > 9.f && za::fabs(root.z + 0.35f - z) < 0.01f &&
                    insidePoly(face.poly, face.n, root, 0.f))
                {
                    weed  = {root.x, root.y, z + 4.f};
                    found = true;
                    break;
                }
            }
            if (!found)
                continue;
            for (float x = r.x0 + 20.f; x < r.x1 - 16.f; x += 8.f)
                for (float y = r.y0 + 20.f; y < r.y1 - 16.f; y += 8.f)
                {
                    bare = {x, y, z + 4.f};
                    if (!insidePoly(face.poly, face.n, bare, 0.f) || !cutReachesTurf(bare, z))
                        continue;
                    bool empty = true;
                    for (const auto& b : chunk.all)
                        if (za::fabs(b.posHeight.x - x) < 12.f && za::fabs(b.posHeight.y - y) < 12.f)
                        {
                            empty = false;
                            break;
                        }
                    if (empty)
                        return true;
                }
        }
    }
    return false;
}

bool chunkLive(const glm::vec3& p)
{
    return grassIndex.live.find(chunkOf(p.x, p.y)) != grassIndex.live.end();
}

void carvedBlades(const glm::vec3& p, float rMin, float rMax, int& all, int& shown)
{
    all   = 0;
    shown = 0;
    for (const auto& [key, cc] : chunkBlades)
    {
        if (!chunkCarved(key))
        {
            continue; // (grassblast: every kept chunk's blades are here; these are the chunks a box meets)
        }
        for (za::SizeT i = 0; i < cc.all.size(); ++i)
        {
            const float d = glm::distance(glm::vec3{cc.all[i].posHeight}, p);
            if (d < rMin || d > rMax)
            {
                continue;
            }
            all++;
            shown += !cc.gone.empty() && cc.gone[i] != 0 ? 0 : 1; // (as its buffer holds them: vr_grass_carve_check)
        }
    }
}

unsigned long long carvedDroppedBlades()
{
    return carvedDropped;
}

unsigned long long carvedBackBlades()
{
    return carvedBack;
}

void carveCheck(int& chunks, int& blades, int& gone, int& differ)
{
    chunks = blades = gone = differ = 0;
    for (const GrassChunk& c : state.chunks)
    {
        const auto it = chunkBlades.find(ChunkKey{c.cx, c.cy});
        if (it == chunkBlades.end())
        {
            differ += static_cast<int>(c.count); // (a kept chunk without its blades)
            continue;
        }
        const ChunkBlades& b    = it->second;
        za::U32            left = 0;
        for (za::SizeT i = 0; i < b.all.size(); ++i)
        {
            const bool plain = carvedecor::supportGone(glm::vec3{b.all[i].posHeight}, -glm::vec3{b.all[i].normYaw});
            const bool kept  = !b.gone.empty() && b.gone[i] != 0;
            left += kept ? 1u : 0u;
            differ += plain != kept ? 1 : 0;
        }
        differ += left != b.goneCount || c.count != b.all.size() - left ? 1 : 0;
        ++chunks;
        blades += static_cast<int>(b.all.size());
        gone += static_cast<int>(left);
    }
}

bool landSpot(glm::vec3& out)
{
    float best = 0.f;
    for (const GrassFace& f : grassIndex.faces)
    {
        const float area = (f.hi.x - f.lo.x) * (f.hi.y - f.lo.y);
        if (f.kind != SurfaceKind::LandGrass || f.n.z < 0.95f || area <= best || f.poly.empty())
        {
            continue;
        }
        glm::vec3 c{0.f};
        for (const glm::vec3& v : f.poly)
        {
            c += v;
        }
        c /= static_cast<float>(f.poly.size());
        if (densityAt(c + glm::vec3{0.f, 0.f, 1.f}, 8.f) > 0.f)
        {
            best = area;
            out  = c;
        }
    }
    return best > 0.f;
}

float bladeLean(const glm::vec3& root)
{
    return bladeAngleAt(root, 16.f);
}

glm::vec3 bendCentre()
{
    const GrassUbo& u = currentUbo();
    return glm::vec3{(glm::vec2{u.map0.z, u.map0.w} + 0.5f) * u.map0.x, 0.f};
}

void bendInfoAt(const char* who, const glm::vec3& at)
{
    bendInfoLines(who, at);
}

void shotImpact(const glm::vec3& pos)
{
    // TraceAttack sends TE_GUNSHOT four units short of the tracer end. Coalesce both and nearby
    // pellets before shaking branches, even with grass disabled. Widely spaced hits still ripple.
    if (state.shotFrame != host_framecount)
    {
        state.shotFrame = host_framecount;
        state.shotCount = 0;
    }
    for (int i = 0; i < state.shotCount; ++i)
    {
        const glm::vec3 delta = pos - state.shotHits[static_cast<za::SizeT>(i)];
        if (glm::dot(delta, delta) < 24.f * 24.f)
            return;
    }
    if (state.shotCount < MAX_IMPULSES)
    {
        state.shotHits[static_cast<za::SizeT>(state.shotCount++)] = pos;
        addImpulse(pos, 36.f, 0.45f);
    }
}

void addImpulse(const glm::vec3& pos, float radius, float strength)
{
    treeboughs::shake(pos, radius, strength); // (the trees' boughs too, with the grass off as well)
    if (vr_grass.value == 0.f || vr_grass_interact.value == 0.f)
    {
        return;
    }
    int slot = state.impulseCount;
    if (slot >= MAX_IMPULSES)
    {
        // Replace oldest impulse
        slot = 0;
        for (int i = 1; i < MAX_IMPULSES; ++i)
        {
            if (state.impulses[static_cast<za::SizeT>(i)].age > state.impulses[static_cast<za::SizeT>(slot)].age)
            {
                slot = i;
            }
        }
    }
    else
    {
        ++state.impulseCount;
    }
    Impulse& imp  = state.impulses[static_cast<za::SizeT>(slot)];
    imp.pos       = pos;
    imp.maxRadius = za::clamp(radius * za::clamp(vr_grass_blast_radius.value, 0.1f, 6.f), 24.f, 800.f);
    imp.strength  = za::clamp(strength, 0.1f, 3.f) * za::clamp(vr_grass_blast.value, 0.f, 6.f);
    imp.speed     = za::max(imp.maxRadius * 2.6f, 220.f);
    imp.ringWidth = za::clamp(imp.maxRadius * 0.20f, 20.f, 72.f);
    imp.age       = 0.f;
    imp.duration  = za::clamp(vr_grass_blast_time.value, 0.1f, 20.f);
}

namespace
{

static_assert(sizeof(GrassInstance) == 72 && offsetof(GrassInstance, lightStyles) == 64); // QVK_V_BLADES

struct ShadowTimer
{
    explicit ShadowTimer(qvk_cmd* cmd) : command{cmd}
    {
        if (!shadowBench.measuring)
        {
            return;
        }
        auto& timers = shadowBench.pending[host_framecount & 3];
        if ((timers.count && timers.frame != host_framecount) || timers.count >= SHADOW_QUERIES)
        {
            return;
        }
        timers.frame                   = host_framecount;
        query                          = qvk_query_begin(cmd, QVK_Q_TIME, "grass shadow");
        timers.queries[timers.count++] = query;
    }
    ~ShadowTimer()
    {
        if (query.id)
        {
            qvk_query_end(command, query);
        }
    }
    ShadowTimer(const ShadowTimer&)            = delete;
    ShadowTimer& operator=(const ShadowTimer&) = delete;
    qvk_cmd*     command;
    qvk_query    query{};
};

// grassshade: contact shading (vr_grass_contact, off at 0): a soft dark disc under each land blade's root multiplied
// over the floor (the discs overlapping: dense grass darker), the chunks the blades were drawn in (grass_contact_*):
// draw's own list of them (gemrev perf 2: not culled again).
void drawContact(qvk_cmd* cmd)
{
    if (vr_grass_contact.value <= 0.f || state.drawnChunkList.empty())
    {
        return;
    }
    QVR_GPU_PROFILE("vr grass contact");
    static constexpr qvk_state contact{.program  = QVK_GRASS_CONTACT,
                                       .vertex   = QVK_V_BLADES,
                                       .blend    = QVK_BLEND_MUL,
                                       .cull     = QVK_CULL_NONE,
                                       .z        = QVK_Z_TEST,
                                       .topology = QVK_TRIANGLE_STRIP};
    qvk_draw_desc              draw{.state = &contact, .count = 4};
    for (const DrawnChunk& ci : state.drawnChunkList)
    {
        const GrassChunk& chunk = state.chunks[ci.chunk];
        draw.vertices[1]        = qvk_all(chunk.vbo);
        draw.instances          = ci.blades;
        qvk_draw(cmd, &draw);
    }
}

} // namespace

// All image writes run before any passes in the frame. Update the moving texture windows once per
// seat, before the first reader (a shadow tile or the eye). Light slots are filled after the atlas.
static void updateBlades(const SeatCtx& ctx)
{
    GrassView& seatView = state.views.get(ctx);
    const bool first    = state.uboFrame != host_framecount;
    if (seatView.uboFrame != host_framecount)
    {
        QVR_PROFILE("grass frame");
        seatView.uboFrame   = host_framecount;
        seatView.shadowPass = -1;
        state.uboFrame      = host_framecount;
        const double before = state.lastUpdateTime;
        updateFrameUbo(ctx, first);
        if (first)
        {
            traceStep(static_cast<float>(state.lastUpdateTime - before));
            liftStep(static_cast<float>(state.lastUpdateTime - before));
            walkawayStep(static_cast<float>(state.lastUpdateTime - before));
            bendWatchStep();
            pileStep();
        }
    }
}

extern "C" bool VR_Grass_Gather(r_view_t* view)
{
    const bool boughs = treeboughs::gather(*view);
    state.block       = {};
    if (vr_grass.value == 0.f || !cl.worldmodel)
    {
        if (!state.chunks.empty() || state.builtModel)
        {
            // Off: nothing kept (its buffer and index freed now, not at the next map).
            releaseGpuBuffers();
            releaseWorldIndex();
            state.builtModel    = nullptr;
            state.builtWorldGen = -1;
        }
        if (bendmap::texture() != 0)
        {
            bendmap::release();
        }
        burnmap::release(); // (its burns kept)
        return boughs;
    }
    const float wantedDensity = za::clamp(vr_grass_density.value, 0.2f, 2.5f);
    if (state.builtModel != cl.worldmodel || state.builtWorldGen != worldGeneration() ||
        za::fabs(state.builtDensity - wantedDensity) > 0.01f || !sameShape(state.builtShape, buildShape()))
    {
        buildForWorld(cl.worldmodel);
    }
    ++state.drawCalls;
    const SeatCtx ctx         = seat::currentCtx(portals::cameraOrigin());
    GrassView&    seatView    = state.views.get(ctx);
    const bool    firstStream = state.streamFrame != host_framecount;
    if (seatView.streamFrame != host_framecount)
    {
        state.streamFrame    = host_framecount;
        seatView.streamFrame = host_framecount;
        QVR_PROFILE("grass stream");
        if (firstStream)
        {
            carveRefresh();
        }
        const bool all = state.streamAll || state.streamAllFrame == host_framecount;
        if (state.streamAll)
        {
            state.streamAll      = false;
            state.streamAllFrame = host_framecount;
        }
        streamChunks(ctx, all);
    }

    if (state.liveBlades == 0)
    {
        state.lastDrawnChunks    = 0;
        state.lastDrawnInstances = 0;
        return boughs;
    }

    const double t0 = Sys_DoubleTime();

    updateBlades(ctx);
    if (seatView.shadowPass < 0)
    {
        fillDlights(currentUbo());
    }
    else if (seatView.shadowPass != lighting::shadowPasses())
    {
        // another seat's shadow pass since (its lights, its tiles)
        const GrassUbo before = currentUbo();
        fillDlights(currentUbo());
        ++state.slotRefills;
        state.slotRefillsChanged += ZA_MEMCMP(&before, &currentUbo(), sizeof(before)) != 0 ? 1 : 0;
    }

    seatView.shadowPass = lighting::shadowPasses();
    state.block         = qvk_upload(&seatView.ubo, sizeof(seatView.ubo));
    state.params        = {.GrassBendMap_ = bendmap::texture(), .GrassBurnMap_ = burnmap::texture(ctx)};
    state.updateMs      = (Sys_DoubleTime() - t0) * 1000.0;
    return true;
}

void draw()
{
    if (!state.block.size)
    {
        return;
    }
    QVR_GPU_PROFILE("vr grass");
    const double    t0 = Sys_DoubleTime();
    const r_view_t* view;
    qvk_cmd* const  cmd   = R_OpenPass(&view);
    qvk_view        own   = view->set;
    own.block[QVK_VB_OWN] = state.block;
    qvk_set_view(cmd, &own);
    const auto&                block = state.params;
    static constexpr qvk_state bladesState{.program  = QVK_GRASS,
                                           .vertex   = QVK_V_BLADES,
                                           .cull     = QVK_CULL_NONE,
                                           .z        = QVK_Z_WRITE,
                                           .topology = QVK_TRIANGLE_STRIP};

    const int       quality       = za::clamp(static_cast<int>(vr_grass_quality.value), 0, 2);
    const int       vertsPerBlade = (quality + MIN_SEGMENTS) * 2 + 1; // 5 (Low), 7 (Medium), 9 (High)
    const glm::vec3 camPos{view->middle[0], view->middle[1], view->middle[2]};
    qvk_draw_desc   draw{.state     = &bladesState,
                         .block     = &block,
                         .blocksize = sizeof(block),
                         .count     = static_cast<uint32_t>(vertsPerBlade)};
    const float     maxDist  = drawDistance();
    const float     maxDist2 = maxDist * maxDist;

    int     drawnChunks    = 0;
    za::U32 drawnInstances = 0;
    int     farChunks      = 0; // (vr_grass_probe: chunks past vr_grass_distance, chunks out of the view)
    int     outChunks      = 0;

    GrassProbe* probe = nullptr;
    if (state.probeFrames > 0 && state.pendingProbes < 16)
    {
        probe = &state.probes[state.pendingProbes++];
        --state.probeFrames;
        probe->stats   = qvk_query_begin(cmd, QVK_Q_STATS, "grass statistics");
        probe->samples = qvk_query_begin(cmd, QVK_Q_SAMPLES, "grass samples");
    }

    state.drawnChunkList.clear();
    for (za::SizeT ci = 0; ci < state.chunks.size(); ++ci)
    {
        const GrassChunk& chunk = state.chunks[ci];
        if (chunk.count == 0)
        {
            continue;
        }
        // Distance cull against chunk AABB
        const glm::vec3 closest = glm::clamp(camPos, chunk.mins, chunk.maxs);
        const glm::vec3 diff    = closest - camPos;
        if (glm::dot(diff, diff) > maxDist2)
        {
            ++farChunks;
            continue;
        }
        // Frustum cull using engine's active view frustum
        vec3_t mins{chunk.mins.x, chunk.mins.y, chunk.mins.z};
        vec3_t maxs{chunk.maxs.x, chunk.maxs.y, chunk.maxs.z};
        if (R_CullBox(mins, maxs))
        {
            ++outChunks;
            continue;
        }

        const za::U32 blades = standing(chunk, glm::length(diff));
        if (blades == 0)
        {
            continue;
        }
        draw.vertices[1] = qvk_all(chunk.vbo);
        draw.instances   = blades;
        qvk_draw(cmd, &draw);
        state.drawnChunkList.pushBack(DrawnChunk{static_cast<za::U32>(ci), blades});
        ++drawnChunks;
        drawnInstances += blades;
    }

    if (probe)
    {
        qvk_query_end(cmd, probe->samples);
        qvk_query_end(cmd, probe->stats);
        probe->eye       = camPos;
        probe->eyes      = view->eyes;
        probe->chunks    = drawnChunks;
        probe->farChunks = farChunks;
        probe->outChunks = outChunks;
        probe->blades    = drawnInstances;
    }

    // grasscut: the clippings falling or lying (vr_grasscut.cpp), drawn as blades (their seed marks them)
    int clipCount = 0;
    if (const cut::Blade* clips = cut::clippings(clipCount); clips && clipCount > 0)
    {
        static_assert(sizeof(cut::Blade) == sizeof(GrassInstance));
        draw.instances   = static_cast<uint32_t>(clipCount);
        draw.vertices[1] = qvk_upload(clips, static_cast<uint32_t>(sizeof(cut::Blade) * draw.instances));
        qvk_draw(cmd, &draw);
    }

    drawContact(cmd);
    qvk_set_view(cmd, &view->set);

    state.lastDrawnChunks    = drawnChunks;
    state.lastDrawnInstances = drawnInstances;
    state.lastDrawMs         = state.updateMs + (Sys_DoubleTime() - t0) * 1000.0;
}

const char* statusLine(const char* texture, const int line)
{
    const TextureKind* k = kindNamed(texture);
    if (line == 0)
    {
        if (!k)
        {
            return "Now: no floor of it this map (nothing grows on it here).";
        }
        const char* kind = k->kind == SurfaceKind::LandGrass        ? "Grass"
                           : k->kind == SurfaceKind::UnderwaterOnly ? "Kelp under water"
                           : k->kind == SurfaceKind::Grout          ? "Grout"
                                                                    : "Nothing";
        if (k->marked)
        {
            return va("Now: %s (its mark)", kind);
        }
        // (the page's line is narrow: the why without its "Auto: " and the kind after its last colon)
        char why[sizeof(k->why)];
        q_strlcpy(why, !q_strncasecmp(k->why, "Auto: ", 6) ? k->why + 6 : k->why, sizeof(why));
        int colons = 0, last = -1;
        for (int i = 0; why[i]; ++i)
        {
            colons += why[i] == ':' ? 1 : 0;
            last = why[i] == ':' ? i : last;
        }
        if (colons > 1)
        {
            why[last] = '\0';
        }
        return va("Now: %s (Auto, %s)", kind, why);
    }
    if (!k || !k->mask.valid)
    {
        return va("%u blades. No mask.", bladesNamed(texture));
    }
    return va("%u blades. Mask (%s): grid %.2f, %.1f%% lines",
              bladesNamed(texture),
              k->mask.relief ? "relief" : "pixels",
              k->mask.score,
              k->mask.share * 100.f);
}

bool ready()
{
    return vr_grass.value != 0.f && cl.worldmodel && state.builtModel == cl.worldmodel && state.liveBlades > 0;
}

void keepBlades(const bool keep)
{
    state.keepCpuCopy = keep;
}

int builds()
{
    return state.builds;
}

int bladeColour(const char* texture, glm::vec3& mean)
{
    glm::dvec3 sum{0.0};
    int        n = 0;
    for (za::SizeT i = 0; i < state.cpuInstances.size() && i < state.cpuSurfaces.size(); ++i)
    {
        const int        s  = state.cpuSurfaces[i];
        const texture_t* tx = s >= 0 && s < cl.worldmodel->numsurfaces
                                  ? surf::texture(cl.worldmodel, &cl.worldmodel->surfaces[s])
                                  : nullptr;
        if (tx && !q_strcasecmp(tx->name, texture))
        {
            sum += glm::dvec3{state.cpuInstances[i].floorSeed};
            ++n;
        }
    }
    mean = n ? glm::vec3{sum / static_cast<double>(n)} : glm::vec3{0.f};
    return n;
}

bool landSample(glm::vec3& out)
{
    ensureWhole(); // (the samples: the whole map grown on the CPU once a build)
    out = state.sampleLandPos;
    return state.hasLandSample;
}

void probeStart(const int draws)
{
    state.pendingProbes = 0;
    state.visibleDraws  = 0;
    state.probeFrames   = za::max(1, draws);
    state.probePrint    = false;
    state.probeSamples  = 0;
    state.probeDraws    = 0;
}

bool probeResult(unsigned long long& samples)
{
    samples = state.probeSamples;
    return state.probeFrames == 0 && !state.pendingProbes && state.probeDraws > 0;
}

int shadowMode()
{
    const int mode = shadowBench.force >= 0 ? shadowBench.force : za::clamp(static_cast<int>(vr_grass_shadows.value), 0, 2);
    const bool ready = vr_grass.value != 0.f && state.liveBlades > 0 && state.builtModel == cl.worldmodel && cl.worldmodel;
    return ready ? mode : 0;
}

bool shadowsOn()
{
    return shadowMode() > 0;
}

int shadowLightCap()
{
    return za::clamp(static_cast<int>(vr_grass_shadow_lights.value), 0, 32);
}

void shadowLightBegin(const glm::vec3& eye)
{
    shadowPass.eye = eye;
    if (shadowPass.frame != host_framecount)
    {
        shadowPass.frame  = host_framecount;
        shadowPass.blades = 0;
        shadowPass.chunks = 0;
        shadowPass.lights = 0;
        shadowPass.tiles  = 0;
    }
    ++shadowPass.lights;
    shadowBench.lights += shadowBench.measuring ? 1.0 : 0.0;
}

namespace
{
// Whether the box lo..hi may be in a shadow tile's view (its view-projection `vp`: w the distance along the axis, the
// tile -w..w across): false when its 8 corners are all past one side, or all behind the light.
[[nodiscard]] bool boxInView(const glm::mat4& vp, const glm::vec3& lo, const glm::vec3& hi)
{
    if (lo.x > hi.x || lo.y > hi.y || lo.z > hi.z)
    {
        return false;
    }
    unsigned all = 0x1fu; // (each bit: every corner so far past that side: x < -w, x > w, y < -w, y > w, w <= 0)
    for (int c = 0; c < 8; ++c)
    {
        const glm::vec4 p   = vp * glm::vec4{(c & 1) ? hi.x : lo.x, (c & 2) ? hi.y : lo.y, (c & 4) ? hi.z : lo.z, 1.f};
        const unsigned  out = (p.x < -p.w ? 1u : 0u) | (p.x > p.w ? 2u : 0u) | (p.y < -p.w ? 4u : 0u) |
                              (p.y > p.w ? 8u : 0u) | (p.w <= 0.f ? 16u : 0u);
        all &= out;
        if (all == 0u)
        {
            return true;
        }
    }
    return all == 0u;
}
} // namespace

unsigned drawShadow(const float* viewProj, const glm::vec3& reach, const glm::vec3& center, const float radius)
{
    if (!shadowsOn())
    {
        return 0;
    }
    QVR_GPU_PROFILE("vr grass shadow");
    const r_view_t* view;
    qvk_cmd* const  cmd = R_OpenPass(&view);
    ShadowTimer     timer(cmd);
    glm::mat4       vp;
    ZA_MEMCPY(&vp[0][0], viewProj, sizeof(vp));
    const float reachR = za::clamp(vr_grass_shadow_radius.value, 0.f, 2048.f);
    const int   step   = static_cast<int>(1.f / za::clamp(vr_grass_shadow_fraction.value, 0.05f, 1.f) + 0.5f);

    // This pass has no eye frame block. The caster shader only needs its wind.
    static constexpr qvk_state shadow{.program  = QVK_GRASS_SHADOW,
                                      .cull     = QVK_CULL_NONE,
                                      .z        = QVK_Z_WRITE,
                                      .topology = QVK_TRIANGLE_STRIP,
                                      .flags    = QVK_NO_COLOR};
    qvk_block_grass_shadow     block{};
    const auto                 setUp = [&]()
    {
        const auto ctx = seat::currentCtx(shadowPass.eye);
        if (shadowPass.uboFrame != qvk_frame_number() || shadowPass.uboSeat != ctx.index() || !shadowPass.ubo.buf.id)
        {
            updateBlades(ctx);
            shadowPass.wind = qvk_upload(nullptr, sizeof(qvk_data_FrameDataUBO));
            auto* frame     = static_cast<qvk_data_FrameDataUBO*>(qvk_ptr(shadowPass.wind));
            VR_WindFrame(frame->Wind);
            shadowPass.ubo      = qvk_upload(&state.views.get(ctx).ubo, sizeof(GrassUbo));
            shadowPass.uboFrame = qvk_frame_number();
            shadowPass.uboSeat  = ctx.index();
        }
        qvk_view own            = view->set;
        own.block[QVK_VB_FRAME] = shadowPass.wind;
        own.block[QVK_VB_OWN]   = shadowPass.ubo;
        qvk_set_view(cmd, &own);
        ZA_MEMCPY(block.GrassShadowViewProj, viewProj, sizeof(vp));
        block.GrassShadowReach[0] = reach.x;
        block.GrassShadowReach[1] = reach.y;
        block.GrassShadowReach[2] = reach.z;
        block.GrassShadowReach[3] = reachR;
        block.GrassBendMap_       = bendmap::texture();
        block.GrassBurnMap_       = burnmap::texture(ctx);
        block.GrassStride         = step;
    };

    const int quality       = za::clamp(static_cast<int>(vr_grass_quality.value), 0, 2);
    const int vertsPerBlade = (quality + MIN_SEGMENTS) * 2 + 1;
    unsigned  blades        = 0;
    int       chunks        = 0;
    for (const GrassChunk& chunk : state.chunks)
    {
        if (chunk.count == 0)
        {
            continue;
        }
        // Its box within the reach round you and the light's sphere
        const glm::vec3 nearYou   = glm::clamp(reach, chunk.mins, chunk.maxs) - reach;
        const glm::vec3 nearLight = glm::clamp(center, chunk.mins, chunk.maxs) - center;
        if (glm::dot(nearYou, nearYou) > reachR * reachR || glm::dot(nearLight, nearLight) > radius * radius)
        {
            continue;
        }
        // (grassshade2) and in the tile's view: its box (cut to the reach's) not wholly past one side of the frustum
        // (a point light's cube face sees a quarter of the chunks round it)
        if (!boxInView(vp, glm::max(chunk.mins, reach - glm::vec3{reachR}), glm::min(chunk.maxs, reach + glm::vec3{reachR})))
        {
            continue;
        }
        const za::U32 count = chunk.count / static_cast<za::U32>(step);
        if (count == 0)
        {
            continue;
        }
        if (chunks == 0)
        {
            setUp();
        }
        const qvk_bind      bladesBuffer{0, qvk_all(chunk.vbo)};
        const qvk_draw_desc draw{.state      = &shadow,
                                 .block      = &block,
                                 .blocksize  = sizeof(block),
                                 .storage    = &bladesBuffer,
                                 .numstorage = 1,
                                 .count      = static_cast<uint32_t>(vertsPerBlade),
                                 .instances  = count};
        qvk_draw(cmd, &draw);
        blades += count;
        ++chunks;
    }
    if (chunks)
    {
        qvk_set_view(cmd, &view->set);
    }
    if (shadowPass.frame != host_framecount) // (a caller without shadowLightBegin)
    {
        shadowPass.frame  = host_framecount;
        shadowPass.blades = 0;
        shadowPass.chunks = 0;
        shadowPass.lights = 0;
        shadowPass.tiles  = 0;
    }
    shadowPass.blades += blades;
    shadowPass.chunks += chunks;
    ++shadowPass.tiles;
    ++shadowPass.passes;
    if (shadowBench.measuring)
    {
        shadowBench.blades += blades;
        shadowBench.tiles += 1.0;
    }
    return blades;
}

// Only the renderer needs colour and lightmap sampling.
namespace surf
{
bool texel(const qmodel_t* model, const msurface_t* s, const glm::vec3& pos, glm::vec3& rgb)
{
    return sampleSurfaceTexel(model, s, pos, rgb);
}
glm::vec3 light(const msurface_t* s, const glm::vec3& pos, za::U16 styles[4])
{
    return sampleSurfaceLightmap(s, pos, styles);
}
} // namespace surf

} // namespace qvr::grass

extern "C" void VR_GrassShotImpact(const vec3_t pos)
{
    qvr::grass::shotImpact({pos[0], pos[1], pos[2]});
}

extern "C" void VR_GrassImpulse(const vec3_t pos, float radius, float strength)
{
    if (!pos)
    {
        return;
    }
    qvr::grass::addImpulse(glm::vec3{pos[0], pos[1], pos[2]}, radius, strength);
}
