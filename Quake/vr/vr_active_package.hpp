#pragma once
#include "Zancle/String/String.hpp"

namespace qvr::mapinstall
{
// Identity of the package mounted over the campaign. Empty for the stock game.
[[nodiscard]] const za::String& active();
// Only applies to a map supplied by the mounted package.
[[nodiscard]] za::String activeMapMod(const char* map);
void                     setActive(const za::String& sha);
// vr_gamedir.cpp, while it adds quakevr: the active package's folder added to the search path (under quakevr).
void mountActive();
// VR_SkipSearchPath: a package's folder skipped while the stock game alone is asked (packageFor).
[[nodiscard]] bool skipSearchPath(const char* path);
} // namespace qvr::mapinstall
