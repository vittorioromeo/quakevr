#include "vr_goresound.hpp"
#include "vr_progs.hpp"
#include "vr_shared_world.hpp"
#include "cvars/vr_cvars_gore.hpp"
#include "vr_protocol.hpp"
#include "vr_api_proto.h"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Container/Vector.hpp"
namespace qvr::goresound
{
namespace
{

// Server: a ragdoll's squelch at most every squelchEvery s per body.
constexpr double squelchEvery = 1.0;
struct SquelchState
{
    za::Vector<double> last; // per edict, when its last squelch was sent (-1: none)
};
seat::SharedWorld<SquelchState, seat::Replication::Authoritative> squelches{"gore sound limits"};
[[nodiscard]] bool                                                serverOn()
{
    return vr_gore.value > 0.f && vr_gore_sound.value > 0.f;
}


} // namespace
bool send(Kind kind, int ent, const float* at, float strength)
{
    const int k = static_cast<int>(kind);
    if (k < 0 || k >= kindCount || !serverOn() || sv.state != ss_active || !sv.active ||
        sv.datagram.cursize > MAX_DATAGRAM - 24)
    {
        return false;
    }
    if (kind == Kind::Squelch && ent >= 0 && ent < 65536)
    {
        auto& last = squelches.get().last;
        if (ent >= static_cast<int>(last.size()))
        {
            last.resize(static_cast<za::SizeT>(ent) + 1, -1.0);
        }
        double& then = last[static_cast<za::SizeT>(ent)];
        if (then >= 0.0 && then <= sv.qcvm.time && sv.qcvm.time - then < squelchEvery)
        {
            return false;
        }
        then = sv.qcvm.time;
    }
    MSG_WriteByte(&sv.datagram, protocol::svc_quakevr);
    MSG_WriteByte(&sv.datagram, protocol::QVR_SVC_GORESOUND);
    MSG_WriteByte(&sv.datagram, k);
    MSG_WriteShort(&sv.datagram, za::clamp(ent, 0, 32767));
    for (int i = 0; i < 3; i++)
    {
        MSG_WriteCoord(&sv.datagram, at[i], sv.protocolflags);
    }
    MSG_WriteByte(&sv.datagram, za::clamp(static_cast<int>(strength * 255.f + 0.5f), 0, 255));
    VR_BroadcastMessageEnd(); // a boundary (vr_server.cpp)
    return true;
}

void onEdictFreed(int num)
{
    auto& last = squelches.get().last;
    if (num > 0 && num < static_cast<int>(last.size()))
    {
        last[static_cast<za::SizeT>(num)] = -1.0;
    }
}

} // namespace qvr::goresound
