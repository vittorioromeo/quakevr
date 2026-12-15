#pragma once
#include "Zancle/String/String.hpp"

namespace qvr::mapinstall
{
// Identity of the package mounted over the campaign. Empty for the stock game.
[[nodiscard]] const za::String& active();
// Only applies to a map supplied by the mounted package.
[[nodiscard]] za::String activeMapMod(const char* map);
void                     setActive(const za::String& sha);
} // namespace qvr::mapinstall
