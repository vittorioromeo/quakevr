#pragma once
#include <glm/vec3.hpp>
#include <glm/mat3x3.hpp>

namespace qvr::avatar
{
struct Frame
{
    glm::vec3 pos{0.f};
    glm::mat3 rot{1.f}; // columns: along the bone (up the spine), side, forward
};

// The body as last posed (pose(), before the preview's move: where it is on the player), for the drawn body's collision
// proxies (vr_selfcollide.cpp): its joints in the world. Per hand (HAND_OFF, HAND_MAIN): the shoulder joint, the
// elbow and the wrist; per side (0 the body's left, 1 its right): the hip, the knee and the ankle (`legs`: the full
// body's, posed this frame). `m2w`: world units per metre of the modelled body. False when the body is not posed.
struct Skeleton
{
    float     m2w{1.f};
    glm::vec3 shoulder[2]{glm::vec3{0.f}, glm::vec3{0.f}};
    glm::vec3 elbow[2]{glm::vec3{0.f}, glm::vec3{0.f}};
    glm::vec3 wrist[2]{glm::vec3{0.f}, glm::vec3{0.f}};
    // (mantle4) the hand bone's way as posed (along it, the wrist to the knuckles): the wrist's bend against the forearm
    glm::vec3 handAxis[2]{glm::vec3{0.f}, glm::vec3{0.f}};
    bool      legs{false};
    glm::vec3 hip[2]{glm::vec3{0.f}, glm::vec3{0.f}};
    glm::vec3 knee[2]{glm::vec3{0.f}, glm::vec3{0.f}};
    glm::vec3 ankle[2]{glm::vec3{0.f}, glm::vec3{0.f}};
    glm::vec3 toe[2]{glm::vec3{0.f}, glm::vec3{0.f}}; // the foot's tip, as posed (the bloody footprints' way and length)
    float sole[2]{0.f, 0.f};                          // the ankle's height over the sole, world units
    unsigned steps[2]{0u, 0u}; // each foot's touchdowns so far: the walk's swings ending, the standing steps (counting up)
    glm::vec3 head{0.f};       // the head it was posed under (hands::State::head)
    glm::vec3 headJoint{0.f}; // the head bone as posed (the skull's base)
    glm::vec3 headEye{0.f}; // the drawn head's eyes, seen from outside (the head bone turned: vr_body_eye_forward / _up)
    glm::vec3 pelvis{0.f};  // the pelvis as posed
    Frame pelvisFrame, chestFrame; // the pelvis's and the chest's bones as posed (Torso's: what carries the holsters)
    // (vrbody) Another headset player's copy: the same with his Holsters and Pouches Follow the Sway share of the
    // motion and his hands (gearPoint: his gear here goes where his own client has it); `gearSteady` false: none.
    Frame     pelvisSteady, chestSteady;
    glm::vec3 gearHand[2]{};
    bool      gearSteady{false};
    Frame     headFrame; // the head bone as posed (the hit shape's head: vr_playerhit.cpp)
};
} // namespace qvr::avatar
