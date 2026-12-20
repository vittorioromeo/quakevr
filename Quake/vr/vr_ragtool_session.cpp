#include "vr_ragtool_session.hpp"
#include "vr_ragtool.hpp"
#include "vr_toolgun_catalog.hpp"
#include "vr_local_sink.hpp"

namespace qvr::ragtool
{
namespace
{
seat::LocalSink<Workbench> localWorkbench;
const Panel*               panel()
{
    const auto* w = localWorkbench.get();
    return w ? w->panel : nullptr;
}
} // namespace
void install(const Workbench& local)
{
    localWorkbench.attach(local);
}
const Workbench* workbench()
{
    return localWorkbench.get();
}

bool active()
{
    const auto* p = panel();
    return p && p->on;
}
bool owns(int seat)
{
    const auto* p = panel();
    return p && p->on && p->seat == seat;
}
int modelCount()
{
    const auto* p = panel();
    return p && p->listed ? p->modelCount : 0;
}
int modelsListed()
{
    const auto* p = panel();
    return p ? p->listings : 0;
}
const char* modelLabel(int i)
{
    const auto* p = panel();
    return p && i >= 0 && i < p->modelCount ? toolgun::spawnableName(p->models[static_cast<za::SizeT>(i)]) : "?";
}
const char* statusLine()
{
    const auto* w = workbench();
    return w ? w->status() : "";
}
} // namespace qvr::ragtool
