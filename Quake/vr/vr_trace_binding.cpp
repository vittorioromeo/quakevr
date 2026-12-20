#include "vr_trace_hosted.hpp"
#include "vr_local_sink.hpp"
#include "sys.h"

namespace qvr::worldtrace
{
namespace
{
seat::LocalSink<Host> localTraces;
}
void attachHost(const Host& source)
{
    localTraces.attach(source);
}
const Host& host()
{
    const Host* api = localTraces.get();
    if (!api)
    {
        Sys_Error("Local trace requested before server initialization");
    }
    return *api;
}
} // namespace qvr::worldtrace
