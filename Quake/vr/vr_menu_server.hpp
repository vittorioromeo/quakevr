// Values for menu rows, always scoped to the menu owner's loopback for player data.
#pragma once
namespace qvr::menuserver
{
[[nodiscard]] bool monsterHunting();
[[nodiscard]] bool cheatEnabled(int seat, const char* command);
[[nodiscard]] bool stationaryInput(int seat);
[[nodiscard]] bool noMonsters();
[[nodiscard]] bool deathmatchGame();
[[nodiscard]] bool allLocal();
[[nodiscard]] bool qcTestsPresent();
} // namespace qvr::menuserver
