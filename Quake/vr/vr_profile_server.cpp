#include "vr_profile.hpp"
// Gather simulation counters only when collecting. Remote-only clients supply their own map in beginFrame.
#include "vr_profile.h"
#include "vr_profile_systems.hpp"
#include "vr_svstatus.hpp"
#include "vr_box3d.hpp"
#include "q_devstats.h"

namespace qvr::profile
{
void init()
{
    initCapture([](systems::Counts& counts)
    {
        if (svstatus::local().active)
            counts.edicts = dev_stats.edicts;
        box3d::profileCounts(counts.bodies, counts.awake, counts.contacts);
    });
}
} // namespace qvr::profile
