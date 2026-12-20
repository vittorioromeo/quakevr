#include "vr_setup_hosted.hpp"
#include "vr_map_authority.h"
#include "vr_local_sink.hpp"
namespace qvr::mapui
{
namespace
{
seat::LocalSink<Queries> source;
}
void install(const Queries& queries)
{
    source.attach(queries);
}
const Queries* local()
{
    return VR_HostsWorld() ? source.get() : nullptr;
}
} // namespace qvr::mapui
