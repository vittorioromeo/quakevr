// vr_amb_moss.cpp -- hanging moss and roots (ambmoss): see vr_amb_moss.hpp.

#include "vr_amb_moss.hpp"
#include "vr_carvedecor.hpp"
#include "vr_portals.hpp"
#include "vr_tracy.h"
#include "Zancle/Algorithm/Sort.hpp"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Container/AnkerlUnorderedDense.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/Ceil.hpp"
#include "Zancle/Math/Floor.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Pow.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "Zancle/String/String.hpp"
#include <glm/geometric.hpp>
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include "q_stdinc.h"
#include "q_ctype.h"
#include "client.h"
#include "progs.h"
#include "cmd.h"
#include "common.h"
#include "console.h"
#include "gl_model.h"
#include "glquake.h"
#include "host.h"
#include "keys.h"
#include "zone.h"
#include "render.h"
#include "sys.h"
#include "cvars/vr_cvars_misc_b.hpp"
#include "cvars/vr_cvars_misc_g.hpp"
#include "cvars/vr_cvars_misc_m.hpp"
#include "tunables/vr_tunables_grass.hpp"
#include "tunables/vr_tunables_moss.hpp"
#include "vr_api_render.h"
#include "vr_box3d.hpp"
#include "vr_debris.hpp"
#include "vr_files.hpp"
#include "vr_geom_closest.hpp"
#include "vr_grasshands.hpp"
#include "vr_grassviews.hpp"
#include "vr_players_iter.hpp"
#include "vr_seat_dispatch.hpp"
#include "vr_grasssurf.hpp"
#include "vr_hand.hpp"
#include "vr_hands.hpp"
#include "vr_main.hpp"
#include "vr_mpavatar.hpp"
#include "vr_physsound.hpp"
#include "vr_mem.hpp"
#include "vr_profile.hpp"
#include "vr_savefx.hpp"
#include "vr_testkit.hpp"
#include "vr_weapons.hpp"
#include "vr_hash.hpp"
#include "vr_hotsources.hpp"
#include "vr_burnfx.hpp"
#include "vr_seat.hpp"
#include "vr_jobs.hpp"

namespace qvr::ambmoss
{
namespace
{

constexpr float CHUNK         = 256.f;  // units a chunk across (the grass's)
constexpr float MIN_DOWN      = -0.35f; // a face looking down at least this much (its outward normal's z at most)
constexpr float STREAM_MARGIN = 128.f;  // chunks grown this far past the draw distance (freed a chunk farther)
constexpr float STREAM_NOW    = 384.f;  // chunks this near the view grown at once, whatever the budget (a teleport)
constexpr int   MOSS_PUSHERS  = 24;     // gl_shaders.h MOSS_MAX_PUSHERS
constexpr int   MOSS_DLIGHTS  = 8;      // gl_shaders.h MOSS_MAX_DLIGHTS
constexpr int   MAX_TRIED     = 64;     // burns remembered that reached no strand (a brazier with no moss near)
constexpr int   MAX_BURNS     = 512;    // burns kept for the map (the oldest dropped)
constexpr int   MAX_PIECES    = 48;     // cut pieces falling at once
constexpr float FLAME_TICK    = 0.1f;   // seconds between the flames' burns
constexpr float FLAME_BODY    = 0.6f;   // a flame's reach to its sides, of that over its tip (vr_moss_burn_flame)
seat::PerSeat<burnfx::SeatDraw, seat::Lifetime::Client, seat::Replication::Local> seatDraws{
    "vr_amb_moss draws"}; // seat-shared: an entry a seat (burncost: its view's last draw, vr_burnfx_seats_test)
constexpr float STRAND_FIRE = 0.5f; // a burnt strand in burnt grass cells (vr_burnfx.hpp lit)
constexpr float PIECE_LIE   = 5.f;  // seconds a fallen piece lies before it shrinks away

// The levels (vr_moss 1..3): density, length, draw distance, ribbon segments.
constexpr float LEVEL_DENSITY[3]  = {0.5f, 1.f, 1.6f};
constexpr float LEVEL_LENGTH[3]   = {0.75f, 1.f, 1.25f};
constexpr float LEVEL_DISTANCE[3] = {500.f, 800.f, 1200.f};
constexpr int   LEVEL_SEGMENTS[3] = {3, 4, 5};

// Quake's dark moss green and a root's brown (before the face's light).
constexpr glm::vec3 MOSS_GREEN{0.15f, 0.19f, 0.07f};
constexpr glm::vec3 ROOT_BROWN{0.19f, 0.13f, 0.075f};

// A strand: 72 bytes, moss_vertex_shader's 5 instanced attributes.
struct MossInstance
{
    glm::vec4 rootLen{0.f};    // xyz root, w length
    glm::vec4 lightWidth{0.f}; // rgb baked light, w half width
    glm::vec4 colorSeed{0.f};  // rgb colour, a kind + seed
    // (burnall. z: when the fire's front reaches it, cl.time: ahead of the clock while it waits. w: a hanging strand's:
    // where the flame touched it, 0 its root..1 its tip; a falling piece's: its tilt)
    glm::vec4 state{1.f, 0.f, 0.f, 0.f}; // x share left (cut), y burn, z when it catches, w where / tilt
    za::U16   styles[4]{};
};
constexpr GLuint ATTRIBS = 5;

enum class Kind : za::U8
{
    Auto,
    Moss,
    Roots,
    Both,
    Never,
};
constexpr const char* KIND_NAMES[5] = {"auto", "moss", "roots", "both", "never"};

// A line of quakevr/ambient_moss.txt: a texture name or pattern ('*' any run, '?' one character), its kind and scales.
struct Mark
{
    char  pattern[32]{};
    Kind  kind{Kind::Auto};
    float density{1.f};
    float length{1.f};
};

// A texture's kind as this map resolved it.
struct TextureKind
{
    const texture_t* tex{nullptr};
    bool             grows{false};
    float            rootShare{0.f};
    float            density{1.f};
    float            length{1.f};
    const char*      why{""};
    za::U32          faces{0};
};

struct Face
{
    int                   surf{0};
    int                   kind{-1}; // state.kinds
    glm::vec3             n{0.f};
    float                 dist{0.f};
    float                 wind{1.f}; // (the polygon's winding about n: +1 or -1)
    za::U32               seed{0};
    float                 area{0.f};
    glm::vec2             lo{0.f}, hi{0.f};
    za::Vector<glm::vec3> poly;
    za::Vector<float>     lip; // per edge: 0 not a lip, else its weight (1 open air past it, 0.5 a wall)
};

struct ChunkKey
{
    za::I32 cx{0};
    za::I32 cy{0};
    bool    operator==(const ChunkKey&) const = default;
};
struct ChunkKeyHash
{
    [[nodiscard]] za::U64 operator()(const ChunkKey& k) const
    {
        const za::U64 a = static_cast<za::U64>(static_cast<za::U32>(k.cx));
        const za::U64 b = static_cast<za::U64>(static_cast<za::U32>(k.cy));
        return (a * 0x9E3779B97F4A7C15ull) ^ (b * 0xBF58476D1CE4E5B9ull);
    }
};

struct Chunk
{
    ChunkKey                 key;
    GLuint                   vbo{0};
    glm::vec3                mins{1e9f}, maxs{-1e9f};
    za::Vector<MossInstance> strands; // (the CPU copy: cuts and burns change it)
    za::U64                  hash{0};
};

struct Burn
{
    glm::vec3 pos{0.f};
    float     radius{0.f};
    float     time{0.f};
};

// savefx: a chunk's cut strands kept for the map (by their index in the chunk as grown: put back when it is grown again
// with the same strands, its hash), as its burns are.
struct StrandCut
{
    za::U32 index{0};
    float   left{1.f}; // the share left (MossInstance::state.x)
};
struct KeptCuts
{
    za::U64               hash{0};
    za::Vector<StrandCut> cuts;
};

struct Piece
{
    MossInstance inst;
    glm::vec3    vel{0.f};
    float        spin{0.f};
    float        floorZ{-1e9f};
    float        lying{-1.f}; // seconds since it landed (< 0: falling)
};

struct alignas(16) Ubo
{
    glm::vec4 p0, p1, p2, p3, p4;
    glm::vec4 pusher[MOSS_PUSHERS];
    glm::vec4 pusherB[MOSS_PUSHERS];
    glm::vec4 dlPos[MOSS_DLIGHTS];
    glm::vec4 dlColor[MOSS_DLIGHTS];
    glm::vec4 dlSpot[MOSS_DLIGHTS];
    glm::vec4 styles[MAX_LIGHTSTYLES / 4];
};

// What a build grows (read once a build).
struct Shape
{
    int   level{-1};
    float density{0.f}, length{0.f}, spacing{0.f}, edge{0.f}, inner{0.f}, roots{0.f}, width{0.f}, green{0.f};
    int   chunkMax{0};
    int   marksGen{0};
    bool  operator==(const Shape&) const = default;
};

struct Stats
{
    za::U32 lips{0};
    za::U32 grown{0}, freed{0};
    double  streamMs{0.0}, mostStreamMs{0.0}, updateMs{0.0}, drawMs{0.0};
    za::U32 drawnChunks{0}, drawnStrands{0};
    za::U32 pushers{0};
    za::U32 cuts{0}, burnt{0}, uploads{0};
    za::U32 draws{0}; // (draw calls made, the test's Off check)
};

struct Aim
{
    bool valid{false};
    char name[32]{};
    int  frame{-1};
};

struct MossView
{
    Ubo ubo{};
    int streamFrame{-1};
};

struct State
{
    const qmodel_t*                                                            model{nullptr};
    int                                                                        worldGen{-1};
    char                                                                       mapName[64]{};
    Shape                                                                      shape;
    za::Vector<TextureKind>                                                    kinds;
    za::Vector<Face>                                                           faces;
    ankerl::unordered_dense::map<ChunkKey, za::Vector<za::U32>, ChunkKeyHash>  chunkFaces;
    ankerl::unordered_dense::map<ChunkKey, za::U32, ChunkKeyHash>              live; // state.chunks index
    za::Vector<Chunk>                                                          chunks;
    za::Vector<Mark>                                                           marks;
    bool                                                                       marksLoaded{false};
    int                                                                        marksGen{0};
    za::Vector<Burn>                                                           burns;
    Burn                                                                       tried[MAX_TRIED]{}; // (a ring)
    int                                                                        triedNext{0};
    ankerl::unordered_dense::map<ChunkKey, KeptCuts, ChunkKeyHash>             cutsKept; // savefx
    double                                                                     nextFlame{0.0};
    Piece                                                                      pieces[MAX_PIECES];
    int                                                                        pieceCount{0};
    seat::PerSeat<MossView, seat::Lifetime::Managed, seat::Replication::Local> views;
    int                                                                        streamAllFrame{-1};
    seat::PerSeat<int, seat::Lifetime::Managed, seat::Replication::Local>      cutFrame;
    int                                                                        streamFrame{-1};
    double                                                                     lastTime{0.0};
    za::U32                                                                    liveStrands{0};
    Stats                                                                      stats;
    Aim                                                                        aim;
    bool                                                                       streamAll{false};
    // vr_moss_bench and the test's draw probe
    GLuint gpuQuery{0};
    bool   gpuPending{false};
    double gpuMs{0.0};
    double stallMs{0.0}; // (the bench's wait for the last timer query: left out of its CPU time)
    int    gpuSamples{0};
    GLuint anyQuery{0};
    int    probeFrames{0};
    bool   probeSeen{false};
    // grow scratch
    za::Vector<MossInstance> grow;
    za::Vector<int>          growFace; // (the test: each strand's face)
    // the chunks grown at once on the job pool (stream's growAtOnce): each one's strands
    za::Vector<za::Vector<MossInstance>> ahead;
};

// seat-shared: the moss is the world's (one per client, as the grass).
State state;

// seat-shared: reusable server polygon storage, holding no client data.
Face serverFace;
void resetServerFace()
{
    serverFace = Face{};
}
// seat-shared: registration for the server world
mem::Reset serverFaceReset{"moss probe", mem::ResetEvent::ServerWorld, mem::ResetPhase::State, &resetServerFace};

// ---- small helpers ----------------------------------------------------------------------------------------------

[[nodiscard]] float unit(const za::U32 h)
{
    return static_cast<float>(h & 0xffffffu) * (1.f / 16777216.f);
}

[[nodiscard]] int levelIndex()
{
    return za::clamp(static_cast<int>(vr_moss.value), 1, 3) - 1;
}

[[nodiscard]] float drawDistance()
{
    return LEVEL_DISTANCE[levelIndex()] * za::clamp(vr_moss_distance.value, 0.2f, 4.f);
}

[[nodiscard]] ChunkKey chunkOf(const float x, const float y)
{
    return ChunkKey{static_cast<za::I32>(za::floor(x / CHUNK)), static_cast<za::I32>(za::floor(y / CHUNK))};
}

[[nodiscard]] int contentsAt(const glm::vec3& p, const qmodel_t* world = state.model)
{
    vec3_t         v{p.x, p.y, p.z};
    const mleaf_t* leaf = Mod_PointInLeaf(v, const_cast<qmodel_t*>(world));
    return leaf ? leaf->contents : CONTENTS_SOLID;
}

[[nodiscard]] bool openAir(const glm::vec3& p)
{
    return contentsAt(p) == CONTENTS_EMPTY;
}

[[nodiscard]] bool patternMatch(const char* pat, const char* s)
{
    for (;; ++pat, ++s)
    {
        if (*pat == '*')
        {
            while (*pat == '*')
            {
                ++pat;
            }
            if (!*pat)
            {
                return true;
            }
            for (; *s; ++s)
            {
                if (patternMatch(pat, s))
                {
                    return true;
                }
            }
            return false;
        }
        const char a = static_cast<char>(q_tolower(*pat));
        const char b = static_cast<char>(q_tolower(*s));
        if (!a)
        {
            return !b;
        }
        if (!b || (a != '?' && a != b))
        {
            return false;
        }
    }
}

// ---- the marks file (quakevr/ambient_moss.txt) ------------------------------------------------------------------

constexpr const char* MARKS_FILE = "ambient_moss.txt";
const char*           marksFile  = MARKS_FILE; // seat-shared: the world's (a test's own meanwhile: useMarksFile)

void marksLoad()
{
    state.marks.clear();
    state.marksLoaded = true;
    ++state.marksGen;
    char* data = reinterpret_cast<char*>(COM_LoadMallocFile(marksFile, nullptr));
    if (!data)
    {
        Con_DPrintf("moss: no %s (Auto for every texture)\n", marksFile);
        return;
    }
    int lineNo = 0;
    files::forLines(za::StringView{data},
                    [&](const za::StringView line)
    {
        ++lineNo;
        files::Words words{line};
        za::String   name, kind;
        if (!words.next(name) || name.cStr()[0] == '#' || !words.next(kind))
        {
            return;
        }
        Mark m{};
        q_strlcpy(m.pattern, name.cStr(), sizeof(m.pattern));
        bool known = false;
        for (int k = 0; k < 5; ++k)
        {
            if (!q_strcasecmp(kind.cStr(), KIND_NAMES[k]))
            {
                m.kind = static_cast<Kind>(k);
                known  = true;
            }
        }
        if (!known)
        {
            Con_Warning("%s:%d: %s is not auto, moss, roots, both or never\n", marksFile, lineNo, kind.cStr());
            return;
        }
        za::String key;
        float      value = 0.f;
        while (words.next(key) && words.next(value))
        {
            if (!q_strcasecmp(key.cStr(), "density"))
            {
                m.density = za::clamp(value, 0.f, 10.f);
            }
            else if (!q_strcasecmp(key.cStr(), "length"))
            {
                m.length = za::clamp(value, 0.1f, 5.f);
            }
        }
        state.marks.pushBack(m);
    });
    free(data);
    Con_DPrintf("moss: %d texture marks from %s\n", static_cast<int>(state.marks.size()), marksFile);
}

[[nodiscard]] const Mark* markFor(const char* tex)
{
    if (!state.marksLoaded)
    {
        marksLoad();
    }
    // (an exact name first, then the first pattern that matches, in the file's order)
    for (const Mark& m : state.marks)
    {
        if (!q_strcasecmp(m.pattern, tex))
        {
            return &m;
        }
    }
    for (const Mark& m : state.marks)
    {
        if (patternMatch(m.pattern, tex))
        {
            return &m;
        }
    }
    return nullptr;
}

// What grows under a texture: its mark, else Auto (the debris's material of its name).
[[nodiscard]] TextureKind resolveKind(const texture_t* tx)
{
    TextureKind k{};
    k.tex      = tx;
    Kind  kind = Kind::Auto;
    float dens = 1.f, len = 1.f;
    if (const Mark* m = markFor(tx->name))
    {
        kind  = m->kind;
        dens  = m->density;
        len   = m->length;
        k.why = "its mark";
    }
    if (kind == Kind::Auto)
    {
        switch (debris::materialOf(tx->name))
        {
            case debris::Material::Natural:
                kind = Kind::Roots, k.rootShare = 0.6f, k.why = "Auto: natural";
                break;
            case debris::Material::Fieldstone:
                kind = Kind::Both, k.rootShare = 0.3f, k.why = "Auto: fieldstone";
                break;
            case debris::Material::Masonry:
                kind = Kind::Moss, k.rootShare = 0.12f, k.why = "Auto: masonry";
                break;
            case debris::Material::Brick:
                kind = Kind::Moss, k.rootShare = 0.08f, k.why = "Auto: brick";
                break;
            case debris::Material::Wood:
                kind = Kind::Both, k.rootShare = 0.25f, k.why = "Auto: wood";
                break;
            default:
                kind = Kind::Never, k.why = "Auto: not rock, brick, wood or dirt";
                break;
        }
    }
    else
    {
        k.rootShare = kind == Kind::Moss ? 0.1f : kind == Kind::Roots ? 0.85f : 0.45f;
    }
    k.grows   = kind != Kind::Never && dens > 0.f;
    k.density = dens;
    k.length  = len;
    return k;
}

[[nodiscard]] int kindIndex(const texture_t* tx)
{
    for (za::SizeT i = 0; i < state.kinds.size(); ++i)
    {
        if (state.kinds[i].tex == tx)
        {
            return static_cast<int>(i);
        }
    }
    state.kinds.pushBack(resolveKind(tx));
    return static_cast<int>(state.kinds.size() - 1);
}

// ---- the index: the faces looking down and their lips -----------------------------------------------------------

[[nodiscard]] bool insidePoly(const Face& f, const glm::vec3& p, const float margin)
{
    const za::SizeT n = f.poly.size();
    for (za::SizeT i = 0; i < n; ++i)
    {
        const glm::vec3& a  = f.poly[i];
        const glm::vec3& b  = f.poly[(i + 1) % n];
        const glm::vec3  e  = b - a;
        const glm::vec3  in = glm::cross(f.n, e) * f.wind; // (inward, in the plane)
        const float      l  = glm::length(in);
        if (l < 1e-4f)
        {
            continue;
        }
        if (glm::dot(in / l, p - a) < margin)
        {
            return false;
        }
    }
    return true;
}

[[nodiscard]] Shape currentShape()
{
    Shape s;
    s.level    = levelIndex();
    s.density  = vr_moss_density.value;
    s.length   = vr_moss_length.value;
    s.spacing  = vr_moss_spacing.value;
    s.edge     = vr_moss_edge.value;
    s.inner    = vr_moss_inner.value;
    s.roots    = vr_moss_roots.value;
    s.width    = vr_moss_width.value;
    s.green    = vr_moss_green.value;
    s.chunkMax = static_cast<int>(vr_moss_chunk_max.value);
    s.marksGen = state.marksGen;
    return s;
}

void releaseChunk(Chunk& c)
{
    if (c.vbo)
    {
        GL_DeleteBuffer(c.vbo);
        c.vbo = 0;
    }
}

void releaseAll()
{
    for (Chunk& c : state.chunks)
    {
        releaseChunk(c);
    }
    state.chunks.clear();
    state.live.clear();
    state.liveStrands = 0;
    for (Burn& b : state.tried)
    {
        b = Burn{};
    }
    state.pieceCount = 0;
}

bool seedFace(Face&             f,
              const qmodel_t*   model,
              const msurface_t* s,
              const texture_t*  tx,
              int               i,
              glm::vec3         n,
              za::U32           mapSeed,
              za::U32&          planeKey)
{
    f.poly.clear();
    f.surf = i;
    f.n    = n;
    grass::surf::polygon(model, s, f.poly);
    if (f.poly.size() < 3)
    {
        return false;
    }
    glm::vec3 cr{0.f};
    for (za::SizeT v = 1; v + 1 < f.poly.size(); ++v)
    {
        cr += glm::cross(f.poly[v] - f.poly[0], f.poly[v + 1] - f.poly[0]);
    }
    f.area = 0.5f * glm::length(cr);
    if (f.area < 8.f)
    {
        return false;
    }
    f.wind = glm::dot(cr, n) >= 0.f ? 1.f : -1.f;
    f.dist = glm::dot(n, f.poly[0]);
    f.lo   = glm::vec2{1e30f};
    f.hi   = glm::vec2{-1e30f};
    for (const glm::vec3& p : f.poly)
    {
        f.lo = glm::min(f.lo, glm::vec2{p});
        f.hi = glm::max(f.hi, glm::vec2{p});
    }
    planeKey = static_cast<za::U32>(s->plane - model->planes) * 2u + ((s->flags & SURF_PLANEBACK) ? 1u : 0u);
    f.seed   = hashU32(mapSeed ^ static_cast<za::U32>(debris::hashString(tx->name)) ^ hashU32(planeKey + 0x9e3779b9u) ^
                       hashU32(static_cast<za::U32>(i) * 0x85ebca6bu));
    return true;
}

void indexWorld(const qmodel_t* model)
{
    releaseAll();
    state.faces.clear();
    state.kinds.clear();
    state.chunkFaces.clear();
    state.stats    = Stats{};
    state.model    = model;
    state.worldGen = worldGeneration();
    q_strlcpy(state.mapName, cl.mapname, sizeof(state.mapName));
    state.shape     = currentShape();
    state.streamAll = true;
    const double t0 = Sys_DoubleTime();

    const za::U32 mapSeed = static_cast<za::U32>(debris::hashString(state.mapName));
    // Same-plane faces (a plane and its side): an edge whose far side is inside another of them is not a lip.
    ankerl::unordered_dense::map<za::U32, za::Vector<za::U32>> byPlane;
    const int                                                  firstSurf = za::max(model->firstmodelsurface, 0);
    const int lastSurf = za::min(firstSurf + model->nummodelsurfaces, model->numsurfaces);
    for (int i = firstSurf; i < lastSurf; ++i)
    {
        const msurface_t* s = &model->surfaces[i];
        if (s->flags & (SURF_DRAWSKY | SURF_DRAWTURB | SURF_DRAWTILED | SURF_DRAWBACKGROUND) || !s->plane)
        {
            continue;
        }
        const texture_t* tx = grass::surf::texture(model, s);
        if (!tx || tx->type == TEXTYPE_SKY || TEXTYPE_ISLIQUID(tx->type) || tx->type == TEXTYPE_CUTOUT)
        {
            continue;
        }
        const glm::vec3 n = grass::surf::outwardNormal(s);
        if (n.z > MIN_DOWN)
        {
            continue;
        }
        const int ki = kindIndex(tx);
        if (!state.kinds[static_cast<za::SizeT>(ki)].grows)
        {
            continue;
        }
        Face    f;
        za::U32 planeKey;
        if (!seedFace(f, model, s, tx, i, n, mapSeed, planeKey))
            continue;
        f.kind = ki;
        ++state.kinds[static_cast<za::SizeT>(ki)].faces;
        byPlane[planeKey].pushBack(static_cast<za::U32>(state.faces.size()));
        state.faces.pushBack(static_cast<Face&&>(f));
    }
    // Lips: past the edge's middle (2 units out, just under the face), no other face of its plane; open air there: a
    // ledge's lip (1), else a wall the face meets (0.5)
    for (auto& [planeKey, list] : byPlane)
    {
        for (const za::U32 fi : list)
        {
            Face&           f = state.faces[fi];
            const za::SizeT n = f.poly.size();
            f.lip.resize(n);
            for (za::SizeT e = 0; e < n; ++e)
            {
                const glm::vec3 a   = f.poly[e];
                const glm::vec3 b   = f.poly[(e + 1) % n];
                glm::vec3       out = -glm::cross(f.n, b - a) * f.wind;
                const float     l   = glm::length(out);
                f.lip[e]            = 0.f;
                if (l < 1e-4f || glm::length(b - a) < 2.f)
                {
                    continue;
                }
                out /= l;
                const glm::vec3 past    = (a + b) * 0.5f + out * 2.f;
                bool            covered = false;
                for (const za::U32 gi : list)
                {
                    if (gi != fi && insidePoly(state.faces[gi], past, -0.25f))
                    {
                        covered = true;
                        break;
                    }
                }
                if (covered)
                {
                    continue;
                }
                f.lip[e] = openAir(past + f.n * 1.5f) ? 1.f : 0.5f;
                ++state.stats.lips;
            }
        }
    }
    for (za::SizeT fi = 0; fi < state.faces.size(); ++fi)
    {
        const Face&    f = state.faces[fi];
        const ChunkKey a = chunkOf(f.lo.x, f.lo.y);
        const ChunkKey b = chunkOf(f.hi.x, f.hi.y);
        for (za::I32 cy = a.cy; cy <= b.cy; ++cy)
        {
            for (za::I32 cx = a.cx; cx <= b.cx; ++cx)
            {
                state.chunkFaces[ChunkKey{cx, cy}].pushBack(static_cast<za::U32>(fi));
            }
        }
    }
    Con_DPrintf("moss: %s: %d faces looking down, %u lips, %d chunks (%.1f ms)\n",
                state.mapName,
                static_cast<int>(state.faces.size()),
                state.stats.lips,
                static_cast<int>(state.chunkFaces.size()),
                (Sys_DoubleTime() - t0) * 1000.0);
}

// ---- growing a chunk ---------------------------------------------------------------------------------------------

// The burn a strand gets from burn `b` (0..1): full within 60% of its reach of the strand's line, none past it.
[[nodiscard]] float burnOf(const MossInstance& s, const Burn& b)
{
    const glm::vec3 root{s.rootLen};
    const float     len = s.rootLen.w * s.state.x;
    const float     z   = za::clamp(b.pos.z, root.z - len, root.z);
    const glm::vec3 d   = b.pos - glm::vec3{root.x, root.y, z};
    const float     dl  = glm::length(d);
    if (dl >= b.radius)
    {
        return 0.f;
    }
    return za::clamp((b.radius - dl) / (b.radius * 0.4f), 0.f, 1.f);
}

// The burns on a strand; true if it changed.
bool applyBurn(MossInstance& s, const Burn& b)
{
    const float v = burnOf(s, b);
    if (v <= s.state.y + 0.01f)
    {
        return false;
    }
    if (s.state.y < 0.15f)
    {
        // (one burning or burnt already goes on from there: its fire isn't begun again)
        // burnall: the grass's fire. The front goes from the flame, strand to strand (burnfx::frontWait, uneven by the
        // root's 8-unit cell), and on the strand from where the flame touched it. With the glow at 0: charred at once.
        const glm::vec3 root{s.rootLen};
        const float     len = za::max(s.rootLen.w * s.state.x, 0.01f);
        const float     z   = za::clamp(b.pos.z, root.z - len, root.z);
        const float     d   = glm::length(b.pos - glm::vec3{root.x, root.y, z});
        s.state.z           = burnfx::fireShown()
                                  ? b.time + burnfx::frontWait(d,
                                                               static_cast<int>(za::floor(root.x / 8.f)),
                                                               static_cast<int>(za::floor(root.y / 8.f)))
                                  : -100.f;
        s.state.w           = (root.z - z) / len;
    }
    s.state.y = v;
    return true;
}

struct ServerProbe
{
    qmodel_t*   world;
    const Face& face;
    TextureKind kind;
    Shape       shape;
    glm::vec3   at, source;
    float       radius;
    bool        found{};
};

// A clump at `c` on face `f` (its own hash `h`): strands round it, each checked against what is under it.
void growClump(const Face&               f,
               const int                 fi,
               const glm::vec3&          c,
               za::U32                   h,
               const za::U32             room,
               za::Vector<MossInstance>& out,
               za::Vector<int>*          faces,
               ServerProbe*              probe)
{
    const TextureKind& tk     = probe ? probe->kind : state.kinds[static_cast<za::SizeT>(f.kind)];
    const Shape&       sh     = probe ? probe->shape : state.shape;
    const qmodel_t*    model  = probe ? probe->world : state.model;
    const msurface_t*  s      = &model->surfaces[f.surf];
    auto               empty  = [&](glm::vec3 p) { return contentsAt(p, model) == CONTENTS_EMPTY; };
    const float        roots  = za::clamp(tk.rootShare * za::clamp(sh.roots, 0.f, 10.f), 0.f, 1.f);
    const bool         isRoot = unit(h = hashU32(h + 1u)) < roots;
    const float        lenMul = LEVEL_LENGTH[sh.level] * za::clamp(sh.length, 0.1f, 4.f) * tk.length;
    const int          count  = isRoot ? 1 + static_cast<int>(unit(h = hashU32(h + 2u)) * 2.99f)
                                       : 3 + static_cast<int>(unit(h = hashU32(h + 3u)) * 5.99f);
    // (the clump's spread in the face's plane)
    const glm::vec3 u = glm::normalize(
        glm::cross(f.n, za::fabs(f.n.x) < 0.9f ? glm::vec3{1.f, 0.f, 0.f} : glm::vec3{0.f, 1.f, 0.f}));
    const glm::vec3 v = glm::cross(f.n, u);
    glm::vec3       texRgb{0.35f, 0.3f, 0.25f};
    if (!probe)
        (void)grass::surf::texel(state.model, s, c, texRgb);
    for (int i = 0; i < count && out.size() < room; ++i)
    {
        h                  = hashU32(h + 0x632be5abu + static_cast<za::U32>(i));
        const float spread = isRoot ? 3.f : 2.5f;
        const float ox     = (unit(h) * 2.f - 1.f) * spread;
        const float oy     = (unit(hashU32(h + 7u)) * 2.f - 1.f) * spread;
        glm::vec3   root   = c + u * ox + v * oy;
        // (on the plane, a hair under it)
        root -= f.n * (glm::dot(f.n, root) - f.dist);
        root += f.n * 0.3f;
        if (!insidePoly(f, root, 0.5f) || !empty(root + f.n * 0.7f))
        {
            continue;
        }
        const float r1  = unit(hashU32(h + 11u));
        float       len = (isRoot ? 14.f + 40.f * r1 * za::sqrt(r1) : 5.f + 22.f * r1 * r1) * lenMul;
        // (shortened to what is under it: a floor, a step, water)
        int tries = 0;
        while (tries < 3 && (!empty(root - glm::vec3{0.f, 0.f, len}) || !empty(root - glm::vec3{0.f, 0.f, len * 0.5f})))
        {
            len *= 0.5f;
            ++tries;
        }
        if (tries == 3 || len < 2.f)
        {
            continue;
        }
        if (probe)
        {
            auto nearStrand = [&](glm::vec3 p, float radius)
            {
                glm::vec3 d = p - root;
                d.z -= za::clamp(d.z, -len, 0.f);
                return glm::dot(d, d) <= radius * radius;
            };
            if (nearStrand(probe->at, 6.f) && nearStrand(probe->source, probe->radius))
            {
                probe->found = true;
                return;
            }
            continue;
        }
        MossInstance inst;
        inst.rootLen = glm::vec4{root, len};
        za::U16 styles[4]{};
        // (a face with no lightmap: the light at its root, as dark as its corner: the grass helper's)
        const glm::vec3 light = grass::surf::light(s, root, styles);
        const float     w     = za::clamp(sh.width, 0.1f, 6.f) * (isRoot ? 0.5f : 0.8f + 0.5f * unit(hashU32(h + 13u)));
        inst.lightWidth       = glm::vec4{light, w};
        const float     tone  = 0.8f + 0.4f * unit(hashU32(h + 17u));
        const glm::vec3 col   = isRoot ? glm::mix(texRgb * 0.55f, ROOT_BROWN, 0.6f) * tone
                                       : glm::mix(texRgb * 0.7f, MOSS_GREEN, za::clamp(sh.green, 0.f, 1.f)) * tone;
        const float     seed  = static_cast<float>(hashU32(h + 19u) & 0xffffu) * (1.f / 65536.f);
        inst.colorSeed        = glm::vec4{col, (isRoot ? 1.f : 0.f) + seed * 0.999f};
        for (int k = 0; k < 4; ++k)
        {
            inst.styles[k] = styles[k];
        }
        out.pushBack(inst);
        if (faces)
        {
            faces->pushBack(fi);
        }
    }
}

// How many clumps face f grows across it (away from its lips).
[[nodiscard]] int acrossCount(const Face& f, const float d, const float sp, const float inner)
{
    return static_cast<int>(f.area * inner * d / (sp * sp * 4.f));
}

// A part of face fi's strands in chunk `key` (jobpool2): its lip edges [eFrom, eTo), then its clumps across it
// [jFrom, jTo), appended to `out` until it holds `room`. A strand's place and look come from the face's seeds and its
// edge, step or clump index alone, never from what was grown before it: the face's parts' lists joined in order are
// the face grown whole, and a list cut at `room` is the first `room` of those.
struct FacePart
{
    za::SizeT eFrom{0}, eTo{~za::SizeT{0}};
    int       jFrom{0}, jTo{INT_MAX};
};

void growFacePart(const ChunkKey&           key,
                  const za::U32             fi,
                  const FacePart&           part,
                  const za::U32             room,
                  za::Vector<MossInstance>& out,
                  za::Vector<int>*          faces,
                  ServerProbe*              probe = nullptr)
{
    const Shape& sh = probe ? probe->shape : state.shape;
    const float  x0 = static_cast<float>(key.cx) * CHUNK, y0 = static_cast<float>(key.cy) * CHUNK;
    const float  density = LEVEL_DENSITY[sh.level] * za::clamp(sh.density, 0.f, 6.f);
    const float  band    = za::clamp(sh.edge, 0.f, 256.f);
    auto         inChunk = [&](const glm::vec3& p)
    {
        if (probe)
            return glm::distance(glm::vec2{p}, glm::vec2{probe->at}) < 11.f;
        return p.x >= x0 && p.x < x0 + CHUNK && p.y >= y0 && p.y < y0 + CHUNK;
    };
    const Face&        f      = probe ? probe->face : state.faces[fi];
    const TextureKind& tk     = probe ? probe->kind : state.kinds[static_cast<za::SizeT>(f.kind)];
    const float        d      = density * tk.density;
    const float        sp     = za::clamp(sh.spacing, 2.f, 256.f) / za::max(d, 0.05f);
    const za::SizeT    n      = f.poly.size();
    int                budget = 512;
    for (za::SizeT e = part.eFrom; e < za::min(n, part.eTo) && out.size() < room; ++e)
    {
        if (f.lip[e] <= 0.f)
        {
            continue;
        }
        const glm::vec3 a     = f.poly[e];
        const glm::vec3 b     = f.poly[(e + 1) % n];
        const float     len   = glm::length(b - a);
        const glm::vec3 dir   = (b - a) / len;
        const glm::vec3 in    = glm::normalize(glm::cross(f.n, b - a) * f.wind);
        const int       steps = za::max(1, static_cast<int>(len / sp));
        const za::U32   eSeed = hashU32(f.seed ^ static_cast<za::U32>(e * 0x27d4eb2du));
        for (int k = 0; k < steps && out.size() < room; ++k)
        {
            if (probe && --budget < 0)
                return;
            za::U32 h = hashU32(eSeed + static_cast<za::U32>(k) * 0x165667b1u);
            // (patchy: runs along the lip with none, a smooth chance along it)
            const float along = (static_cast<float>(k) + unit(h)) * (len / static_cast<float>(steps));
            const float patch = 0.5f + 0.5f * za::sin(along * 0.045f + unit(eSeed) * 6.283f) *
                                           za::cos(along * 0.017f + unit(eSeed >> 8) * 6.283f);
            const float keep  = f.lip[e] * za::clamp(patch * 1.6f - 0.3f, 0.f, 1.f);
            if (unit(h = hashU32(h + 1u)) >= keep)
            {
                continue;
            }
            const float     r    = unit(h = hashU32(h + 2u));
            const glm::vec3 root = a + dir * along + in * (1.5f + band * r * r);
            if (!inChunk(root))
            {
                continue;
            }
            growClump(f, static_cast<int>(fi), root, h, room, out, faces, probe);
            if (probe && probe->found)
                return;
        }
    }
    // A few across the face, away from its lips
    const float inner  = za::clamp(sh.inner, 0.f, 2.f);
    const int   across = acrossCount(f, d, sp, inner);
    for (int j = part.jFrom; j < za::min(across, part.jTo) && out.size() < room; ++j)
    {
        za::U32 h = hashU32(f.seed + 0x5bd1e995u + static_cast<za::U32>(j) * 0x9e3779b9u);
        // (a fan triangle by its area, a point in it)
        float     pick = unit(h) * f.area * 2.f;
        za::SizeT t    = 1;
        for (; t + 2 < n; ++t)
        {
            const float ta = glm::length(glm::cross(f.poly[t] - f.poly[0], f.poly[t + 1] - f.poly[0]));
            if (pick < ta)
            {
                break;
            }
            pick -= ta;
        }
        float s1 = unit(hashU32(h + 1u)), s2 = unit(hashU32(h + 2u));
        if (s1 + s2 > 1.f)
        {
            s1 = 1.f - s1;
            s2 = 1.f - s2;
        }
        const glm::vec3 root = f.poly[0] + (f.poly[t] - f.poly[0]) * s1 + (f.poly[t + 1] - f.poly[0]) * s2;
        if (inChunk(root))
        {
            growClump(f, static_cast<int>(fi), root, hashU32(h + 3u), room, out, faces, probe);
            if (probe && probe->found)
                return;
        }
    }
}

// The burns so far on a chunk's new strands.
void burnGrown(za::Vector<MossInstance>& out)
{
    for (MossInstance& s : out)
    {
        for (const Burn& b : state.burns)
        {
            (void)applyBurn(s, b);
        }
        s.state.z = -100.f; // (burnt before it was grown: no glow)
    }
}

[[nodiscard]] za::U32 chunkRoom()
{
    return static_cast<za::U32>(za::clamp(state.shape.chunkMax, 100, 60000));
}

[[nodiscard]] bool growsAny()
{
    return LEVEL_DENSITY[state.shape.level] * za::clamp(state.shape.density, 0.f, 6.f) > 0.f;
}

// A chunk's strands from the faces over it: each clump belongs to the chunk its centre is in (the same strands
// whichever chunks are grown, in whatever order). `faces` (the test's): each strand's face. Reads only the faces, the
// kinds, the burns and the world: chunks are grown on the job pool in parts (growInParts), each into its own list.
void growChunk(const ChunkKey& key, za::Vector<MossInstance>& out, za::Vector<int>* faces = nullptr)
{
    out.clear();
    if (faces)
    {
        faces->clear();
    }
    const auto it = state.chunkFaces.find(key);
    if (it == state.chunkFaces.end() || !growsAny())
    {
        return;
    }
    const za::U32 room = chunkRoom();
    for (const za::U32 fi : it->second)
    {
        growFacePart(key, fi, FacePart{}, room, out, faces);
    }
    burnGrown(out);
}

[[nodiscard]] za::U64 hashStrands(const za::Vector<MossInstance>& list)
{
    za::U64 h = 1469598103934665603ull;
    for (const MossInstance& s : list)
    {
        // (where it grows and how: not its cut or burn)
        const auto* bytes = reinterpret_cast<const unsigned char*>(&s);
        for (za::SizeT i = 0; i < offsetof(MossInstance, state); ++i)
        {
            h = (h ^ bytes[i]) * 1099511628211ull;
        }
    }
    return h;
}

void uploadChunk(Chunk& c)
{
    if (c.strands.empty())
    {
        return;
    }
    if (!c.vbo)
    {
        GL_GenBuffersFunc(1, &c.vbo);
        GL_BindBuffer(GL_ARRAY_BUFFER, c.vbo);
        GL_BufferDataFunc(GL_ARRAY_BUFFER,
                          static_cast<GLsizeiptr>(c.strands.size() * sizeof(MossInstance)),
                          c.strands.data(),
                          GL_DYNAMIC_DRAW);
        GL_ObjectLabelFunc(GL_BUFFER, c.vbo, -1, "vr_moss chunk");
        return;
    }
    GL_BindBuffer(GL_ARRAY_BUFFER, c.vbo);
    GL_BufferSubDataFunc(GL_ARRAY_BUFFER, 0, static_cast<GLsizeiptr>(c.strands.size() * sizeof(MossInstance)), c.strands.data());
    ++state.stats.uploads;
}

// savefx: strand `index` of chunk c cut to `left` (kept for the map: put back when it is grown again).
void keepCut(const Chunk& c, const za::U32 index, const float left)
{
    KeptCuts& k = state.cutsKept[c.key];
    if (k.hash != c.hash)
    {
        k.hash = c.hash; // (grown otherwise since: its old cuts name other strands)
        k.cuts.clear();
    }
    for (StrandCut& s : k.cuts)
    {
        if (s.index == index)
        {
            s.left = left;
            return;
        }
    }
    k.cuts.pushBack(StrandCut{index, left});
}

// geomodphys (vr_carvedecor.hpp): the strands whose ceiling a carve took (the solid 2 units over the root gone) left
// out, as a strand cut at its root (not kept as a cut: a chunk grown again is checked again). Whether any changed.
// seat-shared: the moss geometry's.
cells::Subscriber carveCells{"moss", cells::KindBox | cells::KindBrush, 8.f};
cells::Taken      carveTaken;        // seat-shared: carveRefresh's scratch
za::U32           carvedStrands = 0; // seat-shared: left out since the start
bool              dropCarved(Chunk& c)
{
    if (!carvedecor::boxesMeet(c.mins, c.maxs))
    {
        return false;
    }
    bool any = false;
    for (MossInstance& s : c.strands)
    {
        if (s.state.x > 0.f && carvedecor::supportGone(glm::vec3{s.rootLen}, glm::vec3{0.f, 0.f, 1.f}))
        {
            s.state.x = 0.f;
            any       = true;
            carvedStrands++;
        }
    }
    return any;
}

// The boxes or the brushes changed: the kept chunks a box meets checked again (worldcells: only those the changed
// cells reach; was every chunk under any box).
void carveRefresh()
{
    if (!cells::take(carveCells, carveTaken))
    {
        return;
    }
    int rebuilt = 0;
    for (Chunk& c : state.chunks)
    {
        if (!carveTaken.meets(c.mins, c.maxs))
        {
            continue;
        }
        ++rebuilt;
        if (dropCarved(c))
        {
            uploadChunk(c);
        }
    }
    cells::noteRebuilt(carveCells, rebuilt);
}

// A chunk grown (`strands`) kept: its cuts put back, its bounds, its buffer.
void keepChunk(const ChunkKey& key, const za::Vector<MossInstance>& strands)
{
    Chunk c;
    c.key     = key;
    c.strands = strands; // (a copy: sized to fit)
    c.hash    = hashStrands(c.strands);
    if (const auto kept = state.cutsKept.find(key); kept != state.cutsKept.end() && kept->second.hash == c.hash)
    {
        for (const StrandCut& s : kept->second.cuts)
        {
            if (s.index < c.strands.size())
            {
                c.strands[s.index].state.x = za::min(c.strands[s.index].state.x, s.left);
            }
        }
    }
    for (const MossInstance& s : c.strands)
    {
        const glm::vec3 r{s.rootLen};
        const float     pad = s.rootLen.w * 0.6f + 8.f;
        c.mins              = glm::min(c.mins, r - glm::vec3{pad, pad, s.rootLen.w + 4.f});
        c.maxs              = glm::max(c.maxs, r + glm::vec3{pad, pad, 4.f});
    }
    (void)dropCarved(c); // (geomodphys)
    uploadChunk(c);
    state.live[key] = static_cast<za::U32>(state.chunks.size());
    state.liveStrands += static_cast<za::U32>(c.strands.size());
    state.chunks.pushBack(static_cast<Chunk&&>(c));
    ++state.stats.grown;
}


void freeChunk(const za::SizeT i)
{
    Chunk& c = state.chunks[i];
    releaseChunk(c);
    state.liveStrands -= static_cast<za::U32>(c.strands.size());
    state.live.erase(c.key);
    if (i + 1 != state.chunks.size())
    {
        state.chunks[i]                 = static_cast<Chunk&&>(state.chunks.back());
        state.live[state.chunks[i].key] = static_cast<za::U32>(i);
    }
    state.chunks.popBack();
    ++state.stats.freed;
}

[[nodiscard]] float chunkDistance(const ChunkKey& k, const glm::vec3& p)
{
    const float x0 = static_cast<float>(k.cx) * CHUNK, y0 = static_cast<float>(k.cy) * CHUNK;
    const float dx = za::max(za::max(x0 - p.x, p.x - (x0 + CHUNK)), 0.f);
    const float dy = za::max(za::max(y0 - p.y, p.y - (y0 + CHUNK)), 0.f);
    return za::sqrt(dx * dx + dy * dy);
}

struct Wanted
{
    ChunkKey key;
    float    dist{0.f};
};
// seat-shared: the stream's scratch, kept between frames (one moss per client)
za::Vector<Wanted> wanted;

// jobpool2: chunks grown in parts on the job pool: each face's lip edges one part each, its clumps across it in runs
// of ACROSS_PART (growFacePart); a chunk's parts' lists joined in order and cut at its room, then burnt, are the chunk
// grown whole (growChunk). One big chunk (perf2: 1.6-8 ms) is so spread over the cores too, not only many at once.
constexpr int ACROSS_PART = 32;
// A call whose parts hold fewer lip steps and clumps across than this runs them on the caller (~0.3 ms: a step or a
// clump is a few us; a split costs 20-40 us to start a helper).
constexpr za::U32 SPLIT_STEPS = 64;

struct GrowPart
{
    za::U32  chunk{0}; // (the call's keys' index)
    za::U32  face{0};
    FacePart part;
};

// A call's parts and each one's strands (kept between calls: no allocation a streamed chunk).
struct PartScratch
{
    za::Vector<GrowPart>                 parts;
    za::Vector<za::Vector<MossInstance>> strands;
};
// seat-shared: scratch.
PartScratch partScratch;

jobs::Site partsSite{"moss chunk parts"}; // seat-shared: the call site's counters (vr_jobs_sites)

// Chunks keys[0..count) grown into lists[0..count).
void growInParts(const ChunkKey* keys, const za::SizeT count, za::Vector<za::Vector<MossInstance>>& lists)
{
    za::Vector<GrowPart>& parts = partScratch.parts;
    parts.clear();
    lists.resize(count);
    for (za::SizeT c = 0; c < count; ++c)
    {
        lists[c].clear();
    }
    const Shape& sh    = state.shape;
    za::U32      steps = 0;
    for (za::SizeT c = 0; c < count && growsAny(); ++c)
    {
        const auto it = state.chunkFaces.find(keys[c]);
        if (it == state.chunkFaces.end())
        {
            continue;
        }
        for (const za::U32 fi : it->second)
        {
            const Face&     f  = state.faces[fi];
            const float     d  = LEVEL_DENSITY[sh.level] * za::clamp(sh.density, 0.f, 6.f) *
                                 state.kinds[static_cast<za::SizeT>(f.kind)].density;
            const float     sp = za::clamp(sh.spacing, 2.f, 256.f) / za::max(d, 0.05f);
            const za::SizeT n  = f.poly.size();
            const za::U32   cc = static_cast<za::U32>(c);
            for (za::SizeT e = 0; e < n; ++e)
            {
                if (f.lip[e] > 0.f)
                {
                    parts.pushBack(GrowPart{cc, fi, FacePart{e, e + 1, 0, 0}});
                    steps += static_cast<za::U32>(
                        za::max(1, static_cast<int>(glm::length(f.poly[(e + 1) % n] - f.poly[e]) / sp)));
                }
            }
            const int across = acrossCount(f, d, sp, za::clamp(sh.inner, 0.f, 2.f));
            for (int j = 0; j < across; j += ACROSS_PART)
            {
                parts.pushBack(GrowPart{cc, fi, FacePart{n, n, j, j + ACROSS_PART}});
            }
            steps += static_cast<za::U32>(za::max(across, 0));
        }
    }
    za::Vector<za::Vector<MossInstance>>& made = partScratch.strands;
    if (made.size() < parts.size())
    {
        made.resize(parts.size());
    }
    const za::U32 room = chunkRoom();
    jobs::parallelFor(partsSite,
                      parts.size(),
                      1,
                      [&](const za::SizeT begin, const za::SizeT end)
    {
        for (za::SizeT p = begin; p < end; ++p)
        {
            made[p].clear();
            growFacePart(keys[parts[p].chunk], parts[p].face, parts[p].part, room, made[p], nullptr);
        }
    },
                      parts.size() > 1 && steps >= SPLIT_STEPS);
    for (za::SizeT p = 0; p < parts.size(); ++p)
    {
        za::Vector<MossInstance>& list = lists[parts[p].chunk];
        for (const MossInstance& s : made[p])
        {
            if (list.size() >= room)
            {
                break;
            }
            list.pushBack(s);
        }
    }
    for (za::SizeT c = 0; c < count; ++c)
    {
        burnGrown(lists[c]);
    }
}

// jobpool: the chunks a frame grows at once (stream's first `count` wanted: those within STREAM_NOW at a teleport, or
// all of them) grown on the job pool (in parts: jobpool2), then kept in order on this thread (the buffers: GL). The
// same strands, chunks and order as one at a time (perf2 item 4: 7.7-8.2 ms at fight_ad_tears' jumps on one thread);
// the lists freed after (a teleport's: not every frame).
za::U32 atOnceGrown = 0; // seat-shared: chunks grown so since start-up (vr_moss_test)

// A chunk grown (in parts: jobpool2) and kept.
void makeChunk(const ChunkKey& key)
{
    za::Vector<za::Vector<MossInstance>>& lists = state.ahead;
    growInParts(&key, 1, lists);
    keepChunk(key, lists[0]);
}

void growAtOnce(const za::SizeT count)
{
    za::Vector<ChunkKey> keys;
    keys.reserve(count);
    for (za::SizeT i = 0; i < count; ++i)
    {
        keys.pushBack(wanted[i].key);
    }
    za::Vector<za::Vector<MossInstance>>& lists = state.ahead;
    growInParts(keys.data(), count, lists);
    for (za::SizeT i = 0; i < count; ++i)
    {
        keepChunk(keys[i], lists[i]);
    }
    atOnceGrown += static_cast<za::U32>(count);
    lists.clear();
    partScratch.strands.clear();
}

void stream(const SeatCtx& ctx, const bool all)
{
    const auto&             view  = ctx.eye();
    const double            t0    = Sys_DoubleTime();
    const float             loadR = drawDistance() + STREAM_MARGIN;
    const float             freeR = loadR + CHUNK;
    const grass::OtherViews others{ctx};
    for (za::SizeT i = state.chunks.size(); i-- > 0;)
    {
        if (chunkDistance(state.chunks[i].key, view) > freeR && !others.nearChunk(state.chunks[i].key, freeR, chunkDistance))
        {
            freeChunk(i);
        }
    }
    wanted.clear();
    const ChunkKey a = chunkOf(view.x - loadR, view.y - loadR);
    const ChunkKey b = chunkOf(view.x + loadR, view.y + loadR);
    for (za::I32 cy = a.cy; cy <= b.cy; ++cy)
    {
        for (za::I32 cx = a.cx; cx <= b.cx; ++cx)
        {
            const ChunkKey k{cx, cy};
            const float    d = chunkDistance(k, view);
            if (d <= loadR && state.live.find(k) == state.live.end() && state.chunkFaces.find(k) != state.chunkFaces.end())
            {
                wanted.pushBack(Wanted{k, d});
            }
        }
    }
    za::quickSort(wanted.begin(), wanted.end(), [](const Wanted& p, const Wanted& q) { return p.dist < q.dist; });
    const double budget = za::clamp(vr_moss_budget.value, 0.05f, 20.f);
    // (the chunks grown whatever the budget, nearest first: two or more on the job pool at once)
    za::SizeT atOnce = 0;
    while (atOnce < wanted.size() && (all || wanted[atOnce].dist <= STREAM_NOW))
    {
        ++atOnce;
    }
    int grown = 0;
    if (atOnce > 1)
    {
        growAtOnce(atOnce);
        grown = static_cast<int>(atOnce);
    }
    for (za::SizeT i = static_cast<za::SizeT>(grown); i < wanted.size(); ++i)
    {
        const Wanted& w = wanted[i];
        if (!all && w.dist > STREAM_NOW && grown > 0 && (Sys_DoubleTime() - t0) * 1000.0 >= budget)
        {
            break;
        }
        makeChunk(w.key);
        ++grown;
    }
    state.stats.streamMs     = (Sys_DoubleTime() - t0) * 1000.0;
    state.stats.mostStreamMs = all ? state.stats.mostStreamMs : za::max(state.stats.mostStreamMs, state.stats.streamMs);
}

// ---- alive: pushers, cuts, burns, falling pieces ------------------------------------------------------------------

struct PusherCand
{
    glm::vec4 a, b;
    float     d2{0.f};
};
// seat-shared: the frame's pusher candidates, kept between frames (one moss per client)
za::Vector<PusherCand> pusherCands;

[[nodiscard]] bool nearMoss(const glm::vec3& lo, const glm::vec3& hi)
{
    for (const Chunk& c : state.chunks)
    {
        if (!c.strands.empty() && lo.x <= c.maxs.x && hi.x >= c.mins.x && lo.y <= c.maxs.y && hi.y >= c.mins.y &&
            lo.z <= c.maxs.z && hi.z >= c.mins.z)
        {
            return true;
        }
    }
    return false;
}

// cutburn (his VR note 2026-12-05 16:31: "grass seems to react to gunfire, but moss doesn't"): a hitscan shot's line
// through the moss leaves short-lived pushers along it (each GUST_LIFE s, shrinking), the strands it passes flicked
// aside and swinging back. (Projectiles are pushers already: every entity seen is.)
constexpr int   GUST_MOST   = 16;
constexpr float GUST_LIFE   = 0.35f; // s
constexpr float GUST_RADIUS = 9.f;   // units, at its start
struct Gusts
{
    glm::vec4 at[GUST_MOST]{}; // xyz, w cl.time made
    int       next{0};
    za::U32   made{0}; // since the map (vr_moss_test)
};
// seat-shared: one moss per client.
Gusts gusts;

void addPusher(const glm::vec3& camPos,
               const float      x,
               const float      y,
               const float      zlo,
               const float      zhi,
               const float      radius,
               const glm::vec2  velocity = glm::vec2{0.f})
{
    if (radius < 0.5f)
    {
        return;
    }
    const glm::vec3 lo{x - radius, y - radius, zlo - radius}, hi{x + radius, y + radius, zhi + radius};
    if (!nearMoss(lo, hi))
    {
        return;
    }
    const glm::vec3 mid{x, y, (zlo + zhi) * 0.5f};
    const glm::vec3 d = mid - camPos;
    // The unused two components carry the contact's direction of travel. Saturate fast motion
    // and let the bias vanish smoothly at rest. No extra uniforms or per-strand history.
    const glm::vec2 sweep = velocity * (0.72f / za::sqrt(48.f * 48.f + glm::dot(velocity, velocity)));
    pusherCands.pushBack(PusherCand{glm::vec4{x, y, zlo, radius}, glm::vec4{zhi, 1.f, sweep}, glm::dot(d, d)});
}

[[nodiscard]] float floorUnder(const glm::vec3& p)
{
    for (float dz = 4.f; dz < 2048.f; dz += 4.f)
    {
        if (!openAir(p - glm::vec3{0.f, 0.f, dz}))
        {
            return p.z - dz + 2.f;
        }
    }
    return p.z - 2048.f;
}

void spawnPiece(const MossInstance& from, const glm::vec3& top, const float len, const glm::vec3& vel)
{
    if (len < 1.f)
    {
        return;
    }
    if (state.pieceCount >= MAX_PIECES)
    {
        // (the oldest goes)
        for (int i = 1; i < MAX_PIECES; ++i)
        {
            state.pieces[i - 1] = state.pieces[i];
        }
        --state.pieceCount;
    }
    Piece& p           = state.pieces[state.pieceCount++];
    p.inst             = from;
    p.inst.rootLen     = glm::vec4{top, len};
    p.inst.colorSeed.a = 2.f + (from.colorSeed.a - za::floor(from.colorSeed.a));
    p.inst.state       = glm::vec4{1.f, from.state.y, -100.f, 0.f};
    p.vel              = glm::vec3{vel.x * 0.15f, vel.y * 0.15f, za::max(vel.z * 0.1f, 0.f)};
    p.spin             = 1.5f + 2.f * (from.colorSeed.a - za::floor(from.colorSeed.a));
    p.floorZ           = floorUnder(top);
    p.lying            = -1.f;
}

// A blade from `a` to `b` moving at `speed` through the strands: each it crosses cut there (the piece below falls).
int cutAlong(const glm::vec3& a, const glm::vec3& b, const glm::vec3& vel)
{
    int             cuts = 0;
    const glm::vec3 lo   = glm::min(a, b) - glm::vec3{3.f};
    const glm::vec3 hi   = glm::max(a, b) + glm::vec3{3.f};
    for (Chunk& c : state.chunks)
    {
        if (c.strands.empty() || lo.x > c.maxs.x || hi.x < c.mins.x || lo.y > c.maxs.y || hi.y < c.mins.y ||
            lo.z > c.maxs.z || hi.z < c.mins.z)
        {
            continue;
        }
        bool changed = false;
        for (MossInstance& s : c.strands)
        {
            const glm::vec3 root{s.rootLen};
            if (s.state.x <= 0.f || root.x < lo.x || root.x > hi.x || root.y < lo.y || root.y > hi.y || root.z < lo.z)
            {
                continue;
            }
            const float len = s.rootLen.w * s.state.x * (1.f - 0.55f * s.state.y);
            float       ta = 0.f, tb = 0.f;
            if (geom::segmentsDistance(a, b, root, root - glm::vec3{0.f, 0.f, len}, ta, tb) > 2.5f)
            {
                continue;
            }
            const glm::vec3 hit  = root - glm::vec3{0.f, 0.f, len * tb};
            const float     left = za::max((root.z - hit.z) / (s.rootLen.w * (1.f - 0.55f * s.state.y)), 0.06f);
            if (left >= s.state.x - 0.04f)
            {
                continue;
            }
            const float pieceLen = (s.state.x - left) * s.rootLen.w * (1.f - 0.55f * s.state.y);
            spawnPiece(s, glm::vec3{root.x, root.y, hit.z}, pieceLen, vel);
            s.state.x = left;
            changed   = true;
            ++cuts;
            keepCut(c, static_cast<za::U32>(&s - c.strands.data()), left);
        }
        if (changed)
        {
            uploadChunk(c);
        }
    }
    state.stats.cuts += static_cast<za::U32>(cuts);
    return cuts;
}

// Whether a burn reaches a chunk with faces not grown now (out of reach of the view: it burns there once grown).
[[nodiscard]] bool reachesUngrown(const glm::vec3& pos, const float radius)
{
    const int x0 = static_cast<int>(za::floor((pos.x - radius) / CHUNK));
    const int x1 = static_cast<int>(za::floor((pos.x + radius) / CHUNK));
    const int y0 = static_cast<int>(za::floor((pos.y - radius) / CHUNK));
    const int y1 = static_cast<int>(za::floor((pos.y + radius) / CHUNK));
    for (int cy = y0; cy <= y1; ++cy)
    {
        for (int cx = x0; cx <= x1; ++cx)
        {
            const ChunkKey k{cx, cy};
            if (state.live.find(k) == state.live.end() && state.chunkFaces.find(k) != state.chunkFaces.end())
            {
                return true;
            }
        }
    }
    return false;
}

// A burn: the strands near it charred (kept for the map). The strands it burnt. `heard`: they are told to the fire's
// sound and smoke (vr_burnfx.cpp).
int burnAt(const glm::vec3& pos, const float radius, const bool heard = true)
{
    if (radius < 1.f || state.model != cl.worldmodel || vr_moss.value == 0.f)
    {
        return 0;
    }
    for (const Burn& b : state.burns)
    {
        if (glm::length(b.pos - pos) + radius <= b.radius + 2.f)
        {
            return 0; // (one already there covers it: a torch's flame seen again)
        }
    }
    for (const Burn& b : state.tried)
    {
        if (b.radius >= radius && b.pos == pos)
        {
            return 0; // (nothing there to burn: a still flame seen again)
        }
    }
    const Burn b{pos, radius, static_cast<float>(cl.time)};
    int        burnt  = 0;
    float      caught = 0.f;
    glm::vec3  sum{0.f};
    for (Chunk& c : state.chunks)
    {
        if (c.strands.empty() || pos.x + radius < c.mins.x || pos.x - radius > c.maxs.x || pos.y + radius < c.mins.y ||
            pos.y - radius > c.maxs.y || pos.z + radius < c.mins.z || pos.z - radius > c.maxs.z)
        {
            continue;
        }
        int here = 0;
        for (MossInstance& s : c.strands)
        {
            const float was = s.state.y;
            if (!applyBurn(s, b))
            {
                continue;
            }
            ++here;
            if (s.state.x > 0.f)
            {
                const float more = s.state.y - was;
                const float len  = s.rootLen.w * s.state.x;
                caught += more;
                sum += glm::vec3{s.rootLen.x, s.rootLen.y, za::clamp(pos.z, s.rootLen.z - len, s.rootLen.z)} * more;
            }
        }
        if (here > 0)
        {
            uploadChunk(c);
        }
        burnt += here;
    }
    // (kept only if it burnt something, or would in a chunk not grown yet: a torch carried about burns ten times a
    // second, and the oldest burns go past MAX_BURNS)
    if (burnt > 0 || reachesUngrown(pos, radius))
    {
        if (state.burns.size() >= static_cast<za::SizeT>(MAX_BURNS))
        {
            state.burns.erase(state.burns.data());
        }
        state.burns.pushBack(b);
    }
    else
    {
        state.tried[state.triedNext] = b;
        state.triedNext              = (state.triedNext + 1) % MAX_TRIED;
    }
    if (heard && caught > 0.f)
    {
        burnfx::lit(sum / caught, caught * STRAND_FIRE);
    }
    state.stats.burnt += static_cast<za::U32>(burnt);
    return burnt;
}

// The hot things seen (vr_hotsources.cpp, the one query: flames, the flamethrower's, a taken torch alight, flares, lava
// nails): a still one burns the strands it touches from its foot to its tip, and further over the tip (the heat rises),
// every FLAME_TICK (`tick`); one in flight burns those it goes through, every frame. The strands burnt.
// (burnfx: only those over the tip before: a torch's flame raised beside a lip, its foot by the roots, burnt nothing)
int burnHot(const za::Span<const hot::Source> hots, const bool tick)
{
    const float r = za::clamp(vr_moss_burn_flame.value, 0.f, 256.f);
    int         n = 0;
    for (za::SizeT i = 0; i < hots.size() && r > 0.f; ++i)
    {
        const hot::Source& s = hots[i];
        if (!tick && !s.moving)
        {
            continue;
        }
        const float rad = r * za::clamp(s.size / 8.f, 0.5f, 3.f) * s.grow;
        if (s.kind == hot::Kind::Nail || (s.moving && s.kind != hot::Kind::Torch))
        {
            n += burnAt(s.at, rad, !s.standing);
            continue;
        }
        n += burnAt(glm::vec3{s.at.x, s.at.y, s.top + rad * 0.3f}, rad, !s.standing);
        const float body  = rad * FLAME_BODY;
        const float tall  = za::max(s.top - s.bottom, 0.f);
        const int   steps = za::clamp(static_cast<int>(za::ceil(tall / body)), 1, 4);
        for (int k = 0; k < steps; ++k)
        {
            const float z = s.bottom + tall * (static_cast<float>(k) + 0.5f) / static_cast<float>(steps);
            n += burnAt(glm::vec3{s.at.x, s.at.y, z}, body, !s.standing);
        }
    }
    return n;
}

void piecesStep(const float dt)
{
    int w = 0;
    for (int i = 0; i < state.pieceCount; ++i)
    {
        Piece& p = state.pieces[i];
        if (p.lying < 0.f)
        {
            p.vel.z = za::max(p.vel.z - 380.f * dt, -170.f); // (light: it flutters down)
            glm::vec3 top{p.inst.rootLen};
            top += p.vel * dt;
            p.inst.state.w     = za::min(p.inst.state.w + p.spin * dt, 1.5f);
            const float bottom = top.z - p.inst.rootLen.w * za::cos(p.inst.state.w);
            if (bottom <= p.floorZ)
            {
                p.inst.state.w = 1.5f; // (lying on the floor)
                top.z          = p.floorZ + 0.6f;
                p.lying        = 0.f;
            }
            p.inst.rootLen = glm::vec4{top, p.inst.rootLen.w};
        }
        else
        {
            p.lying += dt;
            p.inst.state.x = za::clamp(1.f - (p.lying - PIECE_LIE), 0.f, 1.f);
        }
        if (p.inst.state.x > 0.f)
        {
            state.pieces[w++] = p;
        }
    }
    state.pieceCount = w;
}

void handsStep(const SeatCtx& ctx)
{
    const auto& camPos = ctx.eye();
    const float scale  = za::clamp(vr_moss_push_hand.value, 0.f, 10.f);
    grass::grasshands::visitPoints(ctx, [&](const glm::vec3& p, float radius, const glm::vec3& velocity) {
        addPusher(camPos, p.x, p.y, p.z, p.z, radius * scale, glm::vec2{velocity});
    });
    int& cutFrame = state.cutFrame.get(ctx);
    if (vr_moss_cut.value == 0.f || cutFrame == host_framecount)
    {
        return;
    }
    cutFrame = host_framecount;
    for (int h = 0; h < 2; ++h)
    {
        // (the blade test shared with the grass's cut: vr_grasshands.cpp bladeSweep)
        glm::vec3 a{0.f}, b{0.f}, fastVel{0.f};
        if (grass::grasshands::bladeSweep(h, vr_moss_cut_speed.value, a, b, fastVel))
        {
            (void)cutAlong(a, b, fastVel);
        }
    }
}

// Whether `e` is a body: the server's entities and the map's static ones. One the client made to draw a part of one
// (your VR body's limbs and shoulder joins, a ragdoll's skin) is not: the joins' generated model has a made-up box, 128
// units each way (as vr_grass.cpp's walkers, grassvr).
[[nodiscard]] bool isBody(const SeatCtx& ctx, const entity_t* e)
{
    return (e >= ctx.entities() && e < ctx.entities() + ctx.client().num_entities) ||
           (e >= ctx.statics() && e < ctx.statics() + MAX_STATIC_ENTITIES);
}

void gatherPushers(const SeatCtx& ctx)
{
    pusherCands.clear();
    const auto& camPos = ctx.eye();
    const float you    = za::clamp(vr_moss_push_you.value, 0.f, 128.f);
    glm::vec3   feet{0.f};
    bool        hasPlayer = false;
    forEachVisiblePlayer(ctx,
                         [&](const PlayerSample& p)
    {
        if (p.entNum == ctx.viewEntity())
        {
            feet      = p.feet;
            hasPlayer = true;
            addPusher(camPos, camPos.x, camPos.y, feet.z, camPos.z + 6.f, you, glm::vec2{p.velocity});
            return;
        }
        addPusher(camPos, p.origin.x, p.origin.y, p.feet.z, p.origin.z + 32.f, you, glm::vec2{p.velocity});
    });
    handsStep(ctx);
    const float msgDt = za::max(static_cast<float>(ctx.client().mtime[0] - ctx.client().mtime[1]), 0.01f);
    for (int i = 0; i < ctx.visibleCount(); ++i)
    {
        const entity_t* e = ctx.visible(i);
        if (!e || !e->model || e->model->type == mod_brush || !isBody(ctx, e) ||
            (hasPlayer && e == &ctx.entities()[ctx.viewEntity()]))
        {
            continue;
        }
        const int entIdx = (e >= ctx.entities() && e < ctx.entities() + ctx.client().num_entities)
                               ? static_cast<int>(e - ctx.entities())
                               : 0;
        if (entIdx >= 1 && entIdx <= ctx.client().maxclients)
        {
            continue; // (already added in the player pass above)
        }
        const glm::vec3 p{e->origin[0], e->origin[1], e->origin[2]};
        // (what you hold and wear: your hands' points)
        const glm::vec2 fromYou{p.x - feet.x, p.y - feet.y};
        if (hasPlayer && glm::dot(fromYou, fromYou) < 48.f * 48.f && p.z > feet.z - 8.f)
        {
            continue;
        }
        const float halfW = za::max(e->model->maxs[0] - e->model->mins[0], e->model->maxs[1] - e->model->mins[1]) * 0.5f;
        const float     r = za::clamp(halfW + 4.f, 6.f, 40.f) * (you / 16.f);
        const glm::vec2 velocity{(e->msg_origins[0][0] - e->msg_origins[1][0]) / msgDt,
                                 (e->msg_origins[0][1] - e->msg_origins[1][1]) / msgDt};
        addPusher(camPos, p.x, p.y, p.z + e->model->mins[2], p.z + e->model->maxs[2], r, velocity);
    }
    for (const glm::vec4& g : gusts.at)
    {
        const float age = static_cast<float>(ctx.client().time) - g.w;
        if (g.w > 0.f && age >= 0.f && age < GUST_LIFE)
        {
            const float r = GUST_RADIUS * (1.f - age / GUST_LIFE) * (you / 16.f);
            addPusher(camPos, g.x, g.y, g.z, g.z, r);
        }
    }
    box3d::forEachNearbyBody(camPos,
                             drawDistance(),
                             [&](const glm::vec3& pos, float radius, const glm::vec3& velocity, float, float halfHeight)
    {
        addPusher(camPos, pos.x, pos.y, pos.z - halfHeight * 0.5f, pos.z + halfHeight * 0.5f, radius + 2.f, glm::vec2{velocity});
    });
    za::quickSort(pusherCands.begin(), pusherCands.end(), [](const PusherCand& p, const PusherCand& q) {
        return p.d2 < q.d2;
    });
    const int n = za::min(static_cast<int>(pusherCands.size()), MOSS_PUSHERS);
    for (int i = 0; i < n; ++i)
    {
        state.views.get(ctx).ubo.pusher[i]  = pusherCands[static_cast<za::SizeT>(i)].a;
        state.views.get(ctx).ubo.pusherB[i] = pusherCands[static_cast<za::SizeT>(i)].b;
    }
    state.stats.pushers = static_cast<za::U32>(n);
}

void update(const SeatCtx& ctx, const bool first)
{
    const double t0  = Sys_DoubleTime();
    const double now = ctx.client().time > 0.0 ? ctx.client().time : realtime;
    float        dt  = static_cast<float>(now - state.lastTime);
    if (dt < 0.f || dt > 0.25f)
    {
        dt = 0.f;
    }
    if (first)
    {
        state.lastTime = now;
    }
    const glm::vec3 camPos  = ctx.eye();
    const float     maxDist = drawDistance();

    if (first && vr_moss_burn.value != 0.f)
    {
        if (ctx.client().time < state.nextFlame - 1.0)
        {
            state.nextFlame = 0.0;
        }
        const bool tick = ctx.client().time >= state.nextFlame;
        state.nextFlame = tick ? ctx.client().time + FLAME_TICK : state.nextFlame;
        (void)burnHot(hot::sources(), tick);
    }
    gatherPushers(ctx);
    if (first)
    {
        piecesStep(dt);
    }

    Ubo& u = state.views.get(ctx).ubo;
    u.p0   = glm::vec4{static_cast<float>(now), za::clamp(vr_grass_wind.value, 0.f, 2.5f), maxDist, maxDist * 0.8f};
    u.p1   = glm::vec4{za::clamp(vr_grass_gust.value, 0.f, 10.f),
                       static_cast<float>(LEVEL_SEGMENTS[levelIndex()]),
                       za::clamp(vr_moss_push.value, 0.f, 6.f),
                       static_cast<float>(state.stats.pushers)};
    u.p3   = glm::vec4{za::clamp(vr_moss_sway.value, 0.f, 10.f),
                       static_cast<float>(ctx.client().time),
                       burnfx::fireGlow(),  // (drillburn s3: the burning strands' glow, times)
                       burnfx::fireTime()}; // (burnall: the grass's fire, its time)
    // (small1213: a burning strand far off, its whole length alight: from where, all in where, times)
    const float farStart = za::max(0.f, vr_moss_fire_far_start.value);
    u.p4                 = glm::vec4{farStart,
                                     za::max(farStart + 1.f, vr_moss_fire_far_full.value),
                                     za::clamp(vr_moss_fire_far.value, 0.f, 4.f),
                                     0.f};
    int nd               = 0;
    for (int i = 0; i < MAX_DLIGHTS && nd < MOSS_DLIGHTS; ++i)
    {
        const dlight_t& dl = ctx.lights()[i];
        if (dl.die < ctx.client().time || dl.radius <= 1.f)
        {
            continue;
        }
        const glm::vec3 p{dl.origin[0], dl.origin[1], dl.origin[2]};
        const glm::vec3 d = p - camPos;
        if (glm::dot(d, d) > (maxDist + dl.radius) * (maxDist + dl.radius))
        {
            continue;
        }
        gpulight_t gpu{};
        VR_DlightShadow(i, &gpu);
        u.dlPos[nd]   = glm::vec4{p, dl.radius};
        u.dlColor[nd] = glm::vec4{dl.color[0], dl.color[1], dl.color[2], 0.f};
        u.dlSpot[nd]  = glm::vec4{gpu.spot[0], gpu.spot[1], gpu.spot[2], gpu.spot[3]};
        ++nd;
    }
    u.p2 = glm::vec4{static_cast<float>(nd),
                     za::clamp(vr_moss_bright.value, 0.f, 6.f),
                     za::clamp(vr_moss_texel.value, 0.f, 8.f),
                     vr_moss_show.value != 0.f ? 1.f : 0.f};
    for (int i = 0; i < MAX_LIGHTSTYLES; ++i)
    {
        u.styles[i / 4][i % 4] = r_lightbuffer.lightstyles[i];
    }
    state.stats.updateMs = (Sys_DoubleTime() - t0) * 1000.0;
}

void bindStrands(const GLuint vbo, const GLintptr base)
{
    const GLsizei stride = static_cast<GLsizei>(sizeof(MossInstance));
    GL_BindBuffer(GL_ARRAY_BUFFER, vbo);
    for (GLuint a = 0; a < 4; ++a)
    {
        GL_VertexAttribPointerFunc(a, 4, GL_FLOAT, GL_FALSE, stride, reinterpret_cast<const void*>(base + a * sizeof(glm::vec4)));
    }
    GL_VertexAttribPointerFunc(4,
                               4,
                               GL_UNSIGNED_SHORT,
                               GL_FALSE,
                               stride,
                               reinterpret_cast<const void*>(base + offsetof(MossInstance, styles)));
}

#ifdef __ANDROID__
constexpr GLenum TIMER_TARGET = 0;
#else
constexpr GLenum TIMER_TARGET = GL_TIME_ELAPSED;
#endif

// ---- the aim (Debug > Ambient > Moss: the texture aimed at) -----------------------------------------------------

void aimFrame()
{
    Aim& a = state.aim;
    if (a.frame == host_framecount || !cl.worldmodel || key_dest != key_game)
    {
        return;
    }
    a.frame = host_framecount;
    glm::vec3 from, dir;
    if (vrActive())
    {
        const hands::State& s = hands::current();
        if (!s.valid)
        {
            return;
        }
        from = s.pos[HAND_MAIN];
        dir  = hands::forward(s.aimRot[HAND_MAIN]);
    }
    else
    {
        vec3_t f, r, up;
        AngleVectors(r_refdef.viewangles, f, r, up);
        from = glm::vec3{r_refdef.vieworg[0], r_refdef.vieworg[1], r_refdef.vieworg[2]};
        dir  = glm::vec3{f[0], f[1], f[2]};
    }
    const msurface_t* s = physsound::surfaceOnSegment(cl.worldmodel, from, from + dir * 2048.f);
    if (const texture_t* tx = s ? grass::surf::texture(cl.worldmodel, s) : nullptr)
    {
        q_strlcpy(a.name, tx->name, sizeof(a.name));
        a.valid = true;
    }
}

// Where marks are written: quakevr/ in the last base folder that has one (as the grass's).
void marksWritePath(char* out, const za::SizeT size)
{
    (void)files::quakevrWritePath(marksFile, out, size);
}

// The file rewritten: its comment lines kept, the texture's line replaced (or added, or removed for auto).
bool marksWrite(const char* tex, const TextureMoss& m)
{
    const auto add = [&](za::String& out)
    {
        if (m.kind == static_cast<int>(Kind::Auto))
        {
            return;
        }
        out += va("%s %s", tex, KIND_NAMES[m.kind]);
        if (m.density != 1.f)
        {
            out += va(" density %.2f", static_cast<double>(m.density));
        }
        if (m.length != 1.f)
        {
            out += va(" length %.2f", static_cast<double>(m.length));
        }
        out += "\n";
    };
    za::String out;
    bool       done = false;
    if (char* data = reinterpret_cast<char*>(COM_LoadMallocFile(marksFile, nullptr)))
    {
        files::forLines(za::StringView{data},
                        [&](const za::StringView line)
        {
            files::Words words{line};
            za::String   name;
            if (words.next(name) && name.cStr()[0] != '#' && !q_strcasecmp(name.cStr(), tex))
            {
                if (!done)
                {
                    add(out);
                }
                done = true;
                return;
            }
            out += za::String{line};
            out += "\n";
        });
        free(data);
    }
    if (!done)
    {
        add(out);
    }
    char path[MAX_OSPATH];
    marksWritePath(path, sizeof(path));
    const bool ok = files::writeBytes(path, out.cStr(), out.size());
    marksLoad();
    return ok;
}

void mark_f()
{
    if (Cmd_Argc() < 2)
    {
        Con_Printf("vr_moss_mark <auto | moss | roots | both | never>: the texture aimed at marked (%s)\n", marksFile);
        return;
    }
    if (!state.aim.valid)
    {
        Con_Printf("vr_moss_mark: aim at a ceiling or a ledge's underside first (menu closed)\n");
        return;
    }
    for (int k = 0; k < 5; ++k)
    {
        if (!q_strcasecmp(Cmd_Argv(1), KIND_NAMES[k]))
        {
            TextureMoss m = mossOf(state.aim.name); // (its density and length kept)
            m.kind        = k;
            const bool ok = setMoss(state.aim.name, m);
            Con_Printf("vr_moss_mark: %s %s%s\n", state.aim.name, KIND_NAMES[k], ok ? "" : " (NOT written)");
            return;
        }
    }
    Con_Printf("vr_moss_mark: %s is not auto, moss, roots, both or never\n", Cmd_Argv(1));
}

// ---- the whole map (the tests, info, goto) --------------------------------------------------------------------

struct Whole
{
    za::U32  strands{0};
    za::U32  chunks{0};
    za::U64  hash{0};
    ChunkKey densest;
    za::U32  densestCount{0};
};

[[nodiscard]] Whole growWhole()
{
    Whole w;
    for (const auto& [key, list] : state.chunkFaces)
    {
        growChunk(key, state.grow);
        if (state.grow.empty())
        {
            continue;
        }
        ++w.chunks;
        w.strands += static_cast<za::U32>(state.grow.size());
        // (order-free: each chunk's hash mixed with its key, summed)
        w.hash += hashStrands(state.grow) ^ ChunkKeyHash {}(key);
        if (state.grow.size() > w.densestCount)
        {
            w.densestCount = static_cast<za::U32>(state.grow.size());
            w.densest      = key;
        }
    }
    return w;
}

void info_f()
{
    if (!state.model || state.model != cl.worldmodel)
    {
        Con_Printf("vr_moss_info: no moss built (Hanging Moss off, or no map)\n");
        return;
    }
    const Whole w     = growWhole();
    za::U32     bytes = 0;
    for (const Chunk& c : state.chunks)
    {
        bytes += static_cast<za::U32>(c.strands.size() * sizeof(MossInstance) * 2u); // (CPU copy + GPU)
    }
    Con_Printf("vr_moss_info: %s level %d: %d faces looking down, %u lips; whole map %u strands in %u chunks (hash %016llx)\n",
               state.mapName,
               levelIndex() + 1,
               static_cast<int>(state.faces.size()),
               state.stats.lips,
               w.strands,
               w.chunks,
               static_cast<unsigned long long>(w.hash));
    Con_Printf("  round you: %d chunks, %u strands, %.2f MB; stream %.2f ms (most %.2f), update %.3f ms, draw %.3f ms\n",
               static_cast<int>(state.chunks.size()),
               state.liveStrands,
               static_cast<double>(bytes) / (1024.0 * 1024.0),
               state.stats.streamMs,
               state.stats.mostStreamMs,
               state.stats.updateMs,
               state.stats.drawMs);
    Con_Printf("  last frame: %u chunks, %u strands drawn, %u pushers; %u cut, %u burnt (%d burns), %d pieces falling, %u uploads\n",
               state.stats.drawnChunks,
               state.stats.drawnStrands,
               state.stats.pushers,
               state.stats.cuts,
               state.stats.burnt,
               static_cast<int>(state.burns.size()),
               state.pieceCount,
               state.stats.uploads);
    for (const TextureKind& k : state.kinds)
    {
        if (k.tex && k.faces > 0)
        {
            Con_Printf("  %-16s %3u faces, %s (roots %.2f)\n", k.tex->name, k.faces, k.why, k.rootShare);
        }
    }
}

// You stand 60 units from a strand of the n-th densest chunk, looking at it: of its strands (and the next chunks'),
// the one whose lower part is nearest your eyes' height from a floor near it (a headset looks level).
bool gotoStrand(const int nth, glm::vec3* strandOut)
{
    if (!state.model || state.model != cl.worldmodel)
    {
        return false;
    }
    struct Pick
    {
        ChunkKey key;
        za::U32  count;
    };
    za::Vector<Pick> picks;
    for (const auto& [key, list] : state.chunkFaces)
    {
        growChunk(key, state.grow);
        if (!state.grow.empty())
        {
            picks.pushBack(Pick{key, static_cast<za::U32>(state.grow.size())});
        }
    }
    za::quickSort(picks.begin(),
                  picks.end(),
                  [](const Pick& p, const Pick& q)
    {
        return p.count != q.count ? p.count > q.count : (p.key.cy != q.key.cy ? p.key.cy < q.key.cy : p.key.cx < q.key.cx);
    });
    float           best = 1e30f;
    glm::vec3       bestEye{0.f}, bestTarget{0.f}, bestRoot{0.f}, bestLight{0.f};
    float           bestFloor = 0.f;
    const za::SizeT first     = static_cast<za::SizeT>(za::max(nth, 0));
    for (za::SizeT pi = first; pi < picks.size() && pi < first + 12; ++pi)
    {
        growChunk(picks[pi].key, state.grow);
        const za::SizeT stride = za::max<za::SizeT>(1, state.grow.size() / 48);
        for (za::SizeT si = 0; si < state.grow.size(); si += stride)
        {
            const MossInstance& s = state.grow[si];
            const glm::vec3     target{s.rootLen.x, s.rootLen.y, s.rootLen.z - s.rootLen.w * 0.7f};
            for (int d = 0; d < 8; ++d)
            {
                const float     ang = static_cast<float>(d) * 0.785398f;
                const glm::vec3 eye = target + glm::vec3{za::cos(ang) * 60.f, za::sin(ang) * 60.f, 0.f};
                if (!openAir(eye) || !openAir((eye + target) * 0.5f))
                {
                    continue;
                }
                const float floorZ = floorUnder(eye);
                const float eyeZ   = floorZ + 46.f;
                if (!openAir(glm::vec3{eye.x, eye.y, eyeZ + 12.f}) || !openAir(glm::vec3{eye.x, eye.y, floorZ + 4.f}) ||
                    target.z - floorZ > 160.f)
                {
                    continue;
                }
                // (in sight from your eyes: open air along the line)
                const glm::vec3 from{eye.x, eye.y, eyeZ};
                bool            seen = true;
                for (int k = 1; k < 6 && seen; ++k)
                {
                    seen = openAir(from + (target - from) * (static_cast<float>(k) / 6.f));
                }
                if (!seen)
                {
                    continue;
                }
                // (the most lit first: in the dark there is nothing to see; then near your eyes' height)
                const float lum   = s.lightWidth.x + s.lightWidth.y + s.lightWidth.z;
                const float score = -za::min(lum, 4.f) * 40.f + za::fabs(target.z - eyeZ) * 0.5f +
                                    static_cast<float>(pi - first) * 2.f + (lum < 0.6f ? 400.f : 0.f);
                if (score < best)
                {
                    best       = score;
                    bestEye    = glm::vec3{eye.x, eye.y, eyeZ};
                    bestTarget = target;
                    bestRoot   = glm::vec3{s.rootLen};
                    bestLight  = glm::vec3{s.lightWidth};
                    bestFloor  = floorZ;
                }
            }
        }
    }
    if (best >= 1e29f)
    {
        return false;
    }
    const glm::vec3 to    = bestTarget - bestEye;
    const float     yaw   = za::atan2(to.y, to.x) * 57.29578f;
    const float     pitch = -za::atan2(to.z, za::sqrt(to.x * to.x + to.y * to.y)) * 57.29578f;
    Cbuf_InsertText(va("setpos %.1f %.1f %.1f %.1f %.1f 0\n", bestEye.x, bestEye.y, bestFloor + 24.5f, pitch, yaw));
    if (strandOut)
    {
        *strandOut = bestRoot;
    }
    Con_Printf(
        "vr_moss_goto: strand at %.0f %.0f %.0f (its face's light %.2f %.2f %.2f), score %.0f (lower: more lit, nearer "
        "your eyes' height)\n",
        bestRoot.x,
        bestRoot.y,
        bestRoot.z,
        bestLight.x,
        bestLight.y,
        bestLight.z,
        best);
    return true;
}

void goto_f()
{
    if (!gotoStrand(Cmd_Argc() > 1 ? Q_atoi(Cmd_Argv(1)) : 0, nullptr))
    {
        Con_Printf("vr_moss_goto: no moss on this map to stand by (Hanging Moss on?)\n");
    }
}

void burnHere_f()
{
    vec3_t f, r, u;
    AngleVectors(r_refdef.viewangles, f, r, u);
    const glm::vec3 eye{r_refdef.vieworg[0], r_refdef.vieworg[1], r_refdef.vieworg[2]};
    // (vr_moss_burn_here [scale 1] [ahead 96]: a blast's burn that far ahead of the view)
    const glm::vec3 at = eye + glm::vec3{f[0], f[1], f[2]} * (Cmd_Argc() > 2 ? Q_atof(Cmd_Argv(2)) : 96.f);
    const int n = burnAt(at, za::clamp(vr_moss_burn_blast.value, 0.f, 512.f) * (Cmd_Argc() > 1 ? Q_atof(Cmd_Argv(1)) : 1.f));
    Con_Printf("vr_moss_burn_here: %d strands burnt\n", n);
}

// burncost: the strands a burn caught, as numbers two machines can compare (mp_mossfire): how many, the sum of their
// places, burnt shares and touched points (all made from the burn's place: no clock in them), how many are alight
// now, and how long the front takes from the first to the last of them.
struct FireInfo
{
    int     burnt{0}, alight{0};
    za::U32 sum{0};
    float   span{0.f};
};

[[nodiscard]] FireInfo fireInfo()
{
    FireInfo    f;
    const float now   = static_cast<float>(cl.time);
    float       first = 1e30f, last = -1e30f;
    for (const Chunk& c : state.chunks)
    {
        for (const MossInstance& s : c.strands)
        {
            if (s.state.y <= 0.f)
            {
                continue;
            }
            ++f.burnt;
            za::U32 h = hashU32(static_cast<za::U32>(static_cast<int>(za::floor(s.rootLen.x * 4.f + 0.5f))));
            h         = hashU32(h ^ static_cast<za::U32>(static_cast<int>(za::floor(s.rootLen.y * 4.f + 0.5f))));
            h         = hashU32(h ^ static_cast<za::U32>(static_cast<int>(za::floor(s.rootLen.z * 4.f + 0.5f))));
            h         = hashU32(h ^ static_cast<za::U32>(static_cast<int>(s.state.y * 50.f + 0.5f)));
            h         = hashU32(h ^ static_cast<za::U32>(static_cast<int>(s.state.w * 50.f + 0.5f)));
            f.sum += h; // (a sum: the chunks' order is not the machines' to share)
            if (s.state.z > -50.f)
            {
                first = za::min(first, s.state.z);
                last  = za::max(last, s.state.z);
                f.alight += burnfx::fireShown() && now >= s.state.z && now - s.state.z <= burnfx::fireTime() ? 1 : 0;
            }
        }
    }
    f.span = last >= first ? last - first : 0.f;
    return f;
}

void fireInfo_f()
{
    const FireInfo f = fireInfo();
    Con_Printf("vr_moss_fire_info: %d burns kept, %d strands burnt (sum %08x), %d alight now, the front %.2f s from the first to the last\n",
               static_cast<int>(state.burns.size()),
               f.burnt,
               static_cast<unsigned>(f.sum),
               f.alight,
               static_cast<double>(f.span));
}

// vr_moss_near [x y z] [radius]: the strands within `radius` (64) of a point (you): how many, burnt, cut, the nearest's line.
void near_f()
{
    glm::vec3 p{r_refdef.vieworg[0], r_refdef.vieworg[1], r_refdef.vieworg[2]};
    if (Cmd_Argc() > 3)
    {
        p = glm::vec3{Q_atof(Cmd_Argv(1)), Q_atof(Cmd_Argv(2)), Q_atof(Cmd_Argv(3))};
    }
    const float r   = Cmd_Argc() > 4 ? Q_atof(Cmd_Argv(4)) : 64.f;
    int         all = 0, burnt = 0, cut = 0;
    float       best = 1e30f, low = 0.f, share = 0.f;
    glm::vec3   root{0.f};
    for (const Chunk& c : state.chunks)
    {
        for (const MossInstance& s : c.strands)
        {
            const glm::vec3 q{s.rootLen};
            const float     tip = q.z - s.rootLen.w * s.state.x;
            const float     d   = glm::distance(p, glm::vec3{q.x, q.y, za::clamp(p.z, tip, q.z)});
            if (d < r)
            {
                ++all;
                burnt += s.state.y > 0.f ? 1 : 0;
                cut += s.state.x < 1.f ? 1 : 0;
            }
            if (d < best)
            {
                best  = d;
                root  = q;
                low   = tip;
                share = s.state.y;
            }
        }
    }
    Con_Printf(
        "vr_moss_near: %.0f %.0f %.0f: %d strands within %.0f (%d burnt, %d cut); the nearest %.1f off, at %.0f %.0f, z "
        "%.0f to %.0f, burnt %.2f\n",
        p.x,
        p.y,
        p.z,
        all,
        r,
        burnt,
        cut,
        best < 1e29f ? best : -1.f,
        root.x,
        root.y,
        root.z,
        low,
        share);
}

// ---- vr_moss_bench: the moss's frame cost ----------------------------------------------------------------------

struct Bench
{
    int    left{0};
    int    frames{0};
    int    lastFrame{-1};
    double cpuMs{0.0};
};
// seat-shared: one bench a client
Bench bench;

void bench_f()
{
    bench            = Bench{};
    bench.left       = Cmd_Argc() > 1 ? za::clamp(Q_atoi(Cmd_Argv(1)), 10, 100000) : 600;
    state.gpuMs      = 0.0;
    state.gpuSamples = 0;
    Con_Printf("vr_moss_bench: %d frames at level %s\n", bench.left, vr_moss.string);
}

void benchFrame(const double cpuMs)
{
    if (bench.left <= 0)
    {
        return;
    }
    bench.cpuMs += cpuMs;
    if (bench.lastFrame == host_framecount)
    {
        return; // (the second eye's draw: the same frame)
    }
    bench.lastFrame = host_framecount;
    ++bench.frames;
    if (--bench.left == 0)
    {
        Con_Printf(
            "vr_moss_bench: %d frames: CPU %.3f ms a frame, GPU %.3f ms a frame (%d timed), %u strands round you, "
            "%u drawn\n",
            bench.frames,
            bench.cpuMs / za::max(bench.frames, 1),
            state.gpuSamples > 0 ? state.gpuMs / za::max(bench.frames, 1) : 0.0,
            state.gpuSamples,
            state.liveStrands,
            state.stats.drawnStrands);
    }
}

// ---- vr_moss_test --------------------------------------------------------------------------------------------

constexpr const char* TEST_NAME    = "vr_moss_test";
constexpr int         TEST_GIVE_UP = 72 * 60;
constexpr int         TEST_SETTLE  = 20;
constexpr int         TEST_FALL    = 90;

enum class Phase : za::U8
{
    None,
    Load,
    Placed,
    Falling,
    Off,
};

struct Test
{
    Phase                  phase{Phase::None};
    testkit::Tally         tally;
    za::Vector<za::String> maps;
    za::SizeT              mapIdx{0};
    int                    frames{0};
    int                    settled{0};
    float                  savedMoss{2.f};
    za::Vector<za::U64>    firstHash; // per map, its first visit's whole hash
    glm::vec3              strand{0.f};
    float                  pieceTop{0.f};
    za::U32                atOnceBefore{0}; // atOnceGrown when the map was ready (the jump's chunks: after it)
};
// seat-shared: one test a client
Test test;

void check(const bool ok, const char* what)
{
    if (test.tally.check(ok, TEST_NAME, what))
    {
        Con_Printf("%s: PASS %s\n", TEST_NAME, what);
    }
}

void testLoad()
{
    test.phase   = Phase::Load;
    test.frames  = 0;
    test.settled = 0;
    Cbuf_AddText(va("map %s\n", test.maps[test.mapIdx].cStr()));
}

void testFinish()
{
    Cvar_SetValueQuick(&vr_moss, test.savedMoss);
    test.tally.verdict(TEST_NAME);
    test.phase = Phase::None;
}

// The strand nearest `p` among the chunks grown now (nullptr if none), and its chunk.
MossInstance* liveStrandNear(const glm::vec3& p, Chunk** chunk)
{
    MossInstance* best = nullptr;
    float         bd   = 1e30f;
    for (Chunk& c : state.chunks)
    {
        for (MossInstance& s : c.strands)
        {
            const glm::vec3 d = glm::vec3{s.rootLen} - p;
            if (glm::dot(d, d) < bd)
            {
                bd     = glm::dot(d, d);
                best   = &s;
                *chunk = &c;
            }
        }
    }
    return best;
}

// The chunks streamed now that differ from the same chunk grown alone here (jobpool: those grown at once on the pool).
[[nodiscard]] za::U32 streamedDiffer()
{
    za::U32 diff = 0;
    for (const Chunk& c : state.chunks)
    {
        growChunk(c.key, state.grow);
        diff += hashStrands(state.grow) == c.hash ? 0u : 1u;
    }
    return diff;
}

void testMapReady()
{
    const char* map     = test.maps[test.mapIdx].cStr();
    const bool  revisit = test.mapIdx >= 2;
    // Every strand of the whole map: on a face looking down of a texture that grows, under it in open air, its tip too
    za::U32 bad = 0, total = 0;
    for (const auto& [key, list] : state.chunkFaces)
    {
        growChunk(key, state.grow, &state.growFace);
        for (za::SizeT i = 0; i < state.grow.size(); ++i)
        {
            const MossInstance& s = state.grow[i];
            const Face&         f = state.faces[static_cast<za::SizeT>(state.growFace[i])];
            const glm::vec3     root{s.rootLen};
            const float         off = glm::dot(f.n, root) - f.dist;
            const bool ok = f.n.z <= MIN_DOWN && state.kinds[static_cast<za::SizeT>(f.kind)].grows && off > 0.f &&
                            off < 1.f && openAir(root) && openAir(root - glm::vec3{0.f, 0.f, s.rootLen.w}) &&
                            s.rootLen.w >= 2.f;
            bad += ok ? 0u : 1u;
            ++total;
        }
    }
    if (test.mapIdx > 0)
    {
        // gemrev2 2.7: the last map's shot pushers (its test's shotLine) gone, not pushing here once the clock got there
        check(gusts.made == 0 && gusts.at[0].w == 0.f,
              va("%s: the last map's shot pushers gone (%u made since the map)", map, gusts.made));
    }
    check(total > 0, va("%s: strands grown (%u)", map, total));
    check(bad == 0, va("%s: every strand under a face looking down, in open air to its tip (%u bad)", map, bad));
    const Whole a = growWhole();
    const Whole b = growWhole();
    check(a.hash == b.hash && a.strands == b.strands,
          va("%s: grown twice, the same (%016llx)", map, static_cast<unsigned long long>(a.hash)));
    Con_Printf("%s: %s hash %016llx, %u strands, %u chunks\n",
               TEST_NAME,
               map,
               static_cast<unsigned long long>(a.hash),
               a.strands,
               a.chunks);
    // The chunks streamed round you: each the same as grown alone
    const za::U32 diff = streamedDiffer();
    check(!state.chunks.empty() && diff == 0,
          va("%s: %d chunks streamed round you, each as grown alone (%u differ)",
             map,
             static_cast<int>(state.chunks.size()),
             diff));
    {
        // jobpool2: every chunk of the map grown in parts on the job pool, each the same as grown whole
        za::U32 partsDiffer = 0, withMoss = 0;
        for (const auto& [key, list] : state.chunkFaces)
        {
            growInParts(&key, 1, state.ahead);
            growChunk(key, state.grow);
            partsDiffer += hashStrands(state.ahead[0]) == hashStrands(state.grow) &&
                                   state.ahead[0].size() == state.grow.size()
                               ? 0u
                               : 1u;
            withMoss += state.grow.empty() ? 0u : 1u;
        }
        check(partsDiffer == 0 && withMoss > 0,
              va("%s: every chunk grown in parts on the job pool as grown whole (%u with moss, %u differ)",
                 map,
                 withMoss,
                 partsDiffer));
    }
    if (revisit)
    {
        check(a.hash == test.firstHash[0], va("%s again: the same strands as its first load", map));
    }
    else
    {
        test.firstHash.pushBack(a.hash);
    }
    if (test.mapIdx == 0)
    {
        // (as after a teleport: every chunk dropped, so those within STREAM_NOW of where you are put are grown at once,
        // on the job pool: testPlaced checks them)
        for (za::SizeT i = state.chunks.size(); i-- > 0;)
        {
            freeChunk(i);
        }
        test.atOnceBefore = atOnceGrown;
        // Placed by the densest moss: drawn, pushed, cut, burnt
        if (!gotoStrand(0, &test.strand))
        {
            check(false, va("%s: a place by the moss to stand", map));
            ++test.mapIdx;
            testLoad();
            return;
        }
        test.phase   = Phase::Placed;
        test.frames  = 0;
        test.settled = 0;
        return;
    }
    ++test.mapIdx;
    if (test.mapIdx < test.maps.size())
    {
        testLoad();
        return;
    }
    // Off: everything freed, nothing drawn
    Cvar_SetValueQuick(&vr_moss, 0.f);
    test.phase  = Phase::Off;
    test.frames = 0;
}

void testPlaced()
{
    const char* map = test.maps[test.mapIdx].cStr();
    // jobpool: the chunks round the place you were put (a teleport: those within STREAM_NOW grown at once on the job
    // pool), each the same as grown alone
    const za::U32 diff = streamedDiffer();
    check(atOnceGrown > test.atOnceBefore && diff == 0,
          va("%s: after the jump %d chunks round you (%u grown at once on the job pool), each as grown alone (%u differ)",
             map,
             static_cast<int>(state.chunks.size()),
             atOnceGrown - test.atOnceBefore,
             diff));
    check(state.stats.drawnStrands > 0,
          va("%s: strands drawn by the moss (%u in %u chunks)", map, state.stats.drawnStrands, state.stats.drawnChunks));
    if (state.anyQuery)
    {
        check(state.probeSeen, va("%s: the moss reached the eye image (samples passed)", map));
    }
    // Pushed: a body by a strand moves it (the shader's push, on the CPU)
    Chunk*        chunk = nullptr;
    MossInstance* s     = liveStrandNear(test.strand, &chunk);
    check(s != nullptr, "a strand grown where you stand");
    if (!s)
    {
        return;
    }
    // (the pushers gathered: you at least, with moss round you)
    check(state.stats.pushers > 0, va("pushers gathered by the moss (%u)", state.stats.pushers));
    // ... and a thing the client made to draw a part of a body is none, the same one of the map's own is
    if (cl_numvisedicts < MAX_VISEDICTS && cl.viewentity > 0)
    {
        const glm::vec3 eye{r_refdef.vieworg[0], r_refdef.vieworg[1], r_refdef.vieworg[2]};
        entity_t        made{};
        made.model          = cl_entities[cl.viewentity].model;
        made.origin[0]      = eye.x + 80.f;
        made.origin[1]      = eye.y;
        made.origin[2]      = eye.z;
        entity_t&      slot = cl_static_entities[MAX_STATIC_ENTITIES - 1];
        const entity_t kept = slot;
        slot                = made;
        const auto with     = [&eye](entity_t* e)
        {
            cl_visedicts[cl_numvisedicts] = e;
            cl_numvisedicts += e ? 1 : 0;
            gatherPushers(seat::currentCtx(eye));
            cl_numvisedicts -= e ? 1 : 0;
            return static_cast<int>(pusherCands.size());
        };
        const int none     = with(nullptr);
        const int client   = with(&made);
        const int ofTheMap = with(&slot);
        slot               = kept;
        check(made.model && client == none && ofTheMap == none + 1,
              va("a client-made part pushes no moss (%d pushers, %d with it), a map's entity does (%d)", none, client, ofTheMap));
    }
    // Cut: a blade across it at its middle
    const glm::vec3 root{s->rootLen};
    const float     mid     = root.z - s->rootLen.w * 0.5f;
    const za::U32   uploads = state.stats.uploads;
    const int       pieces  = state.pieceCount;
    const int       cuts    = cutAlong(glm::vec3{root.x - 10.f, root.y - 3.f, mid},
                                       glm::vec3{root.x + 10.f, root.y + 3.f, mid},
                                       glm::vec3{0.f, 300.f, 0.f});
    s                       = liveStrandNear(test.strand, &chunk);
    check(cuts >= 1 && s->state.x > 0.3f && s->state.x < 0.7f,
          va("a blade across a strand's middle cuts it there (%d cut, %.2f of it left)", cuts, s->state.x));
    check(state.pieceCount > pieces && state.stats.uploads > uploads, "its piece falls, its chunk sent again");
    test.pieceTop = state.pieceCount > 0 ? state.pieces[state.pieceCount - 1].inst.rootLen.z : 0.f;
    // Burnt: a flame at its root chars it, one far away nothing; grown again, the burn stays
    auto farBurnt = [&]
    {
        za::U32 n = 0;
        for (const Chunk& c : state.chunks)
        {
            for (const MossInstance& o : c.strands)
            {
                n += (o.state.y > 0.f && glm::length(glm::vec3{o.rootLen} - root) > 80.f) ? 1u : 0u;
            }
        }
        return n;
    };
    const za::U32 farBefore = farBurnt(); // (the torches' flames burn what is over them too)
    const int     burnt     = burnAt(root - glm::vec3{0.f, 0.f, 4.f}, 24.f);
    s                       = liveStrandNear(test.strand, &chunk);
    check(burnt > 0 && s->state.y > 0.9f, va("a burn at its root chars it (%d burnt, %.2f)", burnt, s->state.y));
    const za::U32 farAfter = farBurnt();
    // burncost: the Burning Glow. On: the strand is alight (its fire has a start: state.z). At 0: another strand,
    // far from this burn, is charred at once and never alight.
    {
        const float glow = vr_burnfx_glow.value;
        check(glow <= 0.f || s->state.z > -50.f,
              va("Burning Glow %g: the burnt strand is alight (its fire starts at %.2f)", glow, s->state.z));
        Chunk*    oc = nullptr;
        za::SizeT oi = 0;
        for (Chunk& c : state.chunks)
        {
            for (za::SizeT k = 0; k < c.strands.size() && !oc; ++k)
            {
                const MossInstance& o = c.strands[k];
                if (o.state.y <= 0.f && o.state.x > 0.f && glm::length(glm::vec3{o.rootLen} - root) > 160.f)
                {
                    oc = &c;
                    oi = k;
                }
            }
        }
        if (oc)
        {
            Cvar_SetValueQuick(&vr_burnfx_glow, 0.f);
            const int           alightBefore = fireInfo().alight;
            const int           n = burnAt(glm::vec3{oc->strands[oi].rootLen} - glm::vec3{0.f, 0.f, 4.f}, 24.f, false);
            const MossInstance& o = oc->strands[oi];
            check(n > 0 && o.state.y > 0.9f && o.state.z <= -50.f && fireInfo().alight == 0,
                  va("Burning Glow 0: a burn chars a strand at once, none alight (%d burnt, %.2f, fire's start %.0f; %d alight before, %d now)",
                     n,
                     o.state.y,
                     o.state.z,
                     alightBefore,
                     fireInfo().alight));
            Cvar_SetValueQuick(&vr_burnfx_glow, glow);
        }
        else
        {
            check(false, "an unburnt strand 160 units off to try Burning Glow 0 at");
        }
    }
    check(farAfter == farBefore,
          va("strands 80 units away unburnt by it (%u burnt before, %u after)", farBefore, farAfter));
    // cutburn: the one hot query (vr_hotsources.cpp) under a strand: the flamethrower's flame, a taken torch alight, a
    // flare, a lava nail each char it (a strand 60 units from the others tried, unburnt; a plain nail nothing)
    {
        struct HotCase
        {
            const char* model;
            int         frame;
            bool        burns;
            bool        beside{false}; // its foot by the root, not under the tip (a torch held up beside a lip)
        };
        const HotCase         cases[] = {{"progs/s_burst_flame.spr", 0, true},
                                         {"progs/vrtorch.mdl", 12, true},
                                         {"progs/vrtorch.mdl", 16, true, true},
                                         {"progs/vr_flare.mdl", 0, true},
                                         {"progs/lspike.mdl", 0, true},
                                         {"progs/spike.mdl", 0, false}};
        za::Vector<glm::vec3> used;
        used.pushBack(root);
        for (const HotCase& c : cases)
        {
            const MossInstance* pick = nullptr;
            for (const Chunk& ch : state.chunks)
            {
                for (const MossInstance& o : ch.strands)
                {
                    bool apart = o.state.y == 0.f && o.state.x > 0.9f && o.rootLen.w > 8.f;
                    for (za::SizeT i = 0; i < used.size() && apart; ++i)
                    {
                        apart = glm::length(glm::vec3{o.rootLen} - used[i]) > 60.f;
                    }
                    pick = !pick && apart ? &o : pick;
                }
            }
            if (!pick)
            {
                check(false, va("a strand to try %s under", c.model));
                continue;
            }
            const glm::vec3 r0 = glm::vec3{pick->rootLen};
            used.pushBack(r0);
            hot::testClear();
            hot::testAdd(c.model,
                         c.beside ? r0 + glm::vec3{7.f, 0.f, 3.f} : r0 - glm::vec3{0.f, 0.f, pick->rootLen.w + 4.f},
                         c.frame);
            (void)burnHot(hot::gatherAt(cl.time), true);
            float burnt = 0.f;
            for (const Chunk& ch : state.chunks)
            {
                for (const MossInstance& o : ch.strands)
                {
                    burnt = glm::length(glm::vec3{o.rootLen} - r0) < 0.01f ? za::max(burnt, o.state.y) : burnt;
                }
            }
            check(c.burns ? burnt > 0.5f : burnt == 0.f,
                  va("%s (%s) %s a strand: %s (%.2f)",
                     c.model,
                     hot::kindName(hot::kindOf(c.model)),
                     c.beside ? "beside the root of" : "under",
                     c.burns ? "chars it" : "nothing",
                     burnt));
        }
        hot::testClear();
    }
    {
        // cutburn: a shot's line through the moss flicks it (short-lived pushers along it); one far off nothing
        const glm::vec3 mid0  = root - glm::vec3{0.f, 0.f, 6.f};
        const za::U32   made0 = gusts.made;
        const int       near  = shotLine(mid0 - glm::vec3{60.f, 0.f, 0.f}, mid0 + glm::vec3{60.f, 0.f, 0.f});
        const int       far   = shotLine(mid0 + glm::vec3{-60.f, 0.f, 3000.f}, mid0 + glm::vec3{60.f, 0.f, 3000.f});
        check(near > 0 && far == 0 && gusts.made == made0 + static_cast<za::U32>(near),
              va("a shot's line through the moss flicks it (%d pushers along it), one far off nothing (%d)", near, far));
    }
    s                  = liveStrandNear(test.strand, &chunk);
    const ChunkKey key = chunk->key;
    freeChunk(static_cast<za::SizeT>(chunk - state.chunks.data()));
    makeChunk(key);
    s = liveStrandNear(test.strand, &chunk);
    check(s && s->state.y > 0.9f, "its chunk grown again, the burn stays");
    test.phase  = Phase::Falling;
    test.frames = 0;
}

void testFrame_()
{
    if (test.phase == Phase::None)
    {
        return;
    }
    const bool inGame = cls.state == ca_connected && cls.signon == SIGNONS && cl.worldmodel;
    if (++test.frames > TEST_GIVE_UP)
    {
        check(false, va("step %d timed out", static_cast<int>(test.phase)));
        testFinish();
        return;
    }
    switch (test.phase)
    {
        case Phase::Load:
        {
            const bool onMap = inGame && !q_strcasecmp(cl.mapname, test.maps[test.mapIdx].cStr()) &&
                               state.model == cl.worldmodel && state.worldGen == worldGeneration();
            test.settled     = onMap ? test.settled + 1 : 0;
            if (test.settled >= TEST_SETTLE)
            {
                testMapReady();
            }
            break;
        }
        case Phase::Placed:
        {
            const entity_t& pe = cl_entities[cl.viewentity];
            const glm::vec2 d{pe.origin[0] - test.strand.x, pe.origin[1] - test.strand.y};
            test.settled = inGame && glm::dot(d, d) < 120.f * 120.f ? test.settled + 1 : 0;
            if (test.settled == TEST_SETTLE)
            {
                state.probeFrames = 4;
                state.probeSeen   = false;
            }
            if (test.settled > TEST_SETTLE && state.probeFrames == 0)
            {
                testPlaced();
            }
            break;
        }
        case Phase::Falling:
            if (test.frames >= TEST_FALL)
            {
                const bool fell = state.pieceCount > 0 &&
                                  state.pieces[state.pieceCount - 1].inst.rootLen.z < test.pieceTop - 4.f;
                check(fell,
                      va("the cut piece fell (%.1f below where it was cut)",
                         state.pieceCount > 0 ? test.pieceTop - state.pieces[state.pieceCount - 1].inst.rootLen.z : 0.f));
                ++test.mapIdx;
                testLoad();
            }
            break;
        case Phase::Off:
            if (test.frames == 1)
            {
                state.stats.draws = 0;
            }
            if (test.frames >= 4)
            {
                check(state.chunks.empty() && state.liveStrands == 0 && state.stats.draws == 0,
                      va("Hanging Moss Off: nothing kept, nothing drawn (%d chunks, %u draws)",
                         static_cast<int>(state.chunks.size()),
                         state.stats.draws));
                testFinish();
            }
            break;
        default:
            break;
    }
}

void test_f()
{
    test           = Test{};
    test.savedMoss = vr_moss.value;
    Cvar_SetValueQuick(&vr_moss, 2.f);
    const char* a = Cmd_Argc() > 1 ? Cmd_Argv(1) : "e1m3";
    const char* b = Cmd_Argc() > 2 ? Cmd_Argv(2) : "e1m4";
    test.maps.pushBack(za::String{a});
    test.maps.pushBack(za::String{b});
    test.maps.pushBack(za::String{a});
    test.mapIdx = 0;
    Con_Printf("%s: %s, %s, %s again\n", TEST_NAME, a, b, a);
    testLoad();
}

} // namespace

void init()
{
    Cmd_AddCommand("vr_moss_info", info_f);
    Cmd_AddCommand("vr_moss_goto", goto_f);
    Cmd_AddCommand("vr_moss_mark", mark_f);
    Cmd_AddCommand("vr_moss_marks_reload", [] { marksLoad(); });
    Cmd_AddCommand("vr_moss_burn_here", burnHere_f);
    Cmd_AddCommand("vr_moss_fire_info", fireInfo_f); // (burncost: the burnt strands as numbers, mp_mossfire)
    Cmd_AddCommand("vr_moss_near", near_f);
    Cmd_AddCommand("vr_moss_bench", bench_f);
    Cmd_AddCommand("vr_moss_test", test_f);
}

void shutdown()
{
    releaseAll();
    state.model = nullptr;
    if (state.gpuQuery)
    {
        GL_DeleteQueriesFunc(1, &state.gpuQuery);
        state.gpuQuery = 0;
    }
    if (state.anyQuery)
    {
        GL_DeleteQueriesFunc(1, &state.anyQuery);
        state.anyQuery = 0;
    }
}

void testFrame()
{
    testFrame_();
}

// Server only. Reuse the two scratch arrays, never stream chunks or sample renderer colours.
// Test the overhead face only, bounding work even on abnormally large custom maps.
bool serverContact(qmodel_t* world, const char* mapName, const glm::vec3& at, const glm::vec3& source, float radius)
{
    const auto* s = physsound::surfaceOnSegment(world, at, at + glm::vec3{0.f, 0.f, 256.f});
    if (!s || !s->plane || s->numedges > 64 ||
        (s->flags & (SURF_DRAWSKY | SURF_DRAWTURB | SURF_DRAWTILED | SURF_DRAWBACKGROUND)))
        return false;
    const glm::vec3 n  = grass::surf::outwardNormal(s);
    const auto*     tx = grass::surf::texture(world, s);
    if (n.z > MIN_DOWN || !tx || tx->type == TEXTYPE_SKY || TEXTYPE_ISLIQUID(tx->type) || tx->type == TEXTYPE_CUTOUT)
        return false;
    const auto tk = resolveKind(tx);
    if (!tk.grows)
        return false;
    Face&   f = serverFace;
    za::U32 planeKey;
    if (!seedFace(f, world, s, tx, static_cast<int>(s - world->surfaces), n, static_cast<za::U32>(debris::hashString(mapName)), planeKey))
        return false;
    const za::SizeT count = f.poly.size();
    f.lip.resize(count);
    for (za::SizeT e = 0; e < count; ++e)
    {
        const glm::vec3 a = f.poly[e], b = f.poly[(e + 1) % count];
        const glm::vec3 out = -glm::cross(n, b - a) * f.wind;
        f.lip[e]            = 0.f;
        if (glm::length(out) < 1e-4f || glm::length(b - a) < 2.f)
            continue;
        const glm::vec3 past  = (a + b) * 0.5f + glm::normalize(out) * 2.f;
        const auto*     other = physsound::surfaceOnSegment(world, past + n, past - n);
        if (other && other->plane == s->plane)
            continue;
        f.lip[e] = contentsAt(past + n * 1.5f, world) == CONTENTS_EMPTY ? 1.f : 0.5f;
    }
    // Server growth follows the medium preset independent of local rendering,
    // including the host's streaming budgets and density overrides.
    constexpr Shape
        placement{.level = 1, .density = 1.f, .length = 1.f, .spacing = 14.f, .edge = 28.f, .inner = 0.05f, .roots = 1.f};
    ServerProbe              query{world, f, tk, placement, at, source, radius};
    za::Vector<MossInstance> ignored;
    FacePart                 part;
    part.jTo = 512;
    growFacePart({}, 0, part, 1, ignored, nullptr, &query);
    return query.found;
}

void burn(const glm::vec3& pos, const float radius)
{
    if (vr_moss_burn.value != 0.f)
    {
        (void)burnAt(pos, radius);
    }
}

int shotLine(const glm::vec3& from, const glm::vec3& to)
{
    const float len = glm::length(to - from);
    if (state.chunks.empty() || len < 1.f)
    {
        return 0;
    }
    const glm::vec3 dir   = (to - from) / len;
    const int       steps = za::min(static_cast<int>(len / 12.f), 512);
    int             made  = 0;
    for (int i = 0; i <= steps && made < GUST_MOST / 2; ++i)
    {
        const glm::vec3 p = from + dir * (static_cast<float>(i) * 12.f);
        if (!nearMoss(p - glm::vec3{GUST_RADIUS}, p + glm::vec3{GUST_RADIUS}))
        {
            continue;
        }
        gusts.at[gusts.next] = glm::vec4{p, static_cast<float>(cl.time)};
        gusts.next           = (gusts.next + 1) % GUST_MOST;
        ++gusts.made;
        ++made;
    }
    return made;
}

za::U32 gustsMade()
{
    return gusts.made;
}

za::U32 carvedStrandsDropped()
{
    return carvedStrands;
}

void strandsNear(const glm::vec3& p, float r, int& all, int& shown, glm::vec3* first)
{
    all   = 0;
    shown = 0;
    for (const Chunk& c : state.chunks)
    {
        for (const MossInstance& s : c.strands)
        {
            if (glm::distance(glm::vec3{s.rootLen}, p) > r)
            {
                continue;
            }
            if (first && all == 0)
            {
                *first = glm::vec3{s.rootLen};
            }
            all++;
            shown += s.state.x > 0.f ? 1 : 0;
        }
    }
}

bool pickStrand(const glm::vec3& from, bool (*ok)(const glm::vec3& at), glm::vec3& root, float& length)
{
    float best = 1e30f;
    for (const Chunk& c : state.chunks)
    {
        for (const MossInstance& s : c.strands)
        {
            const glm::vec3 r{s.rootLen};
            const float     d = glm::distance(r, from);
            if (d < best && s.state.y == 0.f && s.state.x > 0.9f && s.rootLen.w > 10.f &&
                ok(r - glm::vec3{0.f, 0.f, s.rootLen.w * 0.5f}))
            {
                best   = d;
                root   = r;
                length = s.rootLen.w;
            }
        }
    }
    return best < 1e30f;
}

burnfx::SeatDraw seatDraw(const SeatCtx& ctx)
{
    burnfx::SeatDraw d = seatDraws.get(ctx);
    d.alight           = fireInfo().alight;
    return d;
}

float strandBurn(const glm::vec3& root)
{
    float burnt = 0.f;
    for (const Chunk& c : state.chunks)
    {
        for (const MossInstance& s : c.strands)
        {
            burnt = glm::distance(glm::vec3{s.rootLen}, root) < 0.01f ? za::max(burnt, s.state.y) : burnt;
        }
    }
    return burnt;
}

// ---- savefx: the burns and cuts in a saved game ---------------------------------------------------------------------
//
// u32 burns, each: pos (3 f32), radius, time (cl.time); u32 chunks with cuts, each: i32 cx, i32 cy, u64 the strands'
// hash, u32 cuts, each: u32 the strand's index, f32 the share left.

void saveFx(savefx::Writer& w)
{
    w.u32(static_cast<za::U32>(state.burns.size()));
    for (const Burn& b : state.burns)
    {
        w.f32(b.pos.x);
        w.f32(b.pos.y);
        w.f32(b.pos.z);
        w.f32(b.radius);
        w.f32(b.time);
    }
    za::U32 chunks = 0;
    for (const auto& [key, kept] : state.cutsKept)
    {
        chunks += kept.cuts.empty() ? 0u : 1u;
    }
    w.u32(chunks);
    for (const auto& [key, kept] : state.cutsKept)
    {
        if (kept.cuts.empty())
        {
            continue;
        }
        w.i32(key.cx);
        w.i32(key.cy);
        w.u64(kept.hash);
        w.u32(static_cast<za::U32>(kept.cuts.size()));
        for (const StrandCut& s : kept.cuts)
        {
            w.u32(s.index);
            w.f32(s.left);
        }
    }
}

bool loadFx(savefx::Reader& r, const float shift)
{
    const za::U32 burns = r.u32();
    if (!r.ok || burns > static_cast<za::U32>(MAX_BURNS))
    {
        return false;
    }
    for (za::U32 i = 0; i < burns && r.ok; ++i)
    {
        Burn b;
        b.pos.x  = r.f32();
        b.pos.y  = r.f32();
        b.pos.z  = r.f32();
        b.radius = r.f32();
        b.time   = r.f32() + shift;
        state.burns.pushBack(b);
    }
    const za::U32 chunks = r.u32();
    if (!r.ok || chunks > 65536u)
    {
        return false;
    }
    for (za::U32 i = 0; i < chunks && r.ok; ++i)
    {
        const ChunkKey key{r.i32(), r.i32()};
        KeptCuts&      k = state.cutsKept[key];
        k.hash           = r.u64();
        const za::U32 n  = r.u32();
        if (!r.ok || n > 1000000u)
        {
            return false;
        }
        k.cuts.clear();
        for (za::U32 j = 0; j < n && r.ok; ++j) // (a truncated save: stopped at its end, not n junk cuts)
        {
            const za::U32 index = r.u32();
            const float   left  = r.f32();
            k.cuts.pushBack(StrandCut{index, za::clamp(left, 0.f, 1.f)});
        }
    }
    return r.ok;
}

za::U64 savedHash()
{
    za::Vector<za::U64> parts;
    for (const Burn& b : state.burns)
    {
        parts.pushBack(hashU32(static_cast<za::U32>(za::floor(b.pos.x * 8.f + 0.5f)) * 3u ^
                               static_cast<za::U32>(za::floor(b.pos.y * 8.f + 0.5f)) * 5u ^
                               static_cast<za::U32>(za::floor(b.pos.z * 8.f + 0.5f)) * 7u ^
                               static_cast<za::U32>(za::floor(b.radius * 8.f + 0.5f))));
    }
    for (const auto& [key, kept] : state.cutsKept)
    {
        for (const StrandCut& s : kept.cuts)
        {
            parts.pushBack((ChunkKeyHash{}(key) ^ kept.hash) * 31u +
                           hashU32(s.index * 2654435761u ^ static_cast<za::U32>(s.left * 4096.f + 0.5f)));
        }
    }
    za::quickSort(parts.begin(), parts.end(), [](const za::U64 a, const za::U64 b) { return a < b; });
    za::U64 h = 1469598103934665603ull;
    for (const za::U64 v : parts)
    {
        h = (h ^ v) * 1099511628211ull;
    }
    return h;
}

za::U32 cutStrandsLive()
{
    za::U32 n = 0;
    for (const Chunk& c : state.chunks)
    {
        for (const MossInstance& s : c.strands)
        {
            n += s.state.x < 0.999f ? 1u : 0u;
        }
    }
    return n;
}

int testDamage(const int burns, const int cuts)
{
    int burnt = 0, cut = 0;
    for (Chunk& c : state.chunks)
    {
        for (za::SizeT i = 0; i < c.strands.size() && (cut < cuts || burnt < burns); i += 7)
        {
            const MossInstance& s = c.strands[i];
            const glm::vec3     root{s.rootLen};
            if (cut < cuts && s.state.x >= 1.f)
            {
                // (a blade across the strand's middle)
                const glm::vec3 mid = root - glm::vec3{0.f, 0.f, s.rootLen.w * 0.5f * (1.f - 0.55f * s.state.y)};
                cut += cutAlong(mid - glm::vec3{4.f, 0.f, 0.f}, mid + glm::vec3{4.f, 0.f, 0.f}, glm::vec3{0.f}) > 0 ? 1 : 0;
            }
            else if (burnt < burns)
            {
                burnt += burnAt(root, 20.f) > 0 ? 1 : 0;
            }
        }
    }
    return burnt + cut;
}

void draw()
{
    grass::grasshands::alsoWanted(vr_moss.value != 0.f);
    if (vr_moss.value == 0.f || !cl.worldmodel || !glprogs.moss)
    {
        if (state.model)
        {
            releaseAll(); // (Off: nothing kept)
            state.model = nullptr;
            state.burns.clear();
            state.cutsKept.clear();
            gusts = Gusts{};
        }
        return;
    }
    if (VR_StereoSinglePhase() == 1)
    {
        return; // (drawn in each eye's own view after the multiview pass, as the grass)
    }
    const double t0 = Sys_DoubleTime();
    if (!state.marksLoaded)
    {
        marksLoad(); // (before the shape: its generation is in it)
    }
    if (state.model != cl.worldmodel || state.worldGen != worldGeneration() || q_strcasecmp(state.mapName, cl.mapname) != 0)
    {
        state.burns.clear();
        state.cutsKept.clear();
        gusts = Gusts{}; // (gemrev2 2.7: the last map's, stamped with its cl.time, pushed here once the clock got there)
        float          shift = 0.f;
        savefx::Reader saved = savefx::take(savefx::Section::Moss, cl.mapname, shift); // (a loaded game's: savefx)
        if (saved.ok && !loadFx(saved, shift))
        {
            Con_Printf("vr_moss: the saved game's burns and cuts are cut short: not kept\n");
            state.burns.clear();
            state.cutsKept.clear();
        }
        indexWorld(cl.worldmodel);
    }
    else if (!(state.shape == currentShape()))
    {
        indexWorld(cl.worldmodel); // (a setting changed: grown again, the burns kept)
    }
    const glm::vec3 camPos{r_refdef.vieworg[0], r_refdef.vieworg[1], r_refdef.vieworg[2]};
    const SeatCtx   ctx   = seat::currentCtx(portals::cameraOrigin());
    const bool      first = state.streamFrame != host_framecount;
    if (state.views.get(ctx).streamFrame != host_framecount)
    {
        state.streamFrame                = host_framecount;
        state.views.get(ctx).streamFrame = host_framecount;
        if (first)
        {
            aimFrame();
            carveRefresh();
        }
        const bool all = state.streamAll || state.streamAllFrame == host_framecount;
        if (state.streamAll)
        {
            state.streamAll      = false;
            state.streamAllFrame = host_framecount;
        }
        {
            QVR_TRACY_SCOPE(tracyStream, "moss stream"); // (profiling builds, perf2)
            stream(ctx, all);                            // (a gate's view drawn first: its camera's, seatviews)
        }
        QVR_TRACY_SCOPE(tracyUpdate, "moss update");
        update(ctx, first);
    }
    if (state.liveStrands == 0 && state.pieceCount == 0)
    {
        state.stats.drawnChunks = state.stats.drawnStrands = 0;
        benchFrame((Sys_DoubleTime() - t0) * 1000.0);
        return;
    }
    QVR_GPU_PROFILE("vr moss");
    const double t1    = Sys_DoubleTime();
    bool         timed = false;
    if (TIMER_TARGET && bench.left > 0)
    {
        if (!state.gpuQuery)
        {
            GL_GenQueriesFunc(1, &state.gpuQuery);
        }
        else if (state.gpuPending)
        {
            GLuint       ns = 0;
            const double w0 = Sys_DoubleTime();
            GL_GetQueryObjectuivFunc(state.gpuQuery, GL_QUERY_RESULT, &ns);
            state.stallMs = (Sys_DoubleTime() - w0) * 1000.0;
            state.gpuMs += static_cast<double>(ns) * 1e-6;
            ++state.gpuSamples;
            state.gpuPending = false;
        }
        GL_BeginQueryFunc(TIMER_TARGET, state.gpuQuery);
        timed = true;
    }
    const bool probe = state.probeFrames > 0;
    if (probe)
    {
        if (!state.anyQuery)
        {
            GL_GenQueriesFunc(1, &state.anyQuery);
        }
        GL_BeginQueryFunc(GL_ANY_SAMPLES_PASSED, state.anyQuery);
    }

    GLuint     uboBuf  = 0;
    GLbyte*    uboOfs  = nullptr;
    const Ubo& viewUbo = state.views.get(ctx).ubo;
    GL_Upload(GL_UNIFORM_BUFFER, &viewUbo, sizeof(viewUbo), &uboBuf, &uboOfs);
    GL_BindBufferRange(GL_UNIFORM_BUFFER, 2, uboBuf, reinterpret_cast<GLintptr>(uboOfs), sizeof(viewUbo));
    GL_UseProgram(glprogs.moss);
    GL_SetState(GLS_BLEND_OPAQUE | GLS_CULL_NONE | GLS_ATTRIBS(ATTRIBS) | GLS_INSTANCED_ATTRIBS(ATTRIBS));
    const GLsizei verts    = static_cast<GLsizei>((LEVEL_SEGMENTS[levelIndex()] + 1) * 2);
    const float   maxDist  = drawDistance();
    const float   maxDist2 = maxDist * maxDist;
    za::U32       chunks = 0, strands = 0;
    for (const Chunk& c : state.chunks)
    {
        if (c.strands.empty() || !c.vbo)
        {
            continue;
        }
        const glm::vec3 diff = glm::clamp(camPos, c.mins, c.maxs) - camPos;
        vec3_t          mins{c.mins.x, c.mins.y, c.mins.z};
        vec3_t          maxs{c.maxs.x, c.maxs.y, c.maxs.z};
        if (glm::dot(diff, diff) > maxDist2 || R_CullBox(mins, maxs))
        {
            continue;
        }
        bindStrands(c.vbo, 0);
        GL_DrawArraysInstancedFunc(GL_TRIANGLE_STRIP, 0, verts, static_cast<GLsizei>(c.strands.size()));
        ++chunks;
        strands += static_cast<za::U32>(c.strands.size());
        ++state.stats.draws;
    }
    if (state.pieceCount > 0)
    {
        MossInstance packed[MAX_PIECES];
        for (int i = 0; i < state.pieceCount; ++i)
        {
            packed[i] = state.pieces[i].inst;
        }
        GLuint  buf = 0;
        GLbyte* ofs = nullptr;
        GL_Upload(GL_ARRAY_BUFFER, packed, sizeof(MossInstance) * static_cast<za::SizeT>(state.pieceCount), &buf, &ofs);
        bindStrands(buf, reinterpret_cast<GLintptr>(ofs));
        GL_DrawArraysInstancedFunc(GL_TRIANGLE_STRIP, 0, verts, static_cast<GLsizei>(state.pieceCount));
        ++state.stats.draws;
    }
    if (probe)
    {
        GL_EndQueryFunc(GL_ANY_SAMPLES_PASSED);
        GLuint any = 0;
        GL_GetQueryObjectuivFunc(state.anyQuery, GL_QUERY_RESULT, &any);
        state.probeSeen = state.probeSeen || any != 0;
        --state.probeFrames;
    }
    if (timed)
    {
        GL_EndQueryFunc(TIMER_TARGET);
        state.gpuPending = true;
    }
    state.stats.drawnChunks  = chunks;
    state.stats.drawnStrands = strands;
    // (burncost: this seat's view's draw, for vr_burnfx_seats_test)
    seatDraws.get(
        ctx) = burnfx::SeatDraw{host_framecount, static_cast<float>(ctx.client().time), static_cast<int>(strands), 0};
    state.stats.drawMs = (Sys_DoubleTime() - t1) * 1000.0;
    benchFrame((Sys_DoubleTime() - t0) * 1000.0 - state.stallMs);
    state.stallMs = 0.0;
}

const char* pageLine(const int line)
{
    if (line == 0)
    {
        if (vr_moss.value == 0.f)
        {
            return "Hanging Moss is off (Options > Display and Graphics).";
        }
        return va("%d faces looking down, %u lips; %u strands round you",
                  static_cast<int>(state.faces.size()),
                  state.stats.lips,
                  state.liveStrands);
    }
    if (line == 1)
    {
        return va("Drawn %u in %u chunks; %.2f ms CPU; %u pushers",
                  state.stats.drawnStrands,
                  state.stats.drawnChunks,
                  state.stats.streamMs + state.stats.updateMs + state.stats.drawMs,
                  state.stats.pushers);
    }
    if (line == 2)
    {
        if (!state.aim.valid)
        {
            return vrActive() ? "Close the menu, point at a ceiling, reopen." : "Close the menu, aim at a ceiling, reopen.";
        }
        for (const TextureKind& k : state.kinds)
        {
            if (k.tex && !q_strcasecmp(k.tex->name, state.aim.name))
            {
                return va("Texture: %s: %s (%s)",
                          state.aim.name,
                          k.grows ? (k.rootShare > 0.5f ? "roots" : "moss") : "nothing",
                          k.why);
            }
        }
        return va("Texture: %s (no face of it looks down here)", state.aim.name);
    }
    return va("File: quakevr/%s, %d marks", marksFile, static_cast<int>(state.marks.size()));
}

TextureMoss mossOf(const char* texture)
{
    const Mark* m = markFor(texture);
    return m && !q_strcasecmp(m->pattern, texture)
               ? TextureMoss{static_cast<int>(m->kind), m->density, m->length}
               : TextureMoss{};
}

bool setMoss(const char* texture, const TextureMoss& m)
{
    return marksWrite(texture, m);
}

void useMarksFile(const char* file)
{
    marksFile = file ? file : MARKS_FILE;
    marksLoad();
}

} // namespace qvr::ambmoss

extern "C" void VR_MossBurn(const vec3_t pos, const float scale)
{
    if (!pos)
    {
        return;
    }
    qvr::ambmoss::burn(glm::vec3{pos[0], pos[1], pos[2]}, za::clamp(qvr::vr_moss_burn_blast.value, 0.f, 512.f) * scale);
}
