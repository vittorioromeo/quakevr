#pragma once
namespace qvr::toolgun
{
// Why entry `i` is unavailable (the file missing, the rules it needs), "" when it is available: printed when its greyed
// tile is pressed, and by vr_toolgun_spawnlist.
[[nodiscard]] const char* spawnableUnavailableWhy(int i);
[[nodiscard]] bool        spawnableAvailable(int i); // AD support
[[nodiscard]] const char* spawnableSection(int i);
[[nodiscard]] const char* spawnableClass(int i); // AD support
[[nodiscard]] int         spawnableCount();
[[nodiscard]] const char* spawnableName(int i);
} // namespace qvr::toolgun
