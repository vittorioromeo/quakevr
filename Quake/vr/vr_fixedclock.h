#pragma once

// Process test clock, used by both local and dedicated hosts outside recorded playback.
#ifdef __cplusplus
    #include "Zancle/Base/IntTypes.hpp"
namespace qvr::fixedclock
{
inline constexpr double tick = 1.0 / 72.0;
[[nodiscard]] double    jitter(za::U64 frame, double amount);
[[nodiscard]] double    displayTime();
} // namespace qvr::fixedclock
extern "C"
{
#endif
    double VR_FixedFrameTime(double elapsed);
    double VR_StartFixedClock(void);
    int    VR_FixedServerFrame(double* frameTime);
#ifdef __cplusplus
}
#endif
