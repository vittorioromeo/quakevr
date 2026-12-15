#pragma once
namespace qvr::mpavatar
{
inline constexpr int numCalFields = 87;
struct Calibration
{
    int                v[numCalFields]{};
    [[nodiscard]] bool operator==(const Calibration& o) const;
};

} // namespace qvr::mpavatar
