#pragma once

#include "vr_mem.hpp"

namespace qvr::mem
{
// Game assets keyed by model or content name only. All seats use the same mounted files.
// Derived models can retain pointers across map changes, never across game directory changes or emptied model slots.
template <class T>
class AssetCache final : public detail::Set<T>
{
public:
    explicit AssetCache(const char* name, unsigned alsoClearOn = 0) noexcept :
        detail::Set<T>(name, Kind::Cache, GameDirChange | ModelSlots | alsoClearOn)
    {
    }
};
} // namespace qvr::mem
