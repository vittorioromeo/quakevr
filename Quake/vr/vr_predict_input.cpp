#include "vr_predict_internal.hpp"
#include "vr_move_limits.hpp"
#include "vr_protocol.hpp"
#include "common.h"

namespace qvr::predict
{
namespace
{
constexpr float moveMost = 0.1f; // a move's time at most, seconds
} // namespace

pmove::Input inputOf(const netmove::WireMove& m, float upm)
{
    pmove::Input in;
    in.dt      = static_cast<double>(m.frameTime > 0.f ? (m.frameTime < moveMost ? m.frameTime : moveMost) : 0.f);
    in.forward = static_cast<float>(m.forward);
    in.side    = static_cast<float>(m.side);
    in.up      = static_cast<float>(m.up);
    for (int i = 0; i < 3; i++)
    {
        in.steer[i]     = m.vr.headAngles[i];
        in.view[i]      = m.viewAngles[i];
        in.roomscale[i] = m.vr.roomscaleMove[i];
    }
    in.jump = (m.buttons & 2) != 0;
    for (int h = 0; h < 2; h++)
    {
        // (the integers sent: the server's exactly; bounded as the server bounds them, vr_moveguard.hpp)
        const glm::vec3 rel = moveguard::relative(m.vr.hands[h].pos, m.vr.origin, upm);
        in.hands[h][0]      = rel.x;
        in.hands[h][1]      = rel.y;
        in.hands[h][2]      = rel.z;
    }
    in.grabs = ((m.vr.vrBits0 & (1 << 1)) ? 1 : 0) | ((m.vr.vrBits0 & (1 << 3)) ? 2 : 0); // (vr_climb.cpp's grabBit)
    const glm::vec3 head = moveguard::relative(m.vr.headPos, m.vr.origin, upm);           // (as the hands)
    in.headZ             = head.z;
    for (int h = 0; h < 2; h++) // (a hold's take, B8j part 2: the same numbers on the server and in his replay)
    {
        const glm::vec3 tracked  = moveguard::relative(m.vr.hands[h].tracked, m.vr.origin, upm);
        const glm::vec3 throwVel = moveguard::speed(m.vr.hands[h].throwVel);
        const glm::vec3 handVel  = moveguard::speed(m.vr.hands[h].vel);
        for (int i = 0; i < 3; i++)
        {
            in.tracked[h][i]  = tracked[i];
            in.throwVel[h][i] = throwVel[i];
            in.handVel[h][i]  = handVel[i]; // (the water climb's pull, B8j part 3)
        }
        in.hotspots[h] = m.vr.hotspots[h];
    }
    for (int i = 0; i < 3; i++)
    {
        in.head[i] = head[i];
    }
    in.buttons = m.vr.buttons;
    in.reels   = (m.vr.buttons & protocol::QVR_BUTTON_OFFHANDSECONDARY ? 1 : 0) |
                 (m.vr.buttons & protocol::QVR_BUTTON_MAINHANDSECONDARY ? 2 : 0); // (the grapple's reel, B8j part 4)
    in.slide   = (m.vr.vrBits0 & protocol::moveSlideBit) != 0;                    // flat crouch uses the same bit
    return in;
}


} // namespace qvr::predict
