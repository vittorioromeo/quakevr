#include "vr_gadgetlock.hpp"
#include "vr_progs.hpp"
#include "vr_box3d.hpp"
#include "vr_foegrab.hpp"
namespace qvr::gadgetlock
{
const char* hostedHold(int seat, bool bothGrab)
{
    // An enemy or a ragdoll: which one, from the listen server.
    edict_t* player = progs::loopbackPlayer(seat);
    if (!player || !sv.qcvm.edicts)
    {
        return nullptr;
    }
    // (The server's VM before foegrab::heldBy too: its NUM_FOR_EDICT reads the current VM, none in the view frame;
    // judo_test crashed there holding a grunt with both hands, release 1.1 regression run.)
    progs::ServerVm serverVm;
    if (bothGrab)
    {
        const int foe = foegrab::heldBy(player, 1);
        if (foe > 0 && foe == foegrab::heldBy(player, 0))
        {
            return "the same enemy";
        }
    }
    const int          num = NUM_FOR_EDICT(player);
    box3d::RagdollHold held[2];
    if (box3d::ragdollHold(num, 0, held[0]) && box3d::ragdollHold(num, 1, held[1]) && held[0].num > 0 &&
        held[0].num == held[1].num)
    {
        return "the same body";
    }
    return nullptr;
}
} // namespace qvr::gadgetlock
