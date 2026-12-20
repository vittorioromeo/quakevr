#include "vr_mem.hpp"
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

void migrateCalibration()
{
    if (const auto* view = observers.get())
        view->migrateCalibration();
}

void firstStartForGpu()
{
    if (const auto* view = observers.get())
        view->firstStartForGpu();
}

void mapSpawned(const char* map)
{
    if (const auto* view = observers.get())
        view->mapSpawned(map);
}

void rigsChanged()
{
    if (const auto* view = observers.get())
        view->rigsChanged();
}

// A cached #armor mesh has no animation of its own. Drop the derived meshes with their bone mappings.
void modelsReloaded()
{
    armourChanged();
    mem::on(mem::ModelReload);
}

void armourChanged()
{
    if (const auto* view = observers.get())
        view->armourChanged();
}

void endCalibrationPreview()
{
    if (const auto* view = observers.get())
        view->endCalibrationPreview();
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
