// vr_progs.hpp -- Quake VR's view of the server QuakeC VM.
//
// The VR progs keep the vanilla system-defs layout (CRC 5927); everything VR-specific is an
// ordinary QC field, global or function that the engine resolves by name when progs load.
// A progs without them (e.g. vanilla id1) simply runs with VR gameplay disabled.

#pragma once

#if defined(QVR_CLIENT_TU) || defined(QVR_SHARED_TU)
    #error "Server-only header included by client code"
#endif

#include "q_types.h"
#include <glm/vec3.hpp>
#include "q_defs.h"
#include "q_limits.h"
#include "strl_fn.h"
#include "pr_comp.h"
#include "progs.h"
#include "server.h"
#ifndef QVR_SERVER_TU
    #include "client.h"
#endif
#include "cvars/vr_cvars_knockdown.hpp"
#include "cvars/vr_cvars_misc_c.hpp"
#include "cvars/vr_cvars_misc_r.hpp"
#include "cvars/vr_cvars_prone.hpp"

namespace qvr::progs
{

inline constexpr int firstExtSpawnParm = 17;
inline constexpr int lastExtSpawnParm  = 77; // (77: the carried weapons' attachments, QC/vr_attach.qc; 51..56: Dawn of
                                             // the Machine's upgrades and bloody weapons, QC/vr_mg3_defs.qc; 57..72:
                                             // Arcane Dimensions' level state, QC/vr_ad_bridge.qc; 73: the magnetic
                                             // holsters' bindings, QC/vr_magholster.qc; 74: bullet time's meter,
                                             // QC/client.qc; 75: the armour plates shown, QC/client.qc; 76: Dwell's
                                             // weapon variants carried, QC/dwell/dw_items.qc)
inline constexpr int numExtSpawnParms = lastExtSpawnParm - firstExtSpawnParm + 1;

// Offsets (in floats, from edict_t::v) of the VR entity fields; -1 when absent.
struct FieldOffsets
{
#define QVR_FIELD(name) int name{-1};
#include "vr_fields.inc"
#include "Zancle/Base/SizeT.hpp"
#undef QVR_FIELD
};

// The melee history's fields (QC vr_melee.qc: a hand's blow keeps its last poses in a ring; the melee builtins read
// it): the arrays' first elements (FTEQCC names them "mh_hdt[0]"...), each VR_MELEE_HISTORY long (vr_melee_shared.h).
// `valid` when all were found, the arrays that long.
struct MeleeHistoryFields
{
    bool valid{false};
    int  hfar{-1};   // .vector mh_hfar[]: the far end's velocity at each pose
    int  hgrip{-1};  // .vector mh_hgrip[]: the grip's
    int  hwrist{-1}; // .vector mh_hwrist[]: the wrist's
    int  hdt{-1};    // .float mh_hdt[]: each pose's time step (0: none, the ring's end)
    int  hi{-1};     // .float mh_hi: the newest pose's index
    int  vgrip{-1};  // .vector mh_vgrip, mh_vfar: the grip's and the far end's velocity now
    int  vfar{-1};
    int  rgrip{-1}; // .vector mh_rgrip: the grip now (from the head, in the play space)
};

// One hand's fields of the player (handFields: index 1 the main hand's, 0 the off hand's), from FieldOffsets.
struct HandFields
{
    int pos{-1};          // .handpos / .offhandpos
    int rot{-1};          // .handrot / .offhandrot
    int held{-1};         // .mainhand_held / .offhand_held
    int muzzle{-1};       // .muzzlepos / .offmuzzlepos
    int shotRot{-1};      // .shotrot / .offshotrot
    int loadPortPos{-1};  // .loadportpos / .offloadportpos
    int loadPortAxis{-1}; // .loadportaxis / .offloadportaxis
    int loadPortFace{-1}; // .loadportface / .offloadportface
    int throwVel{-1};     // .handthrowvel / .offhandthrowvel
    int avel{-1};         // .handavel / .offhandavel
};

// Resolved for sv.qcvm each time progs are loaded.
struct Bindings
{
    bool               isVrProgs{false};
    FieldOffsets       fields;
    MeleeHistoryFields melee;
    HandFields         hands[2]; // [0] the off hand's, [1] the main hand's

    func_t OnSpawnServerBeforeLoad{0};
    func_t OnSpawnServerAfterLoad{0};
    func_t OnLoadGame{0};
    func_t Motion_Sample{0}; // the motion recorder's (QC vr_motion.qc)
    func_t Motion_Equip{0};
    func_t Dummy_Replay{0};    // a motion take's strike of the training dummy (QC vr_dummy.qc)
    func_t Dummy_RetypeAll{0}; // the training dummies as vr_dummy_type has them, now (QC vr_dummy.qc)
    func_t Probe_Kinds{0};     // one of each kind of monster that can appear later, as the map spawns (QC vr_probe.qc)
    func_t Carry_Handtouch{0}; // a thing a hand can carry (QC vr_carry.qc VR_Carry_Setup): taken by the fist's touch
    func_t Scene_Clean{0};     // Debug > Cheats and Recording's cleanups (QC vr_cheats.qc; vr_cheats.cpp)
    func_t Ragdoll_Handtouch{0}; // a ragdoll's limb under a hand (QC vr_carry.qc; vr_box3d.cpp gives it to a ragdoll)
    // A carried prop's touch: QC forcegrabbable_touch and those that only call it (a rock's or a brick's, a crate's
    // piece's, a thrown weapon's: vr_physics.cpp's touch spares the calls that can do nothing).
    func_t propTouches[4]{};
    func_t gibTouch{
        0}; // QC VR_Gib_Touch: a loose gib's or head's (vr_physics.cpp's touch spares its calls that can do nothing, B13b)
    func_t RunRefusesEnt{0}; // QC VR_Run_RefusesEnt: a thing the run refuses (Melee Only) shows no loot beam (vr_server.cpp)
    func_t LooseGunTakes{0}; // QC wpnthrow_hand_takes: a hand on a loose gun takes it now (vr_physics.cpp gunUnderHand)
    func_t ClipSizeOf{
        0}; // a weapon's own magazine size, by id and record (QC VR_ClipSizeOf: vr_server.cpp, the ammo screens' warnings)
    func_t AxeStick_Plate{
        0}; // a thrown blade about to stick in a body: whether an unbroken plate stops it there (QC vr_axestick.qc)
    func_t AxeStick_Stuck{0}; // a thrown axe's blade stuck in something (QC vr_axestick.qc; vr_axestick.cpp)
    func_t AxeStick_Think{
        0}; // QC VR_AxeStick_Think: a stuck prop's (vr_axestick.cpp serverFrame; a weapon's own think runs it)
    // The ragdolls' per-frame QC (vr_box3d_step.cpp's callBodyHits, callRagImpacts, monsterFell; vr_box3d_ragdoll.cpp's
    // makeRagdollRoom): resolved here, not by name each frame (findFunction scans every function).
    func_t KdTrig_BodyHit{0};
    func_t RagImpact_Hit{0};
    func_t Crush_Ragdoll{0}; // a ragdoll crushed by a door (QC vr_crush.qc; vr_box3d_crush.cpp)
    func_t Flail_Hit{0}; // AD support: the death sergeant's flail's head striking (QC vr_ad_melee.qc; vr_box3d_flail.cpp)
    func_t Flail_Rattle{0}; // ... its chain rattling, the head swung fast
    func_t FireSupportGone{0}; // QC VR_Fire_SupportGone: a map torch's or flame's support carved away (vr_carvesupport.cpp)
    func_t Monster_Fall{0};
    func_t Knockdown_MakeRoom{0};
    func_t Stamina_Max{0}; // the stamina pool's size and what a player has left (QC vr_melee.qc: staminaMax, staminaLeft)
    func_t Stamina_Left{0};
    func_t Stamina_On{0}; // (staminaOn, staminaEffort: VR_Stamina_On, VR_Stamina_Effort)
    func_t Stamina_Effort{0};
    func_t Grapple_Taut{0};     // a grapple's rope went taut holding a player (QC VR_Grapple_Taut: the twang, the jolt)
    func_t Button_Handtouch{0}; // a wall button a hand presses (QC button_handtouch: func_button without health)
    func_t Button_Pressable{0}; // whether a button may be pressed now (QC VR_Button_Pressable: at rest, enabled)
    // The monster grab's QC (vr_foegrab.cpp's callQc and head zone), resolved here, not by name per call.
    struct FoeGrab
    {
        func_t HeadZone{0};
        func_t HeadLeft{0};
        func_t Released{0};
        func_t Strength{0};
        func_t Taken{0};
        func_t Throw{0};
        func_t HandOver{0};
        func_t Manhandle{0};
        func_t RagGrab{0}; // (VR_FoeGrab_RagGrab: a limb grab, vr_foegrab.cpp limbGrab)
        func_t BreakFree{0};
        func_t ShoveKeys{0}; // (VR_FoeGrab_ShoveKeys: a held one's Shove pose keys, vr_foegrab.cpp shoveOffStep)
        func_t NeckSnap{0};
        func_t Lift{0};
        func_t MonsterMass{0};  // VR_Grapple_MonsterMass
        func_t LegSweepDown{0}; // VR_LegSweep_Down
    } foegrab;
    // The arena's perk cards (QC vr_arena_perks.qc; vr_arenacards.cpp's poll and debug offer), resolved once per map.
    struct ArenaCards
    {
        func_t CardPick{0};
        func_t CardSerial{0};
        func_t CardCount{0};
        func_t CardBit{0};
        func_t Name{0};
        func_t What{0};
        func_t Model{0};
        func_t Colour{0};
        func_t CardTitle{0};
        func_t PoolSize{0};
        func_t CardsSeen{0};
        func_t DebugOffer{0};
    } arenaCards;

    float* spawnServerFromSaveFile{nullptr};
    // intermission_running: QC's intermission, the server's own (a dedicated server has no cl.intermission)
    float* intermissionRunning{nullptr};
    // vr_music_track: the CD track target_vr_music switched to (0: the map's own); sent at a connect (a loaded game)
    float* musicTrack{nullptr};
    // vr_map_content_seed: the map's content seed (srvrandom::mapSeed), set at its load; saved with the game
    float* mapContentSeed{nullptr};
    float* spawnLive{nullptr}; // vr_spawn_live: 1 round a spawn function run in a live game (box3d::spawnClass)
    float* fireSpots{nullptr}; // vr_fire_spots: the map's static flames that burn (QC vr_walltorch; vr_carve_support's report)
    float* agrHold{nullptr};      // vr_agr_hold: > 0 while a tool spawns (no armed replacement: progs::ToolSpawn)
    float* arHoldRoll{nullptr};   // vr_ar_hold_roll: 1 while a spawn's armour is its spawner's, not the skill's roll
    float* arBeastRolls{nullptr}; // vr_ar_beast_rolls: the beasts' skill rolls so far (the toolgun's armour test)
    float* playerTimeOffset{nullptr}; // vr_player_time_offset: the player's clock ahead of time (vr_timescale.cpp)
    float* handTimeScale{nullptr};    // vr_hand_time_scale: the hands' velocities to real time (timescale::handScale)
    float* arenaWave{nullptr};        // ar_wave: the wave in the field (vr_waveeditor's test: what Play started)
    float* arenaWaveAt{nullptr};      // ar_wave_at: when it began (0: none yet in this map)
    float* arenaPresetWaves{nullptr}; // ar_preset_n: the waves of the preset playing (0: Default)
    // The armed humanoids' one-call lookups' results, QC globals they set as traceline sets trace_* (vr_builtins_held.inc):
    // agposekey's key parts (vr_agk_k_rp, _rr, _lp, _lr, _er, _el, _t, _gp, _gr), agdrawnframe's weapon frame (vr_ag_df_o,
    // _fw, _up), agweaponextent's ends (vr_ag_wx_back, _front). Null: no such global (then not set).
    float* agkPart[9]{};
    float* agDrawn[3]{};
    float* agExtent[2]{};
    // agposesend's pose (QC vr_armedgrunt_pose.qc VR_AGP_Pose's globals, in AgPoseGlobal's order). Any null: QC writes it.
    enum AgPoseGlobal
    {
        agpWr,
        agpV,
        agpFw,
        agpUp,
        agpF,
        agpR,
        agpWo,
        agpWl,
        agpVl,
        agpFwl,
        agpUpl,
        agpTq,
        agpElr,
        agpEll,
        agkGp,
        agkGr,
        agkLp,
        agkLr,
        agpWaist,
        agPoseCount
    };
    float* agPose[agPoseCount]{};
    float* blowLine[3]{}; // blowline's (vr_blowline.cpp): vr_blow_a, vr_blow_b, vr_blow_more
    float* extSpawnParms[numExtSpawnParms]{};
};

[[nodiscard]] const Bindings& bindings();
// A tool's spawn (the toolgun, the Rig Studio, the ragdoll tool) while one stands: the plain monster it names, never
// its armed replacement (vr_agrunt_repl, vr_agknight: QC vr_agr_hold, read by VR_AGR_Replace and VR_AKN_Replace; QC's
// own spawner, VR_Test_Spawn, holds it too). The armed kinds are their own classes (monster_vr_grunt...).
// `ToolSpawn(false)` holds nothing: a spawn made as a map makes it (a scene's, toolact::spawnAsMap); an outer hold
// still stands.
struct ToolSpawn
{
    ToolSpawn() : ToolSpawn(true)
    {
    }
    explicit ToolSpawn(bool hold) : held{hold}
    {
        if (float* h = bindings().agrHold; h && held)
        {
            *h += 1.f;
        }
    }
    ~ToolSpawn()
    {
        if (float* h = bindings().agrHold; h && held)
        {
            *h -= 1.f;
        }
    }
    bool held{true};
    ToolSpawn(const ToolSpawn&)            = delete;
    ToolSpawn& operator=(const ToolSpawn&) = delete;
};

[[nodiscard]] inline const FieldOffsets& fields()
{
    return bindings().fields;
}

// Field accessors. Callers must check the offset is valid (isVrProgs guarantees the fields
// the engine needs; fall back gracefully for optional ones).
[[nodiscard]] inline float* fieldPtr(edict_t* ent, int ofs)
{
    // NOLINTNEXTLINE(clang-analyzer-core.NullPointerArithm): callers pass a live edict
    return reinterpret_cast<float*>(&ent->v) + ofs;
}

[[nodiscard]] inline float& fieldFloat(edict_t* ent, int ofs)
{
    return *fieldPtr(ent, ofs);
}

[[nodiscard]] inline int& fieldInt(edict_t* ent, int ofs) // func_t, string_t, entity
{
    return *reinterpret_cast<int*>(fieldPtr(ent, ofs));
}

[[nodiscard]] inline float fieldFloatOr(edict_t* ent, int ofs, float fallback)
{
    return ofs >= 0 ? fieldFloat(ent, ofs) : fallback;
}

// Optional fields: absent ones read as zero, and are not written.
[[nodiscard]] inline glm::vec3 fieldVec(edict_t* ent, int ofs)
{
    if (ofs < 0)
    {
        return glm::vec3{0.f};
    }
    const float* v = fieldPtr(ent, ofs);
    return {v[0], v[1], v[2]};
}

// Whether `ent` is the firing range's training dummy standing (QC vr_dummy.qc: its classname is its enemy's,
// vr_dummy_type's; .vr_dummy_kind marks it).
[[nodiscard]] inline bool isTrainingDummy(edict_t* ent)
{
    return fieldFloatOr(ent, fields().vr_dummy_kind, 0.f) > 0.f;
}

// The class a motion take knows a target by: its classname, "vr_dummy" for the training dummy whatever enemy it stands
// as (the takes' "target" and mon_class: a take of any enemy type replays against the dummy).
[[nodiscard]] inline const char* targetClass(edict_t* ent)
{
    return isTrainingDummy(ent) ? "vr_dummy" : PR_GetString(ent->v.classname);
}

[[nodiscard]] inline func_t fieldFunc(edict_t* ent, int ofs)
{
    return ofs >= 0 ? static_cast<func_t>(fieldInt(ent, ofs)) : 0;
}

inline void setFieldVec(edict_t* ent, int ofs, const glm::vec3& v)
{
    if (ofs >= 0)
    {
        float* f = fieldPtr(ent, ofs);
        f[0]     = v.x;
        f[1]     = v.y;
        f[2]     = v.z;
    }
}

inline void setFieldFloat(edict_t* ent, int ofs, float value)
{
    if (ofs >= 0)
    {
        fieldFloat(ent, ofs) = value;
    }
}

// A function of the current qcvm by name (0 when absent).
[[nodiscard]] func_t findFunction(const char* name);

// ---------------------------------------------------------------------------------------------------------------------
// Canonical engine-access helpers (docs/vr-port/CODE_STYLE.md, "Canonical helpers").

// The server's VM made current for a scope (RAII; as a console command or the host frame touching its edicts does).
struct ServerVm
{
    qcvm_t* old{nullptr};
    ServerVm()
    {
        PR_PushQCVM(&sv.qcvm, &old);
    }
    ~ServerVm()
    {
        PR_PopQCVM(old);
    }
    ServerVm(const ServerVm&)            = delete;
    ServerVm& operator=(const ServerVm&) = delete;
};

// The slot of this game's own client on the server it hosts: the loopback connection's (always 0 since the host's
// client takes slot 0 even in a loaded coop game: VR_CoopPickSlot, REVIEW_MP_2026-11-18 finding 3); -1 when not
// hosting, on a dedicated server, or before that client connects. Any current VM.
[[nodiscard]] int hostSlot();

// The client slot of server edict number `num` (a player's: 1 .. svs.maxclients), else -1. With clientSlot, the one
// place for the range check the per-player stores each wrote by hand (REVIEW_MP_2026-11-18 finding 17).
[[nodiscard]] inline int clientSlotOfNum(int num)
{
    const int slot = num - 1;
    return slot >= 0 && slot < svs.maxclients && slot < MAX_SCOREBOARD ? slot : -1;
}

// `player`'s client slot on this server (its edict a player's), else -1: null, the world, any other edict, no server.
// Measured against sv.qcvm's edicts, whichever VM is current, and never NUM_FOR_EDICT's Host_Error on a foreign pointer.
[[nodiscard]] inline int clientSlot(const edict_t* player)
{
    if (!player || !sv.active || !sv.qcvm.edicts || sv.qcvm.edict_size <= 0 ||
        (const byte*)player < (const byte*)sv.qcvm.edicts)
    {
        return -1;
    }
    return clientSlotOfNum(static_cast<int>(((const byte*)player - (const byte*)sv.qcvm.edicts) / sv.qcvm.edict_size));
}

// The local (listen) server's player, its own client's edict (hostSlot); null when not hosting or that client is not in
// the game. A dedicated server's: client 0's, as before (it has no own client).
[[nodiscard]] int             localPlayerSlot();
[[nodiscard]] inline edict_t* localPlayer()
{
    if (!sv.active || svs.maxclients < 1)
    {
        return nullptr;
    }
    const int slot = localPlayerSlot();
    return slot >= 0 && svs.clients[slot].active ? svs.clients[slot].edict : nullptr;
}

#ifndef QVR_SERVER_TU
// The own player as the client-side code asks after him (MP_PLAN.md, B9 review #6): one answer whoever runs him. Edict:
// this game hosts him (localPlayer); Client: a remote client, what the client has of him (the prediction's ground and
// water, its own map's brushes to trace against); None: neither (hosting with nobody in slot 0 yet, not connected, no map).
enum class OwnSource : int
{
    None,
    Edict,
    Client
};
[[nodiscard]] inline OwnSource ownSource()
{
    if (localPlayer())
    {
        return OwnSource::Edict;
    }
    return !sv.active && cls.state == ca_connected && cl.worldmodel ? OwnSource::Client : OwnSource::None;
}

// The own player on the ground and not swimming (his waterlevel under 2; ownSource's answer).
[[nodiscard]] inline bool ownStanding()
{
    switch (ownSource())
    {
        case OwnSource::Edict:
        {
            const edict_t* p = localPlayer();
            return (static_cast<int>(p->v.flags) & FL_ONGROUND) != 0 && p->v.waterlevel < 2.f;
        }
        case OwnSource::Client:
            return cl.onground && !cl.inwater;
        case OwnSource::None:
            break;
    }
    return false;
}

// The own player in water to his waist or deeper (waterlevel 2 or more; ownSource's answer: a remote client's from
// svc_clientdata's SU_INWATER, which is that) -- sysaudit2: a remote client's own water.
[[nodiscard]] inline bool ownInWater()
{
    switch (ownSource())
    {
        case OwnSource::Edict:
            return localPlayer()->v.waterlevel >= 2.f;
        case OwnSource::Client:
            return cl.inwater != 0;
        case OwnSource::None:
            break;
    }
    return false;
}

#endif

// The local server's first player slot, client 0's edict (edict 1), whether or not a client is in it yet; null when
// not hosting. After an `if(!sv.active) return;` guard (svs.maxclients is always at least 1) it is the old
// `EDICT_NUM(1)` with the server's VM current, and `svs.clients[0].edict`. Any current VM.
// deskseattools (SPLITSCREEN.md section 44, "Tools"): client 0 is seat 1's player (the headset's in mixed seats). The
// dev and debug tools (the studios, the toolgun's and the diag's test commands, the console's status prints) act for
// him by design; the studios refuse to open for another seat (seat::devToolRefused). Gameplay a seat triggers (the
// toolgun's picks and cheats, the vignette's shove) asks seatPlayer().
[[nodiscard]] inline edict_t* playerEdict()
{
    return sv.active && svs.maxclients >= 1 ? svs.clients[0].edict : nullptr;
}

// The player of the seat this code runs for (the current seat's client on this machine's server: localPlayer), else
// client 0's (playerEdict) as before: a dedicated server, or the seat's client not in the game yet. Null when not
// hosting. Any current VM.
[[nodiscard]] inline edict_t* seatPlayer()
{
    edict_t* const own = localPlayer();
    return own ? own : playerEdict();
}

// The local server's edict `num` in use (null: not hosting, out of range or free). Any current VM.
[[nodiscard]] inline edict_t* edictAt(int num)
{
    if (!sv.active || num <= 0 || num >= sv.qcvm.num_edicts)
    {
        return nullptr;
    }
    edict_t* ed = reinterpret_cast<edict_t*>(reinterpret_cast<byte*>(sv.qcvm.edicts) + num * sv.qcvm.edict_size);
    return ed->free ? nullptr : ed;
}

// fn(edict_t*) for each edict in use of the current VM, from number `first` up.
template <typename F>
void forEachEdict(int first, F&& fn)
{
    for (int i = first; i < qcvm->num_edicts; ++i)
    {
        edict_t* e = EDICT_NUM(i);
        if (!e->free)
        {
            fn(e);
        }
    }
}

// The edict in use of the current VM from number `first` up whose distance(e) is the least below `limit` (strictly:
// the first such on a tie; distance returns `limit` or more to skip one), or null; `bestOut` its distance (else limit).
template <typename F>
[[nodiscard]] edict_t* nearestBy(int first, float limit, F&& distance, float* bestOut = nullptr)
{
    edict_t* best     = nullptr;
    float    bestDist = limit;
    forEachEdict(first,
                 [&](edict_t* e)
    {
        const float d = distance(e);
        if (d < bestDist)
        {
            bestDist = d;
            best     = e;
        }
    });
    if (bestOut)
    {
        *bestOut = bestDist;
    }
    return best;
}

// QC function `fn` of the current VM run with `self` the world and up to three float parameters (time set to the VM's);
// false (nothing run) when fn is 0. qcFloat, qcText and qcVec read its return (0, "", `fallback` when not run).
inline bool callQc(func_t fn, float a = 0.f, float b = 0.f, float c = 0.f)
{
    if (!fn)
    {
        return false;
    }
    pr_global_struct->time = qcvm->time;
    pr_global_struct->self = EDICT_TO_PROG(qcvm->edicts);
    G_FLOAT(OFS_PARM0)     = a;
    G_FLOAT(OFS_PARM1)     = b;
    G_FLOAT(OFS_PARM2)     = c;
    PR_ExecuteProgram(fn);
    return true;
}

[[nodiscard]] inline float qcFloat(func_t fn, float a = 0.f, float b = 0.f, float c = 0.f)
{
    return callQc(fn, a, b, c) ? G_FLOAT(OFS_RETURN) : 0.f;
}

// The players' stamina pool (parries, shoves, blows and a climb's hang spend it), as QC owns it (vr_melee.qc
// VR_Stamina_Max, VR_Stamina_Left; his decision D8): its size (at least 1) and what `p` has left (0 .. staminaMax). On
// the server's VM; the caller's self, parameters and return are kept (a builtin's code may ask).
[[nodiscard]] float staminaMax();
[[nodiscard]] float staminaLeft(edict_t* p);
// Whether the pool is used at all (VR_Stamina_On: parries, shoves, blows or climbing spend it); false without the QC's.
[[nodiscard]] bool staminaOn();
// An effort of `p`'s costing `cost` (VR_Stamina_Effort, as a shove's or a blow's: it spends what it can, the rest comes
// back from now, the tiring breath as it goes low; `what` names it in the trace): the share of the cost paid, 0..1 (1
// without the QC's). The caller's self, parameters and return are kept.
float staminaEffort(edict_t* p, float cost, const char* what);
// `p` held by hook `h`'s rope, gone taut as he went away from it at `speed` (pmove::grappleStep): QC
// VR_Grapple_Taut(h, hand, speed), self `p`.
void grappleTaut(edict_t* p, edict_t* h, int hand, float speed);
// Whether `e` is a wall button a hand presses (its .handtouch QC's button_handtouch: a func_button that is not shot)
// and may be pressed now (VR_Button_Pressable: at rest, enabled), on the server's VM (flathandpress: vr_flatpress.cpp).
[[nodiscard]] bool handButton(edict_t* e);
// Whether `e` is a thing a hand carries (its .handtouch QC's VR_Carry_Handtouch, VR_Carry_Setup: a crate, an explosive
// box, a door's piece, a gib...): taken by the fist on its drawn surface (held::grabTouch), not by its entity box.
[[nodiscard]] bool handCarried(const edict_t* e);
[[nodiscard]] bool buttonPressable(edict_t* e);

// A QC global vector's value, by its name, from the loaded progs (the current VM's): false, `out` untouched, when there
// is none. For the engine's reads of QC constants it must not copy (design review 10: vr_agpose.cpp's qcConstants[]).
bool globalVec(const char* name, glm::vec3& out);
// A QC global entity set to `e`, by its name (the server's progs; a scan of the global definitions: not per frame):
// false when there is none. (geomoddoors: `activator` for a blown door's use, vr_geomoddoors.cpp.)
bool setGlobalEnt(const char* name, const edict_t* e);

inline void qcText(char* dst, za::SizeT size, func_t fn, float a = 0.f)
{
    const char* s = callQc(fn, a) ? PR_GetString(G_INT(OFS_RETURN)) : "";
    q_strlcpy(dst, s ? s : "", size);
}

// A builtin's (or a QC call's) vector parameter at `ofs` (OFS_PARM0...), its vector return now, and setting them.
[[nodiscard]] inline glm::vec3 vecParm(int ofs)
{
    const float* v = G_VECTOR(ofs);
    return {v[0], v[1], v[2]};
}

[[nodiscard]] inline glm::vec3 returnedVec()
{
    return vecParm(OFS_RETURN);
}

inline void setVecParm(int ofs, const glm::vec3& v)
{
    float* f = G_VECTOR(ofs);
    f[0]     = v.x;
    f[1]     = v.y;
    f[2]     = v.z;
}

inline void returnVec(const glm::vec3& v)
{
    setVecParm(OFS_RETURN, v);
}

[[nodiscard]] inline glm::vec3 qcVec(func_t fn, float a = 0.f, const glm::vec3& fallback = glm::vec3{0.f})
{
    return callQc(fn, a) ? returnedVec() : fallback;
}

// The player's per-hand fields (the main hand's or the off hand's: `hand` nonzero is the main hand, as `hand ? main :
// off` reads), -1 when absent.
[[nodiscard]] inline const HandFields& handFields(int hand)
{
    return bindings().hands[hand ? 1 : 0];
}

// Whether `player`'s hand `hand` (nonzero the main) is drawn off its tracked place by what it holds (a ragdoll, an enemy,
// a ledge, a prop in both hands, a tug, the fore-end: QC VR_Hand_HeldOff, its answer in .vr_hand_heldoff each
// PlayerPreThink). Its tracked place is a ghost's: it touches, presses and pushes nothing there (his note, 2026-11-01).
[[nodiscard]] inline bool handHeldOff(edict_t* player, int hand)
{
    const int bits = static_cast<int>(fieldFloatOr(player, fields().vr_hand_heldoff, 0.f));
    return (bits & (hand ? 2 : 1)) != 0;
}

// Whether the progs carry the QC tests (QC/vr_macros.qc QVR_TESTS; the release flavour leaves them out). True too while
// no progs are loaded (the main menu before any map): unknown, so nothing is claimed missing.
[[nodiscard]] bool qcTestsPresent();

// Binds the VR builtins declared "= #0" in QC (vr_builtins.cpp).
void bindBuiltins();

// Clears per-map builtin state (the QC's cvar handles, the wounds sent) with the server's world (its mem::Reset).
void resetBuiltinState();
// ED_Free (VR_OnEdictFree): a wounded entity's removal sent to the clients (QVR_SVC_WOUNDCLEAR).
void onEdictFree(edict_t* ed);
// A wound on entity num's model at org going dir (unit), QVR_WOUND_* kind (QC vr_wounds.qc), amount 0..255, extra: QC's
// woundevent sent from the engine (a held stump's blood on the hand: vr_box3d.cpp).
void sendWound(int num, const float* org, const float* dir, int kind, int amount, int extra);
// kicks: the wound events sent on entity `num` this map (tests: a blunt kick sends none).
[[nodiscard]] int woundEventsOn(int num);
// QC's particle2(org, dir, preset, count) sent from the engine (a native of QuakeC: vr_propthink.cpp).
void sendParticle2(const float* org, const float* dir, int preset, int count);
// vr_test_remove <entity number>: the entity removed, as QC's remove() (tests: its slot reused).
void testRemove_f();
// vr_model_check [1]: every entity's .modelindex against its .model, and the client's models against the server's
// (saved games and late precaches: Misc/quakevr/precache/precache_test.sh).
void modelCheck_f();
// The server's frame: a loaded save's warning (another build's: VR_ReadSaveInfo) centre printed once the player is in;
// or the game code's (progs.dat not this build's: the check at each progs load).
void loadNoticeFrame();
// vr_gamecode: where the game code (progs.dat) comes from and whether it is this build's (said again), the base dirs
// and the search path (Debug > Diagnostics; a player's "guns only props" report).
void gameCode_f();
// Client `client`'s stored level-start parm17..parm75 (numExtSpawnParms of them; parm1..16 are in its client_t): a coop
// save's per-player blocks (vr_coopsave.cpp).
[[nodiscard]] float* clientExtParms(int client);

} // namespace qvr::progs

namespace qvr::progs
{
void propQueriesTest_f();
void forcegrabGridStats_f();
} // namespace qvr::progs
