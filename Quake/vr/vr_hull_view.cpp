// View-side posture and box tests. Loopback seats sample their authoritative
// body immediately. Remote seats combine their reliable stance with the exact
// dimensions and collision scene already used to replay their moves.
#include "vr_posture_queries.hpp"
#include "vr_map_authority.h"
#include "vr_map_resources.hpp"
#include "vr_protocol.hpp"
#include "vr_seat_ctx.hpp"
#include "vr_predict_client.hpp"
#include "cvars/vr_cvars_prone.hpp"
#include "cvars/vr_cvars_hull.hpp"
#include "Zancle/Math/MinMax.hpp"

namespace qvr::hull
{
namespace
{
// localEyeCap: how far under his crouched box's top a flat-screen player's view stops rising -- the gap his eyes have
// fully crouched under the lowest box (28 of 36 at the defaults), and more than Quake's near plane (4), so the view
// never reaches into the ceiling over the box.
constexpr float flatEyeHeadroom   = 8.f;
constexpr float flatProneHeadroom = 4.f;


Posture posture(int seatIndex)
{
    if (VR_HostsWorld())
        return bodyQueries().posture(seatIndex);
    Posture p{};
    seat::withLocalSeat(seatIndex,
                        [&](const SeatCtx& ctx)
    {
        const int state = ctx.client().stats[protocol::STAT_QVR_MOVESTATE];
        p.valid         = (state & hasPosture) != 0;
        if (!p.valid)
            return; // older server: keep the original visual estimate
        p.prone       = (state & proneBit) != 0;
        p.held        = (state & heldBit) != 0;
        p.hold.kind   = (state >> holdShift) & 3;
        p.hold.hidden = (state & hiddenBit) != 0;
        p.hold.top    = ((state >> topShift) & topMask) * 0.25f;
    });
    return p;
}
} // namespace

LocalHold localHold(int seatIndex)
{
    return posture(seatIndex).hold;
}
int localProne(int seatIndex)
{
    const auto p = posture(seatIndex);
    return p.valid ? (p.prone && vr_prone.value != 0.f ? 1 : 0) : -1;
}
float localEyeCap(int seatIndex)
{
    // While held down, cap by input alone. Applying each successive box
    // cap here would pull the eye down a step at a time.
    const auto p = posture(seatIndex);
    if (p.held || p.hold.top <= 0.f)
        return -1.f;
    return za::max(0.f, p.hold.top - (p.prone ? flatProneHeadroom : flatEyeHeadroom));
}
bool localRiseFits(int seatIndex)
{
    if (VR_HostsWorld())
        return bodyQueries().mayRise(seatIndex);
    if (!posture(seatIndex).prone)
        return true;
    bool fits = true;
    seat::withLocalSeat(seatIndex, [&](const SeatCtx& ctx) { fits = predict::crouchFits(ctx); });
    return fits;
}
int playerBoxFits(int seatIndex, qmodel_t* world, const glm::vec3& start, const glm::vec3& end)
{
    float width = vr_hull_width.value, height = 0.f;
    if (VR_HostsWorld())
        height = bodyQueries().posture(seatIndex).hold.top;
    else if (mapresources::isReplica(world))
        seat::withLocalSeat(seatIndex, [&](const SeatCtx& ctx) { predict::playerSize(ctx, width, height); });
    else
        return -1;
    trace_t tr;
    if (!bodyQueries().cast(world, world, width, height, &start[0], &end[0], tr))
        return -1;
    return !tr.startsolid && !tr.allsolid && tr.fraction >= 1.f;
}

bool clientPlayerTrace(qmodel_t* world, qmodel_t* model, float width, float height, const float* start, const float* end, trace_t& trace)
{
    return mapresources::isReplica(world) && bodyQueries().cast(world, model, width, height, start, end, trace);
}
} // namespace qvr::hull
