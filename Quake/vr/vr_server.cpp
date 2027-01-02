// vr_server.cpp -- server side of the Quake VR protocol extensions (see vr_protocol.hpp).

#include "vr_api_coopsave.h"
#include "vr_loadouts.hpp"
#include "vr_flail_pose.hpp"
#include "vr_alloccount.h"
#include "q_types.h"
#include "cvar_type.h"
#include <stdlib.h>
#include "vr_rigseq.hpp"
#include "vr_lagcomp.hpp"
#include "vr_disarmviz.hpp"
#include "vr_mem.hpp"
#include "vr_connection.hpp"
#include "vr_shared_world.hpp"
#include "vr_server_init.hpp"
#include "vr_fatigue.hpp"
#include "vr_axestick.hpp"
#include "vr_agarmor.hpp"
#include "vr_arenaxray.hpp"
#include "vr_attach.hpp"
#include "vr_humlook.hpp"
#include "vr_playercolour.hpp"
#include "vr_teleport_aim.hpp"
#include "vr_climbrope.hpp"
#include "vr_box3d.hpp"
#include "vr_heldpose.hpp"
#include "vr_clientworld.hpp"
#include "vr_hitmodel.hpp"
#include "vr_limbmodel.hpp"
#include "vr_hull.hpp"
#include "vr_climb.hpp"
#include "vr_bodycontact.hpp"
#include "vr_foegrab.hpp"
#include "vr_legsweep.hpp"
#include "vr_flatlegsweep.hpp"
#include "vr_flatpress.hpp"
#include "vr_cvars.hpp"
#include "vr_explosiondebris.hpp"
#include "vr_burn_server.hpp"
#include "vr_blastcarve.hpp"
#include "vr_carveperf.hpp"
#include "vr_carvesupport.hpp"
#include "vr_drill.hpp"
#include "vr_geomod_net.hpp"
#include "vr_shootlights.hpp"
#include "vr_geomoddoors.hpp"
#include "vr_geomod_water.hpp"
#include "vr_ledges.hpp"
#include "vr_meleeshow.hpp"
#include "vr_mapcheck.hpp"
#include "vr_mapcheck_files.hpp"
#include "vr_coopmarkers.hpp"
#include "vr_move.hpp"
#include "vr_moveguard.hpp"
#include "vr_mpavatar.hpp"
#include "vr_mpavatar_cal.hpp"
#include "vr_player_dimensions.hpp"
#include "Zancle/Base/IsFinite.hpp"
#include "vr_voicerelay.hpp"
#include "vr_physsound.hpp"
#include "vr_footsteps.hpp"
#include "vr_goresound.hpp"
#include "vr_clientprefs.hpp"
#include "vr_toolgun_server.hpp"
#include <glm/vec3.hpp>
#include <glm/geometric.hpp>
#include "q_limits.h"
#include "q_items.h"
#include "sys.h"
#include "strl_fn.h"
#include "common.h"
#include "mathlib.h"
#include "protocol.h"
#include "vr_move_impulses.hpp"
#include "net.h"
#include "cmd.h"
#include "pr_comp.h"
#include "progs.h"
#include "vr_entclass.hpp"
#include "server.h"
#include "console.h"
#include "vr_wav.h"
#include "gl_model.h"
#include "host.h"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Math/Ceil.hpp"
#include "Zancle/String/String.hpp"
#include "vr_edictindex.hpp"
#include "vr_progs.hpp"
#include "vr_debris.hpp"
#include "vr_protocol.hpp"
#include "vr_effect_order_server.hpp"
#include "Zancle/Base/Memmove.hpp"
#include "vr_netquat.hpp"
#include "vr_cheats_scene.hpp"
#include "vr_adtank_hosted.hpp"
#include "vr_playerhit.hpp"
#include "vr_server.hpp"
#include "vr_serverrules.hpp"
#include "vr_tracy.h"
#include "vr_shock.hpp"
#include "vr_units.hpp"
#include "vr_units_bot.hpp"
#include "vr_held_place.hpp"
#include "vr_portals.hpp"
#include "vr_local_motion.hpp"
#include "vr_posture_queries.hpp"
#include "vr_testkit.hpp"
#include "vr_tips.hpp"
#include "vr_worldtext.hpp"
#include "vr_slide.hpp"

#include "Zancle/Base/GetArraySize.hpp"
#include "Zancle/Base/Memcmp.hpp"
#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Algorithm/Erase.hpp"
#include "Zancle/Algorithm/Find.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strlen.hpp"
#include "Zancle/Container/InPlaceVector.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Round.hpp"
#include "Zancle/Vocabulary/Optional.hpp"
#include "vr_api_core.h"
#include "vr_api_host.h"
#include "vr_api_runtime.h"
#include "vr_api_proto.h"
#include "vr_ladders.hpp"
#include "vr_brushes.hpp"
#include "vr_permanent.hpp"
#include "vr_api_phys.h"
#include "vr_api_content.h"
#include "vr_svstatus.hpp"
#include "vr_hubchoice.hpp"
#include "vr_runsetup.hpp"
#include "cvars/vr_cvars_misc_a.hpp"
#include "vr_netmove_server.hpp"
#include "vr_predict_server.hpp"
#include "vr_netsnap_server.hpp"
#include "vr_netragdoll.hpp"


extern "C" cvar_t sv_perf_off; // world.c (questopt5: the speed-ups off by bit, for A/B)

using namespace qvr;
using namespace qvr::progs;
using namespace qvr::protocol;

qvr::ServerCtx::ServerCtx() : world{sv.worldmodel}, mapName{sv.name}, time{sv.qcvm.time}
{
}

namespace
{

// Per client: the VR bits in effect during the previous server frame, and those received
// in moves this frame (current state only; see VrBits0 in vr_client.cpp).
struct ClientBits
{
    int previousFrame{0};
    int received{0};
    int moves{0};  // moves read since the server's last frame (VR_MoveMerges): after the first, their bits are ORed
    int merged{0}; // moves merged since he connected (server::mergedMoves)
    MoveImpulses impulses{};
    int          impulsesRun{0}; // ... and those given since he connected (server::impulsesRun)
};

seat::PerConnection<ClientBits, seat::Replication::Authoritative> clientBits{"clientBits"};

// Per client: the latest VR move (see server::clientMove).
struct ClientMove
{
    bool      valid{false};
    VrMove    move;
    glm::vec3 base{0.f}; // the player origin the hand fields are placed from (see rebaseHands)
    float     remoteHeight{-1.f};
};
static_assert(ClientMove{true, {}, {}}.remoteHeight == -1.f, "A fresh move must clear the previous height");
seat::PerConnection<ClientMove, seat::Replication::Authoritative> clientMoves{"clientMoves"};

// (B28) Per client slot: a guest's say, say_team and tell flood guard (QuakeWorld's fp_messages: more than talkBurst
// messages in talkWindow seconds silences him for talkSilence; realtime): his last messages' times, a ring
constexpr int    talkBurst   = 4;
constexpr double talkWindow  = 8.0;
constexpr double talkSilence = 10.0;
struct TalkGuard
{
    double times[talkBurst]{};
    int    next{0};
    int    count{0};
    double silentUntil{0.0};
};
seat::PerConnection<TalkGuard, seat::Replication::Authoritative> talkGuards{"talkGuards"};

// Per client slot: his string commands' budget (VR_ClientCommandBudget; realtime). Each command takes one, cmdRate come
// back a second, at most cmdBurst saved up: a client's own reliable state (his fists' vr_rig chunks, his palm frames,
// preferences, avatar calibration, held poses, grab spots: each sent when it changes, the first all at once as he
// spawns) stays far under it; a flood of them (vr_avatarcal is passed on to every client, reliably), of name or colour
// changes or of the harness's test shots is dropped past it (review 2026-11-18, finding 9; MP_PLAN B29).
constexpr double cmdBurst     = 64.0;
constexpr double cmdRate      = 32.0;
constexpr double cmdNoteEvery = 1.0; // s: the server's console told at most this often a client
struct CommandBudget
{
    double tokens{-1.0}; // (-1: full, a new player)
    double last{0.0};
    double least{cmdBurst}; // the fewest left after a command (how near his own state came: vr_mp_status)
    int    used{0}, dropped{0};
    double noteAt{0.0};
};
seat::PerConnection<CommandBudget, seat::Replication::Authoritative> commandBudgets{"commandBudgets"};

// Per client slot: its avatar as last sent (writeAvatars: an unchanged one waits for its keyframe); and the counts.
constexpr int avatarMaxBytes = 520; // (2 + 2 + 1 + 12 + 8 + 2 * 47 + 8 + 2 * 7 holds + 3 + 6 * 16 holsters + 1 = 241;
                                    // the guns' looks and the torch 2 * 12 + 12 + 19: 296; the worn gear 4 + 11 * 17 +
                                    // 2 (the ammo pouch's rounds): 489 at most)
struct AvatarSent
{
    byte bytes[avatarMaxBytes]{};
    int  size{0};
    int  unsent{0}; // frames since it was last sent
};
seat::PerConnection<AvatarSent, seat::Replication::Authoritative> avatarsSent{"avatarsSent"};
struct AvatarStats
{
    int       sent{0}, skipped{0};
    long long bytes{0};
};
AvatarStats avatarStats;

[[nodiscard]] ClientMove* clientMoveOf(const edict_t* player)
{
    const int client = progs::clientSlot(player);
    if (client < 0 || client >= MAX_SCOREBOARD)
    {
        return nullptr;
    }
    ClientMove& m = clientMoves.get(client);
    return m.valid ? &m : nullptr;
}

// The reliable message buffer of the client `player` is, or nullptr for an inactive one.
[[nodiscard]] sizebuf_t* clientMessage(edict_t* player)
{
    const int client = progs::clientSlot(player);
    if (client < 0 || !svs.clients[client].active)
    {
        return nullptr;
    }
    return &svs.clients[client].message;
}

// The move's teleport bit (vr_client.cpp's VRBITS0_TELEPORTING: the spot in VrMove::teleportTarget).
constexpr int vrBitsTeleporting = 1 << 0;

// vrbits0 pairs a "current" bit with the "previous" bit just above it.
constexpr int currentBitsMask = (1 << 1) | (1 << 3) | (1 << 6) | (1 << 8) | (1 << 10) | (1 << 12);

[[nodiscard]] int withPreviousBits(int current, int previousFrame)
{
    return current | ((previousFrame & currentBitsMask) << 1);
}

template <int N>
[[nodiscard]] int precacheCount(const char* const (&list)[N])
{
    int count = 0;
    while (count < N && list[count])
    {
        count++;
    }
    return count;
}

// A late precache is also repeated at the head of each client's datagrams for a moment (VR_WriteRecentPrecaches): the
// datagram is sent before the reliable message (and a reliable one waits for the last one's ack), so the entity made in
// the same frame, with the new model, or the sound started on it would reach the client before the name and be lost (a
// model drawn as nothing until its next update; the sound never heard). The repeats are harmless (the client knows it).
struct RecentPrecache
{
    int         subcmd{0};
    int         index{0};
    const char* name{nullptr};
    double      until{0.0}; // (the server's time)
};
constexpr double recentPrecacheTime = 0.5;
// Names already sent in serverinfo or a broadcast, and the short unreliable replay window.
struct KnownPrecaches
{
    int                                   models{};
    int                                   sounds{};
    za::InPlaceVector<RecentPrecache, 64> recent;
};
seat::SharedWorld<KnownPrecaches, seat::Replication::Authoritative> precaches{"broadcast precaches"};

template <int N>
void broadcastNewPrecaches(const char* const (&list)[N], int& known, int subcmd)
{
    auto&     recentPrecaches = precaches.get().recent;
    const int count           = precacheCount(list);
    for (; known < count; known++)
    {
        MSG_WriteByte(&sv.reliable_datagram, svc_quakevr);
        MSG_WriteByte(&sv.reliable_datagram, subcmd);
        MSG_WriteShort(&sv.reliable_datagram, known);
        MSG_WriteString(&sv.reliable_datagram, list[known]);
        if (recentPrecaches.size() == recentPrecaches.capacity())
        {
            recentPrecaches.erase(recentPrecaches.begin()); // (the oldest: its reliable copy is on its way)
        }
        recentPrecaches.pushBack(RecentPrecache{subcmd, known, list[known], qcvm->time + recentPrecacheTime});
    }
}

[[nodiscard]] bool vrProtocol()
{
    return (sv.protocolflags & PRFL_QUAKEVR) != 0;
}

// The same six QC fields supply a player's own stats, remote gun details and a bot's inventory.
struct HolsterFields
{
    explicit HolsterFields(const FieldOffsets& f) :
        model{f.holsterweaponmodel0,
              f.holsterweaponmodel1,
              f.holsterweaponmodel2,
              f.holsterweaponmodel3,
              f.holsterweaponmodel4,
              f.holsterweaponmodel5},
        flags{f.holsterweaponflags0,
              f.holsterweaponflags1,
              f.holsterweaponflags2,
              f.holsterweaponflags3,
              f.holsterweaponflags4,
              f.holsterweaponflags5},
        inst{f.holsterweaponinst0,
             f.holsterweaponinst1,
             f.holsterweaponinst2,
             f.holsterweaponinst3,
             f.holsterweaponinst4,
             f.holsterweaponinst5}
    {
    }
    int model[numHolsters], flags[numHolsters], inst[numHolsters];
};

[[nodiscard]] int modelIndexOfField(edict_t* ent, int ofs)
{
    if (ofs < 0 || !fieldInt(ent, ofs))
    {
        return 0;
    }

    return SV_ModelIndex(PR_GetString(fieldInt(ent, ofs)));
}

// ----------------------------------------------------------------------------
// The weapons' records (QC vr_weaponinst.qc): each weapon is an entity of its own (no model) with its id (.wi_uid) and
// its magazine (.wi_clip), which the hand, the holster or the prop that has the weapon refers to (.weaponinst,
// .weaponinst2, .holsterweaponinst0..5). Moving a weapon moves the reference; a record nothing refers to at the end of
// a frame (the weapon gone: discarded, replaced, its prop removed) is freed here, and the clients told its id is gone
// (QVR_SVC_WEAPONGONE: its blood forgotten, vr_wounds.cpp).


// The record `ent`'s field `refOfs` refers to, or null.
[[nodiscard]] edict_t* weaponInst(edict_t* ent, int refOfs)
{
    if (refOfs < 0 || fields().wi_uid < 0)
    {
        return nullptr;
    }
    const int v = fieldInt(ent, refOfs);
    if (v <= 0)
    {
        return nullptr;
    }
    edict_t* r = PROG_TO_EDICT(v);
    return r->free ? nullptr : r;
}

[[nodiscard]] int weaponUid(edict_t* inst)
{
    return inst ? static_cast<int>(fieldFloat(inst, fields().wi_uid)) : 0;
}

// What a game function (id, record) answers of weapon `wid` whose record is `inst`, as a whole number.
[[nodiscard]] int askOfWeapon(func_t fn, float wid, edict_t* inst)
{
    qcvm_t* old = nullptr;
    PR_PushQCVM(&sv.qcvm, &old);
    G_FLOAT(OFS_PARM0) = wid;
    G_INT(OFS_PARM1)   = inst ? EDICT_TO_PROG(inst) : 0;
    PR_ExecuteProgram(fn);
    const int answer = static_cast<int>(G_FLOAT(OFS_RETURN));
    PR_PopQCVM(old);
    return answer;
}

// The reloading mode a player's client draws by (STAT_QVR_RELOADMODE): the highest of any gun's, a flat player's the hips'.
[[nodiscard]] int shownReloadMode(bool flat)
{
    const int best = reloadModeBest();
    return flat && best != 0 ? 2 : best;
}

// Whether weapon `wid` (its record `inst`) fires from the reserve while other guns have clips: its own mode Off
// (vr_reload_mode_<gun>), or the global one it follows. Not one that never reloads (its clip is its only ammo).
[[nodiscard]] bool gunReloadOff(float wid, edict_t* inst)
{
    const Bindings& b = bindings();
    return b.SupportsReload && b.ReloadModeOfInst && wid > 0.f && reloadSomeOff() &&
           askOfWeapon(b.SupportsReload, wid, inst) != 0 && askOfWeapon(b.ReloadModeOfInst, wid, inst) == 0;
}

// The magazine size of weapon `wid` whose record is `inst` (QC VR_ClipSizeOf: the kind's own, the Widowmaker's tube), 0
// when unknown: every gun's, held or not, for its ammo screen's warning colour.
// 0 too for a gun that doesn't reload while others do (gunReloadOff): the clients show it no clip.
[[nodiscard]] int clipSizeOf(float wid, edict_t* inst)
{
    const func_t fn = bindings().ClipSizeOf;
    if (!fn || wid <= 0.f || !sv.active || gunReloadOff(wid, inst))
    {
        return 0;
    }
    return za::clamp(askOfWeapon(fn, wid, inst), 0, 255);
}

// Whether the run refuses `ent` (QC VR_Run_RefusesEnt; Melee Only: a gun, ammunition, a backpack with rounds): no loot
// beam. Asked only while a mutator that refuses things is on (Melee Only, the only one): no VM call per entity otherwise.
[[nodiscard]] bool runRefuses(edict_t* ent)
{
    const func_t fn = bindings().RunRefusesEnt;
    if (!fn || !sv.active || vr_run_meleeonly.value == 0.f)
    {
        return false;
    }
    progs::ServerVm vm;
    G_INT(OFS_PARM0) = EDICT_TO_PROG(ent);
    PR_ExecuteProgram(fn);
    return G_FLOAT(OFS_RETURN) != 0.f;
}

// questopt5: per record edict, the edict that referred to it at the last whole sweep (0: none known)
seat::SharedWorld<za::Vector<int>, seat::Replication::Authoritative> referrers{"instance referrers"};

// Whether every record still has the referrer the last whole sweep found for it, referring to it now: then the whole
// sweep would free nothing, and is skipped. It reads each edict's head and its record id (one line of its fields) and
// each record's referrer, where the whole sweep reads ten fields of every edict, four lines far apart (AD's big maps:
// thousands of 17 KB edicts, a cache and TLB miss each). Any record without that is left to the whole sweep (a record
// new since, a referrer freed or changed): the same records freed, the same frame.
[[nodiscard]] bool weaponInstsKept(const int* refs, int nrefs, int count)
{
    const auto&         instReferrer = referrers.get();
    const FieldOffsets& f            = fields();
    // (questopt5-17: through the edicts with .wi_uid not 0, the edict index's, rather than a read of every edict's;
    // sv_perf_off 4096: the walk)
    const bool walk = static_cast<int>(sv_perf_off.value) & 4096;
    for (int i = walk ? 1 : qvr::edictindex::nextNonzero(0, f.wi_uid); i > 0 && i < count;
         i     = walk ? i + 1 : qvr::edictindex::nextNonzero(i, f.wi_uid))
    {
        edict_t* e = EDICT_NUM(i);
        if (e->free || fieldFloat(e, f.wi_uid) <= 0.f)
        {
            continue;
        }
        const int ref = i < static_cast<int>(instReferrer.size()) ? instReferrer[static_cast<za::SizeT>(i)] : 0;
        if (ref <= 0 || ref >= count || EDICT_NUM(ref)->free)
        {
            return false;
        }
        bool refers = false;
        for (int k = 0; k < nrefs && !refers; k++)
        {
            edict_t* r = weaponInst(EDICT_NUM(ref), refs[k]);
            refers     = r && NUM_FOR_EDICT(r) == i;
        }
        if (!refers)
        {
            return false;
        }
    }
    return true;
}

// Weapon UIDs survive delays. Never use this for recycling edict numbers: a late
// clear could wipe out the next occupant. The world reset drops outstanding UIDs.
class WeaponRemovals
{
    za::InPlaceVector<int, 256> pending;

    static bool write(sizebuf_t& msg, int uid)
    {
        if (msg.maxsize - msg.cursize < 6)
        {
            return false;
        }
        MSG_WriteByte(&msg, svc_quakevr);
        MSG_WriteByte(&msg, QVR_SVC_WEAPONGONE);
        MSG_WriteLong(&msg, uid);
        return true;
    }

public:
    [[nodiscard]] bool submit(sizebuf_t& msg, int uid)
    {
        if (pending.empty() && write(msg, uid))
        {
            return true;
        }
        // Even a full retry costs at most 1.5 KiB of the next frame's broadcast.
        if (pending.size() == pending.capacity())
        {
            return false; // leave the record for the next sweep
        }
        pending.pushBack(uid);
        return true;
    }

    void retry(sizebuf_t& msg)
    {
        za::SizeT sent = 0;
        while (sent < pending.size() && write(msg, pending[sent]))
        {
            ++sent;
        }
        if (sent)
        {
            pending.erase(pending.begin(), pending.begin() + static_cast<za::PtrDiffT>(sent));
        }
    }
};

void sweepWeaponInsts(WeaponRemovals& removals)
{
    const FieldOffsets& f = fields();
    if (!bindings().isVrProgs || f.wi_uid < 0 || f.weaponinst < 0 || !sv.active)
    {
        return;
    }
    // (a record's wi_attach_inst: the dagger on a gun as its bayonet, its own record kept for when it comes off; an
    // armed grunt's vr_ag_main_inst: its own gun stowed behind its flare gun. Freed while stowed, its edict was taken
    // again by whatever spawned next, and the gun dropped later had that for its record: embedbay, his 2026-11-29
    // quicksave's nailgun on a toolgun dagger's spawner, its dagger bayonet not drawn)
    const int refs[] = {f.weaponinst,
                        f.weaponinst2,
                        f.holsterweaponinst0,
                        f.holsterweaponinst1,
                        f.holsterweaponinst2,
                        f.holsterweaponinst3,
                        f.holsterweaponinst4,
                        f.holsterweaponinst5,
                        f.wi_attach_inst,
                        f.vr_ag_main_inst,
                        f.vr_flattg_inst}; // (ammosync: the weapon the flat toolgun keeps while out; freed, the shotgun
                                           // came back from F7 with a freed record: 0 rounds, no reload, no shot)
    const int count = qcvm->num_edicts;
    if (!(static_cast<int>(sv_perf_off.value) & 4) && weaponInstsKept(refs, static_cast<int>(za::getArraySize(refs)), count))
    {
        return;
    }
    auto& instReferrer = referrers.get();
    instReferrer.clear();
    instReferrer.resize(static_cast<za::SizeT>(count), 0);
    for (int i = 1; i < count; i++)
    {
        edict_t* e = EDICT_NUM(i);
        if (e->free)
        {
            continue;
        }
        for (const int ofs : refs)
        {
            if (edict_t* r = weaponInst(e, ofs))
            {
                const int n = NUM_FOR_EDICT(r);
                if (n > 0 && n < count)
                {
                    instReferrer[static_cast<za::SizeT>(n)] = i;
                }
            }
        }
    }
    for (int i = 1; i < count; i++)
    {
        edict_t*    e   = EDICT_NUM(i);
        const float uid = e->free ? 0.f : fieldFloat(e, f.wi_uid);
        if (uid <= 0.f || instReferrer[static_cast<za::SizeT>(i)] != 0)
        {
            continue;
        }
        if (vrProtocol() && !removals.submit(sv.reliable_datagram, static_cast<int>(uid)))
        {
            // No referrer: weaponInstsKept will force a retry even if nothing else changes.
            Con_DPrintf("weapon removal backlog full, retrying next frame\n");
            return;
        }
        Con_DPrintf("weapon #%d gone (its record %d freed: nothing has it)\n", static_cast<int>(uid), i);
        ED_Free(e);
    }
}

// The unreliable broadcast's room (sv.datagram; archive/ROUND21.md, "A full broadcast drops whole messages").
//
// sv.datagram (particles, sounds, temp entities, QuakeC's MSG_BROADCAST writes, the VR events) goes to each client
// after its entities. The engine's writers check its room and skip a message that does not fit; QuakeC's writes could
// not, and a frame of many shotgun pellets (TE_GUNSHOT each) overflowed it into a Host_Error. A message cut short
// garbles the rest of the stream, so its message boundaries are kept: the start of each QuakeC run from the engine (not
// one nested in a builtin), each point where QuakeC writes after the engine has (the engine writes whole messages, and
// only between QuakeC's: one in the middle of QuakeC's would garble it anyway), and the end of each temp entity QuakeC
// writes from a boundary (their lengths are the client's, CL_ParseTEnt; a run of TE_GUNSHOTs has no other boundaries;
// another message QuakeC writes leaves the next boundary to the others). A QuakeC write that does not fit
// takes the buffer back to the last boundary, and QuakeC's broadcast writes then go nowhere until the next one. A
// client's datagram takes the longest part of it that ends on a boundary and fits after its entities (it was all of it
// or none).
// (B13c) A remote client's share of the broadcast of the frames he got no datagram (vr_net_sendhz), for his next one.
struct HeldBroadcast
{
    za::Vector<int>     missingRopes; // initial shapes still owed on this connection
    za::U8              data[DATAGRAM_MTU]{};
    int                 size{0};
    za::Vector<za::U16> ends; // cumulative ends of complete messages or opaque groups
    za::Vector<int> flashes; // the entities that flashed (EF_MUZZLEFLASH, a frame long) in those frames: VR_HeldFlashes
};
seat::PerConnection<HeldBroadcast, seat::Replication::Authoritative> heldBroadcast{"heldBroadcast"};
struct HeldCounts
{
    za::U64 held{0}, dropped{0}; // (vr_net_broadcast_report)
};
HeldCounts heldCounts;

struct TracerBatch
{
    int   ent{0};
    int   hand{255};
    float from[3]{};
    float to[32][3]{};
    int   count{0};
};

struct BroadcastRoom
{
    static constexpr int maxMarks = 1024; // full: every other one is dropped (spread evenly, the last kept)

    int marks[maxMarks]; // ascending boundaries past 0 (0 and the end at sending are boundaries too)
    int numMarks;
    int qcEnd;  // where QuakeC's last write ended (-1: none since the last boundary QuakeC's run made)
    int dropAt; // >= 0: QuakeC's writes go to the sink while sv.datagram stays this long (-1: they go to it)
    int msgAt;  // where QuakeC's message being written began, at a boundary (-1: not known)

    sizebuf_t sink; // a dropped write's bytes (cleared before each)
    byte      sinkBuf[MAX_DATAGRAM];

    // vr_debug_net: this frame's
    int qcDropped; // bytes QuakeC wrote that went nowhere (and those taken back)
    int qcDrops;   // times QuakeC's writes overflowed
    int unsent;    // bytes a client's datagram had no room for (each client's)
    int entities;  // the most a client's datagram had before it (svc_time, the client's data, the entities)
    // ... and the most in the second
    double since;
    int    peakSize, peakReliable, peakEntities;

    // Whole messages the engine's console commands broadcast (vr_physics_blast's explosion: server::queueBroadcast). A
    // command runs before the server frame, whose SV_ClearDatagram would drop what it wrote; they open the next frame's.
    static constexpr int maxQueued = 16;
    byte                 queued[512];
    int                  queuedEnds[maxQueued]; // each message's end in queued
    int                  numQueued;
};


// Messages about one entity (an armed humanoid's pose, QVR_SVC_ARMPOSE: server::scopedBegin) this frame, written after the
// broadcast into the datagram of each client whose entity update carried that entity (its PVS: VR_NoteEntityInSight)
// instead of into every client's (they were about 1.2 KB of each 1.4 KB datagram on e1m1, wherever the client was:
// MP_PLAN.md, B2). The loopback client (single player, a listen host) gets them all, as before.
struct ScopedRoom
{
    static constexpr int maxMsgs = 1024;
    static constexpr int msgRoom = 256; // a message's most (a pose with every block is about 150 B)

    sizebuf_t room;
    byte      roomBuf[48 * 1024];
    sizebuf_t sink; // a message with no room left: dropped (as a full broadcast drops one)
    byte      sinkBuf[msgRoom];
    byte poseJoin[4 * msgRoom]; // an entity's poses of one frame as one snapshot record (VR_SnapEnd; one, as a rule)
    int  ents[maxMsgs];
    int  ends[maxMsgs]; // each message's end in roomBuf (the first begins at 0)
    int kinds[maxMsgs]; // ScopedKind: an avatar goes in a snapshot client's snapshot (B7b), an unchanged one to no other
    int numMsgs;
    // One forward chain per posed edict, in emission order. Only touched
    // tails are reset, so grouping costs one pass over messages, once per tick.
    int             firstPose[maxMsgs], nextPose[maxMsgs];
    int             poseCount{}, grouped{-1};
    za::Vector<int> tail;
    void            groupPoses()
    {
        if (grouped == numMsgs)
            return;
        grouped   = numMsgs;
        poseCount = 0;
        for (int i = 0; i < numMsgs; ++i)
        {
            const int e = ents[i];
            if (kinds[i] != qvr::server::scopedOther || e < 0 || e >= static_cast<int>(tail.size()))
                continue;
            int& last = tail[static_cast<za::SizeT>(e)];
            if (last < 0)
                firstPose[poseCount++] = i;
            else
                nextPose[last] = i;
            nextPose[i] = -1;
            last        = i;
        }
        for (int k = 0; k < poseCount; ++k)
            tail[static_cast<za::SizeT>(ents[firstPose[k]])] = -1;
    }
    int openEnt; // the message being written: its entity (-1: none)

    // the entities the client being sent to has in sight: seen[e] == stamp (one stamp a client's datagram)
    za::Vector<int> seen;
    za::Vector<int> visible; // ascending PVS walk, only for ragdoll snapshots
    bool            collectVisible{};
    int             stamp;
    int             dropped; // messages with no room this frame (vr_debug_net)
};


// Keep whole reliable operations in issue order, even when a smaller one
// could fit ahead of the first deferred operation. Allocate only on overflow.
struct WholeMessages
{
    int head{};
    int firstPart{};
    int remaining() const
    {
        return static_cast<int>(data.size()) - head;
    }
    void compact()
    {
        if (head == 0 || head < remaining())
            return;
        data.erase(data.data(), data.data() + head);
        ends.erase(ends.data(), ends.data() + firstPart);
        for (int& end : ends)
            end -= head;
        head = firstPart = 0;
    }
    za::Vector<za::U8> data; // whole messages, oldest first
    za::Vector<int>    ends; // the end of each frame's part in data, ascending (each a message boundary)

    void append(const sizebuf_t& op)
    {
        compact();
        data.insert(data.end(), op.data, op.data + op.cursize);
        ends.pushBack(static_cast<int>(data.size()));
    }
    int prefix(int room, int& parts) const
    {
        int n = 0;
        parts = firstPart;
        while (parts < static_cast<int>(ends.size()) && ends[parts] - head <= room)
            n = ends[parts++] - head;
        return n;
    }

    void submit(sizebuf_t& out, const sizebuf_t& op)
    {
        if (!remaining() && op.cursize <= out.maxsize - out.cursize)
        {
            SZ_Write(&out, op.data, op.cursize);
            return;
        }
        if (remaining() + op.cursize > 4 * 1024 * 1024)
            Host_Error("Ordered effects exceeded reliable backlog");
        append(op);
    }

    void flush(sizebuf_t& out)
    {
        if (!remaining())
            return;
        int       parts;
        const int n = prefix(za::min(out.maxsize - out.cursize, MAX_MSGLEN / 2), parts);
        if (!n)
            return;
        SZ_Write(&out, data.data() + head, n);
        head += n;
        firstPart = parts;
        compact();
    }
};

// Framing, per-entity messages and tracers are assembled once for the world before recipient filtering.
struct DatagramBuffers
{
    BroadcastRoom  broadcastRoom;
    ScopedRoom     scopedRoom;
    TracerBatch    tracerBatch;
    WeaponRemovals weaponRemovals;
    WholeMessages  ordered;
    effects::Slots effects;
};
seat::SharedWorld<DatagramBuffers, seat::Replication::Authoritative> datagrams{"broadcast buffers"};

[[nodiscard]] int coordBytes()
{
    byte      bytes[8];
    sizebuf_t probe{};
    probe.data    = bytes;
    probe.maxsize = sizeof(bytes);
    MSG_WriteCoord(&probe, 0.f, sv.protocolflags);
    return probe.cursize;
}

// The length of the temp entity QuakeC began at `at`, as CL_ParseTEnt reads it (0: not one, not known, or its type not
// written yet).
[[nodiscard]] int tempEntityLength(int at, int coord = coordBytes())
{
    if (sv.datagram.cursize - at < 2 || sv.datagram.data[at] != svc_temp_entity)
    {
        return 0;
    }
    switch (sv.datagram.data[at + 1])
    {
        case TE_SPIKE:
        case TE_SUPERSPIKE:
        case TE_GUNSHOT:
        case TE_EXPLOSION:
        case TE_TAREXPLOSION:
        case TE_WIZSPIKE:
        case TE_KNIGHTSPIKE:
        case TE_LAVASPLASH:
        case TE_TELEPORT:
            return 2 + 3 * coord; // where
        case TE_EXPLOSION2:
            return 2 + 3 * coord + 2; // where, the colours
        case TE_LIGHTNING1:
        case TE_LIGHTNING2:
        case TE_LIGHTNING3:
        case TE_BEAM: // the entity (and Quake VR's beam id: VR_ParseBeamEntity), from, to
            return 2 + 2 + ((sv.protocolflags & PRFL_QUAKEVR_PROGS) ? 1 : 0) + 6 * coord;
        default:
            return 0;
    }
}

// A whole temp entity QuakeC wrote at `at`: an explosion's (TE_EXPLOSION, TE_EXPLOSION2, TE_TAREXPLOSION) launches its
// chunks at the frame's end (vr_explosiondebris.cpp), where the client draws it.
void noteExplosion(const qvr::ServerCtx& ctx, int at)
{
    const byte type = sv.datagram.data[at + 1];
    if (type != TE_EXPLOSION && type != TE_EXPLOSION2 && type != TE_TAREXPLOSION)
    {
        return;
    }
    const byte* p   = sv.datagram.data + at + 2;
    const auto  i16 = [](const byte* q) { return static_cast<za::I16>(q[0] | (q[1] << 8)); };
    const auto  i32 = [](const byte* q)
    {
        return static_cast<za::I32>(static_cast<za::U32>(q[0]) | (static_cast<za::U32>(q[1]) << 8) |
                                    (static_cast<za::U32>(q[2]) << 16) | (static_cast<za::U32>(q[3]) << 24));
    };
    glm::vec3 org{0.f};
    for (int k = 0; k < 3; k++)
    {
        // As MSG_ReadCoord reads it (common.c), in the server's protocol.
        if (sv.protocolflags & PRFL_FLOATCOORD)
        {
            const za::I32 bits = i32(p);
            float         f;
            ZA_MEMCPY(&f, &bits, sizeof(f));
            org[k] = f;
            p += 4;
        }
        else if (sv.protocolflags & PRFL_INT32COORD)
        {
            org[k] = static_cast<float>(i32(p)) * (1.f / 16.f);
            p += 4;
        }
        else if (sv.protocolflags & PRFL_24BITCOORD)
        {
            org[k] = static_cast<float>(i16(p)) + static_cast<float>(p[2]) * (1.f / 255.f);
            p += 3;
        }
        else
        {
            org[k] = static_cast<float>(i16(p)) * (1.f / 8.f);
            p += 2;
        }
    }
    if (type != TE_TAREXPLOSION)
        qvr::burnfx::serverSource(ctx, org, qvr::burnfx::Source::Blast);
    qvr::explosiondebris::noteBroadcast(org);
}

void broadcastMark(int at)
{
    BroadcastRoom& b = datagrams.get().broadcastRoom;
    b.msgAt          = at;
    if (at <= 0 || (b.numMarks > 0 && b.marks[b.numMarks - 1] >= at))
    {
        return;
    }
    if (b.numMarks == BroadcastRoom::maxMarks)
    {
        for (int i = 0; i < BroadcastRoom::maxMarks / 2; i++)
        {
            b.marks[i] = b.marks[2 * i + 1];
        }
        b.numMarks = BroadcastRoom::maxMarks / 2;
    }
    b.marks[b.numMarks++] = at;
}

// ----------------------------------------------------------------------------
// The looping sounds the server started (a sample with a cue point: the chainsaw's idle, run and cut, a flamethrower's,
// a fire's crackle): kept per entity and channel, so that what ends one is never lost and none plays on after its
// entity (his note vrtesthall_2026-11-16_00-47-47: a knight's chainsaw idling for ever after it died). A sound that
// replaces a loop (misc/null.wav, the stall) goes with the reliable messages (the broadcast's sounds are dropped when it
// is full: a big fight's); an entity freed with a loop on it has the loop stopped (VR_SoundLoopsFreed), reliably too.
struct SoundLoops
{
    za::Vector<za::U16> pending;
    int                 pendingEntities{0};
    za::Vector<za::U16> mask; // per entity number: its channels playing a loop (a bit each, 0 .. SND_MAX_CHANNEL)
    za::Vector<int> stopFrame; // per entity number: host_framecount of its last silence (a sound after it then: reliable)
    za::Vector<signed char> isLoop;         // per sound number: -1 not read yet, 0, 1 (this map's)
    const qmodel_t*         world{nullptr}; // the map they are of (a new one: all forgotten)
    char                    map[64]{};
    qvr::testkit::Tally     tally; // vr_snd_loops check's
};
SoundLoops soundLoops;

void soundLoopsFor()
{
    SoundLoops& s = soundLoops;
    if (s.world != sv.worldmodel || ZA_STRCMP(s.map, sv.name) != 0)
    {
        s.world = sv.worldmodel;
        q_strlcpy(s.map, sv.name, sizeof(s.map));
        s.mask.clear();
        s.pending.clear();
        s.pendingEntities = 0;
        s.stopFrame.clear();
        s.isLoop.clear();
    }
    const auto edicts = static_cast<za::SizeT>(za::max(qcvm->max_edicts, 1));
    if (s.mask.size() < edicts)
    {
        s.mask.resize(edicts, 0);
        s.pending.resize(edicts, 0);
        s.stopFrame.resize(edicts, -1);
    }
    if (s.isLoop.size() < static_cast<za::SizeT>(MAX_SOUNDS))
    {
        s.isLoop.resize(static_cast<za::SizeT>(MAX_SOUNDS), -1);
    }
}

// Whether precached sound `num` loops (its file has a cue point: GetWavinfo's loopstart), read once a map.
bool soundLoops_(int num)
{
    signed char& known = soundLoops.isLoop[static_cast<za::SizeT>(num)];
    if (known < 0)
    {
        known               = 0;
        unsigned int pathId = 0;
        if (byte* data = COM_LoadMallocFile(va("sound/%s", sv.sound_precache[num]), &pathId))
        {
            if (com_filesize > 0 && com_filesize <= 0x7fffffff)
            {
                const auto info = GetWavinfo(sv.sound_precache[num], data, static_cast<int>(com_filesize));
                known           = info.samples > 0 && info.loopstart >= 0 ? 1 : 0;
            }
            VR_HeapFree(data);
        }
    }
    return known > 0;
}

// vr_snd_loops: the loops playing, by the server's account. `vr_snd_loops check <label> [most] [least]`: PASS when
// `least` (0) to `most` (0) play (tallied); `vr_snd_loops end <name>`: "<name>: N passed, M failed" (the tests'
// verdict). `vr_snd_loops client` and `vr_snd_loops clientcheck <label> [most] [least]`: the same of the loops this
// client plays (its sound on: the tests' -Sound; a remote client too: these and `end` need no server); `heardcheck
// <label> [most] [least] [name]`: of those (with `name` in their sample's) that are heard now (a loop held while the
// world stands plays on, silent: vr_soundmix.cpp); `placecheck <label> [most] [least] [name]`: of those, the ones
// within 80 units of the entity that plays them, as this client sees it now. `vr_snd_loops playing <name>`: how many
// sounds with `name` in their sample's this client plays on entities, loops or not. `vr_snd_loops load <label>
// <players> <taps> [send]`: the reliable bytes of that many players each pressing and letting go a looping weapon's
// trigger <taps> times in one server frame (written, measured, taken back: nothing is sent; `send`: kept, every client
// reads them: a remote client must end with no loop, mp_test.py doorloop), PASS when they fit the frame's reliable
// buffer and a client's message.
void soundLoops_f()
{
    SoundLoops&       s    = soundLoops;
    const char* const what = Cmd_Argc() > 1 ? Cmd_Argv(1) : "";
    if (!ZA_STRCMP(what, "end"))
    {
        s.tally.verdict(Cmd_Argc() > 2 ? Cmd_Argv(2) : "sndloops");
        s.tally.reset();
        return;
    }
    if (!ZA_STRCMP(what, "client") || !ZA_STRCMP(what, "clientcheck") || !ZA_STRCMP(what, "heardcheck") ||
        !ZA_STRCMP(what, "placecheck") || !ZA_STRCMP(what, "playing"))
    {
        if (const auto* local = clientworld::local())
            local->reportLoops(s.tally);
        else
            Con_Printf("vr_snd_loops: no local mixer\n");
        return;
    }
    if (!svstatus::local().active)
    {
        Con_Printf("vr_snd_loops: no server\n");
        return;
    }
    qvr::progs::ServerVm serverVm;
    soundLoopsFor();
    if (!ZA_STRCMP(what, "pressure"))
    {
        int loop = 0, shot = 0;
        for (int i = 1; i < MAX_SOUNDS && sv.sound_precache[i] && !(loop && shot); i++)
        {
            (soundLoops_(i) ? loop : shot) = i;
        }
        if (!loop || !shot || s.pendingEntities || !qvr::progs::playerBySlot(0))
        {
            (void)s.tally.check(false);
            return;
        }
        auto&      rel   = sv.reliable_datagram;
        const auto saved = rel;
        const auto mask  = s.mask[1];
        const auto frame = s.stopFrame[1];
        byte       bytes[128]{};
        rel.data    = bytes;
        rel.maxsize = rel.cursize = sizeof(bytes);
        s.mask[1]                 = 2;
        const auto start          = [](int num)
        { SV_StartSoundPitch(qvr::progs::playerBySlot(0), 1, sv.sound_precache[num], 255, 1.f, 1.f); };
        start(shot);
        const bool owed = s.mask[1] == 2 && s.pending[1] == 2;
        rel.cursize     = 0;
        VR_RetrySoundStops();
        const bool stopped = rel.cursize == 3 && bytes[0] == svc_stopsound && !s.mask[1] && !s.pendingEntities;
        start(loop);
        rel.cursize = rel.maxsize;
        VR_SoundLoopsFreed(qvr::progs::playerBySlot(0));
        const bool freed = s.pending[1] == 2;
        rel.cursize      = 0;
        start(loop);
        const int written = rel.cursize;
        VR_RetrySoundStops();
        const bool reused = written > 0 && rel.cursize == written && s.mask[1] == 2 && !s.pendingEntities;
        rel               = saved;
        s.mask[1]         = mask;
        s.stopFrame[1]    = frame;
        s.pending[1]      = 0;
        s.pendingEntities = 0;
        Con_Printf("sndloops pressure: %s (owed %d stopped %d freed %d reused %d)\n",
                   s.tally.check(owed && stopped && freed && reused) ? "PASS" : "FAIL",
                   owed,
                   stopped,
                   freed,
                   reused);
        return;
    }
    if (!ZA_STRCMP(what, "load"))
    {
        // (the first entities stand in for players a game of one has no slots for: the message is the same)
        constexpr int maxPlayers = 64;
        if (qcvm->num_edicts <= 1)
        {
            return;
        }
        const int players = za::clamp(Cmd_Argc() > 3 ? Q_atoi(Cmd_Argv(3)) : 4, 1, za::min(maxPlayers, qcvm->num_edicts - 1));
        const bool send = Cmd_Argc() > 5 && !ZA_STRCMP(Cmd_Argv(5), "send");
        za::U16    saved[maxPlayers], deferred[maxPlayers];
        const int  pendingBefore = s.pendingEntities;
        const auto maskBytes     = static_cast<za::SizeT>(players) * sizeof(saved[0]);
        if (!send)
        {
            ZA_MEMCPY(saved, s.mask.data() + 1, maskBytes);
            ZA_MEMCPY(deferred, s.pending.data() + 1, maskBytes);
        }
        const int taps = za::clamp(Cmd_Argc() > 4 ? Q_atoi(Cmd_Argv(4)) : 1, 1, 1000);
        int       loop = 0, shot = 0;
        for (int i = 1; i < MAX_SOUNDS && sv.sound_precache[i] && !(loop && shot); i++)
        {
            int& which = soundLoops_(i) ? loop : shot;
            which      = which ? which : i;
        }
        sizebuf_t&    rel    = sv.reliable_datagram;
        const int     before = rel.cursize, unreliable = sv.datagram.cursize;
        int           starts = 0, ends = 0;
        constexpr int weaponChannel = 1; // (CHAN_WEAPON: the chainsaw's, the drill's)
        for (int t = 0; loop && shot && t < taps; t++)
        {
            for (int p = 1; p <= players; p++)
            {
                int at = rel.cursize;
                SV_StartSoundPitch(EDICT_NUM(p), weaponChannel, sv.sound_precache[loop], 255, 1.f, 1.f);
                starts += rel.cursize - at;
                at = rel.cursize;
                SV_StartSoundPitch(EDICT_NUM(p), weaponChannel, sv.sound_precache[shot], 255, 1.f, 1.f);
                ends += rel.cursize - at;
            }
        }
        const int  pairs   = players * taps;
        const int  bytes   = rel.cursize - before;
        const int  message = svs.clients[0].message.maxsize;
        const bool whole = loop && shot && starts > 0 && ends > 0 && rel.cursize <= rel.maxsize - 24; // (none refused)
        const bool ok    = s.tally.check(whole && sv.datagram.cursize == unreliable && before + bytes <= message);
        Con_Printf(
            "sndloops %s: %s: %d players, %d taps each in one frame: %d reliable bytes (a tap %.1f: its loop's "
            "start %.1f, new; its end %.1f, as before), %d left of the frame's %d, a client's message holds %d; "
            "at 10 taps a second each: %.0f B/s, %.0f of them new\n",
            Cmd_Argc() > 2 ? Cmd_Argv(2) : "",
            ok ? "PASS" : "FAIL",
            players,
            taps,
            bytes,
            static_cast<double>(bytes) / pairs,
            static_cast<double>(starts) / pairs,
            static_cast<double>(ends) / pairs,
            rel.maxsize - rel.cursize,
            rel.maxsize,
            message,
            10.0 * players * bytes / pairs,
            10.0 * players * starts / pairs);
        if (!send)
        {
            rel.cursize = before;
            // The synthetic stop also cleared any real loop already playing on the channel.
            ZA_MEMCPY(s.mask.data() + 1, saved, maskBytes);
            ZA_MEMCPY(s.pending.data() + 1, deferred, maskBytes);
            s.pendingEntities = pendingBefore;
        }
        return;
    }
    int        n = 0;
    za::String list;
    for (za::SizeT i = 1; i < s.mask.size() && static_cast<int>(i) < qcvm->num_edicts; i++)
    {
        for (int c = 0; c <= SND_MAX_CHANNEL; c++)
        {
            if (s.mask[i] & (1u << c))
            {
                n++;
                edict_t* const e = EDICT_NUM(static_cast<int>(i));
                list += va(" %d:%s/%d", static_cast<int>(i), e->free ? "(freed)" : PR_GetString(e->v.classname), c);
            }
        }
    }
    if (!ZA_STRCMP(what, "check"))
    {
        const int  most  = Cmd_Argc() > 3 ? Q_atoi(Cmd_Argv(3)) : 0;
        const int  least = Cmd_Argc() > 4 ? Q_atoi(Cmd_Argv(4)) : 0;
        const bool ok    = s.tally.check(n <= most && n >= least);
        Con_Printf("sndloops %s: %s: %d loops playing (%d .. %d)%s\n",
                   Cmd_Argc() > 2 ? Cmd_Argv(2) : "",
                   ok ? "PASS" : "FAIL",
                   n,
                   least,
                   most,
                   list.cStr());
        return;
    }
    Con_Printf("vr_snd_loops: %d loops playing%s\n", n, list.cStr());
}

// Entity `ed` silenced for every client, reliably (doorloop: the one way an entity's sounds are stopped). `all`: what
// it plays on every channel svc_stopsound can name (0 .. 7 of an entity under 8192: a mover left inert, its loop and
// its one-shots); else the loops the server started on it alone (ED_Free: nothing sent for an entity that plays none).
// A loop on a channel svc_stopsound can't name (a hand's, an entity from 8192) is replaced by misc/null.wav. The
// server's account of its loops is cleared, and a loop started on it later this frame follows the stop.
void silence(edict_t* ed, bool all, const char* why, bool retry = false)
{
    soundLoopsFor();
    const int   ent = NUM_FOR_EDICT(ed);
    SoundLoops& s   = soundLoops;
    if (ent <= 0 || static_cast<za::SizeT>(ent) >= s.mask.size())
    {
        return;
    }
    const auto    at   = static_cast<za::SizeT>(ent);
    const za::U16 mask = retry ? s.pending[at] : s.mask[at];
    const bool    stop = ent < 8192; // (svc_stopsound: the entity and channel in a short)
    if (!mask && !(all && stop))
    {
        return;
    }
    int null = 0;
    for (int i = 1; i < MAX_SOUNDS && sv.sound_precache[i]; i++)
    {
        if (!ZA_STRCMP(sv.sound_precache[i], "misc/null.wav"))
        {
            null = i;
            break;
        }
    }
    vec3_t origin;
    for (int i = 0; i < 3; i++)
    {
        origin[i] = ed->v.origin[i] + 0.5f * (ed->v.mins[i] + ed->v.maxs[i]);
    }
    for (int c = 0; c <= SND_MAX_CHANNEL; c++)
    {
        const bool loop = (mask & (1u << c)) != 0;
        if (!loop && !all)
        {
            continue;
        }
        bool sent = false;
        if (stop && c < 8)
        {
            if (sv.reliable_datagram.cursize + 3 <= sv.reliable_datagram.maxsize)
            {
                MSG_WriteByte(&sv.reliable_datagram, svc_stopsound);
                MSG_WriteShort(&sv.reliable_datagram, (ent << 3) | c);
                sent = true;
            }
        }
        else if (loop && null)
        {
            sent = SV_WriteSound(&sv.reliable_datagram, ent, c, null, 255, DEFAULT_SOUND_PACKET_ATTENUATION, origin, 1.f);
        }
        if (loop)
        {
            const bool unsendable = (!stop || c >= 8) && !null;
            VR_SoundLoopWritten(ent, c, 0, (sent || unsendable) ? 1 : 0);
            VR_SoundLog(ent, c, why, 255, sent ? 0 : 2);
        }
    }
    s.stopFrame[at] = host_framecount;
}

} // namespace

// SV_StartSoundPitch, before its message: sound `num` started on entity `ent`'s `channel`. True when it must go with
// the reliable messages: it is a loop, or it ends a loop there. Every start and end of a loop, and every stop
// (silence), is in the one ordered stream, so no client can read a loop's start after its end: the broadcast's sounds
// are dropped when it is full (a big fight's), a remote client's are kept for his send rate's beat (vr_net_sendhz)
// while the reliable messages go at once, and the host reads a frame's broadcast before its reliable messages.
extern "C" int VR_SoundLoopNote(int ent, int channel, int num)
{
    if (ent <= 0 || channel < 0 || channel > SND_MAX_CHANNEL || num <= 0 || num >= MAX_SOUNDS)
    {
        return 0;
    }
    soundLoopsFor();
    SoundLoops& s = soundLoops;
    if (static_cast<za::SizeT>(ent) >= s.mask.size())
    {
        return 0;
    }
    const auto bit = static_cast<za::U16>(1u << channel);
    if (!soundLoops_(num) && !(s.mask[static_cast<za::SizeT>(ent)] & bit))
    {
        // (a one-shot on an entity silenced this frame: after the stop too, which, read later, would cut it)
        return s.stopFrame[static_cast<za::SizeT>(ent)] == host_framecount ? 1 : 0;
    }
    return 1;
}

// Only an accepted write changes what clients hear. A newer sound supersedes a
// deferred stop on its channel, including when the entity number is reused.
extern "C" void VR_SoundLoopWritten(int ent, int channel, int num, int sent)
{
    SoundLoops& s          = soundLoops;
    const auto  at         = static_cast<za::SizeT>(ent);
    const auto  bit        = static_cast<za::U16>(1u << channel);
    const bool  wasPending = s.pending[at] != 0;
    if (sent)
    {
        s.pending[at] &= ~bit;
        if (num && soundLoops_(num))
        {
            s.mask[at] |= bit;
        }
        else
        {
            s.mask[at] &= ~bit;
        }
    }
    else if ((!num || !soundLoops_(num)) && (s.mask[at] & bit))
    {
        s.pending[at] |= bit;
    }
    s.pendingEntities += (s.pending[at] != 0) - wasPending;
}

extern "C" void VR_RetrySoundStops()
{
    SoundLoops& s = soundLoops;
    if (!s.pendingEntities || !sv.active || qcvm != &sv.qcvm)
    {
        return;
    }
    soundLoopsFor();
    for (za::SizeT i = 1; s.pendingEntities && i < s.pending.size(); i++)
    {
        if (s.pending[i])
        {
            silence(EDICT_NUM(static_cast<int>(i)), false, "(deferred loop stop)", true);
        }
    }
}

// ED_Free: the loops still playing on it stopped, reliably, whatever freed it, and per-edict audio cooldowns cleared.
extern "C" void VR_SoundLoopsFreed(edict_t* ed)
{
    if (!sv.active || qcvm != &sv.qcvm)
    {
        return;
    }
    const int num = NUM_FOR_EDICT(ed);
    qvr::physsound::onEdictFreed(num);
    qvr::footsteps::onEdictFreed(num);
    qvr::goresound::onEdictFreed(num);
    silence(ed, false, "(its loop stopped: freed)");
}

// SV_ClearDatagram: the frame's broadcast starts empty (vr_debug_net: the last frame's numbers).
// Debug > Tests > Log Sounds (vr_debug_sound_log): each sound the server starts printed (its entity, channel, sample,
// volume; dropped ones: why), the tests' record of what a weapon's shot, reload or click played. 2: only monsters' and
// their weapons' (not the players').
extern "C" void VR_SoundLog(int ent, int channel, const char* sample, int volume, int dropped)
{
    if (!qvr::vr_debug_sound_log.value)
    {
        return;
    }
    edict_t* const    e     = EDICT_NUM(ent);
    const char* const klass = e->free ? "" : PR_GetString(e->v.classname);
    if (qvr::vr_debug_sound_log.value == 2.f && (static_cast<int>(e->v.flags) & FL_CLIENT))
    {
        return;
    }
    static constexpr const char* whyDropped[3] = {"", " DROPPED: not precached", " DROPPED: datagram full"};
    Con_Printf("sndlog: t %.3f ent %d %s chan %d %s vol %.2f%s\n",
               qcvm->time,
               ent,
               klass,
               channel,
               sample,
               volume / 255.0,
               whyDropped[dropped < 0 || dropped > 2 ? 0 : dropped]);
}

extern "C" void VR_BroadcastClear()
{
    datagrams.get().tracerBatch.count = 0;
    BroadcastRoom& b                  = datagrams.get().broadcastRoom;
    if (qvr::vr_debug_net.value && (b.qcDrops || b.unsent))
    {
        Con_Printf(
            "vr_debug_net: broadcast full (%d bytes, %d boundaries): QuakeC's writes dropped %d times, %d bytes; "
            "%d not sent (%d before it)\n",
            sv.datagram.cursize,
            b.numMarks,
            b.qcDrops,
            b.qcDropped,
            b.unsent,
            b.entities);
    }
    if (qvr::vr_debug_net.value >= 2.f)
    {
        b.peakSize     = q_max(b.peakSize, sv.datagram.cursize);
        b.peakEntities = q_max(b.peakEntities, b.entities);
        if (realtime - b.since >= 1.0)
        {
            Con_Printf("vr_debug_net: the second's most: broadcast %d, reliable %d, a client's datagram before it %d (of %d)\n",
                       b.peakSize,
                       b.peakReliable,
                       b.peakEntities,
                       MAX_DATAGRAM);
            b.since    = realtime;
            b.peakSize = b.peakReliable = b.peakEntities = 0;
        }
    }

    b.numMarks  = 0;
    b.qcEnd     = -1;
    b.dropAt    = -1;
    b.msgAt     = 0;
    b.qcDropped = b.qcDrops = b.unsent = b.entities = 0;
    SZ_Clear(&sv.datagram);

    ScopedRoom& r = datagrams.get().scopedRoom;
    if (qvr::vr_debug_net.value && r.dropped)
    {
        Con_Printf("vr_debug_net: %d armed humanoids' poses had no room (%d B this frame)\n", r.dropped, r.room.cursize);
    }
    r.room.data          = r.roomBuf;
    r.room.maxsize       = sizeof(r.roomBuf);
    r.room.allowoverflow = true; // (never: each message has its room before it begins)
    SZ_Clear(&r.room);
    r.numMsgs = 0;
    r.grouped = -1;
    r.openEnt = -1;
    r.dropped = 0;

    // The messages queued since the last frame (server::queueBroadcast) open this one, each whole (an explosion's
    // launches its chunks, as QuakeC's does).
    int from = 0;
    for (int i = 0; i < b.numQueued; i++)
    {
        const int at  = sv.datagram.cursize;
        const int len = b.queuedEnds[i] - from;
        SZ_Write(&sv.datagram, b.queued + from, len);
        if (tempEntityLength(at) == len)
        {
            noteExplosion(qvr::ServerCtx{}, at);
        }
        broadcastMark(sv.datagram.cursize);
        from = b.queuedEnds[i];
    }
    b.numQueued = 0;
}

sizebuf_t* qvr::server::scopedBegin(int ent, bool always)
{
    ScopedRoom& r = datagrams.get().scopedRoom;
    if ((!always && qvr::vr_net_cullposes.value == 0.f) || !sv.active || !r.room.data)
    {
        return nullptr;
    }
    if (r.numMsgs >= ScopedRoom::maxMsgs || r.room.cursize + ScopedRoom::msgRoom > r.room.maxsize)
    {
        r.sink.data          = r.sinkBuf;
        r.sink.maxsize       = sizeof(r.sinkBuf);
        r.sink.allowoverflow = true;
        SZ_Clear(&r.sink);
        r.dropped++;
        r.openEnt = -1;
        return &r.sink;
    }
    r.openEnt = ent;
    return &r.room;
}

void qvr::server::scopedEnd(int kind)
{
    ScopedRoom& r = datagrams.get().scopedRoom;
    if (r.openEnt < 0)
    {
        return;
    }
    r.ents[r.numMsgs]  = r.openEnt;
    r.ends[r.numMsgs]  = r.room.cursize;
    r.kinds[r.numMsgs] = kind;
    r.numMsgs++;
    r.openEnt = -1;
}

void noteBroadcastEntitiesWalked();

// SV_WriteEntitiesToClient: a client's walk of the entities begins; each one in its sight (its PVS) is noted.
extern "C" void VR_NoteEntitiesBegin()
{
    ScopedRoom& r = datagrams.get().scopedRoom;
    r.stamp++;
    r.visible.clear();
    const auto capacity = static_cast<za::SizeT>(qcvm->max_edicts);
    if (r.collectVisible && r.visible.capacity() < capacity)
        r.visible.reserve(capacity);
    if (r.seen.size() < capacity)
        r.seen.resize(capacity, 0);
    noteBroadcastEntitiesWalked();
}

extern "C" void VR_NoteEntityInSight(int ent)
{
    ScopedRoom& r = datagrams.get().scopedRoom;
    if (ent >= 0 && ent < static_cast<int>(r.seen.size()))
    {
        if (r.collectVisible && ent > 0 && r.seen[static_cast<za::SizeT>(ent)] != r.stamp)
            r.visible.pushBack(ent);
        r.seen[static_cast<za::SizeT>(ent)] = r.stamp;
    }
}

namespace
{

[[nodiscard]] bool scopedInSight(const ScopedRoom& r, int e)
{
    return e >= 0 && e < static_cast<int>(r.seen.size()) && r.seen[static_cast<za::SizeT>(e)] == r.stamp;
}

} // namespace

// SV_SendClientDatagram, after the broadcast: this frame's messages about entities, those in this client's sight (all
// of them to the loopback client, `local`), each whole while it fits. An avatar unchanged since last sent goes to none
// (its keyframe's wait), and to a snapshot client (`snap`) none: they went in its snapshot (VR_SnapEnd).
extern "C" void VR_WriteScoped(sizebuf_t* msg, int local, int snap)
{
    const ScopedRoom& r    = datagrams.get().scopedRoom;
    const bool        cull = !local && qvr::vr_net_cullposes.value != 0.f;
    int               from = 0;
    for (int i = 0; i < r.numMsgs; i++)
    {
        const int len = r.ends[i] - from;
        const int at  = from;
        from          = r.ends[i];
        const int e   = r.ents[i];
        // (a snapshot client's avatars and poses went in its snapshot: VR_SnapEnd)
        if (r.kinds[i] == qvr::server::scopedAvatarUnchanged || (snap && r.kinds[i] == qvr::server::scopedAvatar) ||
            (snap && r.kinds[i] == qvr::server::scopedOther && cull && qvr::vr_net_snapposes.value != 0.f))
        {
            continue;
        }
        if (cull && !scopedInSight(r, e))
        {
            continue;
        }
        if (msg->cursize + len > msg->maxsize - 1)
        {
            continue;
        }
        SZ_Write(msg, r.roomBuf + at, len);
    }
}

extern "C" void VR_SnapCharge(int bytes)
{
    qvr::netsnap::serverCharge(bytes);
}

// A remote client's snapshot (vr_netsnap.cpp; MP_PLAN.md, B7b).
extern "C" int VR_SnapBegin(client_t* client)
{
    const bool snap                           = qvr::netsnap::serverBegin(client);
    datagrams.get().scopedRoom.collectVisible = snap && qvr::vr_net_ragdolls.value != 0.f;
    return snap ? 1 : 0;
}

extern "C" void VR_SnapTake(sizebuf_t* msg, int at, int key)
{
    qvr::netsnap::serverTake(msg, at, key);
}

// ... the avatars in its sight (unchanged or not: the snapshot codes each against the one it acknowledged), then written.
extern "C" void VR_SnapEnd(sizebuf_t* msg)
{
    const ScopedRoom& r    = datagrams.get().scopedRoom;
    const bool        cull = qvr::vr_net_cullposes.value != 0.f;
    int               from = 0;
    for (int i = 0; i < r.numMsgs; i++)
    {
        const int at = from;
        from         = r.ends[i];
        if ((r.kinds[i] == qvr::server::scopedAvatar || r.kinds[i] == qvr::server::scopedAvatarUnchanged) &&
            (!cull || scopedInSight(r, r.ents[i])))
        {
            qvr::netsnap::serverRecord(qvr::netsnap::avatarKey + r.ents[i], r.roomBuf + at, r.ends[i] - at);
        }
    }
    // The armed humanoids' poses in its sight (B12; vr_net_cullposes 0: every pose to every client in the broadcast, as
    // before): a record each, an entity's poses of this frame together (one a frame, as a rule).
    if (cull && qvr::vr_net_snapposes.value != 0.f)
    {
        ScopedRoom& w = datagrams.get().scopedRoom;
        if (w.tail.size() < w.seen.size())
            w.tail.resize(w.seen.size(), -1);
        w.groupPoses();
        for (int k = 0; k < r.poseCount; ++k)
        {
            const int first = r.firstPose[k], e = r.ents[first];
            if (!scopedInSight(r, e))
                continue;
            const int at = first ? r.ends[first - 1] : 0;
            if (r.nextPose[first] < 0)
            {
                qvr::netsnap::serverRecord(qvr::netsnap::poseKey + e, r.roomBuf + at, r.ends[first] - at);
                continue;
            }
            int len = 0;
            for (int j = first; j >= 0; j = r.nextPose[j])
            {
                const int start = j ? r.ends[j - 1] : 0;
                const int bytes = r.ends[j] - start;
                if (len + bytes <= static_cast<int>(sizeof(w.poseJoin)))
                {
                    ZA_MEMCPY(w.poseJoin + len, r.roomBuf + start, static_cast<za::SizeT>(bytes));
                    len += bytes;
                }
            }
            qvr::netsnap::serverRecord(qvr::netsnap::poseKey + e, w.poseJoin, len);
        }
    }
    // (ragsync) The ragdolls in its sight: a record each, their parts as the server last stepped them (vr_netragdoll.cpp).
    for (int e : r.visible)
        qvr::netrag::serverRecord(e);
    qvr::netsnap::serverEnd(msg);
}

void qvr::server::queueBroadcast(const byte* data, int len)
{
    BroadcastRoom& b    = datagrams.get().broadcastRoom;
    const int      used = b.numQueued > 0 ? b.queuedEnds[b.numQueued - 1] : 0;
    if (len <= 0 || b.numQueued >= BroadcastRoom::maxQueued || used + len > static_cast<int>(sizeof(b.queued)))
    {
        return; // (unreliable, as the datagram is: none when full)
    }
    ZA_MEMCPY(b.queued + used, data, static_cast<za::SizeT>(len));
    b.queuedEnds[b.numQueued++] = used + len;
}

void qvr::server::commandBroadcastBegin()
{
    BroadcastRoom& b = datagrams.get().broadcastRoom;
    b.numMarks       = 0;
    b.qcEnd          = -1;
    b.dropAt         = -1;
    b.msgAt          = 0;
    SZ_Clear(&sv.datagram);
}

void qvr::server::commandBroadcastEnd()
{
    VR_FlushTracers();
    const BroadcastRoom& b    = datagrams.get().broadcastRoom;
    const int            used = b.numQueued > 0 ? b.queuedEnds[b.numQueued - 1] : 0;
    if (sv.datagram.cursize + used <= static_cast<int>(sizeof(b.queued)))
    {
        queueBroadcast(sv.datagram.data, sv.datagram.cursize); // (all of it in one: its messages whole, one after another)
        return;
    }
    int from = 0;
    for (int i = 0; i <= b.numMarks && from < sv.datagram.cursize; i++)
    {
        const int end = i < b.numMarks ? q_min(b.marks[i], sv.datagram.cursize) : sv.datagram.cursize;
        if (end > from)
        {
            queueBroadcast(sv.datagram.data + from, end - from);
            from = end;
        }
    }
}

// PR_ExecuteProgram, a run of the server's QuakeC from the engine (not nested in a builtin): QuakeC is between messages.
extern "C" void VR_BroadcastQCRun()
{
    datagrams.get().broadcastRoom.dropAt = -1;
    broadcastMark(sv.datagram.cursize);
}

// WriteDest's MSG_BROADCAST (pr_cmds.c, vr_builtins.cpp): where a QuakeC write of at most `len` bytes goes, sv.datagram
// or the sink. VR_BroadcastWritten after it.
extern "C" sizebuf_t* VR_BroadcastDest(int len)
{
    BroadcastRoom& b  = datagrams.get().broadcastRoom;
    sizebuf_t&     dg = sv.datagram;
    if (b.dropAt >= 0)
    {
        if (dg.cursize == b.dropAt)
        {
            b.qcDropped += len;
            b.sink.data    = b.sinkBuf;
            b.sink.maxsize = sizeof(b.sinkBuf);
            SZ_Clear(&b.sink);
            return &b.sink;
        }
        b.dropAt = -1; // the engine wrote since: QuakeC is between messages
    }
    if (dg.cursize != b.qcEnd)
    {
        broadcastMark(dg.cursize); // the engine wrote since QuakeC's last write (or this run's first)
    }
    if (dg.cursize + len > dg.maxsize)
    {
        const int back = b.numMarks > 0 ? b.marks[b.numMarks - 1] : 0;
        b.qcDropped += dg.cursize - back + len;
        b.qcDrops++;
        dg.cursize     = back;
        b.dropAt       = back;
        b.qcEnd        = -1;
        b.msgAt        = -1;
        b.sink.data    = b.sinkBuf;
        b.sink.maxsize = sizeof(b.sinkBuf);
        SZ_Clear(&b.sink);
        return &b.sink;
    }
    return &dg;
}

extern "C" void VR_BroadcastWritten(sizebuf_t* dest)
{
    BroadcastRoom& b = datagrams.get().broadcastRoom;
    if (dest != &sv.datagram)
    {
        return;
    }
    b.qcEnd = sv.datagram.cursize;
    if (b.msgAt >= 0)
    {
        const int len = tempEntityLength(b.msgAt);
        if (len > 0 && b.qcEnd - b.msgAt == len)
        {
            noteExplosion(qvr::ServerCtx{}, b.msgAt); // (an explosion's chunks: vr_explosiondebris.cpp)
            broadcastMark(b.qcEnd);                   // a whole temp entity: the next message begins here
        }
        else if ((len > 0 && b.qcEnd - b.msgAt > len) || (len == 0 && b.qcEnd - b.msgAt >= 2))
        {
            b.msgAt = -1; // not a temp entity known (or not as known): the next boundary is the others'
        }
    }
}

extern "C" void VR_BroadcastMessageEnd()
{
    broadcastMark(sv.datagram.cursize);
}

// SV_SendClientDatagram: how much of sv.datagram goes into a client's datagram with `room` bytes left (`before`: its
// bytes so far): all of it, or the longest part ending on a boundary.
extern "C" int VR_BroadcastSendable(int before, int room)
{
    BroadcastRoom& b    = datagrams.get().broadcastRoom;
    const int      size = sv.datagram.cursize;
    b.entities          = q_max(b.entities, before);
    if (size <= room)
    {
        return size;
    }
    // the last mark <= room
    int lo = 0;
    int hi = b.numMarks; // marks[lo..hi) unsearched; the answer is marks[lo - 1]
    while (lo < hi)
    {
        const int mid = (lo + hi) / 2;
        if (b.marks[mid] <= room)
        {
            lo = mid + 1;
        }
        else
        {
            hi = mid;
        }
    }
    const int sendable = lo > 0 ? b.marks[lo - 1] : 0;
    b.unsent += size - sendable;
    return sendable;
}

// ----------------------------------------------------------------------------
// (B13b, MP_PLAN) The broadcast culled by sight: NetQuake sent every client the whole unreliable broadcast (sv.datagram:
// particles, temp entities, sounds, Quake VR's effects) wherever it was; with 16 players most of each remote client's
// broadcast was fights he could neither see nor hear. Each message whose place is known goes to a remote client only when
// he could see it (its point in his fat PVS, SV_WriteEntitiesToClient's) or, a sound, hear it (nearer than Quake's
// falloff reaches at half his vr_snd_falloff: 2000 units at ATTN_NORM, 667 at ATTN_STATIC; ATTN_NONE everywhere). A
// message not known (and what follows it to the next boundary) goes to everyone, as before. The loopback client (single
// player, a listen host) gets it all: vr_net_cullbroadcast 0 sends everyone all of it, as before.
namespace
{

struct BroadcastSight
{
    bool           walked{};
    const edict_t* clent{nullptr}; // the client whose entities were last written this frame (SV_WriteEntitiesToClient)
    double         time{-1.0};
    glm::vec3      eye{0.f};
    za::Vector<byte> pvs;
    // vr_net_broadcast_report: the bytes of known messages sent and culled, and those not known (sent), all clients
    za::U64 sent{0}, culled{0}, unknown{0};
};
BroadcastSight broadcastSight{};

constexpr float soundReachScale = 0.5f; // a sound culled only past where it fades out at vr_snd_falloff 0.5
constexpr float soundMargin     = 64.f; // units more

// The coordinates at `p` in sv.datagram, as MSG_ReadCoord reads them in the server's protocol.
[[nodiscard]] glm::vec3 coordsAt(const byte* p)
{
    const auto i16 = [](const byte* q) { return static_cast<za::I16>(q[0] | (q[1] << 8)); };
    const auto i32 = [](const byte* q)
    {
        return static_cast<za::I32>(static_cast<za::U32>(q[0]) | (static_cast<za::U32>(q[1]) << 8) |
                                    (static_cast<za::U32>(q[2]) << 16) | (static_cast<za::U32>(q[3]) << 24));
    };
    glm::vec3 org{0.f};
    for (int k = 0; k < 3; k++)
    {
        if (sv.protocolflags & PRFL_FLOATCOORD)
        {
            const za::I32 bits = i32(p);
            ZA_MEMCPY(&org[k], &bits, sizeof(float));
            p += 4;
        }
        else if (sv.protocolflags & PRFL_INT32COORD)
        {
            org[k] = static_cast<float>(i32(p)) * (1.f / 16.f);
            p += 4;
        }
        else if (sv.protocolflags & PRFL_24BITCOORD)
        {
            org[k] = static_cast<float>(i16(p)) + static_cast<float>(p[2]) * (1.f / 255.f);
            p += 3;
        }
        else
        {
            org[k] = static_cast<float>(i16(p)) * (1.f / 8.f);
            p += 2;
        }
    }
    return org;
}

[[nodiscard]] bool pointSeen(const glm::vec3& p)
{
    const BroadcastSight& s = broadcastSight;
    vec3_t                at{p.x, p.y, p.z};
    const mleaf_t*        leaf = Mod_PointInLeaf(at, sv.worldmodel);
    const int             n    = leaf ? static_cast<int>(leaf - sv.worldmodel->leafs) - 1 : -1;
    if (n < 0 || (n >> 3) >= static_cast<int>(s.pvs.size()))
    {
        return true; // (in the solid, or not known: sent)
    }
    return (s.pvs[static_cast<za::SizeT>(n >> 3)] & (1 << (n & 7))) != 0;
}

[[nodiscard]] bool soundHeard(const glm::vec3& p, float attenuation)
{
    if (attenuation <= 0.f)
    {
        return true;
    }
    return glm::length(p - broadcastSight.eye) < 1000.f / (attenuation * soundReachScale) + soundMargin;
}

[[nodiscard]] int shortAt(const byte* p)
{
    return static_cast<short>(static_cast<unsigned short>(p[0]) | (static_cast<unsigned short>(p[1]) << 8));
}

[[nodiscard]] bool entitySeen(int ent)
{
    if (ent <= 0)
    {
        return true;
    }
    const BroadcastSight& s = broadcastSight;
    if (s.clent && ent == NUM_FOR_EDICT(const_cast<edict_t*>(s.clent)))
    {
        return true;
    }
    return !s.walked || scopedInSight(datagrams.get().scopedRoom, ent);
}

// The broadcast's message at `at` (before `end`): its length and whether this client sees or hears it. False: not one
// known (or not whole before `end`).
[[nodiscard]] bool knownMessage(int at, int end, int c, int& len, bool& seen)
{
    const byte* d = sv.datagram.data;
    len           = 0;
    seen          = true;
    switch (d[at])
    {
        case svc_stopsound: // [short (ent<<3)|chan]: keep (client may still hear loop out of PVS), just know its length
            len = 3;
            return at + len <= end;
        case svc_particle: // [coord3][char3][byte count][byte color]
            len = 1 + 3 * c + 5;
            if (at + len > end)
                return false;
            seen = pointSeen(coordsAt(d + at + 1));
            return true;
        case svc_temp_entity:
        {
            len = tempEntityLength(at, c);
            if (len <= 0 || at + len > end)
                return false;
            const byte type = d[at + 1];
            if (type == TE_LIGHTNING1 || type == TE_LIGHTNING2 || type == TE_LIGHTNING3 || type == TE_BEAM)
            {
                const int from = at + 4 + ((sv.protocolflags & PRFL_QUAKEVR_PROGS) ? 1 : 0);
                seen           = pointSeen(coordsAt(d + from)) || pointSeen(coordsAt(d + from + 3 * c));
            }
            else
            {
                seen = pointSeen(coordsAt(d + at + 2));
            }
            return true;
        }
        case svc_sound: // (SV_WriteSound's layout)
        {
            int p = at + 1;
            if (p >= end)
                return false;
            const int mask        = d[p++];
            float     attenuation = DEFAULT_SOUND_PACKET_ATTENUATION;
            p += (mask & SND_LOUD) ? 2 : (mask & SND_VOLUME) ? 1 : 0;
            if (mask & SND_ATTENUATION)
            {
                if (p >= end)
                    return false;
                attenuation = static_cast<float>(d[p++]) / 64.f;
            }
            p += (mask & SND_PITCH) ? 2 : 0;
            p += (mask & SND_LARGEENTITY) ? 3 : 2;
            p += (mask & SND_LARGESOUND) ? 2 : 1;
            len = p + 3 * c - at;
            if (at + len > end)
                return false;
            seen = soundHeard(coordsAt(d + p), attenuation);
            return true;
        }
        case svc_quakevr:
            if (at + 2 > end)
                return false;
            switch (d[at + 1])
            {
                case QVR_SVC_EVENTS:
                    // Inline lifetime headers and their attachments are one event.
                    // As with the original wounds, blades and ropes, all clients need it.
                    if (at + effects::header > end || shortAt(d + at + 2) >= -1)
                        return false;
                    len = effects::header - shortAt(d + at + 2);
                    return at + len <= end;
                case QVR_SVC_PARTICLE2: // [coord3 org][char3 dir][byte preset][short count]
                    len = 2 + 3 * c + 3 + 1 + 2;
                    if (at + len > end)
                        return false;
                    seen = pointSeen(coordsAt(d + at + 2));
                    return true;
                case QVR_SVC_TRACER: // [short entity][byte hand][coord3 from][coord3 to]
                    len = 2 + 2 + 1 + 6 * c;
                    if (at + len > end)
                        return false;
                    seen = pointSeen(coordsAt(d + at + 5)) || pointSeen(coordsAt(d + at + 5 + 3 * c));
                    return true;
                case QVR_SVC_TRACER_BATCH: // [short entity][byte hand][coord3 from][byte count][count x coord3 to]
                {
                    const int head = 2 + 2 + 1 + 3 * c + 1;
                    if (at + head > end)
                        return false;
                    const int count = d[at + head - 1];
                    len             = head + count * 3 * c;
                    if (at + len > end)
                        return false;
                    seen = pointSeen(coordsAt(d + at + 5));
                    for (int k = 0; k < count && !seen; k++)
                    {
                        seen = pointSeen(coordsAt(d + at + head + k * 3 * c));
                    }
                    return true;
                }
                case QVR_SVC_SHOOTLIGHT: // [byte kind 1][long][byte][short][short][coord3 at][char3][byte]: a lamp hit
                    len = 2 + 1 + 4 + 1 + 2 + 2 + 3 * c + 3 + 1; // (vr_shootlights_server.cpp serverFrame, writeKey)
                    if (at + len > end || d[at + 2] != 1)
                        return false;
                    seen = soundHeard(coordsAt(d + at + 12), 1.f);
                    return true;
                case QVR_SVC_GORESOUND: // [byte kind][short entity][coord3 at][byte strength]: a sound at ATTN_NORM
                    len = 2 + 1 + 2 + 3 * c + 1;
                    if (at + len > end)
                        return false;
                    seen = soundHeard(coordsAt(d + at + 5), 1.f);
                    return true;
                case QVR_SVC_WOUND:    // [short entity][coord3 org][char3 dir][byte kind][byte amount][byte extra]
                case QVR_SVC_HITREACT: // [short entity][coord3 at][char3 dir][byte part][byte damage][byte share]
                    len = 2 + 2 + 3 * c + 3 + 1 + 1 + 1;
                    if (at + len > end)
                        return false;
                    seen = d[at + 1] == QVR_SVC_WOUND || entitySeen(shortAt(d + at + 2)) ||
                           pointSeen(coordsAt(d + at + 4));
                    return true;
                case QVR_SVC_BLADEWOUND: // [short blade][short body][coord3 at][char3 dir][byte strength]
                    len = 2 + 2 + 2 + 3 * c + 3 + 1;
                    if (at + len > end)
                        return false;
                    // The blade may come into view still stained.
                    return true;
                case QVR_SVC_FIRED: // [short entity][byte hand]
                    len = 2 + 2 + 1;
                    if (at + len > end)
                        return false;
                    seen = entitySeen(shortAt(d + at + 2));
                    return true;
                case QVR_SVC_SHOCK: // [byte kind][coord3 org][short radius][byte duration]
                    len = 2 + 1 + 3 * c + 2 + 1;
                    if (at + len > end)
                        return false;
                    // A sustained shock may still be active when the client comes into view.
                    return true;
                case QVR_SVC_FLOATTEXT: // [coord3 org][byte3 rgb][byte scale][string]
                {
                    int p = at + 2 + 3 * c + 4;
                    if (p >= end)
                        return false;
                    while (p < end && d[p] != 0)
                    {
                        p++;
                    }
                    if (p >= end)
                        return false;
                    len  = (p + 1) - at;
                    seen = pointSeen(coordsAt(d + at + 2));
                    return true;
                }
                default:
                    return false;
            }
        default:
            return false;
    }
}

// From the snapshot budget to the write of the same client's datagram. Keep offsets only:
// the source remains live until every client has been served. A held frame has no entity walk.
struct BroadcastSlice
{
    za::U16 at, len;
    bool    known;
};
static_assert(MAX_DATAGRAM <= 65535);
struct FilteredBroadcast
{
    BroadcastSlice slices[DATAGRAM_MTU];
    int            count{};
    int            bytes{};
    int            culled{};
    bool           ready{};
};
FilteredBroadcast filtered; // seat-shared: scratch for one server snapshot at a time

template <class Visit>
void visitBroadcast(Visit visit)
{
    const auto& b    = datagrams.get().broadcastRoom;
    const int   c    = sv.datagram.cursize ? coordBytes() : 0;
    int         from = 0;
    for (int i = 0; i <= b.numMarks; i++)
    {
        const int end = i < b.numMarks ? q_min(b.marks[i], sv.datagram.cursize) : sv.datagram.cursize;
        while (from < end)
        {
            int        len   = 0;
            bool       seen  = true;
            const bool known = knownMessage(from, end, c, len, seen);
            if (!known)
                len = end - from;
            if (!visit(BroadcastSlice{static_cast<za::U16>(from), static_cast<za::U16>(len), known}, seen))
                return;
            from += len;
        }
    }
}

void broadcastReport_f()
{
    const BroadcastSight& s = broadcastSight;
    Con_Printf("mp_broadcast: sent=%llu culled=%llu unknown=%llu cull=%g held=%llu held_dropped=%llu\n",
               static_cast<unsigned long long>(s.sent),
               static_cast<unsigned long long>(s.culled),
               static_cast<unsigned long long>(s.unknown),
               vr_net_cullbroadcast.value,
               static_cast<unsigned long long>(heldCounts.held),
               static_cast<unsigned long long>(heldCounts.dropped));
    if (Cmd_Argc() > 1 && !ZA_STRCMP(Cmd_Argv(1), "reset"))
    {
        broadcastSight.sent = broadcastSight.culled = broadcastSight.unknown = 0;
        heldCounts                                                           = HeldCounts{};
    }
}

} // namespace

// SV_WriteEntitiesToClient: the client's eye and fat PVS (its teleporters' too), for his broadcast (VR_WriteBroadcast).
extern "C" void VR_NoteClientSight(const edict_t* clent, const byte* pvs, const float* eye)
{
    BroadcastSight& s = broadcastSight;
    filtered.ready    = false;
    s.walked          = false;
    s.clent           = clent;
    s.time            = qcvm->time;
    s.eye             = {eye[0], eye[1], eye[2]};
    const int bytes   = (sv.worldmodel->numleafs + 7) >> 3;
    s.pvs.resize(static_cast<za::SizeT>(bytes));
    ZA_MEMCPY(s.pvs.data(), pvs, static_cast<za::SizeT>(bytes));
}

void noteBroadcastEntitiesWalked()
{
    broadcastSight.walked = true;
}

// A remote snapshot reserves only visible events. No state survives VR_NoteClientSight.
extern "C" int VR_PrepareBroadcast(const edict_t* clent)
{
    auto& s = broadcastSight;
    if (vr_net_cullbroadcast.value == 0.f || !sv.worldmodel || s.clent != clent || s.time != qcvm->time)
        return sv.datagram.cursize;
    auto& p = filtered;
    p.count = p.bytes = p.culled = 0;
    p.ready                      = true;
    visitBroadcast([&](BroadcastSlice part, bool seen)
    {
        if (!seen)
            p.culled += part.len;
        else if (p.count == DATAGRAM_MTU)
        {
            // Exceptional flood: fall back to streaming the original data at write time.
            p.ready = false;
            return false;
        }
        else
        {
            p.slices[p.count++] = part;
            p.bytes += part.len;
        }
        return true;
    });
    return p.ready ? p.bytes : sv.datagram.cursize;
}

// SV_SendClientDatagram: the broadcast into this client's datagram (`local`: the loopback client's, all of it).
static void writeBroadcast(sizebuf_t* msg, int local, const edict_t* clent, HeldBroadcast* held)
{
    BroadcastSight& s = broadcastSight;
    if (local || vr_net_cullbroadcast.value == 0.f || s.clent != clent || s.time != qcvm->time || !sv.worldmodel)
    {
        const int sendable = VR_BroadcastSendable(msg->cursize, msg->maxsize - msg->cursize - 1);
        if (sendable > 0)
        {
            if (held)
            {
                const auto& room = datagrams.get().broadcastRoom;
                for (int i = 0; i < room.numMarks && room.marks[i] < sendable; ++i)
                    held->ends.pushBack(static_cast<za::U16>(msg->cursize + room.marks[i]));
                held->ends.pushBack(static_cast<za::U16>(msg->cursize + sendable));
            }
            SZ_Write(msg, sv.datagram.data, sendable);
        }
        return;
    }
    auto& b         = datagrams.get().broadcastRoom;
    b.entities      = q_max(b.entities, msg->cursize);
    const auto send = [&](BroadcastSlice part, bool seen)
    {
        if (!seen)
            s.culled += part.len;
        else if (msg->cursize + part.len >= msg->maxsize)
            b.unsent += part.len;
        else
        {
            SZ_Write(msg, sv.datagram.data + part.at, part.len);
            if (held)
                held->ends.pushBack(static_cast<za::U16>(msg->cursize));
            (part.known ? s.sent : s.unknown) += part.len;
        }
        return true;
    };
    if (filtered.ready)
    {
        filtered.ready = false;
        s.culled += filtered.culled;
        for (int i = 0; i < filtered.count; i++)
            send(filtered.slices[i], true);
    }
    else
        visitBroadcast(send);
}

extern "C" void VR_WriteBroadcast(sizebuf_t* msg, int local, const edict_t* clent)
{
    writeBroadcast(msg, local, clent, nullptr);
}

// (B13c) vr_net_sendhz: a remote snapshot client's frames without a datagram keep his share of each frame's broadcast
// (culled by his sight as it would have been) for his next datagram, in order before its own frame's (heldBroadcast).
extern "C" int VR_SendsDatagramNow(client_t* client)
{
    return qvr::netsnap::serverSendsNow(client) ? 1 : 0;
}

// A rate-limited client needs the newest pose and the newest rest lengths.
// Never compact across opaque boundaries. A sign-on to another player does
// not supersede a broadcast. Other events retain their original order.
static void pruneHeldRopes(HeldBroadcast& held, const effects::Slots& slots)
{
    constexpr int prefix = 2 * effects::header;
    int           start = 0, kept = 0;
    za::SizeT     count = 0;
    for (int end : held.ends)
    {
        const byte* p       = held.data + start;
        const int   len     = end - start;
        bool        discard = false;
        if (len >= prefix + 7 && p[0] == svc_quakevr && p[1] == QVR_SVC_EVENTS &&
            shortAt(p + 2) == effects::header - len && p[prefix] == svc_quakevr && p[prefix + 1] == QVR_SVC_CLIMBROPE)
        {
            const auto num = static_cast<za::SizeT>(shortAt(p + prefix + 2));
            if (num < slots.slots.size())
            {
                const auto& owner = slots.slots[num];
                const auto  rev   = static_cast<za::U16>(shortAt(p + effects::header + 4));
                discard           = static_cast<za::U16>(shortAt(p + 4)) != owner.rope ||
                                    (rev != owner.broadcastPose && rev != owner.broadcastRest);
            }
        }
        if (!discard)
        {
            if (kept != start)
                ZA_MEMMOVE(held.data + kept, p, static_cast<za::SizeT>(len));
            kept += len;
            held.ends[count++] = static_cast<za::U16>(kept);
        }
        start = end;
    }
    held.ends.resize(count);
    held.size = kept;
}

extern "C" void VR_HoldBroadcast(client_t* client)
{
    const int slot = static_cast<int>(client - svs.clients);
    if (slot < 0 || slot >= MAX_SCOREBOARD || !client->edict)
    {
        return;
    }
    HeldBroadcast& h = heldBroadcast.get(slot);
    if (h.size)
        pruneHeldRopes(h, server::effectSlots());
    sizebuf_t buf{};
    buf.data           = h.data;
    buf.maxsize        = static_cast<int>(sizeof(h.data));
    buf.cursize        = h.size;
    const int entities = datagrams.get().broadcastRoom.entities; // (its stat: a datagram's entities, not this buffer's)
    writeBroadcast(&buf, 0, client->edict, &h);
    datagrams.get().broadcastRoom.entities = entities;
    heldCounts.held += static_cast<za::U64>(buf.cursize - h.size);
    h.size = buf.cursize;
}

// The muzzle flashes of the frames he got no datagram, noted at each one's end (VR_HoldFlashes) and shown again while
// his next datagram's entities are written (VR_HeldFlashes on, then off).
extern "C" void VR_HoldFlashes(client_t* client)
{
    HeldBroadcast& h = heldBroadcast.get(static_cast<int>(client - svs.clients));
    for (int i = qvr::edictindex::nextEffect(0, EF_MUZZLEFLASH); i > 0; i = qvr::edictindex::nextEffect(i, EF_MUZZLEFLASH))
    {
        if (za::find(h.flashes.begin(), h.flashes.end(), i) == h.flashes.end())
        {
            h.flashes.pushBack(i);
        }
    }
}

extern "C" void VR_HeldFlashes(client_t* client, int on)
{
    za::Vector<int>& flashes = heldBroadcast.get(static_cast<int>(client - svs.clients)).flashes;
    if (flashes.empty())
    {
        return;
    }
    if (on)
    {
        // (one flashing this frame too is sent and cleared as it is)
        za::vectorEraseIf(flashes, [](const int i) {
            return EDICT_NUM(i)->free || (static_cast<int>(EDICT_NUM(i)->v.effects) & EF_MUZZLEFLASH) != 0;
        });
        for (const int i : flashes)
        {
            qvr::edictindex::setEffects(EDICT_NUM(i), static_cast<int>(EDICT_NUM(i)->v.effects) | EF_MUZZLEFLASH);
        }
        return;
    }
    for (const int i : flashes)
    {
        qvr::edictindex::setEffects(EDICT_NUM(i), static_cast<int>(EDICT_NUM(i)->v.effects) & ~EF_MUZZLEFLASH);
    }
    flashes.clear();
}

extern "C" void VR_WriteHeldBroadcast(sizebuf_t* msg, client_t* client)
{
    const int slot = static_cast<int>(client - svs.clients);
    if (slot < 0 || slot >= MAX_SCOREBOARD || heldBroadcast.get(slot).size == 0)
    {
        return;
    }
    HeldBroadcast& h = heldBroadcast.get(slot);
    pruneHeldRopes(h, server::effectSlots());
    const int room = msg->maxsize - msg->cursize - 1;
    auto      n    = h.ends.size();
    while (n && h.ends[n - 1] > room)
        --n;
    const int bytes = n ? h.ends[n - 1] : 0;
    if (bytes)
        SZ_Write(msg, h.data, bytes);
    heldCounts.dropped += static_cast<za::U64>(h.size - bytes);
    h.ends.clear();
    h.size = 0;
}

extern "C" int VR_HeldBroadcastBytes(int slot)
{
    return slot >= 0 && slot < MAX_SCOREBOARD ? heldBroadcast.get(slot).size : 0;
}

extern "C" void VR_ClearHeldBroadcast(int slot)
{
    if (slot >= 0 && slot < MAX_SCOREBOARD)
    {
        heldBroadcast.get(slot).size = 0;
        heldBroadcast.get(slot).ends.clear();
        heldBroadcast.get(slot).flashes.clear();
        heldBroadcast.get(slot).missingRopes.clear();
    }
}

// (mpjitter) QVR_SVC_EVENTS: a remote client's datagram with a broadcast to send (this frame's or held) starts with the
// span its one-shot events will take, so a client reads them from a datagram overtaken on the way (its state, older than
// what came, not). Empty when his sight culled them all. 6 bytes; none for the loopback client (nothing overtakes).
extern "C" int VR_EventSpanBegin(sizebuf_t* msg, client_t* client)
{
    constexpr int bytes = 6;
    const int     slot  = static_cast<int>(client - svs.clients);
    if (!vrProtocol() || SV_IsLocalClient(client) || msg->cursize != 0 || msg->maxsize < bytes ||
        (sv.datagram.cursize == 0 && VR_HeldBroadcastBytes(slot) == 0))
    {
        return -1;
    }
    MSG_WriteByte(msg, svc_quakevr);
    MSG_WriteByte(msg, QVR_SVC_EVENTS);
    MSG_WriteShort(msg, 0); // (VR_EventSpanEnd's)
    MSG_WriteShort(msg, 0);
    return 0;
}

extern "C" void VR_EventSpanEnd(sizebuf_t* msg, int at, int from, int to)
{
    if (at < 0)
    {
        return;
    }
    byte* const d = msg->data + at + 2; // (MSG_WriteShort's order: low byte first)
    d[0]          = static_cast<byte>(from & 0xff);
    d[1]          = static_cast<byte>((from >> 8) & 0xff);
    d[2]          = static_cast<byte>(to & 0xff);
    d[3]          = static_cast<byte>((to >> 8) & 0xff);
}

// SV_SendClientMessages, before sv.reliable_datagram is copied to the clients (vr_debug_net 2).
// ----------------------------------------------------------------------------
// vr_net_stats: what each client's datagrams carry of the entities (the debris' cost in multiplayer: archive/MP_DESIGN.md).

namespace
{
struct NetStat
{
    int    sent{0}, insight{0}, bytes{0}, maxsize{0};
    int    peakBytes{0}, peakSent{0}, frames{0}, overflowFrames{0};
    double sumBytes{0.0};
};
seat::PerConnection<NetStat, seat::Replication::Authoritative> netStats{"netStats"};
void reliableStatsLine(int slot, bool reset); // (mpoverflow: below, with the backlog)

// vr_net_reliable_test <entity> <bytes>: a reliable message of about that many bytes to that player's client (nops,
// then "mp_reliable: <bytes> bytes" printed there when it arrives): the reliable window's resends measured (mp_test.py
// retransmit, B12b). The optional "datagram" queues the same bytes immediately on a local seat, as a preceding tick.
void netReliableTest_f()
{
    if (Cmd_Argc() == 2 && !ZA_STRCMP(Cmd_Argv(1), "cleanup"))
    {
        WeaponRemovals removals;
        testkit::Tally tally;
        const auto     check = tally.named("weapon_cleanup");
        byte           data[6]{};
        sizebuf_t      msg{};
        msg.data    = data;
        msg.maxsize = 6;
        msg.cursize = 6;
        check(removals.submit(msg, 1) && msg.cursize == 6, "full buffer");
        removals.retry(msg);
        msg.cursize = 1;
        removals.retry(msg);
        check(removals.submit(msg, 2) && msg.cursize == 1, "five bytes cannot split a removal");
        for (int id = 1; id <= 2; ++id)
        {
            msg.cursize = 0;
            removals.retry(msg);
            check(msg.cursize == 6 && data[0] == svc_quakevr && data[1] == QVR_SVC_WEAPONGONE && data[2] == id &&
                      !data[3] && !data[4] && !data[5],
                  "ordered retry");
        }
        msg.cursize = 0;
        removals.retry(msg);
        check(!msg.cursize && removals.submit(msg, 3) && msg.cursize == 6 && data[2] == 3, "exact fit once");
        bool queued = true;
        for (int id = 4; id < 260; ++id)
            queued &= removals.submit(msg, id);
        check(queued && !removals.submit(msg, 260), "backpressure leaves the next record for another sweep");
        msg.cursize = 0;
        removals.retry(msg);
        check(msg.cursize == 6 && data[2] == 4 && removals.submit(msg, 260), "sweep resumes after a retry");
        removals    = {};
        msg.cursize = 0;
        removals.retry(msg);
        check(!msg.cursize, "no cross-world removal");
        WholeMessages fifo;
        byte          first[] = {1, 2, 3, 4};
        byte          last[]  = {5, 6};
        sizebuf_t     op{};
        op.data     = first;
        op.cursize  = 4;
        msg.cursize = 3;
        fifo.submit(msg, op);
        op.data    = last;
        op.cursize = 2;
        fifo.submit(msg, op);
        fifo.flush(msg);
        check(msg.cursize == 3 && fifo.remaining() == 6, "a smaller stop cannot pass a deferred start");
        msg.cursize = 2;
        fifo.flush(msg);
        check(msg.cursize == 6 && data[2] == 1 && data[5] == 4 && fifo.remaining() == 2, "whole prefix at exact capacity");
        msg.cursize = 0;
        fifo.flush(msg);
        fifo.flush(msg);
        check(msg.cursize == 2 && data[0] == 5 && data[1] == 6 && !fifo.remaining(), "tail drains once after compaction");
        fifo.submit(msg, op);
        check(msg.cursize == 4 && !fifo.remaining(), "normal writes never wait");
        msg.cursize = msg.maxsize;
        fifo.submit(msg, op);
        op.data    = first;
        op.cursize = 4;
        fifo.submit(msg, op);
        msg.cursize = 3;
        fifo.flush(msg);
        check(msg.cursize == 5 && data[3] == 5 && fifo.remaining() == 4, "short prefix leaves the longer message queued");
        op.data    = last;
        op.cursize = 2;
        fifo.submit(msg, op);
        msg.cursize = 0;
        fifo.flush(msg);
        check(msg.cursize == 6 && data[0] == 1 && data[3] == 4 && data[4] == 5 && data[5] == 6 && !fifo.remaining(),
              "append after a partial drain keeps the unconsumed suffix ahead of new work");
        fifo.submit(msg, op);
        fifo        = {};
        msg.cursize = 0;
        fifo.flush(msg);
        check(!msg.cursize && !fifo.remaining(), "a world reset retires unsent operations");
        HeldBroadcast  held{};
        effects::Slots slots;
        auto&          rope = slots[7];
        sizebuf_t      stream{};
        stream.data          = held.data;
        stream.maxsize       = sizeof(held.data);
        const auto queuePose = [&](int rev)
        {
            effects::Span span{stream, rope.rope};
            span.counter(static_cast<za::U16>(rev));
            MSG_WriteByte(&stream, svc_quakevr);
            MSG_WriteByte(&stream, QVR_SVC_CLIMBROPE);
            MSG_WriteShort(&stream, 7);
            MSG_WriteByte(&stream, 0);
            MSG_WriteByte(&stream, rev);
            MSG_WriteByte(&stream, 0);
            span.finish();
            held.size = stream.cursize;
            held.ends.pushBack(static_cast<za::U16>(held.size));
        };
        queuePose(1);
        MSG_WriteByte(&stream, svc_nop);
        held.ends.pushBack(static_cast<za::U16>(stream.cursize));
        queuePose(2);
        queuePose(3);
        queuePose(4);
        rope.broadcastRest = 2;
        rope.broadcastPose = 4;
        pruneHeldRopes(held, slots);
        check(held.ends.size() == 3 && held.size == 39 && held.data[0] == svc_nop && held.data[18] == 2 && held.data[37] == 4,
              "keep latest pose, rest and unrelated events in order");
        ++rope.rope;
        pruneHeldRopes(held, slots);
        check(held.ends.size() == 1 && held.size == 1 && held.data[0] == svc_nop, "no held shape after removal");
        tally.verdict("weapon_cleanup");
        return;
    }
    if (!sv.active || Cmd_Argc() < 3)
    {
        Con_Printf("vr_net_reliable_test <player entity> <bytes>: a reliable message of that size to his client\n");
        return;
    }
    const int       e = atoi(Cmd_Argv(1));
    client_t* const c = e >= 1 && e <= svs.maxclients ? &svs.clients[e - 1] : nullptr;
    if (!c || !c->active)
    {
        Con_Printf("vr_net_reliable_test: no player %d\n", e);
        return;
    }
    const int         start = c->message.cursize;
    const char* const mark  = va("mp_reliable: %d bytes\n", atoi(Cmd_Argv(2)));
    const int         room  = c->message.maxsize - start - static_cast<int>(ZA_STRLEN(mark)) - 2;
    const int         n     = za::max(0, za::min(atoi(Cmd_Argv(2)), room));
    for (int i = 0; i < n; i++)
    {
        MSG_WriteByte(&c->message, svc_nop);
    }
    MSG_WriteByte(&c->message, svc_print);
    MSG_WriteString(&c->message, mark);
#ifndef QVR_NO_TESTS
    if (Cmd_Argc() == 4 && !ZA_STRCMP(Cmd_Argv(3), "datagram") && SV_IsLocalClient(c))
    {
        sizebuf_t packet = c->message;
        packet.data += start;
        packet.cursize -= start;
        packet.maxsize -= start;
        c->message.cursize = start;
        NET_SendUnreliableMessage(c->netconnection, &packet);
        return;
    }
#endif
    Con_Printf("vr_net_reliable_test: %d bytes to player %d\n", n, e);
}

void netStats_f()
{
    if (Cmd_Argc() > 1 && !ZA_STRCMP(Cmd_Argv(1), "reset"))
    {
        for (int i = 0; i < MAX_SCOREBOARD; i++)
        {
            netStats.get(i) = {};
            reliableStatsLine(i, true);
        }
        Con_Printf("vr_net_stats: reset\n");
        return;
    }
    if (const auto* local = clientworld::local())
        local->reportReliable(); // (mpoverflow: this game's own client's reliable stream, when connected)
    if (!sv.active)
    {
        Con_Printf("vr_net_stats: no server here\n");
        return;
    }
    qcvm_t* oldVm = nullptr;
    PR_PushQCVM(&sv.qcvm, &oldVm);
    int used = 0;
    for (int i = 1; i < qcvm->num_edicts; i++)
    {
        used += EDICT_NUM(i)->free ? 0 : 1;
    }
    const int most = qcvm->max_edicts;
    PR_PopQCVM(oldVm);
    Con_Printf("vr_net_stats: %d entities in use (of %d)\n", used, most);
    for (int i = 0; i < svs.maxclients && i < MAX_SCOREBOARD; i++)
    {
        const client_t& c = svs.clients[i];
        if (!c.active)
        {
            continue;
        }
        const NetStat& n     = netStats.get(i);
        const char*    where = c.netconnection ? NET_QSocketGetAddressString(c.netconnection) : "?";
        Con_Printf(
            "  client %d (%s): entities %d of %d in sight, %d B (room %d); peak %d B, %d sent; mean %.0f B over %d "
            "frames, %d full\n",
            i + 1,
            where,
            n.sent,
            n.insight,
            n.bytes,
            n.maxsize,
            n.peakBytes,
            n.peakSent,
            n.frames ? n.sumBytes / n.frames : 0.0,
            n.frames,
            n.overflowFrames);
        reliableStatsLine(i, false);
    }
}
} // namespace

extern "C" void VR_NetStatsEntities(edict_t* clent, int sent, int insight, int bytes, int maxsize)
{
    const int i = progs::clientSlot(clent);
    if (i < 0)
    {
        return;
    }
    NetStat& n  = netStats.get(i);
    n.sent      = sent;
    n.insight   = insight;
    n.bytes     = bytes;
    n.maxsize   = maxsize;
    n.peakBytes = za::max(n.peakBytes, bytes);
    n.peakSent  = za::max(n.peakSent, sent);
    n.frames++;
    n.overflowFrames += sent < insight ? 1 : 0;
    n.sumBytes += bytes;
}

extern "C" void VR_ReliableSent()
{
    datagrams.get().broadcastRoom.peakReliable = q_max(datagrams.get().broadcastRoom.peakReliable,
                                                       sv.reliable_datagram.cursize);
}

// ----------------------------------------------------------------------------
// (mpoverflow) A client's reliable backlog.
//
// A client's reliable messages (client->message: sv.reliable_datagram's copy each frame, his stats, QuakeC's MSG_ONE
// writes, the replies to his commands) go out one message at a time, the next only when he has acknowledged the last.
// While he acknowledges nothing (his game paused: a Quest's headset off, its system menu; a map loading, many seconds
// on a Quest; a Wi-Fi stall) they pile up in its 64000 B, and a busy deathmatch filled it: "SZ_GetSpace: overflow", the
// client dropped without a word to him (he saw his game freeze, then time out). Now, past half of it while it can't be
// sent, his messages go on to this backlog, a frame's part at a time (each frame's end is a message boundary: the
// engine and QuakeC write whole messages within one), and while it holds anything each frame's part follows them there
// (the order kept). As he acknowledges, the longest run of whole parts that fits one message (MAX_MSGLEN) is sent.
// Past backlogMost (minutes of a busy game's messages) he is dropped, the reason said and told to him.
namespace
{
constexpr int backlogSpillAt = MAX_MSGLEN / 2;  // his unsent message's bytes past which it goes to the backlog
constexpr int backlogMost    = 4 * 1024 * 1024; // a backlog past this: he is dropped
static_assert(MAX_MSGLEN <= NET_MAXMESSAGE, "a backlog's part is sent as one reliable message");

struct ReliableBacklog : WholeMessages
{
    double since{};
};
seat::PerConnection<ReliableBacklog, seat::Replication::Authoritative> backlogs{"backlogs"};

// vr_net_stats: each client's reliable stream since the last reset
struct ReliableStat
{
    int    peak{0};           // the most waiting (his message and backlog)
    int    framePeak{0};      // the most added between two looks (a frame's)
    double waitPeak{0.0};     // the longest anything waited without a send
    int    spills{0};         // times it went on to the backlog
    int    last{0};           // his message's bytes at the last look
    double waitingSince{0.0}; // something waiting, unsendable, since (0: not)
};
seat::PerConnection<ReliableStat, seat::Replication::Authoritative> reliableStats{"reliableStats"};

int backlogBytes(int slot)
{
    return slot >= 0 && slot < MAX_SCOREBOARD ? backlogs.get(slot).remaining() : 0;
}

void noteReliable(int slot, int cursize, bool sendsNow)
{
    ReliableStat& s     = reliableStats.get(slot);
    const int     added = cursize >= s.last ? cursize - s.last : cursize;
    s.framePeak         = za::max(s.framePeak, added);
    s.last              = cursize;
    const int waiting   = cursize + backlogBytes(slot);
    s.peak              = za::max(s.peak, waiting);
    if (waiting > 0 && !sendsNow)
    {
        if (s.waitingSince <= 0.0)
        {
            s.waitingSince = realtime;
        }
        s.waitPeak = za::max(s.waitPeak, realtime - s.waitingSince);
    }
    else
    {
        s.waitingSince = 0.0;
    }
}

void reliableStatsLine(int slot, bool reset)
{
    ReliableStat& s = reliableStats.get(slot);
    if (reset)
    {
        s.peak = s.framePeak = s.spills = 0;
        s.waitPeak                      = 0.0;
        return;
    }
    // (a line of its own, "    reliable:", read by mp_test.py overflow)
    Con_Printf(
        "    reliable: peak %d B (buffer %d, backlog now %d B, at most %d), most a frame %d B, longest wait %.2f s, "
        "backlogged %d times\n",
        s.peak,
        MAX_MSGLEN,
        backlogBytes(slot),
        backlogMost,
        s.framePeak,
        s.waitPeak,
        s.spills);
}
} // namespace

extern "C" int VR_ReliableBacklogBytes(int slot)
{
    return backlogBytes(slot);
}

extern "C" int VR_ModelNamesRoom(const char* const* soundNames)
{
    constexpr int othersMost = 4096; // (the map's title and package, the signon)
    if (!vrProtocol())
    {
        return MAX_MSGLEN; // (Quake's clients know no late names: all in the one message, as Quake)
    }
    int sounds = 0;
    for (int i = 1; i < MAX_SOUNDS && soundNames[i]; i++)
    {
        sounds += static_cast<int>(ZA_STRLEN(soundNames[i])) + 1;
    }
    return MAX_MSGLEN - othersMost - sounds;
}

extern "C" int VR_SendModelNames(client_t* client)
{
    sizebuf_t& m = client->message;
    for (; client->modelnames && client->modelnamesat < MAX_MODELS && *client->modelnames;
         client->modelnames++, client->modelnamesat++)
    {
        const char* name = *client->modelnames;
        if (m.cursize + 4 + static_cast<int>(ZA_STRLEN(name)) + 1 > backlogSpillAt)
        {
            return 0; // (the rest once these went)
        }
        MSG_WriteByte(&m, svc_quakevr);
        MSG_WriteByte(&m, QVR_SVC_PRECACHE_MODEL);
        MSG_WriteShort(&m, client->modelnamesat);
        MSG_WriteString(&m, name);
    }
    client->modelnames = nullptr;
    return 1;
}

extern "C" int VR_ReliableBacklog(client_t* client, int maysend)
{
    const int slot = static_cast<int>(client - svs.clients);
    if (slot < 0 || slot >= MAX_SCOREBOARD || !client->netconnection)
    {
        return 0;
    }
    ReliableBacklog& b       = backlogs.get(slot);
    sizebuf_t&       m       = client->message;
    const bool       canSend = maysend && NET_CanSendMessage(client->netconnection);
    if (canSend && client->spawned && b.data.empty())
    {
        auto& missing = heldBroadcast.get(slot).missingRopes;
        if (!missing.empty())
            climbrope::retryInitial(m, missing);
    }
    noteReliable(slot, m.cursize, canSend && (m.cursize > 0 || !b.data.empty()));
    if (b.data.empty())
    {
        if (m.cursize <= backlogSpillAt || canSend)
        {
            return 0; // (the engine's own send, or its wait)
        }
        b.since = realtime;
        reliableStats.get(slot).spills++;
        Con_DPrintf("%s's reliable messages backed up (%d B, %.1f s unacknowledged): held on his backlog\n",
                    client->name,
                    m.cursize,
                    reliableStats.get(slot).waitingSince > 0.0 ? realtime - reliableStats.get(slot).waitingSince : 0.0);
    }
    if (m.cursize > 0)
    {
        b.append(m);
        SZ_Clear(&m);
        reliableStats.get(slot).last = 0;
    }
    if (b.remaining() > backlogMost)
    {
        m.overflowed = true; // (VR_ReliableOverflowed says why; he is dropped)
        return 0;
    }
    if (!canSend)
    {
        return 1;
    }
    // The longest run of whole parts that fits one message (a part is at most his message's maxsize, MAX_MSGLEN).
    int       parts;
    const int n = b.prefix(MAX_MSGLEN, parts);
    if (parts == b.firstPart)
    {
        m.overflowed = true; // (can't be: a part larger than his message's buffer)
        return 0;
    }
    sizebuf_t part{};
    part.data    = b.data.data() + b.head;
    part.cursize = n;
    part.maxsize = n;
    if (NET_SendMessage(client->netconnection, &part) == -1)
    {
        return -1;
    }
    b.head += n;
    b.firstPart = parts;
    if (b.remaining() > 0)
    {
        return 1;
    }
    Con_DPrintf("%s's reliable backlog sent, %.1f s after it began\n", client->name, realtime - b.since);
    b = ReliableBacklog{}; // (its memory back)
    return 2;
}

extern "C" void VR_ReliableOverflowed(client_t* client)
{
    const int slot = static_cast<int>(client - svs.clients);
    if (slot < 0 || slot >= MAX_SCOREBOARD)
    {
        return;
    }
    const ReliableStat& s    = reliableStats.get(slot);
    const double        wait = s.waitingSince > 0.0 ? realtime - s.waitingSince : 0.0;
    const int           held = backlogBytes(slot);
    Con_Printf(
        "\x02"
        "%s dropped: his reliable messages overflowed (%d B held, a backlog of at most %d B; %.1f s without "
        "his acknowledgement; the most one frame added %d B)\n",
        client->name,
        held + client->message.cursize,
        backlogMost,
        wait,
        s.framePeak);
    // Told to him in a datagram (his reliable stream is what is stuck): a line, then the end of the game.
    if (client->netconnection)
    {
        za::U8    buf[512];
        sizebuf_t msg{};
        msg.data    = buf;
        msg.maxsize = sizeof(buf);
        MSG_WriteByte(&msg, svc_print);
        MSG_WriteString(&msg,
                        va("\x02"
                           "The server dropped you: %.0f s without a reply from your game, %d KB of its "
                           "messages waiting for you\n",
                           wait,
                           (held + client->message.cursize) / 1024));
        MSG_WriteByte(&msg, svc_disconnect);
        NET_SendUnreliableMessage(client->netconnection, &msg);
    }
    backlogs.get(slot) = ReliableBacklog{};
}

namespace
{

// The magazine box of hand `h`'s gun (VrMove::magBox) into its fields (.magbox*, .offmagbox*), carried through a portal
// along the hand as its loading port is (all zero: none).
void setMagBox(edict_t* ent, int h, const glm::vec3& origin, const glm::vec3& handPos, const VrMove::Box& box)
{
    const FieldOffsets&  f    = fields();
    const bool           none = box[1] == glm::vec3{0.f};
    const portals::Reach gate = portals::reachAlong(origin, handPos, box[0]);
    setFieldVec(ent, h ? f.magboxpos : f.offmagboxpos, none ? glm::vec3{0.f} : gate.position);
    setFieldVec(ent, h ? f.magboxx : f.offmagboxx, none ? glm::vec3{0.f} : gate.turn * box[1]);
    setFieldVec(ent, h ? f.magboxy : f.offmagboxy, none ? glm::vec3{0.f} : gate.turn * box[2]);
    setFieldVec(ent, h ? f.magboxz : f.offmagboxz, none ? glm::vec3{0.f} : gate.turn * box[3]);
}

// The ammo pouch's rounds (VrMove::ammoPouch) into .ammopouchpos, .ammopouchx/y/z (on the body: never through a portal;
// all zero: none).
// Hand `h`'s fields of `ent` (1: the main hand) from its move, through the portal it reaches through from `origin` (its
// place, turn and motion carried through the gate): the move's (VR_ReadMoveExtras), and again after walking (rebaseHands).
void writeHandFields(edict_t* ent, const glm::vec3& origin, const VrHandMove& hand, int h)
{
    const FieldOffsets&  f      = fields();
    const portals::Reach gate   = portals::reach(origin, hand.pos);
    glm::vec3            angles = hand.rot;
    angles.y                    = anglemod(angles.y + gate.yaw);
    setFieldVec(ent, progs::handFields(h).pos, gate.position);
    setFieldVec(ent, progs::handFields(h).rot, angles);
    setFieldVec(ent, h ? f.handvel : f.offhandvel, gate.turn * hand.vel);
    setFieldVec(ent, progs::handFields(h).avel, gate.turn * hand.angVel);
    setFieldVec(ent, progs::handFields(h).throwVel, gate.turn * hand.throwVel);
    setFieldVec(ent, h ? f.handthrowpos : f.offhandthrowpos, gate.turn * (hand.throwPos - gate.from) + gate.to);
    setFieldVec(ent, h ? f.handthrowflick : f.offhandthrowflick, gate.turn * hand.throwFlick);
}

void setAmmoPouch(edict_t* ent, const VrMove::Box& box)
{
    const FieldOffsets& f = fields();
    setFieldVec(ent, f.ammopouchpos, box[0]);
    setFieldVec(ent, f.ammopouchx, box[1]);
    setFieldVec(ent, f.ammopouchy, box[2]);
    setFieldVec(ent, f.ammopouchz, box[3]);
}

} // namespace

extern "C" int VR_MoveMerges(client_t* client)
{
    const int clientNum = static_cast<int>(client - svs.clients);
    if (clientNum < 0 || clientNum >= svs.maxclients)
    {
        return 0;
    }
    ClientBits& bits   = clientBits.get(clientNum);
    const bool  merges = bits.moves++ > 0;
    bits.merged += merges ? 1 : 0;
    return merges ? 1 : 0;
}

extern "C" void VR_QueueImpulse(client_t* client, int impulse)
{
    auto& bits = clientBits.get(static_cast<int>(client - svs.clients));
    bits.impulses.add(impulse);
}

extern "C" void VR_GiveImpulse(client_t* client)
{
    ClientBits& bits = clientBits.get(static_cast<int>(client - svs.clients));
    entvars_t&  v    = client->edict->v;
    if (v.health <= 0.f && bits.impulses.count > 0)
    {
        // (dead, the game code takes none: the newest alone waits for his return, as when .impulse was all there was)
        bits.impulses.keepNewest();
        v.impulse = 0.f;
    }
    if (v.impulse != 0.f)
    {
        return; // (not taken yet: the world stands, or a mod's code that waits for the weapon to be ready)
    }
    if (const int impulse = bits.impulses.take())
    {
        v.impulse = static_cast<float>(impulse);
        bits.impulsesRun++;
    }
}

extern "C" void VR_ClearImpulses(client_t* client)
{
    if (netmove::serverSends(static_cast<int>(client - svs.clients)))
    {
        return; // (a remote client's: each is run once, those that came as the level changed in the new one)
    }
    auto& bits    = clientBits.get(static_cast<int>(client - svs.clients));
    bits.impulses = {};
}

// SV_ConnectClient into a loaded game (after VR_ClientReset): the grips and buttons held when the game was saved (its
// player's saved .vrbits0, current bits) count as held the frame before, so a grip still held across the load is no new
// press. Else the first move's grip was a rising edge: an empty hand at a holster drew its weapon (QC W_Frame's
// startedHandGrabbing). A flatscreen player's hands always grip (vr_client.cpp gripping): his off hand, posed by the
// hip holster as the stance takes it to the gun, drew the axe or the toolgun there after every load (2026-11-15).
extern "C" void VR_ClientLoadedBits(client_t* client)
{
    const int clientNum = static_cast<int>(client - svs.clients);
    const int ofs       = fields().vrbits0;
    if (clientNum < 0 || clientNum >= svs.maxclients || ofs < 0 || !sv.active)
    {
        return;
    }
    const int saved = static_cast<int>(fieldFloatOr(EDICT_NUM(clientNum + 1), ofs, 0.f));
    // (received too: a server frame before his first move makes it the previous frame's)
    clientBits.get(clientNum).previousFrame = clientBits.get(clientNum).received = saved & currentBitsMask;
}

extern "C" void VR_ClientReset(client_t* client)
{
    const int clientNum = static_cast<int>(client - svs.clients);
    mpavatar::serverReset(clientNum);  // (his avatar calibration gone; the clients told)
    toolgun::clientDropped(clientNum); // Release any held body before its per-connection link is cleared.
    qvr::mem::resetConnection(clientNum);
    netmove::serverReset(clientNum);   // (his moves' sequence and bases: a new connection's start again)
    predict::serverReset(clientNum);   // (his queued moves and their clock, B8)
    voicechat::serverReset(clientNum); // (his voice frames and budget, B10v)
    if (const int local = NET_QSocketLocalSeat(client->netconnection); local >= 0)
    {
        clientworld::joined(local, clientNum);
    }
}

namespace
{

// (B28) The listen host's own client: the loopback's, whose server side's address is "LOCAL" (vr_netsnap.cpp's test).
bool isHostsOwn(const client_t* client)
{
    return SV_IsLocalClient(client); // (NET_QSocketIsLocal: a client without a connection, a bot, is not)
}

} // namespace

extern "C" int VR_GuestMay(const char* what)
{
    // (the server's console and the listen host's own player always; a guest -- any remote player, a dedicated server's
    // every one -- only when the host allows: NetQuake let any coop player kick the others, a room-code stranger too)
    if (cmd_source != src_client || !host_client || isHostsOwn(host_client) || vr_mp_guest_admin.value != 0.f)
    {
        return 1;
    }
    SV_ClientPrintf("%s: refused, only the host may (this server's vr_mp_guest_admin is 0)\n", what);
    Con_Printf("%s tried to %s: refused, a guest (vr_mp_guest_admin 0)\n", host_client->name, what);
    return 0;
}

extern "C" int VR_GuestMayTalk()
{
    if (cmd_source != src_client || !host_client || isHostsOwn(host_client))
    {
        return 1;
    }
    const int slot = static_cast<int>(host_client - svs.clients);
    if (slot < 0 || slot >= svs.maxclientslimit)
    {
        return 1;
    }
    TalkGuard& g = talkGuards.get(slot);
    if (realtime < g.silentUntil)
    {
        SV_ClientPrintf("You can't talk for %d more seconds.\n", static_cast<int>(ZA_MATH_CEIL(g.silentUntil - realtime)));
        return 0;
    }
    if (g.count >= talkBurst && realtime - g.times[g.next] < talkWindow)
    {
        g.silentUntil = realtime + talkSilence;
        SV_ClientPrintf("You can't talk for %d more seconds (more than %d messages in %d seconds).\n",
                        static_cast<int>(talkSilence),
                        talkBurst,
                        static_cast<int>(talkWindow));
        Con_Printf("%s silenced for %d seconds (talk flood)\n", host_client->name, static_cast<int>(talkSilence));
        return 0;
    }
    g.times[g.next] = realtime;
    g.next          = (g.next + 1) % talkBurst;
    g.count         = za::min(g.count + 1, talkBurst);
    return 1;
}

extern "C" int VR_ClientCommandBudget(const char* s)
{
    // (the listen host's own, and joining: prespawn, spawn, begin, which every client sends once, always)
    if (!host_client || !host_client->netconnection || isHostsOwn(host_client) || !q_strncasecmp(s, "prespawn", 8) ||
        !q_strncasecmp(s, "spawn", 5) || !q_strncasecmp(s, "begin", 5))
    {
        return 1;
    }
    const int slot = static_cast<int>(host_client - svs.clients);
    if (slot < 0 || slot >= svs.maxclientslimit)
    {
        return 1;
    }
    CommandBudget& b = commandBudgets.get(slot);
    b.tokens         = b.tokens < 0.0 ? cmdBurst : za::min(cmdBurst, b.tokens + (realtime - b.last) * cmdRate);
    b.last           = realtime;
    // (review H2) A toolgun's let-go always runs: dropped, the prop he held stayed pinned (or a ragdoll on his
    // physgun's spring) for good. It ends only his own hold (serve::dragEnd), a flood of them changes nothing.
    if (b.tokens < 1.0 && !q_strncasecmp(s, "vr_toolact drag_end ", 20))
    {
        b.used++;
        return 1;
    }
    if (b.tokens < 1.0)
    {
        b.dropped++;
        if (realtime >= b.noteAt)
        {
            b.noteAt = realtime + cmdNoteEvery;
            Con_Printf("%s: commands dropped (more than %d at once or %d a second; %d so far)\n",
                       host_client->name,
                       static_cast<int>(cmdBurst),
                       static_cast<int>(cmdRate),
                       b.dropped);
        }
        return 0;
    }
    b.tokens -= 1.0;
    b.used++;
    b.least = za::min(b.least, b.tokens);
    return 1;
}

namespace
{

// What client `client` sent of himself, held to a body's bounds (applyVrMove).
[[nodiscard]] VrMove boundedMove(client_t* client, const VrMove& sent)
{
    const int      clientNum = static_cast<int>(client - svs.clients);
    const edict_t* ent       = client->edict;
    // A remote player's own values first bounded (vr_moveguard.hpp; MP_DESIGN P2-6): every place within reach of the
    // move's origin (the server's of him when it has none), every speed a real arm's; what was held counted
    // (vr_mp_status's mp_guard). The listen host's own and single player's: as they come.
    VrMove bounded = sent;
    if (bounded.legs.shown)
        clientprefs::restoreLegs(clientNum, bounded.legs);
    if (client->netconnection && !isHostsOwn(client))
    {
        const glm::vec3 base = sent.origin != glm::vec3{0.f}
                                   ? sent.origin
                                   : glm::vec3{ent->v.origin[0], ent->v.origin[1], ent->v.origin[2]};
        moveguard::count(clientNum,
                         moveguard::guard(bounded, base, moveguard::unitsPerMetre(moveguard::slotScale(clientNum)), clientNum));
        // Guests still need to be airborne on the server at the blow. Their kick flag
        // alone cannot grant an airborne multiplier, even if they keep sending it.
        if (static_cast<int>(ent->v.flags) & FL_ONGROUND)
            bounded.kick.flags &= ~VrKick::jump;
    }
    return bounded;
}

// A move's VR block run on client `client` (clc_move's, read by VR_ReadMoveExtras; or a remote client's from
// QVR_CLC_MOVES: vr_netmove.cpp).
void applyVrMove(client_t* client, const VrMove& sent)
{
    const int    clientNum = static_cast<int>(client - svs.clients);
    edict_t*     ent       = client->edict;
    const VrMove bounded   = boundedMove(client, sent);
    clientBits.get(clientNum).impulses.attach(bounded);
    const VrMove& move = bounded;
    // A teleport asked in an earlier move of this server frame is kept with its spot: VR_ClientTeleport reads the
    // stored move once a frame, and a later move of the same frame without the bit overwrote it (the teleport lost: two
    // moves in a frame, a headset faster than the tick or a remote client's packets bunched; mp_teleport).
    VrMove kept = move;
    if (const ClientMove& prev = clientMoves.get(clientNum);
        prev.valid && clientBits.get(clientNum).moves > 1 && (prev.move.vrBits0 & vrBitsTeleporting) &&
        !(move.vrBits0 & vrBitsTeleporting))
    {
        kept.vrBits0 = static_cast<za::U16>(
            kept.vrBits0 | (prev.move.vrBits0 & (vrBitsTeleporting | protocol::moveTeleportThroughBit)));
        kept.teleportTarget = prev.move.teleportTarget;
    }
    // A height sample belongs to one move. Invalid or absent tracking must never inherit the last sample.
    clientMoves.get(clientNum) = {true, kept, move.origin};

    const FieldOffsets& f = fields();

    setFieldVec(ent, f.v_viewangle, move.headAngles);
    setFieldFloat(ent, f.vryaw, move.vrYaw);
    setFieldFloat(ent, f.vr_posetime, move.poseClock);

    for (int h = 0; h < 2; h++)
    {
        writeHandFields(ent, move.origin, move.hands[h], h);
        setFieldFloat(ent, h ? f.handvelmag : f.offhandvelmag, move.hands[h].velMag);
        setFieldFloat(ent, h ? f.handthrowage : f.offhandthrowage, move.hands[h].throwAge);
    }

    glm::vec3 headVel = move.headVel;
    if (vr_debug_headvel.value > 0.f) // (a test lunge: forced along where the head looks)
    {
        vec3_t fwd, right, up;
        vec3_t angles{move.headAngles.x, move.headAngles.y, move.headAngles.z};
        AngleVectors(angles, fwd, right, up);
        headVel = glm::vec3{fwd[0], fwd[1], fwd[2]} * vr_debug_headvel.value;
    }
    setFieldVec(ent, f.headvel, headVel);
    setFieldVec(ent, f.headpos, move.headPos);
    for (int h = 0; h < 2; h++)
    {
        const portals::Reach gate   = portals::reachAlong(move.origin, move.hands[h].pos, move.muzzlePos[h]);
        glm::vec3            angles = move.shotRot[h];
        angles.y                    = anglemod(angles.y + gate.yaw);
        setFieldVec(ent, progs::handFields(h).muzzle, gate.position);
        setFieldVec(ent, progs::handFields(h).shotRot, angles);
        const portals::Reach port = portals::reachAlong(move.origin, move.hands[h].pos, move.loadPort[h]);
        setFieldVec(ent, progs::handFields(h).loadPortPos, port.position);
        setFieldVec(ent, progs::handFields(h).loadPortAxis, port.turn * move.loadPortAxis[h]);
        setFieldVec(ent, progs::handFields(h).loadPortFace, port.turn * move.loadPortFace[h]);
        setFieldVec(ent, h ? f.launchofs : f.offlaunchofs, move.launchOfs[h]); // (the shot's frame: no turn)
        setMagBox(ent, h, move.origin, move.hands[h].pos, move.magBox[h]);
    }
    setAmmoPouch(ent, move.ammoPouch);
    ClientBits& bits = clientBits.get(clientNum);
    // Every move since the server's last frame counts: a press (and release) between two frames is seen this frame,
    // the bits ORed (the last move won: MP_PLAN.md, B2). VR_MoveMerges counted this move.
    const int movedBits = move.vrBits0 & ~(protocol::moveFlatplayBit | protocol::moveFlatCrouchBit |
                                           protocol::moveFlatProneBit | protocol::moveTeleportThroughBit);
    bits.received       = bits.moves > 1 ? (bits.received | movedBits) : movedBits;
    // This player plays flatscreen (-flatscreenmode, his own client's: vr_flatplay.cpp): the QC's per-player gate
    // (VR_FlatPlay: no reloading, E's grab, 1 and 2 cycling; the hands' touch below).
    setFieldFloat(ent, f.vr_flatscreen, (move.vrBits0 & protocol::moveFlatplayBit) ? 1.f : 0.f);
    // Bit 14 (QC QVR_VRBITS0_HANDSTRACKED): this client's hands come from real tracking, so the QC
    // can tell a VR player from a flat-screen one (and from a bot).
    const int tracked = (move.buttons & QVR_BUTTON_HANDSTRACKED) ? (1 << 14) : 0;
    // Bits 17 and 18 (QVR_VRBITS0_OFFHAND_BUSY, _MAINHAND_BUSY): the hand holds the flashlight.
    const int busy = ((move.buttons & QVR_BUTTON_OFFHANDBUSY) ? (1 << 17) : 0) |
                     ((move.buttons & QVR_BUTTON_MAINHANDBUSY) ? (1 << 18) : 0);
    // Bits 19 and 20 (QVR_VRBITS0_OFFHAND_SECONDARY, _MAINHAND_SECONDARY): the hand's B/Y held (the grapple's reel).
    const int secondary = ((move.buttons & QVR_BUTTON_OFFHANDSECONDARY) ? (1 << 19) : 0) |
                          ((move.buttons & QVR_BUTTON_MAINHANDSECONDARY) ? (1 << 20) : 0);
    // Bits 21 and 22 (QVR_VRBITS0_OFFHAND_PRIMARY, _MAINHAND_PRIMARY): the hand's A/X held (the grapple's unreel).
    const int primary = ((move.buttons & QVR_BUTTON_OFFHANDPRIMARY) ? (1 << 21) : 0) |
                        ((move.buttons & QVR_BUTTON_MAINHANDPRIMARY) ? (1 << 22) : 0);
    // Bit 23 (QVR_VRBITS0_CROUCHED): the player has his crouched box (vr_hull.cpp). Flatscreen play
    // (his own client: vr_flatplay.cpp) crouches with a key, not with a head, and his eyes stand under the tallest
    // crouched box's top either way -- so his client's word for it (protocol::moveFlatCrouchBit: Left Ctrl held; let go,
    // standing if it fits, else the tallest crouched box that does, and his view rises only as far as that box: hull::
    // localEyeCap) is what vr_hull.cpp is asked with. A headset player is
    // asked as before, with his own head deciding (true).
    const bool flat       = (move.vrBits0 & protocol::moveFlatplayBit) != 0;
    const bool flatCrouch = flat && (move.vrBits0 & protocol::moveFlatCrouchBit) != 0;
    const bool flatProne  = flat && (move.vrBits0 & protocol::moveFlatProneBit) != 0;
    // A headset client's bit 14 is its slide gesture (vr_slide: protocol::moveSlideBit; the shared slide, vr_slide.cpp).
    slide::setHeadsetInput(ent, !flat && (move.vrBits0 & protocol::moveSlideBit) != 0);
    // A remote client's head over his feet as his own client had it (from the origin he placed it from: his prediction,
    // a round trip ahead of this server's -- a jump's rise read as a crouch, a shorter box in the air than his
    // replay's: B8d). The loopback's and single player's are the server's own origin: as before.
    glm::vec3 head = move.headPos;
    if (netmove::serverSends(clientNum) && move.origin != glm::vec3{0.f} && head != glm::vec3{0.f})
    {
        head += glm::vec3{ent->v.origin[0], ent->v.origin[1], ent->v.origin[2]} - move.origin;
    }
    hull::updateCrouch(ent, head, !flat || flatCrouch, flatProne);
    const int crouched = hull::isCrouched(ent) ? (1 << 23) : 0;
    // Lying down (vr_prone; his crouched box then the lowest, vr_prone_height): QC's .vr_prone (no jumping: PlayerJump).
    setFieldFloat(ent, f.vr_prone, hull::isProne(ent) ? 1.f : 0.f);
    setFieldFloat(ent,
                  f.vrbits0,
                  static_cast<float>(withPreviousBits(bits.received, bits.previousFrame) | tracked | busy | secondary |
                                     primary | crouched));
    // The head's height over the floor, a share of his standing eye height (vr_height_calibration; 1 standing): how the
    // world places it (vr_hands.cpp: the head over the box's origin less vr_floor_offset, in metres times the units).
    // Seated or flatscreen: 1. QC's shoulder charge asks for him standing tall (vr_kdtrig_tackle_stand).
    const bool remote        = client->netconnection && !SV_IsLocalClient(client);
    const bool trackedHeight = remote && move.body.valid && move.body.standingHeight >= 0.5f &&
                               move.body.standingHeight <= 3.f && ZA_ISFINITE(move.body.headHeight);
    if (trackedHeight && move.body.headHeight >= 0.f && move.body.headHeight <= 3.f)
        clientMoves.get(clientNum).remoteHeight = move.body.headHeight;
    const auto  stance   = mpavatar::standing(clientNum);
    const float standing = !remote ? stance.eyeHeight
                           : trackedHeight
                               ? move.body.standingHeight * moveguard::unitsPerMetre(moveguard::slotScale(clientNum))
                               : units::botEyeUnits();
    // Flatscreen: his eyes stand at Quake's viewheight over his box, not at the height the calibration gives a headset
    // player's head, so the share would read under 1 whatever he does -- it stays 1, and only the crouch his client says
    // he holds (Left Ctrl, vr_flat_crouch_drop; vr_flatplay.cpp, vr_hands.cpp lowers his head with it) lowers it, by how far
    // his head is under his view height, of his standing height: not a step's easing, nor vr_floor_offset. A headset
    // player takes the line below exactly as before (flatDrop is 0 for him).
    // (Held, or let go and his box kept crouched under a low ceiling, his view held down with it: hull::localEyeCap.)
    const float flatDrop = (flatCrouch || flatProne || (flat && hull::isCrouched(ent)))
                               ? za::max(0.f, ent->v.view_ofs[2] - (move.headPos.z - ent->v.origin[2]))
                               : 0.f;
    const bool  upright  = (!flat && mpavatar::serverSeated(clientNum)) || (flat && flatDrop <= 0.f) ||
                           move.headPos == glm::vec3{0.f} || standing <= 0.f;
    setFieldFloat(ent,
                  f.vr_stand,
                  upright         ? 1.f
                  : flat          ? za::clamp(1.f - flatDrop / standing, 0.f, 1.f)
                  : trackedHeight ? za::clamp(move.body.headHeight / move.body.standingHeight, 0.f, 2.f)
                                  : (move.headPos.z - ent->v.origin[2] - stance.floorOffset) / standing);
    setFieldFloat(ent, f.offhand_hotspot, move.hotspots[0]);
    setFieldFloat(ent, f.sawcord, move.sawCord);
    setFieldFloat(ent, f.handdrop, move.handDrop);
    setFieldFloat(ent, f.handsynth, move.handSynth); // (vr_handsource.cpp; QC VR_HandMotionTracked)
    setFieldFloat(ent, f.mainhand_hotspot, move.hotspots[1]);
    // (ORed over the moves since the server's last frame, as the main hand's button0 is: VR_ApplyClientMove)
    const bool offAttack = (move.buttons & QVR_BUTTON_OFFHANDATTACK) != 0 ||
                           (bits.moves > 1 && fieldFloatOr(ent, f.button3, 0.f) != 0.f);
    setFieldFloat(ent, f.button3, offAttack ? 1.f : 0.f);
}

// The impulse of a move that never came (netmove::Press), with the strike it was.
void applyLatePress(client_t* client, const netmove::Press& p)
{
    const int clientNum = static_cast<int>(client - svs.clients);
    VR_QueueImpulse(client, p.impulse);
    VrMove move       = clientMoves.get(clientNum).move;
    move.kick         = p.kick;
    move.headAngles.y = p.yaw;
    clientBits.get(clientNum).impulses.attach(boundedMove(client, move));
}

// QVR_CLC_MOVES: each move not run yet, its NetQuake part then its VR block (as a clc_move is).
void applyNetMove(client_t* client, const netmove::WireMove& m)
{
    VR_ApplyClientMove(client, m.time, &m.viewAngles[0], m.forward, m.side, m.up, m.buttons, m.impulse);
    const netmove::Came came = netmove::serverCame();
    lagcomp::noteMove(static_cast<int>(client - svs.clients), m.time, m.viewBack, came.at, came.quiet); // (his shots', B8b)
    applyVrMove(client, m.vr);
    predict::serverQueue(client, m); // (his walk runs move by move in the frame's physics, B8)
}

constexpr netmove::ApplyFn applyMoves{applyNetMove, applyLatePress};

} // namespace

extern "C" void VR_ReadMoveExtras(client_t* client)
{
    if (!vrProtocol())
    {
        return;
    }

    const za::Optional<VrMove> read = readVrMove();
    if (!read)
    {
        Con_DPrintf("VR: client %d sent a move that is not finite: dropped\n", static_cast<int>(client - svs.clients));
        return;
    }
    applyVrMove(client, *read);
}

extern "C" int VR_ReadQvrMoves(client_t* client)
{
    if (!vrProtocol() || !client->edict)
    {
        return 0;
    }
    return netmove::serverRead(client, applyMoves) ? 1 : 0;
}

extern "C" int VR_AcceptsStaleMoves(client_t* client)
{
    return vrProtocol() && client->edict && netmove::serverTakesStale(static_cast<int>(client - svs.clients)) ? 1 : 0;
}

extern "C" void VR_ReadStaleQvrMoves(client_t* client)
{
    if (vrProtocol() && client->edict)
    {
        (void)netmove::serverRead(client, applyMoves, true); // (a malformed overtaken one: dropped, as NetQuake did)
    }
}

extern "C" void VR_WriteMoveAck(sizebuf_t* msg, client_t* client)
{
    const int slot = static_cast<int>(client - svs.clients);
    netmove::serverWriteAck(msg, slot, clientBits.get(slot).impulses);
}

extern "C" void VR_LockstepRunMove(client_t* client)
{
    // (the harness's lockstep, vr_mptest.cpp: the stepping frame found every client's next move read)
    if (vr_mp_lockstep.value < 1.f || VR_LockstepHolds() || !vrProtocol() || !client->edict || !client->netconnection)
    {
        return;
    }
    (void)netmove::serverRunNext(client, applyMoves);
}

extern "C" void VR_RunBufferedMoves(client_t* client)
{
    // (B19: a remote client's moves one a tick, in order, as the buffer kept them; vr_net_movebuffer)
    if (!vrProtocol() || !client->edict)
    {
        return;
    }
    netmove::serverRunBuffered(client, applyMoves);
}

constexpr int widRevolver = 31; // QC's WID_REVOLVER

// wpnstate: a heavy revolver's record `inst` whose cylinder is swung out, as one byte: 0x80 | the chambers with a shell
// in (bit k: the k-th from the one under the hammer, as the hands' revolver draws them turned home), live or spent (its
// clip counts the live ones: the next to fire). 0: no record, or shut. Sent for a prop as U_QVR_SSGOPEN's byte (a super
// shotgun's is 0-2, so the two never meet: revolverOpenByte), and (wpnstate3) for each holster as
// STAT_QVR_HOLSTERRV0 + i (vr_view.cpp setupHolsterRevolvers): the record's state wherever the gun is.
[[nodiscard]] int revolverRecordByte(edict_t* inst)
{
    const FieldOffsets& f = fields();
    if (!inst || f.wi_rv_open < 0 || f.wi_rv < 0 || f.wi_rv_at < 0 || fieldFloatOr(inst, f.wi_rv_open, 0.f) == 0.f)
    {
        return 0;
    }
    const int chambers = static_cast<int>(fieldFloatOr(inst, f.wi_rv, 0.f));
    const int at       = static_cast<int>(fieldFloatOr(inst, f.wi_rv_at, 0.f));
    int       mask     = 0;
    for (int k = 0; k < 6; k++)
    {
        const int i = ((at + k) % 6 + 6) % 6;
        if ((chambers >> (2 * i)) & 3)
        {
            mask |= 1 << k;
        }
    }
    return 0x80 | mask;
}

// The status bar's ammo count (STAT_AMMO). With the Quake VR progs .currentammo is the main hand's ammo *type* (AID_*:
// 1 shells, 2 nails, ...), and the classic client data message wrote it as the count: the status bar read 1 with a
// shotgun in hand and 17 shells, 2 with the nail gun (his report 2026-11-05: "the HUD seems to report wrong ammunition
// count for the held weapons"). VR_CalcStats already sent the counter, but only the custom stats path uses those; the
// client data message every protocol sends is fixed here (SV_WriteClientdataToMessage). The main hand's counter: what
// QC's updateAmmoCounter keeps (the reserve of the gun's ammo, or the clip of a gun whose clip is its only ammo).
extern "C" int VR_AmmoStat(edict_t* ent)
{
    if (!bindings().isVrProgs)
    {
        return static_cast<int>(ent->v.currentammo);
    }
    return static_cast<int>(fieldFloatOr(ent, fields().ammocounter, ent->v.currentammo));
}

// The status bar highlights the active weapon by its item bit; with the Quake VR progs .weapon
// holds a weapon ID (QC WID_*). Weapons without a classic slot highlight nothing.
extern "C" int VR_ActiveWeaponStat(edict_t* ent)
{
    if (!bindings().isVrProgs)
    {
        return static_cast<int>(ent->v.weapon);
    }

    static constexpr int itemBits[] = {
        0,                   // fist
        0,                   // grappling hook
        IT_AXE,              // axe
        0,                   // Mjolnir
        IT_SHOTGUN,          // shotgun
        IT_SUPER_SHOTGUN,    // super shotgun
        IT_NAILGUN,          // nailgun
        IT_SUPER_NAILGUN,    // super nailgun
        IT_GRENADE_LAUNCHER, // grenade launcher
        IT_GRENADE_LAUNCHER, // proximity gun
        IT_ROCKET_LAUNCHER,  // rocket launcher
        IT_LIGHTNING,        // lightning gun
        0,                   // laser cannon
    };
    const int wid = static_cast<int>(ent->v.weapon);
    return wid >= 0 && wid < static_cast<int>(za::getArraySize(itemBits)) ? itemBits[wid] : 0;
}

int qvr::server::forceGrabState(edict_t* ent, int hand)
{
    if (!ent || !bindings().isVrProgs)
    {
        return 0;
    }
    const FieldOffsets& f           = fields();
    const auto          entityField = [](edict_t* e, int ofs) -> edict_t*
    {
        const int v = ofs >= 0 ? fieldInt(e, ofs) : 0;
        return v ? PROG_TO_EDICT(v) : nullptr;
    };
    const int targetOfs = hand ? f.mainhand_fgtarget : f.offhand_fgtarget;
    const int lockedOfs = hand ? f.mainhand_fglocked : f.offhand_fglocked;
    const int pulledOfs = hand ? f.mainhand_fgpulled : f.offhand_fgpulled;
    if (edict_t* r = entityField(ent, hand ? f.mainhand_reach : f.offhand_reach); r && !r->free)
    {
        return NUM_FOR_EDICT(r) * 4; // (H's hand on its way to it: state 0, none of the force grab's look)
    }
    if (edict_t* p = entityField(ent, pulledOfs);
        p && !p->free && fieldFloatOr(p, f.fg_state, 0.f) == 1.f && entityField(p, f.fg_player) == ent &&
        fieldFloatOr(p, f.fg_hand, -1.f) == static_cast<float>(hand))
    {
        return NUM_FOR_EDICT(p) * 4 + 3;
    }
    if (edict_t* t = entityField(ent, targetOfs); t && !t->free)
    {
        return NUM_FOR_EDICT(t) * 4 + (fieldFloatOr(ent, lockedOfs, 0.f) != 0.f ? 2 : 1);
    }
    return 0;
}

extern "C" void VR_CalcStats(client_t* client, int* statsi, float* statsf)
{
    climb::calcStats(client->edict, statsi); // any progs
    foegrab::calcStats(client->edict, statsi);
    axestick::calcStats(client->edict, statsi);
    if (!bindings().isVrProgs)
    {
        return;
    }

    edict_t*            ent = client->edict;
    const FieldOffsets& f   = fields();

    const auto stat = [&](int index, int ofs) { statsf[index] = fieldFloatOr(ent, ofs, 0.f); };
    // A weapon's record (QC vr_weaponinst.qc), from the field referring to it: its magazine, its id.
    const auto inst = [&](int refOfs) -> edict_t* { return weaponInst(ent, refOfs); };
    const auto clip = [&](int refOfs)
    {
        edict_t* r = inst(refOfs);
        return r ? fieldFloatOr(r, f.wi_clip, 0.f) : 0.f;
    };

    statsf[STAT_QVR_WEAPON] = ent->v.weapon;

    // The VR progs keep the main hand's ammo type (AID_*) in .currentammo; the classic status bar
    // shows STAT_AMMO as a count.
    statsf[STAT_AMMO] = fieldFloatOr(ent, f.ammocounter, ent->v.currentammo);

    statsf[STAT_ACTIVEWEAPON] = static_cast<float>(VR_ActiveWeaponStat(ent));
    stat(STAT_QVR_WEAPON2, f.weapon2);
    statsi[STAT_QVR_WEAPONMODEL2] = modelIndexOfField(ent, f.weaponmodel2);
    stat(STAT_QVR_WEAPONFRAME2, f.weaponframe2);
    stat(STAT_QVR_WEAPONFLAGS, f.weaponflags);
    stat(STAT_QVR_WEAPONFLAGS2, f.weaponflags2);
    stat(STAT_QVR_AMMO2, f.currentammo2);
    statsf[STAT_QVR_AMMOTYPE] = ent->v.currentammo; // (the VR progs' main hand's ammo type: VRGetCurrentAmmo)
    stat(STAT_QVR_AMMOCOUNTER, f.ammocounter);
    stat(STAT_QVR_AMMOCOUNTER2, f.ammocounter2);
    statsf[STAT_QVR_WEAPONCLIP]  = clip(f.weaponinst);
    statsf[STAT_QVR_WEAPONCLIP2] = clip(f.weaponinst2);
    statsi[STAT_QVR_WEAPONUID]   = weaponUid(inst(f.weaponinst));
    statsi[STAT_QVR_WEAPONUID2]  = weaponUid(inst(f.weaponinst2));
    stat(STAT_QVR_WEAPONCLIPSIZE, f.weaponclipsize);
    stat(STAT_QVR_WEAPONCLIPSIZE2, f.weaponclipsize2);
    if (gunReloadOff(ent->v.weapon, inst(f.weaponinst)))
    {
        statsf[STAT_QVR_WEAPONCLIPSIZE] = 0.f; // (no clip shown)
    }
    if (gunReloadOff(fieldFloatOr(ent, f.weapon2, 0.f), inst(f.weaponinst2)))
    {
        statsf[STAT_QVR_WEAPONCLIPSIZE2] = 0.f;
    }
    stat(STAT_QVR_MELEE, f.vr_melee_hud);
    stat(STAT_QVR_HOTBLADE, f.vr_hot_hud); // incandescent blades' glow (vr_meleehud.cpp)
    stat(STAT_QVR_HOTBLADEHOLSTER, f.vr_hot_hud2);
    stat(STAT_QVR_MAGOUT, f.vr_mag_out); // the magazines sliding out of the guns in the hands (vr_view.cpp magSlideStep)
    stat(STAT_QVR_REVOLVER, f.vr_rv_hud); // the heavy revolvers in the hands (vr_view.cpp setupRevolverParts)
    stat(STAT_QVR_REVOLVER2, f.vr_rv_hud2);
    stat(STAT_QVR_REVOLVERCYL, f.vr_rv_cyl);
    stat(STAT_QVR_REVOLVERCYL2, f.vr_rv_cyl2);
    // The highest of the global mode and the guns' own (vr_reload_mode_<gun>; -1 follows the global): the clients draw the
    // pouch and the magazines if any gun reloads by hand.
    // A flat-screen player (.vr_flatscreen) reloads at the hip holsters in every mode but Off (shownReloadMode): 2, so his
    // ammo screens show the clip and no pouch or magazine is drawn for him.
    statsi[STAT_QVR_RELOADMODE] = shownReloadMode(fieldFloatOr(ent, f.vr_flatscreen, 0.f) != 0.f);
    stat(STAT_QVR_FLATRELOAD, f.vr_flatrl);
    if (fieldFloatOr(ent, f.vr_fdrl_step, 0.f) != 0.f)
    {
        statsf[STAT_QVR_FLATRELOAD] += static_cast<float>(FLATRELOAD_DUALPLAN); // (rsdual: the dual reload's plan on)
    }
    stat(STAT_QVR_FLATGREN, f.vr_flatgren); // the quick grenade's phase and hand (vr_flatgrenade.cpp)
    stat(STAT_QVR_FLATUNLOADFULL,
         f.vr_flatrl_full); // the holster menu's UNLOAD greyed, that ammo full up (vr_flatholster.cpp)
    stat(STAT_QVR_POUCHKIND, f.vr_pouch_kind);
    stat(STAT_QVR_POUCHCOUNT, f.vr_pouch_count);
    stat(STAT_QVR_POUCHKIND2, f.vr_pouch_kind2); // (ammomags: its left half)
    stat(STAT_QVR_POUCHCOUNT2, f.vr_pouch_count2);
    stat(STAT_QVR_AMMOLAVA, f.ammo_lava_nails); // Rogue's ammo: the flat-screen visor's ammo grid
    stat(STAT_QVR_AMMOMULTI, f.ammo_multi_rockets);
    stat(STAT_QVR_AMMOPLASMA, f.ammo_plasma);
    statsf[STAT_QVR_STEALTH] = fieldFloatOr(ent, f.stl_hud, -1.f);
    stat(STAT_QVR_ADHUD, f.vr_ad_hud); // AD support: AD's row on the wrist gadget (vr_gadget.cpp)
    if (vr_ad_mounted.value !=
        0.f) // (and whether AD's data is in play here: a remote client's AD page, ad::clientDataInPlay)
    {
        statsf[STAT_QVR_ADHUD] = static_cast<float>(static_cast<int>(statsf[STAT_QVR_ADHUD]) | ADHUD_DATA);
    }
    stat(STAT_QVR_ADKEYS, f.vr_ad_hudkeys);
    stat(STAT_QVR_ADTIME, f.vr_ad_hudtime);
    stat(STAT_QVR_ADTINT, f.vr_ad_tint); // AD support: AD's screen tint (vr_ad.cpp VR_AD_TintBlend)
    stat(STAT_QVR_ADTINTDEN, f.vr_ad_tintden);
    stat(STAT_QVR_ADART1, f.vr_ad_hudart1); // AD support: the gadget's AD page (vr_gadget.cpp adPage)
    stat(STAT_QVR_ADART2, f.vr_ad_hudart2);
    stat(STAT_QVR_ADDEBUFF, f.vr_ad_huddebuff);
    stat(STAT_QVR_ADUPGRADES, f.vr_ad_hudup);
    stat(STAT_QVR_DWPOWER, f.vr_dw_hud); // Dwell support: Haste, Berserk, the Wetsuit on the wrist gadget (vr_gadget.cpp)
    // A hand driving a weapon prop (QC .vr_pfire_hud; the prop: the blade it holds in a body, .vr_embed_*): its HUD
    // readouts follow the prop, its clip the prop's record's (the hand's own record: none, the hand is empty).
    stat(STAT_QVR_PROPHUD, f.vr_pfire_hud);
    const int propHud = static_cast<int>(statsf[STAT_QVR_PROPHUD]);
    for (int h = 0; h < 2; h++)
    {
        const int ofs = h ? f.vr_embed_main : f.vr_embed_off;
        if (((propHud >> (h ? 8 : 0)) & 255) == 0 || ofs < 0)
        {
            continue;
        }
        edict_t* prop = PROG_TO_EDICT(fieldInt(ent, ofs));
        edict_t* r    = prop != qcvm->edicts && !prop->free ? weaponInst(prop, f.weaponinst) : nullptr;
        if (r)
        {
            statsf[h ? STAT_QVR_WEAPONCLIP : STAT_QVR_WEAPONCLIP2] = fieldFloatOr(r, f.wi_clip, 0.f);
        }
    }
    stat(STAT_QVR_ADSKYFOG, f.vr_ad_skyfog); // AD support: AD's sky fog (vr_ad.cpp VR_AD_SkyFog)

    const int holsterWeapon[numHolsters] =
        {f.holsterweapon0, f.holsterweapon1, f.holsterweapon2, f.holsterweapon3, f.holsterweapon4, f.holsterweapon5};
    const HolsterFields slots{f};

    // Force grab, per hand: what it points at (1), is locked on to (2), or pulls in flight (3).
    const auto entityField = [&](edict_t* e, int ofs) -> edict_t*
    {
        const int v = ofs >= 0 ? fieldInt(e, ofs) : 0;
        return v ? PROG_TO_EDICT(v) : nullptr;
    };
    statsi[STAT_QVR_FGMAIN] = qvr::server::forceGrabState(ent, 1);
    statsi[STAT_QVR_FGOFF]  = qvr::server::forceGrabState(ent, 0);

    // Carrying, per hand: the object (the client draws it in the hand, vr_held.cpp).
    const auto carried = [&](int ofs)
    {
        edict_t* e = entityField(ent, ofs);
        return e && !e->free && !box3d::isRagdoll(NUM_FOR_EDICT(e))
                   ? NUM_FOR_EDICT(e)
                   : 0; // (a ragdoll's limb: not drawn in the hand)
    };
    statsi[STAT_QVR_CARRYMAIN] = carried(f.mainhand_held);
    statsi[STAT_QVR_CARRYOFF]  = carried(f.offhand_held);
    statsi[STAT_QVR_CARRYITEM] = static_cast<int>(
        fieldFloatOr(ent, f.vr_carry_items, 0.f)); // (their zones: vr_holsterzones.cpp)

    for (int i = 0; i < numHolsters; i++)
    {
        stat(STAT_QVR_HOLSTERWEAPON0 + i, holsterWeapon[i]);
        statsi[STAT_QVR_HOLSTERWEAPONMODEL0 + i] = modelIndexOfField(ent, slots.model[i]);
        stat(STAT_QVR_HOLSTERWEAPONFLAGS0 + i, slots.flags[i]);
        statsf[STAT_QVR_HOLSTERWEAPONCLIP0 + i] = clip(slots.inst[i]);
        statsi[STAT_QVR_HOLSTERCLIPSIZE0 + i] = clipSizeOf(fieldFloatOr(ent, holsterWeapon[i], 0.f), inst(slots.inst[i]));
        statsi[STAT_QVR_HOLSTERWEAPONUID0 + i] = weaponUid(inst(slots.inst[i])); // (its blood drawn holstered: vr_wounds.cpp)
        statsi[STAT_QVR_HOLSTERRV0 + i] = static_cast<int>(fieldFloatOr(ent, holsterWeapon[i], 0.f)) == widRevolver
                                              ? revolverRecordByte(inst(slots.inst[i]))
                                              : 0; // (wpnstate3: its cylinder as its record has it, drawn so)
    }

    // Magnetic holsters: each holster's bound weapon's id (QC vr_magholster.qc; the chains: vr_magholster.cpp).
    const int magBind[numHolsters] = {f.vr_magbind0, f.vr_magbind1, f.vr_magbind2, f.vr_magbind3, f.vr_magbind4, f.vr_magbind5};
    for (int i = 0; i < numHolsters; i++)
    {
        statsi[STAT_QVR_MAGBIND0 + i] = static_cast<int>(fieldFloatOr(ent, magBind[i], 0.f));
    }

    // mpsync: his slide as the server has it (the flat body's slide pose on a remote client: flatmove::sliding).
    const int slideNum         = slide::playerEdictNumber(ent);
    statsi[STAT_QVR_MOVESTATE] = !slide::onServer(ent)
                                     ? 0
                                     : moveStateSliding |
                                           (slideNum >= 0 && slide::state(slideNum).airborne ? moveStateAirborne : 0);
    statsi[STAT_QVR_MOVESTATE] |= qvr::cheats::playerBits(ent);
    statsi[STAT_QVR_MOVESTATE] |= hull::postureBits(slideNum);
    const float shove = fieldFloatOr(ent, f.vr_eshove_speed, 0.f);
    if (shove > 0.f)
    {
        const float strength = za::min(shove / localmotion::fullShove, 1.f);
        statsi[STAT_QVR_MOVESTATE] |= static_cast<int>(strength * localmotion::shoveMax + 0.5f) << localmotion::shoveShift;
    }
    statsi[STAT_QVR_HUBCHOICE] = hubmark::chosenHere() + 1;
    statsi[STAT_QVR_SKILL]     = static_cast<int>(skill.value + 0.5f) + 1;
    statsi[STAT_QVR_FALLEN]    = static_cast<int>(fieldFloatOr(ent, f.vr_fallen, 0.f));
    statsi[STAT_QVR_NEXTRUN]   = svs.maxclients > 1 && statsi[STAT_QVR_HUBCHOICE] > 0 ? runsetup::portalValues() : 0;
}

// QC's QVR_WPNFLAG_NOMAG (vr_defs.qc): a magazine gun with no magazine in (vr_reload.qc).
constexpr int weaponFlagNoMag = 16;
// QC's QVR_WPNFLAG_SSG_OPEN (vr_defs.qc): a super shotgun broken open (vr_reload.qc).
constexpr int weaponFlagSsgOpen = 32;

// wpnstate (his VR note vrtesthall_2026-12-02_17-38-46: an embedded revolver opened, let go: "the cylinder will
// automatically and suddenly reset to this closed position"): a heavy revolver prop (lying about, stuck in a body, in
// flight) whose record has its cylinder swung out, as U_QVR_SSGOPEN's byte (revolverRecordByte; vr_view.cpp
// setupWorldRevolvers). 0: not a revolver, or shut.
[[nodiscard]] int revolverOpenByte(edict_t* ent)
{
    return ent->v.weapon == widRevolver ? revolverRecordByte(weaponInst(ent, fields().weaponinst)) : 0;
}

// A stepping monster in the air (a dog's leap, a fall off a ledge, a shove: not on the ground, not a flyer or a
// swimmer; SV_Physics_Step's free fall) moves every server frame, not at its thinks: its move is drawn over the frame
// (U_QVR_MOVEFRAME: the time between messages), not to its next think. (Drawn to the think, each frame's move began
// before the last was drawn: with vr_monster_lerp_continue 1 the drawn dog fell behind, ~26 units by the leap's end,
// and caught up in a frame or two as its think came: a 9.7-unit snap on landing; Quake's drawing snapped each frame.)
// Its frames still lerp over its think's time (U_LERPFINISH as Quake sends it: until 2026-11-27 the frame's time went
// in that byte, and its frames' lerp, sharing it, ended a frame after each new frame: the leap and the shoved roll
// drawn in steps, plainest in slow motion; archive/ROUND26.md, "doglerp"). False always with vr_monster_lerp_continue 0
// (Quake's rule). The hit model's own steps follow the same rule (vr_hitmodel.cpp serverFrame).
extern "C" int VR_StepMovesEveryFrame(edict_t* ent)
{
    return static_cast<int>(ent->v.movetype) == MOVETYPE_STEP && vr_monster_lerp_continue.value != 0.f &&
           (static_cast<int>(ent->v.flags) & (FL_ONGROUND | FL_FLY | FL_SWIM)) == 0;
}

// A stepping monster standing on a moving lift (a MOVETYPE_PUSH it rides, moving): the lift moves it every server
// frame, so it is sent without U_STEP and drawn as the lift is (between the last two messages), not along its steps to
// its next think. Drawn to its think it fell ~13 units behind the drawn lift riding e1m1's plat up, and ~1.8 drawn over
// a frame (the step lerp's finish counts from the message's time, its start from the client's: vr_debug_lift; his note
// of 2026-11-21, riders "compressed by the lift"). Its own steps on a moving lift are drawn over the frame too.
extern "C" int VR_StepRidesLift(edict_t* ent)
{
    if (static_cast<int>(ent->v.movetype) != MOVETYPE_STEP || !(static_cast<int>(ent->v.flags) & FL_ONGROUND) ||
        ent->v.groundentity <= 0)
    {
        return 0;
    }
    const edict_t* g = PROG_TO_EDICT(ent->v.groundentity);
    return !g->free && static_cast<int>(g->v.movetype) == MOVETYPE_PUSH &&
           (g->v.velocity[0] != 0.f || g->v.velocity[1] != 0.f || g->v.velocity[2] != 0.f);
}

namespace
{
// What a thing that is not a weapon prop tells its loot beam (vr_lootbeams.cpp), sent with U_QVR_WEAPONUID and weapon id
// 0 (the clip's byte): bit 7 carried in a hand (no beam), bits 0-6 a magazine's fullness in percent (127: not a
// magazine). -1: nothing to tell (not carried, not a magazine), nothing sent.
[[nodiscard]] int lootByte(edict_t* ent)
{
    const FieldOffsets& f = fields();
    const bool  carried   = (f.carry_player >= 0 && fieldInt(ent, f.carry_player) != 0) || runRefuses(ent); // (no beam)
    const float wid       = fieldFloatOr(ent, f.vr_ammo_wid, 0.f);
    if (!carried && wid == 0.f)
    {
        return -1;
    }
    int full = 127;
    if (wid != 0.f)
    {
        const float count = fieldFloatOr(ent, f.vr_ammo_count, 0.f);
        const float cap   = fieldFloatOr(ent, f.vr_ammo_cap, 0.f);
        const float share = cap > 0.f ? count / cap : (count > 0.f ? 1.f : 0.f); // (an older save's: no capacity)
        full              = CLAMP(0, static_cast<int>(share * 100.f + 0.5f), 100);
    }
    return (carried ? 0x80 : 0) | full;
}
} // namespace

// One link per tether, on its tank or loose flail head. Both surviving
// props send the severed flag when a fuel hose has been cut. A worn backpack: its place on its wearer's back.
static bool sendsHose(edict_t* ent, const FieldOffsets& fields)
{
    if (fieldFloatOr(ent, fields.vr_hosecut, 0.f) > 0.f)
        return true;
    if (const float pack = fieldFloatOr(ent, fields.vr_wp_state, 0.f); pack == 1.f || pack == 2.f)
    {
        qvr::adtank::WornThing on;
        return qvr::adtank::wornRest(ent, on);
    }
    if (fields.vr_fuellink < 0 || !fieldInt(ent, fields.vr_fuellink))
        return false;
    const char* name = PR_GetString(ent->v.classname);
    return !ZA_STRCMP(name, "vr_fueltank") || !ZA_STRCMP(name, "vr_fueltank_worn") || !ZA_STRCMP(name, "vr_flailhead");
}

extern "C" int VR_EntityUpdateBits(edict_t* ent)
{
    if (!vrProtocol())
    {
        return 0;
    }

    // Baselines don't carry these (they are zero), so any non-zero value is sent.
    const FieldOffsets& f    = fields();
    int                 bits = 0;
    if (fieldVec(ent, f.model_scale) != glm::vec3{0.f})
    {
        bits |= U_QVR_SCALE;
    }
    if (fieldVec(ent, f.model_scale_origin) != glm::vec3{0.f})
    {
        bits |= U_QVR_SCALEORIGIN;
    }
    if (fieldVec(ent, f.model_offset) != glm::vec3{0.f})
    {
        bits |= U_QVR_OFFSET;
    }
    const float packState = fieldFloatOr(ent, f.vr_wp_state, 0.f);
    if (fieldFloatOr(ent, f.vr_rigid, 0.f) != 0.f || packState == 1.f || packState == 2.f)
    {
        bits |= U_QVR_NOROTATE; // (a rigid body; a worn backpack, placed on its wearer's back: QC vr_wornpack.qc)
    }
    else if (fieldFloatOr(ent, f.vr_pickup_spin, 0.f) != 0.f)
    {
        bits |= U_QVR_SPIN; // a weapon pickup drawn as its prop (QC vr_pickup_prop_models): spins as the g_ models do
    }
    if (NUM_FOR_EDICT(ent) > svs.maxclients && weaponUid(weaponInst(ent, f.weaponinst)) != 0)
    {
        bits |= U_QVR_WEAPONUID; // a weapon prop (not a player: his .weaponinst is his main hand's, sent as a stat)
        if (static_cast<int>(fieldFloatOr(ent, f.weaponflags, 0.f)) & weaponFlagNoMag)
        {
            bits |= U_QVR_NOMAG; // its magazine out (immersive reloading: the client draws none on it)
        }
        if ((static_cast<int>(fieldFloatOr(ent, f.weaponflags, 0.f)) & weaponFlagSsgOpen) || revolverOpenByte(ent) != 0)
        {
            bits |= U_QVR_SSGOPEN; // a super shotgun broken open (the client draws it open, its chambers loaded), or a
                                   // heavy revolver swung out (revolverOpenByte)
        }
    }
    else if (NUM_FOR_EDICT(ent) > svs.maxclients && lootByte(ent) >= 0)
    {
        bits |= U_QVR_WEAPONUID; // weapon id 0: a magazine's fullness or a carried thing, for its loot beam (lootByte)
    }
    if (VR_StepMovesEveryFrame(ent))
    {
        bits |= U_QVR_MOVEFRAME; // in the air: its move drawn over the frame, its frames over its think's time
    }
    if ((isDedicated || svs.maxclients > 1) && sendsHose(ent, f))
        bits |= static_cast<int>(U_QVR_HOSE);
    return bits;
}

// All recipients observe the same world prop. Reuse the program query
// within this send pass only. Collisions just evict an older result.
namespace
{
struct WorldClip
{
    const edict_t* entity{};
    const edict_t* instance{};
    float          weapon{};
    int            capacity{};
};
struct ClipTable
{
    WorldClip slots[256]{};
};
seat::SharedWorld<ClipTable, seat::Replication::Authoritative> worldClips{"world clip cache"};

int worldClipSize(edict_t* ent, edict_t* inst)
{
    auto& item = worldClips.get().slots[NUM_FOR_EDICT(ent) % 256];
    if (item.entity != ent || item.instance != inst || item.weapon != ent->v.weapon)
        item = {ent, inst, ent->v.weapon, clipSizeOf(ent->v.weapon, inst)};
    return item.capacity;
}
} // namespace

extern "C" void VR_BeginEntityPass()
{
    worldClips.get() = {};
}

extern "C" void VR_WriteEntityUpdate(sizebuf_t* msg, edict_t* ent, int bits)
{
    const FieldOffsets& f = fields();

    if (bits & U_QVR_HOSE)
    {
        const int link = fieldFloatOr(ent, f.vr_hosecut, 0.f) > 0.f ? 0 : fieldInt(ent, f.vr_fuellink);
        const int gun  = link ? NUM_FOR_EDICT(PROG_TO_EDICT(link)) : 0;
        // (coopsync: what is worn, on its wearer's chest bone: a constant, so the snapshots carry it once)
        qvr::adtank::WornThing on;
        const bool             placed = fieldFloatOr(ent, f.vr_hosecut, 0.f) <= 0.f && qvr::adtank::wornRest(ent, on);
        const bool             tank   = qvr::entclass::is(ent, qvr::entclass::Kind::VrFueltankWorn);
        MSG_WriteShort(msg, placed && !tank ? -1 : gun);
        if (placed && (gun || !tank))
        {
            MSG_WriteShort(msg, ~on.wearer);
            MSG_WriteByte(msg, on.chest);
            for (int i = 0; i < 3; i++)
            {
                MSG_WriteShort(msg, static_cast<int>(za::clamp(za::round(on.rest.pos[i] * 128.f), -32767.f, 32767.f)));
            }
            MSG_WriteLong(msg, static_cast<int>(qvr::netquat::pack(on.rest.rot)));
        }
        else if (gun)
        {
            const int wearer = tank && ent->v.owner ? NUM_FOR_EDICT(PROG_TO_EDICT(ent->v.owner)) : 0;
            MSG_WriteShort(msg, wearer);
            if (!wearer)
            {
                // Negative lengths identify chains. Earlier clients already
                // ignore nonpositive hose lengths and consume the same bytes.
                const float length = qvr::flail::ropeLength(gun, NUM_FOR_EDICT(ent));
                MSG_WriteShort(msg,
                               static_cast<int>(za::clamp(length * 8.f + (length < 0.f ? -0.5f : 0.5f), -32767.f, 32767.f)));
            }
        }
    }
    if (bits & U_QVR_SCALE)
    {
        const glm::vec3 v = fieldVec(ent, f.model_scale);
        for (int i = 0; i < 3; i++)
        {
            MSG_WriteFloat(msg, v[i]);
        }
    }

    const auto writeCoords = [&](int ofs)
    {
        const glm::vec3 v = fieldVec(ent, ofs);
        for (int i = 0; i < 3; i++)
        {
            MSG_WriteCoord(msg, v[i], sv.protocolflags);
        }
    };

    if (bits & U_QVR_SCALEORIGIN)
    {
        writeCoords(f.model_scale_origin);
    }
    if (bits & U_QVR_OFFSET)
    {
        writeCoords(f.model_offset);
    }
    if (bits & U_QVR_WEAPONUID)
    {
        edict_t* const inst = weaponInst(ent, f.weaponinst);
        if (weaponUid(inst) == 0)
        {
            // Not a weapon prop: id 0, then the loot beam's byte (lootByte).
            MSG_WriteLong(msg, 0);
            MSG_WriteByte(msg, za::max(lootByte(ent), 0));
            return;
        }
        // Its id (records' ids stay far below 2^24), an incandescent blade's glow in bits 24-30 (0-127: QC
        // .vr_hot_glow, vr_hotblade.cpp draws it; 0 in older demos), bit 31 a spent single-use enemy gun (QC
        // .vr_depleted: its loot beam, vr_lootbeams.cpp; 0 in older demos).
        const int hot = CLAMP(0, static_cast<int>(fieldFloatOr(ent, f.vr_hot_glow, 0.f) * 127.f + 0.5f), 127);
        const za::U32 spent = (fieldFloatOr(ent, f.vr_depleted, 0.f) != 0.f || runRefuses(ent)) ? 0x80000000u : 0u; // (Melee Only: no beam)
        MSG_WriteLong(msg,
                      static_cast<int>((static_cast<za::U32>(weaponUid(inst)) & 0xFFFFFFu) |
                                       (static_cast<za::U32>(hot) << 24) | spent));
        // Its clip: the rounds in it, shown on its ammo screen as a held gun's (vr_view.cpp setupWorldWeapons).
        MSG_WriteByte(msg, CLAMP(0, static_cast<int>(inst ? fieldFloatOr(inst, f.wi_clip, 0.f) : 0.f), 255));
        // Its magazine's size (its kind's own: the ammo screen's low and empty colours, known before it was ever held).
        MSG_WriteByte(msg, worldClipSize(ent, inst));
    }
    if (bits & U_QVR_SSGOPEN)
    {
        edict_t* const inst = weaponInst(ent, f.weaponinst);
        const float    clip = inst ? fieldFloatOr(inst, f.wi_clip, 0.f) : 0.f;
        const int      rv   = revolverOpenByte(ent);
        MSG_WriteByte(msg, rv != 0 ? rv : CLAMP(0, static_cast<int>(clip), 2)); // a revolver's cylinder, or its chambers loaded
    }
}

extern "C" void VR_WriteClientSpawnState(sizebuf_t* msg, int loaded)
{
    // (his client cleared its snapshots for this map: the next goes whole, B7b; the counts kept)
    const int slot = static_cast<int>(host_client - svs.clients);
    netsnap::serverResetMap(slot);
    if (vrProtocol())
    {
        VR_WritePlayerSave(slot, loaded, msg);
        worldtext::serverWriteAll(msg);
        tips::serverWriteAll(msg);
        serverrules::serverWriteAll(msg);
        agarmor::serverWriteAll(msg);   // (the armed humanoids' armour: vr_agarmor.cpp)
        arenaxray::serverWriteAll(msg); // (the arena's last foes, seen through walls: vr_arenaxray.cpp)
        attach::serverWriteAll(msg);    // (the weapons' attachments: vr_attach.cpp)
        humlook::serverWriteAll(msg);   // (the armed humanoids' recolours by weapon: vr_humlook.cpp)
        climbrope::serverWriteAll(msg, heldBroadcast.get(slot).missingRopes); // (the climbable ropes: vr_climbrope.cpp)
        mpavatar::serverWriteAll(msg);     // (the players' avatar calibrations: vr_mpavatar.cpp; multiplayer)
        playercolour::serverWriteAll(msg); // (every player's colour and clothes flag: vr_playercolour.cpp, clothhue)
        teleport::serverWriteAll(msg); // (that this server follows an aim through teleporters: vr_portals_gates.cpp)
    }
}

// SV_SendClientDatagram, after svc_time, before the entities and the frame's sounds: the precaches made in the last
// half second (recentPrecaches), so what uses them in the same datagram finds them.
extern "C" void VR_WriteRecentPrecaches(sizebuf_t* msg)
{
    auto& recentPrecaches = precaches.get().recent;
    while (!recentPrecaches.empty() && recentPrecaches[0].until < qcvm->time)
    {
        recentPrecaches.erase(recentPrecaches.begin());
    }
    for (const RecentPrecache& p : recentPrecaches)
    {
        if (msg->cursize + 4 + static_cast<int>(ZA_STRLEN(p.name)) + 1 > msg->maxsize / 2)
        {
            break; // (the entities first: the reliable copy follows anyway)
        }
        MSG_WriteByte(msg, svc_quakevr);
        MSG_WriteByte(msg, p.subcmd);
        MSG_WriteShort(msg, p.index);
        MSG_WriteString(msg, p.name);
    }
}

namespace
{

// The avatar as last sent per client slot (writeAvatars: an unchanged one waits for its keyframe), and the counts
// (vr_mp_avatars: sent, skipped as unchanged, bytes): avatarsSent, avatarStats (above).

// A short of `v` in eighths of a unit, clamped (an avatar's offsets from the player's origin: +-4095 units).
void writeEighths(sizebuf_t* msg, const glm::vec3& v)
{
    for (int i = 0; i < 3; i++)
    {
        MSG_WriteShort(msg, static_cast<int>(za::clamp(za::round(v[i] * 8.f), -32767.f, 32767.f)));
    }
}

void writeAngles16(sizebuf_t* msg, const glm::vec3& a)
{
    for (int i = 0; i < 3; i++)
    {
        MSG_WriteAngle16(msg, a[i], sv.protocolflags);
    }
}

// A player's guns as the server has them (QC's fields: what his own client's stats say of them), for the others to draw
// them as his client does (MP_PLAN.md, "Held weapons' state"): each hand's look (VrGunLook: [0] off, [1] main), then
// each holstered weapon's flags (their low byte: no magazine, broken open) and clip, the holsters `holsters` has drawn.
void writeGunLooks(sizebuf_t* msg, edict_t* ent, const VrDrawnHolsters& holsters)
{
    const FieldOffsets& f       = fields();
    const bool          vrProgs = bindings().isVrProgs;
    const bool          flat    = vrProgs && fieldFloatOr(ent, f.vr_flatscreen, 0.f) != 0.f;
    // (as VR_CalcStats' STAT_QVR_RELOADMODE for him, and the client's magazinesShown, ssgBreaks)
    const int mode   = shownReloadMode(flat);
    const int magOut = static_cast<int>(fieldFloatOr(ent, f.vr_mag_out, 0.f));
    const int ammoMag = static_cast<int>(fieldFloatOr(ent, f.vr_ammomag, 0.f)); // (ammomags: QC VR_Reload_AmmoByMag's hands)
    const auto clipOf = [&](edict_t* r)
    { return r ? CLAMP(0, static_cast<int>(fieldFloatOr(r, f.wi_clip, 0.f)), 255) : 0; };
    for (int h = 0; h < 2; h++)
    {
        const bool     main = h == 1;
        VrGunLook      l;
        edict_t* const inst = vrProgs ? weaponInst(ent, main ? f.weaponinst : f.weaponinst2) : nullptr;
        const bool     off  = vrProgs && gunReloadOff(main ? ent->v.weapon : fieldFloatOr(ent, f.weapon2, 0.f), inst);
        l.bits = (mode == 3 || flat ? VrGunLook::magsShownBit : 0) | (mode == 0 || off ? VrGunLook::clipFullBit : 0) |
                 ((mode == 3 && clientprefs::of(vr_reload_ssg_break, ent) != 0.f) || flat ? VrGunLook::ssgBreaksBit : 0);
        const int flags = static_cast<int>(fieldFloatOr(ent, main ? f.weaponflags : f.weaponflags2, 0.f));
        const int rv    = static_cast<int>(fieldFloatOr(ent, main ? f.vr_rv_hud : f.vr_rv_hud2, 0.f));
        if (vrProgs && (inst || flags || rv))
        {
            l.bits |= VrGunLook::gunBit | ((magOut & (main ? 2 : 1)) ? VrGunLook::magOutBit : 0) |
                      (rv ? VrGunLook::revolverBit : 0) | ((ammoMag & (main ? 2 : 1)) ? VrGunLook::ammoByMagBit : 0);
            l.flags = static_cast<za::U16>(flags & 0xFFFF);
            l.clip  = static_cast<za::U8>(clipOf(inst));
            l.clipSize = off ? static_cast<za::U8>(0)
                             : static_cast<za::U8>(
                                   CLAMP(0,
                                         static_cast<int>(fieldFloatOr(ent, main ? f.weaponclipsize : f.weaponclipsize2, 0.f)),
                                         255));
            l.revolver = rv;
            l.cylinder = fieldFloatOr(ent, main ? f.vr_rv_cyl : f.vr_rv_cyl2, 0.f);
            l.attach   = static_cast<za::U8>(attach::kindOfRecord(inst));
        }
        writeGunLook(msg, l);
    }
    const HolsterFields slots{f};
    for (int i = 0; i < VrDrawnHolsters::count && i < numHolsters; i++)
    {
        if (holsters.valid && (holsters.weapons & (1 << i)))
        {
            MSG_WriteByte(msg, vrProgs ? static_cast<int>(fieldFloatOr(ent, slots.flags[i], 0.f)) & 255 : 0);
            MSG_WriteByte(msg, vrProgs ? clipOf(weaponInst(ent, slots.inst[i])) : 0);
            MSG_WriteByte(msg, vrProgs ? attach::kindOfRecord(weaponInst(ent, slots.inst[i])) : 0);
        }
    }
}

// A bot's head as its avatar sends it, from its origin: its eyes raised to the default player's height (units::botEyeRaise).
[[nodiscard]] glm::vec3 botHead(const edict_t* ent)
{
    return glm::vec3{ent->v.view_ofs[0],
                     ent->v.view_ofs[1],
                     ent->v.view_ofs[2] + units::botEyeRaise(static_cast<float>(DEFAULT_VIEWHEIGHT) - ent->v.mins[2])};
}

[[nodiscard]] qmodel_t* botModel(const int index)
{
    return index > 0 && index < MAX_MODELS ? sv.models[index] : nullptr;
}

// A bot's holstered weapons (syncfix; the voice note 2026-11-21: "so that I can see what they're actually carrying"):
// its QC holsters' models, frames 0, places left to each client (VrDrawnGear::solveBit: on its body as drawn).
[[nodiscard]] VrDrawnHolsters botHolstered(edict_t* ent)
{
    const FieldOffsets& f = fields();
    const HolsterFields slots{f};
    VrDrawnHolsters     h;
    h.valid = true;
    for (int i = 0; i < VrDrawnHolsters::count && i < numHolsters; i++)
    {
        // An empty slot names the fists. Each client already excludes them in wearHolsters.
        const int model = modelIndexOfField(ent, slots.model[i]);
        if (const auto* asset = botModel(model); asset && !view::handModel(asset))
        {
            h.weapons  = static_cast<za::U8>(h.weapons | (1 << i));
            h.model[i] = static_cast<za::U16>(model);
        }
    }
    return h;
}

// Each VR player's avatar this frame (QVR_SVC_AVATAR: his head and hands as his last move placed them, his weapons) to
// the other clients that see him (server::scopedBegin; his own client does not: his entity is not noted for himself).
// (testBotLean: a bot's avatar body sent as a leaning player's)
struct BotLeanTest
{
    int   slot{-1};
    float leanHold{0.f};
};
seat::SharedWorld<BotLeanTest, seat::Replication::Authoritative> botLeanTest{"bot lean test"};

// Multiplayer only: a single player's own hands are his client's (MP_PLAN.md, B2; vr_avatar.cpp draws nothing yet).
void writeAvatars()
{
    if (svs.maxclients <= 1)
    {
        return;
    }
    const FieldOffsets&   f = fields();
    const VrDrawnHolsters noHolsters{};
    const auto            v3 = [](const float* v) { return glm::vec3{v[0], v[1], v[2]}; };
    for (int i = 0; i < svs.maxclients; i++)
    {
        const client_t&         c = svs.clients[i];
        const ClientMove* const m = clientMoves.get(i).valid ? &clientMoves.get(i) : nullptr;
        // A bot (FrikBot: its client slot's entity a "player" whose QC is not a human's, the slot itself not active; MP_PLAN.md,
        // B11 part 3) has no client to draw its hands: its controllers (QC's handpos, handrot: bot_setvrfields) and
        // weapons go instead, for each client to place its hands and weapons on as it places its own
        // (VrDrawnHand::solveBit, view::solveHands); its head at its eyes, its body a standing player's of its eye height.
        edict_t* const ent = c.active ? c.edict : EDICT_NUM(i + 1);
        const bool     bot = server::isBot(i);
        if (!bot && (!c.active || !c.spawned || !c.edict || !m))
        {
            continue;
        }
        VrBodyPose  body;
        VrDrawnHand drawn[2];
        if (bot)
        {
            body.valid = true;
            body.yaw   = ent->v.v_angle[1];
            // (its eye height, metres: the default player's, drawn at the default world scale (units::botEyeUnits; his
            // notes 2026-11-21: "the same height as the player"); a dead bot's lowered view is not its height)
            body.headHeight = body.standingHeight = units::modelEyeHeight;
            // (playerhitpose) Its head's height now, over its feet, as a headset player's client sends his: a bot whose
            // eyes are lowered is drawn crouched or lying with its feet on the floor, not standing sunk into it (each
            // client poses a body under its head by this height). Standing, the default player's exactly.
            if (ent->v.health > 0.f)
            {
                const float eyeOverFeet = botHead(ent).z - ent->v.mins[2];
                body.headHeight = za::clamp(eyeOverFeet / units::botEyeUnits(), 0.f, 1.f) * units::modelEyeHeight;
            }
            body.leanHold = botLeanTest.get().slot == i ? botLeanTest.get().leanHold : 0.f;
            for (int h = 0; h < 2; h++)
            {
                VrDrawnHand& d = drawn[h];
                d.flags        = VrDrawnHand::solveBit;
                d.handOrigin   = fieldVec(ent, handFields(h).pos);
                d.handAngles   = fieldVec(ent, handFields(h).rot);
                d.weaponModel  = static_cast<za::U16>(
                    h ? SV_ModelIndex(PR_GetString(ent->v.weaponmodel)) : modelIndexOfField(ent, f.weaponmodel2));
                d.weaponFrame = static_cast<za::U8>(
                    za::clamp(static_cast<int>(h ? ent->v.weaponframe : fieldFloatOr(ent, f.weaponframe2, 0.f)), 0, 255));
                // (bots3) its weapon where the server has it (its disarm volume's, its muzzle's): every client draws it there
                if (view::HeldPlace p; server::botHeld(ent, h, p))
                {
                    d.flags |= VrDrawnHand::weaponBit;
                    d.weaponOrigin = p.origin;
                    d.weaponAngles = p.angles;
                }
            }
        }
        // (offsets from the origin his client placed them from: the hands as drawn on his body, wherever the server has it)
        const glm::vec3 origin = m ? m->move.origin : v3(ent->v.origin);
        // Written here first: unchanged since the last sent (an idle player), it goes only every vr_net_avatar_keyframe
        // frames (what a lost one or a player just come into sight waits at most).
        byte      data[avatarMaxBytes];
        sizebuf_t tmp{};
        tmp.data    = data;
        tmp.maxsize = avatarMaxBytes;
        MSG_WriteByte(&tmp, svc_quakevr);
        MSG_WriteByte(&tmp, QVR_SVC_AVATAR);
        MSG_WriteShort(&tmp, i + 1);
        MSG_WriteByte(&tmp, mpavatar::movesByte(ent, m && (m->move.vrBits0 & protocol::moveFlatplayBit) != 0));
        // (rebaseHands moves the head and its base along together)
        writeEighths(&tmp, m ? m->move.headPos - m->base : botHead(ent));
        writeAngles16(&tmp, m ? m->move.headAngles : v3(ent->v.v_angle));
        writeBodyPose(&tmp, m ? m->move.body : body); // (his body's yaw, crouch and lean, as his client poses it: B2d)
        const VrDrawnHand* const hands = m ? m->move.drawn.data() : drawn;
        for (int h = 0; h < 2; h++)
        {
            writeDrawnHand(&tmp, hands[h], origin);
        }
        MSG_WriteLong(&tmp, static_cast<int>(ent->v.weapon));
        MSG_WriteLong(&tmp, static_cast<int>(fieldFloatOr(ent, f.weapon2, 0.f)));
        // (his climbing holds, as the moves byte says: B5c; the server's points, so from his entity's origin as sent,
        // which every client draws him at -- not his client's: ropes4, a rider's moved by his rope since his move)
        mpavatar::writeHolds(&tmp, ent, v3(ent->v.origin));
        // (his holstered weapons as he drew them: B6b; a bot's, what it carries, placed by each client: syncfix)
        const VrBodyPose& wroteBody = m ? m->move.body : body; // (the yaw as the client reads it back: writeBodyPose)
        const float       wroteYaw  = wroteBody.valid ? wroteBody.yaw : 0.f;
        const VrDrawnHolsters botHolsters = bot ? botHolstered(ent) : noHolsters;
        // (78) Each gun, and each sheath whose place isn't sent, at its holster's point, turned as the body: where a
        // copy without a body draws it from (mpavatar's wearHolsters).
        VrDrawnHolsters worn = m ? m->move.holsters : botHolsters;
        // Clients pose a bot's holsters on its skeleton. A placeholder at world zero would change all
        // six body-relative offsets on every step or turn, even with no change of equipment.
        for (int h = 0; h < VrDrawnHolsters::count; h++)
        {
            worn.origin[h] = m ? worn.at[h] : origin;
            worn.angles[h] = glm::vec3{0.f, wroteYaw, 0.f};
        }
        writeDrawnHolsters(&tmp, worn, origin, false, wroteYaw);
        const int gearBits = mpavatar::gearByte(ent);
        MSG_WriteByte(&tmp, gearBits); // (the armour he wears: his pauldrons' colour; his slide, his force grab)
        // (his guns as the server has them, and his torch as he drew it: wpnsync)
        writeGunLooks(&tmp, ent, m ? m->move.holsters : botHolsters);
        writeDrawnLamp(&tmp, m ? m->move.lamp : VrDrawnLamp{}, origin);
        // (his worn gear as he drew it; a bot's placed by each client on its body: syncfix)
        VrDrawnGear gear;
        gear.shown = VrDrawnGear::solveBit;
        if (m)
        {
            gear = m->move.gear;
            for (int h = 0; h < VrDrawnHolsters::count; h++)
            {
                if (!VrDrawnGear::placed(h, (m->move.vrBits0 & protocol::moveFlatplayBit) != 0))
                {
                    gear.origin[h] = m->move.holsters.at[h];
                    gear.angles[h] = glm::vec3{0.f, wroteYaw, 0.f};
                }
            }
            // (what his ammo pouch holds, the server's word: your STAT_QVR_POUCHKIND and _POUCHCOUNT's fields, syncfix2)
            gear.pouchKind = static_cast<za::U8>(
                za::clamp(static_cast<int>(fieldFloatOr(ent, f.vr_pouch_kind, 0.f)), 0, 255));
            gear.pouchCount = static_cast<za::U8>(
                za::clamp(static_cast<int>(fieldFloatOr(ent, f.vr_pouch_count, 0.f)), 0, 255));
            gear.pouchKind2 = static_cast<za::U8>(
                za::clamp(static_cast<int>(fieldFloatOr(ent, f.vr_pouch_kind2, 0.f)), 0, 255));
            gear.pouchCount2 = static_cast<za::U8>(
                za::clamp(static_cast<int>(fieldFloatOr(ent, f.vr_pouch_count2, 0.f)), 0, 255));
        }
        writeDrawnGear(&tmp, gear, origin, wroteYaw, hands);
        mpavatar::writeForceGrab(&tmp, ent, gearBits); // (mpsync: his force grab, the others draw its beams)

        AvatarSent& last     = avatarsSent.get(i);
        const int   keyframe = za::max(static_cast<int>(vr_net_avatar_keyframe.value), 1);
        const bool same = last.size == tmp.cursize && ZA_MEMCMP(last.bytes, data, static_cast<za::SizeT>(tmp.cursize)) == 0;
        const bool waits = same && ++last.unsent < keyframe;
        // (queued either way: a snapshot client's snapshot has it every frame, B7b; to the others a waiting one goes not)
        sizebuf_t* msg = qvr::server::scopedBegin(i + 1, true);
        if (!msg)
        {
            continue;
        }
        SZ_Write(msg, data, tmp.cursize);
        qvr::server::scopedEnd(waits ? qvr::server::scopedAvatarUnchanged : qvr::server::scopedAvatar);
        if (waits)
        {
            avatarStats.skipped++;
            continue;
        }
        ZA_MEMCPY(last.bytes, data, static_cast<za::SizeT>(tmp.cursize));
        last.size   = tmp.cursize;
        last.unsent = 0;
        avatarStats.sent++;
        avatarStats.bytes += tmp.cursize;
    }
}

} // namespace


// Run even between physics ticks. A local edit is visible to the very next simulation step.
extern "C" void VR_UpdatePlacedEntities()
{
    qvr::brushes::updateWorld();
    qvr::ladders::frame();
    qvr::permanent::frame();
}

extern "C" void VR_ServerFrameBegin()
{
    datagrams.get().ordered.flush(sv.reliable_datagram);
    datagrams.get().weaponRemovals.retry(sv.reliable_datagram);
    qvr::heldpose::placeBots();         // (bots3: each bot's weapons as every client draws them)
    qvr::meleeshow::serverFrameBegin(); // (Show Melee Arcs: the last frame's swings for remote clients forgotten)
}

extern "C" void VR_BetweenTicks()
{
    qvr::carve::noteSpareFrame();
    if (isDedicated || !sv.active || svs.maxclients > 1)
    {
        return; // (each local seat's own view has to have what changes: with the ticks, as it was)
    }
    const progs::ServerVm vm;
    QVR_TRACY_CALL("sv: blast craters between ticks", qvr::blastcarve::betweenTicks());
    QVR_TRACY_CALL("sv: doors' pieces between ticks", qvr::geomoddoors::betweenTicks());
}

extern "C" void VR_ServerFrameEnd(int worldRan)
{
    QVR_TRACY_SCOPE(zoneFrameEnd, "VR server frame end"); // (profiling builds only, as the steps' zones)
    QVR_TRACY_CALL("sv end: weapon insts",
                   sweepWeaponInsts(
                       datagrams.get().weaponRemovals)); // the weapons' records nothing has any more: freed, their ids gone
    QVR_TRACY_CALL("sv end: tips", tips::serverFrame()); // the map tips whose entity is gone (before its slot is reused)

    // Paused (!worldRan: single player's menu or console, `pause`, the ragdoll tool's or Rig Studio's hold) the world
    // stands: the hands still move (a headset's), but sweep, drag and push nothing (ropes5b).
    const bool ran = worldRan != 0;
    sv.stands      = !ran; // (the client's looping sounds are held: VR_SndHold)
    QVR_TRACY_CALL("sv end: leg sweep",
                   qvr::legsweep::serverFrame(
                       ran)); // a staff swept through a humanoid's legs knocks it down (its poses not yet kept)
    QVR_TRACY_CALL("sv end: flat leg sweep",
                   qvr::flatlegsweep::serverFrame(
                       ran)); // sweepkick: the flat crouched sweep's leg on its arc (vr_flatlegsweep.cpp)
    if (ran)
    {
        QVR_TRACY_CALL("sv end: foe grab",
                       qvr::foegrab::serverFrame()); // held enemies slowed and dragged (before their poses are kept)
    }
    // clang-format off
    QVR_TRACY_CALL("sv end: body contact", qvr::bodycontact::serverFrame(ran)); // a player and a monster overlapping (a hold let go of) pushed apart
    QVR_TRACY_CALL("sv end: hit model poses", qvr::hitmodel::serverFrame()); // precise hits: the client's lerp of the monsters' poses and steps, kept
    QVR_TRACY_CALL("sv end: lag compensation", qvr::lagcomp::serverFrame()); // the players' and monsters' places and poses kept (a remote client's shots)
    // clang-format on
    qvr::loadouts::oddsFrame(); // the Loadout Rules window's odds, when it asks (closed: nothing; paused too)
    qvr::disarmviz::serverFrame(); // Show Disarm Volumes: the fists measured against the armed humanoids' weapons (off: nothing)
    QVR_TRACY_CALL("sv end: axe stick",
                   qvr::axestick::serverFrame(ran)); // thrown axes stuck in things go with them (after the poses above)
    QVR_TRACY_CALL("sv end: explosion debris",
                   qvr::explosiondebris::serverFrame()); // the explosions' chunks: new ones launched, the ended gone, the fades
    QVR_TRACY_CALL("sv end: drill bores",
                   qvr::drill::serverFrame(ran)); // a running drill bit against the walls (vr_drill.cpp)
    QVR_TRACY_CALL("sv end: blast craters",
                   qvr::blastcarve::serverFrame()); // the explosions' craters: the world promoted, then cut (a step a frame)
    QVR_TRACY_CALL("sv end: carve supports",
                   qvr::carvesupport::serverFrame()); // a torch whose wall, a flame whose pedestal a carve took (vr_carvesupport.cpp)
    QVR_TRACY_CALL("sv end: doors blown off",
                   qvr::geomoddoors::serverFrame()); // unlocked doors off their hinges (a blast's, a frame carved away)
    QVR_TRACY_CALL("sv end: carve floods",
                   qvr::geomodwater::serverFrame()); // a crater that broke into a liquid flooded, rising, splashing
    qvr::portals::sendScenes();
    QVR_TRACY_CALL("sv end: carve records",
                   qvr::geomodnet::serverFrame()); // the carved world's edits to the remote clients that replay them
    QVR_TRACY_CALL("sv end: shot-out lights",
                   qvr::shootlights::serverFrame()); // the lamps hit this frame: flickers, breaks (vr_shootlights.cpp)
    QVR_TRACY_CALL("sv end: limb models",
                   qvr::limbmodel::spawnFrame()); // a kind of monster first spawned now: its limbs made ahead of its first cut
    QVR_TRACY_CALL("sv end: rig sequences",
                   qvr::rigseq::serverFrame()); // QC's Rig Studio sequences: started, their events sent to QC (vr_rigseq.cpp)
    QVR_TRACY_CALL("sv end: armour",
                   qvr::agarmor::serverFrame()); // the armed humanoids' armour sent where it changed (vr_agarmor.cpp)
    qvr::arenaxray::serverFrame(); // the arena's last foes marked or not, sent where it changed (vr_arenaxray.cpp)
    qvr::attach::serverFrame();    // the weapons' attachments, sent where they changed (vr_attach.cpp)
    qvr::humlook::serverFrame();   // the armed humanoids' recolours by weapon, sent where they changed (vr_humlook.cpp)
    qvr::playercolour::serverFrame(); // every player's colour and clothes flag, sent when one changed (clothhue)
    QVR_TRACY_CALL("sv end: climbable ropes",
                   qvr::climbrope::serverFrame(
                       worldRan != 0)); // the climbable ropes stepped, pushed, sent (vr_climbrope.cpp; paused: they stand)
    const auto* localView = clientworld::local();
    if (localView)
        localView->studioFrame(); // the Rig Studio's scene: its subject made and held (nothing while closed)

    // The next move read starts the next frame's buttons and bits (VR_MoveMerges; any protocol: the buttons too).
    for (int i = 0; i < svs.maxclients; ++i)
    {
        clientBits.get(i).moves = 0;
        qvr::netrag::logServerFrame(i);
    }

    if (!vrProtocol())
    {
        return;
    }

    // This frame's VR bits become next frame's "previous" bits. The player's own .vrbits0 too: a frame with no move
    // from his client (a dedicated server's frame between two of his moves, bunched moves) keeps it as it was, and an
    // edge (a grip pressed or let go) was seen again every such frame (a let-go noted twice: QC's grip times moved on).
    const int vrbitsOfs = fields().vrbits0;
    for (int i = 0; i < svs.maxclients; ++i)
    {
        ClientBits& bits   = clientBits.get(i);
        bits.previousFrame = bits.received;
        // (a bot has no connection and no moves: its own QC sets its bits)
        const bool     mover = svs.clients[i].active && svs.clients[i].netconnection;
        edict_t* const ent   = mover ? svs.clients[i].edict : nullptr;
        if (ent && vrbitsOfs >= 0)
        {
            const int now = static_cast<int>(fieldFloatOr(ent, vrbitsOfs, 0.f));
            setFieldFloat(ent,
                          vrbitsOfs,
                          static_cast<float>((now & ~(currentBitsMask << 1)) | ((bits.received & currentBitsMask) << 1)));
        }
    }

    writeAvatars(); // the other players' heads and hands to each client that sees them

    qvr::flatpress::serverFrame(); // (flatpressmp) every flatscreen joining client's button reach found on the server's
                                   // VM, sent to him alone (QVR_SVC_FLATPRESS); the host's own is found in apply

    // Late precaches (setmodel on an unprecached model, precache_* after load).
    broadcastNewPrecaches(sv.model_precache, precaches.get().models, QVR_SVC_PRECACHE_MODEL);
    broadcastNewPrecaches(sv.sound_precache, precaches.get().sounds, QVR_SVC_PRECACHE_SOUND);
    serverrules::serverFrame(); // a server rule changed: every client gets the new value

    if (localView)
        localView->recordFrame(); // the motion recorder's sample of this server frame
    qvr::fatigue::serverFrame();  // vr_debug_stamina_hold
}

namespace qvr::server
{
effects::Slots& effectSlots()
{
    return datagrams.get().effects;
}
void publishOrdered(const sizebuf_t& msg)
{
    datagrams.get().ordered.submit(sv.reliable_datagram, msg);
}


bool isBot(int slot)
{
    if (!sv.active || slot < 0 || slot >= svs.maxclients || svs.clients[slot].active || slot + 1 >= sv.qcvm.num_edicts)
    {
        return false;
    }
    const FieldOffsets& f   = fields();
    edict_t* const      ent = EDICT_NUM(slot + 1);
    return !ent->free && ent->v.modelindex != 0.f && f.ishuman >= 0 && fieldFloatOr(ent, f.ishuman, 1.f) == 0.f &&
           qvr::entclass::is(ent, qvr::entclass::Kind::Player);
}

bool botHeld(edict_t* bot, int hand, view::HeldPlace& out)
{
    const FieldOffsets& f = fields();
    const int index = hand ? SV_ModelIndex(PR_GetString(bot->v.weaponmodel)) : modelIndexOfField(bot, f.weaponmodel2);
    qmodel_t* const          model = botModel(index);
    const progs::HandFields& hf    = progs::handFields(hand);
    if (!model || hf.pos < 0 || hf.rot < 0)
    {
        return false;
    }
    return view::placeHeld(model, hand, fieldVec(bot, hf.pos), fieldVec(bot, hf.rot), out);
}

void testBotLean(int slot, float leanHold)
{
    botLeanTest.get() = BotLeanTest{slot, za::clamp(leanHold, 0.f, 1.f)};
}

bool localContacts()
{
    if (isDedicated || !svs.clients)
        return false;
    for (int i = 0; i < svs.maxclients; ++i)
    {
        const auto& c = svs.clients[i];
        if (c.active && c.netconnection && !NET_QSocketIsLocal(c.netconnection))
            return false;
    }
    return true;
}

bool avatarPose(int slot, playerhit::Pose& out, bool includeHidden)
{
    if (!sv.active || slot < 0 || slot >= svs.maxclients)
    {
        return false;
    }
    const client_t&         c     = svs.clients[slot];
    const ClientMove* const m     = clientMoves.get(slot).valid ? &clientMoves.get(slot) : nullptr;
    const bool              bot   = isBot(slot);
    edict_t* const          ent   = c.active ? c.edict : EDICT_NUM(slot + 1);
    int                     build = 0;
    float                   scale = 1.f;
    if ((!bot && (!c.active || !c.spawned || !c.edict || !m)) ||
        (!mpavatar::calibration::contactBody(slot, build, scale) && !includeHidden))
    {
        return false;
    }
    const glm::vec3 origin{ent->v.origin[0], ent->v.origin[1], ent->v.origin[2]};
    // (writeAvatars' head, body yaw and hands: what every client poses his body from)
    out.head = m ? m->move.headPos - m->base : botHead(ent);
    out.yaw  = m ? (m->move.body.valid ? m->move.body.yaw : m->move.headAngles[YAW]) : ent->v.v_angle[YAW];
    for (int h = 0; h < 2; h++)
    {
        const progs::HandFields& hf    = progs::handFields(h);
        const glm::vec3          field = hf.pos >= 0 ? fieldVec(ent, hf.pos) : glm::vec3{0.f};
        const bool               drawn = m && m->move.drawn[h].flags != 0;
        out.hasHand[h]                 = drawn || ((!m || includeHidden) && field != glm::vec3{0.f});
        out.hand[h]                    = drawn ? m->move.drawn[h].handOrigin - m->move.origin : field - origin;
    }
    out.m2w   = units::perMetre * scale;
    out.floor = ent->v.mins[2];
    out.prone = hull::isProne(ent);
    out.lean  = m && m->move.body.valid ? m->move.body.leanHold
                                        : (botLeanTest.get().slot == slot ? botLeanTest.get().leanHold : 0.f);
    return true;
}

static void plateLocations_f()
{
    const int             player = Cmd_Argc() == 2 ? Q_atoi(Cmd_Argv(1)) : 0;
    const int             slot   = player > 0 ? player - 1 : -1;
    const progs::ServerVm vm;
    edict_t*              e         = progs::playerBySlot(slot);
    int                   nearCount = 0, split = 0;
    if (e && !e->free)
    {
        const glm::vec3 origin{e->v.origin[0], e->v.origin[1], e->v.origin[2]};
        for (int piece = 0; piece < agarmor::NumPieces; ++piece)
        {
            glm::vec3 mid{}, a{}, b{};
            agarmor::plateWhere(e, piece, 0, &mid.x);
            nearCount += glm::distance(mid, origin) < 80.f;
            if (piece == agarmor::Helmet)
                continue;
            agarmor::plateWhere(e, piece, 6, &a.x);
            agarmor::plateWhere(e, piece, 7, &b.x);
            split += glm::distance(a, b) > 0.01f && glm::distance(a, mid) < 20.f && glm::distance(b, mid) < 20.f;
        }
    }
    Con_Printf("plate_locations: player %d near %d split %d\n", slot + 1, nearCount, split);
}

// vr_dumpplayer: prints the local player's VR fields as the server sees them.
void dumpPlayer_f()
{
    if (!sv.active || !bindings().isVrProgs)
    {
        Con_Printf("vr_dumpplayer: no server running Quake VR progs\n");
        return;
    }

    // vr_dumpplayer [client]: 1 (the default) is the first client (a listen server's own player).
    const int client = Cmd_Argc() > 1 ? Q_atoi(Cmd_Argv(1)) : 1;
    if (client < 1 || client > svs.maxclients || !svs.clients[client - 1].active)
    {
        Con_Printf("vr_dumpplayer: no active client %d\n", client);
        return;
    }
    edict_t*            ent = svs.clients[client - 1].edict;
    const FieldOffsets& f   = fields();
    const auto          vec = [&](const char* name, int ofs)
    {
        const glm::vec3 v = fieldVec(ent, ofs);
        Con_Printf("  %-14s %8.2f %8.2f %8.2f\n", name, v.x, v.y, v.z);
    };

    Con_Printf("origin         %8.2f %8.2f %8.2f\n", ent->v.origin[0], ent->v.origin[1], ent->v.origin[2]);
    vec("v_viewangle", f.v_viewangle);
    vec("handpos", f.handpos);
    vec("handrot", f.handrot);
    vec("handvel", f.handvel);
    vec("headpos", f.headpos);
    vec("muzzlepos", f.muzzlepos);
    vec("offhandpos", f.offhandpos);
    vec("offmuzzlepos", f.offmuzzlepos);
    Con_Printf("  vrbits0 %d  button3 %g  weapon %g  weapon2 %g\n",
               static_cast<int>(fieldFloatOr(ent, f.vrbits0, 0.f)),
               fieldFloatOr(ent, f.button3, 0.f),
               ent->v.weapon,
               fieldFloatOr(ent, f.weapon2, 0.f));
}

void stopSounds(edict_t* ed)
{
    if (sv.active && qcvm == &sv.qcvm)
    {
        silence(ed, true, "(its loop stopped: silenced)");
    }
}

void learnSoundLoops()
{
    const double t0 = Sys_DoubleTime();
    soundLoopsFor();
    for (int num = 1; num < MAX_SOUNDS && sv.sound_precache[num]; num++)
    {
        if (soundLoops.isLoop[static_cast<za::SizeT>(num)] < 0)
        {
            (void)soundLoops_(num);
        }
    }
    VR_TimeAdd("  the sounds read for their loops (vr_snd_loops)", Sys_DoubleTime() - t0); // (a fixed label: summed by it)
}

void resetClients()
{
    // A client may remain connected across a map change. Retain its input edges and
    // budgets but discard world-space poses and force the next avatar keyframe.
    for (int i = 0; i < MAX_SCOREBOARD; ++i)
    {
        clientMoves.get(i).valid = false;
        avatarsSent.get(i)       = {};
    }
    // The sound loops (by entity and sound number) forgotten too: a restart, a loaded game or a changelevel of the same
    // map keeps sv.worldmodel and sv.name, but its sounds' precache order may differ (skill, Randomized Enemies).
    soundLoops.world = nullptr;
}

void avatarCounts(int& sent, int& skipped, long long& bytes)
{
    sent    = avatarStats.sent;
    skipped = avatarStats.skipped;
    bytes   = avatarStats.bytes;
}

namespace
{
// Forgotten with the server's world (vr_mem.hpp's resets): the clients' moves, the avatars sent, the sounds' loops.
mem::Reset serverWorldReset{"server", mem::ResetEvent::ServerWorld, mem::ResetPhase::State, &resetClients};
} // namespace

float remoteHeadHeight(int slot)
{
    const auto& m = clientMoves.get(slot);
    return m.valid ? m.remoteHeight : -1.f;
}

const VrKick* impulseKick(const edict_t* player, float* yaw)
{
    const int slot = progs::clientSlot(player);
    if (slot < 0 || slot >= MAX_SCOREBOARD)
        return nullptr;
    const auto& strike = clientBits.get(slot).impulses.delivered;
    if (!strike.pose.tracked())
        return nullptr;
    if (yaw)
        *yaw = strike.yaw;
    return &strike.pose;
}

const VrMove* clientMove(const edict_t* player)
{
    const ClientMove* m = clientMoveOf(player);
    return m ? &m->move : nullptr;
}

bool holsterPoint(edict_t* player, int slot, glm::vec3& out)
{
    const ClientMove* m = clientMoveOf(player);
    if (!m || !m->move.holsters.valid || slot < 0 || slot >= VrDrawnHolsters::count)
    {
        return false;
    }
    out = glm::vec3{player->v.origin[0], player->v.origin[1], player->v.origin[2]} + m->move.holsters.at[slot] -
          m->move.origin;
    return true;
}

CommandCounts commandCounts(int clientNum)
{
    if (clientNum < 0 || clientNum >= MAX_SCOREBOARD)
    {
        return {0, 0, static_cast<int>(cmdBurst)};
    }
    const CommandBudget& b = commandBudgets.get(clientNum);
    return {b.used, b.dropped, static_cast<int>(b.least)};
}

int mergedMoves(int clientNum)
{
    return clientNum >= 0 && clientNum < MAX_SCOREBOARD ? clientBits.get(clientNum).merged : 0;
}

int impulsesRun(int clientNum)
{
    return clientNum >= 0 && clientNum < MAX_SCOREBOARD ? clientBits.get(clientNum).impulsesRun : 0;
}

void rebaseHands(edict_t* player)
{
    ClientMove* m = clientMoveOf(player);
    if (!m || m->base == glm::vec3{0.f})
    {
        return;
    }
    const glm::vec3 origin{player->v.origin[0], player->v.origin[1], player->v.origin[2]};
    const glm::vec3 delta = origin - m->base;
    if (delta == glm::vec3{0.f})
    {
        return;
    }
    m->base = origin;

    VrMove&             move = m->move;
    const FieldOffsets& f    = fields();
    setFieldVec(player, f.headpos, fieldVec(player, f.headpos) + delta);
    for (VrHandMove& hand : move.hands)
    {
        hand.pos += delta;
        hand.tracked += delta;
        hand.throwPos += delta;
    }
    move.lampLens += delta; // (the stealth AI's view of his flashlight: vr_stealth.cpp)
    move.muzzlePos[0] += delta;
    move.muzzlePos[1] += delta;
    move.loadPort[0] += delta;
    move.loadPort[1] += delta;
    for (auto& box : move.magBox)
    {
        if (box[1] != glm::vec3{0.f})
        {
            box[0] += delta;
        }
    }
    move.headPos += delta;
    if (move.ammoPouch[3] != glm::vec3{0.f})
    {
        move.ammoPouch[0] += delta; // (the ammo pouch goes with the body)
        setAmmoPouch(player, move.ammoPouch);
    }
    // Re-evaluate crossing after walking, including a crossing on a release frame.
    for (int h = 0; h < 2; h++)
    {
        const auto& hand = move.hands[h];
        writeHandFields(player, origin, hand, h);
        const auto muzzle = portals::reachAlong(origin, hand.pos, move.muzzlePos[h]);
        glm::vec3  angles = move.shotRot[h];
        angles.y          = anglemod(angles.y + muzzle.yaw);
        setFieldVec(player, progs::handFields(h).muzzle, muzzle.position);
        setFieldVec(player, progs::handFields(h).shotRot, angles);
        const portals::Reach port = portals::reachAlong(origin, hand.pos, move.loadPort[h]);
        setFieldVec(player, progs::handFields(h).loadPortPos, port.position);
        setFieldVec(player, progs::handFields(h).loadPortAxis, port.turn * move.loadPortAxis[h]);
        setFieldVec(player, progs::handFields(h).loadPortFace, port.turn * move.loadPortFace[h]);
        setMagBox(player, h, origin, hand.pos, move.magBox[h]);
    }
}

float* clientHeadAngles(edict_t* player)
{
    ClientMove* m = clientMoveOf(player);
    return m ? &m->move.headAngles.x : nullptr;
}

void sendHaptic(edict_t* player, int hand, float delay, float duration, float frequency, float amplitude)
{
    sizebuf_t* msg = clientMessage(player);
    if (!msg)
    {
        return;
    }

    MSG_WriteByte(msg, svc_quakevr);
    MSG_WriteByte(msg, QVR_SVC_HAPTIC);
    MSG_WriteByte(msg, hand);
    MSG_WriteFloat(msg, delay);
    MSG_WriteFloat(msg, duration);
    MSG_WriteFloat(msg, frequency);
    MSG_WriteFloat(msg, amplitude);
}

// A knock on a player's drawn hand (a parried blow): `strength` units along `dir`, dying out.
void sendHandImpact(edict_t* player, int hand, float strength, const float dir[3])
{
    sizebuf_t* msg = clientMessage(player);
    if (!msg)
    {
        return;
    }

    MSG_WriteByte(msg, svc_quakevr);
    MSG_WriteByte(msg, QVR_SVC_HANDIMPACT);
    MSG_WriteByte(msg, hand);
    MSG_WriteFloat(msg, strength);
    for (int i = 0; i < 3; i++)
    {
        MSG_WriteFloat(msg, dir[i]);
    }
}

// A weapon a player's hand caught from a force grab, and where it was (vr_drawblend.cpp eases it into the hand).
void sendCatchBlend(edict_t* player, int hand, int ent, const float origin[3], const float angles[3])
{
    sizebuf_t* msg = clientMessage(player);
    if (!msg)
    {
        return;
    }

    MSG_WriteByte(msg, svc_quakevr);
    MSG_WriteByte(msg, QVR_SVC_CATCHBLEND);
    MSG_WriteByte(msg, hand);
    MSG_WriteShort(msg, ent);
    for (int i = 0; i < 3; i++)
    {
        MSG_WriteFloat(msg, origin[i]);
    }
    for (int i = 0; i < 3; i++)
    {
        MSG_WriteFloat(msg, angles[i]);
    }
}

void sendCollect(edict_t* player, int hand, int hotspot, int ent, int modelIndex, const float origin[3], const float angles[3])
{
    sizebuf_t* msg = clientMessage(player);
    if (!msg || msg->cursize > msg->maxsize - 64)
    {
        return;
    }

    MSG_WriteByte(msg, svc_quakevr);
    MSG_WriteByte(msg, QVR_SVC_COLLECT);
    MSG_WriteByte(msg, CLAMP(0, hand, 255));
    MSG_WriteByte(msg, CLAMP(0, hotspot, 255));
    MSG_WriteShort(msg, ent);
    MSG_WriteShort(msg, modelIndex);
    for (int i = 0; i < 3; i++)
    {
        MSG_WriteFloat(msg, origin[i]);
    }
    for (int i = 0; i < 3; i++)
    {
        MSG_WriteFloat(msg, angles[i]);
    }
}

void sendCollectSeen(edict_t* seen, int hand, int hotspot, int ent, int modelIndex, const float origin[3], const float angles[3])
{
    if (!seen || seen->free || !sv.worldmodel)
    {
        return;
    }
    for (int i = 0; i < svs.maxclients; ++i)
    {
        const client_t& c = svs.clients[i];
        if (!c.active || !c.spawned || !c.edict || !SV_VisibleToClient(c.edict, seen, sv.worldmodel))
        {
            continue;
        }
        sendCollect(c.edict, hand, hotspot, ent, modelIndex, origin, angles);
    }
}

// Spent casings out of the weapon in a player's hand (vr_shells.cpp): only that player's client
// draws them, from its own weapon model.
void sendEject(edict_t* player, int hand, int kind, int count, int flags, float delay)
{
    if (count <= 0 || !player)
    {
        return;
    }
    const auto write = [&](sizebuf_t* msg, bool other)
    {
        MSG_WriteByte(msg, svc_quakevr);
        MSG_WriteByte(msg, other ? QVR_SVC_EJECTOTHER : QVR_SVC_EJECT);
        if (other)
        {
            MSG_WriteShort(msg, NUM_FOR_EDICT(player));
        }
        MSG_WriteByte(msg, hand);
        MSG_WriteByte(msg, kind);
        MSG_WriteByte(msg, CLAMP(0, count, 255));
        MSG_WriteByte(msg, flags);
        MSG_WriteByte(msg, CLAMP(0, static_cast<int>(delay * 100.f + 0.5f), 255));
    };
    if (sizebuf_t* msg = clientMessage(player))
    {
        write(msg, false);
    }
    // (syncfix2) The others who see him: his casings out of his copy's weapon (8 B a shot each).
    if (svs.maxclients <= 1 || !sv.worldmodel)
    {
        return;
    }
    for (int i = 0; i < svs.maxclients; ++i)
    {
        const client_t& c = svs.clients[i];
        if (!c.active || !c.spawned || !c.edict || c.edict == player || !SV_VisibleToClient(c.edict, player, sv.worldmodel))
        {
            continue;
        }
        if (sizebuf_t* msg = clientMessage(c.edict))
        {
            write(msg, true);
        }
    }
}

void sendEjectGun(edict_t* gun, int kind, int count, int flags, float delay)
{
    if (count <= 0 || !gun || gun->free || !sv.worldmodel)
    {
        return;
    }
    for (int i = 0; i < svs.maxclients; ++i)
    {
        const client_t& c = svs.clients[i];
        if (!c.active || !c.spawned || !c.edict || !SV_VisibleToClient(c.edict, gun, sv.worldmodel))
        {
            continue;
        }
        if (sizebuf_t* msg = clientMessage(c.edict))
        {
            // (EJECTOTHER's layout; an entity past the players' is a gun: an older client ignores it)
            MSG_WriteByte(msg, svc_quakevr);
            MSG_WriteByte(msg, QVR_SVC_EJECTOTHER);
            MSG_WriteShort(msg, NUM_FOR_EDICT(gun));
            MSG_WriteByte(msg, 0);
            MSG_WriteByte(msg, kind);
            MSG_WriteByte(msg, CLAMP(0, count, 255));
            MSG_WriteByte(msg, flags);
            MSG_WriteByte(msg, CLAMP(0, static_cast<int>(delay * 100.f + 0.5f), 255));
        }
    }
}

void sendViewMessage(edict_t* player, const char* text, float seconds, bool arena)
{
    sizebuf_t* msg = clientMessage(player);
    if (!msg)
    {
        return;
    }
    MSG_WriteByte(msg, svc_quakevr);
    MSG_WriteByte(msg, arena ? QVR_SVC_ARENAMESSAGE : QVR_SVC_VIEWMESSAGE);
    MSG_WriteShort(msg, CLAMP(0, static_cast<int>(seconds * 10.f + 0.5f), 32767));
    MSG_WriteString(msg, text);
}

void sendShock(edict_t* player, int kind, const float org[3], float radius, float duration)
{
    sizebuf_t* msg = nullptr;
    if (shock::toOneClient(kind))
    {
        msg = clientMessage(player);
    }
    else if (sv.datagram.cursize <= MAX_DATAGRAM - 24)
    {
        msg = &sv.datagram;
    }
    if (!msg)
    {
        return;
    }

    MSG_WriteByte(msg, svc_quakevr);
    MSG_WriteByte(msg, QVR_SVC_SHOCK);
    MSG_WriteByte(msg, CLAMP(0, kind, 255));
    for (int i = 0; i < 3; i++)
    {
        MSG_WriteCoord(msg, org[i], sv.protocolflags);
    }
    MSG_WriteShort(msg, CLAMP(0, static_cast<int>(radius), 32767));
    // (In 1/50 s: 5 s at most; a body's lasting shock, kind 4, and a fire's smoulder, 5 and 6, in 1/4 s: 63 s.)
    MSG_WriteByte(msg, CLAMP(0, static_cast<int>(duration * (shock::quarterSeconds(kind) ? 4.f : 50.f) + 0.5f), 255));
    if (msg == &sv.datagram)
    {
        VR_BroadcastMessageEnd(); // a boundary
    }
}

void sendFired(edict_t* shooter, int hand)
{
    if (sv.datagram.cursize > MAX_DATAGRAM - 8)
    {
        return;
    }
    MSG_WriteByte(&sv.datagram, svc_quakevr);
    MSG_WriteByte(&sv.datagram, QVR_SVC_FIRED);
    MSG_WriteShort(&sv.datagram, NUM_FOR_EDICT(shooter));
    // (HAND_OFF, HAND_MAIN; 2 and 3 a stream weapon's flame from that hand + 2: vr_weaponfx.cpp streamed)
    // (4: a monster's own rocket tube, QC QVR_FIRED_ROCKET: AD's rocket soldier; else 255, a monster's gun)
    MSG_WriteByte(&sv.datagram, (hand >= 0 && hand <= 4) || firedSmoke(hand).count ? hand : 255);
    VR_BroadcastMessageEnd(); // a boundary
}

extern "C" void VR_FlushTracers()
{
    TracerBatch& tb = datagrams.get().tracerBatch;
    if (tb.count <= 0)
    {
        return;
    }
    const int n    = tb.count;
    tb.count       = 0;
    const int need = 5 + (n > 1 ? 1 : 0) + (n + 1) * 3 * coordBytes();
    if (sv.datagram.cursize + need > MAX_DATAGRAM - 32)
    {
        return;
    }
    MSG_WriteByte(&sv.datagram, svc_quakevr);
    MSG_WriteByte(&sv.datagram, n > 1 ? QVR_SVC_TRACER_BATCH : QVR_SVC_TRACER);
    MSG_WriteShort(&sv.datagram, tb.ent);
    MSG_WriteByte(&sv.datagram, tb.hand);
    for (int i = 0; i < 3; i++)
    {
        MSG_WriteCoord(&sv.datagram, tb.from[i], sv.protocolflags);
    }
    if (n > 1)
    {
        MSG_WriteByte(&sv.datagram, n);
    }
    for (int k = 0; k < n; k++)
    {
        for (int i = 0; i < 3; i++)
        {
            MSG_WriteCoord(&sv.datagram, tb.to[k][i], sv.protocolflags);
        }
    }
    VR_BroadcastMessageEnd(); // a boundary
}

void sendTracer(edict_t* shooter, int hand, const float from[3], const float to[3])
{
    const int    ent  = NUM_FOR_EDICT(shooter);
    const int    h    = hand == 0 || hand == 1 ? hand : 255; // (HAND_OFF, HAND_MAIN)
    TracerBatch& tb   = datagrams.get().tracerBatch;
    const bool   same = tb.count > 0 && tb.count < 32 && tb.ent == ent && tb.hand == h && tb.from[0] == from[0] &&
                        tb.from[1] == from[1] && tb.from[2] == from[2];
    if (!same)
    {
        VR_FlushTracers();
        tb.ent     = ent;
        tb.hand    = h;
        tb.from[0] = from[0];
        tb.from[1] = from[1];
        tb.from[2] = from[2];
    }
    tb.to[tb.count][0] = to[0];
    tb.to[tb.count][1] = to[1];
    tb.to[tb.count][2] = to[2];
    tb.count++;
    if (tb.count >= 32)
    {
        VR_FlushTracers();
    }
}

void init()
{
    debris::registerCommands();
    Cmd_AddCommand("vr_prop_query_test", progs::propQueriesTest_f);
    Cmd_AddCommand("vr_gamecode", progs::gameCode_f);
    Cmd_AddCommand("vr_forcegrab_grid_stats", progs::forcegrabGridStats_f);
    Cmd_AddCommand("vr_test_remove", progs::testRemove_f);
    Cmd_AddCommand("vr_model_check", progs::modelCheck_f);
    Cmd_AddCommand("vr_dumpplayer", dumpPlayer_f);
    Cmd_AddCommand("vr_plate_locations", plateLocations_f);
    Cmd_AddCommand("vr_think_spread_stats", VR_ThinkSpreadStats); // vr_physics.cpp
    Cmd_AddCommand("vr_snd_loops", soundLoops_f);
    Cmd_AddCommand("vr_net_stats", netStats_f);
    Cmd_AddCommand("vr_net_broadcast_report", broadcastReport_f); // [reset]: the broadcast's bytes sent and culled (B13b)
    Cmd_AddCommand("vr_net_reliable_test", netReliableTest_f);
    serverrules::registerServerCommands(); // (a dedicated server's vr_serverrules)
    foegrab::init();
    legsweep::init();
    bodycontact::init();
    meleeshow::init();
    ledges::init();
}

// Everything precached while loading is in the serverinfo that clients receive.
void onSpawnServerAfterLoad()
{
    if (isDedicated || svs.maxclients > 1)
        mapcheck::prepareServerMap();
    precaches.get().models = precacheCount(sv.model_precache);
    precaches.get().sounds = precacheCount(sv.sound_precache);
    precaches.get().recent.clear();
    serverrules::serverReset(); // (the clients get every rule with their spawn state)
}

} // namespace qvr::server
