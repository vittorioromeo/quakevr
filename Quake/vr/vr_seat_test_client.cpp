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
