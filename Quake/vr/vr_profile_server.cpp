// Gather simulation counters only when collecting. Remote-only clients supply their own map in beginFrame.
#include "vr_profile.h"
#include "vr_profile_systems.hpp"
#include "vr_svstatus.hpp"
#include "vr_box3d.hpp"
#include "q_devstats.h"

extern "C" void VR_ProfileFrame()
{
    using namespace qvr;
    const auto               host = svstatus::local();
    profile::systems::Counts counts{};
    if (vr_profile_on)
    {
        counts.edicts = host.active ? dev_stats.edicts : 0;
        box3d::profileCounts(counts.bodies, counts.awake, counts.contacts);
    }
    profile::frame(host.active ? host.mapName : nullptr, counts);
}
