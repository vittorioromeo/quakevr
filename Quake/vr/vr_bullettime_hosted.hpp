// Single-player meter and gesture observations.
#pragma once
namespace qvr::bullettime
{
bool  readSpent(float& spent);
bool  writeSpent(float spent);
bool  keepsMeter();
float takeEarned();
float skillLevel();
bool  lastBlow(float& time);
void  includeRagdollHolds(bool (&held)[2]);
} // namespace qvr::bullettime
