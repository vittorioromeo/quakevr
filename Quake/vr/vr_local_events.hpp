#pragma once
struct cvar_s;
namespace qvr::localEvents
{
// Process-wide observers of synchronous writes. Only interactive hosts attach them.
struct Observers
{
    void (*prepareSetting)(cvar_s*);
    void (*settingChanged)(cvar_s*, const char*);
    void (*testRun)(const char*);
    void (*testReset)();
    void (*testPrint)(const char*);
    void (*migrateCalibration)();
    void (*firstStartForGpu)();
    void (*endCalibrationPreview)();
    void (*armourChanged)();
    void (*rigsChanged)();
    void (*mapSpawned)(const char*);
};
void attach(const Observers& observers);
void testRun(const char* scenario);
void testReset();
void testPrint(const char* text);
void migrateCalibration();
void firstStartForGpu();
void endCalibrationPreview();
void armourChanged();
void modelsReloaded();
void rigsChanged();
void mapSpawned(const char* map);
} // namespace qvr::localEvents
