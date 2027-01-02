#include "vr_geomod_replay.hpp"
#include "vr_local_sink.hpp"
#include "vr_geomod.hpp"
#include "vr_brushes.hpp"
#include "vr_worldcells.hpp"
#include "vr_geom.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Container/SmallVector.hpp"
#include <glm/common.hpp>
#include <glm/vec2.hpp>
#include "vr_geomod_index.hpp"
#include "vr_hull.hpp"
#include "gl_model.h"
#include "protocol.h"
#include <stdlib.h>
#include "cvar_type.h"
#include "cvars/vr_cvars_misc_g.hpp"

namespace qvr::geomod
{
// The world reset in vr_geomod.cpp must join both the promote and classify jobs
// before clearing these arrays. Keep capacity across maps and advance the version
// even on a load into the same BSP.
namespace detail
{
mem::Cache<CarveIndex> carveIndex{"carve index", mem::Never};
} // namespace detail

using detail::carveIndex;
// The submodel a model named "*N" is (0: none).
[[nodiscard]] int subOfName(const char* name)
{
    return name && name[0] == '*' ? atoi(name + 1) : 0;
}

// As it spawned: at the origin, unturned, its first frame, not see-through.
[[nodiscard]] bool atRest(const float* origin, const float* angles, int frame, int alpha)
{
    return origin[0] == 0.f && origin[1] == 0.f && origin[2] == 0.f && angles[0] == 0.f && angles[1] == 0.f &&
           angles[2] == 0.f && frame == 0 && alpha == ENTALPHA_DEFAULT;
}

void ensureLumpStatics()
{
    const auto* model = hull::carvedWorldModel();
    if (carveIndex.lumpWorld != model)
    {
        carveIndex.lumpWorld = model;
        staticEntities(model, carveIndex.lumpStatics);
    }
}

bool carvedModelDrawn(const ::qmodel_s* model, const float* origin, const float* angles, int frame, int alpha)
{
    const qmodel_t* w   = hull::carvedWorldModel();
    const int       sub = model && w && model != w ? subOfName(model->name) : 0;
    if (sub <= 0 || !atRest(origin, angles, frame, alpha))
    {
        return false;
    }
    ensureLumpStatics(); // (the lump's list alone: an entity drawn so is one as it spawned)
    for (const StaticEntity& se : carveIndex.lumpStatics)
    {
        if (se.model == sub)
        {
            return true;
        }
    }
    return false;
}

// vrstart_gen.py builds isolated, tapering bark columns in worldspawn.
// Index their actual extents once, at the map's load (every face's texture looked at: half a millisecond).
static void indexPines(const qmodel_t& m)
{
    const auto& bsp = m.submodels[0];
    for (int i = 0; i < bsp.numfaces; ++i)
    {
        const auto& f = m.surfaces[bsp.firstface + i];
        const auto* t = m.textures[f.texinfo->texnum];
        if (!t || q_strcasecmp(t->name, "qvr_pinebark"))
            continue;
        const auto lo = geom::vec(f.mins), hi = geom::vec(f.maxs);
        Pine*      tree = nullptr;
        for (auto& p : carveIndex.pines)
        {
            if (lo.x <= p.hi.x + 20 && hi.x >= p.lo.x - 20 && lo.y <= p.hi.y + 20 && hi.y >= p.lo.y - 20)
            {
                tree = &p;
                break;
            }
        }
        if (!tree)
            carveIndex.pines.pushBack(Pine{lo, hi});
        else
        {
            tree->lo = glm::min(tree->lo, lo);
            tree->hi = glm::max(tree->hi, hi);
        }
    }
}

// A shot through the middle may leave a strip of bark on either side.
// Require the original column to be inside a promotion box AND a horizontal
// gap in the surviving solids. No ray through the centre alone can fell it.
const za::Vector<Pine>& hubPines()
{
    const auto* m = hull::carvedWorldModel();
    if (!m || !m->surfaces || !m->textures || !m->submodels || q_strcasecmp(m->name, "maps/vrstart.bsp") || staging())
        return carveIndex.pines;
    if (carveIndex.pines.empty())
        indexPines(*m);
    if (!boxCount()) // (the load's call, treeboughs::prepare: no trunk is cut yet)
        return carveIndex.pines;
    if (carveIndex.pineVersion == version() && carveIndex.pineSerial == brushes::editSerial())
        return carveIndex.pines;
    carveIndex.pineVersion = version();
    carveIndex.pineSerial  = brushes::editSerial();
    za::Vector<int> boxes, pieces;
    for (auto& p : carveIndex.pines)
    {
        if (p.removed || p.hi.z - p.lo.z < 40.f)
            continue;
        cells::listIn(cells::boxIndex(), p.lo, p.hi, boxes);
        for (int number : boxes)
        {
            glm::vec3 a{}, b{};
            box(number - 1, a, b);
            if (a.x > p.lo.x || a.y > p.lo.y || b.x < p.hi.x || b.y < p.hi.y)
                continue;
            const float bottom = za::max(a.z, p.lo.z) + 1.f, top = za::min(b.z, p.hi.z) - 1.f;
            if (top - bottom < 1.f || bottom >= p.split)
                continue;
            za::SmallVector<glm::vec2, 32> solid;
            cells::listIn(cells::brushIndex(), p.lo, p.hi, pieces);
            for (int id : pieces)
            {
                glm::dvec3  lo{}, hi{};
                const auto* piece = brushes::findWithBounds(id, lo, hi);
                if (!piece || !isWorldPiece(piece->group) || isGhostPiece(piece->group) || hi.x < p.lo.x ||
                    lo.x > p.hi.x || hi.y < p.lo.y || lo.y > p.hi.y || hi.z < bottom || lo.z > top)
                    continue;
                solid.pushBack({static_cast<float>(lo.z), static_cast<float>(hi.z)});
            }
            float z = bottom;
            while (z < top - 1.f)
            {
                float next = z;
                for (const auto& span : solid)
                    if (span.x <= z + 1.f)
                        next = za::max(next, span.y);
                if (next <= z)
                {
                    p.split = za::min(p.split, z + 0.5f);
                    break;
                }
                z = next;
            }
        }
    }
    return carveIndex.pines;
}

bool enabled()
{
    return vr_geomod.value != 0.f;
}

bool extreme()
{
    return vr_geomod.value >= 2.f;
}

int boxCount()
{
    return static_cast<int>(detail::carveIndex.boxes.size() / 2);
}

void box(int i, glm::vec3& lo, glm::vec3& hi)
{
    lo = glm::vec3{detail::carveIndex.boxes[static_cast<za::SizeT>(i) * 2]};
    hi = glm::vec3{detail::carveIndex.boxes[static_cast<za::SizeT>(i) * 2 + 1]};
}

const za::Vector<glm::dvec3>& boxList()
{
    return detail::carveIndex.boxes;
}

const za::Vector<int>& promotedList()
{
    return detail::carveIndex.promoted;
}

unsigned version()
{
    return detail::carveIndex.version;
}

bool staging()
{
    return detail::carveIndex.staging;
}
} // namespace qvr::geomod

namespace qvr::geomodnet
{
namespace
{
seat::LocalSink<WorldOps> worldOps;
}
void bind(const WorldOps& ops)
{
    worldOps.attach(ops);
}
const WorldOps& runtime()
{
    return *worldOps.get();
}
} // namespace qvr::geomodnet

namespace qvr::geomod
{
void joinStage()
{
    geomodnet::runtime().joinStage();
}

bool previewRunning()
{
    return geomodnet::runtime().previewRunning();
}
} // namespace qvr::geomod
