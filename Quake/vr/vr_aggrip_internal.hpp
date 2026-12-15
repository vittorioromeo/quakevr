#pragma once
namespace qvr::aggrip
{
void                      registerSettingsCommands();
[[nodiscard]] const char* slotId(int slot);
[[nodiscard]] const char* handName(int hand);
[[nodiscard]] bool        isAdKind(int kind);
} // namespace qvr::aggrip
