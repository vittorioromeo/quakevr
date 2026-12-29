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

// vr_api_proto.h -- vr_api.h's proto hooks (includes12: vr_api.h by area; a file includes the areas it
// calls): protocol, snapshots, model identities, broadcasts.

#ifndef QVR_VR_API_PROTO_H
#define QVR_VR_API_PROTO_H

#include "vr_api_types.h"

#ifdef __cplusplus
extern "C"
{
#endif

    // Protocol (cl_input.c, cl_parse.c, cl_tent.c, cl_main.c, cl_demo.c, sv_user.c, sv_main.c, host.c,
    // host_cmd.c).
    int VR_MoveMainFire(int lmb); // CL_SendMove's attack bit: +attack's state in, the main hand's trigger out (flatscreen
                                  // play: flatplay::routeFire, the mouse's buttons by what the hands hold; otherwise as it came)
    int VR_GameSkill(void); // the skill of the game played (a guest: the server's, not his own setting)
    int VR_PendingFootImpulse(void);
    int VR_UsesDeltaMoves(void);
    int VR_ImpulseRoom(void); // whether an impulse may go with the next move (vr_netmove.hpp's presses); 0: it waits its turn
    void VR_WriteMoveExtras(
        struct sizebuf_s* buf,
        int               forward,
        int               side,
        int               up,
        int               buttons,
        int               impulse); // end of CL_SendMove (a remote client's: the whole move rewritten as QVR_CLC_MOVES)
    void VR_WriteVoice(struct sizebuf_s* buf); // CL_SendMove: voice chat's frames waiting, after the move (vr_voicechat.cpp)
    int VR_ReadVoice(struct client_s* client); // SV_ReadClientMessage's QVR_CLC_VOICE: 0 a malformed one
    void VR_WriteVoiceTo(struct sizebuf_s* msg, struct client_s* client); // SV_SendClientDatagram: the other players' voices
    void VR_WriteMeleeArcs(struct sizebuf_s* msg,
                           struct client_s* client); // SV_SendClientDatagram: Show Melee Arcs' armed swings this frame,
                                                     // to a remote client drawing them (vr_meleeshow.cpp)
    void VR_WritePlayerPositions(struct sizebuf_s* msg,
                                 struct client_s*  client); // SV_SendClientDatagram: the other players' places for the
                                                            // player markers (never in deathmatch; vr_coopmarkers.cpp)
    unsigned char* VR_VoicechatSound(const char* name, int* size); // S_LoadSound: a speaker's looping ring (VR_SndMemory)
    int            VR_VoicechatTalking(void); // flatscreen HUD badge: 1 when local mic is actively transmitting
    int VR_ReadQvrMoves(struct client_s* client); // SV_ReadClientMessage's QVR_CLC_MOVES: 0 a malformed one (vr_netmove.cpp)
    int VR_AcceptsStaleMoves(
        struct client_s* client); // (B20) a remote client sending QVR_CLC_MOVES under the move buffer: his overtaken datagrams read
    void VR_ReadStaleQvrMoves(
        struct client_s* client); // (B20) an overtaken datagram's QVR_CLC_MOVES: only moves the buffer still waits for (vr_netmove.cpp)
    void VR_ApplyClientMove(struct client_s* client,
                            float            time,
                            const float*     angles,
                            int              forward,
                            int              side,
                            int              up,
                            int              buttons,
                            int impulse); // sv_user.c: a move's NetQuake part run (SV_ReadClientMove's, read)
    void VR_WriteMoveAck(struct sizebuf_s* msg,
                         struct client_s*  client); // SV_SendClientDatagram: QVR_SVC_MOVEACK (vr_netmove.cpp)
    void VR_WriteFlatPress(
        struct sizebuf_s* msg,
        struct client_s*  client); // SV_SendClientDatagram: QVR_SVC_FLATPRESS, the button this
                                   // flatscreen player's hand reaches for, to his own client alone (vr_flatpress.cpp)
    void VR_PredictBeginRead(
        struct client_s* client); // SV_RunClients, before his message: the last frame's queued moves dropped (vr_predict.cpp, B8)
    int VR_PredictThink(
        struct edict_s* ent); // SV_ClientThink, alive: 1 if this frame's walk runs his moves one by one (no SV_AirMove)
    void VR_WallJumpWish(struct edict_s* ent,
                         float*          wishvel); // SV_AirMove: just after a wall jump, no steering back into the wall
    void VR_ClassicWallJump(struct edict_s* ent,
                            int onground); // SV_ClientThink, after SV_AirMove: a wall jump for sv_phys.c's walk (flatscreen)
    int  VR_PredictWalks(struct edict_s* ent);   // SV_Physics_Client: this frame's walk runs his moves one by one
    void VR_PredictPhysics(struct edict_s* ent); // SV_Physics_Client, walking: his queued moves through vr_pmove.cpp
                                                 // (gravity, the walk, the room-scale walk)
    void VR_PmoveTrace(struct edict_s* ent); // SV_Physics_Client's end: vr_pmove_trace's line for this player (B11b)
    void VR_WritePortalTurn(struct sizebuf_s* msg, struct edict_s* ent);
    void VR_WriteDamageFrom(struct sizebuf_s* msg,
                            struct edict_s* ent); // SV_WriteClientdataToMessage, before svc_damage: QVR_SVC_DAMAGEFROM
    void VR_WritePredict(struct sizebuf_s* msg,
                         struct client_s*  client); // SV_SendClientDatagram, in the snapshot: QVR_SVC_PREDICT
    void VR_WriteHeldPlaces(
        struct sizebuf_s* msg,
        struct client_s*  client); // SV_SendClientDatagram, in the snapshot: QVR_SVC_HELDPLACE (vr_held.cpp, B27)
    void VR_PredictRelink(
        int    num,
        float* origin); // CL_RelinkEntities, each entity placed: our own predicted, the lift we stand on at its newest
    int VR_FlatHudOn(void); // Sbar_Draw, the modern status bar at hudstyle 1: 1 while flatscreen play draws its own layout (vr_flat_hud; vr_flathud.cpp)
    int VR_VisorOn(void);   // Sbar_Draw, SCR_CalcRefdef: 1 while flatscreen play's visor is the HUD (vr_flat_visor;
                            // vr_visor.cpp): no status bar, no room kept for it
    void VR_VisorSignon(void); // CL_ParseUpdate, the client fully signed on (a new map, a changelevel, a loaded save, a
                               // restart): the visor boots (vr_flat_visor_boot_seq)
    int VR_FlatHudClip(
        int  left,
        int* clip,
        int* clipSize); // flatscreen play reloading (vr_reload_mode): 1 when the left (1) or right (0) hand's gun has a
                        // clip, which the status bars draw big with the reserve small beside it; its rounds and its size
    int VR_FlatHudHand(
        int  left,
        int* count,
        int* ammoPic); // that layout's counter of the left (1) or right (0) hand: 0 for none (an empty hand, a weapon
                       // with no ammo); the count, and its ammo's picture (0..3 shells, nails, rockets, cells; -1 none)
    int VR_FlatHudTime(float* level,
                       int*   state); // its bullet time bar: 0 while bullet time is off (vr_bullettime_enabled);
                                      // the meter 0..1 and its state (0 filling, 1 ready, 2 running, 3 cooling)
    void VR_WriteDemoState(struct sizebuf_s* msg);                          // CL_Record_f, recording mid-game
    void VR_AdjustMove(float* forwardmove, float* sidemove, float* upmove); // CL_SendCmd: thumbstick locomotion
    int  VR_ButtonSwapKey(int key); // Key_KeynumToFriendlyString: with VR on and vr_button_swap 1, a face button's or
                                    // stick click's key as the button it comes from (ABUTTON: X...); else `key`
    void VR_SpeedPressed(
        void); // IN_SpeedDown, on the speed button's going down (not a second key's, not a repeat): vr_sprint_toggle's switch
    int VR_SpeedButton(int held); // every run-or-walk choice (cl_input.c, in_sdl.c, VR_AdjustMove): the speed button's
                                  // state, held in, vr_sprint_toggle's switch out while it is on
    void VR_ReadMoveExtras(struct client_s* client); // end of SV_ReadClientMove
    void VR_NoteEntitiesBegin(void);                 // SV_WriteEntitiesToClient: a client's walk of the entities begins
    void VR_NoteEntityInSight(int ent); // ... this one is in its PVS (its messages go to it: VR_WriteScoped)
    void VR_SnapCharge(int bytes);
    void VR_WriteScoped(struct sizebuf_s* msg,
                        int               local,
                        int snap); // SV_SendClientDatagram after the broadcast: the messages about entities it sees (an
                                   // armed humanoid's pose; the avatars unless they went in its snapshot)
    // A remote client's snapshot (vr_netsnap.cpp; MP_PLAN.md, B7b): SV_SendClientDatagram asks whether this datagram's player
    // state and entities go as one (a client sending QVR_CLC_MOVES); its writers then cut each record they wrote from `at` on
    // off the message into it (key 0 the player state, an entity's number); VR_SnapEnd adds the avatars it sees and writes it.
    int  VR_SnapBegin(struct client_s* client);
    void VR_SnapTake(struct sizebuf_s* msg, int at, int key);
    int  VR_LagCompBegin(
        struct edict_s* shooter); // PF_traceline (a MOVE_HITMODEL trace): the targets where he saw them (vr/vr_lagcomp.cpp)
    void VR_LagCompEnd(void);     // ... and back
    void VR_SnapEnd(struct sizebuf_s* msg);
    // (B13c) A remote snapshot client's send rate (vr_net_sendhz): SV_SendClientMessages sends his datagram this frame (1),
    // or holds his share of the frame's broadcast for the next one (0: VR_HoldBroadcast; VR_WriteHeldBroadcast writes it).
    int  VR_SendsDatagramNow(struct client_s* client);
    void VR_HoldBroadcast(struct client_s* client);
    void VR_HoldFlashes(struct client_s* client);         // ... and which entities' muzzles flashed in that frame;
    void VR_HeldFlashes(struct client_s* client, int on); // set again round his next datagram's entities (1, then 0)
    void VR_WriteHeldBroadcast(struct sizebuf_s* msg, struct client_s* client);
    int  VR_HeldBroadcastBytes(int slot);
    void VR_ClearHeldBroadcast(int slot); // (a new connection's, a new map's: vr_netsnap.cpp serverReset)
    void VR_FlushTracers(void);
    int  VR_PrepareBroadcast(const struct edict_s* clent);
    // (mpjitter) A remote client's datagram with a broadcast (one-shot events) starts with their span (QVR_SVC_EVENTS):
    // SV_SendClientDatagram reserves it first (its offset, -1 none) and sets it after the broadcast is written; a
    // client reads only that span of a datagram overtaken on the way (CL_ParseServerMessage: 1, msg_readcount at its
    // start, `end` its end; 0 nothing to read).
    int  VR_EventSpanBegin(struct sizebuf_s* msg, struct client_s* client);
    void VR_EventSpanEnd(struct sizebuf_s* msg, int at, int from, int to);
    int  VR_StaleEventSpan(int* end);
    int  VR_StaleEventSpansRead(void); // ... how many were read (vr_mp_status's stale_events)
    void VR_InterpFrame(void); // CL_RelinkEntities, before the entities: the interpolation buffer's clock (vr_netsnap.cpp)
    int VR_InterpEntity(int num, float* origin, float* angles); // ... entity `num` placed from it (a remote server's
                                                                // others, a delay behind): 1, or 0 NetQuake's lerp
    int VR_MoveMerges(struct client_s* client); // SV_ReadClientMove, at its buttons: not the first move since the server's last frame (its buttons ORed)
    // A client's impulses, one given to the game code a server frame (.impulse), in order: vr_impulsequeue.h.
    void VR_QueueImpulse(struct client_s* client, int impulse); // VR_ApplyClientMove: a move's (0: none)
    void VR_GiveImpulse(struct client_s* client);               // SV_RunClients, his moves read
    void VR_ClearImpulses(struct client_s* client);             // ... while he is not in the game yet
    void VR_ClientLoadedBits(
        struct client_s* client); // SV_ConnectClient into a loaded game: the saved player's held grips (no new press)
    void VR_ClientReset(struct client_s* client); // SV_ConnectClient, SV_DropClient: the slot's per-client VR state cleared
    int VR_GuestMay(const char* what); // (B28) a client command that acts on everyone's game (kick, pause, scene
                                       // cleaning) from host_client: 1 when he is the listen host's own client or
                                       // vr_mp_guest_admin allows guests, else 0 and he is told
    int VR_GuestMayTalk(void); // (B28) say, say_team, tell from host_client: 0 (he is told) while a guest's flood guard holds him
    int VR_ClientCommandBudget(const char* s); // a remote client's string command s from host_client within his budget:
                                               // 1 run it, 0 dropped (a flood: vr_avatarcal, name, ...)
    void VR_CalcStats(struct client_s* client, int* statsi, float* statsf); // end of SV_CalcStats
    int  VR_AmmoStat(struct edict_s* ent); // SV_WriteClientdataToMessage: the status bar's ammo count (the VR progs'
                                           // .currentammo is the main hand's ammo type: their counter instead)
    int  VR_ActiveWeaponStat(struct edict_s* ent); // SV_WriteClientdataToMessage: the active weapon item bit
    void VR_BeginEntityPass(void);
    int  VR_EntityUpdateBits(struct edict_s* ent); // SV_WriteEntitiesToClient, before U_EXTEND*
    void VR_WriteEntityUpdate(struct sizebuf_s* msg, struct edict_s* ent, int bits); // after the update
    int  VR_StepMovesEveryFrame(
        struct edict_s* ent); // a stepping monster in the air (moved every server frame): sent with U_QVR_MOVEFRAME,
                              // its move drawn over the frame (vr_server.cpp; the hit model's too)
    int VR_StepRidesLift(struct edict_s* ent);    // SV_WriteEntitiesToClient: a stepping monster on a moving lift, sent
                                                  // without U_STEP (drawn as the lift is; vr_server.cpp)
    void VR_ParseEntityUpdate(int num, int bits); // CL_ParseUpdate, after the fitz fields
    int  VR_ParseServerMessage(int cmd);          // unknown svc: nonzero if handled
    void VR_NoteServerMessage(
        int kind); // CL_ReadFromServer: a message read (1 reliable, 2 unreliable): the byte counts (vr_netsnap.cpp, vr_net_bytes)
    void VR_NoteServerCommand(int at); // CL_ParseServerMessage: the next command begins at `at` (the message's size: its end)
    int  VR_ParseBeamEntity(int ent, int* arc); // CL_ParseBeam: beam key and optional lightning effect
    void VR_BeamSparks(int arc, const float* from, const float* to);
    enum
    {
        QVR_DLIGHT_MUZZLE,
        QVR_DLIGHT_ROCKET,
        QVR_DLIGHT_EXPLOSION
    };
    enum
    {
        QVR_DECAL_TE_GUNSHOT,
        QVR_DECAL_TE_EXPLOSION,
        QVR_DECAL_TE_SPIKE,
        QVR_DECAL_TE_SUPERSPIKE,
        QVR_DECAL_TE_MONSTERSPIKE
    };
    void VR_DecalTempEntity(
        int what,
        const float* pos); // cl_tent.c: a wall hit or an explosion (QVR_DECAL_TE_*) leaves a mark, carved as what made it
    void VR_ImpactTempEntity(int what, const float* pos); // cl_tent.c: a bullet's or a nail's wall hit (QVR_DECAL_TE_*):
                                                          // what the surface's material throws up (vr_impacts.cpp)
    void VR_ImpactBeam(const struct qmodel_s* model,
                       int                    ent,
                       const float*           start,
                       const float* end); // CL_ParseBeam: the thunderbolt's ozone haze where it plays (vr_impacts.cpp)
    void VR_DebugImpactSound(int         ent,
                             int         channel,
                             const char* sample,
                             int         volume,
                             float       attenuation); // PF_sound: vr_debug_impacts prints it (vr_impacts.cpp)
    int VR_GibTrail(int ent, int zombie); // CL_RelinkEntities: a gib's blood (a trail, drops on the floor, splats where
                                          // it hits); nonzero if it drew the trail (not Quake's)
    void VR_BrainChunkTrail(
        int                    ent,
        const struct qmodel_s* model); // CL_RelinkEntities, an entity without a trail of Quake's: a brain chunk's blood
    void VR_ExplosionDebrisTrail(int ent); // CL_RelinkEntities, an entity without a trail of Quake's: an explosion's
                                           // chunk's fire trail (vr_explosiondebris.cpp)
    int VR_GrenadeTrail(
        int ent); // CL_RelinkEntities: whether a grenade model smokes (not a hand grenade with its pin in: vr_grenade.qc)
    int VR_BulletHoleSprite(
        int ent); // CL_RelinkEntities: Hipnotic's bullet hole sprite, a chip decal instead; nonzero if it is not drawn
    void VR_TuneDlight(int kind, int ent, void* dlight); // after Quake sets a muzzle flash, rocket or explosion light
                                                         // up: size, colour, fade (the local player's flash at the gun)
    void VR_ProjectileLight(int ent); // CL_RelinkEntities, after the trails: glowing projectiles (hell knight flames,
                                      // scrag spit, vore balls, lasers) light up the room
    void VR_DistortionTrail(
        int ent); // CL_RelinkEntities, after VR_ProjectileLight: bullet time's distortion trail follows a projectile (vr_bttrails.cpp)
    void VR_ProjectileImpactLight(int kind,
                                  const float* pos); // cl_tent.c: a scrag's (0) or a hell knight's (1) spike hitting a wall flashes
    void VR_HazeExplosion(const float* pos,
                          float        size); // cl_tent.c: an explosion's heat haze (vr_haze.cpp; size 1 a rocket's)
    int VR_ModelSpins(int ent); // CL_RelinkEntities: nonzero to spin a model as EF_ROTATE (a weapon pickup drawn as its prop)
    int VR_SuppressModelRotate(int ent); // CL_RelinkEntities: nonzero to keep an EF_ROTATE model's angles (rigid bodies)
    void VR_RelinkHeld(void); // end of CL_RelinkEntities: the local player's held objects drawn in the hands (vr_held.cpp)
    float VR_BeamScale(struct qmodel_s* model); // CL_UpdateTEnts: scale of a beam's segments
    int VR_UpdateBeam(int    ent,
                      float* start,
                      float* end,
                      int* drawnHand); // Local lightning follows this hand in the view (-1 otherwise). Returns nonzero for rope.
    int VR_BeamGone(int ent); // CL_UpdateTEnts: nonzero if a hand's lightning outlived its gun there (thrown, dropped, holstered): ended at once
    float VR_BeamLife(int ent); // CL_ParseBeam: seconds a new beam keyed `ent` is drawn (Quake's 0.2; Dwell's Crystal
                                // Lance's bolt lingers: vr_lancecharge.cpp)
    int VR_DrawRope(int              ent,
                    struct qmodel_s* model,
                    const float*     start,
                    const float* end); // CL_UpdateTEnts: a grappling hook's rope, drawn in one piece along its curve
                                       // (vr_rope.cpp); zero if the beam is not one (drawn as any beam)
    void VR_ForgetEndedRopes(
        void); // CL_UpdateTEnts, before the beams: the ropes whose beams ended forgotten, the frame's ropes put anew
    void VR_BeamLights(int              index,
                       struct qmodel_s* model,
                       const float*     start,
                       const float* end); // CL_UpdateTEnts: a lightning beam lights the room along its length (vr_beam_lights)
    void VR_BeamDrawn(int              index,
                      struct qmodel_s* model,
                      const float*     start,
                      const float*     end,
                      int              hand,
                      struct entity_s* segments,
                      int count); // CL_UpdateTEnts: this frame's segments, lights and Quad Damage's arcs (vr_beam_arcs)
    void VR_WallTorchFlames(void); // CL_ReadFromServer, after the temp entities: the taken wall torches' flames (vr_walltorch.cpp)
    void VR_TestEffects(void); // ... vr_particle_test quake's explosion sprite (vr_client.cpp)
#include "vr_modelmetadata.h"  // shared model identities/traits and loader invalidation
    // A campaign switch keeps the alias models whose files are the same in its game folders (vr_modelkeep.cpp)
    void VR_ModelSourcesBegin(struct qmodel_s* mod, const char* file); // Mod_LoadModel, an alias model's: its lookups
                                                                       // recorded (its own file, just found, first)
    void VR_ModelSourcesEnd(struct qmodel_s* mod);                     // ... to its loader's end
    void VR_ModelSourcesForget(const struct qmodel_s* mod);            // its slot reloaded or emptied
    void VR_FileLookupNoted(const char* name, int found); // COM_FindFile, while com_lookups_noted: a lookup
                                                          // (com_filesource, file_from_pak, com_fileoffset its file)
    void VR_ModelsKeepBefore(
        int campaign); // COM_SwitchGame, before the game folders change: the palette's and colormap's files noted
    void VR_ModelsKeepDecide(void); // ... after: the alias models every lookup of which finds the same file again, kept
    int  VR_ModelKept(const struct qmodel_s* mod); // nonzero: kept (Mod_ResetAll, Cache_FlushExcept, TexMgr_NewGame,
                                                   // RMesh_DeleteVertexBuffers leave it)
    qboolean VR_ModelCacheKept(cache_user_t* c);   // Cache_FlushExcept's test: a kept model's cache entry
    void     VR_ModelsKeepEnd(void);               // ... the switch done: none kept any more (their records stay)
    // Every map keeps the item boxes' brush models (maps/b_*.bsp) and their textures, under host_hunklevel (vr_modelkeep.cpp)
    int VR_MapModelsLoad(
        void); // SV_SpawnServer, after Host_ClearMemory: none kept, they are loaded now; nonzero if any (the hunk's floor goes over them)
    int VR_MapModelsCheck(void); // Host_ClearMemory, before Mod_ClearAll: nonzero if the kept ones stay (the game's
                                 // search paths and their files the same); 0: forgotten
    void VR_OnModelSlotsEmptied(void); // Mod_EmptyOldSlots, and a game switch (VR_ResetGameCaches): some models' slots
                                       // are other models' next: whatever is kept by a model's pointer forgotten
    int VR_MapModelKept(const struct qmodel_s* mod); // Mod_ClearAll: nonzero for a kept one (left loaded, its textures too)
    int VR_SyntheticModel(struct qmodel_s* mod); // Mod_LoadModel: a model made in memory from another ("<model>#rag": a
                                                 // ragdoll's skinned body, vr_ragdoll.cpp); nonzero if made
    int VR_RuntimeBrushModel(struct qmodel_s* mod); // Mod_LoadModel: a runtime brush's model ("*qvrbrush/<id>",
                                                    // vr_brushes.cpp), made from its brush; nonzero if one
    void VR_RagdollSwap(void); // end of CL_RelinkEntities: the server's ragdolls drawn with their skinned models (vr_ragdoll.cpp)
    void VR_RelinkArmedGrunts(void); // end of CL_RelinkEntities: armed grunts' weapons drawn on their drawn hands (vr_hitreact.cpp)
    void VR_Rig2Swap(void); // after VR_RelinkArmedGrunts: live grunts and the Rig Studio's subject drawn on the authored rig (vr_rig2_game.cpp)
    void VR_AliasLerpNow(struct entity_s* e,
                         int*             pose1,
                         int*             pose2,
                         float* blend); // r_alias.c: its frame lerp advanced as drawing it would (vr_rig2_game.cpp)
    void VR_Rig2Restore(
        void); // after SCR_UpdateScreen: the entities swapped to the authored rig's copy given their own models back (vr_rig2.cpp)
    void VR_Rig2Latch(void);       // SV_SpawnServer: the authored rigs' files looked at again (vr_ragdoll_rigs.cpp)
    void VR_RelinkWornTanks(void); // ... then their back tanks on their drawn backs (vr_adtank.cpp)
    void VR_RagdollRestore(void);  // CL_ReadFromServer, first: their own models back before the server's messages
    unsigned char* VR_DerivedModelFile(
        const char*   name,
        unsigned int* path_id); // Mod_LoadModel: a model made from another's file (a taken torch's flame), or NULL
    unsigned char* VR_LoadModelFile(const char* name,
                                    unsigned int* path_id); // a model's file as Mod_LoadModel reads it: made (VR_DerivedModelFile),
                                                            // else the game's (relit maps); VR_HeapFree it; NULL: none
    const char* VR_ModelSkinName(const char* name); // Mod_LoadAllSkins: the model name its external skins are found by
    struct qmodel_s* VR_SharedSkinsSource(
        const char* name); // Mod_LoadModel, a derived model: the model whose skins it shares (loaded now), or NULL
    void VR_TorchLights(
        void); // CL_ReadFromServer, after the temp entities: torches and flames flicker a small light onto the room (vr_torch_lights)
    void VR_FlameLights(void); // CL_ReadFromServer, after VR_TorchLights: the flamethrowers' streams light the room, a
                               // few smoothed lights from their flames (vr_flame_lights)
    // Seat zero loads the shared scene. Secondary signons and disconnects cannot replace it.
    void VR_ReplicaMap(int seat, struct qmodel_s* world, unsigned flags, int ready);
    void VR_OnClientClearState(void); // CL_ParseServerInfo, after CL_ClearState
    void VR_FlatPortalAngle(const float* before,
                            float* angles); // svc_setangle: a flat-screen walk through a teleporter: the view goes on as it was
    void VR_OnSetAngle(float yaw);          // svc_setangle: the server turned the view
    void VR_WriteClientSpawnState(struct sizebuf_s* msg); // Host_Spawn_f, before the client data
    void VR_PublishLocalPoses(void);
    void VR_UpdatePlacedEntities(void); // Once per host frame after any local placement input, before commands and physics.
    void VR_ServerFrameBegin(void); // Host_ServerFrame, before the clients run (the host's own view state into his slot)
    void VR_ServerFrameEnd(
        int worldran); // Host_ServerFrame, before sending; worldran: SV_Physics ran this frame (not paused: a menu, the console, pause)
    void VR_WriteRecentPrecaches(struct sizebuf_s* msg); // SV_SendClientDatagram: late precaches before their use
    // The unreliable broadcast's room (vr_server.cpp): a full sv.datagram drops whole messages, never part of one.
    void VR_BroadcastClear(void);                // SV_ClearDatagram: clears sv.datagram
    void VR_BroadcastQCRun(void);                // PR_ExecuteProgram, a server QuakeC run from the engine (not nested)
    struct sizebuf_s* VR_BroadcastDest(int len); // WriteDest's MSG_BROADCAST: where a QuakeC write of at most len bytes goes
    void VR_BroadcastWritten(struct sizebuf_s* dest); // ... after it
    void VR_BroadcastMessageEnd(void);           // after the engine wrote a whole message to sv.datagram: a boundary
    int VR_GoreSoundMutes(int ent, int channel); // SV_StartSoundPitch: 1 drops it (a choking monster's cry: vr_goresound.cpp)
    void VR_SoundLog(
        int         ent,
        int         channel,
        const char* sample,
        int         volume,
        int dropped); // SV_StartSoundPitch: vr_debug_sound_log's line (vr_server.cpp; dropped: 0 sent, 1 not precached, 2 datagram full, 3 muted)
    int  VR_SoundLoopNote(int ent,
                          int channel,
                          int num); // SV_StartSoundPitch: 1 sends it reliably (a looping sound's end: vr_server.cpp)
    void VR_SoundLoopWritten(int ent, int channel, int num, int sent);
    void VR_RetrySoundStops(void);
    void VR_SoundLoopsFreed(edict_t* ed);           // ED_Free: the loops still playing on it stopped (vr_server.cpp)
    int VR_BroadcastSendable(int before, int room); // SV_SendClientDatagram: how much of sv.datagram fits in a datagram
                                                    // with room bytes left (before: its bytes so far)
    void VR_NoteClientSight(
        const edict_t* clent,
        const byte*    pvs,
        const float*   eye); // SV_WriteEntitiesToClient: his fat PVS and eye, for his broadcast's culling (B13b)
    void VR_WriteBroadcast(
        struct sizebuf_s* msg,
        int               local,
        const edict_t* clent); // SV_SendClientDatagram: the broadcast, a remote client's culled by his sight (vr_net_cullbroadcast)
    void VR_ReliableSent(void); // SV_SendClientMessages, before sv.reliable_datagram goes to the clients
    // (mpoverflow) A client's reliable stream backed up (no acknowledgement from him for a while: a Quest paused or
    // loading a map, a Wi-Fi stall) past half its 64000 B goes on to a backlog of whole frames' messages, sent on in
    // parts of at most MAX_MSGLEN as he acknowledges (it overflowed: SZ_GetSpace, the client dropped). vr_server.cpp.
    int VR_ReliableBacklog(struct client_s* client,
                           int maysend); // SV_SendClientMessages, each client at the frame's end: 1 handled (its send
                                         // done here, or held), 0 the engine's own path
    // The server info's message names every model of the map in one reliable message: a long session's broken doors'
    // pieces outgrew it (no one could join any more). The names past VR_ModelNamesRoom bytes of it follow, before the
    // signon's buffers, as late precaches (QVR_SVC_PRECACHE_MODEL).
    int VR_ModelNamesRoom(const char* const* soundNames); // SV_SendServerinfo: the message's bytes the models' names may reach
    int VR_SendModelNames(struct client_s* client); // SV_SendClientMessages, before the signon's buffers: nonzero once all went
    void VR_ReliableOverflowed(
        struct client_s* client); // SV_SendClientMessages: his stream overflowed: why printed, and told to him, before he is dropped
    int  VR_ReliableBacklogBytes(int slot);    // bytes waiting in that client's backlog
    void VR_ForwardToServer(const char* text); // Cmd_ForwardToServer: a typed command onto cls.message, or held for a
                                               // later frame when it is full (vr_client.cpp)
    void VR_FlushHeldCommands(void);   // CL_SendCmd, before the reliable message goes: held commands that now fit
    void VR_ClientReliableStats(void); // vr_net_stats: the client's own reliable stream (its peak, the commands held)
// (mpoverflow) CL_SendMove's buffer: a VR player's whole move (no base acknowledged: after a stall) with its repeats
// outgrew its 1024 B. The moves keep to about 1 KB by cutting their older repeats (netmove::writeMoves), a lone whole
// move may take more, up to this; the voice frames after them still keep to 1024 B.
#define QVR_MOVE_BUFFER 4096

#ifdef __cplusplus
}
#endif

#endif // QVR_VR_API_PROTO_H
