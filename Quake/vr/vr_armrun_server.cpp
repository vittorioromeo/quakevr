#include "vr_armrun.hpp"
#include "vr_armrun_hosted.hpp"
#include "vr_progs.hpp"
namespace qvr::armrun
{
bool runningArms(const edict_t* player)
{
    return hosted::runningArms(progs::loopbackSeat(player));
}
bool armsInTurn(const edict_t* player)
{
    return hosted::armsInTurn(progs::loopbackSeat(player));
}
void noteSwish(const edict_t* player)
{
    hosted::noteSwish(progs::loopbackSeat(player));
}
} // namespace qvr::armrun
