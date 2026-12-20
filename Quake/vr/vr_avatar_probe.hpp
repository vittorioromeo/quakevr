// Listen-server observation for the avatar regression commands only.
#pragma once
namespace qvr::avatar::detail
{
struct Hull
{
    bool active{}, prone{}, crouched{}, back{};
};
[[nodiscard]] Hull probeHull(int seat);
} // namespace qvr::avatar::detail
