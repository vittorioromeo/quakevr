// vr_protocol.hpp -- Quake VR extensions to Ironwail's PROTOCOL_RMQ.
//
// A server running Quake VR progs sets PRFL_QUAKEVR (vr_api.h) in the RMQ protocol flags.
// Both ends then add:
//   - clc_move: a VR block after the vanilla fields (head, hands, muzzles, VR bits, ...);
//   - entity updates: model scale / scale origin / offset / no-rotate in update bits 24..27;
//   - svc_quakevr (39) + sub-command for particles, late precaches, world text, floating texts
//     (damage numbers), haptics, knocks on the drawn hands and spent casings;
//   - an extra "beam id" byte in TE_LIGHTNING1-3 / TE_BEAM, so one entity can own two beams;
//   - entity updates: a weapon prop's weapon id in update bit 28 (QC vr_weaponinst.qc);
//   - VR stats (weapons in both hands, holsters, clips, the hands' and holsters' weapon ids) in stat slots 64+, sent through
//     Ironwail's generic stat channel.

#pragma once

namespace qvr::protocol
{

// Entity update bits (above U_EXTEND2, so only present when bits >= 1 << 24).
inline constexpr int U_QVR_SCALE       = 1 << 24; // 3 floats
inline constexpr int U_QVR_SCALEORIGIN = 1 << 25; // 3 coords
inline constexpr int U_QVR_OFFSET      = 1 << 26; // 3 coords
inline constexpr int U_QVR_NOROTATE    = 1 << 27; // no data: a rigid body, whose EF_ROTATE model keeps its angles
inline constexpr int U_QVR_WEAPONUID   = 1 << 28; // long, byte: a weapon prop's weapon id (QC vr_weaponinst.qc: its
                                                  // record's), its clip (0-255); id 0: not a weapon prop, the byte its
                                                  // loot beam's (vr_server.cpp lootByte)
inline constexpr int U_QVR_SPIN = 1 << 29; // no data: drawn spinning as an EF_ROTATE pickup (a weapon pickup drawn as its prop)
inline constexpr int U_QVR_NOMAG = 1 << 30; // no data: a weapon prop with no magazine in (QC QVR_WPNFLAG_NOMAG: immersive reloading)
// Protocol 71. Unsigned flag tests on the wire, including the sign bit.
// Cut: gun=0. Otherwise gun and wearer (zero for a loose pair), then loose length in eighths. Protocol 78: gun -1 a
// worn backpack, no gun; a wearer w written as ~w (negative): its place on w's chest bone follows (byte the bone,
// short3 /128 in the bone's rest space, long its turn, vr_netquat.hpp). Older demos have neither.
inline constexpr unsigned U_QVR_HOSE = 1u << 31;
// The next flag is the protocol's spare
// U_UNUSED21, set only by the VR server (VR_EntityUpdateBits) and read only by the VR client (VR_ParseEntityUpdate).
inline constexpr int U_QVR_SSGOPEN = 1 << 21; // byte: a super shotgun prop broken open (QC QVR_WPNFLAG_SSG_OPEN), its chambers loaded (0-2)
// The protocol's spare U_UNUSED22, likewise: no data. A stepping monster moved every server frame (in the air: a leap,
// a shove, a fall; VR_StepMovesEveryFrame): its move drawn over the time between messages (LERP_MOVEFRAME), not to its
// next think; U_LERPFINISH keeps its think's time, for its frames' lerp.
inline constexpr int U_QVR_MOVEFRAME = 1 << 22;

// STAT_QVR_FLATRELOAD's bit for a flat dual reload's plan (QC vr_flatdualreload.qc .vr_fdrl_step not 0), from its first trip
// to its last draw or its interruption: the client keeps the free hand off the two-handed grip (rsdual; vr_flatreload.cpp
// dualPlan). Above the QC's own bits (VR_FDRL_BITS 32640), added by the engine (vr_server.cpp VR_CalcStats).
inline constexpr int FLATRELOAD_DUALPLAN = 1 << 15;

// Server -> client.
inline constexpr int svc_quakevr = 39;

// QVR_SVC_PARTICLE2 recipes. One contact, one position. Count is the number of bursts, not particles.
inline constexpr int   boltSource   = 30;
inline constexpr int   boltStrike   = 31;
inline constexpr int   plasmaLaunch = 32;
inline constexpr int   clawBite     = 33;     // a fiend's claw in a wall (drillfx::claw); count: how hard, 100 a pull's
inline constexpr float plasmaSpeed  = 1250.f; // distance per second, for reconstructing the trail between snapshots

// TE_LIGHTNING2 only. The arc still replaces beam 0. TE_BEAM uses this entire range for rope slack.
inline constexpr int hipArc    = 254;
inline constexpr int plasmaArc = 253;

// The three low bits of QVR_SVC_FIRED carry the old hand / stream / rocket code. Only a
// player's two hands can carry smoke. Old demos use the bare hand and separate particle events.
inline constexpr int bothBarrels = 4;
struct ShotSmoke
{
    int count{};     // single muzzle (1..3) or bothBarrels
    int nailFrame{}; // 1..8: a nailgun's firing pose can reach an observer after its shot
};
[[nodiscard]] constexpr int firedTag(int hand, ShotSmoke smoke)
{
    const int code = smoke.nailFrame >= 1 && smoke.nailFrame <= 8 ? bothBarrels + smoke.nailFrame : smoke.count;
    return hand | (code << 3);
}
[[nodiscard]] constexpr ShotSmoke firedSmoke(int tag)
{
    if (tag < 0 || (tag & 7) > 1 || (tag >> 3) > bothBarrels + 8)
    {
        return {};
    }
    const int code = tag >> 3;
    return code <= bothBarrels ? ShotSmoke{code, 0} : ShotSmoke{1, code - bothBarrels};
}

// QVR_SVC_ARMPOSE's last byte: what follows it.
enum ArmPoseEnd : int
{
    armPoseLook   = 1,
    armPoseStance = 2,
    armPoseRoll   = 4,
};

enum SvcQuakeVr : int
{
    QVR_SVC_PARTICLE2        = 1,  // [coord3 org][char3 dir*16][byte preset][short count]
    QVR_SVC_PRECACHE_MODEL   = 2,  // [short index][string name]
    QVR_SVC_WORLDTEXT_MAKE   = 3,  // [short handle]
    QVR_SVC_WORLDTEXT_TEXT   = 4,  // [short handle][string]
    QVR_SVC_WORLDTEXT_POS    = 5,  // [short handle][coord3]
    QVR_SVC_WORLDTEXT_ANGLES = 6,  // [short handle][float3]
    QVR_SVC_WORLDTEXT_HALIGN = 7,  // [short handle][byte 0 left, 1 centre, 2 right]
    QVR_SVC_WORLDTEXT_SCALE  = 8,  // [short handle][float]
    QVR_SVC_PRECACHE_SOUND   = 9,  // [short index][string name]
    QVR_SVC_HAPTIC           = 10, // [byte hand][float delay][float duration][float frequency][float amplitude]
    QVR_SVC_HANDIMPACT       = 11, // [byte hand][float strength][float3 direction]: the drawn hand is knocked (a parry)
    QVR_SVC_FLOATTEXT = 12, // [coord3 org][byte3 colour][byte scale * 32][string]: a text rising from a point and fading
    QVR_SVC_EJECT = 13, // [byte hand][byte kind][byte count][byte flags][byte delay * 100]: spent casings out of a weapon (vr_shells.cpp)
    QVR_SVC_WOUND = 14, // [short entity][coord3 org][char3 dir*127][byte kind][byte amount][byte extra]: a wound on a model (vr_wounds.cpp)
    QVR_SVC_WOUNDCLEAR = 15, // [short entity]: an entity sent wounds was removed: its slot's next entity starts clean (reliable)
    QVR_SVC_CATCHBLEND = 16, // [byte hand][short entity][float3 origin][float3 angles]: a force grab's weapon caught by
                             // the hand, from there (vr_drawblend.cpp)
    QVR_SVC_ROPE = 17, // [short entity][byte beam id][byte count][coord3 first][short3 x (count - 1): eighths of a unit
                       // from the one before]: a grappling hook's rope's corners (none: straight), for the beam of that
                       // entity and id; sent when they change (vr_ropesim.cpp, vr_rope.cpp); count ropeEnded: that
                       // beam's rope ended (its hook's rope is another beam's now)
    QVR_SVC_SHOCK = 18, // [byte kind][coord3 org][short radius][byte duration * 50]: the lightning gun in water (vr_shock.cpp):
                        // 0 the receiving player shocked (to that client only), 1 arcs on a liquid's surface, 2 a burst of arcs in it
    QVR_SVC_FIRED = 19,  // [short entity][byte firedTag, 255 a monster's gun]: kick, flash, smoke
    QVR_SVC_TRACER = 20, // [short entity][byte hand, 255 a monster's][coord3 from][coord3 to]: a hitscan pellet's line, for a bullet tracer (vr_weaponfx.cpp)
    QVR_SVC_WEAPONGONE = 21,   // [long weapon id]: that weapon is gone (its record freed: nothing has it any more): its
                               // blood forgotten (vr_wounds.cpp; reliable)
    QVR_SVC_TIP_MAKE     = 22, // [short handle]: a map tip (func_vr_tip) begins (vr_tips.cpp; Quake/game/vr_tips.cpp)
    QVR_SVC_TIP_NAME     = 23, // [short handle][string]: its name (its key in tips_seen.txt, with the map's)
    QVR_SVC_TIP_TEXT     = 24, // [short handle][string]: its text (\n new lines)
    QVR_SVC_TIP_POS      = 25, // [short handle][coord3]: its point in the map
    QVR_SVC_TIP_ENT      = 26, // [short handle][short entity index, -1 a fixed point, -2 gone]: what it follows
    QVR_SVC_TIP_DISTANCE = 27, // [short handle][float]: how near (units) it must be to show (0: vr_tips_distance)
    QVR_SVC_TIP_SIZE     = 28, // [short handle][float]: its screen's text size (0: vr_tips_size)
    QVR_SVC_TIP_DELAY    = 29, // [short handle][float]: seconds near and seen before it shows (< 0: vr_tips_delay)
    QVR_SVC_TIP_FLAGS    = 30, // [short handle][byte]: its flags (qvr::tips::Flags)
    QVR_SVC_RULES = 31, // [byte flags][byte count]([string cvar][string value]) x count: server rules' values (vr_serverrules.cpp;
                        // reliable, with the spawn state (flags 1: the rest at their defaults) and on a change)
    QVR_SVC_COLLECT = 32, // [byte hand][byte hotspot][short entity][short modelindex][float3 origin][float3 angles]: a
                          // thing that hand put away at that holster or pouch, drawn going in (vr_collectfx.cpp; to
                          // that player only; into a gun lying about, to everyone who can see it)
    QVR_SVC_VIEWMESSAGE = 33, // [short seconds * 10][string]: a message floating in the middle of the view that long
                              // (QC viewmessage: target_vr_message; vr_worldtext.cpp); to that player only, reliable
    QVR_SVC_HITREACT = 34, // [short entity][coord3 at][char3 dir*127][byte part + 1 (0 unknown)][byte damage][byte share
                           // of its health * 255]: a living monster struck, its hit reaction drawn (QC hitreact; vr_hitreact.cpp)
    QVR_SVC_GORESOUND = 35, // [byte kind][short entity][coord3 at][byte strength * 255]: a gore sound (QC goresound; vr_goresound.cpp)
    // A negative grunt ID replaces each forward/up pair below with one 32-bit packed turn.
    QVR_SVC_ARMPOSE = 36, // [short grunt][short weapon][byte flags][byte wr * 255][coord3 v][short3 fw, up: body's,
                          // rifle line's * 32000][byte wo * 255][byte wl * 255][coord3 vl]...[flags 4|16 both: the
                          // off-hand block, byte b, short3 x3 each for b & 4 and b & 8, byte stretch for b & 16; b & 32
                          // On the Gun, b & 64 the dazzle shield up (vr_hitreact.cpp parseArmPose)]: an armed grunt's
                          // hands and held weapon this server frame (QC VR_AG_SendPose; vr_hitreact.cpp), unreliable.
                          // Protocol 78: a weapon w written as ~w (negative): where its head looks ends the message
                          // (char degrees to its left, char degrees up). Older demos have none.
                          // Protocol 90: with ~w, a byte first (ArmPoseEnd) says what follows: armPoseLook the
                          // look, armPoseStance its stance (bytes crouch, lunge, tuck * 255, char lean * 127, char
                          // pitch / 0.75 degrees), armPoseRoll (byte phase * 255, char way * 127 / 180 degrees)
    QVR_SVC_ARMOR = 38, // [short entity, -1 all cleared][byte type 0 none, 1 green, 2 yellow, 3 red][short pieces left,
                        // bits][short at 2/3 of their pool or under][short at 1/3 or under]: an armed humanoid's armour
                        // (QC .vr_ar_type, .vr_ar_mask, .vr_ar_wear; vr_agarmor.cpp serverFrame on a change,
                        // serverWriteAll with the spawn state), reliable
    QVR_SVC_XRAY = 39, // [short entity, -1 all cleared][byte 1 marked, 0 not]: one of a Survival Arena wave's last foes,
                       // seen through walls (QC .vr_xray; vr_arenaxray.cpp serverFrame on a change, serverWriteAll with the spawn state), reliable
    QVR_SVC_BLADEWOUND = 40, // [short blade][short body][coord3 at][char3 dir*127][byte strength * 100, 0 stopped]: the
                             // blood stream of the wound a blade is in runs on (a word every so often, unreliable) or
                             // stops (reliable): bloodstream::onBladeWound
    QVR_SVC_ARENAMESSAGE = 41, // QVR_SVC_VIEWMESSAGE's, from the Survival Arena (QC viewmessage's kind 1): on the wrist
                               // gadget's hologram with vr_arena_wrist (vr_worldtext.cpp), else as a view message
    QVR_SVC_AVATAR = 42, // [short player entity][byte flags: 1 flat][short3 head - origin, eighths][angle16 x3 head][off
                         // hand, main hand: vr_move.cpp writeDrawnHand, from the origin his client drew them at][long
                         // weapon][long weapon2]: another player's head, and his hands and weapons as his client drew
                         // them (vr_server.cpp writeAvatars, to the clients that see him, an unchanged one every vr_net_avatar_keyframe
                         // frames; vr_mpavatar.cpp draws them), unreliable, multiplayer only
    QVR_SVC_AVATARCAL = 43, // [byte client slot][byte 1 has one, 0 none][has one: short x mpavatar::numCalFields]: a player's
                            // avatar calibration (height, arm length, handedness, gloves, body, his holsters' places:
                            // holstersync; vr_mpavatar.cpp calFields), reliable: to every client when it changes (from
                            // his "vr_avatarcal" client command), all of them to a spawning one; multiplayer only
    QVR_SVC_PACKAGE = 44, // [string sha256, "" none]: the Map Library package the server's map is played from (mapinstall::active()),
                          // before its svc_serverinfo, to each remote client (vr_mpdownload.cpp: a client mounts or installs
                          // it, then joins again); read whatever protocol the last server had, reliable
    QVR_SVC_MOVEACK = 45,  // [varint seq][varint press id]: the newest of this client's QVR_CLC_MOVES the server read
                           // (vr_netmove.cpp: the base of its next deltas), in each datagram
    QVR_SVC_SNAPSHOT = 46, // [varint seq][varint seq - base, 0 none][varint body bytes][body]: a remote client's player
                           // state, entities and the others' avatars this frame, delta-coded against the snapshot it
                           // acknowledged in QVR_CLC_MOVES (vr_netsnap.hpp: the body's records), in place of
                           // svc_clientdata, the entities' updates and QVR_SVC_AVATAR; unreliable, multiplayer only
    QVR_SVC_PREDICT = 47, // [byte flags][long seq][origin, velocity, ground normal: 9 floats][ground age][rules: 10 floats]:
                          // a remote client's state after the newest of his moves the server ran, and the rules it ran
                          // them by (vr_predict.cpp: his prediction replays the later ones from it); a snapshot record, multiplayer only
    QVR_SVC_VOICE = 48, // [byte speaker's client slot][byte count] x ([short seq][byte flags: 1 a talk spurt's first, 2
                        // its end marker][byte len][len bytes: an Opus frame, 20 ms]): another player's voice
                        // (vr_voicerelay.cpp, vr_voicechat.cpp; unreliable, under his voice budget, B10v; a count of 0:
                        // a speaker he muted talks, his frames not sent him)
    // Protocol 83 adds mask bits 4/8 and appends each ragdoll grip after the regular places:
    // short entity, byte part|32 kept|64 tug, short3 local anchor *64, packed rotation,
    // then only for tug, short stretch *1024 and long3 world target *8.
    QVR_SVC_HELDPLACE = 49, // [byte hands: 1 off, 2 main] then each [short entity][short3 its place in the hand * 64:
                            // forward, left, up][short3 its forward * 32767][short3 its left * 32767]: what a remote client's
                            // hands hold, where the server places it in them (vr_held.cpp; a snapshot record, multiplayer only, B27)
    QVR_SVC_NAVFOLLOW = 50, // [byte state: 0 off, 1 following, 2 navmesh building, 3 no path][byte flags: 1 partial][short
                            // followed player's entity][byte count] x ([byte link: 0 none, 1 drop, 2 lift, 3 teleporter][coord3
                            // corner]): a player's vr_nav_follow path, sent him when it changes (vr_navfollow.cpp), reliable
    QVR_SVC_RAGPOSE = 51,    // [short entity][byte bodies | 128 authored][byte flags: 1 bleeds, 2/4 hands, 8 cut, 16
                             // scale, 32 owner's current corpse] [optional long cut, float scale][long ms]
                             // [long3 root * 8][packed turn][child mask]
                             // children: [char3 relative * 3 or short3 relative * 8 for set bits][packed turn]
                             // then held hand positions (long3 * 8). Turns use vr_netquat.hpp (32 bits).
    QVR_SVC_EJECTOTHER = 52, // [short player entity] then QVR_SVC_EJECT's: another player's spent casings out of his
                             // copy's weapon (vr_shells.cpp; to the others who see him, syncfix2); an entity past
                             // the players': a heavy revolver not in a hand, its hand byte 0 (propguns2 sendEjectGun)
    QVR_SVC_BOTPATH = 53, // [byte bot's client slot][byte next corner][byte count, 0 none] x ([byte link][coord3 corner]):
                          // a bot's navmesh path (vr_bot_navmesh), sent when it changes to the clients drawing it (their
                          // vr_nav_debug on: the "vr_nav_botpaths 1" client command; vr_navfollow.cpp), reliable
    QVR_SVC_HUMLOOK = 54, // [short entity, -1 all cleared][short look: its row * 16 + its weapon category, + 4096 its
                          // worn pack; 0 none]: an armed humanoid's recolour by the weapon it spawned with (QC .vr_hum_look;
                          // vr_humlook.cpp serverFrame on a change, serverWriteAll with the spawn state), reliable
    QVR_SVC_CLIMBROPE = 55, // [short entity][byte flags: 1 a chain, 2 gone][byte thickness * 16][byte count] then the
                            // first point [coord3] and each next [short3 from the one before * 8]: a climbable rope's
                            // points (vr_climbrope.cpp; where it moved, every 0.5 s at rest: unreliable; gone: reliable)
    QVR_SVC_LANCECHARGE = 56,  // [short player entity, or an armed humanoid's Lance prop: told 1 again at least each
                               // 0.25 s][byte hand][byte 1 charging, 0 let go short, 2 fired][byte charge
                               // seconds * 50]: Dwell's Crystal Lance's charge (QC dw_items.qc DW_LanceChargeSend,
                               // MSG_ALL; vr_lancecharge.cpp draws it at his Lance's crystal tip)
    QVR_SVC_WEAPONATTACH = 58, // [long weapon id, -1 all forgotten][byte attachment kind, 0 none]: that weapon's
                               // attachment (QC vr_attach.qc .wi_attach on its record; vr_attach.cpp serverFrame on a
                               // change, serverWriteAll with the spawn state), reliable
    QVR_SVC_CAMPAIGN = 57,     // [string campaign folder, "" none]: the campaign the server's map is played in
                               // (VR_ActiveCampaign's folder: "id1", "rogue", "ad"...), before QVR_SVC_PACKAGE and its
                               // svc_serverinfo, to each remote client (vr_mpdownload.cpp: a client makes it its active
    // one, in place or leaving and joining again, or is refused when it lacks its data; its own
    // campaign back after it left); read whatever protocol the last server had, reliable
    QVR_SVC_MELEEARC = 59,  // [byte count] x ([short weapon entity][byte what | 128 fast][coord3 a], what 0: [coord3
                            // b]): Show Melee Arcs' armed humanoids' swings this server frame (QC meleeshowfoe's what 0
                            // the grip a, the tip b; 1 the butt a; 6 its blow landed at a), to the remote clients
                            // drawing them (their vr_enemy_melee_arc_show on: the "vr_meleearcs_want 1" client command;
                            // vr_meleeshow.cpp serverWrite), unreliable, mparcs
    QVR_SVC_PLAYERPOS = 60, // [byte count] x ([byte client slot][coord3 origin][byte hue / 2, 255 none][byte control
                            // scheme, 0 none: vr_playerscheme.hpp, nameicons]): the other players' places, for the
                            // player markers of those out of sight (vr_coopmarkers.cpp VR_WritePlayerPositions: never
                            // in deathmatch, vr_coop_markers_sendhz a second), unreliable
    QVR_SVC_MAPCHECK = 61, // [string map][long x2 its .bsp's hash, low half first][long x2 its permanent entities' companion
                           // file's, 0 none]: the server's map files, answering a joining client's "vr_mapcheck_ask" (sent
                           // only when asked: an older client never gets it; vr_mapcheck.cpp compares them with its own, mapcheck), reliable
    QVR_SVC_WALLKICK = 62, // [char2 the wall's facing * 127]: the receiving player jumped off a wall (vr_walljump.cpp:
                           // his drawn foot nearer it kicks off it), to that player only, reliable
    QVR_SVC_DAMAGEFROM = 63, // [coord3 from]: where the blood of the svc_damage right after it comes from, when
                             // svc_damage's own point says nothing (damage by the world, by himself or his own
                             // missiles: his own origin, no direction; vr_blood.cpp, sysprefs, part A Damage 10;
                             // svc_damage itself and its view kick unchanged), to that player only
    QVR_SVC_ROPECARRY = 64,  // [short entity][byte client slot + 1, 0 none][byte hand][byte point]: who carries a loose
                             // rope (a cut piece) in which hand at which of its points, right after each
                             // QVR_SVC_CLIMBROPE of a loose rope (its flags byte is full; a demo without it: none
                             // carried): the carrier's fingers wrap it, the piece drawn through the fist
                             // (vr_climbrope.cpp, ropephys2), as QVR_SVC_CLIMBROPE's
    QVR_SVC_PLAYERPOS2 = 65, // as QVR_SVC_PLAYERPOS, each record then [byte saturation * 100, 255 none][byte lightness
                             // * 200, 255 none]. This and PLAYERPOS are read from older demos.
    QVR_SVC_PLAYER_SAVE = 83, // private signon [long generation][short length][player snapshot]
    QVR_SVC_PLAYERPOS3  = 82, // [byte count] x [byte client slot, coord3 origin]. Appearance is in PLAYERCOLOURS.
    QVR_SVC_ROPEREST    = 66, // [short entity][byte count, 0: every piece the same, one float follows][count floats]: a
                           // climbing rope's pieces' rest lengths (units), after its QVR_SVC_CLIMBROPE when they changed,
                           // every 0.5 s and in the spawn message; the client lays its drawn links and braid by them
                           // (vr_climbrope.cpp, chainbunch3; a demo without it: each piece's longest seen, as before)
    QVR_SVC_PLAYERCOLOURS = 67, // Reliable, on change and on join. [byte flags (1 team game, 2 has schemes), byte
                                // count] then each slot's byte id, hue / 2, saturation * 100, lightness * 200
                                // (255 absent), flags (bit 0 coloured clothes, bits 1..2 control scheme).
    QVR_SVC_RIGSEQ = 37,    //[short entity][byte 1 start, 0 stop][start: string name][float server time]: a Rig Studio
                            // sequence started on a monster by QC, or stopped (vr_rigseq.cpp), reliable
    QVR_SVC_FLATPRESS = 68, // [short player entity][short button edict, 0 none][lo/hi, 6 floats: the button's box]:
                            // the button the server's flatpress detection has this player's hand reaching for (a
                            // joining client's, its own alone: its client poses its hand towards it, vr_flatpress.cpp;
                            // a func_button is a brush, never replicated, so the box goes with it), while active
                            // and for three clears afterwards, unreliable
    QVR_SVC_GEOMOD = 69,    // [byte message] then its record: the carved world's edits to make again on a remote client
                         // that asked ("vr_geomod_replica"), or their pieces as they are (vr_geomod_net.cpp: 1 an edit,
                         // its ids and checksum; 2 begin, 3 pieces, 4 end; 5 the history all
                         // sent), each in order, reliable
    // Inline before a slot effect, a negative first offset gives the byte length following the header.
    // The second short is the slot generation. Further -1 headers carry the rope/blade update number
    // and, for blades, the body's generation. Older clients already consume each header as two shorts.
    QVR_SVC_EVENTS = 70, // [short first byte][short end]: where this datagram's one-shot events (the server's broadcast:
                         // sounds, temporary entities, particles) are; first in a remote client's datagram that has any,
                         // before its svc_time. A datagram overtaken on the way is read for that span alone (its state is
                         // older than what came: net_dgrm.c, CL_ParseServerMessage; mpjitter), unreliable
    QVR_SVC_TRACER_BATCH = 71, // [short entity][byte hand][coord3 from][byte count][count x coord3 to]: batched hitscan
                               // tracers sharing one muzzle (e.g. shotgun pellets), unreliable
    QVR_SVC_LADDERS    = 80,   // opt-in reliable [short total, first][byte count] and count ladder poses
    QVR_SVC_PORTALS    = 76,   // opted-in reliable [short count, first][byte walking] then one page or activation flags
    QVR_SVC_PORTALTURN = 72,   // [float yaw delta] immediately before this player's svc_setangle, same datagram
    QVR_SVC_SHOOTLIGHT = 73, // [byte kind][long surface][byte region][short tile s][short tile t] (a hit: then [coord3
                             // at][char3 normal*127][byte damage]): a lamp of a light texture hit (unreliable, to all)
                             // or broken (reliable, each client in order: vr_shootlights.cpp; kinds there)
    QVR_SVC_BOARDS    = 78,  // opt-in [byte reset,count] rows: string option key, float3 centre, float yaw
    QVR_SVC_PERMANENT = 79,  // opt-in [byte reset,count] rows: short entity, long entry, float3 label, float3 origin
    QVR_SVC_FLAIL     = 77,  // Opt-in holder only. [byte hand bits][per hand: short3 offset *64, char4 quaternion *127]
    QVR_SVC_TOOLCATALOG = 75,    // Opt-in reliable answer to vr_toolact armed. [long generation][byte kind, 255 roster]
                                 // followed by bounded catalogue rows or this kind's two posed weapons.
    QVR_SVC_SKEWER_LOAD    = 81, // after HELDPLACE: [byte hands][short3 per loaded hand, kg, kg*m, kg*m² * 256]
    QVR_SVC_WORLDTEXT_LOOK = 74, // [short handle][byte worldtext::Look, + 128 greyed][float2 the room its letters have]
};
inline constexpr int ADHUD_DATA = 1 << 13; // STAT_QVR_ADHUD: AD's data in play on the server (vr_ad.cpp clientDataInPlay)
inline constexpr int ropeEnded = 255;      // QVR_SVC_ROPE's count: the beam's rope ended (no corners follow)

// Client -> server: clc_move VR block button bits.
inline constexpr int QVR_BUTTON_OFFHANDATTACK = 1 << 0;    // -> .button3
inline constexpr int QVR_BUTTON_HANDSTRACKED  = 1 << 1;    // hands come from real tracking
inline constexpr int QVR_BUTTON_OFFHANDBUSY   = 1 << 2;    // the hand holds the flashlight (client-side): no force grab
inline constexpr int QVR_BUTTON_MAINHANDBUSY  = 1 << 3;    // (-> QC QVR_VRBITS0_*HAND_BUSY)
inline constexpr int QVR_BUTTON_OFFHANDSECONDARY = 1 << 4; // the hand's upper face button (Y; B on the main hand) is held,
inline constexpr int QVR_BUTTON_MAINHANDSECONDARY = 1 << 5; // in the game (-> QC QVR_VRBITS0_*HAND_SECONDARY: the grapple's reel)
inline constexpr int QVR_BUTTON_OFFHANDPRIMARY = 1 << 6; // the hand's lower face button (X; A on the main hand) is held,
inline constexpr int QVR_BUTTON_MAINHANDPRIMARY = 1 << 7; // in the game (-> QC QVR_VRBITS0_*HAND_PRIMARY: the grapple's unreel)
// The VR block's vrBits0 (QC QVR_VRBITS0_* in bits 0-13): bit 15 says this client plays flatscreen (-flatscreenmode:
// vr_flatplay.cpp); the server takes it out (QC's bit 15 is its own) and sets the player's .vr_flatscreen.
inline constexpr int moveFlatplayBit = 1 << 15;
// Bit 14, the same way: this flatscreen client's crouch key is held (vr_flatplay.cpp crouchHeld; let go, the server tries
// standing at once and keeps a crouched box where it does not fit, and the client's view rises only as far as that box). The
// server asks this and not its own keys, per client (vr_server.cpp). A client that never sets it (a headset's, an older
// build's) reads as not crouching by this; QC's bit 14 is the server's own (QVR_VRBITS0_HANDSTRACKED).
inline constexpr int moveFlatCrouchBit = 1 << 14;
// Bit 13, client->server only (QC's bit 13 is computed server-side from bit 12's previous frame): this flatscreen
// client's prone toggle is active (vr_flatplay.cpp proneHeld). Separate from moveFlatCrouchBit so lying down at speed
// never initiates a slide (crouch-only), while vr_hull.cpp still knows the client wants to stay low.
inline constexpr int moveFlatProneBit = 1 << 13;
// The same bit from a headset client (no moveFlatplayBit): its slide gesture held (vr_slide: the turning stick pulled
// straight down; vr_slide.cpp). Sent only with vr_slide on: an older build's, or vr_slide 0, never slides.
inline constexpr int moveSlideBit = moveFlatCrouchBit;
// Bit 9, client->server only, with bit 0 (a teleport): the aim went through seamless teleporters, and the move's
// teleportTarget is the aim's end, not a spot: the server resolves the aim itself (VR_ClientTeleport; vr_teleport_aim.hpp).
// (No client has sent it since the reload buttons went; QC's own is the "previous" of bit 8, never set by a move.) Sent
// only to a server that said it does that (cl.qvr_aimthrough): an older one would put him at the aim's end.
inline constexpr int moveTeleportThroughBit = 1 << 9;

// VR stats (cl.stats / cl.statsf indices).
enum Stat : int
{
    STAT_QVR_FIRST = 64,

    STAT_QVR_WEAPON = STAT_QVR_FIRST, // main hand weapon id (.weapon)
    STAT_QVR_WEAPON2,                 // off-hand weapon id
    STAT_QVR_WEAPONMODEL2,            // model index
    STAT_QVR_WEAPONFRAME2,
    STAT_QVR_WEAPONFLAGS,
    STAT_QVR_WEAPONFLAGS2,
    STAT_QVR_AMMO2, // .currentammo2
    STAT_QVR_AMMOCOUNTER,
    STAT_QVR_AMMOCOUNTER2,
    STAT_QVR_WEAPONCLIP,
    STAT_QVR_WEAPONCLIP2,
    STAT_QVR_WEAPONCLIPSIZE,
    STAT_QVR_WEAPONCLIPSIZE2,
    STAT_QVR_HOLSTERWEAPON0, // 6 each: weapon id, model index, flags, clip
    STAT_QVR_HOLSTERWEAPONMODEL0 = STAT_QVR_HOLSTERWEAPON0 + 6,
    STAT_QVR_HOLSTERWEAPONFLAGS0 = STAT_QVR_HOLSTERWEAPONMODEL0 + 6,
    STAT_QVR_HOLSTERWEAPONCLIP0  = STAT_QVR_HOLSTERWEAPONFLAGS0 + 6,

    STAT_QVR_FGMAIN = STAT_QVR_HOLSTERWEAPONCLIP0 +
                      6, // force grab: entity * 4 + state (1 aimed, 2 locked, 3 pulled; 0: no force grab, H's hand reaches for it)
    STAT_QVR_FGOFF,
    STAT_QVR_CARRYMAIN, // the entity each hand carries (vr_carry.qc), 0 none: drawn in the hand (vr_held.cpp)
    STAT_QVR_CARRYOFF,
    STAT_QVR_CLIMB,     // the holding hands (vr_climb.cpp): bit 0 off, 1 main; bits 2-7, 8-13 their holds' serials;
                        // bits 14-21, 22-29 their ways out (the yaw towards the drop, in 256ths of a turn)
    STAT_QVR_CLIMBOFFX, // each hand's hold, in eighths of a unit: the drawn hand is put on it
    STAT_QVR_CLIMBMAINX = STAT_QVR_CLIMBOFFX + 3,
    STAT_QVR_MELEE = STAT_QVR_CLIMBMAINX + 3, // parry stamina and the counter's window (QC .vr_melee_hud; vr_meleehud.cpp)
    STAT_QVR_WEAPONUID, // the main hand's weapon's id (QC vr_weaponinst.qc: its record's; 0 none): its blood (vr_wounds.cpp)
    STAT_QVR_WEAPONUID2,        // the off hand's
    STAT_QVR_HOLSTERWEAPONUID0, // 6: each holster's weapon's id (0 none): its blood goes with it, drawn holstered too
    STAT_QVR_AMMOTYPE = STAT_QVR_HOLSTERWEAPONUID0 + 6, // the main hand's ammo type (.currentammo: QC's AID_*; the off
                                                        // hand's: STAT_QVR_AMMO2): the wrist gadget's MAIN tile
    // The server's reloading mode as it applies (vr_reload_mode): the client draws the
    // ammo pouch, the guns' magazines and the clip on the ammo screens by it, not by its own setting (multiplayer).
    STAT_QVR_RELOADMODE,
    STAT_QVR_POUCHKIND, // what the ammo pouch gives and shows (QC .vr_pouch_kind: 1 shells, 2 nailgun magazines, 3 super nailgun's, 4 cells)
    STAT_QVR_POUCHCOUNT, // and how many of its ammo are left (.vr_pouch_count): its contents as drawn, its counter
    // The stealth AI's gem on the wrist gadget (QC .stl_hud, vr_stealth.qc): how visible you are (0..100) plus 1000
    // times how loud your last noise was (0..100); -1 with the stealth AI off.
    STAT_QVR_STEALTH,
    STAT_QVR_FOEGRAB, // the hands holding an enemy (vr_foegrab.cpp): bit 0 the off hand, 1 the main, 2 the same enemy
    STAT_QVR_FOEGRABOFFX, // each holding hand's palm's place on the enemy, in eighths of a unit: the drawn hand is put there
    STAT_QVR_FOEGRABMAINX = STAT_QVR_FOEGRABOFFX + 3,
    // AD support: Arcane Dimensions' row on the wrist gadget (QC vr_ad_items.qc AD_HudUpdate): what is held (bits 0-5
    // the artifacts Lava Shield, Air Tank, Blast Belt, Jump Boots, Sharp Shooter, Nail Piercer; 6-8 the debuffs
    // burning, poisoned, bleeding; 9-12 the custom keys), the custom keys' HUD skins (4 bits each), the soonest
    // artifact's seconds left (0: none ends). Bit 13 (ADHUD_DATA, the engine's): AD's data in play on the server
    // (its vr_ad_mounted), so a client in a remote game follows the server's, not its own last map's.
    STAT_QVR_ADHUD = STAT_QVR_FOEGRABMAINX + 3,
    STAT_QVR_ADKEYS,
    STAT_QVR_ADTIME,
    // AD support: Arcane Dimensions' screen tint (QC vr_ad_player.qc VR_AD_Tint, AD's v_cshift): its colour (65536 red
    // + 256 green + blue), its density (0-255) plus 256 for a cinematic camera's fade (vr_ad.cpp VR_AD_TintBlend).
    STAT_QVR_ADTINT,
    STAT_QVR_ADTINTDEN,
    // AD support: the wrist gadget's Arcane Dimensions page (QC vr_ad_items.qc AD_HudUpdate; vr_gadget.cpp adPage):
    // each artifact's seconds left (8 bits each, 255 no end: the Lava Shield, Air Tank, Blast Belt; the Jump Boots,
    // Sharp Shooter, Nail Piercer), the debuffs (the poison and the bleeding still to come, the burning's seconds left:
    // 8 bits each), the carried weapons' upgrades (3 bits a weapon, 1 the Shadow Axe, 2 the Widowmaker, 4 the Plasma
    // Gun: the main hand, the off hand, then the holsters).
    STAT_QVR_ADART1,
    STAT_QVR_ADART2,
    STAT_QVR_ADDEBUFF,
    STAT_QVR_ADUPGRADES,
    // AD support: the sky fog AD set (QC vr_ad_bridge.qc VR_AD_SkyFog, AD's r_skyfog): its density (0-1) + 1; 0 the
    // map's own (gl_fog.c: VR_AD_SkyFog).
    STAT_QVR_ADSKYFOG,
    // Incandescent blades (QC vr_hotblade.qc VR_HotBlade_Hud; vr_meleehud.cpp): how the hands' weapons glow (0-255
    // each: the off hand's bits 0-7, the main hand's 8-15) and the holsters' (0-15 each: holster i bits 4i..4i+3).
    STAT_QVR_HOTBLADE,
    STAT_QVR_HOTBLADEHOLSTER,
    // Magnetic holsters (QC vr_magholster.qc; vr_magholster.cpp): 6, each holster's bound weapon's id (0: none bound).
    STAT_QVR_MAGBIND0,
    // Hands using enlarged storage zones (VR_Carry_ItemsFrame). Bit 0 is the off hand, bit 1 the main hand.
    STAT_QVR_CARRYITEM = STAT_QVR_MAGBIND0 + 6,
    // The heavy revolver in each hand (QC vr_revolver.qc .vr_rv_hud, .vr_rv_hud2; vr_view.cpp setupRevolverParts): its
    // chambers (2 bits each from bit 0: 0 empty, 1 a live shell, 2 a spent one) + 4096 its cylinder swung out + 8192
    // its ejector rod pushed + 16384 x the chamber under the hammer + 131072 (one held); 0: none. And its cylinder's
    // turn (.vr_rv_cyl, .vr_rv_cyl2: degrees about the bore, its model's +y towards +z; a float stat).
    STAT_QVR_REVOLVER,
    STAT_QVR_REVOLVER2,
    STAT_QVR_REVOLVERCYL,
    STAT_QVR_REVOLVERCYL2,
    STAT_QVR_HOLSTERCLIPSIZE0, // 6: each holster's weapon's own magazine size (QC VR_ClipSizeOf): its ammo screen's warning colour
    // The blade each hand holds in a body (vr_axestick.cpp, VR_HOLD_EMBED): its edict * 2 + 1 if by its handle; 0 none.
    // The hand is drawn on it (vr_view_hands.cpp embedDrawnHand).
    STAT_QVR_EMBEDOFF = STAT_QVR_HOLSTERCLIPSIZE0 + 6,
    STAT_QVR_EMBEDMAIN,
    // The hands whose gun's magazine is sliding out (QC .vr_mag_out, vr_reload.qc VR_Reload_MagOutStart; vr_view.cpp
    // magSlideStep): bit 0 the off hand, 1 the main. Cleared in the update that has the magazine loose.
    STAT_QVR_MAGOUT,
    // Flat-screen play's reload (QC vr_flatreload.qc .vr_flatrl; vr_flatreload.cpp): the hands whose gun is on its trip
    // to the hip holster and back, bit 0 the off hand, 1 the main. Set for the whole trip; cleared at its end or when
    // it is cancelled (the weapon changed). Bits 2 (off) and 3 (main): that hand's reload is in place, no trip drawn (a
    // gun stuck by its bayonet: the hand stays on it).
    STAT_QVR_FLATRELOAD,
    STAT_QVR_AMMOLAVA, // Rogue's lava nails, multi-rockets and plasma carried (QC .ammo_lava_nails, .ammo_multi_rockets, .ammo_plasma): the
    STAT_QVR_AMMOMULTI, // flat-screen visor's ammo grid (vr_gadget_visor.inc); 0 outside the mission pack
    STAT_QVR_AMMOPLASMA,
    // Flat-screen play's quick grenade (QC vr_flatgrenade.qc .vr_flatgren; vr_flatgrenade.cpp): its phase (1 the hand
    // to the pouch, 2 held, 3 armed, 4 wound up, 5 thrown: the follow-through; 0 none) + 8 when it is the main hand's.
    STAT_QVR_FLATGREN,
    // Flat-screen play's holster menu (QC vr_flatreload.qc .vr_flatrl_full; vr_flatholster.cpp): the hands whose UNLOAD is
    // greyed, their gun's rounds having no room in the reserve (that ammo full up), bit 0 the off hand, 1 the main; bits 2
    // and 3: that hand's weapon too big for a holster (QC WeaponIdToHolsterable: the menu's drag greys the holsters); bits 4
    // and 5: that hand's UNLOAD would move rounds now (the menu's and the weapon wheel's UNLOAD lit; either mode).
    STAT_QVR_FLATUNLOADFULL,
    // Dwell support: Dwell's powerups on the player (QC dwell/dw_items.qc DW_PowerupFrame, .vr_dw_hud): the seconds
    // left of Haste (bits 0-7), Berserk (8-15) and the Wetsuit (16-23), 0 not held; the wrist gadget's row and the flat
    // visor's (vr_gadget.cpp infoRows).
    STAT_QVR_DWPOWER,
    // The weapon props the hands drive (QC .vr_pfire_hud, vr_propfire.qc: a gun stuck in a body by its bayonet, the
    // Crystal Lance, held by the hand that fires them there): their weapon ids, the off hand's bits 0-7, the main's 8-15
    // (0 none). The hand itself is empty (STAT_QVR_WEAPON the fist); its HUD readouts follow the prop (flathud::hudWeapon),
    // whose clip is in STAT_QVR_WEAPONCLIP / 2 meanwhile (his flat note 2026-11-27: the ammo count went away).
    STAT_QVR_PROPHUD,
    // ammomags: a gun whose ammo follows the rounds loaded (two kinds; immersive reloading): the pouch's left half
    // shows its other kind (QC .vr_pouch_kind2: STAT_QVR_POUCHKIND's kind with its 8; 0 none, the whole pouch one kind)
    // and how many of that ammo are left (.vr_pouch_count2); the right half STAT_QVR_POUCHKIND's.
    STAT_QVR_POUCHKIND2,
    STAT_QVR_POUCHCOUNT2,
    // wpnstate3: each holster's heavy revolver with its cylinder swung out (its record's .wi_rv_open, vr_server.cpp
    // revolverRecordByte): 0x80 | its chambers with a shell in, from the one under the hammer; 0 shut or no revolver.
    // Drawn swung out where it is holstered (vr_view.cpp setupHolsterRevolvers), the live ones its clip.
    STAT_QVR_HOLSTERRV0,
    // mpsync (his item 9): the server's word on how this player moves, so a remote client poses its own player by it, not
    // by a guess from its own input (a crouch-walk at speed was taken for a slide): bit 0 sliding (slide::onServer),
    // bit 1 that slide off the ground (a ledge mid-slide). The host's client reads its server directly, the same state.
    STAT_QVR_MOVESTATE = STAT_QVR_HOLSTERRV0 + 6,
    // hubmode: in the hub, what its teleporter starts (the server's vr_activestartpaknameidx) + 1; 0 elsewhere. A co-op
    // guest's chosen pillar and Next Run panel (hubmark::chosen).
    STAT_QVR_HUBCHOICE,
    // guestpanels: in the hub of a network game, the choices its teleporter starts the run with (runsetup::packValues),
    // for a guest's Next Run panel; 0 elsewhere and from a server without it (beta 13: the panel then names no choice).
    // An older client keeps it and reads nothing of it.
    STAT_QVR_NEXTRUN,
    // The game's skill (the server's `skill`) + 1, for the flat level bar; 0 from a server without it. An older client
    // keeps it and reads nothing of it.
    STAT_QVR_SKILL,
    // fallenview: the camera a co-op arena's fallen player looks through till the wave is cleared (vr_fallencam.hpp):
    // 0 none, fallencam::freeCamera, that + a teammate's entity number; 0 from a server without it. An older client
    // keeps it and reads nothing of it.
    STAT_QVR_FALLEN,
    STAT_QVR_END
};
inline constexpr int foeGrabSameEnemy  = 1 << 2;
inline constexpr int moveStateSliding  = 1;
inline constexpr int moveStateAirborne = 2;
// Owner-only bits. Older peers ignore these, and never set them.
inline constexpr int moveStateGod      = 4;
inline constexpr int moveStateNoclip   = 8;
inline constexpr int moveStateNotarget = 16;
inline constexpr int moveStateFly      = 32;
inline constexpr int moveStateStamina  = 64; // infstamina (vr_fatigue.cpp)

inline constexpr int numHolsters = 6;

} // namespace qvr::protocol
