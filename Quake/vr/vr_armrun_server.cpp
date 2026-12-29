#include "vr_armrun.hpp"
#include "vr_armrun_hosted.hpp"
#include "vr_progs.hpp"
#include "vr_server.hpp"
#include "vr_move.hpp"
#include "vr_protocol.hpp"
namespace qvr::armrun
{
static int remoteStroke(const edict_t* player)
{
    const auto* move = server::clientMove(player);
    if (!move || (move->vrBits0 & protocol::moveFlatplayBit) || move->armStroke > 2)
        return 0;
    return move->armStroke;
}

bool runningArms(const edict_t* player)
{
    const int seat = progs::loopbackSeat(player);
    return seat < 0 ? remoteStroke(player) != 0 : hosted::runningArms(seat);
}
bool armsInTurn(const edict_t* player)
{
    const int seat = progs::loopbackSeat(player);
    return seat < 0 ? remoteStroke(player) == 2 : hosted::armsInTurn(seat);
}
void noteSwish(const edict_t* player)
{
    hosted::noteSwish(progs::loopbackSeat(player));
}
} // namespace qvr::armrun
