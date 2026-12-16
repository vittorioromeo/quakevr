#include "vr_web_geometry.hpp"
#include "vr_vegetation_query.hpp"
#include "vr_grasssurf.hpp"
#include "vr_hash.hpp"
#include "q_types.h"
#include "common.h"
#include "gl_model.h"
#include "Zancle/Math/MinMax.hpp"
#include <glm/geometric.hpp>
namespace qvr::ambwebs
{
// Reconstruct only nearby candidates in the fuse's leaf, using the same seeds, geometry
// and light checks as a client. No atlas, global spacing pass, damage or visibility state.
bool serverContact(qmodel_t* world, const glm::vec3& at, const glm::vec3& source, float radius)
{
    vec3_t         pos{at.x, at.y, at.z};
    const mleaf_t* leaf = Mod_PointInLeaf(pos, world);
    if (!leaf || !leaf->firstmarksurface || !world->surfaces)
        return false;
    const auto nearFace = [&](int i)
    {
        const msurface_t* s  = &world->surfaces[leaf->firstmarksurface[i]];
        const texture_t*  tx = grass::surf::texture(world, s);
        if (!s->plane || s->numedges > 64 || !tx || (s->flags & (SURF_DRAWSKY | SURF_DRAWTURB | SURF_DRAWBACKGROUND)) ||
            tx->type == TEXTYPE_SKY || TEXTYPE_ISLIQUID(tx->type) || tx->type == TEXTYPE_CUTOUT)
            return static_cast<const msurface_t*>(nullptr);
        return s;
    };
    const auto vertex = [&](const msurface_t* s, int e)
    {
        const int edge = world->surfedges[s->firstedge + e];
        return world->vertexes[world->edges[edge > 0 ? edge : -edge].v[edge > 0 ? 0 : 1]].position;
    };
    // The medium preset, all three web kinds, regardless of the host's local quality.
    constexpr float size = 1.f, density = 0.5f, darkness = 0.55f;
    int             budget = 16;
    const int       limit  = za::min(leaf->nummarksurfaces, 128);
    for (int i = 0; i < limit; ++i)
    {
        const auto* ceiling = nearFace(i);
        if (!ceiling || grass::surf::outwardNormal(ceiling).z >= -0.7f)
            continue;
        for (int edge = 0; edge < ceiling->numedges; ++edge)
        {
            const float*    p = vertex(ceiling, edge);
            const glm::vec3 v{p[0], p[1], p[2]};
            if (v.z < at.z - 6.f || glm::distance(v, at) > 56.f * size + 6.f)
                continue;
            if (--budget < 0)
                return false;
            const za::U64 key = cornerKey(p);
            Face          faces[8];
            int           count = 0;
            for (int j = 0; j < limit && count < 8; ++j)
            {
                const auto* s = nearFace(j);
                if (!s)
                    continue;
                const glm::vec3 n    = grass::surf::outwardNormal(s);
                bool            seen = false;
                for (int k = 0; k < count; ++k)
                    seen |= glm::dot(faces[k].n, n) > 0.97f;
                for (int k = 0; !seen && k < s->numedges; ++k)
                {
                    if (cornerKey(vertex(s, k)) == key)
                    {
                        faces[count++] = {n, s};
                        break;
                    }
                }
            }
            const za::U32 seed = mapSeed(world) ^
                                 hashU32(static_cast<za::U32>(key) ^ hashU32(static_cast<za::U32>(key >> 32)));
            Placement     w;
            if (count < 2 || !webAt(world, v, faces, count, seed, size, w, {}) ||
                glm::distance(nearestOnWeb(w, at), at) > 6.f || glm::distance(nearestOnWeb(w, source), source) > radius)
                continue;
            float age = 0.f;
            for (int k = 0; k < count; ++k)
                age = za::max(age, textureAge(world, faces[k].surf, false));
            if (selected(w, seed, darkness * age, density))
                return true;
        }
    }
    return false;
}

} // namespace qvr::ambwebs
