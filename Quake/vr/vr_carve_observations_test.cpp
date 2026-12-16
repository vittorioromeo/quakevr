#include "vr_trace_client.hpp"
#include "vr_carve_observations.hpp"
#include "vr_brushes.hpp"
#include "vr_brushlight.hpp"
#include "vr_geomodx_test.hpp"
#include "q_types.h"
#include "common.h"
#include "client.h"
#include "gl_model.h"
#include "console.h"
#include "vr_api_render.h"
#include "vr_amb_moss.hpp"
#include "vr_amb_webs.hpp"
#include "vr_lighting.hpp"
namespace qvr::carveobs
{
namespace
{
bool received(int e)
{
    return e > 0 && e < cl.num_entities && cl_entities[e].model && cl_entities[e].msgtime == cl.mtime[0];
}
const unsigned char* craterVis(const glm::vec3& eye)
{
    auto* map = cl.worldmodel;
    if (!map)
        return nullptr;
    vec3_t      o{r_origin[0], r_origin[1], r_origin[2]};
    mleaf_t*    leaf  = Mod_PointInLeaf(o, map);
    const bool  solid = leaf->contents == CONTENTS_SOLID || leaf->contents == CONTENTS_SKY;
    const byte* vis   = VR_GeomodViewVis(solid ? nullptr : Mod_LeafPVS(leaf, map), o, map);
    Con_Printf("geomod: visclient -- the view at (%.0f %.0f %.0f), its leaf %s; the crater's eye (%.0f %.0f %.0f)\n",
               o[0],
               o[1],
               o[2],
               solid ? "solid" : "open",
               eye.x,
               eye.y,
               eye.z);
    return vis;
}
Shadows shadows()
{
    return {lighting::carvedShadowLights(), lighting::carvedShadowRedraws()};
}
unsigned dropped(Kind kind)
{
    return kind == Kind::Moss ? ambmoss::carvedStrandsDropped() : ambwebs::carvedWebsLeftOut();
}
void near(Kind kind, const glm::vec3& origin, float radius, int& all, int& shown, glm::vec3* first)
{
    if (kind == Kind::Moss)
        ambmoss::strandsNear(origin, radius, all, shown, first);
    else
        ambwebs::websNear(origin, radius, all, shown, first);
}
void printView()
{
    Con_Printf("geomodx: the view at (%.0f %.0f %.0f) angles (%.0f %.0f)\n",
               r_refdef.vieworg[0],
               r_refdef.vieworg[1],
               r_refdef.vieworg[2],
               r_refdef.viewangles[0],
               r_refdef.viewangles[1]);
}
bool playerFits(const glm::vec3& p)
{
    const za::Optional<trace_t>
        tr = worldtrace::move(p, glm::vec3{-16.f, -16.f, -24.f}, glm::vec3{16.f, 16.f, 32.f}, p, MOVE_NOMONSTERS);
    return tr.hasValue() && !tr.value().startsolid && !tr.value().allsolid;
}
int drawn(int num)
{
    const entity_t* ce = num < cl.num_entities ? &cl_entities[num] : nullptr;
    if (ce && ce->model) // (the client's own: when it has been sent; the wall may be out of sight)
    {
        Con_Printf(
            "geomodents: the client's entity %d: model %s, origin (%.1f %.1f %.1f), angles (%.1f %.1f %.1f), "
            "frame %d, alpha %d\n",
            num,
            ce->model ? ce->model->name : "-",
            ce->origin[0],
            ce->origin[1],
            ce->origin[2],
            ce->angles[0],
            ce->angles[1],
            ce->angles[2],
            ce->frame,
            ce->alpha);
        return VR_GeomodCarvedBModel(ce);
    }
    return -1;
}
} // namespace
void registerView()
{
    attach({shadows,
            received,
            craterVis,
            printView,
            playerFits,
            drawn,
            dropped,
            near,
            brushes::checkSlotLight,
            brushes::faceLight,
            brushes::rebakeCheck,
            brushlight::surfaceHolds,
            brushlight::setLate,
            brushlight::lateCounts,
            brushlight::lightInfo,
            brushlight::pending,
            brushlight::lightCount,
            brushlight::lightView,
            brushlight::lightShareAt,
            brushlight::setOutsideSkip,
            brushlight::minlightBytes,
            brushlight::setMinlight});
}
} // namespace qvr::carveobs
