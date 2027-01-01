// Per-connection snapshot receive history, interpolation and diagnostics.
#include "q_types.h"
#include "vr_mpavatar.hpp"
#include <glm/vec3.hpp>
#include "q_limits.h"
#include "common.h"
#include "mathlib.h"
#include "protocol.h"
#include "net.h"
#include "cmd.h"
#include "console.h"
#include "render.h"
#include "client.h"
#include "gl_model.h"
#include "host.h"
#include "vr_api_proto.h"
#include "cvars/vr_cvars_net.hpp"
#include "vr_protocol.hpp"
#include "vr_mem.hpp"
#include "vr_netragdoll.hpp"

#include "Zancle/Algorithm/LowerBound.hpp"
#include "Zancle/Algorithm/Sort.hpp"
#include "Zancle/Algorithm/StableSort.hpp"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/Limits.hpp"
#include "Zancle/Base/Memcmp.hpp"
#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Base/Memset.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Container/SmallVector.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sqrt.hpp"

#include "vr_seat_dispatch.hpp"
#include "vr_netsnap_client.hpp"
#include "vr_netsnap_codec.hpp"
#include "vr_netmove.hpp"
#include "vr_api_phys.h"
#include "Zancle/Vocabulary/UniquePtr.hpp"

extern "C" void CL_ParseUpdate(int bits); // cl_parse.c: an entity's update (its first byte read)
extern "C" void CL_ParseClientdata(void); // cl_parse.c: svc_clientdata's body

namespace qvr::netsnap
{

namespace
{
[[nodiscard]] SeatCtx snapshotContext()
{
    return seat::currentCtx(glm::vec3{0.f});
}
struct SeatNetSnapPoses // the seat's (seat::Part::NetSnapPoses; splitscreen phase 5)
{
    za::Vector<int> poseEntries; // the client: the pose entries read of each entity (vr_net_bytes poses; the rate's priorities)
    za::Vector<float> poseDists; // ... and the sum of its distances from us at each (their mean: where it was meanwhile)
    za::Vector<float> poseWeights; // ... and of its weights for us at each (weightOf's, from our view: near and ahead; B16)
    long long entOps[4][2]{}; // the client: the entities' entries read by op (gone, whole, delta, fields): count, bytes
};
SeatNetSnapPoses& seatSnapPoses(const SeatCtx& ctx)
{
    return qvr::seat::part<SeatNetSnapPoses>(ctx.mutableSeat(), qvr::seat::Part::NetSnapPoses);
}
void recordPose(const SeatCtx& ctx, SeatNetSnapPoses& poses, int e, float* fwd, bool& hasDirection)
{
    using namespace codec;

    if (e >= static_cast<int>(poses.poseEntries.size()))
    {
        poses.poseEntries.resize(static_cast<za::SizeT>(e) + 1, 0);
        poses.poseDists.resize(static_cast<za::SizeT>(e) + 1, 0.f);
        poses.poseWeights.resize(static_cast<za::SizeT>(e) + 1, 0.f);
    }
    poses.poseEntries[static_cast<za::SizeT>(e)]++;
    if (e < ctx.client().num_entities && ctx.client().viewentity > 0 && ctx.client().viewentity < ctx.client().num_entities)
    {
        const float* o  = ctx.entities()[e].origin;
        const float* me = ctx.entities()[ctx.client().viewentity].origin;
        const float  d[3]{o[0] - me[0], o[1] - me[1], o[2] - me[2]};
        const float  dist = ZA_MATH_SQRTF(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]);
        poses.poseDists[static_cast<za::SizeT>(e)] += dist;
        if (!hasDirection)
        {
            vec3_t right, up, angles;
            ZA_MEMCPY(angles, ctx.client().viewangles, sizeof(angles));
            AngleVectors(angles, fwd, right, up);
            hasDirection = true;
        }
        const float dot = d[0] * fwd[0] + d[1] * fwd[1] + d[2] * fwd[2];
        poses.poseWeights[static_cast<za::SizeT>(e)] += nearUnits / (nearUnits + dist) *
                                                        (dot > 0.5f * dist ? aheadWeight : 1.f);
    }
}
} // namespace
namespace
{

// ---- Client --------------------------------------------------------------------------------------------------------

struct ClientState
{
    Snapshot snaps[ring];
    za::U32  last{0};       // the newest read (acknowledged in our moves)
    bool wantsWhole{false}; // a demo begun: 0 acknowledged until a whole one comes (the demo's start, vr_netsnap.hpp)
    ClientCounts counts;
};
ClientState& seatNetSnap(const SeatCtx& ctx)
{
    return seat::part<ClientState>(ctx.mutableSeat(), seat::Part::NetSnap);
}

// What this client read, by kind (noteMessage, noteCommand; B12's byte table).
struct ByteCounts
{
    long long reliable{0}, unreliable{0}, messages{0};
    long long svc[256]{};         // the unreliable messages' bytes by command (an entity's update: U_SIGNAL's)
    long long qvr[256]{};         // ... svc_quakevr's by its sub-command
    long long snap[keyClasses]{}; // a snapshot's entries by their keys' class (its own header: the rest of qvr's)
    long long relSvc[256]{};      // (mpoverflow) the reliable messages' bytes by command ...
    long long relQvr[256]{};      // ... svc_quakevr's by its sub-command ("mp_netbytes_rel:")
    bool      reliableMsg{false};
    int       openAt{-1}, openCmd{0}, openSub{0}; // the command being read: where it began
};
ByteCounts& seatSnapBytes(const SeatCtx& ctx)
{
    return seat::part<ByteCounts>(ctx.mutableSeat(), seat::Part::NetSnapBytes);
}

// ---- The interpolation buffer ----------------------------------------------------------------------------------------

constexpr int historyLen = entityHistoryLen; // messages kept per entity (raginterp: past the clock's furthest lag, below)
constexpr double tick      = 1.0 / 72.0;     // the server's frame
constexpr double delayMin  = 1.5 * tick;     // the delay's least ...
constexpr double delayMost = 0.25;           // ... and most
// (raginterp) The history reaches back past the clock at its furthest: the longest delay and the most it may lag its
// target before it snaps (catching up after a hitch), a rest sample and the cushion included. With 8 (0.11 s) a delay
// over 7 ticks (the ragdolls' bigger snapshots' arrivals) put the clock before an entity's oldest message, drawn there:
// a thrown crate stepped 1-2 ticks ahead, not interpolated. (The check: after restGap.)
constexpr double delayMargin = 0.5 * tick;
constexpr double peakDecay   = 0.01; // s a second: the longest gap's hold on the delay fades this fast
constexpr double clockGain   = 4.0;  // the delay's clock: this much faster a second behind (slower ahead) ...
constexpr double rateLeast = 0.85, rateMost = 1.15; // ... within these
constexpr double snapAfter = 0.25;                  // s off its target: set there (a new map, a long stall)
constexpr double cushion   = 0.5 * tick; // the draw time this near the newest message: its clock slows, to a stop at it
constexpr double restGap   = 4.0 * tick; // (B12c) a thing unchanged longer than this rested: it sets off from its place
static_assert(historyLen * tick >= delayMost + snapAfter + 3.0 * tick, "the entity history must outlast the clock's lag");
static_assert(interpReach >= delayMost + snapAfter + 3.0 * tick, "interpReach (vr_netsnap.hpp) is the clock's furthest lag");

struct Sample
{
    double t{0.0}; // the message's server time
    float  origin[3]{};
    float  angles[3]{};
};
struct History
{
    // Delta decoding needs the acknowledged base, which can predate our latest update.
    // Keep that update for raw consumers (collision, attachments) as well as interpolation.
    za::SmallVector<za::U8, 32> payload;
    Sample                      s[historyLen];
    int                         n{0}, head{0};
    const qmodel_t*             model{nullptr};
    za::U32                     seq{0}; // the snapshot of its newest
    // (mpopen) How it was last drawn (InterpWay) and why its history last started again (InterpRestart): vr_mp_bodylog's.
    static_assert(historyLen <= 256);
    mutable za::U8 way{4};
    mutable za::U8 older{0}; // index of the last interpolated segment's start when way == 0
    int            restarts{0};
    int            restartWhy{0};
};
// Sparse pages keep a high edict number from moving or constructing every
// earlier entity's sample ring. Unseen pages read as empty histories.
struct HistoryTable
{
    History              empty{};
    static constexpr int pageSize = 32;
    struct Page
    {
        History items[pageSize];
    };
    za::Vector<za::UniquePtr<Page>> pages;
    za::SizeT                       size() const
    {
        return pages.size() * pageSize;
    }
    History& acquire(za::SizeT i)
    {
        const auto page = i / pageSize;
        if (page >= pages.size())
            pages.resize(page + 1);
        if (!pages[page])
            pages[page] = za::makeUnique<Page>();
        return pages[page]->items[i % pageSize];
    }
    const History& operator[](za::SizeT i) const
    {
        const auto& page = pages[i / pageSize];
        return page ? page->items[i % pageSize] : empty;
    }
};
struct Interp
{
    HistoryTable of;
    bool         valid{false};
    double       est{0.0}; // the newest message's server time, as a clock (following the messages as they come)
    double       rt{0.0};  // the time the others are drawn at: est - the delay, its rate eased
    double       lastReal{0.0};
    double       newest{0.0}; // the newest message's time
    double       peak{0.0};   // the longest recent gap: how far past the newest the clock was when a message came
    double       delay{0.0};
    int          holds{0}; // frames the draw time slowed near the newest message (a gap longer than the delay)
};
Interp& seatSnapInterp(const SeatCtx& ctx)
{
    return seat::part<Interp>(ctx.mutableSeat(), seat::Part::NetSnapInterp);
}

void interpArrive(Interp& ip, double t)
{
    if (!ip.valid || za::abs(t - ip.est) > snapAfter)
    {
        ip.valid    = true;
        ip.est      = t;
        ip.newest   = t;
        ip.peak     = 2.0 * tick;
        ip.delay    = ip.peak + delayMargin;
        ip.rt       = t - ip.delay;
        ip.lastReal = realtime;
        return;
    }
    ip.peak = za::max(ip.peak, ip.est - ip.newest);
    ip.est += (t - ip.est) * 0.1; // (a nudge: the arrivals' jitter averaged)
    ip.newest = za::max(ip.newest, t);
}

// Entity `e`'s place in snapshot `seq` (the one read before it: `prevSeq`) into its history.
void interpNote(const SeatCtx& ctx, Interp& ip, int e, za::U32 prevSeq, za::U32 seq, bool fresh)
{
    if (e <= 0 || e >= ctx.client().num_entities)
    {
        return;
    }
    const entity_t& ent = ctx.entities()[e];
    History&        h   = ip.of.acquire(static_cast<za::SizeT>(e));
    if (h.seq != prevSeq || prevSeq == 0 || ent.model != h.model)
    {
        if (h.n > 0)
        {
            h.restarts++;
            h.restartWhy = ent.model != h.model ? 3 : prevSeq == 0 ? 2 : 1;
        }
        h.n = 0; // (new, or back in sight, or another thing in its slot: its history starts again)
    }
    h.model = ent.model;
    h.seq   = seq;
    // (B12c) An unchanged record adds no place: its newest stands (a thing at rest, or one whose update waited: a
    // cosmetic fragment's budget, a rate's: drawn between its places as they come, not stopped a frame). One unchanged
    // longer than restGap rested there: that place again a frame before this one, so it sets off from it.
    if (!fresh && h.n > 0)
    {
        return;
    }
    if (h.n > 0)
    {
        const Sample last = h.s[(h.head - 1 + historyLen) % historyLen];
        if (ctx.client().mtime[0] - last.t > restGap + 0.5 * tick)
        {
            Sample& rest = h.s[h.head];
            rest         = last;
            rest.t       = ctx.client().mtime[0] - tick;
            h.head       = (h.head + 1) % historyLen;
            h.n          = za::min(h.n + 1, historyLen);
        }
    }
    Sample& s = h.s[h.head];
    s.t       = ctx.client().mtime[0];
    ZA_MEMCPY(s.origin, ent.msg_origins[0], sizeof(s.origin));
    ZA_MEMCPY(s.angles, ent.msg_angles[0], sizeof(s.angles));
    h.head = (h.head + 1) % historyLen;
    h.n    = za::min(h.n + 1, historyLen);
}

// The snapshot's records parsed as the server's messages they are (net_message pointed at each); its entities' places
// into their histories when it is a new one (`prevSeq`: the one read before it; else 0 and seq 0).
void apply(const SeatCtx& ctx, ClientCounts& counts, Interp& ip, const Snapshot& s, za::U32 prevSeq, za::U32 seq)
{
    netrag::clientSnapshotBegin(ctx);
    const sizebuf_t savedMsg   = net_message;
    const int       savedCount = msg_readcount;
    const qboolean  savedBad   = msg_badread;
    for (const Record& r : s.records)
    {
        net_message.data    = const_cast<byte*>(s.data(r));
        net_message.cursize = r.len;
        if (r.key > clientdataKey && r.key < avatarKey)
        {
            History& h = ip.of.acquire(static_cast<za::SizeT>(r.key));
            // An unmentioned entity inherits the base for future deltas only. Replaying
            // that payload can drag a stopped lift back down for a tick. A genuine
            // return to the base is explicitly fresh. Re-entering visibility starts over.
            if (h.seq == (seq ? prevSeq : s.seq) && !h.payload.empty() && (!seq || !r.fresh))
            {
                net_message.data    = h.payload.data();
                net_message.cursize = static_cast<int>(h.payload.size());
            }
            else
            {
                h.payload.clear();
                h.payload.emplaceBackRange(s.data(r), static_cast<za::SizeT>(r.len));
            }
        }
        net_message.maxsize = net_message.cursize;
        msg_readcount       = 0;
        msg_badread         = false;
        while (msg_readcount < net_message.cursize && !msg_badread)
        {
            const int cmd = MSG_ReadByte();
            if (cmd & U_SIGNAL)
            {
                CL_ParseUpdate(cmd & 127);
            }
            else if (cmd == svc_clientdata)
            {
                CL_ParseClientdata();
            }
            else if (!VR_ParseServerMessage(cmd))
            {
                msg_badread = true;
            }
        }
        counts.bad += msg_badread || msg_readcount != net_message.cursize ? 1 : 0;
    }
    netrag::clientSnapshotEnd(ctx); // (the ragdolls not in it: gone, drawn animated again)
    net_message   = savedMsg;
    msg_readcount = savedCount;
    msg_badread   = savedBad;
    if (seq == 0)
    {
        return;
    }
    for (const Record& r : s.records)
    {
        if (r.key > clientdataKey && r.key < avatarKey)
        {
            interpNote(ctx, ip, r.key, prevSeq, seq, r.fresh);
        }
    }
}

} // namespace

SnapshotSeq clientAck()
{
    const auto& c = seatNetSnap(snapshotContext());
    return {c.wantsWhole ? 0u : c.last};
}

void clientWantWhole()
{
    auto& c      = seatNetSnap(snapshotContext());
    c.wantsWhole = c.last != 0;
}

void parse(const SeatCtx& ctx)
{
    za::U32 seq, dist, len;
    if (!netmove::readVarint(seq) || !netmove::readVarint(dist) || !netmove::readVarint(len) ||
        len > static_cast<za::U32>(net_message.cursize - msg_readcount))
    {
        msg_badread = true; // (CL_ParseServerMessage: a bad server message)
        return;
    }
    ClientState&    c         = seatNetSnap(ctx);
    auto&           ip        = seatSnapInterp(ctx);
    const int       bodyStart = msg_readcount;
    bool            ok        = seq > c.last && dist < static_cast<za::U32>(ring);
    const Snapshot* base      = nullptr;
    if (ok && dist != 0)
    {
        base = &c.snaps[(seq - dist) % ring];
        ok   = seq > dist && base->seq == seq - dist;
    }
    // (B12b: the base's own base, the moving things' trend: the server's choice, by the same rule)
    Trend         trend;
    const za::U32 older = base ? base->baseSeq : 0u;
    if (older != 0 && seq - older < static_cast<za::U32>(ring) && c.snaps[older % ring].seq == older)
    {
        trend = Trend{&c.snaps[older % ring], static_cast<int>(seq - base->seq), static_cast<int>(base->seq - older)};
    }
    Snapshot&                out   = c.snaps[seq % ring];
    auto&                    poses = seatSnapPoses(ctx);
    vec3_t                   fwd{};
    bool                     hasDirection = false;
    const auto               observe      = [&](int e) { recordPose(ctx, poses, e, fwd, hasDirection); };
    const codec::DecodeStats stats{seatSnapBytes(ctx).snap, poses.entOps, observe};
    ok = ok &&
         codec::decode(base, static_cast<int>(len), out, ctx.client().protocolflags, trend.older ? &trend : nullptr, &stats);
    out.baseSeq   = ok && base ? base->seq : 0u;
    msg_readcount = bodyStart + static_cast<int>(len);
    msg_badread   = false;
    if (!ok)
    {
        c.counts.undecodable++;
        Con_Printf("netsnap: snapshot %u undecodable (base %u back, newest read %u, base kept %u, len %u)\n",
                   seq,
                   dist,
                   c.last,
                   base ? base->seq : 0u,
                   len);
        if (seq > c.last)
        {
            out.seq = 0;
        }
        // (the entities kept as the last read: none vanishes for a message)
        if (c.last != 0 && c.snaps[c.last % ring].seq == c.last)
        {
            apply(ctx, c.counts, ip, c.snaps[c.last % ring], 0, 0);
        }
        return;
    }
    out.seq            = seq;
    const za::U32 prev = c.last;
    c.last             = seq;
    c.wantsWhole       = c.wantsWhole && dist != 0;
    c.counts.decoded++;
    c.counts.records += static_cast<int>(out.records.size());
    c.counts.bytes += static_cast<long long>(len);
    apply(ctx, c.counts, ip, out, prev, seq);
    interpArrive(ip, ctx.client().mtime[0]);
}

static void clientClear(const SeatCtx& ctx)
{
    netrag::clientClear(ctx);
    if (auto* c = seat::partIfMade<ClientState>(ctx.mutableSeat(), seat::Part::NetSnap))
    {
        c->last = 0;
        for (Snapshot& s : c->snaps)
            s.clear();
    }
    if (auto* ip = seat::partIfMade<Interp>(ctx.mutableSeat(), seat::Part::NetSnapInterp))
    {
        ip->valid = false;
        ip->of.pages.clear();
    }
}

namespace
{
// Forgotten when the client's state is cleared (vr_mem.hpp's resets): no snapshot read: the server's next whole, B7b;
// the interpolation buffer empty. seat-shared: the reset hook (it clears the current seat's)
mem::Reset netsnapClientStateReset{"netsnap", mem::ResetEvent::ClientState, mem::ResetPhase::State, &clientClear};
} // namespace

ClientCounts clientCounts()
{
    return seatNetSnap(snapshotContext()).counts;
}

void noteMessage(int kind)
{
    ByteCounts& b = seatSnapBytes(snapshotContext());
    b.reliableMsg = kind == 1;
    b.openAt      = -1;
    b.messages++;
    (b.reliableMsg ? b.reliable : b.unreliable) += net_message.cursize;
}

void noteCommand(int at)
{
    ByteCounts& b = seatSnapBytes(snapshotContext());
    if (b.openAt >= 0 && at > b.openAt && !b.reliableMsg)
    {
        (b.openCmd == protocol::svc_quakevr ? b.qvr[b.openSub] : b.svc[b.openCmd]) += at - b.openAt;
    }
    else if (b.openAt >= 0 && at > b.openAt)
    {
        (b.openCmd == protocol::svc_quakevr ? b.relQvr[b.openSub] : b.relSvc[b.openCmd]) += at - b.openAt;
    }
    b.openAt = -1;
    if (at >= 0 && at < net_message.cursize)
    {
        b.openAt  = at;
        b.openCmd = (net_message.data[at] & U_SIGNAL) ? U_SIGNAL : net_message.data[at];
        b.openSub = at + 1 < net_message.cursize ? net_message.data[at + 1] : 0;
    }
}

void bytesReset()
{
    const auto ctx     = snapshotContext();
    seatSnapBytes(ctx) = ByteCounts{};
    auto& poses        = seatSnapPoses(ctx);
    ZA_MEMSET(poses.entOps, 0, sizeof(poses.entOps));
}

// "mp_netbytes:" the bytes read since the connection (or `vr_net_bytes reset`): reliable and unreliable, the unreliable
// by kind (the snapshot's entries by class: its player state, entities, avatars, walk state, poses; its header; the
// poses, avatars and entities outside it; sounds, temp entities, the rest), then the three biggest of the rest, then
// the snapshot's entity entries by op (ent_ops: gone, whole, byte by byte, by fields; each count/bytes).
void bytesReport()
{
    const auto        ctx         = snapshotContext();
    const auto&       poses       = seatSnapPoses(ctx);
    const ByteCounts& b           = seatSnapBytes(ctx);
    long long         snapEntries = 0;
    for (const long long n : b.snap)
    {
        snapEntries += n;
    }
    const long long snap = b.qvr[protocol::QVR_SVC_SNAPSHOT], pose = b.qvr[protocol::QVR_SVC_ARMPOSE],
                    avatar = b.qvr[protocol::QVR_SVC_AVATAR], ent = b.svc[U_SIGNAL], cd = b.svc[svc_clientdata],
                    sound = b.svc[svc_sound], tent = b.svc[svc_temp_entity], voice = b.qvr[protocol::QVR_SVC_VOICE];
    const long long rest = b.unreliable - snap - pose - avatar - ent - cd - sound - tent - voice;
    // (the rest's three biggest: "q<sub>" a svc_quakevr's, else the command's number)
    int       top[3]  = {-1, -1, -1};
    long long topN[3] = {0, 0, 0};
    for (int i = 0; i < 512; i++)
    {
        const bool q = i >= 256;
        const int  c = i & 255;
        if ((q && (c == protocol::QVR_SVC_SNAPSHOT || c == protocol::QVR_SVC_ARMPOSE || c == protocol::QVR_SVC_AVATAR ||
                   c == protocol::QVR_SVC_VOICE)) ||
            (!q && (c == U_SIGNAL || c == svc_clientdata || c == svc_sound || c == svc_temp_entity ||
                    c == protocol::svc_quakevr)))
        {
            continue;
        }
        const long long n = q ? b.qvr[c] : b.svc[c];
        for (int k = 0; k < 3; k++)
        {
            if (n > topN[k])
            {
                for (int m = 2; m > k; m--)
                {
                    top[m]  = top[m - 1];
                    topN[m] = topN[m - 1];
                }
                top[k]  = i;
                topN[k] = n;
                break;
            }
        }
    }
    Con_Printf(
        "mp_netbytes: messages=%lld reliable=%lld unreliable=%lld snap=%lld snap_cd=%lld snap_ent=%lld snap_av=%lld "
        "snap_pred=%lld snap_pose=%lld snap_rag=%lld snap_hdr=%lld pose=%lld avatar=%lld ent=%lld cd=%lld sound=%lld tent=%lld "
        "voice=%lld rest=%lld top=%s%d:%lld,%s%d:%lld,%s%d:%lld ent_ops=%lld/%lld,%lld/%lld,%lld/%lld,%lld/%lld\n",
        b.messages,
        b.reliable,
        b.unreliable,
        snap,
        b.snap[0],
        b.snap[1],
        b.snap[2],
        b.snap[3],
        b.snap[4],
        b.snap[5],
        snap - snapEntries,
        pose,
        avatar,
        ent,
        cd,
        sound,
        tent,
        voice,
        rest,
        top[0] >= 256 ? "q" : "",
        top[0] & 255,
        topN[0],
        top[1] >= 256 ? "q" : "",
        top[1] & 255,
        topN[1],
        top[2] >= 256 ? "q" : "",
        top[2] & 255,
        topN[2],
        poses.entOps[0][0],
        poses.entOps[0][1],
        poses.entOps[1][0],
        poses.entOps[1][1],
        poses.entOps[2][0],
        poses.entOps[2][1],
        poses.entOps[3][0],
        poses.entOps[3][1]);
    // (mpoverflow) The reliable stream's six biggest kinds ("q<sub>": a svc_quakevr's, else the command's number)
    constexpr int relTop = 6;
    int           rt[relTop];
    long long     rn[relTop];
    for (int k = 0; k < relTop; k++)
    {
        rt[k] = -1;
        rn[k] = 0;
    }
    for (int i = 0; i < 512; i++)
    {
        const long long n = i >= 256 ? b.relQvr[i & 255] : b.relSvc[i];
        for (int k = 0; k < relTop; k++)
        {
            if (n > rn[k])
            {
                for (int m = relTop - 1; m > k; m--)
                {
                    rt[m] = rt[m - 1];
                    rn[m] = rn[m - 1];
                }
                rt[k] = i;
                rn[k] = n;
                break;
            }
        }
    }
    Con_Printf("mp_netbytes_rel: reliable=%lld top=", b.reliable);
    for (int k = 0; k < relTop && rt[k] >= 0; k++)
    {
        Con_Printf("%s%s%d:%lld", k ? "," : "", rt[k] >= 256 ? "q" : "", rt[k] & 255, rn[k]);
    }
    Con_Printf("\n");
}

// A valid clock is established only after accepting a nonzero sequence, and
// invalidated together with the sequence in clientClear.
static bool activeClock(const SeatCtx& ctx, const Interp& ip)
{
    return ip.valid && vr_net_interp.value != 0.f && ctx.receivingLiveUpdates();
}

DrawClock drawClock(const SeatCtx& ctx)
{
    const auto* ip = seat::partIfMade<Interp>(ctx.mutableSeat(), seat::Part::NetSnapInterp);
    if (ip && activeClock(ctx, *ip))
        return {ip->rt, true};
    return {ctx.client().time, false};
}

bool interpActive()
{
    return drawClock(snapshotContext()).interpolated;
}

void interpFrame()
{
    const auto ctx  = snapshotContext();
    auto*      data = seat::partIfMade<Interp>(ctx.mutableSeat(), seat::Part::NetSnapInterp);
    if (!data)
        return;
    auto& ip = *data;
    if (!activeClock(ctx, ip))
    {
        ip.lastReal = realtime;
        return;
    }
    const double dt = za::clamp(realtime - ip.lastReal, 0.0, 0.1);
    ip.lastReal     = realtime;
    ip.est += dt;
    ip.peak             = za::max(ip.peak - dt * peakDecay, tick);
    ip.delay            = za::clamp(ip.peak + delayMargin, delayMin, delayMost);
    const double target = ip.est - ip.delay;
    const double err    = target - ip.rt;
    if (za::abs(err) > snapAfter)
    {
        ip.rt = target;
    }
    else
    {
        // Near the newest message (a gap longer than the delay: lost packets in a row, a late one) the clock slows to
        // a stop as it nears it rather than running past and holding: past it, the entities stood at the newest place
        // and the next message's lerp put them a gap's motion further at once (B8c: mp_loss's "jumps" at 10% loss).
        // They slow down smoothly instead and the clock's rate catches the delay up after.
        const double room = za::clamp((ip.newest - ip.rt) / cushion, 0.0, 1.0);
        ip.holds += room < 1.0 ? 1 : 0;
        ip.rt += dt * za::clamp(1.0 + err * clockGain, rateLeast, rateMost) * room;
    }
}

bool interpEntity(int num, float origin[3], float angles[3])
{
    const auto  ctx  = snapshotContext();
    const auto* data = seat::partIfMade<Interp>(ctx.mutableSeat(), seat::Part::NetSnapInterp);
    if (!data || !activeClock(ctx, *data))
        return false;
    const auto& ip = *data;
    if (num == ctx.client().viewentity || num <= 0 || num >= static_cast<int>(ip.of.size()))
    {
        return false;
    }
    const entity_t& ent = ctx.entities()[num];
    if (ent.model && ent.model->type == mod_brush)
    {
        return false; // (doors and lifts: in step with the player's own entity, NetQuake's lerp: he rides them)
    }
    const History& h = ip.of[static_cast<za::SizeT>(num)];
    if (h.n == 0 || h.model != ent.model)
    {
        h.way = 4;
        return false;
    }
    const Sample* newer = nullptr;
    const Sample* older = nullptr;
    for (int k = 0; k < h.n; k++)
    {
        const Sample& s = h.s[(h.head - 1 - k + 2 * historyLen) % historyLen];
        if (s.t <= ip.rt)
        {
            older = &s;
            break;
        }
        newer = &s;
    }
    const Sample* only = !older ? newer : !newer ? older : nullptr; // (before the oldest, or past the newest: held)
    h.way              = !older ? 1 : !newer ? 2 : 0;
    float        carried[3]{}, turn = 0.f;
    const float* from = older ? older->origin : nullptr;
    if (!only)
    {
        float distance2 = 0.f;
        for (int j = 0; j < 3; ++j)
        {
            const float d = newer->origin[j] - from[j];
            distance2 += d * d;
        }
        if (distance2 > 24.f * 24.f && VR_PortalLerpFrom(from, newer->origin, carried, &turn))
        {
            float rest2 = 0.f;
            for (int j = 0; j < 3; ++j)
            {
                const float d = newer->origin[j] - carried[j];
                rest2 += d * d;
            }
            if (rest2 < 0.25f * distance2)
                from = carried;
        }
        if (from != carried)
            turn = 0.f;
        // NOLINTNEXTLINE(clang-analyzer-core.NullDereference): both set when only is null
        const float cut = teleportCut(newer->t - older->t);
        for (int j = 0; j < 3; j++)
        {
            if (za::abs(newer->origin[j] - from[j]) > cut)
            {
                only  = older; // (a teleport: no lerp across it; the newer when its time comes)
                h.way = 3;
            }
        }
    }
    if (only)
    {
        ZA_MEMCPY(origin, only->origin, sizeof(only->origin));
        ZA_MEMCPY(angles, only->angles, sizeof(only->angles));
        return true;
    }
    // Reuse the exact pair for avatar motion without a second history search.
    h.older           = static_cast<za::U8>(older - h.s);
    const double span = newer->t - older->t;
    const float  f    = span > 0.0 ? static_cast<float>(za::clamp((ip.rt - older->t) / span, 0.0, 1.0)) : 1.f;
    for (int j = 0; j < 3; j++)
    {
        origin[j] = from[j] + f * (newer->origin[j] - from[j]);
    }
    // Turned as it is drawn: an alias model's pitch inverted (held::axesFromAngles). (mpopen: slerped as view angles, a
    // prop lying at a pitch of 90 degrees -- whose server angles take either of its two equal readings tick to tick --
    // was drawn spinning between two different turns: mp_ragsync's crate 143 degrees off, p95 3.4, in 1 run of 5.)
    const float sign = ent.model && ent.model->type == mod_alias ? -1.f : 1.f;
    const glm::vec3 a = mpavatar::slerpAngles(glm::vec3{sign * older->angles[0], older->angles[1] + turn, older->angles[2]},
                                              glm::vec3{sign * newer->angles[0], newer->angles[1], newer->angles[2]},
                                              f);
    angles[0] = sign * a.x;
    angles[1] = a.y;
    angles[2] = a.z;
    return true;
}

glm::vec3 entityVelocity(int num, float maxStep)
{
    const auto ctx = snapshotContext();
    if (num <= 0 || num >= ctx.client().num_entities || !ctx.entities())
        return glm::vec3{0.f};
    const auto&  ent  = ctx.entities()[num];
    const float* from = ent.msg_origins[1];
    const float* to   = ent.msg_origins[0];
    double       dt   = ctx.client().mtime[0] - ctx.client().mtime[1];
    if (const auto* data = seat::partIfMade<Interp>(ctx.mutableSeat(), seat::Part::NetSnapInterp);
        data && activeClock(ctx, *data))
    {
        const auto& ip = *data;
        if (num >= static_cast<int>(ip.of.size()))
            return glm::vec3{0.f};
        const auto& h = ip.of[static_cast<za::SizeT>(num)];
        if (h.way != 0 || h.n < 2 || h.model != ent.model)
            return glm::vec3{0.f}; // held, teleported or not yet drawn
        const Sample& a = h.s[h.older];
        const Sample& b = h.s[(h.older + 1) % historyLen];
        if (ip.rt < a.t || ip.rt >= b.t)
            return glm::vec3{0.f};
        dt   = b.t - a.t;
        from = a.origin;
        to   = b.origin;
    }
    const glm::vec3 moved{to[0] - from[0], to[1] - from[1], to[2] - from[2]};
    if (!(dt > 1e-4 && dt < 0.5 && glm::dot(moved, moved) < maxStep * maxStep))
        return glm::vec3{0.f};
    return moved / static_cast<float>(dt);
}

double interpTime()
{
    return seatSnapInterp(snapshotContext()).rt;
}

double interpDelayMs()
{
    return seatSnapInterp(snapshotContext()).delay * 1000.0;
}

int interpHolds()
{
    return seatSnapInterp(snapshotContext()).holds;
}

double interpNewest()
{
    return seatSnapInterp(snapshotContext()).newest;
}

bool interpWay(const SeatCtx& ctx, int num, int& way, int& samples, int& restarts, int& why)
{
    const Interp& ip = seatSnapInterp(ctx);
    if (num <= 0 || num >= static_cast<int>(ip.of.size()))
    {
        return false;
    }
    const History& h = ip.of[static_cast<za::SizeT>(num)];
    way              = h.way;
    samples          = h.n;
    restarts         = h.restarts;
    why              = h.restartWhy;
    return true;
}

bool interpSample(int num, int back, double& t, float origin[3])
{
    const Interp& ip = seatSnapInterp(snapshotContext());
    if (num <= 0 || num >= static_cast<int>(ip.of.size()))
    {
        return false;
    }
    const History& h = ip.of[static_cast<za::SizeT>(num)];
    if (back < 0 || back >= h.n)
    {
        return false;
    }
    const Sample& s = h.s[(h.head - 1 - back + 2 * historyLen) % historyLen];
    t               = s.t;
    ZA_MEMCPY(origin, s.origin, sizeof(s.origin));
    return true;
}

void initClient()
{
    netrag::initClient();
    // vr_net_bytes [reset]: what this client read from its server, by kind ("mp_netbytes:"; reset: from zero)
    Cmd_AddCommand("vr_net_bytes",
                   []
    {
        auto& poses = seatSnapPoses(snapshotContext());
        if (Cmd_Argc() > 1 && !q_strcasecmp(Cmd_Argv(1), "reset"))
        {
            bytesReset();
            poses.poseEntries.clear();
            poses.poseDists.clear();
            poses.poseWeights.clear();
        }
        bytesReport();
        if (Cmd_Argc() > 1 && !q_strcasecmp(Cmd_Argv(1), "poses"))
        {
            // (each armed humanoid's pose entries read since the reset, and its mean distance from us at them: the
            // rate's priorities, B12)
            for (za::SizeT e = 0; e < poses.poseEntries.size(); e++)
            {
                if (poses.poseEntries[e] > 0)
                {
                    Con_Printf("mp_netprio: ent=%d dist=%.0f entries=%d weight=%.3f\n",
                               static_cast<int>(e),
                               e < poses.poseDists.size() ? poses.poseDists[e] / static_cast<float>(poses.poseEntries[e]) : 0.f,
                               poses.poseEntries[e],
                               e < poses.poseWeights.size()
                                   ? poses.poseWeights[e] / static_cast<float>(poses.poseEntries[e])
                                   : 0.f);
                }
            }
            Con_Printf("mp_netprio: done\n");
        }
    });
}

} // namespace qvr::netsnap

extern "C" void VR_NoteServerMessage(int kind)
{
    qvr::netsnap::noteMessage(kind);
}

extern "C" void VR_NoteServerCommand(int at)
{
    qvr::netsnap::noteCommand(at);
}

extern "C" void VR_InterpFrame()
{
    qvr::netsnap::interpFrame();
}

extern "C" int VR_InterpEntity(int num, float* origin, float* angles)
{
    return qvr::netsnap::interpEntity(num, origin, angles) ? 1 : 0;
}
