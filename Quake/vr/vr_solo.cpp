#include "vr_solo.hpp"
#include "vr_local_sink.hpp"
#include "sys.h"
namespace qvr::solo
{
namespace
{
seat::LocalSink<const Session*> campaign;
}
void attach(const Session& api)
{
    campaign.attach(&api);
}
const Session& session()
{
    auto* api = campaign.get();
    if (!api)
        Sys_Error("Campaign state queried before host initialization");
    return **api;
}
} // namespace qvr::solo
