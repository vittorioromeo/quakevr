#pragma once
namespace qvr::timescale
{
void                 advance(double dt, float target, float ramp, bool fullSpeedPlayer, bool paused);
void                 probeServer(int seat, double clientTime);
void                 probeEntity();
void                 resetOffset();
void                 setStudioPause(float scale);
[[nodiscard]] double studioMoveSpeedup();
} // namespace qvr::timescale
