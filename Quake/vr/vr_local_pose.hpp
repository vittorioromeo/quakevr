#pragma once
#include "Zancle/Container/Vector.hpp"
#include <glm/fwd.hpp>
namespace qvr
{
struct VrLegs;
namespace heldpose
{
struct Placement;
}
namespace grip
{
struct HandFrame;
}
namespace gripfit
{
struct PlayerRig;
}
namespace mpavatar
{
struct Calibration;
struct Standing;
} // namespace mpavatar
namespace clientprefs
{
// An interactive host delivers measurements on the calling seat's tick.
// A remote client sends the same data in bounded commands.
struct Receiver
{
    bool (&publish)(int slot, const heldpose::Placement&, const mpavatar::Calibration&, bool flat, float interval, mpavatar::Standing);
    void (&fist)(int slot, int hand, const za::Vector<glm::vec4>&);
    void (&frame)(int slot, int hand, const grip::HandFrame&);
    void (&rig)(int slot, int hand, const gripfit::PlayerRig&);
    void (&legs)(int slot, const VrLegs&);
    void (&printDrawn)();
    void (&printPreferences)();
    void (&printAvatars)();
    void (&printCalibration)();
};
#if !defined(QVR_CLIENT_TU)
void attach(const Receiver&);
#endif
[[nodiscard]] const Receiver& localReceiver();
} // namespace clientprefs
} // namespace qvr
