// QVR (build speed, includes10): vr_platform.h on Linux and Android: what each caller did there before (often
// nothing: these services are Windows-only).

#ifndef _WIN32

    #include "vr_platform.h"

    #include "Zancle/Base/Memcpy.hpp"
    #include "Zancle/Container/Vector.hpp"
    #include "Zancle/String/String.hpp"

    #include <dlfcn.h>
    #include <fcntl.h>
    #include <netdb.h>
    #include <netinet/in.h>
    #include <signal.h>
    #include <spawn.h>
    #include <stdlib.h>
    #include <sys/resource.h>
    #include <sys/socket.h>
    #include <time.h>
    #include <sys/wait.h>
    #include <unistd.h>
    #include <stdio.h>
    #include <sys/stat.h>

extern char** environ;

namespace qvr::plat
{

void* libOpen(const char* path)
{
    return dlopen(path, RTLD_NOW);
}

void* libFindLoaded(const char* name)
{
    return dlopen(name, RTLD_NOW | RTLD_NOLOAD);
}

void* libSymbol(void* lib, const char* name)
{
    return lib ? dlsym(lib, name) : nullptr;
}

void libClose(void* lib)
{
    if (lib)
    {
        dlclose(lib);
    }
}

unsigned long lastError()
{
    return 0;
}

double processCpuSeconds()
{
    return 0.0;
}

double processAgeSeconds()
{
    return -1.0;
}

za::U64 threadCycles()
{
    return 0u;
}

ThreadUsage threadUsage()
{
    ThreadUsage u;
    timespec    ts{};
    if (clock_gettime(CLOCK_THREAD_CPUTIME_ID, &ts) == 0)
    {
        u.cpuSeconds = static_cast<double>(ts.tv_sec) + static_cast<double>(ts.tv_nsec) * 1e-9;
    }
    #ifdef RUSAGE_THREAD
    rusage r{};
    if (getrusage(RUSAGE_THREAD, &r) == 0)
    {
        u.preempted = r.ru_nivcsw;
        u.waited    = r.ru_nvcsw;
        u.faults    = r.ru_minflt + r.ru_majflt;
    }
    #endif
    return u;
}

void threadsNormalPriority()
{
}

void endProcess(int code)
{
    _exit(code);
}

void comInitThread()
{
}

bool hiResSleep(double)
{
    return false;
}

int preferFastCores()
{
    return 0;
}

void aheadOfWorkers()
{
}

void fullSpeedInBackground(bool)
{
}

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
    struct stat st;
    if (stat(path, &st) != 0)
    {
        return false;
    }
    out.volume    = static_cast<za::U64>(st.st_dev);
    out.index     = static_cast<za::U64>(st.st_ino);
    out.directory = S_ISDIR(st.st_mode);
    return true;
}

void* dirWatchOpen(const char*)
{
    return nullptr;
}

bool dirWatchChanged(void*)
{
    return false;
}

void dirWatchClose(void*)
{
}

bool guardedRun(void (*fn)(void*), void* ctx, Fault& fault)
{
    // No structured exceptions: a crash inside is the crash handler's (vr_crash.cpp), never caught here.
    fault = Fault{};
    fn(ctx);
    return true;
}

void describeFault(const Fault& fault, char* out, za::SizeT size)
{
    snprintf(out, size, "fault %u", fault.code);
}

unsigned char* guardPageAlloc(za::SizeT)
{
    return nullptr;
}

void guardPageFree(unsigned char*, za::SizeT)
{
}

bool foregroundWindow(ForegroundWindow& out)
{
    out = ForegroundWindow{};
    return false;
}

bool localTime(LocalTime& out)
{
    out = LocalTime{};
    return false;
}

bool shellOpen(const char*)
{
    return false;
}

bool registryString(RegistryRoot, const char*, const char*, char* out, za::SizeT size)
{
    if (size)
    {
        out[0] = '\0';
    }
    return false;
}

bool registrySubkey(RegistryRoot, const char*, unsigned, char*, za::SizeT)
{
    return false;
}

// ---- Child processes (what vr_relight_process, vr_motion_child and vr_blender did here before) ----

namespace
{
[[nodiscard]] pid_t pidOf(void* process)
{
    return static_cast<pid_t>(reinterpret_cast<za::U64>(process));
}
} // namespace

void* spawn(const Spawn& s, char* error, za::SizeT errorSize)
{
    if (s.commandLine)
    {
        // (a whole command line, through the shell, in the background: detached only)
        za::String cmd{s.commandLine};
        cmd += " &";
        if (system(cmd.cStr()) != 0)
        {
            snprintf(error, errorSize, "can't start it");
            return nullptr;
        }
        return reinterpret_cast<void*>(static_cast<za::U64>(1)); // (started, not kept)
    }
    char        self[4096];
    const char* exe = s.exe;
    if (!exe)
    {
        const ssize_t n = readlink("/proc/self/exe", self, sizeof(self) - 1);
        if (n <= 0)
        {
            snprintf(error, errorSize, "can't find the game's executable");
            return nullptr;
        }
        self[n] = '\0';
        exe     = self;
    }
    za::Vector<char*> argv{const_cast<char*>(exe)};
    for (const char* const* a = s.args; a && *a; a++)
    {
        argv.pushBack(const_cast<char*>(*a));
    }
    argv.pushBack(nullptr);
    za::Vector<char*> envp;
    for (char** e = environ; *e; e++)
    {
        envp.pushBack(*e);
    }
    for (const char* const* e = s.env; e && *e; e++)
    {
        envp.pushBack(const_cast<char*>(*e));
    }
    envp.pushBack(nullptr);
    int                        fd = -1;
    posix_spawn_file_actions_t actions;
    posix_spawn_file_actions_init(&actions);
    if (s.log)
    {
        fd = open(s.log, O_WRONLY | O_CREAT | O_TRUNC, 0644);
        if (fd < 0)
        {
            posix_spawn_file_actions_destroy(&actions);
            snprintf(error, errorSize, "can't write its log");
            return nullptr;
        }
        posix_spawn_file_actions_adddup2(&actions, fd, 1);
        posix_spawn_file_actions_adddup2(&actions, fd, 2);
    }
    pid_t     pid = 0;
    const int rc  = posix_spawn(&pid, exe, &actions, nullptr, argv.data(), envp.data());
    posix_spawn_file_actions_destroy(&actions);
    if (fd >= 0)
    {
        close(fd);
    }
    if (rc != 0 || pid <= 0)
    {
        snprintf(error, errorSize, "can't start it");
        return nullptr;
    }
    return reinterpret_cast<void*>(static_cast<za::U64>(pid));
}

bool spawnRunning(void* process, int& exitCode)
{
    int         status = 0;
    const pid_t r      = waitpid(pidOf(process), &status, WNOHANG);
    if (r == 0)
    {
        return true;
    }
    exitCode = r > 0 && WIFEXITED(status) ? WEXITSTATUS(status) : -1; // r < 0: the status is unknown
    return false;
}

void spawnKill(void* process)
{
    kill(pidOf(process), SIGTERM);
}

void spawnStop(void* process)
{
    int status = 0;
    kill(pidOf(process), SIGTERM);
    waitpid(pidOf(process), &status, 0);
}

int spawnId(void* process)
{
    return static_cast<int>(pidOf(process));
}

double spawnCpuSeconds(void* process)
{
    char path[64];
    snprintf(path, sizeof(path), "/proc/%d/stat", static_cast<int>(pidOf(process)));
    FILE* const f = fopen(path, "r");
    if (!f)
    {
        return -1.0;
    }
    // (its 14th and 15th values, after the name in brackets, which may hold spaces)
    unsigned long user = 0, kernel = 0;
    const int     got = fscanf(f, "%*d (%*[^)]) %*c %*d %*d %*d %*d %*d %*u %*u %*u %*u %*u %lu %lu", &user, &kernel);
    fclose(f);
    return got == 2 ? static_cast<double>(user + kernel) / static_cast<double>(sysconf(_SC_CLK_TCK)) : -1.0;
}

void spawnCloseJob()
{
}

bool findOnPath(const char* name, char* out, za::SizeT size)
{
    const char* path = getenv("PATH");
    if (!path || size == 0)
    {
        return false;
    }
    za::String dir;
    for (const char* p = path;; p++)
    {
        if (*p == ':' || *p == '\0')
        {
            if (!dir.empty())
            {
                za::String full = dir;
                full += "/";
                full += name;
                if (access(full.cStr(), X_OK) == 0 && full.size() < size)
                {
                    ZA_MEMCPY(out, full.cStr(), full.size() + 1);
                    return true;
                }
            }
            dir.clear();
            if (*p == '\0')
            {
                break;
            }
            continue;
        }
        dir.pushBack(*p);
    }
    return false;
}

void setEnvironment(const char* var, const char* value)
{
    if (value && value[0])
    {
        setenv(var, value, 1);
    }
    else
    {
        unsetenv(var);
    }
}

} // namespace qvr::plat

#endif // !_WIN32
