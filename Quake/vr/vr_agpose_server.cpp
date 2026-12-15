// Per-map pose diagnostics and VM access for pose exports.
#include "vr_agpose_export.hpp"
#include "vr_shared_world.hpp"
#include "vr_progs.hpp"
#include "cmd.h"

namespace qvr::agpose
{
namespace
{
struct Diagnostics
{
#ifndef QVR_NO_TESTS
    bool oldWay{};
#endif
    SwingFit  fit{};
    SwingCost cost{};
};
seat::SharedWorld<Diagnostics, seat::Replication::Authoritative> diagnostics{"swing diagnostics"};
} // namespace

#ifndef QVR_NO_TESTS
bool swingOld()
{
    return diagnostics.get().oldWay;
}
#endif
SwingFit& swingFit()
{
    return diagnostics.get().fit;
}

SwingCost& swingCost()
{
    return diagnostics.get().cost;
}

#ifndef QVR_NO_TESTS
void setSwingOld(bool old)
{
    diagnostics.get().oldWay = old;
}
#endif

void dumpText(za::String& out)
{
    formatDump(out, progs::globalVec);
}
void registerCommands()
{
    registerPoseData();
    Cmd_AddCommand("vr_agrunt_pose_dump", [] { dumpCommand(progs::globalVec); });
}
} // namespace qvr::agpose
