#pragma once
#include "vr_mem.hpp"
#include "vr_geomod.hpp"
#include <glm/vec3.hpp>
#include "Zancle/Container/Vector.hpp"

namespace qvr::geomod
{
int  subOfName(const char* name);
bool atRest(const float* origin, const float* angles, int frame, int alpha);
void ensureLumpStatics();
} // namespace qvr::geomod
namespace qvr::geomod::detail
{
// Written by the authoritative simulation or replica apply. Consumers use the
// read-only accessors in vr_geomod.hpp. No second copy on a listen server.
struct CarveIndex
{
    za::Vector<StaticEntity> lumpStatics;
    const qmodel_s*          lumpWorld{};
    za::Vector<glm::dvec3>   boxes;       // lo, hi pairs
    za::Vector<int>          promoted;    // the world brushes promoted (by any box)
    unsigned                 version = 1; // the renderer's upload (vr_geomod_draw.cpp)
    bool                     staging = false;
    auto                     members()
    {
        return mem::list(boxes, promoted, version, staging, lumpStatics, lumpWorld);
    }
};
extern mem::Cache<CarveIndex> carveIndex;
} // namespace qvr::geomod::detail
