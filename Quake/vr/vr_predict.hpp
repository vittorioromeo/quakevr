// vr_predict.hpp -- a remote client's own walk predicted (MP_PLAN.md, B8).
//
// Server: a remote client's moves (QVR_CLC_MOVES) are queued as they are read; a server frame whose walk is plain (on
// foot, not swimming, lying, flat-screen sliding, dead, hanging or climbing) runs them one by one through vr_pmove.cpp,
// each for its own frame's time, instead of SV_AirMove and SV_WalkMove once with the newest. His datagram then carries
// the state after the newest move run and the rules it ran by (QVR_SVC_PREDICT, a snapshot record).
//
// Client: from that state the moves sent after it are replayed each frame with the same code, and his own entity (the
// view, the hands, the body) is drawn there; a new state that moves the prediction eases in (an offset decaying over
// about 0.1 s). A door or lift he stands on is drawn at its newest place, as the replay met it. Single player and a
// listen host's own client never come here (they send clc_move).

#pragma once

#include "q_defs.h"
#include "progs.h"
#include "server.h"
#include "Zancle/Base/IntTypes.hpp"
#include "vr_netmove.hpp"
#include "vr_pmove.hpp"

namespace qvr::predict
{

// Both sides: a move's walk input (the clamps the same on both: its places and speeds bounded as the server bounds
// them, vr_moveguard.hpp, for a player at `upm` units a metre, moveguard::unitsPerMetre of his world scale).
[[nodiscard]] pmove::Input inputOf(const netmove::WireMove& m, float upm);

// Server.
void serverQueue(client_t* client, const netmove::WireMove& m); // a move just run (applyNetMove)
void serverReset(int slot);
// Single player's (and a listen host's own client's) climb out of the water by hand, once a frame (QC CheckWaterJump's
// builtin vr_waterclimb): pmove::waterClimbTry on `ent`'s hands now, `hands` those gripping and empty (bit 0 the off
// hand, 1 the main) -> 1: lifted out (its hook told QuakeC), 0 not. One function with a remote client's moves (B9).
int waterClimbFrame(edict_t* ent, int hands);
// ... the grapple's rope holding him, once a frame (QC VR_Grapple_ServiceAnchor's builtin grapplehold):
// pmove::grappleStep on `ent` for `hook` (its .gh_len, .gh_speed, .gh_reel, .gh_payout, .gh_taut read and its length
// and taut written back), the corner `at` and the path beyond it, `reeling` (B/Y held), the rope's shortest; `hand` the
// gun's (-1 a holster). One function with a remote client's moves (B9).
void grappleFrame(edict_t* ent, edict_t* hook, int hand, const float* at, float beyond, bool reeling, float shortest);
// A bot's walk through the moves a player's walk runs (vr_pmove_bots; MP_PLAN B11 part 3, part 3): FrikBot's frame
// (QC BotFrame, before its SV_ClientThink) queues its stick `move` (QC's .movevect: clc_move's forward, side, up) as
// one move and sets the frame's flags as VR_PredictThink sets a client's -> 1: it walks through them this frame.
int botThink(edict_t* ent, const float* move);
// ... then its walk (QC SV_Physics_Client's, for FrikBot's gravity and SV_FlyMove): VR_PredictPhysics, linked with its
// touches as SV_Physics_Client links a client. `obstructed`: how far short of its stick's want the walk fell against a
// wall this frame (level; zero: not held), for FrikBot's frik_obstructed.
void botWalk(edict_t* ent, float* obstructed);

// Client.
void parseState();  // QVR_SVC_PREDICT's body
void clientClear(); // a new connection or map
void init();        // vr_mp_predict_report, vr_mp_predict_probe
void report();      // "mp_predict: ..." (vr_mp_status, vr_mp_predict_report)
// (sysprefs, part A Loco 2) A headset's slide as the server last said it in his prediction state (QVR_SVC_PREDICT's
// slide bits): false when none has come (not connected to another server, flatscreen play, the first moves).
[[nodiscard]] bool ownSlide(bool& on, bool& airborne);
// (B13) The corrections of half a unit or more since the game started and the sum of their lengths in units (the net
// HUD's, never reset).
void correctionTotals(za::U64& n, double& sum);

} // namespace qvr::predict
