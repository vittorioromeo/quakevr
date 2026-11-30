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
[[nodiscard]] void* libOpen(const char* path);        // nullptr if it can't be loaded (lastError())
[[nodiscard]] void* libFindLoaded(const char* name); // only one already in the process (never loads it), else nullptr
[[nodiscard]] void* libSymbol(void* lib, const char* name);
void libClose(void* lib);
[[nodiscard]] unsigned long lastError(); // GetLastError (0 elsewhere)

// ---- Process and thread ----
[[nodiscard]] double processCpuSeconds(); // the process's CPU time, all its threads (user + kernel); 0 if not known
[[nodiscard]] double processAgeSeconds(); // since the process was created (the wall clock); < 0 if not known
[[nodiscard]] za::U64 threadCycles();     // the calling thread's CPU cycles so far; 0 if not known
void comInitThread();                     // COM on this worker thread (multithreaded; WASAPI's devices), else nothing
// Sleeps about `seconds` on a high-resolution waitable timer (Windows 10 1803 and later; made on the first call):
// false without one (and elsewhere). 0 seconds: whether there is one. (vr_sleep.cpp's frame cap)
[[nodiscard]] bool hiResSleep(double seconds);

// ---- Files ----
struct FileIdentity
{
    za::U64 volume{0};
    za::U64 index{0};
    bool directory{false};
};
// The identity of `path` (UTF-8; links and junctions followed): false if it can't be opened (not there).
[[nodiscard]] bool fileIdentity(const char* path, FileIdentity& out);

// A folder's change notifications (writes, names, sizes; not its subfolders): nullptr where there are none.
[[nodiscard]] void* dirWatchOpen(const char* folder);
[[nodiscard]] bool dirWatchChanged(void* watch); // a change since the last call (the next one asked for)
void dirWatchClose(void* watch);

// ---- Crashes caught ----
struct Fault
{
    unsigned code{0}; // 0 none; else the exception's code
    void* address{nullptr};
    za::U64 access{0}; // 0 read, 1 write, 8 execute
    za::U64 target{0}; // the address read or written
};
// fn(ctx) under a structured exception handler (Windows, MSVC/clang-cl; elsewhere just called): false, with `fault`
// filled, if it crashed (an access violation, an in-page error, an illegal or privileged instruction, an integer
// division by zero, bounds exceeded). No object with a destructor is unwound out of fn.
[[nodiscard]] bool guardedRun(void (*fn)(void*), void* ctx, Fault& fault);
// "an access violation reading 0x0 in some.dll+0x9a668" (elsewhere "fault <code>").
void describeFault(const Fault& fault, char* out, za::SizeT size);

// `size` bytes readable and writable just before an unreadable page: the bytes' end (nullptr where there is none).
[[nodiscard]] unsigned char* guardPageAlloc(za::SizeT size);
void guardPageFree(unsigned char* end, za::SizeT size);

// ---- Desktop ----
struct ForegroundWindow
{
    char program[96]{};
    char title[160]{};
    unsigned long pid{0};
    bool ours{false}; // the game's own window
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

// ---- The GL context (wgl: HGLRC, HDC as void*; nullptr elsewhere) ----
[[nodiscard]] void* glCurrentContext();
[[nodiscard]] void* glCurrentDC();
bool glMakeCurrent(void* dc, void* context);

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

} // namespace qvr::plat

#endif // QVR_VR_PLATFORM_H
