// Surface queries and pitch variation shared by simulated impacts and local playback.
#include "q_types.h"
#include "common.h"
#include "mathlib.h"
#include "bspfile.h"
#include "edict.h"
#include "gl_model.h"
#include "vr_physsound.hpp"
#include "vr_debris.hpp"
#include "vr_blastkinds.hpp"
#include "vr_random.hpp"
#include "cvars/vr_cvars_snd.hpp"
#include "Zancle/Math/Clamp.hpp"
#include <glm/geometric.hpp>
namespace qvr::physsound
{
namespace
{
// The first surface of brush model `m` the segment from `start` to `end` (the model's space) crosses where its
// texture's extents hold the crossing (RecursiveLightPoint's walk, gl_rlight.c, without the lightmaps).
const msurface_t* surfaceAlong(const qmodel_t* m, const mnode_t* node, const glm::vec3& start, const glm::vec3& end, int depth)
{
    while (node && node->contents >= 0 && depth < 256)
    {
        const mplane_t* p = node->plane;
        const glm::vec3 n{p->normal[0], p->normal[1], p->normal[2]};
        const float     front = glm::dot(start, n) - p->dist;
        const float     back  = glm::dot(end, n) - p->dist;
        if ((back < 0.f) == (front < 0.f))
        {
            node = node->children[front < 0.f];
            continue;
        }
        const glm::vec3 mid = start + (end - start) * (front / (front - back));
        if (const msurface_t* s = surfaceAlong(m, node->children[front < 0.f], start, mid, depth + 1))
        {
            return s;
        }
        const msurface_t* surf = m->surfaces + node->firstsurface;
        for (unsigned int i = 0; i < node->numsurfaces; i++, surf++)
        {
            if (!surf->texinfo || surf->texinfo->texnum < 0 || surf->texinfo->texnum >= m->numtextures ||
                !m->textures[surf->texinfo->texnum])
            {
                continue;
            }
            const float* v0 = surf->texinfo->vecs[0];
            const float* v1 = surf->texinfo->vecs[1];
            const int ds = static_cast<int>(mid.x * v0[0] + mid.y * v0[1] + mid.z * v0[2] + v0[3]) - surf->texturemins[0];
            const int dt = static_cast<int>(mid.x * v1[0] + mid.y * v1[1] + mid.z * v1[2] + v1[3]) - surf->texturemins[1];
            if (ds >= 0 && dt >= 0 && ds <= surf->extents[0] && dt <= surf->extents[1])
            {
                return surf;
            }
        }
        node = node->children[front >= 0.f];
        return surfaceAlong(m, node, mid, end, depth + 1);
    }
    return nullptr;
}

} // namespace
const msurface_t* surfaceOnSegment(const qmodel_t* m, const glm::vec3& start, const glm::vec3& end)
{
    if (!m || m->type != mod_brush || !m->nodes || !m->surfaces)
    {
        return nullptr;
    }
    return surfaceAlong(m, m->nodes + m->hulls[0].firstclipnode, start, end, 0);
}

Material materialOfTexture(const char* texture)
{
    switch (blastcarve::materialOf(texture))
    {
        case blastcarve::Material::Wood:
            return Material::Wood;
        case blastcarve::Material::Metal:
        case blastcarve::Material::Glass:
            return Material::Metal;
        case blastcarve::Material::Brick:
            return Material::Brick;
        case blastcarve::Material::Dirt:
            return Material::Dirt;
        case blastcarve::Material::Stone:
        case blastcarve::Material::Rock:
            return Material::Stone;
        case blastcarve::Material::Unknown:
        case blastcarve::Material::Count:
            break;
    }
    switch (debris::materialOf(texture))
    {
        case debris::Material::Wood:
            return Material::Wood;
        case debris::Material::Metal:
            return Material::Metal;
        case debris::Material::Brick:
            return Material::Brick;
        case debris::Material::Natural:
            return Material::Dirt;
        default:
            return Material::Stone;
    }
}

bool isWallKick(const char* name)
{
    constexpr char prefix[] = "vr/wallkick"; // (vr_physsound.cpp wallKickSet)
    return name && !q_strncasecmp(name, prefix, sizeof prefix - 1);
}

// A random playback rate within vr_snd_pitch_jitter percent of 1 (the impacts: one recording less alike each time).
float jitterPitch(za::U32& pickState)
{
    const float pct = za::clamp(vr_snd_pitch_jitter.value, 0.f, 25.f);
    return 1.f + (vrand::xorshift01(pickState) * 2.f - 1.f) * pct * 0.01f;
}
} // namespace qvr::physsound
