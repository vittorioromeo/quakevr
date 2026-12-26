// Server receive, reorder and apply. Each connected client owns its own history.
#include "vr_netmove_server.hpp"
#include "vr_move_impulses.hpp"
#include "q_types.h"
#include "vr_netsnap_server.hpp"
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include <glm/gtc/quaternion.hpp>
#include "q_limits.h"
#include "sys.h"
#include "common.h"
#include "net.h"
#include "cmd.h"
#include "server.h"
#include "console.h"
#include "host.h"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "vr_move.hpp"
#include "vr_api_core.h"
#include "vr_api_proto.h"
#include "cvars/vr_cvars_mp.hpp"
#include "cvars/vr_cvars_net.hpp"
#include "vr_protocol.hpp"
#include "vr_melee_shared.h"

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/IsFinite.hpp"
#include "Zancle/Base/Memcmp.hpp"
#include "Zancle/Base/Memset.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/Fmod.hpp"
#include "Zancle/Math/Round.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Sqrt.hpp"


namespace qvr::netmove
{
namespace
{
const Quant zeroQuant{};

// (B20) The ticks over which the move buffer measures a client's jitter (2 s at 72 Hz): a spike's depth lasts this long.
constexpr int lateWindow = 144;

// The server's per client slot: the moves read (`ring` back), the newest run.
struct ServerSlot
{
    za::U32      last{0};
    za::U32      low{0};  // the lockstep's and the buffer's first move: the oldest read before one ran (0: none read)
    za::U32      read{0}; // the move buffer's newest move read (B19: kept until a tick runs it; 0: none)
    za::U32      seqs[ring]{};
    Quant        moves[ring];
    Came         came[ring];    // (mpflakes) each kept move's first read and its quiet allowance (serverCame)
    double       heardAt{-1.0}; // the server's time of the last packet read (-1: none yet)
    double       quiet{0.0};    // the quiet allowance then
    ServerCounts counts;
    bool         sends{false}; // it sent QVR_CLC_MOVES: acknowledged in its datagrams
    // The presses read and not run yet, the oldest first (his `pressesMost` and those of the moves kept: ring / 2 at
    // most), and the newest number read (kept over a level change: one he sends again is known).
    Press   presses[pressesMost + ring / 2];
    int     pressCount{0};
    za::U32 pressRead{0};
    // (B20) The buffer's depth by his link's jitter: each move's lateness when it first came (the buffer's tick count
    // less its number), the lowest and highest of each tick's over the last `lateWindow` ticks.
    za::U32 tick{0};              // the buffer's ticks since the slot's reset
    int     lateLo[lateWindow]{}; // ... each tick's lowest lateness (lateAny: any move came in it)
    int     lateHi[lateWindow]{};
    bool    lateAny[lateWindow]{};
    int     curLo{0}, curHi{0}; // ... the coming tick's so far
    bool    curAny{false};
};
// seat-shared: the server's, each player slot's
za::Vector<ServerSlot> serverSlots;
// seat-shared: the server's, the move being run's
Came applying; // (mpflakes) the move being run's (serverCame)

[[nodiscard]] ServerSlot* netmoveSlotOf(int slot, bool make)
{
    if (slot < 0 || slot >= MAX_SCOREBOARD)
    {
        return nullptr;
    }
    if (slot >= static_cast<int>(serverSlots.size()))
    {
        if (!make)
        {
            return nullptr;
        }
        serverSlots.resize(static_cast<za::SizeT>(slot) + 1);
    }
    return &serverSlots[static_cast<za::SizeT>(slot)];
}

} // namespace

namespace
{
// Only fill gaps within the retained history. A delayed packet can be a whole
// ring behind a pending move and still be close to the last executed move.
constexpr bool mayStoreMove(za::U32 seq, za::U32 resident, za::U32 last)
{
    return seq >= resident && (seq > last || last - seq < ring);
}

constexpr za::U32 firstBuffered(za::U32 low, za::U32 seq)
{
    return !low || seq < low ? seq : low;
}

static_assert(firstBuffered(firstBuffered(0, 5), 1) == 1);
static_assert(firstBuffered(firstBuffered(0, 1), 5) == 1);
static_assert(!mayStoreMove(1, ring + 1, ring));
static_assert(mayStoreMove(ring + 1, 1, ring));
static_assert(mayStoreMove(3, 0, 4));

// (B19) The move buffer: on unless the harness's lockstep runs the moves by number.
[[nodiscard]] bool buffering()
{
    return vr_net_movebuffer.value >= 1.f && vr_mp_lockstep.value < 1.f;
}

// Move `s` is run as `m`, `was` the last one run before it: the presses up to it.
void runMove(client_t* client, ServerSlot& slot, const ApplyFn& apply, WireMove& m, za::U32 s, za::U32 was, bool newest)
{
    m.impulse = 0;
    int done  = 0;
    for (; done < slot.pressCount && slot.presses[done].seq <= s; done++)
    {
        const Press& p = slot.presses[done];
        slot.counts.presses++;
        if (p.seq == s)
        {
            m.impulse = p.impulse; // (its buttons are the move's)
            continue;
        }
        slot.counts.pressesLate++;
        if (p.impulse)
        {
            apply.press(client, p);
        }
        if (p.seq > was)
        {
            m.buttons |= p.buttons & (Press::attack | Press::jump);
            m.vr.buttons |= p.buttons & Press::offAttack ? protocol::QVR_BUTTON_OFFHANDATTACK : 0;
        }
    }
    for (int k = done; k < slot.pressCount; k++)
    {
        slot.presses[k - done] = slot.presses[k];
    }
    slot.pressCount -= done;
    apply.move(client, m, newest);
}

// The presses of a packet whose newest move is `newest` (false: malformed): those not read before kept.
bool readPresses(ServerSlot& slot, za::U32 newest)
{
    const int n = MSG_ReadByte();
    za::U32   id;
    if (n < 1 || n > pressesMost || !readVarint(id) || id == 0 || id > 0x7FFFFFFFu)
    {
        return false;
    }
    for (int k = 0; k < n; k++, id++)
    {
        Press p;
        if (!readPress(p, newest))
        {
            return false;
        }
        if (id <= slot.pressRead)
        {
            continue;
        }
        if (slot.pressCount == static_cast<int>(sizeof(slot.presses) / sizeof(slot.presses[0])))
        {
            return false; // (no client of ours has as many)
        }
        p.id                            = id;
        slot.pressRead                  = id;
        slot.presses[slot.pressCount++] = p;
    }
    return true;
}

// The oldest move kept after the last one run, run (a gap before it: lost) -> false: none kept. (B20) !skipGap: a gap
// before it waits instead (-> false; *gap set): a move reordered on the way comes a tick or two after a newer one.
bool runOldest(client_t* client, ServerSlot& slot, const ApplyFn& apply, bool skipGap = true, bool* gap = nullptr)
{
    if (slot.read == 0 || slot.read <= slot.last)
    {
        return false;
    }
    za::U32 from = slot.last != 0 ? slot.last + 1 : slot.low;
    if (from == 0 || from > slot.read)
    {
        return false;
    }
    if (slot.read - from >= static_cast<za::U32>(ring))
    {
        from = slot.read - static_cast<za::U32>(ring) + 1; // (older ones gone from the ring)
    }
    za::U32 s = from;
    while (s <= slot.read && slot.seqs[s % ring] != s)
    {
        s++;
    }
    if (s > slot.read)
    {
        return false;
    }
    if (s != from && !skipGap)
    {
        if (gap)
        {
            *gap = true;
        }
        return false;
    }
    if (slot.last != 0)
    {
        slot.counts.lost += static_cast<int>(s - slot.last - 1);
        if (s != slot.last + 1 && vr_mp_watch.value >= 3.f)
        {
            Con_Printf("mp_netmove_skip: moves %u-%u never came (read %u, tick %u, %s)\n",
                       slot.last + 1,
                       s - 1,
                       slot.read,
                       slot.tick,
                       gap ? "the tick's first" : "over the depth");
        }
    }
    const za::U32 was = slot.last;
    slot.last         = s;
    slot.counts.run++;
    WireMove m;
    dequantize(slot.moves[s % ring], m);
    applying = slot.came[s % ring];
    runMove(client, slot, apply, m, s, was, s == slot.read);
    return true;
}

// The kept moves run until at most `keep` wait (by number: a lost one between counts).
void runWaiting(client_t* client, ServerSlot& slot, const ApplyFn& apply, za::U32 keep)
{
    while (slot.read > slot.last && slot.read - slot.last > keep && runOldest(client, slot, apply))
    {
    }
}

// (B20) A buffer tick begun: the moves' lateness read since the last one kept in the window -> the moves left waiting
// after this tick at most. vr_net_movebuffer at least; with vr_net_movebuffer_max over it, the spread of the lateness
// over the window (his jitter, a lost packet's move come with the next, a reordered one), up to vr_net_movebuffer_max:
// a move then runs a whole depth after the earliest of its kind would, never sooner than it may come, so a jittery
// link's moves still run one a tick (each meeting the movers where his replay met them); a quiet link's depth is the
// least again once the window has passed (the moves over it run together then: the latency back).
za::U32 bufferDepth(ServerSlot& slot)
{
    const int w     = static_cast<int>(slot.tick % static_cast<za::U32>(lateWindow));
    slot.lateLo[w]  = slot.curLo;
    slot.lateHi[w]  = slot.curHi;
    slot.lateAny[w] = slot.curAny;
    slot.curAny     = false;
    slot.tick++;
    const float most  = static_cast<float>(ring / 2);
    const float least = za::clamp(vr_net_movebuffer.value, 1.f, most);
    const float cap   = za::clamp(vr_net_movebuffer_max.value, least, most);
    if (cap <= least)
    {
        return static_cast<za::U32>(least);
    }
    bool any = false;
    int  lo = 0, hi = 0;
    for (int k = 0; k < lateWindow; k++)
    {
        if (slot.lateAny[k])
        {
            lo  = any ? za::min(lo, slot.lateLo[k]) : slot.lateLo[k];
            hi  = any ? za::max(hi, slot.lateHi[k]) : slot.lateHi[k];
            any = true;
        }
    }
    const float spread    = any ? static_cast<float>(hi - lo) : 0.f;
    slot.counts.spreadMax = za::max(slot.counts.spreadMax, hi - lo);
    return static_cast<za::U32>(za::clamp(spread, least, cap));
}
} // namespace

bool serverRead(client_t* client, const ApplyFn& apply, bool stale)
{
    const int   slotNum = static_cast<int>(client - svs.clients);
    ServerSlot* slot    = netmoveSlotOf(slotNum, true);
    const int   start   = msg_readcount;
    za::U32     snapAck, base, first;
    if (!slot || !readVarint(snapAck) || !readVarint(base))
    {
        return false;
    }
    if (!stale)
    {
        netsnap::serverAck(slotNum, snapAck); // (B20: an overtaken one's is older)
    }
    const int  counted = MSG_ReadByte();
    const bool pressed = counted > 0 && (counted & pressFlag) != 0;
    const int  count   = pressed ? counted & ~pressFlag : counted;
    if (count < 1 || count > repeats + 1 || !readVarint(first) || first == 0 || first > 0x7FFFFFFFu)
    {
        return false; // (a number past any game's: the sums below would wrap, and runOldest's search with them)
    }
    if (pressed && !readPresses(*slot, first + static_cast<za::U32>(count) - 1))
    {
        return false;
    }
    slot->sends = true;
    // (mpflakes) The quiet allowance: a gap before this packet (his frame hitch: none came) is allowed his moves' times
    // after it, spent as the server's time goes on (the burst of moves his frame's catch-up ticks make all name the
    // newest message from before the hitch; once he reads the server's again, his times are fresh).
    const double now = sv.qcvm.time;
    const double gap = slot->heardAt >= 0.0 ? za::max(now - slot->heardAt, 0.0) : 0.0;
    slot->quiet      = za::max(gap, slot->quiet - gap);
    slot->heardAt    = now;
    const Came came{now, slot->quiet};
    bool       decodable = base == 0 || slot->seqs[base % ring] == base;
    Quant      prev      = base != 0 && decodable ? slot->moves[base % ring] : zeroQuant;
    if (!decodable)
    {
        slot->counts.undecodable++;
    }
    Quant      cur;
    const bool lockstep = vr_mp_lockstep.value >= 1.f;
    const bool buffered = buffering();
    if (stale && (!buffered || lockstep))
    {
        return true; // (its moves run already or by number: nothing to keep)
    }
    if (!buffered && slot->read > slot->last)
    {
        runWaiting(client, *slot, apply, 0); // (the buffer just turned off: what it kept runs first, in order)
    }
    for (int i = 0; i < count; i++)
    {
        const za::U32 s = first + static_cast<za::U32>(i);
        if (!readDelta(prev, cur))
        {
            return false;
        }
        prev = cur;
        if (!decodable)
        {
            continue; // (read past: the message stays in step)
        }
        if (!mayStoreMove(s, slot->seqs[s % ring], slot->last))
        {
            continue; // delta consumed above, even when the resident is newer
        }
        if (buffered && s > slot->last && slot->seqs[s % ring] != s)
        {
            // (B20) its lateness, first come: the buffer's ticks less its number (a steady link: the same each move)
            const int late = static_cast<int>(slot->tick - s);
            slot->curLo    = slot->curAny ? za::min(slot->curLo, late) : late;
            slot->curHi    = slot->curAny ? za::max(slot->curHi, late) : late;
            slot->curAny   = true;
        }
        if (slot->seqs[s % ring] != s)
        {
            slot->came[s % ring] = came;
        }
        slot->seqs[s % ring]  = s;
        slot->moves[s % ring] = cur;
        // Before the first tick the oldest accepted move can arrive after the newest.
        if ((buffered || lockstep) && slot->last == 0)
        {
            slot->low = firstBuffered(slot->low, s);
        }
        if (lockstep)
        {
            continue;
        }
        if (buffered)
        {
            if (s > slot->last && s > slot->read)
            {
                slot->counts.recovered += i == count - 1 ? 0 : 1;
                slot->read = s;
            }
            continue;
        }
        if (s <= slot->last)
        {
            continue; // (run already: a repeat)
        }
        if (slot->last > 0 && s > slot->last + 1)
        {
            slot->counts.lost += static_cast<int>(s - slot->last - 1);
        }
        const bool newest = i == count - 1;
        slot->counts.recovered += newest ? 0 : 1;
        slot->counts.run++;
        const za::U32 was = slot->last;
        slot->last        = s;
        WireMove m;
        dequantize(cur, m);
        applying = came;
        runMove(client, *slot, apply, m, s, was, newest);
    }
    slot->counts.bytes += msg_readcount - start + 1;
    return true;
}

void serverWriteAck(sizebuf_t* msg, int slotNum, const MoveImpulses& impulses)
{
    const ServerSlot* slot = netmoveSlotOf(slotNum, false);
    if (!slot || !slot->sends || slot->last == 0 || msg->cursize + 10 > msg->maxsize ||
        !impulses.canAcknowledge(slot->pressCount))
    {
        return;
    }
    MSG_WriteByte(msg, protocol::svc_quakevr);
    MSG_WriteByte(msg, protocol::QVR_SVC_MOVEACK);
    MSG_WriteLong(msg, static_cast<int>(slot->read > slot->last ? slot->read : slot->last)); // (kept: read, B19)
    MSG_WriteLong(msg, static_cast<int>(slot->pressRead));
}

bool serverSends(int slotNum)
{
    const ServerSlot* slot = netmoveSlotOf(slotNum, false);
    return slot && slot->sends;
}

bool serverTakesStale(int slotNum)
{
    return serverSends(slotNum) && buffering();
}

za::U32 serverLast(int slotNum)
{
    const ServerSlot* slot = netmoveSlotOf(slotNum, false);
    return slot ? slot->last : 0;
}

namespace
{
[[nodiscard]] za::U32 nextOf(const ServerSlot& slot)
{
    const za::U32 next = slot.last != 0 ? slot.last + 1 : slot.low;
    return next != 0 && slot.seqs[next % ring] == next ? next : 0;
}

// vr_mp_lockstep_movelog's scratch (big: off the stack).
// seat-shared: scratch
Quant moveLogQuant;

// (B14e) A move the lockstep runs, every value as the world gets it (its pose clock the server's), 64 a line: two runs'
// moves compared (Misc/quakevr/mp: mp_test.py lock_moves_diff).
void logMove(int slotNum, za::U32 rel, const WireMove& m)
{
    quantize(m, moveLogQuant);
    const int n = numValues();
    for (int part = 0; part * 64 < n; part++)
    {
        char line[1024];
        int  len = q_snprintf(line, sizeof(line), "mp_movelog: slot=%d rel=%u part=%d", slotNum, rel, part);
        for (int i = part * 64; i < n && i < part * 64 + 64 && len < static_cast<int>(sizeof(line)) - 16; i++)
        {
            len += q_snprintf(line + len, sizeof(line) - static_cast<za::SizeT>(len), " %d", moveLogQuant.v[i]);
        }
        Con_Printf("%s\n", line);
    }
}
} // namespace

bool serverHasNext(int slotNum)
{
    const ServerSlot* slot = netmoveSlotOf(slotNum, false);
    return slot && nextOf(*slot) != 0;
}

bool serverRunNext(client_t* client, const ApplyFn& apply)
{
    ServerSlot*   slot = netmoveSlotOf(static_cast<int>(client - svs.clients), false);
    const za::U32 next = slot ? nextOf(*slot) : 0;
    if (next == 0)
    {
        return false;
    }
    const za::U32 was = slot->last;
    slot->last        = next;
    slot->counts.run++;
    WireMove m;
    dequantize(slot->moves[next % ring], m);
    if (m.vr.poseClock >= 0.f)
    {
        // (B14c) The poses' clock from the first move the world ran, a step a move: the client's own count starts at
        // its connection, and the first move the server runs (slot->low, the oldest read since the slot's reset) is a
        // matter of timing; the melee's speeds over the clock's 10-microsecond steps (.vr_posetime, .mh_hdt) went
        // apart between runs by one of them.
        m.vr.poseClock = static_cast<float>(
            za::fmod(static_cast<double>(next - slot->low) * host_frametime, static_cast<double>(VR_POSE_CLOCK_WRAP)));
    }
    if (vr_mp_lockstep_movelog.value >= 1.f)
    {
        logMove(static_cast<int>(client - svs.clients), next - slot->low, m);
    }
    applying = Came{sv.qcvm.time, 0.0}; // (the lockstep's: judged as it runs, as before -- the same every run)
    runMove(client, *slot, apply, m, next, was, true);
    return true;
}

void serverRunBuffered(client_t* client, const ApplyFn& apply)
{
    ServerSlot* slot = netmoveSlotOf(static_cast<int>(client - svs.clients), false);
    if (!slot || !slot->sends || vr_mp_lockstep.value >= 1.f)
    {
        return;
    }
    if (!buffering())
    {
        runWaiting(client, *slot, apply, 0); // (turned off: what it kept, at once)
        return;
    }
    const za::U32 keep    = bufferDepth(*slot);
    slot->counts.depth    = static_cast<int>(keep);
    slot->counts.depthMax = za::max(slot->counts.depthMax, slot->counts.depth);
    // (B20) a gap before the oldest kept (a move reordered on the way) waits while the moves kept are within the depth
    bool gap = false;
    if (!runOldest(client, *slot, apply, slot->read - slot->last > keep, &gap))
    {
        slot->counts.ticksNone++;
        slot->counts.ticksGap += gap ? 1 : 0;
        slot->counts.waitSum += slot->read > slot->last ? slot->read - slot->last : 0;
        return;
    }
    const int before = slot->counts.run;
    runWaiting(client, *slot, apply, keep);
    if (slot->counts.run != before)
    {
        slot->counts.ticksMore++;
    }
    else
    {
        slot->counts.ticksOne++;
    }
    slot->counts.waitSum += slot->read > slot->last ? slot->read - slot->last : 0;
}

void serverReset(int slotNum)
{
    if (ServerSlot* slot = netmoveSlotOf(slotNum, false))
    {
        slot->last = 0;
        slot->low  = 0;
        slot->read = 0;
        ZA_MEMSET(slot->seqs, 0, sizeof(slot->seqs));
        slot->counts = {};
        slot->tick   = 0;
        ZA_MEMSET(slot->lateAny, 0, sizeof(slot->lateAny));
        slot->curAny     = false;
        slot->sends      = false;
        slot->pressCount = 0;
        slot->pressRead  = 0;
    }
    if (ServerSlot* slot = netmoveSlotOf(slotNum, true))
    {
        // (his silence counted from his connection's or map's start: the moves after his load name its messages)
        slot->heardAt = sv.active ? sv.qcvm.time : -1.0;
        slot->quiet   = 0.0;
    }
}

Came serverCame()
{
    return applying;
}

ServerCounts serverCounts(int slotNum)
{
    const ServerSlot* slot = netmoveSlotOf(slotNum, false);
    return slot ? slot->counts : ServerCounts{};
}


} // namespace qvr::netmove
