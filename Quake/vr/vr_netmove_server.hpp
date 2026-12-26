#pragma once
#if defined(QVR_CLIENT_TU) || defined(QVR_SHARED_TU)
    #error "Server-only movement API"
#endif
#include "server.h"
#include "vr_netmove.hpp"
namespace qvr
{
struct MoveImpulses;
}
namespace qvr::netmove
{
// Server: QVR_CLC_MOVES's body from client slot `slot`; `apply` runs each move it has not run yet, in order. False: a
// malformed message (the client dropped).
// Its presses: `m.impulse` and `m`'s buttons, those of the moves lost before it too; a lost move's impulse goes to
// `press` first, before the move that came.
struct ApplyFn
{
    void (*move)(client_t* client, const WireMove& m, bool newest);
    void (*press)(client_t* client, const Press& p);
};
// (B20) stale: a datagram overtaken on the way (net_stalemessage): its snapshot acknowledgement ignored (older), its
// moves only kept for the buffer (one it no longer waits for: nothing).
[[nodiscard]] bool serverRead(client_t* client, const ApplyFn& apply, bool stale = false);
// (B20) Its overtaken datagrams are read (net_dgrm.c): it sends QVR_CLC_MOVES and the move buffer is on.
[[nodiscard]] bool serverTakesStale(int slot);
// The acknowledgement into the client's datagram (QVR_SVC_MOVEACK: the newest move read, kept by the buffer or run),
// once it sent QVR_CLC_MOVES.
void               serverWriteAck(sizebuf_t* msg, int slot, const MoveImpulses& impulses);
void               serverReset(int slot);
[[nodiscard]] bool serverSends(int slot); // it sent QVR_CLC_MOVES since its connection or map began (its snapshots too)
[[nodiscard]] za::U32 serverLast(int slot); // the newest move run (0: none)
// The harness's lockstep (vr_mp_lockstep: MP_PLAN B14b): serverRead keeps the moves without running them; each world
// step runs the next one by number (the first: the oldest read since the slot's reset). serverHasNext: it was read.
[[nodiscard]] bool serverHasNext(int slot);
bool               serverRunNext(client_t* client, const ApplyFn& apply);
// (B19) The move buffer (vr_net_movebuffer; not under the lockstep): serverRead keeps the moves (acknowledging them)
// and each server tick runs the oldest kept, in order, then more while over vr_net_movebuffer wait: his moves meet the
// movers a tick apart as his replay of them did, however his packets bunch on the way. Off: what it kept runs at once.
void serverRunBuffered(client_t* client, const ApplyFn& apply);
// (mpflakes) The move `apply` is running: when the server first read it (sv.qcvm.time; a move the buffer kept runs
// ticks later) and the quiet allowance it came with: the silence before its client's packets resumed after a gap (his
// frame hitch: the moves made after it name his newest message from before it), spent as the server's time goes on.
struct Came
{
    double at{0.0};
    double quiet{0.0};
};
[[nodiscard]] Came serverCame();
// vr_mp_status: moves run, lost (never came, repeats included), recovered (run from a repeat), undecodable (the base
// gone), bytes read.
// (B19) The move buffer's ticks: those that ran one move, more than one (a backlog over vr_net_movebuffer), none (none
// kept: a late move, or his moves slower than the ticks), and the moves left waiting after them, summed.
struct ServerCounts
{
    int       run{0}, lost{0}, recovered{0}, undecodable{0};
    int       presses{0}, pressesLate{0}; // run; those whose move never came
    long long bytes{0};
    int       ticksOne{0}, ticksMore{0}, ticksNone{0};
    long long waitSum{0};
    // (B20) the ticks of ticksNone that waited for a gap (a reordered move), the buffer's depth now and at most, the
    // moves' lateness spread at most (vr_net_movebuffer_max)
    int ticksGap{0}, depth{0}, depthMax{0}, spreadMax{0};
};
[[nodiscard]] ServerCounts serverCounts(int slot);

} // namespace qvr::netmove
