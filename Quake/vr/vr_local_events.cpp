#include "vr_local_events.hpp"
#include "vr_local_sink.hpp"
#include "vr_api_runtime.h"

namespace qvr::localEvents
{
namespace
{
seat::LocalSink<Observers> observers;
}

void attach(const Observers& callbacks)
{
    observers.attach(callbacks);
}

void testRun(const char* scenario)
{
    if (const auto* view = observers.get())
        view->testRun(scenario);
}

void testReset()
{
    if (const auto* view = observers.get())
        view->testReset();
}

void testPrint(const char* text)
{
    if (const auto* view = observers.get())
        view->testPrint(text);
}
} // namespace qvr::localEvents

extern "C" void VR_PrepareSetting(cvar_s* var)
{
    if (const auto* view = qvr::localEvents::observers.get())
        view->prepareSetting(var);
}

extern "C" void VR_NoteCvarChanging(cvar_s* var, const char* value)
{
    if (const auto* view = qvr::localEvents::observers.get())
        view->settingChanged(var, value);
}
