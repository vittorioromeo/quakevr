#include "vr_local_motion.hpp"
#include "vr_local_sink.hpp"
#include "sys.h"

namespace qvr::localmotion
{
namespace
{
seat::LocalSink<Host> localPlayers;
}
void attachHost(const Host& source)
{
    localPlayers.attach(source);
}
const Host& host()
{
    const Host* api = localPlayers.get();
    if (!api)
        Sys_Error("Local movement queried before server initialization");
    return *api;
}
} // namespace qvr::localmotion
