#pragma once
#include "vr_profile.hpp"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/String/String.hpp"

namespace qvr::profile
{
// Installed once before sampling on interactive hosts. Query handles stay opaque to the CPU profiler.
struct View
{
    const char* (*beginFrame)();
    bool (*inVR)();
    void (*appendContext)(za::String&);
    void (*push)(const char*);
    void (*pop)();
    int (*depth)();
    bool (*timers)();
    void (*generate)(int, unsigned*);
    void (*stamp)(unsigned);
    bool (*ready)(unsigned);
    za::U64 (*result)(unsigned);
    int (*tagOf)(const char*);
    bool (*scopeBegin)(int);
    void (*scopeEnd)(int, za::I64);
    bool (*recording)();
    bool (*sampleAll)();
    void (*cpuFrame)(za::U64, double, double, double, double, const za::I64 (&)[PhaseCount], bool);
    void (*gpuFrame)(za::U64, const double (*)[PhaseCount], double, double, bool);
};
void attachView(const View& view);

const char* currentMarker();
const char* currentScope();
} // namespace qvr::profile
