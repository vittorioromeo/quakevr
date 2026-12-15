// Server observations for the mixed headset and desktop test.
#include "glm/vec2.hpp"
#include "vr_seat_observations.hpp"
#include "vr_progs.hpp"
#include "vr_toolact.hpp"
#include "vr_move.hpp"
#include "vr_server.hpp"
#include "vr_box3d.hpp"
#include "vr_hand.hpp"
#include <glm/geometric.hpp>
#include "Zancle/Math/Abs.hpp"
namespace qvr::seatobs
{
bool toolsUse(int seat)
{
    const auto*              expected = progs::loopbackPlayer(seat);
    const toolact::HostScope host{seat};
    return expected && expected == toolact::actor();
}
bool spawnPickup(const glm::vec3& at)
{
    return box3d::spawnClass("weapon_nailgun", at, glm::vec3{0.f}) != nullptr;
}
float forwardMove(int seat)
{
    const int slot = seat::serverSlot(seat);
    return slot >= 0 ? svs.clients[slot].cmd.forwardmove : 0.f;
}
float movement(int seat)
{
    const int slot = qvr::seat::serverSlot(seat);
    if (slot < 0)
        return 0.f;
    const auto& c = svs.clients[slot].cmd;
    return za::abs(c.forwardmove) + za::abs(c.sidemove) + za::abs(c.upmove);
}
float speed(int seat)
{
    auto* p = progs::loopbackPlayer(seat);
    return p ? glm::length(glm::vec2{p->v.velocity[0], p->v.velocity[1]}) : 0.f;
}
// The rounds in the magazine of the gun in a player's main hand (its weapon record's wi_clip; -1: none)
[[nodiscard]] int clip(int seat)
{
    auto*                      p  = progs::loopbackPlayer(seat);
    const progs::FieldOffsets& pf = progs::fields();
    if (!p || pf.weaponinst < 0 || pf.wi_clip < 0)
    {
        return -1;
    }
    const int   ref = progs::fieldInt(p, pf.weaponinst);
    const auto& vm  = sv.qcvm;
    if (ref <= 0 || vm.edict_size <= 0 || ref % vm.edict_size || ref / vm.edict_size >= vm.num_edicts)
        return -1;
    auto* inst = reinterpret_cast<edict_t*>(reinterpret_cast<byte*>(vm.edicts) + ref);
    return inst && !inst->free ? static_cast<int>(progs::fieldFloatOr(inst, pf.wi_clip, -1.f)) : -1;
}

// (flatseatleak) seat 2's move as the server has it: its usercmd and its VR move, positions from its origin (false: none)
[[nodiscard]] bool deskMove(int seat, float (&out)[deskFields])
{
    edict_t*      p    = progs::loopbackPlayer(seat);
    const int     slot = qvr::seat::serverSlot(seat);
    const VrMove* m    = p ? server::clientMove(p) : nullptr;
    if (!m || slot < 0)
    {
        return false;
    }
    const usercmd_t& c = svs.clients[slot].cmd;
    const glm::vec3  o{p->v.origin[0], p->v.origin[1], p->v.origin[2]};
    int              i    = 0;
    const auto       put3 = [&](const glm::vec3& v)
    {
        out[i++] = v.x;
        out[i++] = v.y;
        out[i++] = v.z;
    };
    put3({c.forwardmove, c.sidemove, c.upmove});
    put3({c.viewangles[0], c.viewangles[1], c.viewangles[2]});
    put3(m->headAngles);
    out[i++] = m->vrYaw;
    put3(m->hands[HAND_OFF].pos - o);
    put3(m->hands[HAND_MAIN].pos - o);
    put3(m->hands[HAND_OFF].rot);
    put3(m->hands[HAND_MAIN].rot);
    out[i++] = static_cast<float>(m->vrBits0);
    out[i++] = static_cast<float>(m->buttons);
    put3(m->headPos - o);
    put3(m->drawn[HAND_OFF].handOrigin - o);
    put3(m->drawn[HAND_MAIN].handOrigin - o);
    out[i++] = m->body.yaw;
    out[i++] = m->body.headHeight;
    out[i++] = o.x;
    out[i++] = o.y;
    out[i++] = o.z;
    out[i++] = p->v.view_ofs[2];
    return i == deskFields;
}

} // namespace qvr::seatobs
