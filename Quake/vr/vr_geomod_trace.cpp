// Shared collision against a carved world, for both hosted and replicated maps.
#include "q_types.h"
#include <glm/vec2.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include "common.h"
#include "world.h"
#include "vr_brush_clip.h"
#include "gl_model.h"
#include "vr_geomod.hpp"
#include "vr_geomod_net.hpp"
#include "vr_geomod_wire.hpp"
#include "tunables/vr_tunables_geomod.hpp"
#include "vr_worldcells.hpp"
#include "vr_api_phys.h"
#include "vr_api_content.h"
#include "vr_map_authority.h"
#include "vr_process.hpp"
#include "Zancle/Concurrency/Atomic.hpp"
#include "Zancle/Base/Memset.hpp"
#include "Zancle/Math/Fabs.hpp"
namespace qvr::geomodnet
{
namespace
{
// Lighting workers trace concurrently with changes to the console's prediction comparison.
struct TraceOptions
{
    za::Atomic<bool> predictOff{false};
};
constinit mem::Process<TraceOptions> options;
thread_local za::Vector<int>         nearBrushes; // seat-shared: each grid lighting worker also traces the carved world
} // namespace

void setMeetsPieces(bool enabled)
{
    options.predictOff.storeRelaxed(!enabled);
}
bool meetsPiecesSetting()
{
    return !options.predictOff.loadRelaxed();
}
bool worldTraceMeetsPieces()
{
    return meetsPiecesSetting() || VR_HostsWorld();
}

bool worldTrace(const float* start, const float* mins, const float* maxs, const float* end, trace_t& trace)
{
    if (geomod::boxCount() == 0 || !worldTraceMeetsPieces())
    {
        return false;
    }
    trace_t t;
    ZA_MEMSET(&t, 0, sizeof(t));
    if (!VR_GeomodClipWorld(start, mins, maxs, end, &t, false))
    {
        return false;
    }
    // The pieces (each a convex brush: its model's planes and bevels), the nearest taken as SV_ClipToLinks takes them.
    const glm::vec3 s{start[0], start[1], start[2]}, e{end[0], end[1], end[2]};
    const glm::vec3 mn{mins[0], mins[1], mins[2]}, mx{maxs[0], maxs[1], maxs[2]};
    const glm::vec3 lo = glm::min(s, e) + mn - 1.f, hi = glm::max(s, e) + mx + 1.f;
    bool            hitPiece = false;
    const auto      piece    = [&](const brushes::Brush& b)
    {
        qmodel_t* m = nullptr;
        glm::vec3 o{0.f};
        if (!geomod::isWorldPiece(b.group) || geomod::isGhostPiece(b.group) || !brushes::modelOf(b.id, m, o))
        {
            return;
        }
        for (int i = 0; i < 3; ++i)
        {
            if (m->mins[i] + o[i] > hi[i] || m->maxs[i] + o[i] < lo[i])
            {
                return;
            }
        }
        trace_t pt;
        if (!brushes::clipBox(m, s - o, mn, mx, e - o, pt))
        {
            return;
        }
        for (int i = 0; i < 3; ++i)
        {
            pt.endpos[i] += o[i];
        }
        if (pt.allsolid || pt.startsolid || pt.fraction < t.fraction ||
            (hitPiece && mn.x < mx.x && VR_PreferBrushPlane(&pt, &t)))
        {
            hitPiece       = true;
            const bool was = t.startsolid;
            t              = pt;
            t.startsolid   = t.startsolid || was;
        }
    };
    // (geomoddraw: the brushes whose cells meet the line's box, in the registry's order -- every brush's, as before,
    // when the index is not this world's. His 300-blast e1m1: each of the hands' finger lines went through every
    // piece, 1.2 ms a frame of "hand walls")
    const cells::DynIndex& index = cells::brushIndex();
    if (index.world && index.world == cells::grid().world)
    {
        cells::listIn(index, lo, hi, nearBrushes);
        for (const int id : nearBrushes)
        {
            if (const brushes::Brush* b = brushes::find(id))
            {
                piece(*b);
            }
        }
    }
    else
    {
        brushes::forEach(piece);
    }
    trace = t;
    return true;
}

namespace
{
// Carved out: solid in the map as compiled, inside a promoted box, and open now (the floor at the foot of the map's own
// slope is solid still: no carve made that slope).
[[nodiscard]] bool carvedOut(const qmodel_t* world, const glm::vec3& at)
{
    vec3_t p{at.x, at.y, at.z};
    int    now = CONTENTS_EMPTY;
    return SV_HullPointContents(const_cast<hull_t*>(&world->hulls[0]), 0, p) == CONTENTS_SOLID &&
           VR_GeomodPointContents(p, &now) != 0 && now != CONTENTS_SOLID;
}
} // namespace

int carvedGround(const qmodel_t* world, const float* origin, const float* mins, const float* maxs, const float* normal)
{
    const float limit = vr_geomod_grip.value;
    if (geomod::boxCount() == 0 || limit <= 0.f || !world || normal[2] <= 0.f || normal[2] > 0.7f)
    {
        return VR_GRIP_NONE;
    }
    const glm::vec3 n{normal[0], normal[1], normal[2]};
    const glm::vec2 down  = glm::normalize(glm::vec2{n.x, n.y}); // (downhill: n.z is at most 0.7)
    const int       grips = n.z >= limit ? VR_GRIP_STAND : VR_GRIP_STEP;
    // Where the box touches the plane: its lowest corner the face leans to, or, the face square to an axis, that whole
    // edge (its ends and middle: a crater's rim may meet any part of it).
    constexpr float square = 0.01f;
    for (int i = 0; i < 3; ++i)
    {
        const float t    = 0.5f * static_cast<float>(i);
        const auto  side = [&](int k)
        {
            return n[k] > square ? mins[k] : n[k] < -square ? maxs[k] : glm::mix(mins[k], maxs[k], t);
        };
        const glm::vec3 touch = glm::vec3{origin[0] + side(0), origin[1] + side(1), origin[2] + mins[2]};
        // Just out of the face; and for a rim (the edge between the floor and the hole: a bevel's plane, its outside
        // the room's air) just past it, downhill and lower.
        if (carvedOut(world, touch + n) || carvedOut(world, touch + glm::vec3{down * 2.f, -1.f}))
        {
            return grips;
        }
        if (za::fabs(n.x) > square && za::fabs(n.y) > square)
        {
            break;
        }
    }
    return VR_GRIP_NONE;
}

} // namespace qvr::geomodnet
