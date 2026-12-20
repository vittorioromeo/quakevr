#pragma once
#include "vr_flatkick_pose.hpp"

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
void spotTestFrame(const TestView& input, int& drawnLines);

struct Marker
{
    Spot      spot{};
    glm::vec3 aim{};
    bool      hasAim{};
};
bool sampleMarker(DebugLook input, Marker& out);
int  drawMarker(const Marker& marker);

struct Host
{
    void (&sampleAim)(int seat, float yaw, float pitch, pose::Kick&);
    Contact (&contact)(int seat, int actor, const glm::vec3& from, const glm::vec3& to, float radius);
    int (&holdMeets)(int seat, float yaw, float aimRel, const VrKick&);
    bool (&holdLanding)(int seat);
    float (&groundBelow)(int seat, float& fall);
    // Debug tools and the VR, desktop and split-seat tests.
    bool (&ready)(int seat);
    void (&testFrame)(const TestView&);
    void (&testShots)(const TestView&);
    void (&startKickTest)(int seat);
    void (&startHitTest)(int seat);
    void (&spotPrint)(const char*, DebugLook);
    void (&aimHeights)(DebugLook);
    bool (&sampleMarker)(DebugLook, Marker&);
    const GameReport& (*lastKick)();
    const StompReport& (*lastStomp)();
};
} // namespace qvr::flatkick
