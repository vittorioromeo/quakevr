#pragma once
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/String/String.hpp"
#include "Zancle/String/StringView.hpp"

namespace qvr::relight::detail
{
[[nodiscard]] za::String sourceId(const unsigned char* data, za::SizeT size);
[[nodiscard]] bool       noteHasSource(za::StringView note, const za::String& id);
} // namespace qvr::relight::detail
