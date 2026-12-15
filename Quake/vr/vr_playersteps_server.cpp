#include "vr_playersteps_hosted.hpp"
#include "vr_playersteps.hpp"
#include "vr_progs.hpp"
#include "vr_hull.hpp"
#include "vr_slide.hpp"
namespace qvr::playersteps
{
Contact hosted(int seatIndex)
{
    const auto* player = progs::loopbackPlayer(seatIndex);
    if (!player)
        return {};
    const progs::ServerVm vm;
    return {player->v.waterlevel >= 2.f, slide::onServer(player)};
}
bool oldStepSilent(int ent)
{
    if (!qcvm || ent <= 0 || ent >= qcvm->num_edicts)
        return false;
    const auto* player     = EDICT_NUM(ent);
    const bool  suppressed = player->v.waterlevel >= 2.f || hull::hasLyingBox(player) || slide::onServer(player);
    const int   seatIndex  = progs::loopbackSeat(player);
    return seatIndex < 0 ? suppressed : localStep(seatIndex, ent, suppressed);
}
} // namespace qvr::playersteps
