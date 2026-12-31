#if (defined(QVR_CLIENT_TU) || defined(QVR_SHARED_TU))
    #error "Wrong side for vr_api_progs.h"
#endif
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

// vr_api_progs.h -- vr_api.h's progs hooks (includes12: vr_api.h by area; a file includes the areas it
// calls): server QuakeC, the edict index, saves.

#ifndef QVR_VR_API_PROGS_H
    #define QVR_VR_API_PROGS_H

    #include "vr_api_types.h"
    #include "vr_api_startup.h"

    #ifdef __cplusplus
extern "C"
{
    #endif

    int VR_ServerIntermission(void); // Host_Savegame_f: the server's QC is in its intermission (intermission_running; vr_progs.cpp)
    // Host_InfStamina_f (infstamina, god's rules): player `ent`'s infinite stamina, nonzero: on (vr_fatigue.cpp).
    int  VR_InfiniteStamina(edict_t* ent);
    void VR_SetInfiniteStamina(edict_t* ent, int on);
    // Server QuakeC (pr_edict.c, pr_cmds.c, sv_main.c, host_cmd.c).
    void VR_OnProgsLoaded(void);               // end of PR_LoadProgs, with the loaded qcvm current
    void VR_OnSpawnServerBeforeLoad(void);     // SV_SpawnServer, before ED_LoadFromFile
    void VR_OnEntitySpawned(edict_t* ent);     // ED_LoadFromFile, after an entity's spawn function ran
    int  VR_Run_MonsterSpawning(edict_t* ent); // ED_LoadFromFile, before a map's entity spawns: Randomized Enemies'
                                               // swap, Enemy Count's copies of it (vr_runsetup.cpp)
    void VR_Run_MonsterRefused(edict_t* ent); // ... a swapped-in kind's spawn left nothing: refused on the map (vr_runsetup.cpp)
    void VR_Rules_SpawnerKeys(edict_t* ent); // ED_CallSpawn: Copper's spawner of several monsters keeps its keys (vr_runsetup.cpp)
    void VR_ED_SpawnKeys(edict_t* ent); // an entity made from a map entity's keys: its spawn function run (pr_edict.c)
    int VR_Run_MonsterCopy(edict_t* copy, edict_t* orig, int k); // ... after the map: its copy k (its keys parsed again)
                                                                 // placed beside it, 0: no room (vr_runsetup.cpp)
    void VR_Run_MonsterCopied(edict_t* copy,
                              edict_t* orig); // ... and spawned: its own box tested where it stands (vr_runsetup.cpp)
    void VR_Footsteps_Frame(void);            // SV_Physics, after the edicts: the enemies' footsteps (vr_footsteps.cpp)
    void VR_MonsterHealth_Frame(void); // SV_Physics, after the edicts: Monster Health's cut on monsters seen first (vr_mgroups.cpp)
    int         VR_AD_PelletsPass(const struct edict_s* mover,
                                  const struct edict_s* target); // AD support: projectile pellets pass one another
    const char* VR_Rules_SpawnName(const char* classname,
                                   int ours); // the spawn function's name by the map's ruleset (vr_rules.cpp): Quake
                                              // VR's, an imported ruleset's (ad_<classname>) or NULL
    const char* VR_Rules_KeyPrefix(
        void); // the map's ruleset's imported prefix ("ad_", "cu_") for its own map keys' fields, or NULL (vr_rules.cpp)
    const char* VR_Rules_KeyField(const char* key); // the field of a map key that is a second name in its code, or NULL
    int VR_Rules_ToolgunPrefixed(const char* classname,
                                 const char** plain); // the toolgun's ad_/cu_ variants: 0 none, 1 spawns, -1 refused (vr_rules.cpp)
    int VR_AD_SpawnsOutside(
        const char* classname); // AD support: outside AD's rules, AD's ad_<classname> spawns it (an artifact, a pickup, a ladder)
    int  VR_AD_ToolgunSpawnsOutside(const char* classname); // AD support: and the toolgun's (AD's backpacks too)
    int  VR_AD_SpawnOutsideNow(void);   // AD support: AD's world setup once a map, before the first such
    void VR_OnSpawnServerSpawned(void); // SV_SpawnServer, after ED_LoadFromFile (before the settling frames)
    void VR_OnClearMemory(
        void); // Host_ClearMemory, before the hunk (edicts, cl_entities, models) is freed: every pointer into it forgotten
    void VR_OnShutdownServer(
        void); // Host_ShutdownServer (a game switch's Mod_ResetAll follows, no Host_ClearMemory): the pool's reads of the world joined
    void VR_OnModelsResetting(void); // COM_SwitchGameInternal, before Mod_ResetAll: the same (a server never active skips the above)
    void VR_MonsterFell(edict_t* ent,
                        float    speed); // SV_Physics_Step, a walking monster landed at `speed` (QC VR_Monster_Fall)
    void VR_OnEdictFree(edict_t* ed);    // ED_Free (any VM's)
    void VR_OnEdictAlloc(edict_t* ed); // ED_Alloc (any VM's), the edict cleared: when the server's was made (.vr_born; vr_cheats.cpp)
    // The edict index (vr_edictindex.cpp): find() on .classname and findflags() on a few fields without walking every edict.
    // Every change to an edict's free flag, classname or watched fields reaches it through these (server VM; others ignored).
    void VR_EdictIndex_Touch(edict_t* ed); // the engine changed the edict (freed, taken, cleared, parsed, its classname set)
    void VR_EdictIndex_Reset(void);        // everything read again at the next query (a load)
    void VR_EdictIndex_StringSlot(
        int slot,
        int stable); // a known string's slot (re)assigned: stable when its text is never changed (PR_AllocString)
    void VR_EdictIndex_Address(int ofs, int watched); // QCPP_ADDRESS of a watched field (fieldwatch's value): its store to come
    void VR_EdictIndex_Stored(int ofs);               // QCPP_STOREP into ofs while some are pending (watchpending)
    qboolean VR_QCCpp_Run(func_t fnum); // vr_qccpp.cpp: the game code (Quake/game) runs the outermost call fnum (true: ran)
    void  VR_QCCpp_ProgsLoaded(void); // PR_LoadProgs: check the game code against the new progs
    byte* VR_QCCpp_BuiltinProgs(const char* filename,
                                qfileofs_t* size,
                                int*        crc,
                                qboolean fatal); // vr_qccpp.cpp: the server progs, the built-in image, *crc progs.dat's
                                                 // at the switch (nullptr: refused: CSQC, a mod's own progs.dat)
    void VR_EdictIndex_TopLevelDone(void);       // PR_ExecuteProgram, the server's outermost call returned
    int VR_EdictIndex_Find(int start, int field, const char* s); // PF_Find: the next match after start (0: none), -1 to walk
    int VR_EdictIndex_FindFlags(int start, int field, int flags); // PF_findflags: the same
    // SV_Physics's loop through the awake edicts only (questopt5-4; vr_edictindex.cpp physActive): the first awake edict in
    // [from, end) (end: none; -1: no index, walk), a visit done (asleep again if it left nothing to do), a think's frame
    // macro (OP_STATE: .nextthink set in C), a watched float field written in C (.modelindex, .nextthink, .movetype...).
    int  VR_EdictIndex_NextPhysics(int from, int end);
    void VR_EdictIndex_PhysicsVisited(int e);
    void VR_EdictIndex_Thinks(edict_t* ed);
    void VR_EdictIndex_FieldStored(edict_t* ed, int field);
    void VR_ClearMuzzleFlashes(void);      // SV_CleanupEnts
    void VR_EdictIndex_PhysicsCheck(void); // vr_edictindex_physcheck: the sleeping edicts checked (SV_Physics's start)
    // SV_Physics's start (questopt5-5): the MOVETYPE_NONE edicts asleep until their think (.nextthink, .nextthink2) can
    // fall due woken for this frame (sv_perf_off 256: no such sleep).
    void VR_EdictIndex_PhysicsWake(void);
    // The next edict after `from` in use with .modelindex not 0 (0: none; -1: no index or sv_perf_off 128: walk): the
    // entity send and Box3D's sync step through the edicts with a model (questopt5-4).
    int VR_EdictIndex_NextModel(int from);
    // findradius through the area grid (vr_findradius.cpp): an edict is tested by itself while it is "dirty" (its
    // origin, size or solid changed since it was linked, or it isn't linked); the rest are found through the grid.
    // (The searches themselves: pr_bicore.h's VR_FoundList_*, read through the game's RadiusList.)
    void VR_FindRadius_Dirty(edict_t* ed);  // the engine changed the edict's origin, size or solid, or unlinked it
    void VR_FindRadius_Linked(edict_t* ed); // SV_LinkEdict: its abs box set, about to go into the grid
    void VR_FindRadius_Reset(void);         // SV_ClearWorld: nothing linked
    void VR_FindRadius_MayMove(
        edict_t* ed); // the engine stored its velocity (or cleared FL_MONSTER/FL_CLIENT): findradiusmoving lists it
    int VR_FindRadius_MoverNear(const float* org, float rad); // QC movernear: a mover in range or the server is loading
    int VR_MonsterFrozen(struct edict_s* ent); // SV_Physics, past the clients: a living monster frozen (vr_freeze_monsters): skipped
    void VR_OnSpawnServerAfterLoad(void); // SV_SpawnServer, after serverinfo is sent
    int  VR_ServerMusicTrack(
        int mapTrack); // SV_SendServerinfo: the CD track (QC vr_music_track, set by target_vr_music; else the map's)
    void VR_OnBeginLoadGame(void); // Host_Loadgame_f, before SV_SpawnServer
    void VR_CheckLoadedReferences(
        int num_edicts); // Host_Loadgame_f, the edicts parsed: an entity reference past them is the world (a dev warning)
    void VR_OnLoadGame(void); // Host_Loadgame_f, after globals and edicts are restored
    // Saved games: after the light styles, `// qvr_save <format> progs <crc> build <build>` and `// qvr_model <i>
    // <name>` for the model precache list (SaveData_WriteHeader). VR_SAVE_FORMAT goes up when a save this build writes
    // would load wrong in an older one; a save of a newer format is refused (VR_ReadSaveInfo). A single player save is
    // still written as format 1 (VR_SAVE_FORMAT_SINGLE: older builds load it as before); a coop save is format 2 (older
    // builds refuse it: they would load its players' edicts as a single player game's).
    #include "vr_save_format.h"
    int VR_ReadSaveInfo(
        const char* text,
        const char* relname); // Host_Loadgame_f, before the old game ends: the save's build and models read (0: refused)
    // Coop saves (vr/vr_coopsave.cpp, MP_PLAN.md B4): per-player blocks in a save of more than one player.
    const char* VR_SaveCoopLines(
        void); // SaveData_Fill: the `// qvr_coop` lines ("" for a single player game; valid until the next fill)
    int  VR_ReadCoopLines(const char* text,
                          const char* relname); // VR_ReadSaveInfo: the loading save's blocks read (0: refused)
    int  VR_CoopSaveClients(void); // the loading save's players (its maxclients), 0 for a single player save
    int  VR_CoopSaveIsCoop(void);  // the loading coop save's `coop`
    void VR_CoopApplyLoad(void);   // Host_Loadgame_f, the edicts loaded: each slot's saved spawn parms given to it
    int  VR_CoopSlotLoaded(
        int slot); // a loaded game: that slot's edict is a loaded player's (1 for every slot of a single player save's)
    int VR_CoopSlotSpawned(
        int slot); // Host_Spawn_f: that slot spawned; 1: the loaded game may run (no saved player still connecting)
    int VR_CoopSlotDropped(int slot); // SV_DropClient: a saved player still to spawn left; 1: the loaded coop game may run now
    const char* VR_SaveBrushLines(
        void); // SaveData_Fill: the runtime brushes as the save's "// qvrb" lines (vr_brushes.cpp; "" none)
    const char* VR_SavePermanentLines(
        void); // SaveData_Fill: the map's permanent entities as the save's "// qvrperm" lines (vr_permanent.cpp; "" none)
    void VR_SaveVisualLines(const char** decals, const char** wet, const char** fx);
    void VR_ClimbRopeBeforeSave(void); // (ropefray) before a save snapshot: loose cut ropes' points into rope_shape
    void VR_GeomodBeforeSave(void); // (geomodsave) before a save snapshot: the craters under way carved whole (vr_blastcarve.cpp)
    void VR_RigStudioBeforeSave(void); // (rigposes) before a save snapshot: the Rig Studio's Compare grid gone (vr_rigstudio.cpp)
    void VR_RunNewGame(
        const char* map); // Host_Map_f: a new game; begun without the Run Setup's Start, the screen's mutators made the run's
    void VR_StoreSpawnParms(int client);   // after parm1..16 are copied from globals into a client_t
    void VR_RestoreSpawnParms(int client); // after parm1..16 are copied from a client_t into globals
    int  VR_ServerRandom(
        void); // the server's own rand() (vr_srvrandom.cpp): 0..0x7fff, apart from the client's effects' C library rand()
    void VR_ServerRandomMapLoad(void); // SV_SpawnServer: the server's stream seeded (sv_random_seed; 0: the clock)
    extern cvar_t sv_random_seed; // pr_cmds.c: the server's random numbers' seed at each map load (tests; 0: the clock's)
    int VR_ProbeRandom(void); // QC's random() while the kinds that can appear are made as a map loads (vr_progs.cpp): its own numbers, 0..0x7fff; -1 otherwise
    int VR_LatePrecacheModel(const char* name); // precache index for setmodel, or -1 if not allowed
    int VR_ModelIndexNotPrecached(const char* name); // SV_ModelIndex of a name never precached: late (0: unloadable), -1: the error
    int VR_DropToFloor(void);                        // start of PF_droptofloor: nonzero if it handled the call
    void VR_OnMakeStatic(edict_t* ent); // PF_makestatic, before the entity is freed (a static torch or flame: vr_debris.cpp)
    int VR_TossKeepsGround(struct edict_s* ent); // SV_Physics_Toss, when on the ground: nonzero to stay
    int VR_RigidToss(struct edict_s* ent); // SV_Physics_Toss, after thinking: nonzero if it moved the entity (.vr_rigid)
    void VR_MissileFlight(struct edict_s* ent); // Hint for local crater preparation after an unobstructed move.
    void VR_PortalToss(struct edict_s* ent); // SV_Physics_Toss, before the move: through a teleporter (vr_portals.cpp)
    void VR_PortalMonsterCross(
        struct edict_s* ent); // SV_Physics_Step, after its think: a monster through a paired teleporter (vr_portals.cpp)
    void VR_PortalTraceBegin(void); // PF_traceline: the last portal trace's crossings forgotten
    void VR_PortalTrace(const float     start[3],
                        const float     end[3],
                        int             type,
                        struct edict_s* passedict,
                        trace_t*        trace); // ... MOVE_PORTALS: on through the teleporters it crosses
    void VR_SelfShotMove(
        struct edict_s* missile,
        trace_t*        trace,
        const float end[3]); // SV_PushEntity: a hand's missile meeting its shooter's own drawn body first (vr_selfshot.cpp)
    int VR_PortalHitsOwner(struct edict_s* missile); // SV_MoveRun: nonzero if a missile was carried through a teleporter
                                                     // (VR_PortalToss): it meets its owner (Quake's owner rule off)
    void VR_PhysicsFrameEnd(void); // end of SV_Physics's entity loop: Box3D's world steps (vr_box3d.cpp)
    int VR_PushSkips(struct edict_s* ent); // SV_PushMove: nonzero for an entity it must not move (a Box3D body: lifts carry it by contact)
    float VR_PushFloatReach(void); // SV_PushMove: how far above a pusher a map pickup can float (Item Float Height and
                                   // its box): the grid's query reaches up so far for those riding it (ambfix3)
    // flathandpress2: nonzero when player `player` walking into button `button` must not press it (SV_Impact): a flat
    // hand reaches for it and presses it itself (vr_flatpress.cpp claims).
    int VR_FlatPressClaims(struct edict_s* player, struct edict_s* button);
    // shootlights: missile `e1` (a flying or bouncing one) meeting the static world `e2` (SV_Impact, before the
    // touches): a lamp of a light texture there takes its damage (vr_shootlights_server.cpp).
    void VR_ShootlightsImpact(struct edict_s* e1, struct edict_s* e2);
    // shootlights6: PF_makestatic, before `ent` is freed: a brush model drawn from now on by the clients alone, its
    // lamps broken by a shot through them (vr_shootlights_server.cpp).
    void VR_ShootlightsNoteStatic(const struct edict_s* ent);
    void VR_PlayerBumps(struct edict_s* ent,
                        struct edict_s* other,
                        const float* normal); // SV_FlyMove, a move stopped by a plane of `other`: a player walking into
                                              // a solid prop's side shoves it (vr_box3d_player_shove)
    int VR_PropLetsOut(
        struct edict_s* mover,
        struct edict_s* touch,
        const float*    start,
        const float*    mins,
        const float*    maxs,
        const float*    end,
        int shaped); // SV_ClipToLinks, a move (his box mins, maxs; shaped: met by VR_PropClip) starting inside `touch`:
                     // nonzero if it doesn't block (a player in a solid prop: vr_box3d_player_unstick;
                     // vr_box3d_player_hold: not with his feet a little into its top, nor going deeper)
    int VR_DragPasses(struct edict_s* mover,
                      struct edict_s* touch); // SV_ClipToLinks, a body's move: nonzero if `mover` is a player dragging
                                              // `touch` (a prop or a body) with H at the grab's arm (vr_flat_grab_push):
                                              // his box passes it, his walk pushes it through his hands
    int VR_OwnPropMeets(struct edict_s* mover,
                        struct edict_s* touch); // SV_ClipToLinks, `touch` is `mover`'s (Quake's owner rule): nonzero if
                                                // it still meets it (a player and a solid prop he threw: vr_box3d_player_hold)
    int VR_PropClip(
        struct edict_s* mover,
        struct edict_s* touch,
        const float*    start,
        const float*    mins,
        const float*    maxs,
        const float*    boxmins,
        const float*    boxmaxs,
        const float*    end,
        trace_t* trace); // SV_ClipToLinks: a player's own box (mins, maxs; boxmins, boxmaxs as it meets entities)
                         // against a solid prop's drawn box, turned (vr_box3d_player_shape): nonzero if traced
    int VR_PropShotClip(struct edict_s* mover,
                        struct edict_s* touch,
                        const float*    start,
                        const float*    mins,
                        const float*    maxs,
                        const float*    end,
                        int             type,
                        trace_t* trace); // SV_ClipToLinks: a shot or a missile (type: SV_Move's, with its flags; mover:
                                         // the passedict) against a solid prop's drawn box, turned
                                         // (vr_box3d_shot_shape; the flying grappling hook always): nonzero if traced
    int VR_ItemShotClip(
        struct edict_s* mover,
        struct edict_s* touch,
        const float*    start,
        const float*    mins,
        const float*    maxs,
        const float*    end,
        trace_t*        trace); // SV_ClipToLinks: a flying missile against a dropped pickup lying loose (a backpack:
                                // touchable, FL_ITEM) at its drawn box as it lies (vr_box3d_shot_shape): -1 not
                                // one (Quake's rules), 0 passes it, 1 met (trace filled)
    void VR_MissileHitDebug(struct edict_s* ent,
                            struct edict_s* other,
                            const trace_t* trace); // SV_PushEntity: a flying thing's move met other (vr_debug_missiles prints it)
    int VR_StandsOn(
        struct edict_s* ent,
        struct edict_s* ground,
        const float*    normal); // SV_FlyMove, a floor that isn't SOLID_BSP (met at normal): nonzero if it is ground to
                                 // ent (a player on a solid Box3D prop's face no steeper than vr_box3d_player_slope)
    // A living ragdoll (staggering, falling, getting up) before a player's own move: not met by the box (SV_ClipToLinks) ...
    int VR_RagBody(struct edict_s* mover, struct edict_s* touch);
    int VR_RagBodyMet(struct edict_s* player); // SV_WalkMove, before its unstick: one stopped him this frame
    // ... but by its body as it stands (SV_MoveRun, after the links: trace cut short, its ent the ragdoll's).
    void VR_RagBodiesClip(struct edict_s* mover,
                          const float*    start,
                          const float*    mins,
                          const float*    maxs,
                          const float*    end,
                          trace_t*        trace);
    int VR_CorpseBox(struct edict_s* mover,
                     struct edict_s* touch,
                     const float*    start,
                     const float*    mins,
                     const float*    maxs,
                     float*          boxmins,
                     float* boxmaxs); // SV_ClipToLinks, a body's move (mover's box mins, maxs from start) and a touchable
                                      // `touch`: nonzero if it is a corpse in its way (vr_corpse_collide_player, _monsters;
                                      // vr_box3d.cpp), the box it meets (from its origin) in boxmins, boxmaxs

    #ifdef __cplusplus
}
    #endif

#endif // QVR_VR_API_PROGS_H
