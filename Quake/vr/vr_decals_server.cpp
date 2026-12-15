#include "vr_progs.hpp"
#include "vr_decals.hpp"
#include "vr_api_proto.h"
#include "vr_protocol.hpp"
#include "tunables/vr_tunables_misc_d.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Pow.hpp"
namespace qvr::decals
{
void propHit(const glm::vec3& at, const glm::vec3& normal, float speed, float mass)
{
    const float least = vr_decal_melee_prop_speed.value;
    if (least <= 0.f || speed < least || !sv.active || sv.datagram.cursize > MAX_DATAGRAM - 24)
    {
        return;
    }
    // As a blow's damage: 20 for a 10 kg crate at 10 m/s, with the speed and the weight's cube root.
    const float damage = 20.f * (speed / 10.f) * za::clamp(za::pow(za::max(mass, 0.1f) / 10.f, 1.f / 3.f), 0.5f, 1.6f);
    MSG_WriteByte(&sv.datagram, protocol::svc_quakevr);
    MSG_WriteByte(&sv.datagram, protocol::QVR_SVC_PARTICLE2);
    for (int i = 0; i < 3; i++)
    {
        MSG_WriteCoord(&sv.datagram, at[i] + normal[i] * 2.f, sv.protocolflags);
    }
    for (int i = 0; i < 3; i++)
    {
        MSG_WriteChar(&sv.datagram, CLAMP(-127, static_cast<int>(-normal[i] * 7.f * 16.f), 127));
    }
    MSG_WriteByte(&sv.datagram, EventMeleeMark);
    MSG_WriteShort(&sv.datagram, CLAMP(1, static_cast<int>(damage * 4.f + 0.5f), 999)); // (kind 0: a dent)
    VR_BroadcastMessageEnd();
}

} // namespace qvr::decals
