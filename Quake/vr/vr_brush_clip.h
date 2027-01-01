// A moving box can reach two sloping pieces at exactly the same fraction, often
// zero at the bottom of a crater. Prediction visits pieces by ID, the server by
// spatial tree and entity. Use the flatter support, then a fixed order on a ridge.
// Keep Quake's precedence for misses, stuck boxes and the uncut world.
#pragma once
#include "world.h"

static inline int VR_PreferBrushPlane(const trace_t* hit, const trace_t* best)
{
    if (hit->fraction >= 1.f || hit->fraction != best->fraction || hit->startsolid || best->startsolid ||
        hit->allsolid || best->allsolid)
        return 0;
    const float* a = hit->plane.normal;
    const float* b = best->plane.normal;
    if (a[2] != b[2])
        return a[2] > b[2];
    if (a[0] != b[0])
        return a[0] > b[0];
    return a[1] > b[1];
}
