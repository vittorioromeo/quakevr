// Client send history, acknowledgement and round-trip measurement.
#include "vr_netmove_client.hpp"
#include "vr_move_history.hpp"
#include "vr_move_fields.hpp"
#include "q_types.h"
#include "vr_seat_dispatch.hpp"
#include "vr_svstatus.hpp"
#include "Zancle/Vocabulary/UniquePtr.hpp"
#include "vr_netsnap_client.hpp"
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
#include "console.h"
#include "client.h"
#include "host.h"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "vr_move.hpp"
#include "vr_api_core.h"
#include "vr_api_proto.h"
#include "cvars/vr_cvars_mp.hpp"
#include "cvars/vr_cvars_net.hpp"
#include "vr_protocol.hpp"
#include "vr_testkit.hpp"
#include "vr_melee_shared.h"
#include "vr_mem.hpp"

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
// The client's moves sent (by sequence number, `ring` back) and the newest the server acknowledged.
struct ClientState
{
    za::U32             nextSeq{1}; // (kept over maps and connections: the server's slot is reset on a new connection)
    za::U32             acked{0};
    za::U32             first{0};     // the first move sent since clientClear (0: none yet)
    MoveHistory<double> history;      // send times for round-trip measurement
    double              rtt{0.0};     // ... smoothed (0: none measured on this connection yet)
    double              rttLast{0.0}; // ... the newest
    int                 peakBytes{0}; // (mpoverflow) the largest QVR_CLC_MOVES written (vr_net_stats)
    // The presses the server isn't known to have, the oldest first, kept over a level change (clientConnected forgets
    // them), and the buttons down in the last move.
    Press   presses[pressesMost];
    int     pressCount{0};
    PressId pressLast{};
    za::U8  buttonsDown{0};
};
// (mpoverflow) writeMoves' scratch: a packet's moves rendered before they go on CL_SendMove's buffer. A whole move is
// at most a mask byte a group, their top bits and 5 bytes a value (varints); with the header, under moveScratchBytes.
constexpr int moveBudget = DATAGRAM_MTU - 128; // the moves' share of a packet, its repeats cut to fit (the voice's after it)
constexpr int moveWholeBytes  = maxValues * 5 + (maxValues + 7) / 8 + (maxValues + 63) / 64 + 2; // a whole move at most
constexpr int pressBudget     = 256; // ... and its presses (the later ones in the next packets)
constexpr int moveHeaderBytes = 32 + pressBudget;
constexpr int moveScratchBytes = 16384; // (the newest and its repeats, each whole at most)
static_assert(moveScratchBytes >= moveHeaderBytes + (repeats + 1) * moveWholeBytes, "writeMoves' scratch holds them");
static_assert(moveHeaderBytes + moveWholeBytes <= QVR_MOVE_BUFFER, "CL_SendMove's buffer holds a whole move");
struct MoveScratch
{
    za::U8    data[moveScratchBytes];
    sizebuf_t buf;
};
struct SeatNetMove // the seat's (seat::Part::NetMove; splitscreen phase 5)
{
    ClientState clientState;
    MoveScratch scratch{};
};
// Network callbacks enter in the connection's seat, including client-state reset.
[[nodiscard]] SeatCtx connectionContext()
{
    return seat::currentCtx(glm::vec3{0.f});
}
SeatNetMove& seatNetMove(const SeatCtx& ctx)
{
    return qvr::seat::part<SeatNetMove>(ctx.mutableSeat(), qvr::seat::Part::NetMove);
}
SeatNetMove& seatNetMove()
{
    return seatNetMove(connectionContext());
}

} // namespace
bool clientUses()
{
    // (not this game's own server: a client connected while it hosts is the loopback's. Until B11b this asked whether
    // the socket's address was "LOCAL", the loopback's server side -- its client side is "localhost" -- so single
    // player and a listen host's own client sent QVR_CLC_MOVES and predicted themselves too)
    const auto ctx = connectionContext();
    return ctx.connected() && (ctx.client().protocolflags & PRFL_QUAKEVR) && !svstatus::local().active;
}

void clientConnected()
{
    ClientState& c = seatNetMove().clientState;
    c.pressCount   = 0;
    c.pressLast    = {};
    c.buttonsDown  = 0;
}

bool clientPressRoom()
{
    return !clientUses() || seatNetMove().clientState.pressCount < pressesMost;
}

namespace
{
// Move `seq`'s presses noted.
void notePresses(ClientState& c, const WireMove& m, za::U32 seq)
{
    const za::U8 down = static_cast<za::U8>((m.buttons & (Press::attack | Press::jump)) |
                                            (m.vr.buttons & protocol::QVR_BUTTON_OFFHANDATTACK ? Press::offAttack : 0));
    const za::U8 went = static_cast<za::U8>(down & ~c.buttonsDown);
    c.buttonsDown     = down;
    if ((!m.impulse && !went) || c.pressCount == pressesMost)
    {
        return; // (full: a tap alone, his impulses wait: clientPressRoom)
    }
    Press p{.id = {++c.pressLast.value}, .seq = {seq}, .impulse = static_cast<za::U8>(m.impulse), .buttons = went};
    if (m.impulse && m.vr.kick.tracked())
    {
        p.kick = m.vr.kick;
        p.yaw  = m.vr.headAngles.y;
    }
    c.presses[c.pressCount++] = p;
}

// The presses for the packet of move `seq`, up to `pressBudget` bytes of them.
void writePresses(ClientState& c, sizebuf_t* out, za::U32 seq)
{
    if (c.pressCount == 0)
    {
        return;
    }
    const int start = out->cursize;
    MSG_WriteByte(out, 0);
    writeVarint(out, c.presses[0].id.value);
    int n = 0;
    while (n < c.pressCount && out->cursize - start < pressBudget - 48) // (48: one at most)
    {
        writePress(out, c.presses[n], seq);
        n++;
    }
    out->data[start] = static_cast<byte>(n);
}

// Reliable presses have their own cumulative ACK. A move can age out of the delta ring
// before its ACK arrives, or its packet can fit only part of the pending presses.
void pressesAcked(ClientState& c, PressId accepted)
{
    if (!c.pressCount || accepted.value < c.presses[0].id.value || accepted.value > c.pressLast.value)
    {
        return;
    }
    int done = 0;
    while (done < c.pressCount && c.presses[done].id.value <= accepted.value)
    {
        done++;
    }
    for (int k = done; k < c.pressCount; k++)
    {
        c.presses[k - done] = c.presses[k];
    }
    c.pressCount -= done;
}
} // namespace

void writeMoves(sizebuf_t* buf, const WireMove& m, bool record)
{
    if (!record)
    {
        return; // (dumped after a signon, or a demo's: never sent, so never a base)
    }
    auto&         owner       = seatNetMove();
    ClientState&  c           = owner.clientState;
    MoveScratch&  moveScratch = owner.scratch;
    const za::U32 seq         = c.nextSeq++;
    c.first                   = c.first != 0 ? c.first : seq;
    c.history.record({seq}, m, Sys_DoubleTime());
    notePresses(c, m, seq);
    const za::U32 base       = c.acked;
    const auto*   baseSample = base < seq && seq - base < ring ? c.history.find({base}) : nullptr;
    za::U32       first      = seq > static_cast<za::U32>(repeats) ? seq - repeats : 1;
    if (baseSample && first <= base)
    {
        first = base + 1;
    }
    while (first < seq && !c.history.find({first}))
    {
        first++;
    }
    // (mpoverflow) Written into scratch first: with no base the server has (none acknowledged for `ring` moves, 0.9 s: a
    // Wi-Fi stall) the first is written whole, and a VR player's whole move with his repeats outgrew CL_SendMove's
    // 1024 B: "SZ_GetSpace: overflow", his game gone (a Quest's). Now the oldest repeats go first until it fits
    // moveBudget; the newest is always sent (QVR_MOVE_BUFFER holds a whole one).
    const int          budget    = za::min(buf->maxsize, moveBudget) - buf->cursize;
    const Quant* const baseQuant = baseSample ? &baseSample->move : &zeroQuant;
    sizebuf_t&         out       = moveScratch.buf;
    for (;; first++)
    {
        out         = sizebuf_t{};
        out.data    = moveScratch.data;
        out.maxsize = sizeof(moveScratch.data);
        MSG_WriteByte(&out, QVR_CLC_MOVES);
        writeVarint(&out, netsnap::clientAck().value); // (the newest snapshot read: the base of the server's next, B7b)
        writeVarint(&out, baseSample ? base : 0);
        MSG_WriteByte(&out, static_cast<int>(seq - first + 1) | (c.pressCount ? pressFlag : 0));
        writeVarint(&out, first);
        writePresses(c, &out, seq);
        const Quant* prev = baseQuant;
        for (za::U32 s = first; s <= seq; s++)
        {
            const Quant& q = c.history.find({s})->move;
            writeDelta(&out, *prev, q);
            prev = &q;
        }
        if (out.cursize <= budget || first >= seq)
        {
            break;
        }
    }
    c.peakBytes = za::max(c.peakBytes, out.cursize);
    if (buf->cursize + out.cursize <= buf->maxsize)
    {
        SZ_Write(buf, out.data, out.cursize);
    }
}

int clientPeakBytes()
{
    return seatNetMove().clientState.peakBytes;
}

void parseAck()
{
    MoveSeq move;
    PressId accepted;
    if (!readAck(move, accepted))
    {
        msg_badread = true;
        return;
    }
    ClientState& c   = seatNetMove().clientState;
    const auto   seq = move.value;
    if (seq >= c.nextSeq || !seq)
        return;
    pressesAcked(c, accepted);
    if (seq > c.acked)
    {
        c.acked = seq;
        if (const auto* sample = c.history.find(move))
        {
            // (B13) the move's round trip: the way there, the server's frame that ran it, the datagram back
            c.rttLast = za::max(0.0, Sys_DoubleTime() - sample->time);
            c.rtt     = c.rtt > 0.0 ? 0.875 * c.rtt + 0.125 * c.rttLast : c.rttLast;
        }
    }
}

static void clientClear(const SeatCtx& ctx)
{
    ClientState& c = seatNetMove(ctx).clientState;
    c.acked        = 0;
    c.first        = 0;
    c.rtt = c.rttLast = 0.0;
    c.history.clear();
}

namespace
{
// Forgotten when the client's state is cleared (vr_mem.hpp's resets): no acknowledged move: the next sent whole, B7.
// seat-shared: the reset hook (it clears the current seat's)
mem::Reset netmoveClientStateReset{"netmove", mem::ResetEvent::ClientState, mem::ResetPhase::State, &clientClear};
} // namespace

double clientRoundTrip(double* newest)
{
    if (newest)
    {
        *newest = seatNetMove().clientState.rttLast;
    }
    return seatNetMove().clientState.rtt;
}

za::U32 clientNewest()
{
    return seatNetMove().clientState.nextSeq - 1;
}

za::U32 clientSent()
{
    const ClientState& c = seatNetMove().clientState;
    return c.first != 0 ? c.nextSeq - c.first : 0;
}

za::U32 clientPending()
{
    const ClientState& c = seatNetMove().clientState;
    if (c.first == 0)
    {
        return 0;
    }
    const za::U32 done = c.acked >= c.first ? c.acked : c.first - 1;
    return c.nextSeq - 1 - done;
}

bool clientMoveAt(za::U32 seq, WireMove& m)
{
    const ClientState& c      = seatNetMove().clientState;
    const auto*        sample = c.history.find({seq});
    if (!sample || seq >= c.nextSeq)
    {
        return false;
    }
    dequantize(sample->move, m); // (the integers sent: the server's values exactly)
    return true;
}

namespace
{

// vr_netmove_selftest's scratch (big: off the stack).
struct SelftestScratch
{
    WireMove    m, back;
    Quant       q, q2, base, read;
    byte        data[4096]{};
    ClientState savedClient; // (mpoverflow: writeMoves' check runs on a fresh client state, this one's put back)
};


void fillMove(WireMove& m, int seed)
{
    m             = WireMove{};
    const float s = static_cast<float>(seed);
    VrMove&     r = m.vr;
    r.origin      = glm::vec3{512.f + s * 3.1f, -1024.5f + s, 64.f};
    m.time        = 1234.567f + s * 0.0139f;
    m.frameTime   = 0.01389f + s * 0.0001f;
    m.viewBack    = 0.04f + s * 0.001f;
    m.viewAngles  = glm::vec3{-10.f + s, 271.3f, 0.5f};
    m.forward     = 200;
    m.impulse     = seed & 1;
    for (int h = 0; h < 2; h++)
    {
        r.hands[h].pos        = r.origin + glm::vec3{10.f + s * 0.37f, -5.f - static_cast<float>(h), 40.f};
        r.hands[h].rot        = glm::vec3{12.345f, -170.f + s, 33.3f};
        r.hands[h].vel        = glm::vec3{0.123f * s, -1.5f, 2.25f};
        r.drawn[h].flags      = VrDrawnHand::handBit;
        r.drawn[h].handOrigin = r.hands[h].pos;
        r.drawn[h].curl[1][2] = 0.4f + 0.01f * s;
    }
    r.poseClock = 1000.f + s * 0.0139f;
}

} // namespace

void selftest_f()
{
    auto             test = za::makeUnique<SelftestScratch>();
    SelftestScratch& t    = *test;
    testkit::Tally   tally;
    const auto       check = [&](bool ok, const char* what)
    {
        tally.check(ok);
        Con_Printf("netmove selftest: %s %s\n", ok ? "PASS" : "FAIL", what);
    };
    check(numValues() > 300 && numValues() <= maxValues, va("%d values a move (at most %d)", numValues(), maxValues));
    // Quantized, read back, quantized again: the same integers (client and server bases agree).
    // A repeat keeps the first arrival time. A much older repeat cannot evict a newer delta base.
    {
        auto& history = t.savedClient.history;
        using Result  = MoveHistory<double>::Admission;
        t.q.v[0]      = 17;
        check(!history.find({0}) && history.receive({1}, {0}, t.q, 1.) == Result::New &&
                  history.receive({1}, {0}, t.q, 2.) == Result::Repeat && history.find({1}) && history.find({1})->time == 1.,
              "a repeat keeps the original arrival");
        t.q.v[0] = 42;
        check(history.receive({ring + 1}, {ring}, t.q, 3.) == Result::New &&
                  history.receive({1}, {ring}, t.base, 4.) == Result::Stale && !history.find({1}) &&
                  history.find({ring + 1}) && history.find({ring + 1})->move.v[0] == 42,
              "a late alias cannot evict a pending move");
        history.clear();
        check(!history.find({ring + 1}) && history.receive({1}, {0}, t.q, 5.) == Result::New,
              "reset forgets the previous ring");
        history.clear();
        // Fill the ring out of order in both directions. Each later alias
        // arrives before an old repeat, and every delta base must stay exact.
        bool exact = true;
        for (za::U32 n = 1; n <= ring; ++n)
        {
            const za::U32 seq = n % 2 ? (n + 1) / 2 : ring + 1 - n / 2;
            exact &= history.receive({seq}, {0}, t.q, seq) == Result::New;
        }
        for (za::U32 n = ring; n; --n)
        {
            const auto* old = history.find({n});
            exact &= old && old->time == n;
            exact &= history.receive({n + ring}, {ring}, t.base, n + ring) == Result::New;
            exact &= history.receive({n}, {ring}, t.q, 0.) == Result::Stale;
            const auto* retained = history.find({n + ring});
            exact &= retained && retained->time == n + ring && !history.find({n});
        }
        check(exact, "two generations of interleaved moves and late repeats");
        history.clear();
    }
    // ACK a delayed, budget-limited prefix after more moves than the delta history holds.
    {
        ClientState& state = t.savedClient;
        WireMove     tap{};
        tap.impulse = 19;
        for (int i = 0; i < pressesMost; ++i)
            notePresses(state, tap, ++state.nextSeq);
        state.nextSeq += ring + 1;
        pressesAcked(state, {7});
        pressesAcked(state, {6});
        check(state.pressCount == pressesMost - 7 && state.presses[0].id.value == 8,
              "delayed press ACK retires only its prefix");
        pressesAcked(state, state.pressLast);
        check(!state.pressCount, "press queue drains past the move history");
    }
    fillMove(t.m, 7);
    quantize(t.m, t.q);
    dequantize(t.q, t.back);
    quantize(t.back, t.q2);
    check(ZA_MEMCMP(t.q.v, t.q2.v, sizeof(t.q.v)) == 0, "a move quantized, read back and quantized again: the same");
    const float posErr = glm::distance(t.back.vr.hands[1].pos, t.m.vr.hands[1].pos);
    const float angErr = glm::distance(t.back.vr.hands[1].rot, t.m.vr.hands[1].rot);
    check(posErr <= 0.014f && angErr <= 0.006f && t.back.vr.magBox[1][0] == glm::vec3{0.f},
          va("its hand within %.4f units and %.4f degrees, a zero box still zero", posErr, angErr));
    // Deltas written and read: the same integers; an idle move's few.
    const sizebuf_t savedMsg   = net_message;
    const int       savedCount = msg_readcount;
    const qboolean  savedBad   = msg_badread;
    // The box's offset must be interpreted identically on both ends even if its final axis
    // disappears at wire precision. Test both a real box and an absent one at a large origin.
    VrMove& move           = t.m.vr;
    move.hands[0].throwPos = move.origin + glm::vec3{3.f, -8.f, 18.f};
    move.magBox[0][0]      = move.origin + glm::vec3{7.f, 1.f, 3.f};
    move.magBox[0][3]      = glm::vec3{0.f, 0.f, 2.f};
    move.ammoPouch[0]      = move.magBox[0][0];
    move.ammoPouch[3]      = glm::vec3{0.f, 0.f, 0.001f};
    move.body.valid        = true;
    move.body.yaw          = 90.f;
    VrDrawnHolsters& h     = move.holsters;
    h.valid                = true;
    h.weapons              = 1;
    h.model[0]             = 3;
    h.angles[0]            = glm::vec3{15.f, 96.f, -31.f};
    const glm::vec3 shift{2.25f, -3.5f, 0.25f};
    const glm::vec3 pivot = move.origin + glm::vec3{6.f, -2.f, -4.f};
    h.origin[0]           = pivot - shift;
    for (glm::vec3& point : h.at)
    {
        point = h.origin[0];
    }
    h.translate(shift);
    check(h.at[0] == pivot && h.at[1] == pivot && h.origin[0] == pivot && h.origin[1] == glm::vec3{0.f},
          "movement rebases both occupied and empty grab points and only the drawn guns");
    quantize(t.m, t.q);
    dequantize(t.q, t.back);
    quantize(t.back, t.q2);
    check(ZA_MEMCMP(t.q.v, t.q2.v, sizeof(t.q.v)) == 0 &&
              glm::distance(move.hands[0].throwPos, t.back.vr.hands[0].throwPos) < 0.02f &&
              glm::distance(move.magBox[0][0], t.back.vr.magBox[0][0]) < 0.02f &&
              glm::distance(move.ammoPouch[0], t.back.vr.ammoPouch[0]) < 0.02f && t.back.vr.magBox[1][0] == glm::vec3{0.f} &&
              glm::distance(h.at[0], t.back.vr.holsters.at[0]) < 0.12f && t.back.vr.holsters.model[0] == h.model[0],
          "relative throw, box, sub-quantum axis and a holster's point and gun survive a move round trip");
    // A quarter turn in place must leave the entire avatar holster payload unchanged.
    sizebuf_t avatar{};
    avatar.data    = t.data;
    avatar.maxsize = sizeof(t.data);
    writeDrawnHolsters(&avatar, h, move.origin, false, 90.f);
    const int first = avatar.cursize;
    h.origin[0]     = move.origin + glm::vec3{2.f, 6.f, -4.f};
    h.angles[0].y += 90.f;
    writeDrawnHolsters(&avatar, h, move.origin, false, 180.f);
    check(avatar.cursize == 2 * first && ZA_MEMCMP(avatar.data, avatar.data + first, first) == 0,
          "turning with the body leaves the avatar holster bytes unchanged");
    VrDrawnGear& gear = move.gear;
    gear.shown        = 1 << VrDrawnGear::gadget;
    const glm::vec3 offset{2.f, 1.f, -3.f};
    move.drawn[0].handAngles         = glm::vec3{52.f, 28.f, -42.f};
    gear.origin[VrDrawnGear::gadget] = move.drawn[0].handOrigin + offset;
    writeDrawnGear(&avatar, gear, move.origin, 180.f, move.drawn.data());
    net_message = avatar;
    MSG_BeginReading();
    const auto h1       = readDrawnHolsters(move.origin, false, 90.f);
    const auto h2       = readDrawnHolsters(move.origin, false, -180.f);
    const auto gearBack = readDrawnGear(move.origin, -180.f, move.drawn.data());
    check(!msg_badread && msg_readcount == avatar.cursize && glm::distance(h1.origin[0], h.at[0]) < 0.01f &&
              glm::distance(h2.origin[0], h.origin[0]) < 0.01f && za::fabs(h2.angles[0].y + 174.f) < 0.01f &&
              glm::distance(gearBack.origin[VrDrawnGear::gadget], gear.origin[VrDrawnGear::gadget]) < 0.11f,
          "avatar holsters across yaw wrap and tilted wrist gear decode in the transmitted frame");
    // A flat reach while both pieces are out. Server-owned pouch counts
    // accompany an avatar but never enter the client delta. Each hand, and
    // then a release, must make it through a nonzero delta base.
    movefields::populate(move);
    move.lamp.lighterAt      = move.origin + glm::vec3{3.f, -1.f, 2.f};
    move.lamp.origin         = move.origin + glm::vec3{5.f, 1.f, 0.f};
    move.lamp.lid            = VrDrawnLamp::burning | 8;
    move.lamp.size16         = 20;
    move.gear.pouchCount     = 12;
    move.body.action.speed   = 0.5f;
    move.drawn[0].weaponSkin = 9;
    move.holsters.model[1]   = 18;
    move.gear.model[0]       = 13;
    move.kick.flags          = VrKick::active | VrKick::jump | VrKick::posed;
    move.kick.hip            = {1.25f, -2.5f, -3.25f};
    move.kick.foot           = {37.5f, 4.f, 2.25f};
    move.pressButton         = 319;
    move.pressHand           = 1;
    sizebuf_t raw{};
    raw.data    = t.data;
    raw.maxsize = sizeof(t.data);
    writeVrMove(&raw, move);
    net_message = raw;
    MSG_BeginReading();
    const auto decoded = readVrMove();
    const auto matches = [&move](const VrMove& back)
    {
        return back.kick.flags == move.kick.flags && back.kick.hip == move.kick.hip &&
               back.kick.foot == move.kick.foot && back.pressButton == move.pressButton &&
               back.pressHand == move.pressHand && back.lamp.flags == move.lamp.flags && back.lamp.lid == move.lamp.lid &&
               back.lamp.size16 == move.lamp.size16 && glm::distance(back.lamp.origin, move.lamp.origin) < 0.12f &&
               glm::distance(back.lamp.lighterAt, move.lamp.lighterAt) < 0.12f && back.gear.model[0] == 13 &&
               back.drawn[0].weaponSkin == 9 && back.holsters.model[1] == 18 &&
               back.body.action.kind == bodyaction::Kick && za::fabs(back.body.action.speed - 0.5f) < 0.005f;
    };
    check(decoded && !msg_badread && msg_readcount == raw.cursize && matches(*decoded) && (*decoded).gear.pouchCount == 12,
          "raw move carries kick, reach, hand, pose, holsters, gear, flashlight and lighter together");
    bool reached = true;
    t.base       = {};
    for (const int hand : {1, 0, -1})
    {
        if (hand < 0)
            move.kick = {};
        move.pressButton = hand < 0 ? 0 : 319;
        move.pressHand   = hand;
        quantize(t.m, t.q);
        raw.cursize = 0;
        writeDelta(&raw, t.base, t.q);
        net_message = raw;
        MSG_BeginReading();
        const bool ok = readDelta(t.base, t.read);
        t.back        = {};
        dequantize(t.read, t.back);
        reached = reached && ok && !msg_badread && msg_readcount == raw.cursize && matches(t.back.vr) &&
                  !t.back.vr.gear.pouchCount;
        t.base  = t.q;
    }
    check(reached, "remote move sends kick, press, hand switch and release; both lights, no server-owned round count");
    bool feet = true;
    for (const bool strike : {false, true, false})
    {
        move.kick             = strike ? VrKick{0x8d, {0.f, 4.f, 3.f}, {18.f, -4.f, 4.f}} : VrKick{};
        move.legs             = VrLegs{};
        move.legs.shown       = strike ? 0 : 63;
        move.legs.part[1][2]  = {{4.f, -5.f, -22.5f}, {0.8f, 0.f, 0.6f, 0.f}, 1.05f};
        move.legs.shape[2][3] = {7.25f, -1.5f, -2.75f};
        move.legs.revision    = strike ? 0 : 39999;
        quantize(t.m, t.q);
        raw.cursize = 0;
        writeDelta(&raw, t.base, t.q);
        net_message = raw;
        MSG_BeginReading();
        const bool ok = readDelta(t.base, t.read);
        t.back        = {};
        dequantize(t.read, t.back);
        feet   = feet && ok && !msg_badread && t.back.vr.kick.tracked() == strike &&
                 t.back.vr.kick.flags == move.kick.flags && t.back.vr.kick.foot == move.kick.foot &&
                 t.back.vr.kick.hip == move.kick.hip && t.back.vr.legs.shown == move.legs.shown &&
                 t.back.vr.legs.part[1][2].at == move.legs.part[1][2].at &&
                 za::fabs(glm::dot(t.back.vr.legs.part[1][2].rot, move.legs.part[1][2].rot)) > 0.9999f &&
                 za::fabs(t.back.vr.legs.part[1][2].length - 1.05f) < 0.001f &&
                 t.back.vr.legs.revision == move.legs.revision && t.back.vr.legs.shape[2][3] == glm::vec3{0.f};
        t.base = t.q;
    }
    check(feet, "drawn legs, tracked sweep, then drawn legs round trip through remote deltas");
    {
        raw.cursize = 0;
        writeAck(&raw, {300}, {17});
        constexpr byte wire[] = {39, 45, 0xac, 2, 17};
        check(raw.cursize == sizeof(wire) && ZA_MEMCMP(raw.data, wire, sizeof(wire)) == 0, "move and press ACK wire order");
        net_message = raw;
        MSG_BeginReading();
        MoveSeq seq;
        PressId press;
        check(MSG_ReadByte() == 39 && MSG_ReadByte() == 45 && readAck(seq, press) && seq.value == 300 && press.value == 17,
              "independent ACK counters");
    }
    // A press alone: an impulse, a tap, and a strike with its sweep and heading.
    raw.cursize = 0;
    Press sent[3]{{.seq = {991}, .impulse = 10},
                  {.seq = {995}, .buttons = Press::attack | Press::jump},
                  {.seq = {1000}, .impulse = 113}};
    sent[2].kick.flags = 0x8d;
    sent[2].kick.hip   = {0.f, 4.f, -3.f};
    sent[2].kick.foot  = {18.f, -4.f, 4.f};
    sent[2].yaw        = -170.f;
    for (const Press& p : sent)
    {
        writePress(&raw, p, 1000);
    }
    // A round trip alone would also pass if the reader and writer both changed.
    constexpr byte pressWire[] = {1, 9, 10, 2, 5, 3, 5, 0, 113, 0x8d, 0, 64, 47, 0xa0, 2, 63, 64, 0x9b, 30};
    check(raw.cursize == sizeof(pressWire) && ZA_MEMCMP(raw.data, pressWire, sizeof(pressWire)) == 0,
          "impulse, tap and tracked strike keep their wire bytes");
    net_message = raw;
    MSG_BeginReading();
    bool pressed = true;
    for (const Press& p : sent)
    {
        Press got;
        pressed = pressed && readPress(got, 1000) && got.seq == p.seq && got.impulse == p.impulse &&
                  got.buttons == p.buttons && got.kick.flags == p.kick.flags && got.kick.hip == p.kick.hip &&
                  got.kick.foot == p.kick.foot && za::fabs(got.yaw - p.yaw) < 0.1f;
    }
    check(pressed && msg_readcount == raw.cursize,
          va("an impulse, a tap and a strike in %d bytes read back the same", raw.cursize));
    bool same      = true;
    int  idleBytes = 0, fullBytes = 0;
    for (int k = 0; k < 3; k++)
    {
        fillMove(t.m, 0);
        quantize(t.m, t.base);
        fillMove(t.m, k == 0 ? 0 : k == 1 ? 1 : 40);
        if (k == 0)
        {
            t.m.time += 0.0139f;
            t.m.vr.poseClock += 0.0139f;
        }
        quantize(t.m, t.q);
        sizebuf_t buf{};
        buf.data    = t.data;
        buf.maxsize = sizeof(t.data);
        writeDelta(&buf, k == 2 ? zeroQuant : t.base, t.q);
        (k == 0 ? idleBytes : fullBytes) = buf.cursize;
        net_message                      = buf;
        MSG_BeginReading();
        same = same && readDelta(k == 2 ? zeroQuant : t.base, t.read) && msg_readcount == buf.cursize &&
               ZA_MEMCMP(t.read.v, t.q.v, sizeof(t.q.v)) == 0;
    }
    sizebuf_t sparse{};
    sparse.data    = t.data;
    sparse.maxsize = sizeof(t.data);
    writeDelta(&sparse, t.q, t.q);
    check(sparse.cursize == 2, "unchanged move has only the sparse presence word");
    net_message         = sparse;
    net_message.cursize = 1;
    MSG_BeginReading();
    check(!readDelta(t.q, t.read), "a truncated sparse mask is rejected");
    net_message   = savedMsg;
    msg_readcount = savedCount;
    msg_badread   = savedBad;
    check(same, "deltas (none, small, from zeros) read back the same");
    check(idleBytes <= 10,
          va("an idle move (its time and pose clock only) in %d bytes; one from zeros %d", idleBytes, fullBytes));
    // (mpoverflow) writeMoves with no base acknowledged (after a stall): its older repeats cut to fit the room, the newest
    // always sent; with room, all three. (Its count: after the command byte and two one-byte varints, nothing read.)
    t.savedClient             = seatNetMove().clientState;
    seatNetMove().clientState = ClientState{};
    int sizes[4]{}, counts[4]{};
    for (int k = 0; k < 4; k++)
    {
        fillMove(t.m, 40 + k * 17);
        sizebuf_t buf{};
        buf.data    = t.data;
        buf.maxsize = k == 2 ? fullBytes + 48 : static_cast<int>(sizeof(t.data));
        writeMoves(&buf, t.m, true);
        sizes[k]  = buf.cursize;
        counts[k] = buf.cursize > 3 ? buf.data[3] & ~pressFlag : 0;
    }
    // An earlier command may already occupy part of the packet. Its bytes count
    // toward the same limit as the repeats so the voice tail stays available.
    sizebuf_t prefixed{};
    prefixed.data    = t.data;
    prefixed.maxsize = sizeof(t.data);
    const int prefix = za::max(0, moveBudget - fullBytes - 48);
    prefixed.cursize = prefix;
    fillMove(t.m, 108);
    writeMoves(&prefixed, t.m, true);
    check(prefixed.cursize > prefix + 3 && (prefixed.data[prefix + 3] & ~pressFlag) == 1 && prefixed.cursize <= moveBudget,
          va("with %d bytes already written, the newest move fits and leaves %d bytes free",
             prefix,
             DATAGRAM_MTU - prefixed.cursize));
    seatNetMove().clientState = t.savedClient;
    check(counts[2] >= 1 && counts[2] < 3 && sizes[2] <= fullBytes + 48 && counts[3] == 3,
          va("no base: moves %d, %d, %d, %d in %d, %d, %d, %d bytes (the third's room %d: its repeats cut)",
             counts[0],
             counts[1],
             counts[2],
             counts[3],
             sizes[0],
             sizes[1],
             sizes[2],
             sizes[3],
             fullBytes + 48));
    tally.verdict("netmove selftest");
}

void init()
{
    Cmd_AddCommand("vr_netmove_selftest", selftest_f);
}

} // namespace qvr::netmove
