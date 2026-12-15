#include "vr_engine_server.hpp"
#include "vr_progs.hpp"
#include "vr_testkit.hpp"
namespace qvr::gameplaypresets
{
bool classicRules()
{
    if (!sv.active)
        return false;
    const progs::ServerVm vm;
    const auto            fn = progs::findFunction("VR_Classic_Check");
    return fn && progs::qcFloat(fn) != 0.f;
}
// vr_classic_drop_check: a grunt gibbed by the player's side (QC VR_Classic_DropCheck: its backpack falls, its burst
// rifle to be taken or, at vr_enemy_held_drops 0, as scenery; a burst rifle in the hand bursts at vr_grunt_burst 0);
// prints "classicdrop: N passed, M failed". Any preset: it checks against vr_enemy_held_drops as set.
void classicDropCheckCmd()
{
    if (sv.active)
    {
        const progs::ServerVm vm;
        if (dfunction_t* fn = VR_ED_FindFunction("VR_Classic_DropCheck"))
        {
            // (Its check lines are dprint's: developer 1. It returns fails * 1000 + passes.)
            const int r = static_cast<int>(progs::qcFloat(static_cast<func_t>(fn - qcvm->functions)));
            testkit::verdict("classicdrop", r % 1000, r / 1000);
            return;
        }
    }
    testkit::Tally t;
    t.check(false, "classicdrop", "a game running (and a build with the tests)");
    t.verdict("classicdrop");
}

} // namespace qvr::gameplaypresets
