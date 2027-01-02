// QVR (build speed, includes10): the operating system's services that several files need, behind plain types, so that
// they never include <windows.h> (its ~330 ms a TU): libraries, process and thread times, COM on a worker, a file's
// identity, a guarded call (a crash inside a runtime caught), a guard page, the foreground window, the local time,
// the GL context's handles, the registry's strings and the shell's "open". One TU per OS: vr_platform_win.cpp (Windows),
// vr_platform_posix.cpp (Linux, Android: what each file did there before, often nothing).
// What still needs <windows.h> itself: docs/vr-port/BUILD_SPEED.md, "windows.h behind vr_platform.h".

#ifndef QVR_VR_PLATFORM_H
#define QVR_VR_PLATFORM_H

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/SizeT.hpp"

namespace qvr::plat
{

// ---- Libraries (LoadLibraryA / dlopen) ----
[[nodiscard]] void* libOpen(const char* path);       // nullptr if it can't be loaded (lastError())
[[nodiscard]] void* libFindLoaded(const char* name); // only one already in the process (never loads it), else nullptr
[[nodiscard]] void* libSymbol(void* lib, const char* name);
void                libClose(void* lib);
[[nodiscard]] unsigned long lastError(); // GetLastError (0 elsewhere)

// ---- Process and thread ----
[[nodiscard]] double  processCpuSeconds(); // the process's CPU time, all its threads (user + kernel); 0 if not known
[[nodiscard]] double  processAgeSeconds(); // since the process was created (the wall clock); < 0 if not known
[[nodiscard]] za::U64 threadCycles();      // the calling thread's CPU cycles so far; 0 if not known
// The calling thread so far (snd_mixtrace: was a long mix running, waiting or not scheduled): its CPU time (< 0 if not
// known), the times it was taken off its core (preempted) and gave it up (a wait), its page faults (Linux/Android:
// getrusage's; Windows: the CPU time only, in the scheduler's ticks).
struct ThreadUsage
{
    double    cpuSeconds{-1.0};
    long long preempted{0}, waited{0}, faults{0};
};
[[nodiscard]] ThreadUsage threadUsage();
// Every thread of this process below normal priority raised to it, a driver's own too (Windows; else nothing). A quit's: NVIDIA's
// idle-priority helper can hold the loader lock, which each thread's end and the process's own wait for.
void threadsNormalPriority();
void endProcess(int code); // now: no destructor, no atexit, no DLL told (their locks may be held by a thread that is stuck)
void comInitThread();      // COM on this worker thread (multithreaded; WASAPI's devices), else nothing
// Sleeps about `seconds` on a high-resolution waitable timer (Windows 10 1803 and later; made on the first call):
// false without one (and elsewhere). 0 seconds: whether there is one. (vr_sleep.cpp's frame cap)
[[nodiscard]] bool hiResSleep(double seconds);
// Windows 11 slows a process whose window is covered, minimized or in the background (its timers' resolution, its
// threads on slower cores): on: never this one; off: as Windows decides. (VR's: the headset plays on)
void fullSpeedInBackground(bool on);
// On a hybrid Windows CPU, prefer its fast cores for the calling thread. Returns the
// number of preferred logical processors or zero to keep the scheduler's defaults.
int preferFastCores();
// The calling thread ahead of the normal ones (Windows; else nothing): one the frame waits for, which a blast's work on
// every pool worker must not push off its core or keep from waking.
void aheadOfWorkers();

// ---- Child processes (CreateProcessW / posix_spawn): bs3headers, for vr_relight_process, vr_motion_child, vr_blender ----
struct Spawn
{
    // The program and its arguments (UTF-8; each quoted for it as CommandLineToArgvW reads it back). exe nullptr: this
    // game's own executable. args: nullptr-terminated, or nullptr for none.
    const char*        exe{nullptr};
    const char* const* args{nullptr};
    // Instead of exe and args: a whole command line as typed (Windows: its first word the program; elsewhere run by the
    // shell, in the background). Only with `detached`.
    const char*        commandLine{nullptr};
    const char*        cwd{nullptr}; // its working folder (nullptr or "": ours; elsewhere ignored)
    const char*        log{nullptr}; // its stdout and stderr into this file, created anew (nullptr: none)
    const char* const* env{nullptr}; // "NAME=value" added to our environment for it, nullptr-terminated (nullptr: none)
    bool               belowNormal{false}; // below normal priority
    bool               noWindow{false};    // without a console window (Windows)
    bool               noActivate{false};  // shown without taking the focus (Windows)
    bool detached{false};  // its own console-less process, not kept: spawn returns a non-null token, no handle
    bool endWithUs{false}; // ended with this process, a crash too (Windows: a job object; spawnCloseJob)
};
// The started process (for spawnRunning / spawnStop / spawnId), else nullptr with `error` filled ("can't start it
// (error 2)", "can't write its log ...").
[[nodiscard]] void* spawn(const Spawn& s, char* error, za::SizeT errorSize);
// Still running: true. Else false, `exitCode` its exit code (-1 if not known) and the process released.
[[nodiscard]] bool spawnRunning(void* process, int& exitCode);
void               spawnKill(void* process);         // told to end now (not waited for; spawnStop next)
void               spawnStop(void* process);         // ended (killed, waited for up to 5 s on Windows) and released
[[nodiscard]] int  spawnId(void* process);           // its process id
[[nodiscard]] double spawnCpuSeconds(void* process); // the processor time it has used so far, all threads (-1: not known)
void spawnCloseJob();                                // the endWithUs job object closed (the game is quitting)
// The executable `name` on PATH ("light.exe"): false if there is none.
[[nodiscard]] bool findOnPath(const char* name, char* out, za::SizeT size);

// ---- Network ----
// `name`'s first IPv4 address (getaddrinfo, a datagram socket's; network byte order): false if it has none. Blocks for
// the resolver (vr_netlookup.cpp calls it on a worker). Windows: Winsock started by the caller (net_wins.c).
[[nodiscard]] bool resolveIpv4(const char* name, za::U32& ipv4);

// ---- Files ----
struct FileIdentity
{
    za::U64 volume{0};
    za::U64 index{0};
    bool    directory{false};
};
// The identity of `path` (UTF-8; links and junctions followed): false if it can't be opened (not there).
[[nodiscard]] bool fileIdentity(const char* path, FileIdentity& out);

// A folder's change notifications (writes, names, sizes; not its subfolders): nullptr where there are none.
[[nodiscard]] void* dirWatchOpen(const char* folder);
[[nodiscard]] bool  dirWatchChanged(void* watch); // a change since the last call (the next one asked for)
void                dirWatchClose(void* watch);

// ---- Crashes caught ----
struct Fault
{
    unsigned code{0}; // 0 none; else the exception's code
    void*    address{nullptr};
    za::U64  access{0}; // 0 read, 1 write, 8 execute
    za::U64  target{0}; // the address read or written
};
// fn(ctx) under a structured exception handler (Windows, MSVC/clang-cl; elsewhere just called): false, with `fault`
// filled, if it crashed (an access violation, an in-page error, an illegal or privileged instruction, an integer
// division by zero, bounds exceeded). No object with a destructor is unwound out of fn.
[[nodiscard]] bool guardedRun(void (*fn)(void*), void* ctx, Fault& fault);
// "an access violation reading 0x0 in some.dll+0x9a668" (elsewhere "fault <code>").
void describeFault(const Fault& fault, char* out, za::SizeT size);

// `size` bytes readable and writable just before an unreadable page: the bytes' end (nullptr where there is none).
[[nodiscard]] unsigned char* guardPageAlloc(za::SizeT size);
void                         guardPageFree(unsigned char* end, za::SizeT size);

// ---- Desktop ----
struct ForegroundWindow
{
    char          program[96]{};
    char          title[160]{};
    unsigned long pid{0};
    bool          ours{false}; // the game's own window
};
[[nodiscard]] bool foregroundWindow(ForegroundWindow& out); // false: none, or not known here

struct LocalTime
{
    int hour{0};
    int minute{0};
    int second{0};
    int millisecond{0};
};
[[nodiscard]] bool localTime(LocalTime& out); // false: not known here (the callers use Sys_DoubleTime)

// "open" on a file or folder (Explorer, its program), unless QVR_TEST_HIDDEN is set; false if not done.
bool shellOpen(const char* path);

// ---- The registry (Windows; false elsewhere) ----
enum class RegistryRoot
{
    CurrentUser,
    LocalMachine
};
// The string `value` of `key` ("" its default value): false if there is none.
[[nodiscard]] bool registryString(RegistryRoot root, const char* key, const char* value, char* out, za::SizeT size);
// The name of `key`'s index-th subkey: false past the last.
[[nodiscard]] bool registrySubkey(RegistryRoot root, const char* key, unsigned index, char* out, za::SizeT size);

// An environment variable of this process, for what reads it here: the game's own getenv, and a library's (the OpenXR
// loader, a runtime). Null or empty: none.
void setEnvironment(const char* var, const char* value);

} // namespace qvr::plat

#endif // QVR_VR_PLATFORM_H
