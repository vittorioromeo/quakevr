// Listen-server observation for the avatar regression commands only.
#pragma once
namespace qvr::avatar::detail
{
struct Hull
{
    bool active{}, prone{}, crouched{}, back{};
};
[[nodiscard]] Hull probeSlotHull(int slot);
} // namespace qvr::avatar::detail
