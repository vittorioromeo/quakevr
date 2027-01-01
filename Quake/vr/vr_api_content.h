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

// vr_api_content.h -- vr_api.h's content hooks (includes12: vr_api.h by area; a file includes the areas it
// calls): limits, spatial audio, campaigns, continue and autosaves, music.

#ifndef QVR_VR_API_CONTENT_H
#define QVR_VR_API_CONTENT_H

#include "vr_api_types.h"

// Parsed by the view, skipped by the server when there is no spawn function.
#define QVR_WORLDUI_CLASS "func_vr_worldui"

#ifdef __cplusplus
extern "C"
{
#endif

    // Hardcoded limits (vr_limits.cpp, the vr_limits command): a limit whose overflow used to be silent is counted, and
    // warned about once a session.
    enum
    {
        QVR_LIMIT_TEMPENTS, // CL_NewTempEntity: MAX_TEMP_ENTITIES full, the entity not drawn
        QVR_LIMIT_DLIGHTS,  // CL_AllocDlight: MAX_DLIGHTS full, the first light taken over
        QVR_LIMIT_PACKET,   // SV_WriteEntitiesToClient: the datagram full, the farther entities not sent this frame
        QVR_LIMIT_COUNT
    };
    void VR_LimitHit(int limit);
    // SV_WriteEntitiesToClient: a client's entity kept from the other clients (a dead player whose ragdoll body lies
    // there, vr_deathview.cpp).
    int VR_SV_HiddenFromOthers(edict_t* ent);
    // sv_user.c: a dead player no input moves (all of them, but a co-op arena's fallen one flying a camera).
    int VR_SV_LiesDead(edict_t* player);
    // SV_WriteEntitiesToClient: an entity sent to every client wherever it stands, past the PVS (one of a Survival
    // Arena wave's last foes, outlined through walls: vr_arenaxray.cpp).
    int VR_SV_AnyPastPVS(void); // whether VR_SV_SendPastPVS can say yes to any (else it needn't be asked)
    int VR_SV_SendPastPVS(edict_t* ent);
    // ... and a carved world's piece (the crater's walls, wherever they stand), or an entity with no leaf in a crater
    // the client's PVS `pvs` sees (vr_geomod_vis.cpp).
    int VR_GeomodSendPastPVS(edict_t* ent, const unsigned char* pvs);
    // ... but a world piece is not sent to a remote client that replays the carves (its own pieces: vr_geomod_net.cpp),
    // the client `clent`.
    int VR_GeomodHiddenFrom(const edict_t* ent, const edict_t* clent);
    // SV_FatPVS, PF_newcheckclient: a view's PVS (`bytes`) at `org` opened through the carved world's boxes, in place
    // (vr_geomod_vis.cpp: in a crater, what its open leaves see; a room, the room behind a hole).
    void VR_GeomodFatPVS(const float* org, unsigned char* fat, int bytes, const struct qmodel_s* world);
    // PF_makestatic: a static entity made (vr_geomod.cpp: a static brush entity's model kept, its pieces drawn and
    // never solid: vr_geomod.hpp "Static brush entities").
    void VR_GeomodNoteStatic(const edict_t* ent);
    // SV_WriteEntitiesToClient: the entities sent to `clent` this frame of those in its sight, their bytes, the
    // datagram's room (vr_net_stats, vr_server.cpp).
    void VR_NetStatsEntities(edict_t* clent, int sent, int insight, int bytes, int maxsize);

    // Spatial audio (vr_audio.cpp: Steam Audio's HRTF, occlusion and reverb, Doppler, the near field, the hands'
    // sounds), over Quake's mixer (snd_dma.c, snd_mix.c). Each does nothing with vr_snd_spatial 0, outside VR, or
    // without phonon.dll, except the listener (the head, in VR) and the hands' and moving sounds (VR_SndSpatialize).
    void VR_WeatherSounds(void); // _Host_Frame, before S_Update: the weather's sounds for the screen just drawn (vr_weather.cpp)
    void VR_LoopSounds(void); // _Host_Frame, after BGM_Update (the pool's mix joined): the drill's loops (vr_drillsound.cpp)
    void VR_SndListener(float* origin, float* forward, float* right, float* up); // S_Update: the listener (in VR, the head)
    int VR_SndSpatialize(
        channel_t* ch); // start of SND_Spatialize: nonzero if it set the volumes (a hand's sound); moves a sound following its entity
    int VR_SndHandOf(const channel_t* ch,
                     float* hand); // snd_show 2: the hand (0 main, 1 off; -1 not a hand's) a channel plays from, `hand` its place
    void VR_SndStarted(channel_t* ch); // end of S_StartSound: a new sound on the channel
    // The Sound Mixer (vr_soundmix.cpp): the channel's category's gain now (its dB, mute and solo; 1 as made), and the
    // meters' look at the channels once a frame (S_Update, after they are spatialized).
    float VR_SndMixGain(const channel_t* ch);
    void  VR_SndMixMeter(void);
    // The looping sounds of what stands still with the world (paused, single player's menu or console) held silent:
    // Step once a frame (S_Update), Hold on each channel once it is spatialized and as it starts.
    void        VR_SndHoldStep(void);
    void        VR_SndHold(channel_t* ch);
    const char* VR_MenuLocalSound(const char* name); // S_LocalSound: the sound to play for `name` (a world UI panel's
                                                     // own computer sounds for the menu's: vr_menuui.cpp; else name)
    int VR_SndShot(int          entnum,
                   int          entchannel,
                   sfx_t*       sfx,
                   const float* origin,
                   float*       fvol,
                   float        attenuation,
                   float* pitch); // start of S_StartSound: a gun's shot varied and its layers started, an empty gun's click (vr_gunsfx.cpp); 0: not played
    sfx_t* VR_SndVoiceOf(int entnum, sfx_t* sfx); // start of S_StartSound (mpsync): a player's voice sound in his own
                                                  // voice (vr_voice.cpp: the feminine copy, "vr/fem/..."), else sfx
    int VR_SndOwnVolume(const sfx_t* sfx,
                        int*         volume,
                        float*       attenuation); // CL_ParseStartSoundPacket: a sound whose volume is the player's own
                                                   // setting, at it (vr_ownvolume.cpp); 0: silent, not played
    float VR_SndOwnPlayVol(const char* name, float volume); // S_PlayVol: the same for the disarm's sting
    void VR_SndStopAll(void); // S_StopAllSounds, the channels cleared: every voice let go (none left on a cleared channel)
    int VR_SndHoldsSfx(const sfx_t* sfx); // S_ForgetGameSounds: nonzero: the game-time render still plays it (kept)
    void VR_SndRebase(int delta); // S_RebaseSoundTime: paintedtime moved back by delta (its wrap): the voices' carried render with it
    int VR_SndKeepStatics(void); // S_Update: nonzero: the static sounds of one sample not combined (each has its place)
    int VR_SndMixEnd(int painted,
                     int endtime); // S_Update_ (its paintedtime): the mix-ahead's end, rounded down to whole frames of the voices
    void VR_SndPaint(int start, int end); // S_PaintChannels, each chunk: the voices' mix made (added by VR_SndBypass)
    int  VR_SndOwns(const channel_t* ch); // S_PaintChannels: nonzero for a channel a voice renders (Quake skips it)
    int  VR_VoicechatChannel(
        const channel_t* ch); // S_PaintChannels: 1 a voice chat speaker's sound (painted apart, round Quake's 11 kHz lowpass: voicemic2)
    void  VR_SndBus(portable_samplepair_t* buffer,
                    int count); // S_PaintChannels, the effects' sum: clipped (wider with vr_snd_limiter), then halved
    void  VR_SndDeskBus(portable_samplepair_t* buffer, int count);   // mixedseats mode 2 headroom scaling
    void  VR_SndDeskLimit(portable_samplepair_t* buffer, int count); // mixedseats mode 2 ducking + peak limiter
    float VR_SndFalloffScale(void);                                  // S_SpatializeDesk: same falloff scale as headset
    int   VR_VoicechatTalking(void);                                 // flatscreen HUD "TALKING" badge
    void  VR_SndLimit(portable_samplepair_t* buffer,
                      int count); // S_PaintChannels, the whole mix before the transfer: vr_snd_limiter
    void  VR_SndCapture(const portable_samplepair_t* buffer,
                        int count); // S_PaintChannels, before the transfer: vr_snd_capture's recording
    int   VR_DeskAudioMode(void);  // S_Update: mixedseats: the desk player's sound (vr_deskaudio.cpp): 0 none, 1 shared
                                   // with the headset's output, 2 his own output
    float VR_DeskAudioLevel(void); // S_Update, shared: the desk listener's share (vr_coop_flatseat_audio_level)
    void  VR_DeskAudioOut(
        const portable_samplepair_t* buffer,
        int count); // S_PaintChannels, mode 2: the desk mix's chunk (8.8 fixed point, as the paint buffer) to his output
    void VR_SndShadow(int count); // S_PaintChannels, each chunk before the music: the game-time render's share of it
                                  // (vr_timescale_wav, vr_snd_capture_game)
    void  VR_SndGameMix(const portable_samplepair_t* buffer,
                        int count); // the game-time render's samples: its limiter, vr_snd_capture_game, the WAV
    byte* VR_SndMemory(const char* name,
                       int*        size); // S_LoadSound, no file of `name`: a WAV file made in memory (VR_HeapMalloc'd;
                                          // the wrist gadget's Doom's sounds, "doom/..."), or NULL
    byte* VR_SndLayered(const char* name, int* size); // S_LoadSound, no file of `name`: a WAV file layered in memory from
                                                      // Quake's own sounds (vr_audio.cpp layeredSounds; VR_HeapMalloc'd:
                                                      // the plasma gun's, the revolver's shots), or NULL
    short* VR_SndVoice(
        const char* name,
        const byte* pcm,
        int         width,
        int         samples,
        int         rate,
        int         loopstart,
        int         outrate,
        int*        outsamples,
        int* outloop); // S_LoadSound: one of the player's voice sounds with vr_voice 1, made feminine (vr_voice.cpp):
                       // its 16-bit samples at `outrate` (VR_HeapMalloc'd), or NULL (as it is)
    const char* VR_SndDerived(const char* name, float* rate); // S_LoadSound, no file of `name`: the Quake sound it is
                                                              // made from, played at `rate` (slower: lower), or NULL
    int VR_SndFullBand(void); // vr_snd_fullband: Quake's 11 kHz lowpass (1) on all but the voices, 2 on nothing
                              // (Quake's channels painted band-limited)
    void VR_SndBypass(portable_samplepair_t* buffer, int count); // S_PaintChannels, after Quake's lowpass: the voices
                                                                 // held out of it added, halved as VR_SndBus
    void VR_SndAddVoices(
        portable_samplepair_t*       buffer,
        const portable_samplepair_t* voices,
        int count); // S_PaintChannels, after Quake's lowpass: voice chat's channels painted apart added, halved as VR_SndBus (voicemic2)
    void VR_SndFullPrepare(int step); // S_LoadSound: the band-limiting filter of a sound's step (sfxcache_t), made once
    void VR_SndFullRun(const sfxcache_t* sc,
                       int               pos,
                       int               count,
                       short*            out); // samples pos to pos + count of a sound with a step, at the mix's rate,
                                    // band-limited (at 1/S_FULLBAND_SCALE); made as they are mixed, on any thread
    // Such a sound read between those samples (slow motion, Doppler): the ones made so far, from `first` on.
    typedef struct vrsndfull_s
    {
        const sfxcache_t* sc;
        int               first, count;
        short             samples[1024];
    } vrsndfull_t;
    void  VR_SndFullBegin(vrsndfull_t* r, const sfxcache_t* sc); // a paint's start
    float VR_SndFullAt(
        vrsndfull_t* r,
        double       pos,
        int ahead); // at `pos` (0 to its length; windowed sinc); `ahead`: how many of its samples on the paint will read
    double VR_SndBenchNow(void); // vr_snd_bench (vr_audiobench.cpp): the time, 0 when no bench is recording
    int VR_SndJobPost(void (*fn)(void*)); // S_MixKick: fn on the game's thread pool (one at a time); 0 without a pool (not posted)
    int  VR_SndJobReady(void);            // S_UpdateLater: the posted fn is done, or none is posted
    void VR_SndJobWait(void);             // S_MixJoin: the posted fn done (run here if no worker has started it)
    void VR_SndPrecacheStress(int playing); // S_MixKick: a mix just posted (vr_snd_precache_test, vr_audio_cmds.cpp)
    // snd_mixtrace: one mix's (S_Update_'s) part in the voices and on its thread
    typedef struct vrsndmixnote_s
    {
        double spatialMs, selectMs, renderMs; // VR_SndPaint: all of it, the voices' choice, their render
        int    voices, blocks, started, held; // the voices rendered, the frames, the new voices started and held back
        // the render's parallel loops (the voices' sources, the ears' lanes): chunks run by the mix's thread and by
        // the pool's helpers, and the mix's thread idle at their joins (a helper's last chunk)
        int    srcCaller, srcHelpers, laneCaller, laneHelpers;
        double srcWaitMs, laneWaitMs;
        double cpuMs;                     // the mix's thread's CPU time (< 0: not known)
        int    preempted, waited, faults; // ... taken off its core, gave it up, its page faults (0 where not known)
        char   pool[200];                 // the pool as the mix began (what its workers ran)
    } vrsndmixnote_t;
    void VR_SndMixNote(int end,
                       vrsndmixnote_t* note); // S_Update_ with snd_mixtrace on: 0 as it begins, 1 at its end (the note filled)
    void VR_SndMixRace(
        const char* file,
        int         line); // S_MixCheckAt (development builds): the channels read at file:line
                   // on the main thread with the mix on the pool, unjoined: the crash report (vr_snd_mixcheck_test counts it)
    void VR_SndBenchAdd(
        int    stage,
        double since); // vr_snd_bench: now - since into this frame's stage (VR_SNDBENCH_*: vr_audiobench.hpp's Stage)
    enum
    {
        VR_SNDBENCH_PAINT   = 3,
        VR_SNDBENCH_QUAKE   = 11,
        VR_SNDBENCH_FILTERS = 12
    };

    int VR_PortalReachMove(struct edict_s* player,
                           const float*    start,
                           const float*    mins,
                           const float*    maxs,
                           const float*    end,
                           int             type,
                           trace_t*        trace);

    void VR_RegisterPackStatus(void);
    int  VR_CanLoadCampaignMap(const char* map);
    void VR_TutorialSinglePlayer(const char* map); // Host_Map_f, no server running: vrtutorial always a single-player game
    int VR_IsVrMap(const char* map); // vrstart, vrtutorial, vrfiringrange: Quake VR's own maps, run in Quake's campaign
    const char* VR_HubMap(void);     // the hub the game starts in and returns to: vrstart
    enum
    {
        VR_HUB_ARENA = 100 // vr_activestartpaknameidx: Arena Mode, the hub's choice that is no campaign (hubmode)
    };
    int VR_CanChangeCampaignMap(const char* map);
    int VR_CanLoadCampaignSave(const char* text);
    int VR_CanLoadSaveMap(
        const char* map,
        const char* text,
        int* spawnCampaign); // Host_Loadgame_f: the save's map in its campaign (vr_save_campaign), not its name's

    // Official campaign context and read-only source roots.
    const char* VR_GameDirectoryRoot(const char* dir, int index);
    void        VR_QuakeVRGameDir(
        char*  out,
        size_t size); // "<base>/quakevr": Quake VR's own folder (its rigs, anims), also under a mod (com_gamedir its)
    void VR_PrepareCampaignDirectories(const char* paths);
    void VR_InitCampaignDirectories(void);
    int VR_IsCampaignDirectory(const char* dir); // id1, hipnotic, rogue or a campaign of the selector's (common.c COM_AddVRGameArg)
    void VR_NoteGameDataMissing(
        const char* exedir); // COM_AddVRGameArg: no base dir has Quake VR's game data (the menus' status box, a centre print)
    const char* VR_GameDataMissingFolder(void); // ... the folder named then (null: found; vr_gamedata_notice 1 previews it)
    const char* VR_GameDataMissingNotice(void); // ... its centre print, once (null: none; vr_progs_client.cpp VR_ShowLoadNotice)
    char* VR_LoadOwnedLocalization(const char* file);
    // "owned/<folder>/<path>": a file of a discovered Dopa/MG1/MG3 folder read in place, unmounted (COM_FindFile).
    int         VR_OwnedFile(const char* name, char* out, int size, int* offset, int* length, int* packed);
    int         VR_IsNativeCampaignLaunch(void);
    int         VR_IsNewCampaignDirectory(const char* dir);
    int         VR_ShouldMountCampaignDirectory(const char* dir);
    int         VR_HasNativeCampaignDirectory(const char* paths);
    int         VR_CampaignDataAvailable(const char* dir);
    void        VR_OpenCampaignSelector(void);
    const char* VR_CampaignTag(int index); // its status in a word or two ("missing"); "" when it is just ready
    const char* VR_CampaignHelp(int index);
    void        VR_SelectCampaign(int index);
    int         VR_CampaignUnavailable(int index);
    int         VR_CampaignInstalled(
        int index); // data complete, and any campaign's it needs (Quoth: AD's) (the experimental rows are offered on this alone)
    int VR_CampaignExperimental(int index); // AD's, Dwell's: a notice first, then their developer launch
    // Setup's preparation's walk through the campaigns (vr_prepare.cpp).
    int         VR_CampaignCount(void);
    const char* VR_CampaignFolder(int index);
    const char* VR_CampaignStartMap(int index);
    int VR_CampaignFolderOnlyWhenActive(int index); // its folder searched only while it is the active campaign (dopa, mg1, mg3)
    int VR_SelectCampaignNoMap(int index); // made the active one, no map started (0: it cannot be played; nothing changed)
    int VR_SelectCampaignNoMapNative(
        int index); // the same, an experimental one (AD, Dwell, Quoth) too, as vr_campaign_native (tests)
    // A remote client plays the server's campaign (vr_mpdownload.cpp; vr_gamedir.cpp, mpcampaign).
    int         VR_CampaignIndexOf(const char* folder); // a campaign's index by its folder ("rogue": 2), -1 none
    const char* VR_CampaignMissingForJoin(int index);   // why this game can't play it for a server ("" it can)
    int VR_JoinCampaign(int index,
                        int rebuild); // made the active one (1); 0: it needs the folders rebuilt and !rebuild, or failed
    int  VR_LeaveJoinedCampaign(void);  // the client's own campaign back: its index, -1 nothing changed
    int  VR_JoinedCampaignHeld(void);   // a server's campaign is active in place of the client's own
    void VR_ForgetJoinedCampaign(void); // the client's own no longer brought back (he started a game here)
    int  VR_MapGameFolder(const char* name, char* out, size_t size);
    void VR_GameFolderName(const char* path,
                           char*       out,
                           size_t      size); // a search path's game folder ("C:/Quake/hipnotic/pak0.pak": hipnotic)
    int  VR_SaveCampaign(
        const char* text); // a save's campaign (vr_save_campaign), -1 if VR_CanLoadCampaignSave would refuse it (quiet)
    const char* VR_CampaignTitle(int index); // "Quake", "Scourge of Armagon", ...
    int         VR_ActiveCampaign(void);
    int VR_CampaignForMap(const char* map); // the campaign a map's name says it is of (e1m1: Quake; start: the active
                                            // one's): the map's own check only, never a save's campaign

    int VR_RunIronman(void); // the run's Ironman is on (vr_runsetup.cpp): no saving, the menus' Save greyed, no autosaves
    // Continue and the autosaves (vr_continue.cpp): the newest save of a campaign's map (manual or automatic:
    // Ironwail's sv_autosave, plus one as each level starts), offered by the main menu's Continue row and the hub's
    // Continue button. One save folder: autosave/<map> (Quake's), autosave/<campaign folder>~<map> (the others'),
    // autosave/<package>~<map> (a Map Library package's: its sha256's first 16).
    void VR_AutosaveName(const char* map,
                         char*       out,
                         size_t      size); // the running game's: the active campaign, the mounted map package
    // Continue on the launch rows (vr_continue.cpp): Select Campaign's campaign rows and the Map Library's packages each
    // offer their game's newest loadable autosave (sha "" or NULL: the campaign's, no package; else that package's).
    void VR_LaunchContinueRefresh(void); // the autosaves read again (the page built)
    // part 0: "Continue (12 min ago): Hard / Classic", 1: "Continue (12 min ago)", 2: "Hard / Classic" (its run),
    // 3: "12 min ago"; NULL: none
    const char* VR_LaunchContinueLabel(int campaign, const char* sha, int part);
    const char* VR_LaunchContinueHelp(int campaign, const char* sha); // its help line; NULL: none
    const char* VR_LaunchContinueSave(int campaign, const char* sha); // the save's name ("autosave/e1m3"); NULL: none
    int         VR_LaunchContinueLoad(int campaign, const char* sha); // loaded next (1), or none (0)
    // vr_continue_rows_test's fixture: `save` copied to `copy` as a map package `sha`'s autosave (that package taken as
    // installed); save NULL: `copy` removed and the package forgotten. 1: done.
    int  VR_LaunchContinueTestFixture(const char* save, const char* copy, const char* sha);
    void VR_SaveContext(char*       out,
                        size_t      size,
                        const char* title,
                        double mapTime); // SaveData_Fill: the save's context lines (// qvr_campaign, qvr_package, ...)
    int  VR_SavePackage(const char* text,
                        const char* savepath,
                        char*       sha,
                        size_t      size); // the save's map package ("": none); 0: it doesn't say
    int  VR_SavePackageReady(const char* text,
                             const char* savepath); // 0 (said, on screen too) when its map package is not installed
    int  VR_SaveMenuLabel(const char* path,
                          char*       out,
                          size_t      size); // the Load/Save menus' line: "Dimension of the Machine - The Gateway"
    int VR_AutosaveAllowed(const char* map); // 0 on Quake VR's own maps (vr*: the hub, the tutorial, the calibration room...)
    void VR_ContinueRefresh(void); // looks for the newest loadable save again (the main menu opened, a VR map spawned)
    int  VR_ContinueAvailable(void);
    void VR_ContinueDescribe(char*  title,
                             size_t titlesize,
                             char*  detail,
                             size_t detailsize); // "the Installation (e1m2)", "Quake, 5 minutes ago"
    void VR_ContinueStart(void); // loads it (its campaign made the active one first: VR_CanLoadCampaignSave)
    void VR_RegisterContinue(void);
    // The rotating autosaves: vr_autosave_slots per map, autosave/<name>.sav the newest, <name>@2.sav, @3... older.
    void VR_AutosaveRotate(
        const char* path); // Host_Savegame_f's `save <name> 0 rotate`: each kept one a slot older, the oldest replaced
    int VR_AutosaveAny(void);         // nonzero if autosave/ has one (the main menu's Load Autosave row; not read)
    int VR_AutosaveListRefresh(void); // the loadable autosaves, newest first (the Load Autosave menu, the death menu): how many
    void VR_AutosaveDescribe(int    i,
                             char*  line1,
                             size_t size1,
                             char*  line2,
                             size_t size2); // "e1m3: The Necropolis", "Health 65 Armor 50, 3:12 in, 5 min ago"
    int VR_AutosaveListHidden(void); // the loadable autosaves of other games the last refresh left out (vr_autosave_list_all 0)
    void VR_AutosaveListScope(char* out, size_t size); // what the list shows: the game played now's title, or "All Games"
    int  VR_AutosaveListToggleAll(void);               // vr_autosave_list_all flipped, the list read again: how many
    void VR_AutosaveLoad(int i);                       // the i-th of that list loaded (queued)

    // Music read in place (vr_music.cpp): a CD track from the game folders on the search path, or from the owned
    // rerelease/store installs where they are (never mounted, copied or written), per campaign.
    typedef struct vr_musicfile_s
    {
        char path[MAX_OSPATH]; // the track's file, or the pak that holds it
        long offset, length;   // the track inside `path` (a loose file: 0 and its size)
        int  pak;
        char ext[16];            // its extension: the codec bgmusic opens it with
        char name[64];           // "music/track02.ogg": the stream's name
        char source[MAX_OSPATH]; // where it was found, for the log: a game folder or an owned install's root
    } vr_musicfile_t;
    int  VR_FindMusicTrack(int track, const char* const* exts, int numExts, vr_musicfile_t* out);
    int  VR_MusicCampaignTrack(const char* folder, int track); // a campaign's own track's number (vr_music.cpp), or 0
    int  VR_MusicTrackAvailable(int track);
    void VR_SetMusicTrackAvailableHook(int (*hook)(int));
    void VR_MusicWhichTrack(int track);
    // Waiting leaves the decoded samples available to poll. Discard only on close or a successful seek.
    void VR_MusicAsyncWait(void);
    void VR_MusicAsyncDiscard(void);
    // 0 idle, 1 collected, 2 still running. A starving mixer can request a blocking collection.
    int VR_MusicAsyncPoll(void* stream, int* outResult, void** outBuf, int wait);
    int VR_MusicAsyncKick(void* stream, int maxBytes, int (*readFn)(void* stream, int maxBytes, void* buf, int loop), int loop);
    const char* VR_ActiveCampaignFolder(void);
    const char* VR_OwnedReadRoot(int index);

#ifdef __cplusplus
}
#endif

#endif // QVR_VR_API_CONTENT_H
