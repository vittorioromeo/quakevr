// vr_rigseq.cpp -- the Rig Studio's animations in the game: see vr_rigseq.hpp.

#include "vr_shared_world.hpp"
#include "vr_entref.hpp"
#include "vr_testkit.hpp"
#include "Zancle/Base/IntTypes.hpp"
#include "vr_rigseq_internal.hpp"
#include "vr_rigseq.hpp"
#include "vr_agarms.hpp"
#include "cvars/vr_cvars_misc_r.hpp"
#include "q_limits.h"
#include "strl_fn.h"
#include "common.h"
#include "cmd.h"
#include "pr_comp.h"
#include "progs.h"
#include "server.h"
#include "console.h"
#include "render.h"
#include "gl_model.h"
#include "Zancle/Base/PtrDiffT.hpp"
#include "vr_mem.hpp"
#include "vr_progs.hpp"
#include "vr_protocol.hpp"
#include "vr_effect_order_server.hpp"
#include "vr_ragdoll.hpp"
#include "vr_edictindex.hpp"
#include "vr_rigdata.hpp"
#include "vr_rigpose.hpp"
#include "vr_geom.hpp"

#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strncmp.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Container/SmallVector.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Floor.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/String/String.hpp"

#include <glm/vec3.hpp>
#include <glm/geometric.hpp>


extern "C" int PR_MakeTempString(const char* val); // pr_cmds.c

using namespace qvr;

namespace
{

using qvr::rigseq::findSeq;
// A sequence played on a server edict (the server's frame).
struct ServerPlay
{
    EntRef          owner;
    za::U64         id{};
    const qmodel_t* model{nullptr};
    za::String      name;
    double          start{0.0};
    float           fps{10.f};
    int             length{1};
    bool            loop{false};
    bool            hold{true};
    float           heldFrame{0.f};
    int             lastFrame{-1}; // the last whole frame whose events were sent
};

// QC's side, found by name each time the progs change: the fields and the event function.
struct QcSide
{
    const void* progs{nullptr};
    int         req{-1}, len{-1}, frame{-1}, t0{-1};
    func_t      event{0};
};

struct Plays
{
    za::Vector<ServerPlay> server;
    QcSide                 qc;
    za::U64                nextId{};

    // One animation per wire slot. A replacement can have the same model and start time.
    [[nodiscard]] za::SizeT index(int ent) const
    {
        for (za::SizeT i = 0; i < server.size(); ++i)
        {
            if (server[i].owner.number() == ent)
                return i;
        }
        return server.size();
    }

    // QC can also remove other plays and move this one. Reacquire its index
    // after each callback, before dispatching even another event on the same frame.
    [[nodiscard]] bool dispatch(za::SizeT& i, const ServerPlay& p, const rigdata::Sequence& seq, int last, auto emit) const
    {
        for (int k = p.lastFrame + 1; k <= last; ++k)
        {
            const int at = k % p.length;
            for (const auto& ev : seq.events)
            {
                if (ev.frame != at)
                    continue;
                emit(ev.name.cStr(), static_cast<float>(at));
                const auto j = index(p.owner.number());
                if (j == server.size() || server[j].id != p.id || !p.owner)
                    return false;
                i = j;
            }
        }
        return true;
    }
};
seat::SharedWorld<Plays, seat::Replication::Authoritative> serverPlays{"rig sequences"};
// ---- The server ----

void resolveQc()
{
    const void* progs = sv.qcvm.progs;
    if (progs == serverPlays.get().qc.progs)
    {
        return;
    }
    serverPlays.get().qc       = QcSide{};
    serverPlays.get().qc.progs = progs;
    serverPlays.get().server.clear();
    if (!progs)
    {
        return;
    }
    serverPlays.get().qc.req   = progs::fields().vr_rigseq;
    serverPlays.get().qc.len   = progs::fields().vr_rigseq_len;
    serverPlays.get().qc.frame = progs::fields().vr_rigseq_frame;
    serverPlays.get().qc.t0    = progs::fields().vr_rigseq_t0;
    serverPlays.get().qc.event = progs::findFunction("VR_RigSeq_Event");
}

void sendStart(const ServerPlay& p)
{
    // Service and type, entity, start tag, name terminator and start time.
    constexpr za::SizeT header = 2 + 2 + 1 + 1 + 4;
    const auto          bytes  = header + p.name.size();
    if (bytes > MAX_MSGLEN / 2)
        return;
    za::SmallVector<byte, 128> data;
    data.resize(bytes);
    sizebuf_t msg{};
    msg.data    = data.data();
    msg.maxsize = static_cast<int>(bytes);
    MSG_WriteByte(&msg, protocol::svc_quakevr);
    MSG_WriteByte(&msg, protocol::QVR_SVC_RIGSEQ);
    MSG_WriteShort(&msg, p.owner.number());
    MSG_WriteByte(&msg, 1);
    MSG_WriteString(&msg, p.name.cStr());
    MSG_WriteFloat(&msg, static_cast<float>(p.start));
    server::publishOrdered(msg);
}

void sendStop(int ent)
{
    server::ordered<9>([&](sizebuf_t& msg)
    {
        MSG_WriteByte(&msg, protocol::svc_quakevr);
        MSG_WriteByte(&msg, protocol::QVR_SVC_RIGSEQ);
        MSG_WriteShort(&msg, ent);
        MSG_WriteByte(&msg, 0);
        MSG_WriteFloat(&msg, static_cast<float>(sv.qcvm.time));
    });
}

// QC's VR_RigSeq_Event(seq, ev, frame), self the monster.
void callEvent(edict_t* e, const char* seq, const char* ev, float frame)
{
    if (vr_rigseq_debug.value)
    {
        Con_Printf("rigseq: entity %d: %s: event %s at frame %g (time %.3f)\n",
                   NUM_FOR_EDICT(e),
                   seq,
                   ev,
                   frame,
                   sv.qcvm.time);
    }
    if (!serverPlays.get().qc.event)
    {
        return;
    }
    const int oldSelf = pr_global_struct->self, oldOther = pr_global_struct->other;
    pr_global_struct->time  = sv.qcvm.time;
    pr_global_struct->self  = EDICT_TO_PROG(e);
    pr_global_struct->other = EDICT_TO_PROG(sv.qcvm.edicts);
    G_INT(OFS_PARM0)        = PR_MakeTempString(seq);
    G_INT(OFS_PARM1)        = PR_MakeTempString(ev);
    G_FLOAT(OFS_PARM2)      = frame;
    PR_ExecuteProgram(serverPlays.get().qc.event);
    pr_global_struct->self  = oldSelf;
    pr_global_struct->other = oldOther;
}

void setFields(edict_t* e, float len, float frame)
{
    progs::setFieldFloat(e, serverPlays.get().qc.len, len);
    progs::setFieldFloat(e, serverPlays.get().qc.frame, frame);
}

void stopOn(edict_t* e, const char* why)
{
    const int       ent = NUM_FOR_EDICT(e);
    const za::SizeT i   = serverPlays.get().index(ent);
    if (i == serverPlays.get().server.size() || serverPlays.get().server[i].owner.get() != e)
    {
        return;
    }
    const za::String name = serverPlays.get().server[i].name;
    serverPlays.get().server.erase(serverPlays.get().server.begin() + static_cast<za::PtrDiffT>(i));
    sendStop(ent);
    setFields(e, 0.f, -1.f);
    callEvent(e, name.cStr(), why, -1.f);
}

void startOn(edict_t* e, const char* name)
{
    const int                ent   = NUM_FOR_EDICT(e);
    const int                mi    = static_cast<int>(e->v.modelindex);
    const qmodel_t*          model = mi > 0 && mi < MAX_MODELS ? sv.models[mi] : nullptr;
    const rigdata::Sequence* s     = model ? findSeq(rigdata::of(model), name) : nullptr;
    if (!s)
    {
        setFields(e, -1.f, -1.f);
        if (vr_rigseq_debug.value)
        {
            Con_Printf("rigseq: entity %d (%s): no sequence %s\n", ent, model ? model->name : "no model", name);
        }
        return;
    }
    const za::SizeT old = serverPlays.get().index(ent);
    if (old != serverPlays.get().server.size())
    {
        serverPlays.get().server.erase(
            serverPlays.get().server.begin() + static_cast<za::PtrDiffT>(old)); // (another one on it: replaced)
    }
    ServerPlay p;
    p.owner = EntRef{e};
    p.id    = ++serverPlays.get().nextId;
    p.model = model;
    p.name  = s->name;
    // (from when QC asked, if it said: its events' times then exact whatever the server frame it was taken in)
    const float asked = progs::fieldFloatOr(e, serverPlays.get().qc.t0, 0.f);
    p.start = asked > 0.f && asked <= sv.qcvm.time && asked > sv.qcvm.time - 0.5 ? static_cast<double>(asked) : sv.qcvm.time;
    p.fps    = s->fps;
    p.length = za::max(s->length, 1);
    p.loop   = s->loop;
    p.hold   = s->hold;
    if (!s->base.empty() && s->hold)
    {
        const auto* hdr = static_cast<const aliashdr_t*>(Mod_Extradata(const_cast<qmodel_t*>(model)));
        const int   f   = hdr ? rigdata::frameOfName(hdr, s->base.cStr()) : -1;
        if (f >= 0)
        {
            e->v.frame = static_cast<float>(f);
        }
    }
    p.heldFrame = e->v.frame;
    serverPlays.get().server.pushBack(p);
    sendStart(p);
    setFields(e, rigdata::seconds(*s), 0.f);
    if (vr_rigseq_debug.value)
    {
        Con_Printf("rigseq: entity %d: %s started (%d frames at %g fps, %.2f s%s)\n",
                   ent,
                   s->name.cStr(),
                   s->length,
                   s->fps,
                   rigdata::seconds(*s),
                   s->loop ? ", looped" : "");
    }
}

// Each play's frames since the last: its events sent, its end.
void advance()
{
    for (za::SizeT i = 0; i < serverPlays.get().server.size();)
    {
        ServerPlay p  = serverPlays.get().server[i]; // (a copy: the events' QC may start or stop others)
        edict_t*   e  = p.owner.get();
        const int  mi = e ? static_cast<int>(e->v.modelindex) : 0;
        if (!e || mi <= 0 || mi >= MAX_MODELS || sv.models[mi] != p.model)
        {
            serverPlays.get().server.erase(serverPlays.get().server.begin() + static_cast<za::PtrDiffT>(i));
            sendStop(p.owner.number());
            continue;
        }
        if (p.hold && e->v.frame != p.heldFrame)
        {
            stopOn(e, "stopped"); // (its own animation took over: a pain, a death)
            continue;
        }
        const rigdata::Sequence* s  = findSeq(rigdata::of(p.model), p.name.cStr());
        const float              fr = static_cast<float>(sv.qcvm.time - p.start) * p.fps;
        const int whole = static_cast<int>(za::floor(fr + 1e-3f)); // (0.3 s at 10 fps: frame 3, not 2.9999's 2)
        const int last  = p.loop ? whole : za::min(whole, p.length - 1);
        if (s && !serverPlays.get().dispatch(i, p, *s, last, [&](const char* ev, float at) {
            callEvent(e, p.name.cStr(), ev, at);
        }))
        {
            continue;
        }
        serverPlays.get().server[i].lastFrame = za::max(p.lastFrame, last);
        if (!p.loop && fr + 1e-3f >= static_cast<float>(p.length))
        {
            serverPlays.get().server.erase(serverPlays.get().server.begin() + static_cast<za::PtrDiffT>(i));
            sendStop(p.owner.number());
            setFields(e, 0.f, -1.f);
            callEvent(e, p.name.cStr(), "end", static_cast<float>(p.length));
            continue;
        }
        setFields(e, s ? rigdata::seconds(*s) : 0.f, static_cast<float>(p.loop ? whole % p.length : last));
        ++i;
    }
}

[[nodiscard]] edict_t* entityArg(int seat, const char* arg)
{
    if (arg && arg[0] >= '0' && arg[0] <= '9')
    {
        const int n = Q_atoi(arg);
        return n > 0 && n < sv.qcvm.num_edicts && !EDICT_NUM(n)->free ? EDICT_NUM(n) : nullptr;
    }
    // nearest: the monster with a rig nearest the player
    edict_t* p = progs::loopbackPlayer(seat);
    if (!p)
        return nullptr;
    edict_t* best  = nullptr;
    float    bestD = 1e30f;
    for (int i = svs.maxclients + 1; i < sv.qcvm.num_edicts; i++)
    {
        edict_t*  e  = EDICT_NUM(i);
        const int mi = static_cast<int>(e->v.modelindex);
        if (e->free || e->v.health <= 0.f || mi <= 0 || mi >= MAX_MODELS || !sv.models[mi] ||
            !ragdoll::eligible(sv.models[mi]))
        {
            continue;
        }
        const glm::vec3 d{e->v.origin[0] - p->v.origin[0], e->v.origin[1] - p->v.origin[1], e->v.origin[2] - p->v.origin[2]};
        const float l = glm::length(d);
        if (l < bestD)
        {
            bestD = l;
            best  = e;
        }
    }
    return best;
}

} // namespace
namespace qvr::rigseq
{
void playCommand(int seat)
{
    if (Cmd_Argc() < 2 || !sv.active)
    {
        Con_Printf("usage: vr_rigseq_play <sequence> [entity | nearest] (a running game; as QC's .vr_rigseq)\n");
        return;
    }
    const progs::ServerVm vm;
    resolveQc();
    edict_t* e = entityArg(seat, Cmd_Argc() > 2 ? Cmd_Argv(2) : "nearest");
    if (!e)
    {
        Con_Printf("rigseq: no such monster\n");
        return;
    }
    startOn(e, Cmd_Argv(1));
}

void stopCommand(int seat)
{
    if (!sv.active)
    {
        return;
    }
    const progs::ServerVm vm;
    resolveQc();
    edict_t* e = entityArg(seat, Cmd_Argc() > 1 ? Cmd_Argv(1) : "nearest");
    if (e)
    {
        stopOn(e, "stopped");
    }
}

} // namespace qvr::rigseq
namespace qvr::rigseq
{
void reportServer(int clientCount, int studioEntity)
{
    if (sv.active && Cmd_Argc() == 2 && !ZA_STRCMP(Cmd_Argv(1), "test"))
    {
        const progs::ServerVm vm;
        testkit::Tally        tally;
        const auto            check = tally.named("rigseq_owner");
        Plays                 plays;
        edict_t*              e = ED_Alloc();
        ServerPlay            p;
        p.owner = EntRef{e};
        p.id    = ++plays.nextId;
        plays.server.pushBack(p);
        rigdata::Sequence seq;
        seq.events.resize(2); // two events at frame zero
        za::SizeT i     = 0;
        int       calls = 0;
        check(!plays.dispatch(i,
                              p,
                              seq,
                              0,
                              [&](const char*, float)
        {
            ++calls;
            plays.server[0].id = ++plays.nextId;
        }) && calls == 1,
              "same-tick replacement stops old events");
        p     = plays.server[0];
        calls = 0;
        check(plays.dispatch(i, p, seq, 0, [&](const char*, float) { ++calls; }) && calls == 2,
              "replacement receives its events");
        calls = 0;
        check(!plays.dispatch(i,
                              p,
                              seq,
                              0,
                              [&](const char*, float)
        {
            ++calls;
            ED_NewLife(e);
        }) && calls == 1,
              "same slot and model, different lifetime");
        ED_Free(e);
        tally.verdict("rigseq_owner");
        return;
    }
    Con_Printf("rigseq: %d on the server, %d drawn; the studio's subject %d; any animation loaded: %s\n",
               static_cast<int>(serverPlays.get().server.size()),
               clientCount,
               studioEntity,
               rigdata::anyAnimation() ? "yes" : "no");
    for (const ServerPlay& p : serverPlays.get().server)
    {
        Con_Printf("rigseq:   server: entity %d %s from %.2f, frame events sent to %d\n",
                   p.owner.number(),
                   p.name.cStr(),
                   p.start,
                   p.lastFrame);
    }
}
void serverFrame()
{
    if (!sv.active)
    {
        return;
    }
    const progs::ServerVm vm;
    resolveQc();
    if (serverPlays.get().qc.req < 0)
    {
        return; // (the progs have no such field: nothing asks)
    }
    // (questopt5-18: the edicts with .vr_rigseq set, the edict index's, in the same order, rather than a read of every
    // edict's; the walk with sv_perf_off 8192)
    const bool walk = (static_cast<int>(sv_perf_off.value) & 8192) != 0;
    for (int i = walk ? 1 : edictindex::nextNonzero(0, serverPlays.get().qc.req); walk ? i < sv.qcvm.num_edicts : i > 0;
         i     = walk ? i + 1 : edictindex::nextNonzero(i, serverPlays.get().qc.req))
    {
        edict_t* e = EDICT_NUM(i);
        if (e->free)
        {
            continue;
        }
        int& req = progs::fieldInt(e, serverPlays.get().qc.req);
        if (!req)
        {
            continue;
        }
        const za::String name{PR_GetString(req)};
        req = 0;
        edictindex::fieldStored(e, serverPlays.get().qc.req); // (the index told)
        if (name.empty() || !ZA_STRCMP(name.cStr(), "-"))
        {
            stopOn(e, "stopped");
        }
        else if (vr_rigseq.value != 0.f)
        {
            startOn(e, name.cStr());
        }
        else
        {
            setFields(e, -1.f, -1.f);
        }
    }
    if (!serverPlays.get().server.empty())
    {
        advance();
    }
}

} // namespace qvr::rigseq
