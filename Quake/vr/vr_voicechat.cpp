#include "vr_seat_observations.hpp"
#include "vr_world_probes.hpp"
#include "q_types.h"
#include "keys_seat.h"
#include "vr_hand.hpp"
#include <glm/vec3.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include "q_stdinc.h"
#include "q_limits.h"
#include "strl_fn.h"
#include "common.h"
#include "zone.h"
#include "mathlib.h"
#include "cvar.h"
#include "cmd.h"
#include "console.h"
#include "render.h"
#include "q_sound.h"
#include "client.h"
#include "keys.h"
#include "glquake.h"
#include "host.h"
#include "SDL_audio.h"
#include "SDL_error.h"
#include "SDL_stdinc.h"
#include "vr_client.hpp"
#include "vr_alloccount.h"
#include "vr_seat.hpp"
// vr_voicechat.cpp -- see vr_voicechat.hpp (the client: capture, encoding, sending, receiving, playing out, indicators;
// the server's relay: vr_voicerelay.cpp).

#include "vr_voicechat.hpp"
#include "vr_micbroker.hpp"
#include "vr_voice_wire.hpp"
#include "vr_voicenotes.hpp"
#include "cvars/vr_cvars_flat.hpp"
#include "cvars/vr_cvars_misc_n.hpp"
#include "cvars/vr_cvars_misc_v.hpp"
#include "vr_flatplay.hpp"
#include "vr_backend.hpp"
#include "vr_input.hpp"
#include "vr_hands.hpp"
#include "vr_jobs.hpp"
#include "vr_menu.hpp"
#include "vr_mpavatar.hpp"
#include "vr_protocol.hpp"
#include "vr_testkit.hpp"
#include "vr_text3d.hpp"
#include "vr_units.hpp"
#include "vr_api_core.h"
#include "vr_api_proto.h"
#include "vr_api_content.h"

#if defined(SDL_FRAMEWORK) || defined(NO_SDL_CONFIG)
    #include <SDL2/SDL.h>
#else
    #include "SDL.h"
#endif

#include "Zancle/Algorithm/Fill.hpp"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/IsFiniteBits.hpp"
#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Base/Memset.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strncmp.hpp"
#include "Zancle/Chrono/Clock.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Constants.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/Fmod.hpp"
#include "Zancle/Math/Log10.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Pow.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "Zancle/String/String.hpp"

#include "opus.h"
#include "rnnoise.h"

#include "vr_platform.h" // (comInitThread: the microphone opened on a worker)
#include <stdlib.h>

extern "C" void* VR_HeapMalloc(za::SizeT size);

namespace qvr::voicechat
{
namespace
{

constexpr int    blockSamples = 480; // RNNoise's 10 ms
constexpr double frameSeconds = 0.02;
constexpr int    outQueue     = 16;                 // frames waiting to go up (320 ms; older ones dropped)
constexpr int    jitterSlots  = 32;                 // a speaker's frames by sequence number
constexpr double lead         = 0.04;               // s decoded ahead of the mix's (or the clock's) read position
constexpr double jitterMin = 0.04, jitterMax = 0.2; // s of a spurt's start delay: 40 ms + 3 x the measured jitter
constexpr double spurtTimeout   = 0.12;             // s with nothing new: a spurt whose end marker was lost ends
constexpr int    maxConcealed   = 8;                // frames concealed in a row before the spurt is taken as ended
constexpr double idleStop       = 2.0;              // s silent before a speaker's sound channel is let go
constexpr double ringSeconds    = 2.0;              // the looping sound's length
constexpr double historySeconds = 1.0;              // the played samples kept for vr_voicechat_report
constexpr double historyKeep    = 30.0; // s the history is written after a vr_voicechat_report (the tests' reports)
constexpr za::SizeT catchUpMost = sampleRate / 10; // captured samples taken at most a frame (a hitch's older backlog dropped)
constexpr double talkingHold     = 0.25;           // s the indicator stays after the last frame heard
constexpr int    hangFrames      = 20;             // voice activation: frames sent on after the voice drops (0.4 s)
constexpr int    voiceEntChannel = 1000; // the voices' sound channel on the speaker's entity (none of the game's)
constexpr double meterLevelFloor = -50.0, meterLevelSpan = 30.0; // dBFS: denoise off, the level as a voice probability
// Automatic Gain (vr_voicechat_agc, voicemic2): a voice brought to about -18 dBFS RMS (Discord's and Windows' test
// level), boosted up to 24 dB (a quiet headset microphone at -40 dBFS), cut up to 12 dB, peaks kept under -1 dBFS.
constexpr float agcTargetDb  = -18.f;
constexpr int fecLossPercent = 5; // Opus's in-band FEC, for this much loss (0: off): at 10% Opus fell back to wideband
                                  // (8 kHz) at 24 kbit/s, at 5% it keeps the full band for the same bytes (voicemic2; the relay's copies cover the rest)
constexpr float agcMostBoostDb = 24.f, agcMostCutDb = -12.f;
constexpr float agcUpDbPerSecond = 6.f, agcDownDbPerSecond = 30.f;
constexpr float agcPeakCeiling = 0.89f;
constexpr float agcVoiced = 0.6f;  // RNNoise's voice probability a frame needs to move it (Noise Suppression on) ...
constexpr float agcGateDb = -50.f; // ... or its RMS (off)

[[nodiscard]] long long wallMs() // epoch milliseconds: compared across processes (za::Clock::now's epoch is unspecified)
{
    return za::Clock::nowUnixNanoseconds() / 1'000'000; // (system_clock's, truncated as duration_cast did)
}

// ---- Sending -------------------------------------------------------------------------------------------------------

struct Opened
{
    SDL_AudioDeviceID id = 0;
    za::String        error; // (the worker's SDL_GetError when it failed: SDL's error is per thread)
};

struct Capture
{
    SDL_AudioDeviceID    device = 0;
    jobs::Future<Opened> opening;
    jobs::Future<bool>   closing;
    double               retryAt   = 0.0;
    bool                 audioInit = false;
    bool                 noMicSaid = false;
    bool                 pttEver   = false; // push-to-talk pressed in this game: its microphone kept open
    za::String           openedWith; // vr_note_device when the open started (another microphone chosen: opened again)
    za::Vector<float>    pending;    // captured, not yet in a block (S16 scale)
    DenoiseState*        denoise = nullptr;
    OpusEncoder*         enc     = nullptr;
    float                frame[frameSamples]{};
    float                preroll[frameSamples]{};
    bool                 havePreRoll = false;
    int                  frameFill   = 0;
    float                frameVad    = 0.f;
    bool                 sending     = false;
    int                  hang        = 0;
    za::U16              seq         = 0;
    Frame                out[outQueue];
    Frame                again[maxFramesPerMessage]; // the last datagram's new frames, sent once more
    int                  againCount = 0;
    int                  outHead = 0, outCount = 0; // (a ring: the oldest at outHead)
    double               toneLast    = -1.0;
    double               tonePhase   = 0.0;
    long long            toneSamples = 0; // (vr_voicechat_test_tone -1's multi-tone signal: its sample count)
    float                agcDb = 0.f; // Automatic Gain's gain (dB, on top of Microphone Gain; kept while the game runs)
    float gainLast             = -1.f; // the last frame's whole gain (linear; -1 none yet): the next one ramps from it
    // counts (vr_voicechat_report)
    long long framesSent = 0, bytesSent = 0, framesDropped = 0, spurts = 0;
    bool      firstSaid = false;
    float     level     = 0.f; // the last frame's RMS (0..1)
};
// seat-shared: the PC's one microphone
Capture cap;
// seat-shared: the PC's one microphone
bool pttHeld = false;
// seat-shared: the PC's one microphone
bool pttByHand = false;

// What this client last told the server it hears (vr_voicechat_listen, tellListen): the speakers he muted, his voice
// chat off. Told again at each signon (the server forgets it with his slot) and on each change.
struct ListenSent
{
    bool     valid = false;
    unsigned muted = 0;
    bool     off   = false;
};
struct SeatVoiceListen // the seat's (seat::Part::VoiceListen; splitscreen phase 5)
{
    ListenSent listenSent;
};
seat::Seat& voiceSeat()
{
    return seat::current();
}
SeatVoiceListen& seatListen()
{
    return seat::part<SeatVoiceListen>(voiceSeat(), qvr::seat::Part::VoiceListen);
}

} // namespace
} // namespace qvr::voicechat
extern "C" int Key_StringToKeynum(const char* str); // keys.c
namespace qvr::voicechat
{
namespace
{

// Push-to-talk held: +vr_voicechat, the off hand at the mouth, or the Push-to-Talk key (vr_flat_key_voicechat: flat
// play owns it, VR reads it too) in the game.
[[nodiscard]] bool pttWanted()
{
    return pttHeld || (key_dest == key_game && flatplay::keyHeld(vr_flat_key_voicechat));
}

// The Voice Chat page's texts (playerLine, ownLine).
struct MenuText
{
    char players[MAX_SCOREBOARD][96]{};
    char own[96]{};
};
// seat-shared: the voice chat menu's (the menus: phase 9)
MenuText menuText;

// ---- Receiving -----------------------------------------------------------------------------------------------------

// The play-out's resampler, 48 kHz to the mix's rate (voicemic2): a Kaiser-windowed sinc, sincHalf taps each side,
// read from a table of sincPhases phases (interpolated between them). Linear interpolation, before it, lost 3 dB at
// 16 kHz and let each tone's image back in 15-30 dB down (a 16 kHz tone also heard at 12.1 kHz); this one is flat
// within 0.2 dB to 16 kHz with its images over 70 dB down (vr_voicechat_quality_check).
constexpr int    sincHalf      = 24;
constexpr int    sincPhases    = 256;
constexpr int    resampledMost = frameSamples * 4 + 8; // a frame's samples at the mix's rate at most (192 kHz)
constexpr double sincBeta      = 8.0;                  // Kaiser's beta (about 80 dB down)
constexpr double sincCutoff    = 0.92; // the passband's middle, of the lower rate's half (20.3 kHz at a 44.1 kHz mix)

struct SincTable
{
    float h[sincPhases + 1][2 * sincHalf]{};
    int   forRate = 0; // (the mix's rate it was made for)
};
// seat-shared: the mixer's (one rate)
SincTable sinc;

[[nodiscard]] double besselI0(double x)
{
    double sum = 1.0, term = 1.0;
    for (int k = 1; k < 32; k++)
    {
        term *= (x / (2.0 * k)) * (x / (2.0 * k));
        sum += term;
    }
    return sum;
}

// The table for 48 kHz to `outRate` (a cutoff under the lower rate's half), each phase's taps summing to 1.
void makeSinc(int outRate)
{
    const double fc     = sincCutoff * za::min(1.0, static_cast<double>(outRate) / sampleRate);
    const double i0Beta = besselI0(sincBeta);
    for (int p = 0; p <= sincPhases; p++)
    {
        double sum = 0.0;
        for (int j = 0; j < 2 * sincHalf; j++)
        {
            const double u = static_cast<double>(j - sincHalf + 1) - static_cast<double>(p) / sincPhases;
            const double x = za::piDouble * fc * u;
            const double s = ZA_MATH_FABS(x) < 1e-9 ? 1.0 : ZA_MATH_SIN(x) / x;
            const double r = u / sincHalf;
            const double w = ZA_MATH_FABS(r) >= 1.0 ? 0.0 : besselI0(sincBeta * ZA_MATH_SQRT(1.0 - r * r)) / i0Beta;
            sinc.h[p][j]   = static_cast<float>(fc * s * w);
            sum += sinc.h[p][j];
        }
        for (int j = 0; j < 2 * sincHalf; j++)
        {
            sinc.h[p][j] = static_cast<float>(sinc.h[p][j] / sum);
        }
    }
    sinc.forRate = outRate;
}

// 20 ms of 48 kHz samples (`pcm`, null: silence) resampled to `outRate` into `out` (its count returned: about
// frameSamples * outRate / sampleRate). `phase` and `tail` carry over from frame to frame (sincHalf samples late).
int resampleFrame(const float* pcm, int outRate, double& phase, float* tail, float* out, int outMost)
{
    if (sinc.forRate != outRate)
    {
        makeSinc(outRate);
    }
    float ext[2 * sincHalf + frameSamples];
    ZA_MEMCPY(ext, tail, sizeof(float) * 2 * sincHalf);
    for (int i = 0; i < frameSamples; i++)
    {
        ext[2 * sincHalf + i] = pcm ? pcm[i] : 0.f;
    }
    const double step = static_cast<double>(sampleRate) / outRate;
    int          n    = 0;
    // NOLINTNEXTLINE(bugprone-float-loop-counter): an accumulator (a phase/a schedule), not a count
    for (; phase < frameSamples && n < outMost; phase += step)
    {
        const double c  = phase + sincHalf;
        const int    i  = static_cast<int>(c);
        const double fp = (c - i) * sincPhases;
        const int    p  = za::min(static_cast<int>(fp), sincPhases - 1);
        const float  t  = static_cast<float>(fp - p);
        const float* x  = ext + i - sincHalf + 1;
        const float* h0 = sinc.h[p];
        const float* h1 = sinc.h[p + 1];
        float        y  = 0.f;
        for (int j = 0; j < 2 * sincHalf; j++)
        {
            y += x[j] * (h0[j] + (h1[j] - h0[j]) * t);
        }
        out[n++] = y;
    }
    phase -= frameSamples;
    ZA_MEMCPY(tail, ext + frameSamples, sizeof(float) * 2 * sincHalf);
    return n;
}

struct JitterSlot
{
    bool  has{false};
    Frame frame;
};

struct Speaker
{
    OpusDecoder* dec = nullptr;
    JitterSlot   jb[jitterSlots];
    bool         playing    = false;
    za::U16      nextSeq    = 0;
    int          concealRun = 0;
    // the frames given out by sequence number: 1 from their own data, 2 recovered or concealed (a copy of the first: a
    // duplicate; of the second: late)
    za::U16 doneSeq[jitterSlots]{};
    za::U8  doneHow[jitterSlots]{};
    int     stretch = 0, stretches = 0; // frames of concealment to put in before the next (a late frame: the delay up)
    double  lastArrival = -1.0;
    za::U16 prevSeq     = 0;   // the newest frame's sequence ...
    double  prevArrival = 0.0; // ... and when it came (the jitter estimate)
    double  jitter      = 0.0; // s, RFC 3550's estimate
    bool    haveTransit = false;
    double  startAt     = 0.0; // output samples (W): silence until here at a spurt's start (its jitter delay)
    // the looping sound (sound on) or the clock (off)
    sfx_t*    sfx           = nullptr;
    int       channel       = -1;
    double    t0            = 0.0; // realtime the clock's reader started at (no sound)
    long long wraps         = 0;
    int       lastPos       = 0;
    double    written       = 0.0; // W: output samples written (unwrapped)
    long long cleared       = 0;   // the ring zeroed up to here (unwrapped): what the mix has read (pump)
    double    resamplePhase = 0.0;
    float     tail[2 * sincHalf]{}; // the last frame's last samples (the resampler's taps reach back into it)
    double    idleSince  = -1.0;
    bool      active     = false; // a channel or the clock running
    double    lastHeard  = -1.0;
    double    lastVoiced = -1.0; // realtime his last frame with a voice arrived (muted or not: the Voice Chat page)
    bool      firstSaid  = false;
    // his settings (vr_voicechat_player_volume, vr_voicechat_mute): the slot's player's, kept through a rename, reset
    // when the slot empties (watchSlot) or you leave the game
    float             volume  = 1.f;
    bool              muted   = false;
    bool              present = false; // a player in the slot when last seen in the game (watchSlot)
    za::Vector<float> history;         // the played 48 kHz samples, a ring (historySeconds)
    za::SizeT         historyAt    = 0;
    long long         historyCount = 0;
    // counts
    long long received = 0, played = 0, concealed = 0, recovered = 0, late = 0, overflow = 0, skipped = 0,
              underruns = 0, restarts = 0, spurts = 0, dups = 0, stretched = 0;
};
// seat-shared: the voices played (the mixer's: phase 8)
Speaker speakers[MAX_SCOREBOARD];

// ---- Test Microphone and the Microphone picker (voicemic) ----------------------------------------------------------

constexpr int   loopSlot     = MAX_SCOREBOARD; // the playback's speaker "slot": played at the listener (cl.viewentity)
constexpr int   loopQueue    = 4;              // captured frames waiting to be played back at most (80 ms) ...
constexpr int   loopKeep     = 2;              // ... cut to this many before a play-out (the delay kept low)
constexpr float loopVolume   = 2.f;            // its sound's volume (VR_SndBus halves every sound: unity out)
constexpr float meterFloorDb = -60.f;          // the meter's empty end (dBFS); full is 0 dBFS
constexpr float meterRise = 0.6f, meterFall = 0.15f; // the meter's RMS smoothing a 20 ms frame, up and down
constexpr float peakFall = 0.9f;                     // the peak's fall a frame (x)

struct MicTest
{
    Speaker   loop; // the playback (emit's resampling and Volume; no decoder)
    float     queue[loopQueue][frameSamples]{};
    int       head = 0, count = 0;    // (a ring: the oldest at head)
    bool      primed = false;         // loopKeep frames waited for after running dry (no 20 ms gaps between each)
    float     rms = 0.f, peak = 0.f;  // smoothed, 0..1 (as sent: after Noise Suppression and Microphone Gain)
    bool      on     = false;         // running: its output started
    bool      held   = false;         // vr_voicechat_mic_check holds it on without the page shown
    long long looped = 0, played = 0; // frames captured into it, played out
    char      text[96]{};
};
// seat-shared: the PC's one microphone
MicTest micTest;

constexpr int devicesMost    = 32;
constexpr int deviceNameMost = 128;
struct Devices
{
    char     names[devicesMost][deviceNameMost]{}; // [0] "Default (system)", then SDL's capture devices in its order
    char     fresh[devicesMost][deviceNameMost]{}; // (scratch: the list read again, compared)
    int      count      = 0;
    unsigned generation = 0;
    double   readAt     = -1.0;
};
// seat-shared: the PC's capture devices
Devices               devices;
constexpr const char* defaultDeviceLabel = "Default (system)";

// Sequence `seq` given out (`how`: 1 its own data, 2 recovered or concealed), the next one due.
void advance(Speaker& sp, za::U8 how)
{
    sp.doneSeq[sp.nextSeq % jitterSlots] = sp.nextSeq;
    sp.doneHow[sp.nextSeq % jitterSlots] = how;
    sp.nextSeq++;
}
// seat-shared: the self-test's
bool clockOnly = false; // (the self-test: the play-out on the clock, no sound)

// The played samples' history (emit), written only while vr_voicechat_report is in use: realtime of its last report.
struct History
{
    double askedAt = -1.0;
};
// seat-shared: the voices played (the mixer's: phase 8)
History history;

[[nodiscard]] bool historyOn()
{
    return history.askedAt >= 0.0 && realtime - history.askedAt < historyKeep;
}

// (scratch: the frame's decoded samples, a captured block's)
struct Scratch
{
    float         pcm[frameSamples * 2]{};
    float         block[blockSamples]{};
    float         denoised[blockSamples]{};
    za::I16       capture[4096]{};
    unsigned char packet[maxFrameBytes]{};
    float         resampled[resampledMost]{}; // (a frame at the mix's rate)
};
// seat-shared: scratch
Scratch voicechatScratch;

// (the self-test's signals; the report's window)
struct SelftestScratch
{
    za::Vector<float> ref, out;
};
// seat-shared: the self-test's scratch
SelftestScratch selftestScratch;

[[nodiscard]] bool active()
{
    return cls.state == ca_connected && cls.signon == SIGNONS && cl.maxclients > 1 && !cls.demoplayback &&
           vr_voicechat.value != 0.f;
}

[[nodiscard]] bool testTone()
{
    return vr_voicechat_test_tone.value != 0.f;
}

// vr_voicechat_test_tone -1's test signal (voicemic2): these tones at once, each at 1/12 of vr_voicechat_test_level
// (the measurements' frequency response: Misc/quakevr/voicemic2_measure.sh, vr_voicechat_quality_check).
constexpr double multiTones[] = {100.0, 200.0, 400.0, 800.0, 1600.0, 3150.0, 5000.0, 6300.0, 8000.0, 10000.0, 12500.0, 16000.0};
constexpr int multiToneCount = static_cast<int>(sizeof(multiTones) / sizeof(multiTones[0]));

// Sample `n` (at sampleRate) of the multi-tone signal, -1..1 times `level`.
[[nodiscard]] float multiToneAt(long long n, float level)
{
    double sum = 0.0;
    for (int k = 0; k < multiToneCount; k++)
    {
        const double cycles = ZA_MATH_FMOD(static_cast<double>(n) * multiTones[k] / sampleRate, 1.0);
        sum += ZA_MATH_SIN(2.0 * za::piDouble * cycles + 0.7 * k);
    }
    return static_cast<float>(sum / multiToneCount) * level;
}

// ---- The microphone ------------------------------------------------------------------------------------------------

[[nodiscard]] bool deviceJobsBusy()
{
    return (cap.opening.valid() && !cap.opening.ready()) || (cap.closing.valid() && !cap.closing.ready());
}

void takeOpened()
{
    if (!cap.opening.valid() || !cap.opening.ready())
    {
        return;
    }
    const Opened o = cap.opening.get();
    if (o.id)
    {
        cap.device  = o.id;
        cap.retryAt = 0.0; // (the wait is a failed open's: one closed again, a level change, opens at once)
        Con_Printf("Voice chat: microphone open\n");
    }
    else if (!cap.noMicSaid)
    {
        cap.noMicSaid = true;
        Con_Printf("Voice chat: no microphone (%s)\n", o.error.cStr());
    }
}

void closeMic(bool wait)
{
    if (wait)
    {
        cap.opening.wait();
        takeOpened();
        cap.closing.wait();
    }
    if (!cap.device)
    {
        return;
    }
    const SDL_AudioDeviceID id = cap.device;
    cap.device                 = 0;
    if (wait)
    {
        micbroker::closeCapture(id);
        return;
    }
    cap.closing = jobs::async([id]()
    {
        micbroker::closeCapture(id);
        return true;
    });
}

void openMic()
{
    takeOpened();
    if (cap.device || cap.opening.valid() || deviceJobsBusy() || voicenotes::deviceBusy() || realtime < cap.retryAt)
    {
        return;
    }
    cap.retryAt = realtime + 30.0;
    if (COM_CheckParm("-nomic"))
    {
        if (!cap.noMicSaid)
        {
            cap.noMicSaid = true;
            Con_Printf("Voice chat: no microphone (-nomic)\n");
        }
        return;
    }
    if (!cap.audioInit)
    {
        if (SDL_InitSubSystem(SDL_INIT_AUDIO) < 0)
        {
            Con_Printf("Voice chat: no audio (%s)\n", SDL_GetError());
            return;
        }
        cap.audioInit = true;
    }
    const char* named = voicenotes::microphone(true);
    cap.openedWith    = za::String{vr_note_device.string};
    cap.opening       = jobs::async([name = za::String{named ? named : ""}]()
    {
        qvr::plat::comInitThread();
        SDL_AudioSpec want{}, have{};
        want.freq     = sampleRate;
        want.format   = AUDIO_S16SYS;
        want.channels = 1;
        want.samples  = blockSamples;
        Opened o;
#ifdef __ANDROID__
        // Android asks the player for the microphone the first time (RECORD_AUDIO, AndroidManifest.xml); SDL's
        // call waits for the answer, so it is asked here on the worker, never at the start or on the main thread.
        if (!SDL_AndroidRequestPermission("android.permission.RECORD_AUDIO"))
        {
            o.error = za::String{"microphone permission not granted"};
            return o;
        }
#endif
        // (no changes allowed: SDL converts to 48 kHz mono 16-bit, RNNoise's and Opus's own)
        o.id = micbroker::openCapture(name.empty() ? nullptr : name.cStr(), &want, &have, 0);
        if (o.id)
        {
            SDL_PauseAudioDevice(o.id, 0);
        }
        else
        {
            o.error = za::String{SDL_GetError()};
        }
        return o;
    });
}

// ---- Encoding ------------------------------------------------------------------------------------------------------

void queueFrame(const unsigned char* data, int len, za::U8 flags)
{
    if (cap.outCount == outQueue)
    {
        cap.outHead = (cap.outHead + 1) % outQueue;
        cap.outCount--;
        cap.framesDropped++;
    }
    Frame& f = cap.out[(cap.outHead + cap.outCount) % outQueue];
    f.seq    = cap.seq++;
    f.flags  = flags;
    f.len    = static_cast<za::U8>(za::clamp(len, 0, maxFrameBytes));
    if (len > 0)
    {
        ZA_MEMCPY(f.data, data, static_cast<za::SizeT>(f.len));
    }
    cap.outCount++;
    if (len > 0)
    {
        cap.framesSent++;
        cap.bytesSent += len;
    }
}

[[nodiscard]] bool ensureEncoder()
{
    if (!cap.enc)
    {
        int err = 0;
        cap.enc = opus_encoder_create(sampleRate, 1, OPUS_APPLICATION_VOIP, &err);
        if (!cap.enc)
        {
            Con_Printf("Voice chat: no Opus encoder (%s)\n", opus_strerror(err));
            return false;
        }
    }
    return true;
}

// A talk spurt starts: the encoder fresh, at the bitrate asked for.
void configureEncoder(OpusEncoder* enc, int bitrate, int lossPercent)
{
    opus_encoder_ctl(enc, OPUS_RESET_STATE);
    opus_encoder_ctl(enc, OPUS_SET_BITRATE(bitrate));
    opus_encoder_ctl(enc, OPUS_SET_SIGNAL(OPUS_SIGNAL_VOICE));
    opus_encoder_ctl(enc, OPUS_SET_COMPLEXITY(5));
    opus_encoder_ctl(enc, OPUS_SET_INBAND_FEC(lossPercent > 0 ? 1 : 0));
    opus_encoder_ctl(enc, OPUS_SET_PACKET_LOSS_PERC(lossPercent));
}

void startSpurt()
{
    configureEncoder(cap.enc, za::clamp(static_cast<int>(vr_voicechat_bitrate.value), 8000, 64000), fecLossPercent);
    cap.spurts++;
}

// Microphone Gain, from the capture's S16 scale to the codec's -1..1.
[[nodiscard]] float manualGain()
{
    return za::clamp(vr_voicechat_mic_gain.value, 0.f, 4.f) / 32768.f;
}

// Automatic Gain (vr_voicechat_agc, voicemic2): the gain (dB, on top of Microphone Gain) moved toward the one that
// brings a voiced frame's RMS (`rmsDb`, after Microphone Gain) to agcTargetDb, slowly up and faster down, held while
// nobody talks (a pause, a room's noise, never pumped up); then cut at once as far as the frame's `peak` needs to stay
// under agcPeakCeiling. Returns the frame's linear gain (with Microphone Gain's).
[[nodiscard]] float agcStep(float& agcDb, float rmsDb, float peak, bool voiced)
{
    if (voiced)
    {
        const float want = za::clamp(agcTargetDb - rmsDb, agcMostCutDb, agcMostBoostDb);
        const float most = static_cast<float>(frameSeconds) * (want > agcDb ? agcUpDbPerSecond : agcDownDbPerSecond);
        agcDb += za::clamp(want - agcDb, -most, most);
    }
    float g = za::pow(10.f, agcDb / 20.f);
    if (peak * g > agcPeakCeiling)
    {
        g     = agcPeakCeiling / peak;
        agcDb = za::min(agcDb, 20.f * za::log10(g));
    }
    return g;
}

// The frame (S16 scale) to the codec's -1..1 in place: Microphone Gain, then Automatic Gain when on (not on the test
// tone: its level is the tests'), ramped from the last frame's gain across the frame (no step heard).
void gainFrame(float* pcm)
{
    const float manual = manualGain();
    float       g      = manual;
    if (vr_voicechat_agc.value != 0.f && !testTone())
    {
        double sum  = 0.0;
        float  peak = 0.f;
        for (int i = 0; i < frameSamples; i++)
        {
            sum += static_cast<double>(pcm[i]) * pcm[i];
            peak = za::max(peak, ZA_MATH_FABSF(pcm[i]));
        }
        const float rms    = static_cast<float>(ZA_MATH_SQRT(sum / frameSamples)) * manual;
        const float rmsDb  = 20.f * za::log10(za::max(rms, 1e-6f));
        const bool  voiced = vr_voicechat_denoise.value != 0.f ? cap.frameVad >= agcVoiced : rmsDb > agcGateDb;
        g                  = manual * agcStep(cap.agcDb, rmsDb, peak * manual, voiced);
    }
    const float from = cap.gainLast < 0.f ? g : cap.gainLast;
    for (int i = 0; i < frameSamples; i++)
    {
        const float gi = from + (g - from) * static_cast<float>(i + 1) / frameSamples;
        pcm[i]         = za::clamp(pcm[i] * gi, -1.f, 1.f);
    }
    cap.gainLast = g;
}

void encodeFrame(const float* pcm, za::U8 flags)
{
    const int len = opus_encode_float(cap.enc, pcm, frameSamples, voicechatScratch.packet, maxFrameBytes);
    if (len > 0)
    {
        queueFrame(voicechatScratch.packet, len, flags);
        if (!cap.firstSaid && (flags & flagSpurtStart))
        {
            cap.firstSaid = true;
            Con_Printf("mp_voice_tx: t=%lld seq=%d\n", wallMs(), static_cast<int>(cap.seq) - 1);
        }
    }
}

// Test Microphone: a captured frame as it would be sent (gained: gainFrame), into the playback's queue and the meter.
void loopFrame(const float* pcm)
{
    if (micTest.count == loopQueue)
    {
        micTest.head = (micTest.head + 1) % loopQueue;
        micTest.count--;
    }
    float* out  = micTest.queue[(micTest.head + micTest.count) % loopQueue];
    double sum  = 0.0;
    float  peak = 0.f;
    for (int i = 0; i < frameSamples; i++)
    {
        out[i] = pcm[i];
        sum += static_cast<double>(out[i]) * out[i];
        peak = za::max(peak, ZA_MATH_FABSF(out[i]));
    }
    micTest.count++;
    micTest.looped++;
    // (fast up, slower down: a word's onset shown at once, the bar falling over about 0.3 s)
    const float rms = static_cast<float>(ZA_MATH_SQRT(sum / frameSamples));
    micTest.rms += (rms - micTest.rms) * (rms > micTest.rms ? meterRise : meterFall);
    micTest.peak = za::max(peak, micTest.peak * peakFall);
}

// A whole 20 ms frame captured (denoised): gained, sent or not (only in a multiplayer game), and Test Microphone's.
void frameDone()
{
    gainFrame(cap.frame);
    if (micTest.on)
    {
        loopFrame(cap.frame);
    }
    const bool vadMode = vr_voicechat_mode.value != 0.f;
    const bool sendOn  = active(); // (Test Microphone alone, out of a multiplayer game: nothing sent)
    bool       want    = sendOn && pttWanted();
    if (vadMode)
    {
        if (cap.frameVad >= vr_voicechat_vad.value)
        {
            cap.hang = hangFrames;
        }
        else if (cap.hang > 0)
        {
            cap.hang--;
        }
        want = sendOn && (want || cap.hang > 0);
    }
    if (want && ensureEncoder())
    {
        if (!cap.sending)
        {
            startSpurt();
            if (vadMode && cap.havePreRoll)
            {
                encodeFrame(cap.preroll, flagSpurtStart); // (the voice's onset, from the frame before)
                encodeFrame(cap.frame, 0);
            }
            else
            {
                encodeFrame(cap.frame, flagSpurtStart);
            }
            cap.sending = true;
        }
        else
        {
            encodeFrame(cap.frame, 0);
        }
    }
    else if (cap.sending)
    {
        queueFrame(nullptr, 0, flagSpurtEnd); // (the end marker: no data)
        cap.sending = false;
    }
    ZA_MEMCPY(cap.preroll, cap.frame, sizeof(cap.frame));
    cap.havePreRoll = true;
    cap.frameFill   = 0;
    cap.frameVad    = 0.f;
}

// A 10 ms block captured: denoised (its voice probability), into the frame.
void block(const float* in)
{
    const bool   needed = pttWanted() || cap.sending || vr_voicechat_mode.value != 0.f || micTest.on;
    float        vad    = 0.f;
    const float* use    = in;
    if (needed && vr_voicechat_denoise.value != 0.f)
    {
        if (!cap.denoise)
        {
            cap.denoise = rnnoise_create(nullptr);
        }
        if (cap.denoise)
        {
            vad = rnnoise_process_frame(cap.denoise, voicechatScratch.denoised, in);
            use = voicechatScratch.denoised;
        }
    }
    double sum = 0.0;
    for (int i = 0; i < blockSamples; i++)
    {
        sum += static_cast<double>(in[i]) * in[i];
    }
    const double rms = ZA_MATH_SQRT(sum / blockSamples) / 32768.0;
    cap.level        = static_cast<float>(rms);
    if (use == in)
    {
        const double db = 20.0 * ZA_MATH_LOG10(za::max(rms, 1e-6));
        vad             = static_cast<float>(za::clamp((db - meterLevelFloor) / meterLevelSpan, 0.0, 1.0));
    }
    ZA_MEMCPY(cap.frame + cap.frameFill, use, sizeof(float) * blockSamples);
    cap.frameFill += blockSamples;
    cap.frameVad = za::max(cap.frameVad, vad);
    if (cap.frameFill == frameSamples)
    {
        frameDone();
    }
}

// Where a frame's capture starts in `pending` samples waiting: the newest catchUpMost.
[[nodiscard]] za::SizeT catchUpFrom(za::SizeT pending)
{
    return pending > catchUpMost ? pending - catchUpMost : 0;
}

void captureFrame()
{
    const bool sendOn = active();
    if (!sendOn && !micTest.on)
    {
        takeOpened(); // (an open still in flight when voice chat went off: taken, so it is closed here and not left recording)
        if (cap.device || cap.sending)
        {
            closeMic(false);
            cap.sending = false;
        }
        cap.pending.clear();
        cap.pttEver  = false;
        cap.toneLast = -1.0;
        cap.outCount = 0;
        return;
    }
    if (!sendOn)
    {
        cap.pttEver  = false; // (Test Microphone alone: nothing sent, nothing kept for push-to-talk)
        cap.outCount = 0;
    }
    const bool vadMode = sendOn && vr_voicechat_mode.value != 0.f;
    if (testTone())
    {
        // (the test hook: a tone in place of the microphone, as many samples as the time since the last frame)
        if (cap.toneLast < 0.0)
        {
            cap.toneLast = realtime;
        }
        const int n = za::clamp(static_cast<int>((realtime - cap.toneLast) * sampleRate), 0, sampleRate / 10);
        cap.toneLast += static_cast<double>(n) / sampleRate;
        const double step = 2.0 * za::piDouble * vr_voicechat_test_tone.value / sampleRate;
        const float  amp  = za::clamp(vr_voicechat_test_level.value, 0.f, 1.f) * 32767.f;
        for (int i = 0; i < n; i++)
        {
            if (vr_voicechat_test_tone.value < 0.f)
            {
                cap.pending.emplaceBack(
                    32767.f * multiToneAt(cap.toneSamples++, za::clamp(vr_voicechat_test_level.value, 0.f, 1.f)));
                continue;
            }
            cap.pending.emplaceBack(amp * static_cast<float>(ZA_MATH_SIN(cap.tonePhase)));
            cap.tonePhase = ZA_MATH_FMOD(cap.tonePhase + step, 2.0 * za::piDouble);
        }
    }
    else
    {
        cap.toneLast = -1.0;
        if (cap.device && ZA_STRCMP(cap.openedWith.cStr(), vr_note_device.string) != 0)
        {
            closeMic(false); // (another microphone chosen: opened again, at once, its failure said again)
            cap.retryAt   = 0.0;
            cap.noMicSaid = false;
        }
        const bool ptt = sendOn && pttWanted();
        if (micTest.on || vadMode || (sendOn && cap.pttEver) || ptt)
        {
            cap.pttEver = cap.pttEver || ptt;
            openMic();
        }
        else if (cap.device)
        {
            closeMic(false); // (Test Microphone over and push-to-talk not pressed in this game: not left open)
        }
        if (cap.device)
        {
            for (Uint32 got;
                 (got = SDL_DequeueAudio(cap.device, voicechatScratch.capture, sizeof(voicechatScratch.capture))) > 0;)
            {
                const int n = static_cast<int>(got / sizeof(za::I16));
                for (int i = 0; i < n; i++)
                {
                    cap.pending.emplaceBack(static_cast<float>(voicechatScratch.capture[i]));
                }
            }
        }
        else if (cap.sending)
        {
            queueFrame(nullptr, 0, flagSpurtEnd); // (no microphone any more: nothing to send, the spurt ends)
            cap.sending = false;
            cap.pending.clear();
        }
    }
    // (100 ms at most taken a frame: a hitch's older backlog dropped, old speech is worthless and its RNNoise and Opus
    // work would land on a frame that is already late)
    za::SizeT at = catchUpFrom(cap.pending.size());
    for (; at + blockSamples <= cap.pending.size(); at += blockSamples)
    {
        ZA_MEMCPY(voicechatScratch.block, cap.pending.data() + at, sizeof(float) * blockSamples);
        block(voicechatScratch.block);
    }
    cap.pending.erase(cap.pending.data(), cap.pending.data() + at);
}

// ---- Playing out ---------------------------------------------------------------------------------------------------

[[nodiscard]] int outRate()
{
    return shm ? shm->speed : sampleRate;
}

[[nodiscard]] float attenuation()
{
    return vr_voicechat_radio.value != 0.f ? 0.f : za::max(0.f, vr_voicechat_attenuation.value);
}

// Player entity `ent`'s head (his avatar's, or his eyes' height).
[[nodiscard]] glm::vec3 headOf(int ent)
{
    const auto* net = seat::netIfMade(voiceSeat().index);
    if (!net || !net->entities || ent <= 0 || ent >= net->cstate.num_entities)
    {
        return glm::vec3{0.f};
    }
    const entity_t& e = net->entities[ent];
    glm::vec3       at{e.origin[0], e.origin[1], e.origin[2]};
    if (const mpavatar::Avatar* a = mpavatar::of(ent); a && a->valid)
    {
        return at + a->head;
    }
    return at + glm::vec3{0.f, 0.f, 22.f};
}

// The listener's place (the head, or the view's origin).
[[nodiscard]] glm::vec3 listenerAt()
{
    const hands::State& s = hands::current();
    if (s.valid)
    {
        return s.head;
    }
    return glm::vec3{r_refdef.vieworg[0], r_refdef.vieworg[1], r_refdef.vieworg[2]};
}

// The gain Quake's spatializer gives a sound `dist` units away at attenuation `attn` (SND_Spatialize's distance part).
[[nodiscard]] float distanceGain(float dist, float attn)
{
    return za::clamp(1.f - dist * attn / 1000.f, 0.f, 1.f);
}

[[nodiscard]] channel_t* channelOf(Speaker& sp, int ent)
{
    if (sp.channel < 0 || !sp.sfx)
    {
        return nullptr;
    }
    channel_t* ch = &snd_channels[sp.channel];
    return ch->sfx == sp.sfx && ch->entnum == ent && ch->entchannel == voiceEntChannel ? ch : nullptr;
}

[[nodiscard]] sfxcache_t* ringOf(const Speaker& sp)
{
    sfxcache_t* sc = sp.sfx ? static_cast<sfxcache_t*>(Cache_Check(&sp.sfx->cache)) : nullptr;
    return sc && sc->inwidth == 2 && sc->length > 0 ? sc : nullptr;
}

// The entity a speaker's sound plays on: his player's, or yours for Test Microphone's playback (heard unspatialized).
[[nodiscard]] int entOf(int slot)
{
    return slot == loopSlot ? cl.viewentity : slot + 1;
}

// The speaker's sound started (its looping ring, silent), or the clock without sound.
void startOutput(Speaker& sp, int slot)
{
    const int ent    = entOf(slot);
    sp.wraps         = 0;
    sp.lastPos       = 0;
    sp.written       = 0.0;
    sp.cleared       = 0;
    sp.resamplePhase = 0.0;
    ZA_MEMSET(sp.tail, 0, sizeof(sp.tail));
    sp.t0        = realtime;
    sp.channel   = -1;
    sp.active    = true;
    sp.idleSince = -1.0;
    if (!clockOnly && !ringOf(sp)) // (not made yet, or gone with the sounds' cache: a campaign switch, `flush`)
    {
        char name[32];
        q_snprintf(name, sizeof(name), "qvr_voicechat/%d", slot);
        sp.sfx = S_PrecacheSound(name);
    }
    sfxcache_t* sc = ringOf(sp);
    if (!sc)
    {
        return; // (no sound: the clock alone)
    }
    S_MixJoin();
    sc->loopstart = 0;
    ZA_MEMSET(sc->data, 0, static_cast<za::SizeT>(sc->length) * 2);
    vec3_t          org;
    const glm::vec3 head = slot == loopSlot ? listenerAt() : headOf(ent);
    VectorSet(org, head.x, head.y, head.z);
    // (Test Microphone's playback at twice a sound's volume: the 6 dB Quake's mix takes off every sound for headroom
    // given back, so a full-scale microphone plays at full scale, times the game's Volume; voicemic2)
    S_StartSound(ent, voiceEntChannel, sp.sfx, org, slot == loopSlot ? loopVolume : 1.f, slot == loopSlot ? 0.f : attenuation());
    for (int c = NUM_AMBIENTS; c < NUM_AMBIENTS + MAX_DYNAMIC_CHANNELS; c++)
    {
        if (snd_channels[c].sfx == sp.sfx && snd_channels[c].entnum == ent && snd_channels[c].entchannel == voiceEntChannel)
        {
            sp.channel = c;
            break;
        }
    }
}

void stopOutput(Speaker& sp, int slot)
{
    S_MixJoin();
    if (channelOf(sp, entOf(slot)))
    {
        S_StopSound(entOf(slot), voiceEntChannel);
    }
    sp.channel = -1;
    sp.active  = false;
}

// The read position (output samples, unwrapped): the mix's on the ring, else the clock's.
[[nodiscard]] double readPos(Speaker& sp, int slot)
{
    if (sp.sfx && ringOf(sp))
    {
        channel_t*        ch = channelOf(sp, entOf(slot));
        const sfxcache_t* sc = ringOf(sp);
        if (!ch)
        {
            return -1.0; // (its channel taken by another sound: started again)
        }
        if (ch->pos < sp.lastPos - sc->length / 2)
        {
            sp.wraps++;
        }
        sp.lastPos = ch->pos;
        return static_cast<double>(sp.wraps) * sc->length + ch->pos;
    }
    return (realtime - sp.t0) * outRate();
}

// 20 ms of 48 kHz samples into the output (resampled to the mix's rate, at his volume) and the history (while
// vr_voicechat_report is in use).
void emit(Speaker& sp, const float* pcm, bool silent)
{
    if (historyOn())
    {
        if (sp.history.empty())
        {
            sp.history.resize(static_cast<za::SizeT>(historySeconds * sampleRate), 0.f);
        }
        for (int i = 0; i < frameSamples; i++)
        {
            sp.history[sp.historyAt] = silent ? 0.f : pcm[i];
            sp.historyAt             = sp.historyAt + 1 == sp.history.size() ? 0 : sp.historyAt + 1;
        }
        sp.historyCount += frameSamples;
    }
    sfxcache_t* sc = ringOf(sp);
    // (Test Microphone's playback at unity: you as you are sent, not at the others' Volume; voicemic2)
    const float gain = 32767.f * (&sp == &micTest.loop ? 1.f : za::clamp(vr_voicechat_volume.value * sp.volume, 0.f, 4.f));
    const int n = resampleFrame(silent ? nullptr : pcm, outRate(), sp.resamplePhase, sp.tail, voicechatScratch.resampled, resampledMost);
    for (int i = 0; i < n; i++)
    {
        if (sc)
        {
            const long long w                     = static_cast<long long>(sp.written) % sc->length;
            reinterpret_cast<short*>(sc->data)[w] = static_cast<short>(
                za::clamp(voicechatScratch.resampled[i] * gain, -32767.f, 32767.f));
        }
        sp.written += 1.0;
    }
}

// The next frame of a playing spurt: decoded, recovered by FEC from the next one, concealed, or the spurt's end.
void decodeNext(Speaker& sp, int slot)
{
    float*      pcm = voicechatScratch.pcm;
    JitterSlot& s   = sp.jb[sp.nextSeq % jitterSlots];
    if (s.has && s.frame.seq == sp.nextSeq)
    {
        s.has = false;
        if (s.frame.len == 0)
        {
            sp.playing = false; // (the end marker)
            emit(sp, pcm, true);
            advance(sp, 1);
            return;
        }
        const int n = opus_decode_float(sp.dec, s.frame.data, s.frame.len, pcm, frameSamples, 0);
        emit(sp, pcm, n != frameSamples);
        sp.played++;
        sp.concealRun = 0;
        sp.lastHeard  = realtime;
        if (!sp.firstSaid)
        {
            sp.firstSaid       = true;
            const double ahead = za::max(0.0, sp.written - za::max(0.0, readPos(sp, slot))) / outRate();
            Con_Printf("mp_voice_rx: t=%lld slot=%d seq=%d ahead_ms=%.0f\n",
                       wallMs() + static_cast<long long>(ahead * 1000.0),
                       slot,
                       static_cast<int>(sp.nextSeq),
                       ahead * 1000.0);
        }
        advance(sp, 1);
        return;
    }
    // (lost or late: a newer frame here?)
    bool newer = false;
    for (const JitterSlot& j : sp.jb)
    {
        newer = newer || (j.has && seqDiff(j.frame.seq, sp.nextSeq) > 0);
    }
    const JitterSlot& next = sp.jb[static_cast<za::U16>(sp.nextSeq + 1) % jitterSlots];
    if (next.has && next.frame.seq == static_cast<za::U16>(sp.nextSeq + 1) && next.frame.len > 0)
    {
        const int n = opus_decode_float(sp.dec, next.frame.data, next.frame.len, pcm, frameSamples, 1);
        emit(sp, pcm, n != frameSamples);
        sp.recovered++;
        sp.concealRun = 0;
        sp.lastHeard  = realtime;
    }
    else if ((newer || realtime - sp.lastArrival < spurtTimeout) && sp.concealRun < maxConcealed)
    {
        const int n = opus_decode_float(sp.dec, nullptr, 0, pcm, frameSamples, 0);
        emit(sp, pcm, n != frameSamples);
        sp.concealed++;
        sp.concealRun++;
    }
    else
    {
        sp.playing = false;
        emit(sp, pcm, true);
        return;
    }
    advance(sp, 2);
}

// A ring of `length` samples zeroed from `from` to `to` (unwrapped positions), across its end.
void zeroRing(short* ring, int length, long long from, long long to)
{
    if (to <= from || length <= 0)
    {
        return;
    }
    if (to - from >= length)
    {
        ZA_MEMSET(ring, 0, sizeof(short) * static_cast<za::SizeT>(length));
        return;
    }
    const long long at = from % length, n = to - from;
    const long long first = za::min(n, length - at);
    ZA_MEMSET(ring + at, 0, sizeof(short) * static_cast<za::SizeT>(first));
    ZA_MEMSET(ring, 0, sizeof(short) * static_cast<za::SizeT>(n - first));
}

// A speaker's output kept `lead` ahead of its reader.
void pump(Speaker& sp, int slot)
{
    if (!sp.active)
    {
        return;
    }
    S_MixJoin(); // (the pool's mix done: its channel's position read, the ring and the channel written)
    double r = readPos(sp, slot);
    if (r < 0.0)
    {
        sp.restarts++;
        startOutput(sp, slot);
        r          = readPos(sp, slot);
        sp.startAt = sp.written;
    }
    // (what the mix has read since the last pump zeroed: it paints up to _snd_mixahead past its read position, beyond
    // what is written `lead` ahead, and the ring loops, so it read the speech of 2 s before there; now silence)
    if (sfxcache_t* sc = ringOf(sp); sc && static_cast<long long>(r) > sp.cleared)
    {
        zeroRing(reinterpret_cast<short*>(sc->data), sc->length, sp.cleared, static_cast<long long>(r));
        sp.cleared = static_cast<long long>(r);
    }
    const double rate = outRate();
    if (sp.written < r)
    {
        sp.underruns++;
        sp.written = r; // (behind its reader after a hitch: caught up, silent)
        sp.startAt = za::max(sp.startAt, r);
    }
    // (too much waiting: a frame skipped, keeping the delay the spurt started with)
    int buffered = 0;
    for (const JitterSlot& j : sp.jb)
    {
        buffered += j.has && seqDiff(j.frame.seq, sp.nextSeq) >= 0 ? 1 : 0;
    }
    const int most = static_cast<int>(jitterMax / frameSeconds) + 3;
    if (sp.playing && buffered > most)
    {
        JitterSlot& s = sp.jb[sp.nextSeq % jitterSlots];
        if (s.has && s.frame.seq == sp.nextSeq && s.frame.len > 0)
        {
            s.has = false;
            advance(sp, 2);
            sp.skipped++;
        }
    }
    const float* none = voicechatScratch.pcm;
    while (sp.written < r + lead * rate)
    {
        if (sp.playing && sp.written >= sp.startAt && sp.stretch > 0)
        {
            // (a frame came late: 20 ms of concealment put in, the delay up by as much)
            const int n = opus_decode_float(sp.dec, nullptr, 0, voicechatScratch.pcm, frameSamples, 0);
            emit(sp, voicechatScratch.pcm, n != frameSamples);
            sp.stretch--;
            sp.stretched++;
        }
        else if (sp.playing && sp.written >= sp.startAt)
        {
            decodeNext(sp, slot);
        }
        else
        {
            emit(sp, none, true);
        }
    }
    if (sp.playing || realtime - sp.lastHeard < talkingHold)
    {
        sp.idleSince = -1.0;
    }
    else if (sp.idleSince < 0.0)
    {
        sp.idleSince = realtime;
    }
    else if (realtime - sp.idleSince > idleStop)
    {
        stopOutput(sp, slot);
    }
    // (his head moves: the sound with it; radio or not)
    if (channel_t* ch = channelOf(sp, slot + 1))
    {
        const glm::vec3 head = headOf(slot + 1);
        VectorSet(ch->origin, head.x, head.y, head.z);
        ch->dist_mult  = attenuation() / 1000.f;
        ch->master_vol = 255;
    }
}

// Test Microphone on or off as vr_voicechat_mic_test asks, turned off once the Voice Chat page is not shown (never
// left listening): its playback started or stopped, its queue and meter emptied.
void micTestState()
{
    bool want = vr_voicechat_mic_test.value != 0.f;
    if (want && !micTest.held && !menu::voiceChatPage())
    {
        Cvar_SetValueQuick(&vr_voicechat_mic_test, 0.f);
        want = false;
    }
    if (want == micTest.on)
    {
        return;
    }
    micTest.on   = want;
    micTest.head = micTest.count = 0;
    micTest.primed               = false;
    micTest.rms = micTest.peak = 0.f;
    if (want)
    {
        cap.retryAt   = 0.0; // (a microphone that failed before: tried again at once, its failure said again)
        cap.noMicSaid = false;
        startOutput(micTest.loop, loopSlot);
    }
    else
    {
        stopOutput(micTest.loop, loopSlot);
    }
}

// Test Microphone's playback kept `lead` ahead of its reader (pump's, from the queue instead of a jitter buffer).
void pumpLoop()
{
    Speaker& sp = micTest.loop;
    if (!micTest.on)
    {
        return;
    }
    S_MixJoin();
    double r = readPos(sp, loopSlot);
    if (r < 0.0)
    {
        sp.restarts++;
        startOutput(sp, loopSlot);
        r = readPos(sp, loopSlot);
    }
    if (sfxcache_t* sc = ringOf(sp); sc && static_cast<long long>(r) > sp.cleared)
    {
        zeroRing(reinterpret_cast<short*>(sc->data), sc->length, sp.cleared, static_cast<long long>(r));
        sp.cleared = static_cast<long long>(r);
    }
    if (sp.written < r)
    {
        sp.underruns++;
        sp.written = r;
    }
    while (micTest.count > loopKeep)
    {
        micTest.head = (micTest.head + 1) % loopQueue; // (the oldest dropped: you hear yourself with little delay)
        micTest.count--;
    }
    const double rate = outRate();
    while (sp.written < r + lead * rate)
    {
        micTest.primed = micTest.count > 0 && (micTest.primed || micTest.count >= loopKeep);
        if (micTest.primed)
        {
            emit(sp, micTest.queue[micTest.head], false);
            micTest.head = (micTest.head + 1) % loopQueue;
            micTest.count--;
            micTest.played++;
        }
        else
        {
            emit(sp, voicechatScratch.pcm, true);
        }
    }
    if (channel_t* ch = channelOf(sp, entOf(loopSlot)))
    {
        const glm::vec3 at = listenerAt();
        VectorSet(ch->origin, at.x, at.y, at.z);
        ch->dist_mult  = 0.f;
        ch->master_vol = static_cast<int>(loopVolume * 255.f); // (unity out: startOutput's)
    }
}

[[nodiscard]] float levelDb(float linear)
{
    return 20.f * ZA_MATH_LOG10F(za::max(linear, 1e-6f));
}

// ---- vr_voicechat_mic_check (the Microphone picker and Test Microphone; Debug > Multiplayer) -----------------------

constexpr const char* micCheckName   = "vr_voicechat_mic_check";
constexpr int         micCheckFrames = 36; // frames each phase runs (0.5 s at 72 Hz: 25 voice frames)

struct MicCheck
{
    int            step      = 0; // 0 idle, 1 a tone, 2 silence, 3 the page not shown
    int            frames    = 0;
    float          toneLevel = 0.f;
    testkit::Tally tally;
    za::String     device; // (put back after)
    float          tone = 0.f, level = 0.f;
    sfx_t* loopSfx = nullptr; // (the playback on the clock while it runs, as the self-test's: the frames' own time)
};
// seat-shared: the check's
MicCheck micCheck;

void micCheckEnd()
{
    micTest.held = false;
    Cvar_SetQuick(&vr_note_device, micCheck.device.cStr());
    Cvar_SetValueQuick(&vr_voicechat_test_tone, micCheck.tone);
    Cvar_SetValueQuick(&vr_voicechat_test_level, micCheck.level);
    Cvar_SetValueQuick(&vr_voicechat_mic_test, 0.f);
    micTest.loop.sfx = micCheck.loopSfx;
    clockOnly        = false;
    micCheck.step    = 0;
    micCheck.tally.verdict(micCheckName);
}

// Once a frame after the capture and the playback: the check's next phase when its frames have run.
void micCheckFrame()
{
    if (micCheck.step == 0 || ++micCheck.frames < (micCheck.step == 3 ? 2 : micCheckFrames))
    {
        return;
    }
    testkit::Tally& t = micCheck.tally;
    micCheck.frames   = 0;
    if (micCheck.step == 1)
    {
        micCheck.toneLevel = micTestLevel();
        Con_Printf("%s: tone: level %.2f (%.1f dB, peak %.1f dB), %lld frames captured, %lld played, %d queued\n",
                   micCheckName,
                   micCheck.toneLevel,
                   levelDb(micTest.rms),
                   levelDb(micTest.peak),
                   micTest.looped,
                   micTest.played,
                   micTest.count);
        t.check(micTest.on && micTest.loop.active, micCheckName, "on: its playback runs");
        t.check(micTest.looped >= 15, micCheckName, "on: the tone captured into it (15+ frames in 0.5 s)");
        t.check(micTest.played >= 10, micCheckName, "on: played back (10+ frames)");
        t.check(micCheck.toneLevel > 0.6f && micCheck.toneLevel < 0.9f,
                micCheckName,
                "the meter shows the tone (0.25 amplitude: about -15 dB, 0.75 on the meter)");
        t.check(levelDb(micTest.peak) > -14.f && levelDb(micTest.peak) < -10.f, micCheckName, "its peak about -12 dB");
        t.check(cap.outCount == 0 && !cap.sending, micCheckName, "out of a multiplayer game nothing is sent");
        Cvar_SetValueQuick(&vr_voicechat_test_level, 0.f);
        micCheck.step = 2;
        return;
    }
    if (micCheck.step == 2)
    {
        Con_Printf("%s: silence: level %.2f\n", micCheckName, micTestLevel());
        t.check(micTestLevel() < 0.5f * micCheck.toneLevel, micCheckName, "the meter falls on silence (under half the tone's)");
        micTest.held  = false; // (no page shown: Test Microphone turns itself off)
        micCheck.step = 3;
        return;
    }
    t.check(vr_voicechat_mic_test.value == 0.f && !micTest.on, micCheckName, "the page not shown: Test Microphone off");
    t.check(!micTest.loop.active && micTest.count == 0 && micTestLevel() < 0.f,
            micCheckName,
            "off: its playback stopped, its queue and meter empty");
    t.check(cap.device == 0, micCheckName, "off: no microphone left open");
    micCheckEnd();
}

void micCheck_f()
{
    if (micCheck.step != 0)
    {
        Con_Printf("%s: already running\n", micCheckName);
        return;
    }
    testkit::Tally& t = micCheck.tally;
    t.reset();
    micCheck.device = za::String{vr_note_device.string};
    micCheck.tone   = vr_voicechat_test_tone.value;
    micCheck.level  = vr_voicechat_test_level.value;
    refreshDevices(true);
    const int sdl = cap.audioInit ? SDL_GetNumAudioDevices(1) : 0;
    Con_Printf("%s: %d capture device%s, listed %d\n", micCheckName, sdl, sdl == 1 ? "" : "s", deviceCount());
    for (int i = 0; i < deviceCount(); i++)
    {
        Con_Printf("%s:   %d %s\n", micCheckName, i, deviceLabel(i));
    }
    t.check(deviceCount() >= 1 && ZA_STRCMP(deviceLabel(0), defaultDeviceLabel) == 0,
            micCheckName,
            "Default (system) listed first");
    t.check(deviceCount() == 1 + za::min(sdl, devicesMost - 1), micCheckName, "every capture device listed after it");
    // Default: the setting empty, the system's device opened.
    chooseDevice(0);
    t.check(vr_note_device.string[0] == '\0' && deviceChosen() == 0, micCheckName, "Default kept as an empty setting");
    // A device not here (unplugged, another PC): Default shown and opened.
    Cvar_SetQuick(&vr_note_device, "qvr no such microphone");
    t.check(deviceChosen() == 0 && voicenotes::microphone(true) == nullptr,
            micCheckName,
            "a missing device falls back to Default");
    if (deviceCount() > 1)
    {
        const int pick = deviceCount() - 1;
        chooseDevice(pick);
        const char* opened = voicenotes::microphone(true);
        t.check(ZA_STRCMP(vr_note_device.string, deviceLabel(pick)) == 0 && deviceChosen() == pick && opened &&
                    q_strcasestr(opened, deviceLabel(pick)),
                micCheckName,
                "a picked device kept by its name and opened");
    }
    else
    {
        Con_Printf("%s: no capture device here: the pick not checked\n", micCheckName);
    }
    Cvar_SetQuick(&vr_note_device, micCheck.device.cStr());
    // Test Microphone on a tone (no real microphone opened), held on without the page.
    Cvar_SetValueQuick(&vr_voicechat_test_tone, 440.f);
    Cvar_SetValueQuick(&vr_voicechat_test_level, 0.25f);
    micTest.held   = true;
    micTest.looped = micTest.played = 0;
    Cvar_SetValueQuick(&vr_voicechat_mic_test, 0.f);
    micTestState(); // (a test already on: stopped, started again on the clock)
    micCheck.loopSfx = micTest.loop.sfx;
    micTest.loop.sfx = nullptr;
    clockOnly        = true;
    Cvar_SetValueQuick(&vr_voicechat_mic_test, 1.f);
    micCheck.frames = 0;
    micCheck.step   = 1;
}

void resetSpeaker(Speaker& sp, int slot, bool keepSettings)
{
    stopOutput(sp, slot);
    for (JitterSlot& j : sp.jb)
    {
        j.has = false;
    }
    sp.playing     = false;
    sp.haveTransit = false;
    sp.jitter      = 0.0;
    sp.lastArrival = -1.0;
    sp.lastVoiced  = -1.0;
    sp.lastHeard   = -1.0;
    sp.firstSaid   = false;
    sp.received = sp.played = sp.concealed = sp.recovered = sp.late = sp.overflow = sp.skipped = sp.underruns = 0;
    sp.restarts = sp.spurts = sp.dups = sp.stretched = 0;
    sp.historyCount                                  = 0;
    sp.stretch = sp.stretches = 0;
    for (za::U8& h : sp.doneHow)
    {
        h = 0;
    }
    if (sp.dec)
    {
        opus_decoder_ctl(sp.dec, OPUS_RESET_STATE);
    }
    if (!keepSettings)
    {
        sp.volume = 1.f;
        sp.muted  = false;
    }
}

// A frame arrived from slot `slot`.
void receive(int slot, const Frame& f)
{
    const za::U16 seq = f.seq;
    const int     len = f.len;
    Speaker&      sp  = speakers[slot];
    sp.received += len > 0 ? 1 : 0;
    const double now = realtime;
    // (RFC 3550's jitter: the arrival's transit against the sequence's clock, from the newest frame's. mpfix C2: only a
    // frame newer than the newest seen -- each frame comes twice, the next datagram's copy a datagram later, and the
    // copies read as 20 ms of jitter on a perfect link -- and the sequences' difference by seqDiff: the 16-bit wrap
    // after 22 minutes of talk is no jump)
    if (!sp.haveTransit || (f.flags & flagSpurtStart) || seqDiff(seq, sp.prevSeq) > 0)
    {
        if (sp.haveTransit && !(f.flags & flagSpurtStart))
        {
            const double d = ZA_MATH_FABS((now - sp.prevArrival) - seqDiff(seq, sp.prevSeq) * frameSeconds);
            sp.jitter += (za::min(d, 1.0) - sp.jitter) / 16.0;
        }
        sp.prevSeq     = seq;
        sp.prevArrival = now;
        sp.haveTransit = true;
    }
    sp.lastArrival = now;
    if (len > 0)
    {
        sp.lastVoiced = now; // (muted too: the Voice Chat page shows who talks, to know whom to mute or hear again)
    }
    if (sp.muted || vr_voicechat.value == 0.f)
    {
        return;
    }
    if (!sp.dec)
    {
        int err = 0;
        sp.dec  = opus_decoder_create(sampleRate, 1, &err);
        if (!sp.dec)
        {
            return;
        }
    }
    JitterSlot& s     = sp.jb[seq % jitterSlots];
    const bool  given = sp.doneHow[seq % jitterSlots] != 0 && sp.doneSeq[seq % jitterSlots] == seq;
    if ((s.has && s.frame.seq == seq) || (given && sp.doneHow[seq % jitterSlots] == 1))
    {
        sp.dups++; // (each frame comes twice: its next datagram's copy)
        return;
    }
    if (sp.playing && seqDiff(seq, sp.nextSeq) < 0)
    {
        // (an earlier frame of the spurt before its decoding began: from it; else too late, the delay raised)
        if (sp.written >= sp.startAt || seqDiff(seq, sp.nextSeq) <= -jitterSlots / 2)
        {
            sp.late++;
            if (given && sp.stretches + sp.stretch < static_cast<int>((jitterMax - jitterMin) / frameSeconds))
            {
                sp.stretch++;
                sp.stretches++;
            }
            return;
        }
        sp.nextSeq = seq;
    }
    if (s.has && s.frame.seq != seq && (!sp.playing || seqDiff(s.frame.seq, sp.nextSeq) >= 0))
    {
        sp.overflow++;
    }
    s.has   = true;
    s.frame = f;
    if (!sp.playing && len > 0)
    {
        // a spurt starts (its first frame, or the first that came): after its jitter delay
        S_MixJoin(); // (the pool's mix done: the channel started, its position read)
        if (!sp.active)
        {
            startOutput(sp, slot);
        }
        const double r     = za::max(0.0, readPos(sp, slot));
        sp.written         = za::max(sp.written, r);
        const double delay = za::clamp(jitterMin + 3.0 * sp.jitter, jitterMin, jitterMax);
        sp.startAt         = za::max(sp.written, r + lead * outRate()) + delay * outRate();
        sp.playing         = true;
        sp.nextSeq         = seq;
        sp.concealRun      = 0;
        sp.stretch = sp.stretches = 0;
        sp.spurts++;
        opus_decoder_ctl(sp.dec, OPUS_RESET_STATE);
        // (frames of this spurt before it, already here: from the oldest)
        for (JitterSlot& j : sp.jb)
        {
            if (j.has && seqDiff(j.frame.seq, seq) <= -jitterSlots / 2)
            {
                j.has = false; // (an older spurt's, never played: muted, or its end lost)
            }
            else if (j.has && seqDiff(j.frame.seq, sp.nextSeq) < 0 && j.frame.len > 0)
            {
                sp.nextSeq = j.frame.seq;
            }
        }
    }
}

[[nodiscard]] bool talking(int slot)
{
    const Speaker& sp = speakers[slot];
    return !sp.muted && sp.lastHeard >= 0.0 && realtime - sp.lastHeard < talkingHold;
}

// The indicators: over each player heard, and yours while you send.
void indicators()
{
    if (vr_voicechat_indicator.value == 0.f || !active())
    {
        return;
    }
    const glm::vec3 eye = listenerAt();
    const glm::vec3 tint{0.45f, 1.f, 0.55f};
    const float     m2u = units::metresToUnits();
    for (int slot = 0; slot < cl.maxclients && slot < MAX_SCOREBOARD; slot++)
    {
        if (slot + 1 == cl.viewentity || !talking(slot))
        {
            continue;
        }
        const glm::vec3 at  = headOf(slot + 1) + glm::vec3{0.f, 0.f, 0.32f * m2u};
        const glm::vec3 to  = eye - at;
        const float     yaw = glm::degrees(ZA_MATH_ATAN2F(to.y, to.x));
        text3d::queue("((o))", at, glm::vec3{0.f, yaw, 0.f}, text3d::Align::Centre, 0.12f, false, &tint);
    }
    const hands::State& s = hands::current();
    if (cap.sending && s.valid)
    {
        const glm::vec3 fwd = hands::forward(glm::vec3{0.f, s.headAngles.y, 0.f});
        const glm::vec3 at  = s.head + fwd * (0.7f * m2u) - glm::vec3{0.f, 0.f, 0.34f * m2u};
        text3d::queue("TALKING", at, glm::vec3{0.f, s.headAngles.y, 0.f}, text3d::Align::Centre, 0.06f, false, &tint);
    }
}

// ---- Commands ------------------------------------------------------------------------------------------------------

// A player by slot number (1-based as the scoreboard) or a part of his name; -1 none.
[[nodiscard]] int playerArg(const char* arg)
{
    if (arg[0] >= '0' && arg[0] <= '9')
    {
        const int n = atoi(arg) - 1;
        return n >= 0 && n < cl.maxclients && n < MAX_SCOREBOARD ? n : -1;
    }
    for (int i = 0; i < cl.maxclients && i < MAX_SCOREBOARD; i++)
    {
        if (cl.scores[i].name[0] && q_strcasestr(cl.scores[i].name, arg))
        {
            return i;
        }
    }
    return -1;
}

// A slot's settings against its player (`inGame`: you in the game, its names all known; `named`: a player in the slot):
// reset when the slot empties, so the next player in it starts heard at full volume. A rename keeps them (a mute is
// not escaped by a new name); a level change (names not known until you are in the game again) changes nothing.
void watchSlot(Speaker& sp, int slot, bool inGame, bool named)
{
    if (!inGame)
    {
        return;
    }
    if (sp.present && !named)
    {
        resetSpeaker(sp, slot, false);
    }
    sp.present = named;
}

void mute_f()
{
    if (Cmd_Argc() < 2)
    {
        Con_Printf("vr_voicechat_mute <player number or name part> [0|1]: mute a player's voice (no value: toggle)\n");
        return;
    }
    const int slot = playerArg(Cmd_Argv(1));
    if (slot < 0)
    {
        Con_Printf("Voice chat: no player \"%s\"\n", Cmd_Argv(1));
        return;
    }
    setMuted(slot, Cmd_Argc() > 2 ? atoi(Cmd_Argv(2)) != 0 : !speakers[slot].muted);
}

void volume_f()
{
    if (Cmd_Argc() < 3)
    {
        Con_Printf("vr_voicechat_player_volume <player number or name part> <0..4>: a player's voice volume\n");
        return;
    }
    const int slot = playerArg(Cmd_Argv(1));
    if (slot < 0)
    {
        Con_Printf("Voice chat: no player \"%s\"\n", Cmd_Argv(1));
        return;
    }
    setPlayerVolume(slot, static_cast<float>(Q_atof(Cmd_Argv(2))));
}

void players_f()
{
    for (int i = 0; i < cl.maxclients && i < MAX_SCOREBOARD; i++)
    {
        if (!cl.scores[i].name[0])
        {
            continue;
        }
        const Speaker& sp = speakers[i];
        Con_Printf("%2d %-16s %s volume %.2f%s\n",
                   i + 1,
                   cl.scores[i].name,
                   sp.muted ? "muted" : "heard",
                   sp.volume,
                   talking(i) ? "  talking" : "");
    }
}

// Goertzel's share of the samples' power at `hz` (1: a pure tone of it), and their zero-crossing frequency.
void toneOf(const float* x, int n, double hz, double& share, double& freq, double& rms)
{
    const double w = 2.0 * za::piDouble * hz / sampleRate, c = 2.0 * ZA_MATH_COS(w);
    double       s1 = 0.0, s2 = 0.0, power = 0.0;
    int          crossings = 0;
    for (int i = 0; i < n; i++)
    {
        const double s0 = x[i] + c * s1 - s2;
        s2              = s1;
        s1              = s0;
        power += static_cast<double>(x[i]) * x[i];
        crossings += i > 0 && ((x[i - 1] < 0.f) != (x[i] < 0.f)) ? 1 : 0;
    }
    const double mag2 = s1 * s1 + s2 * s2 - c * s1 * s2;
    share             = power > 0.0 ? za::min(1.0, 2.0 * mag2 / (n * power)) : 0.0;
    freq              = 0.5 * crossings * sampleRate / za::max(1, n);
    rms               = ZA_MATH_SQRT(power / za::max(1, n));
}

void voicechatReport_f()
{
    S_MixJoin();
    if (!historyOn())
    {
        // (the history starts now: its tone figures from a whole window of it)
        for (Speaker& sp : speakers)
        {
            sp.historyCount = 0;
        }
    }
    history.askedAt     = realtime;
    const double hz     = Cmd_Argc() > 1 ? Q_atof(Cmd_Argv(1)) : 0.0;
    const int    window = sampleRate / 2;
    Con_Printf("mp_voice_send: active=%d sending=%d mic=%d frames=%lld bytes=%lld dropped=%lld spurts=%lld level=%.3f queued=%d\n",
               active() ? 1 : 0,
               cap.sending ? 1 : 0,
               cap.device ? 1 : 0,
               cap.framesSent,
               cap.bytesSent,
               cap.framesDropped,
               cap.spurts,
               cap.level,
               cap.outCount);
    const glm::vec3 eye = listenerAt();
    for (int slot = 0; slot < MAX_SCOREBOARD; slot++)
    {
        const Speaker& sp = speakers[slot];
        if (sp.received == 0 && sp.historyCount == 0)
        {
            continue;
        }
        double share = 0.0, freq = 0.0, rms = 0.0;
        // (the last half second played: in time order out of the ring)
        if (!sp.history.empty() && sp.historyCount >= window)
        {
            za::Vector<float>& tmp = selftestScratch.out;
            tmp.clear();
            for (int i = 0; i < window; i++)
            {
                const za::SizeT at = (sp.historyAt + sp.history.size() - static_cast<za::SizeT>(window) +
                                      static_cast<za::SizeT>(i)) %
                                     sp.history.size();
                tmp.emplaceBack(sp.history[at]);
            }
            toneOf(tmp.data(), window, hz > 0.0 ? hz : 440.0, share, freq, rms);
        }
        const float dist = glm::distance(eye, headOf(slot + 1));
        Con_Printf(
            "mp_voice: slot=%d ent=%d received=%lld played=%lld concealed=%lld recovered=%lld late=%lld overflow=%lld "
            "skipped=%lld underruns=%lld restarts=%lld spurts=%lld dups=%lld stretched=%lld jitter_ms=%.1f talking=%d muted=%d dist=%.0f "
            "gain=%.3f tone=%.3f freq=%.1f rms=%.4f sound=%d\n",
            slot,
            slot + 1,
            sp.received,
            sp.played,
            sp.concealed,
            sp.recovered,
            sp.late,
            sp.overflow,
            sp.skipped,
            sp.underruns,
            sp.restarts,
            sp.spurts,
            sp.dups,
            sp.stretched,
            sp.jitter * 1000.0,
            talking(slot) ? 1 : 0,
            sp.muted ? 1 : 0,
            dist,
            distanceGain(dist, attenuation()) * za::clamp(vr_voicechat_volume.value * sp.volume, 0.f, 4.f),
            share,
            freq,
            rms,
            channelOf(const_cast<Speaker&>(sp), slot + 1) ? 1 : 0);
    }
    for (int slot = 0; slot < MAX_SCOREBOARD; slot++)
    {
        if (listed(slot))
        {
            Con_Printf("mp_voice_row: slot=%d %s\n", slot, playerLine(slot)); // (the Voice Chat page's row)
        }
    }
    Con_Printf("mp_voice: done\n");
}

void resetCounts_f()
{
    cap.framesSent = cap.bytesSent = cap.framesDropped = cap.spurts = 0;
    cap.firstSaid                                                   = false;
    for (int slot = 0; slot < MAX_SCOREBOARD; slot++)
    {
        Speaker& sp = speakers[slot];
        sp.received = sp.played = sp.concealed = sp.recovered = sp.late = sp.overflow = sp.skipped = sp.underruns = 0;
        sp.restarts = sp.spurts = sp.dups = sp.stretched = 0;
        sp.firstSaid                                     = false;
    }
    Con_Printf("mp_voice: reset\n");
}

void pttDown_f()
{
    pttHeld = true;
}

void pttUp_f()
{
    pttHeld   = false;
    pttByHand = false;
}

// ---- Self-test -----------------------------------------------------------------------------------------------------

// The best lag (samples) of `out` behind `ref` and the SNR (dB) there, from `from` on.
void alignedSnr(const za::Vector<float>& ref, const za::Vector<float>& out, int from, int maxLag, int& bestLag, double& snr)
{
    double best = -1e30;
    bestLag     = 0;
    const int n = static_cast<int>(za::min(ref.size(), out.size()));
    for (int lag = 0; lag <= maxLag; lag++)
    {
        double dot = 0.0;
        for (int i = from; i + lag < n; i++)
        {
            dot += static_cast<double>(ref[static_cast<za::SizeT>(i)]) * out[static_cast<za::SizeT>(i + lag)];
        }
        if (dot > best)
        {
            best    = dot;
            bestLag = lag;
        }
    }
    double sig = 0.0, err = 0.0;
    for (int i = from; i + bestLag < n; i++)
    {
        const double r = ref[static_cast<za::SizeT>(i)], d = out[static_cast<za::SizeT>(i + bestLag)] - r;
        sig += r * r;
        err += d * d;
    }
    snr = 10.0 * ZA_MATH_LOG10(sig / za::max(err, 1e-12));
}

// ---- vr_voicechat_quality_check (voicemic2) -------------------------------------------------------------------------

constexpr const char* qualityName = "vr_voicechat_quality_check";

// A tone's amplitude in `x` (`n` samples at `rate`, a whole number of its cycles: Goertzel, no window needed).
[[nodiscard]] double toneAmp(const float* x, int n, double hz, double rate)
{
    const double w = 2.0 * za::piDouble * hz / rate, c = 2.0 * ZA_MATH_COS(w);
    double       s1 = 0.0, s2 = 0.0;
    for (int i = 0; i < n; i++)
    {
        const double s0 = x[i] + c * s1 - s2;
        s2              = s1;
        s1              = s0;
    }
    const double re = s1 - s2 * ZA_MATH_COS(w), im = s2 * ZA_MATH_SIN(w);
    return 2.0 * ZA_MATH_SQRT(re * re + im * im) / n;
}

[[nodiscard]] double dbOf(double x)
{
    return 20.0 * ZA_MATH_LOG10(za::max(x, 1e-12));
}

// The play-out before voicemic2 (linear interpolation, the last sample carried over), for the check's comparison.
int linearFrame(const float* pcm, int outRate, double& phase, float& last, float* out)
{
    const double step = static_cast<double>(sampleRate) / outRate;
    int          n    = 0;
    // NOLINTNEXTLINE(bugprone-float-loop-counter,clang-analyzer-security.FloatLoopCounter): an accumulator (a phase/a schedule), not a count
    for (; phase < frameSamples; phase += step)
    {
        const int   i = static_cast<int>(phase);
        const float f = static_cast<float>(phase - i);
        const float a = i == 0 ? last : pcm[i - 1];
        out[n++]      = a + (pcm[i] - a) * f;
    }
    phase -= frameSamples;
    last = pcm[frameSamples - 1];
    return n;
}

// The multi-tone signal (level 0.5) through the play-out's resampler to 44.1 kHz (`linear`: the old one): each tone's
// gain (dB) into `gain`, the worst image (dB against the tones: each high tone also heard at f - 3.9 kHz) returned.
double resamplerResponse(bool linear, double* gain)
{
    constexpr int      outRate = 44100, frames = 25, window = 4410;
    za::Vector<float>& out = selftestScratch.out;
    out.clear();
    float  frame[frameSamples];
    double phase = 0.0;
    float  tail[2 * sincHalf]{};
    float  last = 0.f;
    for (int f = 0; f < frames; f++)
    {
        for (int i = 0; i < frameSamples; i++)
        {
            frame[i] = multiToneAt(static_cast<long long>(f) * frameSamples + i, 0.5f);
        }
        const int n = linear ? linearFrame(frame, outRate, phase, last, voicechatScratch.resampled)
                             : resampleFrame(frame, outRate, phase, tail, voicechatScratch.resampled, resampledMost);
        for (int i = 0; i < n; i++)
        {
            out.emplaceBack(voicechatScratch.resampled[i]);
        }
    }
    const double each = 0.5 / multiToneCount;
    const float* x    = out.data() + window; // (the start left out)
    for (int k = 0; k < multiToneCount; k++)
    {
        gain[k] = dbOf(toneAmp(x, window, multiTones[k], outRate) / each);
    }
    double worst = -200.0;
    for (int k = 0; k < multiToneCount; k++)
    {
        if (multiTones[k] >= 5000.0)
        {
            worst = za::max(worst, dbOf(toneAmp(x, window, multiTones[k] - 3900.0, outRate) / each));
        }
    }
    return worst;
}

// The multi-tone signal (level 0.5) through Opus as voice chat sends it at `bitrate`: each tone's gain (dB) into
// `gain`; the bandwidth Opus chose and the frames' average bytes out.
void codecResponse(int bitrate, int lossPercent, double* gain, int& bandwidth, double& bytes)
{
    constexpr int frames = 50, window = 4800;
    int           err = 0;
    OpusEncoder*  enc = opus_encoder_create(sampleRate, 1, OPUS_APPLICATION_VOIP, &err);
    OpusDecoder*  dec = opus_decoder_create(sampleRate, 1, &err);
    bandwidth         = 0;
    bytes             = 0.0;
    if (!enc || !dec)
    {
        opus_encoder_destroy(enc);
        opus_decoder_destroy(dec);
        return;
    }
    configureEncoder(enc, bitrate, lossPercent);
    za::Vector<float>& out = selftestScratch.out;
    out.clear();
    float     frame[frameSamples];
    long long total = 0;
    for (int f = 0; f < frames; f++)
    {
        for (int i = 0; i < frameSamples; i++)
        {
            frame[i] = multiToneAt(static_cast<long long>(f) * frameSamples + i, 0.5f);
        }
        const int len = opus_encode_float(enc, frame, frameSamples, voicechatScratch.packet, maxFrameBytes);
        total += za::max(len, 0);
        const int n = opus_decode_float(dec, voicechatScratch.packet, za::max(len, 0), voicechatScratch.pcm, frameSamples, 0);
        for (int i = 0; i < n; i++)
        {
            out.emplaceBack(voicechatScratch.pcm[i]);
        }
    }
    opus_encoder_ctl(enc, OPUS_GET_BANDWIDTH(&bandwidth));
    bytes             = static_cast<double>(total) / frames;
    const double each = 0.5 / multiToneCount;
    const float* x    = out.data() + out.size() - window;
    for (int k = 0; k < multiToneCount; k++)
    {
        gain[k] = dbOf(toneAmp(x, window, multiTones[k], sampleRate) / each);
    }
    opus_encoder_destroy(enc);
    opus_decoder_destroy(dec);
}

[[nodiscard]] const char* bandwidthName(int bw)
{
    switch (bw)
    {
        case OPUS_BANDWIDTH_NARROWBAND:
            return "narrowband (4 kHz)";
        case OPUS_BANDWIDTH_MEDIUMBAND:
            return "mediumband (6 kHz)";
        case OPUS_BANDWIDTH_WIDEBAND:
            return "wideband (8 kHz)";
        case OPUS_BANDWIDTH_SUPERWIDEBAND:
            return "super-wideband (12 kHz)";
        case OPUS_BANDWIDTH_FULLBAND:
            return "fullband (20 kHz)";
        default:
            return "?";
    }
}

// Automatic Gain fed `seconds` of frames at `rmsDb` (peaks 3 dB over), voiced or not, from `agcDb`: the output's RMS.
[[nodiscard]] float agcRun(float& agcDb, float rmsDb, bool voiced, double seconds)
{
    float g = 1.f;
    for (int f = 0; f < static_cast<int>(seconds / frameSeconds); f++)
    {
        g = agcStep(agcDb, rmsDb, za::pow(10.f, (rmsDb + 3.f) / 20.f), voiced);
    }
    return rmsDb + 20.f * za::log10(g);
}

// vr_voicechat_quality_check: Test Microphone's and voice chat's sound path measured offline (his item 15, "a bit too
// low volume and low quality"): the play-out's resampler's response and images (and the old one's), Opus's bandwidth
// and response at vr_voicechat_bitrate (and at the old 24000), Automatic Gain's levels, voice chat's channels kept out
// of Quake's 11 kHz lowpass. The end-to-end level and band: Misc/quakevr/voicemic2_measure.sh.
void qualityCheck_f()
{
    testkit::Tally t;
    double         gain[multiToneCount], old[multiToneCount];
    const double   image    = resamplerResponse(false, gain);
    const double   oldImage = resamplerResponse(true, old);
    double         worst    = 0.0;
    for (int k = 0; k < multiToneCount; k++)
    {
        Con_Printf("%s: resampler %5.0f Hz: %+.2f dB (linear before: %+.2f dB)\n", qualityName, multiTones[k], gain[k], old[k]);
        worst = za::max(worst, ZA_MATH_FABS(gain[k]));
    }
    Con_Printf("%s: resampler images %.1f dB (linear before: %.1f dB)\n", qualityName, image, oldImage);
    t.check(worst < 0.3, qualityName, "the resampler flat within 0.3 dB, 100 Hz-16 kHz");
    t.check(image < -70.0, qualityName, "its images over 70 dB down");

    const int bitrate = za::clamp(static_cast<int>(vr_voicechat_bitrate.value), 8000, 64000);
    int       bw = 0, oldBw = 0;
    double    bytes = 0.0, oldBytes = 0.0;
    codecResponse(24000, 10, old, oldBw, oldBytes); // (before voicemic2)
    codecResponse(bitrate, fecLossPercent, gain, bw, bytes);
    // (the other choices, for comparison: the bandwidth Opus keeps against the bytes a frame)
    for (const int rate : {16000, 20000, 24000, 28000, 32000})
    {
        for (const int loss : {10, 5, 0})
        {
            int    vbw    = 0;
            double vbytes = 0.0;
            double vgain[multiToneCount];
            codecResponse(rate, loss, vgain, vbw, vbytes);
            Con_Printf("%s: opus %d bit/s, FEC for %d%% loss: %s, %.0f bytes a frame, 10 kHz %+.1f dB\n",
                       qualityName,
                       rate,
                       loss,
                       bandwidthName(vbw),
                       vbytes,
                       vgain[9]);
        }
    }
    for (int k = 0; k < multiToneCount; k++)
    {
        Con_Printf("%s: opus %5.0f Hz: %+.1f dB at %d bit/s (%+.1f dB before: FEC for 10%% loss)\n",
                   qualityName,
                   multiTones[k],
                   gain[k],
                   bitrate,
                   old[k]);
    }
    Con_Printf("%s: opus %d bit/s: %s, %.0f bytes a frame; 24000: %s, %.0f bytes\n",
               qualityName,
               bitrate,
               bandwidthName(bw),
               bytes,
               bandwidthName(oldBw),
               oldBytes);
    t.check(bw == OPUS_BANDWIDTH_FULLBAND, qualityName, "Opus at vr_voicechat_bitrate keeps the full band");
    t.check(bytes > 0.0 && bytes <= 80.0,
            qualityName,
            "its frames no bigger than before (80 bytes: the relay's 8000 B/s budget holds two talking)");
    t.check(gain[9] > -6.0, qualityName, "10 kHz through Opus (within 6 dB: FEC for 10% loss lost it, -78 dB)");

    float       db    = 0.f;
    const float quiet = agcRun(db, -40.f, true, 5.0);
    Con_Printf("%s: agc: a -40 dBFS voice after 5 s: %.1f dBFS (gain %+.1f dB)\n", qualityName, quiet, db);
    t.check(ZA_MATH_FABSF(quiet - agcTargetDb) < 1.5f,
            qualityName,
            "Automatic Gain: a quiet voice (-40 dBFS) brought to about -18 dBFS");
    const float held   = db;
    const float silent = agcRun(db, -70.f, false, 5.0);
    Con_Printf("%s: agc: 5 s of silence: gain %+.1f dB (%.1f dBFS out)\n", qualityName, db, silent);
    t.check(db == held, qualityName, "Automatic Gain held through silence (the room's noise not pumped up)");
    const float loud = agcRun(db, -6.f, true, 1.0);
    Con_Printf("%s: agc: a -6 dBFS voice after 1 s: %.1f dBFS (gain %+.1f dB)\n", qualityName, loud, db);
    t.check(ZA_MATH_FABSF(loud - agcTargetDb) < 1.5f,
            qualityName,
            "Automatic Gain: a loud voice (-6 dBFS) brought down to about -18 dBFS");
    db            = agcMostBoostDb;
    const float g = agcStep(db, -20.f, 0.5f, true);
    t.check(0.5f * g <= agcPeakCeiling + 1e-4f, qualityName, "Automatic Gain: a sudden peak kept under -1 dBFS (no clipping)");

    sfx_t voice{}, other{};
    q_strlcpy(voice.name, "qvr_voicechat/3", sizeof(voice.name));
    q_strlcpy(other.name, "weapons/guncock.wav", sizeof(other.name));
    channel_t ch{};
    ch.sfx             = &voice;
    const bool isVoice = VR_VoicechatChannel(&ch) != 0;
    ch.sfx             = &other;
    t.check(isVoice && VR_VoicechatChannel(&ch) == 0,
            qualityName,
            "voice chat's channels told apart (kept out of the 11 kHz lowpass)");
    t.verdict(qualityName);
}

void selftest_f()
{
    SelftestScratch& t = selftestScratch;
    testkit::Tally   tally;
    const auto       check = [&](bool ok, const char* what)
    {
        tally.check(ok);
        Con_Printf("voicechat selftest: %s %s\n", ok ? "PASS" : "FAIL", what);
    };
    int          err = 0;
    OpusEncoder* enc = opus_encoder_create(sampleRate, 1, OPUS_APPLICATION_VOIP, &err);
    OpusDecoder* dec = opus_decoder_create(sampleRate, 1, &err);
    check(enc && dec, va("an Opus 48 kHz mono VoIP encoder and decoder (%s)", opus_get_version_string()));
    if (!enc || !dec)
    {
        if (enc)
        {
            opus_encoder_destroy(enc);
        }
        if (dec)
        {
            opus_decoder_destroy(dec);
        }
        testkit::verdict("vr_voicechat_selftest", tally.passed, tally.failed);
        return;
    }
    opus_encoder_ctl(enc, OPUS_SET_BITRATE(24000));
    opus_encoder_ctl(enc, OPUS_SET_SIGNAL(OPUS_SIGNAL_VOICE));
    opus_encoder_ctl(enc, OPUS_SET_COMPLEXITY(5));
    opus_encoder_ctl(enc, OPUS_SET_INBAND_FEC(1));
    opus_encoder_ctl(enc, OPUS_SET_PACKET_LOSS_PERC(10));

    // 1. Loopback: 2 s of a voiced-like signal (a 180 Hz fundamental and its harmonics, a slow vibrato, syllables: its
    //    level swelling 3.3 times a second, so SILK's voice detector keeps it active) through the codec.
    const int frames = 100, n = frames * frameSamples;
    t.ref.clear();
    t.ref.resize(static_cast<za::SizeT>(n), 0.f);
    t.out.clear();
    t.out.resize(static_cast<za::SizeT>(n), 0.f);
    double phase = 0.0;
    for (int i = 0; i < n; i++)
    {
        const double f0 = 180.0 * (1.0 + 0.02 * ZA_MATH_SIN(2.0 * za::piDouble * 3.0 * i / sampleRate));
        phase += 2.0 * za::piDouble * f0 / sampleRate;
        const double env                 = 0.55 + 0.45 * ZA_MATH_SIN(2.0 * za::piDouble * 3.3 * i / sampleRate);
        t.ref[static_cast<za::SizeT>(i)] = static_cast<float>(
            env * (0.2 * ZA_MATH_SIN(phase) + 0.1 * ZA_MATH_SIN(2.0 * phase) + 0.05 * ZA_MATH_SIN(3.0 * phase)));
    }
    long long     bytes    = 0;
    int           minBytes = 9999, maxBytes = 0;
    unsigned char packets[frames][maxFrameBytes];
    int           lens[frames];
    const za::I64 t0 = za::Clock::nowNanoseconds();
    for (int f = 0; f < frames; f++)
    {
        lens[f] = opus_encode_float(enc, t.ref.data() + f * frameSamples, frameSamples, packets[f], maxFrameBytes);
        bytes += za::max(0, lens[f]);
        minBytes = za::min(minBytes, lens[f]);
        maxBytes = za::max(maxBytes, lens[f]);
    }
    const double encMs      = za::nanosecondsToMilliseconds(za::Clock::nowNanoseconds() - t0) / frames;
    bool         decodedAll = true;
    for (int f = 0; f < frames; f++)
    {
        decodedAll = decodedAll &&
                     opus_decode_float(dec, packets[f], lens[f], t.out.data() + f * frameSamples, frameSamples, 0) ==
                         frameSamples;
    }
    int    lag = 0;
    double snr = 0.0;
    alignedSnr(t.ref, t.out, sampleRate / 5, 1200, lag, snr);
    const double kbps = bytes * 8.0 / (frames * frameSeconds) / 1000.0;
    check(minBytes > 0 && maxBytes <= maxFrameBytes && decodedAll,
          va("100 frames encoded (%d..%d bytes each) and each decoded whole (960 samples)", minBytes, maxBytes));
    check(kbps > 14.0 && kbps < 30.0, va("the bitrate near the 24 kbit/s asked for: %.1f kbit/s", kbps));
    check(snr > 6.0,
          va("loopback SNR %.1f dB > 6 dB (SILK codes the spectrum, not the waveform: 9.2 measured; aligned by its delay, %d samples = %.1f ms)",
             snr,
             lag,
             lag * 1000.0 / sampleRate));
    check(encMs < 2.0, va("an encode under 2 ms a 20 ms frame: %.3f ms", encMs));

    // 2. Loss: frame 50 lost; recovered from 51's in-band FEC, then concealed (PLC) for comparison.
    opus_decoder_ctl(dec, OPUS_RESET_STATE);
    for (int f = 0; f < 50; f++)
    {
        (void)opus_decode_float(dec, packets[f], lens[f], t.out.data() + f * frameSamples, frameSamples, 0);
    }
    const int fecN   = opus_decode_float(dec, packets[51], lens[51], voicechatScratch.pcm, frameSamples, 1);
    double    fecErr = 0.0, sig = 0.0;
    for (int i = 0; i < frameSamples; i++)
    {
        const double r = t.ref[static_cast<za::SizeT>(50 * frameSamples + i - lag)];
        fecErr += (voicechatScratch.pcm[i] - r) * (voicechatScratch.pcm[i] - r);
        sig += r * r;
    }
    check(fecN == frameSamples && fecErr < sig,
          va("a lost frame recovered from the next one's FEC (SNR %.1f dB; packet modes %d, %d)",
             10.0 * ZA_MATH_LOG10(sig / za::max(fecErr, 1e-12)),
             packets[50][0] >> 3,
             packets[51][0] >> 3));
    opus_decoder_ctl(dec, OPUS_RESET_STATE);
    for (int f = 0; f < 50; f++)
    {
        (void)opus_decode_float(dec, packets[f], lens[f], t.out.data() + f * frameSamples, frameSamples, 0);
    }
    double plcPower = 0.0;
    bool   plcOk    = true;
    for (int k = 0; k < 5; k++)
    {
        plcOk = plcOk && opus_decode_float(dec, nullptr, 0, voicechatScratch.pcm, frameSamples, 0) == frameSamples;
        for (int i = 0; i < frameSamples; i++)
        {
            plcOk = plcOk && ZA_ISFINITE_BITS(voicechatScratch.pcm[i]) && ZA_MATH_FABSF(voicechatScratch.pcm[i]) <= 1.5f;
            plcPower += voicechatScratch.pcm[i] * voicechatScratch.pcm[i];
        }
    }
    check(plcOk && plcPower < 5.0 * sig, "five lost frames concealed (PLC): whole frames, bounded, no blow-up");

    // 3. RNNoise: white noise at -26 dBFS through it, attenuated; its voice probability low.
    DenoiseState* dn = rnnoise_create(nullptr);
    check(dn != nullptr && rnnoise_get_frame_size() == blockSamples,
          "an RNNoise state with its built-in model, 480-sample frames");
    if (dn)
    {
        unsigned      rng = 12345u;
        double        inP = 0.0, outP = 0.0, vadSum = 0.0;
        const int     blocks = 200;
        const za::I64 d0     = za::Clock::nowNanoseconds();
        for (int b = 0; b < blocks; b++)
        {
            for (int i = 0; i < blockSamples; i++)
            {
                rng = rng * 1664525u + 1013904223u;
                voicechatScratch.block[i] = (static_cast<float>(rng >> 8) / 16777216.f - 0.5f) * 2.f * 0.05f * 32768.f * 1.732f;
            }
            const float vad = rnnoise_process_frame(dn, voicechatScratch.denoised, voicechatScratch.block);
            if (b >= 50) // (after it settles)
            {
                vadSum += vad;
                for (int i = 0; i < blockSamples; i++)
                {
                    inP += static_cast<double>(voicechatScratch.block[i]) * voicechatScratch.block[i];
                    outP += static_cast<double>(voicechatScratch.denoised[i]) * voicechatScratch.denoised[i];
                }
            }
        }
        const double dnMs  = za::nanosecondsToMilliseconds(za::Clock::nowNanoseconds() - d0) / blocks;
        const double atten = 10.0 * ZA_MATH_LOG10(inP / za::max(outP, 1e-9));
        check(atten > 10.0, va("white noise attenuated by %.1f dB (> 10)", atten));
        check(vadSum / 150.0 < 0.3, va("its voice probability on noise %.2f (< 0.3)", vadSum / 150.0));
        check(dnMs < 1.0, va("a 10 ms block denoised in %.3f ms (< 1)", dnMs));
        rnnoise_destroy(dn);
    }

    // 4. The jitter buffer and play-out (the clock without sound): 100 frames in shuffled pairs, 10% lost: every frame
    //    played, recovered or concealed, in order, none late.
    {
        Speaker&  sp   = speakers[MAX_SCOREBOARD - 1];
        const int slot = MAX_SCOREBOARD - 1;
        resetSpeaker(sp, slot, true);
        const double savedRealtime = realtime;
        sfx_t* const savedSfx      = sp.sfx;
        sp.sfx                     = nullptr; // (the clock: no sound in a self-test)
        clockOnly                  = true;
        opus_decoder_ctl(dec, OPUS_RESET_STATE);
        int lost = 0;
        for (int f = 0; f < frames; f++)
        {
            // frame f arrives at f*20 ms (pairs swapped: 1 before 0, 3 before 2...), every 10th lost; the clock runs
            const int g = f % 2 == 0 ? f + 1 : f - 1;
            realtime    = savedRealtime + f * frameSeconds;
            if (g % 10 == 7)
            {
                lost++;
            }
            else
            {
                Frame fr;
                fr.seq   = static_cast<za::U16>(g + 100);
                fr.flags = static_cast<za::U8>(g == 0 ? flagSpurtStart : 0);
                fr.len   = static_cast<za::U8>(lens[g]);
                ZA_MEMCPY(fr.data, packets[g], static_cast<za::SizeT>(lens[g]));
                receive(slot, fr);
            }
            pump(sp, slot);
        }
        Frame end;
        end.seq   = static_cast<za::U16>(frames + 100);
        end.flags = flagSpurtEnd;
        receive(slot, end);
        for (int k = 0; k < 20; k++)
        {
            realtime += frameSeconds;
            pump(sp, slot);
        }
        const long long out = sp.played + sp.recovered + sp.concealed;
        check(out == frames && sp.late == 0,
              va("the jitter buffer: %lld played, %lld recovered (FEC), %lld concealed of 100 sent "
                 "(%d lost, pairs swapped), %lld late",
                 sp.played,
                 sp.recovered,
                 sp.concealed,
                 lost,
                 sp.late));
        check(!sp.playing, "the spurt ended at its end marker");
        realtime = savedRealtime;
        resetSpeaker(sp, slot, true);
        clockOnly = false;
        sp.sfx    = savedSfx;
    }

    // 4b. (mpfix C2) The jitter estimate on a perfect link: each frame on time with the last one's copy beside it (as the
    //     relay sends them), the sequences across the 16-bit wrap: no jitter (the copies read as 20 ms before).
    {
        Speaker&  sp   = speakers[MAX_SCOREBOARD - 1];
        const int slot = MAX_SCOREBOARD - 1;
        resetSpeaker(sp, slot, true);
        const double savedRealtime = realtime;
        sfx_t* const savedSfx      = sp.sfx;
        sp.sfx                     = nullptr;
        clockOnly                  = true;
        for (int f = 0; f < frames; f++)
        {
            realtime = savedRealtime + f * frameSeconds;
            for (int copy = f > 0 ? 1 : 0; copy >= 0; copy--)
            {
                const int g = f - copy;
                Frame     fr;
                fr.seq   = static_cast<za::U16>(0xffd0 + g);
                fr.flags = static_cast<za::U8>(g == 0 ? flagSpurtStart : 0);
                fr.len   = static_cast<za::U8>(lens[g]);
                ZA_MEMCPY(fr.data, packets[g], static_cast<za::SizeT>(lens[g]));
                receive(slot, fr);
            }
            pump(sp, slot);
        }
        check(sp.jitter < 0.002,
              va("the jitter estimate with every frame's copy and the 16-bit wrap: %.1f ms (none)", sp.jitter * 1000.0));
        realtime = savedRealtime;
        resetSpeaker(sp, slot, true);
        clockOnly = false;
        sp.sfx    = savedSfx;
    }

    // 5. The wire format (writeFrame / readFrame, every voice message's): a frame back as it was written; one longer
    //    than maxFrameBytes refused with its bytes read past, the next one still read in step.
    {
        za::U8    bytes[1024];
        sizebuf_t buf{};
        buf.data    = bytes;
        buf.maxsize = sizeof(bytes);
        Frame a;
        a.seq     = 0xfffe;
        a.flags   = flagSpurtStart;
        a.len     = 3;
        a.data[0] = 7;
        a.data[1] = 8;
        a.data[2] = 9;
        writeFrame(&buf, a);
        MSG_WriteShort(&buf, 5);
        MSG_WriteByte(&buf, 0);
        MSG_WriteByte(&buf, maxFrameBytes + 1);
        for (int k = 0; k <= maxFrameBytes; k++)
        {
            MSG_WriteByte(&buf, k);
        }
        Frame b;
        b.seq   = 6;
        b.flags = flagSpurtEnd;
        writeFrame(&buf, b);
        WireRead   read{buf};
        Frame      ra, rlong, rb;
        const bool okA = readFrame(ra), okLong = readFrame(rlong), okB = readFrame(rb);
        const int  atEnd = msg_readcount == buf.cursize;
        read.restore();
        check(okA && ra.seq == a.seq && ra.flags == a.flags && ra.len == 3 && ra.data[2] == 9 && !okLong && okB &&
                  rb.seq == 6 && rb.flags == flagSpurtEnd && rb.len == 0 && atEnd,
              "the wire: a frame read back as written; one over 160 bytes refused, the next still read in step");
        check(seqDiff(2, 0xfffe) == 4 && seqDiff(0xfffe, 2) == -4, "seqDiff across the 16-bit wrap");
    }

    // 6. The play-out's ring (a looping sound of 2 s): the mix reads up to _snd_mixahead past its position, beyond what is
    //    written `lead` ahead; what it has read is zeroed at each pump (zeroRing), so a read past the written end is
    //    silence, not the speech of a lap before. A ring of 1000 samples, silent at its start (startOutput), 2.5 laps of
    //    a reader 70 samples a pump with the writer 40 ahead of it, all speech: the reads past the written end, up to 100
    //    ahead, all 0 (before: the lap before's speech from the second lap on).
    {
        constexpr int length = 1000, step = 70, ahead = 40, overRead = 100;
        short         ring[length]{};
        long long     cleared = 0, written = 0, stale = 0, checked = 0;
        for (long long r = 0; r < length * 5 / 2; r += step)
        {
            zeroRing(ring, length, cleared, r);
            cleared = r;
            written = za::max(written, r); // (behind its reader: caught up, as pump's underrun)
            for (; written < r + ahead; written++)
            {
                ring[written % length] = 1;
            }
            for (long long p = written; p < r + overRead; p++, checked++)
            {
                stale += ring[p % length] != 0 ? 1 : 0;
            }
        }
        check(stale == 0 && checked > 0,
              va("the play-out's ring: a read past the written end silent (%lld of %lld samples stale)", stale, checked));
    }

    // 7. A player's settings belong to his slot's player: a rename keeps his mute and volume (no escaping a mute by a new
    //    name), a level change (names not known until in the game again) too; the slot emptied resets them.
    {
        Speaker&    sp         = speakers[MAX_SCOREBOARD - 1];
        const int   slot       = MAX_SCOREBOARD - 1;
        const bool  savedMuted = sp.muted, savedPresent = sp.present;
        const float savedVolume = sp.volume;
        sp.present              = true;
        sp.muted                = true;
        sp.volume               = 0.5f;
        watchSlot(sp, slot, true, true); // (renamed: a player still in the slot)
        const bool renamedKeeps = sp.muted && sp.volume == 0.5f;
        watchSlot(sp, slot, false, false); // (a level change: his name not yet known)
        const bool levelKeeps = sp.muted && sp.volume == 0.5f;
        watchSlot(sp, slot, true, false); // (he left)
        const bool leftResets = !sp.muted && sp.volume == 1.f;
        watchSlot(sp, slot, true, true); // (a new player in his slot)
        check(renamedKeeps && levelKeeps && leftResets && !sp.muted,
              va("a player's mute and volume kept through a rename (%d) and a level change (%d), reset when his slot empties (%d)",
                 renamedKeeps ? 1 : 0,
                 levelKeeps ? 1 : 0,
                 leftResets ? 1 : 0));
        sp.muted   = savedMuted;
        sp.present = savedPresent;
        sp.volume  = savedVolume;
    }

    // 8. The capture's catch-up after a hitch: 100 ms at most taken (half a second waiting: the newest 4800 samples, 10
    //    RNNoise blocks, 5 Opus frames); the played history written only while vr_voicechat_report is in use.
    {
        const za::SizeT from = catchUpFrom(sampleRate / 2), none = catchUpFrom(sampleRate / 20);
        Speaker&        sp           = speakers[MAX_SCOREBOARD - 1];
        sfx_t* const    savedSfx     = sp.sfx;
        const History   savedHistory = history;
        sp.sfx                       = nullptr;
        za::fill(voicechatScratch.pcm, 0.25f);
        history.askedAt        = -1.0;
        const long long before = sp.historyCount;
        emit(sp, voicechatScratch.pcm, false);
        const long long off = sp.historyCount - before;
        history.askedAt     = realtime;
        emit(sp, voicechatScratch.pcm, false);
        const long long on = sp.historyCount - before - off;
        history            = savedHistory;
        sp.sfx             = savedSfx;
        check(sampleRate / 2 - from == sampleRate / 10 && none == 0 && off == 0 && on == frameSamples,
              va("the capture's catch-up: %d of %d samples waiting taken (%d of %d); the history: %lld samples written without a "
                 "report, %lld with",
                 static_cast<int>(sampleRate / 2 - from),
                 sampleRate / 2,
                 static_cast<int>(sampleRate / 20 - none),
                 sampleRate / 20,
                 off,
                 on));
    }

    // 9. The server's relay (vr_voicerelay.cpp): its fairness between speakers, the rotation, the mutes and voice off.
    qvr::seatobs::fixture().world.relay(check);
    opus_encoder_destroy(enc);
    opus_decoder_destroy(dec);
    testkit::verdict("vr_voicechat_selftest", tally.passed, tally.failed);
}

// The server told the speakers this client muted and whether his voice chat is off (the relay sends him none of theirs).
void tellListen()
{
    if (cls.state != ca_connected || cls.signon != SIGNONS || cl.maxclients <= 1 || cls.demoplayback)
    {
        seatListen().listenSent.valid = false;
        return;
    }
    unsigned bits = 0;
    for (int slot = 0; slot < MAX_SCOREBOARD && slot < 32; slot++)
    {
        bits |= muted(slot) ? 1u << slot : 0u;
    }
    const bool off = vr_voicechat.value == 0.f;
    if (seatListen().listenSent.valid && seatListen().listenSent.muted == bits && seatListen().listenSent.off == off)
    {
        return;
    }
    qvr::client::forwardCommand(va("vr_voicechat_listen %u %d", bits, off ? 1 : 0)); // (mpoverflow: held while full)
    seatListen().listenSent = ListenSent{true, bits, off};
}

} // namespace

// ---- The Voice Chat page -------------------------------------------------------------------------------------------

bool listed(int slot)
{
    return slot >= 0 && slot < cl.maxclients && slot < MAX_SCOREBOARD && cl.scores[slot].name[0] &&
           slot + 1 != cl.viewentity && cls.state == ca_connected;
}

unsigned long long players()
{
    unsigned long long bits = 0;
    for (int slot = 0; slot < MAX_SCOREBOARD && slot < 64; slot++)
    {
        bits |= listed(slot) ? 1ull << slot : 0ull;
    }
    return bits;
}

const char* playerLine(int slot)
{
    char* line = menuText.players[za::clamp(slot, 0, MAX_SCOREBOARD - 1)];
    if (!listed(slot))
    {
        q_strlcpy(line, "(left)", sizeof(menuText.players[0]));
        return line;
    }
    const Speaker& sp      = speakers[slot];
    const bool     isMuted = sp.muted;
    const bool     voiced  = sp.lastVoiced >= 0.0 && realtime - sp.lastVoiced < talkingHold;
    q_snprintf(line,
               sizeof(menuText.players[0]),
               "%s   %.0f%%%s",
               cl.scores[slot].name,
               sp.volume * 100.f,
               isMuted         ? (voiced ? "   muted, talking" : "   muted")
               : talking(slot) ? "   ((o)) talking"
                               : "");
    return line;
}

bool muted(int slot)
{
    return listed(slot) && speakers[slot].muted;
}

bool talkingNow(int slot)
{
    if (slot + 1 == cl.viewentity)
    {
        return cap.sending; // (you: while you send)
    }
    return listed(slot) && talking(slot);
}

float playerVolume(int slot)
{
    return listed(slot) ? speakers[slot].volume : 1.f;
}

void setMuted(int slot, bool on)
{
    if (slot < 0 || slot >= MAX_SCOREBOARD || slot >= cl.maxclients)
    {
        return;
    }
    Speaker& sp = speakers[slot];
    sp.muted    = on;
    if (sp.muted)
    {
        sp.playing = false;
    }
    Con_Printf("Voice chat: %s %s\n", cl.scores[slot].name, sp.muted ? "muted" : "heard");
}

void setPlayerVolume(int slot, float volume)
{
    if (slot < 0 || slot >= MAX_SCOREBOARD || slot >= cl.maxclients)
    {
        return;
    }
    speakers[slot].volume = za::clamp(volume, 0.f, 4.f);
    Con_Printf("Voice chat: %s at %.2f\n", cl.scores[slot].name, speakers[slot].volume);
}

const char* ownLine()
{
    char*     line = menuText.own;
    const int n    = sizeof(menuText.own);
    if (vr_voicechat.value == 0.f)
    {
        q_strlcpy(line, "You: voice chat off", n);
    }
    else if (!active())
    {
        q_strlcpy(line, "You: not in a multiplayer game", n);
    }
    else if (cap.sending)
    {
        q_snprintf(line, n, "You: TALKING (level %.0f%%)", za::min(cap.level * 400.f, 100.f));
    }
    else if (!cap.device && !testTone())
    {
        q_strlcpy(line,
                  vr_voicechat_mode.value != 0.f ? "You: voice activation, the microphone opens"
                                                 : "You: push-to-talk (held: the microphone opens)",
                  n);
    }
    else
    {
        q_snprintf(line,
                   n,
                   "You: %s (level %.0f%%)",
                   vr_voicechat_mode.value != 0.f ? "voice activation, waiting" : "push-to-talk",
                   za::min(cap.level * 400.f, 100.f));
    }
    return line;
}

void refreshDevices(bool force)
{
    if (!force && devices.readAt >= 0.0 && realtime >= devices.readAt && realtime - devices.readAt < 1.0)
    {
        return;
    }
    if (deviceJobsBusy() || voicenotes::deviceBusy())
    {
        return; // (SDL's device table: one thread at a time)
    }
    devices.readAt = realtime;
    if (!cap.audioInit)
    {
        if (SDL_InitSubSystem(SDL_INIT_AUDIO) < 0)
        {
            return;
        }
        cap.audioInit = true;
    }
    int n = 0;
    q_strlcpy(devices.fresh[n++], defaultDeviceLabel, deviceNameMost);
    const int sdl = SDL_GetNumAudioDevices(1); // (SDL keeps it as devices come and go)
    for (int i = 0; i < sdl && n < devicesMost; i++)
    {
        if (const char* name = SDL_GetAudioDeviceName(i, 1); name && name[0])
        {
            q_strlcpy(devices.fresh[n++], name, deviceNameMost);
        }
    }
    bool same = n == devices.count;
    for (int i = 0; same && i < n; i++)
    {
        same = ZA_STRCMP(devices.fresh[i], devices.names[i]) == 0;
    }
    if (same)
    {
        return;
    }
    ZA_MEMCPY(devices.names, devices.fresh, sizeof(devices.names));
    devices.count = n;
    devices.generation++;
}

unsigned deviceGeneration()
{
    return devices.generation;
}

int deviceCount()
{
    return za::max(devices.count, 1);
}

const char* deviceLabel(int i)
{
    return i > 0 && i < devices.count ? devices.names[i] : defaultDeviceLabel;
}

int deviceChosen()
{
    // (Voice Notes' match, voicenotes::microphone: the first device whose name holds the setting)
    const char* wanted = vr_note_device.string;
    if (!wanted || !wanted[0])
    {
        return 0;
    }
    for (int i = 1; i < devices.count; i++)
    {
        if (q_strcasestr(devices.names[i], wanted))
        {
            return i;
        }
    }
    return 0;
}

void chooseDevice(int i)
{
    Cvar_SetQuick(&vr_note_device, i > 0 && i < devices.count ? devices.names[i] : "");
}

float micTestLevel()
{
    if (!micTest.on)
    {
        return -1.f;
    }
    return za::clamp((levelDb(micTest.rms) - meterFloorDb) / -meterFloorDb, 0.f, 1.f);
}

const char* micTestText()
{
    char*     line = micTest.text;
    const int n    = sizeof(micTest.text);
    if (!micTest.on)
    {
        q_strlcpy(line, "Level: Test Microphone off", n);
    }
    else if (!cap.device && !testTone())
    {
        q_strlcpy(line, cap.noMicSaid ? "No microphone (the console says why)" : "Opening the microphone...", n);
    }
    else
    {
        const float peak = levelDb(micTest.peak);
        q_snprintf(line,
                   n,
                   "%.0f dB, peak %.0f%s",
                   za::max(levelDb(micTest.rms), meterFloorDb),
                   za::max(peak, meterFloorDb),
                   peak > -0.1f ? " CLIPPING" : "");
    }
    return line;
}

void init()
{
    Cmd_AddCommand("+vr_voicechat", pttDown_f);
    Cmd_AddCommand("-vr_voicechat", pttUp_f);
    Cmd_AddCommand("vr_voicechat_mute", mute_f);
    Cmd_AddCommand("vr_voicechat_player_volume", volume_f);
    Cmd_AddCommand("vr_voicechat_players", players_f);
    Cmd_AddCommand("vr_voicechat_report", voicechatReport_f);
    Cmd_AddCommand("vr_voicechat_reset", resetCounts_f);
    Cmd_AddCommand("vr_voicechat_selftest", selftest_f);
    Cmd_AddCommand("vr_voicechat_mic_check", micCheck_f);
    Cmd_AddCommand("vr_voicechat_quality_check", qualityCheck_f);
}

void shutdown()
{
    closeMic(true);
    for (int slot = 0; slot < MAX_SCOREBOARD; slot++)
    {
        if (speakers[slot].dec)
        {
            opus_decoder_destroy(speakers[slot].dec);
            speakers[slot].dec = nullptr;
        }
    }
    if (cap.enc)
    {
        opus_encoder_destroy(cap.enc);
        cap.enc = nullptr;
    }
    if (cap.denoise)
    {
        rnnoise_destroy(cap.denoise);
        cap.denoise = nullptr;
    }
}

void frame()
{
    // (mpfix C5, privacy) Push-to-talk ends whatever ate its release: by hand when the off hand's button is up (Holster
    // Setup, the toolgun's menu: they take every button, its release too), and any when a menu or the console comes up
    // or voice chat is not active (out of the game: a stuck flag sent at once in the next one). (The desktop window's
    // focus is not the headset's: a hidden or unfocused window plays on.)
    if (pttHeld && (!active() || key_dest != key_game || (pttByHand && !input::secondaryPressed(HAND_OFF))))
    {
        pttHeld   = false;
        pttByHand = false;
    }
    micTestState();
    captureFrame();
    pumpLoop();
    micCheckFrame();
    const bool on     = cls.state == ca_connected && cl.maxclients > 1;
    const bool inGame = on && cls.signon == SIGNONS;
    for (int slot = 0; slot < MAX_SCOREBOARD; slot++)
    {
        Speaker& sp = speakers[slot];
        if (!on)
        {
            const bool left = cls.state != ca_connected; // (out of the game: every slot's settings gone)
            if (sp.active || sp.playing || (left && (sp.present || sp.muted || sp.volume != 1.f)))
            {
                resetSpeaker(sp, slot, !left);
                sp.present = sp.present && !left;
            }
            continue;
        }
        watchSlot(sp, slot, inGame, slot < cl.maxclients && cl.scores[slot].name[0] != 0);
        pump(sp, slot);
    }
    tellListen();
    indicators();
}

void writeClient(sizebuf_t* buf)
{
    // One capture device and retry queue, owned by the primary seat.
    if (voiceSeat().index != 0)
        return;
    if (!active() || cls.signon != SIGNONS)
    {
        cap.againCount = 0;
        return;
    }
    // [QVR_CLC_VOICE][byte count] x ([short seq][byte flags][byte len][len bytes]): the last datagram's frames again
    // (NetQuake drops a datagram that comes after a newer one: a frame in two survives most reordering and a loss),
    // then the new ones
    int bytes = 2, again = 0, fresh = 0;
    for (; again < cap.againCount && buf->cursize + bytes + frameHeaderBytes + cap.again[again].len <= buf->maxsize; again++)
    {
        bytes += frameHeaderBytes + cap.again[again].len;
    }
    for (; fresh < cap.outCount && again + fresh < maxFramesPerMessage; fresh++)
    {
        const Frame& f = cap.out[(cap.outHead + fresh) % outQueue];
        if (buf->cursize + bytes + frameHeaderBytes + f.len > buf->maxsize)
        {
            break;
        }
        bytes += frameHeaderBytes + f.len;
    }
    if (again + fresh == 0)
    {
        cap.againCount = 0;
        return;
    }
    MSG_WriteByte(buf, QVR_CLC_VOICE);
    MSG_WriteByte(buf, again + fresh);
    for (int i = 0; i < again; i++)
    {
        writeFrame(buf, cap.again[i]);
    }
    cap.againCount = 0;
    for (int i = 0; i < fresh; i++)
    {
        writeFrame(buf, cap.out[cap.outHead]);
        cap.again[cap.againCount++] = cap.out[cap.outHead];
        cap.outHead                 = (cap.outHead + 1) % outQueue;
        cap.outCount--;
    }
}

void parse()
{
    // [byte slot][byte count] x ([short seq][byte flags][byte len][len bytes])
    const int slot  = MSG_ReadByte();
    const int count = MSG_ReadByte();
    if (count == 0 && !msg_badread && slot >= 0 && slot < MAX_SCOREBOARD)
    {
        speakers[slot].lastVoiced = realtime; // (a speaker you muted talks: the server sends his frames no more)
    }
    for (int i = 0; i < count && !msg_badread; i++)
    {
        Frame f;
        if (readFrame(f) && slot >= 0 && slot < MAX_SCOREBOARD && slot + 1 != cl.viewentity)
        {
            receive(slot, f);
        }
    }
}

bool offhandButton(bool pressed)
{
    if (pressed)
    {
        glm::vec3 at, facing;
        if (!active() || vr_voicechat_mode.value != 0.f || vr_notes.value != 0.f || key_dest != key_game ||
            !voicenotes::mouth(at, facing) ||
            glm::distance(hands::current().pos[HAND_OFF], at) > 0.30f * units::metresToUnits())
        {
            return false;
        }
        pttHeld   = true;
        pttByHand = true;
        return true;
    }
    if (pttByHand)
    {
        pttHeld   = false;
        pttByHand = false;
        return true;
    }
    return false;
}

bool deviceBusy()
{
    return deviceJobsBusy();
}

} // namespace qvr::voicechat

// S_LoadSound's in-memory sounds (VR_SndMemory): a speaker's looping ring, silent, 16-bit at the mix's rate.
extern "C" unsigned char* VR_VoicechatSound(const char* name, int* size)
{
    using namespace qvr::voicechat;
    if (ZA_STRNCMP(name, "qvr_voicechat/", 14) != 0 || !shm)
    {
        return nullptr;
    }
    const int      rate    = shm->speed;
    const int      samples = static_cast<int>(ringSeconds * rate);
    const int      data    = samples * 2;
    const int      total   = 44 + data;
    unsigned char* w       = static_cast<unsigned char*>(VR_HeapMalloc(static_cast<za::SizeT>(total)));
    ZA_MEMSET(w, 0, static_cast<za::SizeT>(total));
    const auto u32 = [&](int at, unsigned v)
    {
        w[at]     = static_cast<unsigned char>(v);
        w[at + 1] = static_cast<unsigned char>(v >> 8);
        w[at + 2] = static_cast<unsigned char>(v >> 16);
        w[at + 3] = static_cast<unsigned char>(v >> 24);
    };
    const auto u16 = [&](int at, unsigned v)
    {
        w[at]     = static_cast<unsigned char>(v);
        w[at + 1] = static_cast<unsigned char>(v >> 8);
    };
    ZA_MEMCPY(w, "RIFF", 4);
    u32(4, static_cast<unsigned>(total - 8));
    ZA_MEMCPY(w + 8, "WAVEfmt ", 8);
    u32(16, 16);
    u16(20, 1);
    u16(22, 1);
    u32(24, static_cast<unsigned>(rate));
    u32(28, static_cast<unsigned>(rate * 2));
    u16(32, 2);
    u16(34, 16);
    ZA_MEMCPY(w + 36, "data", 4);
    u32(40, static_cast<unsigned>(data));
    *size = total;
    return w;
}

extern "C" int VR_VoicechatTalking(void)
{
    using namespace qvr::voicechat;
    return qvr::vr_voicechat_indicator.value != 0.f && active() && cap.sending ? 1 : 0;
}

extern "C" int VR_VoicechatChannel(const channel_t* ch)
{
    return ch->sfx && ZA_STRNCMP(ch->sfx->name, "qvr_voicechat/", 14) == 0 ? 1 : 0;
}

extern "C" void VR_WriteVoice(sizebuf_t* buf)
{
    qvr::voicechat::writeClient(buf);
}
