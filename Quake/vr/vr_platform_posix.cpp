// QVR (build speed, includes10): vr_platform.h on Linux and Android: what each caller did there before (often
// nothing: these services are Windows-only).

#ifndef _WIN32

#include "vr_platform.h"

#include <dlfcn.h>
#include <stdio.h>
#include <sys/stat.h>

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
    if(lib)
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

void comInitThread()
{
}

bool hiResSleep(double)
{
    return false;
}

bool fileIdentity(const char* path, FileIdentity& out)
{
    struct stat st;
    if(stat(path, &st) != 0)
    {
        return false;
    }
    out.volume = static_cast<za::U64>(st.st_dev);
    out.index = static_cast<za::U64>(st.st_ino);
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

void* glCurrentContext()
{
    return nullptr;
}

void* glCurrentDC()
{
    return nullptr;
}

bool glMakeCurrent(void*, void*)
{
    return false;
}

bool registryString(RegistryRoot, const char*, const char*, char* out, za::SizeT size)
{
    if(size)
    {
        out[0] = '\0';
    }
    return false;
}

bool registrySubkey(RegistryRoot, const char*, unsigned, char*, za::SizeT)
{
    return false;
}

} // namespace qvr::plat

#endif // !_WIN32
