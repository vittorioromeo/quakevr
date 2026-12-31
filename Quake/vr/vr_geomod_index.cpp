#include "vr_geomod_replay.hpp"
#include "vr_local_sink.hpp"
#include "vr_geomod.hpp"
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
