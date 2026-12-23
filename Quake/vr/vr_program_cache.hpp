#pragma once
#include "Zancle/Base/SizeT.hpp"
namespace qvr::diskcache
{
void                    finishProgramWrites();
[[nodiscard]] za::SizeT programPackBytes(); // vr_memstats
} // namespace qvr::diskcache
