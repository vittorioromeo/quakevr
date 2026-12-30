// vr_testverdict.cpp -- every *_test command ends on "<command name>: N passed, M failed" (testspeed2).
//
// The tests print their verdict under names of their own ("light grid test: 12 passed, 0 failed"), which scripts and
// docs match, so a run needed the right name to know its end. Here the console's lines are watched while a test runs:
// a verdict under another name is followed by the same counts under the command's. Any test's end then matches
//   <command name>: \d+ passed, \d+ failed
// What is watched: the last command (or cvar set to a value) named *_test or *_selftest that the console or a script
// ran. A test that prints its verdicts before its command returns gets one line, their sum, at the command's end; one
// that goes on over frames gets its line right after each of its verdicts. A verdict another command prints (a report,
// a check of a map) is left alone. The game's tests (VR_Test_Verdict) print to the same console.
// qvr_checks' test_verdicts (the build) fails on a new test command that prints no verdict at all.

#include "vr_process.hpp"
#include "q_stdinc.h"
#include "common.h"
#include "console.h"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/String/String.hpp"
#include "vr_api_runtime.h"
#include "vr_testkit.hpp"
#include "vr_seat_tests.hpp"
#include "Zancle/Container/Vector.hpp"

#include <stdio.h>

namespace qvr::testverdict
{
namespace
{

struct Driver
{
    seattest::Step   step;
    seattest::Active active;
};

struct Running
{
    // Commands share this process queue across local seats and map changes.
    za::Vector<Driver> beforeMenu, afterMenu;
    za::String         test;           // the last test command run ("": none)
    za::String         line;           // the console line being printed
    int                depth{0};       // console commands running, one inside another
    bool               other{false};   // the outermost one is no test
    bool               ownLine{false}; // the running command printed a verdict under its own name
    int                verdicts{0};    // ... how many under others, and their sums
    int                passed{0};
    int                failed{0};
};
mem::Process<Running> running;

[[nodiscard]] bool isTestName(const za::String& name)
{
    return name.endsWith("_test") || name.endsWith("_selftest");
}

void start(const char* name)
{
    running.test     = name;
    running.ownLine  = false;
    running.verdicts = running.passed = running.failed = 0;
    running.line.clear();
}

// "<name>: N passed, M failed" at the line's start (a name with no colon; what follows the counts is free).
[[nodiscard]] bool parse(const char* line, za::String& name, int& passed, int& failed)
{
    while (*line == 1 || *line == 2) // (the console's colour prefixes)
    {
        line++;
    }
    const char* colon = line;
    while (*colon && *colon != ':')
    {
        colon++;
    }
    if (colon == line || colon[0] != ':' || colon[1] != ' ' || colon[2] < '0' || colon[2] > '9')
    {
        return false;
    }
    int end = 0;
    if (sscanf(colon + 2, "%d passed, %d failed%n", &passed, &failed, &end) != 2 || end <= 0)
    {
        return false;
    }
    name = za::String(line, static_cast<za::SizeT>(colon - line));
    return true;
}

void lineDone()
{
    za::String name;
    int        passed = 0, failed = 0;
    if ((running.depth > 0 && running.other) || !parse(running.line.cStr(), name, passed, failed))
    {
        return;
    }
    if (!q_strcasecmp(name.cStr(), running.test.cStr()))
    {
        running.ownLine = true;
        return;
    }
    if (running.depth > 0)
    {
        running.verdicts++;
        running.passed += passed;
        running.failed += failed;
        return;
    }
    running.line.clear(); // (the line below comes back here)
    testkit::verdict(running.test.cStr(), passed, failed);
}

} // namespace
} // namespace qvr::testverdict

using qvr::testverdict::running;

namespace qvr::seattest
{
void start(Step step, Active active, Phase phase)
{
    auto& jobs = phase == Phase::BeforeMenu ? running.beforeMenu : running.afterMenu;
    for (const auto& job : jobs)
        if (job.step == step)
            return; // A restart resets the scenario's own state, never ticks it twice.
    jobs.pushBack({step, active});
}

void advance(Phase phase)
{
    auto&      jobs  = phase == Phase::BeforeMenu ? running.beforeMenu : running.afterMenu;
    const auto count = jobs.size();
    if (!count)
        return;

    // Copy before calling a step. It can start another command, which waits for the next frame.
    za::SizeT kept = 0;
    for (za::SizeT i = 0; i < jobs.size(); ++i)
    {
        const auto job = jobs[i];
        if (i < count && !job.active())
            continue;
        jobs[kept++] = job;
        if (i < count)
            job.step();
    }
    jobs.resize(kept);
}
} // namespace qvr::seattest

extern "C" void VR_TestVerdict(const char* name, int passed, int failed)
{
    qvr::testkit::verdict(name, passed, failed);
}

extern "C" void VR_TestCommandBegin(const char* name)
{
    if (running.depth++ > 0)
    {
        return;
    }
    running.other = !qvr::testverdict::isTestName(name);
    if (!running.other)
    {
        qvr::testverdict::start(name);
    }
}

extern "C" void VR_TestCommandEnd(void)
{
    if (running.depth <= 0 || --running.depth > 0) // (0 already: the command reset the tests' state)
    {
        return;
    }
    if (!running.other && running.verdicts > 0 && !running.ownLine)
    {
        qvr::testkit::verdict(running.test.cStr(), running.passed, running.failed);
    }
    running.other = false;
}

extern "C" void VR_TestCvarSet(const char* name)
{
    if (running.depth == 0 && qvr::testverdict::isTestName(name))
    {
        qvr::testverdict::start(name);
    }
}

extern "C" void VR_TestCommandsReset(qboolean forget)
{
    running.depth = 0;
    running.other = false;
    if (forget)
    {
        qvr::testverdict::start("");
    }
}

extern "C" void VR_TestVerdictPrint(const char* text)
{
    if (running.test.empty())
    {
        return;
    }
    for (const char* p = text; *p; p++)
    {
        if (*p == '\n')
        {
            qvr::testverdict::lineDone();
            running.line.clear();
            continue;
        }
        running.line += *p;
    }
}
