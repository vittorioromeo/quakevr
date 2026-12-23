// vr_surfheight.cpp -- see vr_surfheight.hpp.

#include "vr_surfheight.hpp"

#include "q_types.h"
#include "common.h"
#include "render.h"
#include "client.h"
#include "gl_model.h"
#include "glquake.h"
#include "vr_asset_cache.hpp"
#include "cvars/vr_cvars_gore.hpp"
#include "vr_grasssurf.hpp"

#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/Floor.hpp"
#include "Zancle/Math/MinMax.hpp"

#include <glm/geometric.hpp>
#include <glm/vec3.hpp>

namespace qvr::surfheight
{
namespace
{

constexpr int GRID = 64; // a side of a texture's heights in small (a power of two)

struct Kept
{
    bool          valid{false};
    float         mean = 1.f;
    unsigned char heights[GRID * GRID];
};
struct Heights
{
    za::Vector<Kept> maps;
    za::Vector<int>  slots; // grid index plus one, zero if absent, negative if the source is gone
    auto             members()
    {
        return mem::list(maps, slots);
    }
};
mem::AssetCache<Heights> kept{"texture heights"};

constexpr float onPlane = 0.6f; // units off a face's plane a point may be

// Whether `p`, on the face's plane, lies within its polygon (convex; its corners either way round).
[[nodiscard]] bool within(const za::Vector<glm::vec3>& poly, const glm::vec3& n, const glm::vec3& p)
{
    bool left = false, right = false;
    for (za::SizeT i = 0; i < poly.size(); i++)
    {
        const glm::vec3& a    = poly[i];
        const glm::vec3  edge = poly[(i + 1) % poly.size()] - a;
        const float      side = glm::dot(glm::cross(edge, p - a), n);
        const float      slop = 0.1f * glm::length(edge);
        left                  = left || side > slop;
        right                 = right || side < -slop;
    }
    return poly.size() >= 3 && !(left && right);
}

[[nodiscard]] const msurface_t* find(const qmodel_t* world, const mnode_t* node, const glm::vec3& p, const glm::vec3& normal)
{
    while (node && node->contents >= 0)
    {
        const mplane_t& pl = *node->plane;
        const glm::vec3 n{pl.normal[0], pl.normal[1], pl.normal[2]};
        const float     d = glm::dot(n, p) - pl.dist;
        if (za::fabs(d) < onPlane)
        {
            if (za::fabs(glm::dot(n, normal)) > 0.98f)
            {
                za::Vector<glm::vec3> poly;
                for (unsigned i = 0; i < node->numsurfaces; i++)
                {
                    const msurface_t& s = world->surfaces[node->firstsurface + i];
                    if ((s.flags & SURF_DRAWTILED) || glm::dot(grass::surf::outwardNormal(&s), normal) < 0.98f)
                    {
                        continue;
                    }
                    bool inside = true;
                    for (int a = 0; a < 3; a++)
                    {
                        inside = inside && p[a] >= s.mins[a] - 1.f && p[a] <= s.maxs[a] + 1.f;
                    }
                    if (!inside)
                    {
                        continue;
                    }
                    poly.clear();
                    grass::surf::polygon(world, &s, poly);
                    if (within(poly, normal, p))
                    {
                        return &s;
                    }
                }
            }
            if (const msurface_t* s = find(world, node->children[0], p, normal))
            {
                return s;
            }
            node = node->children[1];
            continue;
        }
        node = node->children[d < 0.f ? 1 : 0];
    }
    return nullptr;
}

} // namespace

bool faceAt(const qmodel_s* world, const glm::vec3& p, const glm::vec3& normal, Face& out)
{
    const msurface_t* s = world && world->nodes ? find(world, world->nodes, p, normal) : nullptr;
    const texture_t*  t = s ? grass::surf::texture(world, s) : nullptr;
    if (!t || t->width == 0 || t->height == 0)
    {
        return false;
    }
    gltexture_t* maps[4]{};
    R_BModelCallTextures(const_cast<texture_t*>(t), maps); // (the normal map drawn: its own, or an external pack's)
    // (No water levels: no heights now, whatever its slot had before.)
    if (!maps[2] || TexMgr_PuddleLevels(maps[2])[1] <= 0.f)
        return false;
    const auto slot = static_cast<za::SizeT>(TexMgr_HeightSlot(maps[2]));
    if (slot >= kept.slots.size())
        kept.slots.resize(slot + 1);
    int& index = kept.slots[slot];
    if (index < 0)
        return false;
    if (!index || !kept.maps[static_cast<za::SizeT>(index - 1)].valid)
    {
        // Enabled after upload. Recreate only the first time a flow reaches this surface.
        TexMgr_ReadHeights(maps[2]);
        if (!index || !kept.maps[static_cast<za::SizeT>(index - 1)].valid)
        {
            index = -1;
            return false;
        }
    }
    const Kept& grid = kept.maps[static_cast<za::SizeT>(index - 1)];
    out.heights      = grid.heights;
    out.mean         = grid.mean;
    for (int k = 0; k < 4; k++)
    {
        out.s[k] = s->texinfo->vecs[0][k] * (static_cast<float>(GRID) / static_cast<float>(t->width));
        out.t[k] = s->texinfo->vecs[1][k] * (static_cast<float>(GRID) / static_cast<float>(t->height));
    }
    return true;
}

float heightAt(const Face& face, const glm::vec3& p)
{
    const auto cell = [&](const float (&v)[4])
    { return static_cast<int>(za::floor(p.x * v[0] + p.y * v[1] + p.z * v[2] + v[3])) & (GRID - 1); };
    return static_cast<float>(face.heights[cell(face.t) * GRID + cell(face.s)]) / 255.f;
}

} // namespace qvr::surfheight

extern "C" void VR_KeepHeights(const gltexture_t* nm, const byte* data)
{
    using namespace qvr::surfheight;
    const auto slot = static_cast<za::SizeT>(TexMgr_HeightSlot(nm));
    // Uploads replace a slot's contents, including after texture reuse.
    if (!qvr::vr_gore_flow.value || qvr::vr_gore_relief.value <= 0.f || TexMgr_PuddleLevels(nm)[1] <= 0.f)
    {
        if (slot < kept.slots.size())
        {
            int& index = kept.slots[slot];
            if (index > 0)
                kept.maps[static_cast<za::SizeT>(index - 1)].valid = false;
            else
                index = 0;
        }
        return;
    }
    if (slot >= kept.slots.size())
        kept.slots.resize(slot + 1);
    int& index = kept.slots[slot];
    if (index <= 0)
    {
        kept.maps.pushBack(Kept{});
        index = static_cast<int>(kept.maps.size());
    }
    Kept* to    = &kept.maps[static_cast<za::SizeT>(index - 1)];
    to->valid   = true;
    const int w = static_cast<int>(nm->width), h = static_cast<int>(nm->height);
    float     total = 0.f;
    for (int y = 0; y < GRID; y++)
    {
        const int y0 = y * h / GRID, y1 = za::max(y0 + 1, (y + 1) * h / GRID), ys = za::max(1, (y1 - y0) / 4);
        for (int x = 0; x < GRID; x++)
        {
            const int x0 = x * w / GRID, x1 = za::max(x0 + 1, (x + 1) * w / GRID), xs = za::max(1, (x1 - x0) / 4);
            int       sum = 0, n = 0;
            for (int j = y0; j < y1; j += ys)
            {
                for (int i = x0; i < x1; i += xs, n++)
                {
                    sum += data[(static_cast<za::SizeT>(j) * w + i) * 4 + 3];
                }
            }
            to->heights[y * GRID + x] = static_cast<unsigned char>(sum / n);
            total += static_cast<float>(sum) / static_cast<float>(n);
        }
    }
    to->mean = total / (255.f * GRID * GRID);
}
