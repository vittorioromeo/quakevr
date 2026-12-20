#include "vr_pose_hosts.hpp"
#include "vr_local_sink.hpp"
#include "sys.h"

namespace qvr::localpose
{
namespace
{
seat::LocalSink<const Hosts*> poseHosts;
}
void attach(const Hosts& api)
{
    poseHosts.attach(&api);
}
const Hosts& host()
{
    const auto* api = poseHosts.get();
    if (!api)
        Sys_Error("Pose operations unavailable before host initialization");
    return **api;
}
} // namespace qvr::localpose
