#pragma once
#include "Zancle/String/String.hpp"

namespace qvr::mapinstall
{
// Identity of the package mounted over the campaign. Empty for the stock game.
[[nodiscard]] const za::String& active();
void                            setActive(const za::String& sha);
} // namespace qvr::mapinstall
