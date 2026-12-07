#pragma once
// vr_flatpress_internal.hpp -- what vr_flatpress.cpp (see vr_flatpress.hpp) shares with its tests,
// vr_flatpress_test.cpp. Internal: included by those two alone. The reach's state and its helpers are defined in
// vr_flatpress.cpp; the tests' commands and their frames in vr_flatpress_test.cpp.
#include "vr_flathand.hpp"
#include "progs.h"
#include <glm/vec3.hpp>
#include <glm/mat3x3.hpp>
#include <glm/gtc/quaternion.hpp>

namespace qvr::flatpress::detail
{

struct Reach
{
    float         share{0.f}; // the pose's share, before its ease
    double        last{-1.0}; // cl.time of its last step
    int           hand{-1};   // the reaching hand (-1: none)
    flathand::Why why{flathand::Why::None};
    int           ent{0};           // the button reached for (its edict; 0: none)
    int           player{0};        // the player's edict reaching (claims)
    bool          want{false};      // a button is wanted this frame
    glm::vec3     lo{0.f}, hi{0.f}; // its box when last seen
    float         dist{0.f};        // the eye's distance to its nearest point
    float         angle{0.f};       // its middle off the view's middle, degrees
    glm::vec3     eye{0.f};         // the eye this frame (which face is the button's front)
    glm::vec3     target{0.f};      // the hand's place in the pose (full share)
    float         faceGap{0.f};     // the hand's place off the face (units; negative: past it)
    // flathandpress2: the palm aimed at the face's middle.
    glm::vec3 centre{0.f};   // the pressable face's middle (the face turned to the eye)
    glm::vec3 normal{0.f};   // ... its outward normal
    float     corr{0.f};     // the automatic correction along the face (units)
    float     autoErr{0.f};  // the palm off the face's middle along the face, before the manual offsets (units)
    float     finalErr{0.f}; // ... with them
    int limited{0}; // the limits that held the pose (bits: 1 the correction's most, 2 the reach, 4 the body's middle, 8 ahead)
    // flathandpress2: from one button to the next, blended (the pose's place off the shoulder and its turn).
    float     switchT{1.f}; // how far from the last button's pose to this one's (1: there)
    glm::vec3 fromRel{0.f}, lastRel{0.f};
    glm::mat3 fromRot{1.f}, lastRot{1.f};
    bool      lastValid{false}; // lastRel / lastRot are a pose's (the hand reaching)
    int       switches{0};      // buttons switched to while reaching
    // flathand3: strafing along a row of buttons (his flat note 2026-12-05).
    int       seen{0};         // the button looked at this frame (lookedAt's; 0: none)
    float     lostFor{0.f};    // seconds the button reached for has not been looked at (vr_flat_press_grace)
    int       graced{0};       // frames the grace kept a button
    bool      graceNow{false}; // the grace keeps it this frame (the pose held in the view)
    glm::vec3 viewRel{0.f};    // lastRel in the view's axes
    glm::mat3 viewRot{1.f};    // lastRot in the view's axes
    int   lostWhy{0}; // why the button reached for was not looked at (bits: 1 distance, 2 cone, 4 pressed, 8 hidden)
    float dt{0.f};    // this frame's step (s)
    float sideBlend{0.f}; // the pose's turn towards the button instead of backing along the face's normal (0..1)
    bool  glideValid{false};
    glm::vec3 glideRel{0.f}, glideVel{0.f}; // the hand's smoothed place off the shoulder, in the view's axes, and its speed
    glm::quat   glideRot{1.f, 0.f, 0.f, 0.f}; // its smoothed turn, in the view's axes
    float       waited{0.f};                  // seconds the last return waited for a two-handed grip (gripTakesBack)
    float       pushedBack{0.f}; // btnhand5: units the palm was pushed back out of the button's face this frame
    float       pushedMost{0.f}; // ... the most since the reach was last forgotten (vr_flatpress_report)
    int         aimYields{0};    // btnhand5: frames the reach gave its hand back to the aim (flathand::aimTakesBack)
    int         reaches{0};      // reaches started
    int         presses{0};      // buttons pressed while reached for
    int         pressHand{-3};   // the touch that fired the last of them (0 off, 1 main, 2 the body's)
    const char* why0{"none"};    // why the last reach's hand was the one
    // flatpressmp: a joining client's button, from the server's detection (QVR_SVC_FLATPRESS, parseReach): the edict
    // his hand reaches for (0: none) and its box. A func_button is a brush: the server never replicates it to the
    // client (SV_WriteEntitiesToClient sends edicts with a modelindex only), so the message carries the box, and apply
    // poses the hand towards it as towards any button.
    int       remoteEnt{0};
    glm::vec3 remoteLo{0.f}, remoteHi{0.f};
};
extern Reach rs; // seat-shared: flat play's button reach is seat 1's (the keyboard and mouse)

// The host's player (single player and the host; nullptr: none).
[[nodiscard]] edict_t* hostPlayer();

// Whether the reach runs: flat play, no headset, seat 1.
[[nodiscard]] bool running();

// The tests (vr_flatpress_test.cpp): their commands, their next steps each frame, and the buttons they watch.
void               testInit();
void               testFrame();
[[nodiscard]] bool testWatches(int buttonNum);
void               testFired(int buttonNum, int hand);

} // namespace qvr::flatpress::detail
