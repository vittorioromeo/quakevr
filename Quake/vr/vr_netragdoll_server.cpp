#include "vr_deathview.hpp"
#include "vr_ragdoll_server.hpp"
#include "vr_netragdoll.hpp"
#include "vr_box3d_ragbody.hpp"
#include "vr_netrag_wire.hpp"
#include "vr_netsnap_server.hpp"
#include "vr_progs.hpp"
#include "vr_box3d.hpp"
#include "cvars/vr_cvars_net.hpp"
#include "vr_protocol.hpp"
#include "Zancle/Math/Lround.hpp"
#include "Zancle/Math/Llround.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "host.h"
#include "cmd.h"
#include "net.h"
#include "vr_connection.hpp"
#include "vr_testkit.hpp"
#include "Zancle/Math/Acos.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/Sin.hpp"
#include <glm/trigonometric.hpp>
namespace qvr::netrag
{
namespace
{
seat::PerMapConnection<BodyLog, seat::Replication::Authoritative> serverLogs{"physics body log"};

void dedicatedLog_f()
{
    const int player = Cmd_Argc() == 4 ? Q_atoi(Cmd_Argv(3)) : 0;
    if (player <= 0 || player > MAX_SCOREBOARD || !progs::playerBySlot(player - 1) || !svs.clients[player - 1].active)
    {
        Con_Printf("usage: vr_mp_bodylog <seconds> <radius> <connected player number>\n");
        return;
    }
    serverLogs.get(player - 1).begin(Q_atof(Cmd_Argv(1)), static_cast<float>(Q_atof(Cmd_Argv(2))), "sv");
}

// vr_netrag_selftest: write and read back the packed rotations.
void selftest_f()
{
    testkit::Tally tally;
    const auto     check = [&](const char* what, bool ok, float got)
    {
        tally.check(ok);
        Con_Printf("netrag selftest: %s %s (%.5f)\n", what, ok ? "ok" : "FAILED", got);
    };
    byte       data[64];
    float      worst    = 0.f;
    const auto savedBad = msg_badread;
    msg_badread         = false;
    for (int i = 0; i < 200; i++)
    {
        const float a = static_cast<float>(i) * 0.37f, b = static_cast<float>(i) * 1.13f, c = static_cast<float>(i) * 0.71f;
        const glm::quat q = glm::normalize(
            glm::quat{glm::vec3{a, b, c}} * glm::quat{za::cos(a), za::sin(b), -za::sin(c), 0.3f});
        sizebuf_t m{};
        m.data    = data;
        m.maxsize = sizeof(data);
        writeQuat(&m, q);
        const sizebuf_t saved      = net_message;
        const int       savedCount = msg_readcount;
        net_message                = m;
        msg_readcount              = 0;
        const glm::quat r          = readQuat();
        net_message                = saved;
        msg_readcount              = savedCount;
        const float d              = glm::degrees(2.f * za::acos(za::clamp(za::fabs(glm::dot(q, r)), 0.f, 1.f)));
        worst                      = d > worst ? d : worst;
    }
    const bool readOk = !msg_badread;
    msg_badread       = savedBad;
    check("200 turns read back within 0.25 degrees", readOk && worst < 0.25f, worst);
    tally.check(ragdoll::server::testSnapshotRest(), "netrag selftest", "remote rest, accumulated motion, turn, cut and grab");
    tally.verdict("netrag selftest");
}

} // namespace

void initServer()
{
    Cmd_AddCommand("vr_netrag_selftest", selftest_f);
    if (isDedicated)
        Cmd_AddCommand("vr_mp_bodylog", dedicatedLog_f);
}

void startHostedLog(int seatId, double seconds, float radius)
{
    const int slot = progs::clientSlot(progs::loopbackPlayer(seatId));
    if (slot >= 0)
        serverLogs.get(slot).begin(seconds, radius, "sv");
}

void logServerFrame(int slot)
{
    auto& log = serverLogs.get(slot);
    if (log.seconds <= 0)
        return;
    const auto* me = progs::playerBySlot(slot);
    if (!me)
        return;
    const progs::ServerVm vm;
    const double          t = qcvm->time;
    if (!log.sample(t, 0.0))
        return;
    const float radius = log.radius;
    for (int num = svs.maxclients + 1; num < qcvm->num_edicts; num++)
    {
        const edict_t* e  = EDICT_NUM(num);
        const int      mi = static_cast<int>(e->v.modelindex);
        if (e->free || mi <= 0 || mi >= MAX_MODELS || !sv.model_precache[mi] || sv.model_precache[mi][0] == '*' ||
            !near(e->v.origin, me->v.origin, radius))
        {
            continue;
        }
        ragdoll::NetPose p;
        const bool       rag = ragdoll::server::serverPose(num, p);
        Con_Printf("mp_bl: side=sv t=%.4f n=%d m=%s o=%.2f,%.2f,%.2f a=%.2f,%.2f,%.2f rag=%d\n",
                   t,
                   num,
                   sv.model_precache[mi],
                   e->v.origin[0],
                   e->v.origin[1],
                   e->v.origin[2],
                   e->v.angles[0],
                   e->v.angles[1],
                   e->v.angles[2],
                   rag ? 1 : 0);
        if (rag)
        {
            printPose("sv", p.time, num, *p.rig, p.bodies, p.rot, p.pos, p.scale); // (its step's time: the record's)
            Con_Printf("mp_blpose: n=%d t=%.4f pose=%.4f\n", num, t, p.time);
        }
    }
}

// ---- Server --------------------------------------------------------------------------------------------------------

bool serverWrite(int num, sizebuf_t* m)
{
    ragdoll::NetPose p;
    if (!ragdoll::server::snapshotPose(num, p) || !p.rig || p.bodies <= 0 || p.bodies > ragdoll::maxBones)
    {
        return false;
    }
    // (ragsync2) The snapshot's own player's hands holding it, and where the server has them (his sent hands, the
    // holds' targets): his client leads its drawing with his hands since (vr_ragdoll_held_local), as the listen host's.
    const int player = netsnap::serverPlayer();
    int       heldBy = 0;
    glm::vec3 hand[2]{glm::vec3{0.f}, glm::vec3{0.f}};
    auto*     owner = player > 0 ? progs::edictAt(player) : nullptr;
    for (int h = 0; h < 2 && owner; h++)
    {
        box3d::RagdollHold hold;
        if (box3d::ragdollHold(player, h, hold) && hold.num == num)
        {
            heldBy |= 1 << h;
            hand[h] = progs::fieldVec(owner, progs::handFields(h).pos);
        }
    }
    // A player's previous corpses have the same model and colormap. Identify only the
    // body still linked to this snapshot's owner, so the camera never follows an old one.
    const bool ownDoll  = owner && owner->v.health <= 0.f && deathview::dollOf(player) == num;
    const bool hasCut   = p.cut != 0u;
    const bool hasScale = p.scale != 1.f;
    MSG_WriteByte(m, protocol::svc_quakevr);
    MSG_WriteByte(m, protocol::QVR_SVC_RAGPOSE);
    MSG_WriteShort(m, num);
    MSG_WriteByte(m, p.bodies | (p.rig->authored ? 128 : 0));
    MSG_WriteByte(m,
                  (p.bleeds ? 1 : 0) | (heldBy << 1) | (hasCut ? 8 : 0) | (hasScale ? 16 : 0) |
                      (ownDoll ? ownDeathDollFlag : 0) |
                      (player > 0 && ::box3d::ragBodyMeets(player, num) ? bodyMetFlag : 0));
    if (hasCut)
    {
        MSG_WriteLong(m, static_cast<int>(p.cut));
    }
    if (hasScale)
    {
        MSG_WriteFloat(m, p.scale);
    }
    MSG_WriteLong(m, static_cast<int>(za::llround(p.time * 1000.0))); // (ms: a float's would lose them in hours)
    const glm::vec3 root = p.pos[0];
    for (int k = 0; k < 3; k++)
    {
        MSG_WriteLong(m, static_cast<int>(za::lround(root[k] * posScale)));
    }
    writeQuat(m, p.rot[0]);
    za::U32 farMask = 0;
    for (int b = 1; b < p.bodies; b++)
    {
        const glm::vec3 d     = p.pos[b] - root;
        constexpr float limit = 127.f / childByteScale;
        if (za::fabs(d.x) > limit || za::fabs(d.y) > limit || za::fabs(d.z) > limit)
        {
            farMask |= 1u << b;
        }
    }
    for (int i = 0; i < maskBytes(p.bodies); ++i)
    {
        MSG_WriteByte(m, static_cast<int>((farMask >> (i * 8)) & 255u));
    }
    for (int b = 1; b < p.bodies; b++)
    {
        if (farMask & (1u << b))
        {
            for (int k = 0; k < 3; k++)
            {
                MSG_WriteShort(m,
                               static_cast<int>(za::clamp(za::lround((p.pos[b][k] - root[k]) * posScale), -32767l, 32767l)));
            }
        }
        else
        {
            for (int k = 0; k < 3; k++)
            {
                MSG_WriteChar(m,
                              static_cast<int>(za::clamp(za::lround((p.pos[b][k] - root[k]) * childByteScale), -127l, 127l)));
            }
        }
        writeQuat(m, p.rot[b]);
    }
    for (int h = 0; h < 2; h++)
    {
        for (int k = 0; k < 3 && (heldBy & (1 << h)); k++)
        {
            MSG_WriteLong(m, static_cast<int>(za::lround(hand[h][k] * posScale)));
        }
    }
    return true;
}

void serverRecord(int num)
{
    if (vr_net_ragdolls.value == 0.f || !ragdoll::server::published(num))
    {
        return;
    }
    byte      data[recordMost + 16];
    sizebuf_t m{};
    m.data    = data;
    m.maxsize = static_cast<int>(sizeof(data));
    if (serverWrite(num, &m) && !m.overflowed)
    {
        netsnap::serverRecord(netsnap::ragKey + num, m.data, m.cursize);
    }
}

} // namespace qvr::netrag
