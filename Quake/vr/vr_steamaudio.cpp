// vr_steamaudio.cpp -- Steam Audio loaded at run time; see vr_steamaudio.hpp.

#include "vr_steamaudio.hpp"
#include "q_stdinc.h"
#include "console.h"
#include "SDL_loadso.h"

#if defined(SDL_FRAMEWORK) || defined(NO_SDL_CONFIG)
    #include <SDL2/SDL.h>
#else
    #include "SDL.h"

    #include "Zancle/Base/Swap.hpp"
    #include "Zancle/Concurrency/AtomicMutex.hpp"
    #include "Zancle/Concurrency/LockGuard.hpp"
    #include "Zancle/String/String.hpp"
    #include "Zancle/String/ToString.hpp"

#endif


namespace qvr::steamaudio
{

namespace
{

#if defined(_WIN32)
constexpr const char* libraryName = "phonon.dll";
#elif defined(__APPLE__)
constexpr const char* libraryName = "libphonon.dylib";
#else
constexpr const char* libraryName = "libphonon.so";
#endif

struct SteamaudioState
{
    bool       tried{false};
    void*      library{nullptr};
    Api        table;
    bool       ok{false};
    IPLContext context{nullptr};
    za::String status{"not tried"};
};
SteamaudioState steamaudioState;

// Steam Audio's log (any thread): kept here, printed by flushLog on the main thread.
struct Log
{
    za::AtomicMutex mutex;
    za::String      pending;
};
Log logged;

void IPLCALL logMessage(IPLLogLevel level, const char* message)
{
    if (level != IPL_LOGLEVEL_WARNING && level != IPL_LOGLEVEL_ERROR)
    {
        return;
    }
    const za::LockGuard lock{logged.mutex};
    if (logged.pending.size() < 4096)
    {
        logged.pending += level == IPL_LOGLEVEL_ERROR ? "Steam Audio error: " : "Steam Audio warning: ";
        logged.pending += message ? message : "";
        if (logged.pending.empty() || logged.pending.back() != '\n')
        {
            logged.pending += '\n';
        }
    }
}

void unload()
{
    if (steamaudioState.context && steamaudioState.table.iplContextRelease)
    {
        steamaudioState.table.iplContextRelease(&steamaudioState.context);
    }
    steamaudioState.context = nullptr;
    if (steamaudioState.library)
    {
        SDL_UnloadObject(steamaudioState.library);
    }
    steamaudioState.library = nullptr;
    steamaudioState.table   = Api{};
    steamaudioState.ok      = false;
}

void load()
{
    steamaudioState.tried   = true;
    steamaudioState.library = SDL_LoadObject(libraryName);
    if (!steamaudioState.library)
    {
        steamaudioState.status = za::String{libraryName} + " not found: Quake's own panning";
        return;
    }
    bool       missing = false;
    za::String missingName;
#define QVR_IPL_LOAD(name)                                                               \
    steamaudioState.table.name = reinterpret_cast<decltype(steamaudioState.table.name)>( \
        SDL_LoadFunction(steamaudioState.library, #name));                               \
    if (!steamaudioState.table.name && !missing)                                         \
    {                                                                                    \
        missing     = true;                                                              \
        missingName = #name;                                                             \
    }
    QVR_IPL_FUNCTIONS(QVR_IPL_LOAD)
#undef QVR_IPL_LOAD
    if (missing)
    {
        steamaudioState.status = za::String{libraryName} + " has no " + missingName + ": Quake's own panning";
        unload();
        return;
    }

    IPLContextSettings settings{};
    settings.version     = STEAMAUDIO_VERSION;
    settings.logCallback = logMessage;
    settings.simdLevel   = IPL_SIMDLEVEL_AVX2; // (AVX-512 can throttle the clock: Steam Audio's own advice)
    if (steamaudioState.table.iplContextCreate(&settings, &steamaudioState.context) != IPL_STATUS_SUCCESS ||
        !steamaudioState.context)
    {
        steamaudioState.status = za::String{libraryName} + " refused the context (another version than " +
                                 za::toString(STEAMAUDIO_VERSION_MAJOR) + "." + za::toString(STEAMAUDIO_VERSION_MINOR) +
                                 "?): Quake's own panning";
        steamaudioState.context = nullptr;
        unload();
        return;
    }
    steamaudioState.ok     = true;
    steamaudioState.status = za::String{"loaded "} + libraryName + " (Steam Audio " +
                             za::toString(STEAMAUDIO_VERSION_MAJOR) + "." + za::toString(STEAMAUDIO_VERSION_MINOR) +
                             "." + za::toString(STEAMAUDIO_VERSION_PATCH) + ")";
}

} // namespace

const Api* api()
{
    if (!steamaudioState.tried)
    {
        load();
        Con_DPrintf("Steam Audio: %s\n", steamaudioState.status.cStr());
    }
    return steamaudioState.ok ? &steamaudioState.table : nullptr;
}

IPLContext context()
{
    return api() ? steamaudioState.context : nullptr;
}

const char* status()
{
    return steamaudioState.status.cStr();
}

void flushLog()
{
    za::String text;
    {
        const za::LockGuard lock{logged.mutex};
        if (logged.pending.empty())
        {
            return;
        }
        za::genericSwap(text, logged.pending);
    }
    Con_Printf("%s", text.cStr());
}

void shutdown()
{
    flushLog();
    // The context released; the library stays loaded until the process ends (nothing needs it gone, and a library
    // with threads of its own is safest left to the process's exit).
    if (steamaudioState.context && steamaudioState.table.iplContextRelease)
    {
        steamaudioState.table.iplContextRelease(&steamaudioState.context);
    }
    steamaudioState.context = nullptr;
    steamaudioState.ok      = false;
    steamaudioState.status  = "shut down";
}

} // namespace qvr::steamaudio
