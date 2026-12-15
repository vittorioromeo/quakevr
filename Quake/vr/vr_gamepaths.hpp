#pragma once

namespace qvr::files
{
inline constexpr char vrGameDir[] = "quakevr";
[[nodiscard]] bool    gameDirAlreadyAdded(const char* game);
// Installation base containing quakevr, independent of the selected campaign or mounted mod.
[[nodiscard]] const char* quakeRoot(const char* dir = vrGameDir);
} // namespace qvr::files
