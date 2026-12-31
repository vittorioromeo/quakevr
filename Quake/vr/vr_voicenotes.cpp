#include "q_types.h"
#include "keys_seat.h"
#include "vr_hand.hpp"
#include "vr_alloccount.h"
// vr_voicenotes.cpp -- see vr_voicenotes.hpp.

#include "vr_voicenotes.hpp"
#include "vr_voicechat.hpp"
#include "vr_micbroker.hpp"
#include "vr_device.hpp"
#include "Zancle/Concurrency/AtomicMutex.hpp"
#include "Zancle/Concurrency/LockGuard.hpp"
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
#include "cvars/vr_cvars_misc_r.hpp"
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

#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strncmp.hpp"
#include "Zancle/Math/Constants.hpp"
#include "Zancle/Math/Exp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "menu.h"
#include "vr_testkit.hpp"

#include "vr_platform.h" // (comInitThread: the meter's device opened on a worker)
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

extern "C" qboolean Image_WritePNGPath(const char* pathname, byte* data, int width, int height, int bpp, qboolean upsidedown); // image.c

namespace qvr::micbroker
{
namespace
{
struct Capture
{
    za::AtomicMutex mutex;
};
mem::Device<Capture> capture;
} // namespace

bool refused()
{
    return COM_CheckParm("-nomic") != 0;
}

SDL_AudioDeviceID openCapture(const char* device, const SDL_AudioSpec* want, SDL_AudioSpec* have, int allowedChanges)
{
    if (refused())
    {
        SDL_SetError("-nomic");
        return 0;
    }
    qvr::plat::comInitThread();
    const za::LockGuard lock{capture.mutex};
    return SDL_OpenAudioDevice(device, 1, want, have, allowedChanges);
}

void closeCapture(SDL_AudioDeviceID id)
{
    if (!id)
    {
        return;
    }
    qvr::plat::comInitThread();
    const za::LockGuard lock{capture.mutex};
    SDL_CloseAudioDevice(id);
}
} // namespace qvr::micbroker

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
za::String          baseName;        // notes/<map>_<date>_<time>, without the extension
za::String          menuNoteContext; // seat-shared: the one menu note's "menu:" context lines (menu notes only)
za::String          menuNoteTitle;   // seat-shared: the one menu note's "page > entry", for the menu's status line

// A note's screenshot is taken on the frame after it begins (Cbuf "screenshot"): until then no indicator is drawn (the
// flat screen's REC would be in the picture), and the "recording" line waits too (a notify line on the flat screen).
// (All seat-shared: one microphone, one note at a time, the window's screen.)
bool          shotPending    = false; // seat-shared: the one note's
int           shotFrames     = 0;  // seat-shared: frames since the note began (the wait's safety net: shotWaitFrames)
constexpr int shotWaitFrames = 10; // (a screenshot that never comes, e.g. Steam's own: the indicator back after these)
za::String    startMessage;        // seat-shared: "VR notes: recording ...", printed once the screenshot is taken
za::String    lastShot; // seat-shared: the last screenshot's name in the game folder (VR_ScreenshotWrite; vr_note_test)
bool          viaTone = false; // seat-shared: vr_test_note_tone: the note's samples a test tone, no microphone opened
long long     toneAt  = 0;     // seat-shared: (its samples so far: the tone's phase)
// The flat screen's short confirmation after a note ("Voice note saved"), shown until flashUntil (realtime).
const char*      flashText    = nullptr; // seat-shared: the window's
double           flashUntil   = 0.0;     // seat-shared: the window's
constexpr double flashSeconds = 2.0;
char             indicatorText[48]; // seat-shared: VR_VoiceNoteIndicator's

// Silent microphones (a virtual device that is not streaming gives only zeros; notesilence). One note at a time.
za::String noteDevice;          // seat-shared: the capture device actually opened ("a test tone" for the test source)
bool       heardAny    = false; // seat-shared: any non-zero sample in the whole note
size_t     deviceStart = 0; // seat-shared: samples when the device now open was opened (its probe window starts here)
bool autoSearch = false; // seat-shared: the default device was asked for: all-zero for ~1 s, the others are tried in order
int searchNext = 0;      // seat-shared: the next device index to try
bool silentWarn = false; // seat-shared: the "microphone is silent" warning is up (flat HUD and headset), refreshed while it lasts
char             silentFlash[320];         // seat-shared: its text, and the end flash's ("Voice note SILENT ...")
constexpr double silentWarnSeconds  = 2.0; // all zero this long into the note: the warning
constexpr double silentProbeSeconds = 1.0; // all zero this long on the default device: try the next one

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

// The name of SDL's default capture device, for the note's .txt and the warning (empty if the driver won't say).
[[nodiscard]] za::String defaultDeviceName()
{
    char*         name = nullptr;
    SDL_AudioSpec spec{};
    za::String    result;
    if (SDL_GetDefaultAudioInfo(&name, &spec, 1) == 0 && name)
    {
        result = name;
    }
    if (name)
    {
        SDL_free(name);
    }
    return result;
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
    const bool wrote = bytes == 0 || fwrite(samples.data(), 1, bytes, f) == bytes;
    const bool ok    = wrote && !ferror(f);
    return fclose(f) == 0 && ok;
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
void pollFiles(bool wait, const za::String* only = nullptr)
{
    for (auto it = pendingFiles.begin(); it != pendingFiles.end();)
    {
        if ((only && it->path != *only) || (!wait && !it->done.ready()))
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
        if (rename(part.cStr(), path.cStr()) != 0) // (<stdio.h>'s)
        {
            remove(part.cStr());
            return false;
        }
        return true;
    });
    pendingFiles.pushBack(ZA_MOVE(f));
}

// Where a note comes from: "VR" (a headset) or "flat-screen" (-flatscreenmode, or the desktop with no headset).
[[nodiscard]] const char* modeName()
{
    return vrActive() ? "VR" : "flat-screen";
}

[[nodiscard]] const char* modelName(const client_state_t& client, int index)
{
    return index > 0 && index < MAX_MODELS && client.model_precache[index] ? client.model_precache[index]->name : "-";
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
    const int             recordingSeat = CL_SeatIndex();
    const auto&           net           = *CL_SeatNetOf(recordingSeat);
    const auto&           client        = net.cstate;
    const entity_t* const player = net.entities && client.viewentity > 0 && client.viewentity < client.num_entities
                                       ? &net.entities[client.viewentity]
                                       : nullptr;
    const hands::State&   s      = hands::current();
    za::String            text;
    text += va("mode: %s\n", modeName()); // (the first line: where the note came from, a headset or the flat screen)
    text += va("time: %s\n", when.cStr());
    if (CL_SeatsInPlay() > 1)
        text += va("local seat: %d\n", recordingSeat + 1);
    text += va("map: %s (%s)\n", client.mapname, client.levelname);
    text += va("game time: %.1f s\n", client.time);
    text += va("position: %.0f %.0f %.0f\n",
               player ? player->origin[0] : 0.f,
               player ? player->origin[1] : 0.f,
               player ? player->origin[2] : 0.f);
    if (vrActive())
    {
        text += va("view: pitch %.0f yaw %.0f\n", s.headAngles.x, s.headAngles.y);
    }
    else // (the flat screen's view: the client's angles)
    {
        text += va("view: pitch %.0f yaw %.0f roll %.0f\n", client.viewangles[0], client.viewangles[1], client.viewangles[2]);
    }
    text += va("health: %d  armour: %d  ammo: %d\n",
               client.stats[STAT_HEALTH],
               client.stats[STAT_ARMOR],
               client.stats[STAT_AMMO]);
    text += va("main weapon: %d, %s\n",
               client.stats[protocol::STAT_QVR_WEAPON],
               modelName(client, client.stats[STAT_WEAPON]));
    text += va("off weapon: %d, %s\n",
               client.stats[protocol::STAT_QVR_WEAPON2],
               modelName(client, client.stats[protocol::STAT_QVR_WEAPONMODEL2]));
    text += va("skill: %.0f  graphics preset: %s  vr: %s\n",
               Cvar_VariableValue("skill"),
               gfxpresets::stateName(),
               vrActive() ? "on" : "off");
    if (vr_recording_clean.value != 0.f) // (it hides every message, in the headset too: say so, set long ago or not)
    {
        text += "recording mode: on (vr_recording_clean 1: no messages, centre prints or tips, in the headset too)\n";
    }
    notectx::describe(text, recordingSeat);
    if (!menuNoteContext.empty()) // (a menu note: its "menu:" lines -- page, section, item, cvar, kind)
    {
        text += menuNoteContext; // (the menu ends every line with its newline)
        menuNoteContext.clear(); // (consumed: one note's)
    }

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

[[nodiscard]] bool fileExists(const za::String& path, long* size = nullptr)
{
    FILE* f = fopen(path.cStr(), "rb");
    if (!f)
    {
        return false;
    }
    if (size)
    {
        fseek(f, 0, SEEK_END);
        *size = ftell(f);
    }
    fclose(f);
    return true;
}

// The note's name: notes/<map>_<date>_<time>, as Ironwail names screenshots; and the time, written. A second note in
// the same second (the last one's name, or a note's .txt already there) gets _2, _3...: never another's files
// overwritten (reviewfix).
void newBase(za::String& when)
{
    const time_t now = time(nullptr);
    char         stamp[64];
    strftime(stamp, sizeof(stamp), "%Y-%m-%d_%H-%M-%S", localtime(&now));
    const za::String dir = za::String{com_gamedir} + "/notes";
    Sys_mkdir(dir.cStr());
    const za::String stem = dir + "/" + (cl.mapname[0] ? cl.mapname : "menu") + "_" + stamp;
    za::String       base = stem;
    for (int n = 2; n < 100 && (base == baseName || fileExists(base + ".txt")); ++n)
    {
        base = stem + va("_%d", n);
    }
    baseName = base;
    char text[64];
    strftime(text, sizeof(text), "%Y-%m-%d %H:%M:%S", localtime(&now));
    when = text;
}

void settleMeterJobs();

void voicenotesStart(bool fromButton)
{
    const bool tone = vr_test_note_tone.value > 0.f;
    if (recording || (!tone && !ensureAudio()))
    {
        return;
    }
    const char* name = nullptr;
    if (tone)
    {
        rate   = wantedRate;
        toneAt = 0;
    }
    else
    {
        settleMeterJobs(); // (the meter's device opening or closing on a worker: done first)

        SDL_AudioSpec want{}, have{};
        want.freq     = wantedRate;
        want.format   = AUDIO_S16SYS;
        want.channels = 1;
        want.samples  = 1024;
        name          = deviceName();
        autoSearch = !name && !(vr_note_device.string && vr_note_device.string[0]); // (never away from a named device)
        searchNext = 0;
        device     = micbroker::openCapture(name, &want, &have, SDL_AUDIO_ALLOW_FREQUENCY_CHANGE);
        if (!device)
        {
            Con_Printf("VR notes: can't open the microphone (%s)\n", SDL_GetError());
            flashText  = "Voice note: no microphone";
            flashUntil = realtime + flashSeconds;
            return;
        }
        rate = have.freq;
        SDL_PauseAudioDevice(device, 0);
    }
    viaTone = tone;
    samples.clear();
    heardAny = silentWarn = false;
    deviceStart           = 0;
    noteDevice            = tone ? za::String{"a test tone"} : name ? za::String{name} : defaultDeviceName();
    if (noteDevice.empty())
    {
        noteDevice = "the default microphone";
    }

    za::String when;
    newBase(when);
    saveContext(baseName, when);
    takes::voiceNote(baseName.cStr()); // (a take running: its time kept in the take, vr_takes.cpp)

    recording = true;
    byButton  = fromButton;
    startTime = realtime;
    Cbuf_InsertText("screenshot\n"); // (next: a test script's commands wait behind it; its PNG saved on the pool)
    haptics::pulse(HAND_OFF, 0.08f, 0.6f, 120.f);
    shotPending  = true;
    shotFrames   = 0;
    flashText    = nullptr;
    startMessage = va("VR notes: recording from %s (%s)\n", noteDevice.cStr(), modeName());
}

// The note's screenshot taken (or given up on): the indicator may show, the "recording" line printed.
void shotDone()
{
    if (!shotPending)
    {
        return;
    }
    shotPending = false;
    if (!startMessage.empty())
    {
        Con_Printf("%s", startMessage.cStr());
        startMessage.clear();
    }
}

void take()
{
    const auto first = samples.size();
    if (viaTone)
    {
        // One game frame of the tone a frame (fast mode: the frames' own time, not the clock's), amplitude 0.25.
        const int n = za::max(1, static_cast<int>(host_frametime * rate + 0.5));
        for (int i = 0; i < n; i++, toneAt++)
        {
            const double phase = 2.0 * za::piDouble * vr_test_note_tone.value * static_cast<double>(toneAt) / rate;
            samples.pushBack(vr_test_note_silent.value != 0.f ? za::I16{0} : static_cast<za::I16>(8192.0 * za::sin(phase)));
        }
    }
    else if (device)
    {
        za::I16 buffer[4096];
        for (Uint32 got; (got = SDL_DequeueAudio(device, buffer, sizeof(buffer))) > 0;)
        {
            samples.emplaceBackRange(buffer, got / sizeof(za::I16));
        }
    }
    else
    {
        return;
    }
    if (heardAny)
    {
        return;
    }
    for (auto i = first; i < samples.size(); ++i)
    {
        if (samples[i] != 0)
        {
            heardAny   = true;
            silentWarn = false;
            return;
        }
    }
    const double seconds = static_cast<double>(samples.size()) / rate;
    // The default device reads all zero: try the others in order, keep the first that is not (never a device he named).
    if (autoSearch && device && static_cast<double>(samples.size() - deviceStart) / rate >= silentProbeSeconds)
    {
        micbroker::closeCapture(device);
        device                   = 0;
        const int        count   = SDL_GetNumAudioDevices(1);
        const za::String current = noteDevice;
        const za::String def     = defaultDeviceName();
        SDL_AudioSpec    want{}, have{};
        want.freq     = rate; // Keep the WAV rate of the samples already captured. SDL converts each fallback.
        want.format   = AUDIO_S16SYS;
        want.channels = 1;
        want.samples  = 1024;
        while (!device && searchNext < count)
        {
            const char* other = SDL_GetAudioDeviceName(searchNext++, 1);
            if (!other || current == other || def == other)
            {
                continue;
            }
            device = micbroker::openCapture(other, &want, &have, 0);
            if (device)
            {
                Con_Printf("VR notes: microphone \"%s\" is silent; trying \"%s\"\n", noteDevice.cStr(), other);
                noteDevice = other;
                SDL_PauseAudioDevice(device, 0);
            }
        }
        if (!device) // (none left, or none opens: the default again, and no more searching)
        {
            autoSearch = false;
            device     = micbroker::openCapture(nullptr, &want, &have, 0);
            if (device)
            {
                SDL_PauseAudioDevice(device, 0);
            }
            noteDevice = def.empty() ? za::String{"the default microphone"} : def;
            Con_Printf("VR notes: no microphone gives sound; back on \"%s\"\n", noteDevice.cStr());
        }
        deviceStart = samples.size();
    }
    if (seconds >= silentWarnSeconds)
    {
        if (!silentWarn)
        {
            Con_Printf("VR notes: microphone \"%s\" is silent (all zero samples) -- check vr_note_device\n",
                       noteDevice.cStr());
        }
        silentWarn = true;
        q_snprintf(silentFlash,
                   sizeof(silentFlash),
                   "Voice note: microphone %s is silent -- check vr_note_device",
                   noteDevice.cStr());
    }
}

void stop()
{
    if (!recording)
    {
        return;
    }
    take();
    if (device)
    {
        micbroker::closeCapture(device);
    }
    device    = 0;
    recording = false;
    viaTone   = false;
    menuNoteTitle.clear(); // (a menu note's tag ends with it: a later ordinary note is no menu note -- reviewfix)
    menuNoteContext.clear();
    shotDone(); // (a note let go before its screenshot: its line still printed)

    const double seconds = static_cast<double>(samples.size()) / rate;
    flashUntil           = realtime + flashSeconds;
    if (seconds < minSeconds)
    {
        dropContext(baseName);
        Con_Printf("VR notes: too short, dropped\n");
        haptics::pulse(HAND_OFF, 0.03f, 0.3f, 120.f);
        flashText = "Voice note too short: dropped";
        return;
    }
    flashText = "Voice note saved";
    {
        // The note's .txt gets the device actually opened, and the silence if the whole note was zeros (the context was
        // written at the note's start on the pool: waited for, then appended to).
        const za::String context = baseName + ".txt";
        pollFiles(true, &context); // Other notes and screenshot encodes can still be in flight.
        FILE* f = fopen(context.cStr(), "ab");
        if (f)
        {
            const za::String line = heardAny ? va("audio device: %s\n", noteDevice.cStr())
                                             : va("audio device: %s\naudio: silent (all zero) from %s\n",
                                                  noteDevice.cStr(),
                                                  noteDevice.cStr());
            fwrite(line.cStr(), 1, line.size(), f);
            fclose(f);
        }
        if (!heardAny)
        {
            q_snprintf(silentFlash,
                       sizeof(silentFlash),
                       "Voice note SILENT: microphone %s gave only zeros -- check vr_note_device",
                       noteDevice.cStr());
            flashText = silentFlash;
            Con_Printf("VR notes: the whole note is digital silence (microphone \"%s\"): check vr_note_device\n",
                       noteDevice.cStr());
        }
        silentWarn = false;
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
        meterRetryAt     = 0.0; // (it opened: once closed, wanted again, opened again at once)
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
            micbroker::closeCapture(id);
        }
        else
        {
            meterClosing = jobs::async([id]()
            {
                micbroker::closeCapture(id);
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

void noteUp_f()
{
    if (!byButton)
    {
        stop();
    }
}

// +voicenote: the keyboard's hold-to-record key (M by default; Key Setup), the flat screen's way to a note (a
// headset's too). With Voice Notes off it says so and records nothing: the microphone is never opened unasked. (Its key
// works with a menu open too: Quake/keys.c, Key_IsVoiceNote.) -voicenote: noteUp_f.
void voiceNoteDown_f()
{
    if (vr_notes.value == 0.f)
    {
        if (!recording)
        {
            Con_Printf("Voice notes are off: Debug > Voice Notes (vr_notes 1)\n");
            flashText  = "Voice notes are off (Debug > Voice Notes)";
            flashUntil = realtime + flashSeconds;
        }
        return;
    }
    voicenotesStart(false);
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

// The flat screen's line (gl_screen.c SCR_DrawVoiceNote): "REC 0:12" while a note records, then the short confirmation;
// null in a headset (its own, floating in the view: frame()) and until the note's screenshot is taken.
[[nodiscard]] const char* indicator()
{
    if (vrActive() || shotPending)
    {
        return nullptr;
    }
    if (recording && silentWarn)
    {
        return silentFlash;
    }
    if (recording)
    {
        const int seconds = static_cast<int>(
            static_cast<double>(samples.size()) / rate); // (the sound recorded: fast mode too)
        q_snprintf(indicatorText, sizeof(indicatorText), "REC %d:%02d  voice note", seconds / 60, seconds % 60);
        return indicatorText;
    }
    return flashText && realtime < flashUntil ? flashText : nullptr;
}

// ----------------------------------------------------------------------------
// vr_note_test [menu]: a note recorded with the keyboard's key (Key_Event on M bound to +voicenote, Voice Notes on, a test
// tone for the microphone), in a map, VR or flat-screen (-flatscreenmode); `menu`: with the main menu open. Checks: the key
// starts and ends the note, fires and moves nothing while held; the files (.txt with its "mode:" first line matching the
// mode, map, position, view, skill; .wav over the shortest note; the screenshot); flat: no indicator until the screenshot is
// taken, REC after it, "Voice note saved" after. Prints `vr_note_test: N passed, M failed` (a give-up: FAIL timed out).

constexpr const char* noteTestName   = "vr_note_test";
constexpr int         noteTestKey    = 'm';
constexpr int         noteTestGiveUp = 900; // per phase, if the recording or its writer stalls

struct NoteTest
{
    int            step   = 0; // 0 idle; 1 the key held; 2 let go, the files being written
    int            frames = 0;
    bool           menu   = false;
    testkit::Tally tally;
    za::String     oldBind; // the key's binding, put back after
    float          notes = 0.f, tone = 0.f;
    glm::vec3      origin{0.f};
    bool           silent     = false; // vr_note_test silent: the source gives zeros (vr_test_note_silent)
    float          keptSilent = 0.f;
    bool           warned     = false; // the silence warning came up while recording
    bool           started = false, fired = false, moved = false, shownEarly = false, shownRec = false;
    za::String     base;
};
// seat-shared: the test's
NoteTest noteTest;

[[nodiscard]] za::String readFile(const za::String& path)
{
    za::String text;
    FILE*      f = fopen(path.cStr(), "rb");
    if (f)
    {
        char buffer[1024];
        for (size_t got; (got = fread(buffer, 1, sizeof(buffer), f)) > 0;)
        {
            text.append(za::StringView{buffer, got});
        }
        fclose(f);
    }
    return text;
}

void noteTestEnd()
{
    Key_SetBinding(noteTestKey, noteTest.oldBind.empty() ? nullptr : noteTest.oldBind.cStr());
    Cvar_SetValueQuick(&vr_notes, noteTest.notes);
    Cvar_SetValueQuick(&vr_test_note_tone, noteTest.tone);
    Cvar_SetValueQuick(&vr_test_note_silent, noteTest.keptSilent);
    if (noteTest.menu && key_dest == key_menu)
    {
        M_ToggleMenu_f(); // (the main menu: closed)
    }
    noteTest.step = 0;
    noteTest.tally.verdict(noteTestName);
}

void noteTestFrame()
{
    NoteTest& t = noteTest;
    if (t.step == 0)
    {
        return;
    }
    t.frames++;
    testkit::Tally& tally = t.tally;
    if (t.step == 1)
    {
        if (recording)
        {
            t.started = true;
            t.base    = baseName;
        }
        const seatinput_t* in = CL_SeatInput();
        t.fired               = t.fired || (in->attack.state & 1);
        t.moved = t.moved ||
                  ((in->forward.state | in->back.state | in->moveleft.state | in->moveright.state | in->jump.state) & 1);
        const entity_t& player = cl_entities[cl.viewentity];
        t.moved = t.moved || glm::distance(glm::vec3{player.origin[0], player.origin[1], player.origin[2]}, t.origin) > 4.f;
        if (recording && shotPending && indicator())
        {
            t.shownEarly = true;
        }
        if (recording && !shotPending && indicator() && !ZA_STRNCMP(indicator(), "REC", 3))
        {
            t.shownRec = true;
        }
        t.warned = t.warned || silentWarn;
        // The tone advances by host_frametime. A fixed frame count can be shorter than a valid
        // note on a fast headset or an uncapped flat client.
        const double required = t.silent ? silentWarnSeconds : minSeconds;
        if (noteRecordedSeconds() > required || t.frames >= noteTestGiveUp)
        {
            Key_Event(noteTestKey, false);
            t.step   = 2;
            t.frames = 0;
        }
        return;
    }
    if (recording || !pendingFiles.empty())
    {
        if (t.frames > noteTestGiveUp)
        {
            tally.check(false, noteTestName, "timed out (the note still recording, or its files not written)");
            noteTestEnd();
        }
        return;
    }
    const bool vr = vrActive();
    Con_Printf("%s: note %s (%s%s), screenshot %s\n",
               noteTestName,
               t.base.cStr(),
               modeName(),
               t.menu ? ", the menu open" : "",
               lastShot.empty() ? "none" : lastShot.cStr());
    tally.check(t.started, noteTestName, "the key (M, +voicenote) started a note");
    tally.check(!t.fired, noteTestName, "nothing fired while it was held");
    tally.check(!t.moved, noteTestName, "nothing moved while it was held");
    const za::String text = readFile(t.base + ".txt");
    tally.check(text.startsWith(vr ? "mode: VR\n" : "mode: flat-screen\n"), noteTestName, "the .txt's first line: its mode");
    tally.check(text.contains("\nmap: ") && text.contains("\nposition: ") && text.contains("\nview: ") &&
                    text.contains("\nskill: "),
                noteTestName,
                "the .txt: map, position, view, skill");
    long wav = 0;
    tally.check(fileExists(t.base + ".wav", &wav) && wav > 44 + static_cast<long>(minSeconds * wantedRate * 2),
                noteTestName,
                "the .wav saved, longer than the shortest note");
    tally.check(text.contains("\naudio device: a test tone\n"), noteTestName, "the .txt: the audio device opened");
    tally.check(text.contains("\naudio: silent (all zero) from a test tone\n") == t.silent,
                noteTestName,
                t.silent ? "silent source: the .txt says audio: silent" : "a tone: the .txt has no silence line");
    tally.check(t.warned == t.silent, noteTestName, t.silent ? "silent source: the warning came up" : "a tone: no warning");
    tally.check(!lastShot.empty() && fileExists(za::String{com_gamedir} + "/" + lastShot), noteTestName, "the screenshot saved");
    tally.check(!t.shownEarly, noteTestName, "no indicator before the screenshot was taken");
    if (!vr)
    {
        tally.check(t.shownRec, noteTestName, "flat: REC shown while recording");
        tally.check(indicator() && (t.silent ? !ZA_STRNCMP(indicator(), "Voice note SILENT", 17)
                                             : !ZA_STRCMP(indicator(), "Voice note saved")),
                    noteTestName,
                    "flat: the confirmation after (\"saved\", or the silence said)");
    }
    noteTestEnd();
}

void noteTest_f()
{
    NoteTest& t = noteTest;
    if (t.step != 0 || recording)
    {
        Con_Printf("%s: already running, or a note is being recorded\n", noteTestName);
        return;
    }
    if (cls.state != ca_connected || !cl.worldmodel)
    {
        Con_Printf("%s: needs a map\n", noteTestName);
        testkit::verdict(noteTestName, 0, 1);
        return;
    }
    t            = NoteTest{};
    t.menu       = Cmd_Argc() > 1 && !q_strcasecmp(Cmd_Argv(1), "menu");
    t.silent     = Cmd_Argc() > 1 && !q_strcasecmp(Cmd_Argv(1), "silent");
    t.keptSilent = vr_test_note_silent.value;
    Cvar_SetValueQuick(&vr_test_note_silent, t.silent ? 1.f : 0.f);
    t.notes   = vr_notes.value;
    t.tone    = vr_test_note_tone.value;
    t.oldBind = Key_Seat()->bindings[noteTestKey] ? Key_Seat()->bindings[noteTestKey] : "";
    Key_SetBinding(noteTestKey, "+voicenote");
    Cvar_SetValueQuick(&vr_notes, 1.f);
    Cvar_SetValueQuick(&vr_test_note_tone, 440.f);
    const entity_t& player = cl_entities[cl.viewentity];
    t.origin               = glm::vec3{player.origin[0], player.origin[1], player.origin[2]};
    lastShot.clear();
    if (t.menu && key_dest != key_menu)
    {
        M_ToggleMenu_f();
    }
    t.tally.check(!t.menu || key_dest == key_menu, noteTestName, "the menu opened");
    Con_Printf("%s: key_dest %d, the key %s, bound to %s\n",
               noteTestName,
               static_cast<int>(key_dest),
               Key_Seat()->down[noteTestKey] ? "down" : "up",
               Key_Seat()->bindings[noteTestKey] ? Key_Seat()->bindings[noteTestKey] : "nothing");
    Key_Event(noteTestKey, true);
    t.step = 1;
}

} // namespace

void init()
{
    Cmd_AddCommand("+voicenote", voiceNoteDown_f);
    Cmd_AddCommand("-voicenote", noteUp_f);
    Cmd_AddCommand("vr_note_test", noteTest_f);
    Cmd_AddCommand("vr_note_devices", devices_f);
    Cmd_AddCommand("vr_note_context", context_f);
    Cmd_AddCommand("vr_note_replay_stats", replayStats_f);
}

void defaultKey()
{
    if (vr_note_keys.value >= 1.f)
    {
        return;
    }
    int        bound = -1;
    const int  key   = 'm';
    const auto kb    = Key_Seat()->bindings[key];
    if (Key_GetKeysForCommand("+voicenote", &bound, 1, KDM_ANY) == 0 && (!kb || !kb[0]))
    {
        Key_SetBinding(key, "+voicenote");
    }
    Cvar_SetValueQuick(&vr_note_keys, 1.f);
}

void frame()
{
    notectx::frame();
    pollFiles(false);
    meterDebug();
    meterFrame();
    if (shotPending && ++shotFrames > shotWaitFrames)
    {
        shotDone();
    }
    noteTestFrame();
    if (!recording)
    {
        // A headset's confirmation, where REC was (the flat screen's: indicator()).
        if (vrActive() && flashText && realtime < flashUntil)
        {
            const hands::State& hs = hands::current();
            if (hs.valid)
            {
                const float     m2u = units::metresToUnits();
                const glm::vec3 fwd = hands::forward(glm::vec3{0.f, hs.headAngles.y, 0.f});
                const glm::vec3 at  = hs.head + fwd * (0.7f * m2u) - glm::vec3{0.f, 0.f, 0.28f * m2u};
                text3d::queue(flashText, at, glm::vec3{0.f, hs.headAngles.y, 0.f}, text3d::Align::Centre, 0.05f);
            }
        }
        return;
    }
    take();
    const double seconds = realtime - startTime;
    if (seconds > maxSeconds)
    {
        stop();
        return;
    }

    // "REC 0:12", small and low in the view (the hand is at the mouth, right before the eyes); not until the note's
    // screenshot is taken (it would be in the picture). The flat screen's: indicator().
    if (vrActive() && !shotPending)
    {
        const hands::State& s = hands::current();
        if (s.valid)
        {
            char text[32];
            q_snprintf(text,
                       sizeof(text),
                       "REC %d:%02d",
                       static_cast<int>(samples.size() / rate) / 60,
                       static_cast<int>(samples.size() / rate) % 60);
            const float     m2u = units::metresToUnits();
            const glm::vec3 fwd = hands::forward(glm::vec3{0.f, s.headAngles.y, 0.f});
            const glm::vec3 at  = s.head + fwd * (0.7f * m2u) - glm::vec3{0.f, 0.f, 0.28f * m2u};
            text3d::queue(text, at, glm::vec3{0.f, s.headAngles.y, 0.f}, text3d::Align::Centre, 0.07f);
            if (silentWarn)
            {
                text3d::queue(silentFlash,
                              at - glm::vec3{0.f, 0.f, 0.06f * m2u},
                              glm::vec3{0.f, s.headAngles.y, 0.f},
                              text3d::Align::Centre,
                              0.035f);
            }
        }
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

// A menu note (the note icon on each row at developer level, vr_menu.cpp): the menu's Enter, click or trigger stops it
// (VR_Menu_Key), not the off hand's release. title is the note's one-line "page > entry" (the menu's status line under
// the list shows it); lines are its "menu:" context lines for the .txt, one "key: value" each. With Voice Notes off it
// says so and records nothing.
void startMenuNote(const char* title, const char* lines)
{
    if (vr_notes.value == 0.f)
    {
        if (!recording)
        {
            Con_Printf("Voice notes are off: Debug > Voice Notes (vr_notes 1)\n");
            flashText  = "Voice notes are off (Debug > Voice Notes)";
            flashUntil = realtime + flashSeconds;
        }
        return;
    }
    if (recording)
    {
        return; // (an ordinary note up: it stays an ordinary one, untagged -- reviewfix)
    }
    menuNoteContext.clear();
    menuNoteTitle.clear();
    if (lines)
    {
        menuNoteContext = za::String(lines);
    }
    if (title)
    {
        menuNoteTitle = za::String(title);
    }
    voicenotesStart(false);
    if (!recording) // (a start that did not take, no microphone: leave no context for a later note)
    {
        menuNoteContext.clear();
        menuNoteTitle.clear();
    }
}

void stopMenuNote()
{
    stop();
}

[[nodiscard]] bool recordingNow()
{
    return recording;
}

// A menu note's one-line "page > entry" while one records (null: no menu note), for the menu's status line under the
// list.
[[nodiscard]] const char* menuNoteTarget()
{
    return recording && !menuNoteTitle.empty() ? menuNoteTitle.cStr() : nullptr;
}

// The last note's base name, and how many of its files are still being written on the pool (vr_menu_note_test).
[[nodiscard]] const char* lastNoteBase()
{
    return baseName.cStr();
}

[[nodiscard]] int noteFilesPending()
{
    return static_cast<int>(pendingFiles.size());
}

// The seconds the note recording now has gathered (vr_menu_note_test holds its start until this passes the shortest
// note, whatever the frame rate): the samples' count over the rate, 0 when nothing records.
[[nodiscard]] double noteRecordedSeconds()
{
    return recording ? static_cast<double>(samples.size()) / rate : 0.0;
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
        opened.id = micbroker::openCapture(name.empty() ? nullptr : name.cStr(), &want, &have, SDL_AUDIO_ALLOW_FREQUENCY_CHANGE);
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
    if (!s.valid || !vrActive()) // (flat play poses hands too: no head, and no reason to open a microphone)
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
    lastShot = name;
    shotDone(); // (a note's screenshot: taken, its indicator may show now)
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

extern "C" const char* VR_VoiceNoteIndicator(int* recording)
{
    using namespace qvr::voicenotes;
    const char* text = indicator();
    *recording       = text && !ZA_STRNCMP(text, "REC", 3) ? 1 : 0;
    return text;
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
