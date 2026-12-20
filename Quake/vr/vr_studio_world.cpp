#include "vr_studio_world.hpp"
#include "vr_map_authority.h"
#include "vr_local_sink.hpp"

namespace qvr::studio
{
namespace
{
seat::LocalSink<World> localWorld;
}
void install(const World& world)
{
    localWorld.attach(world);
}
const World* local()
{
    return VR_HostsWorld() ? localWorld.get() : nullptr;
}
} // namespace qvr::studio
