// vr_runlogs.cpp -- every run's logs (always on, cheap: archive/ROUND22.md, "Always-on logs and the bug report") and
// the bug report made from them.
//
// <game folder>/logs/<date>_<time>/, a folder a run (the newest 5 kept: older ones removed as a run starts):
//   - console.log: the console from its first line (buffered, a write a second: LOG_OpenRun);
//   - system.txt: the build, the command line, Windows' version, the GPU and its driver, each VR start's runtime with
//     the API layers and overlays around it, the incidents (below);
//   - qvr_openxr.txt: the VR starts' log (vr_xr_runtime.hpp: what <game folder>/qvr_openxr.txt gets, this run's);
//   - openxr_debug.log: the XR_EXT_debug_utils messenger (the loader's and the runtime's messages; info, warnings and
//     errors, diagnostics mode's verbose ones too): each message id's first 10, then every 100th, 20000 lines at most;
//   - runtime/: at an incident (a VR start failed, a crash inside the runtime caught, the game crashed), the runtimes'
//     logs written during the run (Virtual Desktop's OpenXR.log, VDXR's, and StreamerLog.txt; SteamVR's),
//     gl_startup.log and qvr_openxr.txt, copied.
// Diagnostics mode (vr_diagnostics.cpp) keeps the rest: the debug GL context, the validation layer, XR_LOADER_DEBUG.
//
// The bug report: the console's bugreport, Options > Create Bug Report, Options > Headset > Create Bug Report; or
// -bugreport (the installer's "Quake VR UNLEASHED (Create Bug Report)"): the last run's, made without starting the
// game. <game folder>/bugreports/<date>_<time>.zip (stored, not compressed: the tree's miniz only reads) with the
// newest two runs' folders, the crash reports since, gl_startup.log, the config, the runtimes' logs written since, the
// newest diagnostics folder since, and summary.txt (the build, Windows, the GPU, the runtime, the API layers and
// overlays, the files); the folder opened in Explorer.

#include "vr_process.hpp"
#include "q_version.h"
#include "q_stdinc.h"
#include "sys.h"
#include "strl_fn.h"
#include "common.h"
#include "cmd.h"
#include "console.h"
#include "vr_report_view.hpp"
#include "vr_runlogs.hpp"
#include "vr_xr_log_paths.hpp"

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/Memmove.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strcspn.hpp"
#include "Zancle/Base/Strlen.hpp"
#include "Zancle/Base/Strncmp.hpp"
#include "Zancle/Base/Strrchr.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/String/String.hpp"
#include "vr_api_runtime.h"
#include "vr_api_fs.h"

#include "cvars/vr_cvars_misc_l.hpp"
#include "SDL_atomic.h"
#include <fcntl.h>
#include <cstdio>
#include <cstdlib>
#include <ctime>

#ifdef _WIN32
    #include "q_windows.h"
    #include <shellapi.h>
    #include <io.h>
#else
    #include <dirent.h>
    #include <limits.h>
    #include <pthread.h>
    #include <spawn.h>
    #include <sys/stat.h>
    #include <sys/utsname.h>
    #include <sys/wait.h>
    #include <unistd.h>
extern char** environ;
#endif

using namespace qvr;

extern "C" char com_gamedir[];
#ifndef _WIN32
extern "C" char com_cmdline[]; // (common.c: the command line, as one line)
#endif

namespace
{

constexpr int      keptRuns   = 5;
constexpr int      reportRuns = 2; // the bug report's runs: the newest (this one, or the last) and the one before
constexpr int      idSlots    = 512;
constexpr unsigned firstShown = 10;          // each message id's first ones logged, then every 100th
constexpr unsigned xrLineCap  = 20000;       // openxr_debug.log's lines at most (then counted only)
constexpr za::U64  fileCap    = 64ull << 20; // a file copied or zipped: its last 64 MB at most
constexpr int      maxNames   = 128;
constexpr int      nameSize   = 64;

struct IdCount
{
    unsigned key   = 0; // the message id's hash (0: free)
    unsigned count = 0;
    char     what[96]{};
};

// Shared by the process, including workers that print before a run directory exists.
struct ConsoleLog
{
    SDL_SpinLock lock{};
    int          debug = -1;
    int          run   = -1;
    bool         ready = false;
    char         data[65536]{};
    int          used    = 0;
    double       flushed = 0;
};

struct RunlogsState
{
    ConsoleLog          console;
    runlogs::ReportView report{};
    bool                begun = false;
    char                dir[1024]{}; // <game folder>/logs/<stamp> ("" without one)
    char                stamp[nameSize]{};
    time_t              began     = 0;
    FILE*               xr        = nullptr; // openxr_debug.log, opened at the first message
    bool                xrOpened  = false;
    unsigned            xrTotal   = 0;
    unsigned            xrWritten = 0;
    IdCount             xrIds[idSlots]{};
#ifdef _WIN32
    SRWLOCK lock = SRWLOCK_INIT; // the messenger is called from the runtime's threads too
#else
    pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;
#endif
};
qvr::mem::Process<RunlogsState> logs;

void lock()
{
#ifdef _WIN32
    AcquireSRWLockExclusive(&logs.lock);
#else
    pthread_mutex_lock(&logs.lock);
#endif
}

void unlock()
{
#ifdef _WIN32
    ReleaseSRWLockExclusive(&logs.lock);
#else
    pthread_mutex_unlock(&logs.lock);
#endif
}

void systemLine(const char* line)
{
    runlogs::append("system.txt", line);
}

void stampOf(time_t t, char* out, za::SizeT size)
{
    const tm* local = localtime(&t);
    if (!local || !strftime(out, size, "%Y-%m-%d_%H-%M-%S", local))
    {
        q_strlcpy(out, "unknown", size);
    }
}

// A run's folder name, "2026-10-17_14-05-09" (with "_2".. for a second run in the same second), and its time.
bool runTime(const char* name, time_t* t)
{
    constexpr const char* shape = "dddd-dd-dd_dd-dd-dd";
    for (int i = 0; shape[i]; i++)
    {
        const char c = name[i];
        if (shape[i] == 'd' ? (c < '0' || c > '9') : c != shape[i])
        {
            return false;
        }
    }
    if (name[19] && name[19] != '_')
    {
        return false;
    }
    if (t)
    {
        tm parts{};
        parts.tm_year  = atoi(name) - 1900;
        parts.tm_mon   = atoi(name + 5) - 1;
        parts.tm_mday  = atoi(name + 8);
        parts.tm_hour  = atoi(name + 11);
        parts.tm_min   = atoi(name + 14);
        parts.tm_sec   = atoi(name + 17);
        parts.tm_isdst = -1;
        *t             = mktime(&parts);
    }
    return true;
}

// The CRC-32 of the zip files (miniz's is static to miniz.c).
struct CrcTable
{
    za::U32 v[256];
};

constexpr CrcTable makeCrcTable()
{
    CrcTable t{};
    for (za::U32 i = 0; i < 256; i++)
    {
        za::U32 c = i;
        for (int k = 0; k < 8; k++)
        {
            c = (c & 1u) ? 0xEDB88320u ^ (c >> 1) : c >> 1;
        }
        t.v[i] = c;
    }
    return t;
}

constexpr CrcTable crcTable = makeCrcTable();

za::U32 crc32Of(const char* data, za::SizeT size)
{
    za::U32 c = 0xFFFFFFFFu;
    for (za::SizeT i = 0; i < size; i++)
    {
        c = crcTable.v[(c ^ static_cast<unsigned char>(data[i])) & 0xFFu] ^ (c >> 8);
    }
    return c ^ 0xFFFFFFFFu;
}

#ifdef _WIN32
time_t timeOf(const FILETIME& ft)
{
    ULARGE_INTEGER t;
    t.LowPart  = ft.dwLowDateTime;
    t.HighPart = ft.dwHighDateTime;
    return static_cast<time_t>(t.QuadPart / 10000000ull - 11644473600ull);
}

void makeDir(const char* path)
{
    CreateDirectoryA(path, nullptr); // (no Sys_mkdir: its failure is a Sys_Error, and the crash reporter calls here)
}

// A file read whole while others may write it (a runtime's open log): its last fileCap bytes; malloc'd (null: none).
char* readShared(const char* path, za::SizeT* size, time_t* written)
{
    *size    = 0;
    HANDLE f = CreateFileA(path,
                           GENERIC_READ,
                           FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                           nullptr,
                           OPEN_EXISTING,
                           FILE_ATTRIBUTE_NORMAL,
                           nullptr);
    if (f == INVALID_HANDLE_VALUE)
    {
        return nullptr;
    }
    LARGE_INTEGER length{};
    FILETIME      ft{};
    GetFileSizeEx(f, &length);
    GetFileTime(f, nullptr, nullptr, &ft);
    if (written)
    {
        *written = timeOf(ft);
    }
    const za::U64 total = static_cast<za::U64>(length.QuadPart);
    const za::U64 take  = total > fileCap ? fileCap : total;
    if (total > take)
    {
        LARGE_INTEGER at;
        at.QuadPart = static_cast<LONGLONG>(total - take);
        SetFilePointerEx(f, at, nullptr, FILE_BEGIN);
    }
    char*     data = static_cast<char*>(malloc(static_cast<za::SizeT>(take) + 1));
    za::SizeT done = 0;
    DWORD     got  = 0;
    while (data && done < take &&
           ReadFile(f, data + done, static_cast<DWORD>(take - done > (1u << 24) ? (1u << 24) : take - done), &got, nullptr) &&
           got)
    {
        done += got;
    }
    CloseHandle(f);
    *size = done;
    return data;
}

time_t writtenAt(const char* path)
{
    WIN32_FILE_ATTRIBUTE_DATA data;
    return GetFileAttributesExA(path, GetFileExInfoStandard, &data) ? timeOf(data.ftLastWriteTime) : 0;
}

bool exists(const char* path)
{
    return GetFileAttributesA(path) != INVALID_FILE_ATTRIBUTES;
}

void removeFile(const char* path)
{
    DeleteFileA(path);
}

void removeDir(const char* path)
{
    RemoveDirectoryA(path);
}

// A path made full (the working directory's), or as it is.
const char* fullPathOf(const char* path, char* full, za::SizeT size)
{
    return GetFullPathNameA(path, static_cast<DWORD>(size), full, nullptr) ? full : path;
}

const char* commandLine()
{
    return GetCommandLineA();
}
#else // POSIX (Linux)
void makeDir(const char* path)
{
    mkdir(path, 0755); // (no Sys_mkdir: its failure is a Sys_Error, and the crash reporter calls here)
}

// A file read whole while others may write it (a runtime's open log): its last fileCap bytes; malloc'd (null: none).
char* readShared(const char* path, za::SizeT* size, time_t* written)
{
    *size   = 0;
    FILE* f = fopen(path, "rb");
    if (!f)
    {
        return nullptr;
    }
    struct stat st{};
    fstat(fileno(f), &st);
    if (written)
    {
        *written = st.st_mtime;
    }
    const za::U64 total = static_cast<za::U64>(st.st_size);
    const za::U64 take  = total > fileCap ? fileCap : total;
    if (total > take)
    {
        fseeko(f, static_cast<off_t>(total - take), SEEK_SET);
    }
    char*           data = static_cast<char*>(malloc(static_cast<za::SizeT>(take) + 1));
    const za::SizeT done = data ? fread(data, 1, static_cast<za::SizeT>(take), f) : 0;
    fclose(f);
    *size = done;
    return data;
}

time_t writtenAt(const char* path)
{
    struct stat st{};
    return stat(path, &st) == 0 ? st.st_mtime : 0;
}

bool exists(const char* path)
{
    return access(path, F_OK) == 0;
}

void removeFile(const char* path)
{
    unlink(path);
}

void removeDir(const char* path)
{
    rmdir(path);
}

const char* fullPathOf(const char* path, char* full, za::SizeT size)
{
    char resolved[PATH_MAX];
    if (realpath(path, resolved))
    {
        q_strlcpy(full, resolved, size);
        return full;
    }
    return path;
}

const char* commandLine()
{
    return com_cmdline;
}
#endif

bool writeWhole(const char* path, const char* data, za::SizeT size)
{
    FILE* f = fopen(path, "wb");
    if (!f)
    {
        return false;
    }
    const bool ok = fwrite(data, 1, size, f) == size;
    return fclose(f) == 0 && ok;
}

// A folder's entries' names (files or folders), sorted.
struct Names
{
    char name[maxNames][nameSize]{};
    int  count = 0;
};

int compareNames(const void* a, const void* b)
{
    return ZA_STRCMP(static_cast<const char*>(a), static_cast<const char*>(b));
}

void listNames(const char* dir, bool folders, Names& out)
{
    out.count = 0;
#ifndef _WIN32
    DIR* d = opendir(dir);
    if (!d)
    {
        return;
    }
    while (const dirent* e = readdir(d))
    {
        char path[1200];
        q_snprintf(path, sizeof(path), "%s/%s", dir, e->d_name);
        struct stat st{};
        const bool  folder = stat(path, &st) == 0 && S_ISDIR(st.st_mode);
        if (folder == folders && ZA_STRCMP(e->d_name, ".") && ZA_STRCMP(e->d_name, "..") && out.count < maxNames &&
            ZA_STRLEN(e->d_name) < nameSize)
        {
            q_strlcpy(out.name[out.count++], e->d_name, nameSize);
        }
    }
    closedir(d);
#else
    char pattern[1200];
    q_snprintf(pattern, sizeof(pattern), "%s/*", dir);
    WIN32_FIND_DATAA fd;
    HANDLE           h = FindFirstFileA(pattern, &fd);
    if (h == INVALID_HANDLE_VALUE)
    {
        return;
    }
    do
    {
        const bool folder = (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0;
        if (folder == folders && ZA_STRCMP(fd.cFileName, ".") != 0 && ZA_STRCMP(fd.cFileName, "..") != 0 &&
            out.count < maxNames && ZA_STRLEN(fd.cFileName) < nameSize)
        {
            q_strlcpy(out.name[out.count++], fd.cFileName, nameSize);
        }
    } while (FindNextFileA(h, &fd));
    FindClose(h);
#endif
    qsort(out.name, static_cast<za::SizeT>(out.count), nameSize, compareNames);
}

// The run folders in logs/, oldest first.
void listRuns(const char* parent, Names& out)
{
    listNames(parent, true, out);
    int kept = 0;
    for (int i = 0; i < out.count; i++)
    {
        if (runTime(out.name[i], nullptr))
        {
            ZA_MEMMOVE(out.name[kept++], out.name[i], nameSize);
        }
    }
    out.count = kept;
}

// A run's folder removed (its files, its runtime/ folder's).
void removeRun(const char* dir)
{
    Names files;
    listNames(dir, false, files);
    char path[1200];
    for (int i = 0; i < files.count; i++)
    {
        q_snprintf(path, sizeof(path), "%s/%s", dir, files.name[i]);
        removeFile(path);
    }
    q_snprintf(path, sizeof(path), "%s/runtime", dir);
    listNames(path, false, files);
    for (int i = 0; i < files.count; i++)
    {
        removeFile(va("%s/%s", path, files.name[i]));
    }
    removeDir(path);
    removeDir(dir);
}

// The logs copied at an incident and put in the bug report, besides the run's own.
struct Source
{
    char        path[1200];
    const char* name;
    bool        always;  // copied whenever it exists (else only when written during the run)
    bool        runtime; // a runtime's (not the game's)
};

int sources(Source* out, int max)
{
    int  n   = 0;
    auto add = [&](const char* path, const char* name, bool always, bool runtime)
    {
        if (n < max)
        {
            q_strlcpy(out[n].path, path, sizeof(out[n].path));
            out[n].name    = name;
            out[n].always  = always;
            out[n].runtime = runtime;
            n++;
        }
    };
    add(va("%s/crash/gl_startup.log", com_gamedir), "gl_startup.log", true, false);
    add(xrruntime::logPath(), "qvr_openxr.txt", false, false);
#ifndef _WIN32
    // The OpenXR loader's and the runtime's own output during its last call (xrruntime::captureLoaderOutput): what was
    // caught before a crash or a hang inside it, which qvr_openxr.txt never got.
    add(xrruntime::loaderOutputPath(), "qvr_openxr_loader.txt", false, false);
    // SteamVR for Linux: under ~/.local/share/Steam (Monado logs to its own stdout: nothing to copy). Its OpenXR
    // client, in the game's process, logs to xrclient_<executable>.txt (vrclient_ is its OpenVR client's: GitHub #82,
    // where xrclient_ironwail.txt had what the others lacked: the client's PID, the helpers it started, its asserts);
    // vrmonitor.txt has the helpers' side.
    if (const char* home = getenv("HOME"))
    {
        add(va("%s/.local/share/Steam/logs/vrserver.txt", home), "steamvr_vrserver.txt", false, true);
        add(va("%s/.local/share/Steam/logs/vrcompositor.txt", home), "steamvr_vrcompositor.txt", false, true);
        add(va("%s/.local/share/Steam/logs/vrmonitor.txt", home), "steamvr_vrmonitor.txt", false, true);
        add(va("%s/.local/share/Steam/logs/xrclient_ironwail.txt", home), "steamvr_xrclient_ironwail.txt", false, true);
        add(va("%s/.local/share/Steam/logs/vrclient_ironwail.txt", home), "steamvr_vrclient_ironwail.txt", false, true);
    }
#else
    // SteamVR: under Steam's folder (the registry's SteamPath).
    char  steam[MAX_PATH] = "";
    DWORD size            = sizeof(steam);
    if (RegGetValueA(HKEY_CURRENT_USER, "Software\\Valve\\Steam", "SteamPath", RRF_RT_REG_SZ, nullptr, steam, &size) ==
        ERROR_SUCCESS)
    {
        add(va("%s/logs/vrserver.txt", steam), "steamvr_vrserver.txt", false, true);
        add(va("%s/logs/vrcompositor.txt", steam), "steamvr_vrcompositor.txt", false, true);
        add(va("%s/logs/vrmonitor.txt", steam), "steamvr_vrmonitor.txt", false, true);
        add(va("%s/logs/xrclient_ironwail.txt", steam), "steamvr_xrclient_ironwail.txt", false, true); // (its OpenXR client's)
        add(va("%s/logs/vrclient_ironwail.txt", steam), "steamvr_vrclient_ironwail.txt", false, true);
        add(va("%s/logs/vrstartup.txt", steam), "steamvr_vrstartup.txt", false, true);
    }
    // Virtual Desktop: VDXR's log and the Streamer's, in %ProgramData%\Virtual Desktop. (Meta's are not looked for.)
    char programData[MAX_PATH] = "";
    if (GetEnvironmentVariableA("ProgramData", programData, sizeof(programData)))
    {
        add(va("%s\\Virtual Desktop\\OpenXR.log", programData), "vdxr_OpenXR.log", false, true);
        add(va("%s\\Virtual Desktop\\StreamerLog.txt", programData), "vd_StreamerLog.txt", false, true);
    }
#endif
    return n;
}

// One file copied (shared: a runtime may have it open), when it exists and was written since `since` (or always).
void copyIn(const Source& s, const char* dir, time_t since, runlogs::LineFn line)
{
    if (!exists(s.path))
    {
        return;
    }
    if (!s.always && writtenAt(s.path) + 60 < since)
    {
        if (line)
        {
            line(va("  %s: not written during this run, not copied\n", s.path));
        }
        return;
    }
    za::SizeT size = 0;
    char*     data = readShared(s.path, &size, nullptr);
    char      dst[1200];
    q_snprintf(dst, sizeof(dst), "%s/%s", dir, s.name);
    const bool ok = data && writeWhole(dst, data, size);
    free(data);
    if (line)
    {
        line(va("  %s -> %s%s\n", s.path, s.name, ok ? "" : " (FAILED)"));
    }
}

void openFolder(const char* path, bool select)
{
    if (getenv("QVR_NO_ERROR_DIALOG") || getenv("QVR_TEST_HIDDEN"))
    {
        return; // (an automated test run: no Explorer)
    }
#ifndef _WIN32
    // The desktop's file manager (xdg-open), on the folder (a file's: its folder; xdg-open selects nothing).
    char full[PATH_MAX];
    if (const char* resolved = fullPathOf(path, full, sizeof(full)); resolved != full)
    {
        q_strlcpy(full, resolved, sizeof(full)); // (never onto itself: overlapping strlcpy is undefined)
    }
    if (select)
    {
        if (char* slash = ZA_STRRCHR(full, '/'))
        {
            *slash = 0;
        }
    }
    char* const argv[] = {const_cast<char*>("xdg-open"), full, nullptr};
    pid_t       pid    = 0;
    if (posix_spawnp(&pid, "xdg-open", nullptr, nullptr, argv, environ) != 0)
    {
        Con_Printf("Open it from %s (xdg-open is not there)\n", full);
    }
#else
    char full[MAX_PATH];
    if (GetFullPathNameA(path, sizeof(full), full, nullptr))
    {
        for (char* c = full; *c; c++)
        {
            *c = *c == '/' ? '\\' : *c;
        }
        if (select)
        {
            ShellExecuteA(nullptr, "open", "explorer.exe", va("/select,\"%s\"", full), nullptr, SW_SHOWNORMAL);
        }
        else
        {
            ShellExecuteA(nullptr, "open", full, nullptr, nullptr, SW_SHOWNORMAL);
        }
    }
#endif
}

#ifndef _WIN32
constexpr const char* osLabel = "Linux";

// "Arch Linux (Linux 6.6.87 x86_64)": /etc/os-release's PRETTY_NAME and uname's.
const char* osVersion()
{
    char pretty[128] = "unknown";
    if (FILE* f = fopen("/etc/os-release", "rb"))
    {
        char line[256];
        while (fgets(line, sizeof(line), f))
        {
            if (!ZA_STRNCMP(line, "PRETTY_NAME=", 12))
            {
                const char* v = line + 12 + (line[12] == '"');
                q_strlcpy(pretty, v, sizeof(pretty));
                pretty[ZA_STRCSPN(pretty, "\"\r\n")] = 0;
            }
        }
        fclose(f);
    }
    utsname u{};
    if (uname(&u) != 0)
    {
        return va("%s", pretty);
    }
    return va("%s (%s %s %s)", pretty, u.sysname, u.release, u.machine);
}
#else
constexpr const char* osLabel = "Windows";

const char* osVersion()
{
    using RtlGetVersionFn = LONG(WINAPI*)(OSVERSIONINFOW*);
    OSVERSIONINFOW v{};
    v.dwOSVersionInfoSize = sizeof(v);
    HMODULE    ntdll      = GetModuleHandleA("ntdll.dll");
    const auto get        = ntdll ? reinterpret_cast<RtlGetVersionFn>(GetProcAddress(ntdll, "RtlGetVersion")) : nullptr;
    if (!get || get(&v) != 0)
    {
        return "unknown";
    }
    return va("%lu.%lu build %lu", v.dwMajorVersion, v.dwMinorVersion, v.dwBuildNumber);
}
#endif

// A zip of stored files (no compression; no zip64: each file within fileCap, the whole within 4 GB).
struct ZipEntry
{
    char    name[256];
    za::U32 crc;
    za::U32 size;
    za::U32 offset;
    za::U16 time;
    za::U16 date;
};

struct Zip
{
    FILE*                f = nullptr;
    za::Vector<ZipEntry> entries;
    za::U64              offset = 0;
    bool                 failed = false;
    za::String           listing; // summary.txt's file list
};

void put16(unsigned char*& p, unsigned v)
{
    *p++ = static_cast<unsigned char>(v & 0xFFu);
    *p++ = static_cast<unsigned char>((v >> 8) & 0xFFu);
}

void put32(unsigned char*& p, za::U32 v)
{
    put16(p, v & 0xFFFFu);
    put16(p, v >> 16);
}

void dosTime(time_t t, za::U16& time, za::U16& date)
{
    const tm* l = localtime(&t);
    if (!l || l->tm_year < 80)
    {
        time = 0;
        date = (1u << 5) | 1u;
        return;
    }
    time = static_cast<za::U16>((l->tm_hour << 11) | (l->tm_min << 5) | (l->tm_sec / 2));
    date = static_cast<za::U16>(((l->tm_year - 80) << 9) | ((l->tm_mon + 1) << 5) | l->tm_mday);
}

void zipAdd(Zip& z, const char* name, const char* data, za::SizeT size, time_t when)
{
    const za::SizeT nameLength = ZA_STRLEN(name);
    if (!z.f || z.failed || nameLength >= sizeof(ZipEntry::name) || z.offset + size + 512 > 0xF0000000ull)
    {
        return;
    }
    ZipEntry e{};
    q_strlcpy(e.name, name, sizeof(e.name));
    e.crc    = crc32Of(data, size);
    e.size   = static_cast<za::U32>(size);
    e.offset = static_cast<za::U32>(z.offset);
    dosTime(when, e.time, e.date);
    unsigned char  header[30];
    unsigned char* p = header;
    put32(p, 0x04034b50u);
    put16(p, 10); // (version 1.0: stored)
    put16(p, 0);
    put16(p, 0); // stored
    put16(p, e.time);
    put16(p, e.date);
    put32(p, e.crc);
    put32(p, e.size);
    put32(p, e.size);
    put16(p, static_cast<unsigned>(nameLength));
    put16(p, 0);
    z.failed = fwrite(header, 1, sizeof(header), z.f) != sizeof(header) ||
               fwrite(name, 1, nameLength, z.f) != nameLength || (size && fwrite(data, 1, size, z.f) != size);
    z.offset += sizeof(header) + nameLength + size;
    z.entries.pushBack(e);
    z.listing += va("  %s (%u bytes)\n", e.name, static_cast<unsigned>(size));
}

bool zipFinish(Zip& z)
{
    if (!z.f)
    {
        return false;
    }
    const za::U64 start = z.offset;
    for (const ZipEntry& e : z.entries)
    {
        const za::SizeT nameLength = ZA_STRLEN(e.name);
        unsigned char   header[46];
        unsigned char*  p = header;
        put32(p, 0x02014b50u);
        put16(p, 20);
        put16(p, 10);
        put16(p, 0);
        put16(p, 0);
        put16(p, e.time);
        put16(p, e.date);
        put32(p, e.crc);
        put32(p, e.size);
        put32(p, e.size);
        put16(p, static_cast<unsigned>(nameLength));
        put16(p, 0);
        put16(p, 0);
        put16(p, 0);
        put16(p, 0);
        put32(p, 0);
        put32(p, e.offset);
        z.failed = z.failed || fwrite(header, 1, sizeof(header), z.f) != sizeof(header) ||
                   fwrite(e.name, 1, nameLength, z.f) != nameLength;
        z.offset += sizeof(header) + nameLength;
    }
    unsigned char  end[22];
    unsigned char* p = end;
    put32(p, 0x06054b50u);
    put16(p, 0);
    put16(p, 0);
    put16(p, static_cast<unsigned>(z.entries.size()));
    put16(p, static_cast<unsigned>(z.entries.size()));
    put32(p, static_cast<za::U32>(z.offset - start));
    put32(p, static_cast<za::U32>(start));
    put16(p, 0);
    z.failed          = z.failed || fwrite(end, 1, sizeof(end), z.f) != sizeof(end);
    const bool closed = fclose(z.f) == 0;
    z.f               = nullptr;
    return closed && !z.failed;
}

void zipAddFile(Zip& z, const char* name, const char* path)
{
    za::SizeT size    = 0;
    time_t    written = 0;
    char*     data    = readShared(path, &size, &written);
    if (data)
    {
        zipAdd(z, name, data, size, written);
        free(data);
    }
}

// A folder's files (and its subfolders' files, `depth` deep) under prefix/.
void zipAddDir(Zip& z, const char* dir, const char* prefixText, int depth)
{
    char prefix[400];
    q_strlcpy(prefix, prefixText, sizeof(prefix)); // (often a va(): the calls below reuse its buffers)
    Names names;
    listNames(dir, false, names);
    char path[1200];
    char name[400];
    for (int i = 0; i < names.count; i++)
    {
        q_snprintf(path, sizeof(path), "%s/%s", dir, names.name[i]);
        q_snprintf(name, sizeof(name), "%s/%s", prefix, names.name[i]);
        zipAddFile(z, name, path);
    }
    if (depth > 0)
    {
        listNames(dir, true, names);
        for (int i = 0; i < names.count; i++)
        {
            q_snprintf(path, sizeof(path), "%s/%s", dir, names.name[i]);
            q_snprintf(name, sizeof(name), "%s/%s", prefix, names.name[i]);
            zipAddDir(z, path, name, depth - 1);
        }
    }
}

// The bug report: out gets the zip's path, or why there is none.
bool makeReport(bool lastRun, char* out, za::SizeT outSize)
{
    LOG_Flush();
    lock();
    if (logs.xr)
    {
        fflush(logs.xr);
    }
    unlock();

    const time_t now = time(nullptr);
    char         stamp[nameSize];
    stampOf(now, stamp, sizeof(stamp));
    char reports[1100];
    q_snprintf(reports, sizeof(reports), "%s/bugreports", com_gamedir);
    makeDir(reports);
    q_snprintf(out, outSize, "%s/%s.zip", reports, stamp);
    for (int n = 2; exists(out) && n < 10; n++)
    {
        q_snprintf(out, outSize, "%s/%s_%d.zip", reports, stamp, n);
    }
    Zip z;
    z.f = exists(out) ? nullptr : fopen(out, "wb"); // (.zip through _9.zip all taken: never overwrite one)
    if (!z.f)
    {
        q_snprintf(out, outSize, "%s/%s.zip can't be written", reports, stamp);
        return false;
    }

    za::String summary;
    summary += va("Quake VR: UNLEASHED bug report, made %s %s\n",
                  stamp,
                  lastRun ? "with -bugreport (the last run's logs; the game not started)" : "in the game (this run's logs)");
    summary += va("Build: %s\n", VR_BuildInfo());
    summary += va("%s: %s\n", osLabel, osVersion());
    summary += va("Game folder: %s\n", com_gamedir);
    if (logs.report.appendXR)
        logs.report.appendXR(summary, lastRun);

    // The newest runs (this one, or the last), oldest of them first.
    char parent[1100];
    q_snprintf(parent, sizeof(parent), "%s/logs", com_gamedir);
    Names runs;
    listRuns(parent, runs);
    const int first = runs.count > reportRuns ? runs.count - reportRuns : 0;
    time_t    since = now - 24 * 60 * 60;
    if (runs.count)
    {
        runTime(runs.name[first], &since);
        since -= 60;
    }
    bool runReport = false; // a run's own qvr_openxr.txt included
    char path[1200];
    for (int i = runs.count - 1; i >= first; i--)
    {
        q_snprintf(path, sizeof(path), "%s/%s", parent, runs.name[i]);
        if (i == runs.count - 1)
        {
            // The newest run's system lines (the GPU, the runtime) in the summary too.
            za::SizeT size = 0;
            char*     text = readShared(va("%s/system.txt", path), &size, nullptr);
            if (text)
            {
                text[size] = 0;
                summary += va("\n== logs/%s/system.txt (%s):\n", runs.name[i], lastRun ? "the last run" : "this run");
                summary += text;
                free(text);
            }
        }
        runReport = runReport || exists(va("%s/qvr_openxr.txt", path));
        zipAddDir(z, path, va("logs/%s", runs.name[i]), 1);
    }
    if (!runs.count)
    {
        summary += "\nNo run's logs (logs/): the game hasn't run since they began (1.0.2)\n";
    }

    // Crash reports and dumps since, gl_startup.log; the starts' log if no run had its own.
    char crash[1100];
    q_snprintf(crash, sizeof(crash), "%s/crash", com_gamedir);
    Names files;
    listNames(crash, false, files);
    for (int i = 0; i < files.count; i++)
    {
        q_snprintf(path, sizeof(path), "%s/%s", crash, files.name[i]);
        if (!ZA_STRCMP(files.name[i], "gl_startup.log") || writtenAt(path) >= since)
        {
            zipAddFile(z, va("crash/%s", files.name[i]), path);
        }
    }
    if (!runReport)
    {
        zipAddFile(z, "qvr_openxr.txt", xrruntime::logPath());
    }
    zipAddFile(z, "config/" CONFIG_NAME, va("%s/" CONFIG_NAME, com_gamedir));
    zipAddFile(z, "config/autoexec.cfg", va("%s/autoexec.cfg", com_gamedir));

    // The runtimes' logs as they are now, when written since.
    Source    list[16];
    const int n = sources(list, 16);
    for (int i = 0; i < n; i++)
    {
        if (list[i].runtime && exists(list[i].path) && writtenAt(list[i].path) >= since)
        {
            zipAddFile(z, va("runtime_now/%s", list[i].name), list[i].path);
        }
    }

    // The newest diagnostics mode folder, if made since.
    char diagnostics[1100];
    q_snprintf(diagnostics, sizeof(diagnostics), "%s/diagnostics", com_gamedir);
    listRuns(diagnostics, files);
    time_t diagTime = 0;
    if (files.count && runTime(files.name[files.count - 1], &diagTime) && diagTime >= since)
    {
        q_snprintf(path, sizeof(path), "%s/%s", diagnostics, files.name[files.count - 1]);
        zipAddDir(z, path, va("diagnostics/%s", files.name[files.count - 1]), 1);
    }

    summary += "\n== Files:\n";
    summary += z.listing.cStr();
    zipAdd(z, "summary.txt", summary.cStr(), summary.size(), now);
    if (!zipFinish(z))
    {
        q_strlcat(out, " (FAILED to write: disk full?)", outSize);
        return false;
    }
    return true;
}

void bugreport_f()
{
    char path[1200];
    if (!makeReport(false, path, sizeof(path)))
    {
        Con_Warning("Bug report: not made: %s\n", path);
        return;
    }
    char        full[1200];
    const char* shown = fullPathOf(path, full, sizeof(full));
    Con_Printf(
        "\x02"
        "Bug report saved: %s\n",
        shown);
    Con_Printf("Attach it to your bug report, with what you were doing (it has this run's and the last run's logs).\n");
    if (logs.report.saved)
        logs.report.saved(shown);
    openFolder(path, true);
}

[[noreturn]] void reportAndExit()
{
    char       path[1200];
    const bool ok = makeReport(true, path, sizeof(path));
    Sys_Printf(ok ? "Bug report saved: %s\n" : "Bug report not made: %s\n", path);
    if (ok)
    {
        openFolder(path, true);
    }
#ifdef _WIN32
    else if (!getenv("QVR_NO_ERROR_DIALOG") && !getenv("QVR_TEST_HIDDEN"))
    {
        MessageBoxA(nullptr,
                    va("No bug report could be made:\n%s", path),
                    "Quake VR: UNLEASHED - Bug Report",
                    MB_OK | MB_ICONWARNING);
    }
#endif
    exit(ok ? 0 : 1);
}

void openXrLog()
{
    if (logs.xrOpened || !logs.dir[0])
    {
        return;
    }
    logs.xrOpened = true;
    char path[1200];
    q_snprintf(path, sizeof(path), "%s/openxr_debug.log", logs.dir);
    logs.xr = fopen(path, "wb");
    if (logs.xr)
    {
        setvbuf(logs.xr, nullptr, _IONBF, 0); // (in the file at once: a crash loses nothing; few lines: rate-limited)
        fprintf(logs.xr,
                "# OpenXR: the debug utils messenger's messages (the loader's and the runtime's; vr_diagnostics_xr), the "
                "backend's checks; each id's first %u, then every 100th; %u lines at most\n",
                firstShown,
                xrLineCap);
    }
}

// The slot of a message id, and whether this occurrence is logged.
bool countId(unsigned key, const char* what, unsigned& count)
{
    key = key ? key : 1u;
    for (int i = 0; i < idSlots; i++)
    {
        IdCount& slot = logs.xrIds[(key + static_cast<unsigned>(i)) % idSlots];
        if (slot.key == 0)
        {
            slot.key = key;
            q_strlcpy(slot.what, what, sizeof(slot.what));
        }
        if (slot.key == key)
        {
            count = ++slot.count;
            return count <= firstShown || count % 100 == 0;
        }
    }
    count = 0;
    return true; // (the table full: each one logged, within xrLineCap)
}

unsigned hashText(const char* text)
{
    unsigned h = 2166136261u;
    for (const char* c = text ? text : ""; *c; c++)
    {
        h = (h ^ static_cast<unsigned char>(*c)) * 16777619u;
    }
    return h;
}

// A line of openxr_debug.log, within its cap (locked).
bool xrLineAllowed()
{
    if (!logs.xr || logs.xrWritten > xrLineCap)
    {
        return false;
    }
    if (logs.xrWritten++ == xrLineCap)
    {
        fprintf(logs.xr, "%9.3f (%u lines: the rest counted only, in the summary at the end)\n", Sys_DoubleTime(), xrLineCap);
        return false;
    }
    return true;
}

void runlogsStatus_f()
{
    Con_Printf("This run's logs: %s\n", logs.dir[0] ? logs.dir : "none");
    Con_Printf("  OpenXR debug messages: %u (%u lines written)\n", logs.xrTotal, logs.xrWritten);
}

} // namespace

namespace qvr::runlogs
{
void attachReportView(ReportView view)
{
    logs.report = view;
}


const char* dir()
{
    return logs.dir;
}

void append(const char* name, const char* text)
{
    if (!logs.dir[0] || !text)
    {
        return;
    }
    char path[1200];
    q_snprintf(path, sizeof(path), "%s/%s", logs.dir, name);
    if (FILE* f = fopen(path, "ab"))
    {
        fputs(text, f);
        fclose(f);
    }
}

void copyRuntimeLogs(const char* dir, time_t since, LineFn line)
{
    Source    list[16];
    const int n = sources(list, 16);
    for (int i = 0; i < n; i++)
    {
        copyIn(list[i], dir, since, line);
    }
}

void copyRunFile(const char* name, const char* dir)
{
    if (!logs.dir[0])
    {
        return;
    }
    LOG_Flush();
    Source s{};
    q_snprintf(s.path, sizeof(s.path), "%s/%s", logs.dir, name);
    s.name   = name;
    s.always = true;
    copyIn(s, dir, 0, nullptr);
}

unsigned xrMessages()
{
    return logs.xrTotal;
}

void openFolder(const char* path)
{
    ::openFolder(path, false);
}

} // namespace qvr::runlogs

// After the filesystem (Host_Init): the run's folder, its console.log from the first line; -bugreport: the report.
extern "C" void VR_LogsBegin(void)
{
    if (logs.begun || !com_gamedir[0])
    {
        return;
    }
    logs.begun = true;
    if (COM_CheckParm("-bugreport"))
    {
        reportAndExit();
    }
    logs.began = time(nullptr);
    char parent[1100];
    q_snprintf(parent, sizeof(parent), "%s/logs", com_gamedir);
    makeDir(parent);
    Names runs;
    listRuns(parent, runs);
    char path[1200];
    for (int i = 0; i + keptRuns - 1 < runs.count; i++) // (this run is the 5th)
    {
        q_snprintf(path, sizeof(path), "%s/%s", parent, runs.name[i]);
        removeRun(path);
    }
    stampOf(logs.began, logs.stamp, sizeof(logs.stamp));
    q_snprintf(logs.dir, sizeof(logs.dir), "%s/%s", parent, logs.stamp);
    for (int n = 2; exists(logs.dir) && n < 100; n++)
    {
        q_snprintf(logs.dir, sizeof(logs.dir), "%s/%s_%d", parent, logs.stamp, n);
    }
    makeDir(logs.dir);
    if (!exists(logs.dir))
    {
        logs.dir[0] = 0;
        LOG_OpenRun(nullptr);
        return;
    }
    q_snprintf(path, sizeof(path), "%s/console.log", logs.dir);
    LOG_OpenRun(path);
    systemLine(va("Quake VR: UNLEASHED %s, run of %s\n", VR_BuildInfo(), logs.stamp));
    systemLine(va("Command line: %s\n", commandLine()));
    systemLine(va("%s: %s\n", osLabel, osVersion()));
    systemLine(va("Game folder: %s\n", com_gamedir));
}

extern "C" void VR_LogsEnd(void)
{
    lock();
    if (logs.xr)
    {
        fprintf(logs.xr, "\n== %u OpenXR debug messages in all; by id:\n", logs.xrTotal);
        for (const IdCount& slot : logs.xrIds)
        {
            if (slot.key)
            {
                fprintf(logs.xr, "  %6u x %s\n", slot.count, slot.what);
            }
        }
    }
    unlock();
}

extern "C" void VR_LogsSystemLine(const char* line)
{
    systemLine(line);
}

// A VR start failed, a crash inside the runtime was caught, the game crashed (the crash reporter's thread).
extern "C" void VR_LogsIncident(const char* what)
{
    if (!logs.dir[0])
    {
        return;
    }
    LOG_Flush();
    char         line[600];
    const time_t now = time(nullptr);
    char         when[nameSize];
    stampOf(now, when, sizeof(when));
    q_snprintf(line, sizeof(line), "%s incident: %s; the runtimes' logs copied into runtime/:\n", when, what ? what : "?");
    systemLine(line);
    char dir[1200];
    q_snprintf(dir, sizeof(dir), "%s/runtime", logs.dir);
    makeDir(dir);
    runlogs::copyRuntimeLogs(dir, logs.began, systemLine);
}

// (From any thread: a runtime calls its messenger from its own.)
extern "C" void VR_DiagnosticsXr(const char* severity, const char* messageId, const char* function, const char* message)
{
    char what[96];
    q_snprintf(what, sizeof(what), "%s %s", messageId ? messageId : "-", function ? function : "-");
    lock();
    openXrLog();
    logs.xrTotal++;
    unsigned count = 0;
    if (logs.xr && countId(hashText(messageId) ^ hashText(function), what, count) && xrLineAllowed())
    {
        fprintf(logs.xr,
                "%9.3f [%s] %s (%u so far): %s\n",
                Sys_DoubleTime(),
                severity ? severity : "?",
                what,
                count,
                message ? message : "");
    }
    unlock();
}

extern "C" void VR_DiagnosticsNote(const char* line)
{
    if (!line)
    {
        return;
    }
    lock();
    openXrLog();
    if (xrLineAllowed())
    {
        fprintf(logs.xr, "%9.3f %s", Sys_DoubleTime(), line);
    }
    unlock();
}

extern "C" void VR_LogsInit(void)
{
    Cmd_AddCommand("bugreport", bugreport_f);
    Cmd_AddCommand("vr_logs_status", runlogsStatus_f);
}

namespace
{
void writeLog(int& fd, const char* data, int length)
{
    while (fd != -1 && length > 0)
    {
        const auto written = write(fd, data, length);
        if (written <= 0)
        {
            close(fd);
            fd = -1;
            fprintf(stderr, "Error writing to log file\n");
            return;
        }
        data += written;
        length -= static_cast<int>(written);
    }
}

void writeBoth(ConsoleLog& c, const char* data, int length)
{
    writeLog(c.debug, data, length);
    writeLog(c.run, data, length);
}

void flushConsole(ConsoleLog& c)
{
    writeBoth(c, c.data, c.used);
    c.used    = 0;
    c.flushed = Sys_DoubleTime();
}

int openLog(const char* path)
{
    const int fd = open(path, O_WRONLY | O_CREAT | O_TRUNC, 0666);
    if (fd == -1)
        fprintf(stderr, "Error: Unable to create log file %s\n", path);
    return fd;
}

void sessionHeader(char (&out)[64])
{
    const time_t now = time(nullptr);
    strftime(out, sizeof(out), "LOG started on: %m/%d/%Y %H:%M:%S \n", localtime(&now));
}
} // namespace

extern "C" void LOG_Init(const char* basedir)
{
    atexit(LOG_Flush);
    if (!COM_CheckParm("-condebug"))
        return;

    char      path[MAX_OSPATH];
    const int arg = COM_CheckParm("-condebugfile");
    if (arg && arg + 1 < com_argc)
        q_strlcpy(path, com_argv[arg + 1], sizeof(path));
    else
        q_snprintf(path, sizeof(path), "%s/qconsole.log", basedir);

    auto& c = logs.console;
    c.debug = openLog(path);
    if (c.debug != -1)
    {
        char header[64]{};
        sessionHeader(header);
        Con_DebugLog(header);
    }
}

extern "C" void LOG_OpenRun(const char* path)
{
    auto& c = logs.console;
    SDL_AtomicLock(&c.lock);
    if (path)
    {
        c.run = openLog(path);
        char header[64]{};
        sessionHeader(header);
        writeLog(c.run, header, static_cast<int>(ZA_STRLEN(header)));
    }
    c.ready = true;
    flushConsole(c);
    SDL_AtomicUnlock(&c.lock);
}

extern "C" void Con_DebugLog(const char* msg)
{
    if (!*msg)
        return;

    auto&         c        = logs.console;
    const int     size     = static_cast<int>(ZA_STRLEN(msg));
    constexpr int capacity = sizeof(c.data);
    SDL_AtomicLock(&c.lock);
    if (c.ready || size <= capacity - c.used)
    {
        // Until LOG_OpenRun, keep the first 64 KiB for the run's console.log.
        if (size > capacity - c.used)
            flushConsole(c);
        if (size > capacity)
            writeBoth(c, msg, size);
        else
        {
            ZA_MEMMOVE(c.data + c.used, msg, size);
            c.used += size;
        }
    }
    SDL_AtomicUnlock(&c.lock);
}

extern "C" void LOG_Tick()
{
    auto& c = logs.console;
    if (!SDL_AtomicTryLock(&c.lock))
        return; // A worker is printing. Retry next frame.
    if (c.used && c.ready && (vr_log_flush_frames.value || Sys_DoubleTime() - c.flushed >= 1.0))
        flushConsole(c);
    SDL_AtomicUnlock(&c.lock);
}

extern "C" void LOG_Flush()
{
    auto& c = logs.console;
    // Crash reporting must still drain the buffer if a stopped thread owns the lock.
    const bool locked = SDL_AtomicTryLock(&c.lock);
    if (c.ready || c.debug != -1)
        flushConsole(c);
    if (locked)
        SDL_AtomicUnlock(&c.lock);
}

extern "C" void LOG_Close()
{
    auto& c = logs.console;
    SDL_AtomicLock(&c.lock);
    flushConsole(c);
    if (c.debug != -1)
        close(c.debug);
    if (c.run != -1)
        close(c.run);
    c.debug = c.run = -1;
    SDL_AtomicUnlock(&c.lock);
}

const char* qvr::xrruntime::logPath()
{
    return va("%s/qvr_openxr.txt", com_gamedir);
}

const char* qvr::xrruntime::loaderOutputPath()
{
    return va("%s/qvr_openxr_loader.txt", com_gamedir);
}
