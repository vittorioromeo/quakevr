#pragma once
#if defined(QVR_CLIENT_TU) || defined(QVR_SHARED_TU)
    #error "Server-only prediction API"
#endif
#include "edict.h"
#include "server.h"
#include "vr_predict.hpp"
namespace qvr::predict
{
// Server.
void serverQueue(client_t* client, const netmove::WireMove& m); // a move just run (applyNetMove)
void serverReset(int slot);
// Single player's (and a listen host's own client's) grapple: its rope holding him, once a frame (QC
// VR_Grapple_ServiceAnchor's builtin grapplehold): pmove::grappleStep on `ent` for `hook` (its .gh_len, .gh_speed,
// .gh_reel, .gh_payout, .gh_taut read and its length and taut written back), the corner `at` and the path beyond it,
// `reeling` (B/Y held), the rope's shortest; `hand` the gun's (-1 a holster). One function with a remote client's moves
// (B9).
void grappleFrame(edict_t* ent, edict_t* hook, int hand, const float* at, float beyond, bool reeling, float shortest);
// A bot's walk through the moves a player's walk runs (vr_pmove_bots; MP_PLAN B11 part 3, part 3): FrikBot's frame
// (QC BotFrame, before its SV_ClientThink) queues its stick `move` (QC's .movevect: clc_move's forward, side, up) as
// one move and sets the frame's flags as VR_PredictThink sets a client's -> 1: it walks through them this frame.
int botThink(edict_t* ent, const float* move);
// ... then its walk (QC SV_Physics_Client's, for FrikBot's gravity and SV_FlyMove): VR_PredictPhysics, linked with its
// touches as SV_Physics_Client links a client. `obstructed`: how far short of its stick's want the walk fell against a
// wall this frame (level; zero: not held), for FrikBot's frik_obstructed.
void botWalk(edict_t* ent, float* obstructed);

} // namespace qvr::predict
