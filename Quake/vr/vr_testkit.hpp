#pragma once

// vr_testkit.hpp -- the C++ self-tests' pass/fail counting and their one verdict line. run.sh's -QuitOn and
// run_baseline.py match "<name>: N passed, M failed", so the format lives here and nowhere else.

#include "q_defs.h"
#include "console.h"

// A debug command's or self-check's own body, built for size (clang's minsize: next to no inlining into it), which
// cut such giant command functions' compile time ~10x (vr_agarmor_check.cpp's lookCheck_f 0.5 -> 0.05 s; archive/ROUND26.md,
// "bs3engine"). Only the shell: its hot loops stay in helpers of their own, [[gnu::noinline]], optimised as usual.
#if defined(__clang__)
    #define QVR_DEBUG_CMD __attribute__((minsize))
#else
    #define QVR_DEBUG_CMD
#endif

namespace qvr::testkit
{

// The verdict line: "<name>: N passed, M failed".
inline void verdict(const char* name, const int passed, const int failed)
{
    Con_Printf("%s: %d passed, %d failed\n", name, passed, failed);
}

// Counts checks; a failed one prints "<name>: FAIL <what>" (name: the test's prefix) when `what` is given.
struct Tally
{
    int passed{0};
    int failed{0};

    bool check(const bool ok, const char* name = nullptr, const char* what = nullptr)
    {
        (ok ? passed : failed)++;
        if (!ok && name && what)
        {
            Con_Printf("%s: FAIL %s\n", name, what);
        }
        return ok;
    }

    // Bind the name for this scope. Like check(), only failures are printed.
    [[nodiscard]] auto named(const char* name) &
    {
        return [this, name](bool ok, const char* what) { return check(ok, name, what); };
    }

    // Some tests log each success as well as failures. Count both through check().
    bool report(bool ok, const char* name, const char* what)
    {
        if (check(ok, name, what))
        {
            Con_Printf("%s: PASS %s\n", name, what);
        }
        return ok;
    }

    [[nodiscard]] auto reporter(const char* name) &
    {
        return [this, name](bool ok, const char* what) { report(ok, name, what); };
    }

    void reset()
    {
        *this = Tally{};
    }
    void verdict(const char* name) const
    {
        testkit::verdict(name, passed, failed);
    }
};

} // namespace qvr::testkit
