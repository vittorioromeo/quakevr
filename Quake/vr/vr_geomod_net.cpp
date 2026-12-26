// vr_geomod_net.cpp -- the carved world in multiplayer; see vr_geomod_net.hpp and docs/vr-port/DEFORMATION.md ("Path 3
// stage D").

#include "q_types.h"
#include <string.h>
#include <glm/vec3.hpp>
#include <glm/common.hpp>
#include <glm/trigonometric.hpp>
#include "common.h"
#include "mathlib.h"
#include "cmd.h"
#include "console.h"
#include "edict.h"
#include "client.h"
#include "render.h"
#include "gl_model.h"
#include "glquake.h"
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
#include "vr_geomod_replay.hpp"
#include "vr_brushes.hpp"
#include "vr_deform.hpp"
#include "vr_files.hpp"
#include "vr_geomod.hpp"
#include "vr_geomod_water.hpp"
#include "vr_worldcells.hpp"
#include "vr_hull.hpp"
#include "vr_mem.hpp"
#include "vr_protocol.hpp"
#include "vr_rubble.hpp"
#include "vr_drillfx.hpp"
#include "vr_testkit.hpp"
#include "vr_trace_client.hpp"
#include "vr_svstatus.hpp"
#include "vr_worldrelight.hpp"
#include "vr_geom.hpp"
#include "vr_geomod_net.hpp"
#include "vr_geomod_wire.hpp"
namespace qvr::geomodnet
{
using namespace wire;
namespace
{
// Every world piece's, in id order (vr_geomod_net hash: the server's and a replica's compared).
[[nodiscard]] za::U32 worldHash(int& pieces)
{
    Hash h;
    pieces = 0;
    brushes::forEach([&](const brushes::Brush& b)
    {
        if (geomod::isWorldPiece(b.group))
        {
            h.brush(b);
            ++pieces;
        }
    });
    return h.h;
}

// ---------------------------------------------------------------------------------------------------------------------
// xplatmath: where two machines' pieces part. A replay that was not the server's says where its pieces first differ
// from the server's (when those come: the field, both values and their bits); vr_geomod_net dump writes every brush's
// numbers as their bits, for two machines' files to be compared (Misc/quakevr/xplat_hash_check.py).

constexpr int         faceFieldCount = brushes::faceNumberCount;
constexpr const char* faceFieldNames[faceFieldCount] =
    {"normal.x",
     "normal.y",
     "normal.z",
     "dist",
     "uAxis.x",
     "uAxis.y",
     "uAxis.z",
     "vAxis.x",
     "vAxis.y",
     "vAxis.z",
     "uOffset",
     "vOffset",
     "rotation",
     "scaleU",
     "scaleV"};

[[nodiscard]] za::U64 bitsOf(double d)
{
    za::U64 u = 0;
    ZA_MEMCPY(&u, &d, sizeof(u));
    return u;
}

void sayDifference(za::U32 seq, const za::Vector<brushes::Brush>& here, const za::Vector<brushes::Brush>& server)
{
    int       piecesDiffer = 0, numbers = 0;
    double    most       = 0.0;
    char      first[320] = "";
    const int n          = static_cast<int>(za::min(here.size(), server.size()));
    for (int i = 0; i < n; ++i)
    {
        const brushes::Brush& a       = here[static_cast<za::SizeT>(i)];
        const brushes::Brush& b       = server[static_cast<za::SizeT>(i)];
        bool                  differs = a.id != b.id || a.group != b.group || a.faces.size() != b.faces.size();
        if (differs && !first[0])
        {
            q_snprintf(first,
                       sizeof(first),
                       "piece %d: id %d (the server's %d), group %d (%d), %d faces (%d)",
                       i,
                       a.id,
                       b.id,
                       a.group,
                       b.group,
                       static_cast<int>(a.faces.size()),
                       static_cast<int>(b.faces.size()));
        }
        const int nf = static_cast<int>(za::min(a.faces.size(), b.faces.size()));
        for (int k = 0; k < nf; ++k)
        {
            const brushes::Face& fa = a.faces[static_cast<za::SizeT>(k)];
            const brushes::Face& fb = b.faces[static_cast<za::SizeT>(k)];
            if (strncmp(fa.texture, fb.texture, sizeof(fa.texture)) != 0)
            {
                differs = true;
                if (!first[0])
                {
                    q_snprintf(first, sizeof(first), "piece %d face %d: texture %.16s (%.16s)", i, k, fa.texture, fb.texture);
                }
            }
            double va[faceFieldCount], vb[faceFieldCount];
            brushes::faceNumbers(fa, va);
            brushes::faceNumbers(fb, vb);
            for (int m = 0; m < faceFieldCount; ++m)
            {
                if (bitsOf(va[m]) == bitsOf(vb[m]))
                {
                    continue;
                }
                differs = true;
                ++numbers;
                most = za::max(most, za::abs(va[m] - vb[m]));
                if (!first[0])
                {
                    q_snprintf(first,
                               sizeof(first),
                               "piece %d face %d %s: %.17g (%016llx), the server's %.17g (%016llx)",
                               i,
                               k,
                               faceFieldNames[m],
                               va[m],
                               static_cast<unsigned long long>(bitsOf(va[m])),
                               vb[m],
                               static_cast<unsigned long long>(bitsOf(vb[m])));
                }
            }
        }
        piecesDiffer += differs ? 1 : 0;
    }
    Con_Printf(
        "geomodnet: record %u here against the server's: %d of %d pieces differ (%d made here), %d numbers, the "
        "most by %.3g; first: %s\n",
        seq,
        piecesDiffer,
        static_cast<int>(server.size()),
        static_cast<int>(here.size()),
        numbers,
        most,
        first[0] ? first : "none");
}

// vr_geomod_net dump <file>: every brush (its id, group, faces: texture and numbers as their bits) and the carved
// boxes into <game folder>/<file>.
void dumpTo(const char* name)
{
    za::String text;
    text += va("// vr_geomod_net dump: %s, boxes %d\n", svstatus::local().active ? "server" : "client", geomod::boxCount());
    for (const glm::dvec3& p : geomod::boxList())
    {
        text += va("box %016llx %016llx %016llx\n",
                   static_cast<unsigned long long>(bitsOf(p.x)),
                   static_cast<unsigned long long>(bitsOf(p.y)),
                   static_cast<unsigned long long>(bitsOf(p.z)));
    }
    int count = 0;
    brushes::forEach([&](const brushes::Brush& b)
    {
        ++count;
        text += va("brush %d group %d faces %d\n", b.id, b.group, static_cast<int>(b.faces.size()));
        for (const brushes::Face& f : b.faces)
        {
            double v[faceFieldCount];
            brushes::faceNumbers(f, v);
            text += va(" %.16s", f.texture);
            for (const double d : v)
            {
                text += va(" %016llx", static_cast<unsigned long long>(bitsOf(d)));
            }
            text += "\n";
        }
    });
    const za::String path{va("%s/%s", com_gamedir, name)};
    const bool       ok = files::writeText(path.cStr(), text);
    Con_Printf("geomodnet_dump: %d brushes into %s%s\n", count, path.cStr(), ok ? "" : ": NOT written");
}

// vr_geomod_net xplat: the carved world's hashes that two machines' runs of the same script compare
// (xplat_hash_check.py): the world pieces, every brush, the boxes, the floods, the relit light, the doors' last body.
int xplatWaits = 0; // seat-shared: the frames vr_geomod_net xplat waited for the relight and the floods (one console)

// The C library's sine and cosine against geom::portableSinCos over the carve's angles (a cylinder's sides, a crater's
// golden-angle facets, 512 more): each's hash, and how many of the library's differ from the portable ones. Two
// machines' libm hashes differing is why the shapes use the portable ones (xplatmath).
void trigHashes(za::U32& libm, za::U32& portable, int& differ)
{
    Hash      lh, ph;
    int       n     = 0;
    const int count = 6 + 7 + 6 * 41 + 24 + 512;
    differ          = 0;
    for (int k = 0; k < count && n < count; ++k, ++n)
    {
        double a = 0.0;
        if (k < 24)
        {
            a = 2.39996322972865332 * k; // (blastcarve's golden angle)
        }
        else if (k < 24 + 512)
        {
            a = (k - 24) * 0.1234567;
        }
        else
        {
            const int j = k - 24 - 512, sides = 6 + j / 41, i = j % 41;
            a = i < sides ? 2.0 * 3.14159265358979323846 * i / sides : 0.0; // (deform's cylinder sides)
        }
        const double ls = za::sin(a), lc = za::cos(a);
        double       ps = 0.0, pc = 0.0;
        geom::portableSinCos(a, ps, pc);
        lh.num(ls);
        lh.num(lc);
        ph.num(ps);
        ph.num(pc);
        differ += (bitsOf(ls) != bitsOf(ps)) + (bitsOf(lc) != bitsOf(pc));
    }
    libm     = lh.h;
    portable = ph.h;
}

void sayXplat(const char* label)
{
    // (said once the relight is idle and no flood rises: what they end on, not how far they got; 60 s at most)
    if ((!worldrelight::idle() || geomodwater::stats().rising > 0) && xplatWaits < 72 * 60)
    {
        ++xplatWaits;
        Cbuf_InsertText(va("wait\nvr_geomod_net xplat %s\n", label));
        return;
    }
    xplatWaits   = 0;
    za::U32 libm = 0, portable = 0;
    int     trigDiffer = 0;
    trigHashes(libm, portable, trigDiffer);
    int           pieces = 0;
    const za::U32 world  = worldHash(pieces);
    Hash          all;
    int           count = 0;
    brushes::forEach([&](const brushes::Brush& b)
    {
        all.brush(b);
        ++count;
    });
    Hash boxes;
    for (const glm::dvec3& p : geomod::boxList())
    {
        boxes.vec(p);
    }
    const geomodwater::Stats ws   = geomodwater::stats();
    const auto               door = runtime().doors();
    Con_Printf(
        "geomodnet_xplat: label=%s pieces=%d world=%08x brushes=%d all=%08x boxes=%d boxhash=%08x\ngeomodnet_xplat: floods=%d cells=%d "
        "water=%08x\ngeomodnet_xplat: relit=%d relight=%016llx relight_idle=%d doors=%d door_body=%08x\n"
        "geomodnet_xplat: libm=%08x portable=%08x libm_vs_portable=%d\n",
        label,
        pieces,
        world,
        count,
        all.h,
        geomod::boxCount(),
        boxes.h,
        ws.floods,
        ws.cells,
        ws.hash,
        worldrelight::stats().relit,
        static_cast<unsigned long long>(worldrelight::hash()),
        worldrelight::idle() ? 1 : 0,
        door.count,
        door.hash,
        libm,
        portable,
        trigDiffer);
}

[[nodiscard]] double readF64()
{
    const za::U64 lo = static_cast<za::U32>(MSG_ReadLong());
    const za::U64 hi = static_cast<za::U32>(MSG_ReadLong());
    const za::U64 v  = lo | (hi << 32);
    double        d  = 0.0;
    ZA_MEMCPY(&d, &v, sizeof(d));
    return d;
}

[[nodiscard]] glm::dvec3 readVec()
{
    glm::dvec3 v;
    v.x = readF64();
    v.y = readF64();
    v.z = readF64();
    return v;
}

[[nodiscard]] float readF32()
{
    const za::U32 v = static_cast<za::U32>(MSG_ReadLong());
    float         f = 0.f;
    ZA_MEMCPY(&f, &v, sizeof(f));
    return f;
}

[[nodiscard]] brushes::Brush readBrush()
{
    brushes::Brush b;
    b.id        = MSG_ReadShort();
    b.group     = MSG_ReadLong();
    const int n = MSG_ReadByte();
    for (int i = 0; i < n && !msg_badread; ++i)
    {
        brushes::Face f;
        f.normal = readVec();
        f.dist   = readF64();
        q_strlcpy(f.texture, MSG_ReadString(), sizeof(f.texture));
        f.uAxis    = readVec();
        f.vAxis    = readVec();
        f.uOffset  = readF64();
        f.vOffset  = readF64();
        f.rotation = readF64();
        f.scaleU   = readF64();
        f.scaleV   = readF64();
        b.faces.pushBack(f);
    }
    return b;
}

// The edit's own part: its kind and what makes it.
void readEdit(Op& op)
{
    op.seq  = static_cast<za::U32>(MSG_ReadLong());
    op.kind = static_cast<Kind>(MSG_ReadByte());
    switch (op.kind)
    {
        case Kind::Promote:
        case Kind::Merge:
            op.lo = readVec();
            op.hi = readVec();
            break;
        case Kind::Cut:
        case Kind::CutMerge:
        {
            op.shape.kind   = static_cast<deform::ShapeKind>(MSG_ReadByte());
            op.shape.a      = readVec();
            op.shape.b      = readVec();
            op.shape.radius = readF64();
            const int n     = MSG_ReadShort();
            for (int i = 0; i < n && !msg_badread; ++i)
            {
                deform::FacetPlane f;
                f.n = readVec();
                f.d = readF64();
                op.facets.pushBack(f);
            }
            break;
        }
        case Kind::Loaded:
            break;
    }
}

void readRubble(Rubble& r)
{
    const int on = MSG_ReadByte();
    r.on         = on != 0;
    r.drill      = on == 2;
    if (r.on)
    {
        q_strlcpy(r.texture, MSG_ReadString(), sizeof(r.texture));
        r.at.x     = readF32();
        r.at.y     = readF32();
        r.at.z     = readF32();
        r.normal.x = readF32();
        r.normal.y = readF32();
        r.normal.z = readF32();
        r.radius   = readF32();
        r.seed     = static_cast<za::U32>(MSG_ReadLong());
    }
}

// ---------------------------------------------------------------------------------------------------------------------
// The client: its replica's state.

struct Replica
{
    za::U32                    expect{0}; // the next record's number
    bool                       waiting{false};
    bool                       waitDrill{false}; // play this live bore's break when its replacement pieces arrive
    za::U32                    waitSeq{0};       // the record whose pieces it asked for
    za::Vector<Op>             held;             // records come while it waits (made after the answer)
    Op                         incoming;         // pieces as they are, coming (Begin .. End)
    bool                       receiving{false};
    int                        replayed{0}, mismatches{0}, answers{0}, loaded{0};
    bool                       forceMismatch{false};
    bool                       forceLose{false};
    int                        lost{0};     // records that never came, asked for
    bool                       full{false}; // a record did not fit: the world kept as it was, none after it made
    bool                       live{false}; // the history all had (a late joiner throws no rubble for the old craters)
    za::U64                    bytes{0};
    za::Vector<entity_t>       ents;       // [brush id - 1]: its piece drawn
    za::Vector<entity_t>       groupEnts;  // geomodcap2: a group's model drawn (a cell's world pieces as one)
    za::Vector<brushes::Brush> mismatched; // the last replay not the server's: its pieces (compared with the server's)
    za::U32                    mismatchedSeq{0};
};
Replica replica; // seat-shared: the remote client's connection (seat 0's: one per connection)

void resetReplica()
{
    replica = Replica{};
}
mem::Reset clientStateReset{"geomod net replica", mem::ResetEvent::ClientWorld, mem::ResetPhase::State, &resetReplica}; // seat-shared: a registration

[[nodiscard]] bool isReplica()
{
    return !svstatus::local().active && cls.state == ca_connected && cl.worldmodel && !cls.demoplayback;
}

void throwRubble(const Rubble& r)
{
    if (r.on && r.drill)
    {
        drillfx::carved(r.at, r.normal, r.radius, r.texture, r.seed); // (its own settings: vr_drill_fx)
        return;
    }
    if (!r.on || vr_geomod_rubble.value == 0.f)
    {
        return;
    }
    rubble::spawn(r.texture, r.at, r.normal, r.radius, rubble::countFor(r.texture, r.radius), r.seed);
}

void tell(const char* command)
{
    auto& requests = cls.message;
    MSG_WriteByte(&requests, clc_stringcmd);
    MSG_WriteString(&requests, command);
}

void ask(za::U32 seq)
{
    tell(va("vr_geomod_resend %u", seq));
}

// Pieces as they are: those the server removed gone, its pieces made with its ids, the boxes its (a promote's box with
// them). False: they do not fit this client's brush budget (nothing changed): the carving after them is not followed.
bool applyAsIs(const Op& op)
{
    brushes::Journal j;
    int              before = 0, after = 0;
    const za::U32    was = worldHash(before);
    if (!runtime().pieces(op, j))
    {
        const bool same = worldHash(after) == was;
        Con_Printf("geomodnet: record %u did not fit: %s (%d pieces, %d before)\n",
                   op.seq,
                   same ? "the world as it was" : "the world CHANGED",
                   after,
                   before);
        Con_Printf("This map is carved more than there is room for here (%d brushes: vr_brush_budget_mb): new holes are not shown.\n",
                   brushes::capacity());
        replica.full      = true;
        replica.waiting   = false;
        replica.waitDrill = false;
        replica.held.clear();
        tell("vr_geomod_room 0");
        return false;
    }
    if (op.kind == Kind::Loaded)
        ++replica.loaded;
    const za::U32 sum = checksum(j.made, j.removed);
    Con_Printf("geomodnet: record %u's pieces taken as they are (%d made, %d removed): checksum %08x, %s\n",
               op.seq,
               static_cast<int>(j.made.size()),
               static_cast<int>(j.removed.size()),
               sum,
               sum == op.sum ? "the server's" : "NOT the server's");
    if (op.reply && replica.mismatchedSeq == op.seq && !replica.mismatched.empty())
    {
        sayDifference(op.seq, replica.mismatched, j.made); // (xplatmath: where this machine's replay parted)
        replica.mismatched.clear();
    }
    return true;
}

// An edit made again here; its checksum not the server's: undone and its pieces asked for (the records after it wait).
void replay(const Op& op)
{
    const za::Vector<glm::dvec3> before = geomod::boxList();
    brushes::Journal             j;
    const bool                   ok  = runtime().edit(op, replica.live, j);
    za::U32                      sum = checksum(j.made, j.removed);
    if (replica.forceMismatch)
    {
        sum ^= 0x5a5a5a5au; // (vr_geomod_net mismatch: the test's fallback)
        replica.forceMismatch = false;
    }
    ++replica.replayed;
    const bool match = ok && sum == op.sum;
    if (replica.live && (!op.rubble.drill || match))
    {
        throwRubble(op.rubble);
    }
    if (match)
    {
        return;
    }
    ++replica.mismatches;
    Con_Printf(
        "geomodnet: record %u made otherwise here (checksum %08x, the server's %08x; %d pieces made, the "
        "server's %d): undone, its pieces asked for\n",
        op.seq,
        sum,
        op.sum,
        static_cast<int>(j.made.size()),
        static_cast<int>(op.ids.size()));
    replica.mismatched    = j.made;
    replica.mismatchedSeq = op.seq;
    runtime().undo(j, before);
    replica.waiting   = true;
    replica.waitDrill = replica.live && op.rubble.on && op.rubble.drill;
    replica.waitSeq   = op.seq;
    ask(op.seq);
}

void process(Op&& op)
{
    if (replica.full || op.seq < replica.expect)
    {
        return; // (had: another seat's copy)
    }
    if (op.seq > replica.expect)
    {
        Con_Printf("geomodnet: record %u never came (%u did): its pieces asked for\n", replica.expect, op.seq);
        ++replica.lost;
        replica.waiting   = true;
        replica.waitDrill = false;
        replica.waitSeq   = replica.expect;
        replica.held.pushBack(static_cast<Op&&>(op));
        ask(replica.waitSeq);
        return;
    }
    replica.expect = op.seq + 1;
    if (op.asIs)
    {
        (void)applyAsIs(op);
        return;
    }
    replay(op);
}

void handle(Op&& op)
{
    if (op.reply)
    {
        if (!replica.waiting || op.seq != replica.waitSeq)
        {
            return;
        }
        if (!applyAsIs(op))
        {
            return;
        }
        replica.expect = op.seq + 1;
        if (replica.waitDrill)
        {
            throwRubble(op.rubble);
            replica.waitDrill = false;
        }
        ++replica.answers;
        replica.waiting     = false;
        za::Vector<Op> held = static_cast<za::Vector<Op>&&>(replica.held);
        replica.held.clear();
        for (Op& h : held)
        {
            if (replica.waiting)
            {
                replica.held.pushBack(static_cast<Op&&>(h));
                continue;
            }
            process(static_cast<Op&&>(h));
        }
        return;
    }
    if (replica.forceLose)
    {
        replica.forceLose = false; // (vr_geomod_net lose: the test's lost record)
        return;
    }
    if (replica.waiting)
    {
        // History queued behind a mismatch may only be processed after the live marker.
        if (!replica.live)
        {
            op.rubble.on = false;
        }
        replica.held.pushBack(static_cast<Op&&>(op));
        return;
    }
    process(static_cast<Op&&>(op));
}

// vr_geomod_net <hash | stats | mismatch | lose | predict 0/1>: the carved world's pieces' hash (the server's, a
// replica's), the records sent and the world pieces sent or held back as entities (each slot's), a replica's replays;
// mismatch: the next replay's checksum made wrong (the fallback's test); lose: the next record dropped as if it never
// came; predict 0: a replica's prediction and traces meet the compiled world (the test's red run); aim x y z yaw: this
// client's own aiming traces 256 along the yaw from x y z (geomodcltrace: how far the map as compiled lets a line go,
// the teleport's box and the crosshair's point as they trace it, a hand's line: worldtrace's, through the carved
// world).
QVR_DEBUG_CMD void net_f()
{
    const char* what = Cmd_Argc() > 1 ? Cmd_Argv(1) : "stats";
    if (!q_strcasecmp(what, "predict"))
    {
        setMeetsPieces(!(Cmd_Argc() > 2 && Q_atoi(Cmd_Argv(2)) == 0));
        Con_Printf("geomodnet: the prediction and the client's traces meet the carved world: %s\n",
                   meetsPiecesSetting() ? "on" : "off");
        return;
    }
    if (!q_strcasecmp(what, "aim"))
    {
        if (Cmd_Argc() < 6 || !cl.worldmodel)
        {
            Con_Printf("vr_geomod_net aim <x> <y> <z> <yaw>: needs a map\n");
            return;
        }
        constexpr float reach = 256.f;
        const float     yaw   = glm::radians(Q_atof(Cmd_Argv(5)));
        const glm::vec3 from{Q_atof(Cmd_Argv(2)), Q_atof(Cmd_Argv(3)), Q_atof(Cmd_Argv(4))};
        const glm::vec3 to = from + glm::vec3{za::cos(yaw), za::sin(yaw), 0.f} * reach;
        trace_t         compiled;
        ZA_MEMSET(&compiled, 0, sizeof(compiled));
        compiled.fraction = 1.f;
        compiled.allsolid = true;
        vec3_t a{from.x, from.y, from.z}, b{to.x, to.y, to.z};
        VectorCopy(b, compiled.endpos);
        SV_RecursiveHullCheck(cl.worldmodel->hulls, 0, 0.f, 1.f, a, b, &compiled);
        // (vr_teleport.cpp's box and vr_crosshair.cpp's point, by worldtrace::move as they call it)
        const auto  tele  = worldtrace::move(from, {-6.f, -6.f, -12.f}, {6.f, 6.f, 12.f}, to, MOVE_NORMAL);
        const auto  xhair = worldtrace::move(from, glm::vec3{0.f}, glm::vec3{0.f}, to, MOVE_NOMONSTERS);
        const float hand  = worldtrace::line(from, to);
        Con_Printf("geomodnet_aim: compiled=%.1f tele=%.1f xhair=%.1f hand=%.1f boxes=%d\n",
                   static_cast<double>(compiled.fraction * reach),
                   static_cast<double>(tele ? tele->fraction * reach : -1.f),
                   static_cast<double>(xhair ? xhair->fraction * reach : -1.f),
                   static_cast<double>(hand * reach),
                   geomod::boxCount());
        return;
    }
    if (!q_strcasecmp(what, "mismatch"))
    {
        replica.forceMismatch = true;
        Con_Printf("geomodnet: the next replay's checksum made wrong\n");
        return;
    }
    if (!q_strcasecmp(what, "lose"))
    {
        replica.forceLose = true;
        Con_Printf("geomodnet: the next record dropped\n");
        return;
    }
    if (!q_strcasecmp(what, "dump"))
    {
        dumpTo(Cmd_Argc() > 2 ? Cmd_Argv(2) : "geomod_dump.txt");
        return;
    }
    if (!q_strcasecmp(what, "xplat"))
    {
        sayXplat(Cmd_Argc() > 2 ? Cmd_Argv(2) : "-");
        return;
    }
    if (!q_strcasecmp(what, "hash"))
    {
        int           pieces = 0;
        const za::U32 h      = worldHash(pieces);
        Con_Printf("geomodnet_hash: side=%s pieces=%d boxes=%d hash=%08x records=%d\n",
                   svstatus::local().active ? "server" : "replica",
                   pieces,
                   geomod::boxCount(),
                   h,
                   svstatus::local().active ? runtime().records() : static_cast<int>(replica.expect));
        return;
    }
    if (svstatus::local().active)
    {
        runtime().printStats();
        return;
    }
    Con_Printf(
        "geomodnet_stats: replica records=%u replayed=%d mismatches=%d answers=%d loaded=%d waiting=%d held=%d "
        "bytes=%llu live=%d rubble=%d lost=%d full=%d room=%d\n",
        replica.expect,
        replica.replayed,
        replica.mismatches,
        replica.answers,
        replica.loaded,
        replica.waiting ? 1 : 0,
        static_cast<int>(replica.held.size()),
        static_cast<unsigned long long>(replica.bytes),
        replica.live ? 1 : 0,
        rubble::thrownCount(),
        replica.lost,
        replica.full ? 1 : 0,
        brushes::capacity());
}

} // namespace

// ---------------------------------------------------------------------------------------------------------------------

void parse()
{
    const int start = msg_readcount;
    const Msg m     = static_cast<Msg>(MSG_ReadByte());
    switch (m)
    {
        case Msg::Op:
        {
            Op op;
            readEdit(op);
            const int n = MSG_ReadShort();
            for (int i = 0; i < n && !msg_badread; ++i)
            {
                op.ids.pushBack(MSG_ReadShort());
            }
            op.sum = static_cast<za::U32>(MSG_ReadLong());
            readRubble(op.rubble);
            if (!msg_badread && isReplica())
            {
                handle(static_cast<Op&&>(op));
            }
            break;
        }
        case Msg::Begin:
        {
            Op op;
            readEdit(op);
            op.asIs     = true;
            op.reply    = MSG_ReadByte() != 0;
            const int r = MSG_ReadShort();
            for (int i = 0; i < r && !msg_badread; ++i)
            {
                op.removed.pushBack(MSG_ReadShort());
            }
            (void)MSG_ReadShort(); // piece count on the wire (End closes the record)
            op.sum = static_cast<za::U32>(MSG_ReadLong());
            readRubble(op.rubble);
            replica.incoming  = static_cast<Op&&>(op);
            replica.receiving = true;
            break;
        }
        case Msg::Boxes:
        {
            const za::U32 seq = static_cast<za::U32>(MSG_ReadLong());
            const int     n   = MSG_ReadByte();
            for (int i = 0; i < n * 2 && !msg_badread; ++i)
            {
                const glm::dvec3 v = readVec();
                if (replica.receiving && seq == replica.incoming.seq)
                {
                    replica.incoming.boxes.pushBack(v);
                }
            }
            break;
        }
        case Msg::Liquids:
        {
            const int                               cnt = MSG_ReadByte();
            za::Vector<geomodwater::SavedInjection> list;
            for (int i = 0; i < cnt && !msg_badread; ++i)
            {
                const int x        = MSG_ReadShort();
                const int y        = MSG_ReadShort();
                const int z        = MSG_ReadShort();
                const int contents = static_cast<signed char>(MSG_ReadByte());
                const int volume   = MSG_ReadShort();
                if (contents <= CONTENTS_WATER && contents >= CONTENTS_LAVA && volume > 0) // (a damaged message's: left)
                {
                    list.pushBack(geomodwater::SavedInjection{glm::ivec3{x, y, z}, contents, volume});
                }
            }
            if (!msg_badread)
            {
                geomodwater::setInjections(list);
            }
            break;
        }
        case Msg::Pieces:
        {
            const za::U32 seq = static_cast<za::U32>(MSG_ReadLong());
            const int     n   = MSG_ReadByte();
            for (int i = 0; i < n && !msg_badread; ++i)
            {
                brushes::Brush b = readBrush();
                if (replica.receiving && seq == replica.incoming.seq)
                {
                    replica.incoming.made.pushBack(b);
                }
            }
            break;
        }
        case Msg::End:
        {
            const za::U32 seq = static_cast<za::U32>(MSG_ReadLong());
            if (replica.receiving && seq == replica.incoming.seq)
            {
                replica.receiving = false;
                Op op             = static_cast<Op&&>(replica.incoming);
                replica.incoming  = Op{};
                if (isReplica() && !msg_badread)
                {
                    handle(static_cast<Op&&>(op));
                }
            }
            break;
        }
        case Msg::Live:
            replica.live = true;
            break;
        default:
            Host_Error("QVR_SVC_GEOMOD: unknown message %d", static_cast<int>(m));
    }
    replica.bytes += static_cast<za::U64>(msg_readcount - start + 2);
}

void ask()
{
    if (cls.demoplayback || svstatus::local().active || CL_SeatIndex() != 0 || !(cl.protocolflags & PRFL_QUAKEVR))
    {
        return;
    }
    auto& requests = cls.message;
    MSG_WriteByte(&requests, clc_stringcmd);
    MSG_WriteString(&requests, "vr_geomod_replica"); // (always: the server's vr_geomod decides whether it carves)
    MSG_WriteByte(&requests, clc_stringcmd);
    // (its room for the carving, less what its own floods' surfaces take from it)
    MSG_WriteString(&requests, va("vr_geomod_room %d", za::max(brushes::capacity() - floodSlots, 1)));
    MSG_WriteByte(&requests, clc_stringcmd);
    MSG_WriteString(&requests, "vr_portal_replica"); // unchanged for older servers
    MSG_WriteByte(&requests, clc_stringcmd);
    MSG_WriteString(&requests, "vr_aim_replica");
    MSG_WriteByte(&requests, clc_stringcmd);
    MSG_WriteString(&requests, "vr_ladder_replica");
    if (geomod::enabled())
    {
        runtime().prepare(); // (geomodperf2: its map's classification on the pool now, not in the first replayed carve)
    }
}

void addToScene()
{
    if (!isReplica() || geomod::boxCount() == 0)
    {
        return;
    }
    // (the entities' room made first: the scene keeps pointers to them)
    za::SizeT ids = 0;
    brushes::forEach([&](const brushes::Brush& b) { ids = za::max(ids, static_cast<za::SizeT>(b.id)); });
    if (replica.ents.size() < ids)
    {
        replica.ents.resize(ids);
    }
    brushes::forEach([&](const brushes::Brush& b)
    {
        qmodel_t* model = nullptr;
        glm::vec3 origin{0.f};
        if (!geomod::isWorldPiece(b.group) || cl_numvisedicts >= MAX_VISEDICTS || brushes::inGroup(b.id) ||
            !brushes::modelOf(b.id, model, origin))
        {
            return;
        }
        entity_t& e = replica.ents[static_cast<za::SizeT>(b.id - 1)];
        if (e.model != model)
        {
            ZA_MEMSET(&e, 0, sizeof(e));
        }
        e.model    = model;
        e.colormap = vid.colormap;
        e.alpha    = ENTALPHA_DEFAULT;
        e.scale    = ENTSCALE_DEFAULT;
        for (int i = 0; i < 3; ++i)
        {
            e.origin[i] = origin[i];
            e.angles[i] = 0.f;
        }
        cl_visedicts[cl_numvisedicts++] = &e;
    });
    // geomodcap2: the groups (a cell's world pieces as one model, at the origin), made here as the host makes them
    za::SizeT groups = 0;
    brushes::forEachGroupModel([&](qmodel_t*) { ++groups; });
    if (replica.groupEnts.size() < groups)
    {
        replica.groupEnts.resize(groups);
    }
    za::SizeT k = 0;
    brushes::forEachGroupModel([&](qmodel_t* model)
    {
        if (cl_numvisedicts >= MAX_VISEDICTS || k >= replica.groupEnts.size())
        {
            return;
        }
        entity_t& e = replica.groupEnts[k++];
        if (e.model != model)
        {
            ZA_MEMSET(&e, 0, sizeof(e));
        }
        e.model                         = model;
        e.colormap                      = vid.colormap;
        e.alpha                         = ENTALPHA_DEFAULT;
        e.scale                         = ENTSCALE_DEFAULT;
        cl_visedicts[cl_numvisedicts++] = &e;
    });
}

bool clientTrace(const float* start, const float* mins, const float* maxs, const float* end, trace_t& trace)
{
    return !svstatus::local().active && worldTrace(start, mins, maxs, end, trace);
}

void registerCommands()
{
    Cmd_AddCommand("vr_geomod_net", net_f);
}

} // namespace qvr::geomodnet
extern "C" void VR_GeomodNetAsk(void)
{
    qvr::geomodnet::ask();
}
