// Shared queries for the active world. The compiled BSP can mark a flooded crater as solid.
#include "vr_trace_common.hpp"
#include "vr_brushes.hpp"
#include "vr_worldcells.hpp"
#include "vr_hull.hpp"
#include "vr_geomod.hpp"
#include "console.h"
#include "vr_geomod_water.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Fabs.hpp"

// Quake BSP has no separate teleport medium: the *teleport brush is stored as water (telecarve: so every user of a
// leaf's contents took a teleporter for a pool unless it asked here). What a leaf is, told once at the map's load
// (VR_MarkTeleporterLeaves), read from any thread after: mleaf_t::tele_liquid.
namespace
{
constexpr byte teleNone   = 0; // no teleporter face on it
constexpr byte teleFaces  = 1; // some (the air in front of one, or a leaf of water and teleporter both): near them only
constexpr byte teleVolume = QVR_LEAF_TELEPORTER;

constexpr int liquidFaces = SURF_DRAWWATER | SURF_DRAWSLIME | SURF_DRAWLAVA;

[[nodiscard]] int faceFlagsOf(const qmodel_t& model, const mleaf_t& leaf)
{
    int flags = 0;
    for (int i = 0; i < leaf.nummarksurfaces; i++)
    {
        const int index = leaf.firstmarksurface[i];
        if (index >= 0 && index < model.numsurfaces)
        {
            flags |= model.surfaces[index].flags;
        }
    }
    return flags;
}

// (a leaf's bounds are whole units: one of slack)
[[nodiscard]] bool touching(const mleaf_t& a, const mleaf_t& b)
{
    for (int i = 0; i < 3; i++)
    {
        if (a.minmaxs[i] > b.minmaxs[i + 3] + 1.f || a.minmaxs[i + 3] < b.minmaxs[i] - 1.f)
        {
            return false;
        }
    }
    return true;
}
} // namespace

// Mod_LoadBrushModel, its surfaces and leaves loaded. A deep teleporter cut by the BSP can have liquid leaves no face
// touches: the teleporter's too when joined to it and to no liquid's own leaf.
extern "C" void VR_MarkTeleporterLeaves(qmodel_t* model)
{
    za::Vector<mleaf_t*> teleporters, bare, pools;
    for (int i = 1; i < model->numleafs; i++)
    {
        mleaf_t&   leaf   = model->leafs[i];
        const int  flags  = faceFlagsOf(*model, leaf);
        const bool tele   = (flags & SURF_DRAWTELE) != 0;
        const bool wet    = (flags & liquidFaces) != 0;
        const bool liquid = qvr::worldtrace::isLiquid(leaf.contents);
        leaf.tele_liquid  = !tele ? teleNone : liquid && !wet ? teleVolume : teleFaces;
        if (leaf.tele_liquid == teleVolume)
        {
            teleporters.pushBack(&leaf);
        }
        else if (liquid)
        {
            (tele || wet ? pools : bare).pushBack(&leaf);
        }
    }
    int                  adopted = 0;
    za::Vector<mleaf_t*> joined;
    for (za::SizeT t = 0; t < teleporters.size() && !bare.empty(); t++)
    {
        // The bare leaves joined to this one, through each other: all the teleporter's, or (a pool's met) none.
        joined.clear();
        joined.pushBack(teleporters[t]);
        bool pool = false;
        for (za::SizeT j = 0; j < joined.size() && !pool; j++)
        {
            for (za::SizeT k = 0; k < bare.size();)
            {
                if (bare[k]->contents == joined[j]->contents && touching(*bare[k], *joined[j]))
                {
                    joined.pushBack(bare[k]);
                    bare[k] = bare.back();
                    bare.popBack();
                    continue;
                }
                k++;
            }
            for (za::SizeT k = 0; j > 0 && k < pools.size() && !pool; k++)
            {
                pool = touching(*pools[k], *joined[j]);
            }
        }
        for (za::SizeT j = 1; j < joined.size() && !pool; j++)
        {
            joined[j]->tele_liquid = teleVolume;
            adopted++;
        }
    }
    if (!teleporters.empty())
    {
        Con_DPrintf("%s: %d teleporter leaves (%d without a face)\n",
                    model->name,
                    static_cast<int>(teleporters.size()) + adopted,
                    adopted);
    }
}

// Whether `point`, in `leaf`, is a teleporter's: in its volume, or at one of its faces.
extern "C" int VR_TeleporterInLeaf(const qmodel_t* model, const mleaf_t* leaf, const float* point)
{
    if (leaf->tele_liquid != teleFaces)
    {
        return leaf->tele_liquid == teleVolume;
    }
    for (int i = 0; i < leaf->nummarksurfaces; i++)
    {
        const int index = leaf->firstmarksurface[i];
        if (index < 0 || index >= model->numsurfaces)
        {
            continue;
        }
        const msurface_t& surface = model->surfaces[index];
        if (!(surface.flags & SURF_DRAWTELE) ||
            za::fabs(DotProduct(point, surface.plane->normal) - surface.plane->dist) > 2.f)
        {
            continue;
        }
        bool within = true;
        for (int a = 0; a < 3; a++)
        {
            within &= point[a] >= surface.mins[a] - 2.f && point[a] <= surface.maxs[a] + 2.f;
        }
        if (within)
        {
            return 1;
        }
    }
    return 0;
}

extern "C" int VR_NoLiquidEffects(qmodel_t* model, const float* point)
{
    return model && VR_TeleporterInLeaf(model, Mod_PointInLeaf(const_cast<float*>(point), model), point);
}

extern "C" int VR_LiquidContents(qmodel_t* model, const float* point, int contents)
{
    if (qvr::worldtrace::isLiquid(contents))
    {
        if (VR_NoLiquidEffects(model, point))
        {
            return CONTENTS_EMPTY;
        }
        return model ? qvr::geomodwater::contents(point, contents) : contents;
    }
    if ((contents == CONTENTS_SOLID || contents == CONTENTS_EMPTY) && model)
    {
        return qvr::geomodwater::contents(point, contents); // (flooded crater or flooded air room)
    }
    return contents;
}

// A client-only connection has no server world. Query the same model the
// carved hull came from so its flooded rooms and drained pools agree.
extern "C" int VR_GeomodPointContents(const float* p, int* contents)
{
    using namespace qvr;
    if (geomod::boxCount() == 0)
    {
        return 0;
    }
    const glm::vec3 q{p[0], p[1], p[2]};
    int             c = 0;
    if (!hull::carvedContents(q, c))
    {
        return 0;
    }
    if (c != CONTENTS_SOLID)
    {
        // (worldcells: the brushes in the point's cell, not every brush)
        const glm::dvec3 d{q};
        cells::forEachIn(cells::brushIndex(),
                         q,
                         q,
                         [&](int id)
        {
            const brushes::Brush* bp = c == CONTENTS_SOLID ? nullptr : brushes::find(id);
            if (!bp || !geomod::isWorldPiece(bp->group) || geomod::isGhostPiece(bp->group))
            {
                return;
            }
            const brushes::Brush& b = *bp;
            for (const brushes::Face& f : b.faces)
            {
                if (glm::dot(d, f.normal) - f.dist >= 0.0)
                {
                    return;
                }
            }
            c = CONTENTS_SOLID;
        });
    }
    if (c <= CONTENTS_CURRENT_0 && c >= CONTENTS_CURRENT_DOWN)
    {
        c = CONTENTS_WATER;
    }
    if (c == CONTENTS_EMPTY || c == CONTENTS_WATER || c == CONTENTS_SLIME || c == CONTENTS_LAVA)
    {
        c = VR_LiquidContents(hull::carvedWorldModel(),
                              p,
                              c); // (flooded crater/room, drained promoted pool; a teleporter: no liquid)
    }
    *contents = c;
    return 1;
}
