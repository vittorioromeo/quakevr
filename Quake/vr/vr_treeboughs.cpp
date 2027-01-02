// vr_treeboughs.cpp -- the trees' boughs pushed, cut and burnt (vr_treeboughs.hpp).

#include "vr_treeboughs.hpp"
#include "vr_geomod_net.hpp"

#include "vr_api_render.h"
#include "vr_burnfx.hpp"
#include "vr_client_scene.hpp"
#include "vr_device.hpp"
#include "vr_framestep.hpp"
#include "vr_geom.hpp"
#include "vr_geomod.hpp"
#include "vr_brush_draw.h"
#include <glm/trigonometric.hpp>
#include "vr_geom_closest.hpp"
#include "vr_grasscut.hpp"
#include "vr_grasshands.hpp"
#include "vr_grasssound.hpp"
#include "vr_growthbodies.hpp"
#include "vr_hash.hpp"
#include "vr_hotsources.hpp"
#include "vr_mem.hpp"
#include "vr_savefx.hpp"
#include "vr_seat.hpp"
#include "vr_seat_ctx.hpp"
#include "vr_treesway.hpp"

#include "Zancle/Base/PtrDiffT.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Ceil.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Exp.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/Floor.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "Zancle/Vocabulary/UniquePtr.hpp"

#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/mat3x3.hpp>
#include <glm/matrix.hpp>
#include <glm/vec2.hpp>
#include <glm/vec4.hpp>

#include "q_stdinc.h"
#include "client.h"
#include "console.h"
#include "gl_model.h"
#include "glquake.h"
#include "r_passes.h"
#include "render.h"
#include "sys.h"

#include "cvars/vr_cvars_misc_g.hpp"
#include "tunables/vr_tunables_misc_t.hpp"

namespace qvr::treeboughs
{
namespace
{

constexpr float REACH_HALF = 3.5f;  // half a cell, in the world, on the whole
constexpr float NEAR_EYE   = 700.f; // units from the eye: farther trees are not pushed (fires burn on)
constexpr float LARGEST = 400.f; // a "bough" longer than this is something else (a mapper's wall of leaves): left alone
constexpr float TRUNK   = 48.f;  // boughs whose roots are this near across are one tree's
constexpr float MOST_BEND   = 0.9f;
constexpr float MOST_SPEED  = 8.f;    // a bough's swing (its lengths a second)
constexpr float STEP        = 0.014f; // s: the spring's
constexpr float REST_BEND   = 0.003f;
constexpr float REST_SPEED  = 0.012f;
constexpr float BLAST_SPEED = 3.f;   // an impulse of strength 1 right at a bough throws it this fast
constexpr float FLAME_TICK  = 0.1f;  // s between two looks at the flames that stand still
constexpr float SEND_EVERY  = 0.1f;  // s between two uploads of a burning bough's tile
constexpr float JUMP_AGE    = 0.35f; // a cell this far through its fire may light the next bough,
constexpr float JUMP_SHARE  = 0.3f;  // ... this share of the cells do,
constexpr float JUMP_ACROSS = 18.f;  // ... within this many units across
constexpr float JUMP_UP     = 50.f;  // ... this many above
constexpr float JUMP_DOWN   = 10.f;  // ... and this many below
constexpr float BLAZE_FULL  = 160.f; // the cells well alight on one side of the trunk that make most of its light
constexpr float BLAZE_EASE  = 6.f;   // a second: how soon the light follows the fire
constexpr float BLAZE_OUT   = 0.004f;
constexpr float SAVED_LEAD  = 2.f; // s: a saved cell's fire may be this far from its start
constexpr int   SAVED_STEPS = 62;  // ... its age in so many steps (six bits, 0: not burning)
constexpr int   MOST_STEPS  = 16;  // a blade's sweep, from last frame's place to now
constexpr int   ATLAS       = 512; // the texture's side: 32 x 32 tiles
constexpr int   TILES       = ATLAS / SIDE;
constexpr int   MOST        = treesway::MOST_BOUGHS - 1; // (the last number: the boughs that only sway)
constexpr int   UBO_VECS    = 1 + treesway::MOST_BOUGHS * 2;
static_assert(TILES * TILES == treesway::MOST_BOUGHS);

enum Fire : za::U8
{
    Fresh,
    Alight, // from its moment on (Grid::lit; still to come: the front is on its way)
    Burnt,
};
enum Done : za::U8
{
    Told   = 1, // (its crackle and smoke)
    Spread = 2, // it has lit its neighbours
    Jumped = 4, // it has tried the next bough
};

// A bough's cells, made the first time something touches it.
struct Grid
{
    glm::vec3 at[CELLS];  // where each is, at rest
    float     lit[CELLS]; // Alight: the clock when its fire starts
    za::U8    has[CELLS]; // needles there
    za::U8    cut[CELLS];
    za::U8    fire[CELLS];
    za::U8    done[CELLS];
    glm::vec3 colour{0.1f, 0.14f, 0.08f}; // its needles'
    int       opaque{0}, cuts{0}, burnt{0}, alight{0};
    bool      dirty{false}; // its tile is to be sent
    float     nextSend{0.f};

    [[nodiscard]] bool damaged() const
    {
        return cuts + burnt + alight > 0;
    }
};

struct Bough
{
    glm::vec3           root{0.f}, tip{0.f};
    glm::vec3           lo{1e30f}, hi{-1e30f};
    glm::vec2           uvLo{1e30f}, uvHi{-1e30f};
    float               len{0.f};
    int                 tree{-1};  // -1: left alone
    glm::vec3           bend{0.f}; // added to each point's way from the root, in that way's length (the length kept)
    glm::vec3           vel{0.f};
    bool                moving{false};
    bool                detached{};
    za::UniquePtr<Grid> grid;
    za::UniquePtr<Grid> ready; // its cells made at the load (prepare), untouched: `grid` when something first touches it
};

struct Tree
{
    glm::vec3       lo{1e30f}, hi{-1e30f};
    za::Vector<int> boughs;
};

struct FaceOf
{
    int bough, face;
};

struct Crown
{
    za::Vector<int> faces;
    glm::vec3       foot{}, direction{};
    float           age{}, drop{};
    bool            done{};
};

struct State
{
    bool                  sawWorld{};
    za::Vector<Crown>     crowns;
    za::Vector<glvert_t>  falling;
    za::Vector<Bough>     boughs;
    za::Vector<Tree>      trees;
    za::Vector<FaceOf>    faces;     // by bough, in the map's order within each
    za::Vector<int>       faceFirst; // bough i's faces: faces[faceFirst[i] .. faceFirst[i + 1])
    za::Vector<int>       grids;     // the boughs with one
    za::Vector<glm::vec4> numbers;   // the uniform block
    za::Vector<Blaze>     blazes;    // the trees burning now
    float                 clock{0.f};
    float                 nextFlame{0.f};
    double                lastSound{0.0};
    glm::vec3             testAt{0.f}; // (testBody's)
    float                 testRadius{0.f};
    za::SizeT             readyNext{0}; // makeReady's next bough (its cells made a little each frame after the load)
    Stats                 stats;
};
mem::ClientScene<State> scene{"trees' boughs touched"}; // the one map's trees, the same for every local view
[[nodiscard]] State&    state()
{
    return scene.get();
}

struct Gpu
{
    qvk_image tex{};
    bool      ours{false}; // its tiles are this map's (else all zeros to be sent first)
};
mem::Device<Gpu>   device;
[[nodiscard]] Gpu& gpu()
{
    return device;
}

[[nodiscard]] float hash01(const za::U32 a, const za::U32 b)
{
    return static_cast<float>(hashU32(a * 73856093u ^ b * 19349663u) & 0xffffu) * (1.f / 65535.f);
}

[[nodiscard]] glm::vec3 bentAt(const Bough& b, const glm::vec3& p)
{
    const glm::vec3 arm = p - b.root;
    const float     len = glm::length(arm);
    const glm::vec3 to  = arm + b.bend * len;
    return b.root + to * (len / za::max(glm::length(to), 0.001f));
}

// The box a..b, grown by `by`, meets the box lo..hi.
[[nodiscard]] bool meets(const glm::vec3& a, const glm::vec3& b, const float by, const glm::vec3& lo, const glm::vec3& hi)
{
    return a.x - by <= hi.x && b.x + by >= lo.x && a.y - by <= hi.y && b.y + by >= lo.y && a.z - by <= hi.z &&
           b.z + by >= lo.z;
}

// The segment from..to meets the box lo..hi grown by `by`.
[[nodiscard]] bool lineMeets(const glm::vec3& from, const glm::vec3& to, const float by, const glm::vec3& lo, const glm::vec3& hi)
{
    float           in = 0.f, out = 1.f;
    const glm::vec3 d = to - from;
    for (int k = 0; k < 3; ++k)
    {
        if (za::fabs(d[k]) < 1e-5f)
        {
            if (from[k] < lo[k] - by || from[k] > hi[k] + by)
            {
                return false;
            }
            continue;
        }
        const float a = (lo[k] - by - from[k]) / d[k], b = (hi[k] + by - from[k]) / d[k];
        in  = za::max(in, za::min(a, b));
        out = za::min(out, za::max(a, b));
    }
    return in <= out;
}

// How far a bough's drawn points can be from its box at rest.
[[nodiscard]] float slack(const Bough& b)
{
    return b.moving ? za::min(glm::length(b.bend), MOST_BEND) * b.len : 0.f;
}

// Every bough whose box `boxMeets(lo, hi, by)` accepts (its tree's first).
template <typename Meets, typename Fn>
void boughsMeeting(const Meets& boxMeets, const Fn& fn)
{
    for (const Tree& t : state().trees)
    {
        if (!boxMeets(t.lo, t.hi, 0.f))
        {
            continue;
        }
        for (const int i : t.boughs)
        {
            Bough& b = state().boughs[static_cast<za::SizeT>(i)];
            if (!b.detached && boxMeets(b.lo, b.hi, slack(b)))
            {
                fn(i, b);
            }
        }
    }
}

[[nodiscard]] glm::vec3 vertexOf(const qmodel_t& m, const msurface_t& f, const int k)
{
    const int e = m.surfedges[f.firstedge + k];
    return geom::vec(m.vertexes[e > 0 ? m.edges[e].v[0] : m.edges[-e].v[1]].position);
}

// (r_brush.c's: a vertex's place in the picture, a picture wide 1)
[[nodiscard]] glm::vec2 uvOf(const qmodel_t& m, const mtexinfo_t& t, const glm::vec3& p)
{
    const texture_t* tx = m.textures[t.texnum];
    return glm::vec2{(glm::dot(p, geom::vec(t.vecs[0])) + t.vecs[0][3]) / static_cast<float>(tx->width),
                     (glm::dot(p, geom::vec(t.vecs[1])) + t.vecs[1][3]) / static_cast<float>(tx->height)};
}

// ---- a bough's cells -------------------------------------------------------------------------------------------------

struct FaceMap
{
    glm::mat3 back{1.f}; // (u, v, dist) to the world
    glm::vec2 uv[32];
    int       n{0};
};

[[nodiscard]] bool inside(const FaceMap& f, const glm::vec2& p)
{
    bool left = false, right = false;
    for (int k = 0; k < f.n; ++k)
    {
        const glm::vec2 e = f.uv[(k + 1) % f.n] - f.uv[k], q = p - f.uv[k];
        const float     side = e.x * q.y - e.y * q.x;
        left                 = left || side > 1e-6f;
        right                = right || side < -1e-6f;
    }
    return !(left && right);
}

// The share of the picture's pixels with needles on them in uv lo..hi, their colour added to `sum`.
[[nodiscard]] float opaqueShare(const texture_t& t, const glm::vec2& lo, const glm::vec2& hi, glm::vec3& sum, int& summed)
{
    const byte* const pixels = reinterpret_cast<const byte*>(&t + 1);
    const int         w = static_cast<int>(t.width), h = static_cast<int>(t.height);
    const int         x0 = static_cast<int>(za::floor(lo.x * static_cast<float>(w))),
                      y0 = static_cast<int>(za::floor(lo.y * static_cast<float>(h)));
    const int         x1 = za::max(x0 + 1, static_cast<int>(za::ceil(hi.x * static_cast<float>(w))));
    const int         y1 = za::max(y0 + 1, static_cast<int>(za::ceil(hi.y * static_cast<float>(h))));
    int               n = 0, all = 0;
    for (int y = y0; y < y1; ++y)
    {
        for (int x = x0; x < x1; ++x)
        {
            const byte c = pixels[((y % h + h) % h) * w + (x % w + w) % w];
            ++all;
            if (c == 255)
            {
                continue;
            }
            const unsigned rgb = d_8to24table[c];
            sum += glm::vec3{static_cast<float>(rgb & 0xffu),
                             static_cast<float>((rgb >> 8) & 0xffu),
                             static_cast<float>((rgb >> 16) & 0xffu)} *
                   (1.f / 255.f);
            ++n;
        }
    }
    summed += n;
    return static_cast<float>(n) / static_cast<float>(all);
}

// A bough's cells as they are untouched: where each is, which have needles, their colour.
[[nodiscard]] za::UniquePtr<Grid> makeGrid(const int number)
{
    const State&        st   = state();
    const Bough&        b    = st.boughs[static_cast<za::SizeT>(number)];
    za::UniquePtr<Grid> made = za::makeUnique<Grid>();
    Grid&               g    = *made;
    for (int i = 0; i < CELLS; ++i)
    {
        g.at[i]  = b.root;
        g.lit[i] = 0.f;
        g.has[i] = g.cut[i] = g.fire[i] = g.done[i] = 0;
    }

    const qmodel_t&     m = *cl.worldmodel;
    za::Vector<FaceMap> maps;
    const texture_t*    tx = nullptr;
    for (int k = st.faceFirst[static_cast<za::SizeT>(number)]; k < st.faceFirst[static_cast<za::SizeT>(number) + 1]; ++k)
    {
        const msurface_t& f = m.surfaces[st.faces[static_cast<za::SizeT>(k)].face];
        if (f.numedges < 3 || f.numedges > 32)
        {
            continue;
        }
        tx = m.textures[f.texinfo->texnum];
        FaceMap   fm;
        glm::mat3 rows{geom::vec(f.texinfo->vecs[0]) / static_cast<float>(tx->width),
                       geom::vec(f.texinfo->vecs[1]) / static_cast<float>(tx->height),
                       geom::vec(f.plane->normal)};
        rows = glm::transpose(rows);
        if (za::fabs(glm::determinant(rows)) < 1e-9f)
        {
            continue; // (edge on to its own picture)
        }
        fm.back = glm::inverse(rows);
        fm.n    = f.numedges;
        for (int k = 0; k < f.numedges; ++k)
        {
            fm.uv[k] = uvOf(m, *f.texinfo, vertexOf(m, f, k));
        }
        // (moved so that back * (u, v, 1) is the point: the third column carries the picture's offsets and the plane)
        const glm::vec3 offset{f.texinfo->vecs[0][3] / static_cast<float>(tx->width),
                               f.texinfo->vecs[1][3] / static_cast<float>(tx->height),
                               f.plane->dist};
        fm.back[2] = fm.back[2] * offset.z - fm.back[0] * offset.x - fm.back[1] * offset.y;
        maps.pushBack(fm);
    }
    if (!tx)
    {
        return made;
    }
    static constexpr glm::vec2 TRIES[] = {{0.5f, 0.5f}, {0.25f, 0.25f}, {0.75f, 0.25f}, {0.25f, 0.75f}, {0.75f, 0.75f}};
    const glm::vec2            size    = (b.uvHi - b.uvLo) / static_cast<float>(SIDE);
    glm::vec3                  sum{0.f};
    int                        summed = 0;
    for (int i = 0; i < CELLS; ++i)
    {
        const glm::vec2 lo    = b.uvLo + glm::vec2{static_cast<float>(i % SIDE), static_cast<float>(i / SIDE)} * size;
        bool            found = false;
        for (const glm::vec2& share : TRIES)
        {
            const glm::vec2 uv = lo + share * size;
            for (const FaceMap& f : maps)
            {
                if (!inside(f, uv))
                {
                    continue;
                }
                const glm::vec3 p = f.back * glm::vec3{uv, 1.f};
                if (!found || p.z > g.at[i].z) // (the shell's top)
                {
                    g.at[i] = p;
                }
                found = true;
            }
            if (found)
            {
                break;
            }
        }
        if (found && opaqueShare(*tx, lo, lo + size, sum, summed) > 0.12f)
        {
            g.has[i] = 1;
            ++g.opaque;
        }
    }
    if (summed > 0)
    {
        g.colour = sum / static_cast<float>(summed);
    }
    return made;
}

// Every bough a tree may touch made ready, READY_MS of each frame's from the load on (the hub's 721: about 160 ms on
// the Quest 3, so 1-2 s of frames): the first blast in a grove made a few dozen of them in its frame (astraquest: +4.5
// ms there). One touched before its turn is made then, as before.
constexpr double READY_MS = 0.5;
void             makeReady()
{
    State& st = state();
    if (st.readyNext >= st.boughs.size())
    {
        return;
    }
    const double t0 = Sys_DoubleTime();
    double       t  = t0;
    while (st.readyNext < st.boughs.size() && t - t0 < READY_MS * 0.001)
    {
        Bough& b = st.boughs[st.readyNext];
        if (b.tree >= 0 && !b.grid && !b.ready)
        {
            b.ready = makeGrid(static_cast<int>(st.readyNext));
            t       = Sys_DoubleTime();
        }
        ++st.readyNext;
    }
    st.stats.readyMs += (t - t0) * 1000.0;
    ++st.stats.readyFrames;
}

Grid& gridOf(const int number)
{
    Bough& b = state().boughs[static_cast<za::SizeT>(number)];
    if (b.grid)
    {
        return *b.grid;
    }
    b.grid = b.ready ? ZA_MOVE(b.ready) : makeGrid(number);
    state().grids.pushBack(number);
    ++state().stats.touched;
    return *b.grid;
}

// ---- pushed ----------------------------------------------------------------------------------------------------------

void wake(Bough& b)
{
    b.moving = true;
}

void clampBend(Bough& b)
{
    const float l = glm::length(b.bend), v = glm::length(b.vel);
    if (l > MOST_BEND)
    {
        b.bend *= MOST_BEND / l;
    }
    if (v > MOST_SPEED)
    {
        b.vel *= MOST_SPEED / v;
    }
}

// A body from `foot` up to the height `top`, `radius` wide, moving at `vel`: every bough it is in pushed out of its
// way. True: one was.
bool push(const glm::vec3& foot, const float top, const float radius, const glm::vec3& vel, const float dt)
{
    const float     reach = radius + REACH_HALF;
    const glm::vec3 head{foot.x, foot.y, za::max(foot.z, top)};
    bool            any = false;
    boughsMeeting([&](const glm::vec3& lo, const glm::vec3& hi, const float by)
    { return meets(foot, head, reach + by, lo, hi); },
                  [&](const int number, Bough& b)
    {
        const Grid& g    = gridOf(number);
        float       most = 0.f;
        glm::vec3   away{0.f};
        float       arm = 1.f;
        for (int i = 0; i < CELLS; ++i)
        {
            if (!g.has[i] || g.cut[i])
            {
                continue;
            }
            const glm::vec3 p   = bentAt(b, g.at[i]);
            const glm::vec3 d   = p - glm::vec3{foot.x, foot.y, za::clamp(p.z, foot.z, head.z)};
            const float     far = glm::length(d);
            const float     out = glm::length(p - b.root);
            if (reach - far > most && out > 6.f)
            {
                most = reach - far;
                away = far > 0.5f ? d / far : glm::vec3{0.f};
                arm  = out;
            }
        }
        if (most <= 0.f)
        {
            return;
        }
        any                  = true;
        glm::vec3   way      = away + vel * (0.8f / (50.f + glm::length(vel)));
        const float l        = glm::length(way);
        way                  = l > 0.05f ? way / l : glm::vec3{0.f, 0.f, 1.f};
        const glm::vec3 full = way * (most / arm); // (all the way out of it)
        b.bend += full * geom::shareAt72(0.25f, dt);
        b.vel += (full * 5.4f - b.vel) * geom::shareAt72(0.5f, dt);
        clampBend(b);
        wake(b);
    });
    return any;
}

void springs(const float dt)
{
    Stats& s          = state().stats;
    s.moving          = 0;
    s.pushed          = 0.f;
    const int   steps = za::clamp(static_cast<int>(za::ceil(dt / STEP)), 1, 8);
    const float h     = dt / static_cast<float>(steps);
    for (Bough& b : state().boughs)
    {
        if (!b.moving)
        {
            continue;
        }
        // (a long bough swings slower)
        const float w    = 2.f * geom::pi * za::clamp(vr_tree_spring.value, 0.2f, 10.f) *
                           za::sqrt(za::clamp(70.f / za::max(b.len, 1.f), 0.5f, 1.8f));
        const float damp = 2.f * za::clamp(vr_tree_damping.value, 0.02f, 2.f) * w;
        for (int k = 0; k < steps; ++k)
        {
            b.vel = (b.vel - b.bend * (w * w * h)) / (1.f + damp * h);
            b.bend += b.vel * h;
        }
        clampBend(b);
        const float far = glm::length(b.bend);
        if (far < REST_BEND && glm::length(b.vel) < REST_SPEED)
        {
            b.bend = b.vel = glm::vec3{0.f};
            b.moving       = false;
            continue;
        }
        ++s.moving;
        s.pushed = za::max(s.pushed, far);
    }
}

// ---- cut -------------------------------------------------------------------------------------------------------------

void cutCell(Bough& b, Grid& g, const int cell, const glm::vec3& vel)
{
    g.cut[cell] = 1;
    g.dirty     = true;
    ++g.cuts;
    ++state().stats.cut;
    if (g.fire[cell] == Alight)
    {
        g.fire[cell] = Fresh;
        --g.alight;
        --state().stats.alight;
    }
    const float len = 3.f + 3.5f * hash01(static_cast<za::U32>(cell), static_cast<za::U32>(g.cuts));
    grass::cut::dropBit(bentAt(b, g.at[cell]), vel, len, g.fire[cell] == Burnt ? glm::vec3{0.03f} : g.colour);
}

// The bough's picture (the shader's `stem` and `twig`): its stem runs up the middle from its foot (v 1) nearly to the
// tip, its twigs go out from it to both sides, nearer the tip the farther from the stem.
constexpr float STEM_U = 0.4935f, STEM_TOP = 0.3f, TWIG_SLOPE = 0.46f;

// Whether needles hang on the bough still: their way along their twig to the stem, and down it to the foot, uncut.
[[nodiscard]] bool hangs(const Grid& g, const int cell)
{
    constexpr float STEP = 0.5f / static_cast<float>(SIDE);
    const float     u    = (static_cast<float>(cell % SIDE) + 0.5f) / static_cast<float>(SIDE);
    const float     v    = (static_cast<float>(cell / SIDE) + 0.5f) / static_cast<float>(SIDE);
    const float     off = za::fabs(u - STEM_U), side = u < STEM_U ? -1.f : 1.f;
    const auto      at = [](const float share)
    { return za::clamp(static_cast<int>(share * static_cast<float>(SIDE)), 0, SIDE - 1); };
    for (float s = off; s > STEP; s -= STEP)
    {
        if (g.cut[at(v + (off - s) * TWIG_SLOPE) * SIDE + at(STEM_U + side * s)])
        {
            return false;
        }
    }
    for (int y = at(za::max(v + off * TWIG_SLOPE, STEM_TOP)); y < SIDE; ++y)
    {
        const int  l = y * SIDE + SIDE / 2 - 1, r = l + 1;
        const bool gone = (g.cut[l] || !g.has[l]) && (g.cut[r] || !g.has[r]);
        if (gone && (g.cut[l] || g.cut[r]))
        {
            return false;
        }
    }
    return true;
}

// After a cut: what no longer hangs on the bough falls, as a grass blade's top does. Returns the cells.
int dropLoose(Bough& b, Grid& g, const glm::vec3& vel)
{
    bool loose[CELLS];
    for (int i = 0; i < CELLS; ++i)
    {
        loose[i] = g.has[i] && !g.cut[i] && !hangs(g, i);
    }
    int n = 0;
    for (int i = 0; i < CELLS; ++i)
    {
        if (loose[i])
        {
            cutCell(b, g, i, vel * 0.3f);
            ++n;
        }
    }
    return n;
}

// ---- burnt -----------------------------------------------------------------------------------------------------------

[[nodiscard]] float fireTime()
{
    return za::clamp(vr_tree_burn_time.value, 0.3f, 30.f);
}

[[nodiscard]] float fireSpeed()
{
    return za::clamp(vr_tree_burn_spread.value, 1.f, 1000.f);
}

// The cell's fire starts at `when` (the clock's): true if it will now, and wouldn't have, or not so soon.
bool light(Grid& g, const int cell, const float when)
{
    Stats& s = state().stats;
    if (!g.has[cell] || g.cut[cell] || g.fire[cell] == Burnt)
    {
        return false;
    }
    if (g.fire[cell] == Alight)
    {
        if (g.lit[cell] > state().clock && when < g.lit[cell])
        {
            g.lit[cell] = when; // (its front comes sooner this way)
        }
        return false;
    }
    if (s.alight >= MOST_ALIGHT)
    {
        return false;
    }
    g.fire[cell] = Alight;
    g.lit[cell]  = when;
    g.done[cell] = 0;
    g.dirty      = true;
    ++g.alight;
    ++s.alight;
    return true;
}

// A cell well alight tries the nearest fresh one of another bough of its tree, over it rather than under it.
void jump(const Bough& from, const int number, const glm::vec3& at)
{
    const Tree&     t    = state().trees[static_cast<za::SizeT>(from.tree)];
    const glm::vec3 lo   = at - glm::vec3{JUMP_ACROSS, JUMP_ACROSS, JUMP_DOWN};
    const glm::vec3 hi   = at + glm::vec3{JUMP_ACROSS, JUMP_ACROSS, JUMP_UP};
    float           best = 1e30f;
    Grid*           grid = nullptr;
    int             cell = 0;
    for (const int i : t.boughs)
    {
        const Bough& b = state().boughs[static_cast<za::SizeT>(i)];
        if (b.detached || i == number || !meets(lo, hi, slack(b), b.lo, b.hi))
        {
            continue;
        }
        Grid& g = gridOf(i);
        for (int c = 0; c < CELLS; ++c)
        {
            if (!g.has[c] || g.cut[c] || g.fire[c] != Fresh)
            {
                continue;
            }
            const glm::vec3 d      = bentAt(b, g.at[c]) - at;
            const float     across = glm::length(glm::vec2{d});
            if (across > JUMP_ACROSS || d.z > JUMP_UP || d.z < -JUMP_DOWN)
            {
                continue;
            }
            const float way = across + (d.z > 0.f ? d.z * 0.5f : -d.z * 2.f);
            if (way < best)
            {
                best = way;
                grid = &g;
                cell = c;
            }
        }
    }
    if (grid)
    {
        (void)light(*grid, cell, state().clock + best / fireSpeed());
    }
}

// How brightly a cell burns, `share` of the way through its fire: up as it catches, down to nothing as its embers die.
[[nodiscard]] constexpr float brightness(const float share)
{
    return za::clamp(share / 0.15f, 0.f, 1.f) * za::clamp((1.f - share) / 0.6f, 0.f, 1.f);
}

// The tree's blaze, made when its first cell burns.
[[nodiscard]] za::SizeT blazeOf(const int tree, const glm::vec3& first)
{
    State& st = state();
    for (za::SizeT i = 0; i < st.blazes.size(); ++i)
    {
        if (st.blazes[i].tree == tree)
        {
            return i;
        }
    }
    Blaze       z;
    const Tree& t = st.trees[static_cast<za::SizeT>(tree)];
    z.tree        = tree;
    for (const int i : t.boughs)
    {
        z.middle += glm::vec2{st.boughs[static_cast<za::SizeT>(i)].root} / static_cast<float>(t.boughs.size());
    }
    const glm::vec2 d{glm::vec2{first} - z.middle};
    z.axis = glm::length(d) > 1.f ? glm::normalize(d) : z.axis;
    st.blazes.pushBack(z);
    return st.blazes.size() - 1;
}

// The cells burning this frame, gathered for the blazes (one each, in their order).
struct Gathered
{
    glm::vec3 at[2]{};
    float     sum[2]{};
};
struct BlazeScratch
{
    za::Vector<Gathered> all;
};
mem::Scratch<BlazeScratch> blazeScratch{"burning trees' lights"};

// The lights follow the fires, eased; a half with no light yet starts where its fire is, and as bright (a saved game's).
void easeBlazes(const float dt)
{
    za::Vector<Blaze>&          blazes = state().blazes;
    const za::Vector<Gathered>& all    = blazeScratch.all;
    const float                 ease   = 1.f - za::exp(-dt * BLAZE_EASE);
    for (za::SizeT i = blazes.size(); i-- > 0;)
    {
        Blaze& z = blazes[i];
        z.age += dt;
        for (int k = 0; k < 2; ++k)
        {
            const float sum  = all[i].sum[k];
            const float want = 1.f - za::exp(-sum / BLAZE_FULL);
            const bool  cold = z.heat[k] < BLAZE_OUT;
            if (sum > 0.f)
            {
                const glm::vec3 at = all[i].at[k] / sum;
                z.at[k]            = cold ? at : glm::mix(z.at[k], at, ease);
            }
            z.heat[k] = cold ? want : z.heat[k] + (want - z.heat[k]) * ease;
        }
        if (all[i].sum[0] + all[i].sum[1] <= 0.f && z.heat[0] < BLAZE_OUT && z.heat[1] < BLAZE_OUT)
        {
            blazes.erase(blazes.begin() + static_cast<za::PtrDiffT>(i));
        }
    }
}

void fires(const float dt)
{
    za::Vector<Gathered>& gathered = blazeScratch.all;
    gathered.clear();
    gathered.resize(state().blazes.size(), Gathered{});
    const float clock = state().clock, speed = fireSpeed(), time = fireTime();
    // (a bough lit by jump() joins state().grids as this goes: by index, up to those there were)
    const za::SizeT grids = state().grids.size();
    for (za::SizeT k = 0; k < grids; ++k)
    {
        const int number = state().grids[k];
        Bough&    b      = state().boughs[static_cast<za::SizeT>(number)];
        Grid&     g      = *b.grid;
        if (b.detached || g.alight == 0)
        {
            continue;
        }
        if (clock >= g.nextSend)
        {
            g.dirty    = true;
            g.nextSend = clock + SEND_EVERY;
        }
        int blaze = -1;
        for (int i = 0; i < CELLS; ++i)
        {
            if (g.fire[i] != Alight || g.lit[i] > clock)
            {
                continue;
            }
            const float age = clock - g.lit[i];
            if (blaze < 0)
            {
                blaze = static_cast<int>(blazeOf(b.tree, g.at[i]));
                gathered.resize(state().blazes.size(), Gathered{});
            }
            {
                const Blaze& z    = state().blazes[static_cast<za::SizeT>(blaze)];
                Gathered&    sum  = gathered[static_cast<za::SizeT>(blaze)];
                const int    half = glm::dot(glm::vec2{g.at[i]} - z.middle, z.axis) >= 0.f ? 0 : 1;
                const float  w    = brightness(age / time);
                sum.sum[half] += w;
                sum.at[half] += g.at[i] * w;
            }
            if (!(g.done[i] & Told))
            {
                g.done[i] |= Told;
                burnfx::lit(bentAt(b, g.at[i]),
                            0.5f,
                            za::clamp(vr_tree_burn_smoke.value, 1.f, 8.f)); // (a bough's cell: about half a grass cell's worth)
            }
            if (!(g.done[i] & Spread))
            {
                g.done[i] |= Spread;
                const int x = i % SIDE, y = i / SIDE;
                for (int dy = -2; dy <= 2; ++dy)
                {
                    for (int dx = -2; dx <= 2; ++dx)
                    {
                        const int nx = x + dx, ny = y + dy;
                        if ((dx == 0 && dy == 0) || nx < 0 || ny < 0 || nx >= SIDE || ny >= SIDE)
                        {
                            continue;
                        }
                        const int   c      = ny * SIDE + nx;
                        const float uneven = 1.f + burnfx::cellNoise(number * 31 + nx, ny);
                        (void)light(g, c, g.lit[i] + glm::length(g.at[c] - g.at[i]) / speed * uneven);
                    }
                }
            }
            if (!(g.done[i] & Jumped) && age > time * JUMP_AGE)
            {
                g.done[i] |= Jumped;
                if (hash01(static_cast<za::U32>(number), static_cast<za::U32>(i)) < JUMP_SHARE)
                {
                    jump(b, number, bentAt(b, g.at[i]));
                }
            }
            if (age >= time)
            {
                g.fire[i] = Burnt;
                g.dirty   = true;
                --g.alight;
                --state().stats.alight;
                ++g.burnt;
                ++state().stats.burnt;
            }
        }
    }
}

void flames()
{
    const float radius = za::clamp(vr_tree_burn_flame.value, 0.f, 128.f);
    if (radius <= 0.f)
    {
        return;
    }
    State& st = state();
    if (st.nextFlame > st.clock + FLAME_TICK * 2.f)
    {
        st.nextFlame = 0.f;
    }
    const bool tick = st.clock >= st.nextFlame;
    st.nextFlame    = tick ? st.clock + FLAME_TICK : st.nextFlame;
    for (const hot::Source& s : hot::sources())
    {
        if (s.standing || (!tick && !s.moving))
        {
            continue;
        }
        hot::burnPoints(s, radius * za::clamp(s.size / 8.f, 0.5f, 3.f) * s.grow, [](const glm::vec3& at, const float reach) {
            (void)burn(at, reach);
        });
    }
}

// ---- the shader's ----------------------------------------------------------------------------------------------------

void tileOf(const Grid& g, za::U8 (&out)[CELLS * 4])
{
    const float clock = state().clock, time = fireTime();
    const auto  value = [&](const int c, za::U8* to)
    {
        const bool alight = g.fire[c] == Alight;
        to[0]             = g.fire[c] != Fresh ? 255 : 0;
        to[1]             = g.cut[c] ? 255 : 0;
        to[2] = alight ? static_cast<za::U8>(za::clamp(1.f - (clock - g.lit[c]) / time, 0.004f, 1.f) * 255.f) : za::U8{0};
        to[3] = alight ? 255 : 0;
    };
    for (int i = 0; i < CELLS; ++i)
    {
        int from = i;
        for (int k = 0; k < 9 && !g.has[from]; ++k) // (the odd needle of an all but empty cell: as its neighbour)
        {
            const int x = i % SIDE + k % 3 - 1, y = i / SIDE + k / 3 - 1;
            from = x >= 0 && y >= 0 && x < SIDE && y < SIDE && g.has[y * SIDE + x] ? y * SIDE + x : i;
        }
        value(from, out + i * 4);
    }
}

// The texture made (the first time) and all zeros, every damaged bough's tile to be sent.
void clearTiles()
{
    if (!gpu().tex.id)
    {
        const qvk_image_desc desc{.name = "trees' burn map", .format = QVK_RGBA8, .width = ATLAS, .height = ATLAS, .use = QVK_COPIED};
        gpu().tex = qvk_image_create(&desc);
    }
    const float clear[4]{};
    qvk_image_clear(gpu().tex, clear);
    gpu().ours = true;
    for (const int i : state().grids)
    {
        Grid& g = *state().boughs[static_cast<za::SizeT>(i)].grid;
        g.dirty = g.damaged();
    }
}

void uploadTiles()
{
    if (!gpu().tex.id || !gpu().ours)
    {
        clearTiles();
    }
    for (const int i : state().grids)
    {
        Grid& g = *state().boughs[static_cast<za::SizeT>(i)].grid;
        if (!g.dirty)
        {
            continue;
        }
        g.dirty = false;
        za::U8 tile[CELLS * 4];
        tileOf(g, tile);
        qvk_image_write(gpu().tex, 0, 0, {i % TILES * SIDE, i / TILES * SIDE, SIDE, SIDE}, tile, 0);
    }
}

// The boughs' trees: roots near each other across.
void findTrees()
{
    State&          st = state();
    const int       n  = static_cast<int>(st.boughs.size());
    za::Vector<int> up;
    up.resize(st.boughs.size(), 0);
    for (int i = 0; i < n; ++i)
    {
        up[static_cast<za::SizeT>(i)] = i;
    }
    const auto head = [&up](int i)
    {
        while (up[static_cast<za::SizeT>(i)] != i)
        {
            i = up[static_cast<za::SizeT>(i)];
        }
        return i;
    };
    for (int i = 0; i < n; ++i)
    {
        for (int k = 0; k < i; ++k)
        {
            const glm::vec2 d{st.boughs[static_cast<za::SizeT>(i)].root - st.boughs[static_cast<za::SizeT>(k)].root};
            if (glm::dot(d, d) < TRUNK * TRUNK)
            {
                up[static_cast<za::SizeT>(head(i))] = head(k);
            }
        }
    }
    za::Vector<int> treeAt;
    treeAt.resize(st.boughs.size(), -1);
    for (int i = 0; i < n; ++i)
    {
        Bough& b = st.boughs[static_cast<za::SizeT>(i)];
        if (b.len <= 0.f || b.len > LARGEST)
        {
            continue;
        }
        int& t = treeAt[static_cast<za::SizeT>(head(i))];
        if (t < 0)
        {
            t = static_cast<int>(st.trees.size());
            st.trees.pushBack(Tree{});
        }
        b.tree     = t;
        Tree& tree = st.trees[static_cast<za::SizeT>(t)];
        tree.lo    = glm::min(tree.lo, b.lo);
        tree.hi    = glm::max(tree.hi, b.hi);
        tree.boughs.pushBack(i);
    }
    for (Tree& t : st.trees) // (a pushed bough leaves its box a little)
    {
        t.lo -= 16.f;
        t.hi += 16.f;
    }
}

} // namespace

bool any()
{
    return !state().trees.empty() && vr_tree_touch.value != 0.f;
}

void prepare()
{
    scene.clear();
    gpu().ours                                = false;
    State&                                st  = state();
    const za::Span<const treesway::Bough> all = treesway::boughs();
    const qmodel_t*                       m   = cl.worldmodel;
    if (!m || all.empty())
    {
        return;
    }
    (void)geomod::hubPines(); // (their trunks found now, not in the frame of the first carve)
    const int n = za::min(static_cast<int>(all.size()), MOST);
    for (int i = 0; i < n; ++i)
    {
        Bough b;
        b.root = all[static_cast<za::SizeT>(i)].root;
        b.tip  = all[static_cast<za::SizeT>(i)].tip;
        st.boughs.pushBack(ZA_MOVE(b));
    }
    for (int i = treesway::firstFace(); i < m->numsurfaces; ++i)
    {
        const int k = treesway::boughOf(*m, i);
        if (k < 0 || k >= n)
        {
            continue;
        }
        st.faces.pushBack(FaceOf{k, i});
        Bough&            b = st.boughs[static_cast<za::SizeT>(k)];
        const msurface_t& f = m->surfaces[i];
        for (int e = 0; e < f.numedges; ++e)
        {
            const glm::vec3 p  = vertexOf(*m, f, e);
            const glm::vec2 uv = uvOf(*m, *f.texinfo, p);
            b.lo               = glm::min(b.lo, p);
            b.hi               = glm::max(b.hi, p);
            b.uvLo             = glm::min(b.uvLo, uv);
            b.uvHi             = glm::max(b.uvHi, uv);
            b.len              = za::max(b.len, glm::length(p - b.root));
        }
    }
    // (by bough, in the map's order within each: a bough's faces looked at alone)
    st.faceFirst.assign(static_cast<za::SizeT>(n) + 1, 0);
    for (const FaceOf& of : st.faces)
    {
        ++st.faceFirst[static_cast<za::SizeT>(of.bough) + 1];
    }
    for (za::SizeT i = 1; i < st.faceFirst.size(); ++i)
    {
        st.faceFirst[i] += st.faceFirst[i - 1];
    }
    {
        za::Vector<FaceOf> byBough(st.faces.size(), FaceOf{});
        za::Vector<int>    next = st.faceFirst; // (each bough's next place)
        for (const FaceOf& of : st.faces)
        {
            byBough[static_cast<za::SizeT>(next[static_cast<za::SizeT>(of.bough)]++)] = of;
        }
        st.faces = ZA_MOVE(byBough);
    }
    findTrees();
    st.stats.boughs = n;
    st.stats.trees  = static_cast<int>(st.trees.size());
    st.numbers.resize(static_cast<za::SizeT>(UBO_VECS), glm::vec4{0.f});
    for (int i = 0; i < n; ++i)
    {
        const Bough&    b    = st.boughs[static_cast<za::SizeT>(i)];
        const glm::vec2 size = glm::max(b.uvHi - b.uvLo, glm::vec2{1e-4f});
        st.numbers[static_cast<za::SizeT>(1 + treesway::MOST_BOUGHS + i)] = glm::vec4{b.uvLo, 1.f / size.x, 1.f / size.y};
    }
    float shift = 0.f;
    if (savefx::Reader r = savefx::take(savefx::Section::Boughs, cl.mapname, shift); r.ok && !loadFx(r))
    {
        Con_Printf("savefx: the saved game's tree burns and cuts are another map's or cut short: not kept\n");
        fresh();
    }
    if (any())
    {
        clearTiles(); // ready before the first touch
    }
    st.readyNext = 0; // (the boughs' cells made from the next frames on: makeReady)
}

void shutdown()
{
    qvk_image_destroy(&gpu().tex);
    gpu() = Gpu{};
}

// A shot is one segment of a blade sweep. Both can sever a stem and release the twigs it supports.
static int cutPath(const glm::vec3& a0,
                   const glm::vec3& b0,
                   const glm::vec3& a1,
                   const glm::vec3& b1,
                   const glm::vec3& vel,
                   const float      share)
{
    if (!any())
    {
        return 0;
    }
    const glm::vec3 lo = glm::min(glm::min(a0, b0), glm::min(a1, b1)), hi = glm::max(glm::max(a0, b0), glm::max(a1, b1));
    const float moved = za::max(glm::length(a1 - a0), glm::length(b1 - b0));
    const int   steps = za::clamp(static_cast<int>(za::ceil(moved / (REACH_HALF * 2.f))), 0, MOST_STEPS);
    int         cells = 0;
    boughsMeeting([&](const glm::vec3& l, const glm::vec3& h, const float by)
    { return steps ? meets(lo, hi, REACH_HALF + by, l, h) : lineMeets(a0, b0, REACH_HALF + by, l, h); },
                  [&](const int number, Bough& b)
    {
        Grid& g   = gridOf(number);
        int   got = 0;
        for (int i = 0; i < CELLS; ++i)
        {
            if (!g.has[i] || g.cut[i])
            {
                continue;
            }
            const glm::vec3 p = bentAt(b, g.at[i]);
            for (int k = 0; k <= steps; ++k)
            {
                const float     s = steps ? static_cast<float>(k) / static_cast<float>(steps) : 0.f;
                const glm::vec3 d = p - geom::closestOnSegment(p, a0 + (a1 - a0) * s, b0 + (b1 - b0) * s);
                if (glm::dot(d, d) < REACH_HALF * REACH_HALF)
                {
                    if (share < 1.f &&
                        hash01(static_cast<za::U32>(number * CELLS + i), static_cast<za::U32>(g.cuts)) >= share)
                        break;
                    cutCell(b, g, i, vel);
                    ++got;
                    break;
                }
            }
        }
        if (got > 0)
        {
            got += dropLoose(b, g, vel);
            b.vel += vel * (0.6f / (100.f + glm::length(vel)));
            wake(b);
        }
        cells += got;
    });
    return cells;
}

int cut(const glm::vec3& a0, const glm::vec3& b0, const glm::vec3& a1, const glm::vec3& b1, const glm::vec3& vel)
{
    return cutPath(a0, b0, a1, b1, vel, 1.f);
}

int shot(const glm::vec3& from, const glm::vec3& to, const float share)
{
    const float len = glm::length(to - from);
    if (share <= 0.f || len < 0.001f)
        return 0;
    return cutPath(from, to, from, to, (to - from) * (300.f / len), share);
}

int burn(const glm::vec3& at, const float radius, const bool blast)
{
    return burnLine(at, at, radius, blast);
}

int burnLine(const glm::vec3& from, const glm::vec3& to, const float radius, const bool blast)
{
    if (radius <= 0.f || !any() || vr_tree_burn.value == 0.f)
    {
        return 0;
    }
    const float reach = radius + REACH_HALF, speed = blast ? za::max(burnfx::fireSpeed(), fireSpeed()) : fireSpeed();
    int         cells = 0;
    boughsMeeting([&](const glm::vec3& l, const glm::vec3& h, const float by)
    { return from == to ? meets(from, from, reach + by, l, h) : lineMeets(from, to, reach + by, l, h); },
                  [&](const int number, const Bough& b)
    {
        Grid& g = gridOf(number);
        for (int i = 0; i < CELLS; ++i)
        {
            if (!g.has[i] || g.fire[i] != Fresh)
            {
                continue;
            }
            const glm::vec3 p   = bentAt(b, g.at[i]);
            const float     far = glm::length(p - (from == to ? from : geom::closestOnSegment(p, from, to)));
            if (far < reach)
            {
                cells += light(g, i, state().clock + far / speed) ? 1 : 0;
            }
        }
    });
    return cells;
}

void shake(const glm::vec3& pos, const float radius, const float strength)
{
    if (!any() || vr_grass_interact.value == 0.f || radius <= 0.f)
    {
        return;
    }
    const float speed = BLAST_SPEED * za::clamp(strength, 0.f, 3.f) * za::clamp(vr_tree_blast.value, 0.f, 6.f);
    boughsMeeting([&](const glm::vec3& l, const glm::vec3& h, float) { return meets(pos, pos, radius, l, h); },
                  [&](const int number, Bough& b)
    {
        const glm::vec3 nearest = glm::clamp(pos, b.lo, b.hi);
        const float     far     = glm::length(nearest - pos);
        if (far >= radius)
        {
            return;
        }
        const glm::vec3 d   = (b.lo + b.hi) * 0.5f - pos;
        const float     l   = glm::length(d);
        const glm::vec3 way = l > 1.f ? d / l : geom::up;
        const float     own = 0.75f + 0.5f * hash01(static_cast<za::U32>(number), 77u); // (no two alike)
        b.vel += way * (speed * own * (1.f - far / radius));
        clampBend(b);
        wake(b);
    });
}

// One func_illusionary contains a grove, so moving its entity would
// uproot neighbouring trees. Match only this pine's cards, twigs and
// opaque crown. Keep the low wedges of bark buried in the ground.
static void detach(Crown& c, qmodel_t& m, const geomod::Pine& p)
{
    State& st = state();
    c.foot    = (p.lo + p.hi) * 0.5f;
    c.foot.z  = p.split;
    c.drop    = p.split - p.lo.z;
    glm::vec2 lean{};
    for (auto& b : st.boughs)
    {
        const glm::vec2 delta{b.root - c.foot};
        if (b.root.z < p.split || glm::dot(delta, delta) > 32.f * 32.f)
            continue;
        b.detached = true;
        b.moving   = false;
        b.bend = b.vel = glm::vec3{0.f};
        lean += delta;
        if (b.grid && b.grid->alight)
        {
            st.stats.alight -= b.grid->alight;
            b.grid->alight = 0;
            for (auto& fire : b.grid->fire)
                if (fire == Alight)
                    fire = Burnt;
            b.grid->dirty = true;
        }
    }
    c.direction = glm::length(lean) > 0.1f ? glm::vec3{glm::normalize(lean), 0.f} : glm::vec3{1.f, 0.f, 0.f};
    for (int i = treesway::firstFace(); i < m.numsurfaces; ++i)
    {
        const auto& f = m.surfaces[i];
        const int   n = treesway::boughOf(m, i);
        if (n >= 0 && static_cast<za::SizeT>(n) < st.boughs.size())
        {
            const auto& b = st.boughs[static_cast<za::SizeT>(n)];
            if (!b.detached || glm::length(glm::vec2{b.root - c.foot}) > 32.f)
                continue;
        }
        else
        {
            const auto* t = m.textures[f.texinfo->texnum];
            if (!t || (q_strcasecmp(t->name, "qvr_pinebark") && q_strcasecmp(t->name, "qvr_pineneedle")))
                continue;
            const auto mid = (geom::vec(f.mins) + geom::vec(f.maxs)) * 0.5f;
            if (mid.z < p.split || mid.z < p.lo.z + 18.f || glm::length(glm::vec2{mid - c.foot}) > 39.f)
                continue;
        }
        c.faces.pushBack(i);
    }
    Con_DPrintf("pine: crown falling at %.1f %.1f, %d faces\n", c.foot.x, c.foot.y, static_cast<int>(c.faces.size()));
}

// Use the existing map vertices for all passes and both eyes. Each range
// is rebuilt only during the fall. The last write degenerates the triangles.
static void fall(Crown& c, qmodel_t& m, float dt)
{
    c.age += dt;
    const float t     = c.age;
    const float angle = za::min(1.43f, t * t * 1.35f);
    const float co = glm::cos(angle), si = glm::sin(angle);
    // Drop to the foot of the trunk while tipping, then settle below the
    // terrain. Keep the crown rigid, including its cut and burnt areas.
    const float sink     = za::max(0.f, t - 1.3f);
    const float down     = za::min(c.drop, 400.f * t * t) + 180.f * sink * sink;
    const bool  finished = t >= 2.3f;
    auto&       vertices = state().falling;
    int         first    = 0;
    const auto  flush    = [&]()
    {
        if (vertices.empty())
            return;
        qvk_buffer_write(gl_bmodel_vbo,
                         static_cast<uint32_t>(first * sizeof(glvert_t)),
                         vertices.data(),
                         static_cast<uint32_t>(vertices.size() * sizeof(glvert_t)));
        vertices.clear();
    };
    for (int i : c.faces)
    {
        const auto& f = m.surfaces[i];
        if (first + static_cast<int>(vertices.size()) != f.vbo_firstvert)
            flush();
        if (vertices.empty())
            first = f.vbo_firstvert;
        const auto start = vertices.size();
        vertices.resize(start + static_cast<za::SizeT>(f.numedges));
        if (finished)
        {
            for (auto k = start; k < vertices.size(); ++k)
                vertices[k] = glvert_t{};
            continue;
        }
        VR_BrushFaceVertices(&m, i, vertices.data() + start);
        for (auto k = start; k < vertices.size(); ++k)
        {
            auto&       v     = vertices[k];
            auto        pos   = geom::vec(v.pos) - c.foot;
            const float along = glm::dot(pos, c.direction);
            pos += c.direction * (along * (co - 1.f) + pos.z * si);
            pos.z = pos.z * co - along * si - down;
            geom::store(c.foot + pos, v.pos);
            if (v.swellpin < 0.f)
                geom::store(c.foot + pos, v.centre); // no wind lever arm, keep the bough's tile index
        }
    }
    flush();
    if (finished)
    {
        c.done = true;
        c.faces.clear();
    }
}

static void stepCrowns(qmodel_t& m, float dt)
{
    if (!geomod::boxCount() || !gl_bmodel_vbo.id)
        return;
    auto&       st    = state();
    const auto& pines = geomod::hubPines();
    if (st.crowns.size() != pines.size())
        st.crowns.resize(pines.size());
    for (za::SizeT i = 0; i < pines.size(); ++i)
    {
        const auto& p = pines[i];
        auto&       c = st.crowns[i];
        if (c.done || p.split >= p.hi.z)
            continue;
        if (c.faces.empty())
        {
            detach(c, m, p);
            if (c.faces.empty())
            {
                c.done = true;
                continue;
            }
            if (!st.sawWorld)
                c.age = 2.3f; // already down in the initial map snapshot
        }
        fall(c, m, dt);
    }
}

void frame(const WorldStep& step, const SeatCtx& ctx)
{
    State& st     = state();
    st.stats.live = false;
    if (!st.trees.empty() && ctx.client().worldmodel)
    {
        stepCrowns(*ctx.client().worldmodel, step.seconds(0.1));
        st.sawWorld |= geomodnet::historyReady();
    }
    if (!any())
    {
        st.blazes.clear();
        return;
    }
    makeReady(); // (a little each frame after the load, until all are made)
    const double t0  = Sys_DoubleTime();
    const double now = step.now();
    const float  dt  = step.seconds(0.1);
    st.clock += dt;
    if (dt > 0.f)
    {
        const glm::vec3& eye = ctx.eye();
        // The shared simulation visits hands from all local seats. The first view may be far away.
        const auto nearTree = [&](const glm::vec3& at)
        {
            for (const Tree& t : st.trees)
            {
                if (meets(at, at, NEAR_EYE, t.lo, t.hi))
                    return true;
            }
            return false;
        };
        bool near = nearTree(eye);
        if (!near && seat::inPlay() > 1)
        {
            seat::forEachLocalSeat([&](const SeatCtx& other)
            {
                if (!near && other.index() != ctx.index() && other.client().worldmodel == ctx.client().worldmodel)
                    near = nearTree(other.eye());
            });
        }
        if (near && vr_grass_interact.value != 0.f)
        {
            glm::vec3 heardAt{0.f};
            float     heard = 0.f;
            grass::grasshands::visitPoints(ctx,
                                           [&](const glm::vec3& at, const float radius, const glm::vec3& vel)
            {
                if (push(at, at.z, radius, vel, dt) && glm::length(vel) > heard)
                {
                    heard   = glm::length(vel);
                    heardAt = at;
                }
            });
            // Every local seat's view: what only another seat sees pushes too, each body once.
            const growth::SeatsVisit visit = growth::visitSeatsBodies(ctx,
                                                                      NEAR_EYE,
                                                                      [&](const growth::Body& b)
            {
                if (push(b.foot, b.top, b.radius, b.velocity, dt) && glm::length(b.velocity) > heard)
                {
                    heard   = glm::length(b.velocity);
                    heardAt = glm::vec3{b.foot.x, b.foot.y, b.top};
                }
            });
            st.stats.bodyViews             = visit.views;
            st.stats.bodiesShared          = visit.shared;
            if (heard > 0.f)
            {
                grasssound::leaves(heardAt, heard, st.lastSound, now);
            }
        }
        if (st.testRadius > 0.f)
        {
            (void)push(st.testAt, st.testAt.z, st.testRadius, glm::vec3{0.f}, dt);
        }
        if (vr_tree_burn.value != 0.f)
        {
            flames();
        }
        fires(dt);
        easeBlazes(dt);
        springs(dt);
    }
    bool damaged = false;
    for (const int i : st.grids)
    {
        damaged = damaged || st.boughs[static_cast<za::SizeT>(i)].grid->damaged();
    }
    st.stats.live   = damaged || st.stats.moving > 0;
    st.stats.lastMs = (Sys_DoubleTime() - t0) * 1000.0;
    st.stats.mostMs = za::max(st.stats.mostMs, st.stats.lastMs);
}

// ---- a saved game: u16 damaged boughs (0: nothing more), u16 the map's boughs, each: u16 its number, its cells packed
// (1 burnt or burning, 2 cut, the bits over them a burning one's age: savedAge) ----------------------------------------

// A burning cell's age in six bits, 1..63 (its fire may be still to come), and back.
[[nodiscard]] za::U8 savedAge(const float age)
{
    const float share = za::clamp((age + SAVED_LEAD) / (fireTime() + SAVED_LEAD), 0.f, 1.f);
    return static_cast<za::U8>(1 + static_cast<int>(share * SAVED_STEPS + 0.5f));
}

[[nodiscard]] float ageSaved(const int bits)
{
    return static_cast<float>(bits - 1) / SAVED_STEPS * (fireTime() + SAVED_LEAD) - SAVED_LEAD;
}

void saveFx(savefx::Writer& w)
{
    int n = 0;
    for (const int i : state().grids)
    {
        n += state().boughs[static_cast<za::SizeT>(i)].grid->damaged() ? 1 : 0;
    }
    w.u16(static_cast<za::U16>(n));
    if (n == 0)
    {
        return;
    }
    w.u16(static_cast<za::U16>(state().boughs.size()));
    for (const int i : state().grids)
    {
        const Grid& g = *state().boughs[static_cast<za::SizeT>(i)].grid;
        if (!g.damaged())
        {
            continue;
        }
        za::U8 cells[CELLS];
        for (int c = 0; c < CELLS; ++c)
        {
            const int age = g.fire[c] == Alight ? savedAge(state().clock - g.lit[c]) : 0;
            cells[c]      = static_cast<za::U8>((g.fire[c] != Fresh ? 1 : 0) | (g.cut[c] ? 2 : 0) | age << 2);
        }
        w.u16(static_cast<za::U16>(i));
        w.packed(cells, CELLS);
    }
}

bool loadFx(savefx::Reader& r)
{
    const int n = r.u16();
    if (n == 0)
    {
        return r.ok;
    }
    if (r.u16() != state().boughs.size())
    {
        return false;
    }
    for (int k = 0; k < n; ++k)
    {
        const int i = r.u16();
        za::U8    cells[CELLS];
        if (!r.ok || i >= static_cast<int>(state().boughs.size()) || !r.packed(cells, CELLS))
        {
            return false;
        }
        Grid& g = gridOf(i);
        for (int c = 0; c < CELLS; ++c)
        {
            const bool burnt = g.has[c] && (cells[c] & 1), gone = g.has[c] && (cells[c] & 2);
            const bool burns = burnt && !gone && (cells[c] >> 2) != 0;
            g.fire[c]        = burns ? Alight : burnt ? Burnt : Fresh;
            g.cut[c]         = gone ? 1 : 0;
            g.burnt += burnt && !burns ? 1 : 0;
            g.alight += burns ? 1 : 0;
            if (burns)
            {
                // (what it had done by its age it has done: nothing sounds or spreads twice)
                const float age = ageSaved(cells[c] >> 2);
                g.lit[c]        = state().clock - age;
                g.done[c]       = static_cast<za::U8>(
                    (age >= 0.f ? Told | Spread : 0) | (age > fireTime() * JUMP_AGE ? Jumped : 0));
            }
            g.cuts += gone ? 1 : 0;
        }
        state().stats.burnt += g.burnt;
        state().stats.alight += g.alight;
        state().stats.cut += g.cuts;
        g.dirty = true;
    }
    return r.ok;
}

za::Span<const Blaze> blazes()
{
    return {state().blazes.data(), state().blazes.size()};
}

const Stats& stats()
{
    return state().stats;
}

int count()
{
    return static_cast<int>(state().boughs.size());
}

BoughInfo info(const int bough)
{
    BoughInfo out;
    if (bough < 0 || bough >= count())
    {
        return out;
    }
    const Bough& b = state().boughs[static_cast<za::SizeT>(bough)];
    out.root       = b.root;
    out.tip        = bentAt(b, b.tip);
    out.tree       = b.tree;
    out.push       = glm::length(b.bend);
    if (b.tree < 0)
    {
        return out;
    }
    const Grid& g = gridOf(bough);
    glm::vec3   sum{0.f};
    for (int i = 0; i < CELLS; ++i)
    {
        sum += g.has[i] ? g.at[i] : glm::vec3{0.f};
    }
    sum /= static_cast<float>(za::max(g.opaque, 1));
    float best = 1e30f;
    for (int i = 0; i < CELLS; ++i)
    {
        if (const float d = glm::length(g.at[i] - sum); g.has[i] && d < best)
        {
            best       = d;
            out.middle = bentAt(b, g.at[i]);
        }
    }
    out.opaque = g.opaque;
    out.cut    = g.cuts;
    out.burnt  = g.burnt;
    out.alight = g.alight;
    return out;
}

void testBody(const glm::vec3& at, const float radius)
{
    state().testAt     = at;
    state().testRadius = radius;
}

za::U32 hash()
{
    za::U32 h = 0;
    for (const int i : state().grids)
    {
        const Grid& g = *state().boughs[static_cast<za::SizeT>(i)].grid;
        for (int c = 0; c < CELLS; ++c)
        {
            const za::U32 v = (g.fire[c] != Fresh ? 1u : 0u) | (g.cut[c] ? 2u : 0u);
            h += v ? hashU32(static_cast<za::U32>(i * CELLS + c) * 4u + v) : 0u; // (a sum: in any order)
        }
    }
    return h;
}

void fresh()
{
    State& st = state();
    for (Bough& b : st.boughs)
    {
        b.bend = b.vel = glm::vec3{0.f};
        b.moving       = false;
        b.grid.reset();
    }
    st.grids.clear();
    st.blazes.clear();
    const int boughs = st.stats.boughs, trees = st.stats.trees;
    st.stats        = Stats{};
    st.stats.boughs = boughs;
    st.stats.trees  = trees;
    gpu().ours      = false;
    st.readyNext    = 0; // (made again over the next frames, as after the load)
}

int textureDiffers()
{
    if (!gpu().tex.id || !gpu().ours)
    {
        return -1;
    }
    uploadTiles();
    za::Vector<za::U8> all;
    all.resize(static_cast<za::SizeT>(ATLAS) * ATLAS * 4, za::U8{0});
    if (!qvk_read(gpu().tex, 0, 0, {0, 0, ATLAS, ATLAS}, QVK_RGBA8, all.data()))
    {
        return -1;
    }
    int differs = 0;
    for (int i = 0; i < count(); ++i)
    {
        const Bough& b = state().boughs[static_cast<za::SizeT>(i)];
        za::U8       want[CELLS * 4]{};
        if (b.grid)
        {
            tileOf(*b.grid, want);
        }
        bool same = true;
        for (int c = 0; c < CELLS; ++c)
        {
            const za::SizeT at = static_cast<za::SizeT>(
                ((i / TILES * SIDE + c / SIDE) * ATLAS + i % TILES * SIDE + c % SIDE) * 4);
            same = same && all[at] == want[c * 4] && all[at + 1] == want[c * 4 + 1] && all[at + 3] == want[c * 4 + 3];
        }
        differs += same ? 0 : 1;
    }
    return differs;
}

} // namespace qvr::treeboughs

extern "C" void VR_TreeBoughsBurn(const vec3_t pos, const float scale)
{
    using namespace qvr;
    if (pos)
    {
        (void)treeboughs::burn(geom::vec(pos), za::clamp(vr_tree_burn_blast.value, 0.f, 512.f) * scale, true);
    }
}

extern "C" int VR_TreeBoughsLive(void)
{
    return qvr::treeboughs::state().stats.live;
}

// The bough data belongs to the fenced world draws, even with grass turned off.
bool qvr::treeboughs::gather(r_view_s& view)
{
    if (!VR_TreeBoughsLive())
    {
        return false;
    }
    State& st = state();
    uploadTiles();
    view.set.image[QVK_VI_BOUGH_MAP] = qvk_sample(gpu().tex, QVK_LINEAR);
    st.numbers[0] = glm::vec4{qvr::burnfx::fireShown() ? qvr::burnfx::fireGlow() : 0.f, static_cast<float>(cl.time), 0.f, 0.f};
    for (za::SizeT i = 0; i < st.boughs.size(); ++i)
    {
        const Bough& b    = st.boughs[i];
        st.numbers[1 + i] = glm::vec4{b.bend, b.grid && b.grid->damaged() ? 1.f : 0.f};
    }
    view.set.block[QVK_VB_BOUGHS] = qvk_upload(st.numbers.data(),
                                               static_cast<uint32_t>(st.numbers.size() * sizeof(glm::vec4)));
    return true;
}
