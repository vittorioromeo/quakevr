// vr_predict.hpp -- a remote client's own walk predicted (MP_PLAN.md, B8).
//
// Server: a remote client's moves (QVR_CLC_MOVES) are queued as they are read; a server frame whose walk is plain (on
// foot, including flat-screen crouch and slide) runs them one by one through vr_pmove.cpp,
// each for its own frame's time, instead of SV_AirMove and SV_WalkMove once with the newest. His datagram then carries
// the state after the newest move run and the rules it ran by (QVR_SVC_PREDICT, a snapshot record).
//
// Client: from that state the moves sent after it are replayed each frame with the same code, and his own entity (the
// view, the hands, the body) is drawn there; a new state that moves the prediction eases in (an offset decaying over
// about 0.1 s). A door or lift he stands on is drawn at its newest place, as the replay met it. Single player and a
// listen host's own client never come here (they send clc_move).

#pragma once

#include "q_defs.h"
#include "Zancle/Base/IntTypes.hpp"
#include "vr_netmove.hpp"
#include "vr_pmove.hpp"

namespace qvr::predict
{

// Both sides: a move's walk input (the clamps the same on both: its places and speeds bounded as the server bounds
// them, vr_moveguard.hpp, for a player at `upm` units a metre, moveguard::unitsPerMetre of his world scale).
[[nodiscard]] pmove::Input inputOf(const netmove::WireMove& m, float upm);

// Client.
void parseState();  // QVR_SVC_PREDICT's body
void clientClear(); // a new connection or map
void init();        // vr_mp_predict_report, vr_mp_predict_probe
void report();      // "mp_predict: ..." (vr_mp_status, vr_mp_predict_report)
// (sysprefs, part A Loco 2) A headset's slide as the server last said it in his prediction state (QVR_SVC_PREDICT's
// slide bits): false when none has come (not connected to another server, the first moves).
[[nodiscard]] bool ownSlide(bool& on, bool& airborne);
// (B13) The corrections of half a unit or more since the game started and the sum of their lengths in units (the net
// HUD's, never reset).
void correctionTotals(za::U64& n, double& sum);

} // namespace qvr::predict
