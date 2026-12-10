// vr_carvedecor.cpp -- see vr_carvedecor.hpp.

#include "q_types.h"
#include "bspfile.h"
#include "vr_carvedecor.hpp"
#include "vr_brushes.hpp"
#include "vr_geomod.hpp"
#include "vr_api_phys.h"

namespace qvr::carvedecor
{

bool boxesMeet(const glm::vec3& lo, const glm::vec3& hi)
{
    for (int i = 0, n = geomod::boxCount(); i < n; i++)
    {
        glm::vec3 a, b;
        geomod::box(i, a, b);
        if (lo.x <= b.x && hi.x >= a.x && lo.y <= b.y && hi.y >= a.y && lo.z <= b.z && hi.z >= a.z)
        {
            return true;
        }
    }
    return false;
}

bool supportGone(const glm::vec3& root, const glm::vec3& into, float depth)
{
    if (!boxesMeet(root, root))
    {
        return false; // (the map as compiled there)
    }
    const glm::vec3 p = root + into * depth;
    const float     q[3]{p.x, p.y, p.z};
    int             contents = CONTENTS_SOLID;
    if (!VR_GeomodPointContents(q, &contents))
    {
        return false; // (outside every box: the compiled world, which the root's face is part of)
    }
    return contents != CONTENTS_SOLID;
}

bool changed(Watch& w)
{
    const unsigned version = geomod::version();
    const za::U32  serial  = brushes::editSerial();
    const int      boxes   = geomod::boxCount();
    if (version == w.version && serial == w.serial && boxes == w.boxes)
    {
        return false;
    }
    const bool any = boxes > 0 || w.boxes > 0;
    w.version      = version;
    w.serial       = serial;
    w.boxes        = boxes;
    return any;
}

} // namespace qvr::carvedecor
