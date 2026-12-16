#include "vr_web_geometry.hpp"
#include "vr_grasssurf.hpp"
#include "vr_hash.hpp"
#include "q_types.h"
#include "common.h"
#include "world.h"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/Floor.hpp"
#include "Zancle/Math/MinMax.hpp"
#include <glm/geometric.hpp>
#include <glm/common.hpp>
namespace qvr::ambwebs
{
[[nodiscard]] float hash01(const za::U32 x)
{
    return static_cast<float>(hashU32(x) >> 8) * (1.f / 16777216.f);
}

// ---- the world: traces, leaves, textures, lightmaps ----------------------------------------------------------------

// A trace in the world's hull 0 from `from` along `dir` for `len`: true if it hit within it (not starting in a wall).
static bool hitWithin(qmodel_t*        map,
                      const glm::vec3& from,
                      const glm::vec3& dir,
                      const float      len,
                      float*           dist   = nullptr,
                      glm::vec3*       normal = nullptr)
{
    vec3_t  start{from.x, from.y, from.z};
    vec3_t  end{from.x + dir.x * len, from.y + dir.y * len, from.z + dir.z * len};
    trace_t tr{};
    tr.fraction = 1.f;
    tr.allsolid = true;
    VectorCopy(end, tr.endpos);
    SV_RecursiveHullCheck(map->hulls, 0, 0.f, 1.f, start, end, &tr);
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
[[nodiscard]] float reach(qmodel_t* map, const glm::vec3& from, const glm::vec3& dir, const float len)
{
    float d = len;
    return hitWithin(map, from, dir, len, &d) ? d : len;
}

[[nodiscard]] bool emptyAt(qmodel_t* map, const glm::vec3& p)
{
    vec3_t         v{p.x, p.y, p.z};
    const mleaf_t* leaf = Mod_PointInLeaf(v, map);
    return leaf && leaf->contents == CONTENTS_EMPTY;
}

// How readily a texture takes webs: 1 clean metal or tech, 1.5 anything else, 2 old stone, wood, brick, or a dark one.
[[nodiscard]] float textureAge(const qmodel_t* m, const msurface_t* s, bool dark)
{
    const texture_t* tx = grass::surf::texture(m, s);
    if (!tx)
    {
        return 1.5f;
    }
    const char* name = tx->name;
    if (dark)
    {
        return 2.f;
    }
    for (const char* w :
         {"wood", "wiz",   "stone", "brick", "bric",  "rock", "cop",  "city", "church", "ground", "dirt",
          "cave", "swamp", "mud",   "grave", "skull", "rune", "dung", "wall", "crate",  "rust",   "old"})
    {
        if (q_strcasestr(name, w))
        {
            return 2.f;
        }
    }
    for (const char* w : {"tech", "comp", "metal", "met", "plat", "slip", "light", "base", "door", "button"})
    {
        if (q_strcasestr(name, w))
        {
            return 1.f;
        }
    }
    return 1.5f;
}

// The baked light of a surface's lightmap at `pos`, each of its styles at level 1 (1: Quake's full light).
static void sampleLightmap(const msurface_t* s, const glm::vec3& pos, glm::vec3 out[4], za::U8 styles[4])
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

[[nodiscard]] static glm::vec3 horizontal(const glm::vec3& v)
{
    const glm::vec3 h{v.x, v.y, 0.f};
    const float     l = glm::length(h);
    return l > 1e-4f ? h / l : glm::vec3{0.f};
}

// The line where a wall (normal `wall`) meets a ceiling (normal `ceiling`), the way of `along` (cutburn: a web's top
// edge laid along it stays on both, the ceiling sloped or not); `along` itself if they are near parallel.
[[nodiscard]] static glm::vec3 crease(const glm::vec3& wall, const glm::vec3& ceiling, const glm::vec3& along)
{
    const glm::vec3 e = glm::cross(wall, ceiling);
    const float     l = glm::length(e);
    if (l < 0.2f)
    {
        return along;
    }
    return glm::dot(e, along) < 0.f ? -e / l : e / l;
}

static bool finishWeb(qmodel_t* map, Placement& w, const msurface_t* ceiling, const glm::vec3& at, const za::U32 seed)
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
    // (cutburn: its normal its own plane's, facing the way its kind's was: a corner's ends along sloped creases, or
    // reaching unequally along its walls, make a plane tilted off the corner's mean normal; the cuts, the shots' lines
    // and the pushes go through this plane)
    const glm::vec3 tn = glm::cross(w.p[1] - w.p[0], w.p[2] - w.p[0]);
    if (glm::length(tn) > 1e-3f)
    {
        w.n = glm::dot(tn, w.n) < 0.f ? -glm::normalize(tn) : glm::normalize(tn);
    }
    sampleLightmap(ceiling, at, w.light, w.styles);
    w.phase = hash01(seed ^ 0x51ed27u) * 6.2831853f;
    // (all of it in the open air: its middle, and each corner a little in from where it is anchored)
    bool open = emptyAt(map, w.centre);
    for (int i = 0; i < corners && open; ++i)
    {
        open = emptyAt(map, w.p[i] + (w.centre - w.p[i]) * 0.15f);
    }
    // (cutburn: and hung from its surfaces at every end: its top ends under the ceiling, each end on a surface; a web
    // that would hang loose is not placed: the next kind or corner is tried)
    float top = 0.f, any = 0.f;
    if (open)
    {
        anchorGaps(map, w, top, any);
    }
    return open && top <= LOOSE_GAP && any <= LOOSE_GAP;
}

// How well web `w` hangs from what it is strung between (cutburn, his notes 2026-12-05 16:17: "attached to the left
// side of the wall, but it's not attached to the ceiling, which is sloped"): its top ends' (a corner's two, a door
// frame's two on the lintel, a gap's two) gap to the ceiling straight over them (`top`, the most), and each anchor's
// gap to the nearest surface (`any`, the most; a corner's bottom end on the walls' edge). 16: none within 16 units.
void anchorGaps(qmodel_t* map, const Placement& w, float& top, float& any)
{
    const int corners = w.kind == Kind::Beam ? 4 : 3;
    top               = 0.f;
    any               = 0.f;
    for (int i = 0; i < corners; ++i)
    {
        const glm::vec3 p = w.p[i];
        if (i < 2)
        {
            top = za::max(top, reach(map, p, glm::vec3{0.f, 0.f, 1.f}, 16.f));
        }
        float nearest = 16.f;
        for (int dx = -1; dx <= 1; ++dx)
        {
            for (int dy = -1; dy <= 1; ++dy)
            {
                for (int dz = -1; dz <= 1; ++dz)
                {
                    const int axes = (dx != 0 ? 1 : 0) + (dy != 0 ? 1 : 0) + (dz != 0 ? 1 : 0);
                    if (axes == 1 || axes == 3) // (the 6 axes and 8 diagonals: no surface farther than 1.7x off)
                    {
                        const glm::vec3 d = glm::normalize(
                            glm::vec3{static_cast<float>(dx), static_cast<float>(dy), static_cast<float>(dz)});
                        nearest = za::min(nearest, reach(map, p, d, 16.f));
                    }
                }
            }
        }
        any = za::max(any, nearest);
    }
}

// The corner at `v` with the faces meeting there: a web of each kind it can take (the first that fits), or none.
bool webAt(qmodel_t*        map,
           const glm::vec3& v,
           const Face*      faces,
           const int        count,
           const za::U32    seed,
           const float      size,
           Placement&       out,
           Enabled          enabled)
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
    if (enabled.corners)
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
                if (!emptyAt(map, p) || !hitWithin(map, p, -na, 7.f) || !hitWithin(map, p, -nb, 7.f) ||
                    !hitWithin(map, p, -nc, 7.f))
                {
                    continue;
                }
                // Along wall a's crease with the ceiling, out of the corner (cutburn: a sloped ceiling's rise or fall
                // followed, so the web's top ends stay on both the wall and the ceiling; level along a flat one)
                const glm::vec3 da = crease(na, nc, horizontal(nb - na * glm::dot(na, nb)));
                const glm::vec3 db = crease(nb, nc, horizontal(na - nb * glm::dot(na, nb)));
                const float     r  = (26.f + 30.f * u1) * size;
                const float     ra = za::min(r * (0.8f + 0.4f * u2), reach(map, p, da, r * 1.2f + 4.f) * 0.85f);
                const float     rb = za::min(r * (0.8f + 0.4f * u3), reach(map, p, db, r * 1.2f + 4.f) * 0.85f);
                float           rd = za::min(r * (0.5f + 0.4f * u2 * u3), reach(map, p, -up, r + 4.f) * 0.8f);
                // (cutburn: its bottom end no lower than both walls go on down the corner's edge: a corner over an
                // opening or a beam's end leaves none to hang from)
                for (float k = 4.f; k <= rd + 3.f; k += 4.f)
                {
                    const glm::vec3 q = p - up * k;
                    if (!hitWithin(map, q, -na, 6.f) || !hitWithin(map, q, -nb, 6.f))
                    {
                        rd = za::min(rd, k - 4.f);
                        break;
                    }
                }
                if (ra < 8.f || rb < 8.f || rd < 6.f)
                {
                    continue;
                }
                // (the walls and the ceiling still there at its far corners)
                const glm::vec3 pa = p + da * (ra - 3.f);
                const glm::vec3 pb = p + db * (rb - 3.f);
                if (!hitWithin(map, pa, -na, 7.f) || !hitWithin(map, pa, -nc, 7.f) || !hitWithin(map, pb, -nb, 7.f) ||
                    !hitWithin(map, pb, -nc, 7.f))
                {
                    continue;
                }
                const glm::vec3 c = v + (na + nb + nc) * 0.4f;
                out.kind          = Kind::Corner;
                out.p[0]          = c + da * ra;
                out.p[1]          = c + db * rb;
                out.p[2]          = c - up * rd;
                out.n             = glm::normalize(na + nb + nc);
                if (finishWeb(map, out, ceiling->surf, v, seed))
                {
                    return true;
                }
            }
        }
    }

    // A door frame's top corner: a ceiling (the lintel), a jamb, and the wall's face turning away (convex)
    if (enabled.doors)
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
                if (!emptyAt(map, p) || !hitWithin(map, p, -nj, 6.f) || !hitWithin(map, p, -nc, 6.f) ||
                    hitWithin(map, p, nf, 12.f) || hitWithin(map, v + nf * 3.f + nj * 3.f + nc * 3.f, -nf, 8.f))
                {
                    continue;
                }
                const float width  = reach(map, p, nj, 160.f);
                const float height = reach(map, p, -up, 200.f);
                const float r      = za::min((12.f + 16.f * u1) * size, za::min(width * 0.35f, height * 0.3f));
                if (r < 6.f)
                {
                    continue;
                }
                const glm::vec3 c = v - nf * 2.f + nj * 0.4f + nc * 0.4f;
                out.kind          = Kind::Door;
                out.p[0]          = c;
                out.p[1]          = c + crease(nf, nc, nj) * r; // (along the lintel, sloped or not: cutburn)
                out.p[2]          = c - up * r * (0.8f + 0.3f * u2);
                out.n             = nf;
                if (finishWeb(map, out, ceiling->surf, v, seed))
                {
                    return true;
                }
            }
        }
    }

    // Between close beams (or a narrow gap under a ceiling): a wall here, another facing it 12..64 units across
    if (enabled.beams)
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
            if (!emptyAt(map, p) || !hitWithin(map, p, na, 64.f, &g, &hn) || g < 10.f || glm::dot(hn, na) > -0.9f)
            {
                continue;
            }
            // How deep the gap goes, both walls still there
            float depth = 0.f;
            for (const float k : {6.f, 10.f, 14.f, 18.f, 24.f})
            {
                const glm::vec3 q = v + na * 2.f + nc * k;
                if (!emptyAt(map, q) || !hitWithin(map, q, -na, 4.f) || !hitWithin(map, q + na * (g - 2.f), na, 6.f))
                {
                    break;
                }
                depth = k;
            }
            if (depth < 6.f || !hitWithin(map, v + na * (g * 0.5f + 2.f) + nc * 2.f, -nc, 6.f))
            {
                continue;
            }
            const float     h = za::min(depth * (0.7f + 0.3f * u2), (6.f + 14.f * u1) * size);
            const glm::vec3 c = v + nc * 0.4f + na * 0.4f;
            out.kind          = Kind::Beam;
            out.p[0]          = c;
            // (across the gap along the ceiling, sloped or not: cutburn; level under a flat one)
            const glm::vec3 acrossRaw = na - nc * glm::dot(na, nc);
            const glm::vec3 across    = glm::length(acrossRaw) > 0.3f ? glm::normalize(acrossRaw) : na;
            out.p[1]                  = c + across * ((g + 1.2f) / za::max(glm::dot(across, na), 0.5f));
            out.p[2]                  = out.p[1] - up * h;
            out.p[3]                  = c - up * h;
            out.n                     = horizontal(glm::vec3{-na.y, na.x, 0.f});
            if (finishWeb(map, out, ceiling->surf, v, seed))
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

// The point of triangle abc nearest p (Ericson, Real-Time Collision Detection 5.1.5).
[[nodiscard]] static glm::vec3 nearestOnTriangle(const glm::vec3& p, const glm::vec3& a, const glm::vec3& b, const glm::vec3& c)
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

[[nodiscard]] glm::vec3 nearestOnWeb(const Placement& w, const glm::vec3& p)
{
    glm::vec3 q = nearestOnTriangle(p, w.p[0], w.p[1], w.p[2]);
    if (w.kind == Kind::Beam)
    {
        const glm::vec3 q2 = nearestOnTriangle(p, w.p[0], w.p[2], w.p[3]);
        q                  = glm::length(q2 - p) < glm::length(q - p) ? q2 : q;
    }
    return q;
}


bool selected(const Placement& w, za::U32 seed, float limit, float density)
{
    constexpr float chance[]{0.6f, 0.13f, 0.35f};
    const glm::vec3 l   = w.light[0] + w.light[1] + w.light[2] + w.light[3];
    const float     lit = za::max(l.x, za::max(l.y, l.z));
    return lit <= limit &&
           hash01(seed ^ 0xc0b3eb5u) < chance[static_cast<int>(w.kind)] * density *
                                           za::clamp(1.3f - 0.6f * lit / za::max(limit, 1e-3f), 0.5f, 1.3f);
}
} // namespace qvr::ambwebs
