#pragma once
#include "vr_runsetup.hpp"

namespace qvr::presetcore
{
class Kind;
struct Row;
} // namespace qvr::presetcore

// Internal contract between run selection, save metadata and the live run.
namespace qvr::runsetup
{
inline constexpr int registryCount   = 19;
inline constexpr int startGunNothing = 3;
extern const Mutator registry[];
[[nodiscard]] int    cvarInt(const cvar_s& c);
[[nodiscard]] int    clampValue(const Mutator& m, int value);
// What the run's Style, Gore, Armed Humanoids and Smarter AI make of a preset's row (My Settings: the value kept, none
// kept the default).
[[nodiscard]] const char* chosenValue(presetcore::Kind& kind, const presetcore::Row& row);
bool                      parseRunLine(const char* text, int* values, bool* have, int& seed, bool& haveSeed);
struct SpawnReport
{
    int               presetSets{};
    int               spawns{};
    int               values[registryCount]{};
    [[nodiscard]] int value(int i) const
    {
        return i >= 0 && i < registryCount ? values[i] : -1;
    }
};
enum class Check
{
    Presets,
    Loadout
};
struct LocalRun
{
    void (*start)(Launch source);
    void (*end)();
    const SpawnReport* report;
    bool (*verify)(Check kind, float a, float b, float c);
};
void                          bind(const LocalRun& run);
[[nodiscard]] const LocalRun& session();
// Whether this game's own player (seat 1) has the Next Run panel in his map now: menu::nextRunPanelShown, bound once at
// startup. A dedicated server binds none: false.
void               bindPanel(bool (*shown)());
[[nodiscard]] bool panelShown();
} // namespace qvr::runsetup
