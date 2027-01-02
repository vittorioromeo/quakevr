#include "vr_map_authority.h"
#include "q_types.h"
#include <string.h>
#include <glm/vec3.hpp>
#include <glm/common.hpp>
#include <glm/trigonometric.hpp>
#include "common.h"
#include "mathlib.h"
#include "cmd.h"
#include "console.h"
#include "progs.h"
#include "server.h"
#include "gl_model.h"
#include "strl_fn.h"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Base/Memset.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/String/String.hpp"
#include "host.h"
#include "vr_api.h"
#include "cvars/vr_cvars_misc_g.hpp"
#include "vr_api_content.h"
#include "vr_api_host.h"
#include "vr_api_phys.h"
#include "vr_blastcarve.hpp"
#include "vr_brushes.hpp"
#include "vr_deform.hpp"
#include "vr_files.hpp"
#include "vr_geomod.hpp"
#include "vr_geomod_water.hpp"
#include "vr_geomod_replay.hpp"
#include "vr_worldcells.hpp"
#include "vr_geomoddoors.hpp"
#include "vr_hull.hpp"
#include "vr_mem.hpp"
#include "vr_progs.hpp"
#include "vr_protocol.hpp"
#include "vr_testkit.hpp"
#include "vr_geom.hpp"
#include "vr_geomod_net.hpp"
#include "vr_geomod_wire.hpp"
namespace qvr::geomodnet
{
using namespace wire;
namespace
{
// ---------------------------------------------------------------------------------------------------------------------
// The wire (QVR_SVC_GEOMOD): bytes made here, written whole into a client's reliable message; doubles as their bits.

struct Writer
{
    za::Vector<za::U8> b;
    void               u8(int v)
    {
        b.pushBack(static_cast<za::U8>(v));
    }
    void i16(int v)
    {
        u8(v & 0xff);
        u8((v >> 8) & 0xff);
    }
    void i32(za::U32 v)
    {
        for (int i = 0; i < 4; ++i)
        {
            u8(static_cast<int>((v >> (i * 8)) & 0xffu));
        }
    }
    void f32(float f)
    {
        za::U32 v = 0;
        ZA_MEMCPY(&v, &f, sizeof(v));
        i32(v);
    }
    void f64(double d)
    {
        za::U64 v = 0;
        ZA_MEMCPY(&v, &d, sizeof(v));
        i32(static_cast<za::U32>(v));
        i32(static_cast<za::U32>(v >> 32));
    }
    void vec(const glm::dvec3& v)
    {
        f64(v.x);
        f64(v.y);
        f64(v.z);
    }
    void str(const char* s)
    {
        for (; *s; ++s)
        {
            u8(*s);
        }
        u8(0);
    }
};

void writeBrush(Writer& w, const brushes::Brush& b)
{
    w.i16(b.id);
    w.i32(static_cast<za::U32>(b.group));
    w.u8(static_cast<int>(b.faces.size()));
    for (const brushes::Face& f : b.faces)
    {
        w.vec(f.normal);
        w.f64(f.dist);
        char tex[17]{};
        q_strlcpy(tex, f.texture, sizeof(tex));
        w.str(tex);
        w.vec(f.uAxis);
        w.vec(f.vAxis);
        w.f64(f.uOffset);
        w.f64(f.vOffset);
        w.f64(f.rotation);
        w.f64(f.scaleU);
        w.f64(f.scaleV);
    }
}

void writeEdit(Writer& w, const Op& op)
{
    w.i32(op.seq);
    w.u8(static_cast<int>(op.kind));
    switch (op.kind)
    {
        case Kind::Promote:
        case Kind::Merge:
            w.vec(op.lo);
            w.vec(op.hi);
            break;
        case Kind::Cut:
        case Kind::CutMerge:
            w.u8(static_cast<int>(op.shape.kind));
            w.vec(op.shape.a);
            w.vec(op.shape.b);
            w.f64(op.shape.radius);
            w.i16(static_cast<int>(op.facets.size()));
            for (const deform::FacetPlane& f : op.facets)
            {
                w.vec(f.n);
                w.f64(f.d);
            }
            break;
        case Kind::Loaded:
            break;
    }
}

void writeRubble(Writer& w, const Rubble& r)
{
    w.u8(static_cast<int>(r.effect));
    if (r.effect != carveview::Effect::None)
    {
        w.str(r.texture);
        w.f32(r.at.x);
        w.f32(r.at.y);
        w.f32(r.at.z);
        w.f32(r.normal.x);
        w.f32(r.normal.y);
        w.f32(r.normal.z);
        w.f32(r.radius);
        w.i32(r.seed);
    }
}

void head(Writer& w, Msg m)
{
    w.u8(protocol::svc_quakevr);
    w.u8(protocol::QVR_SVC_GEOMOD);
    w.u8(static_cast<int>(m));
}

// An edit as its messages: made again (Op), or its pieces as they are (Begin, Boxes..., Pieces..., End).
void encode(const Op& op, bool asIs, bool reply, za::Vector<za::Vector<za::U8>>& out)
{
    if (!asIs)
    {
        Writer w;
        head(w, Msg::Op);
        writeEdit(w, op);
        w.i16(static_cast<int>(op.ids.size()));
        for (const int id : op.ids)
        {
            w.i16(id);
        }
        w.i32(op.sum);
        writeRubble(w, op.rubble);
        out.pushBack(ZA_MOVE(w.b));
        return;
    }
    Writer w;
    head(w, Msg::Begin);
    writeEdit(w, op);
    w.u8(reply ? 1 : 0);
    w.i16(static_cast<int>(op.removed.size()));
    for (const int id : op.removed)
    {
        w.i16(id);
    }
    w.i16(static_cast<int>(op.made.size()));
    w.i32(op.sum);
    writeRubble(w, op.rubble);
    out.pushBack(ZA_MOVE(w.b));
    const za::SizeT boxes = op.boxes.size() / 2;
    for (za::SizeT at = 0; at < boxes;)
    {
        Writer          b;
        const za::SizeT n = za::min(boxes - at, static_cast<za::SizeT>(boxesEach));
        head(b, Msg::Boxes);
        b.i32(op.seq);
        b.u8(static_cast<int>(n));
        for (za::SizeT i = at * 2; i < (at + n) * 2; ++i)
        {
            b.vec(op.boxes[i]);
        }
        out.pushBack(ZA_MOVE(b.b));
        at += n;
    }
    za::SizeT k = 0;
    while (k < op.made.size())
    {
        Writer p;
        head(p, Msg::Pieces);
        p.i32(op.seq);
        const za::SizeT countAt = p.b.size();
        p.u8(0);
        int n = 0;
        while (k < op.made.size() && n < 255 && (n == 0 || static_cast<int>(p.b.size()) < piecesBytes))
        {
            writeBrush(p, op.made[k++]);
            ++n;
        }
        p.b[countAt] = static_cast<za::U8>(n);
        out.pushBack(ZA_MOVE(p.b));
    }
    Writer e;
    head(e, Msg::End);
    e.i32(op.seq);
    out.pushBack(ZA_MOVE(e.b));
}

// ---------------------------------------------------------------------------------------------------------------------
// The server: the map's records, each client's place in them.

struct Record
{
    Op                             op;
    za::Vector<za::Vector<za::U8>> wire; // its messages (made at its first send)
};

struct Slot
{
    bool                           replica{false}; // it replays (it asked)
    bool                           live{false};    // Live sent (its history all written)
    bool                           full{false};    // a record did not fit its brush budget: sent none after it
    int                            room{0};        // the brushes it has room for (carveRoom; 0: not said)
    za::SizeT                      next{0};        // the record it is at ...
    za::SizeT                      part{0};        // ... and that record's message
    za::Vector<za::Vector<za::U8>> answers;        // pieces as they are it asked for (first)
    za::U64                        bytes{0};
    int                            records{0};
    za::U32                        liquidSerial{0};
    int piecesSent{0}, piecesHidden{0}; // world piece entities this frame (sent past the PVS)
};

struct Server
{
    za::Vector<Record> history;
    Slot               slots[maxSlots];
    bool               recording{false}; // (a Recorder on: none inside it)
};
Server server; // seat-shared: the server's map's carve (one server)

constexpr za::SizeT none    = ~za::SizeT{0};
za::SizeT           lastCut = none; // seat-shared: the server's last cut record (its rubble noted after it)

void resetServer()
{
    server.history.clear();
    lastCut = none;
    for (Slot& s : server.slots)
    {
        s = Slot{};
    }
    server.recording = false;
}
mem::Reset serverWorldReset{"geomod net", mem::ResetEvent::ServerWorld, mem::ResetPhase::State, &resetServer}; // seat-shared: a registration

[[nodiscard]] bool recordsHere()
{
    return sv.active && (isDedicated || svs.maxclients > 1);
}

void commit(Op&& op)
{
    op.seq = static_cast<za::U32>(server.history.size());
    for (const brushes::Brush& b : op.made)
    {
        op.ids.pushBack(b.id);
    }
    op.sum = checksum(op.made, op.removed);
    Record r;
    r.op = static_cast<Op&&>(op);
    server.history.pushBack(static_cast<Record&&>(r));
}

void keep(Op& op, const brushes::Journal& j)
{
    for (const brushes::Brush& b : j.made)
    {
        if (geomod::isWorldPiece(b.group))
        {
            op.made.pushBack(b);
        }
    }
    for (const brushes::Brush& b : j.removed)
    {
        if (geomod::isWorldPiece(b.group))
        {
            op.removed.pushBack(b.id);
        }
    }
}


// The remote client whose command this is: its slot (-1: none, or no server here).
[[nodiscard]] int asking()
{
    if (cmd_source != src_client || !sv.active || !host_client || SV_IsLocalClient(host_client))
    {
        return -1;
    }
    const int slot = static_cast<int>(host_client - svs.clients);
    return slot >= 0 && slot < maxSlots ? slot : -1;
}

// vr_geomod_replica: a remote client replays the carves (its signon's ask): its records from the first.
void replica_f()
{
    const int slot = asking();
    if (slot < 0)
    {
        return;
    }
    server.slots[slot]         = Slot{};
    server.slots[slot].replica = true;
}

// vr_geomod_room <brushes>: how many a replica can hold (after its vr_geomod_replica), no less than the smallest
// platform's: a client cannot stop the others' carving. 0: a record did not fit: it keeps the world it has, is sent no
// more of them and limits the carving no more.
void room_f()
{
    const int slot = asking();
    if (slot < 0 || !server.slots[slot].replica || Cmd_Argc() < 2)
    {
        return;
    }
    Slot&     s    = server.slots[slot];
    const int room = Q_atoi(Cmd_Argv(1));
    if (room > 0)
    {
        s.room = za::max(room, brushes::smallestCapacity() - floodSlots);
        return;
    }
    s.full = true;
    s.answers.clear();
    Con_DPrintf("geomodnet: slot %d has no room for more carving: sent no more records\n", slot);
}

// vr_geomod_resend <record>: a replica's replay came out otherwise, or it never had that record: its pieces as they
// are. One answer at a time (a replica waits for each), and only a record it was sent.
void resend_f()
{
    const int slot = asking();
    if (slot < 0 || Cmd_Argc() < 2)
    {
        return;
    }
    Slot&           s   = server.slots[slot];
    const za::SizeT seq = static_cast<za::SizeT>(Q_atoi(Cmd_Argv(1)));
    if (!s.replica || s.full || !s.answers.empty() || seq >= s.next || seq >= server.history.size())
    {
        return;
    }
    encode(server.history[seq].op, true, true, s.answers);
    Con_DPrintf("geomodnet: record %d's pieces sent to slot %d as they are\n", static_cast<int>(seq), slot);
}

} // namespace
Recorder::Recorder() : on(recordsHere() && !server.recording)
{
    if (on)
    {
        server.recording = true;
        lastCut          = none;
        brushes::setJournal(&j);
    }
}

Recorder::~Recorder()
{
    if (on)
    {
        brushes::setJournal(nullptr);
        server.recording = false;
    }
}

void Recorder::promote(const glm::dvec3& lo, const glm::dvec3& hi, const brushes::Journal& made)
{
    if (!on)
    {
        return;
    }
    Op op;
    op.kind = Kind::Promote;
    op.lo   = lo;
    op.hi   = hi;
    keep(op, made);
    keep(op, j);
    commit(static_cast<Op&&>(op));
}

void Recorder::cut(const deform::Carve& s, const za::Vector<deform::FacetPlane>& facets)
{
    if (!on)
    {
        return;
    }
    Op op;
    op.kind   = Kind::Cut;
    op.shape  = s;
    op.facets = facets;
    keep(op, j);
    if (op.made.empty() && op.removed.empty())
    {
        return; // (Path 1's chunks alone: no world piece)
    }
    commit(static_cast<Op&&>(op));
    lastCut = server.history.size() - 1;
}

void Recorder::cutMerge(const deform::Carve& s, const za::Vector<deform::FacetPlane>& facets)
{
    if (!on)
    {
        return;
    }
    Op op;
    op.kind = Kind::CutMerge;
    // The compact replay describes an unrestricted shape. Send the actual edited pieces for a
    // chainsaw cut so that clients never replay a drill sphere across a wood/stone boundary.
    op.asIs   = s.woodOnly;
    op.shape  = s;
    op.facets = facets;
    keep(op, j);
    if (op.made.empty() && op.removed.empty())
    {
        return; // (Path 1's chunks alone: no world piece)
    }
    commit(static_cast<Op&&>(op));
    lastCut = server.history.size() - 1;
}

void Recorder::merge(const glm::dvec3& lo, const glm::dvec3& hi)
{
    if (!on)
    {
        return;
    }
    Op op;
    op.kind = Kind::Merge;
    op.lo   = lo;
    op.hi   = hi;
    keep(op, j);
    if (op.made.empty() && op.removed.empty())
    {
        return;
    }
    commit(static_cast<Op&&>(op));
}

void Recorder::pieces()
{
    if (!on)
    {
        return;
    }
    Op op;
    op.kind = Kind::Merge; // (its region unused: taken as they are, nothing replayed)
    op.asIs = true;
    keep(op, j);
    if (op.made.empty() && op.removed.empty())
    {
        return;
    }
    commit(static_cast<Op&&>(op));
}

void noteRubble(const carveview::Burst& burst)
{
    if (!recordsHere() || lastCut >= server.history.size())
    {
        return;
    }
    Record& r   = server.history[lastCut];
    r.op.rubble = burst;
    r.wire.clear(); // (made again with it, if not sent yet)
    lastCut = none;
}

void noteLoaded()
{
    if (!recordsHere())
    {
        return;
    }
    Op op;
    op.kind  = Kind::Loaded;
    op.asIs  = true;
    op.boxes = geomod::boxList();
    brushes::forEach([&](const brushes::Brush& b)
    {
        if (geomod::isWorldPiece(b.group))
        {
            op.made.pushBack(b);
        }
    });
    if (op.made.empty() && op.boxes.empty())
    {
        return;
    }
    commit(static_cast<Op&&>(op));
}

void serverFrame()
{
    const za::U32 liqSerial = geomodwater::injectionSerial();
    if (!sv.active || (!geomod::enabled() && server.history.empty() && liqSerial == 0))
    {
        return; // (the destructible world off and nothing carved, nor loaded carved: no QVR_SVC_GEOMOD at all)
    }
    const int n = za::min(svs.maxclients, maxSlots);
    for (int i = 0; i < n; ++i)
    {
        client_t* c = svs.clients + i;
        Slot&     s = server.slots[i];
        if (!c->active)
        {
            if (s.replica)
            {
                s = Slot{};
            }
            continue;
        }
        if (!s.replica || VR_ReliableBacklogBytes(i) > 0) // (backed up: the rest once he has had what waits)
        {
            continue;
        }
        if (!s.live && s.answers.empty() && s.next >= server.history.size() && c->message.cursize + 8 < messageRoom)
        {
            Writer w; // (its history all written)
            head(w, Msg::Live);
            SZ_Write(&c->message, w.b.data(), static_cast<int>(w.b.size()));
            s.live = true;
        }
        if (s.liquidSerial != liqSerial && c->message.cursize + 320 < messageRoom)
        {
            za::Vector<geomodwater::SavedInjection> list;
            geomodwater::snapshotInjections(list);
            Writer w;
            head(w, Msg::Liquids);
            const int cnt = za::min(static_cast<int>(list.size()), 32);
            w.u8(cnt);
            for (int li = 0; li < cnt; ++li)
            {
                w.i16(list[static_cast<za::SizeT>(li)].seed.x);
                w.i16(list[static_cast<za::SizeT>(li)].seed.y);
                w.i16(list[static_cast<za::SizeT>(li)].seed.z);
                w.u8(list[static_cast<za::SizeT>(li)].contents & 0xff);
                w.i16(list[static_cast<za::SizeT>(li)].volume);
            }
            SZ_Write(&c->message, w.b.data(), static_cast<int>(w.b.size()));
            s.liquidSerial = liqSerial;
        }
        if (s.full)
        {
            continue;
        }
        int budget = frameBytes;
        while (budget > 0 && c->message.cursize < messageRoom)
        {
            const za::Vector<za::U8>* blob   = nullptr;
            const bool                answer = s.part == 0 && !s.answers.empty(); // (never inside a record's messages)
            if (answer)
            {
                blob = &s.answers[0];
            }
            else if (s.next < server.history.size())
            {
                Record& r = server.history[s.next];
                if (r.wire.empty())
                {
                    encode(r.op, r.op.asIs, false, r.wire);
                }
                blob = &r.wire[s.part];
            }
            if (!blob)
            {
                break;
            }
            const int len = static_cast<int>(blob->size());
            if (c->message.cursize + len > c->message.maxsize - 64)
            {
                break;
            }
            SZ_Write(&c->message, blob->data(), len);
            budget -= len;
            s.bytes += static_cast<za::U64>(len);
            if (answer)
            {
                s.answers.erase(s.answers.begin());
            }
            else if (++s.part >= server.history[s.next].wire.size())
            {
                s.part = 0;
                ++s.next;
                ++s.records;
            }
        }
    }
}

int carveRoom()
{
    int       room = brushes::capacity();
    const int n    = recordsHere() ? za::min(svs.maxclients, maxSlots) : 0;
    for (int i = 0; i < n; ++i)
    {
        const Slot& s = server.slots[i];
        if (svs.clients[i].active && s.replica && !s.full && s.room > 0)
        {
            room = za::min(room, s.room);
        }
    }
    return room;
}

bool hiddenFrom(const edict_t* ent, int slot)
{
    if (slot < 0 || slot >= maxSlots || geomod::boxCount() == 0 || !ent->v.model)
    {
        return false;
    }
    const brushes::Brush* b = brushes::find(brushes::ofModel(PR_GetString(ent->v.model)));
    if (!b || !geomod::isWorldPiece(b->group))
    {
        return false;
    }
    Slot& s = server.slots[slot];
    if (s.replica)
    {
        ++s.piecesHidden;
        return true;
    }
    ++s.piecesSent;
    return false;
}


namespace
{
int recordedEdits()
{
    return static_cast<int>(server.history.size());
}
DoorReport inspectDoors()
{
    const auto& stats = geomoddoors::stats();
    const int   body  = stats.lastBody;
    Hash        h;
    if (sv.active && body > 0 && body < sv.qcvm.num_edicts)
    {
        const progs::ServerVm vm;
        const edict_t*        e = EDICT_NUM(body);
        h.bytes(e->v.origin, sizeof(e->v.origin));
        h.bytes(e->v.angles, sizeof(e->v.angles));
    }
    return {stats.blown + stats.fell, h.h};
}
void printSenderStats()
{
    const int n = za::min(svs.maxclients, maxSlots);
    for (int i = 0; i < n; ++i)
    {
        const Slot& s = server.slots[i];
        if (!svs.clients[i].active)
        {
            continue;
        }
        Con_Printf(
            "geomodnet_stats: slot=%d replica=%d records=%d/%d bytes=%llu pieces_sent=%d pieces_held=%d answers=%d full=%d "
            "carve_room=%d brushes=%d\n",
            i,
            s.replica ? 1 : 0,
            s.records,
            static_cast<int>(server.history.size()),
            static_cast<unsigned long long>(s.bytes),
            s.piecesSent,
            s.piecesHidden,
            static_cast<int>(s.answers.size()),
            s.full ? 1 : 0,
            carveRoom(),
            brushes::count());
    }
}

// Dedicated hosts have the same records as a listen server and no client view.
QVR_DEBUG_CMD void serverNet_f()
{
    if (Cmd_Argc() > 1 && !q_strcasecmp(Cmd_Argv(1), "hash"))
    {
        int        pieces{};
        const auto hash = worldHash(pieces);
        Con_Printf("geomodnet_hash: side=server pieces=%d boxes=%d hash=%08x records=%d\n",
                   pieces,
                   geomod::boxCount(),
                   hash,
                   recordedEdits());
        return;
    }
    printSenderStats();
}

// These operations use the same clipping and promotion code as local blasts.
// A checksum mismatch is undone before the client requests the server's pieces.
// A replay's pieces undone: those it made removed, those it removed made again (their ids), the boxes as before.
void undo(const brushes::Journal& j, const za::Vector<glm::dvec3>& boxesBefore)
{
    if (VR_HostsWorld())
        return;
    brushes::setReplica(true);
    for (za::SizeT i = j.made.size(); i > 0; --i)
    {
        (void)brushes::remove(j.made[i - 1].id);
    }
    for (const brushes::Brush& b : j.removed)
    {
        (void)brushes::create(b, b.id);
    }
    geomod::setBoxes(boxesBefore);
    brushes::setReplica(false);
}

// All of the record or none of it (false): a piece removed whose own found no room left a hole into the void.
bool takePieces(const Op& op, brushes::Journal& j)
{
    if (VR_HostsWorld())
        return false;
    brushes::setReplica(true);
    brushes::setJournal(&j);
    for (const int id : op.removed)
    {
        (void)brushes::remove(id);
    }
    bool fits = true;
    for (za::SizeT i = 0; i < op.made.size() && fits; ++i)
    {
        fits = brushes::create(op.made[i], op.made[i].id) == op.made[i].id;
    }
    brushes::setJournal(nullptr);
    brushes::setReplica(false);
    if (!fits)
    {
        undo(j, geomod::boxList());
        return false;
    }
    if (op.kind == Kind::Loaded)
    {
        geomod::setBoxes(op.boxes);
    }
    else if (op.kind == Kind::Promote)
    {
        za::Vector<glm::dvec3> boxes = geomod::boxList();
        boxes.pushBack(op.lo);
        boxes.pushBack(op.hi);
        geomod::setBoxes(boxes);
    }
    return true;
}
bool applyEdit(const Op& op, bool live, brushes::Journal& j)
{
    if (VR_HostsWorld())
        return false;
    j.ids   = op.ids;
    bool ok = true;
    brushes::setReplica(true);
    brushes::setJournal(&j);
    switch (op.kind)
    {
        case Kind::Promote:
        {
            geomod::PromoteStats st;
            ok = geomod::promote(op.lo, op.hi, st);
            break;
        }
        case Kind::Cut:
        {
            deform::WorldCarveStats st;
            ok = deform::carveWorld(op.shape, 1, st, false, true, &op.facets) && st.made >= 0;
            break;
        }
        case Kind::Merge:
            (void)blastcarve::mergeIn(op.lo, op.hi);
            break;
        case Kind::CutMerge:
        {
            int made = 0;
            ok       = hull::carvedWorldModel() != nullptr;
            if (ok)
            {
                // (carveislands: the islands the cut takes away fall as this client's own debris, as its rubble)
                (void)blastcarve::cutMergeIn(op.shape, op.facets, made, live);
                ok = made >= 0;
            }
            break;
        }
        case Kind::Loaded:
            break;
    }
    brushes::setJournal(nullptr);
    brushes::setReplica(false);

    return ok;
}
} // namespace

void registerSender()
{
    bind({geomod::prepare,
          applyEdit,
          takePieces,
          undo,
          geomod::textureAt,
          inspectDoors,
          recordedEdits,
          printSenderStats,
          [] { geomod::joinStaged(); },
          geomod::stagedPreviewRunning});
    if (isDedicated)
        Cmd_AddCommand("vr_geomod_net", serverNet_f);
    Cmd_AddCommand_ClientCommand("vr_geomod_replica", replica_f);
    Cmd_AddCommand_ClientCommand("vr_geomod_resend", resend_f);
    Cmd_AddCommand_ClientCommand("vr_geomod_room", room_f);
}
} // namespace qvr::geomodnet
// ---------------------------------------------------------------------------------------------------------------------
// The engine's hooks.

extern "C" int VR_GeomodHiddenFrom(const edict_t* ent, const edict_t* clent)
{
    if (!clent || !sv.active)
    {
        return 0;
    }
    return qvr::geomodnet::hiddenFrom(ent, NUM_FOR_EDICT(const_cast<edict_t*>(clent)) - 1) ? 1 : 0;
}
