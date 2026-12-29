#include "vr_armrun.hpp"
#include "vr_armrun_hosted.hpp"
#include "vr_progs.hpp"
#include "vr_server.hpp"
#include "vr_move.hpp"
#include "vr_protocol.hpp"
#include "net.h"

namespace qvr::armrun
{
// A running detector is a client preference. Audio and monster wakeups
// belong to this server tick and must use the same move as the melee hit.
[[nodiscard]] static const VrMove* runningMove(const edict_t* player)
{
    const int slot = progs::clientSlot(player);
    if (slot < 0 || !svs.clients[slot].spawned || player->v.health <= 0.f || player->v.deadflag ||
        player->v.waterlevel >= 2.f)
        return nullptr;
    const auto& cmd = svs.clients[slot].cmd;
    if (cmd.forwardmove == 0.f && cmd.sidemove == 0.f)
        return nullptr;
    const auto* move = server::clientMove(player);
    if (!move || (move->vrBits0 & protocol::moveFlatplayBit) || !move->armStroke || move->armStroke > 2)
        return nullptr;
    return move;
}

bool runningArms(const edict_t* player)
{
    return runningMove(player) != nullptr;
}
bool armsInTurn(const edict_t* player)
{
    const auto* m = runningMove(player);
    return m && m->armStroke == 2 && mirrored(m->hands[0].ownVel - m->headVel, m->hands[1].ownVel - m->headVel);
}
void noteSwish(const edict_t* player)
{
    hosted::noteSwish(progs::loopbackSeat(player));
}
} // namespace qvr::armrun
