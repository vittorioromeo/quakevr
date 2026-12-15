#pragma once
#if defined(QVR_SERVER_TU) || defined(QVR_SHARED_TU)
    #error "Controller filters belong to the headset"
#endif
#include "vr_backend.hpp"

namespace qvr::timescale
{
// A hand as the slowed world has it, while it follows its controller: its place from the head (tracking space, metres)
// and its turn.
struct Follow
{
    glm::vec3 pos{0.f};
    glm::quat rot{1.f, 0.f, 0.f, 0.f};
    bool      on = false;
};

// The hands' followers, and the runtime clock slowed with the world (filterHands).
struct HandFilter
{
    int    owner{-1};
    Follow hand[HAND_COUNT];
    double behind      = 0.0;      // seconds the slowed runtime clock is behind the runtime's
    double lastRuntime = -1.0;     // the runtime clock at the last frame (< 0: none yet)
    float  lag[HAND_COUNT]{};      // metres each hand is behind its controller (vr_slowmo_probe)
    Pose   controller[HAND_COUNT]; // each controller's own pose, its velocities in the game's time (controllerPose)
    bool   controllerOn[HAND_COUNT]{};
};

// VR_BeginFrame, right after the tracking (and angvel::fix): in slow motion, the hands move with the slowed world.
// Each follows its controller, from the head (never slowed: walking, ducking and dodging carry the hands along), as the
// world's time allows, at most vr_timescale_hand_speed m/s and
// vr_timescale_hand_spin rad/s of the game's time (0: no limit), and their velocities are given in the game's time;
// the tracking's clock is slowed likewise (t.time). Nothing is changed at a time scale of 1 once the hands have caught
// up, nor while a menu is open (the hands are the controllers'), nor in Sandevistan. The head is never slowed.
// The headset owns the filter (vr_timescale_tracking.hpp).
void filterHands(TrackingState& t, HandFilter& filter, int owner);
} // namespace qvr::timescale
