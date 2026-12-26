// vr_audio_cmds.cpp -- the spatial mixer's commands (vr_audio.cpp): vr_snd_info, the captures, the test plays,
// vr_snd_dump, the burst and the vr_snd_bench run.

#include <stdio.h>
#include <string.h>
#include "q_types.h"
#include <glm/vec3.hpp>
#include <glm/geometric.hpp>
#include "q_stdinc.h"
#include "sys.h"
#include "common.h"
#include "bspfile.h"
#include "mathlib.h"
#include "cmd.h"
#include "console.h"
#include "q_sound.h"
#include "client.h"
#include "gl_model.h"
#include "host.h"
#include "Zancle/Algorithm/Sort.hpp"
#include "Zancle/Container/Array.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Log10.hpp"
#include "Zancle/Math/Sin.hpp"
#include "vr_engine_sound.hpp"
#include "vr_geom.hpp"
#include "vr_audio.hpp"
#include "vr_audiobench.hpp"
#include "vr_audiosim.hpp"
#include "vr_jobs.hpp"
#include "vr_random.hpp"
#include "vr_stats.hpp"
#include "vr_steamaudio.hpp"
#include "vr_units.hpp"
#include "vr_audio_internal.hpp"
#include "cvars/vr_cvars_snd.hpp"
#include "tunables/vr_tunables_misc_s.hpp"
#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/String/String.hpp"
#include "vr_testkit.hpp"
#include "vr_strings.hpp"
#include "vr_api_content.h" // (vr_snd_hold_test: VR_SndOwns, VR_SndStopAll, VR_SndStarted)

#include "vr_platform.h" // (vr_snd_wav_check: a WAV laid against an unreadable page)

namespace qvr::audio
{
namespace
{
// The looping sounds this client plays on entities (its dynamic channels: a sample with a cue point), listed in `list`
// as " <entity>/<channel>:<sample>". What the player hears, whatever the server believes.
// `heard`: only those with a volume at the ear now (Quake's mixer) or a spatial voice with a gain, each with its
// volumes. `named`: only the samples with it in their name ("": all). `placed`: only those at their entity, which this
// client sees now.
int clientLoops(za::String& list, bool heard, const char* named, bool placed)
{
    constexpr float atEntity = 80.f; // units: a held weapon's box round its origin
    S_MixJoin();
    int n = 0;
    for (int i = NUM_AMBIENTS; i < NUM_AMBIENTS + MAX_DYNAMIC_CHANNELS; i++)
    {
        const channel_t& ch = snd_channels[i];
        if (!ch.sfx || !strstr(ch.sfx->name, named))
        {
            continue;
        }
        if (placed)
        {
            const entity_t* const e = detail::seenEntity(ch.entnum);
            if (!e || glm::distance(geom::vec(e->origin), geom::vec(ch.origin)) > atEntity)
            {
                list += va(" %d/%d:%s(not at its entity)", ch.entnum, ch.entchannel, ch.sfx->name);
                continue;
            }
        }
        const sfxcache_t* const sc = S_LoadSound(ch.sfx);
        if (sc && sc->loopstart >= 0 && (!heard || (VR_SndOwns(&ch) ? ch.mixgain > 0.f : ch.leftvol || ch.rightvol)))
        {
            n++;
            list += va(" %d/%d:%s", ch.entnum, ch.entchannel, ch.sfx->name);
            if (heard)
            {
                list += va("(%d,%d,%.2f)", ch.leftvol, ch.rightvol, ch.mixgain);
            }
        }
    }
    return n;
}

} // namespace

void reportLoops(testkit::Tally& tally)
{
    const char* what = Cmd_Argv(1);
    za::String  heard;
    const bool  placed = !ZA_STRCMP(what, "placecheck");
    const int playing = clientLoops(heard, placed || !ZA_STRCMP(what, "heardcheck"), Cmd_Argc() > 5 ? Cmd_Argv(5) : "", placed);
    if (!ZA_STRCMP(what, "client"))
    {
        Con_Printf("vr_snd_loops: this client plays %d loops%s\n", playing, heard.cStr());
        return;
    }
    const int  most  = Cmd_Argc() > 3 ? Q_atoi(Cmd_Argv(3)) : 0;
    const int  least = Cmd_Argc() > 4 ? Q_atoi(Cmd_Argv(4)) : 0;
    const bool ok    = tally.check(playing <= most && playing >= least);
    Con_Printf("sndloops %s: %s: this client plays %d loops (%d .. %d)%s\n",
               Cmd_Argc() > 2 ? Cmd_Argv(2) : "",
               ok ? "PASS" : "FAIL",
               playing,
               least,
               most,
               heard.cStr());
}
namespace detail
{

// ----------------------------------------------------------------------------
// Commands

void info_f()
{
    Con_Printf("Spatial audio (vr_snd_spatial %g): %s\n",
               vr_snd_spatial.value,
               running()  ? "on"
               : wanted() ? "wanted, not running"
                          : "off");
    Con_Printf("  Steam Audio: %s\n", steamaudio::status());
    if (!live)
    {
        return;
    }
    Live& L = *live;
    if (L.ok)
    {
        const Features f = featuresFromCvars();
        Con_Printf("  %d Hz, %d-sample frames; HRTF %s%s, voices %d of %d, mix %.3f ms a call\n",
                   L.rate,
                   L.frame,
                   f.hrtf ? "on" : "off",
                   L.mixer.customHrtf() ? " (SOFA)" : "",
                   L.voicesUsed,
                   static_cast<int>(vr_snd_voices.value),
                   L.mixMs);
        Con_Printf("  scene: %d triangles (%.1f ms to build), %d brush models (of %d seen); direct %.2f ms, reverb %.2f ms\n",
                   L.sim.sceneTriangles(),
                   L.sim.sceneBuildMs(),
                   L.sim.instanceCount(),
                   L.brushSeen,
                   L.sim.directMs(),
                   L.sim.reflectionsMs());
        if (const CarvedWorld::Stats& cs = L.carved.stats(); cs.changes > 0)
        {
            // (geomodaudio) the carved world's cells
            const Simulation::PartStats ps = L.sim.partStats();
            Con_Printf(
                "  carved world: %d of %d cells apart, %d parts (%d triangles); last change %d cells and %d base regions: %.2f ms "
                "here, %.1f + %.1f ms on the pool (%d triangles), %.2f ms to put in\n",
                cs.detached,
                cs.cells,
                ps.parts,
                ps.triangles,
                cs.lastCells,
                cs.lastRegions,
                cs.gatherMs,
                ps.makeMs,
                ps.buildMs,
                ps.builtTris,
                ps.applyMs);
        }
        if (L.haveReverb && L.reverb.type == IPL_REFLECTIONEFFECTTYPE_CONVOLUTION)
        {
            Con_Printf("  reverb: convolution, %d-sample response (%d channels) at %d Hz\n",
                       L.reverb.irSize,
                       L.reverb.numChannels,
                       L.rate / L.reverbDiv);
        }
        else if (L.haveReverb)
        {
            Con_Printf("  reverb: RT60 %.2f %.2f %.2f s (low, mid, high)\n",
                       L.reverb.reverbTimes[0],
                       L.reverb.reverbTimes[1],
                       L.reverb.reverbTimes[2]);
        }
    }
    Con_Printf(
        "  mix: limiter %s (ceiling %.1f dB, %.0f ms release), deepest %.1f dB since the last info; %lld samples "
        "over full scale, %lld clipped\n",
        vr_snd_limiter.value != 0.f ? "on" : "off (Quake's hard clip)",
        za::clamp(vr_snd_limiter_ceiling.value, -12.f, 0.f),
        za::clamp(vr_snd_limiter_release.value, 0.02f, 1.f) * 1000.f,
        L.bus.minGain > 0.f ? 20.f * za::log10(L.bus.minGain) : -200.f,
        L.bus.over,
        L.bus.clipped);
    L.bus.minGain = 1.f;
    Con_Printf("  game-time render (vr_timescale_wav, vr_snd_capture_game): %s, %.3f ms a call; WAV: %s\n",
               L.shadow.running ? (L.shadow.mixer.valid() ? "on, with its own voices" : "on, Quake's mix only") : "off",
               L.shadow.ms,
               L.wav.file ? L.wav.path.cStr() : "none");
    const mleaf_t* leaf = cl.worldmodel ? Mod_PointInLeaf(&L.listener.pos.x, cl.worldmodel) : nullptr;
    Con_Printf("  listener: %s at %.0f %.0f %.0f (leaf contents %d), speed %.0f units/s\n",
               L.head ? "the head" : "the view",
               L.listener.pos.x,
               L.listener.pos.y,
               L.listener.pos.z,
               leaf ? leaf->contents : 0,
               glm::length(L.listener.vel));
}

void startCapture(bool game)
{
    const char* cmd = game ? "vr_snd_capture_game" : "vr_snd_capture";
    if (!live || !shm)
    {
        Con_Printf("%s: no sound (-nosound?)\n", cmd);
        return;
    }
    if (Cmd_Argc() < 2)
    {
        Con_Printf(game ? "%s <seconds> [name]: the mix in the game's time (as at normal speed in slow motion; no music) to "
                          "<game>/sound_tests/capture_game_<name>.wav, and its levels\n"
                        : "%s <seconds> [name]: the final mix to <game>/sound_tests/capture_<name>.wav, and its levels\n",
                   cmd);
        return;
    }
    Capture& c = game ? live->gameCapture : live->capture;
    c.wanted   = static_cast<int>(za::clamp(Q_atof(Cmd_Argv(1)), 0.05f, 60.f) * static_cast<float>(shm->speed));
    c.name     = Cmd_Argc() > 2 ? Cmd_Argv(2) : "capture";
    c.left.clear();
    c.right.clear();
    c.left.reserve(c.wanted);
    c.right.reserve(c.wanted);
    c.busSeen    = 0;
    c.busPeak    = 0.f;
    c.busOver    = 0;
    c.outPeak    = 0.f;
    c.outClipped = 0;
    c.minGain    = 1.f;
    c.limited    = 0;
    c.running    = true;
    if (game)
    {
        live->gameBus.look = 0; // (fresh: nothing of an old mix in its delay)
    }
}

void capture_f()
{
    startCapture(false);
}

// (deepquest3) vr_snd_voice_starts_stats [reset]: the new spatial voices started per paint and those held back to a
// later paint (vr_snd_voice_starts)
void voiceStarts_f()
{
    if (!live)
    {
        return;
    }
    S_MixJoin(); // (the pool's mix writes these counters, VR_SndPaint: done first, S_MixKick)
    Live& L = *live;
    Con_Printf(
        "vr_snd_voice_starts %g: %lld paints, %lld new voices started (at most %d in one), %lld held back a paint "
        "(at most %d in one)\n",
        static_cast<double>(vr_snd_voice_starts.value),
        L.startsPaints,
        L.startsMade,
        L.startsMost,
        L.startsHeld,
        L.startsMostHeld);
    // (deepquest4) the longest held, and the paints' cost: the worst, and a voice's (us per voice per 1000 samples)
    const double rate = L.rate > 0 ? L.rate / 1000.0 : 1.0;
    Con_Printf(
        "  longest held %d samples (%.1f ms); %lld paints %.3f ms each, the worst %.3f ms (%d voices, %d "
        "samples), a voice %.2f us per 1000 samples; %lld on the main thread (%.3f ms each)\n",
        L.startsLongestWait,
        L.startsLongestWait / rate,
        L.paintCount,
        L.paintCount ? L.paintMsSum / static_cast<double>(L.paintCount) : 0.0,
        L.paintMost,
        L.paintMostVoices,
        L.paintMostSamples,
        L.paintVoiceSamples > 0.0 ? L.paintMsSum * 1e6 / L.paintVoiceSamples : 0.0,
        L.paintMain,
        L.paintMain ? L.paintMainMs / static_cast<double>(L.paintMain) : 0.0);
    if (Cmd_Argc() > 1 && !ZA_STRCMP(Cmd_Argv(1), "reset"))
    {
        L.startsPaints = L.startsMade = L.startsHeld = 0;
        L.startsMost = L.startsMostHeld = 0;
        L.startsLongestWait = L.paintMostVoices = L.paintMostSamples = 0;
        L.paintMost = L.paintMsSum = L.paintVoiceSamples = L.paintMainMs = 0.0;
        L.paintCount = L.paintMain = 0;
    }
}

// (gemrev4) vr_snd_hold_test: a new sound's voice held back (vr_snd_voice_starts: its channel silent in Quake's mixer
// meanwhile, VR_SndOwns) is let go when spatial audio lets go of every voice (releaseAll: spatial audio off, made
// again, the channels cleared), and a new sound in its slot starts with none of the old one's wait (VR_SndStarted). On
// a free dynamic channel, its state put back after. Ends on "vr_snd_hold_test: N passed, M failed".
void holdTest_f()
{
    constexpr const char* N = "vr_snd_hold_test";
    if (!live || !live->ok)
    {
        Con_Printf("%s: FAIL no spatial audio (run with sound)\n", N);
        testkit::verdict(N, 0, 1);
        return;
    }
    S_MixJoin();
    Live& L = *live;
    int   c = -1;
    for (int i = NUM_AMBIENTS; i < dynamicChannels && i < total_channels && c < 0; i++)
    {
        c = snd_channels[i].sfx || L.voiceOf[i] >= 0 ? -1 : i;
    }
    if (c < 0)
    {
        Con_Printf("%s: FAIL no free channel\n", N);
        testkit::verdict(N, 0, 1);
        return;
    }
    const bool     fresh = L.fresh[c], started = L.shadow.started[c];
    const int      startPos = L.shadow.startPos[c];
    testkit::Tally tally;
    const auto     check = [&](bool ok, const char* what)
    {
        tally.check(ok);
        Con_Printf("%s: %s %s\n", N, ok ? "PASS" : "FAIL", what);
    };
    channel_t* ch = &snd_channels[c];
    L.deferred[c] = 1;
    check(VR_SndOwns(ch) == 1, va("a held sound's channel %d is silent in Quake's mixer", c));
    VR_SndStopAll();
    check(VR_SndOwns(ch) == 0 && L.deferred[c] == 0, "every voice let go: the hold too, Quake's mixer has it again");
    L.deferred[c] = 2;
    VR_SndStarted(ch);
    check(L.deferred[c] == 0, "a new sound in the slot: none of the old one's wait");
    L.deferred[c]        = 0;
    L.fresh[c]           = fresh;
    L.shadow.started[c]  = started;
    L.shadow.startPos[c] = startPos;
    tally.verdict(N);
}

void captureGame_f()
{
    startCapture(true);
}

// Looping sounds in a ring round the listener (static sounds, till the map changes): a load for vr_profile.
void benchSpawn_f()
{
    if (!live || !shm || cls.state != ca_connected)
    {
        Con_Printf("vr_snd_bench_spawn: needs a map and sound\n");
        return;
    }
    const int   count   = Cmd_Argc() > 1 ? za::clamp(Q_atoi(Cmd_Argv(1)), 1, 128) : 32;
    const float radius  = Cmd_Argc() > 2 ? Q_atof(Cmd_Argv(2)) : 200.f;
    const char* names[] = {"ambience/fire1.wav", "ambience/hum1.wav", "ambience/drip1.wav", "ambience/comp1.wav"};
    for (int i = 0; i < count; i++)
    {
        sfx_t*      sfx = S_PrecacheSound(names[i % 4]);
        const float a   = static_cast<float>(i) * 2.399963f; // (the golden angle: spread round)
        const float r   = radius * (0.5f + 0.5f * static_cast<float>(i % 7) / 6.f);
        vec3_t      at{live->listener.pos.x + za::cos(a) * r,
                       live->listener.pos.y + za::sin(a) * r,
                       live->listener.pos.z + static_cast<float>(i % 3 - 1) * 24.f};
        S_StaticSound(sfx, at, 255.f, 1.f);
    }
    Con_Printf("vr_snd_bench_spawn: %d looping sounds within %.0f units\n", count, radius);
}

void sceneObj_f()
{
    if (!live || !live->sim.hasScene())
    {
        Con_Printf("vr_snd_scene_obj: no scene (spatial audio off, or no map)\n");
        return;
    }
    za::String base = za::String{com_gamedir} + "/sound_tests/scene";
    COM_CreatePath(base.data());
    live->sim.saveObj(base.cStr());
    Con_Printf("vr_snd_scene_obj: %s.obj (%d triangles)\n", base.cStr(), live->sim.sceneTriangles());
}

} // namespace detail

void playAt(sfx_t* sfx, const glm::vec3& at, float volume, float attenuation, int entity)
{
    vec3_t org{at.x, at.y, at.z};
    S_StartSound(entity, 0, sfx, org, volume, attenuation);
}

void playLocal(sfx_t* sfx, float volume)
{
    S_StartSound(cl.viewentity, -1, sfx, vec3_origin, volume, 1.f);
}

namespace detail
{

// A sound at a place (the world's, channel auto): vr_snd_play <sample> <x> <y> <z> [volume] [attenuation].
void play_f()
{
    if (Cmd_Argc() < 5 || cls.state != ca_connected)
    {
        Con_Printf("vr_snd_play <sample> <x> <y> <z> [volume] [attenuation]: a sound from that place (in a map)\n");
        return;
    }
    sfx_t*          sfx = S_PrecacheSound(Cmd_Argv(1));
    const glm::vec3 at{Q_atof(Cmd_Argv(2)), Q_atof(Cmd_Argv(3)), Q_atof(Cmd_Argv(4))};
    const float     volume      = Cmd_Argc() > 5 ? Q_atof(Cmd_Argv(5)) : 1.f;
    const float     attenuation = Cmd_Argc() > 6 ? Q_atof(Cmd_Argv(6)) : 1.f;
    playAt(sfx, at, volume, attenuation);
}

// A loaded sound as the mixers read it (vr_snd_dump <sample>): Quake's held samples and band-limited
// (vr_snd_fullband), each a WAV at the mix's rate in sound_tests/ (dump_<sample>_held.wav, _full.wav), at half volume.
void dump_f()
{
    if (Cmd_Argc() < 2 || !shm)
    {
        Con_Printf("vr_snd_dump <sample>: the sound's held samples and band-limited to sound_tests/\n");
        return;
    }
    sfx_t*            sfx = S_PrecacheSound(Cmd_Argv(1));
    const sfxcache_t* sc  = sfx ? S_LoadSound(sfx) : nullptr;
    if (!sc)
    {
        Con_Printf("vr_snd_dump: %s isn't loaded\n", Cmd_Argv(1));
        return;
    }
    const bool        full = sc->step != 0;
    za::Vector<short> limited(static_cast<za::SizeT>(sc->length));
    if (full)
    {
        VR_SndFullRun(sc, 0, sc->length, limited.data());
    }
    za::Vector<float> held(static_cast<za::SizeT>(sc->length)), copy(static_cast<za::SizeT>(sc->length));
    for (int i = 0; i < sc->length; i++)
    {
        // (both at the copy's scale, 1/S_FULLBAND_SCALE: its overshoot of a clipped sound not clipped in the file)
        held[i] = static_cast<float>(S_HeldAt(sc, i)) / S_FULLBAND_SCALE;
        copy[i] = full ? static_cast<float>(limited[i]) : held[i];
    }
    za::String name = Cmd_Argv(1);
    for (char& c : name)
    {
        c = c == '/' || c == '\\' || c == '.' ? '_' : c;
    }
    const za::String base = za::String{com_gamedir} + "/sound_tests/dump_" + name;
    COM_CreatePath((base + "_held.wav").data());
    writeWav16((base + "_held.wav").cStr(), held, held, shm->speed);
    writeWav16((base + "_full.wav").cStr(), copy, copy, shm->speed);
    Con_Printf("vr_snd_dump %s: %d samples at %d Hz, %d-bit, %s (%s_held.wav, _full.wav)\n",
               Cmd_Argv(1),
               sc->length,
               shm->speed,
               sc->width * 8,
               full ? "band-limited" : "at the mix's rate",
               base.cStr());
}

// A sound from a direction (vr_snd_play_dir <sample> <azimuth> [elevation] [metres] [volume] [attenuation]): degrees
// clockwise from where the listener faces (90 the right), up from level, at that distance (2 m) from the listener. For
// the left/right balance against the angle (archive/ROUND21.md, "HRTF balance").
void playDir_f()
{
    if (Cmd_Argc() < 3 || cls.state != ca_connected)
    {
        Con_Printf(
            "vr_snd_play_dir <sample> <azimuth> [elevation] [metres] [volume] [attenuation] [channel]: a sound from "
            "that direction (degrees, 90 the right) and distance (2 m); channel 1 a monster's gun (its gunfire "
            "layers)\n");
        return;
    }
    sfx_t*      sfx         = S_PrecacheSound(Cmd_Argv(1));
    const float a           = Q_atof(Cmd_Argv(2)) * 3.14159265f / 180.f;
    const float e           = (Cmd_Argc() > 3 ? Q_atof(Cmd_Argv(3)) : 0.f) * 3.14159265f / 180.f;
    const float distance    = (Cmd_Argc() > 4 ? Q_atof(Cmd_Argv(4)) : 2.f) * units::metresToUnits();
    const float volume      = Cmd_Argc() > 5 ? Q_atof(Cmd_Argv(5)) : 1.f;
    const float attenuation = Cmd_Argc() > 6 ? Q_atof(Cmd_Argv(6)) : 1.f;
    const int   channel     = Cmd_Argc() > 7 ? Q_atoi(Cmd_Argv(7)) : 0;
    // (spatial audio off, vr_snd_spatial 0: Quake's own listener)
    const glm::vec3 pos = live ? live->listener.pos : glm::vec3(listener_origin[0], listener_origin[1], listener_origin[2]);
    const glm::vec3 fwd   = live ? live->listener.fwd
                                 : glm::vec3(listener_forward[0], listener_forward[1], listener_forward[2]);
    const glm::vec3 right = live ? live->listener.right
                                 : glm::vec3(listener_right[0], listener_right[1], listener_right[2]);
    const glm::vec3 up    = live ? live->listener.up : glm::vec3(listener_up[0], listener_up[1], listener_up[2]);
    const glm::vec3 p     = pos + distance * (za::cos(e) * (za::cos(a) * fwd + za::sin(a) * right) + za::sin(e) * up);
    vec3_t          org{p.x, p.y, p.z};
    S_StartSound(-1, channel, sfx, org, volume, attenuation);
}

// A sound of the player's own (vr_snd_play_own <sample> [channel] [volume]): on his entity's channel (1, QC
// CHAN_WEAPON: from the main hand's muzzle in VR, its gunfire layers with it; 0 the middle of the head), as QC's
// sound() starts one. For his own gun's sound against the mix (archive/ROUND26.md, "muffled"; Debug > Sound).
void playOwn_f()
{
    if (Cmd_Argc() < 2 || cls.state != ca_connected || cl.viewentity <= 0)
    {
        Con_Printf(
            "vr_snd_play_own <sample> [channel] [volume]: a sound of yours, on your channel (1 your gun's, from its "
            "muzzle in VR)\n");
        return;
    }
    sfx_t*      sfx     = S_PrecacheSound(Cmd_Argv(1));
    const int   channel = Cmd_Argc() > 2 ? Q_atoi(Cmd_Argv(2)) : 1;
    const float volume  = Cmd_Argc() > 3 ? Q_atof(Cmd_Argv(3)) : 1.f;
    S_StartSound(cl.viewentity, channel, sfx, cl_entities[cl.viewentity].origin, volume, 1.f);
}

// vr_snd_hands_test <peek|1|0|done> [what]: your shotgun's latest sound (vr_snd_play_own weapons/guncock.wav 1, on
// your channel 1 as QC's sound() starts one) checked as played from the hand or not. `peek` (once a frame after the
// sound starts: a voice starts at the next paints, and the run's frames outpace them) notes whether it has a spatial
// voice now; 1 / 0 then checks that handOf finds its hand and a peek saw its voice (1), or neither (0: Quake's middle of
// the head), a line each, and clears the peeks; `done` the verdict line, "snd_hands_test: N passed, M failed".
// flatownsound: flat-screen play hears its own gun from the posed hand as VR does (vr_snd_flat_hands 1), as before
// with 0; VR the same either way. Misc/quakevr/snd_hands_test.sh runs it flat and in VR.
namespace
{
::qvr::testkit::Tally handsTally;

// The shotgun's channel vr_snd_play_own started on an entity's channel 1 (-1: none).
int handsTestChannel()
{
    int c = -1;
    for (int i = 0; i < total_channels; i++)
    {
        if (snd_channels[i].sfx && snd_channels[i].entnum > 0 && snd_channels[i].entchannel == 1 &&
            !ZA_STRCMP(snd_channels[i].sfx->name, "weapons/guncock.wav"))
        {
            c = i;
        }
    }
    return c;
}
} // namespace

void handsTest_f()
{
    const char* arg = Cmd_Argc() > 1 ? Cmd_Argv(1) : "";
    if (!ZA_STRCMP(arg, "done"))
    {
        handsTally.verdict("snd_hands_test");
        handsTally.reset();
        if (live)
        {
            live->handsTestSeen = false;
        }
        return;
    }
    if (Cmd_Argc() < 2 || !shm)
    {
        Con_Printf("vr_snd_hands_test <peek|1|0|done> [what]: your shotgun's latest sound from the hand (1) or not (0)\n");
        return;
    }
    const int c = handsTestChannel();
    if (!ZA_STRCMP(arg, "peek"))
    {
        if (!live)
        {
            return;
        }
        live->handsTestSeen = live->handsTestSeen || (c >= 0 && live->voiceOf[c] >= 0);
        return;
    }
    const bool  want = Q_atoi(arg) != 0;
    const char* what = Cmd_Argc() > 2 ? Cmd_Argv(2) : "";
    if (!handsTally.check(c >= 0, "snd_hands_test", "no shotgun sound on an entity's channel 1"))
    {
        return;
    }
    const channel_t* ch = &snd_channels[c];
    float            at[3];
    const int        hand   = VR_SndHandOf(ch, at);
    const bool       voiced = live && live->handsTestSeen;
    if (live)
    {
        live->handsTestSeen = false;
    }
    Con_Printf("snd_hands_test: %s: %s hand %d, %s\n", what, ch->sfx->name, hand, voiced ? "a spatial voice" : "not voiced");
    handsTally.check((hand >= 0) == want, "snd_hands_test", want ? "not from the hand" : "from the hand");
    handsTally.check(voiced == want, "snd_hands_test", want ? "no spatial voice" : "a spatial voice");
}

// Copies of a sound at once (vr_snd_burst <sample> [count] [distance] [spread] [volume]): ahead of the listener,
// spread round a circle, all started this frame as explosive boxes blowing up together are (Quake's S_StartSound
// offsets identical sounds started together a little). For the effects' bus's limiter (vr_snd_limiter).
void burst_f()
{
    if (cls.state != ca_connected || !live)
    {
        Con_Printf("vr_snd_burst <sample> [count] [distance] [spread] [volume]: copies of a sound at once, ahead of you\n");
        return;
    }
    const char*     name     = Cmd_Argc() > 1 ? Cmd_Argv(1) : "weapons/r_exp3.wav";
    const int       count    = Cmd_Argc() > 2 ? za::clamp(Q_atoi(Cmd_Argv(2)), 1, 32) : 5;
    const float     distance = Cmd_Argc() > 3 ? Q_atof(Cmd_Argv(3)) : 96.f;
    const float     spread   = Cmd_Argc() > 4 ? Q_atof(Cmd_Argv(4)) : 32.f;
    const float     volume   = Cmd_Argc() > 5 ? Q_atof(Cmd_Argv(5)) : 1.f;
    sfx_t*          sfx      = S_PrecacheSound(name);
    const Listener& l        = live->listener;
    for (int i = 0; i < count; i++)
    {
        const float a = static_cast<float>(i) * 2.399963f;
        const glm::vec3 p = l.pos + l.fwd * distance + l.right * (za::cos(a) * spread) + l.up * (za::sin(a) * spread * 0.5f);
        playAt(sfx, p, volume, 1.f, -1);
    }
}

void benchFinish()
{
    Live&     L = *live;
    BenchRun& b = L.bench;
    b.running   = false;
    bench::frame();
    bench::stop();
    const int       rate    = shm ? shm->speed : 44100;
    const long long samples = bench::samples();
    Con_Printf("vr_snd_bench %s: %d frames, %.1f s of sound, %.1f voices (the frames that painted, mean), %d workers\n",
               b.label.cStr(),
               bench::frames(),
               static_cast<double>(samples) / rate,
               bench::meanVoices(),
               jobs::workers());
    Con_Printf("  %-12s %7s %7s %7s %7s  %8s\n", "stage (ms)", "median", "p95", "p99", "max", "ms/s");
    za::String csvPath = za::String{com_gamedir} + "/sound_tests/bench.csv";
    COM_CreatePath(csvPath.data());
    FILE* csv = fopen(csvPath.cStr(), "ab");
    for (int st = 0; st < bench::Count; st++)
    {
        const bench::Stats x = bench::stats(st, rate);
        Con_Printf("  %-12s %7.3f %7.3f %7.3f %7.3f  %8.3f\n", bench::stageName(st), x.median, x.p95, x.p99, x.max, x.perSecond);
        if (csv)
        {
            fprintf(csv,
                    "%s,%s,%d,%.4f,%.4f,%.4f,%.4f,%.4f\n",
                    b.label.cStr(),
                    bench::stageName(st),
                    x.n,
                    x.median,
                    x.p95,
                    x.p99,
                    x.max,
                    x.perSecond);
        }
    }
    const auto runLine = [&](const char* name, za::Vector<float>& ms)
    {
        if (ms.empty())
        {
            Con_Printf("  sim %s: no runs\n", name);
            return;
        }
        za::quickSort(ms.begin(), ms.end());
        const int  n  = static_cast<int>(ms.size());
        const auto at = [&](double q)
        { return vrstats::quantileSorted(ms.data(), ms.size(), q, vrstats::Rank::Nearest); };
        Con_Printf("  sim %s (a worker): %d runs, median %.3f ms, p95 %.3f, max %.3f\n", name, n, at(0.5), at(0.95), ms[n - 1]);
        if (csv)
        {
            fprintf(csv, "%s,sim_%s,%d,%.4f,%.4f,%.4f,%.4f,0\n", b.label.cStr(), name, n, at(0.5), at(0.95), at(0.99), ms[n - 1]);
        }
    };
    runLine("direct", b.directMs);
    runLine("reflections", b.reflectionsMs);
    int loaded = 0;
    int bytes  = 0;
    S_SfxMemory(&loaded, &bytes);
    Con_Printf("  sounds: %d in the cache, %d KiB\n", loaded, bytes / 1024);
    if (csv)
    {
        fprintf(csv, "%s,memory_kib,%d,%d,0,0,0,0\n", b.label.cStr(), loaded, bytes / 1024);
        fclose(csv);
    }
}

// The bench's sounds (id's: never shipped, played from the game's own data).
constexpr const char* benchSounds[] =
    {"weapons/r_exp3.wav",   "weapons/rocket1i.wav", "weapons/guncock.wav", "weapons/grenade.wav", "weapons/spike2.wav",
     "weapons/sgun1.wav",    "weapons/lhit.wav",     "soldier/sight1.wav",  "soldier/pain1.wav",   "soldier/death1.wav",
     "dog/dattack1.wav",     "ogre/ogwake.wav",      "ogre/ogsawatk.wav",   "ogre/ogdrag.wav",     "knight/sword1.wav",
     "knight/khurt.wav",     "zombie/z_idle.wav",    "enforcer/enfire.wav", "wizard/wattack.wav",  "demon/dhit2.wav",
     "shambler/sattck1.wav", "player/pain1.wav"};
constexpr int benchSoundCount = static_cast<int>(sizeof benchSounds / sizeof benchSounds[0]);

void benchFrame()
{
    Live&     L = *live;
    BenchRun& b = L.bench;
    if (!b.running)
    {
        return;
    }
    bench::frame();
    const Simulation::Runs r = L.sim.runs();
    if (r.direct != b.runs.direct)
    {
        b.directMs.pushBack(static_cast<float>(r.directMs));
    }
    if (r.reflections != b.runs.reflections)
    {
        b.reflectionsMs.pushBack(static_cast<float>(r.reflectionsMs));
    }
    b.runs = r;
    if (realtime >= b.end)
    {
        benchFinish();
        return;
    }
    // The combat: a sound every 1 / shotsPerSecond, at random, 100-900 units away.
    const auto random = [&]() { return vrand::lcg01(b.rng); };
    while (b.shotsPerSecond > 0.f && realtime >= b.nextShot && cls.state == ca_connected)
    {
        b.nextShot += 1.0 / b.shotsPerSecond;
        sfx_t* sfx = S_PrecacheSound(
            benchSounds[za::min(benchSoundCount - 1, static_cast<int>(random() * benchSoundCount))]);
        const float a = random() * 6.2831853f;
        const float d = 100.f + random() * 800.f;
        playAt(sfx,
               glm::vec3{L.lastPos.x + za::cos(a) * d, L.lastPos.y + za::sin(a) * d, L.lastPos.z + (random() - 0.5f) * 128.f},
               1.f,
               1.f);
    }
}

void bench_f()
{
    if (!live || !shm)
    {
        Con_Printf("vr_snd_bench: needs sound\n");
        return;
    }
    if (Cmd_Argc() < 2)
    {
        Con_Printf(
            "vr_snd_bench <seconds> [label] [sounds a second] [orbit units/s]: each sound frame's time by stage "
            "(median, p95, p99), with a combat scene\n");
        return;
    }
    BenchRun&    b       = live->bench;
    const double seconds = za::clamp(static_cast<double>(Q_atof(Cmd_Argv(1))), 0.5, 600.0);
    b.running            = true;
    b.end                = realtime + seconds;
    b.label              = Cmd_Argc() > 2 ? Cmd_Argv(2) : "bench";
    b.shotsPerSecond     = Cmd_Argc() > 3 ? za::clamp(static_cast<float>(Q_atof(Cmd_Argv(3))), 0.f, 200.f) : 0.f;
    b.orbitSpeed         = Cmd_Argc() > 4 ? za::clamp(static_cast<float>(Q_atof(Cmd_Argv(4))), 0.f, 4000.f) : 0.f;
    b.orbitStart         = realtime;
    b.nextShot           = realtime;
    b.rng                = 12345u;
    b.runs               = live->sim.runs();
    b.directMs.clear();
    b.reflectionsMs.clear();
    bench::start(static_cast<int>(seconds * 1000.0));
    Con_Printf("vr_snd_bench %s: %.1f s\n", b.label.cStr(), seconds);
}

// ----------------------------------------------------------------------------
// The sound code's fixes after vkQuake, checked (archive/ROUND25.md, "vkQuake fixes")

namespace
{

// A WAV made byte by byte (little-endian), 8-bit mono 11025 Hz.
struct WavBytes
{
    unsigned char b[512]{};
    int           n{0};

    void id(const char* s)
    {
        for (int i = 0; i < 4; i++)
        {
            b[n++] = static_cast<unsigned char>(s[i]);
        }
    }
    void le32(int v)
    {
        for (int i = 0; i < 4; i++)
        {
            b[n++] = static_cast<unsigned char>((v >> (8 * i)) & 0xff);
        }
    }
    void le16(int v)
    {
        b[n++] = static_cast<unsigned char>(v & 0xff);
        b[n++] = static_cast<unsigned char>((v >> 8) & 0xff);
    }
    void riff()
    {
        id("RIFF");
        le32(0); // (finish)
        id("WAVE");
    }
    void fmt()
    {
        id("fmt ");
        le32(16);
        le16(1);     // PCM
        le16(1);     // mono
        le32(11025); // rate
        le32(11025); // bytes a second
        le16(1);     // block align
        le16(8);     // bits
    }
    void data(int samples)
    {
        id("data");
        le32(samples);
        for (int i = 0; i < samples; i++)
        {
            b[n++] = 128;
        }
        if (samples & 1)
        {
            b[n++] = 0;
        }
    }
    void cue(int loopStart)
    {
        id("cue ");
        le32(28);
        le32(1); // points
        le32(1); // id
        le32(0); // position
        id("data");
        le32(0); // chunk start
        le32(0); // block start
        le32(loopStart);
    }
    // Cool Edit's loop length: a LIST adtl holding a ltxt "mark".
    void listMark(int loopLength)
    {
        id("LIST");
        le32(24);
        id("adtl");
        id("ltxt");
        le32(12);
        le32(1);
        le32(loopLength);
        id("mark");
    }
    // A chunk of `payload` bytes (its header's length that too), the file ending with it.
    void shortChunk(const char* name, int payload)
    {
        id(name);
        le32(payload);
        for (int i = 0; i < payload; i++)
        {
            b[n++] = name[i % 4];
        }
    }
    void finish()
    {
        const int size = n - 8;
        for (int i = 0; i < 4; i++)
        {
            b[4 + i] = static_cast<unsigned char>((size >> (8 * i)) & 0xff);
        }
    }
};

// GetWavinfo on `wav` laid so it ends where an unreadable page starts: 0 parsed, 1 a read past the file faulted.
int wavinfoGuarded(unsigned char* pageEnd, const WavBytes& wav, wavinfo_t* info)
{
    unsigned char* at = pageEnd - wav.n;
    ZA_MEMCPY(at, wav.b, static_cast<za::SizeT>(wav.n));
    struct Parse
    {
        unsigned char* at;
        int            n;
        wavinfo_t*     info;
    };
    Parse            parse{at, wav.n, info};
    qvr::plat::Fault fault;
    return qvr::plat::guardedRun(
               [](void* p)
    {
        const Parse& w = *static_cast<Parse*>(p);
        *w.info        = GetWavinfo("vr_snd_wav_check", w.at, w.n);
    },
               &parse,
               fault)
               ? 0
               : 1;
}

// vr_snd_wrap_test's state between its steps: the static sounds before the jump.
struct WrapTest
{
    int                                   statics{0};
    za::Array<const sfx_t*, MAX_CHANNELS> sfx{};
    int                                   wraps{0};
};
WrapTest wrapTest;

} // namespace

// vr_snd_wav_check: vr_wav.cpp GetWavinfo on WAVs whose last chunk is too short for what is read of it (fmt, cue, LIST:
// vkQuake d235ab8c's crash), a good Cool Edit loop and a loop longer than the data (was Sys_Error), each against an
// unreadable page: a read past the file faults, caught. Ends on "vr_snd_wav_check: N passed, M failed".
void wavCheck_f()
{
    za::Array<unsigned char, 1024> mem{}; // (where there is no guard page: Linux, Android)
    unsigned char* const           guarded = qvr::plat::guardPageAlloc(mem.size());
#ifdef _WIN32
    if (!guarded)
    {
        Con_Printf("vr_snd_wav_check: FAIL no guard page\n");
        testkit::verdict("vr_snd_wav_check", 0, 1);
        return;
    }
#endif
    unsigned char* pageEnd = guarded ? guarded : mem.data() + mem.size();
    testkit::Tally tally;
    const auto     check = [&](const char* what, const WavBytes& wav, int samples, int loopStart, int width)
    {
        wavinfo_t  info{};
        const int  faulted = wavinfoGuarded(pageEnd, wav, &info);
        const bool ok      = !faulted && info.samples == samples && info.loopstart == loopStart && info.width == width;
        tally.check(ok);
        Con_Printf("vr_snd_wav_check: %s %s (%s; samples %d, loop %d, width %d)\n",
                   ok ? "PASS" : "FAIL",
                   what,
                   faulted ? "read past the file" : "in bounds",
                   info.samples,
                   info.loopstart,
                   info.width);
    };

    WavBytes good;
    good.riff();
    good.fmt();
    good.data(100);
    good.cue(10);
    good.listMark(50);
    good.finish();
    check("Cool Edit loop", good, 60, 10, 1);

    WavBytes odd;
    odd.riff();
    odd.fmt();
    odd.data(101);
    odd.cue(10);
    odd.finish();
    check("odd length data before a cue", odd, 101, 10, 1);

    WavBytes plain;
    plain.riff();
    plain.fmt();
    plain.data(63);
    plain.finish();
    check("unlooped after a loop", plain, 63, -1, 1);

    WavBytes shortList;
    shortList.riff();
    shortList.fmt();
    shortList.data(100);
    shortList.cue(10);
    shortList.shortChunk("LIST", 4);
    shortList.finish();
    check("short LIST chunk last", shortList, 100, 10, 1);

    WavBytes shortCue;
    shortCue.riff();
    shortCue.fmt();
    shortCue.data(100);
    shortCue.shortChunk("cue ", 4);
    shortCue.finish();
    check("short cue chunk last", shortCue, 100, -1, 1);

    WavBytes shortFmt;
    shortFmt.riff();
    shortFmt.data(100);
    shortFmt.shortChunk("fmt ", 4);
    shortFmt.finish();
    check("short fmt chunk last (not loaded)", shortFmt, 0, 0, 0);

    WavBytes longLoop;
    longLoop.riff();
    longLoop.fmt();
    longLoop.data(100);
    longLoop.cue(10);
    longLoop.listMark(500);
    longLoop.finish();
    check("loop past the data (played to its end)", longLoop, 100, 10, 1);

    qvr::plat::guardPageFree(guarded, mem.size());
    tally.verdict("vr_snd_wav_check");
}

// vr_snd_wrap_test [1|2]: the sample counter's wrap (snd_dma.c GetSoundtime, after ~6h45m: every sound was stopped, the
// static ones for good; vkQuake 03fa1ce8). 1 (on a map with static sounds): the counter jumped a buffer short of the
// wrap, the statics noted; the script waits for "sample counter wrapped" (vr_waitprint); 2: the same statics still
// play, the counter back near 0, the mix not stalled. Ends on "vr_snd_wrap_test: N passed, M failed".
void wrapTest_f()
{
    const int step = Cmd_Argc() > 1 ? Q_atoi(Cmd_Argv(1)) : 1;
    if (!shm || !shm->buffer)
    {
        Con_Printf("vr_snd_wrap_test: FAIL no sound (run with sound)\n");
        testkit::verdict("vr_snd_wrap_test", 0, 1);
        return;
    }
    S_MixJoin(); // (a read of the channels on the main thread: the pool's mix done first, S_MixKick)
    const int fullSamples = shm->samples / shm->channels;
    const int firstStatic = MAX_DYNAMIC_CHANNELS + NUM_AMBIENTS;
    if (step == 1)
    {
        wrapTest = WrapTest{};
        for (int i = firstStatic; i < total_channels; i++)
        {
            wrapTest.sfx[i] = snd_channels[i].sfx;
            wrapTest.statics += snd_channels[i].sfx ? 1 : 0;
        }
        wrapTest.wraps    = S_SoundTimeWraps();
        const int buffers = (0x40000000 - paintedtime) / fullSamples + 1;
        S_SoundTimeJump(buffers);
        Con_Printf("vr_snd_wrap_test: %d static sounds; the counter jumped %d buffers to %d\n",
                   wrapTest.statics,
                   buffers,
                   paintedtime);
        return;
    }
    testkit::Tally tally;
    const auto     check = [&](bool ok, const char* what)
    {
        tally.check(ok);
        Con_Printf("vr_snd_wrap_test: %s %s\n", ok ? "PASS" : "FAIL", what);
    };
    int still = 0;
    int bad   = 0;
    for (int i = firstStatic; i < total_channels; i++)
    {
        const channel_t& ch = snd_channels[i];
        if (!wrapTest.sfx[i])
        {
            continue;
        }
        // (still its sound, its end moved with the counter: one out of earshot is not painted, its end not renewed,
        // behind the counter until it is heard again and loops)
        if (ch.sfx == wrapTest.sfx[i] && ch.end - paintedtime < 0x10000000 && paintedtime - ch.end < 0x10000000)
        {
            still++;
        }
        else
        {
            bad++;
        }
    }
    Con_Printf("vr_snd_wrap_test: statics %d before, %d playing on (%d not); counter %d, soundtime %d, wraps %d\n",
               wrapTest.statics,
               still,
               bad,
               paintedtime,
               soundtime,
               S_SoundTimeWraps() - wrapTest.wraps);
    check(wrapTest.statics > 0, "the map has static sounds");
    check(S_SoundTimeWraps() > wrapTest.wraps, "the counter wrapped");
    check(paintedtime > 0 && paintedtime < 0x10000000, "the counter is back near 0");
    check(paintedtime >= soundtime && paintedtime - soundtime <= fullSamples,
          "the mix goes on (painted ahead of the device)");
    check(still == wrapTest.statics && bad == 0, "every static sound plays on");
    tally.verdict("vr_snd_wrap_test");
}

// vr_snd_mixcheck_test [fatal]: the checked reads of the channels (q_sound.h, development builds): a mix posted to the
// pool (S_MixKick), a deliberate read of snd_channels on the main thread without S_MixJoin counted by S_MixCheckAt with
// its line, the mix's own reads on a worker meanwhile not, a read after the join not. Needs sound and the thread pool
// (snd_mixasync 1). Ends on "vr_snd_mixcheck_test: N passed, M failed"; `fatal` then makes the read again uncounted:
// the game ends with the crash report naming this file and line (Sys_Error).
void mixCheckTest_f()
{
    constexpr const char* N = "vr_snd_mixcheck_test";
#ifdef QVR_RELEASE
    Con_Printf("%s: a release has no checked reads (development builds only)\n", N);
    testkit::verdict(N, 0, 0);
#else
    testkit::Tally tally;
    const auto     check = [&](bool ok, const char* what)
    {
        tally.check(ok);
        Con_Printf("%s: %s %s\n", N, ok ? "PASS" : "FAIL", what);
    };
    if (!shm || !shm->buffer)
    {
        check(false, "sound (run without -nosound)");
        tally.verdict(N);
        return;
    }
    S_MixJoin();
    MixCheckCount& c = mixCheckCount;
    c                = MixCheckCount{};
    c.counting       = true;
    S_MixKick(false);
    const bool posted = mixOnPool();
    check(posted, "a mix posted to the pool (S_MixKick; snd_mixasync 1, a worker)");
    Sys_Sleep(20); // (the mix runs on a worker meanwhile: its own reads go through the same checks)
    const int caughtBefore               = c.caught;
    const int line                       = __LINE__ + 1;
    const sfx_t* const volatile unjoined = snd_channels[0].sfx; // the deliberate unjoined read
    (void)unjoined;
    check(caughtBefore == 0, "the mix's own reads on the pool are not caught");
    check(c.caught == caughtBefore + 1 && c.line == line && c.file && strings::endsWith(c.file, "vr_audio_cmds.cpp"),
          va("the unjoined read on the main thread is caught, naming its place (%s:%d)",
             c.file ? COM_SkipPath(c.file) : "-",
             c.line));
    S_MixJoin();
    const sfx_t* const volatile joined = snd_channels[0].sfx;
    (void)joined;
    check(c.caught == caughtBefore + 1, "a read after S_MixJoin is not");
    c = MixCheckCount{};
    tally.verdict(N);
    if (Cmd_Argc() > 1 && !q_strcasecmp(Cmd_Argv(1), "fatal") && posted)
    {
        S_MixKick(false);
        Con_Printf("%s: the same read uncounted: the game ends with the crash report naming %s:%d\n",
                   N,
                   COM_SkipPath(__FILE__),
                   __LINE__ + 1);
        const sfx_t* const volatile fatal = snd_channels[0].sfx;
        (void)fatal;
        S_MixJoin(); // (not reached when the check works)
        Con_Printf("%s: FAIL the uncounted read did not end the game\n", N);
    }
#endif
}

namespace
{

// vr_snd_precache_test's state between its frames (the main thread's; vr_snd_precache_test's comment).
struct PrecacheTest
{
    bool   running{false};
    int    framesLeft{0};
    int    mixedFrames{0};   // frames whose precaches ran with the mix on the pool
    int    known{0};         // precaches of a loaded sound made with the mix on the pool
    int    knownJoined{0};   // ... that joined it (FAIL: the wait snd_precachenowait spares)
    int    knownChanged{0};  // ... that gave another sfx_t or moved its samples (FAIL)
    int    fresh{0};         // precaches of a sound not loaded yet, made with the mix on the pool
    int    freshUnjoined{0}; // ... that left the mix on the pool (FAIL: a new slot and a load need the join)
    int    mostPlaying{0};   // the most channels playing at a kick
    int    caughtBefore{0};  // S_MixCheckAt's count at the start
    sfx_t* freshSfx[16]{};   // the new sounds loaded so far: precached again every frame (loaded now: no join)
    int    freshCount{0};
    int    nextFresh{0}; // the next of precacheTestFresh to try (those loaded already skipped)
};
// seat-shared: one test of the one mix (the sound's table and the pool's mix are the process's)
PrecacheTest precacheTest;

// Sounds a vrfiringrange fight may not load (Quake's): every 8th frame the next not loaded yet (S_SoundLoaded) is
// precached new, at most 16 (a missing file is still a new slot and a load tried: it joins).
constexpr const char* precacheTestFresh[] =
    {"shambler/sattck1.wav",  "zombie/z_miss.wav",  "fish/bite.wav",        "dog/dsight.wav",
     "demon/djump.wav",       "blob/sight1.wav",    "enforcer/enfstop.wav", "shalrath/sight.wav",
     "boss1/out1.wav",        "zombie/z_shot1.wav", "dog/dattack1.wav",     "demon/dhit2.wav",
     "boss1/throw.wav",       "boss1/sight1.wav",   "boss2/sight.wav",      "oldone/idletp.wav",
     "ambience/thunder1.wav", "ambience/buzz1.wav", "ambience/drone6.wav",  "ambience/swamp1.wav",
     "ambience/windfly.wav",  "ambience/comp1.wav", "ambience/suck1.wav",   "doors/ddoor1.wav",
     "doors/basesec1.wav",    "plats/train1.wav",   "buttons/switch21.wav", "items/inv1.wav",
     "misc/power.wav"};

void precacheTestVerdict()
{
    constexpr const char* N = "vr_snd_precache_test";
    PrecacheTest&         t = precacheTest;
    t.running               = false;
    S_MixJoin();
    const int caught = mixCheckCount.caught - t.caughtBefore;
    mixCheckCount    = MixCheckCount{};
    Con_Printf(
        "%s: %d frames with the mix on the pool, %d channels playing at most; %d loaded sounds precached (%d "
        "joined), %d new (%d not joined)\n",
        N,
        t.mixedFrames,
        t.mostPlaying,
        t.known,
        t.knownJoined,
        t.fresh,
        t.freshUnjoined);
    testkit::Tally tally;
    const auto     check = [&](bool ok, const char* what)
    {
        tally.check(ok);
        Con_Printf("%s: %s %s\n", N, ok ? "PASS" : "FAIL", what);
    };
    check(t.mixedFrames > 0 && t.known > 0, "precaches of loaded sounds made while the mix ran on the pool");
    check(t.mostPlaying >= 32, va("a fight's voices playing meanwhile (%d channels at most, 32 wanted)", t.mostPlaying));
    check(t.knownJoined == 0, "a loaded sound's precache never waits for the mix (snd_precachenowait)");
    check(t.knownChanged == 0, "... and gives the same sfx_t, its samples where they were");
    check(t.fresh > 0 && t.freshUnjoined == 0, "a new sound's precache joins the mix first (a slot named, a load)");
    check(caught == 0,
          va("no read or write of the mixer's state caught on the main thread meanwhile (S_MixCheckAt: %d)", caught));
    tally.verdict(N);
}

} // namespace

// vr_snd_precache_test [frames]: the precaches that skip the mix's join (snd_dma.c S_PrecacheLoaded) under a fight. For
// `frames` kicks of the pool's mix (default 600), right after each (snd_dma.c S_MixKick: VR_SndPrecacheStress), with
// the mix painting on a worker: every sound of the map's list and the new ones loaded so far precached again (no join
// expected: the mix still on the pool, the same sfx_t and samples), then every 8th frame a sound not loaded yet (a
// join expected). The channels' checked reads count instead of ending the game meanwhile (S_MixCheckAt, development
// builds; also S_FindName's new slot): none expected. Run it with a fight (monsters spawned and woken meanwhile: their
// own precaches mid-game), sound on and snd_mixasync 1. Ends on "vr_snd_precache_test: N passed, M failed".
void precacheTest_f()
{
    if (!shm || !shm->buffer)
    {
        Con_Printf("vr_snd_precache_test: FAIL no sound (run with sound)\n");
        testkit::verdict("vr_snd_precache_test", 0, 1);
        return;
    }
    S_MixJoin();
    PrecacheTest& t = precacheTest;
    t               = PrecacheTest{};
    t.running       = true;
    t.framesLeft    = Cmd_Argc() > 1 ? za::clamp(Q_atoi(Cmd_Argv(1)), 1, 100000) : 600;
    mixCheckCount   = MixCheckCount{};
#ifndef QVR_RELEASE
    mixCheckCount.counting = true;
#endif
    Con_Printf("vr_snd_precache_test: %d frames\n", t.framesLeft);
}

} // namespace detail
} // namespace qvr::audio

// S_MixKick: a mix just posted to the pool, `playing` channels playing in it (vr_snd_precache_test's frame; else nothing).
extern "C" void VR_SndPrecacheStress(int playing)
{
    using namespace qvr::audio::detail;
    PrecacheTest& t = precacheTest;
    if (!t.running)
    {
        return;
    }
    t.mostPlaying = playing > t.mostPlaying ? playing : t.mostPlaying;
    if (mixOnPool())
    {
        ++t.mixedFrames;
        const auto again = [&](sfx_t* s)
        {
            const void* const samples = s ? Cache_Peek(&s->cache) : nullptr;
            if (!samples || !mixOnPool())
            {
                return; // (not loaded: it would join, rightly; or a join already ended this frame's test)
            }
            ++t.known;
            const sfx_t* const r = S_PrecacheGameSound(s->name);
            t.knownJoined += !mixOnPool();
            t.knownChanged += r != s || Cache_Peek(&s->cache) != samples;
        };
        for (int i = 1; i < MAX_SOUNDS; ++i)
        {
            again(cl.sound_precache[i]);
        }
        for (int i = 0; i < t.freshCount; ++i)
        {
            again(t.freshSfx[i]);
        }
        constexpr int freshTotal = static_cast<int>(sizeof(precacheTestFresh) / sizeof(precacheTestFresh[0]));
        while (t.nextFresh < freshTotal && S_SoundLoaded(precacheTestFresh[t.nextFresh]))
        {
            ++t.nextFresh; // (loaded already: the map's, the VR code's)
        }
        if (t.mixedFrames % 8 == 0 && t.nextFresh < freshTotal && t.freshCount < 16 && mixOnPool())
        {
            sfx_t* const s = S_PrecacheGameSound(precacheTestFresh[t.nextFresh++]);
            ++t.fresh;
            t.freshUnjoined += mixOnPool();
            t.freshSfx[t.freshCount++] = s;
        }
    }
    if (--t.framesLeft <= 0)
    {
        precacheTestVerdict();
    }
}
