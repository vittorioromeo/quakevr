// vr_agcam.hpp -- vr_agcam: a flat-screen debug camera round the nearest armed humanoid (vr_agcam.cpp).
#pragma once

namespace qvr
{
class SeatCtx;
}

namespace qvr::agcam
{
// The view `eye`, `angles` (floats: 3 each) put at the camera; false (no armed humanoid, not flat-screen): left as it was.
bool view(const SeatCtx& ctx, float* eye, float* angles);
} // namespace qvr::agcam
