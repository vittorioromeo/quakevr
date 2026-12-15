#pragma once
#include "vr_weapon_ids.h"
namespace qvr::toolact
{
enum class Op : int;
}

namespace qvr::toolgun
{
constexpr int             weaponId = WID_TOOLGUN;
[[nodiscard]] const char* toolName(int tool);
// (toolsync) The tools and the actions each submits (vr_toolact.hpp: its one sync path): toolOps fills `out` (up to
// `max`) and returns how many; every tool has a row (a static_assert counts them), vr_toolact_check checks each served.
[[nodiscard]] int toolCount();
int               toolOps(int tool, toolact::Op* out, int max);

// Why entry `i` is unavailable (the file missing, the rules it needs), "" when it is available: printed when its greyed
// tile is pressed, and by vr_toolgun_spawnlist.
[[nodiscard]] const char* spawnableUnavailableWhy(int i);
[[nodiscard]] bool        spawnableAvailable(int i); // AD support
[[nodiscard]] const char* spawnableSection(int i);
[[nodiscard]] const char* spawnableClass(int i); // AD support
[[nodiscard]] int         spawnableCount();
[[nodiscard]] const char* spawnableName(int i);
[[nodiscard]] const char* spawnableModel(int i);
[[nodiscard]] const char* spawnablePack(int i);
} // namespace qvr::toolgun
