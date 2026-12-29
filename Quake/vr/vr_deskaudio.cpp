#include "console.h"
#include "q_defs.h"
#include "common.h"
#include "cmd.h"
#include "client.h"
#include "host.h"
// vr_deskaudio.cpp -- mixedseats phase 4: the flat-screen player's sound beside the headset's (vr_deskaudio.hpp).
#include "vr_deskaudio.hpp"

#include "cvars/vr_cvars_misc_c.hpp"
#include "vr_api_content.h"
#include "cvar.h"
#include "q_sound.h"
#include "vr_main.hpp"
#include "vr_seat.hpp"

#include "q_sdl.h"

#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Concurrency/Atomic.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/String/String.hpp"

namespace qvr::deskaudio
{

namespace
{

constexpr int   chunkMax         = 2048;  // snd_mix.c's PAINTBUFFER_SIZE: the most one VR_DeskAudioOut gets
constexpr float queueTrimSeconds = 0.12f; // soft high-water: smoothly trim 1 frame/chunk to match clock drift
constexpr float queueMaxSeconds  = 0.50f; // emergency hard-clear threshold (e.g., OS suspend/resume)

// seat-shared: the desk player's output (one desk seat, one device)
struct DeskaudioState
{
    Mode                   mode     = None;
    bool                   testSink = false;
    SDL_AudioDeviceID      device   = 0;        // his own output (Own; 0: the test's sink or none)
    za::String             opened;              // its name
    za::String             failed;              // a name that would not open (shared till the setting changes)
    za::String             lastName;            // vr_coop_flatseat_audio as last seen
    za::Atomic<int>        drops{0};            // the queue cleared (vr_coop_flatseat_audio_devices tells)
    short                  out[chunkMax * 2]{}; // a chunk converted for his device (the mix's thread)
    za::Vector<za::String> names;               // the output devices (refreshDevices; [0] "" Default)
    za::Vector<za::String> labels;              // as the menu shows them
} state;

[[nodiscard]] bool sameAsHeadset(const char* name)
{
    int         rate = 0, channels = 0;
    const char* def = SNDDMA_DefaultDevice(&rate, &channels);
    return def && def[0] && !ZA_STRCMP(def, name);
}

void closeDevice()
{
    if (state.device)
    {
        S_MixJoin();
        SDL_CloseAudioDevice(state.device);
        state.device = 0;
    }
    state.opened = "";
}

[[nodiscard]] bool openDevice(const char* name)
{
    closeDevice();
    SDL_AudioSpec want{};
    SDL_AudioSpec have{};
    want.freq                  = shm->speed;
    want.format                = AUDIO_S16SYS;
    want.channels              = 2;
    want.samples               = 1024;
    want.callback              = nullptr; // (fed by SDL_QueueAudio as the mix paints)
    const SDL_AudioDeviceID id = SDL_OpenAudioDevice(name, 0, &want, &have, 0);
    if (!id)
    {
        Con_Printf("Local co-op: the flat-screen player's audio output \"%s\" did not open (%s): his sound shares yours\n",
                   name,
                   SDL_GetError());
        return false;
    }
    S_MixJoin();
    state.device = id;
    state.opened = name;
    SDL_PauseAudioDevice(id, 0);
    return true;
}

void devices_f()
{
    S_MixJoin();
    // (SDL's list, not the menu's: its rows keep pointing at refreshDevices' labels)
    Con_Printf("Desk player audio outputs (vr_coop_flatseat_audio, now \"%s\"; \"\": the default, the headset's):\n",
               vr_coop_flatseat_audio.string);
    const int n = shm ? SDL_GetNumAudioDevices(0) : 0;
    for (int i = 0; i < n; i++)
    {
        const char* name = SDL_GetAudioDeviceName(i, 0);
        Con_Printf("  \"%s\"%s\n", name ? name : "", name && sameAsHeadset(name) ? " (the default: shared)" : "");
    }
    Con_Printf("Now: %s; his queue caught up %d times\n",
               state.mode == Own      ? (state.testSink ? "his own output (the test's sink)" : "his own output")
               : state.mode == Shared ? "shared with the headset's"
                                      : "no flat-screen player",
               state.drops.loadRelaxed());
}

} // namespace

void init()
{
    Cmd_AddCommand("vr_coop_flatseat_audio_devices", devices_f);
}

void shutdown()
{
    closeDevice();
    state.mode     = None;
    state.testSink = false;
}

void frame()
{
    Mode want = None;
    if (shm && headsetUp() && seat::deskJoined() > 0)
    {
        const char* name = vr_coop_flatseat_audio.string;
        if (ZA_STRCMP(name, state.lastName.cStr()) != 0)
        {
            state.lastName = name;
            state.failed   = ""; // (another choice: tried again)
        }
        if (state.testSink)
        {
            want = Own;
            closeDevice();
        }
        else if (!name[0] || sameAsHeadset(name) || !ZA_STRCMP(name, state.failed.cStr()))
        {
            want = Shared;
        }
        else if (ZA_STRCMP(name, state.opened.cStr()) == 0 && state.device)
        {
            want = Own;
        }
        else if (openDevice(name))
        {
            want = Own;
        }
        else
        {
            state.failed = name;
            want         = Shared;
        }
    }
    if (want != Own || state.testSink)
    {
        closeDevice();
    }
    if (want != state.mode)
    {
        S_MixJoin();
        state.mode = want;
        if (want != None)
        {
            Con_Printf("Local co-op: the flat-screen player's sound %s\n",
                       want == Own
                           ? (state.testSink ? "on his own output (the test's sink)" : va("on \"%s\"", state.opened.cStr()))
                           : "shares the headset's output");
        }
    }
}

Mode mode()
{
    return state.mode;
}

void setTestSink(const bool on)
{
    state.testSink = on;
    frame();
}

void refreshDevices()
{
    state.names.clear();
    state.labels.clear();
    state.names.pushBack(za::String{""});
    state.labels.pushBack(za::String{"Default (system): shared"});
    const int n = shm ? SDL_GetNumAudioDevices(0) : 0;
    for (int i = 0; i < n; i++)
    {
        const char* name = SDL_GetAudioDeviceName(i, 0);
        if (!name || !name[0])
        {
            continue;
        }
        state.names.pushBack(za::String{name});
        za::String label{name};
        if (sameAsHeadset(name))
        {
            label += " (shared)";
        }
        state.labels.pushBack(label);
    }
}

int deviceCount()
{
    return static_cast<int>(state.labels.size());
}

const char* deviceLabel(const int i)
{
    return i >= 0 && i < deviceCount() ? state.labels[static_cast<za::SizeT>(i)].cStr() : "";
}

int deviceChosen()
{
    for (int i = 1; i < static_cast<int>(state.names.size()); i++)
    {
        if (!ZA_STRCMP(state.names[static_cast<za::SizeT>(i)].cStr(), vr_coop_flatseat_audio.string))
        {
            return i;
        }
    }
    return 0;
}

void chooseDevice(const int i)
{
    Cvar_Set("vr_coop_flatseat_audio",
             i > 0 && i < static_cast<int>(state.names.size()) ? state.names[static_cast<za::SizeT>(i)].cStr() : "");
}

} // namespace qvr::deskaudio

using namespace qvr;

extern "C" int VR_DeskAudioMode()
{
    return static_cast<int>(deskaudio::state.mode);
}

extern "C" float VR_DeskAudioLevel()
{
    return za::clamp(vr_coop_flatseat_audio_level.value, 0.f, 1.f);
}

extern "C" void VR_DeskAudioOut(const portable_samplepair_t* buffer, const int count)
{
    deskaudio::DeskaudioState& s = deskaudio::state;
    if (!s.device || count <= 0)
    {
        return; // (the test's sink: painted and measured, nowhere to go)
    }
    const int n = count < deskaudio::chunkMax ? count : deskaudio::chunkMax;
    for (int i = 0; i < n; i++)
    {
        s.out[i * 2]     = static_cast<short>(za::clamp(buffer[i].left / 256, -32768, 32767));
        s.out[i * 2 + 1] = static_cast<short>(za::clamp(buffer[i].right / 256, -32768, 32767));
    }
    const Uint32 queued = SDL_GetQueuedAudioSize(s.device);
    const Uint32 trim   = static_cast<Uint32>(static_cast<float>(shm->speed) * deskaudio::queueTrimSeconds) * 4u;
    const Uint32 most   = static_cast<Uint32>(static_cast<float>(shm->speed) * deskaudio::queueMaxSeconds) * 4u;
    if (queued > most)
    {
        SDL_ClearQueuedAudio(s.device); // emergency catch-up (e.g. OS suspend)
        s.drops.fetchAddRelaxed(1);
    }
    int outFrames = n;
    if (queued > trim && queued <= most && n > 4)
    {
        const int mid = n / 2;
        s.out[mid * 2] = static_cast<short>((static_cast<int>(s.out[mid * 2]) + static_cast<int>(s.out[(mid + 1) * 2])) / 2);
        s.out[mid * 2 + 1] = static_cast<short>(
            (static_cast<int>(s.out[mid * 2 + 1]) + static_cast<int>(s.out[(mid + 1) * 2 + 1])) / 2);
        for (int i = mid + 1; i + 1 < n; i++)
        {
            s.out[i * 2]     = s.out[(i + 1) * 2];
            s.out[i * 2 + 1] = s.out[(i + 1) * 2 + 1];
        }
        outFrames = n - 1;
    }
    SDL_QueueAudio(s.device, s.out, static_cast<Uint32>(outFrames) * 4u);
}
