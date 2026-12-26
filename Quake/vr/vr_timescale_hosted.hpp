#pragma once
struct edict_s;
namespace qvr::timescale
{
// One process clock. The editor requests a rate, but only the simulation can grant live movement.
void advance(double dt, float target, float ramp, bool fullSpeedPlayer, bool paused, bool hostActive);
void setStudioPause(float scale);
#ifndef QVR_CLIENT_TU
[[nodiscard]] double requestedStudioSpeed();
[[nodiscard]] double playerOffset();
void                 advancePlayer(double world);
#endif
#ifdef QVR_SERVER_TU
void                 noteSpawn(const edict_s* ent);
void                 probeServer(int seat, double clientTime);
void                 probeEntity();
[[nodiscard]] double studioMoveSpeedup();
#endif
} // namespace qvr::timescale
