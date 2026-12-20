#include "vr_scenario.hpp"
#include "vr_scenario_view.hpp"
#include "vr_local_sink.hpp"

namespace qvr::scenario
{
namespace
{
seat::LocalSink<Runner> localRunner;
}
void install(const Runner& host)
{
    localRunner.attach(host);
}
const Runner* runner()
{
    return localRunner.get();
}
const char* current()
{
    const Runner* r = runner();
    return r && r->status->phase != Idle ? r->status->id : "";
}
bool active()
{
    const Runner* r = runner();
    return r && r->status->phase == Active;
}
} // namespace qvr::scenario
