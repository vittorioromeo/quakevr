#include "vr_trace_client.hpp"
#include "vr_carve_observations.hpp"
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
} // namespace qvr::carveobs
