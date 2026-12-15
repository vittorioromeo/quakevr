#include "vr_attach.hpp"
#include "vr_progs.hpp"
#include "vr_protocol.hpp"
#include "vr_edictindex.hpp"
#include "vr_shared_world.hpp"
#include "Zancle/Container/Vector.hpp"
#include "common.h"
#include "protocol.h"
namespace qvr::attach
{
namespace
{
// The server's: per edict, what the clients were last told of the record there.
struct Sent
{
    int uid{0};
    int kind{0};
    int attachUid{0};
};

struct Broadcast
{
    za::Vector<Sent> sent;
    za::Vector<int>  sentKept, sentVisit;
};
seat::SharedWorld<Broadcast, seat::Replication::Replicated> broadcast{"attachment records"};
void                                                        writeKind(sizebuf_t* msg, int uid, int kind, int attachUid)
{
    MSG_WriteByte(msg, protocol::svc_quakevr);
    MSG_WriteByte(msg, protocol::QVR_SVC_WEAPONATTACH);
    MSG_WriteLong(msg, uid);
    MSG_WriteByte(msg, kind | (attachUid > 0 ? attachUidBit : 0));
    if (attachUid > 0)
    {
        MSG_WriteLong(msg, attachUid);
    }
}

// The record id of the weapon record `rec` has on it as its attachment (.wi_attach_inst's .wi_uid; 0: none).
[[nodiscard]] int attachUidOfRecord(edict_t* rec)
{
    const progs::FieldOffsets& f = progs::fields();
    if (!rec || rec->free || f.wi_attach_inst < 0 || f.wi_uid < 0)
    {
        return 0;
    }
    const int v = progs::fieldInt(rec, f.wi_attach_inst);
    if (v <= 0)
    {
        return 0;
    }
    edict_t* a = PROG_TO_EDICT(v);
    return a && !a->free && a != rec ? static_cast<int>(progs::fieldFloat(a, f.wi_uid)) : 0;
}

} // namespace
int kindOfRecord(edict_t* rec)
{
    const progs::FieldOffsets& f = progs::fields();
    if (!rec || rec->free || f.wi_attach < 0)
    {
        return None;
    }
    const int kind = static_cast<int>(progs::fieldFloat(rec, f.wi_attach));
    return kind > None && kind < Count ? kind : None;
}

int kindOfRef(edict_t* ent, int refOfs)
{
    if (!ent || refOfs < 0 || !progs::bindings().isVrProgs)
    {
        return None;
    }
    const int v = progs::fieldInt(ent, refOfs);
    if (v <= 0)
    {
        return None;
    }
    return kindOfRecord(PROG_TO_EDICT(v));
}

void serverFrame()
{
    const progs::FieldOffsets& f = progs::fields();
    if (!sv.active || f.wi_attach < 0 || f.wi_uid < 0 || !progs::bindings().isVrProgs)
    {
        return;
    }
    const int n                       = sv.qcvm.num_edicts;
    auto& [sent, sentKept, sentVisit] = broadcast.get();
    if (static_cast<int>(sent.size()) < n)
    {
        sent.resize(static_cast<za::SizeT>(n), Sent{});
    }
    const auto check = [&f, &sent](int i)
    {
        edict_t*  e    = EDICT_NUM(i);
        const int uid  = e->free ? 0 : static_cast<int>(progs::fieldFloat(e, f.wi_uid));
        const int kind = uid > 0 ? kindOfRecord(e) : None;
        const int on   = kind != None ? attachUidOfRecord(e) : 0;
        Sent&     s    = sent[static_cast<za::SizeT>(i)];
        if (uid > 0 && (s.uid != uid || s.kind != kind || s.attachUid != on) &&
            sv.reliable_datagram.cursize + 12 < sv.reliable_datagram.maxsize)
        {
            // (a record taking this edict over: the clients told its kind, none included, as its id is new to them)
            writeKind(&sv.reliable_datagram, uid, kind, on);
            s = Sent{uid, kind, on};
        }
        else if (uid <= 0)
        {
            s = Sent{};
        }
    };
    if (static_cast<int>(sv_perf_off.value) & 4096)
    {
        for (int i = 1; i < n; i++)
        {
            check(i);
        }
        return;
    }
    // (questopt5-17: only the edicts with a record (.wi_uid not 0: the edict index's) or one told, in the same order;
    // every other edict's visit leaves its Sent{} as it is. The walk of every edict was 0.06 ms a server tick on the PC
    // in ad_sepulcher)
    sentKept.clear();
    for (int i = 1; i < n; i++)
    {
        const Sent& s = sent[static_cast<za::SizeT>(i)];
        if (s.uid != 0 || s.kind != 0)
        {
            sentKept.pushBack(i);
        }
    }
    edictindex::nonzeroOrKept(0, &f.wi_uid, 1, sentKept, sentVisit);
    for (const int i : sentVisit)
    {
        check(i);
    }
}

void serverWriteAll(sizebuf_t* msg)
{
    // (to the spawning client alone: the others' table is serverFrame's, left as it is)
    const progs::FieldOffsets& f = progs::fields();
    if (!sv.active || f.wi_attach < 0 || f.wi_uid < 0 || !progs::bindings().isVrProgs)
    {
        return;
    }
    writeKind(msg, -1, 0, 0); // (a fresh table)
    const int n = sv.qcvm.num_edicts;
    for (int i = 1; i < n; i++)
    {
        edict_t*  e   = EDICT_NUM(i);
        const int uid = e->free ? 0 : static_cast<int>(progs::fieldFloat(e, f.wi_uid));
        if (uid <= 0)
        {
            continue;
        }
        const int kind = kindOfRecord(e);
        if (kind != None && msg->cursize + 12 < msg->maxsize)
        {
            writeKind(msg, uid, kind, attachUidOfRecord(e));
        }
    }
}

} // namespace qvr::attach
