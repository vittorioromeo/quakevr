#include "render.h"
#include "vr_seat_observations.hpp"
#include "vr_seat.hpp"
#include "client.h"
#include "common.h"
#include "cmd.h"
#include "cvar.h"
#include "cvars/vr_cvars_misc_c.hpp"
extern "C" void IN_MockPad(int k, qboolean on);

namespace qvr::seatobs
{
int commandSeat()
{
    return CL_SeatIndex();
}
void aim(int seat, float yaw, float pitch)
{
    if (auto* n = CL_SeatNetIfMade(seat))
    {
        n->cstate.viewangles[YAW]   = yaw;
        n->cstate.viewangles[PITCH] = pitch;
        n->cstate.viewangles[ROLL]  = 0.f;
    }
}
bool drawnPose(int seat, int entity, const qmodel_s* model, float (&origin)[3], float (&angles)[3])
{
    const auto* n = CL_SeatNetIfMade(seat);
    if (!n || !n->entities || entity <= 0 || entity >= n->cstate.num_entities || n->entities[entity].model != model)
        return false;
    const auto& e = n->entities[entity];
    for (int i = 0; i < 3; i++)
    {
        origin[i] = e.origin[i];
        angles[i] = e.angles[i];
    }
    return true;
}
int seatLimit()
{
    return seat::maxSeats;
}
[[nodiscard]] bool signedOn(const int s)
{
    const clientseat_t* n = CL_SeatNetIfMade(s);
    return n && n->cstatic.state == ca_connected && n->cstatic.signon == SIGNONS;
}

void requestJoin(int pad, bool desk)
{
    if (desk)
    {
        Cvar_SetQuick(&vr_coop_flatseat, "1");
    }
    else
    {
        IN_MockPad(pad, true);
        Cbuf_AddText(va("seat_join %d\n", pad));
    }
}
} // namespace qvr::seatobs
