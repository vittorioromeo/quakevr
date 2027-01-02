// QVR (build speed, includes10): vr_platform.h on Windows, the one TU of these services that includes <windows.h>.

#ifdef _WIN32

    #include "vr_process.hpp"
    #include "vr_platform.h"

    #include "Zancle/Base/Strlen.hpp"
    #include "Zancle/Container/Vector.hpp"

    #include "q_windows.h"
    #include <winsock2.h> // getaddrinfo (after the lean <windows.h>, as q_winsock.h)
    #include <ws2tcpip.h>
    #include <objbase.h>  // CoInitializeEx
    #include <shellapi.h> // ShellExecuteA
    #include <tlhelp32.h> // the process's threads

    #include <stdio.h>
    #include <stdlib.h>

    #ifndef CREATE_WAITABLE_TIMER_HIGH_RESOLUTION
        #define CREATE_WAITABLE_TIMER_HIGH_RESOLUTION 0x00000002
    #endif

namespace qvr::plat
{

namespace
{

void copyString(char* out, za::SizeT size, const char* in)
{
    if (size == 0)
    {
        return;
    }
    za::SizeT i = 0;
    for (; i + 1 < size && in[i]; i++)
    {
        out[i] = in[i];
    }
    out[i] = '\0';
}

[[nodiscard]] const char* afterLastBackslash(const char* path)
{
    const char* name = path;
    for (const char* c = path; *c; c++)
    {
        if (*c == '\\' || *c == '/')
        {
            name = c + 1;
        }
    }
    return name;
}

[[nodiscard]] za::U64 fileTime(const FILETIME& f)
{
    return (static_cast<za::U64>(f.dwHighDateTime) << 32) | f.dwLowDateTime;
}

[[nodiscard]] HKEY rootKey(RegistryRoot root)
{
    return root == RegistryRoot::LocalMachine ? HKEY_LOCAL_MACHINE : HKEY_CURRENT_USER;
}

[[nodiscard]] za::SizeT pageSize()
{
    SYSTEM_INFO si;
    GetSystemInfo(&si);
    return si.dwPageSize;
}

[[nodiscard]] za::SizeT pagesFor(za::SizeT size)
{
    const za::SizeT page = pageSize();
    return (size + page - 1) / page * page;
}

int faultFilter(const EXCEPTION_POINTERS* ep, Fault& fault)
{
    const DWORD code = ep->ExceptionRecord->ExceptionCode;
    // A crash's exceptions only (a C++ exception, a debugger's breakpoint: not ours).
    if (code != EXCEPTION_ACCESS_VIOLATION && code != EXCEPTION_IN_PAGE_ERROR &&
        code != EXCEPTION_ILLEGAL_INSTRUCTION && code != EXCEPTION_PRIV_INSTRUCTION &&
        code != EXCEPTION_INT_DIVIDE_BY_ZERO && code != EXCEPTION_ARRAY_BOUNDS_EXCEEDED)
    {
        return EXCEPTION_CONTINUE_SEARCH;
    }
    fault.code    = code;
    fault.address = ep->ExceptionRecord->ExceptionAddress;
    if (ep->ExceptionRecord->NumberParameters >= 2)
    {
        fault.access = ep->ExceptionRecord->ExceptionInformation[0];
        fault.target = ep->ExceptionRecord->ExceptionInformation[1];
    }
    return EXCEPTION_EXECUTE_HANDLER;
}

// hiResSleep's timer (made on the first sleep; none before Windows 10 1803).
struct HiResTimer
{
    HANDLE timer = nullptr;
    bool   tried = false;
    ~HiResTimer()
    {
        if (timer)
            CloseHandle(timer);
    }
};
// The frame limiter and the presentation worker may be asleep at the same time.
constinit thread_local HiResTimer hiRes; // seat-shared: one timer per waiting thread

} // namespace

// A CPU Set is a scheduling preference. Keep all logical processors of the fastest
// class available, including ones temporarily parked for power management. Respect an
// existing selection or affinity mask and leave single-class and multi-group machines alone.
int preferFastCores()
{
    const HANDLE   process = GetCurrentProcess();
    const HANDLE   thread  = GetCurrentThread();
    ULONG          count   = 0;
    GROUP_AFFINITY affinity{};
    DWORD_PTR      allowed = 0;
    DWORD_PTR      system  = 0;
    if (GetActiveProcessorGroupCount() != 1 || !GetProcessAffinityMask(process, &allowed, &system) ||
        allowed != system || !GetThreadGroupAffinity(thread, &affinity) || affinity.Mask != system ||
        !GetProcessDefaultCpuSets(process, nullptr, 0, &count) || count ||
        !GetThreadSelectedCpuSets(thread, nullptr, 0, &count) || count)
    {
        return 0;
    }

    SYSTEM_CPU_SET_INFORMATION sets[MAXIMUM_PROC_PER_GROUP];
    ULONG                      bytes = 0;
    if (!GetSystemCpuSetInformation(sets, sizeof(sets), &bytes, process, 0) || bytes % sizeof(sets[0]))
    {
        return 0;
    }

    ULONG    ids[MAXIMUM_PROC_PER_GROUP];
    unsigned fastest = 0;
    unsigned slowest = 255;
    unsigned cores   = 0;
    DWORD64  seen    = 0;
    for (ULONG i = 0; i < bytes / sizeof(sets[0]); ++i)
    {
        if (sets[i].Size != sizeof(sets[i]) || sets[i].Type != CpuSetInformation)
        {
            return 0;
        }
        const auto& cpu = sets[i].CpuSet;
        if (cpu.Group != affinity.Group || (cpu.Allocated && !cpu.AllocatedToTargetProcess) || cpu.CoreIndex >= 64)
        {
            continue;
        }
        if (cpu.EfficiencyClass < slowest)
        {
            slowest = cpu.EfficiencyClass;
        }
        if (cpu.EfficiencyClass > fastest)
        {
            fastest = cpu.EfficiencyClass;
            count   = 0;
            cores   = 0;
            seen    = 0;
        }
        if (cpu.EfficiencyClass == fastest)
        {
            const DWORD64 bit = 1ull << cpu.CoreIndex;
            cores += (seen & bit) == 0;
            seen |= bit;
            ids[count++] = cpu.Id;
        }
    }
    // The main, recording and presentation threads can all be busy at once.
    if (fastest == slowest || cores < 3 || !SetThreadSelectedCpuSets(thread, ids, count))
    {
        return 0;
    }
    return static_cast<int>(count);
}

void aheadOfWorkers()
{
    (void)SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_ABOVE_NORMAL);
}

void fullSpeedInBackground(bool on)
{
    PROCESS_POWER_THROTTLING_STATE state{};
    state.Version = PROCESS_POWER_THROTTLING_CURRENT_VERSION;
    state.ControlMask = on ? PROCESS_POWER_THROTTLING_EXECUTION_SPEED | PROCESS_POWER_THROTTLING_IGNORE_TIMER_RESOLUTION : 0;
    if (!SetProcessInformation(GetCurrentProcess(), ProcessPowerThrottling, &state, sizeof(state)) && on)
    {
        state.ControlMask = PROCESS_POWER_THROTTLING_EXECUTION_SPEED; // (Windows 10: no timer flag)
        (void)SetProcessInformation(GetCurrentProcess(), ProcessPowerThrottling, &state, sizeof(state));
    }
}

void* libOpen(const char* path)
{
    return LoadLibraryA(path);
}

void* libFindLoaded(const char* name)
{
    return GetModuleHandleA(name);
}

void* libSymbol(void* lib, const char* name)
{
    return lib ? reinterpret_cast<void*>(GetProcAddress(static_cast<HMODULE>(lib), name)) : nullptr;
}

void libClose(void* lib)
{
    if (lib)
    {
        FreeLibrary(static_cast<HMODULE>(lib));
    }
}

unsigned long lastError()
{
    return GetLastError();
}

double processCpuSeconds()
{
    FILETIME created, exited, kernel, user;
    if (!GetProcessTimes(GetCurrentProcess(), &created, &exited, &kernel, &user))
    {
        return 0.0;
    }
    return static_cast<double>(fileTime(kernel) + fileTime(user)) * 1e-7;
}

double processAgeSeconds()
{
    FILETIME created, exited, kernel, user, now;
    if (!GetProcessTimes(GetCurrentProcess(), &created, &exited, &kernel, &user))
    {
        return -1.0;
    }
    GetSystemTimePreciseAsFileTime(&now);
    return static_cast<double>(fileTime(now) - fileTime(created)) * 1e-7;
}

za::U64 threadCycles()
{
    ULONG64 cycles = 0;
    return QueryThreadCycleTime(GetCurrentThread(), &cycles) ? static_cast<za::U64>(cycles) : 0u;
}

ThreadUsage threadUsage()
{
    ThreadUsage u;
    FILETIME    created, exited, kernel, user;
    if (GetThreadTimes(GetCurrentThread(), &created, &exited, &kernel, &user))
    {
        u.cpuSeconds = static_cast<double>(fileTime(kernel) + fileTime(user)) * 1e-7;
    }
    return u;
}

void threadsNormalPriority()
{
    const HANDLE all = CreateToolhelp32Snapshot(TH32CS_SNAPTHREAD, 0);
    if (all == INVALID_HANDLE_VALUE)
    {
        return;
    }
    THREADENTRY32 entry{};
    entry.dwSize = sizeof(entry);
    for (BOOL more = Thread32First(all, &entry); more; more = Thread32Next(all, &entry))
    {
        if (entry.th32OwnerProcessID != GetCurrentProcessId())
        {
            continue;
        }
        if (const HANDLE thread = OpenThread(THREAD_SET_INFORMATION | THREAD_QUERY_INFORMATION, FALSE, entry.th32ThreadID))
        {
            if (GetThreadPriority(thread) < THREAD_PRIORITY_NORMAL)
            {
                (void)SetThreadPriority(thread, THREAD_PRIORITY_NORMAL);
            }
            CloseHandle(thread);
        }
    }
    CloseHandle(all);
}

void endProcess(int code)
{
    threadsNormalPriority(); // (one that never gets to run keeps the process there: seen for 46 s)
    (void)TerminateProcess(GetCurrentProcess(), static_cast<UINT>(code));
}

void comInitThread()
{
    (void)CoInitializeEx(nullptr, COINIT_MULTITHREADED);
}

bool hiResSleep(double seconds)
{
    if (!hiRes.tried)
    {
        hiRes.tried = true;
        hiRes.timer = CreateWaitableTimerExW(nullptr, nullptr, CREATE_WAITABLE_TIMER_HIGH_RESOLUTION, TIMER_ALL_ACCESS);
    }
    if (!hiRes.timer)
    {
        return false;
    }
    LARGE_INTEGER due;
    due.QuadPart = -static_cast<LONGLONG>(seconds * 1e7); // relative, in 100 ns units
    if (due.QuadPart >= 0)
    {
        return true;
    }
    if (!SetWaitableTimerEx(hiRes.timer, &due, 0, nullptr, nullptr, nullptr, 0))
    {
        return false;
    }
    WaitForSingleObject(hiRes.timer, static_cast<DWORD>(seconds * 1000.0) + 1000); // (never for ever: a second over at most)
    return true;
}

// ---- Child processes ----

namespace
{
struct ChildProcesses
{
    HANDLE job = nullptr;
};
constinit mem::Process<ChildProcesses> children;

// Wide text for CreateProcessW (UTF-16; no terminator unless added: Zancle has no wide string).
using Wide = za::Vector<wchar_t>;

void appendWide(Wide& w, const char* s)
{
    const int len = static_cast<int>(ZA_STRLEN(s));
    if (len == 0)
    {
        return;
    }
    const int       n  = MultiByteToWideChar(CP_UTF8, 0, s, len, nullptr, 0);
    const za::SizeT at = w.size();
    w.resize(at + static_cast<za::SizeT>(n), L'\0');
    MultiByteToWideChar(CP_UTF8, 0, s, len, w.data() + at, n);
}

void appendWide(Wide& w, const wchar_t* s)
{
    for (; *s; s++)
    {
        w.pushBack(*s);
    }
}

// One argument quoted as CommandLineToArgvW (and the C runtime) reads it back.
void appendQuoted(Wide& line, const Wide& arg)
{
    line.pushBack(L'"');
    za::SizeT slashes = 0;
    for (const wchar_t c : arg)
    {
        if (c == L'\\')
        {
            slashes++;
            continue;
        }
        line.resize(line.size() + (c == L'"' ? slashes * 2 + 1 : slashes), L'\\');
        slashes = 0;
        line.pushBack(c);
    }
    line.resize(line.size() + slashes * 2, L'\\');
    line.pushBack(L'"');
}
} // namespace

void* spawn(const Spawn& s, char* error, za::SizeT errorSize)
{
    Wide exe;
    Wide line;
    if (s.commandLine)
    {
        appendWide(line, s.commandLine);
    }
    else
    {
        if (s.exe)
        {
            appendWide(exe, s.exe);
        }
        else
        {
            wchar_t     self[MAX_PATH * 2];
            const DWORD n = GetModuleFileNameW(nullptr, self, MAX_PATH * 2);
            if (n == 0 || n >= MAX_PATH * 2)
            {
                snprintf(error, errorSize, "can't find the game's executable");
                return nullptr;
            }
            appendWide(exe, self);
        }
        appendQuoted(line, exe);
        exe.pushBack(L'\0');
        for (const char* const* a = s.args; a && *a; a++)
        {
            Wide w;
            appendWide(w, *a);
            line.pushBack(L' ');
            appendQuoted(line, w);
        }
    }
    line.pushBack(L'\0');

    // Our environment and the ones added (only the child's).
    Wide env;
    if (s.env)
    {
        if (wchar_t* block = GetEnvironmentStringsW())
        {
            for (const wchar_t* p = block; *p; p += wcslen(p) + 1)
            {
                appendWide(env, p);
                env.pushBack(L'\0');
            }
            FreeEnvironmentStringsW(block);
        }
        for (const char* const* e = s.env; *e; e++)
        {
            appendWide(env, *e);
            env.pushBack(L'\0');
        }
        env.pushBack(L'\0');
    }

    STARTUPINFOW si{};
    si.cb      = sizeof(si);
    HANDLE out = nullptr;
    if (s.log)
    {
        SECURITY_ATTRIBUTES inherit{sizeof(SECURITY_ATTRIBUTES), nullptr, TRUE};
        Wide                logWide;
        appendWide(logWide, s.log);
        logWide.pushBack(L'\0');
        out = CreateFileW(logWide.data(),
                          GENERIC_WRITE,
                          FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                          &inherit,
                          CREATE_ALWAYS,
                          FILE_ATTRIBUTE_NORMAL,
                          nullptr);
        if (out == INVALID_HANDLE_VALUE)
        {
            snprintf(error, errorSize, "can't write its log (error %lu)", GetLastError());
            return nullptr;
        }
        si.dwFlags |= STARTF_USESTDHANDLES;
        si.hStdInput  = nullptr;
        si.hStdOutput = out;
        si.hStdError  = out;
    }
    if (s.noActivate)
    {
        si.dwFlags |= STARTF_USESHOWWINDOW;
        si.wShowWindow = SW_SHOWNOACTIVATE;
    }
    Wide cwd;
    if (s.cwd && s.cwd[0])
    {
        appendWide(cwd, s.cwd);
        cwd.pushBack(L'\0');
    }
    const DWORD flags = (s.belowNormal ? BELOW_NORMAL_PRIORITY_CLASS : 0u) | (s.noWindow ? CREATE_NO_WINDOW : 0u) |
                        (s.detached ? DETACHED_PROCESS : 0u) | (s.endWithUs ? CREATE_SUSPENDED : 0u) |
                        (s.env ? CREATE_UNICODE_ENVIRONMENT : 0u);
    PROCESS_INFORMATION pi{};
    const BOOL          made = CreateProcessW(exe.empty() ? nullptr : exe.data(),
                                              line.data(),
                                              nullptr,
                                              nullptr,
                                              out ? TRUE : FALSE,
                                              flags,
                                              s.env ? env.data() : nullptr,
                                              cwd.empty() ? nullptr : cwd.data(),
                                              &si,
                                              &pi);
    const DWORD         why  = GetLastError();
    if (out)
    {
        CloseHandle(out); // (the process has its own)
    }
    if (!made)
    {
        snprintf(error, errorSize, "can't start it (error %lu)", why);
        return nullptr;
    }
    if (s.endWithUs)
    {
        // Ended with the game, whatever ends the game (a job object closed with its last handle, at the process's end).
        if (!children.job)
        {
            children.job = CreateJobObjectW(nullptr, nullptr);
            if (children.job)
            {
                JOBOBJECT_EXTENDED_LIMIT_INFORMATION limits{};
                limits.BasicLimitInformation.LimitFlags = JOB_OBJECT_LIMIT_KILL_ON_JOB_CLOSE;
                SetInformationJobObject(children.job, JobObjectExtendedLimitInformation, &limits, sizeof(limits));
            }
        }
        if (children.job)
        {
            AssignProcessToJobObject(children.job,
                                     pi.hProcess); // (if it fails, VR_ClientShutdown still stops it on a normal quit)
        }
        ResumeThread(pi.hThread);
    }
    CloseHandle(pi.hThread);
    if (s.detached)
    {
        CloseHandle(pi.hProcess);
        return reinterpret_cast<void*>(static_cast<za::U64>(1)); // (started, not kept)
    }
    return pi.hProcess;
}

bool spawnRunning(void* process, int& exitCode)
{
    if (WaitForSingleObject(process, 0) != WAIT_OBJECT_0)
    {
        return true;
    }
    DWORD code = 0;
    exitCode   = GetExitCodeProcess(process, &code) ? static_cast<int>(code) : -1;
    CloseHandle(process);
    return false;
}

void spawnKill(void* process)
{
    TerminateProcess(process, 1);
}

void spawnStop(void* process)
{
    TerminateProcess(process, 1);
    WaitForSingleObject(process, 5000);
    CloseHandle(process);
}

int spawnId(void* process)
{
    return static_cast<int>(GetProcessId(process));
}

double spawnCpuSeconds(void* process)
{
    FILETIME born, ended, kernel, user;
    if (!GetProcessTimes(process, &born, &ended, &kernel, &user))
    {
        return -1.0;
    }
    const auto seconds = [](const FILETIME& t) // (100 ns each)
    { return (static_cast<double>(t.dwHighDateTime) * 4294967296.0 + static_cast<double>(t.dwLowDateTime)) * 1e-7; };
    return seconds(kernel) + seconds(user);
}

void spawnCloseJob()
{
    if (children.job)
    {
        CloseHandle(children.job);
        children.job = nullptr;
    }
}

bool findOnPath(const char* name, char* out, za::SizeT size)
{
    Wide w;
    appendWide(w, name);
    w.pushBack(L'\0');
    wchar_t     found[MAX_PATH * 2];
    const DWORD n = SearchPathW(nullptr, w.data(), nullptr, MAX_PATH * 2, found, nullptr);
    if (n == 0 || n >= MAX_PATH * 2 || size == 0)
    {
        return false;
    }
    const int bytes = WideCharToMultiByte(CP_UTF8, 0, found, static_cast<int>(n), out, static_cast<int>(size) - 1, nullptr, nullptr);
    if (bytes <= 0)
    {
        return false;
    }
    out[bytes] = '\0';
    return true;
}

// ---- Files ----

bool resolveIpv4(const char* name, za::U32& ipv4)
{
    addrinfo hints{};
    hints.ai_family   = AF_INET;
    hints.ai_socktype = SOCK_DGRAM;
    addrinfo* list    = nullptr;
    if (getaddrinfo(name, nullptr, &hints, &list) != 0 || !list)
    {
        return false;
    }
    bool found = false;
    for (const addrinfo* a = list; a; a = a->ai_next)
    {
        if (a->ai_family == AF_INET && a->ai_addr)
        {
            ipv4  = reinterpret_cast<const sockaddr_in*>(a->ai_addr)->sin_addr.s_addr;
            found = true;
            break;
        }
    }
    freeaddrinfo(list);
    return found;
}

bool fileIdentity(const char* path, FileIdentity& out)
{
    wchar_t wide[MAX_PATH];
    if (!MultiByteToWideChar(CP_UTF8, 0, path, -1, wide, MAX_PATH))
    {
        return false;
    }
    // (a directory's handle needs FILE_FLAG_BACKUP_SEMANTICS; a junction or a link is followed to what it names)
    const HANDLE h = CreateFileW(wide,
                                 FILE_READ_ATTRIBUTES,
                                 FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                                 nullptr,
                                 OPEN_EXISTING,
                                 FILE_FLAG_BACKUP_SEMANTICS,
                                 nullptr);
    if (h == INVALID_HANDLE_VALUE)
    {
        return false;
    }
    BY_HANDLE_FILE_INFORMATION info;
    const bool                 ok = GetFileInformationByHandle(h, &info) != 0;
    CloseHandle(h);
    if (ok)
    {
        out.volume    = info.dwVolumeSerialNumber;
        out.index     = (static_cast<za::U64>(info.nFileIndexHigh) << 32) | info.nFileIndexLow;
        out.directory = (info.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0;
    }
    return ok;
}

void* dirWatchOpen(const char* folder)
{
    wchar_t w[MAX_PATH];
    if (MultiByteToWideChar(CP_UTF8, 0, folder, -1, w, MAX_PATH) <= 0)
    {
        return nullptr;
    }
    const HANDLE note = FindFirstChangeNotificationW(w,
                                                     FALSE,
                                                     FILE_NOTIFY_CHANGE_LAST_WRITE | FILE_NOTIFY_CHANGE_FILE_NAME |
                                                         FILE_NOTIFY_CHANGE_SIZE);
    return note == INVALID_HANDLE_VALUE ? nullptr : note;
}

bool dirWatchChanged(void* watch)
{
    if (!watch || WaitForSingleObject(static_cast<HANDLE>(watch), 0) != WAIT_OBJECT_0)
    {
        return false;
    }
    FindNextChangeNotification(static_cast<HANDLE>(watch));
    return true;
}

void dirWatchClose(void* watch)
{
    if (watch)
    {
        FindCloseChangeNotification(static_cast<HANDLE>(watch));
    }
}

bool guardedRun(void (*fn)(void*), void* ctx, Fault& fault)
{
    fault = Fault{};
    #ifdef _MSC_VER
    __try
    {
        fn(ctx);
    } __except (faultFilter(GetExceptionInformation(), fault))
    {
        return false;
    }
    #else
    fn(ctx);
    #endif
    return true;
}

void describeFault(const Fault& fault, char* out, za::SizeT size)
{
    char      module[MAX_PATH] = "an unknown module";
    uintptr_t offset           = reinterpret_cast<uintptr_t>(fault.address);
    HMODULE   m                = nullptr;
    if (GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                           static_cast<LPCSTR>(fault.address),
                           &m) &&
        m)
    {
        char path[MAX_PATH];
        if (GetModuleFileNameA(m, path, sizeof(path)))
        {
            copyString(module, sizeof(module), afterLastBackslash(path));
        }
        offset -= reinterpret_cast<uintptr_t>(m);
    }
    if (fault.code == EXCEPTION_ACCESS_VIOLATION || fault.code == EXCEPTION_IN_PAGE_ERROR)
    {
        snprintf(out,
                 size,
                 "an access violation %s 0x%llx in %s+0x%llx",
                 fault.access == 0   ? "reading"
                 : fault.access == 1 ? "writing"
                                     : "executing",
                 static_cast<unsigned long long>(fault.target),
                 module,
                 static_cast<unsigned long long>(offset));
    }
    else
    {
        snprintf(out,
                 size,
                 "exception 0x%08lx in %s+0x%llx",
                 static_cast<unsigned long>(fault.code),
                 module,
                 static_cast<unsigned long long>(offset));
    }
}

unsigned char* guardPageAlloc(za::SizeT size)
{
    const za::SizeT bytes = pagesFor(size);
    unsigned char*  mem   = static_cast<unsigned char*>(
        VirtualAlloc(nullptr, bytes + pageSize(), MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE));
    DWORD old = 0;
    if (mem && !VirtualProtect(mem + bytes, pageSize(), PAGE_NOACCESS, &old))
    {
        VirtualFree(mem, 0, MEM_RELEASE);
        mem = nullptr;
    }
    return mem ? mem + bytes : nullptr;
}

void guardPageFree(unsigned char* end, za::SizeT size)
{
    if (end)
    {
        VirtualFree(end - pagesFor(size), 0, MEM_RELEASE);
    }
}

bool foregroundWindow(ForegroundWindow& out)
{
    out         = ForegroundWindow{};
    HWND window = GetForegroundWindow();
    if (!window)
    {
        return false;
    }
    DWORD pid = 0;
    GetWindowThreadProcessId(window, &pid);
    GetWindowTextA(window, out.title, sizeof(out.title));
    char image[MAX_PATH] = "?";
    if (HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid))
    {
        DWORD length = sizeof(image);
        if (!QueryFullProcessImageNameA(process, 0, image, &length))
        {
            copyString(image, sizeof(image), "?");
        }
        CloseHandle(process);
    }
    copyString(out.program, sizeof(out.program), afterLastBackslash(image));
    out.pid  = pid;
    out.ours = pid == GetCurrentProcessId();
    return true;
}

bool localTime(LocalTime& out)
{
    SYSTEMTIME t;
    GetLocalTime(&t);
    out.hour        = t.wHour;
    out.minute      = t.wMinute;
    out.second      = t.wSecond;
    out.millisecond = t.wMilliseconds;
    return true;
}

bool shellOpen(const char* path)
{
    char full[MAX_PATH];
    if (getenv("QVR_TEST_HIDDEN") || !GetFullPathNameA(path, sizeof(full), full, nullptr))
    {
        return false;
    }
    ShellExecuteA(nullptr, "open", full, nullptr, nullptr, SW_SHOWNORMAL);
    return true;
}

bool registryString(RegistryRoot root, const char* key, const char* value, char* out, za::SizeT size)
{
    if (size == 0)
    {
        return false;
    }
    DWORD length = static_cast<DWORD>(size - 1);
    out[0]       = '\0';
    if (RegGetValueA(rootKey(root), key, value, RRF_RT_REG_SZ, nullptr, out, &length) != ERROR_SUCCESS)
    {
        out[0] = '\0';
        return false;
    }
    out[size - 1] = '\0';
    return true;
}

bool registrySubkey(RegistryRoot root, const char* key, unsigned index, char* out, za::SizeT size)
{
    HKEY k;
    if (size == 0 || RegOpenKeyExA(rootKey(root), key, 0, KEY_READ, &k) != ERROR_SUCCESS)
    {
        return false;
    }
    DWORD      length = static_cast<DWORD>(size);
    const bool ok     = RegEnumKeyExA(k, index, out, &length, nullptr, nullptr, nullptr, nullptr) == ERROR_SUCCESS;
    RegCloseKey(k);
    return ok;
}

// The process's environment, the game's C runtime's copy and the shared ucrtbase.dll's: the game has its C runtime
// linked in, so the DLLs that use the shared one have a copy of their own.
void setEnvironment(const char* var, const char* value)
{
    SetEnvironmentVariableA(var, value && value[0] ? value : nullptr);
    _putenv_s(var, value ? value : "");
    using PutenvFunc = int(__cdecl*)(const char*, const char*);
    HMODULE ucrt     = GetModuleHandleA("ucrtbase.dll");
    if (const auto put = ucrt ? reinterpret_cast<PutenvFunc>(GetProcAddress(ucrt, "_putenv_s")) : nullptr)
    {
        put(var, value ? value : "");
    }
}

} // namespace qvr::plat

#endif // _WIN32
