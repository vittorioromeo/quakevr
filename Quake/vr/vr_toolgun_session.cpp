// Process-lifetime bindings. No queued local requests and no per-seat state.
#include "vr_toolgun_session.hpp"
#include "vr_toolact_local.hpp"
#include "vr_local_sink.hpp"
#include "vr_map_authority.h"

namespace qvr::toolact
{
namespace
{
seat::LocalSink<View>      localView;
seat::LocalSink<Transport> localTransport;
} // namespace
void attach(const View& v)
{
    localView.attach(v);
}
const View* view()
{
    return localView.get();
}
void installTransport(const Transport& t)
{
    localTransport.attach(t);
}
const Transport* transport()
{
    return localTransport.get();
}
bool hosting()
{
    const Transport* t = transport();
    return t && t->hosting();
}
} // namespace qvr::toolact
namespace qvr::toolgun::local
{
namespace
{
struct LocalTools
{
    Queries     world;
    Diagnostics tests;
};
seat::LocalSink<LocalTools> localTools;
} // namespace
void install(const Queries& q, const Diagnostics& tests)
{
    localTools.attach({q, tests});
}
const Queries& queries()
{
    return localTools.get()->world;
}
const Diagnostics& diagnostics()
{
    return localTools.get()->tests;
}
} // namespace qvr::toolgun::local
namespace qvr::toolgun::armed
{
void refresh()
{
    if (VR_HostsWorld())
        local::queries().refreshRoster();
}
const char* weaponModel(int code)
{
    return VR_HostsWorld() ? local::queries().weaponModel(code) : "";
}
} // namespace qvr::toolgun::armed
