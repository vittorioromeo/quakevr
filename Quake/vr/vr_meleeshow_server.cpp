#include "vr_meleeshow.hpp"
#include "vr_meleeshow_hosted.hpp"
#include "common.h"
#include "server.h"
#include "host.h"
#include "cmd.h"
#include "vr_api_core.h"
#include "vr_api_proto.h"
#include "vr_protocol.hpp"
#include "vr_shared_world.hpp"
#include "vr_connection.hpp"
#include "cvars/vr_cvars_enemy.hpp"
#include <stdlib.h>
using namespace qvr;
namespace
{
// Multiplayer (mparcs): the server's addFoe records of this frame, for the remote clients drawing them
// (VR_WriteMeleeArcs), and the slots whose player draws them ("vr_meleearcs_want 1").
struct FoeSend
{
    static constexpr int most = 32; // a frame's records (8 humanoids' two blades' grip and butt)
    struct Rec
    {
        int       ent  = 0;
        int       what = 0;
        bool      fast = false;
        glm::vec3 a{0.f};
        glm::vec3 b{0.f};
    };
    Rec recs[most];
    int count = 0; // this server frame's (serverFrameBegin empties them)
};
seat::SharedWorld<FoeSend, seat::Replication::Authoritative> frames{"melee arc frame"};
seat::PerConnection<bool, seat::Replication::Replicated>     subscriptions{"melee arc request"};
// "vr_meleearcs_want <0 | 1>": a remote client draws the armed humanoids' swings (his vr_enemy_melee_arc_show), on the server.
void foesWant_f()
{
    if (cmd_source != src_client || !sv.active || !host_client || Cmd_Argc() != 2)
    {
        return;
    }
    const int slot = static_cast<int>(host_client - svs.clients);
    if (slot >= 0 && slot < MAX_SCOREBOARD)
    {
        subscriptions.get(slot) = atoi(Cmd_Argv(1)) != 0;
    }
}

} // namespace
void qvr::meleeshow::addFoe(int ent, int what, const glm::vec3& a, const glm::vec3& b, float v)
{
    auto& foeSend = frames.get();
    if (ent > 0 && sv.active && remoteWanted())
    {
        // (this frame's records for the remote clients drawing them: VR_WriteMeleeArcs)
        if (foeSend.count < FoeSend::most && (what == 0 || what == 1 || what == 6))
        {
            FoeSend::Rec& r = foeSend.recs[foeSend.count++];
            r.ent           = ent;
            r.what          = what;
            r.fast          = what == 0 && v > 0.f;
            r.a             = a;
            r.b             = b;
        }
    }
    if (vr_enemy_melee_arc_show.value != 0.f && !isDedicated)
        hostedFoe(ent, what, a, b, v);
}

void qvr::meleeshow::serverFrameBegin()
{
    frames.get().count = 0;
}

void qvr::meleeshow::init()
{
    Cmd_AddCommand_ClientCommand("vr_meleearcs_want", foesWant_f);
}

bool qvr::meleeshow::remoteWanted()
{
    if (!sv.active)
    {
        return false;
    }
    for (int s = 0; s < svs.maxclients && s < MAX_SCOREBOARD; ++s)
        if (svs.clients[s].active && subscriptions.get(s))
            return true;
    return false;
}
// SV_SendClientDatagram: this frame's swings to a remote client drawing them, as many records as fit (unreliable: a
// frame it gets no datagram for, or a lost one, is a gap in the trail).
extern "C" void VR_WriteMeleeArcs(sizebuf_t* msg, client_s* client)
{
    const auto& foeSend = frames.get();
    const int   slot    = static_cast<int>(client - svs.clients);
    if (foeSend.count == 0 || !(sv.protocolflags & PRFL_QUAKEVR) || slot < 0 || slot >= MAX_SCOREBOARD ||
        !subscriptions.get(slot) || SV_IsLocalClient(client))
    {
        return;
    }
    constexpr int recMost = 2 + 1 + 6 * 4; // a record's bytes at most (coordinates of 4 bytes)
    if (msg->maxsize - msg->cursize < 3 + recMost)
    {
        return;
    }
    MSG_WriteByte(msg, protocol::svc_quakevr);
    MSG_WriteByte(msg, protocol::QVR_SVC_MELEEARC);
    const int countAt = msg->cursize;
    MSG_WriteByte(msg, 0);
    int written = 0;
    for (int i = 0; i < foeSend.count && msg->maxsize - msg->cursize >= recMost; ++i)
    {
        const FoeSend::Rec& r = foeSend.recs[i];
        MSG_WriteShort(msg, r.ent);
        MSG_WriteByte(msg, r.what | (r.fast ? 128 : 0));
        for (int k = 0; k < 3; ++k)
        {
            MSG_WriteCoord(msg, r.a[k], sv.protocolflags);
        }
        if (r.what == 0)
        {
            for (int k = 0; k < 3; ++k)
            {
                MSG_WriteCoord(msg, r.b[k], sv.protocolflags);
            }
        }
        ++written;
    }
    msg->data[countAt] = static_cast<byte>(written);
}
