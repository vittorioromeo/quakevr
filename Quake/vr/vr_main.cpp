#include "vr_interactive_fixtures.hpp"
#include "vr_seat_observations.hpp"
#include "vr_display_notice.hpp"
// vr_main.cpp -- Quake VR module lifetime, core cvars and per-frame update.

#include "vr_svstatus.hpp"
#include "cvars/vr_cvars_debug.hpp"
#include "vr_revspin.hpp"
#include "vr_viewtrace.hpp"
#include "vr_crtheap.h"
#include <stdio.h>
#include "vr_hand.hpp"
#include "vr_gadget.hpp"
#include "vr_gatepicture.hpp"
#include "vr_gatetransition.hpp"
#include "vr_drips.hpp"
#include "vr_playergore.hpp"
#include "vr_animrec.hpp"
#include "vr_diskcache.hpp"
#include "vr_program_cache.hpp"
#include "vr_dynres.hpp"
#include "vr_warmup.hpp"
#include "vr_tracy.h"
#include "vr_spacewarp.hpp"
#include "vr_temporal.hpp"
#include "vr_reflex.hpp"
#include "vr_cheats.hpp"
#include "vr_closeup.hpp"
#include "vr_modelmetadata.hpp"
#include "vr_ambient.hpp"
#include "vr_audio.hpp"
#include "vr_admelee.hpp"
#include "vr_agarmor.hpp"
#include "vr_rig2.hpp"
#include "vr_shoulderjoin.hpp"
#include "vr_armourdata.hpp"
#include "vr_armourstudio.hpp"
#include "vr_reloadstudio.hpp"
#include "vr_deathstudio.hpp"
#include "vr_meleeaudit.hpp"
#include "vr_ragtool_session.hpp"
#include "vr_navfollow_path.hpp"
#include "vr_meleeaudit_view.hpp"
#include "vr_meleetell.hpp"
#include "vr_menupause.hpp"
#include "vr_humlook.hpp"
#include "vr_adcrossbow.hpp"
#include "vr_mapstyle.hpp"
#include "vr_adguns.hpp"
#include "vr_adweapons.hpp"
#include "vr_slidesound.hpp"
#include "vr_framewatch.hpp"
#include "vr_flatswim.hpp"
#include "vr_lancecharge.hpp"
#include "vr_render.hpp"
#include "vr_bullettime.hpp"
#include "vr_bench.hpp"
#include "vr_edictindex.hpp"
#include "vr_findradius.hpp"
#include "vr_svtickprof.h"
#include "vr_hitmodel.hpp"
#include "vr_box3d.hpp"
#include "vr_hull.hpp"
#include "vr_nav.hpp"
#include "vr_navfollow.hpp"
#include "vr_unstick.hpp"
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include "q_stdinc.h"
#include "q_limits.h"
#include "sys.h"
#include "strl_fn.h"
#include "common.h"
#include "bspfile.h"
#include "zone.h"
#include "cvar.h"
#include "cmd.h"
#include "q_gl.h"
#include "console.h"
#include "vid.h"
#include "screen.h"
#include "render.h"
#include "q_sound.h"
#include "client.h"
#include "gl_model.h"
#include "keys.h"
#include "input.h"
#include "menu.h"
#include "glquake.h"
#include "host.h"
#include "SDL_error.h"
#include "SDL_events.h"
#include "SDL_hints.h"
#include "SDL_stdinc.h"
#include "SDL_video.h"
#include "Zancle/Base/IntTypes.hpp"
#include "vr_engine_draw.hpp"
#include "vr_engine_sound.hpp"
#include "vr_avatar.hpp"
#include "vr_handrig.hpp"
#include "vr_profile.h"
#include "vr_textedit.h"
#include "vr_files.hpp"
#include "vr_imgcache.hpp"
#include "vr_modelkeep.hpp"
#include "vr_imgprefetch.hpp"
#include "vr_textweaks.hpp"
#include "vr_texstudio.hpp"
#include "vr_weather.hpp"
#include "vr_weatherstudio.hpp"
#include "vr_loadoutstudio.hpp"
#include "vr_soundmix.hpp"
#include "vr_anchor.hpp"
#include "vr_kickcancel.hpp"
#include "vr_adtank.hpp"
#include "vr_cellcord.hpp"
#include "vr_pouchitems.hpp"
#include "vr_chainsaw.hpp"
#include "vr_drill.hpp"
#include "vr_drillsound.hpp"
#include "vr_magholster.hpp"
#include "vr_climbrope.hpp"
#include "vr_ropeshadow.hpp"
#include "vr_decals.hpp"
#include "vr_permdecals.hpp"
#include "vr_gfxpresets.hpp"
#include "vr_gore.hpp"
#include "vr_gorepresets.hpp"
#include "vr_gameplaypresets.hpp"
#include "vr_bloodstream.hpp"
#include "vr_goresound.hpp"
#include "vr_shootlights.hpp"
#include "vr_grasssound.hpp"
#include "vr_grasshands.hpp"
#include "vr_bloodprints.hpp"
#include "vr_bloodflow.hpp"
#include "vr_envmap.hpp"
#include "vr_lighting.hpp"
#include "vr_angvel.hpp"
#include "vr_animsmooth.hpp"
#include "vr_mdldequant.hpp"
#include "vr_blowline.hpp"
#include "vr_dirparryviz.hpp"
#include "vr_hitreact.hpp"
#include "vr_headaim.hpp"
#include "vr_backend.hpp"
#include "vr_throw.hpp"
#include "vr_client.hpp"
#include "vr_body.hpp"
#include "vr_bodytrack.hpp"
#include "vr_dlightmap.hpp"
#include "vr_hands.hpp"
#include "vr_handpose.hpp"
#include "vr_held.hpp"
#include "vr_holsterzones.hpp"
#include "vr_hosterror.hpp"
#include "vr_hotblade.hpp"
#include "vr_carry2h.hpp"
#include "vr_highlights.hpp"
#include "vr_lootbeams.hpp"
#include "vr_hubmark.hpp"
#include "vr_propose_defaults.hpp"
#include "vr_configsave.hpp"
#include "vr_input.hpp"
#include "vr_lines.hpp"
#include "vr_loading.hpp"
#include "vr_limits.hpp"
#include "vr_mapindex.hpp"
#include "vr_slipseer.hpp"
#include "vr_update.hpp"
#include "vr_obs.hpp"
#include "vr_discord.hpp"
#include "vr_takes.hpp"
#include "vr_renderdoc.hpp"
#include "vr_modelwatch.hpp"
#include "vr_blender.hpp"
#include "vr_ad.hpp"
#include "vr_rules.hpp"
#include "vr_mapinstall.hpp"
#include "vr_mpdownload.hpp"
#include "vr_relight.hpp"
#include "vr_relight_tool.hpp"
#include "vr_stealth.hpp"
#include "vr_stereo.hpp"
#include "vr_stereo_single.hpp"
#include "vr_msgtokens.hpp"
#include "vr_ctrlicons.hpp"
#include "vr_text3d.hpp"
#include "vr_oneusescreen.hpp"
#include "vr_tips.hpp"
#include "vr_timescale.hpp"
#include "vr_timescale_tracking.hpp"
#include "vr_torso.hpp"
#include "vr_twohand.hpp"
#include "vr_config.hpp"
#include "vr_cvars.hpp"
#include "tunables/vr_tunables_misc_m.hpp"
#include "tunables/vr_tunables_misc_x.hpp"
#include "vr_main.hpp"
#include "vr_mirrorcap.hpp"
#include "vr_platform.h"
#include "vr_doom.hpp"
#include "vr_physics.hpp"
#include "vr_mem.hpp"
#include "vr_menu.hpp"
#include "vr_checklist.hpp"
#include "vr_scenario.hpp"
#include "vr_scenario_view.hpp"
#include "vr_updatepanel.hpp"
#include "vr_armrun.hpp"
#include "vr_lightstyle.hpp"
#include "vr_menuui.hpp"
#include "vr_window.hpp"
#include "vr_vkeyboard.hpp"
#include "vr_motion.hpp"
#include "vr_zancle.hpp"
#include "vr_holstersetup.hpp"
#include "vr_blade.hpp"
#include "vr_barrelmask.hpp"
#include "vr_bladeedit.hpp"
#include "vr_posestudio.hpp"
#include "vr_poselineup.hpp"
#include "vr_posing.hpp"
#include "vr_prepare.hpp"
#include "vr_gatepictures.hpp"
#include "vr_sightalign.hpp"
#include "vr_bigfont.hpp"
#include "vr_bindsetup.hpp"
#include "vr_fontstyle.hpp"
#include "vr_bodycal.hpp"
#include "vr_bodyclone.hpp"
#include "vr_setup.hpp"
#include "vr_floorcal.hpp"
#include "vr_caldemo.hpp"
#include "vr_poserec.hpp"
#include "vr_seat.hpp"
#include "vr_seated.hpp"
#include "vr_alloccount.hpp"
#include "vr_alloccount.h"
#include "vr_ao.hpp"
#include "vr_profile.hpp"
#include "vr_portals.hpp"
#include "vr_ragtest.hpp"
#include "vr_ragdoll.hpp"
#include "vr_protocol.hpp"
#include "vr_server_init.hpp"
#include "vr_view.hpp"
#include "vr_walltorch.hpp"
#include "vr_muzzlewisps.hpp"
#include "vr_voicenotes.hpp"
#include "vr_local_events.hpp"
#include "vr_derived_models.hpp"
#include "vr_client_view_sink.hpp"
#include "vr_rubble.hpp"
#include "vr_clientworld.hpp"
#include "vr_flatsight.hpp"
#include "vr_report_view.hpp"
#include "vr_notectx_client.hpp"
#include "vr_voicechat.hpp"
#include "vr_voicerelay.hpp"
#include "vr_coopmarkers.hpp"
#include "vr_detail.hpp"
#include "vr_worldarrays.hpp"
#include "vr_extmaps.hpp"
#include "vr_pbr.hpp"
#include "vr_flashlight.hpp"
#include "vr_lighter.hpp"
#include "vr_flatfeet.hpp"
#include "vr_flatlook.hpp"
#include "vr_flathdr.hpp"
#include "vr_visor.hpp"
#include "vr_flatplay.hpp"
#include "vr_startmode.hpp"
#include "vr_flycam.hpp"
#include "vr_ragtool.hpp"
#include "vr_imgui.hpp"
#include "vr_rigdata.hpp"
#include "vr_rigseq.hpp"
#include "vr_rigstudio.hpp"
#include "vr_run_choices.hpp"
#include "vr_runsetup.hpp"
#include "vr_arenadirector.hpp"
#include "vr_waveeditor.hpp"
#include "vr_weaponstudio.hpp" // (its own window: vr_weaponstudio.cpp, its keys' page layout: vr_weaponstudio_ui.cpp)
#include "vr_gearlights.hpp"
#include "vr_grasp.hpp"
#include "vr_gripfit.hpp"
#include "vr_modelcollide.hpp"
#include "vr_selfcollide.hpp"
#include "vr_gpustats.hpp"
#include "vr_vram.hpp"
#include "vr_foveated.hpp"
#include "vr_jobs.hpp"
#include "vr_gfx.hpp"
#include "vr_gfx_selftest.hpp"
#include "vr_imgui_qvk.hpp"
#include "vr_glutil.hpp"
#include "vr_monsterdata.hpp"
#include "vr_props.hpp"
#include "vr_propthink.hpp"
#include "vr_retro.hpp"
#include "vr_fatigue.hpp"
#include "vr_xr_runtime.hpp"
#include "vr_weight.hpp"
#include "vr_weapons.hpp"
#include "vr_painknock.hpp"
#include "vr_mgroups.hpp"
#include "vr_particles.hpp"
#include "vr_shells.hpp"
#include "vr_gunsfx.hpp"
#include "vr_impacts.hpp"
#include "vr_autopump.hpp"
#include "vr_explosiondebris.hpp"
#include "vr_rubble.hpp"
#include "vr_physsound_client.hpp"
#include "vr_geomodx_test.hpp"
#include "vr_geomodledge_test.hpp"
#include "vr_geomodprotect_test.hpp"
#include "vr_carveislands_test.hpp"
#include "vr_carveperf.hpp"
#include "vr_grass.hpp"
#include "vr_amb_fx.hpp"
#include "vr_amb_flies.hpp"
#include "vr_magholster_test.hpp"
#include "vr_handreach_test.hpp"
#include "vr_climbdrawn.hpp"
#include "vr_amb_webs.hpp"
#include "vr_burnfx.hpp"
#include "vr_dynamite_fx.hpp"
#include "vr_amb_shafts.hpp"
#include "vr_amb_moss.hpp"
#include "vr_savefx.hpp"
#include "vr_treeboughs.hpp"
#include "vr_weaponfx.hpp"
#include "vr_worldtext.hpp"
#include "vr_water.hpp"
#include "vr_dents.hpp"
#include "vr_wounds.hpp"
#include "vr_cleanskins.hpp"
#include "vr_sights.hpp"
#include "vr_skinedge.hpp"
#include "vr_rangerhead.hpp"
#include "vr_voice.hpp"
#include "vr_closequarters.hpp"
#include "vr_toolgun.hpp"
#include "vr_toolgun_brush.hpp"
#include "vr_mapcheck.hpp"
#include "vr_climb_stats.hpp"
#include "vr_arenacards.hpp"
#include "vr_worldui.hpp"
#include "vr_weaponwheel.hpp"
#include "vr_brushes.hpp"
#include "vr_brush_materials.hpp"
#include "vr_carve_view.hpp"
#include "vr_brush_view.hpp"
#include "vr_deform.hpp"
#include "vr_geomod.hpp"
#include "vr_geomod_diag.hpp"
#include "vr_worldcells.hpp"
#include "vr_worldrelight.hpp"
#include "vr_lightfixtures.hpp"
#include "vr_carvesupport.hpp"
#include "vr_geomod_net.hpp"
#include "vr_geomodtex.hpp"
#include "vr_geomoddoors.hpp"
#include "vr_maptex.hpp"
#include "vr_meleeroom.hpp"
#include "vr_geomod_water.hpp"
#include "vr_ladders.hpp"
#include "vr_upscale.hpp"
#include "vr_api_host.h"
#include "vr_api_runtime.h"
#include "vr_api_fs.h"
#include "vr_gltexels.h"
#include "vr_eyecheck.h"
#include "vr_api_client.h"
#include "vr_api_content.h"
#include "vr_api_startup.h"
#include "q_gltypes.h"
#include "vr_api_render.h"

#if defined(SDL_FRAMEWORK) || defined(NO_SDL_CONFIG)
    #include <SDL2/SDL.h>
#else
    #include "SDL.h"
#endif

#include "Zancle/Algorithm/Sort.hpp"
#include "Zancle/Base/GetArraySize.hpp"
#include "Zancle/Base/Abort.hpp"
#include "Zancle/Base/Assert.hpp"
#include "Zancle/Base/Macros.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strncmp.hpp"
#include "Zancle/Base/Strstr.hpp"
#include "Zancle/Chrono/Clock.hpp"
#include "Zancle/Chrono/Time.hpp"
#include "Zancle/Concurrency/Thread.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Acos.hpp"
#include "Zancle/Math/Asin.hpp"
#include "Zancle/Math/Ceil.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "vr_testkit.hpp"   // (vr_fpscap_test)
static void fpscapTest_f(); // (vr_fpscap_test: below VR_SwapIntervalOverride)
#include "Zancle/Math/Floor.hpp"
#include "Zancle/Math/Lround.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Tan.hpp"
#include "Zancle/Math/Atan.hpp"
#include "Zancle/String/String.hpp"
#include "Zancle/Vocabulary/UniquePtr.hpp"

#include <stdarg.h>
#include <stdlib.h>
#if defined(__linux__)
    #include <malloc.h>
#endif
#include <time.h>

using namespace qvr;

extern "C" void   TexMgr_MemStats(int* count, int* normalmaps, double* megabytes); // gl_texmgr.c
extern "C" int    r_numactiveparticles;                                            // r_part.c
extern "C" cvar_t host_maxfps, vid_vsync, vid_refreshrate; // host.c, gl_vidsdl.c (the menu's status box)

namespace
{

struct State
{
    za::UniquePtr<qvr::Backend> backend;
    qvr::TrackingState          tracking;
    qvr::timescale::HandFilter  slowHands;
    qvr::profile::PanelAnchor   profilerPanel;
    qvr::FrameState             frame;
    bool                        restartRequested{false};
    // Started before the configs for the shader compile's loading panel (startForLoading): the configs' vr_enabled 1
    // with the same backend keeps it instead of restarting it (settleEarlyStart).
    startmode::StartMode startMode; // VR or flat screen (vr_startmode.cpp)
    bool                 earlyStart{false};
    bool                 earlyTried{false}; // (once a run)
    char                 earlyName[32]{};   // the backend it asked for
};

State* state = nullptr;

[[nodiscard]] za::UniquePtr<qvr::Backend> createBackend(const char* name)
{
    if (!ZA_STRCMP(name, "mock"))
    {
        return qvr::makeMockBackend();
    }

    if (!ZA_STRCMP(name, "openxr"))
    {
        if (auto backend = qvr::makeOpenXrBackend())
        {
            return backend;
        }

        Con_Warning("VR: this build has no OpenXR support\n");
        return nullptr;
    }

    Con_Warning("VR: unknown backend \"%s\" (available: openxr, mock)\n", name);
    return nullptr;
}

void stopBackend()
{
    if (!state->backend)
    {
        return;
    }

    Con_Printf("VR: stopping %s backend\n", state->backend->name());
    state->backend->stop();
    state->backend.reset();
    state->slowHands = timescale::HandFilter{};
    stereo::releaseTargets(); // the eye-sized GL objects (made again when the eyes are next drawn)
}

// The renamed launch flags' old names, kept as deprecated aliases until 1.3 (docs/vr-port/LAUNCH_FLAGS.md): each said
// once at start-up (VR_ClientInit, noteDeprecatedFlags).
struct DeprecatedFlag
{
    const char* old;
    const char* now;
};
constexpr DeprecatedFlag deprecatedFlags[] = {
    {"-vrmock", "+vr_backend mock"},
    {"-vr-hide-mirror", "-hidemirror"},
    {"-vr-unattended", "-unattended"},
};

void noteDeprecatedFlags()
{
    for (const DeprecatedFlag& f : deprecatedFlags)
    {
        if (COM_CheckParm(f.old))
        {
            Con_Printf("note: %s is deprecated (removed in 1.3): use %s\n", f.old, f.now);
        }
    }
}

// A launch flag given by its name or by its deprecated old one (deprecatedFlags).
[[nodiscard]] bool flagOrOldName(const char* flag, const char* old)
{
    return COM_CheckParm(flag) != 0 || COM_CheckParm(old) != 0;
}

// The backend the command line names, read before the `+` commands apply (VR_BeforeVideoInit, earlyBackend):
// `+vr_backend <name>`; -vrmock, its deprecated alias (until 1.3: "mock", whatever vr_backend says). Null: none named.
[[nodiscard]] const char* commandLineBackend()
{
    if (COM_CheckParm("-vrmock"))
    {
        return "mock";
    }
    const int named = COM_CheckParm("+vr_backend");
    return named && named + 1 < com_argc ? com_argv[named + 1] : nullptr;
}

// The backend startBackend makes.
[[nodiscard]] const char* requestedBackend()
{
    return COM_CheckParm("-vrmock") ? "mock" : vr_backend.string;
}

// The backend the configs will ask for, guessed before they run (startForLoading): the command line's (`+vr_backend
// <name>`, commandLineBackend), else vr_backend's own (not saved: its default, openxr) on Android only. Null: none expected
// (`+vr_enabled 0` on the command line), or a PC run that names none (its configs or a test's may name the mock: the
// real runtime is never started early there).
[[nodiscard]] const char* earlyBackend()
{
    const int enabled = COM_CheckParm("+vr_enabled");
    if (enabled && enabled + 1 < com_argc && !Q_atof(com_argv[enabled + 1]))
    {
        return nullptr;
    }
    if (const char* named = commandLineBackend())
    {
        return named;
    }
#ifdef __ANDROID__
    return vr_backend.string;
#else
    return nullptr;
#endif
}

void startBackend(const char* name)
{
    // -flatscreenmode implies no VR backend (vr_flatplay.cpp, docs/vr-port/FLATPLAY.md): the mode plays the VR gameplay
    // on the desktop screen and runs only while no headset session is up, so the flag is what asks for no backend --
    // what `vr_backend none; vr_restart` used to be typed for. It says so once; the game plays in a headset when the
    // flag is not given.
    if (flatplay::flagGiven())
    {
        flatplay::noteBackendImplied();
        return;
    }

    // (`+vr_backend mock`: the mock headset; the review's re-evaluation runs a second copy of the game beside the one
    // in the headset with it: it must never open the runtime's session.)
    za::UniquePtr<qvr::Backend> backend = createBackend(name);
    if (!backend)
    {
        return;
    }

    VR_StepBegin(va("VR backend start (%s)", backend->name())); // the start-up trace (vr_startlog.cpp)
    const bool started = backend->start();
    VR_StepEnd();
    if (!started)
    {
        Con_Warning("VR: failed to start %s backend (vr_restart to retry)\n", backend->name());
        backend->stop();
        // The runtimes' logs kept with the run's (vr_runlogs.cpp), and the bug report offered.
        VR_LogsIncident(va("the VR start failed (%s backend)", backend->name()));
        Con_Printf(
            "\x02"
            "VR: a bug report can be made with Advanced Settings > Headset > Create Bug Report (or bugreport in the console): "
            "this run's logs in one zip, in quakevr\\bugreports\n");
        startmode::vrFailed(!q_strcasecmp(name, "openxr")); // flat-screen play instead, and why on a page
        return;
    }

    Con_Printf("VR: started %s backend\n", backend->name());
    state->backend = ZA_MOVE(backend);
    startmode::vrStarted();
}

// The runtime ended the session (beginFrame returned false). The runtime asking the game to exit (the player quit it
// from SteamVR's dashboard, Virtual Desktop's or Meta's menu: OpenXR's EXITING) quits the game, as the console's quit
// does, the config saved (vr_xr_exit_quits 1; 0 1.0.0's way: flat); the headset or runtime lost: flat, VR restartable.
void sessionEnded()
{
    const bool exit = state->backend->sessionEnd() == qvr::Backend::SessionEnd::Exit;
    const bool quit = exit && vr_xr_exit_quits.value != 0.f;
    const char* line = quit ? "VR: the runtime asked the game to exit: quitting (vr_xr_exit_quits 1)\n"
                       : exit ? "VR: the runtime asked the game to exit: playing flat (vr_xr_exit_quits 0; vr_restart starts "
                                "VR again)\n"
                              : va("VR: %s session lost: playing flat (the headset or the runtime went away; vr_restart, "
                                   "Advanced Settings > Headset > Restart VR, starts VR again)\n",
                                   state->backend->name());
    if (quit)
    {
        Con_Printf("%s", line);
    }
    else
    {
        Con_Warning("%s", line);
    }
    xrruntime::logLine(line);
    const char* states = state->backend->sessionStates();
    if (states[0])
    {
        const char* statesLine = va("VR: the session's last states: %s\n", states);
        Con_Printf("%s", statesLine);
        xrruntime::logLine(statesLine);
    }
    stopBackend(); // the session and the instance destroyed (before the quit too)
    if (quit)
    {
        CL_Disconnect(); // as closing the window does (in_sdl.c): Host_Shutdown saves the config
        Sys_Quit();
    }
}

void onBackendSettingChanged(cvar_t* /* var */)
{
    // Applied at the start of the next frame, not from inside the cvar callback, so that
    // settings loaded from config.cfg before video init are handled uniformly.
    if (state)
    {
        state->restartRequested = true;
    }
}

void VR_Restart_f()
{
    if (state)
    {
        state->restartRequested = true;
        state->earlyStart       = false; // (asked for: a real restart, an early start or not)
    }
}

// vr_startgame's start, queued (Cbuf_InsertText): with VR enabled, the vrstart hub (tutorial, settings and the mission
// packs' portals) as the old engine did, or the calibration room at a first start; otherwise (flat) the main menu. A
// map or demo started from the command line runs instead of any. -nostartmap: none of them (a test harness's games,
// which get their map or connect by command: the MP harness's clients joined 6 s sooner without the hub's load first).
void startGameCommands()
{
    if (COM_CheckParm("-nostartmap"))
    {
        return;
    }

    if (vr_enabled.value && !svstatus::local().active && !cls.demoplayback && cls.state != ca_connected)
    {
        if (vr_setup_pending.value != 0.f)
        {
            // A first start (no saved config: vr_setup_pending, vr_cvars.cpp): the calibration room, not the hub.
            Cvar_SetValueQuick(&vr_setup_pending, 0.f);
            Con_Printf("VR: a first start: VR Calibration (the main menu's VR Calibration runs it again)\n");
            Cbuf_InsertText("vr_setup\n");
            return;
        }
        if (vr_tutorial_started.value == 0.f)
        {
            // The game started for the first time (the calibration room's way out leads here too: QC changelevel_touch):
            // the tutorial, on Easy (the map sets vr_tutorial_started as it loads: then the hub is where VR starts).
            Con_Printf("VR: the first start: the tutorial (vrtutorial)\n");
            Cbuf_InsertText("maxplayers 1; deathmatch 0; coop 0; skill 0; map vrtutorial\n");
            return;
        }
        Cbuf_InsertText(va("maxplayers 1; deathmatch 0; coop 0; map %s\n", Cmd_Quote(VR_HubMap())));
        return;
    }

    // No attract demos (the author's decision, 2026-11-19): flat goes straight to the main menu.
    if (!svstatus::local().active && !cls.demoplayback && cls.state != ca_connected)
    {
        cls.demonum = -1; // not in a demo loop (CL_NextDemo after an explicit playdemo stays idle)
        Cbuf_InsertText("menu_main\n");
    }
}

// quake.rc's last command (startGameCommands), then the installer's first-start relight.
void VR_StartGame_f()
{
    if (cls.state == ca_dedicated)
    {
        return;
    }

    // Every config has run (autoexec.cfg too): the controller keys still the VR ones?
    qvr::input::guardBindings();

    // (A vr_motion_eval from the start-up script loads its own map: neither the hub nor the demos meanwhile.)
    if (qvr::motion::evaluating())
    {
        return;
    }

    // The installer's preparation run (-prepare): its maps and relight, then it quits; not the first start's relight
    // either (its marker is the installer's fallback when this one did not finish).
    if (qvr::prepare::active())
    {
        qvr::prepare::start();
        return;
    }

    // VR or flat screen not known yet: run again once the player has answered (vr_startmode.cpp).
    if (startmode::waitsForAnswer())
    {
        startmode::holdStartGame();
        return;
    }

    startGameCommands();
    // The installer's marker in the game folder (vr_relight.cpp), whichever way the game was started (its Play, a
    // shortcut, Steam): inserted last, so it runs first, before the hub or the map loads, as the installer's old
    // +vr_relight_batch everything did (now vr_relight_batch official: not the Library's nor AD's maps).
    qvr::relight::firstStart();
}

void printPose(const char* label, const qvr::Pose& pose)
{
    Con_Printf("  %-5s %s pos (%.2f %.2f %.2f) rot (%.2f %.2f %.2f %.2f)\n",
               label,
               pose.valid ? "valid  " : "invalid",
               pose.position.x,
               pose.position.y,
               pose.position.z,
               pose.orientation.w,
               pose.orientation.x,
               pose.orientation.y,
               pose.orientation.z);
}

void VR_Status_f()
{
    if (!state->backend)
    {
        Con_Printf("VR: inactive (vr_enabled %s, vr_backend \"%s\")\n", vr_enabled.string, vr_backend.string);
        return;
    }

    Con_Printf("VR: active, backend \"%s\" (%s), world scale %g\n",
               state->backend->name(),
               state->backend->runtimeName(),
               vr_world_scale.value);

    // The eyes: the size rendered at (vr_render_scale times the image's), and the images handed to
    // the runtime (its recommended size, SteamVR's resolution included; its largest).
    const qvr::EyeSizes sizes        = state->backend->eyeSizes();
    const int           renderWidth  = qvr::scaledEyeSize(sizes.width, sizes.maxWidth);
    const int           renderHeight = qvr::scaledEyeSize(sizes.height, sizes.maxHeight);
    const double        pixels       = static_cast<double>(renderWidth) * renderHeight;
    const double        imagePixels  = static_cast<double>(sizes.width) * sizes.height;
    Con_Printf(
        "  eyes  rendered %dx%d (vr_render_scale %g: %.0f%% of the image's pixels), images %dx%d (recommended "
        "%dx%d, largest %dx%d)\n",
        renderWidth,
        renderHeight,
        vr_render_scale.value,
        imagePixels > 0.0 ? 100.0 * pixels / imagePixels : 0.0,
        sizes.width,
        sizes.height,
        sizes.recommendedWidth,
        sizes.recommendedHeight,
        sizes.maxWidth,
        sizes.maxHeight);
    // The menu's status box's eye lines: the panel and the runtime's share of it, a warning if too large.
    {
        za::Vector<za::String> lines;
        qvr::eyeSizeLines(*state->backend, lines);
        for (const za::String& line : lines)
        {
            Con_Printf("  status: %s\n", line.cStr());
        }
    }

    // The lenses' hidden area (vr_visibility_mask): its share of the image, and its bounds in the
    // eye's tangent space against the eye's field of view (they should lie within it).
    for (int eye = 0; eye < 2; eye++)
    {
        const qvr::HiddenArea* h = state->backend->hiddenArea(eye);
        if (!h)
        {
            Con_Printf("  hidden area: not given by the runtime (no XR_KHR_visibility_mask)\n");
            break;
        }
        const qvr::Fov& fov = state->frame.eyes[eye].fov;
        const float     l = za::tan(fov.left), r = za::tan(fov.right), u = za::tan(fov.up), d = za::tan(fov.down);
        double          area = 0.0;
        glm::vec2       lo{1e9f}, hi{-1e9f};
        for (za::SizeT i = 0; i + 2 < h->indices.size(); i += 3)
        {
            const glm::vec2 a = h->vertices[h->indices[i]];
            const glm::vec2 b = h->vertices[h->indices[i + 1]];
            const glm::vec2 c = h->vertices[h->indices[i + 2]];
            area += 0.5 * za::fabs(static_cast<double>((b.x - a.x) * (c.y - a.y) - (c.x - a.x) * (b.y - a.y)));
        }
        for (const glm::vec2& v : h->vertices)
        {
            lo = glm::min(lo, v);
            hi = glm::max(hi, v);
        }
        const double image = static_cast<double>(r - l) * static_cast<double>(u - d);
        Con_Printf(
            "  hidden area %c: %zu triangles, %.1f%% of the image (%s); x %.2f..%.2f y %.2f..%.2f, view %.2f..%.2f "
            "%.2f..%.2f\n",
            eye == 0 ? 'L' : 'R',
            h->indices.size() / 3,
            image > 0.0 ? 100.0 * area / image : 0.0,
            vr_visibility_mask.value != 0.f ? "masked" : "vr_visibility_mask 0",
            h->vertices.empty() ? 0.f : lo.x,
            h->vertices.empty() ? 0.f : hi.x,
            h->vertices.empty() ? 0.f : lo.y,
            h->vertices.empty() ? 0.f : hi.y,
            l,
            r,
            d,
            u);
    }
    printPose("head", state->tracking.head);
    printPose("off", state->tracking.hands[qvr::HAND_OFF]);
    printPose("main", state->tracking.hands[qvr::HAND_MAIN]);

    const hands::State& hs = hands::current();
    if (hs.valid)
    {
        for (int h : {qvr::HAND_OFF, qvr::HAND_MAIN})
        {
            const int freeMode = twohand::freeHelping(h) ? twohand::freeMode(1 - h) : -1;
            Con_Printf("  %-5s angles (%.1f %.1f %.1f), weapon %d, hotspot %d%s%s%s%s\n",
                       h == qvr::HAND_MAIN ? "main" : "off",
                       hs.rot[h].x,
                       hs.rot[h].y,
                       hs.rot[h].z,
                       cl.stats[h == qvr::HAND_MAIN ? protocol::STAT_QVR_WEAPON : protocol::STAT_QVR_WEAPON2],
                       hs.hotspot[h],
                       client::grabbing(h) ? ", grabbing" : "",
                       twohand::helping(h) ? ", helping two-handed" : "",
                       freeMode < 0                        ? ""
                       : twohand::carrying(1 - h)          ? " (anywhere: both hands on the carried weapon)"
                       : freeMode == twohand::FREE_SUPPORT ? " (anywhere: supporting)"
                       : freeMode == twohand::FREE_RIGID   ? " (anywhere: rigid)"
                       : freeMode == twohand::FREE_POLE    ? " (anywhere: on its pole)"
                                                           : " (anywhere: as a foregrip)",
                       twohand::carrying(h) ? ", carrying off its handle" : "");
            // (lancespear: a pole weapon's beam goes along its pole, the line from the hand to the muzzle.)
            const int slot = weapons::heldSlot(h);
            if (slot >= 0 && hs.muzzleValid[h] && glm::distance(hs.muzzle[h], hs.pos[h]) > 1.f)
            {
                const glm::vec3 shot = hands::forward(view::heldShotAngles(hs.rot[h], h)); // (flipped: as drawn, lance3)
                const glm::vec3 line = glm::normalize(hs.muzzle[h] - hs.pos[h]);
                Con_Printf("  %-5s the shot %.1f deg off the line from the hand to the muzzle (%.1f deg above it)\n",
                           h == qvr::HAND_MAIN ? "main" : "off",
                           glm::degrees(za::acos(za::clamp(glm::dot(shot, line), -1.f, 1.f))),
                           glm::degrees(za::asin(za::clamp(shot.z, -1.f, 1.f)) - za::asin(za::clamp(line.z, -1.f, 1.f))));
            }
        }
        Con_Printf("  two-handed aiming: %s\n", twohand::aiming() ? "yes" : "no");
    }
}

// ---- vr_memstats: what the game holds, to tell a leak across map loads ---------------------------

#ifdef _WIN32
// GetProcessMemoryInfo (kernel32's K32 export), declared here rather than through <windows.h>.
struct ProcessMemoryCounters
{
    unsigned long cb;
    unsigned long pageFaultCount;
    za::SizeT     peakWorkingSetSize, workingSetSize, quotaPeakPagedPoolUsage, quotaPagedPoolUsage,
        quotaPeakNonPagedPoolUsage, quotaNonPagedPoolUsage, pagefileUsage, peakPagefileUsage, privateUsage;
};
extern "C" __declspec(dllimport) void* __stdcall GetCurrentProcess();
extern "C" __declspec(dllimport) int __stdcall   K32GetProcessMemoryInfo(void*                  process,
                                                                         ProcessMemoryCounters* counters,
                                                                         unsigned long          size);
#endif

// Live GL objects of a kind: the names that are objects, from 1 until 4096 in a row are not. `freeNames` (sorted; may
// be empty): names known to be no object (glGen*'s: freeGlNames), counted as misses without asking glIs*.
using GlIsFn = GLboolean(APIENTRY*)(GLuint);
int countGlObjects(GlIsFn isObject, GLuint& highest, const za::Vector<GLuint>& freeNames = {})
{
    int count                = 0;
    highest                  = 0;
    const GLuint*       f    = freeNames.data();
    const GLuint* const fEnd = f + freeNames.size();
    for (GLuint name = 1, misses = 0; misses < 4096 && name < (1u << 22); name++)
    {
        while (f != fEnd && *f < name)
        {
            ++f;
        }
        if (f != fEnd && *f == name)
        {
            misses++;
            continue;
        }
        if (isObject(name))
        {
            count++;
            highest = name;
            misses  = 0;
        }
        else
        {
            misses++;
        }
    }
    return count;
}

// The memory log's count at each load (vr_memstats_glscan 1): each glIs* call waits for the driver's thread (0.5 us
// each, 12-13 ms for some 25,000), and most names it asks about are no object: the gaps between them and the 4096 after
// the last. glGen* hands out names that are no object (the GL spec: "names not currently in use"), so one glGen* call
// of a few thousand names (deleted again at once) answers for all of those: the count skips them and asks glIs* only
// about the rest. The same count by construction (vr_memstats_glscan 2 checks it); a driver that hands out other names
// (never reused, from a counter) only saves less. Programs have no glGen* (glCreateProgram makes one at a time): asked
// as before.
struct GlFreeNames
{
    za::Vector<GLuint> textures, buffers, framebuffers, queries;
    // How many to ask for next time, per kind: the last count's gaps (its highest name less its objects) and the 4096
    // after the last, with a margin (a shortfall only asks glIs* about the names past them).
    za::U32 want[4]{8192, 8192, 8192, 8192};
};
GlFreeNames glFreeNames;

using GlGenFn    = void(APIENTRY*)(GLsizei, GLuint*);
using GlDeleteFn = void(APIENTRY*)(GLsizei, const GLuint*);

void freeGlNames(za::Vector<GLuint>& out, za::U32 want, GlGenFn gen, GlDeleteFn remove)
{
    out.clear();
    if (!gen || !remove)
    {
        return;
    }
    out.resize(want);
    gen(static_cast<GLsizei>(want), out.data());
    remove(static_cast<GLsizei>(want), out.data());
    za::quickSort(out.begin(), out.end());
}

void APIENTRY genTextures(GLsizei n, GLuint* names)
{
    glGenTextures(n, names);
}
void APIENTRY deleteTextures(GLsizei n, const GLuint* names)
{
    glDeleteTextures(n, names);
}

struct MemSample
{
    int    vramTotal{-1}, vramFree{-1}, evictions{-1}, evictedMb{-1}; // MB; -1: not reported
    int    vramSelf{-1}; // MB, this process's alone (Windows' count, gpustats::latestVram); -1: not known
    double workingSet{0.0}, peakWorkingSet{0.0}, privateBytes{0.0}; // MB
    double hunk{0.0};                                               // MB
    int    textures{0}, normalmaps{0};
    double textureMb{0.0};
    int    glTextures{0}, buffers{-1}, framebuffers{-1}, queries{-1}, programs{-1};
    double scanMs{0.0};  // what counting the GL objects took
    double queryMs{0.0}; // what the GPU memory query took (its glGets wait for the driver's thread)
};

struct StatusSampleState
{
    double    windowStart{-1.0}, sampledAt{-10.0};
    int       windowFrames{0};
    float     fps{0.f};
    MemSample memory;
};
StatusSampleState statusSample;

// The GL functions sampleMemory counts objects with (looked up on its first scan).
struct GlIsFns
{
    GlIsFn isBuffer = nullptr, isFramebuffer = nullptr, isQuery = nullptr, isProgram = nullptr;
};
GlIsFns glIsFns;

#if defined(__linux__) // (Android's too)
// The process's memory and the C allocator's (Windows': the working set, sampleMemory).
void printProcess()
{
    // (/proc/self/smaps_rollup: "<name>: <n> kB" lines, the sums over every mapping; Android 9 and later)
    long rss = 0, pss = 0, dirty = 0, swapped = 0;
    if (FILE* in = Sys_fopen("/proc/self/smaps_rollup", "r"))
    {
        char line[160];
        while (fgets(line, sizeof(line), in))
        {
            (void)(sscanf(line, "Rss: %ld", &rss) == 1 || sscanf(line, "Pss: %ld", &pss) == 1 ||
                   sscanf(line, "Private_Dirty: %ld", &dirty) == 1 || sscanf(line, "SwapPss: %ld", &swapped) == 1);
        }
        fclose(in);
    }
    Con_Printf("  RAM   resident %.1f MB, our share %.1f (private dirty %.1f), swapped out %.1f MB\n",
               static_cast<double>(rss) / 1024.0,
               static_cast<double>(pss) / 1024.0,
               static_cast<double>(dirty) / 1024.0,
               static_cast<double>(swapped) / 1024.0);
    #if defined(__ANDROID__) || (defined(__GLIBC__) && (__GLIBC__ > 2 || __GLIBC_MINOR__ >= 33))
        #if defined(__ANDROID__)
    const struct mallinfo heap  = mallinfo();
    const auto            inUse = heap.uordblks; // (bionic's: every block; its hblkhd is all that is mapped, these too)
        #else
    const struct mallinfo2 heap  = mallinfo2();
    const auto             inUse = heap.uordblks + heap.hblkhd; // (glibc's large blocks, mapped, are counted apart)
        #endif
    Con_Printf("  RAM   allocator: %.1f MB in use, %.1f MB free but held\n",
               static_cast<double>(inUse) / 1048576.0,
               static_cast<double>(heap.fordblks) / 1048576.0);
    #endif
}
#endif

// What systems hold outside the registered sets: a map's data in their own structs, the engine's C code's. (The save
// buffer as allocated: only what a save filled is in memory; the edicts: those in use.)
void printOwned()
{
    const svstatus::HeldBytes server = svstatus::queries().heldBytes();
    const struct
    {
        const char* name;
        za::SizeT   bytes;
    } owned[] = {{"light grid", ambient::gridBytes()},
                 {"nav geometry", server.nav},
                 {"box3d meshes", server.meshes},
                 {"program pack", diskcache::programPackBytes()},
                 {"sounds", S_SoundBytes()},
                 {"save buffer", server.save},
                 {"edicts", server.edicts}};
    za::String line;
    for (const auto& o : owned)
    {
        line += va("%s%s %.1f", line.empty() ? "" : ", ", o.name, static_cast<double>(o.bytes) / 1048576.0);
    }
    Con_Printf("  VR    in no set, MB: %s\n", line.cStr());
}

// vr_memstats's last call (the time and frames since it are printed).
struct MemStatsCalls
{
    double lastTime   = 0.0;
    int    lastFrames = 0;
    int    calls      = 0;
};
MemStatsCalls memStatsCalls;

// queryGpu: the GPU's memory asked of GL (its glGets wait for the driver's thread: 2-4 ms when the GPU is busy; the
// memory log and the status line read NVML's on a worker instead, gpustats::latestVram, where there is one).
// skipFree: the names glGen* hands out not asked about (GlFreeNames: the same count, a tenth of the calls).
MemSample sampleMemory(bool scanGl = true, bool queryGpu = true, bool skipFree = false)
{
    MemSample m;

    // The GPU's memory (NVIDIA: GL_NVX_gpu_memory_info, all processes'; AMD: GL_ATI_meminfo, free only).
    const double queryStart = Sys_DoubleTime();
    if (queryGpu)
    {
        while (glGetError() != GL_NO_ERROR)
        {
        }
        GLint total = 0, available = 0, evictions = 0, evicted = 0;
        glGetIntegerv(0x9048, &total); // GL_GPU_MEMORY_INFO_TOTAL_AVAILABLE_MEMORY_NVX, KB
        if (glGetError() == GL_NO_ERROR && total > 0)
        {
            glGetIntegerv(0x9049, &available); // GL_GPU_MEMORY_INFO_CURRENT_AVAILABLE_VIDMEM_NVX
            glGetIntegerv(0x904A, &evictions); // GL_GPU_MEMORY_INFO_EVICTION_COUNT_NVX
            glGetIntegerv(0x904B, &evicted);   // GL_GPU_MEMORY_INFO_EVICTED_MEMORY_NVX
            m.vramTotal = total / 1024;
            m.vramFree  = available / 1024;
            m.evictions = evictions;
            m.evictedMb = evicted / 1024;
        }
        else
        {
            GLint ati[4] = {};
            glGetIntegerv(0x87FC, ati); // GL_TEXTURE_FREE_MEMORY_ATI
            if (glGetError() == GL_NO_ERROR && ati[0] > 0)
            {
                m.vramFree = ati[0] / 1024;
            }
        }
    }
    m.queryMs = (Sys_DoubleTime() - queryStart) * 1000.0;

#ifdef _WIN32
    ProcessMemoryCounters pmc{};
    pmc.cb = sizeof(pmc);
    if (K32GetProcessMemoryInfo(GetCurrentProcess(), &pmc, sizeof(pmc)))
    {
        m.workingSet     = pmc.workingSetSize / 1048576.0;
        m.peakWorkingSet = pmc.peakWorkingSetSize / 1048576.0;
        m.privateBytes   = pmc.privateUsage / 1048576.0;
    }
#endif
    m.hunk = Hunk_LowMark() / 1048576.0;
    TexMgr_MemStats(&m.textures, &m.normalmaps, &m.textureMb);

    // Every live GL object of the kinds that hold memory, the engine's, the module's and the OpenXR
    // runtime's in this context (its swapchain images): a count that grows from one load of a map to
    // the next is a leak.
    if (!scanGl)
    {
        return m;
    }
    const za::Clock scanClock;
    GlIsFn&         isBuffer      = glIsFns.isBuffer;
    GlIsFn&         isFramebuffer = glIsFns.isFramebuffer;
    GlIsFn&         isQuery       = glIsFns.isQuery;
    GlIsFn&         isProgram     = glIsFns.isProgram;
    if (!isBuffer)
    {
        isBuffer      = reinterpret_cast<GlIsFn>(SDL_GL_GetProcAddress("glIsBuffer"));
        isFramebuffer = reinterpret_cast<GlIsFn>(SDL_GL_GetProcAddress("glIsFramebuffer"));
        isQuery       = reinterpret_cast<GlIsFn>(SDL_GL_GetProcAddress("glIsQuery"));
        isProgram     = reinterpret_cast<GlIsFn>(SDL_GL_GetProcAddress("glIsProgram"));
    }
    GlFreeNames& fn = glFreeNames;
    if (skipFree)
    {
        freeGlNames(fn.textures, fn.want[0], genTextures, deleteTextures);
        freeGlNames(fn.buffers, fn.want[1], GL_GenBuffersFunc, GL_DeleteBuffersFunc);
        freeGlNames(fn.framebuffers, fn.want[2], GL_GenFramebuffersFunc, GL_DeleteFramebuffersFunc);
        freeGlNames(fn.queries, fn.want[3], GL_GenQueriesFunc, GL_DeleteQueriesFunc);
    }
    const za::Vector<GLuint> none;
    GLuint                   highest = 0;
    const auto               count   = [&](GlIsFn is, const za::Vector<GLuint>& skip, za::U32* want)
    {
        if (!is)
        {
            return -1;
        }
        const int n = countGlObjects(is, highest, skipFree ? skip : none);
        if (want)
        {
            *want = za::min<za::U32>(65536u, highest - static_cast<za::U32>(n) + 4096u + 256u);
        }
        return n;
    };
    m.glTextures   = count(glIsTexture, fn.textures, skipFree ? &fn.want[0] : nullptr);
    m.buffers      = count(isBuffer, fn.buffers, skipFree ? &fn.want[1] : nullptr);
    m.framebuffers = count(isFramebuffer, fn.framebuffers, skipFree ? &fn.want[2] : nullptr);
    m.queries      = count(isQuery, fn.queries, skipFree ? &fn.want[3] : nullptr);
    m.programs     = count(isProgram, none, nullptr);
    m.scanMs       = static_cast<double>(scanClock.getElapsedTime().asMicroseconds()) / 1e3;
    return m;
}

// ---- What the frames cost, and what there is to draw (always on: vr_profile.hpp's phases) ------

// The phases' sums (profile::takePhases), for two readers: the log's rows and the console command.
void addSums(profile::PhaseSums& to, const profile::PhaseSums& from)
{
    to.frames += from.frames;
    to.hitches += from.hitches;
    to.slowFrames += from.slowFrames;
    to.periodMs += from.periodMs;
    to.periodMaxMs = q_max(to.periodMaxMs, from.periodMaxMs);
    to.hostMs += from.hostMs;
    to.gpuFrames += from.gpuFrames;
    to.gpuDropped += from.gpuDropped;
    to.gpuFramesAll += from.gpuFramesAll;
    for (int i = 0; i < profile::PhaseCount; i++)
    {
        to.cpuMs[i] += from.cpuMs[i];
        to.gpuMs[i] += from.gpuMs[i];
    }
    to.displayPeriodMs = from.displayPeriodMs;
}

// Things drawn and alive, sampled every few frames and averaged over a row.
struct FrameCounts
{
    int    samples{0};
    double visedicts{0.0}, dlights{0.0}, shadowDlights{0.0}, shadowMapLights{0.0}, particles{0.0}, vrParticles{0.0},
        beams{0.0}, channels{0.0}, texts{0.0};
};

void addCounts(FrameCounts& to, const FrameCounts& from)
{
    to.samples += from.samples;
    to.visedicts += from.visedicts;
    to.dlights += from.dlights;
    to.shadowDlights += from.shadowDlights;
    to.shadowMapLights += from.shadowMapLights;
    to.particles += from.particles;
    to.vrParticles += from.vrParticles;
    to.beams += from.beams;
    to.channels += from.channels;
    to.texts += from.texts;
}

struct Readers
{
    profile::PhaseSums sums;
    FrameCounts        counts;
};
Readers logReader, commandReader, rateReader; // rateReader: the wrist gadget's FPS counter (frameRate)

// The last frame's counts (VR_BeginFrame, before the texts are cleared), every 8th frame.
void sampleCounts()
{
    if (cls.state != ca_connected || cls.signon != SIGNONS || (host_framecount & 7) != 0)
    {
        return;
    }
    FrameCounts c;
    c.samples   = 1;
    c.visedicts = cl_numvisedicts;
    for (const dlight_t& l : cl_dlights)
    {
        c.dlights += l.die >= cl.time && l.radius > 0.f ? 1.0 : 0.0;
    }
    int dl = 0, ml = 0;
    lighting::shadowCounts(dl, ml);
    c.shadowDlights   = dl;
    c.shadowMapLights = ml;
    c.particles       = r_numactiveparticles;
    c.vrParticles     = particles::liveCount();
    for (const beam_t& b : cl_beams)
    {
        c.beams += b.model && b.endtime >= cl.time ? 1.0 : 0.0;
    }
    S_MixJoin(); // (a read of the channels on the main thread: the pool's mix done first, S_MixKick)
    for (int i = 0; i < MAX_DYNAMIC_CHANNELS + NUM_AMBIENTS && i < total_channels; i++)
    {
        c.channels += snd_channels[i].sfx ? 1.0 : 0.0;
    }
    int texts = 0, boards = 0;
    text3d::counts(texts, boards);
    c.texts = texts;
    addCounts(logReader.counts, c);
    addCounts(commandReader.counts, c);
}

void drainPhases()
{
    const profile::PhaseSums p = profile::takePhases();
    addSums(logReader.sums, p);
    addSums(commandReader.sums, p);
    addSums(rateReader.sums, p);
}

// A row's (or the command's) numbers: named columns, the old ones first.
using Columns = za::Vector<gpustats::Column>;

void column(Columns& c, const char* name, const char* fmt, ...)
{
    char    buf[256];
    va_list args;
    va_start(args, fmt);
    q_vsnprintf(buf, sizeof(buf), fmt, args);
    va_end(args);
    c.pushBack(gpustats::Column{name, buf});
}

// The phases' and counts' columns, per frame over what `r` gathered since it was last reset.
void timingColumns(Columns& c, const Readers& r)
{
    const profile::PhaseSums& p         = r.sums;
    const double              frames    = q_max(p.frames, 1);
    const double              gpuFrames = q_max(p.gpuFrames, 1);
    const auto                cpu       = [&](profile::Phase ph) { return p.cpuMs[ph] / frames; };
    const double              gpuAll    = q_max(p.gpuFramesAll, 1); // (the phases but the eyes: timed 1 frame in 8)
    const auto gpu = [&](profile::Phase ph) { return p.gpuMs[ph] / (profile::eyesPhase(ph) ? gpuFrames : gpuAll); };
    using namespace profile;
    const double waits = cpu(XrWait) + cpu(XrAcquire) + cpu(XrRelease) + cpu(XrSubmit) + cpu(Swap);
    column(c, "display_ms", "%.3f", p.displayPeriodMs);
    column(c, "slow_frames", "%d", p.slowFrames);
    column(c, "hitches", "%d", p.hitches);
    column(c, "period_ms", "%.3f", p.periodMs / frames);
    column(c, "period_max_ms", "%.2f", p.periodMaxMs);
    column(c, "host_ms", "%.3f", p.hostMs / frames);
    column(c, "busy_ms", "%.3f", q_max(0.0, p.hostMs / frames - waits));
    column(c, "xr_wait_ms", "%.3f", cpu(XrWait));
    column(c, "xr_waitframe_ms", "%.3f", cpu(XrWaitFrame));
    column(c, "xr_acquire_ms", "%.3f", cpu(XrAcquire));
    column(c, "xr_release_ms", "%.3f", cpu(XrRelease));
    column(c, "xr_submit_ms", "%.3f", cpu(XrSubmit));
    column(c, "swap_ms", "%.3f", cpu(Swap));
    column(c, "commands_ms", "%.3f", cpu(Commands));
    column(c, "server_ms", "%.3f", cpu(Server));
    column(c, "physics_ms", "%.3f", cpu(Physics));
    column(c, "rigid_ms", "%.3f", cpu(Rigid));
    column(c, "client_ms", "%.3f", cpu(ClientRead));
    column(c, "view_ents_ms", "%.3f", cpu(ViewEntities));
    column(c, "screen_ms", "%.3f", cpu(Screen));
    column(c, "eyes_cpu_ms", "%.3f", cpu(EyeL) + cpu(EyeR));
    column(c, "run_particles_ms", "%.3f", cpu(RunParticles));
    column(c, "sound_ms", "%.3f", cpu(Sound));
    column(c, "gpu_frames", "%d", p.gpuFrames);
    column(c, "gpu_dropped", "%d", p.gpuDropped);
    column(c, "gpu_eyes_ms", "%.3f", eyesGpuMs(p.gpuMs) / gpuFrames);
    column(c, "gpu_eye_l_ms", "%.3f", gpu(EyeL));
    column(c, "gpu_eye_r_ms", "%.3f", gpu(EyeR));
    column(c, "gpu_shadows_ms", "%.3f", gpu(ShadowMaps));
    column(c, "gpu_world_ms", "%.3f", gpu(WorldBrush));
    column(c, "gpu_alias_ms", "%.3f", gpu(Alias));
    column(c, "gpu_particles_ms", "%.3f", gpu(Particles));
    column(c, "gpu_vr_particles_ms", "%.3f", gpu(VrParticles));
    column(c, "gpu_decals_ms", "%.3f", gpu(Decals));
    column(c, "gpu_acquire_ms", "%.3f", gpu(XrAcquire));
    column(c, "gpu_release_ms", "%.3f", gpu(XrRelease));
    column(c, "gpu_submit_ms", "%.3f", gpu(XrSubmit));

    const FrameCounts& f = r.counts;
    const double       n = q_max(f.samples, 1);
    column(c, "visedicts", "%.1f", f.visedicts / n);
    column(c, "dlights", "%.1f", f.dlights / n);
    column(c, "shadow_dlights", "%.1f", f.shadowDlights / n);
    column(c, "shadow_maplights", "%.1f", f.shadowMapLights / n);
    column(c, "particles", "%.0f", f.particles / n);
    column(c, "vr_particles", "%.0f", f.vrParticles / n);
    column(c, "beams", "%.1f", f.beams / n);
    column(c, "sound_channels", "%.1f", f.channels / n);
    column(c, "texts", "%.1f", f.texts / n);

    const auto e = svstatus::queries().countEdicts();
    column(c, "edicts", "%d", e.inUse);
    column(c, "edicts_high", "%d", e.highest);
    column(c, "monsters", "%d", e.monsters);
    column(c, "corpses", "%d", e.corpses);
    column(c, "heads", "%d", e.heads);
    column(c, "gibs", "%d", e.gibs);
    column(c, "missiles", "%d", e.missiles);
    column(c, "thrown_weapons", "%d", e.thrown);
    column(c, "cl_entities", "%d", cl.num_entities);
    column(c, "decals", "%d", decals::liveCount());
    column(c, "shells", "%d", shells::liveCount());
    column(c, "explosion debris", "%d", explosiondebris::liveCount());
    column(c, "world_texts", "%d", static_cast<int>(worldtext::clientTexts().size()));
    column(c, "float_texts", "%d", static_cast<int>(worldtext::clientFloatTexts(cl.time).size()));
    int texts = 0, boards = 0;
    text3d::counts(texts, boards);
    column(c, "boards", "%d", boards);
    column(c, "static_sounds", "%d", q_max(0, total_channels - MAX_DYNAMIC_CHANNELS - NUM_AMBIENTS));
    column(c, "targets_by_name", "%s", gfx::targetsMadeByName().cStr());
}

void VR_MemStats_f()
{
    if (cls.state == ca_dedicated)
    {
        return;
    }
    double&      lastTime   = memStatsCalls.lastTime;
    int&         lastFrames = memStatsCalls.lastFrames;
    int&         calls      = memStatsCalls.calls;
    const double seconds    = realtime - lastTime;
    const int    frames     = host_framecount - lastFrames;

    ++calls; // not in the call: its arguments are evaluated in no set order (MSVC: right to left)
    Con_Printf("vr_memstats #%d, map \"%s\", %.1f s since the last: %d frames, %.2f ms a frame\n",
               calls,
               cl.worldmodel ? cl.worldmodel->name : "",
               calls > 1 ? seconds : 0.0,
               calls > 1 ? frames : 0,
               calls > 1 && frames > 0 ? 1000.0 * seconds / frames : 0.0);
    lastTime   = realtime;
    lastFrames = host_framecount;

    const MemSample m = sampleMemory();
    if (m.vramTotal > 0)
    {
        Con_Printf("  VRAM  %d MB used of %d (all processes), %d MB free; %d evictions (%d MB) so far\n",
                   m.vramTotal - m.vramFree,
                   m.vramTotal,
                   m.vramFree,
                   m.evictions,
                   m.evictedMb);
        // Ours alone (Windows' count): the rest is other programs' (vr_vram_report names them).
        double self = -1.0;
        for (const gpustats::ProgramVram& p : gpustats::programVram())
        {
            self = p.self ? p.dedicatedMb : self;
        }
        if (self >= 0.0)
        {
            Con_Printf("  VRAM  this process %.0f MB, other programs %.0f MB (vr_vram_report: by category, and who)\n",
                       self,
                       (m.vramTotal - m.vramFree) - self);
        }
    }
    else if (m.vramFree > 0)
    {
        Con_Printf("  VRAM  %d MB free for textures\n", m.vramFree);
    }
    else
    {
        Con_Printf("  VRAM  not reported by this driver\n");
    }
#ifdef _WIN32
    Con_Printf("  RAM   working set %.1f MB (peak %.1f), private %.1f MB\n", m.workingSet, m.peakWorkingSet, m.privateBytes);
#elif defined(__linux__)
    printProcess();
#endif
    Con_Printf("  hunk  %.1f MB used\n", m.hunk);
    Con_Printf("  textures (managed) %d, %d of them normal maps, %.1f MB\n", m.textures, m.normalmaps, m.textureMb);
    Con_Printf("  GL    %d textures (%d not managed), %d buffers, %d framebuffers, %d queries, %d programs (%.1f ms to count)\n",
               m.glTextures,
               m.glTextures - m.textures,
               m.buffers,
               m.framebuffers,
               m.queries,
               m.programs,
               m.scanMs);
    Con_Printf("  VR    render targets (re)made %d times so far (%s); ", gfx::targetsMade, gfx::targetsMadeByName().cStr());
    {
        int draws = 0, shared = 0;
        text3d::screenStats(draws, shared);
        Con_Printf("ammo screen images drawn %d times so far (%d screens shown through another's image); ", draws, shared);
    }
    decals::count_f();
    const mem::Totals held = mem::totals();
    Con_Printf("  VR    scratch buffers %.1f KiB (%d sets), caches %.1f KiB (%d sets); the largest:\n",
               static_cast<double>(held.scratchBytes) / 1024.0,
               held.scratchSets,
               static_cast<double>(held.cacheBytes) / 1024.0,
               held.cacheSets);
    mem::printLargest(12);
    printOwned();
    Con_Printf("  VR    resets: %d with the server's world, %d with the client's state (vr_resets lists them in order)\n",
               mem::resetCount(mem::ResetEvent::ServerWorld),
               mem::resetCount(mem::ResetEvent::ClientState));

    // Per frame since the last vr_memstats: the phases' times and the counts, as the log's columns.
    drainPhases();
    Columns c;
    timingColumns(c, commandReader);
    commandReader = Readers{};
    za::String line;
    for (const auto& [name, value] : c)
    {
        if (name == "targets_by_name")
        {
            continue;
        }
        const za::String word = name + " " + value;
        if (line.size() + word.size() + 2 > 100)
        {
            Con_Printf("  %s\n", line.cStr());
            line.clear();
        }
        line += (line.empty() ? "" : ", ") + word;
    }
    if (!line.empty())
    {
        Con_Printf("  %s\n", line.cStr());
    }
}

// vr_crash_test <kind>: ends the game on purpose, to test the crash report (vr_crash.cpp: quakevr/crash/<date>_<time>.txt
// with the stack and a .dmp beside it; a test run: qvr_crash.txt too, printed by run.sh as ENGINE CRASH). Kinds:
//   av          an access violation on the main thread (the default)
//   thread      an access violation on a thread pool worker (vr_jobs)
//   stack       a stack overflow on the main thread (the vectored handler)
//   error       a Sys_Error ("Quake VR: UNLEASHED - Error"; its dialog names the report)
//   threaderror a Sys_Error on a worker (reported and ended there)
//   assert      a failed assert's report (Zancle's handler, in any build: a Quake error)
//   zassert     a failed ZA_ASSERT in Zancle's library (Debug with QVR_ZANCLE_DEBUG only)
//   abort       abort() (std::terminate and the CRT's fatal checks end the same way)
//   purecall    a pure virtual call (the CRT's handler)
//   hosterror   a Host_Error (not fatal: back to the console, its caller's stack printed)
extern "C" void VR_ReportAssert(const char* code, const char* file, int line); // vr_zancle.cpp
#ifdef _MSC_VER
extern "C" int __cdecl _purecall(void); // the CRT's: its handler (vr_crash.cpp's) is called
#endif

namespace
{

volatile int crashTestNothing = 0; // (volatile: the compiler can't see what the crash tests read or write)

void crashTestAccessViolation()
{
    int* volatile nowhere = nullptr;
    // NOLINTNEXTLINE(clang-analyzer-core.NullDereference): the crash test's deliberate access violation
    *nowhere = 1;
}

// Each call keeps 4 KB of its own: 1 MB of main thread stack is gone after ~250 calls.
[[gnu::noinline]] int crashTestRecurse(int depth)
{
    volatile char block[4096];
    block[0] = static_cast<char>(depth);
    if (depth < 0 || crashTestNothing < 0)
    {
        return block[0];
    }
    return crashTestRecurse(depth + 1) + block[0];
}

} // namespace

void VR_CrashTest_f()
{
    const char* const kind = Cmd_Argc() > 1 ? Cmd_Argv(1) : "av";
    if (q_strcasecmp(kind, "av") == 0 || q_strcasecmp(kind, "access") == 0)
    {
        crashTestAccessViolation();
        return;
    }
    if (q_strcasecmp(kind, "thread") == 0 || q_strcasecmp(kind, "threaderror") == 0)
    {
        const bool error        = q_strcasecmp(kind, "threaderror") == 0;
        crashTestNothing        = 0;
        jobs::Future<void> task = jobs::async([error]
        {
            crashTestNothing = 1;
            if (VR_OnMainThread())
            {
                return; // (no worker: vr_jobs_threads 0)
            }
            if (error)
            {
                Sys_Error("vr_crash_test threaderror: a fatal error on a worker thread");
            }
            crashTestAccessViolation();
        });
        // A worker's to take (a wait now would run it here): up to 2 s for one to.
        for (int i = 0; i < 200 && crashTestNothing == 0; i++)
        {
            Sys_Sleep(10);
        }
        task.wait();
        Con_Printf("vr_crash_test %s: it ran on the main thread (no thread pool worker: vr_jobs_threads)\n", kind);
        return;
    }
    if (q_strcasecmp(kind, "stack") == 0)
    {
        crashTestNothing = crashTestRecurse(0);
        return;
    }
    if (q_strcasecmp(kind, "error") == 0)
    {
        Sys_Error("vr_crash_test error: a fatal error on purpose");
    }
    if (q_strcasecmp(kind, "assert") == 0)
    {
        VR_ReportAssert("holds && \"vr_crash_test assert\"", __FILE__, __LINE__);
    }
    if (q_strcasecmp(kind, "zassert") == 0)
    {
#ifdef QVR_ZANCLE_DEBUG
        za::Thread none;
        none.join(); // Zancle's Thread.cpp: ZA_ASSERT(joinable())
#else
        Con_Printf(
            "vr_crash_test zassert: Zancle's library is built without its asserts (Debug with QVR_ZANCLE_DEBUG has them)\n");
#endif
        return;
    }
    if (q_strcasecmp(kind, "abort") == 0)
    {
        za::abort();
    }
    if (q_strcasecmp(kind, "purecall") == 0)
    {
#ifdef _MSC_VER
        _purecall();
#endif
        return;
    }
    if (q_strcasecmp(kind, "hosterror") == 0)
    {
        Host_Error("vr_crash_test hosterror: an error that ends the game session, not the program");
    }
    Con_Printf(
        "vr_crash_test [av | thread | stack | error | threaderror | assert | zassert | abort | purecall | hosterror]\n");
}

// vr_memstats_log: the same, as a row of quakevr/profile/memstats_<date>.csv every so many seconds
// and once after each map load, with the frame rate since the last row: a session's slowdown next to
// what the game (and, in the VRAM columns, every other program) holds, whose time grew (ours, on the
// CPU or the GPU, or the runtime's waits), and what there was to draw.
struct MemLog
{
    za::String  path;
    double      lastTime{0.0};
    int         lastFrames{0};
    const void* lastWorld{nullptr};
    double      worldSince{0.0};
    bool        vramAsked{false}; // the next row's VRAM read asked for (gpustats::requestVram, half a second ahead)
    jobs::Future<void> write;     // the last row's write (a worker's: the file's opening and closing, ~1 ms)
};

MemLog memLog;

// The GL objects counted as each map loads (VR_NewMap): every name tested with glIs* up to 4096 past the last one
// found, some 25,000 calls that wait for the driver's thread, 12-13 ms: a dropped frame when a row did it in play. A
// count that grows from one load to the next is a leak; the rows repeat the last load's. vr_memstats_glscan 1
// (GlFreeNames): the names glGen* hands out not asked about, the same count in a few ms; 2: both, compared.
MemSample glCounted;

void countGlForLog()
{
    if (vr_memstats_log.value <= 0.f)
    {
        return;
    }
    QVR_PROFILE("memory log");
    const int mode = static_cast<int>(vr_memstats_glscan.value);
    glCounted      = sampleMemory(true, true, mode > 0);
    if (mode < 2)
    {
        return;
    }
    const MemSample  whole = sampleMemory(true);
    const MemSample& c     = glCounted;
    const bool same = c.glTextures == whole.glTextures && c.buffers == whole.buffers &&
                      c.framebuffers == whole.framebuffers && c.queries == whole.queries && c.programs == whole.programs;
    Con_Printf(
        "vr_memstats_glscan 2: %s; %.2f ms skipping glGen*'s names, %.2f ms every name (textures %d %d, buffers "
        "%d %d, framebuffers %d %d, queries %d %d, programs %d %d)\n",
        same ? "the same counts" : "THE COUNTS DIFFER",
        c.scanMs,
        whole.scanMs,
        c.glTextures,
        whole.glTextures,
        c.buffers,
        whole.buffers,
        c.framebuffers,
        whole.framebuffers,
        c.queries,
        whole.queries,
        c.programs,
        whole.programs);
}

void writeMemLogRow(const char* reason)
{
    const double seconds = realtime - memLog.lastTime;
    const int    frames  = host_framecount - memLog.lastFrames;
    memLog.lastTime      = realtime;
    memLog.lastFrames    = host_framecount;

    QVR_PROFILE("memory log");
    const double rowStart = Sys_DoubleTime();
    // The GPU's memory: NVML's, read on a worker half a second ago (no GL: no wait for the driver's thread); its
    // evictions (GL_NVX's only) as of the map's load (countGlForLog). No NVML (AMD, Intel): GL's as before. Not read
    // yet (NVML still opening): the load's.
    const gpustats::Vram vram    = gpustats::latestVram();
    const bool           askGl   = vram.reads > 0 && !vram.readable;
    MemSample            m       = sampleMemory(false, askGl);
    const double         sampled = Sys_DoubleTime();
    if (!askGl)
    {
        m.vramTotal = vram.totalMb > 0 ? vram.totalMb : glCounted.vramTotal;
        m.vramFree  = vram.totalMb > 0 ? vram.freeMb : glCounted.vramFree;
        m.evictions = glCounted.evictions;
        m.evictedMb = glCounted.evictedMb;
    }
    memLog.vramAsked = false;
    m.glTextures     = glCounted.glTextures;
    m.buffers        = glCounted.buffers;
    m.framebuffers   = glCounted.framebuffers;
    m.queries        = glCounted.queries;
    m.programs       = glCounted.programs;
    m.scanMs         = glCounted.scanMs;

    const time_t now = time(nullptr);
    char         clock[32];
    strftime(clock, sizeof(clock), "%H:%M:%S", localtime(&now));
    Columns c;
    column(c, "clock", "%s", clock);
    column(c, "seconds", "%.1f", realtime);
    column(c, "reason", "%s", reason);
    column(c, "map", "%s", cl.worldmodel ? cl.worldmodel->name : "");
    column(c, "frames", "%d", frames);
    column(c, "ms_per_frame", "%.3f", frames > 0 ? 1000.0 * seconds / frames : 0.0);
    column(c, "vram_used_mb", "%d", m.vramTotal > 0 ? m.vramTotal - m.vramFree : -1);
    column(c, "vram_total_mb", "%d", m.vramTotal);
    column(c, "vram_free_mb", "%d", m.vramFree);
    column(c, "vram_quake_mb", "%d", vram.selfMb); // ours alone (Windows' count; the columns above: every program's)
    column(c, "evictions", "%d", m.evictions);
    column(c, "evicted_mb", "%d", m.evictedMb);
    column(c, "working_set_mb", "%.1f", m.workingSet);
    column(c, "peak_working_set_mb", "%.1f", m.peakWorkingSet);
    column(c, "private_mb", "%.1f", m.privateBytes);
    column(c, "hunk_mb", "%.1f", m.hunk);
    column(c, "textures", "%d", m.textures);
    column(c, "normal_maps", "%d", m.normalmaps);
    column(c, "texture_mb", "%.1f", m.textureMb);
    column(c, "gl_textures", "%d", m.glTextures);
    column(c, "gl_buffers", "%d", m.buffers);
    column(c, "gl_framebuffers", "%d", m.framebuffers);
    column(c, "gl_queries", "%d", m.queries);
    column(c, "gl_programs", "%d", m.programs);
    column(c, "targets_made", "%d", gfx::targetsMade);
    column(c, "gl_scan_ms", "%.2f", m.scanMs); // the count's time, at the map's load
    drainPhases();
    timingColumns(c, logReader);
    logReader = Readers{};
    gpustats::columns(c); // the GPU as the whole system uses it: clocks, slowdowns, programs
    column(c, "vram_programs", "%s", vram.programs.cStr()); // the other programs holding the most of its memory (MB)
    {
        int draws = 0, shared = 0;
        text3d::screenStats(draws, shared);
        column(c, "screen_draws", "%d", draws); // the ammo screens' images drawn so far
    }
    const double made = Sys_DoubleTime();

    // The file's part on a worker (its opening, appending and closing: ~1 ms, more when a scanner looks at it).
    const bool header = memLog.path.empty();
    if (header)
    {
        memLog.path = files::profileFile("memstats_", now);
        Con_DPrintf("vr_memstats_log: %s\n", memLog.path.cStr());
    }
    if (memLog.write.valid())
    {
        memLog.write.get(); // (the last row's, long done: rows are seconds apart)
    }
    memLog.write     = jobs::async([path = memLog.path, header, c = ZA_MOVE(c)]()
    {
        FILE* f = fopen(path.cStr(), header ? "w" : "a");
        if (!f)
        {
            return;
        }
        if (header)
        {
            for (za::SizeT i = 0; i < c.size(); i++)
            {
                fprintf(f, "%s%s", i ? "," : "", c[i].name.cStr());
            }
            fprintf(f, "\n");
        }
        for (za::SizeT i = 0; i < c.size(); i++)
        {
            fprintf(f, "%s%s", i ? "," : "", c[i].value.cStr());
        }
        fprintf(f, "\n");
        fclose(f);
    });
    const double end = Sys_DoubleTime();
    Con_DPrintf(
        "vr_memstats_log: a row in %.2f ms on the main thread (GPU memory %s %.2f, the rest of the sample %.2f, "
        "columns %.2f, handing the file over %.2f)\n",
        (end - rowStart) * 1000.0,
        askGl ? "asked of GL" : "NVML's, read ahead",
        m.queryMs,
        (sampled - rowStart) * 1000.0 - m.queryMs,
        (made - sampled) * 1000.0,
        (end - made) * 1000.0);
}

// VR_ClientShutdown, before the pool's: the last row written.
void finishMemLog()
{
    if (memLog.write.valid())
    {
        memLog.write.get();
    }
    gpustats::finishVram();
}

void memLogFrame()
{
    // The GPU's figures (clocks, slowdowns, each program's use of its engines: gpustats' sampling thread) only while
    // profiling (vr_profile, the profiler's panel or its CSV capture) or asked for (vr_memstats_log_gpu): no thread
    // otherwise.
    const bool profiling = vr_profile.value != 0.f || vr_profile_overlay.value != 0.f || vr_profile_csv.value != 0.f;
    if (vr_memstats_log.value > 0.f && (profiling || vr_memstats_log_gpu.value > 0.f))
    {
        gpustats::start();
    }
    else
    {
        gpustats::stop();
    }
    if (vr_memstats_log.value <= 0.f)
    {
        return;
    }
    const auto* world = cl.worldmodel;
    if (cls.state != ca_connected || cls.signon != SIGNONS || !world)
    {
        // Loading: the map that follows is a new one, even the same map again (a save loaded, a
        // restart: the same model, which Ironwail keeps).
        memLog.lastWorld = nullptr;
        return;
    }
    // A new map: a row 5 seconds in (its textures made, the first frames' hitches past).
    if (world != memLog.lastWorld)
    {
        memLog.lastWorld  = world;
        memLog.worldSince = realtime;
        return;
    }
    // The next row's VRAM read, half a second before it (on a worker: gpustats::requestVram).
    const double due = memLog.worldSince > 0.0 ? memLog.worldSince + 5.0
                                               : memLog.lastTime + static_cast<double>(q_max(vr_memstats_log.value, 5.f));
    if (!memLog.vramAsked && due - realtime <= 0.5)
    {
        memLog.vramAsked = true;
        gpustats::requestVram();
    }
    if (memLog.worldSince > 0.0 && realtime - memLog.worldSince >= 5.0)
    {
        memLog.worldSince = 0.0;
        writeMemLogRow("map");
        return;
    }
    if (realtime - memLog.lastTime >= q_max(vr_memstats_log.value, 5.f))
    {
        writeMemLogRow("timer");
    }
}

} // namespace

namespace qvr
{

namespace
{
int worldGen = 0;
}

int worldGeneration()
{
    return worldGen;
}

const TrackingState fallbackTracking = standingPose(); // (tracking: without a headset; built before main)
const FrameState    noFrame;                           // (frameState: likewise)

// The wrist gadget's FPS counter's window (frameRate).
struct RateWindow
{
    double    start = -1.0;
    FrameRate last;
    bool      valid = false;
};
RateWindow rateWindow;

const TrackingState& tracking()
{
    const TrackingState& fallback = fallbackTracking;
    return vrActive() ? state->tracking : fallback; // (mixed seats: the desk seat's is the standing pose, as a flat game's)
}

bool headsetUp()
{
    return state && state->backend;
}

bool vrActive()
{
    // (mixed seats: the desk seat plays flat while the headset runs for seat 0; SPLITSCREEN.md, "Mixed VR + flat seats")
    return headsetUp() && !seat::currentIsDesk();
}

Backend* backend()
{
    return state ? state->backend.get() : nullptr;
}

void haptics::pulse(int hand, float seconds, float amplitude, float hz)
{
    // (mixed seats: the desk seat's buzzes go to its pads, never to the headset player's controllers)
    Backend* const be = vrActive() ? backend() : nullptr;
    if (be && !vr_disablehaptics.value && hand >= 0 && hand < HAND_COUNT)
    {
        be->haptic(hand, seconds, hz, amplitude);
    }
    else if (!be && !vr_disablehaptics.value && hand >= 0 && hand < HAND_COUNT)
    {
        // No headset: a gamepad's motors (in_sdl.c), the off hand's the low one, scaled by Vibration Strength as the
        // controllers are (optfix: one row for both modes)
        IN_HapticPulse(hand == HAND_OFF ? 0 : 1, seconds, amplitude * za::max(vr_haptics_strength.value, 0.f));
    }
}

void haptics::meet()
{
    for (int hand = 0; hand < HAND_COUNT; hand++)
    {
        pulse(hand, 0.04f, 0.35f, 120.f);
    }
}

// The runtime's own menu (SteamVR's dashboard, Virtual Desktop's or Meta's menu: the session VISIBLE, not FOCUSED)
// pausing a single player game as the game's menu does (vr_xr_unfocused_pause): no physics, no player moves (host.c,
// host.c: VR_HostAllowsInput), the game's time still; the sounds faded (vr_xr_unfocused_volume), the music paused.
// Multiplayer runs on (the server isn't one player's to pause): only the frame held (vr_xr_unfocused).
struct RuntimeMenuState
{
    bool   open{false};   // the runtime's menu has the focus (or vr_debug_runtime_menu), or the headset is off
    bool   absent{false}; // that by the headset off (vr_xr_user_presence), not the menu
    bool   paused{false}; // the game paused for it
    bool   music{false};  // the music paused by it, resumed with the game
    double since{0.0};    // realtime it paused
    double gameTime{0.0}; // hosted.mapTime then
    int    frames{0};     // host frames while paused
    float  quietest{1.f}; // the sounds' lowest volume then (audio::duckGain)
};
RuntimeMenuState runtimeMenu;

bool runtimeMenuPaused()
{
    return runtimeMenu.paused;
}

// Once a host frame, after the runtime's events (VR_BeginFrame): before the server's frame reads it.
void runtimeMenuFrame()
{
    RuntimeMenuState& m    = runtimeMenu;
    const Backend*    b    = backend();
    const bool        menu = (b && b->runtimeMenuOpen()) || vr_debug_runtime_menu.value != 0.f;
    // The headset taken off (XR_EXT_user_presence, vr_xr_user_presence; from PR #75, by Kasper Olesen): as the menu.
    const bool absent = !menu && b && !b->userPresent();
    const bool open   = menu || absent;
    const auto hosted = svstatus::local();
    const bool single = hosted.singlePlayer() && !cls.demoplayback;
    const bool pause  = open && single && vr_xr_unfocused_pause.value != 0.f;
    if (open != m.open || (open && absent != m.absent))
    {
        const bool byHeadset = open ? absent : m.absent;
        Con_Printf("VR: %s%s\n",
                   byHeadset ? (open ? "the headset was taken off" : "the headset is back on")
                             : (open ? "the runtime's menu has the focus" : "the runtime's menu gave the focus back"),
                   !open || pause ? ""
                   : !single      ? " (not a single player game: it runs on)"
                                  : " (vr_xr_unfocused_pause 0: the game runs on)");
    }
    m.absent = open && absent;
    if (pause && !m.paused)
    {
        m.since    = realtime;
        m.gameTime = hosted.mapTime;
        m.frames   = 0;
        m.quietest = 1.f;
        Con_Printf("VR: the game paused at %.3f s (vr_xr_unfocused_pause; volume %g)\n",
                   hosted.mapTime,
                   static_cast<double>(CLAMP(0.f, vr_xr_unfocused_volume.value, 1.f)));
        m.music = !cl.paused;
        if (m.music)
        {
            BGM_Pause();
        }
    }
    else if (!pause && m.paused)
    {
        Con_Printf("VR: the game resumed after %.2f s, %d frames: game time %.3f -> %.3f; the sounds down to %.2f\n",
                   realtime - m.since,
                   m.frames,
                   m.gameTime,
                   hosted.mapTime,
                   static_cast<double>(m.quietest));
        if (m.music && !cl.paused)
        {
            BGM_Resume();
        }
        m.music = false;
    }
    if (pause)
    {
        m.frames++;
        m.quietest = za::min(m.quietest, audio::duckGain());
    }
    m.open   = open;
    m.paused = pause;
    audio::setDuck(pause ? vr_xr_unfocused_volume.value : 1.f);
}

bool backendRestartPending()
{
    return state && state->restartRequested;
}

bool startForLoading()
{
    if (!state || state->backend || state->earlyTried || host_framecount != 0 || cls.state == ca_dedicated)
    {
        return false;
    }
    state->earlyTried = true;
    const char* name  = earlyBackend();
    if (!name)
    {
        return false;
    }
    state->earlyStart = true;
    q_strlcpy(state->earlyName, name, sizeof(state->earlyName));
    Con_SafePrintf(
        "VR: %s started early for the loading panel (shaders compiled, or a map load's collision; kept if "
        "the configs ask for it)\n",
        name);
    startBackend(name);
    return state->backend != nullptr;
}

bool loadingFrameBegin()
{
    if (!state || !state->backend)
    {
        return false;
    }
    if (state->backend->frameActive())
    {
        return true;
    }
    // (an ended session: no frame; the next VR_BeginFrame's beginFrame meets it again and deals with it)
    return state->backend->beginFrame(state->tracking, state->frame) && state->backend->frameActive();
}

const FrameState& frameState()
{
    return state && state->backend ? state->frame : noFrame;
}

bool frameRate(FrameRate& out)
{
    double&    windowStart = rateWindow.start;
    FrameRate& last        = rateWindow.last;
    bool&      valid       = rateWindow.valid;
    if (windowStart < 0.0 || realtime < windowStart)
    {
        drainPhases(); // (what came before is not this window's)
        rateReader  = Readers{};
        windowStart = realtime;
    }
    else if (realtime - windowStart >= 0.5)
    {
        drainPhases();
        const profile::PhaseSums& p = rateReader.sums;
        if (p.frames > 0)
        {
            using namespace profile;
            const double frames = p.frames;
            const double waits  = p.cpuMs[XrWait] + p.cpuMs[XrAcquire] + p.cpuMs[XrRelease] + p.cpuMs[XrSubmit] +
                                  p.cpuMs[Swap];
            last.fps            = p.periodMs > 0.0 ? static_cast<float>(1000.0 * frames / p.periodMs) : 0.f;
            last.cpuMs          = static_cast<float>(q_max(0.0, (p.hostMs - waits) / frames));
            last.gpuMs          = p.gpuFrames > 0 ? static_cast<float>(eyesGpuMs(p.gpuMs) / p.gpuFrames) : -1.f;
            valid               = true;
        }
        rateReader  = Readers{};
        windowStart = realtime;
    }
    out = last;
    return valid;
}

// A headset's panel (pixels per eye), by a part of the name the runtime gives it (OpenXR's systemName, its letters and
// digits in lower case: "Meta Quest 3" -> "metaquest3"); the more particular names first. SteamVR names none of them
// ("SteamVR/OpenXR : oculus"): vr_xr_panel.
struct KnownPanel
{
    const char* name;
    int         width, height;
};
constexpr KnownPanel knownPanels[] = {
    // clang-format off
    {"quest3s", 1832, 1920}, {"quest3", 2064, 2208}, {"questpro", 1800, 1920}, {"quest2", 1832, 1920},
    {"quest", 1440, 1600}, {"rifts", 1280, 1440}, {"rift", 1080, 1200}, {"index", 1440, 1600},
    {"vivepro2", 2448, 2448}, {"vivepro", 1440, 1600}, {"vive", 1080, 1200}, {"reverbg2", 2160, 2160},
    {"pico4", 2160, 2160}, {"beyond", 2560, 2560}, {"crystal", 2880, 2880},
    // clang-format on
};

// The panel's pixels per eye: vr_xr_panel ("WxH"), else looked up by the headset's name; false if unknown.
[[nodiscard]] bool panelSize(const Backend& b, int& width, int& height)
{
    width = height = 0;
    if (vr_xr_panel.string[0])
    {
        return sscanf(vr_xr_panel.string, "%dx%d", &width, &height) == 2 && width > 0 && height > 0;
    }
    char key[64];
    int  n = 0;
    for (const char* c = b.systemName(); *c && n < static_cast<int>(sizeof(key)) - 1; c++)
    {
        const char lower = *c >= 'A' && *c <= 'Z' ? static_cast<char>(*c - 'A' + 'a') : *c;
        if ((lower >= 'a' && lower <= 'z') || (lower >= '0' && lower <= '9'))
        {
            key[n++] = lower;
        }
    }
    key[n] = '\0';
    for (const KnownPanel& p : knownPanels)
    {
        if (ZA_STRSTR(key, p.name))
        {
            width  = p.width;
            height = p.height;
            return true;
        }
    }
    return false;
}

// The status box's eye lines: the size the eyes are rendered at (and its pixels), as the runtime's recommended size
// times Eye Image Size (vr_xr_eye_scale: the images') times Render Scale (vr_render_scale: the eyes' in them); the
// panel's size, if known, with the runtime's size (its own supersampling: SteamVR's Render Resolution, Virtual
// Desktop's quality) and the eyes' as a share of its pixels; and a warning (its lines begin with '!', drawn white on
// red: see VR_MenuDrawStatus) over vr_xr_res_warn times the panel's pixels (vr_xr_res_warn_mpx million, the panel
// unknown), with what lowers them.
void eyeSizeLines(const Backend& b, za::Vector<za::String>& out)
{
    char           line[160];
    const EyeSizes s = b.eyeSizes();
    const int      w = scaledEyeSize(s.width, s.maxWidth), h = scaledEyeSize(s.height, s.maxHeight);
    const double   eyePixels = static_cast<double>(w) * h;
    q_snprintf(line, sizeof(line), "Eyes %dx%d (%.1f Mpx)", w, h, eyePixels * 1e-6);
    out.pushBack(za::String{line});
    const double imageScale  = s.recommendedWidth > 0 ? static_cast<double>(s.width) / s.recommendedWidth : 1.0;
    const double renderScale = s.width > 0 ? static_cast<double>(w) / s.width : 1.0;
    q_snprintf(line, sizeof(line), "= runtime's %dx%d x%.2f x%.2f", s.recommendedWidth, s.recommendedHeight, imageScale, renderScale);
    out.pushBack(za::String{line});

    int          pw = 0, ph = 0;
    const bool   panel       = panelSize(b, pw, ph);
    const double panelPixels = static_cast<double>(pw) * ph;
    double       over        = 0.0; // the eyes' pixels over the warning's threshold (a ratio; 0 under it)
    if (panel)
    {
        const double runtimeShare = static_cast<double>(s.recommendedWidth) * s.recommendedHeight / panelPixels;
        q_snprintf(line,
                   sizeof(line),
                   "Panel %dx%d: runtime %.0f%%, eyes %.0f%%",
                   pw,
                   ph,
                   runtimeShare * 100.0,
                   eyePixels / panelPixels * 100.0);
        out.pushBack(za::String{line});
        if (vr_xr_res_warn.value > 0.f && eyePixels > panelPixels * vr_xr_res_warn.value)
        {
            over = eyePixels / panelPixels;
        }
    }
    else if (vr_xr_res_warn_mpx.value > 0.f && eyePixels > vr_xr_res_warn_mpx.value * 1e6)
    {
        over = eyePixels * 1e-6;
    }
    if (over <= 0.0)
    {
        return;
    }
    if (panel)
    {
        q_snprintf(line, sizeof(line), "! Eyes %.1fx the panel's pixels: lower", over);
    }
    else
    {
        q_snprintf(line, sizeof(line), "! Eyes %.1f Mpx, over %g: lower", over, static_cast<double>(vr_xr_res_warn_mpx.value));
    }
    out.pushBack(za::String{line});
    // What made them large: Render Scale over 1, Eye Image Size, the runtime's own setting (by its name).
    const char* rt      = b.runtimeName();
    const char* setting = ZA_STRSTR(rt, "SteamVR")                                     ? "SteamVR's Render Resolution"
                          : (ZA_STRSTR(rt, "VirtualDesktop") || ZA_STRSTR(rt, "VDXR")) ? "VD's quality (Streaming tab)"
                          : ZA_STRSTR(rt, "Oculus") || ZA_STRSTR(rt, "Meta")           ? "Meta's Render Resolution"
                                                                                       : "the runtime's resolution";
    if (renderScale > 1.001)
    {
        out.pushBack(za::String{"! Render Scale, Eye Image Size"});
    }
    else
    {
        out.pushBack(za::String{"! Eye Image Size (Advanced: Headset)"});
    }
    q_snprintf(line, sizeof(line), "! or %s", setting);
    out.pushBack(za::String{line});
}

// The menu's status box (vr_menu_status, vr_menuui.cpp): the mode, the runtime, the resolution rendered, the target
// rate, and the frames' cost and the memory held. The memory is sampled once a second (its GL queries are not free).
void statusLines(za::Vector<za::String>& out)
{
    out.clear();
    char       line[160];
    Backend*   b    = backend();
    const bool vr   = vrActive() && b;
    const bool mock = vr && !ZA_STRCMP(b->name(), "mock");

    // The mode, and the runtime (named for the two this port is tested on; any other by its own name).
    const char* rt          = vr ? b->runtimeName() : "";
    const char* runtimeKind = !vr    ? ""
                              : mock ? "no runtime"
                                     : (ZA_STRSTR(rt, "SteamVR")                                     ? "SteamVR"
                                        : (ZA_STRSTR(rt, "VirtualDesktop") || ZA_STRSTR(rt, "VDXR")) ? "VDXR"
                                                                                                     : "other runtime");
    q_snprintf(line,
               sizeof(line),
               "%s%s%s",
               !vr    ? "Flat screen"
               : mock ? "Mock VR"
                      : "VR",
               vr ? " - " : "",
               runtimeKind);
    out.pushBack(za::String{line});
    // GL safe mode (vr_glsafe.cpp): a warning line (white on red), the graphics' optional features off this run; the
    // reason in the console and gl_startup.log, Debug > Profiling and Memory's Retry Full Renderer (vr_glsafe_retry) to leave it.
    if (VR_GLSafeMode())
    {
        out.pushBack(za::String{"! GL safe mode: reduced graphics"});
        out.pushBack(za::String{"! Debug > Profiling and Memory: why, and retry"});
    }
    if (vr && !mock)
    {
        q_snprintf(line, sizeof(line), "%s", rt);
        out.pushBack(za::String{line});
    }

    // (menulayout3, his item 26: the box in groups, an empty line between them a gap, and short lines: the mode, the
    // resolution and target, the frames, the memory.)
    out.pushBack(za::String{});

    // The resolution: in VR the runtime's eye image (its own resolution and supersampling settings, SteamVR's or VDXR's
    // quality, in its recommended size) and what the eyes are rendered at in it (vr_render_scale, within its largest).
    const double periodMs = vr ? profile::displayPeriodMs() : 0.0;
    double       targetHz = 0.0;
    if (vr)
    {
        eyeSizeLines(*b, out);
        targetHz = periodMs > 0.0 ? 1000.0 / periodMs : 0.0;
        if (targetHz > 0.0)
        {
            q_snprintf(line, sizeof(line), "Target %.0f Hz (the headset's)", targetHz);
        }
        else
        {
            q_snprintf(line, sizeof(line), "Target: unpaced (no headset)");
        }
        out.pushBack(za::String{line});
    }
    else
    {
        const float scale = upscale::flatViewScale();
        q_snprintf(line, sizeof(line), "3D view %dx%d", static_cast<int>(vid.width * scale), static_cast<int>(vid.height * scale));
        out.pushBack(za::String{line});
        q_snprintf(line, sizeof(line), "Window %dx%d, scale %.2f", vid.width, vid.height, scale);
        out.pushBack(za::String{line});
        const double refresh = vid_refreshrate.value;
        const double maxfps  = host_maxfps.value;
        if (vid_vsync.value && refresh > 0.0)
        {
            targetHz = maxfps > 0.0 ? q_min(refresh, maxfps) : refresh;
            q_snprintf(line, sizeof(line), "Target %.0f fps (vsync)", targetHz);
        }
        else if (maxfps > 0.0)
        {
            targetHz = maxfps;
            q_snprintf(line, sizeof(line), "Target %.0f fps (host_maxfps)", maxfps);
        }
        else
        {
            q_snprintf(line, sizeof(line), "Target: unlimited (host_maxfps 0)");
        }
        out.pushBack(za::String{line});
        if (refresh > 0.0)
        {
            q_snprintf(line, sizeof(line), "Display %.0f Hz", refresh);
            out.pushBack(za::String{line});
        }
    }
    out.pushBack(za::String{});

    // The frames: counted here over half a second (in any mode); the CPU's and the GPU's work from the phases timed
    // (frameRate), each also as a share of the target's frame budget.
    auto& windowStart  = statusSample.windowStart;
    auto& windowFrames = statusSample.windowFrames;
    auto& fps          = statusSample.fps;
    if (windowStart < 0.0 || realtime < windowStart || realtime - windowStart > 2.0)
    {
        windowStart  = realtime;
        windowFrames = 0;
    }
    windowFrames++;
    if (realtime - windowStart >= 0.5)
    {
        fps          = static_cast<float>(windowFrames / (realtime - windowStart));
        windowStart  = realtime;
        windowFrames = 0;
    }
    FrameRate    rate;
    const bool   timed  = frameRate(rate);
    const double budget = targetHz > 0.0 ? 1000.0 / targetHz : 0.0;
    const auto   usage  = [&](char* buf, za::SizeT size, const char* what, float ms)
    {
        if (ms < 0.f)
        {
            q_snprintf(buf, size, "%s -", what);
        }
        else if (budget > 0.0)
        {
            q_snprintf(buf, size, "%s %.1f ms %.0f%%", what, static_cast<double>(ms), 100.0 * ms / budget);
        }
        else
        {
            q_snprintf(buf, size, "%s %.1f ms", what, static_cast<double>(ms));
        }
    };
    char cpu[48], gpu[48];
    usage(cpu, sizeof(cpu), "CPU", timed ? rate.cpuMs : -1.f);
    usage(gpu, sizeof(gpu), "GPU", timed && rate.gpuMs > 0.f ? rate.gpuMs : -1.f); // (only the eyes are timed: VR)
    q_snprintf(line, sizeof(line), "%.0f fps", static_cast<double>(fps));
    out.pushBack(za::String{line});
    out.pushBack(za::String{cpu});
    out.pushBack(za::String{gpu});
    if (dynres::statusLine(line, static_cast<int>(sizeof(line))))
    {
        out.pushBack(za::String{line});
    }
    out.pushBack(za::String{});

    // The memory: the process's (its working set) and the GPU's (used of total: NVIDIA's; free only: AMD's).
    auto& sampledAt = statusSample.sampledAt;
    auto& mem       = statusSample.memory;
    if (realtime - sampledAt >= 1.0 || realtime < sampledAt)
    {
        // The GPU's memory: NVML's, read on a worker (the last second's); GL's without NVML (AMD, Intel).
        const gpustats::Vram vram      = gpustats::latestVram();
        const bool           askGl     = vram.reads > 0 && !vram.readable;
        const int            vramTotal = mem.vramTotal, vramFree = mem.vramFree;
        mem = sampleMemory(false, askGl);
        if (!askGl)
        {
            mem.vramTotal = vram.totalMb > 0 ? vram.totalMb : vramTotal;
            mem.vramFree  = vram.totalMb > 0 ? vram.freeMb : vramFree;
        }
        mem.vramSelf = vram.selfMb;
        gpustats::requestVram();
#ifndef _WIN32
        if (FILE* f = fopen("/proc/self/statm", "r"))
        {
            long pages = 0, resident = 0;
            if (fscanf(f, "%ld %ld", &pages, &resident) == 2)
            {
                mem.workingSet = static_cast<double>(resident) * 4096.0 / 1048576.0;
            }
            fclose(f);
        }
#endif
        sampledAt = realtime;
    }
    char vram[64];
    if (mem.vramTotal > 0 && mem.vramFree >= 0)
    {
        if (mem.vramSelf >= 0)
        {
            q_snprintf(vram,
                       sizeof(vram),
                       "VRAM %.1f/%.1f GB (game %.1f)",
                       (mem.vramTotal - mem.vramFree) / 1024.0,
                       mem.vramTotal / 1024.0,
                       mem.vramSelf / 1024.0);
        }
        else
        {
            q_snprintf(vram, sizeof(vram), "VRAM %.1f/%.1f GB", (mem.vramTotal - mem.vramFree) / 1024.0, mem.vramTotal / 1024.0);
        }
    }
    else if (mem.vramFree >= 0)
    {
        q_snprintf(vram, sizeof(vram), "VRAM %.1f GB free", mem.vramFree / 1024.0);
    }
    else
    {
        q_snprintf(vram, sizeof(vram), "VRAM -");
    }
    q_snprintf(line, sizeof(line), "RAM %.0f MB", mem.workingSet);
    out.pushBack(za::String{line});
    out.pushBack(za::String{vram});
}

float fovReduceFactor()
{
    return 1.f - za::clamp(vr_fov_reduce.value, 0.f, 30.f) * 0.01f;
}

float reducedFovAngle(float angle)
{
    const float k = fovReduceFactor();
    return k >= 1.f ? angle : za::atan(za::tan(angle) * k);
}

int scaledEyeSize(int image, int max)
{
    // (vr_render_scale's, or dynamic resolution's: vr_dynres.cpp; vr_fov_reduce's narrower view at the same density)
    return dynres::eyeSize(image, max, dynres::scale() * fovReduceFactor());
}

} // namespace qvr

static void applySwapInterval(); // the window's swap interval in VR (below)

// vr_test_dialog [seconds] [turn] [shot]: the New Game confirmation (SCR_ModalMessage) for this long, closing by
// itself, the mock head turned `turn` degrees a second meanwhile (vr_mock_look); the eyes' images (vr_eyeshot `shot`,
// 1; 3 with the UI) at its first and last frames, and the eyes' yaw printed then: they must follow the head (NOTES.md
// start_2026-09-30_11-26-59; the view stuck to the face while the dialog was up).
static struct
{
    bool   on       = false;
    double start    = 0.0;
    float  seconds  = 2.f;
    float  turn     = 0.f;
    int    shot     = 1;
    int    frames   = 0;
    bool   lastShot = false;
    float  headYaw[2]{};
    float  eyeYaw[2]{};
} dialogTest;

static double modalAnswerSince = 0.0; // vr_test_modal_answer: when the dialog it answers showed

static void testDialog_f()
{
    dialogTest         = {};
    dialogTest.seconds = Cmd_Argc() > 1 ? CLAMP(0.2f, static_cast<float>(Q_atof(Cmd_Argv(1))), 30.f) : 2.f;
    dialogTest.turn    = Cmd_Argc() > 2 ? static_cast<float>(Q_atof(Cmd_Argv(2))) : 45.f;
    dialogTest.shot    = Cmd_Argc() > 3 ? CLAMP(1, Q_atoi(Cmd_Argv(3)), 3) : 1;
    dialogTest.on      = true;
    dialogTest.start   = Sys_DoubleTime();
    const int answer   = SCR_ModalMessage("Are you sure you want to\nstart a new game? (y/n)\n", dialogTest.seconds);
    dialogTest.on      = false;
    Con_Printf("test dialog: %d frames (answer %d); head yaw %.1f -> %.1f, eye yaw %.1f -> %.1f\n",
               dialogTest.frames,
               answer,
               dialogTest.headYaw[0],
               dialogTest.headYaw[1],
               dialogTest.eyeYaw[0],
               dialogTest.eyeYaw[1]);
    Cmd_ExecuteString("vr_mock_look 0 0", src_command);
}

// vr_test_confirm: a confirmation dialog with two buttons (M_Confirm, menu.c) over the menu (or the game): the answer
// printed (the Debug pages' Dialogs: Confirmation Buttons).
static void testConfirmYes()
{
    Con_Printf("test confirm: answered OK\n");
}

static void testConfirm_f()
{
    M_Confirm("A test question: point the laser at\na button and pull the trigger.", 0.f, testConfirmYes);
}

namespace
{
// VR_NewMap's prewarm, in order: what the map's first frames, the first shot or the first hit made on first use, made
// now, in the load: the decals' atlas (0.4 s: the first mark's frame), the view's own models (0.3 s the first time),
// the liquids' volume and mesh (20-100 ms each map), the particles' atlas, the detail textures, the torch's shape, the
// casings' model and sounds; the models' rig data, the reflections' world buffers, the guns' screen anchors and your
// skin masks (archive/ROUND22.md "Frame spikes": each first use's frame, Tracy).

// Sounds that nothing else loads before they are first heard, in a fight as likely as not: a file read each, and a wait
// for the mix (0.8-1.6 ms on the PC). A sound stays for the session: only its first map loads them.
void prepareLooseSounds()
{
    for (const char* name :
         {"vr/flashlight_on.wav",     "vr/flashlight_off.wav",    "vr/flashlight_grab.wav", "vr/flashlight_flip.wav",
          "vr/flashlight_attach.wav", "vr/flashlight_detach.wav", "vr/gadget_click_on.wav", "vr/gadget_click_off.wav",
          "vr/gadget_tap.wav",        "vr/gadget_tap_on.wav",     "vr/glass_hit1.wav",      "vr/glass_hit2.wav",
          "vr/glass_hit3.wav",        "vr/glass_break1.wav",      "vr/glass_break2.wav",    "vr/glass_break3.wav",
          "vr/revspin_whoosh.wav",    "vr/revspin_catch.wav",     "vr/visor_boot.wav",      "vr/sync_beep.wav"})
    {
        (void)S_PrecacheSound(name);
    }
}

struct PrewarmStep
{
    const char* name;
    void (*prepare)();
};
constexpr PrewarmStep prewarmSteps[] = {
    {"weather", weather::prepare}, // the map's rain: its shelter's height map begun on the pool (vr_weather.cpp)
    {"decal atlas", decals::prepare},
    {"particle atlas", particles::prepare},
    {"detail textures", detail::prepare},
    {"liquids", water::prepare},
    {"grass", grass::prepare},
    {"moss", ambmoss::prepare},            // ambient: underside faces indexed at load (avoids 14 ms first-frame hitch)
    {"ambient effects", ambfx::prepare},   // the embers, steam and drips sources (vr_amb_fx.cpp)
    {"trees", treeboughs::prepare},        // the hub's pines: their boughs' boxes and shader (vr_treeboughs.cpp)
    {"grass sounds", grasssound::prepare}, // (the grass's and the boughs' rustles: the first one's frame loaded them)
    {"cobwebs", ambwebs::prepare},         // ambient: cobwebs placed (vr_amb_webs.cpp)
    {"flies", ambflies::prepare},          // ambient: the flies' buzz (vr_amb_flies.cpp)
    {"ambient light shafts", ambshafts::prepare},
    {"view models", view::prepareModels},
    {"torch", flashlight::prepare},
    {"casings", shells::prepare},
    {"gunfire layers", gunsfx::prepare}, // (the shots' thumps, tails, casings: made as they load)
    {"impact sounds", impacts::prepare}, // (the surfaces' hit sounds: made as they load)
    {"gore sounds", goresound::prepare},
    {"feminine voice", voice::prepare}, // (the first pain's or jump's frame transformed it)
    {"auto pump", autopump::prepare},
    {"AD crossbow", adcrossbow::prepare}, // AD support: its next bolt's sound
    {"Widowmaker", adweapons::prepare},   // AD support: its barrels' motor
    {"loose sounds", prepareLooseSounds}, // (the flashlight's, the gadget's, lamps' glass, the revolver's twirl, the visor's)
    {"slide sound", slidesound::prepare},  // flat-screen play's slide scrape (vr_slidesound.cpp)
    {"burning growth", burnfx::prepare},   // burning grass, moss and cobwebs: their crackle and whoosh (vr_burnfx.cpp)
    {"drill sounds", drillsound::prepare}, // the drill's motor and grind layers (vr_drillsound.cpp)
    {"swim sounds", flatswim::prepare},    // flat-screen swimming's stroke sounds (vr_flatswim.cpp)
    {"Crystal Lance hum", lancecharge::prepare}, // Dwell support: its charge's hum (vr_lancecharge.cpp)
    {"model light grid", ambient::prepareGrid},
    {"rain's light", weather::prepareLight}, // (after the light grid)
    {"explosion debris", explosiondebris::prepare},
    {"crater rubble", rubble::prepare},   // (the last map's rubble gone)
    {"carved rock", geomod::prepareRock}, // (the bedrock and core textures: 8-15 ms of a promote's frame, geomodcutpool)
    {"muzzle flash", weaponfx::prepare},
    {"wall torches", walltorch::prepare},
    {"rope shadows", ropeshadow::warm},         // (their depth program, when Rope Shadows is on)
    {"smooth rigs", animsmooth::prepare},       // 6-27 ms a monster kind's first smooth draw
    {"rig2 models", rig2::prepare},             // prebuild #rig2 skinned models (avoids mid-combat relink hitch)
    {"armour shells", agarmor::prepare},        // prebuild #armor/#bridge shells (avoids mid-combat relink hitch)
    {"env cube world", envmap::prepare},        // 2-12 ms the first frame
    {"gun anchors", view::prepareWorldWeapons}, // ~10 ms the first gun lying near
    {"torch on the guns", flashlight::prepareGunSpots}, // 1-2 ms the first time it came near each gun
    {"skin masks", VR_PrewarmSkinMasks},                // 17-75 ms the first frame (your hands' glove paint read again)
    {"teleporter views", stereo::preparePortals}, // 47-613 ms the first gate seen (perf2, Tracy mp_bots8); deeppc2: the
                                                  // eyes' made now too (12-14 ms of the first frame)
    {"shadow atlases", lighting::prepareShadows}, // ~15 ms the first frame with shadows (deeppc2)
    {"gadget font", fontstyle::prepareGadget},    // 17-22 ms the hologram's first message (perf2)
    {"world fonts", fontstyle::prepareWorld},     // the first frame's boards and ammo screens (deeppc)
    {"gadget pictures", gadget::preparePictures}, // the wrist screen's 57 grey pictures (deeppc3: 1.3 ms, first frame)
    {"menu emblems", menu::prepareIcons},         // 7 ms the hub panel's first change to Arena Mode (perf2)
    {"main menu's letters", bigfont::prepare},    // 15-30 ms the main menu's first showing (perfopt_a)
    {"menu pages", menu::prepareSearch},          // the menu's first opening: over its budget frame after frame
};
} // namespace

extern "C" void VR_NewMap()
{
    ++qvr::worldGen;
    qvr::gfx::reportFailures(); // (a shader program that failed at start-up: ENGINE ERROR, where the harnesses read)
    qvr::gfx::topUpNames();     // (for the panels' targets made in play)
    rigdata::newMap();          // (the Rig Studio's files read again as each model is next drawn)

    // The prewarm (prewarmSteps).
    QVR_PROFILE("vr prewarm");
    za::String times; // developer 1: what each took
    double     total = 0.0;
    for (const PrewarmStep& step : prewarmSteps)
    {
        QVR_PROFILE(step.name);
        VR_StepBegin(va("VR_NewMap: %s", step.name)); // the start-up trace (its VR_TimeMark below ends it)
        const double start = Sys_DoubleTime();
        step.prepare();
        const double ms = (Sys_DoubleTime() - start) * 1000.0;
        total += ms;
        times += va("%s%s %.1f", times.empty() ? "" : ", ", step.name, ms);
        VR_TimeMark(va("VR_NewMap: %s", step.name));
    }
    Con_DPrintf("vr prewarm: %.1f ms (%s)\n", total, times.cStr());

    countGlForLog(); // the memory log's GL objects, in the load (12-13 ms)
    VR_TimeMark("VR_NewMap: GL object count");
}

// The client's signon 3 (the server's spawn data in: the world texts, the stats): its next frame is still the loading
// screen's, the one after draws the world. What that first frame did on first use, done here instead: the models'
// occlusion bakes finished in the load taken in (their vertex buffers built again: ao::upload's, 17-35 ms).
// The models the map's entities start with (seat 1's client: every seat's are the same), to dents::prepare.
static void prepareFlesh()
{
    const clientseat_t* net = seat::netIfMade(0);
    if (!net || !net->entities)
    {
        return;
    }
    za::Vector<const qmodel_t*> models;
    for (int i = 1; i < net->cstate.num_entities; i++)
    {
        const int index = net->entities[i].baseline.modelindex;
        if (index > 0 && index < MAX_MODELS)
        {
            models.pushBack(net->cstate.model_precache[index]);
        }
    }
    dents::prepare(models);
}

extern "C" void VR_SignonPrewarm()
{
    QVR_PROFILE("vr signon prewarm");
    ao::integrateFinished();
    VR_TimeMark("signon prewarm: occlusion bakes taken in");
    prepareFlesh(); // (the first blow on each kind of monster)
    VR_TimeMark("signon prewarm: the monsters' flesh");
    decals::prepareTranslucent(); // (the baselines are in: the map's translucent brush models known)
    VR_TimeMark("signon prewarm: translucent decal programs");
    view::prepareBodySkin(); // (deeppc2: 5-9 ms of the first frame drawn)
    VR_TimeMark("signon prewarm: your body's clothes mask");
    // deeppc2: the load's hold on freed memory let go here (mimalloc's collect: what the load freed and kept, purged),
    // not at the load's end, the first frame drawn (8.5 ms of it, unzoned, on e1m1); the frames left (the loading
    // screen's last, the first drawn) free little. VR_TimeFrameEnd's own call is then nothing (a failed load's too).
    VR_CrtHeapLoadHold(0, 0);
    VR_TimeMark("signon prewarm: the load's freed memory purged");
}

// vr_screenshot_frames <n> (Debug > Teleporters): a screenshot of each of the next n frames drawn, every one (a `wait`
// waits for a server tick, so a script's screenshots skip the frames between ticks over 72 Hz): a frame strip, to find
// a frame that differs from both its neighbours (a teleporter's crossing: docs/vr-port/archive/ROUND21.md).
namespace
{
int framesToShoot = 0;

// The desktop window's presents and swap interval (VR_SkipSwap, VR_MirrorPresented, applySwapInterval: the main thread).
inline constexpr int swapIntervalFlat = -1000; // applySwapInterval: vid_vsync's (VID_ApplyVSync), not VR's
inline constexpr double mirrorUnfocusedHz = 4.0; // in VR the unfocused mirror's presents a second (vr_window_unfocused_rate 2)
struct UnpacedSwap
{
    double         lastPresent = 0.0;              // the last frame presented (Sys_DoubleTime)
    int            framesSince = 0;                // frames since (vr_mirror_hz)
    int            interval    = swapIntervalFlat; // the swap interval applySwapInterval last set
    int            presented   = 0; // since the start: frames presented, left unpresented, the swaps' time
    int            skipped     = 0;
    double         swapMs      = 0.0;
    double         capHz       = 0.0; // the present rate's cap the last frame had (0: none)
    double         displayHz   = 0.0; // the window's display's refresh (vr_mirror_hz -1), read once a second
    double         displayRead = -1.0;
    MirrorPresents taken{};            // the totals at the timing line's last take, its max since
    double         clockSwapMax = 0.0; // the largest swap since the last vr_debug_clock
    double         debugFlip    = 0.0; // vr_debug_mirror_vsync: when the last present shows on the monitor it acts out
};
UnpacedSwap unpacedSwap;

// vr_debug_clock: the host's frame count and the wall clock (ms), and, from the previous call, the frames' mean period:
// `vr_debug_clock;wait120;vr_debug_clock` measures a throttle (vr_debug_window_unfocused) in a test run.
struct DebugClock
{
    int    frame     = -1;
    double seconds   = 0.0;
    int    presented = 0; // the window's presents then (unpacedSwap's totals)
    int    skipped   = 0;
    float  periods[512]{}; // the frames' since (ms; the first of them): their median
    int    count = 0;
    double last  = 0.0;

    void frameAt(double now)
    {
        if (frame >= 0 && count < static_cast<int>(za::getArraySize(periods)))
        {
            periods[count++] = static_cast<float>((now - last) * 1000.0);
        }
        last = now;
    }
    [[nodiscard]] double median()
    {
        if (count == 0)
        {
            return 0.0;
        }
        za::quickSort(periods, periods + count);
        return static_cast<double>(periods[count / 2]);
    }
};
DebugClock debugClock;
void       debugClock_f()
{
    const double now    = Sys_DoubleTime();
    DebugClock&  c      = debugClock;
    const int    frames = host_framecount - c.frame;
    UnpacedSwap& s      = unpacedSwap;
    if (c.frame >= 0 && frames > 0)
    {
        Con_Printf(
            "vr_debug_clock: frame %d, %.1f ms; %d frames since, period %.2f ms (median %.2f; VR %s, window %s); %d presents "
            "(swap max %.2f ms), %d skipped, cap %.0f Hz, swap interval %d; %s\n",
            host_framecount,
            now * 1000.0,
            frames,
            (now - c.seconds) * 1000.0 / frames,
            c.median(),
            headsetUp() ? "on" : "off",
            windowUnfocused() ? "unfocused" : "focused",
            s.presented - c.presented,
            s.clockSwapMax,
            s.skipped - c.skipped,
            s.capHz,
            SDL_GL_GetSwapInterval(),
            mirrorcap::debugLine());
    }
    else
    {
        Con_Printf("vr_debug_clock: frame %d, %.1f ms\n", host_framecount, now * 1000.0);
    }
    c.frame        = host_framecount;
    c.seconds      = now;
    c.count        = 0;
    c.presented    = s.presented;
    c.skipped      = s.skipped;
    s.clockSwapMax = 0.0;
}

// vr_debug_swap_hitch <ms> [swaps]: the window's next swaps (1) take this much longer (a load, a shader made: not the
// driver's cap, vr_mirrorcap.cpp).
void debugSwapHitch_f()
{
    mirrorcap::debugHitch(Cmd_Argc() > 1 ? Q_atof(Cmd_Argv(1)) : 100.0, Cmd_Argc() > 2 ? Q_atoi(Cmd_Argv(2)) : 1);
}

void screenshotFrames_f()
{
    framesToShoot = Cmd_Argc() > 1 ? CLAMP(0, Q_atoi(Cmd_Argv(1)), 600) : 1;
}

// vr_debug_window minimize|hide|show: the desktop window really minimized, hidden or shown again (restored, without
// taking the focus), as the player would; focuslost|focusgained: SDL's focus event pushed (the sound's blocking, flat
// only); then the window's state, what windowNotVisible says and whether the sound is blocked. A test run's
// window must be shown for it (run.sh -Visible); vr_debug_window_hidden 1 emulates it in a hidden one.
void debugWindow_f()
{
    SDL_Window* w    = static_cast<SDL_Window*>(VID_GetWindow());
    const char* what = Cmd_Argc() > 1 ? Cmd_Argv(1) : "";
    if (w && !q_strcasecmp(what, "minimize"))
    {
        SDL_MinimizeWindow(w);
    }
    else if (w && !q_strcasecmp(what, "hide"))
    {
        SDL_HideWindow(w);
    }
    else if (w && !q_strcasecmp(what, "show"))
    {
        SDL_SetHint(SDL_HINT_WINDOW_NO_ACTIVATION_WHEN_SHOWN, "1");
        SDL_ShowWindow(w);
        SDL_RestoreWindow(w);
    }
    else if (w && (!q_strcasecmp(what, "focuslost") || !q_strcasecmp(what, "focusgained")))
    {
        // SDL's event of the focus lost or gained, as Windows' would bring (alt-tab), for IN_SendKeyEvents to handle
        // next frame: its sound blocking (in_sdl.c; the window's real focus, windowUnfocused, unchanged)
        SDL_Event e{};
        e.type            = SDL_WINDOWEVENT;
        e.window.windowID = SDL_GetWindowID(w);
        e.window.event = !q_strcasecmp(what, "focuslost") ? SDL_WINDOWEVENT_FOCUS_LOST : SDL_WINDOWEVENT_FOCUS_GAINED;
        SDL_PushEvent(&e);
    }
    else if (*what)
    {
        Con_Printf("vr_debug_window minimize|hide|show|focuslost|focusgained\n");
        return;
    }
    const Uint32 flags = w ? SDL_GetWindowFlags(w) : 0;
    Con_Printf("vr_debug_window: %s%s, not visible %d; VR %s, sound blocked %d, keyboard focus %d\n",
               (flags & SDL_WINDOW_SHOWN) ? "shown" : "hidden",
               (flags & SDL_WINDOW_MINIMIZED) ? ", minimized" : "",
               windowNotVisible() ? 1 : 0,
               headsetUp() ? "on" : "off",
               S_SoundBlocked(),
               VID_HasInputFocus() ? 1 : 0);
}

void appendXRReport(za::String& summary, bool lastRun)
{
    if (!lastRun)
    {
        const char* status = xrruntime::statusLine();
        summary += va("OpenXR now: %s\n", status[0] ? status : "the OpenXR backend hasn't started");
    }
    summary += va("OpenXR %s\n", xrruntime::layersAndOverlays().cStr());
}

void reportSaved(const char* shown)
{
    SCR_CenterPrintFor(va("Bug report saved:\n%s", shown), 6.f);
}

void resetTestInput()
{
    resetMockState();
    flatsight::testReset();
}
} // namespace

extern "C" void VR_AttachHostView()
{
    bench::attachLoadView();
    runlogs::attachReportView({appendXRReport, reportSaved});
}

extern "C" void VR_ClientAttach()
{
    state = new State{};
    localEvents::attach(
        {seat::lookOwn,
         notectx::settingChanged,
         notectx::testRun,
         resetTestInput,
         seat::playTestPrint,
         bodycal::migrate,
         gfxpresets::firstStartForGpu,
         bodycal::endPreview,
         agarmor::invalidateModels,
         ragdoll::resetViewModels,
         VR_GLMapSpawned});
    brushes::attachMaterials(
        {[](const char* name) -> texture_s*
    {
        if (auto* rock = geomod::rockTexture(name))
            return rock;
        return ladders::texture(name);
    },
         lightfixtures::dark,
         lightfixtures::unlitTwin,
         geomodwater::isFloodModel,
         toolgun::brushtool::commandTexture,
         [](const texture_s* t, const glm::vec3& mean)
    {
        textweaks::Transform look;
        return textweaks::transformOf(t, look) ? textweaks::apply(look, mean / 255.f) * 255.f : mean;
    },
         textweaks::settledGeneration,
         carveview::lightAt});
    brushview::registerUploads({modelcollide::forget, decals::removeOn, decals::countOn});
    derivedModels::attachClient({rubble::derivedFile, textweaks::paletteOf});
    clientview::attachAll();
    clientworld::attachLocalView();
    ragdoll::attachLocalView();
}

extern "C" void VR_ClientInit()
{
    VR_GLSafeInit();      // vr_glsafe_retry, vr_glsafe_status, vr_gles_report
    VR_GLTexelsInit();    // vr_gltexels_test
    VR_EyeCheckInit();    // vr_eyecheck, vr_eyecheck_test
    imgprefetch::start(); // the images the start-up and the first map load decode, decoded ahead (the file system is up)
    Cmd_AddCommand("vr_menu_body_clone_info", bodyclone::info_f);
    registerConfigDiag();
    if (VR_Unattended())
    {
        // (deepquest2) An unmanned run (the Quest's perf and test scripts: nobody wears the headset) draws a worn
        // view's work: the head level at 1.65 m, pitched 10 degrees down, the hands in front at the waist
        // (vr_debug_head_pose, C5d). The runtime's own pose of a headset lying on a desk cost ~3x the GPU of a worn
        // view (ROUND26 "deepquest"). A run's cfg can still set vr_debug_head_pose 0 for the raw view.
        Cvar_SetQuick(&vr_debug_head_pose, "1");
        Cvar_SetQuick(&vr_debug_head_pitch, "10");
        Cvar_SetQuick(&vr_debug_hands_front, "1");
    }
    flatplay::init();   // -flatscreenmode (vr_flatplay.cpp): the flag the whole mode hangs on, read once here
    waveeditor::init(); // vr_waveeditor, vr_arena_play (vr_waveeditor.cpp, vr_arenawaves.cpp)
    rigstudio::init(); // vr_rigstudio (vr_rigstudio.cpp), its data (vr_rigdata.cpp) and the game's side (vr_rigseq.cpp): their commands
    weaponstudio::init(); // vr_weaponstudio, vr_weaponstudio_open/_close/_slot/_align/_preview/_test
    shoulderjoin::init(); // the player body's shoulder joins (vr_shoulderjoin.cpp): vr_body_shoulders_info
    agarmor::init();   // the armed humanoids' armour shells (vr_agarmor.cpp): vr_agarmor_info, _check, _rebuild, _set
    texstudio::init(); // vr_texstudio: the Texture Tweaks window (vr_texstudio_window.cpp)
    loadoutstudio::init();       // vr_loadoutstudio: the Loadout Rules window (vr_loadoutstudio.cpp)
    weatherstudio::init();       // vr_weatherstudio: the Weather Studio (vr_weatherstudio.cpp)
    soundmix::init();            // vr_soundmix_*: the Sound Mixer's commands (vr_soundmix.cpp)
    weather::registerCommands(); // vr_weather, vr_rain_info: the map's rain (vr_weather.cpp)
    armourstudio::init(); // the Armour Studio (vr_armourstudio.cpp): vr_armourstudio, _close, _save, _undo, _reset_*; vr_armour_test
    menupause::init(); // vr_menupause_test: the menu holds the player's animations (vr_menupause.cpp)
    VR_RegisterPackStatus();
    adcrossbow::registerCommands();                    // AD support: vr_adgun_crossbow_info (vr_adcrossbow.cpp)
    adweapons::registerCommands();                     // AD support: vr_ad_widowmaker_spin_info (vr_adweapons.cpp)
    adtank::init();                                    // AD support: vr_adgun_hose_info (vr_adtank.cpp)
    Cmd_AddCommand("vr_wofs_check", weapons::check_f); // no weapon with its own model inherits (vr_weapons_test.cpp)
    Cmd_AddCommand("vr_wofs_test", weapons::test_f);   // every edit lands where its weapon reads it
    Cmd_AddCommand("vr_gloves_reload", render::glovesReload_f); // the gloves' painted leather read again (vr_render.cpp)
    vkeyboard::registerCommands();                              // vr_keyboard_test, _reset, _info (vr_vkeyboard.cpp)
    TextEdit_Init();               // vr_textedit_test, vr_textedit_show (vr_textedit_test.cpp)
    bindsetup::registerCommands(); // menu_bindsetup, vr_bindsetup_print/_test/_detect_test (vr_bindsetup.cpp)
    animsmooth::registerCommands();
    Cmd_AddCommand("vr_cache_info",
                   []
    {
        diskcache::info_f();
        warmup::printProgress();
    });
    Cmd_AddCommand("vr_program_cache_clear", VR_ProgCacheClear_f);
    Cmd_AddCommand("vr_program_cache_test", VR_ProgCacheTest_f);
    Cmd_AddCommand("vr_tex_upload_check", TexMgr_UploadCheck_f); // the 2D textures read back and hashed
    warmup::registerCommands();
    hitreact::registerCommands();
    headaim::registerCommands();
    dirparryviz::registerCommands();
    temporal::registerCommands();   // vr_temporal_error (vr_temporal.cpp)
    framewatch::registerCommands(); // vr_frame_steps (vr_framewatch.cpp)
    reflex::registerCommands();     // vr_reflex_stats, vr_reflex_test, vr_d3dbridge_check (vr_reflex.cpp)
    spacewarp::registerCommands();  // vr_spacewarp_check (vr_spacewarp.cpp)
    retro::registerCvars();
    weight::registerCommands();
    painknock::registerCommands();
    startmode::registerCommands(); // vr_startmode_status, vr_startmode_choose
    xrruntime::registerCommands(); // (before the backend first starts: XR_RUNTIME_JSON as the game was started with it)
    Cvar_SetCallback(&vr_enabled, onBackendSettingChanged);
    Cvar_SetCallback(&vr_backend, onBackendSettingChanged);
    Cvar_SetCallback(&vr_xr_runtime, onBackendSettingChanged);
    Cvar_SetCallback(&vr_xr_runtime_json, onBackendSettingChanged);

    Cmd_AddCommand("vr_status", VR_Status_f);
    Cmd_AddCommand("vr_restart", VR_Restart_f);
    Cmd_AddCommand("vr_screenshot_frames", screenshotFrames_f);
    Cmd_AddCommand("vr_shotframe_test", VR_ShotFrameTest_f); // screenshot shows the frame just drawn (shotframe)
    Cmd_AddCommand("vr_debug_clock", debugClock_f);
    Cmd_AddCommand("vr_debug_swap_hitch", debugSwapHitch_f);
    Cmd_AddCommand("vr_debug_mirror_probe", mirrorcap::debugProbe);
    Cmd_AddCommand("vr_mirrorcap_test", mirrorcap::test);
    Cmd_AddCommand("vr_debug_window", debugWindow_f);
    menu::init();
    Cmd_AddCommand("menu_vr", menu::command_f);
    Cmd_AddCommand("vr_fpscap_test", fpscapTest_f); // Frame Rate Limit and V-Sync: the flat screen's only (fpscap)
    toolgun::registerViewCommands();
    toolgun::panel::registerCommands();
    toolgun::brushtool::registerCommands();
    arenacards::registerCommands();   // (the Survival Arena's perk cards)
    worldui::registerCommands();      // (the maps' menu panels: vr_worldui_*)
    weaponwheel::registerCommands();  // (the weapon wheel: vr_wheel_pick, vr_weaponwheel_dump, vr_weaponwheel_test)
    worldrelight::registerCommands(); // (the world's light round the craters: vr_brush_bake_world_info, its test)
    shootlights::registerClientCommands(); // (vr_shootlights: the lamps of light textures shot out)
    lightfixtures::registerCommands(); // (geomodlights: a light fixture blasted away puts its lights out: vr_light_fixtures, its test)
    geomodnet::registerCommands(); // (the carved world in multiplayer: vr_geomod_net, vr_geomod_replica)
    textweaks::registerCommands(); // (vr_textweak, vr_textweaks_reload, vr_textweaks_test)
    maptex::registerCommands();    // (a map's textures filled from the player's Quake maps by name: vr_maptex)
    meleeroom::registerCommands(); // (the melee practice room's panel: vr_melee_spawn, vr_melee_clear, vr_melee_heal)
#ifndef QVR_DEDICATED
    // These console fixtures drive a local player's view on a live server.
    Cmd_AddCommand("vr_toolgun_tworope_test", toolgun::local::twoPointTest_f);
    carveobs::registerView();
    hitmodel::registerViewChecks();
#endif
    Cmd_AddCommand("vr_menu_search", menu::search_f);
    Cmd_AddCommand("vr_menu_slider_step", menu::sliderStep_f);
    Cmd_AddCommand("vr_appearance_random", menu::randomAppearance_f);
    Cmd_AddCommand("maps_page_stats", menu::mapsPageStats_f); // (the map browser page: vr_menu_maps.inc)
    Cmd_AddCommand("maps_page", menu::mapsPage_f);
    Cmd_AddCommand("maps_page_pick", menu::mapsPagePick_f);
    Cmd_AddCommand("vr_runsetup", menu::runSetup_f);
    runsetup::bindPanel(menu::nextRunPanelShown);
    Cmd_AddCommand("vr_runsetup_screen_test", menu::runSetupScreenTest_f);
    Cmd_AddCommand("vr_runlaunch_test", menu::runLaunchTest_f);
    Cmd_AddCommand("vr_continue_rows_test", menu::continueRowsTest_f);
    Cmd_AddCommand("vr_menu_flash_test", menu::flashTest_f);
    Cmd_AddCommand("vr_menu_preset_cycle_test", menu::presetCycleTest_f);
    Cmd_AddCommand("vr_menu_search_filter_test", menu::searchFilterTest_f);
    Cmd_AddCommand("vr_menu_filter_test", menu::filterTest_f);
    Cmd_AddCommand("vr_menu_listfilter_test", menu::listFilterTest_f);
    Cmd_AddCommand("menu_listfilter", menu::listFilter_f);
    Cmd_AddCommand("vr_menu_ironwail_test", menu::ironwailTest_f);
    Cmd_AddCommand("vr_menu_colour_test", menu::colourTest_f);
    Cmd_AddCommand("vr_menu_colourpop_test", menu::colourPopTest_f);
    Cmd_AddCommand("vr_menu_note_test", menu::menuNoteTest_f);
    Cmd_AddCommand("vr_menu_filter", menu::filter_f);
    Cmd_AddCommand("vr_menu_quick_test", menu::quickMenuTest_f);
    Cmd_AddCommand("vr_menu_layout_test", menuui::layoutTest_f);
    Cmd_AddCommand("vr_update_highlights", updatepanel::command_f);
    Cmd_AddCommand("vr_menu_highlights_test", updatepanel::test_f);
    Cmd_AddCommand("vr_console_zone_test", menuui::consoleZoneTest_f);
    Cmd_AddCommand("vr_menu_stop_test", menu::stopTest_f);
    Cmd_AddCommand("vr_tips_reset", tips::reset_f);
    Cmd_AddCommand("vr_tips_test", tips::test_f);
    Cmd_AddCommand("vr_msgtokens_test", msgtokens::test_f);
    ctrlicons::init(); // vr_ctrlicons_test (vr_ctrlicons.cpp)
    Cmd_AddCommand("vr_mock_laser", menuui::mockLaser_f);
    Cmd_AddCommand("vr_spectator_third_report", window::thirdReport);
    Cmd_AddCommand("vr_spectator_preview_report", menuui::spectatorPreviewReport_f);
    Cmd_AddCommand("vr_laser_finger_test", menuui::laserFingerTest_f);
    Cmd_AddCommand("vr_menu_bindpanel_vr_test", menuui::bindPanelVrTest_f);
    Cmd_AddCommand("vr_menu_panel", menuui::panelPlace_f);
    Cmd_AddCommand("vr_menu_zoom", menuui::zoom_f);
    Cmd_AddCommand("vr_menu_panels", menu::panels_f);
    Cmd_AddCommand("vr_mock_mouse", menuui::mockMouse_f);
    Cmd_AddCommand("vr_mock_key", menuui::mockKey_f);
    Cmd_AddCommand("vr_bigfont", bigfont::report_f);
    fontstyle::init(); // Menu > Fonts (vr_fontstyle.cpp): its cvars rebuild the font as they change; vr_fontstyle_test
    text3d::init();    // vr_fontstyle_live_test (vr_text3d.cpp)
    oneusescreen::init(); // vr_oneuse_screen_test (vr_oneusescreen.cpp)
    Cmd_AddCommand("vr_checklist", checklist::command_f);
#ifndef QVR_DEDICATED
    Cmd_AddCommand("vr_scenario", [] { scenario::command(scenario::validateView); });
#endif
    lightstyle::registerCommands();
    Cmd_AddCommand("vr_handcal_match", menu::handCalMatch_f);
    Cmd_AddCommand("vr_recenter", hands::recenter_f);
    Cmd_AddCommand("vr_body_error", hands::bodyError_f);
    Cmd_AddCommand("vr_startgame", VR_StartGame_f);
    registerMockCommands();
    input::init();
    inputlag::registerCommands();
    voicenotes::init();
    voicechat::init();
    muzzlewisps::init();
    highlights::init();
    lootbeams::init();
    hubmark::init(); // vr_hub_mark
    proposedefaults::init();
    cleanskins::init();
    skinedge::init();
    sights::init();
    voice::init();
    Cmd_AddCommand("vr_body_skin_mask_check", rangerhead::skinMaskCheck_f);
    Cmd_AddCommand("vr_body_head_check", rangerhead::check_f);
    posing::init();
    holstersetup::init();
    blade::init();
    bladeedit::init();
    barrelmask::init();
    posestudio::init();
    poselineup::init();
    sightalign::init();
    bodycal::init();
    setup::init();
    floorcal::init(); // vr_floorcal, vr_floorcal_test (Floor Calibration)
    caldemo::init();  // vr_caldemo, vr_caldemo_test (the calibration's demonstration figure)
    poserec::init();  // vr_poserec, vr_poserec_test (Debug: Pose Data Recorder)
    motion::init();
    animrec::init(); // the animation recorder's commands (vr_animrec.cpp)
    flashlight::init();
    lighter::init();
    revspin::init(); // vr_revolver_twirl_now, vr_revolver_twirl_test (vr_revspin.cpp)
    gearlights::init();
    chainsaw::init();
    cellcord::init();
    pouchitems::init();
    magholster::init();
    ropeshadow::init(); // vr_rope_shadow_info, _test, _bench (vr_ropeshadow.cpp)
    detail::init();
    worldarrays::init();
    extmaps::init();
    pbr::init();
    imgcache::init();
    modelkeep::init();
    particles::init();
    decals::init();
    grass::init();
    ambfx::init();     // vr_amb_info, vr_amb_goto, vr_amb_fx_test (vr_amb_fx.cpp)
    ambwebs::init();   // vr_amb_webs_test, _info, _goto, _tear, _burn (vr_amb_webs.cpp)
    ambflies::init();  // vr_amb_flies_test (vr_amb_flies.cpp)
    handreach::init(); // vr_hand_reach_test (vr_handreach_test.cpp)
    ambshafts::init(); // light shafts and dust motes (vr_amb_shafts.cpp, vr_amb_motes.cpp)
    dynres::init();    // vr_dynres_rules (the per-map rules: questdefaults)
    ambmoss::init();
    treeboughs::init(); // vr_tree_test, _info, _do, _fresh (vr_treeboughs_test.cpp)
    burnfx::init();     // vr_burnfx_info, vr_burnfx_test (vr_burnfx.cpp)
    savefx::init();     // vr_savefx_info, vr_savefx_test (vr_savefx.cpp)
    client::init();
    climb::stats::registerViewCommands();
    mapcheck::init();
    coopmarkers::init();
    view::registerDiagCommands(); // vr_dumpview, vr_grasp_*, vr_hotspot_fit... (vr_view_diag.cpp)
    avatar::init();               // vr_body_pitch, vr_body_pitch_test (vr_avatar_pitch.cpp)
    Cmd_AddCommand("vr_carry_check", held::carryCheck_f);
    Cmd_AddCommand("vr_held_report", held::heldReport_f); // what each hand is drawn holding (attach_test.sh)
    Cmd_AddCommand("vr_grip_fit_drawn", gripfit::drawn_f);
    Cmd_AddCommand("vr_hand_reload", handrig::reload_f);
    Cmd_AddCommand("vr_modelmetadata_test", [] { modelmeta::test(cl.model_precache, MAX_MODELS); });
    Cmd_AddCommand("vr_model_collide_bench", modelcollide::bench_f);
    Cmd_AddCommand("vr_gun_wall_depth", handpose::gunWallDepth_f);
    closeup::registerDiagCommands(); // vr_debug_closeup, vr_debug_coverage: the up-close GPU scene (vr_closeup_diag.cpp)
    Cmd_AddCommand("vr_body_collide_bench", selfcollide::bench_f);
    wounds::registerDiagCommands(); // vr_wounds_test, _info, _dump, vr_gore_hands_*, vr_gore_wash_test... (vr_wounds_diag.cpp)
    Cmd_AddCommand("vr_gore_dents_info", dents::info_f);
    Cmd_AddCommand("vr_cleanskins", cleanskins::list_f);
    Cmd_AddCommand("vr_gore_mist_test", particles::mistTest_f);
    Cmd_AddCommand("vr_water_blood_test", water::bloodTest_f);
    Cmd_AddCommand("vr_water_view_test", water::viewTest_f);
    Cmd_AddCommand("vr_water_ui_test", water::uiTest_f);
    Cmd_AddCommand("vr_water_seat_test", water::seatTest_f);
    Cmd_AddCommand("vr_water_blood_info", water::bloodInfo_f);
    Cmd_AddCommand("vr_water_foam_info", particles::shoreFoamInfo_f);
    Cmd_AddCommand("vr_water_blood_spray", particles::bloodSprayTest_f);
    Cmd_AddCommand("vr_particle_light_report", particles::lightReport_f);
    Cmd_AddCommand("vr_particle_waste_report", particles::wasteReport_f);
    Cmd_AddCommand("vr_particle_census", particles::census_f);
    Cmd_AddCommand("vr_blood_emitters", particles::bloodEmitters_f);
    Cmd_AddCommand("vr_particle_jobs_test", particles::jobsTest_f);
    Cmd_AddCommand("vr_particle_lying_test", particles::lyingTest_f);
    Cmd_AddCommand("vr_hotblade_report", hotblade::report_f);
    Cmd_AddCommand("vr_test_dialog", testDialog_f);
    Cmd_AddCommand("vr_test_confirm", testConfirm_f);
    kickcancel::registerCommands(); // vr_kickcancel_info, vr_kickcancel_test
    Cmd_AddCommand("vr_ragdoll_info", ragdoll::info_f);
    grasp::setBentMesh(ragdoll::pieceMesh); // (the hands on a cut-off limb: its mesh as it hangs)
    Cmd_AddCommand("vr_torso_report", torso::report_f);
    bodytrack::registerCommands();    // vr_bodytrack_status, vr_bodytrack_stats
    dlightmap::registerCommands();    // vr_gl_world_dlmap_info
    seated::registerCommands();       // vr_seated_status, vr_crouch_toggle, vr_seated_height_now
    seat::registerCommands();         // vr_seat_test (splitscreen seats: two seats' state kept apart)
    seat::registerPlayCommands();     // seat_join, seat_leave, vr_seat_play_test (seats joining the local game)
    seat::registerRenderCommands();   // vr_seat_render_test (each seat drawn in its tile)
    seat::registerViewCommands();     // vr_seat_view_test (splitview: what each seat draws of the others)
    ao::registerSeatTest();           // vr_ao_seat_test (aoseat: each seat's occluders round its own view)
    seat::registerBloodTest();        // vr_seat_blood_test (sysseat: the blood on you for every seat)
    seat::registerSplitShadowTest();  // vr_split_shadow_test (splitshadow: the map lights' shadows of seats apart)
    seat::registerSplitBoughTest();   // vr_split_bough_test (splitbough: boughs pushed by what seat 2 alone sees)
    flatfeet::init();                 // vr_feet_floor, vr_flat_feet_test (flatfeet: the drawn feet on the floor)
    seat::registerMenuCommands();     // seats 2-4's menus, scr_splitmenu, scr_splitpause, vr_seat_menu_test
    seat::registerSyncCommands();     // vr_seat_sync_test (splitsync)
    seat::registerLocalCommands();    // vr_seat_local_test (seatlocal: the seat matrix)
    seat::registerMapsCommands();     // vr_seat_maps_test (splitcrash: the level changes with a carved world)
    seat::registerToolsyncCommands(); // vr_toolsync_split_test (toolsync2)
    seat::registerGestureCommands();  // vr_seat_gesture_test (revseat: each seat's own teleport aim and drill loops)
    seat::registerMixedCommands();    // vr_seat_mixed_test (mixedseats: the headset's seat and the desk seat)
    seat::registerJoinCommands();     // menu_splitscreen (the join screen), vr_split_join_test
    Cmd_AddCommand("vr_body_crouch_report", body::crouchReport_f);
    Cmd_AddCommand("vr_body_neck_report", avatar::neckReport_f);
    Cmd_AddCommand("vr_flat_holster_bob_report", body::flatHolsterBobReport_f);
    Cmd_AddCommand("vr_gear_anchor_test", body::gearAnchorTest_f);
    Cmd_AddCommand("vr_gear_swim_report", body::gearSwimReport_f);
    Cmd_AddCommand("vr_gear_swim_test", body::gearSwimTest_f);
    Cmd_AddCommand("vr_holster_zones_report", zones::report_f);
    Cmd_AddCommand("vr_decal_count", decals::count_f);
    Cmd_AddCommand("vr_decal_stress", decals::stress_f);
    Cmd_AddCommand("vr_decal_carve_test", decals::carveTest_f);
    Cmd_AddCommand("vr_decal_at", decals::at_f);
    Cmd_AddCommand("vr_permdecal_info", permdecals::info_f);
    Cmd_AddCommand("vr_limits", limits::command_f);
    bench::registerCommands(); // vr_bench_begin, vr_bench_end, vr_bench_seed
    Cmd_AddCommand("vr_decal_atlas", decals::atlas_f);
    Cmd_AddCommand("vr_gore_test", gore::test_f);
    Cmd_AddCommand("vr_gore_stream_test", bloodstream::test_f);
    goresound::registerCommands();         // vr_gore_sound_stats, vr_gore_sound_test
    grasssound::registerCommands();        // vr_grass_sound_test
    grass::grasshands::registerCommands(); // vr_grass_hand_test, vr_grass_hand_info
    drips::registerCommands();             // vr_drips_info, vr_drips_soak, vr_drips_test, vr_drips_bleed_test
    playergore::registerCommands();        // vr_player_gore_info, vr_player_gore_test
    bloodprints::registerCommands();       // vr_bloodprints_test, vr_bloodprints_info
    bloodflow::registerCommands();         // vr_bloodflow_info, vr_bloodflow_test
    Cmd_AddCommand("vr_gore_streams_info", bloodstream::info_f);
    Cmd_AddCommand("vr_dummy_gore_reset", wounds::dummyReset_f);
    Cmd_AddCommand("vr_memstats", VR_MemStats_f);
    Cmd_AddCommand("vr_prepare_models", prepare::precacheModels_f); // (Setup's preparation run, vr_prepare.cpp)
    Cmd_AddCommand("vr_vram_report", vram::report_f);
    Cmd_AddCommand("vr_gfx_selftest", gfx::selftest::command_f); // (a page of all that gfx:: draws, vr_gfx_selftest.cpp)
    Cmd_AddCommand("vr_gfx_eyes_test", gfx::selftest::eyesTest_f); // (both eyes in one pass = each in its own)
    Cmd_AddCommand("vr_imgui_draw_test", imgui::drawTest_f);       // (ImGui's lists, read back; vr_imgui_test.cpp)
    Cmd_AddCommand("vr_foveated_gaze_test", foveated::gazeTest_f); // (vr_foveated.cpp: eye-tracked foveation)
    Cmd_AddCommand("vr_crash_test", VR_CrashTest_f);
    lighting::init();
    gfxpresets::init();      // vr_graphics_preset, My Settings (vr_gfxpresets.cpp)
    gorepresets::init();     // vr_gore_preset, vr_gore_preset_status, vr_gore_preset_test (vr_gorepresets.cpp)
    gameplaypresets::init(); // vr_gameplay_preset, vr_classic_quake, vr_gameplay_preset_test (vr_gameplaypresets.cpp)
    flatlook::init();        // vr_flatlook_info (vr_flatlook.cpp)
    flathdr::init();         // vr_flathdr_info, vr_flathdr_test (vr_flathdr.cpp)
    upscale::init();         // vr_flat_render_scale's callback (vr_upscale.cpp)
    visor::init();           // vr_flat_visor_report, vr_flat_visor_fx (vr_visor.cpp)
    stereosingle::init();    // vr_stereo_single_info
    stereo::init();          // vr_stereo_targets_test
    viewtrace::init();       // vr_debug_views (vr_viewtrace.cpp)
    timescale::init();       // vr_slowmo
    Cvar_SetCallback(&vr_map_liquid_alpha, [](cvar_t*) { R_UpdateLiquidAlpha(); });
    envmap::init();
    profile::initView();
    physsound::registerPreviews();
    portals::registerViewCommands();
    gatepicture::init();                // vr_gate_picture
    gatetransition::registerCommands(); // vr_gate_step
    gatepictures::init();               // vr_gate_pictures
    ragtool::registerOverlay();
    navfollow::initClient();
    geomoddoors::registerClientCommands();
    meleeaudit::initView();
    Cmd_AddCommand("vr_ragdoll_draw_info", ragdoll::drawInfo_f);
    Cmd_AddCommand("vr_drawn_motion_test", ragdoll::motionTest_f);
    Cmd_AddCommand("vr_limb_drawn", ragdoll::limbDrawn_f);
    doom::init();  // vr_doom and its commands (qvr_doom.dll loaded when first opened)
    audio::init(); // spatial audio's commands (vr_snd_info, vr_snd_test...); Steam Audio is loaded on first use
    mapindex::registerCommands();   // maps_list, maps_info, maps_stats, maps_fetch
    slipseer::registerCommands();   // maps_slipseer, maps_slipseer_get, maps_slipseer_test (vr_slipseer.cpp)
    discord::registerCommands();    // vr_discord_status, vr_discord_test (vr_discord.cpp)
    update::registerCommands();     // vr_update_status, vr_update_check_now, vr_update_compare (vr_update.cpp)
    obs::registerCommands();        // vr_obs_status, vr_obs_toggle, vr_obs_connect (vr_obs.cpp)
    takes::registerCommands();      // vr_take, vr_clip, the ratings and marks (vr_takes.cpp)
    renderdoc::registerCommands();  // vr_renderdoc_capture, vr_renderdoc_status (vr_renderdoc.cpp)
    modelwatch::registerCommands(); // vr_model_watch_status (vr_modelwatch.cpp)
    blender::registerCommands();    // vr_edit_in_blender, vr_model_show, vr_blender_test (vr_blender.cpp)
    mapinstall::registerCommands(); // maps_get, maps_install, maps_installed, maps_uninstall
    mapinstall::start(); // the installed-map list read (vr_mapinstall.cpp): nothing is downloaded here: nothing here waits
    relight::registerCommands(); // vr_relight, vr_relight_cancel, vr_relight_revert... (vr_relight.cpp)
    loading::registerCommands(); // vr_loading_wait (vr_loading.cpp)
    noteDeprecatedFlags();       // -vrmock, -vr-hide-mirror, -vr-unattended: their new names said

    state->restartRequested = true;
}

extern "C" void VR_BeforeVideoInit()
{
    // Only when the OpenXR backend will start (not -flatscreenmode, `+vr_backend mock` or another vr_backend; the `+`
    // commands apply after this: the command line's read here).
    const char* named = commandLineBackend();
    if (!flatplay::flagGiven() && !q_strcasecmp(named ? named : vr_backend.string, "openxr"))
    {
        xrruntime::beforeVideoInit();
    }
}

// Host_Shutdown, before NET_Shutdown: libcurl's global state (curl_global_cleanup) and winsock go there, and a
// transfer still running on one of these threads would read them freed (the quit crash inside curl_multi_perform).
extern "C" void VR_ClientStopDownloads()
{
    mapindex::finish();
    slipseer::finish(); // Slipseer's pages (vr_slipseer.cpp)
    update::finish();   // the update check (vr_update.cpp)
    obs::finish();      // OBS's connection (vr_obs.cpp): its thread's winsock before the engine's goes
    mapinstall::finish();
    relight::tool::finish(); // an ericw-tools download (Graphics > Relighting), cancelled (vr_relight_tool.cpp)
}

extern "C" void VR_ClientShutdown()
{
    retro::shutdown(); // (an override edited just now written)
    waveeditor::shutdown();
    texstudio::shutdown(); // (the Texture Tweaks window: likewise)
    weatherstudio::shutdown();
    loadoutstudio::shutdown();
    armourstudio::windowShutdown(); // (its ImGui window closed, the input grab given back)
    reloadstudio::shutdown();       // (likewise)
    deathstudio::shutdown();        // (likewise)
#ifndef QVR_DEDICATED
    qvr::interactive::tests().dazzleShutdown();
#endif
    weaponstudio::shutdown(); // (its window closed, its preview humanoid let go)
    rigstudio::shutdown();    // (the studio closed: its settings put back; ImGui let go, the GL context still there)
    doom::shutdown();         // Doom's settings saved, qvr_doom.dll unloaded
    discord::finish();        // Discord's activity cleared, its thread joined (vr_discord.cpp)
    relight::shutdown();      // a light process still running stopped (vr_relight.cpp)
    gatepictures::shutdown(); // the copy of the game taking the hub's pictures, the same (vr_gatepictures.cpp)
    imgprefetch::shutdown();  // (the decoding tasks finished)
    ao::shutdown();           // (the models' occlusion bakes, VR or not)
    grass::shutdown();
    ambwebs::shutdown();
    ambshafts::shutdown();
    weather::shutdown();
    ambmoss::shutdown();
    treeboughs::shutdown();
    gpustats::stop();
    finishMemLog();         // (the last row written, the VRAM reads finished)
    highlights::shutdown(); // a log still open: its JSON and EDL written
    if (state)
    {
        voicechat::shutdown();
        voicenotes::shutdown();
        motion::shutdown();
        animrec::shutdown();
        stopBackend();
        delete state;
        state = nullptr;
    }
    voicenotes::finishWrites(); // the screenshots and notes still being saved (VR or not)
    qvr::warmup::stop();        // the background warm-up stopped (its item under way finished)
    VR_SkinNormalsDrop();       // the skins' normal maps still on jobs (vr_normalmaps.cpp), before the pool goes
    diskcache::finishProgramWrites();
    audio::shutdown(); // (its simulations finished, Steam Audio's objects released, phonon.dll unloaded)
}

// vr_display_clock (VR_HostFrameTime): the display times' steps, and this frame's time on the wall clock (the diagnostics').
namespace
{
constexpr double displayClockLongest = 0.25; // a longer step (a session paused, a stall): the wall clock's time instead
struct DisplayClock
{
    double last{-1.0}; // the last frame's predicted display time, seconds (-1: none)
    double step{0.0};  // the step to it from the one before (0: none)
    double wall{0.0};
};
DisplayClock displayClock;

void noteDisplayTime(double time)
{
    displayClock.step = time >= 0.0 && displayClock.last >= 0.0 ? time - displayClock.last : 0.0;
    displayClock.last = time;
}
} // namespace

// The device filter travels with the backend. A desk seat never inherits the headset's hand lag.
float qvr::timescale::handLag(int owner, int hand)
{
    return state && state->backend && state->slowHands.owner == owner && hand >= 0 && hand < HAND_COUNT
               ? state->slowHands.lag[hand]
               : 0.f;
}

const qvr::Pose* qvr::timescale::controllerPose(int owner, int hand)
{
    return state && state->backend && state->slowHands.owner == owner && hand >= 0 && hand < HAND_COUNT &&
                   state->slowHands.controllerOn[hand]
               ? &state->slowHands.controller[hand]
               : nullptr;
}

extern "C" void VR_BeginFrame()
{
    if (!state || cls.state == ca_dedicated)
    {
        return;
    }

    // The loading panel's early start settled once the configs ran (the frame after the set's): kept (no restart) when
    // they enable VR with the backend it started (or tried: a failed start not tried twice); else the usual restart.
    // Until then a restart asked for (VR_ClientInit's own, with vr_enabled still 0: it would stop it) waits.
    const bool earlyPending = state->earlyStart && GL_ShadersPending();
    if (state->earlyStart && !earlyPending)
    {
        state->earlyStart       = false;
        const bool keep         = vr_enabled.value != 0.f && !ZA_STRCMP(state->earlyName, requestedBackend());
        state->restartRequested = !keep;
        Con_SafePrintf("VR: the early start %s\n", keep ? "kept after the configs" : "restarted: the configs changed VR");
    }

    startmode::frame(svstatus::local().active && !SCR_InPlay());
    startmode::waitTestFrame();
    if (state->restartRequested && !earlyPending && !(vr_enabled.value && startmode::waitsForAnswer()))
    {
        state->restartRequested = false;
        stopBackend();

        if (vr_enabled.value)
        {
            startmode::vrStarting();
            startBackend(requestedBackend());
        }
    }

    applySwapInterval();

    profile::begin("xr wait", false); // the runtime's pacing (xrWaitFrame) and the tracking
    gatetransition::holdFrame(); // (one the screen was never drawn for, behind a level's cover: not left to end black)
    const bool began = !state->backend || state->backend->beginFrame(state->tracking, state->frame);
    profile::end();
    noteDisplayTime(began && state->backend ? motion::displayTimeFor(state->tracking.displayTime) : -1.0);
    bench::poseSampled();          // (the latency's proxy: from here to the submit)
    QVR_PROFILE("vr frame setup"); // the rest: the recorder, the texts queued anew, the input
    if (!began)
    {
        sessionEnded();
    }
    {
        QVR_TRACY_SCOPE(zoneTracking, "frame setup: tracking"); // (profiling builds only)
        if (state->backend)
        {
            motion::afterTracking(state->tracking, state->frame); // the recorder's copy; a playback's poses
            // The runtime's angular velocity into the tracking space (a take's too: it holds the runtime's numbers).
            angvel::fix(state->tracking, motion::playing() ? motion::playSource() : state->backend->runtimeName());
            timescale::filterHands(state->tracking,
                                   state->slowHands,
                                   CL_SeatIndex()); // slow motion: the hands slowed with the world (not the head)
        }
    }
    {
        QVR_TRACY_SCOPE(zoneRuntimeMenu, "frame setup: runtime menu"); // (profiling builds only)
        runtimeMenuFrame(); // the runtime's menu pausing the game (before the server's frame)
    }

    {
        QVR_TRACY_SCOPE(zoneCountsAndTexts, "frame setup: counts and texts"); // (profiling builds only)
        // (each step zoned in profiling builds: "frame setup: counts and texts" was 0.18 ms a frame in a big AD map)
        jobs::fitCpus(static_cast<unsigned>(host_framecount)); // (the pool sized for the CPUs the game has now)
        {
            QVR_TRACY_SCOPE(zoneSampleCounts, "texts: sample counts");
            sampleCounts(); // vr_memstats: the last frame's, before its texts are cleared
            particles::publishBloodTally();
        }
        {
            QVR_TRACY_SCOPE(zoneTextClear, "texts: clear");
            lines::clear(); // queued anew every frame (teleport aim, crosshairs)
            text3d::clear();
        }
        {
            QVR_TRACY_SCOPE(zoneNotesTips, "texts: notes, tips, highlights");
            voicenotes::frame();  // after the clear: its indicator is queued anew each frame
            voice::frame();       // the feminine voice's sounds made ahead of their first use (vr_voice.cpp)
            voicechat::frame();   // (multiplayer: capture, play-out, the talking indicators, B10v)
            coopmarkers::frame(); // the other players' markers in a headset (vr_coop_markers); its test
            msgtokens::frame();   // vr_msgtokens_test's run (before the tips queue their texts)
            tips::frame();        // a tip due, the one showing (vr_tips)
            highlights::frame();  // the game's clock against realtime, a multi-kill's end
        }
        {
            QVR_TRACY_SCOPE(zoneMotionFrame, "texts: motion");
            motion::frame();  // the motion recorder's indicator, likewise
            animrec::frame(); // the animation recorder's countdown and REC, its preview's ghost
        }
        {
            QVR_TRACY_SCOPE(zoneEditors, "texts: posing and editors");
            posing::frame();       // the weapon posing mode's text, likewise
            holstersetup::frame(); // Holster Setup: a held holster follows its hands; its boxes, labels and panel
            bladeedit::frame();    // Edit Blade Shape: a held handle follows its hand; the blade, its handles and panel
            barrelmask::frame();   // Paint Barrel Mask: the brush where the other hand points, its strokes, the panel
            posestudio::frame(); // the Pose Studio: a held part follows its hand; the armed humanoid's boxes and the panel
            sightalign::frame(); // Align Sights to My Aim: its countdown, text and state
            bodycal::frame();    // Body Calibration: its steps, text, ghost and preview
            floorcal::frame();   // Floor Calibration: its samples, panel and grid (before VR Calibration's)
            poserec::frame();    // the Pose Data Recorder: its prompts and captures
        }
        {
            QVR_TRACY_SCOPE(zoneStealthDebug, "texts: stealth meters");
            stealth::debugFrame(); // the monsters' meters drawn over them (vr_stealth_debug_meters)
        }
        {
            QVR_TRACY_SCOPE(zoneSetupFrame, "texts: calibration");
            setup::frame(); // VR Calibration: its steps and text, the calibration room's value screens
        }
        {
            QVR_TRACY_SCOPE(zoneRestTexts, "texts: messages, scenario, loading, retro");
            worldtext::viewMessageFrame(); // a view message (target_vr_message): in the middle of the view while it lasts
            scenario::frame();             // a checklist test scene: placed once its map is in, its hint
            armrun::frame();  // the arm-swing sprint's readout (vr_debug_armrun) and vr_armrun_test's steps
            loading::frame(); // "Loading..." while a level change waits for the headset to show it (vr_loading.cpp)
            retro::frame();   // retro textures: a pick's countdown and outline; your overrides saved
        }
    }
    {
        QVR_TRACY_SCOPE(zoneConfigMemoryLogOverlay, "frame setup: config, memory log, overlay"); // (profiling builds only)
        configFrame(key_dest == key_menu || key_dest == key_console); // the config saved as the menu closes, if a
                                                                      // setting changed (the preview taken off above)
        memLogFrame();
        profile::overlay(state->profilerPanel); // the profiler's panel (vr_profile_overlay)
    }
    {
        QVR_TRACY_SCOPE(zoneInputAndGadgets, "frame setup: input and gadgets"); // (profiling builds only)
        throwing::filterGrips(state->tracking); // the analog grip's release, before it becomes a key
        input::update(state->tracking.input);   // releases held keys when VR is off
        doom::frame();        // Doom on the wrist gadget (vr_doom): its clock, its keys, its sounds at the gadget
        bullettime::frame();  // (vr_debug_gadget_button 3: the tap's frame-start check; the tap itself: the view's)
        gearlights::frame();  // the gear lights eased (the side button: the view's, as the gadget is drawn)
        flashlight::flicks(); // the held torch turned over by a flick of the wrist (likewise)
        flatplay::frame(); // -flatscreenmode: its keys, and the settings the mode stands in for (before the hands are posed)
        for (int s = 1; s < seat::maxSeats;
             s++) // splitscreen (split11): each controller seat's own flat-play keys and commands
        {
            if (seat::plays(s))
            {
                const seat::Scope in(seat::at(s));
                flatplay::seatFrame();
            }
        }
        ragtool::clientFrame(); // -ragtool: the ragdoll tool started once the game is up (vr_ragtool.cpp)
        texstudio::frame();     // vr_texstudio: the Texture Tweaks window (before the others: it closes when one opens)
        const bool signedOn = cls.signon == SIGNONS; // (in a level)
        loadoutstudio::frame(signedOn);              // vr_loadoutstudio: the Loadout Rules window (likewise)
        weatherstudio::frame();                      // vr_weatherstudio: the Weather Studio (likewise)
        armourstudio::windowFrame(); // vr_armourstudio_window: its ImGui window (first: it closes when another tool opens)
        reloadstudio::frame(); // vr_reloadstudio: the procedural reloads' keyframes (vr_reloadstudio.cpp; closes when another tool opens)
        deathstudio::frame(); // vr_deathstudio: the humanoids' deaths (vr_deathstudio.cpp; closes when another tool opens)
        textweaks::frame(); // a map texture's look changed: its texels baked again (vr_textweaks.cpp)
        qvr::seatobs::fixture().restockFrame(); // vr_restock_test: its check once its game time has passed (vr_restocktest.cpp)
        menupause::frame();                     // vr_menupause_test: its step (vr_menupause.cpp)
#ifndef QVR_DEDICATED
        qvr::interactive::tests().dazzleFrame(signedOn);
#endif
        meleeaudit::frame();      // vr_meleeaudit_log: the armed humanoids' acts and blades, logged (vr_meleeaudit.cpp)
        rigstudio::clientFrame(); // vr_rigstudio: its ImGui frame and windows (vr_rigstudio.cpp; nothing while closed)
        waveeditor::clientFrame();   // vr_waveeditor: likewise (never both: it won't open with the studio's up)
        weaponstudio::clientFrame(); // vr_weaponstudio: likewise (flat screen: its own window; never with the other two)
        menu::searchFrame();         // Search's index read ahead while a menu is open (vr_menu_search.inc)
        vkeyboard::frame();          // the floating keyboard: the field typed into followed, vr_keyboard_test's step
    }

    // Update the hands now, before the move is built (it carries the aim in the view angles).
    {
        QVR_TRACY_SCOPE(zoneToolgunAndBrushes, "frame setup: toolgun and brushes"); // (profiling builds only)
        input::roomscaleJump(hands::current());
        toolgun::frame(hands::current());        // the toolgun's tools, with the hands of this frame
        for (int s = 1; s < seat::maxSeats; s++) // each other seat's toolgun (its own aim, tools, panel) and weapon wheel
        {
            if (seat::plays(s))
            {
                const seat::Scope in(seat::at(s));
                toolgun::frame(hands::current());
                weaponwheel::frame(hands::current());
            }
        }
        arenacards::frame(hands::current());  // the Survival Arena's perk cards: the offer, the panel, the lasers
        weaponwheel::frame(hands::current()); // the weapon wheel: its cursor, the lit slot (vr_weaponwheel.cpp)
        waveeditor::frame(hands::current());  // the Arena Wave Editor's panel and lasers, in a headset
        worldui::frame(hands::current());     // the maps' menu panels: pointed at, their mouse (vr_worldui.cpp)
    }
}

extern "C" void VR_UpdateBrushView()
{
    brushes::updateView();
    carvesupport::clientFrame();
}

extern "C" int VR_RuntimeMenuPause()
{
    // (Holster Setup, the Arena Wave Editor, the Weapon Studio and the flatscreen fly camera hold the game's time too:
    // the fly camera only in single player, vr_flat_flycam_pause; vr_flycam.cpp)
    return runtimeMenuPaused() || holstersetup::pausesGame() || waveeditor::holds() || weaponstudio::holds() ||
                   flycam::holds()
               ? 1
               : 0;
}

extern "C" int VR_IsActive()
{
    return vrActive();
}

extern "C" int VR_HeadsetUp()
{
    return headsetUp() ? 1 : 0;
}

extern "C" int VR_Unpaced()
{
    const Backend* const be = backend();
    return be && vr_mock_fast.value != 0.f && !ZA_STRCMP(be->name(), "mock") && motion::gameClockFixed();
}

// vr_mock_fast 2: unpaced frames aren't drawn at all (VR_HeadlessView instead): no GL, no wait for the GPU, which
// parallel test runs share (vr_motion_eval's shards). Every such frame, not some: the same frames whatever the machine.
extern "C" int VR_SkipScreen()
{
    return VR_Unpaced() && vr_mock_fast.value >= 2.f;
}

namespace
{
// QVR_TEST_BACKGROUND, QVR_TEST_HIDDEN and -hidemirror, read once (windowUnfocused, windowNotVisible: every frame).
struct WindowFocusCache
{
    bool testBackground = getenv("QVR_TEST_BACKGROUND") != nullptr;
    bool testHidden     = getenv("QVR_TEST_HIDDEN") != nullptr;
    int  hiddenMirror   = -1; // VR_HideMirror (1 given, 0 not, -1 not read yet: the command line comes after this)
};
WindowFocusCache windowFocusCache;
} // namespace

extern "C" int VR_HideMirror()
{
    return flagOrOldName("-hidemirror", "-vr-hide-mirror") ? 1 : 0;
}

extern "C" int VR_Unattended()
{
    return flagOrOldName("-unattended", "-vr-unattended") ? 1 : 0;
}

extern "C" void VR_FrameDrawn()
{
    VR_WaterUiTestFrame(); // (vr_water_ui_test: the window as presented)
    VR_ShotFrameTestDrawn();
    if (framesToShoot > 0)
    {
        framesToShoot--;
        Cmd_ExecuteString("screenshot", src_command);
        const entity_t& player = cl_entities[cl.viewentity];
        Con_Printf("frame shot: time %.4f, the player at %.1f %.1f %.1f\n",
                   cl.time,
                   player.origin[0],
                   player.origin[1],
                   player.origin[2]);
    }
}

bool qvr::windowUnfocused()
{
    if (vr_debug_window_unfocused.value != 0.f)
    {
        return true;
    }
    // (A test run's window is hidden, never focused: as if it were, unless the debug cvar says otherwise. So is a
    // standalone headset's, -hidemirror: no desktop to focus, every present made, no menu warning.)
    if (windowFocusCache.hiddenMirror < 0)
    {
        windowFocusCache.hiddenMirror = VR_HideMirror();
    }
    return !windowFocusCache.testBackground && windowFocusCache.hiddenMirror == 0 && !VID_HasInputFocus();
}

bool qvr::windowNotVisible()
{
    if (vr_debug_window_hidden.value != 0.f)
    {
        return true;
    }
    SDL_Window* w = static_cast<SDL_Window*>(VID_GetWindow());
    if (!w)
    {
        return false;
    }
    const Uint32 flags = SDL_GetWindowFlags(w);
    // (SDL keeps SHOWN on a minimized window. -hidemirror's window, never shown, counts as not visible: nobody sees
    // the mirror, so its spectator camera is skipped, vr_spectator_skip_hidden.)
    return (flags & SDL_WINDOW_MINIMIZED) != 0 || ((flags & SDL_WINDOW_SHOWN) == 0 && !windowFocusCache.testHidden);
}

MirrorPresents qvr::takeMirrorPresents()
{
    UnpacedSwap&   s = unpacedSwap;
    MirrorPresents m;
    m.presented = s.presented - s.taken.presented;
    m.skipped   = s.skipped - s.taken.skipped;
    m.swapMsSum = s.swapMs - s.taken.swapMsSum;
    m.swapMsMax = s.taken.swapMsMax;
    m.capHz     = s.capHz;
    s.taken     = MirrorPresents{s.presented, s.skipped, s.swapMs, 0.0, 0.0};
    return m;
}

// vr_debug_mirror_vsync N (Hz): the present waits as a vsync'd one on a monitor of that refresh, through a flip queue
// of one (a driver forcing vsync on the focused window): a present while the last one is still waiting for its refresh
// waits for that refresh; the frame then shows at the next. Its refreshes are whole multiples of the period.
static void mirrorDebugVsync()
{
    const double hz = vr_debug_mirror_vsync.value;
    if (hz <= 0.f || !headsetUp() || VR_Unpaced())
    {
        unpacedSwap.debugFlip = 0.0;
        return;
    }
    const double period = 1.0 / za::clamp(hz, 10.0, 1000.0);
    const double now    = Sys_DoubleTime();
    double&      flip   = unpacedSwap.debugFlip; // when the last present shows
    if (now < flip)
    {
        mirrorcap::waitUntil(flip);
        flip += period;
    }
    else
    {
        flip = (za::floor(now / period) + 1.0) * period;
    }
}

// GL_EndRendering: the window's swap, begun at swapStart (Sys_DoubleTime), is done.
extern "C" void VR_MirrorPresented(double swapStart)
{
    mirrorDebugVsync();
    // (vr_debug_mirror_bgcap, vr_debug_swap_hitch)
    mirrorcap::debugSwapWait(headsetUp() && !VR_Unpaced() && windowUnfocused());
    UnpacedSwap& s    = unpacedSwap;
    const double done = Sys_DoubleTime();
    const double ms   = (done - swapStart) * 1000.0;
    mirrorcap::presented(swapStart, done);
    s.presented++;
    s.swapMs += ms;
    s.taken.swapMsMax = za::max(s.taken.swapMsMax, ms);
    s.clockSwapMax    = za::max(s.clockSwapMax, ms);
}

// The refresh of the display the window is on (Hz; 60 if SDL doesn't say), read again once a second (the window moved).
static double mirrorDisplayHz(double now)
{
    UnpacedSwap& s = unpacedSwap;
    if (s.displayRead < 0.0 || now - s.displayRead >= 1.0)
    {
        s.displayRead     = now;
        s.displayHz       = 60.0;
        SDL_Window*     w = static_cast<SDL_Window*>(VID_GetWindow());
        SDL_DisplayMode mode{};
        const int       display = w ? SDL_GetWindowDisplayIndex(w) : -1;
        if (display >= 0 && SDL_GetCurrentDisplayMode(display, &mode) == 0 && mode.refresh_rate > 0)
        {
            s.displayHz = mode.refresh_rate;
        }
    }
    // (vr_debug_mirror_vsync: the monitor it acts out.)
    return vr_debug_mirror_vsync.value > 0.f ? za::clamp(static_cast<double>(vr_debug_mirror_vsync.value), 10.0, 1000.0)
                                             : s.displayHz;
}

extern "C" int VR_DebugWindowUnfocused()
{
    return vr_debug_window_unfocused.value != 0.f ? 1 : 0;
}

extern "C" int VR_UnfocusedFullRate()
{
    return vr_window_unfocused_rate.value == 1.f ? 1 : 0;
}

// Android with VR running (the Quest's immersive app): the window is never shown, so no flat image is drawn into it
// nor presented (its post-process pass and eglSwapBuffers: a swap the system doesn't show can wait on its buffer
// queue, C4c); vr_android_window 1 keeps them (the flat-panel APK).
extern "C" int VR_NoWindow()
{
#ifdef __ANDROID__
    return headsetUp() && vr_android_window.value == 0.f ? 1 : 0;
#else
    return 0;
#endif
}

extern "C" int VR_SkipSwap()
{
    if (VR_NoWindow())
    {
        return 1;
    }
    // vr_mock_fast: a present waits for the display's refresh (vsync off or not: the compositor's pace in a window),
    // most of an unpaced frame. Present ten times a second: the window still shows the run.
    // In VR with the window unfocused: as focused, unless the driver caps a background window's presents, which must
    // not hold the headset's frames: then they are spaced wider than the cap (vr_mirrorcap.cpp).
    // vr_window_unfocused_rate 2: always thinned (mirrorUnfocusedHz); 1: as focused whatever the driver does.
    // In VR with the window focused, at most once each refresh of its display (vr_mirror_hz): a present the display
    // paces (a driver's forced vsync, the focused window's flip) never waits, as presents never outrun the monitor.
    UnpacedSwap& s = unpacedSwap;
    s.framesSince++;
    s.capHz          = 0.0;
    const double now = Sys_DoubleTime();
    debugClock.frameAt(now);
    double     interval = 0.0;
    int        frames   = 1; // the headset's frames each present takes at least (the focused mirror's cap)
    const bool behind   = headsetUp() && !VR_Unpaced() && windowUnfocused();
    switch (mirrorcap::frame(now, behind && vr_window_unfocused_rate.value == 0.f))
    {
        case mirrorcap::Pace::Skip:
            s.capHz = mirrorcap::presentHz();
            s.skipped++;
            return 1;
        case mirrorcap::Pace::Present:
            s.capHz       = mirrorcap::presentHz();
            s.lastPresent = now;
            s.framesSince = 0;
            return 0;
        case mirrorcap::Pace::Rule:
            break;
    }
    if (VR_Unpaced())
    {
        interval = 0.1;
    }
    else if (behind && vr_window_unfocused_rate.value == 2.f)
    {
        interval = 1.0 / mirrorUnfocusedHz;
        s.capHz  = mirrorUnfocusedHz;
    }
    else if (headsetUp() && vr_mirror_hz.value != 0.f)
    {
        s.capHz = vr_mirror_hz.value > 0.f ? static_cast<double>(vr_mirror_hz.value) : mirrorDisplayHz(now);
        // Counted in the runtime's display periods where it says them (the frames come one a period, the clock read
        // here jitters): the first whole number of them a refresh fits in (120 Hz on a 60 Hz monitor: every 2nd;
        // 72 or 90: every 2nd; 120 on 59: every 3rd, never a little faster than the monitor). Else by the clock.
        const double periodMs = profile::displayPeriodMs();
        if (periodMs > 0.0)
        {
            frames = za::max(1, static_cast<int>(za::ceil(1000.0 / s.capHz / periodMs - 0.01)));
        }
        else
        {
            interval = 1.0 / s.capHz;
        }
    }
    else
    {
        s.framesSince = 0;
        return 0;
    }
    if (now - s.lastPresent < interval || s.framesSince < frames)
    {
        s.skipped++;
        return 1;
    }
    s.lastPresent = now;
    s.framesSince = 0;
    return 0;
}

// While VR runs or the frames run unpaced (vr_mock_fast), the window's swap interval is 0: the runtime paces a
// headset's frames, nothing an unpaced test's, and a present must never wait for the desktop's vsync (vid_vsync, also
// set in the menu while VR runs, would make it; VID_ApplyVSync asks here). Returns 0 otherwise: vid_vsync's. (A driver
// forcing vsync keeps its own: vr_debug_clock and the OpenXR timing line say the interval the driver reports.)
extern "C" int VR_SwapIntervalOverride(int* interval)
{
    const bool unpaced = VR_Unpaced();
    if (!unpaced && !headsetUp())
    {
        return 0;
    }
    *interval = 0;
    return 1;
}

// vr_fpscap_test (fpscap, vrfps; archive/ROUND26.md): the Frame Rate Limit (host_maxfps) and V-Sync (vid_vsync) are the flat
// screen's only. With a headset up, for each headset rate 72/90/120 (vr_fixed_frames_rate, vr_mock_refresh),
// host_maxfps 30/60/0 and vid_vsync 0/1: the frame loop is uncapped (Host_GetFrameInterval 0, asked with vr_mock_fast
// 0: the runtime paces), the window's swap 0, the server on its fixed 72 Hz tick (host_netinterval 1/72), and over a
// second of the headset's frames (counted, its rate) the frames are 1/rate s each and the server ticks 72 times (±1).
// On a flat screen (-flatscreenmode) each limit caps the frames (1/limit s; 0 none), the swap is vid_vsync's and a
// limit of 72 or less runs a server frame with each frame (host_netinterval 0), as Ironwail. The cvars put back after.
// Verdict "fpscap_test: N passed, M failed". (Measured in the game's time: no wall clock.)
extern "C" int host_tickcount; // host.c (vr/iw/host_tick.c): every server tick run

namespace
{
constexpr float fpscapRates[]  = {72.f, 90.f, 120.f};
constexpr float fpscapLimits[] = {30.f, 60.f, 0.f};
constexpr float fpscapSyncs[]  = {0.f, 1.f};
constexpr int   fpscapCombos   = 3 * 3 * 2;
constexpr int   fpscapSettle   = 3; // frames after a change before the second measured

struct FpscapTest
{
    bool           on{false};
    int            combo{0};
    int            frame{0}; // of the combo's: fpscapSettle, then its rate's (a second)
    int            ticksAt{0};
    double         time{0.0}; // the measured frames' time
    float          was[5]{};  // host_maxfps, vid_vsync, vr_fixed_frames_rate, vr_mock_refresh, vr_mock_fast
    testkit::Tally tally;
};
FpscapTest fpscap; // seat-shared: one test of the host's frame loop

constexpr const char* fpscapName = "fpscap_test";

void fpscapSet(int combo)
{
    Cvar_SetValueQuick(&vr_fixed_frames_rate, fpscapRates[combo / 6]);
    Cvar_SetValueQuick(&vr_mock_refresh, fpscapRates[combo / 6]);
    Cvar_SetValueQuick(&host_maxfps, fpscapLimits[(combo / 2) % 3]);
    Cvar_SetValueQuick(&vid_vsync, fpscapSyncs[combo % 2]);
}

void fpscapRestore()
{
    Cvar_SetValueQuick(&host_maxfps, fpscap.was[0]);
    Cvar_SetValueQuick(&vid_vsync, fpscap.was[1]);
    Cvar_SetValueQuick(&vr_fixed_frames_rate, fpscap.was[2]);
    Cvar_SetValueQuick(&vr_mock_refresh, fpscap.was[3]);
    Cvar_SetValueQuick(&vr_mock_fast, fpscap.was[4]);
}

// The frame cap and the swap as the frame loop would have them now (vr_mock_fast 0: a paced headset's, put back).
void fpscapAsk(double& interval, int& swap, bool& override)
{
    const float fast = vr_mock_fast.value;
    Cvar_SetValueQuick(&vr_mock_fast, 0.f);
    interval = Host_GetFrameInterval();
    swap     = static_cast<int>(vid_vsync.value);
    override = VR_SwapIntervalOverride(&swap) != 0;
    Cvar_SetValueQuick(&vr_mock_fast, fast);
}

// Each frame (VR_HostFrameEnd) while the headset's part runs.
void fpscapTestFrame()
{
    if (!fpscap.on)
    {
        return;
    }
    testkit::Tally& t     = fpscap.tally;
    const float     rate  = fpscapRates[fpscap.combo / 6];
    const int       limit = static_cast<int>(fpscapLimits[(fpscap.combo / 2) % 3]);
    const int       sync  = static_cast<int>(fpscapSyncs[fpscap.combo % 2]);
    const int       n     = static_cast<int>(rate);
    if (fpscap.frame == fpscapSettle)
    {
        fpscap.ticksAt = host_tickcount;
        fpscap.time    = 0.0;
    }
    else if (fpscap.frame > fpscapSettle)
    {
        fpscap.time += host_rawframetime;
    }
    if (++fpscap.frame < fpscapSettle + 1 + n)
    {
        return;
    }
    char what[64]; // (its own copy: the checks' va() calls reuse va's buffers)
    q_snprintf(what, sizeof(what), "%g Hz, host_maxfps %d, vid_vsync %d", rate, limit, sync);
    double interval = 0.0;
    int    swap     = 0;
    bool   override = false;
    fpscapAsk(interval, swap, override);
    const int    ticks = host_tickcount - fpscap.ticksAt;
    const double frame = fpscap.time / n;
    t.check(headsetUp() && interval == 0.0, fpscapName, va("%s: the limit caps the frames (interval %.4f s)", what, interval));
    t.check(override && swap == 0, fpscapName, va("%s: the window waits for vsync (swap %d)", what, swap));
    t.check(za::fabs(host_netinterval - 1.0 / 72.0) < 1e-9,
            fpscapName,
            va("%s: the server not on its 72 Hz tick (host_netinterval %.5f)", what, host_netinterval));
    t.check(za::fabs(frame * rate - 1.0) < 0.01, fpscapName, va("%s: frames not the headset's (%.5f s)", what, frame));
    t.check(ticks >= 71 && ticks <= 73, fpscapName, va("%s: %d server ticks in a second of frames, not 72", what, ticks));
    t.check(host_maxfps.value == static_cast<float>(limit) && vid_vsync.value == static_cast<float>(sync),
            fpscapName,
            va("%s: the saved values changed (%g, %g)", what, host_maxfps.value, vid_vsync.value));
    Con_Printf("%s: %s: frame %.5f s (%.1f fps), %d ticks, interval %.4f, swap %d, netinterval %.5f\n",
               fpscapName,
               what,
               frame,
               frame > 0.0 ? 1.0 / frame : 0.0,
               ticks,
               interval,
               swap,
               host_netinterval);
    if (++fpscap.combo < fpscapCombos)
    {
        fpscap.frame = 0;
        fpscapSet(fpscap.combo);
        return;
    }
    fpscap.on = false;
    fpscapRestore();
    t.verdict(fpscapName);
}
} // namespace

static void fpscapTest_f()
{
    fpscap        = FpscapTest{};
    fpscap.was[0] = host_maxfps.value;
    fpscap.was[1] = vid_vsync.value;
    fpscap.was[2] = vr_fixed_frames_rate.value;
    fpscap.was[3] = vr_mock_refresh.value;
    fpscap.was[4] = vr_mock_fast.value;
    if (headsetUp())
    {
        fpscap.on = true;
        fpscapSet(0);
        return; // (fpscapTestFrame: each combination over a second of frames)
    }
    testkit::Tally& t = fpscap.tally;
    for (const float limit : fpscapLimits)
    {
        for (const float sync : fpscapSyncs)
        {
            Cvar_SetValueQuick(&host_maxfps, limit);
            Cvar_SetValueQuick(&vid_vsync, sync);
            double interval = 0.0;
            int    swap     = 0;
            bool   override = false;
            fpscapAsk(interval, swap, override);
            char what[64]; // (its own copy: the checks' va() calls reuse va's buffers)
            q_snprintf(what, sizeof(what), "flat screen, host_maxfps %g, vid_vsync %g", limit, sync);
            t.check(limit > 0.f ? za::fabs(interval - 1.0 / limit) < 1e-4 : interval == 0.0 || cls.state == ca_disconnected,
                    fpscapName,
                    va("%s: not the limit's cap (interval %.4f s)", what, interval));
            t.check(!override && swap == static_cast<int>(sync), fpscapName, va("%s: not vid_vsync's swap (%d)", what, swap));
            t.check(limit > 0.f && limit <= 72.f ? host_netinterval == 0.0 : za::fabs(host_netinterval - 1.0 / 72.0) < 1e-9,
                    fpscapName,
                    va("%s: the server's tick not Ironwail's (host_netinterval %.5f)", what, host_netinterval));
            Con_Printf("%s: %s: interval %.4f, swap %d, netinterval %.5f\n", fpscapName, what, interval, swap, host_netinterval);
        }
    }
    fpscapRestore();
    t.verdict(fpscapName);
}

// Each frame: the interval VR_SwapIntervalOverride says, set as it changes (VR starting or stopping, vr_mock_fast);
// vid_vsync's again once neither holds (a flat screen's untouched otherwise).
static void applySwapInterval()
{
    int       interval = 0;
    const int wanted   = VR_SwapIntervalOverride(&interval) ? interval : swapIntervalFlat;
    if (wanted != unpacedSwap.interval)
    {
        unpacedSwap.interval = wanted;
        plat::fullSpeedInBackground(headsetUp()); // (a covered window must not slow the headset's game)
        const int set    = wanted != swapIntervalFlat ? wanted
                                                      : CLAMP(-4, static_cast<int>(Cvar_VariableValue("vid_vsync")), 4);
        const int result = SDL_GL_SetSwapInterval(set);
        Con_DPrintf("swap interval %d (%s): %s, now %d\n",
                    set,
                    wanted != swapIntervalFlat ? "VR" : "vid_vsync",
                    result == 0 ? "set" : SDL_GetError(),
                    SDL_GL_GetSwapInterval());
    }
}

// vr_test_modal_answer 1 or 0: the next confirmation dialog (SCR_ModalMessage's, M_Confirm's) answered yes or no once
// it has shown for half a second (tests); asked each of its frames.
extern "C" int VR_TestModalAnswer()
{
    if (vr_test_modal_answer.value < 0.f)
    {
        modalAnswerSince = 0.0;
        return -1;
    }
    if (modalAnswerSince <= 0.0)
    {
        modalAnswerSince = Sys_DoubleTime();
        return -1;
    }
    if (Sys_DoubleTime() - modalAnswerSince < 0.5)
    {
        return -1;
    }
    const int answer = vr_test_modal_answer.value != 0.f ? 1 : 0;
    Cvar_SetValueQuick(&vr_test_modal_answer, -1.f);
    modalAnswerSince = 0.0;
    return answer;
}

extern "C" int VR_ModalMessageFrame()
{
    if (!VR_IsActive())
    {
        return 0;
    }

    // Keep the headset's frames going, showing the dialog, and the controllers' keys coming. Each is
    // a frame for the profiler too: else its GPU timer queries piled up (64 more at a time) for as
    // long as the dialog was up.
    VR_ProfileFrame();
    // And a frame of its own (host_framecount): what is made once a frame and kept for it (the particles' records, ropes'
    // and bent meshes' rings, uploaded into the frame's own GL_Upload space; the shadow maps, the AO's occluders) is made
    // again for it. Counted as the host frame's, every one of the dialog's frames drew the records uploaded before it
    // opened, from a buffer two frames later refilled with other data: garbage, in odd colours, flickering (NOTES.md
    // vrstart_2026-10-09_18-21-02; vr_debug_glstate prints such draws). SCR_ModalMessage counts one more after the last.
    ++host_framecount;
    // vr_test_modal_answer: the dialog answered by itself once it has shown for half a second (tests).
    if (const int answer = VR_TestModalAnswer(); answer >= 0)
    {
        const int key = answer ? K_ABUTTON : K_BBUTTON;
        Key_Event(key, true);
        Key_Event(key, false);
    }
    int shot = -1; // vr_test_dialog: this frame's eye images (0 the first, 1 the last)
    if (dialogTest.on)
    {
        const float t   = static_cast<float>(Sys_DoubleTime() - dialogTest.start);
        const float yaw = dialogTest.turn * t;
        Cmd_ExecuteString(va("vr_mock_look 0 %g", yaw), src_command); // read by VR_BeginFrame's tracking
        if (dialogTest.frames == 0)
        {
            shot = 0;
        }
        else if (!dialogTest.lastShot && t >= dialogTest.seconds - 0.3f)
        {
            shot                = 1;
            dialogTest.lastShot = true;
        }
        if (shot >= 0)
        {
            dialogTest.headYaw[shot] = yaw;
            Cvar_SetValueQuick(&vr_eyeshot, static_cast<float>(dialogTest.shot));
        }
        dialogTest.frames++;
    }
    hands::refresh(); // the head and hands from this frame's tracking (no host frame counted it): not stuck to the face
    VR_BeginFrame();
    scr_drawdialog = true;
    SCR_UpdateScreen();
    scr_drawdialog = false;
    if (shot >= 0)
    {
        dialogTest.eyeYaw[shot] = hands::current().eyeAngles[0][YAW];
    }
    return 1;
}

namespace
{
bool mapIndexStarted = false; // (VR_HostFrameEnd: the map index's fetch started)
}

extern "C" void VR_HostFrameEnd()
{
    fpscapTestFrame(); // vr_fpscap_test's headset part: a second of frames for each rate, limit and vsync (vrfps)
    // The external map index, fetched on a thread of its own (vr_mapindex.cpp): started after the first frame's
    // commands, so that the config's vr_maps_fetch and vr_maps_index_url are read (not on a dedicated server).
    if (!mapIndexStarted)
    {
        mapIndexStarted = true;
        qvr::mapindex::start();
        qvr::slipseer::start(); // Slipseer's listing (vr_slipseer.cpp): cached, read politely
        qvr::update::start();   // the update notice's check (vr_update.cpp): at most once an hour, never in test runs
    }
    qvr::mapindex::poll(); // the map index the fetch thread finished, taken here (vr_mapindex.cpp)
    qvr::slipseer::poll(); // Slipseer's entries into the index, its screenshot made a picture (vr_slipseer.cpp)
    qvr::update::poll();   // the update check's answer (vr_update.cpp)
    qvr::framewatch::step("end: map index, update");
    qvr::discord::frame(); // Discord Rich Presence: the game's state to its thread when it changed (vr_discord.cpp)
    qvr::framewatch::step("end: discord");
    qvr::obs::poll(); // OBS's recording state, and the menus' state to its thread (vr_obs.cpp)
    qvr::framewatch::step("end: obs");
    qvr::takes::frame(); // the takes: OBS's answers and events, pending moves (vr_takes.cpp)
    qvr::framewatch::step("end: takes");
    qvr::menu::runLaunchTestFrame(); // vr_runlaunch_test's steps (vr_menu_instances.inc)
    qvr::renderdoc::poll();          // the delayed RenderDoc capture (vr_renderdoc.cpp)
    qvr::framewatch::step("end: launch test, renderdoc");
    qvr::modelwatch::frame(); // vr_model_watch: a loaded model whose file changed read again (vr_modelwatch.cpp)
    qvr::framewatch::step("end: model watch");
    qvr::blender::frame(); // vr_blender_link: the Blender add-on's Show in Game (vr_blender.cpp)
    qvr::framewatch::step("end: blender link");
    qvr::armourstudio::frame(); // armour.txt read again when it changed (vr_armour_watch); the Armour Studio's sliders and subject
    qvr::framewatch::step("end: armour studio");
    qvr::humlook::studioFrame(); // the Texture Studio: its sliders laid into the recolours' table, its strokes (vr_humstudio.cpp)
    qvr::framewatch::step("end: texture studio");
    qvr::humlook::testFrame();      // vr_humlook_fadetest's steps (vr_humlook.cpp)
    qvr::splitupscale::testFrame(); // vr_split_upscale_test's steps (vr_splitupscale_test.cpp)
    qvr::ambshafts::testFrame();    // vr_amb_shafts_test: its steps (vr_amb_shafts.cpp)
    qvr::modelkeep::testFrame();    // vr_model_slot_test's steps (vr_modelkeep.cpp)
    qvr::grass::testFrame();        // vr_grass_test and vr_grass_scan: their steps (vr_grass.cpp)
    qvr::ambfx::testFrame();        // vr_amb_fx_test: its steps (vr_amb_fx.cpp)
    qvr::ambwebs::testFrame();      // vr_amb_webs_test's steps (vr_amb_webs.cpp)
    qvr::ambflies::testFrame();     // vr_amb_flies_test's steps (vr_amb_flies.cpp)
    qvr::seatobs::fixture().pushFrame(cls.signon == SIGNONS && cl.worldmodel
                                          ? cl.worldmodel->name
                                          : nullptr); // vr_push_float_test's steps (vr_pushfloat_test.cpp)
    qvr::magholstertest::testFrame();                 // vr_magholster_test's steps (vr_magholster_test.cpp)
    qvr::handreach::testFrame();                      // vr_hand_reach_test's steps (vr_handreach_test.cpp)
    qvr::climbdrawn::frame();                         // vr_climb_debug_drawn's log (vr_climbdrawn.cpp)
    qvr::ambmoss::testFrame();                        // vr_moss_test's steps (vr_amb_moss.cpp)
    qvr::treeboughs::testFrame();                     // vr_tree_test's steps (vr_treeboughs_test.cpp)
    qvr::savefx::testFrame();                         // vr_savefx_test's steps (vr_savefx.cpp)
    qvr::framewatch::step("end: test steps");
    qvr::burnfx::frame();      // burning grass, moss and cobwebs: sound, smoke, embers (vr_burnfx.cpp)
    qvr::dynamite::endFrame(); // retire props gone from every view
    qvr::burnfx::testFrame();  // vr_burnfx_test's steps (vr_burnfx_test.cpp)
    qvr::framewatch::step("end: burning, dynamite");
    qvr::mapinstall::poll(); // a map download or unpacking that finished, taken here (vr_mapinstall.cpp)
    qvr::framewatch::step("end: map install");
    qvr::configsave::poll(); // a Save Default's config write done on its job: told, tracked (vr_configsave.cpp)
    qvr::framewatch::step("end: config save");
    qvr::proposedefaults::frame(); // vr_propose_defaults's review file, once the menu pages are built (a few frames)
    qvr::framewatch::step("end: proposed defaults");
    qvr::mpdownload::poll(); // a server's map package: mounted or installed, then joined again (vr_mpdownload.cpp)
    qvr::relight::poll();    // the in-game relighting's light process: its progress, its result (vr_relight.cpp)
    qvr::framewatch::step("end: download, relight");
    qvr::ropeshadow::frame(); // vr_rope_shadow_test, _bench: their steps (vr_ropeshadow.cpp)
#ifndef QVR_DEDICATED
    qvr::seatobs::fixture().rope.frame(); // the climbable ropes' client-side tests, once the frame is drawn (vr_climbrope.cpp)
#endif
    qvr::prepare::frame(); // the installer's preparation run's steps (-prepare: vr_prepare.cpp)
    qvr::framewatch::step("end: ropes, prepare");
    qvr::gatepictures::frame(); // vr_gate_pictures: its copy of the game's progress (vr_gatepictures.cpp)
    qvr::framewatch::step("end: gate pictures");
    // The derived-data cache: a miss from now on is "in play" (vr_diskcache.cpp); the warm-up started, paused, resumed.
    qvr::diskcache::setInPlay(cls.state == ca_connected && cls.signon == SIGNONS && !scr_disabled_for_loading,
                              svstatus::local().mapOr(cl.mapname));
    qvr::framewatch::step("end: disk cache");
    qvr::warmup::frame();
    qvr::framewatch::step("end: warm-up");
    qvr::motion::hostFrameEnd();
    qvr::animrec::hostFrameEnd(); // the animation recorder's frame, its countdown, its preview's clock
    qvr::framewatch::step("end: recorders");
    VR_AllocationFrameEnd();
    qvr::framewatch::step("end: allocations");
    qvr::inputlag::frameEnd(); // vr_inputlag_test
    qvr::framewatch::step("end: input lag");
}

extern "C" double VR_HostFrameTime(double time)
{
    using namespace qvr;
    const double wall = motion::hostFrameTime(time);
    displayClock.wall = wall;
    // (The newest step known is the last frame's: this frame's display time comes with its xrWaitFrame, after this.
    // They add up to the display's time all the same: a dropped frame's long step comes a frame late, nothing is lost.)
    return vr_display_clock.value != 0.f && motion::displayClocked() && displayClock.step > 0.0 &&
                   displayClock.step <= displayClockLongest
               ? displayClock.step
               : wall;
}

extern "C" double VR_FixedClockStarts(void)
{
    return qvr::motion::fixedClockStarts();
}

double qvr::motion::wallFrameTime()
{
    return displayClock.wall;
}

extern "C" int VR_ServerFrameOverride(double* frametime)
{
    return qvr::motion::serverFrameOverride(*frametime);
}

namespace qvr
{
bool debugViewInGameImpl();
}
bool qvr::debugViewInGameImpl()
{
    return key_dest == key_game;
}

qvr::startmode::StartMode& qvr::startmode::current()
{
    return state->startMode;
}
