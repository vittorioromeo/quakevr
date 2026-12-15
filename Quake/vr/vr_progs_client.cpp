#include "q_types.h"
#include "q_defs.h"
#include "common.h"
#include "client.h"
#include "console.h"
#include "vr_seat.hpp"
#include "vr_api_proto.h"
#include "gl_model.h"
#include "vr_clientworld.hpp"
#include "vr_flashlight.hpp"
#include "Zancle/Base/Strcmp.hpp"
namespace qvr::progs
{
// Legacy dispatch for commands operating on the selected seat.
int hostSlot()
{
    return cls.state == ca_dedicated ? -1 : seat::serverSlot(CL_SeatIndex());
}
int localPlayerSlot()
{
    return cls.state == ca_dedicated ? 0 : hostSlot();
}
} // namespace qvr::progs
namespace qvr::clientworld
{
void restoreEquipment()
{
    flashlight::restoreState();
}
void clearClients()
{
    // Every seat's client (splitscreen), each in its own scope: the other seats' were reset after the free, reading the
    // freed world through their cl.worldmodel (the crash of 2026-12-12 at a changelevel: ROUND28.md, "splitcrash").
    // A seat that has had no world since the last clear has nothing of it to forget (an unused seat's client is made too).
    const int current = CL_SeatIndex();
    for (int s = 0; s < qvr::seat::maxSeats; ++s)
    {
        if (!CL_SeatNetIfMade(s))
        {
            continue;
        }
        const qvr::seat::Scope in(qvr::seat::at(s));
        if (cls.state != ca_dedicated && (s == current || cl.worldmodel || cl_entities))
        {
            VR_OnClientClearState();
        }
    }
}
int compareModels(const char* const* names, int models, bool verbose)
{
    int clientWrong = -1; // (no client)
    if (cls.state == ca_connected && cls.signon == SIGNONS)
    {
        clientWrong = 0;
        for (int i = 1; i <= models; i++)
        {
            const qmodel_t* m = cl.model_precache[i];
            if (!m || ZA_STRCMP(m->name, names[i]) != 0)
            {
                clientWrong++;
                if (verbose)
                {
                    Con_Printf("  model %d: server %s, client %s\n", i, names[i], m ? m->name : "(none)");
                }
            }
        }
    }
    return clientWrong;
}
} // namespace qvr::clientworld
