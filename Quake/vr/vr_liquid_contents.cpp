// Shared queries for the active world. The compiled BSP can mark a flooded crater as solid.
#include "vr_trace_common.hpp"
#include "vr_geomod_water.hpp"
#include "Zancle/Math/Fabs.hpp"

// Quake BSP has no separate teleport medium: the *teleport brush is stored as water.
// Recognise its own leaves/faces, retaining actual pools (including mixed liquid/teleport leaves).
extern "C" int VR_NoLiquidEffects(qmodel_t* model, const float* point)
{
    if (!model)
    {
        return 0;
    }
    mleaf_t* leaf = Mod_PointInLeaf(const_cast<float*>(point), model);
    if (leaf->tele_liquid == 1)
    {
        return 0;
    }
    if (leaf->tele_liquid == 3)
    {
        return 1;
    }
    bool tele = false, liquid = false;
    bool hitTele = false;
    for (int i = 0; i < leaf->nummarksurfaces; i++)
    {
        const int index = leaf->firstmarksurface[i];
        if (index < 0 || index >= model->numsurfaces)
        {
            continue;
        }
        const msurface_t& surface = model->surfaces[index];
        liquid |= (surface.flags & (SURF_DRAWWATER | SURF_DRAWSLIME | SURF_DRAWLAVA)) != 0;
        if (!(surface.flags & SURF_DRAWTELE))
        {
            continue;
        }
        tele = true;
        if (hitTele || za::fabs(DotProduct(point, surface.plane->normal) - surface.plane->dist) > 2.f)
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
            hitTele = true;
        }
    }
    if (leaf->tele_liquid == 0)
    {
        if (!tele)
        {
            leaf->tele_liquid = 1;
        }
        else if (!liquid && qvr::worldtrace::isLiquid(leaf->contents))
        {
            leaf->tele_liquid = 3;
        }
        else
        {
            leaf->tele_liquid = 2;
        }
    }
    return hitTele || (tele && !liquid && qvr::worldtrace::isLiquid(leaf->contents));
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
