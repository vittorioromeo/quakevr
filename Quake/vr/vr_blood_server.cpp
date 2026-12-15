#include "vr_damage_source.hpp"
#include "vr_api_proto.h"
#include "vr_protocol.hpp"
#include "vr_progs.hpp"
namespace qvr::blood
{
namespace
{
const edict_t* neutralInflictor(const edict_t* player)
{
    const auto& vm = sv.qcvm;
    if (!player || !vm.edicts || vm.edict_size <= 0)
        return nullptr;
    const auto valid = [&](int ref)
    { return ref >= 0 && ref % vm.edict_size == 0 && ref / vm.edict_size < vm.num_edicts; };
    if (!valid(player->v.dmg_inflictor))
        return nullptr;
    const auto* source = SAVE_PROG_TO_EDICT((&vm), player->v.dmg_inflictor);
    return source == vm.edicts || source == player ||
                   (valid(source->v.owner) && SAVE_PROG_TO_EDICT((&vm), source->v.owner) == player)
               ? source
               : nullptr;
}
} // namespace
bool hostedNeutralSource(int seat, int viewEntity, glm::vec3& centre)
{
    const auto* player = progs::loopbackPlayer(seat);
    if (!player || progs::clientSlot(player) + 1 != viewEntity)
        return false;
    const auto* source = neutralInflictor(player);
    if (!source)
        return false;
    for (int i = 0; i < 3; ++i)
        centre[i] = source->v.origin[i] + 0.5f * (source->v.mins[i] + source->v.maxs[i]);
    return true;
}
// The server's side: damage by the world, by the player himself or by what he owns (his missiles) says where its
// blood comes from as his own origin (no direction), which a remote client can't tell from svc_damage's point (the
// world's bounds' middle: a random side).
extern "C" void VR_WriteDamageFrom(sizebuf_t* msg, edict_t* ent)
{
    if (!msg || !neutralInflictor(ent))
        return;
    MSG_WriteByte(msg, protocol::svc_quakevr);
    MSG_WriteByte(msg, protocol::QVR_SVC_DAMAGEFROM);
    for (int i = 0; i < 3; ++i)
        MSG_WriteCoord(msg, ent->v.origin[i], sv.protocolflags);
}
} // namespace qvr::blood
