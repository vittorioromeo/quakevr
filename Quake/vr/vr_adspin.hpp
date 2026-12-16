#pragma once
// Animation layout shared by the model builder and playback.
namespace qvr::adweapons
{
constexpr int frameCount = 9; // the Quake VR weapons' (their animations' frame numbers stay in range)
// The Widowmaker's turning barrels (his third notes, 2026-10-19: a Gatling auto shotgun): their axis (y 0, z spinZ,
// along x), the barrels' centres spinR from it; spinPoses frames after the still ones, a whole turn (each barrel its
// own texels), spinStep degrees apart (the frames blended between: 0.7% in at the middle, unseen).
constexpr float spinZ = 6.8f, spinR = 2.f;
constexpr int   spinPoses = 27;
constexpr float spinStep  = 360.f / static_cast<float>(spinPoses);

constexpr const char* widowmakerName = "progs/v_shot3.mdl#vr";
[[nodiscard]] bool    usesWidowmakerArt();
} // namespace qvr::adweapons
