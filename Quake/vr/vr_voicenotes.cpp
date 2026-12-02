#include "q_types.h"
#include "keys_seat.h"
#include "vr_hand.hpp"
#include "vr_alloccount.h"
// vr_voicenotes.cpp -- see vr_voicenotes.hpp.

#include "vr_voicenotes.hpp"
#include "vr_voicechat.hpp"
#include "vr_takes.hpp"
#include <glm/vec3.hpp>
#include <glm/geometric.hpp>
#include "q_stdinc.h"
#include "gl_model.h"
#include "q_limits.h"
#include "q_items.h"
#include "sys.h"
#include "common.h"
#include "cvar.h"
#include "cmd.h"
#include "console.h"
#include "render.h"
#include "client.h"
#include "keys.h"
#include "host.h"
#include "SDL_audio.h"
#include "SDL_error.h"
#include "SDL_stdinc.h"
#include "vr_backend.hpp"
#include "cvars/vr_cvars_debug.hpp"
#include "cvars/vr_cvars_misc_n.hpp"
#include "cvars/vr_cvars_test.hpp"
#include "tunables/vr_tunables_misc_n.hpp"
#include "tunables/vr_tunables_misc_s.hpp"
#include "vr_gfxpresets.hpp"
#include "vr_hands.hpp"
#include "vr_jobs.hpp"
#include "vr_main.hpp"
#include "vr_motion.hpp"
#include "vr_notectx.hpp"
#include "vr_protocol.hpp"
#include "vr_text3d.hpp"
#include "vr_units.hpp"
#include "vr_api_runtime.h"

#include "q_sdl.h" // (SDL_InitSubSystem is in SDL.h itself)

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/Macros.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "Zancle/String/String.hpp"
#include "Zancle/String/StringView.hpp"

#include "Zancle/Math/Exp.hpp"
#include "Zancle/Math/MinMax.hpp"

#include "vr_platform.h" // (comInitThread: the meter's device opened on a worker)
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

extern "C" qboolean Image_WritePNGPath(const char* pathname, byte* data, int width, int height, int bpp, qboolean upsidedown); // image.c

namespace qvr::voicenotes
{
namespace
{

constexpr int    wantedRate = 16000; // Whisper's own rate
constexpr double maxSeconds = 180.0; // a note longer than this is cut there
constexpr float  mouthReach = 0.30f; // metres from the mouth that count as "at the mouth"
constexpr double minSeconds = 0.8;   // a shorter note is taken for an accidental press, and dropped

SDL_AudioDeviceID   device    = 0;
int                 rate      = wantedRate;
bool                audioInit = false;
bool                recording = false;
bool                byButton  = false;
double              startTime = 0.0;
za::Vector<za::I16> samples;
za::String          baseName; // notes/<map>_<date>_<time>, without the extension

SDL_AudioDeviceID meter            = 0; // the level meter's own capture device (wantMicLevel)
int               meterRate        = wantedRate;
double            meterUntil       = 0.0; // realtime it closes at, unless wanted again
double            meterRetryAt     = 0.0; // no microphone: realtime to try again at
double            meterLastSamples = 0.0;
float             meterLevel       = 0.f;
// Opening and closing a capture device takes the audio driver 15-25 ms (WASAPI): done on a worker, never the frame's
// thread (archive/PERF_1_1.md: a hitch each time smoke came near the mouth after the meter had closed).
struct MeterOpened
{
    SDL_AudioDeviceID id   = 0;
    int               rate = wantedRate;
};
jobs::Future<MeterOpened> meterOpening; // (valid while the meter's device is being opened)
jobs::Future<bool>        meterClosing; // (the last close, on a worker)
constexpr double meterLinger = 10.0; // seconds open after the last want (no opening and closing as a gun comes and goes)
constexpr double meterRetry  = 30.0;  // seconds between tries with no microphone
constexpr double meterStale  = 0.25;  // seconds with no samples: the level is 0 (the device went away)
constexpr float  meterSmooth = 0.06f; // seconds, the level's smoothing

[[nodiscard]] bool ensureAudio(bool quiet = false)
{
    if (!audioInit)
    {
        if (SDL_InitSubSystem(SDL_INIT_AUDIO) < 0)
        {
            if (!quiet)
            {
                Con_Printf("VR notes: no audio (%s)\n", SDL_GetError());
            }
            return false;
        }
        audioInit = true;
    }
    return true;
}

// The capture device vr_note_device names (a part of its name), or null for the default.
[[nodiscard]] const char* deviceName(bool quiet = false)
{
    const char* wanted = vr_note_device.string;
    if (!wanted || !wanted[0])
    {
        return nullptr;
    }
    const int count = SDL_GetNumAudioDevices(1);
    for (int i = 0; i < count; i++)
    {
        const char* name = SDL_GetAudioDeviceName(i, 1);
        if (name && q_strcasestr(name, wanted))
        {
            return name;
        }
    }
    if (!quiet)
    {
        Con_Printf("VR notes: no microphone named like \"%s\"; using the default (vr_note_devices lists them)\n", wanted);
    }
    return nullptr;
}

void writeLE(FILE* f, za::U32 v, int bytes)
{
    for (int i = 0; i < bytes; i++)
    {
        fputc(static_cast<int>((v >> (8 * i)) & 0xff), f);
    }
}

// (Any thread: a note's sound is saved on the game's thread pool, see saveFile.)
[[nodiscard]] bool writeWav(const za::String& path, const za::Vector<za::I16>& samples, int rate)
{
    FILE* f = fopen(path.cStr(), "wb");
    if (!f)
    {
        return false;
    }
    const za::U32 bytes = static_cast<za::U32>(samples.size() * sizeof(za::I16));
    fwrite("RIFF", 1, 4, f);
    writeLE(f, 36 + bytes, 4);
    fwrite("WAVEfmt ", 1, 8, f);
    writeLE(f, 16, 4);
    writeLE(f, 1, 2); // PCM
    writeLE(f, 1, 2); // mono
    writeLE(f, static_cast<za::U32>(rate), 4);
    writeLE(f, static_cast<za::U32>(rate * 2), 4);
    writeLE(f, 2, 2);
    writeLE(f, 16, 2);
    fwrite("data", 1, 4, f);
    writeLE(f, bytes, 4);
    fwrite(samples.data(), 1, bytes, f);
    fclose(f);
    return true;
}

// ----------------------------------------------------------------------------
// Files saved on the game's thread pool: a note's sound, and screenshots (the screenshot command's PNG: a voice note
// takes one as it starts; SCR_ScreenShot_f). Their encoding and writing (a screenshot's PNG: about 13 ms at 960x540,
// over 100 at 3440x1440) was a hitch on the main thread. Each is written under a temporary name (a "~" before its
// file name) and renamed once complete: its own name never holds part of a file. While it is written its name is
// kept (VR_ScreenshotPending: the next screenshot takes another), and shutdown waits for every one.

struct PendingFile
{
    za::String         path;  // the file's (full) path
    za::String         name;  // the screenshot's name in the game folder (VR_ScreenshotPending), or empty
    za::String         saved; // printed when it is written (empty: nothing)
    jobs::Future<bool> done;
};
za::Vector<PendingFile> pendingFiles;

// The files written since: their messages (or their failures). wait: every one, written or not yet.
void pollFiles(bool wait)
{
    for (auto it = pendingFiles.begin(); it != pendingFiles.end();)
    {
        if (!wait && !it->done.ready())
        {
            ++it;
            continue;
        }
        const bool ok = it->done.get();
        if (!ok)
        {
            Con_Printf("Couldn't write %s\n", it->path.cStr());
        }
        else if (!it->saved.empty())
        {
            Con_Printf("%s", it->saved.cStr());
        }
        it = pendingFiles.erase(it);
    }
}

// The temporary name a file is written under (a "~" before its file name, in its folder).
[[nodiscard]] za::String partPath(const za::String& path)
{
    const za::SizeT slash = path.findLastOf("/\\");
    return slash == za::StringView::nPos ? "~" + path
                                         : path.substrByPosLen(0, slash + 1) + "~" + path.substrByPosLen(slash + 1);
}

// write(temporary path) on the pool, then the file renamed to path.
template <typename Write>
void saveFile(const za::String& path, const za::String& name, const za::String& saved, Write&& write)
{
    pollFiles(false);
    PendingFile f;
    f.path  = path;
    f.name  = name;
    f.saved = saved;
    f.done  = jobs::async([path, write = ZA_FORWARD(write)]() mutable
    {
        const za::String part = partPath(path);
        if (!write(part))
        {
            remove(part.cStr()); // (<stdio.h>'s)
            return false;
        }
        return rename(part.cStr(), path.cStr()) == 0; // (<stdio.h>'s)
    });
    pendingFiles.pushBack(ZA_MOVE(f));
}

[[nodiscard]] const char* modelName(int index)
{
    return index > 0 && index < MAX_MODELS && cl.model_precache[index] ? cl.model_precache[index]->name : "-";
}

[[nodiscard]] bool writeText(const za::String& path, const za::String& text)
{
    FILE* f = fopen(path.cStr(), "wb");
    if (!f)
    {
        return false;
    }
    fputs(text.cStr(), f);
    const bool ok = !ferror(f);
    return fclose(f) == 0 && ok;
}

[[nodiscard]] za::String fileOf(const za::String& path)
{
    const za::SizeT slash = path.findLastOf("/\\");
    return slash == za::StringView::nPos ? path : za::String{path.substrByPosLen(slash + 1)};
}

// The moment's context, as the note starts: <base>.txt (vr_notectx.hpp: the checklist, the hands, the monsters near, the
// settings changed) and its sidecars, the instant replay (<base>_replay.csv, _entities.csv), the console's last lines
// (_log.txt) and the frame times (_frames.csv). Gathered here, written on the pool.
void saveContext(const za::String& base, const za::String& when)
{
    const entity_t&     player = cl_entities[cl.viewentity];
    const hands::State& s      = hands::current();
    za::String          text;
    text += va("time: %s\n", when.cStr());
    text += va("map: %s (%s)\n", cl.mapname, cl.levelname);
    text += va("game time: %.1f s\n", cl.time);
    text += va("position: %.0f %.0f %.0f\n", player.origin[0], player.origin[1], player.origin[2]);
    text += va("view: pitch %.0f yaw %.0f\n", s.headAngles.x, s.headAngles.y);
    text += va("health: %d  armour: %d  ammo: %d\n", cl.stats[STAT_HEALTH], cl.stats[STAT_ARMOR], cl.stats[STAT_AMMO]);
    text += va("main weapon: %d, %s\n", cl.stats[protocol::STAT_QVR_WEAPON], modelName(cl.stats[STAT_WEAPON]));
    text += va("off weapon: %d, %s\n",
               cl.stats[protocol::STAT_QVR_WEAPON2],
               modelName(cl.stats[protocol::STAT_QVR_WEAPONMODEL2]));
    text += va("skill: %.0f  graphics preset: %s  vr: %s\n",
               Cvar_VariableValue("skill"),
               gfxpresets::stateName(),
               vrActive() ? "on" : "off");
    notectx::describe(text);

    const za::String name = fileOf(base);
    za::String       summary;
    if (motion::saveReplay(base + "_replay.csv", base + "_entities.csv", summary))
    {
        text += va("replay: %s_replay.csv (%s; vr_motion_play plays it), entities: %s_entities.csv\n",
                   name.cStr(),
                   summary.cStr(),
                   name.cStr());
    }
    else
    {
        text += vr_note_replay.value != 0.f ? "replay: none kept (no VR hands)\n" : "replay: off (vr_note_replay 0)\n";
    }
    notectx::Logs logs = notectx::takeLogs(za::max(static_cast<double>(vr_note_replay_seconds.value), 1.0));
    text += va("console: %s_log.txt (%d prints)\n", name.cStr(), static_cast<int>(logs.console.size()));
    text += va("frame times: %s_frames.csv (%s)\n", name.cStr(), notectx::frameSummary(logs).cStr());

    saveFile(base + ".txt", {}, {}, [text](const za::String& part) { return writeText(part, text); });
    saveFile(base + "_log.txt",
             {},
             {},
             [console = notectx::Logs{logs.noteAt, ZA_MOVE(logs.console), {}}](const za::String& part)
    { return notectx::writeConsole(part, console); });
    saveFile(base + "_frames.csv",
             {},
             {},
             [frames = notectx::Logs{logs.noteAt, {}, ZA_MOVE(logs.frames)}](const za::String& part)
    { return notectx::writeFrames(part, frames); });
}

// A note dropped (too short): its context and sidecars too, once written.
void dropContext(const za::String& base)
{
    pollFiles(true);
    motion::finishReplays();
    for (const char* suffix : {".txt", "_replay.csv", "_entities.csv", "_log.txt", "_frames.csv"})
    {
        remove((base + suffix).cStr()); // (<stdio.h>'s)
    }
}

// The note's name: notes/<map>_<date>_<time>, as Ironwail names screenshots; and the time, written.
void newBase(za::String& when)
{
    const time_t now = time(nullptr);
    char         stamp[64];
    strftime(stamp, sizeof(stamp), "%Y-%m-%d_%H-%M-%S", localtime(&now));
    const za::String dir = za::String{com_gamedir} + "/notes";
    Sys_mkdir(dir.cStr());
    baseName = dir + "/" + (cl.mapname[0] ? cl.mapname : "menu") + "_" + stamp;
    char text[64];
    strftime(text, sizeof(text), "%Y-%m-%d %H:%M:%S", localtime(&now));
    when = text;
}

void settleMeterJobs();

void voicenotesStart(bool fromButton)
{
    if (recording || !ensureAudio())
    {
        return;
    }
    settleMeterJobs(); // (the meter's device opening or closing on a worker: done first)

    SDL_AudioSpec want{}, have{};
    want.freq        = wantedRate;
    want.format      = AUDIO_S16SYS;
    want.channels    = 1;
    want.samples     = 1024;
    const char* name = deviceName();
    device           = SDL_OpenAudioDevice(name, 1, &want, &have, SDL_AUDIO_ALLOW_FREQUENCY_CHANGE);
    if (!device)
    {
        Con_Printf("VR notes: can't open the microphone (%s)\n", SDL_GetError());
        return;
    }
    rate = have.freq;
    samples.clear();
    SDL_PauseAudioDevice(device, 0);

    za::String when;
    newBase(when);
    saveContext(baseName, when);
    takes::voiceNote(baseName.cStr()); // (a take running: its time kept in the take, vr_takes.cpp)

    recording = true;
    byButton  = fromButton;
    startTime = realtime;
    Cbuf_InsertText("screenshot\n"); // (next: a test script's commands wait behind it; its PNG saved on the pool)
    haptics::pulse(HAND_OFF, 0.08f, 0.6f, 120.f);
    Con_Printf("VR notes: recording from %s\n", name ? name : "the default microphone");
}

void take()
{
    if (!device)
    {
        return;
    }
    za::I16 buffer[4096];
    for (Uint32 got; (got = SDL_DequeueAudio(device, buffer, sizeof(buffer))) > 0;)
    {
        samples.emplaceBackRange(buffer, got / sizeof(za::I16));
    }
}

void stop()
{
    if (!recording)
    {
        return;
    }
    take();
    SDL_CloseAudioDevice(device);
    device    = 0;
    recording = false;

    const double seconds = static_cast<double>(samples.size()) / rate;
    if (seconds < minSeconds)
    {
        dropContext(baseName);
        Con_Printf("VR notes: too short, dropped\n");
        haptics::pulse(HAND_OFF, 0.03f, 0.3f, 120.f);
        return;
    }
    // Saved on the pool (a 3-minute note is 5.8 MB): its message when written (pollFiles).
    saveFile(baseName + ".wav",
             {},
             va("VR notes: saved %s.wav (%.1f s)\n", baseName.cStr(), seconds),
             [take = ZA_MOVE(samples), rate = rate](const za::String& part) { return writeWav(part, take, rate); });
    samples = {};
    haptics::pulse(HAND_OFF, 0.05f, 0.5f, 120.f);
}

// Whether the off hand is at the mouth.
[[nodiscard]] bool offhandAtMouth()
{
    glm::vec3 at, facing;
    return mouth(at, facing) && glm::distance(hands::current().pos[HAND_OFF], at) < mouthReach * units::metresToUnits();
}

// The meter's device, opened by wantMicLevel's worker, taken in once it is open.
void takeOpenedMeter()
{
    if (!meterOpening.ready())
    {
        return;
    }
    const MeterOpened opened = meterOpening.get();
    if (opened.id)
    {
        meter            = opened.id;
        meterRate        = opened.rate;
        meterLastSamples = realtime;
    }
    if (vr_debug_gunfx.value != 0.f)
    {
        Con_Printf("gunfx mic meter %s (rate %d)\n", opened.id ? "open" : "not opened", opened.rate);
    }
}

// `wait`: here and now (shutdown, the notes' own device about to open: SDL opens one device at a time safely).
void settleMeterJobs()
{
    meterOpening.wait();
    takeOpenedMeter();
    meterClosing.wait();
}

void closeMeter(bool wait = false)
{
    if (wait)
    {
        settleMeterJobs();
    }
    if (meter)
    {
        const SDL_AudioDeviceID id = meter;
        if (wait)
        {
            SDL_CloseAudioDevice(id);
        }
        else
        {
            meterClosing = jobs::async([id]()
            {
                SDL_CloseAudioDevice(id);
                return true;
            });
        }
        meter = 0;
    }
    meterLevel = 0.f;
}

// Once a frame: the samples since the last, their RMS into the level.
void meterFrame()
{
    takeOpenedMeter();
    if (meter && realtime > meterUntil)
    {
        closeMeter();
    }
    if (!meter)
    {
        return;
    }
    za::I16 buffer[2048];
    double  sum   = 0.0;
    int     count = 0;
    for (Uint32 got; (got = SDL_DequeueAudio(meter, buffer, sizeof(buffer))) > 0;)
    {
        const int n = static_cast<int>(got / sizeof(za::I16));
        for (int i = 0; i < n; i++)
        {
            sum += static_cast<double>(buffer[i]) * static_cast<double>(buffer[i]);
        }
        count += n;
    }
    if (count > 0)
    {
        const float rms     = static_cast<float>(ZA_MATH_SQRT(sum / count) / 32768.0);
        const float seconds = static_cast<float>(count) / static_cast<float>(meterRate);
        meterLevel += (rms - meterLevel) * (1.f - za::exp(-seconds / meterSmooth));
        meterLastSamples = realtime;
    }
    else if (realtime - meterLastSamples > meterStale)
    {
        meterLevel = 0.f;
    }
}

// vr_debug_mic_level: the level, floating low in the view (above the notes' REC).
void meterDebug()
{
    if (vr_debug_mic_level.value == 0.f)
    {
        return;
    }
    wantMicLevel();
    const hands::State& s = hands::current();
    if (s.valid)
    {
        char text[48];
        q_snprintf(text, sizeof(text), "MIC %.3f / %.3f", micLevel(), vr_smoke_blow_threshold.value);
        const float     m2u = units::metresToUnits();
        const glm::vec3 fwd = hands::forward(glm::vec3{0.f, s.headAngles.y, 0.f});
        const glm::vec3 at  = s.head + fwd * (0.7f * m2u) - glm::vec3{0.f, 0.f, 0.2f * m2u};
        text3d::queue(text, at, glm::vec3{0.f, s.headAngles.y, 0.f}, text3d::Align::Centre, 0.07f);
    }
}

void noteDown_f()
{
    voicenotesStart(false);
}

void noteUp_f()
{
    if (!byButton)
    {
        stop();
    }
}

void devices_f()
{
    if (!ensureAudio())
    {
        return;
    }
    const int count = SDL_GetNumAudioDevices(1);
    Con_Printf("%d microphone%s:\n", count, count == 1 ? "" : "s");
    for (int i = 0; i < count; i++)
    {
        Con_Printf("  %s\n", SDL_GetAudioDeviceName(i, 1));
    }
    Con_Printf("vr_note_device \"<part of a name>\" picks one (empty: the default)\n");
}

// vr_note_context: a note's context and sidecars saved now, without a sound (tests; the Debug menu): notes/<name>.txt ...
void context_f()
{
    if (recording)
    {
        Con_Printf("vr_note_context: a note is being recorded\n");
        return;
    }
    za::String when;
    newBase(when);
    const double t = Sys_DoubleTime();
    saveContext(baseName, when);
    Con_Printf("VR notes: context saved as %s.txt (gathered in %.2f ms)\n", baseName.cStr(), (Sys_DoubleTime() - t) * 1000.0);
}

// vr_note_replay_stats: what the instant replay and the context's rings keep now (their memory).
void replayStats_f()
{
    za::String text;
    notectx::stats(text);
    Con_Printf("NOTESTATS|%s\n", text.cStr());
}

} // namespace

void init()
{
    Cmd_AddCommand("+vr_note", noteDown_f);
    Cmd_AddCommand("-vr_note", noteUp_f);
    Cmd_AddCommand("vr_note_devices", devices_f);
    Cmd_AddCommand("vr_note_context", context_f);
    Cmd_AddCommand("vr_note_replay_stats", replayStats_f);
}

void frame()
{
    notectx::frame();
    pollFiles(false);
    meterDebug();
    meterFrame();
    if (!recording)
    {
        return;
    }
    take();
    const double seconds = realtime - startTime;
    if (seconds > maxSeconds)
    {
        stop();
        return;
    }

    // "REC 0:12", small and low in the view (the hand is at the mouth, right before the eyes).
    const hands::State& s = hands::current();
    if (s.valid)
    {
        char text[32];
        q_snprintf(text, sizeof(text), "REC %d:%02d", static_cast<int>(seconds) / 60, static_cast<int>(seconds) % 60);
        const float     m2u = units::metresToUnits();
        const glm::vec3 fwd = hands::forward(glm::vec3{0.f, s.headAngles.y, 0.f});
        const glm::vec3 at  = s.head + fwd * (0.7f * m2u) - glm::vec3{0.f, 0.f, 0.28f * m2u};
        text3d::queue(text, at, glm::vec3{0.f, s.headAngles.y, 0.f}, text3d::Align::Centre, 0.07f);
    }
}

bool offhandButton(bool pressed)
{
    if (!vr_notes.value || key_dest != key_game)
    {
        return false;
    }
    if (pressed && !recording && offhandAtMouth())
    {
        voicenotesStart(true);
        return recording;
    }
    if (!pressed && recording && byButton)
    {
        stop();
        return true;
    }
    return false;
}

void wantMicLevel()
{
    if (vr_test_mic_level.value >= 0.f)
    {
        return; // (a fake level: no microphone)
    }
    meterUntil = realtime + meterLinger;
    takeOpenedMeter();
    // (one device opened or closed at a time: SDL's device table is not guarded between threads)
    if (meter || meterOpening.valid() || (meterClosing.valid() && !meterClosing.ready()) || realtime < meterRetryAt ||
        voicechat::deviceBusy())
    {
        return;
    }
    meterRetryAt = realtime + meterRetry;
    if (!ensureAudio(true))
    {
        return;
    }
    const char* named = deviceName(true);
    meterOpening      = jobs::async([name = za::String{named ? named : ""}]()
    {
        // (WASAPI's device objects are COM's: this worker joins the multithreaded apartment, once, and stays in it)
        qvr::plat::comInitThread();
        SDL_AudioSpec want{}, have{};
        want.freq     = wantedRate;
        want.format   = AUDIO_S16SYS;
        want.channels = 1;
        want.samples  = 256; // (16 ms: the level follows the breath)
        MeterOpened opened;
        opened.id = SDL_OpenAudioDevice(name.empty() ? nullptr : name.cStr(), 1, &want, &have, SDL_AUDIO_ALLOW_FREQUENCY_CHANGE);
        if (opened.id)
        {
            opened.rate = have.freq;
            SDL_PauseAudioDevice(opened.id, 0);
        }
        return opened;
    });
}

const char* microphone(bool quiet)
{
    return deviceName(quiet);
}

bool deviceBusy()
{
    return (meterOpening.valid() && !meterOpening.ready()) || (meterClosing.valid() && !meterClosing.ready());
}

float micLevel()
{
    return vr_test_mic_level.value >= 0.f ? vr_test_mic_level.value : meterLevel;
}

bool mouth(glm::vec3& at, glm::vec3& facing)
{
    const hands::State& s = hands::current();
    if (!s.valid)
    {
        return false;
    }
    // (a little below and in front of the eyes)
    const float m2u = units::metresToUnits();
    at = s.head + hands::forward(glm::vec3{0.f, s.headAngles.y, 0.f}) * (0.06f * m2u) - glm::vec3{0.f, 0.f, 0.09f * m2u};
    facing = hands::forward(s.headAngles);
    return true;
}

void shutdown()
{
    stop();
    closeMeter(true);
}

void finishWrites()
{
    pollFiles(true);
}

} // namespace qvr::voicenotes

extern "C" int VR_ScreenshotWrite(const char* name, unsigned char* rgb, int width, int height)
{
    using namespace qvr::voicenotes;
    if (!qvr::jobs::pool())
    {
        return 0; // (written as before, on this thread)
    }
    saveFile(za::String{com_gamedir} + "/" + name,
             name,
             {},
             [rgb, width, height](const za::String& part)
    {
        const bool ok = Image_WritePNGPath(part.cStr(), rgb, width, height, 24, false);
        VR_HeapFree(rgb);
        return ok != 0;
    });
    return 1;
}

extern "C" int VR_ScreenshotPending(const char* name)
{
    using namespace qvr::voicenotes;
    pollFiles(false);
    for (const PendingFile& f : pendingFiles)
    {
        if (f.name == name)
        {
            return 1;
        }
    }
    return 0;
}
