// vr_amb_webs.cpp -- cobwebs in dark corners, door frames and between close beams (ambwebs): vr_amb_webs.hpp says how.

#include "vr_amb_webs.hpp"
#include "vr_amb_flies.hpp"

#include "Zancle/Algorithm/Sort.hpp"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Exp.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/Floor.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "Zancle/String/String.hpp"

#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>

#include "q_types.h"
#include "client.h"
#include "cmd.h"
#include "common.h"
#include "console.h"
#include "cvar.h"
#include "gl_model.h"
#include "gl_texmgr.h"
#include "glquake.h"
#include "host.h"
#include "render.h"
#include "sys.h"
#include "world.h"

#include "cvars/vr_cvars_misc_a.hpp"
#include "tunables/vr_tunables_amb.hpp"

#include "vr_api_render.h"
#include "vr_mem.hpp"
#include "vr_profile.hpp"
#include "vr_random.hpp"
#include "vr_testkit.hpp"

#include <stddef.h>

namespace qvr::ambwebs
{
namespace
{

constexpr int   ATLAS_W     = 256;
constexpr int   ATLAS_H     = 64;
constexpr int   CELL_PX     = 64;
constexpr int   CELL_HUB    = 0;     // a full web, its hub in the middle (corners)
constexpr int   CELL_FAN    = 1;     // a quarter web fanning from the cell's corner (door frames)
constexpr int   CELL_SHEET  = 2;     // threads strung across (between beams)
constexpr float BURN_FRONT  = 160.f; // units/s a burn runs across a web
constexpr float BURN_GLOW   = 0.3f;  // s a strand glows before it is gone
constexpr int   WEB_LIGHTS  = 16;    // dynamic lights a frame the webs read, at most
constexpr float TEAR_FADE   = 0.12f; // s the hole takes to open
constexpr float LIGHT_FLOOR = 0.22f; // the least light on a web (1: full)

enum class Kind : za::U8
{
    Corner,
    Door,
    Beam,
    Count,
};
constexpr const char* KIND_NAMES[] = {"corner", "door frame", "beam gap"};

struct Web
{
    glm::vec3 p[4]{};  // a triangle (corner, door) or a quad (beam: p0 p1 along the ceiling, p2 p3 under them)
    glm::vec2 uv[4]{}; // in its atlas cell
    glm::vec3 n{0.f};  // its plane's normal
    glm::vec3 centre{0.f};
    float     radius{0.f};
    glm::vec3 light[4]{}; // the baked light of each of its ceiling's light styles at level 1 (0..2: 1 Quake's full)
    za::U8    styles[4]{255, 255, 255, 255};
    float     phase{0.f};
    Kind      kind{Kind::Corner};
    za::U8    cell{0};
    // what happened to it (client state)
    float     tearT{-1.f}; // cl.time it was torn (< 0 whole)
    glm::vec3 tearAt{0.f};
    float     tearR{0.f};
    glm::vec3 tearDir{0.f};
    float     burnT{-1.f}; // cl.time it caught fire (< 0 never)
    bool      gone{false}; // (burnt by a torch from the start: never shown)
    glm::vec3 burnAt{0.f};
};

struct Mover
{
    glm::vec3 from{0.f};
    glm::vec3 to{0.f};
    float     radius{0.f};
};

struct FrameLight
{
    glm::vec3 pos{0.f};
    float     radius{0.f};
    glm::vec3 color{0.f};
    glm::vec4 spot{0.f};
};

struct Stats
{
    za::U32 placed[static_cast<int>(Kind::Count)]{};
    za::U32 candidates{0};
    za::U32 drawn{0};
    za::U32 verts{0};
    za::U32 torn{0};
    za::U32 burnt{0};
    double  buildMs{0.0};
    double  frameMs{0.0}; // the last frame's CPU (tears, burns, the vertices)
    double  frameMsAvg{0.0};
};

struct State
{
    const qmodel_t*       builtModel{nullptr};
    int                   builtLevel{-1};
    float                 builtKey{0.f}; // the tunables the placement read (a change rebuilds)
    za::Vector<Web>       webs;
    za::U64               hash{0};
    Stats                 stats;
    GLuint                atlas{0};
    int                   frame{-1};
    za::Vector<Vertex>    verts;   // this frame's
    za::Vector<glm::vec3> lastPos; // each entity's origin the last frame it was seen
    za::Vector<int>       lastFrame;
    glm::vec3             hands[2]{};
    glm::vec3             lastHands[2]{};
    bool                  handsValid{false};
    int                   handsAt{-10}; // the host frame they were posed in
    bool                  lastHandsValid{false};
    glm::vec3             lastHead{0.f};
    glm::vec3             lastBody{0.f};
    bool                  lastPlayer{false};
    double                nextFlames{0.0};
    double                builtTime{0.0}; // cl.time of the build
    FrameLight            lights[WEB_LIGHTS]{};
    int                   lightCount{0};
};
// seat-shared: one world's webs (splitscreen seats see the same torn and burnt webs; the movers are every seat's view).
State st;

// ---- scratch kept between builds (the placement's records) ---------------------------------------------------------

struct CornerRec
{
    za::U64 key{0};
    za::U32 surf{0};
};
struct Candidate
{
    Web     web;
    za::U32 order{0}; // its random draw (the lower first), then its corner key
    za::U64 key{0};
};
struct Scratch
{
    za::Vector<CornerRec> recs;
    za::Vector<Candidate> cands;
    za::Vector<int>       head;
    za::Vector<int>       next;
    za::Vector<float>     texDark; // per texture: its mean brightness (-1 not yet)
};
// seat-shared: the placement's scratch (a build at a time).
Scratch scratch;

void clientReset()
{
    st.builtModel = nullptr; // (a new map, a load: whole webs again)
    st.webs.clear();
    st.lastPos.clear();
    st.lastFrame.clear();
    st.lastPlayer = false;
}
// seat-shared: a registration, not state.
mem::Reset clientStateReset{"ambwebs", mem::ResetEvent::ClientState, mem::ResetPhase::State, &clientReset};

[[nodiscard]] int level()
{
    return za::clamp(static_cast<int>(vr_amb_webs.value), 0, 3);
}

[[nodiscard]] float smooth(const float a, const float b, const float x)
{
    const float t = za::clamp((x - a) / (b - a), 0.f, 1.f);
    return t * t * (3.f - 2.f * t);
}

[[nodiscard]] za::U32 hashU32(za::U32 x)
{
    x ^= x >> 16;
    x *= 0x7feb352du;
    x ^= x >> 15;
    x *= 0x846ca68bu;
    x ^= x >> 16;
    return x;
}

[[nodiscard]] float hash01(const za::U32 x)
{
    return static_cast<float>(hashU32(x) >> 8) * (1.f / 16777216.f);
}

// ---- the world: traces, leaves, textures, lightmaps ----------------------------------------------------------------

// A trace in the world's hull 0 from `from` along `dir` for `len`: true if it hit within it (not starting in a wall).
bool hitWithin(const glm::vec3& from, const glm::vec3& dir, const float len, float* dist = nullptr, glm::vec3* normal = nullptr)
{
    vec3_t  start{from.x, from.y, from.z};
    vec3_t  end{from.x + dir.x * len, from.y + dir.y * len, from.z + dir.z * len};
    trace_t tr{};
    tr.fraction = 1.f;
    tr.allsolid = true;
    VectorCopy(end, tr.endpos);
    SV_RecursiveHullCheck(cl.worldmodel->hulls, 0, 0.f, 1.f, start, end, &tr);
    if (tr.startsolid || tr.allsolid || tr.fraction >= 1.f)
    {
        return false;
    }
    if (dist)
    {
        *dist = tr.fraction * len;
    }
    if (normal)
    {
        *normal = glm::vec3{tr.plane.normal[0], tr.plane.normal[1], tr.plane.normal[2]};
    }
    return true;
}

// How far a trace goes from `from` along `dir` (len if nothing is in the way).
[[nodiscard]] float reach(const glm::vec3& from, const glm::vec3& dir, const float len)
{
    float d = len;
    return hitWithin(from, dir, len, &d) ? d : len;
}

[[nodiscard]] bool emptyAt(const glm::vec3& p)
{
    vec3_t         v{p.x, p.y, p.z};
    const mleaf_t* leaf = Mod_PointInLeaf(v, cl.worldmodel);
    return leaf && leaf->contents == CONTENTS_EMPTY;
}

[[nodiscard]] const texture_t* textureOf(const qmodel_t* m, const msurface_t* s)
{
    if (!s->texinfo || !m->textures || s->texinfo->texnum < 0 || s->texinfo->texnum >= m->numtextures)
    {
        return nullptr;
    }
    return m->textures[s->texinfo->texnum];
}

[[nodiscard]] bool hasWord(const char* name, const char* word)
{
    for (const char* p = name; *p; ++p)
    {
        int i = 0;
        while (word[i] && p[i] && (p[i] | 32) == word[i])
        {
            ++i;
        }
        if (!word[i])
        {
            return true;
        }
    }
    return false;
}

// A texture's mean brightness (0..1, from its palette pixels), cached by its number.
[[nodiscard]] float textureBrightness(const qmodel_t* m, const msurface_t* s)
{
    const texture_t* tx = textureOf(m, s);
    if (!tx || tx->width == 0 || tx->height == 0 || tx->width > 1024 || tx->height > 1024)
    {
        return 0.5f;
    }
    const int i = s->texinfo->texnum;
    if (scratch.texDark.size() < static_cast<za::SizeT>(m->numtextures))
    {
        scratch.texDark.resize(static_cast<za::SizeT>(m->numtextures), -1.f);
    }
    if (scratch.texDark[static_cast<za::SizeT>(i)] < 0.f)
    {
        const byte* px  = reinterpret_cast<const byte*>(tx + 1);
        const int   n   = static_cast<int>(tx->width * tx->height);
        float       sum = 0.f;
        for (int k = 0; k < n; k += 3)
        {
            const za::U32 c = d_8to24table[px[k]];
            sum += static_cast<float>((c & 0xffu) + ((c >> 8) & 0xffu) + ((c >> 16) & 0xffu)) * (1.f / 765.f);
        }
        scratch.texDark[static_cast<za::SizeT>(i)] = sum / static_cast<float>((n + 2) / 3);
    }
    return scratch.texDark[static_cast<za::SizeT>(i)];
}

// How readily a texture takes webs: 1 clean metal or tech, 1.5 anything else, 2 old stone, wood, brick, or a dark one.
[[nodiscard]] float textureAge(const qmodel_t* m, const msurface_t* s)
{
    const texture_t* tx = textureOf(m, s);
    if (!tx)
    {
        return 1.5f;
    }
    const char* name = tx->name;
    if (textureBrightness(m, s) < 0.2f)
    {
        return 2.f;
    }
    for (const char* w :
         {"wood", "wiz",   "stone", "brick", "bric",  "rock", "cop",  "city", "church", "ground", "dirt",
          "cave", "swamp", "mud",   "grave", "skull", "rune", "dung", "wall", "crate",  "rust",   "old"})
    {
        if (hasWord(name, w))
        {
            return 2.f;
        }
    }
    for (const char* w : {"tech", "comp", "metal", "met", "plat", "slip", "light", "base", "door", "button"})
    {
        if (hasWord(name, w))
        {
            return 1.f;
        }
    }
    return 1.5f;
}

// The baked light of a surface's lightmap at `pos`, each of its styles at level 1 (1: Quake's full light).
void sampleLightmap(const msurface_t* s, const glm::vec3& pos, glm::vec3 out[4], za::U8 styles[4])
{
    for (int i = 0; i < 4; ++i)
    {
        out[i]    = glm::vec3{0.f};
        styles[i] = 255;
    }
    if (!s->samples || !s->texinfo)
    {
        out[0]    = glm::vec3{0.5f};
        styles[0] = 0;
        return;
    }
    const float sc = pos.x * s->texinfo->vecs[0][0] + pos.y * s->texinfo->vecs[0][1] + pos.z * s->texinfo->vecs[0][2] +
                     s->texinfo->vecs[0][3];
    const float tc = pos.x * s->texinfo->vecs[1][0] + pos.y * s->texinfo->vecs[1][1] + pos.z * s->texinfo->vecs[1][2] +
                     s->texinfo->vecs[1][3];
    const int   smax = (s->extents[0] >> 4) + 1;
    const int   tmax = (s->extents[1] >> 4) + 1;
    const int   ds   = za::clamp(static_cast<int>(sc) - s->texturemins[0], 0, static_cast<int>(s->extents[0])) >> 4;
    const int   dt   = za::clamp(static_cast<int>(tc) - s->texturemins[1], 0, static_cast<int>(s->extents[1])) >> 4;
    const byte* base = s->samples + (za::clamp(dt, 0, tmax - 1) * smax + za::clamp(ds, 0, smax - 1)) * 3;
    for (int m = 0; m < MAXLIGHTMAPS && m < 4 && s->styles[m] != 255; ++m)
    {
        out[m]    = glm::vec3{base[0], base[1], base[2]} * (1.f / 128.f);
        styles[m] = s->styles[m];
        base += smax * tmax * 3;
    }
}

[[nodiscard]] glm::vec3 surfNormal(const msurface_t* s)
{
    const glm::vec3 n{s->plane->normal[0], s->plane->normal[1], s->plane->normal[2]};
    return (s->flags & SURF_PLANEBACK) ? -n : n;
}

// ---- placement ----------------------------------------------------------------------------------------------------

struct Face
{
    glm::vec3         n{0.f};
    const msurface_t* surf{nullptr};
};

[[nodiscard]] glm::vec3 horizontal(const glm::vec3& v)
{
    const glm::vec3 h{v.x, v.y, 0.f};
    const float     l = glm::length(h);
    return l > 1e-4f ? h / l : glm::vec3{0.f};
}

bool finishWeb(Web& w, const msurface_t* ceiling, const glm::vec3& at, const za::U32 seed)
{
    const int corners = w.kind == Kind::Beam ? 4 : 3;
    glm::vec3 c{0.f};
    for (int i = 0; i < corners; ++i)
    {
        c += w.p[i];
    }
    w.centre = c / static_cast<float>(corners);
    w.radius = 0.f;
    for (int i = 0; i < corners; ++i)
    {
        w.radius = za::max(w.radius, glm::length(w.p[i] - w.centre));
    }
    sampleLightmap(ceiling, at, w.light, w.styles);
    w.phase = hash01(seed ^ 0x51ed27u) * 6.2831853f;
    // (all of it in the open air: its middle, and each corner a little in from where it is anchored)
    bool open = emptyAt(w.centre);
    for (int i = 0; i < corners && open; ++i)
    {
        open = emptyAt(w.p[i] + (w.centre - w.p[i]) * 0.15f);
    }
    return open;
}

// The corner at `v` with the faces meeting there: a web of each kind it can take (the first that fits), or none.
bool webAt(const glm::vec3& v, const Face* faces, const int count, const za::U32 seed, const float size, Web& out)
{
    const Face* ceiling = nullptr;
    for (int i = 0; i < count; ++i)
    {
        if (faces[i].n.z < -0.7f && !ceiling)
        {
            ceiling = &faces[i];
        }
    }
    if (!ceiling)
    {
        return false;
    }
    const glm::vec3 nc = ceiling->n;
    const glm::vec3 up{0.f, 0.f, 1.f};
    const float     u1 = hash01(seed ^ 0x1234567u);
    const float     u2 = hash01(seed ^ 0x89abcdeu);
    const float     u3 = hash01(seed ^ 0x2468aceu);

    // A corner: a ceiling and two walls, concave (short traces from just inside it hit all three)
    if (vr_amb_webs_corners.value != 0.f)
    {
        for (int a = 0; a < count; ++a)
        {
            for (int b = a + 1; b < count; ++b)
            {
                const glm::vec3 na = faces[a].n;
                const glm::vec3 nb = faces[b].n;
                if (za::fabs(na.z) > 0.3f || za::fabs(nb.z) > 0.3f || za::fabs(glm::dot(na, nb)) > 0.5f)
                {
                    continue;
                }
                const glm::vec3 p = v + (na + nb + nc) * 3.f;
                if (!emptyAt(p) || !hitWithin(p, -na, 7.f) || !hitWithin(p, -nb, 7.f) || !hitWithin(p, -nc, 7.f))
                {
                    continue;
                }
                const glm::vec3 da = horizontal(nb - na * glm::dot(na, nb)); // along wall a, out of the corner
                const glm::vec3 db = horizontal(na - nb * glm::dot(na, nb));
                const float     r  = (26.f + 30.f * u1) * size;
                const float     ra = za::min(r * (0.8f + 0.4f * u2), reach(p, da, r * 1.2f + 4.f) * 0.85f);
                const float     rb = za::min(r * (0.8f + 0.4f * u3), reach(p, db, r * 1.2f + 4.f) * 0.85f);
                const float     rd = za::min(r * (0.5f + 0.4f * u2 * u3), reach(p, -up, r + 4.f) * 0.8f);
                if (ra < 8.f || rb < 8.f || rd < 6.f)
                {
                    continue;
                }
                // (the walls and the ceiling still there at its far corners)
                const glm::vec3 pa = p + da * (ra - 3.f);
                const glm::vec3 pb = p + db * (rb - 3.f);
                if (!hitWithin(pa, -na, 7.f) || !hitWithin(pa, -nc, 7.f) || !hitWithin(pb, -nb, 7.f) ||
                    !hitWithin(pb, -nc, 7.f))
                {
                    continue;
                }
                const glm::vec3 c = v + (na + nb + nc) * 0.4f;
                out.kind          = Kind::Corner;
                out.cell          = CELL_HUB;
                out.p[0]          = c + da * ra;
                out.p[1]          = c + db * rb;
                out.p[2]          = c - up * rd;
                out.n             = glm::normalize(na + nb + nc);
                out.uv[0]         = glm::vec2{0.5f, 0.98f};
                out.uv[1]         = glm::vec2{0.5f - 0.42f, 0.5f - 0.24f};
                out.uv[2]         = glm::vec2{0.5f + 0.42f, 0.5f - 0.24f};
                if (finishWeb(out, ceiling->surf, v, seed))
                {
                    return true;
                }
            }
        }
    }

    // A door frame's top corner: a ceiling (the lintel), a jamb, and the wall's face turning away (convex)
    if (vr_amb_webs_doors.value != 0.f)
    {
        for (int j = 0; j < count; ++j)
        {
            const glm::vec3 nj = faces[j].n;
            if (za::fabs(nj.z) > 0.3f)
            {
                continue;
            }
            for (int f = 0; f < count; ++f)
            {
                const glm::vec3 nf = faces[f].n;
                if (f == j || za::fabs(nf.z) > 0.3f || za::fabs(glm::dot(nf, nj)) > 0.3f)
                {
                    continue;
                }
                const glm::vec3 p = v + nj * 3.f + nc * 3.f - nf * 3.f; // (in the opening, by its corner)
                if (!emptyAt(p) || !hitWithin(p, -nj, 6.f) || !hitWithin(p, -nc, 6.f) || hitWithin(p, nf, 12.f) ||
                    hitWithin(v + nf * 3.f + nj * 3.f + nc * 3.f, -nf, 8.f))
                {
                    continue;
                }
                const float width  = reach(p, nj, 160.f);
                const float height = reach(p, -up, 200.f);
                const float r      = za::min((12.f + 16.f * u1) * size, za::min(width * 0.35f, height * 0.3f));
                if (r < 6.f)
                {
                    continue;
                }
                const glm::vec3 c = v - nf * 2.f + nj * 0.4f + nc * 0.4f;
                out.kind          = Kind::Door;
                out.cell          = CELL_FAN;
                out.p[0]          = c;
                out.p[1]          = c + nj * r;
                out.p[2]          = c - up * r * (0.8f + 0.3f * u2);
                out.n             = nf;
                out.uv[0]         = glm::vec2{0.02f, 0.02f};
                out.uv[1]         = glm::vec2{0.98f, 0.02f};
                out.uv[2]         = glm::vec2{0.02f, 0.98f};
                if (finishWeb(out, ceiling->surf, v, seed))
                {
                    return true;
                }
            }
        }
    }

    // Between close beams (or a narrow gap under a ceiling): a wall here, another facing it 12..64 units across
    if (vr_amb_webs_beams.value != 0.f)
    {
        for (int a = 0; a < count; ++a)
        {
            const glm::vec3 na = faces[a].n;
            if (za::fabs(na.z) > 0.3f)
            {
                continue;
            }
            const glm::vec3 p = v + na * 2.f + nc * 2.f;
            float           g = 0.f;
            glm::vec3       hn{0.f};
            if (!emptyAt(p) || !hitWithin(p, na, 64.f, &g, &hn) || g < 10.f || glm::dot(hn, na) > -0.9f)
            {
                continue;
            }
            // How deep the gap goes, both walls still there
            float depth = 0.f;
            for (const float k : {6.f, 10.f, 14.f, 18.f, 24.f})
            {
                const glm::vec3 q = v + na * 2.f + nc * k;
                if (!emptyAt(q) || !hitWithin(q, -na, 4.f) || !hitWithin(q + na * (g - 2.f), na, 6.f))
                {
                    break;
                }
                depth = k;
            }
            if (depth < 6.f || !hitWithin(v + na * (g * 0.5f + 2.f) + nc * 2.f, -nc, 6.f))
            {
                continue;
            }
            const float     h = za::min(depth * (0.7f + 0.3f * u2), (6.f + 14.f * u1) * size);
            const glm::vec3 c = v + nc * 0.4f + na * 0.4f;
            out.kind          = Kind::Beam;
            out.cell          = CELL_SHEET;
            out.p[0]          = c;
            out.p[1]          = c + na * (g + 1.2f);
            out.p[2]          = out.p[1] - up * h;
            out.p[3]          = c - up * h;
            out.n             = horizontal(glm::vec3{-na.y, na.x, 0.f});
            out.uv[0]         = glm::vec2{0.02f, 0.02f};
            out.uv[1]         = glm::vec2{0.98f, 0.02f};
            out.uv[2]         = glm::vec2{0.98f, 0.98f};
            out.uv[3]         = glm::vec2{0.02f, 0.98f};
            if (finishWeb(out, ceiling->surf, v, seed))
            {
                return true;
            }
        }
    }
    return false;
}

[[nodiscard]] za::U64 cornerKey(const float* v)
{
    const auto q = [](const float f)
    { return static_cast<za::U64>(static_cast<za::I64>(za::floor(f + 0.5f)) + 32768) & 0xfffffu; };
    return (q(v[0]) << 40) | (q(v[1]) << 20) | q(v[2]);
}

[[nodiscard]] za::U32 mapSeed(const qmodel_t* m)
{
    za::U32 h = 2166136261u;
    for (const char* p = m->name; *p; ++p)
    {
        h = (h ^ static_cast<za::U8>(*p)) * 16777619u;
    }
    return h;
}

[[nodiscard]] float placementKey()
{
    return vr_amb_webs_density.value * 1.31f + vr_amb_webs_size.value * 7.7f + vr_amb_webs_dark.value * 13.3f +
           vr_amb_webs_spacing.value * 0.173f + vr_amb_webs_corners.value * 101.f + vr_amb_webs_doors.value * 203.f +
           vr_amb_webs_beams.value * 409.f;
}

void build(const qmodel_t* m)
{
    const double t0 = Sys_DoubleTime();
    st.webs.clear();
    st.stats      = Stats{};
    st.builtModel = m;
    st.builtLevel = level();
    st.builtKey   = placementKey();
    st.hash       = 0;
    scratch.texDark.clear();
    if (!m || !m->surfaces || st.builtLevel == 0)
    {
        return;
    }
    const za::U32 seed0 = mapSeed(m);

    // Every corner of the world's faces with the face (sky, liquids and the like left out)
    scratch.recs.clear();
    const int first = za::max(m->firstmodelsurface, 0);
    const int last  = za::min(first + m->nummodelsurfaces, m->numsurfaces);
    for (int si = first; si < last; ++si)
    {
        const msurface_t* s  = &m->surfaces[si];
        const texture_t*  tx = textureOf(m, s);
        if (!tx || (s->flags & (SURF_DRAWSKY | SURF_DRAWTURB | SURF_DRAWBACKGROUND)) || tx->type == TEXTYPE_SKY ||
            TEXTYPE_ISLIQUID(tx->type) || tx->type == TEXTYPE_CUTOUT)
        {
            continue;
        }
        for (int e = 0; e < s->numedges; ++e)
        {
            const int ei = m->surfedges[s->firstedge + e];
            const float* v = ei > 0 ? m->vertexes[m->edges[ei].v[0]].position : m->vertexes[m->edges[-ei].v[1]].position;
            scratch.recs.pushBack(CornerRec{cornerKey(v), static_cast<za::U32>(si)});
        }
    }
    za::quickSort(scratch.recs.begin(), scratch.recs.end(), [](const CornerRec& a, const CornerRec& b) {
        return a.key != b.key ? a.key < b.key : a.surf < b.surf;
    });

    // Each corner: its faces (one per plane), a web if one fits, kept if dark enough and drawn by the density
    const float     lv       = st.builtLevel == 1 ? 0.45f : st.builtLevel == 2 ? 1.f : 1.6f;
    const float     density  = za::clamp(vr_amb_webs_density.value, 0.f, 10.f) * lv;
    const float     size     = za::clamp(vr_amb_webs_size.value, 0.1f, 5.f);
    const float     dark     = za::clamp(vr_amb_webs_dark.value, 0.f, 4.f);
    constexpr float CHANCE[] = {0.6f, 0.22f, 0.35f}; // door frames halved (his note 2026-12-05: 153 on e1m2 was a lot)
    scratch.cands.clear();
    for (za::SizeT i = 0; i < scratch.recs.size();)
    {
        za::SizeT j = i;
        Face      faces[8];
        int       count = 0;
        float     age   = 0.f;
        while (j < scratch.recs.size() && scratch.recs[j].key == scratch.recs[i].key)
        {
            const msurface_t* s    = &m->surfaces[scratch.recs[j].surf];
            const glm::vec3   n    = surfNormal(s);
            bool              seen = false;
            for (int k = 0; k < count; ++k)
            {
                seen = seen || glm::dot(faces[k].n, n) > 0.97f;
            }
            if (!seen && count < 8)
            {
                faces[count++] = Face{n, s};
                age            = za::max(age, textureAge(m, s));
            }
            ++j;
        }
        const za::U64 key = scratch.recs[i].key;
        const float*  pos = nullptr;
        {
            // (the corner's position, from its first face's edges)
            const msurface_t* s = &m->surfaces[scratch.recs[i].surf];
            for (int e = 0; e < s->numedges && !pos; ++e)
            {
                const int ei = m->surfedges[s->firstedge + e];
                const float* v = ei > 0 ? m->vertexes[m->edges[ei].v[0]].position : m->vertexes[m->edges[-ei].v[1]].position;
                pos = cornerKey(v) == key ? v : nullptr;
            }
        }
        i = j;
        if (count < 2 || !pos)
        {
            continue;
        }
        const za::U32   seed = seed0 ^ hashU32(static_cast<za::U32>(key) ^ hashU32(static_cast<za::U32>(key >> 32)));
        Web             w;
        const glm::vec3 v{pos[0], pos[1], pos[2]};
        if (!webAt(v, faces, count, seed, size, w))
        {
            continue;
        }
        ++st.stats.candidates;
        glm::vec3 l{0.f};
        for (int k = 0; k < 4; ++k)
        {
            l += w.light[k];
        }
        const float lit   = za::max(l.x, l.y, l.z);
        const float limit = dark * age;
        if (lit > limit)
        {
            continue;
        }
        const float chance = CHANCE[static_cast<int>(w.kind)] * density *
                             za::clamp(1.3f - 0.6f * lit / za::max(limit, 1e-3f), 0.5f, 1.3f);
        const float roll   = hash01(seed ^ 0xc0b3eb5u);
        if (roll >= chance)
        {
            continue;
        }
        scratch.cands.pushBack(Candidate{w, hashU32(seed ^ 0x7e57u), key});
    }

    // Kept apart: the candidates in their random order, each one kept if none kept is within the spacing
    za::quickSort(scratch.cands.begin(), scratch.cands.end(), [](const Candidate& a, const Candidate& b) {
        return a.order != b.order ? a.order < b.order : a.key < b.key;
    });
    const float   spacing = za::clamp(vr_amb_webs_spacing.value, 8.f, 2000.f);
    constexpr int BUCKETS = 4096;
    scratch.head.clear();
    scratch.head.resize(BUCKETS, -1);
    scratch.next.clear();
    const auto bucket = [](const int x, const int y, const int z)
    {
        return static_cast<int>(hashU32(static_cast<za::U32>(x) * 73856093u ^ static_cast<za::U32>(y) * 19349663u ^
                                        static_cast<za::U32>(z) * 83492791u) &
                                (BUCKETS - 1));
    };
    for (const Candidate& c : scratch.cands)
    {
        const int cx   = static_cast<int>(za::floor(c.web.centre.x / spacing));
        const int cy   = static_cast<int>(za::floor(c.web.centre.y / spacing));
        const int cz   = static_cast<int>(za::floor(c.web.centre.z / spacing));
        bool      near = false;
        for (int dx = -1; dx <= 1 && !near; ++dx)
        {
            for (int dy = -1; dy <= 1 && !near; ++dy)
            {
                for (int dz = -1; dz <= 1 && !near; ++dz)
                {
                    for (int k = scratch.head[static_cast<za::SizeT>(bucket(cx + dx, cy + dy, cz + dz))]; k >= 0 && !near;
                         k = scratch.next[static_cast<za::SizeT>(k)])
                    {
                        near = glm::length(st.webs[static_cast<za::SizeT>(k)].centre - c.web.centre) < spacing;
                    }
                }
            }
        }
        if (near)
        {
            continue;
        }
        const int b = bucket(cx, cy, cz);
        scratch.next.pushBack(scratch.head[static_cast<za::SizeT>(b)]);
        scratch.head[static_cast<za::SizeT>(b)] = static_cast<int>(st.webs.size());
        st.webs.pushBack(c.web);
        ++st.stats.placed[static_cast<int>(c.web.kind)];
    }

    // The placement's hash (the same map and settings: the same webs on every client)
    za::U64 h = 1469598103934665603ull;
    for (const Web& w : st.webs)
    {
        for (const glm::vec3& p : w.p)
        {
            for (int k = 0; k < 3; ++k)
            {
                h = (h ^ static_cast<za::U64>(static_cast<za::I64>(za::floor(p[k] * 8.f + 0.5f)))) * 1099511628211ull;
            }
        }
        h = (h ^ static_cast<za::U64>(w.kind)) * 1099511628211ull;
    }
    st.hash          = h;
    st.stats.buildMs = (Sys_DoubleTime() - t0) * 1000.0;
    st.builtTime     = cl.time;
}

// ---- the atlas (drawn once, from the Quake palette's greys) ---------------------------------------------------------

struct Painter
{
    za::Vector<za::U8> px;
    za::U32            rng{0x2545f491u}; // (vrand::xorshift01's stream)

    void plot(const int cell, const int x, const int y, const float a, const int grey)
    {
        if (x < 1 || y < 1 || x >= CELL_PX - 1 || y >= CELL_PX - 1)
        {
            return; // (a clear border: no bleeding between cells)
        }
        za::U8*      p  = &px[static_cast<za::SizeT>((y * ATLAS_W + cell * CELL_PX + x) * 4)];
        const za::U8 al = static_cast<za::U8>(za::clamp(a, 0.f, 1.f) * 255.f);
        if (al > p[3])
        {
            const za::U32 c = d_8to24table[grey & 255];
            p[0]            = static_cast<za::U8>(c & 0xffu);
            p[1]            = static_cast<za::U8>((c >> 8) & 0xffu);
            p[2]            = static_cast<za::U8>((c >> 16) & 0xffu);
            p[3]            = al;
        }
    }
    // A thread from a to b (a pixel wide, now and then broken), its grey from the palette's grey ramp.
    void line(const int cell, const glm::vec2 a, const glm::vec2 b, const float alpha, const float breaks)
    {
        const float len  = glm::length(b - a);
        const int   n    = za::max(static_cast<int>(len * 1.5f), 1);
        int         grey = 9 + static_cast<int>(vrand::xorshift01(rng) * 5.f);
        bool        gap  = false;
        for (int i = 0; i <= n; ++i)
        {
            if ((i & 3) == 0)
            {
                gap  = vrand::xorshift01(rng) < breaks;
                grey = za::clamp(grey + static_cast<int>(vrand::xorshift01(rng) * 3.f) - 1, 7, 14);
            }
            if (!gap)
            {
                const glm::vec2 p = a + (b - a) * (static_cast<float>(i) / static_cast<float>(n));
                plot(cell, static_cast<int>(p.x), static_cast<int>(p.y), alpha, grey);
            }
        }
    }
    // A sagging thread: two halves through a middle pulled toward `toward` by `sag`.
    void sagLine(const int cell, const glm::vec2 a, const glm::vec2 b, const glm::vec2 toward, const float sag, const float alpha)
    {
        const glm::vec2 mid = (a + b) * 0.5f;
        const glm::vec2 m   = mid + (toward - mid) * sag;
        line(cell, a, m, alpha, 0.05f);
        line(cell, m, b, alpha, 0.05f);
    }
    void dust(const int cell, const int count, const float alpha)
    {
        for (int i = 0; i < count; ++i)
        {
            plot(cell,
                 static_cast<int>(vrand::xorshift01(rng) * CELL_PX),
                 static_cast<int>(vrand::xorshift01(rng) * CELL_PX),
                 alpha,
                 5 + static_cast<int>(vrand::xorshift01(rng) * 3.f));
        }
    }
};

void paintAtlas(Painter& pt)
{
    pt.px.clear();
    pt.px.resize(static_cast<za::SizeT>(ATLAS_W * ATLAS_H * 4), za::U8{0});
    // A full web, its hub in the middle: spokes and a spiral sagging between them
    {
        const glm::vec2 hub{31.5f, 31.5f};
        const int       spokes = 11;
        float           ang[spokes];
        for (int i = 0; i < spokes; ++i)
        {
            ang[i] = (static_cast<float>(i) + (vrand::xorshift01(pt.rng) - 0.5f) * 0.35f) * 6.2831853f / spokes;
            pt.line(CELL_HUB, hub, hub + glm::vec2{za::cos(ang[i]), za::sin(ang[i])} * 31.f, 0.85f, 0.04f);
        }
        for (float r = 3.f; r < 30.f; r += 2.4f + vrand::xorshift01(pt.rng) * 1.2f)
        {
            for (int i = 0; i < spokes; ++i)
            {
                if (vrand::xorshift01(pt.rng) < 0.16f)
                {
                    continue;
                }
                const float     a0 = ang[i];
                const float     a1 = ang[(i + 1) % spokes] + (i + 1 == spokes ? 6.2831853f : 0.f);
                const glm::vec2 p0 = hub + glm::vec2{za::cos(a0), za::sin(a0)} * r;
                const glm::vec2 p1 = hub + glm::vec2{za::cos(a1), za::sin(a1)} *
                                               (r * (0.95f + 0.1f * vrand::xorshift01(pt.rng)));
                pt.sagLine(CELL_HUB, p0, p1, hub, 0.08f, 0.6f);
            }
        }
        pt.dust(CELL_HUB, 50, 0.3f);
    }
    // A quarter web fanning from the corner (0, 0): its two edges the anchors, arcs between the spokes
    {
        const glm::vec2 hub{1.f, 1.f};
        const int       spokes = 7;
        float           ang[spokes];
        for (int i = 0; i < spokes; ++i)
        {
            const float t = static_cast<float>(i) / (spokes - 1);
            ang[i] = (t + (i > 0 && i < spokes - 1 ? (vrand::xorshift01(pt.rng) - 0.5f) * 0.12f : 0.f)) * 1.5707963f;
            pt.line(CELL_FAN,
                    hub,
                    hub + glm::vec2{za::cos(ang[i]), za::sin(ang[i])} * 62.f,
                    i == 0 || i == spokes - 1 ? 0.9f : 0.8f,
                    0.04f);
        }
        for (float r = 5.f; r < 60.f; r += 3.5f + vrand::xorshift01(pt.rng) * 2.f)
        {
            for (int i = 0; i + 1 < spokes; ++i)
            {
                if (vrand::xorshift01(pt.rng) < 0.18f)
                {
                    continue;
                }
                const glm::vec2 p0 = hub + glm::vec2{za::cos(ang[i]), za::sin(ang[i])} * r;
                const glm::vec2 p1 = hub + glm::vec2{za::cos(ang[i + 1]), za::sin(ang[i + 1])} *
                                               (r * (0.94f + 0.12f * vrand::xorshift01(pt.rng)));
                pt.sagLine(CELL_FAN, p0, p1, hub, 0.1f, 0.6f);
            }
        }
        for (int i = 0; i < 120; ++i) // (a dusty sheet in the corner)
        {
            const float a = vrand::xorshift01(pt.rng) * 1.5707963f;
            const float r = vrand::xorshift01(pt.rng) * vrand::xorshift01(pt.rng) * 14.f;
            pt.plot(CELL_FAN, static_cast<int>(1.f + za::cos(a) * r), static_cast<int>(1.f + za::sin(a) * r), 0.3f, 6);
        }
        pt.dust(CELL_FAN, 30, 0.25f);
    }
    // A sheet between beams: threads strung across, sagging, a few hanging loose
    {
        for (int i = 0; i < 10; ++i)
        {
            const float     y0  = 2.f + vrand::xorshift01(pt.rng) * 46.f * (static_cast<float>(i) / 10.f + 0.1f);
            const float     y1  = y0 + (vrand::xorshift01(pt.rng) - 0.5f) * 10.f;
            const float     sag = 3.f + vrand::xorshift01(pt.rng) * 9.f;
            const glm::vec2 a{1.f, y0};
            const glm::vec2 b{62.f, za::clamp(y1, 1.f, 60.f)};
            pt.sagLine(CELL_SHEET, a, b, glm::vec2{31.f, 63.f}, sag / 31.f, 0.55f);
        }
        for (int i = 0; i < 6; ++i)
        {
            const float x = 4.f + vrand::xorshift01(pt.rng) * 56.f;
            pt.line(CELL_SHEET,
                    glm::vec2{x, 1.f},
                    glm::vec2{x + (vrand::xorshift01(pt.rng) - 0.5f) * 8.f, 20.f + vrand::xorshift01(pt.rng) * 42.f},
                    0.5f,
                    0.08f);
        }
        for (int i = 0; i < 4; ++i)
        {
            pt.line(CELL_SHEET,
                    glm::vec2{1.f, vrand::xorshift01(pt.rng) * 30.f},
                    glm::vec2{62.f, vrand::xorshift01(pt.rng) * 50.f},
                    0.45f,
                    0.1f);
        }
        pt.dust(CELL_SHEET, 60, 0.2f);
    }
    // A speck (a fly): a dark round blot
    for (int y = 0; y < CELL_PX; ++y)
    {
        for (int x = 0; x < CELL_PX; ++x)
        {
            const float d = glm::length(glm::vec2{static_cast<float>(x) - 31.5f, static_cast<float>(y) - 31.5f});
            pt.plot(CELL_SPECK, x, y, 1.f - smooth(20.f, 28.f, d), 2);
        }
    }
}

void ensureAtlas()
{
    if (st.atlas != 0)
    {
        return;
    }
    Painter pt;
    paintAtlas(pt);
    glGenTextures(1, &st.atlas);
    GL_BindNative(GL_TEXTURE0, GL_TEXTURE_2D, st.atlas);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, ATLAS_W, ATLAS_H, 0, GL_RGBA, GL_UNSIGNED_BYTE, pt.px.data());
    glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
    GL_GenerateMipmapFunc(GL_TEXTURE_2D);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST); // (pixel threads, Quake's look)
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    GL_ObjectLabelFunc(GL_TEXTURE, st.atlas, -1, "ambient webs atlas"); // (vr_vram_report)
}

// ---- tearing and burning ------------------------------------------------------------------------------------------

// The point of triangle abc nearest p (Ericson, Real-Time Collision Detection 5.1.5).
[[nodiscard]] glm::vec3 nearestOnTriangle(const glm::vec3& p, const glm::vec3& a, const glm::vec3& b, const glm::vec3& c)
{
    const glm::vec3 ab = b - a, ac = c - a, ap = p - a;
    const float     d1 = glm::dot(ab, ap), d2 = glm::dot(ac, ap);
    if (d1 <= 0.f && d2 <= 0.f)
    {
        return a;
    }
    const glm::vec3 bp = p - b;
    const float     d3 = glm::dot(ab, bp), d4 = glm::dot(ac, bp);
    if (d3 >= 0.f && d4 <= d3)
    {
        return b;
    }
    const float vc = d1 * d4 - d3 * d2;
    if (vc <= 0.f && d1 >= 0.f && d3 <= 0.f)
    {
        return a + ab * (d1 / (d1 - d3));
    }
    const glm::vec3 cp = p - c;
    const float     d5 = glm::dot(ab, cp), d6 = glm::dot(ac, cp);
    if (d6 >= 0.f && d5 <= d6)
    {
        return c;
    }
    const float vb = d5 * d2 - d1 * d6;
    if (vb <= 0.f && d2 >= 0.f && d6 <= 0.f)
    {
        return a + ac * (d2 / (d2 - d6));
    }
    const float va = d3 * d6 - d5 * d4;
    if (va <= 0.f && (d4 - d3) >= 0.f && (d5 - d6) >= 0.f)
    {
        return b + (c - b) * ((d4 - d3) / ((d4 - d3) + (d5 - d6)));
    }
    const float denom = 1.f / (va + vb + vc);
    return a + ab * (vb * denom) + ac * (vc * denom);
}

[[nodiscard]] glm::vec3 nearestOnWeb(const Web& w, const glm::vec3& p)
{
    glm::vec3 q = nearestOnTriangle(p, w.p[0], w.p[1], w.p[2]);
    if (w.kind == Kind::Beam)
    {
        const glm::vec3 q2 = nearestOnTriangle(p, w.p[0], w.p[2], w.p[3]);
        q                  = glm::length(q2 - p) < glm::length(q - p) ? q2 : q;
    }
    return q;
}

void tear(Web& w, const glm::vec3& at, const glm::vec3& dir, const float radius)
{
    if (w.tearT >= 0.f || w.burnT >= 0.f)
    {
        return;
    }
    w.tearT   = static_cast<float>(cl.time);
    w.tearAt  = at;
    w.tearR   = za::clamp(vr_amb_webs_hole.value, 0.f, 3.f) * w.radius + radius;
    w.tearDir = dir;
    ++st.stats.torn;
}

void burn(Web& w, const glm::vec3& from)
{
    if (w.burnT >= 0.f)
    {
        return;
    }
    w.burnT  = static_cast<float>(cl.time);
    w.burnAt = nearestOnWeb(w, from);
    ++st.stats.burnt;
}

[[nodiscard]] bool burntOut(const Web& w)
{
    return w.gone || (w.burnT >= 0.f && static_cast<float>(cl.time) - w.burnT > w.radius * 2.f / BURN_FRONT + BURN_GLOW);
}

// A mover's sweep this frame against every web near it: the first it goes through torn where it went.
void sweep(const Mover& mv)
{
    const glm::vec3 d     = mv.to - mv.from;
    const float     len   = glm::length(d);
    const glm::vec3 dir   = len > 1e-3f ? d / len : glm::vec3{0.f, 0.f, -1.f};
    const int       steps = za::clamp(static_cast<int>(len / za::max(mv.radius, 1.f)) + 1, 1, 16);
    for (Web& w : st.webs)
    {
        if (w.tearT >= 0.f || w.burnT >= 0.f)
        {
            continue;
        }
        // (the sweep's segment against its bounding sphere first)
        const float t  = len > 1e-3f ? za::clamp(glm::dot(w.centre - mv.from, dir), 0.f, len) : 0.f;
        const float dc = glm::length(mv.from + dir * t - w.centre);
        if (dc > w.radius + mv.radius)
        {
            continue;
        }
        for (int s = 0; s <= steps; ++s)
        {
            const glm::vec3 p = mv.from + d * (static_cast<float>(s) / static_cast<float>(steps));
            const glm::vec3 q = nearestOnWeb(w, p);
            if (glm::length(q - p) <= mv.radius)
            {
                tear(w, q, dir, mv.radius);
                break;
            }
        }
    }
}

[[nodiscard]] bool bodyModel(const qmodel_t* m)
{
    return m && m->type == mod_alias;
}

// Everything that moved this frame through the webs: you (your body, your head, your hands), what you see moving
// (monsters, other players, shots, gibs); and the flames near them.
void tearsAndBurns(const glm::vec3& view)
{
    if (vr_amb_webs_tear.value != 0.f)
    {
        // You: your head, and your body's box as three spheres
        if (cl.viewentity > 0 && cl.viewentity < cl_max_edicts)
        {
            const entity_t& me = cl_entities[cl.viewentity];
            const glm::vec3 body{me.origin[0], me.origin[1], me.origin[2]};
            if (st.lastPlayer && glm::length(body - st.lastBody) < 200.f)
            {
                for (const float dz : {-12.f, 8.f, 26.f})
                {
                    sweep(Mover{st.lastBody + glm::vec3{0.f, 0.f, dz}, body + glm::vec3{0.f, 0.f, dz}, 14.f});
                }
                sweep(Mover{st.lastHead, view, 6.f});
            }
            st.lastBody   = body;
            st.lastHead   = view;
            st.lastPlayer = true;
        }
        // Your hands (VR, flat: as drawn)
        st.handsValid = st.handsValid && st.handsAt >= host_framecount - 1;
        if (st.handsValid && st.lastHandsValid)
        {
            for (int h = 0; h < 2; ++h)
            {
                if (glm::length(st.hands[h] - st.lastHands[h]) < 100.f)
                {
                    sweep(Mover{st.lastHands[h], st.hands[h], 4.f});
                }
            }
        }
        st.lastHands[0]   = st.hands[0];
        st.lastHands[1]   = st.hands[1];
        st.lastHandsValid = st.handsValid;


        // What you see moving
        const float far = za::clamp(vr_amb_webs_distance.value, 100.f, 8000.f);
        if (st.lastPos.size() < static_cast<za::SizeT>(cl_max_edicts))
        {
            st.lastPos.resize(static_cast<za::SizeT>(cl_max_edicts), glm::vec3{0.f});
            st.lastFrame.resize(static_cast<za::SizeT>(cl_max_edicts), -10);
        }
        for (int i = 0; i < cl_numvisedicts; ++i)
        {
            const entity_t* e = cl_visedicts[i];
            if (!e || !bodyModel(e->model) || e < cl_entities || e >= cl_entities + cl_max_edicts)
            {
                continue;
            }
            const int       num = static_cast<int>(e - cl_entities);
            const glm::vec3 p{e->origin[0], e->origin[1], e->origin[2]};
            const za::SizeT k     = static_cast<za::SizeT>(num);
            const bool      known = st.lastFrame[k] == host_framecount - 1;
            const glm::vec3 from  = st.lastPos[k];
            st.lastPos[k]         = p;
            st.lastFrame[k]       = host_framecount;
            if (num == cl.viewentity || !known || glm::length(p - from) < 0.25f || glm::length(p - from) > 300.f ||
                glm::length(p - view) > far)
            {
                continue;
            }
            const glm::vec3 mins{e->model->mins[0], e->model->mins[1], e->model->mins[2]};
            const glm::vec3 maxs{e->model->maxs[0], e->model->maxs[1], e->model->maxs[2]};
            const float     halfW = za::clamp(za::max(maxs.x - mins.x, maxs.y - mins.y) * 0.5f, 3.f, 32.f);
            const float     midZ  = (mins.z + maxs.z) * 0.5f;
            const float     halfH = za::max((maxs.z - mins.z) * 0.5f - halfW, 0.f);
            for (const float dz : {midZ - halfH, midZ + halfH})
            {
                sweep(Mover{from + glm::vec3{0.f, 0.f, dz}, p + glm::vec3{0.f, 0.f, dz}, halfW});
                if (halfH <= 0.f)
                {
                    break;
                }
            }
        }
    }
    // Flames (a burning body's, a torch's, a fireball): the webs within a third of the burn radius burnt
    if (cl.time >= st.nextFlames)
    {
        st.nextFlames = cl.time + 0.2;
        const float r = za::clamp(vr_amb_webs_burn.value, 0.f, 2000.f) / 3.f;
        for (int i = 0; i < cl_numvisedicts && r > 0.f; ++i)
        {
            const entity_t* e = cl_visedicts[i];
            if (!e || !e->model || !(hasWord(e->model->name, "flame") || hasWord(e->model->name, "lavaball")))
            {
                continue;
            }
            const glm::vec3 p{e->origin[0], e->origin[1], e->origin[2] + 8.f};
            for (Web& w : st.webs)
            {
                if (w.burnT < 0.f && glm::length(w.centre - p) < r + w.radius * 0.5f)
                {
                    burn(w, p);
                    if (cl.time - st.builtTime < 3.0)
                    {
                        w.gone = true; // (by a flame from the start, a torch's: never there, no glow)
                        --st.stats.burnt;
                    }
                }
            }
        }
    }
}

// ---- the vertices ---------------------------------------------------------------------------------------------------

void gatherLights()
{
    st.lightCount = 0;
    for (int i = 0; i < r_framedata.numlights && i < MAX_DLIGHTS && st.lightCount < WEB_LIGHTS; ++i)
    {
        const gpulight_t& l = r_lightbuffer.lights[i];
        if (l.shadow[3] != 0.f || l.gatelo[3] != 0.f || l.radius <= 0.f)
        {
            continue; // (a map light's shadow entry, a light through a portal, none)
        }
        const glm::vec3 axis{l.spot[0], l.spot[1], l.spot[2]};
        st.lights[st.lightCount++] = FrameLight{{l.pos[0], l.pos[1], l.pos[2]},
                                                l.radius,
                                                {l.color[0], l.color[1], l.color[2]},
                                                glm::dot(axis, axis) > 0.f ? glm::vec4{axis, l.spot[3]} : glm::vec4{0.f}};
    }
}

[[nodiscard]] glm::vec3 bakedLight(const Web& w)
{
    glm::vec3 c{0.f};
    for (int i = 0; i < 4 && w.styles[i] != 255; ++i)
    {
        c += w.light[i] * (w.styles[i] < MAX_LIGHTSTYLES ? r_lightbuffer.lightstyles[w.styles[i]] : 1.f);
    }
    return c;
}

// The dynamic lights at p (a spot's only in its cone), 1: Quake's full light.
[[nodiscard]] glm::vec3 dynamicLight(const glm::vec3& p, const int* near, const int nearCount)
{
    glm::vec3 c{0.f};
    for (int k = 0; k < nearCount; ++k)
    {
        const FrameLight& l  = st.lights[near[k]];
        const glm::vec3   to = p - l.pos;
        const float       d2 = glm::dot(to, to);
        if (d2 >= l.radius * l.radius)
        {
            continue;
        }
        const float dist = za::sqrt(d2);
        float       add  = l.radius - dist;
        if (l.spot.w != 0.f && dist > 1e-3f)
        {
            const float t = za::clamp(l.spot.w - glm::dot(glm::vec3{l.spot}, to) / dist, 0.f, 1.f);
            add *= 1.f - t * t * (3.f - 2.f * t);
        }
        c += za::max(add, 0.f) * l.color * (1.f / 128.f);
    }
    return c;
}

// The vertices of every web near enough and in view (with a margin: the other eye) for this frame.
void buildVertices(const glm::vec3& view)
{
    st.verts.clear();
    st.stats.drawn = 0;
    gatherLights();
    const float     far    = za::clamp(vr_amb_webs_distance.value, 100.f, 8000.f);
    const float     now    = static_cast<float>(cl.time);
    const int       lv     = level();
    const int       n      = lv == 1 ? 2 : lv == 2 ? 4 : 6; // (its grid: Low 2, Medium 4, High 6 across)
    const float     alpha0 = za::clamp(vr_amb_webs_alpha.value, 0.f, 1.f);
    const float     bright = za::clamp(vr_amb_webs_bright.value, 0.f, 4.f);
    const float     sway   = za::clamp(vr_amb_webs_sway.value, 0.f, 10.f);
    const float     flutT  = za::max(vr_amb_webs_flutter.value, 0.05f);
    const bool      show   = vr_amb_webs_show.value != 0.f;
    const glm::vec3 down{0.f, 0.f, -1.f};
    struct GridPoint
    {
        glm::vec3 pos;
        float     u, v;
        za::U8    rgba[4];
    };
    GridPoint grid[(6 + 1) * (6 + 1)];
    int       nearLights[WEB_LIGHTS];
    for (Web& w : st.webs)
    {
        const float dist = glm::length(w.centre - view);
        if (dist > far + w.radius || burntOut(w))
        {
            continue;
        }
        vec3_t mins{w.centre.x - w.radius - 16.f, w.centre.y - w.radius - 16.f, w.centre.z - w.radius - 16.f};
        vec3_t maxs{w.centre.x + w.radius + 16.f, w.centre.y + w.radius + 16.f, w.centre.z + w.radius + 16.f};
        if (dist > w.radius + 32.f && R_CullBox(mins, maxs))
        {
            continue;
        }
        ++st.stats.drawn;
        const float     fade      = 1.f - smooth(far * 0.8f, far, dist);
        const glm::vec3 baked     = bakedLight(w);
        int             nearCount = 0;
        for (int k = 0; k < st.lightCount; ++k)
        {
            if (glm::length(st.lights[k].pos - w.centre) < st.lights[k].radius + w.radius)
            {
                nearLights[nearCount++] = k;
            }
        }
        const bool  quad    = w.kind == Kind::Beam;
        const float tearAge = w.tearT >= 0.f ? now - w.tearT : -1.f;
        const float burnAge = w.burnT >= 0.f ? now - w.burnT : -1.f;
        const float swayAmp = sway * za::min(w.radius * 0.03f, 1.2f) * (dist < 900.f ? 1.f : 0.f);
        // Its grid's points: a triangle's barycentric rows (i + j <= n), a quad's n+1 x n+1
        int count = 0;
        for (int j = 0; j <= n; ++j)
        {
            for (int i = 0; i <= (quad ? n : n - j); ++i)
            {
                const float a = static_cast<float>(i) / static_cast<float>(n);
                const float b = static_cast<float>(j) / static_cast<float>(n);
                glm::vec3   p;
                glm::vec2   uv;
                float       inner; // 0 on its anchored edges, 1 at its middle
                if (quad)
                {
                    const glm::vec3 top = w.p[0] + (w.p[1] - w.p[0]) * a;
                    const glm::vec3 bot = w.p[3] + (w.p[2] - w.p[3]) * a;
                    p                   = top + (bot - top) * b;
                    uv    = glm::vec2{w.uv[0].x + (w.uv[1].x - w.uv[0].x) * a, w.uv[0].y + (w.uv[3].y - w.uv[0].y) * b};
                    inner = 4.f * a * (1.f - a) * za::sqrt(b);
                }
                else
                {
                    const float c = 1.f - a - b;
                    p             = w.p[0] * c + w.p[1] * a + w.p[2] * b;
                    uv            = w.uv[0] * c + w.uv[1] * a + w.uv[2] * b;
                    inner         = za::min(27.f * a * b * c, 1.f);
                }
                const glm::vec3 rest = p;
                // Sag, drift
                p += down * (inner * w.radius * 0.1f);
                p += w.n * (swayAmp * inner * za::sin(now * 0.9f + w.phase + (a - b) * 2.1f));
                float     alpha = alpha0 * fade;
                glm::vec3 glow{0.f};
                if (tearAge >= 0.f)
                {
                    const float d   = glm::length(rest - w.tearAt);
                    const float cut = smooth(w.tearR * 0.75f, w.tearR * 1.05f, d);
                    alpha *= 1.f + (cut - 1.f) * za::min(tearAge / TEAR_FADE, 1.f);
                    const float nearHole = 1.f - smooth(w.tearR, w.tearR * 2.2f, d);
                    const float env      = za::clamp(1.f - tearAge / flutT, 0.f, 1.f);
                    p += (w.n + w.tearDir * 0.5f) *
                         (nearHole * env * env * 2.5f * za::sin(tearAge * 13.f + d * 0.4f + w.phase));
                    p += down * (nearHole * za::min(tearAge * 3.f, 1.f) * w.tearR * 0.3f);
                }
                if (burnAge >= 0.f)
                {
                    const float local = burnAge - glm::length(rest - w.burnAt) / BURN_FRONT;
                    if (local > 0.f)
                    {
                        glow = glm::vec3{1.6f, 0.65f, 0.15f} * (1.f - smooth(0.f, BURN_GLOW, local)) * 1.5f;
                        alpha *= 1.f - smooth(BURN_GLOW * 0.5f, BURN_GLOW, local);
                        p += down * (za::min(local, BURN_GLOW) * 10.f * inner);
                    }
                }
                // (a floor under the light: dusty threads show a little against a dark corner, as the eye sees them)
                glm::vec3 light = glm::max(baked + dynamicLight(rest, nearLights, nearCount), glm::vec3{LIGHT_FLOOR}) * bright +
                                  glow;
                if (show)
                {
                    light = tearAge >= 0.f || burnAge >= 0.f ? glm::vec3{2.f, 0.2f, 0.2f} : glm::vec3{0.3f, 2.f, 0.3f};
                    alpha = za::max(alpha, 0.9f);
                }
                GridPoint& g = grid[count++];
                g.pos        = p;
                float cuv[2];
                cellUv(show ? CELL_SPECK : w.cell, show ? 0.5f : uv.x, show ? 0.5f : uv.y, cuv); // (shown: solid)
                g.u       = cuv[0];
                g.v       = cuv[1];
                g.rgba[0] = static_cast<za::U8>(za::clamp(light.x * 0.5f, 0.f, 1.f) * 255.f);
                g.rgba[1] = static_cast<za::U8>(za::clamp(light.y * 0.5f, 0.f, 1.f) * 255.f);
                g.rgba[2] = static_cast<za::U8>(za::clamp(light.z * 0.5f, 0.f, 1.f) * 255.f);
                g.rgba[3] = static_cast<za::U8>(za::clamp(alpha, 0.f, 1.f) * 255.f);
            }
        }
        const auto emit = [&](const int k)
        {
            const GridPoint& g = grid[k];
            st.verts.pushBack(Vertex{{g.pos.x, g.pos.y, g.pos.z}, {g.u, g.v}, {g.rgba[0], g.rgba[1], g.rgba[2], g.rgba[3]}});
        };
        if (quad)
        {
            for (int j = 0; j < n; ++j)
            {
                for (int i = 0; i < n; ++i)
                {
                    const int k = j * (n + 1) + i;
                    emit(k), emit(k + 1), emit(k + n + 1);
                    emit(k + 1), emit(k + n + 2), emit(k + n + 1);
                }
            }
        }
        else
        {
            // (row j starts at rowStart(j); it has n - j + 1 points)
            int rowStart = 0;
            for (int j = 0; j < n; ++j)
            {
                const int len  = n - j + 1;
                const int next = rowStart + len;
                for (int i = 0; i < len - 1; ++i)
                {
                    emit(rowStart + i), emit(rowStart + i + 1), emit(next + i);
                    if (i < len - 2)
                    {
                        emit(rowStart + i + 1), emit(next + i + 1), emit(next + i);
                    }
                }
                rowStart = next;
            }
        }
    }
    st.stats.verts = static_cast<za::U32>(st.verts.size());
}

// Once a host frame: built for the map, the tears and burns, this frame's vertices.
void frame()
{
    if (st.frame == host_framecount)
    {
        return;
    }
    st.frame        = host_framecount;
    const double t0 = Sys_DoubleTime();
    if (st.builtModel != cl.worldmodel || st.builtLevel != level() || st.builtKey != placementKey())
    {
        build(cl.worldmodel);
    }
    const glm::vec3 view{r_refdef.vieworg[0], r_refdef.vieworg[1], r_refdef.vieworg[2]};
    tearsAndBurns(view);
    buildVertices(view);
    st.stats.frameMs    = (Sys_DoubleTime() - t0) * 1000.0;
    st.stats.frameMsAvg = st.stats.frameMsAvg * 0.95 + st.stats.frameMs * 0.05;
}

// The webs freed (the atlas kept while the flies draw with it: drawTranslucent frees it once both are off).
void release()
{
    st.webs.clear();
    st.webs.shrinkToFit();
    st.verts.clear();
    st.verts.shrinkToFit();
    scratch.recs.clear();
    scratch.recs.shrinkToFit();
    scratch.cands.clear();
    scratch.cands.shrinkToFit();
    st.builtModel = nullptr;
    st.builtLevel = 0;
    st.stats      = Stats{};
}

[[nodiscard]] za::U32 bytes()
{
    return static_cast<za::U32>(st.webs.capacity() * sizeof(Web) + st.verts.capacity() * sizeof(Vertex)) +
           (st.atlas != 0 ? static_cast<za::U32>(ATLAS_W * ATLAS_H * 4 * 4 / 3) : 0u);
}

// ---- commands -----------------------------------------------------------------------------------------------------

void info_f()
{
    Con_Printf(
        "vr_amb_webs: level %d, %u webs (%u corners, %u door frames, %u beam gaps) of %u candidates, hash %016llx, "
        "built in %.2f ms\n",
        level(),
        static_cast<unsigned>(st.webs.size()),
        st.stats.placed[0],
        st.stats.placed[1],
        st.stats.placed[2],
        st.stats.candidates,
        static_cast<unsigned long long>(st.hash),
        st.stats.buildMs);
    Con_Printf("vr_amb_webs: %u drawn (%u vertices), %u torn, %u burnt, CPU %.3f ms a frame, %.2f MB\n",
               st.stats.drawn,
               st.stats.verts,
               st.stats.torn,
               st.stats.burnt,
               st.stats.frameMsAvg,
               static_cast<double>(bytes()) / (1024.0 * 1024.0));
}

// The web nearest `p` (with kind `k` unless -1), -1 if none.
[[nodiscard]] int nearestWeb(const glm::vec3& p, const int k, const bool whole)
{
    int   best = -1;
    float bd   = 1e30f;
    for (za::SizeT i = 0; i < st.webs.size(); ++i)
    {
        const Web& w = st.webs[i];
        if ((k >= 0 && static_cast<int>(w.kind) != k) || burntOut(w) || (whole && (w.tearT >= 0.f || w.burnT >= 0.f)))
        {
            continue;
        }
        const float d = glm::length(w.centre - p);
        if (d < bd)
        {
            bd   = d;
            best = static_cast<int>(i);
        }
    }
    return best;
}

// Where to stand to look at web i: in front of it (its normal's side, on the floor), and the angles.
void viewOf(const Web& w, glm::vec3& at, glm::vec3& angles)
{
    glm::vec3 n = w.n;
    n.z         = 0.f;
    n           = glm::length(n) > 0.1f ? glm::normalize(n) : glm::vec3{1.f, 0.f, 0.f};
    // (in the air in front of it, a little under it: noclip floats you there; the origin 22 under the eyes)
    // (as far as the room lets you, in sight of it: a trace from it)
    const glm::vec3 out   = glm::normalize(n * (w.radius + 36.f) - glm::vec3{0.f, 0.f, 12.f});
    const float     room  = reach(w.centre, out, w.radius + 38.f);
    glm::vec3       eye   = w.centre + out * za::max(room - 8.f, 4.f);
    at                    = eye - glm::vec3{0.f, 0.f, 22.f};
    const glm::vec3 d     = w.centre - (at + glm::vec3{0.f, 0.f, 22.f});
    const float     yaw   = za::atan2(d.y, d.x) * 57.29578f;
    const float     dist  = za::sqrt(d.x * d.x + d.y * d.y);
    const float     pitch = -za::atan2(d.z, dist) * 57.29578f;
    angles                = glm::vec3{pitch, yaw, 0.f};
}

void goto_f()
{
    const int k = Cmd_Argc() > 1 ? za::clamp(Q_atoi(Cmd_Argv(1)), -1, 2) : -1;
    frame();
    const glm::vec3 view{r_refdef.vieworg[0], r_refdef.vieworg[1], r_refdef.vieworg[2]};
    const int       i = nearestWeb(view + glm::vec3{0.f, 0.f, 0.f}, k, false);
    if (i < 0)
    {
        Con_Printf("vr_amb_webs_goto: no web on this map%s\n", k >= 0 ? " of that kind" : "");
        return;
    }
    glm::vec3 at, ang;
    viewOf(st.webs[static_cast<za::SizeT>(i)], at, ang);
    Cbuf_AddText(va("setpos %.0f %.0f %.0f %.0f %.0f 0\n", at.x, at.y, at.z, ang.x, ang.y));
    cl.viewangles[PITCH] = ang.x; // (the flat screen's view turned to it too)
    cl.viewangles[YAW]   = ang.y;
    Con_Printf("vr_amb_webs_goto: a %s web at (%.0f %.0f %.0f)\n",
               KIND_NAMES[static_cast<int>(st.webs[static_cast<za::SizeT>(i)].kind)],
               st.webs[static_cast<za::SizeT>(i)].centre.x,
               st.webs[static_cast<za::SizeT>(i)].centre.y,
               st.webs[static_cast<za::SizeT>(i)].centre.z);
}

void tearHere_f()
{
    const glm::vec3 view{r_refdef.vieworg[0], r_refdef.vieworg[1], r_refdef.vieworg[2]};
    const int       i = nearestWeb(view, -1, true);
    if (i >= 0)
    {
        Web& w = st.webs[static_cast<za::SizeT>(i)];
        tear(w, w.centre, w.n, 4.f);
    }
}

void burnHere_f()
{
    const glm::vec3 view{r_refdef.vieworg[0], r_refdef.vieworg[1], r_refdef.vieworg[2]};
    const int       i = nearestWeb(view, -1, false);
    if (i >= 0)
    {
        Web& w = st.webs[static_cast<za::SizeT>(i)];
        burn(w, w.p[0]);
    }
}

// ---- vr_amb_webs_test -----------------------------------------------------------------------------------------------

constexpr const char* TEST         = "vr_amb_webs_test";
constexpr int         TEST_SETTLE  = 6;    // frames after the map's signon before its checks
constexpr int         TEST_GIVE_UP = 3000; // frames a step may wait (a safety net: "timed out")

enum class Step
{
    Idle,
    Load,
    Placed,
    Look,
    Torn,
    Walk,
    Walked,
    Burnt,
    Reload,
    Again,
    Off,
};

struct Test
{
    Step           step{Step::Idle};
    za::String     map;
    int            frames{0};
    int            waited{0};
    testkit::Tally tally;
    za::U64        hash{0};
    za::SizeT      count{0};
    int            web{-1};
    int            burnWeb{-1};
    glm::vec3      walkFrom{0.f};
    glm::vec3      walkTo{0.f};
    int            walkStep{0};
    float          oldLevel{2.f};
};
// seat-shared: one test at a time, the local game's (it loads maps).
Test test;

void check(const bool ok, const char* what)
{
    test.tally.check(ok, TEST, what);
    if (ok)
    {
        Con_Printf("%s: ok %s\n", TEST, what);
    }
}

void testGo(const Step s)
{
    test.step   = s;
    test.frames = 0;
}

void testFinish()
{
    Cvar_SetValueQuick(&vr_amb_webs, test.oldLevel);
    testkit::verdict(TEST, test.tally.passed, test.tally.failed);
    test.step = Step::Idle;
}

[[nodiscard]] bool mapReady()
{
    return cls.state == ca_connected && cls.signon == SIGNONS && cl.worldmodel &&
           !q_strcasecmp(cl.worldmodel->name, va("maps/%s.bsp", test.map.cStr()));
}

void test_f()
{
    test          = Test{};
    test.map      = za::String{Cmd_Argc() > 1 ? Cmd_Argv(1) : "e1m2"};
    test.oldLevel = vr_amb_webs.value;
    Cvar_SetValueQuick(&vr_amb_webs, 2.f);
    Cbuf_AddText(va("map %s\n", test.map.cStr()));
    testGo(Step::Load);
}

} // namespace

void cellUv(const int cell, const float u, const float v, float out[2])
{
    out[0] = (static_cast<float>(cell * CELL_PX) + 0.5f + u * (CELL_PX - 1.f)) / ATLAS_W;
    out[1] = (0.5f + v * (CELL_PX - 1.f)) / ATLAS_H;
}

void testFrame()
{
    if (test.step == Step::Idle)
    {
        return;
    }
    ++test.frames;
    if (++test.waited > TEST_GIVE_UP)
    {
        check(false, "timed out");
        testFinish();
        return;
    }
    const glm::vec3 view{r_refdef.vieworg[0], r_refdef.vieworg[1], r_refdef.vieworg[2]};
    switch (test.step)
    {
        case Step::Load:
        case Step::Reload:
            if (!mapReady() || test.frames < TEST_SETTLE)
            {
                return;
            }
            frame();
            test.waited = 0;
            if (test.step == Step::Reload)
            {
                check(st.hash == test.hash && st.webs.size() == test.count,
                      "the same webs placed loading the map again (hash)");
                check(st.stats.torn == 0 && st.stats.burnt == 0, "a new load starts with every web whole");
                Cvar_SetValueQuick(&vr_amb_webs, 0.f);
                testGo(Step::Off);
                return;
            }
            Con_Printf("%s: %s: %u webs (%u corners, %u door frames, %u beam gaps) of %u candidates in %.2f ms\n",
                       TEST,
                       test.map.cStr(),
                       static_cast<unsigned>(st.webs.size()),
                       st.stats.placed[0],
                       st.stats.placed[1],
                       st.stats.placed[2],
                       st.stats.candidates,
                       st.stats.buildMs);
            check(!st.webs.empty(), "webs placed on the map");
            {
                int bad = 0;
                for (const Web& w : st.webs)
                {
                    const bool ok = emptyAt(w.centre) && w.radius > 4.f && w.radius < 120.f;
                    if (!ok && bad < 5)
                    {
                        Con_Printf("%s: a %s web at (%.0f %.0f %.0f), radius %.1f, %s\n",
                                   TEST,
                                   KIND_NAMES[static_cast<int>(w.kind)],
                                   w.centre.x,
                                   w.centre.y,
                                   w.centre.z,
                                   w.radius,
                                   emptyAt(w.centre) ? "in the open" : "in a wall");
                    }
                    bad += ok ? 0 : 1;
                }
                check(bad == 0, "every web in the open air, a sensible size");
            }
            test.hash  = st.hash;
            test.count = st.webs.size();
            test.web   = nearestWeb(view, -1, true);
            if (test.web >= 0)
            {
                glm::vec3 at, ang;
                viewOf(st.webs[static_cast<za::SizeT>(test.web)], at, ang);
                Cbuf_AddText(va("god; noclip; setpos %.0f %.0f %.0f %.0f %.0f 0\n", at.x, at.y, at.z, ang.x, ang.y));
            }
            testGo(Step::Look);
            return;
        case Step::Look:
            if (test.frames < 10)
            {
                return;
            }
            check(st.stats.drawn > 0 && st.stats.verts > 0, "webs drawn in front of you");
            if (test.web >= 0)
            {
                // A shot through it: the path a nail takes, swept as the moving entities are
                Web& w = st.webs[static_cast<za::SizeT>(test.web)];
                sweep(Mover{w.centre + w.n * 30.f, w.centre - w.n * 30.f, 2.f});
                check(w.tearT >= 0.f, "a shot through a web tears it");
                check(glm::length(w.tearAt - w.centre) < 2.f, "torn where it went through");
            }
            testGo(Step::Torn);
            return;
        case Step::Torn:
        {
            // (its flutter over, then hanging still: the pieces' place the same from one frame to the next)
            const int flutterFrames = static_cast<int>(za::max(vr_amb_webs_flutter.value, 0.f) * 72.f) + 20;
            if (test.frames < flutterFrames || test.web < 0)
            {
                if (test.web < 0)
                {
                    testGo(Step::Walk);
                }
                return;
            }
            const za::SizeT before = st.verts.size();
            check(before > 0, "a torn web still drawn (its pieces)");
            // The player walking (noclip) through another web: your body tears it
            const int wi = nearestWeb(view, -1, true);
            if (wi >= 0)
            {
                const Web& w  = st.webs[static_cast<za::SizeT>(wi)];
                test.web      = wi;
                test.walkFrom = w.centre + w.n * 40.f - glm::vec3{0.f, 0.f, 26.f};
                test.walkTo   = w.centre - w.n * 40.f - glm::vec3{0.f, 0.f, 26.f};
                test.walkStep = 0;
            }
            testGo(wi >= 0 ? Step::Walk : Step::Walked);
            return;
        }
        case Step::Walk:
        {
            // 16 steps of 5 units across it (a slow walk through it, a frame a step)
            const float     t = static_cast<float>(test.walkStep) / 16.f;
            const glm::vec3 p = test.walkFrom + (test.walkTo - test.walkFrom) * t;
            Cbuf_AddText(va("setpos %.1f %.1f %.1f\n", p.x, p.y, p.z));
            if (++test.walkStep > 18)
            {
                testGo(Step::Walked);
            }
            return;
        }
        case Step::Walked:
            if (test.frames < 3)
            {
                return;
            }
            check(test.web >= 0 && st.webs[static_cast<za::SizeT>(test.web)].tearT >= 0.f, "walking through a web tears it");
            // An explosion beside another: burnt, then gone
            test.burnWeb = nearestWeb(view, -1, true);
            if (test.burnWeb >= 0)
            {
                hit(st.webs[static_cast<za::SizeT>(test.burnWeb)].centre + glm::vec3{0.f, 0.f, -20.f}, 120.f, true);
                check(st.webs[static_cast<za::SizeT>(test.burnWeb)].burnT >= 0.f, "an explosion sets a web near it on fire");
            }
            testGo(Step::Burnt);
            return;
        case Step::Burnt:
            if (test.frames < 72 * 2)
            {
                return;
            }
            check(test.burnWeb >= 0 && burntOut(st.webs[static_cast<za::SizeT>(test.burnWeb)]),
                  "a burnt web is gone after its glow");
            Cbuf_AddText(va("map %s\n", test.map.cStr()));
            testGo(Step::Reload);
            return;
        case Step::Off:
            if (test.frames < 3)
            {
                return;
            }
            check(st.webs.empty() && st.verts.empty() && st.atlas == 0, "Cobwebs Off: nothing kept, nothing drawn");
            testFinish();
            return;
        default:
            return;
    }
}

void init()
{
    Cmd_AddCommand("vr_amb_webs_info", info_f);
    Cmd_AddCommand("vr_amb_webs_goto", goto_f);     // vr_amb_webs_goto [kind: 0 corner, 1 door frame, 2 beam gap]
    Cmd_AddCommand("vr_amb_webs_tear", tearHere_f); // the nearest whole web torn through its middle
    Cmd_AddCommand("vr_amb_webs_burn", burnHere_f); // the nearest web set on fire
    Cmd_AddCommand("vr_amb_webs_test", test_f);     // vr_amb_webs_test [map]
}

void prepare()
{
    if (level() != 0 && cl.worldmodel)
    {
        build(cl.worldmodel);
    }
}

void shutdown()
{
    release();
    if (st.atlas != 0)
    {
        GL_DeleteNativeTexture(st.atlas);
        st.atlas = 0;
    }
}

void hit(const glm::vec3& pos, const float radius, const bool burnIt)
{
    if (level() == 0 || st.webs.empty())
    {
        return;
    }
    const float r = burnIt ? za::clamp(vr_amb_webs_burn.value, 0.f, 2000.f) * (radius / 120.f) : radius;
    for (Web& w : st.webs)
    {
        if (glm::length(w.centre - pos) > r + w.radius)
        {
            continue;
        }
        if (burnIt)
        {
            burn(w, pos);
        }
        else if (vr_amb_webs_tear.value != 0.f)
        {
            const glm::vec3 q = nearestOnWeb(w, pos);
            if (glm::length(q - pos) <= r)
            {
                tear(w, q, w.n, r);
            }
        }
    }
}

void handsFrame(const bool valid, const glm::vec3& off, const glm::vec3& main)
{
    st.handsValid = valid;
    st.handsAt    = host_framecount;
    st.hands[0]   = off;
    st.hands[1]   = main;
}

bool handPositions(glm::vec3 out[2])
{
    out[0] = st.hands[0];
    out[1] = st.hands[1];
    return st.handsValid && st.handsAt >= host_framecount - 1;
}

void drawVertices(const Vertex* v, const int count)
{
    if (count <= 0 || !glprogs.ambwebs)
    {
        return;
    }
    ensureAtlas();
    GLuint  buf = 0;
    GLbyte* ofs = nullptr;
    GL_Upload(GL_ARRAY_BUFFER, v, static_cast<size_t>(count) * sizeof(Vertex), &buf, &ofs);
    GL_UseProgram(glprogs.ambwebs);
    GL_SetState(GLS_BLEND_ALPHA | GLS_NO_ZWRITE | GLS_CULL_NONE | GLS_ATTRIBS(3));
    GL_BindNative(GL_TEXTURE0, GL_TEXTURE_2D, st.atlas);
    GL_BindBuffer(GL_ARRAY_BUFFER, buf);
    GL_VertexAttribPointerFunc(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), ofs + offsetof(Vertex, pos));
    GL_VertexAttribPointerFunc(1, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), ofs + offsetof(Vertex, uv));
    GL_VertexAttribPointerFunc(2, 4, GL_UNSIGNED_BYTE, GL_TRUE, sizeof(Vertex), ofs + offsetof(Vertex, rgba));
    glDrawArrays(GL_TRIANGLES, 0, count);
}

void drawTranslucent()
{
    // Single-pass stereo: drawn in each eye's own view after the multiview pass (as the grass)
    if (!cl.worldmodel || VR_StereoSinglePhase() == 1)
    {
        return;
    }
    if (level() == 0)
    {
        if (st.builtModel || !st.webs.empty())
        {
            release(); // (Off: nothing kept)
        }
    }
    else
    {
        frame();
        if (!st.verts.empty())
        {
            QVR_GPU_PROFILE("vr cobwebs");
            drawVertices(st.verts.data(), static_cast<int>(st.verts.size()));
        }
    }
    ambflies::draw(); // (the flies: the same program and atlas)
    if (level() == 0 && ambflies::idle() && st.atlas != 0)
    {
        GL_DeleteNativeTexture(st.atlas);
        st.atlas = 0;
    }
}

const char* pageLine(const int line)
{
    switch (line)
    {
        case 0:
            return va("Webs on this map: %u (%u corners, %u door frames, %u beam gaps)",
                      static_cast<unsigned>(st.webs.size()),
                      st.stats.placed[0],
                      st.stats.placed[1],
                      st.stats.placed[2]);
        case 1:
            return va("Drawn: %u webs, %u vertices; CPU %.3f ms a frame; %.2f MB",
                      st.stats.drawn,
                      st.stats.verts,
                      st.stats.frameMsAvg,
                      static_cast<double>(bytes()) / (1024.0 * 1024.0));
        default:
            return va("Torn: %u; burnt: %u; placed in %.1f ms", st.stats.torn, st.stats.burnt, st.stats.buildMs);
    }
}

} // namespace qvr::ambwebs

extern "C" void VR_AmbWebsHit(const vec3_t pos, const float radius, const qboolean burn)
{
    qvr::ambwebs::hit(glm::vec3{pos[0], pos[1], pos[2]}, radius, burn != 0);
}
