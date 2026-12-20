#include "vr_prepare_hosted.hpp"
#include "vr_local_sink.hpp"
#include "sys.h"

namespace qvr::prepare
{
namespace
{
seat::LocalSink<const CacheJobs*> cacheJobs;
}
void attach(const CacheJobs& api)
{
    cacheJobs.attach(&api);
}
const CacheJobs& jobs()
{
    const auto* api = cacheJobs.get();
    if (!api)
        Sys_Error("Preparation requested before server initialization");
    return **api;
}
} // namespace qvr::prepare
