#pragma once
#include "Zancle/String/String.hpp"
#include "Zancle/String/StringView.hpp"
namespace qvr::menu
{
[[nodiscard]] za::String expandPaths(za::StringView text, int width, int* missing);
}
