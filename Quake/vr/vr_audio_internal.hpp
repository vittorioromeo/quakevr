#pragma once

// vr_audio_internal.hpp -- what vr_audio.cpp (see vr_audio.hpp) shares with its part vr_audio_io.cpp (derived and
// layered sounds, the band-limit tables, the full-band resampler). Internal: included by those two alone. What the
// part uses of the file's anonymous namespaces is audio::detail: its types here, its variables declared here and
// defined where they stood.

#include <glm/vec3.hpp>
#include "q_defs.h"
#include "bspfile.h"
#include "q_sound.h"
#include "gl_model.h"
#include "render.h"
#include "vr_audiosim.hpp"
#include "vr_audiocarve.hpp"
#include "vr_audio.hpp"
#include "vr_jobs.hpp"
#include "Zancle/Container/Array.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/String/String.hpp"
#include <stdio.h>

namespace qvr::audio::detail
{

// vr_audio.cpp: the jobs sites (their parallelFor calls: vr_jobs_sites)
extern jobs::Site audioTaps;


// The mixer's state (vr_audio.cpp; its commands: vr_audio_cmds.cpp).

inline constexpr int dynamicChannels = NUM_AMBIENTS + MAX_DYNAMIC_CHANNELS;

// Entity `ent` with its model, if the server sent it in the last message (else null: hidden, gone, out of sight).
[[nodiscard]] const entity_t* seenEntity(int ent);

// A channel following its entity (vr_snd_follow).
struct Follow
{
    bool active{false};
    bool loop{false};  // a loop: out of sight it stays where it was, and follows again once the entity is seen
    bool placed{true}; // its offset is known (a loop started on an entity out of sight: from its first sight)
    int  ent{0};
    const qmodel_t* model{nullptr};
    glm::vec3       offset{0.f};
    glm::vec3       last{0.f};
    glm::vec3       vel{0.f};
    double          time{0.0};
};

struct Candidate
{
    int   channel;
    float priority;
};

// A capture of the final mix (vr_snd_capture).
struct Capture
{
    bool              running{false};
    int               wanted{0};
    za::String        name;
    za::Vector<float> left, right;
    // The effects' sum (VR_SndBus): its loudest sample (dB of its full scale, where Quake clips it) and the samples
    // over it. The whole mix (VR_SndLimit): its loudest sample before the limiter (dB of the output's full scale), the
    // samples cut at full scale, and the limiter's deepest gain.
    int   busSeen{0};
    float busPeak{0.f};
    int   busOver{0};
    float outPeak{0.f};
    int   outClipped{0};
    float minGain{1.f};
    int   limited{0}; // samples the limiter took 0.5 dB or more off (gunbalance: how often it acts)
};

// The mix's limiter (S_PaintChannels: VR_SndBus, VR_SndLimit): Quake clips the sum of its effects hard at full scale
// (then halves it, for the music's headroom), so loud sounds piling up (explosive boxes blowing up together) crackle
// with the clipping. vr_snd_limiter 1: the effects keep what is over, and a look-ahead peak limiter on the whole mix
// brings it under vr_snd_limiter_ceiling. A sample under it passes unchanged; over it, the gain comes down smoothly
// over the look-ahead (min-hold, then a box average of the same length: the gain is never above what the sample needs
// when it comes out of the delay) and back up over the release.
struct BusLimiter
{
    static constexpr int          maxLook   = 512;
    static constexpr float        fullScale = 32767.f * 256.f; // (paintbuffer's units)
    int                           look{0};                     // samples of look-ahead (the delay, plus one)
    int                           rate{0};
    float                         releaseCoef{0.f};
    long long                     n{0};
    za::Array<float, maxLook>     delayL{}, delayR{};
    za::Array<float, maxLook>     box{}; // the held gains, for the average
    double                        boxSum{0.0};
    za::Array<float, maxLook>     dqGain{}; // the sliding minimum of the needed gains: a monotonic queue (a ring)
    za::Array<long long, maxLook> dqAt{};
    int                           dqFront{0};
    int                           dqCount{0};
    float                         gain{1.f};
    float                         minGain{1.f}; // the deepest since vr_snd_info last said
    long long                     clipped{0};   // samples the bus cut (each side), since the start
    long long                     over{0};      // samples over full scale coming in
};

// The game-time render's WAV for a recording (vr_timescale_wav; VR_SndShadow, VR_SndGameMix): written as it is made,
// 24-bit stereo, the sizes put in when it ends.
struct GameWav
{
    FILE*                     file{nullptr};
    za::String                path;
    long long                 frames{0};
    za::Vector<unsigned char> bytes; // (a chunk's, to write)
};

// The game-time render (VR_SndShadow; vr_timescale_wav's WAV, vr_snd_capture_game): the effects mixed a second time,
// at their normal speed on a clock of the game's time, beside the live mix (which slow motion plays slowed and lower,
// and stays so). Its own cursors in the channels' sounds, its own voices (a second mixer: the same HRTF, reverb and
// occlusion, rendering in the game's time), its own filters; the live channels and voices are only read. A sound
// whose live channel ended goes on here to its own end (the live mix's ran a little ahead).
struct ShadowChannel
{
    sfx_t* sfx{nullptr};
    int    pos{0};    // in the sound's cache (samples)
    int    voice{-1}; // the shadow mixer's voice playing it
    bool   done{true};
};

struct Shadow
{
    bool       running{false};
    Mixer      mixer;
    bool       tried{false};
    int        rate{0};
    int        frame{0};
    za::String sofa;
    int        quality{-1};
    int        reverbDiv{1}; // (the live one's: Mixer::setReverb)
    double     owed{0.0};    // game-time samples due (the output's samples times the time scale), the fraction kept
    za::Array<ShadowChannel, MAX_CHANNELS> channels{};
    za::Array<int, Mixer::maxVoices>       channelOf{};
    za::Array<bool, MAX_CHANNELS>     started{};  // a new sound on the channel (VR_SndStarted) since the last render
    za::Array<int, MAX_CHANNELS>      startPos{}; // its position then (Quake's start offset)
    za::Vector<float>                 mixL, mixR;
    za::Vector<float>                 carryL, carryR;
    int                               carryLen{0};
    AntiAlias                         antiAlias; // its voices' (before its own 11 kHz lowpass)
    za::Vector<portable_samplepair_t> buffer;
    za::Vector<portable_samplepair_t> held;       // its voices, kept out of its 11 kHz lowpass (vr_snd_fullband)
    za::Vector<float>                 revL, revR; // their reverb (renderVoices)
    double                            ms{0.0};    // a paint call's share of it, averaged
};

// vr_snd_bench: the scene it plays while it records (vr_audiobench.hpp has the recorder): combat's sounds started round
// the listener at random (a fixed seed), and the listener taken round a circle (each voice moving against it: Doppler).
struct BenchRun
{
    bool              running{false};
    double            end{0.0};
    double            nextShot{0.0};
    float             shotsPerSecond{0.f};
    float             orbitSpeed{0.f}; // units a second
    float             orbitRadius{96.f};
    double            orbitStart{0.0};
    unsigned          rng{1};
    za::String        label;
    Simulation::Runs  runs;
    za::Vector<float> directMs, reflectionsMs; // each simulation run's in the bench
};

// Where the simulation has a voice's sound (outOfSolid), for its place `at`.
struct SoundPlace
{
    unsigned  serial{0};
    double    time{-1.0};
    glm::vec3 at{0.f};
    glm::vec3 out{0.f};
};

struct Live
{
    Mixer       mixer;
    CarvedWorld carved; // (geomodaudio: before sim, so the sim, waiting for its parts' build, goes first)
    Simulation  sim;
    bool        tried{false};
    bool        ok{false};
    int         rate{0};
    int         frame{0};
    za::String  sofa;
    int         quality{-1};
    int         reverbDiv{1}; // the reverb's rate divisor its simulation and mixer were made with (reverbDivWanted)

    za::Array<int, MAX_CHANNELS> voiceOf{};
    bool handsTestSeen{false}; // (vr_snd_hands_test: a peek saw the shotgun's voice since its last check)
    za::Array<int, Mixer::maxVoices>          channelOf{};
    za::Array<unsigned, Mixer::maxVoices>     serial{};
    za::Array<unsigned, Mixer::maxVoices>     guessSerial{}; // (the voice's sound its first guess is for)
    za::Array<DirectResult, Mixer::maxVoices> guess{};       // occlusion before the simulation's first result
    za::Array<bool, MAX_CHANNELS>             fresh{};
    za::Array<bool, MAX_CHANNELS>             keep{};
    // (deepquest3, vr_snd_voice_starts) a new sound's voice held back: the paints it waited (silent meanwhile:
    // VR_SndOwns), this paint's, the paint's new voices in their order, and the counts (vr_snd_voice_starts_stats)
    za::Array<za::U8, MAX_CHANNELS> deferred{};
    za::Array<bool, MAX_CHANNELS>   deferNow{};
    za::Array<int, MAX_CHANNELS>    starts{};
    long long                       startsMade{0}, startsHeld{0}, startsPaints{0};
    int                             startsMost{0}, startsMostHeld{0};
    // (deepquest4, vr_snd_voice_starts_stats) a held voice's first held paint's time, the longest a voice was held
    // (samples), and the paints' cost: the worst paint (ms, its voices and samples), the sums for the cost of a voice
    // (ms over voices x samples), and the paints made on the main thread (not the pool's mix)
    za::Array<int, MAX_CHANNELS>                          heldSince{};
    int                                                   startsLongestWait{0};
    double                                                paintMost{0.0};
    int                                                   paintMostVoices{0}, paintMostSamples{0};
    double                                                paintMsSum{0.0}, paintVoiceSamples{0.0};
    long long                                             paintCount{0}, paintMain{0};
    double                                                paintMainMs{0.0};
    za::Array<Follow, dynamicChannels>                    follow{};
    za::Array<Candidate, MAX_CHANNELS>                    candidates{};
    za::Array<Simulation::Source, Simulation::maxSources> sources{};
    za::Array<SoundPlace, Mixer::maxVoices>               places{};
    int                                                   voicesUsed{0};
    int                                                   brushSeen{0};

    Listener  listener;
    bool      head{false}; // the listener is the headset's
    glm::vec3 lastPos{0.f};
    double    lastTime{0.0};

    int                       worldGen{-1};
    float                     worldUpm{0.f};
    bool                      worldNeeded{false};
    IPLReflectionEffectParams reverb{};
    bool                      haveReverb{false};
    IPLReflectionEffectParams reverbSecond{}; // the game-time render's (Shadow)
    bool                      haveReverbSecond{false};

    za::Vector<float> mixL, mixR;
    AntiAlias         antiAlias;            // the voices' (antiAliasWanted)
    za::Vector<portable_samplepair_t> held; // the voices, kept out of Quake's 11 kHz lowpass (vr_snd_fullband: VR_SndBypass)
    za::Vector<float>      revL, revR;      // their reverb (renderVoices)
    int                    heldLen{0};
    za::Array<float, 1024> carryL{}, carryR{};
    int                    carryStart{0};
    int                    carryLen{0};

    double     mixMs{0.0}; // the voices' render, averaged
    double     lastReport{0.0};
    Capture    capture;
    BusLimiter bus;
    Capture    gameCapture; // vr_snd_capture_game
    BusLimiter gameBus;     // the game-time mix's own limiter (its capture and WAV)
    GameWav    wav;
    Shadow     shadow; // the game-time render (the WAV's and vr_snd_capture_game's mix)
    BenchRun   bench;  // vr_snd_bench
};

extern Live* live;
bool         wanted();
bool         running();
bool         writeWav16(const char* path, const za::Vector<float>& l, const za::Vector<float>& r, int rate);

// vr_audio_cmds.cpp.
void info_f();
void voiceStarts_f(); // (deepquest3) vr_snd_voice_starts_stats [reset]
void holdTest_f();    // (gemrev4) vr_snd_hold_test
void startCapture(bool game);
void capture_f();
void captureGame_f();
void benchSpawn_f();
void sceneObj_f();
void play_f();
void dump_f();
void playDir_f();
void playOwn_f();
void handsTest_f(); // (flatownsound) vr_snd_hands_test
void burst_f();
void benchFinish();
void benchFrame();
void bench_f();
void wavCheck_f();
void wrapTest_f();
void mixCheckTest_f();
void precacheTest_f();

// vr_audio.cpp: the render's mix on the pool (VR_SndJobPost, not yet waited for), and S_MixCheckAt's failures
// (VR_SndMixRace) counted instead of ending the game while vr_snd_mixcheck_test counts them. The main thread's.
[[nodiscard]] bool mixOnPool();
struct MixCheckCount
{
    bool        counting{false};
    int         caught{0};
    const char* file{nullptr}; // the last one's reader
    int         line{0};
};
extern MixCheckCount mixCheckCount;

} // namespace qvr::audio::detail
