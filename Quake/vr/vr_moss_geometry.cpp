#include "vr_moss_geometry.hpp"
#include "vr_grasssurf.hpp"
#include "vr_surface_material.hpp"
#include "vr_hash.hpp"
#include "q_types.h"
#include "common.h"
#include "gl_model.h"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Cos.hpp"
#include <glm/common.hpp>
#include <glm/geometric.hpp>
namespace qvr::ambmoss
{
[[nodiscard]] int contentsAt(const glm::vec3& p, const qmodel_t* world)
{
    vec3_t         v{p.x, p.y, p.z};
    const mleaf_t* leaf = Mod_PointInLeaf(v, const_cast<qmodel_t*>(world));
    return leaf ? leaf->contents : CONTENTS_SOLID;
}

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

// Up to three roots or eight strands per clump. Keep the samples together so rendering samples
// the face colour once and contact probes never need render data.
static bool growClump(const Growth& g, const glm::vec3& c, za::U32 h, void* context, Visit visit)
{
    const auto& f      = g.face;
    const auto& tk     = g.kind;
    const auto& sh     = g.shape;
    const auto* model  = g.world;
    auto        empty  = [&](glm::vec3 p) { return contentsAt(p, model) == CONTENTS_EMPTY; };
    const float roots  = za::clamp(tk.rootShare * za::clamp(sh.roots, 0.f, 10.f), 0.f, 1.f);
    const bool  isRoot = unit(h = hashU32(h + 1u)) < roots;
    const float lenMul = LEVEL_LENGTH[sh.level] * za::clamp(sh.length, 0.1f, 4.f) * tk.length;
    const int   count  = isRoot ? 1 + static_cast<int>(unit(h = hashU32(h + 2u)) * 2.99f)
                                : 3 + static_cast<int>(unit(h = hashU32(h + 3u)) * 5.99f);
    // (the clump's spread in the face's plane)
    const glm::vec3 u = glm::normalize(
        glm::cross(f.n, za::fabs(f.n.x) < 0.9f ? glm::vec3{1.f, 0.f, 0.f} : glm::vec3{0.f, 1.f, 0.f}));
    const glm::vec3 v = glm::cross(f.n, u);
    Clump           cluster;
    cluster.centre = c;
    cluster.isRoot = isRoot;
    cluster.count  = 0;
    for (int i = 0; i < count; ++i)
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
        cluster.strands[cluster.count++] = {root, len, h};
    }
    return cluster.count && visit(context, cluster);
}
// How many clumps face f grows across it (away from its lips).
[[nodiscard]] int acrossCount(const Face& f, const float d, const float sp, const float inner)
{
    return static_cast<int>(f.area * inner * d / (sp * sp * 4.f));
}

void grow(const Growth& g, ChunkKey key, const FacePart& part, const glm::vec3* probe, void* context, Visit visit)
{
    const auto& sh = g.shape;
    const auto& f  = g.face;
    const auto& tk = g.kind;
    const float x0 = static_cast<float>(key.cx) * CHUNK, y0 = static_cast<float>(key.cy) * CHUNK;
    const float density = LEVEL_DENSITY[sh.level] * za::clamp(sh.density, 0.f, 6.f);
    const float band    = za::clamp(sh.edge, 0.f, 256.f);
    auto        inChunk = [&](const glm::vec3& p)
    {
        if (probe)
            return glm::distance(glm::vec2{p}, glm::vec2{*probe}) < 11.f;
        return p.x >= x0 && p.x < x0 + CHUNK && p.y >= y0 && p.y < y0 + CHUNK;
    };
    const float     d      = density * tk.density;
    const float     sp     = za::clamp(sh.spacing, 2.f, 256.f) / za::max(d, 0.05f);
    const za::SizeT n      = f.poly.size();
    int             budget = 512;
    for (za::SizeT e = part.eFrom; e < za::min(n, part.eTo); ++e)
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
        for (int k = 0; k < steps; ++k)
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
            if (growClump(g, root, h, context, visit))
                return;
        }
    }
    // A few across the face, away from its lips
    const float inner  = za::clamp(sh.inner, 0.f, 2.f);
    const int   across = acrossCount(f, d, sp, inner);
    for (int j = part.jFrom; j < za::min(across, part.jTo); ++j)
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
            if (growClump(g, root, hashU32(h + 3u), context, visit))
                return;
        }
    }
}

} // namespace qvr::ambmoss
