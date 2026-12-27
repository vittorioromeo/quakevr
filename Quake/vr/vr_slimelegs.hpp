#pragma once
#include <glm/vec3.hpp>
namespace qvr
{
struct VrLegs;
}
namespace qvr::bodytrack
{
struct Trunk;
struct FootAxes;
} // namespace qvr::bodytrack
namespace qvr::slimelegs
{
void        init();
const char* status(int);
// A value snapshot for the asynchronous motion writer. Vectors are in
// headset yaw space, independent of map position and artificial turns.
struct Capture
{
    struct Limb
    {
        glm::vec3 thigh{}, shin{}, ankle{}, filtered{}, velocity{}, toes{};
        bool      armed{};
        float     peak{}, descent{};
    } legs[2];
    bool  live{}, aligned{}, allowed{}, contacts{};
    int   mode{}, sequence{}, impulse{}, striker{};
    float stamp{}, age{}, drop{}, clock{}, speed{}, reach{}, sweep{}, smooth{}, ahead{}, stretch{}, power{};
};
void capture(Capture& out);
int  pendingImpulse();
// Physical Kicks is on and the legs are tracked now (aligned, samples coming in): never a flat-screen seat's.
[[nodiscard]] bool kicking();
// Once per VR input frame. Returns a stock attack impulse or zero.
int frame(bool interactive, bool allowed, float headYaw, float turnYaw, float drop);
int sample(glm::vec3& push, glm::vec3& foot);
// The drawn legs that push things and press buttons now (Foot Contacts; through a strike without it too), from
// `origin`; the body was drawn `shift` ago (view::netDrawnShift).
void                contacts(VrLegs& out, const glm::vec3& origin, const glm::vec3& shift);
bodytrack::Trunk    torso();
bodytrack::FootAxes leg(
    int              side,
    const glm::vec3& hip,
    float            thigh,
    float            shin,
    float            floor,
    float            gait,
    float            keep,
    glm::vec3&       foot,
    glm::vec3&       knee);
} // namespace qvr::slimelegs
