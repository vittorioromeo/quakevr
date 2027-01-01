/*
Copyright (C) 2020-2026 Vittorio Romeo and Quake VR contributors

This program is free software; you can redistribute it and/or
modify it under the terms of the GNU General Public License
as published by the Free Software Foundation; either version 2
of the License, or (at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.

See the GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program; if not, write to the Free Software
Foundation, Inc., 59 Temple Place - Suite 330, Boston, MA  02111-1307, USA.
*/

// vr_api_core.h -- vr_api.h's core hooks (includes12: vr_api.h by area; a file includes the areas it
// calls): liquids, the VR protocol's flags and network version.

#ifndef QVR_VR_API_CORE_H
#define QVR_VR_API_CORE_H

#include "vr_api_types.h"

struct mleaf_s; // gl_model.h

#ifdef __cplusplus
extern "C"
{
#endif

    // Teleporter brushes use water contents in BSP, but their interactions have no liquid effects.
    int VR_LiquidContents(struct qmodel_s* model, const float* point, int contents);
    int VR_NoLiquidEffects(struct qmodel_s* model, const float* point);
    // The same for a point whose leaf is known (any thread), and the leaves told apart at the map's load.
    int  VR_TeleporterInLeaf(const struct qmodel_s* model, const struct mleaf_s* leaf, const float* point);
    void VR_MarkTeleporterLeaves(struct qmodel_s* model);
#define QVR_LEAF_TELEPORTER 2 // mleaf_t::tele_liquid: a teleporter's inside, all of the leaf

// PROTOCOL_RMQ flags (see vr/vr_protocol.hpp): the VR protocol (a server for VR clients, whatever
// its progs), and progs implementing Quake VR's gameplay (always so for a server of this engine).
#define PRFL_QUAKEVR             (1 << 16)
#define PRFL_QUAKEVR_PROGS       (1 << 17)
#define PRFL_QUAKEVR_CLIENT_FX   (1 << 18) // old demos carry each pickup sparkle and trail puff
#define VR_ENTITY_UPDATE_MAXSIZE 48        // bytes VR_WriteEntityUpdate may add
// Quake VR's network version, sent after NetQuake's in the connect request ("QVR", then this long; net_dgrm.c): a
// server whose protocol is the VR one rejects a client without it or with another, with the reason (MP_PLAN.md, B2).
// Raise it with any change to what client and server send each other.
#define QVR_NET_VERSION \
    90 // (90: an armed humanoid's stance ends its arm pose. 89: reliable private player snapshots on signon and change.
       // 88: no choke among QVR_SVC_GORESOUND's kinds. 87: gun smoke in FIRED. 86: client effects. 85: bot and ragdoll
       // deltas. 84: reliable tracked leg hulls and teammate appearance. 83: authoritative ragdoll grips in HELDPLACE.
       // 82: sparse move masks and portal subscription. 81: a player's
       // drawn legs in his moves (VrLegs), no more two sole centres; 80: svc_achievement sent (vr_achieve.h); 79:
       // cumulative press ID in MOVEACK, full per-player preference list. 78: coopsync: where an armed humanoid's head
       // looks at the end of its QVR_SVC_ARMPOSE, and a worn tank's or backpack's place on its wearer's chest bone in
       // its update (U_QVR_HOSE); a player's presses in QVR_CLC_MOVES until they are acknowledged, no more with their
       // move; the holstered guns' and sheaths' places no more in them (VrDrawnGear::placed); 77: host-services: what a
       // remote client asks for, QVR_SVC_TOOLCATALOG, PORTALS, FLAIL, BOARDS, PERMANENT, LADDERS and SKEWER_LOAD (75 to
       // 81) with their requests (vr_portal_replica, vr_ladder_replica, vr_map_labels, vr_flail_view, vr_skewer_load,
       // vr_toolact armed); new bits in old messages: the owner's corpse in QVR_SVC_RAGPOSE, his cheats, shove and
       // posture in STAT_QVR_MOVESTATE, one enemy in both hands in STAT_QVR_FOEGRAB; 76: hubtext:
       // QVR_SVC_WORLDTEXT_LOOK; 75: shootlights6: a lamp's surface as a long; 74: shootlights: QVR_SVC_SHOOTLIGHT, the
       // lamps of light textures hit and broken; 73: kick path in player moves; 72: portal turns; 71: AD hoses; 70:
       // QVR_CLC_MOVES carries flat hand reach (pressButton, pressHand); 69: lighter pose travels independently of the
       // hands while tethered; 68: prediction and wire compaction: body-framed QVR_CLC_MOVES, compact
       // QVR_SVC_ARMPOSE/RAGPOSE/AVATAR, batched QVR_SVC_TRACER_BATCH; 67: meleesmooth: an armed humanoid's pose
       // message's hand places in sixty-fourths of a unit (QVR_SVC_ARMPOSE); 66: revseat: vr_teleport_enabled a
       // per-player preference (vr_prefs), vr_teleport_range and vr_drill_sound_old the host's rules; 65: revmp: a
       // geomod record's carved boxes in messages of their own, Msg::Boxes (a much carved save's list was past a whole
       // message: no late joiner got it); 64: carvebits: the islands a geomod record's replay takes found by another
       // rule (a hair's hold, every piece at the cut; vr_carveislands.hpp); 63: carveislands: a geomod record of kind 5
       // replayed takes the islands the cut leaves away with it (vr_carveislands.hpp: the same record, another result);
       // 62: carvefast6: a crater's cut and the merge of its pieces one geomod record, kind 5; 61: quickslotrm:
       // vr_holster_mode out of vr_prefs (Quick Slots removed); 60: mpjitter: QVR_SVC_EVENTS 70, the span of a
       // datagram's one-shot events, read from one overtaken on the way; 59: flatpressmp: the button reach for every
       // player -- the server's detection of a joining client's hand reach in QVR_SVC_FLATPRESS 68, and each player's
       // reach held out in his move (VrMove's pressButton / pressHand, VR_FlatPressClaims), flatpress; 58: mpsync: each
       // player's voice in his calibration, QVR_SVC_AVATARCAL's 85 fields, "vr_avatarcal 6"; his force grab in his
       // avatar, the gear byte's avatarGearForceGrab; his slide in STAT_QVR_MOVESTATE; 57: every player's colour and
       // its clothes flag in every game, and the team game's colours: "vr_hue <h> <s> <l> <clothes>",
       // QVR_SVC_PLAYERCOLOURS 67, clothhue; 56: each player's Player Effects Saturation and Lightness: "vr_hue <h> <s>
       // <l>", QVR_SVC_PLAYERPOS2 65's records, fxhsl; 55: each player's control scheme: the "vr_scheme" client
       // command, a scheme byte in QVR_SVC_PLAYERPOS's records, nameicons; 54: each player's body action -- the kick,
       // stomp, leg sweep, wall kick
       // -- in his body pose, the move's and the avatar's: flatanimsync; 53: vr_pouch_grab_button a per-player
       // preference, vr_prefs's 36 values, pouchtrigger; 52: splitmenu2, each player's Player Effects Hue: the "vr_hue"
       // client command, a hue byte in QVR_SVC_PLAYERPOS's records; 51: 51: vr_player_plates a per-player preference,
       // each player's armour look his own, vr_prefs's 35 values, splitmenu; QVR_SVC_PLAYERPOS 60, the other players'
       // places for their markers, coopmarkers; 50: the avatar's ammo pouch's left half (kind, count) and the gun
       // look's ammo-follows-its-rounds bit, ammomags; 49: Show Melee Arcs' armed humanoids' swings to the remote
       // clients drawing them, QVR_SVC_MELEEARC 59 and the "vr_meleearcs_want" client command, mparcs; 48: weapon
       // attachments: QVR_SVC_WEAPONATTACH 58, an attachment byte in each gun look and holstered gun of the avatar,
       // attach1; 47: the move's .handsynth a short, 256 the flat two-fisted blow, flatmelee6; 46: each player's
       // holsters' places in his avatar calibration, vr_avatarcal 5 and QVR_SVC_AVATARCAL's 84 fields, holstersync; 45:
       // QVR_SVC_CAMPAIGN 57, the server's campaign to a joining client, mpcampaign; 44: the room-scale budget left in
       // QVR_SVC_PREDICT, onecopy (review B6); 43: QVR_SVC_BOTPATH 53, flakehunt; QVR_SVC_HUMLOOK 54, humrepl; and 42
       // was two wires: syncfix4 coarsened the worn gear in the move and added QVR_SVC_EJECTOTHER 52 after ragsync had
       // shipped 42, mpopen; 42: the ragdolls' parts in the snapshot, QVR_SVC_RAGPOSE, ragsync; a bot's weapons placed
       // by the server in its avatar, bots3; the players' worn gear in the move and the avatar, their power-ups in its
       // gear byte, a bot's holstered weapons, syncfix; 41: the players' guns' looks and torches in the avatar, their
       // torch in the move, wpnsync; 40: a connect request gets a slot only with the server's cookie for its address,
       // CCREP_CHALLENGE, mpfix A1; 39: the channels' first sequences drawn at random by each side, in the connect
       // request and the accept, review 2026-11-18 finding 2; 38: what a remote client's hands hold, and where
       // (QVR_SVC_HELDPLACE), B27; 37: the movers' exact places and the server's tick in the predict state, B24; 36:
       // one server socket for every client, B23; 35: bots' hands solved by the clients, B11 part 3; 34: B13's
       // selective acks, the version in the accept reply)
// A remote client's moves (vr/vr_netmove.hpp: quantized deltas with repeats; the loopback's stay clc_move; MP_PLAN.md, B7).
#define QVR_CLC_MOVES 16
// A client's voice frames (vr/vr_voicechat.hpp: Opus, 20 ms each; MP_PLAN.md, B10v), after his move.
#define QVR_CLC_VOICE 17
// Private player snapshot [generation, byte count, record], addressed by connection.
#define QVR_CLC_PLAYER_SAVE     18
#define SOLID_NOT_BUT_TOUCHABLE 5 // Quake VR: not solid, but can be (hand) touched

#ifdef __cplusplus
}
#endif

#endif // QVR_VR_API_CORE_H
