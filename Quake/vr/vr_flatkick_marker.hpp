#pragma once
#include "vr_flatkick.hpp"

namespace qvr::flatkick
{
inline constexpr float sweepAlong = 2.f;
inline constexpr int   sweepSteps = 3;
struct DebugLook
{
    int   seat;
    float yaw, pitch;
};


// press(): the kick's spot printed (vr_flat_kick_debug).
void spotPrint(const char* from, DebugLook input);
void aimHeights(DebugLook input);
// vr_flat_kick_spot_test (vr_flatkick_spot.cpp): its command; its step once a frame (from frame()).
void spotTestInit();
void spotTestFrame(TestView input, bool kicking, int& drawnLines);

struct Marker
{
    Spot      spot{};
    glm::vec3 aim{};
    bool      hasAim{};
};
bool sampleMarker(DebugLook input, Marker& out);
int  drawMarker(const Marker& marker);
} // namespace qvr::flatkick
