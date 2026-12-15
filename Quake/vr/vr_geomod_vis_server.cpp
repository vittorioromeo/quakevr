#include "q_types.h"
#include <glm/vec3.hpp>
#include "common.h"
#include "mathlib.h"
#include "sys.h"
#include "progs.h"
#include "server.h"
#include "gl_model.h"
#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Base/Memset.hpp"
#include "Zancle/Container/Vector.hpp"
#include "vr_api_content.h"
#include "vr_api_render.h"
#include "vr_brushes.hpp"
#include "vr_geomod.hpp"
#include "vr_hull.hpp"
#include "vr_mem.hpp"
#include "vr_profile.hpp"

// SV_WriteEntitiesToClient: an entity the PVS `pvs` left out sent all the same. A world piece goes to the clients
// wherever it stands: a piece behind a wall (its leaves the next room's) or wholly inside the compiled world's solid
// (no leaf at all) was never sent -- the crater's back was missing and the far rooms showed through it (geomodB). The
// model's name gives the brush (no search: this runs for every entity the PVS left out, each frame). An entity with no
// leaf in an opening the view sees (a monster or item in a crater) goes too.
extern "C" int VR_GeomodSendPastPVS(edict_t* ent, const byte* pvs)
{
    using namespace qvr;
    if (geomod::boxCount() == 0 || !ent || !ent->v.model)
    {
        return 0;
    }
    const brushes::Brush* b = brushes::find(brushes::ofModel(PR_GetString(ent->v.model)));
    if (b && geomod::isWorldPiece(b->group))
    {
        return 1;
    }
    if (ent->num_leafs != 0 || !pvs)
    {
        return 0;
    }
    const glm::vec3 lo{ent->v.absmin[0], ent->v.absmin[1], ent->v.absmin[2]};
    const glm::vec3 hi{ent->v.absmax[0], ent->v.absmax[1], ent->v.absmax[2]};
    return geomod::visibleInOpening(sv.worldmodel, pvs, lo, hi);
}
