#include "vr_heldpose.hpp"
#include "vr_seat_observations.hpp"
#include "vr_progs.hpp"
#include "vr_move.hpp"
#include "vr_server.hpp"
#include "vr_geom.hpp"
#include "protocol.h"
#include "common.h"
#include <glm/geometric.hpp>
namespace qvr::seatobs
{
namespace
{
client_t* clientOfSeat(int s)
{
    const int slot = seat::serverSlot(s);
    return slot >= 0 && svs.clients[slot].active ? &svs.clients[slot] : nullptr;
}
void sendPrint(client_t* c, const int svc, const char* text)
{
    MSG_WriteByte(&c->message, svc);
    MSG_WriteString(&c->message, text);
}

} // namespace
bool sendLookMessages()
{
    client_t* c0 = clientOfSeat(0);
    client_t* c1 = clientOfSeat(1);
    if (!c0 || !c1 || !c1->spawned) // (spawned: the broadcast reaches it)
    {
        return false;
    }
    sendPrint(c1, svc_print, "seatlook: seat 2 got the cells\n");
    sendPrint(c0, svc_print, "seatlook: seat 1 got the shells\n");
    sendPrint(c1, svc_centerprint, "seatlook centre 2");
    SV_BroadcastPrintf("seatlook: to everyone\n");
    return true;
}
bool localHands(int seat, int entity)
{
    const auto* c = clientOfSeat(seat);
    if (!c || !c->edict || c - svs.clients + 1 != entity)
        return false;
    for (int h = 0; h < 2; ++h)
    {
        const auto* hand = heldpose::slotHand(c->edict, h);
        if (!hand || !hand->placed)
            return false;
    }
    return true;
}
Identity identity(int s)
{
    Identity out;
    if (const auto* c = clientOfSeat(s))
    {
        out.entity = static_cast<int>(c - svs.clients) + 1;
        out.colors = c->colors;
        static_assert(sizeof(out.name) == sizeof(c->name));
        q_strlcpy(out.name, c->name, sizeof(out.name));
    }
    return out;
}
float shells(int s)
{
    const auto* e = progs::loopbackPlayer(s);
    return e ? e->v.ammo_shells : -1.f;
}
bool lamp(int s, float& distance)
{
    auto*       player = progs::loopbackPlayer(s);
    const auto* move   = player ? server::clientMove(player) : nullptr;
    if (!move || !move->lampLit)
        return false;
    distance = glm::distance(move->lampLens, geom::vec(player->v.origin));
    return true;
}
} // namespace qvr::seatobs
