#pragma once
#include "Zancle/String/String.hpp"
#include "Zancle/Container/Vector.hpp"

namespace qvr::timing
{
struct Mark
{
    za::String name;
    double     ms;
    double     at; // seconds since process start
};
struct Work
{
    za::String what;
    double     ms;
    int        count;
};

// Timing is recorded on every host. Interactive clients present progress and can capture a benchmark.
struct View
{
    void (*stepBegin)(const char*);
    void (*stepEnd)();
    void (*mark)(const char*);
    void (*work)(const char*, double);
    void (*begin)(double);
    void (*command)(const char*);
    void (*end)();
    void (*stopProfiler)();
    void (*finishPrefetch)();
    void (*report)(const char*, double, int, const za::Vector<Mark>&, const za::Vector<Work>&);
};
void        attach(const View& hooks);
const View* view();
} // namespace qvr::timing
