// Authoritative snapshot assembly, prioritization and wire round-trip tests.
#include "vr_netsnap_server.hpp"
#include "vr_connection.hpp"
#include "vr_shared_world.hpp"
#include "q_types.h"
#include "vr_clientprefs.hpp"
#include "vr_netmove_server.hpp"
#include "vr_api_content.h"
#include <glm/vec3.hpp>
#include "q_limits.h"
#include "common.h"
#include "mathlib.h"
#include "protocol.h"
#include "net.h"
#include "cmd.h"
#include "progs.h"
#include "server.h"
#include "console.h"
#include "render.h"
#include "gl_model.h"
#include "host.h"
#include "vr_api_proto.h"
#include "cvars/vr_cvars_net.hpp"
#include "cvars/vr_cvars_debug.hpp"
#include "vr_protocol.hpp"
#include "vr_progs.hpp"
#include "vr_testkit.hpp"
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
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sqrt.hpp"

#include "vr_netsnap_codec.hpp"
namespace qvr::netsnap
{

using namespace codec;
namespace
{

// encode's first pass: each record that differs from the base's (in key order), its op and its size (without its head)
struct Entry
{
    za::I32 key{0}, op{0}, size{0}, ci{-1}; // ci: its record in `cur` (-1: gone)
    za::I32 kept{-1}; // opFields: its encoding's first byte in fieldsKept (the first pass's, written as it is: review B7)
    float prio{0.f};
    bool  chosen{true};
    bool  refresh{false};  // Reassert the base without advancing its dirty sequence.
    bool  cosmetic{false}; // (B12c: a cosmetic fragment's: its own budget)
};
constexpr int headMost = 3; // an entry's head: a key's step under 2^19
// The server: its snapshots' entity entries written, by entity number (vr_net_classes: by classname; B12c's gib storms)
struct SentTally
{
    long long bytes{0};
    int       entries{0}, whole{0};
};
// (B19) vr_net_posewaits: one client slot's pose records as they went, by entity: how many, the frames each had waited
// plus one summed, and its weight then summed (the rate's priorities as the server ran them: changed records only, so
// a pose that changes less often, an idle humanoid's, is not counted as starved; mp_armed)
struct PoseWait
{
    long long sent{0};
    double    waitSum{0.0}, weightSum{0.0};
};
struct PoseWaits
{
    int                  slot{-1};
    za::Vector<PoseWait> byEnt;
    za::Vector<za::U8>   written; // (serverEnd's encode: the pose records it wrote, by entity)
};
// Encoding runs serially on the server thread. Reuse its capacity across recipients.
struct Encoder
{
    za::Vector<Entry>     changes;
    za::Vector<za::U8>    fields; // verified bytes reused in the write pass
    za::Vector<za::I32>   order;
    int                   entityBytes{};
    int                   cosmeticWritten{};
    bool                  tallySent{};
    za::Vector<SentTally> sentByEnt;
    PoseWaits             poseWaits;
};
seat::SharedWorld<Encoder, seat::Replication::Authoritative> encoder{"snapshot encoder"};

} // namespace

int encode(const Snapshot* base,
           const Snapshot& cur,
           sizebuf_t*      body,
           int             budget,
           Snapshot&       sent,
           unsigned        pflags,
           const Trend*    trend,
           const float*    prio,
           za::U8*         unsent,
           int             soft,
           const za::U8*   cosmetic,
           int             cosmeticBudget,
           int             cosmeticFill,
           int             ragSoft,
           EntityDelivery  delivery)
{
    auto&  scratch    = encoder.get();
    auto&  entries    = scratch.changes;
    auto&  byPrio     = scratch.order;
    auto&  fieldsKept = scratch.fields;
    za::U8 fieldsBuf[fieldsMost];
    sent.records.clear();
    sent.bytes.clear();
    budget             = za::min(budget, body->maxsize);
    soft               = soft < 0 ? budget : za::min(soft, budget);
    const za::SizeT bn = base ? base->records.size() : 0, cn = cur.records.size();

    // What differs from the base, and whether all of it fits; if not, which entries go: in key order until one does
    // not fit (no priorities: the rest wait), or the ones that must (gone entries, priority infinite) and then the
    // highest priorities that fit.
    entries.clear();
    fieldsKept.clear();
    int  need         = body->cursize;
    int  cosmeticNeed = 0;
    bool ragChanged   = false; // (ragsync2: a ragdoll's changed record, under ragSoft)
    for (za::SizeT bi = 0, ci = 0; bi < bn || ci < cn;)
    {
        const Record* b = bi < bn ? &base->records[bi] : nullptr;
        const Record* c = ci < cn ? &cur.records[ci] : nullptr;
        Entry         e;
        if (c && (!b || c->key < b->key))
        {
            e = Entry{c->key, opWhole, varintSize(static_cast<za::U32>(c->len)) + c->len, static_cast<za::I32>(ci)};
            ci++;
        }
        else if (!c || b->key < c->key)
        {
            e = Entry{b->key, opGone, 0, -1};
            bi++;
        }
        else
        {
            bi++;
            ci++;
            // A withheld pose stays at its last acknowledged sample. A refresh here would give old
            // coordinates a new time in the interpolation and lag compensation histories.
            if (unsent && unsent[ci - 1])
                continue;
            const bool same = b->len == c->len &&
                              ZA_MEMCMP(base->data(*b), cur.data(*c), static_cast<za::SizeT>(c->len)) == 0;
            if (same && (!delivery.tracks(c->key) || delivery.changed[c->key] <= base->seq))
                continue;
            const int wholeSize = varintSize(static_cast<za::U32>(c->len)) + c->len;
            const int deltaSize = b->len == c->len && c->len <= maxDeltaLen
                                      ? bytesDelta(nullptr, base->data(*b), cur.data(*c), c->len)
                                      : wholeSize + 1;
            const int fieldsSize = fieldsDelta(*base, *b, cur.data(*c), c->len, pflags, trend, fieldsBuf, za::min(deltaSize, wholeSize));
            const int ci1 = static_cast<za::I32>(ci - 1);
            e             = fieldsSize < deltaSize && fieldsSize < wholeSize ? Entry{c->key, opFields, fieldsSize, ci1}
                            : deltaSize < wholeSize                          ? Entry{c->key, opDelta, deltaSize, ci1}
                                                                             : Entry{c->key, opWhole, wholeSize, ci1};
            e.refresh     = same;
            if (e.op == opFields)
            {
                e.kept = static_cast<za::I32>(fieldsKept.size());
                fieldsKept.insert(fieldsKept.end(), fieldsBuf, fieldsBuf + fieldsSize);
            }
        }
        e.prio     = e.ci < 0 ? ZA_FLOAT_INFINITY : prio ? prio[e.ci] : 0.f;
        e.cosmetic = cosmetic && e.ci >= 0 && cosmetic[e.ci] != 0;
        need += headMost + e.size;
        cosmeticNeed += e.cosmetic ? headMost + e.size : 0;
        ragChanged = ragChanged || (e.ci >= 0 && keyClass(e.key) == 5);
        entries.emplaceBack(e);
    }
    // A dense signon often fits with actual key deltas, even when three bytes per header would
    // force a priority sort and delay static entities. The key gaps are exact only if all entries go.
    // Keep conservative accounting for subsets, including separate fragment and ragdoll budgets.
    if (need > soft && !ragChanged && !cosmeticNeed && need - (headMost - 1) * static_cast<int>(entries.size()) <= soft)
    {
        int prev = -1;
        for (const Entry& e : entries)
        {
            need -= headMost - varintSize(entryHead(e.key, prev, e.op));
            prev = e.key;
        }
    }
    // (B12c: the cosmetic fragments' own budget, by priority; without priorities they go as the rest. B18: and only the
    // room the other entries leave under `cosmeticFill` bytes of body: a heavy fight's own updates leave a gib storm
    // less -- mp_armed's combat link 36.6 KB/s against its 35, a grunt gibbed in the window, 105 B of fragments a
    // datagram) (a quarter of their budget always: the fragments never all wait)
    if (cosmeticBudget >= 0 && cosmeticFill > 0)
    {
        cosmeticBudget = za::min(cosmeticBudget, za::max(cosmeticBudget / 4, cosmeticFill - (need - cosmeticNeed)));
    }
    const bool cosmeticOver = prio && cosmeticBudget >= 0 && cosmeticNeed > cosmeticBudget;
    ragSoft                 = ragSoft < 0 ? soft : za::min(ragSoft, soft);
    if (need > soft || cosmeticOver || (prio && ragChanged && need > ragSoft))
    {
        int used = body->cursize;
        if (!prio)
        {
            bool cut = false;
            for (Entry& e : entries)
            {
                cut      = cut || used + headMost + e.size > soft;
                e.chosen = !cut;
                used += e.chosen ? headMost + e.size : 0;
            }
        }
        else
        {
            byPrio.clear();
            for (za::SizeT i = 0; i < entries.size(); i++)
            {
                byPrio.emplaceBack(static_cast<za::I32>(i));
            }
            // (ragsync2) A ragdoll's changed record goes only in the room every other entry leaves (after them all,
            // whatever its priority, and never past his bucket: the first-finite rule below is theirs): the ragdolls
            // under vr_net_ragdoll_bytes take from the ragdolls only (mp_ragsync: a dropped shotgun and backpacks 1.75-2.3
            // units p95 behind with the ragdolls ahead of them in a 1400-byte datagram, 0.04 without).
            const auto last = [](const Entry& e) { return e.prio != ZA_FLOAT_INFINITY && keyClass(e.key) == 5; };
            za::stableSort(byPrio.begin(),
                           byPrio.end(),
                           [&last, &entries](za::I32 a, za::I32 b)
            {
                const Entry& ea = entries[static_cast<za::SizeT>(a)];
                const Entry& eb = entries[static_cast<za::SizeT>(b)];
                return last(ea) != last(eb) ? !last(ea) : ea.prio > eb.prio;
            });
            int  cosmeticUsed = 0;
            bool firstFinite  = true;
            for (const za::I32 i : byPrio)
            {
                Entry&     e            = entries[static_cast<za::SizeT>(i)];
                const int  cost         = headMost + e.size;
                const bool cosmeticRoom = !e.cosmetic || !cosmeticOver || cosmeticUsed + cost <= cosmeticBudget;
                e.chosen    = e.prio == ZA_FLOAT_INFINITY ? used + cost <= budget
                                                          : used + cost <= (last(e) ? ragSoft : soft) && cosmeticRoom;
                firstFinite = firstFinite && !last(e);
                // (B12c) Under a rate (soft under the datagram's room), the highest priority goes even past what his
                // bucket holds now when it fits the datagram and the bucket is not in debt: the bucket goes below
                // zero and the next datagrams carry only what must go until it is paid back (his rate held on
                // average). Else a record larger than a frame's share of his rate never went while smaller, lower
                // ones took the room every frame (mp_armed: the two nearest armed humanoids' poses, 1 entry each in
                // 5 s, the farthest two's 150).
                if (e.prio != ZA_FLOAT_INFINITY && firstFinite)
                {
                    firstFinite = false;
                    e.chosen    = e.chosen || (cosmeticRoom && soft > 0 && soft < budget && used + cost <= budget);
                }
                used += e.chosen ? cost : 0;
                cosmeticUsed += e.chosen && e.cosmetic ? cost : 0;
            }
        }
    }

    // Written in key order: the chosen entries (each as long as its real head fits too); the others keep the base's
    // record on both sides (a new one: none yet), `unsent` marks their records.
    int written = 0, prevKey = -1;
    scratch.cosmeticWritten = 0;
    za::SizeT bi            = 0;
    for (const Entry& e : entries)
    {
        // Keep unchanged and deferred records from the base, exactly as the decoder does.
        for (; bi < bn && base->records[bi].key < e.key; bi++)
            addFrom(sent, *base, base->records[bi]);
        const Record* b    = bi < bn && base->records[bi].key == e.key ? &base->records[bi++] : nullptr;
        const Record* c    = e.ci >= 0 ? &cur.records[static_cast<za::SizeT>(e.ci)] : nullptr;
        const za::U32 head = entryHead(e.key, prevKey, e.op);
        if (!e.chosen || body->cursize + varintSize(head) + e.size > budget)
        {
            if (b)
            {
                addFrom(sent, *base, *b);
            }
            if (c && unsent)
            {
                unsent[e.ci] = 1;
            }
            continue;
        }
        const int entryAt = body->cursize;
        netmove::writeVarint(body, head);
        if (e.op == opDelta)
        {
            // NOLINTNEXTLINE(clang-analyzer-core.CallAndMessage): c: the current record, set for every delta/whole op
            bytesDelta(body, base->data(*b), cur.data(*c), c->len);
        }
        else if (e.op == opFields)
        {
            SZ_Write(body, fieldsKept.data() + e.kept, e.size); // (the first pass's bytes, measured and checked)
        }
        else if (e.op == opWhole)
        {
            // NOLINTNEXTLINE(clang-analyzer-core.NullDereference): c: the current record, set for every delta/whole op
            netmove::writeVarint(body, static_cast<za::U32>(c->len));
            SZ_Write(body, cur.data(*c), c->len);
        }
        if (c)
        {
            if (!e.refresh && delivery.tracks(e.key))
                delivery.changed[e.key] = delivery.sequence;
            addFrom(sent, cur, *c);
            sent.records.back().fresh = true; // (his client takes a place from it: B13c's lag compensation)
        }
        scratch.cosmeticWritten += e.cosmetic ? body->cursize - entryAt : 0;
        if (scratch.tallySent && keyClass(e.key) == 1)
        {
            if (e.key >= static_cast<int>(scratch.sentByEnt.size()))
            {
                scratch.sentByEnt.resize(static_cast<za::SizeT>(e.key) + 1);
            }
            SentTally& t = scratch.sentByEnt[static_cast<za::SizeT>(e.key)];
            scratch.entityBytes += body->cursize - entryAt;
            t.bytes += body->cursize - entryAt;
            t.entries++;
            t.whole += e.op == opWhole ? 1 : 0;
        }
        if (scratch.tallySent && keyClass(e.key) == 4 && e.key - poseKey >= 0 &&
            e.key - poseKey < static_cast<int>(scratch.poseWaits.written.size()))
        {
            scratch.poseWaits.written[static_cast<za::SizeT>(e.key - poseKey)] = 1;
        }
        prevKey = e.key;
        written++;
    }
    for (; bi < bn; bi++)
        addFrom(sent, *base, base->records[bi]);
    return written;
}

namespace
{

// ---- Server --------------------------------------------------------------------------------------------------------

// Per client slot: the snapshots sent (`ring` back, by sequence number), the newest it acknowledged, the counts.
constexpr int sentLogLen = 80; // (B13c) snapshots logged for the lag compensation: 1.1 s at 72 Hz, as it keeps

struct ServerSlot
{
    za::U32      nextSeq{1}; // (kept over maps: a reset forgets the snapshots, so an old acknowledgement matches none)
    za::U32      acked{0};
    Snapshot     snaps[ring];
    ServerCounts counts;
    // B12's rate (his vr_net_rate, B/s; 0 none): the bytes he may still be sent (a bucket filled at the rate, at most
    // a burst), and each record's wait (frames it changed and waited: entities, avatars, poses by entity) for its priority
    double              tokens{0.0}, filledAt{-1.0};
    za::Vector<za::U16> waits;
    za::Vector<za::U32> changed; // Last entity update that could have displaced an acknowledged pose.
    // (B13c) The lag compensation's log of what he was sent, longer than the ring (his shots look back up to 1 s): each
    // snapshot's time (its svc_time) and the targets' records in it (players' and monsters' entities, avatars), each
    // whether it was new or changed there (his client took a place from it)
    struct Sent
    {
        double              time{-1.0};
        za::Vector<za::I32> keys;
        za::Vector<za::U8>  fresh;
    };
    Sent   sentLog[sentLogLen];
    int    sentHead{0};      // the next to write
    double nextSendAt{-1.0}; // (B13c, vr_net_sendhz) his next datagram's server time
};
// Fixed slot metadata keeps the other clients' rings in place when someone joins. Packet
// storage grows on use and is released on disconnect. A map change retains the sequence.
seat::PerConnection<ServerSlot, seat::Replication::Authoritative> serverSlots{"snapshot history"};

// Snapshot `sent` (just encoded) into his log: its targets' records and which were written.
void logSent(ServerSlot& s, const Snapshot& sent)
{
    ServerSlot::Sent& l = s.sentLog[s.sentHead];
    s.sentHead          = (s.sentHead + 1) % sentLogLen;
    l.time              = qcvm->time;
    l.keys.clear();
    l.fresh.clear();
    for (const Record& r : sent.records)
    {
        const int klass = keyClass(r.key);
        const int e     = klass == 1 ? r.key : klass == 2 ? r.key - avatarKey : -1;
        if (e <= 0 || e >= qcvm->num_edicts ||
            (klass == 1 && !(static_cast<int>(EDICT_NUM(e)->v.flags) & (FL_MONSTER | FL_CLIENT))))
        {
            continue;
        }
        l.keys.pushBack(r.key);
        l.fresh.pushBack(r.fresh ? 1 : 0);
    }
}

constexpr double snapTick  = 1.0 / 72.0;
constexpr double rateBurst = 0.1; // s of his rate the bucket holds (at least a full datagram)
constexpr int    netHeader = 8;   // NetQuake's datagram header (the bytes his link carries a datagram besides ours)

// A record's index in his waits (-1: his own state, never waiting): entities, avatars, poses by entity.
[[nodiscard]] int waitIndex(int key)
{
    const int klass = keyClass(key);
    const int ents  = qcvm ? qcvm->max_edicts : 0;
    const int e     = klass == 1   ? key
                      : klass == 2 ? key - avatarKey
                      : klass == 4 ? key - poseKey
                      : klass == 5 ? key - ragKey
                                   : -1;
    if (e < 0 || e >= ents)
    {
        return -1;
    }
    return (klass == 1 ? 0 : klass == 2 ? 1 : klass == 4 ? 2 : 3) * ents + e;
}
constexpr int waitKinds = 4; // (waitIndex's: entities, avatars, poses, ragdolls)

// A record's weight for the player at `eye` looking along `fwd`: nearer and ahead first.
[[nodiscard]] float weightOf(int key, const float eye[3], const float fwd[3])
{
    const int klass = keyClass(key);
    const int e     = klass == 1 ? key : klass == 2 ? key - avatarKey : klass == 5 ? key - ragKey : key - poseKey;
    if (e <= 0 || e >= qcvm->num_edicts)
    {
        return 1.f;
    }
    const edict_t* ed = EDICT_NUM(e);
    // A replay can predict a lift's travel, but it still needs the actual collision
    // model on arrival and its final position on stopping. Rank close pushers by
    // their bounds, including wide platforms whose centre is nowhere near him.
    if (klass == 1 && static_cast<int>(ed->v.movetype) == MOVETYPE_PUSH && static_cast<int>(ed->v.solid) == SOLID_BSP)
    {
        float gap = 0.f;
        for (int k = 0; k < 3; ++k)
            gap = za::max(gap, za::max(eye[k] - ed->v.absmax[k], ed->v.absmin[k] - eye[k]));
        if (gap <= 160.f)
            return 1024.f / (1.f + gap * 0.01f);
    }
    float d[3], len2 = 0.f, dot = 0.f;
    for (int k = 0; k < 3; k++)
    {
        d[k] = (ed->v.absmin[k] + ed->v.absmax[k]) * 0.5f - eye[k];
        len2 += d[k] * d[k];
        dot += d[k] * fwd[k];
    }
    const float dist = ZA_MATH_SQRTF(len2);
    float       w    = nearUnits / (nearUnits + dist);
    w *= dot > 0.5f * dist ? aheadWeight : 1.f;
    w *= klass == 2 ? aheadWeight : 1.f;
    return w;
}

// The snapshot being made for the client whose datagram is being written (serverBegin .. serverEnd).
struct Building
{
    bool                  on{false};
    int                   slot{-1};
    client_t*             client{nullptr};
    int                   rate{0};
    Snapshot              cur;
    za::U8                body[MAX_DATAGRAM]{};
    za::Vector<float>     prio;     // each record's priority (cur's order)
    za::Vector<za::U8>    unsent;   // each record that waited
    za::Vector<za::U8>    cosmetic; // each record a cosmetic fragment's (B12c)
    za::Vector<za::SizeT> ragOrder; // (holdRagdolls: the changed ones, by priority)
    za::Vector<za::U8>    cosmeticByEnt;
    int                   cosmeticFrame{-1};
    int                   chargeSlot{-1}; // the slot whose datagram serverCharge charges (serverEnd's)
    double                most{0.0};      // (his bucket's size: serverBegin's)
};
seat::SharedWorld<Building, seat::Replication::Authoritative> packet{"snapshot packet"};

// (ragsync) The ragdolls' changed records under vr_net_ragdoll_bytes a snapshot: the highest priorities (near, ahead,
// waited longest: bl.prio) go, the rest are held as the base's (unchanged: not sent, both sides keep the base's, his
// client draws between the poses it has) and wait, their priority growing. A new one (not in the base) always goes, and
// the first changed one whatever its size. A settled ragdoll costs nothing: its record is unchanged (its pose's time
// too: ragdoll::serverPose). -> the records held.
int holdRagdolls(const Snapshot* base)
{
    Building&       bl  = packet.get();
    const za::SizeT n   = bl.cur.records.size();
    const int       cap = static_cast<int>(vr_net_ragdoll_bytes.value);
    if (cap <= 0 || !base)
    {
        return 0;
    }
    za::Vector<za::SizeT>& order = bl.ragOrder;
    order.clear();
    int used = 0;
    for (za::SizeT i = 0; i < n; i++)
    {
        const Record& r = bl.cur.records[i];
        if (keyClass(r.key) != 5)
        {
            continue;
        }
        const Record* b = findKey(*base, r.key);
        if (!b)
        {
            used += r.len;
            continue;
        }
        if (b->len == r.len && ZA_MEMCMP(bl.cur.data(r), base->data(*b), static_cast<za::SizeT>(r.len)) == 0)
        {
            continue;
        }
        // (by priority, the highest first: an insertion, a few ragdolls)
        za::SizeT at = order.size();
        order.pushBack(i);
        while (at > 0 && bl.prio[order[at - 1]] < bl.prio[i])
        {
            order[at] = order[at - 1];
            at--;
        }
        order[at] = i;
    }
    int held = 0;
    for (const za::SizeT i : order)
    {
        Record& r = bl.cur.records[i];
        if (bl.prio[i] == ZA_FLOAT_INFINITY || used == 0 || used + r.len <= cap)
        {
            used += r.len;
            continue;
        }
        bl.unsent[i] = 1;
        held++;
    }
    return held;
}

// (B12c) A cosmetic fragment's entity: a small gib or an explosion's chunk (nothing touches them: vr_smallgibs.qc,
// vr_explosiondebris.cpp), whose updates have a budget of their own (vr_net_cosmetic_bytes).
// Each entity's answer, once a server frame for every client's snapshot (review B7): by entity number, 0 not asked yet
// this frame, 1 no, 2 yes.
[[nodiscard]] bool isCosmetic(int num)
{
    if (num <= 0 || num >= qcvm->num_edicts)
    {
        return false;
    }
    auto& cosmeticFrame = packet.get().cosmeticFrame;
    auto& cosmeticByEnt = packet.get().cosmeticByEnt;
    if (cosmeticFrame != host_framecount || static_cast<int>(cosmeticByEnt.size()) != qcvm->max_edicts)
    {
        cosmeticFrame = host_framecount;
        cosmeticByEnt.clear();
        cosmeticByEnt.resize(static_cast<za::SizeT>(qcvm->max_edicts), 0);
    }
    za::U8& known = cosmeticByEnt[static_cast<za::SizeT>(num)];
    if (known == 0)
    {
        const edict_t* ed   = EDICT_NUM(num);
        const char*    name = ed->free ? "" : PR_GetString(ed->v.classname);
        known = ZA_STRCMP(name, "vr_smallgib") == 0 || ZA_STRCMP(name, "vr_explosion_debris") == 0 ? 2 : 1;
    }
    return known == 2;
}

// (B13c, vr_net_test_hold n, a test aid) The other players' entities and avatars wait n snapshots in each n + 1: their
// records as the base's (unchanged: not sent, both sides keep the base's), as his rate's waits leave them.
void holdPlayers(const Snapshot* base, za::U32 seq)
{
    Building& bl   = packet.get();
    const int hold = static_cast<int>(vr_net_test_hold.value);
    if (hold <= 0 || !base || seq % static_cast<za::U32>(hold + 1) == 0)
    {
        return;
    }
    const int own = bl.client && bl.client->edict ? NUM_FOR_EDICT(bl.client->edict) : 0;
    for (za::SizeT i = 0; i < bl.cur.records.size(); ++i)
    {
        const int key   = bl.cur.records[i].key;
        const int klass = keyClass(key);
        const int e     = klass == 1 ? key : klass == 2 ? key - avatarKey : -1;
        if (e >= 1 && e <= svs.maxclients && e != own && findKey(*base, key))
            bl.unsent[i] = 1;
    }
}

[[nodiscard]] ServerSlot* netsnapSlotOf(int slot)
{
    return slot >= 0 && slot < MAX_SCOREBOARD ? &serverSlots.get(slot) : nullptr;
}

} // namespace

bool serverSendsNow(client_t* client)
{
    const double hz = vr_net_sendhz.value;
    if (!client || !client->netconnection || SV_IsLocalClient(client))
    {
        return true;
    }
    const int   slot = static_cast<int>(client - svs.clients);
    ServerSlot* s    = netmove::serverSends(slot) ? netsnapSlotOf(slot) : nullptr;
    if (!s)
    {
        return true; // (NetQuake's datagrams: each frame, as before)
    }
    // On weak links even a datagram with only the player's own mandatory state can exceed
    // his per-tick credit. Carry the events and flashes for a tick or two as for vr_net_sendhz.
    // Always give him a fresh update within three ticks (unless the host chose a slower rate).
    const double now = realtime, since = now - s->filledAt;
    if (s->counts.rate > 0 && s->filledAt >= 0.0 && since >= 0.0 && since < 2.5 * snapTick &&
        s->tokens + s->counts.rate * since < 0.5 * s->counts.rate * snapTick)
    {
        return false;
    }
    if (hz <= 0.0 || hz >= 72.0 - 0.5)
        return true;
    const double period = 1.0 / za::max(hz, 1.0);
    if (s->nextSendAt >= 0.0 && now + 0.5 * snapTick < s->nextSendAt && s->nextSendAt - now <= 2.0 * period)
    {
        return false;
    }
    // (on the beat; a late frame, a new map's clock or a first: from now)
    const bool beat = s->nextSendAt >= 0.0 && now - s->nextSendAt < period && s->nextSendAt - now <= 2.0 * period;
    s->nextSendAt   = beat ? s->nextSendAt + period : now + period;
    return true;
}

int clientRate(const client_t* client)
{
    const int own = client->edict
                        ? za::max(0,
                                  static_cast<int>(
                                      clientprefs::value(clientprefs::indexOf(&vr_net_rate), &vr_net_rate, client->edict)))
                        : 0;
    const int most = za::max(0, static_cast<int>(vr_net_rate_max.value));
    return own <= 0 ? most : most <= 0 ? own : za::min(own, most);
}

bool serverBegin(client_t* client)
{
    Building& b = packet.get();
    b.on        = false;
    if (!client || !client->netconnection || SV_IsLocalClient(client))
    {
        return false;
    }
    const int         slot   = static_cast<int>(client - svs.clients);
    ServerSlot* const target = netmove::serverSends(slot) ? netsnapSlotOf(slot) : nullptr;
    if (!target)
    {
        return false; // (not a client of QVR_CLC_MOVES yet: NetQuake's datagram, as its moves are)
    }
    b.on     = true;
    b.slot   = slot;
    b.client = client;
    b.cur.clear();
    // (his rate: his own preference under the server's ceiling; the bucket filled by the real time since his last datagram)
    b.rate           = clientRate(client);
    ServerSlot&  s   = *target;
    const double now = realtime;
    if (b.rate > 0)
    {
        const double most = za::max(static_cast<double>(b.rate) * rateBurst, static_cast<double>(DATAGRAM_MTU + netHeader));
        s.tokens = s.filledAt < 0.0 || now < s.filledAt ? most : za::min(most, s.tokens + b.rate * (now - s.filledAt));
        b.most   = most;
    }
    s.filledAt = now;
    return true;
}

void serverCharge(int bytes)
{
    Building&   b = packet.get();
    ServerSlot* s = netsnapSlotOf(b.chargeSlot);
    b.chargeSlot  = -1;
    if (s && b.rate > 0)
    {
        s->tokens = za::max(-b.most, s->tokens - bytes - netHeader);
    }
}

int serverPlayer()
{
    const Building& building = packet.get();
    return building.on && building.client && building.client->edict ? NUM_FOR_EDICT(building.client->edict) : 0;
}

void serverTake(sizebuf_t* msg, int at, int key)
{
    Building& building = packet.get();
    if (!building.on || at < 0 || at > msg->cursize)
    {
        return;
    }
    building.cur.add(key, msg->data + at, msg->cursize - at);
    msg->cursize = at;
}

void serverRecord(int key, const za::U8* data, int len)
{
    Building& building = packet.get();
    if (building.on && len > 0)
    {
        building.cur.add(key, data, len);
    }
}

void serverEnd(sizebuf_t* msg)
{
    Building& bl = packet.get();
    if (!bl.on)
    {
        return;
    }
    bl.on            = false;
    ServerSlot* s    = netsnapSlotOf(bl.slot);
    const int   room = msg->maxsize - msg->cursize - 1 - headerMost;
    if (!s || room <= 0)
    {
        return;
    }
    const za::U32   seq  = s->nextSeq++;
    const Snapshot* base = nullptr;
    if (vr_net_snapshots.value != 0.f && s->acked != 0 && seq - s->acked < static_cast<za::U32>(ring) &&
        s->snaps[s->acked % ring].seq == s->acked)
    {
        base = &s->snaps[s->acked % ring];
    }
    bl.cur.sortByKey();
    Snapshot& sent = s->snaps[seq % ring];
    sizebuf_t body{};
    body.data              = bl.body;
    body.maxsize           = static_cast<int>(sizeof(bl.body));
    const za::SizeT before = bl.cur.records.size();

    // Its budget (B12): the room left after what is written and the broadcast to come (its events before poses, as when
    // the poses came after it; at most half), and under his rate what his bucket holds after them.
    // Spend the last two ticks' credit on combat and movement ahead of the recurring pickup sparkle.
    const bool tight = bl.rate > 0 && s->tokens < bl.rate * (2.0 * snapTick);
    const int culledNow = bl.client && bl.client->edict ? VR_PrepareBroadcast(bl.client->edict, tight) : sv.datagram.cursize;
    const int broadcast = za::min(culledNow + VR_HeldBroadcastBytes(bl.slot), room / 2); // (B13c: and held)
    int       budget    = room - broadcast;
    if (bl.rate > 0)
    {
        budget = za::min(budget, static_cast<int>(s->tokens) - msg->cursize - broadcast - netHeader - 6);
    }
    budget = za::max(budget, 0);
    // Ragdolls sort last, but can spend accumulated credit. One tick of spill
    // can be smaller than the minimum decodable first pose at low rates.
    const int ragSoft = budget;
    // Each record's priority: his own state always first; the others by weight (near, ahead, a player) times their wait.
    const za::SizeT n = bl.cur.records.size();
    bl.prio.resize(n);
    bl.unsent.clear();
    bl.unsent.resize(n, 0);
    const int ents = qcvm->max_edicts;
    s->changed.resize(static_cast<za::SizeT>(ents), 0);
    if (static_cast<int>(s->waits.size()) != waitKinds * ents)
    {
        s->waits.clear();
        s->waits.resize(static_cast<za::SizeT>(waitKinds * ents), 0);
    }
    float eye[3]{}, fwd[3]{1.f, 0.f, 0.f};
    if (const edict_t* p = bl.client ? bl.client->edict : nullptr)
    {
        vec3_t right, up;
        AngleVectors(const_cast<float*>(p->v.v_angle), fwd, right, up);
        for (int k = 0; k < 3; k++)
        {
            eye[k] = p->v.origin[k] + p->v.view_ofs[k];
        }
    }
    bl.cosmetic.clear();
    bl.cosmetic.resize(n, 0);
    const int cosmeticBudget = static_cast<int>(vr_net_cosmetic_bytes.value);
    const int ownEnt         = bl.client && bl.client->edict ? NUM_FOR_EDICT(bl.client->edict) : 0;
    for (za::SizeT i = 0; i < n; i++)
    {
        const int key  = bl.cur.records[i].key;
        bl.cosmetic[i] = cosmeticBudget > 0 && keyClass(key) == 1 && isCosmetic(key) ? 1 : 0;
        const int wi   = waitIndex(key);
        bl.prio[i]     = keyClass(key) == 0 || keyClass(key) == 3 || key == ownEnt
                             ? ZA_FLOAT_INFINITY
                             : weightOf(key, eye, fwd) * (1.f + (wi >= 0 ? s->waits[static_cast<za::SizeT>(wi)] : 0));
    }
    // The camera cannot wait behind cosmetic bodies. A first owner pose
    // shares the mandatory class with player data. Later poses, grabs and
    // contacts lead the ragdoll budget, after ordinary state.
    for (za::SizeT i = n; i > 0; --i)
    {
        const auto& rec = bl.cur.records[i - 1];
        if (rec.key < ragKey)
            break;
        if (keyClass(rec.key) != 5 || rec.len < 6)
            continue;
        const int flags = bl.cur.data(rec)[5];
        if (flags & netrag::ownDeathDollFlag)
        {
            const auto* old = base ? findKey(*base, rec.key) : nullptr;
            bl.prio[i - 1]  = !old || old->len < 6 || !(base->data(*old)[5] & netrag::ownDeathDollFlag)
                                  ? ZA_FLOAT_INFINITY
                                  : 1e15f;
        }
        else if (flags & (netrag::bodyMetFlag | 6))
            bl.prio[i - 1] += 1e9f;
    }
    holdPlayers(base, seq);
    s->counts.ragHeld += holdRagdolls(base);
    // (B12b: the base's own base, kept by both sides: the moving things' trend)
    Trend         trend;
    const za::U32 older = base ? base->baseSeq : 0u;
    if (older != 0 && seq - older < static_cast<za::U32>(ring) && s->snaps[older % ring].seq == older)
    {
        trend = Trend{&s->snaps[older % ring], static_cast<int>(seq - base->seq), static_cast<int>(base->seq - older)};
    }
    Encoder&   work      = encoder.get();
    PoseWaits& poseWaits = work.poseWaits;
    const bool poseTally = bl.slot == poseWaits.slot;
    poseWaits.written.clear();
    poseWaits.written.resize(poseTally ? static_cast<za::SizeT>(ents) : 0, 0);
    work.entityBytes = 0;
    work.tallySent   = true;
    encode(base,
           bl.cur,
           &body,
           room,
           sent,
           sv.protocolflags,
           trend.older ? &trend : nullptr,
           bl.prio.data(),
           bl.unsent.data(),
           za::min(budget, room),
           bl.cosmetic.data(),
           cosmeticBudget > 0 ? cosmeticBudget : -1,
           static_cast<int>(vr_net_cosmetic_fill.value),
           ragSoft,
           {s->changed.data(), ents, seq});
    work.tallySent = false;
    int visible = 0, deferred = 0;
    int cosmeticWaited = 0;
    for (za::SizeT i = 0; i < n; i++)
    {
        const int key = bl.cur.records[i].key;
        if (keyClass(key) == 1)
        {
            ++visible;
            deferred += bl.unsent[i] != 0;
        }
        if (bl.unsent[i] && key > 0 && key < ents)
            s->changed[key] = seq + 1; // An ACK of the deferred frame is not an ACK of the return.
        cosmeticWaited += bl.unsent[i] && bl.cosmetic[i] ? 1 : 0;
        s->counts.ragWaited += bl.unsent[i] && keyClass(bl.cur.records[i].key) == 5 ? 1 : 0;
    }
    VR_NetStatsEntities(bl.client->edict, visible - deferred, visible, work.entityBytes, msg->maxsize);
    sent.baseSeq = base ? base->seq : 0u;
    int waited   = 0;
    for (za::SizeT i = 0; i < n; i++)
    {
        const int wi = waitIndex(bl.cur.records[i].key);
        if (wi >= 0)
        {
            za::U16&  w  = s->waits[static_cast<za::SizeT>(wi)];
            const int pe = bl.cur.records[i].key - poseKey;
            if (poseTally && keyClass(bl.cur.records[i].key) == 4 && pe >= 0 && pe < ents &&
                poseWaits.written[static_cast<za::SizeT>(pe)])
            {
                if (static_cast<int>(poseWaits.byEnt.size()) < ents)
                {
                    poseWaits.byEnt.resize(static_cast<za::SizeT>(ents));
                }
                PoseWait& t = poseWaits.byEnt[static_cast<za::SizeT>(pe)];
                t.sent++;
                t.waitSum += 1.0 + w;
                t.weightSum += static_cast<double>(bl.prio[i]) / (1.0 + w);
            }
            w = bl.unsent[i] ? static_cast<za::U16>(za::min(static_cast<int>(w) + 1, 60000)) : za::U16{0};
        }
        waited += bl.unsent[i];
    }
    bl.chargeSlot = bl.slot;
    sent.seq      = seq;
    logSent(*s, sent);
    MSG_WriteByte(msg, protocol::svc_quakevr);
    MSG_WriteByte(msg, protocol::QVR_SVC_SNAPSHOT);
    const int at = msg->cursize;
    netmove::writeVarint(msg, seq);
    netmove::writeVarint(msg, base ? seq - base->seq : 0u);
    netmove::writeVarint(msg, static_cast<za::U32>(body.cursize));
    SZ_Write(msg, body.data, body.cursize);
    ServerCounts& c = s->counts;
    c.sent++;
    (base ? c.delta : c.full)++;
    c.cut += body.cursize >= room - 8 && sent.records.size() != before ? 1 : 0;
    c.waited += waited;
    c.waitFrames += waited > 0 ? 1 : 0;
    c.cosmeticBytes += work.cosmeticWritten;
    c.cosmeticWaited += cosmeticWaited;
    c.rate = bl.rate;
    c.bytes += msg->cursize - at + 2;
    c.seq   = seq;
    c.acked = s->acked;
    if (seq <= 8 && vr_debug_net.value >= 2.f)
    {
        Con_Printf("mp_signon_snap: slot=%d seq=%u base=%u room=%d budget=%d body=%d records=%d sent=%d waited=%d\n",
                   bl.slot,
                   seq,
                   sent.baseSeq,
                   room,
                   budget,
                   body.cursize,
                   static_cast<int>(before),
                   static_cast<int>(sent.records.size()),
                   waited);
        for (za::SizeT i = 0; i < n; ++i)
            if (bl.unsent[i])
                Con_Printf("mp_signon_wait: slot=%d seq=%u key=%d\n", bl.slot, seq, bl.cur.records[i].key);
    }
}

void serverAck(int slotNum, za::U32 seq)
{
    ServerSlot* s = netsnapSlotOf(slotNum);
    if (s && seq == 0)
    {
        s->acked = 0; // (it has none: a new connection or map, or a demo begun; the next whole)
    }
    else if (s && seq > s->acked && seq < s->nextSeq && s->snaps[seq % ring].seq == seq)
    {
        s->acked = seq;
    }
}

void serverResetMap(int slotNum)
{
    if (ServerSlot* s = netsnapSlotOf(slotNum))
    {
        s->acked = 0;
        for (Snapshot& sn : s->snaps)
        {
            sn.clear();
        }
        for (ServerSlot::Sent& l : s->sentLog)
        {
            l.time = -1.0;
        }
        s->nextSendAt = -1.0;
        // Priority waits are keyed by this world's entity numbers.
        s->waits.clear();
        s->changed.clear();
        s->filledAt = -1.0;
    }
    if (slotNum >= 0 && slotNum < MAX_SCOREBOARD)
    {
        VR_ClearHeldBroadcast(slotNum);
    }
}

int serverSentTimes(int slotNum, int key, double upTo, double stopAt, double* out, int most, double& oldest, bool& sightBegan)
{
    oldest              = -1.0;
    sightBegan          = false;
    const ServerSlot* s = netsnapSlotOf(slotNum);
    if (!s)
    {
        return 0;
    }
    int n = 0;
    for (int k = 1; k <= sentLogLen && n < most; k++)
    {
        const ServerSlot::Sent& l = s->sentLog[(s->sentHead - k + 2 * sentLogLen) % sentLogLen];
        if (l.time < 0.0)
        {
            break; // (none yet, or forgotten by a reset)
        }
        if (l.time > upTo)
        {
            continue; // (made after the message he had read: not drawn yet)
        }
        oldest                     = l.time;
        const za::I32* const first = l.keys.data();
        const za::I32* const last  = first + l.keys.size();
        const za::I32* const at    = za::lowerBound(first, last, static_cast<za::I32>(key));
        if (at == last || *at != key)
        {
            sightBegan = true;
            break; // (out of his sight then: his buffer's history of it starts after this one)
        }
        if (l.fresh[static_cast<za::SizeT>(at - first)])
        {
            out[n++] = l.time;
            if (l.time <= stopAt)
                break;
        }
    }
    return n;
}

ServerCounts serverCounts(int slotNum)
{
    const ServerSlot* s = netsnapSlotOf(slotNum);
    return s ? s->counts : ServerCounts{};
}

namespace
{

// vr_netsnap_selftest's scratch (off the stack).
struct SelftestScratch
{
    Snapshot base, cur, sent, read;
    byte     data[4096]{};
};
// seat-shared: the self-test's scratch
seat::SharedWorld<SelftestScratch, seat::Replication::Authoritative> selftestScratch{"snapshot selftest"};
constexpr unsigned selftestFlags = PRFL_INT32COORD | PRFL_SHORTANGLE; // (Quake VR's server: PROTOCOL_RMQ's)

// B12b: an entity's update as sv_main.c writes it (Quake VR's flags) into `out`: its length. `tail` bytes of Quake VR's
// own after it (from `seed`).
int entityUpdate(za::U8* out, int bits, int num, const float* o, const float* a, int frame, int lerp, int tail, int seed)
{
    sizebuf_t sb{};
    sb.data    = out;
    sb.maxsize = 128;
    bits |= num >= 256 ? U_LONGENTITY : 0;
    bits |= bits >= 65536 ? U_EXTEND1 : 0;
    bits |= bits >= 256 ? U_MOREBITS : 0;
    MSG_WriteByte(&sb, (bits & 0xFF) | U_SIGNAL);
    if (bits & U_MOREBITS)
    {
        MSG_WriteByte(&sb, (bits >> 8) & 0xFF);
    }
    if (bits & U_EXTEND1)
    {
        MSG_WriteByte(&sb, (bits >> 16) & 0xFF);
    }
    (bits & U_LONGENTITY) ? MSG_WriteShort(&sb, num) : MSG_WriteByte(&sb, num);
    if (bits & U_FRAME)
    {
        MSG_WriteByte(&sb, frame);
    }
    const int ob[3] = {U_ORIGIN1, U_ORIGIN2, U_ORIGIN3}, ab[3] = {U_ANGLE1, U_ANGLE2, U_ANGLE3};
    for (int i = 0; i < 3; i++)
    {
        if (bits & ob[i])
        {
            MSG_WriteCoord(&sb, o[i], selftestFlags);
        }
        if (bits & ab[i])
        {
            MSG_WriteAngle(&sb, a[i], selftestFlags);
        }
    }
    if (bits & U_LERPFINISH)
    {
        MSG_WriteByte(&sb, lerp);
    }
    for (int k = 0; k < tail; k++)
    {
        MSG_WriteByte(&sb, (seed * 13 + k * 5) & 0xFF);
    }
    return sb.cursize;
}

// A snapshot of `n` records (keys 0, 1, 3, 5...), record i `len` bytes from `seed`.
void fillSnapshot(Snapshot& s, int n, int len, int seed)
{
    s.clear();
    za::U8 buf[64]{};
    for (int i = 0; i < n; i++)
    {
        for (int k = 0; k < len && k < 64; k++)
        {
            buf[k] = static_cast<za::U8>((i * 31 + k * 7 + seed * (k == 3 ? 1 : 0)) & 0xFF);
        }
        s.add(i == 0 ? 0 : 2 * i - 1, buf, za::min(len, 64));
    }
    s.add(avatarKey + 2, buf, 40);
    s.sortByKey();
}

// An ordinary bot turning through zero with a weapon in either or both hands.
// Use the gameplay writers for the variable-width part of the record.
void testAvatar(Snapshot& s, int hands, int step)
{
    s.clear();
    byte      data[128]{};
    sizebuf_t b{};
    b.data    = data;
    b.maxsize = sizeof(data);
    MSG_WriteByte(&b, protocol::svc_quakevr);
    MSG_WriteByte(&b, protocol::QVR_SVC_AVATAR);
    MSG_WriteShort(&b, 2);
    MSG_WriteByte(&b, step);
    for (int i = 0; i < 3; ++i)
        MSG_WriteShort(&b, 0);
    MSG_WriteShort(&b, -420 * step);
    MSG_WriteShort(&b, -182 * step);
    MSG_WriteShort(&b, 0);
    VrBodyPose body{};
    body.valid = true;
    body.yaw   = -static_cast<float>(step);
    writeBodyPose(&b, body);
    for (int h = 0; h < 2; ++h)
    {
        VrDrawnHand hand;
        hand.flags = VrDrawnHand::solveBit;
        if (hands & (1 << h))
            hand.flags |= VrDrawnHand::weaponBit;
        const float f   = static_cast<float>(step);
        hand.handOrigin = hand.weaponOrigin = {f, -0.25f * f, f * 2.f};
        hand.handAngles                     = {f * 0.1f, -f * 15.f, 0.f};
        hand.weaponAngles                   = {-hand.handAngles.x, hand.handAngles.y, 0.f};
        hand.weaponModel                    = 100;
        hand.weaponFrame                    = static_cast<za::U8>(step);
        writeDrawnHand(&b, hand, glm::vec3{0.f});
    }
    MSG_WriteLong(&b, hands);
    MSG_WriteLong(&b, 0);
    s.add(avatarKey + 2, data, b.cursize);
}

// Include both child widths, a quaternion whose largest component switches,
// optional scale and cut, and a held hand beyond the range of a short.
void testRag(Snapshot& s, int step)
{
    s.clear();
    byte      data[128]{};
    sizebuf_t b{};
    b.data    = data;
    b.maxsize = sizeof(data);
    MSG_WriteByte(&b, protocol::svc_quakevr);
    MSG_WriteByte(&b, protocol::QVR_SVC_RAGPOSE);
    MSG_WriteShort(&b, 410);
    MSG_WriteByte(&b, 6 | 128);
    MSG_WriteByte(&b, 2 | 8 | 16);
    MSG_WriteLong(&b, 2);
    MSG_WriteFloat(&b, 1.5f);
    MSG_WriteLong(&b, 255 + step);
    for (int i = 0; i < 3; ++i)
        MSG_WriteLong(&b, 65535 + step);
    MSG_WriteLong(&b, step ? 0x12345679 : 0);
    MSG_WriteByte(&b, 2);
    for (int i = 1; i < 6; ++i)
    {
        for (int k = 0; k < 3; ++k)
        {
            if (i == 1)
                MSG_WriteShort(&b, 32767 - step);
            else
                MSG_WriteChar(&b, -step);
        }
        MSG_WriteLong(&b, step ? 0x00401004 : 0);
    }
    for (int i = 0; i < 3; ++i)
        MSG_WriteLong(&b, step ? 93000 : -50000);
    s.add(ragKey + 410, data, b.cursize);
}

[[nodiscard]] bool sameSnapshot(const Snapshot& a, const Snapshot& b)
{
    if (a.records.size() != b.records.size())
    {
        return false;
    }
    for (za::SizeT i = 0; i < a.records.size(); i++)
    {
        const Record& x = a.records[i];
        const Record& y = b.records[i];
        if (x.key != y.key || x.len != y.len || ZA_MEMCMP(a.data(x), b.data(y), static_cast<za::SizeT>(x.len)) != 0)
        {
            return false;
        }
    }
    return true;
}

// `cur` encoded against `base` (nullptr none) within `budget`, decoded back against it: the client's equals `sent`.
[[nodiscard]] bool roundTrip(const Snapshot* base,
                             const Snapshot& cur,
                             int             budget,
                             int&            bytes,
                             EntityDelivery  delivery = {},
                             za::U8*         unsent   = nullptr)
{
    SelftestScratch& t = selftestScratch.get();
    sizebuf_t        buf{};
    buf.data    = t.data;
    buf.maxsize = sizeof(t.data);
    encode(base, cur, &buf, budget, t.sent, selftestFlags, nullptr, nullptr, unsent, -1, nullptr, -1, -1, -1, delivery);
    bytes       = buf.cursize;
    net_message = buf;
    MSG_BeginReading();
    return decode(base, buf.cursize, t.read, selftestFlags, nullptr) && sameSnapshot(t.read, t.sent);
}

} // namespace

void selftest_f()
{
    SelftestScratch& t = selftestScratch.get();
    testkit::Tally   tally;
    const auto       check = [&](bool ok, const char* what)
    {
        tally.check(ok);
        Con_Printf("netsnap selftest: %s %s\n", ok ? "PASS" : "FAIL", what);
    };
    const sizebuf_t savedMsg   = net_message;
    const int       savedCount = msg_readcount;
    const qboolean  savedBad   = msg_badread;
    int             fullBytes = 0, sameBytes = 0, deltaBytes = 0, cutBytes = 0;
    fillSnapshot(t.base, 40, 16, 0);
    const bool whole = roundTrip(nullptr, t.base, 4096, fullBytes) && sameSnapshot(t.sent, t.base);
    check(whole, va("a snapshot without a base: whole, read back the same (%d records, %d bytes)", 41, fullBytes));
    int exactBytes = 0;
    check(whole && roundTrip(nullptr, t.base, fullBytes, exactBytes) && exactBytes == fullBytes &&
              sameSnapshot(t.sent, t.base),
          "all records arrive when their actual key headers fit the budget exactly");
    check(whole && roundTrip(nullptr, t.base, fullBytes - 1, exactBytes) && exactBytes < fullBytes &&
              t.sent.records.size() < t.base.records.size(),
          "one byte below the exact budget, only complete records arrive");
    const bool same = roundTrip(&t.base, t.base, 4096, sameBytes) && sameSnapshot(t.sent, t.base);
    check(same && sameBytes == 0, va("the same again against it: read back the same in %d bytes", sameBytes));
    fillSnapshot(t.cur, 40, 16, 0);
    {
        // two records changed by a byte, one gone (key 5), one new (key 200), one longer (key 7)
        Snapshot& c = t.cur;
        c.bytes[c.records[1].at + 3] ^= 0x55;
        c.bytes[c.records[20].at + 9] ^= 0x01;
        Snapshot rebuilt;
        za::U8   buf[64]{};
        for (const Record& r : c.records)
        {
            if (r.key == 5)
            {
                continue;
            }
            rebuilt.add(r.key, r.key == 7 ? buf : c.data(r), r.key == 7 ? 20 : r.len);
        }
        rebuilt.add(200, buf, 12);
        rebuilt.sortByKey();
        c = rebuilt;
    }
    const bool changed = roundTrip(&t.base, t.cur, 4096, deltaBytes) && sameSnapshot(t.sent, t.cur);
    check(changed,
          va("changed, gone, new and resized records: read back the same in %d bytes (whole: %d)", deltaBytes, fullBytes));
    check(deltaBytes > 0 && deltaBytes < 50, va("two one-byte changes, one gone, two whole (32 B): %d bytes", deltaBytes));
    {
        // the predict record (the last key) the only one changed: its step from none is the largest (B8b's undecodable)
        int    lastBytes = 0;
        za::U8 buf[16]{};
        t.base.add(predictKey, buf, 16);
        t.base.sortByKey();
        t.cur = t.base;
        t.cur.bytes[t.cur.records[t.cur.records.size() - 1].at + 5] ^= 0x10;
        const bool lastOk = roundTrip(&t.base, t.cur, 4096, lastBytes) && sameSnapshot(t.sent, t.cur);
        check(lastOk, va("the predict record alone changed: read back the same in %d bytes", lastBytes));
    }
    const bool cutOk = roundTrip(nullptr, t.cur, 200, cutBytes);
    check(cutOk && cutBytes <= 200 && t.sent.records.size() < t.cur.records.size(),
          va("past a budget of 200 bytes: cut there (%d bytes, %d of %d records), the client's as the server keeps it",
             cutBytes,
             static_cast<int>(t.sent.records.size()),
             static_cast<int>(t.cur.records.size())));
    {
        // B12: a pose record (the largest keys) alone new, then changed: read back the same
        int    poseBytes = 0;
        za::U8 buf[48]{};
        t.cur = t.base;
        t.cur.add(poseKey + 300, buf, 48);
        t.cur.sortByKey();
        bool poseOk = roundTrip(&t.base, t.cur, 4096, poseBytes) && sameSnapshot(t.sent, t.cur);
        t.base      = t.cur;
        t.cur.bytes[t.cur.records[t.cur.records.size() - 1].at + 9] ^= 0x22;
        poseOk = poseOk && roundTrip(&t.base, t.cur, 4096, poseBytes) && sameSnapshot(t.sent, t.cur) && poseBytes < 10;
        check(poseOk, va("a pose record new, then a byte of it changed: read back the same (%d bytes)", poseBytes));
    }
    {
        // B12's rate: every record changed, a soft budget of 40 bytes: the player state (infinite priority) and the
        // highest priority go, the others wait as the base's on both sides; read back the same
        t.cur             = t.base;
        const za::SizeT n = t.cur.records.size();
        float           prio[64]{};
        za::U8          unsent[64]{};
        for (za::SizeT i = 0; i < n && i < 64; i++)
        {
            t.cur.bytes[t.cur.records[i].at] ^= 0x01;
            prio[i] = t.cur.records[i].key == clientdataKey ? ZA_FLOAT_INFINITY : i == 30 ? 10.f : 1.f;
        }
        sizebuf_t buf{};
        buf.data    = t.data;
        buf.maxsize = sizeof(t.data);
        encode(&t.base, t.cur, &buf, 4096, t.sent, selftestFlags, nullptr, prio, unsent, 40);
        const int bytes = buf.cursize;
        net_message     = buf;
        MSG_BeginReading();
        bool rateOk = n <= 64 && decode(&t.base, buf.cursize, t.read, selftestFlags, nullptr) &&
                      sameSnapshot(t.read, t.sent);
        int  waited = 0;
        for (za::SizeT i = 0; i < n && i < 64; i++)
        {
            waited += unsent[i];
        }
        rateOk = rateOk && !unsent[0] && !unsent[30] && waited >= static_cast<int>(n) - 6 && bytes <= 40 &&
                 ZA_MEMCMP(t.sent.data(t.sent.records[30]), t.cur.data(t.cur.records[30]), 4) == 0 &&
                 ZA_MEMCMP(t.sent.data(t.sent.records[29]), t.base.data(t.base.records[29]), 4) == 0;
        check(rateOk,
              va("a rate's budget of 40 bytes: the player state and the highest priority sent, %d of %d waited (%d bytes)",
                 waited,
                 static_cast<int>(n),
                 bytes));
    }
    {
        // B12c: the cosmetic fragments' own budget. Every record changed, the odd ones cosmetic (the later, the higher
        // their priority), 30 bytes for them: every other record goes; the cosmetic ones within 30 bytes, the highest
        // priority among them sent, the rest wait as the base's; read back the same
        t.cur             = t.base;
        const za::SizeT n = t.cur.records.size();
        float           prio[64]{};
        za::U8          unsent[64]{};
        za::U8          cosm[64]{};
        int             last = -1;
        for (za::SizeT i = 0; i < n && i < 64; i++)
        {
            t.cur.bytes[t.cur.records[i].at] ^= 0x01;
            const bool self = t.cur.records[i].key == clientdataKey;
            prio[i]         = self ? ZA_FLOAT_INFINITY : 1.f + static_cast<float>(i);
            cosm[i]         = !self && i % 2 == 1 ? 1 : 0;
            last            = cosm[i] ? static_cast<int>(i) : last;
        }
        sizebuf_t buf{};
        buf.data    = t.data;
        buf.maxsize = sizeof(t.data);
        encode(&t.base, t.cur, &buf, 4096, t.sent, selftestFlags, nullptr, prio, unsent, -1, cosm, 30);
        const int cosmeticBytes = encoder.get().cosmeticWritten;
        net_message             = buf;
        MSG_BeginReading();
        bool cosOk  = n <= 64 && last > 0 && decode(&t.base, buf.cursize, t.read, selftestFlags, nullptr) &&
                      sameSnapshot(t.read, t.sent);
        int  others = 0, cosWaited = 0, cosSent = 0;
        for (za::SizeT i = 0; i < n && i < 64; i++)
        {
            others += !cosm[i] && unsent[i] ? 1 : 0;
            cosWaited += cosm[i] && unsent[i] ? 1 : 0;
            cosSent += cosm[i] && !unsent[i] ? 1 : 0;
        }
        cosOk = cosOk && others == 0 && cosSent > 0 && cosWaited > 0 && cosmeticBytes <= 30 && !unsent[last];
        check(cosOk,
              va("the cosmetic fragments' budget of 30 bytes: every other record sent (%d waited), %d of them sent in %d "
                 "bytes (the highest priority among them), %d waited",
                 others,
                 cosSent,
                 cosmeticBytes,
                 cosWaited));
        // B18: their fill. A budget of 120 bytes under a fill the other records already pass: a quarter of it (30);
        // under a fill far above them: more than 30, within the 120; every other record sent in both
        int fillBytes[2]{}, fillOthers = 0;
        for (int k = 0; k < 2; k++)
        {
            ZA_MEMSET(unsent, 0, sizeof(unsent));
            buf.cursize = 0;
            encode(&t.base, t.cur, &buf, 4096, t.sent, selftestFlags, nullptr, prio, unsent, -1, cosm, 120, k == 0 ? 1 : 100000);
            fillBytes[k] = encoder.get().cosmeticWritten;
            for (za::SizeT i = 0; i < n && i < 64; i++)
            {
                fillOthers += !cosm[i] && unsent[i] ? 1 : 0;
            }
        }
        check(fillOthers == 0 && fillBytes[0] > 0 && fillBytes[0] <= 30 && fillBytes[1] > 30 && fillBytes[1] <= 120,
              va("the cosmetic fragments' fill: a quarter of their 120 bytes past it (%d), more under it (%d); every other "
                 "record sent (%d waited)",
                 fillBytes[0],
                 fillBytes[1],
                 fillOthers));
    }
    {
        // (ragsync2) A ragdoll's record goes only in the room the others leave: every record changed, a new ragdoll's
        // (240 bytes) with the highest priority, a soft budget all the others fit in but not it too: none of them
        // waits, the ragdoll does; read back the same
        t.cur             = t.base;
        const za::SizeT n = t.cur.records.size();
        float           prio[65]{};
        za::U8          unsent[65]{};
        for (za::SizeT i = 0; i < n && i < 64; i++)
        {
            t.cur.bytes[t.cur.records[i].at] ^= 0x01;
            prio[i] = t.cur.records[i].key == clientdataKey ? ZA_FLOAT_INFINITY : 1.f;
        }
        sizebuf_t buf{};
        buf.data    = t.data;
        buf.maxsize = sizeof(t.data);
        encode(&t.base, t.cur, &buf, 4096, t.sent, selftestFlags, nullptr, prio, unsent, -1);
        const int othersBytes = buf.cursize;
        za::U8    rag[240];
        for (int k = 0; k < 240; k++)
        {
            rag[k] = static_cast<za::U8>(k * 7 + 1);
        }
        t.cur.add(ragKey + 300, rag, 240);
        t.cur.sortByKey();
        const za::SizeT ri    = t.cur.records.size() - 1;
        bool            ragOk = n < 64 && t.cur.records[ri].key == ragKey + 300;
        prio[ri]              = 100.f;
        ZA_MEMSET(unsent, 0, sizeof(unsent));
        buf.cursize = 0;
        encode(&t.base, t.cur, &buf, 4096, t.sent, selftestFlags, nullptr, prio, unsent, othersBytes + 3 * static_cast<int>(n) + 8);
        net_message = buf;
        MSG_BeginReading();
        ragOk = ragOk && decode(&t.base, buf.cursize, t.read, selftestFlags, nullptr) && sameSnapshot(t.read, t.sent);
        int othersWaited = 0;
        for (za::SizeT i = 0; i < ri; i++)
        {
            othersWaited += unsent[i];
        }
        ragOk = ragOk && othersWaited == 0 && unsent[ri];
        check(ragOk,
              va("a ragdoll's record (the highest priority) in the room the others leave: %d of %d others waited, the "
                 "ragdoll %s",
                 othersWaited,
                 static_cast<int>(n),
                 unsent[ri] ? "waited" : "went"));
    }
    {
        // B12b: entity updates by their fields. A grunt (300: a long number) and its weapon (301) stepping: origins,
        // yaw, frame and lerp changed, the weapon's tail not; then the grunt's layout changed (its pitch now sent, its
        // lerp not): read back the same, in fewer bytes than byte by byte (the delta of the same, measured by encode)
        za::U8      u[4][128];
        const float o0[3] = {-260.f, 62.f, 24.f}, o1[3] = {-252.5f, 66.f, 24.f}, a0[3] = {0.f, 90.f, 0.f},
                    a1[3]  = {0.f, 97.f, 0.f};
        const float wa0[3] = {10.f, 90.f, 5.f}, wa1[3] = {12.f, 96.f, 4.f};
        const int   gb = U_ORIGIN1 | U_ORIGIN2 | U_ORIGIN3 | U_ANGLE2 | U_FRAME | U_STEP | U_LERPFINISH;
        const int   wb = U_ORIGIN1 | U_ORIGIN2 | U_ORIGIN3 | U_ANGLE1 | U_ANGLE2 | U_ANGLE3;
        const int   g0 = entityUpdate(u[0], gb, 300, o0, a0, 12, 25, 0, 0);
        const int   w0 = entityUpdate(u[1], wb, 301, o0, wa0, 0, 0, 6, 1);
        const int   g1 = entityUpdate(u[2], gb, 300, o1, a1, 13, 21, 0, 0);
        const int   w1 = entityUpdate(u[3], wb, 301, o1, wa1, 0, 0, 6, 1);
        t.base.clear();
        t.base.add(300, u[0], g0);
        t.base.add(301, u[1], w0);
        t.cur.clear();
        za::U32 changes[302]{};
        t.base.seq = 1;
        t.cur.add(300, u[2], g1);
        t.cur.add(301, u[1], w0);
        int        returnBytes = 0;
        const bool displaced   = roundTrip(&t.base, t.cur, 4096, returnBytes, {changes, 302, 2}) && changes[300] == 2 &&
                                 !changes[301];
        za::U8     held[2]{1, 0};
        check(displaced && roundTrip(&t.base, t.cur, 4096, returnBytes, {changes, 302, 3}, held) && !returnBytes &&
                  sameSnapshot(t.read, t.base) && !t.read.records[0].fresh && changes[300] == 2,
              "withholding a moving player keeps the base without a fresh sample");
        t.cur.clear();
        t.cur.add(300, u[0], g0);
        t.cur.add(301, u[1], w0);
        check(roundTrip(&t.base, t.cur, 4096, returnBytes, {changes, 302, 3}, held) && !returnBytes &&
                  !t.read.records[0].fresh,
              "a withheld return cannot trigger a premature refresh");
        check(displaced && roundTrip(&t.base, t.cur, 0, returnBytes, {changes, 302, 3}) && !t.read.records[0].fresh &&
                  roundTrip(&t.base, t.cur, 4096, returnBytes, {changes, 302, 4}) && sameSnapshot(t.read, t.cur) &&
                  t.read.records[0].fresh && !t.read.records[1].fresh && changes[300] == 2,
              "a deferred return to the acknowledged pose supplies a fresh sample");
        t.base.seq = 4;
        check(roundTrip(&t.base, t.cur, 4096, returnBytes, {changes, 302, 5}) && !returnBytes,
              "acknowledging the return ends the refresh");
        t.base.seq = 0;
        t.cur.clear();
        t.cur.add(300, u[2], g1);
        t.cur.add(301, u[3], w1);
        int  fieldBytes = 0, byteBytes = 0;
        bool ok   = roundTrip(&t.base, t.cur, 4096, fieldBytes) && sameSnapshot(t.read, t.cur);
        byteBytes = 2 * 2 + bytesDelta(nullptr, u[0], u[2], g0) + bytesDelta(nullptr, u[1], u[3], w0);
        check(ok && fieldBytes < byteBytes,
              va("a grunt and its weapon stepping, by their fields: read back the same in %d bytes (byte by byte: %d)",
                 fieldBytes,
                 byteBytes));
        const int g2 = entityUpdate(u[2], (gb | U_ANGLE1) & ~U_LERPFINISH, 300, o1, a1, 13, 0, 0, 0);
        t.cur.clear();
        t.cur.add(300, u[2], g2);
        t.cur.add(301, u[3], w1);
        int layoutBytes = 0;
        ok              = roundTrip(&t.base, t.cur, 4096, layoutBytes) && sameSnapshot(t.read, t.cur);
        check(ok && layoutBytes < g2 + w1,
              va("the grunt's fields changed (a pitch sent, no lerp): read back the same in %d bytes "
                 "(whole: %d)",
                 layoutBytes,
                 g2 + w1 + 4));
        // not an update (a record of an entity's key that is no update: no U_SIGNAL) and a truncated one: byte by byte
        t.cur.bytes[t.cur.records[0].at] = 0x01;
        int oddBytes                     = 0;
        ok                               = roundTrip(&t.base, t.cur, 4096, oddBytes) && sameSnapshot(t.read, t.cur);
        check(ok, va("a record that is no update: read back the same (%d bytes)", oddBytes));

        // a gib flying and tumbling (every origin and angle changing by as much each frame), the base 2 frames past its
        // older, the current 1 past the base: against its trend (where its last change carries it) it is nearly free
        const float go[3][3] = {{100.f, 40.f, 80.f}, {124.f, 36.f, 86.f}, {136.f, 34.f, 89.f}};
        const float ga[3][3] = {{10.f, 20.f, 30.f}, {50.f, 60.f, 10.f}, {70.f, 80.f, 0.f}};
        const int   gibBits  = U_ORIGIN1 | U_ORIGIN2 | U_ORIGIN3 | U_ANGLE1 | U_ANGLE2 | U_ANGLE3;
        Snapshot    older;
        for (int i = 0; i < 3; i++)
        {
            const int len = entityUpdate(u[i], gibBits, 77, go[i], ga[i], 0, 0, 0, 0);
            Snapshot& s   = i == 0 ? older : i == 1 ? t.base : t.cur;
            s.clear();
            s.add(77, u[i], len);
        }
        const Trend trend{&older, 1, 2};
        int         sizes[2]{};
        bool        trendOk = true;
        for (int k = 0; k < 2; k++)
        {
            sizebuf_t buf{};
            buf.data    = t.data;
            buf.maxsize = sizeof(t.data);
            encode(&t.base, t.cur, &buf, 4096, t.sent, selftestFlags, k ? &trend : nullptr);
            sizes[k]    = buf.cursize;
            net_message = buf;
            MSG_BeginReading();
            trendOk = trendOk && decode(&t.base, buf.cursize, t.read, selftestFlags, k ? &trend : nullptr) &&
                      sameSnapshot(t.read, t.cur);
        }
        check(trendOk && sizes[1] < sizes[0] && sizes[1] <= 4,
              va("a gib flying and tumbling, against its trend: read back the same in %d bytes (against the base: %d)",
                 sizes[1],
                 sizes[0]));
    }
    {
        int        bytes    = 0;
        const auto verified = [&](int op)
        {
            return roundTrip(&t.base, t.cur, sizeof(t.data), bytes) && bytes > 0 && (t.data[0] & 3) == op &&
                   sameSnapshot(t.cur, t.read);
        };
        bool bots = true;
        for (int mask = 0; mask < 4; ++mask)
        {
            testAvatar(t.base, mask, 0);
            testAvatar(t.cur, mask, 1);
            bots = bots && verified(opFields);
        }
        check(bots, "bot head, hands and weapon deltas round-trip for every weapon mask");
        t.cur.bytes.back() ^= 1;
        check(verified(opDelta), "a changed avatar tail falls back to a byte delta");
        testRag(t.base, 0);
        testRag(t.cur, 1);
        check(verified(opFields), "held ragdoll with mixed child widths and changed quaternion axes");
    }
    net_message   = savedMsg;
    msg_readcount = savedCount;
    msg_badread   = savedBad;
    tally.verdict("netsnap selftest");
}

// vr_net_classes [reset] (the server): its snapshots' entity entries to every remote client since the reset, by the
// entities' classnames, the costliest first ("mp_netclass: class=... bytes=... entries=... whole=... ents=...", then
// "mp_netclass: done"): what a gib storm's bytes are (B12c). A slot reused by another thing counts as what is in it now.
void classesReport()
{
    struct ByClass
    {
        const char* name{""};
        long long   bytes{0};
        int         entries{0}, whole{0}, ents{0};
    };
    za::Vector<ByClass> by;
    if (sv.active)
    {
        const progs::ServerVm vm;
        const auto&           sentByEnt = encoder.get().sentByEnt;
        for (za::SizeT n = 1; n < sentByEnt.size() && static_cast<int>(n) < qcvm->num_edicts; n++)
        {
            const SentTally& t = sentByEnt[n];
            if (t.entries == 0)
            {
                continue;
            }
            const edict_t* ed   = EDICT_NUM(static_cast<int>(n));
            const char*    name = ed->free ? "(freed)" : PR_GetString(ed->v.classname);
            ByClass*       hit  = nullptr;
            for (ByClass& b : by)
            {
                hit = !hit && ZA_STRCMP(b.name, name) == 0 ? &b : hit;
            }
            if (!hit)
            {
                by.emplaceBack(ByClass{name});
                hit = &by.back();
            }
            hit->bytes += t.bytes;
            hit->entries += t.entries;
            hit->whole += t.whole;
            hit->ents++;
        }
        za::quickSort(by.begin(), by.end(), [](const ByClass& a, const ByClass& b) { return a.bytes > b.bytes; });
        for (za::SizeT i = 0; i < by.size() && i < 10; i++)
        {
            Con_Printf("mp_netclass: class=%s bytes=%lld entries=%d whole=%d ents=%d\n",
                       by[i].name[0] ? by[i].name : "(none)",
                       by[i].bytes,
                       by[i].entries,
                       by[i].whole,
                       by[i].ents);
        }
    }
    Con_Printf("mp_netclass: done\n");
}

void init()
{
    Cmd_AddCommand("vr_netsnap_selftest", selftest_f);
    netrag::initServer();
    Cmd_AddCommand("vr_net_classes",
                   []
    {
        if (Cmd_Argc() > 1 && !q_strcasecmp(Cmd_Argv(1), "reset"))
        {
            encoder.get().sentByEnt.clear();
        }
        classesReport();
    });
    // vr_net_posewaits <slot>: (the server, B19) from now on, client slot <slot>'s pose records as they went; without
    // an argument, what went since ("mp_posewait: ent=N sent=N wait=<mean frames waited plus one> weight=<mean>")
    Cmd_AddCommand("vr_net_posewaits",
                   []
    {
        auto& poseWaits = encoder.get().poseWaits;
        if (Cmd_Argc() > 1)
        {
            poseWaits.slot = Q_atoi(Cmd_Argv(1));
            poseWaits.byEnt.clear();
        }
        for (za::SizeT e = 0; e < poseWaits.byEnt.size(); e++)
        {
            const PoseWait& t = poseWaits.byEnt[e];
            if (t.sent > 0)
            {
                Con_Printf("mp_posewait: ent=%d sent=%lld wait=%.3f weight=%.3f\n",
                           static_cast<int>(e),
                           t.sent,
                           t.waitSum / static_cast<double>(t.sent),
                           t.weightSum / static_cast<double>(t.sent));
            }
        }
        Con_Printf("mp_posewait: done\n");
    });
}

} // namespace qvr::netsnap
