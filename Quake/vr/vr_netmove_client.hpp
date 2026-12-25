#pragma once
#if defined(QVR_SERVER_TU) || defined(QVR_SHARED_TU)
    #error "Client-only netmove API"
#endif
#include "vr_netmove.hpp"
namespace qvr::netmove
{
// Client: whether this connection sends QVR_CLC_MOVES (a remote Quake VR server); then CL_SendMove calls writeMoves
// instead of writing clc_move. `record`: this move is sent (not one of the two dumped after a signon, not a demo's).
[[nodiscard]] bool clientUses();
void               writeMoves(sizebuf_t* buf, const WireMove& m, bool record);
// QVR_SVC_MOVEACK's body.
void parseAck();
// A new connection (not a level change): his presses are numbered from 1 again, those of the last one forgotten.
void clientConnected();
// Whether an impulse may go with the next move (false: `pressesMost` not acknowledged yet, it waits its turn).
[[nodiscard]] bool clientPressRoom();
// (B13) The moves' acknowledgements' round trip in seconds, smoothed (0: none yet on this connection); `newest`: the last.
[[nodiscard]] double clientRoundTrip(double* newest = nullptr);
// The newest move sent (0: none yet) and a sent move by number, as the server reads it (false: gone from the ring).
[[nodiscard]] za::U32 clientNewest();
[[nodiscard]] bool    clientMoveAt(za::U32 seq, WireMove& m);
// The moves sent on this connection the server has not acknowledged (the harness's lockstep: vr_mp_lockstep_ahead).
[[nodiscard]] za::U32 clientPending();
[[nodiscard]] za::U32 clientSent();      // the moves sent since clientClear
[[nodiscard]] int     clientPeakBytes(); // (mpoverflow) the largest QVR_CLC_MOVES written (vr_net_stats)

// vr_netmove_selftest (the codec: values, round trips, deltas read back, an idle move's bytes; ends "netmove selftest:
// N passed, M failed").
void selftest_f();
void init();

} // namespace qvr::netmove
