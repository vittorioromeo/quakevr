// vr_brushbake.cpp -- the runtime brushes' full bake (vr_brushbake.hpp): the brushes appended to a .bsp as submodels
// for ericw-tools' light, and their light read back from the relit world.

#include "vr_brushbake.hpp"
#include "q_types.h"
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/mat3x3.hpp>
#include <glm/geometric.hpp>
#include <glm/matrix.hpp>
#include "common.h"
#include "vr_brush_view.hpp"
#include "vr_mem.hpp"
#include "gl_model.h"
#include "Zancle/Base/SizeT.hpp"
#include "vr_brushes.hpp"
#include "vr_brushlight.hpp"

#include "Zancle/Base/Strstr.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/MinMax.hpp"

#include <stdio.h>

namespace qvr::brushbake
{
namespace
{
// The world's light.exe light for its brushes: the "// qvr_brushbake" lines of its entity lump. The main thread's,
// read again for another world.
struct BakedEntry
{
    unsigned long long hash{0};
    int                model{0};
    int                faces{0};
};
struct Baked
{
    const qmodel_t*        world{nullptr};
    const char*            entities{nullptr};
    za::Vector<BakedEntry> list;
    auto                   members()
    {
        return mem::list(world, entities, list);
    }
};
// The hunk may reuse both addresses on the next map.
mem::Cache<Baked> baked{"baked brush lookup", mem::MapChange};

const Baked& bakedOfWorld()
{
    Baked&          b = baked;
    const qmodel_t* w = brushview::loadingMap();
    if (b.world == w && b.entities == (w ? w->entities : nullptr))
    {
        return b;
    }
    b.world    = w;
    b.entities = w ? w->entities : nullptr;
    b.list.clear();
    for (const char* p = b.entities ? ZA_STRSTR(b.entities, "// qvr_brushbake *") : nullptr; p;
         p             = ZA_STRSTR(p + 1, "// qvr_brushbake *"))
    {
        BakedEntry e;
        if (sscanf(p, "// qvr_brushbake *%d %llx %d", &e.model, &e.hash, &e.faces) == 3)
        {
            b.list.pushBack(e);
        }
    }
    return b;
}

// A lux texel from ericw's .lux sample at a face (its frame s, -t, normal) in the world shader's (VR_FillSurfaceLux's).
[[nodiscard]] unsigned luxTexel(const msurface_t& s, const byte* lux)
{
    glm::dvec3 n{s.plane->normal[0], s.plane->normal[1], s.plane->normal[2]};
    if (s.flags & SURF_PLANEBACK)
    {
        n = -n;
    }
    glm::dvec3 r0{s.texinfo->vecs[0][0], s.texinfo->vecs[0][1], s.texinfo->vecs[0][2]};
    glm::dvec3 r1 = -glm::dvec3{s.texinfo->vecs[1][0], s.texinfo->vecs[1][1], s.texinfo->vecs[1][2]};
    if (glm::length(r0) < 1e-9 || glm::length(r1) < 1e-9)
    {
        return 0xffff8080u;
    }
    r0                     = glm::normalize(r0);
    r1                     = glm::normalize(r1);
    const glm::dmat3 frame = glm::transpose(glm::dmat3{r0, r1, n}); // (rows s, -t, n)
    if (za::fabs(glm::determinant(frame)) < 1e-4)
    {
        return 0xffff8080u;
    }
    const glm::dvec3 stored{lux[0] / 128.0 - 1.0, lux[1] / 128.0 - 1.0, lux[2] / 128.0 - 1.0};
    glm::dvec3       dir = glm::inverse(frame) * stored;
    if (glm::length(dir) < 1e-6)
    {
        return 0xffff8080u;
    }
    dir          = glm::normalize(dir);
    glm::dvec3 t = r0 - n * glm::dot(r0, n);
    if (glm::length(t) < 1e-4)
    {
        return 0xffff8080u;
    }
    t                  = glm::normalize(t);
    const glm::dvec3 b = glm::cross(n, t);
    const auto enc     = [](double v) { return static_cast<unsigned>(za::clamp(v * 127.5 + 127.5, 0.0, 255.0) + 0.5); };
    return enc(glm::dot(dir, t)) | (enc(glm::dot(dir, b)) << 8) | (enc(glm::dot(dir, n)) << 16) | 0xff000000u;
}

} // namespace

bool fromWorld(const brushes::Brush& b, int faces, za::Vector<brushlight::Map>& maps, brushlight::Texels& texels)
{
    const Baked&    bk = bakedOfWorld();
    const qmodel_t* w  = brushview::loadingMap();
    if (bk.list.empty() || !w || !w->lightdata)
    {
        return false;
    }
    const unsigned long long hash  = brushes::bakeHash(b);
    const BakedEntry*        entry = nullptr;
    for (const BakedEntry& e : bk.list)
    {
        if (e.hash == hash && e.faces == faces)
        {
            entry = &e;
        }
    }
    if (!entry || entry->model <= 0 || entry->model >= w->numsubmodels)
    {
        return false;
    }
    const dmodel_t& sub = w->submodels[entry->model];
    if (sub.numfaces != faces || sub.firstface < 0 || sub.firstface + faces > w->numsurfaces)
    {
        return false;
    }
    const msurface_t* surfs = w->surfaces + sub.firstface;
    for (int k = 0; k < faces; k++)
    {
        if (!surfs[k].samples || surfs[k].styles[0] == 255)
        {
            return false;
        }
    }
    // Their maps as light.exe made them (16 texture units a luxel), every other luxel kept until they fit.
    for (int every = 1; every <= 16; every *= 2)
    {
        maps.clear();
        for (int k = 0; k < faces; k++)
        {
            const msurface_t& s = surfs[k];
            brushlight::Map   m;
            const int         smax = (s.extents[0] >> 4) + 1, tmax = (s.extents[1] >> 4) + 1;
            m.w         = (smax - 1) / every + 1;
            m.h         = (tmax - 1) / every + 1;
            m.step      = 16.0 * every;
            m.s0        = s.texturemins[0];
            m.t0        = s.texturemins[1];
            m.numStyles = 0;
            for (int i = 0; i < 4; i++)
            {
                m.styles[i] = s.styles[i];
                m.numStyles += s.styles[i] != 255 ? 1 : 0;
            }
            maps.pushBack(m);
        }
        if (!brushlight::pack(maps))
        {
            continue;
        }
        texels.light.clear();
        texels.light.resize(static_cast<za::SizeT>(brushlight::rectWidth * brushlight::rectHeight), 0xff000000u);
        texels.lux.clear();
        texels.lux.resize(static_cast<za::SizeT>(brushlight::rectWidth * brushlight::rectHeight), 0xffff8080u);
        for (int k = 0; k < faces; k++)
        {
            const msurface_t&      s    = surfs[k];
            const brushlight::Map& m    = maps[static_cast<za::SizeT>(k)];
            const int              smax = (s.extents[0] >> 4) + 1, tmax = (s.extents[1] >> 4) + 1, size = smax * tmax;
            for (int st = 0; st < m.numStyles; st++)
            {
                for (int j = 0; j < m.h; j++)
                {
                    for (int i = 0; i < m.w; i++)
                    {
                        const int   si = za::min(i * every, smax - 1), sj = za::min(j * every, tmax - 1);
                        const byte* rgb                         = s.samples + (st * size + sj * smax + si) * 3;
                        texels.light[static_cast<za::SizeT>((m.y + j) * brushlight::rectWidth + m.x + st * m.w +
                                                            i)] = rgb[0] | (rgb[1] << 8) | (rgb[2] << 16) | 0xff000000u;
                        if (st == 0 && s.luxsamples)
                        {
                            texels.lux[static_cast<za::SizeT>((m.y + j) * brushlight::rectWidth + m.x +
                                                              i)] = luxTexel(s, s.luxsamples + (sj * smax + si) * 3);
                        }
                    }
                }
            }
        }
        return true;
    }
    return false;
}

} // namespace qvr::brushbake
