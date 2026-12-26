// qvr_checks: the build's source checks in one tool (Tools/qvr_checks/README.md).
//
//   qvr_checks [--tree DIR] <check> [its arguments]
//   qvr_checks [--tree DIR] all [--qchash HASH] [--times]
//
// `all` runs every check at once (a thread each) and prints each one's result as a block, in a fixed order, as the
// kit's build.sh printed them: a passing check prints nothing (the FGD check prints its one line), a failing one its
// last lines and a "... FAILED" line. Exit 1 when a check fails (the FGD check only warns, as before).
#include "common.hpp"

#include "Zancle/Base/GetArraySize.hpp"
#include "Zancle/Chrono/Clock.hpp"
#include "Zancle/Concurrency/Thread.hpp"

#include <cstdio>
#include <cstdlib>
#include <exception>

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>

namespace qvrc
{
namespace
{

using CheckFn = int (*)(const Ctx&, const Args&, Out&);

struct Check
{
    const char* name;
    CheckFn     fn;
    const char* help;
};

constexpr Check checks[] = {
    // clang-format off
    {"fgd", fgdgen, "runs Misc/trenchbroom/fgdgen.py (Python: skipped without it) with these arguments"},
    {"statics", checkStatics, "no function-local static/thread_local in Quake/vr that is not constexpr [files...]"},
    {"seat_state", checkSeatState, "no new mutable file-scope state in client-side code (splitscreen) [--tighten]"},
    {"toolsync", checkToolSync, "the toolgun changes the game only in its tool actions' serve functions (vr_toolact.hpp)"},
    {"pose_sync", checkPoseSync, "the poser draws every body action (kick, sweep, stomp, wall kick) on every body, from the player's own state"},
    {"pose_parity", checkPoseParity, "every flat Rig Studio ImGui feature has a row in docs/vr-port/POSE_PARITY.md (its VR counterpart, n/a, or a gap under the ceiling)"},
    {"test_numbers", checkTestNumbers, "the numbered tests' dispatchers against Quake/game/test_numbers.txt [--list]"},
    {"test_verdicts", checkTestVerdicts, "every *_test command ends on a verdict line, \"<name>: N passed, M failed\" (or is in Misc/quakevr/test_verdicts_allowlist.txt, with why) [--list]"},
    {"toolgun_weapons", checkToolgunWeapons, "every weapon id has a row in the toolgun's Weapons section"},
    {"canonical", checkCanonical, "no new copies of the canonical helpers [--list FAMILY | --tighten]"},
    {"std_uses", checkStdUses, "Zancle, not std:: (docs/vr-port/ZANCLE.md): no std:: use or std header past the allowlist [--list]"},
    {"client_prefs", checkClientPrefs, "every QVR_PREF setting in vr_cvars.inc is in vr_prefs_wire.hpp's prefNames, and the reverse"},
    {"setpos_walk", checkSetposWalk, "no test script walks after a setpos with its noclip still on"},
    {"glsl_main", checkGlslMain, "every GLSL shader stage (raw strings with #version, .glsl files) defines void main( (a renamed entry point fails to link)"},
    {"glsl_bindings", checkGlslBindings, "every GLSL storage buffer, uniform block and image binding (and the engine's storage binds) under the limits we target: 16, 24, 8 (Quake/vr/vr_gllimits.cpp) [files...]"},
    {"game_frames", checkGameFrames, "Quake/vr/vr_mdl_frames.inc is current (Misc/quakevr/game_frames.py --check; Python)"},
    {"game_fnum", checkGameFnum, "each rewritten game file's fnum constants match their game_table.cpp lines (name and index)"},
    {"game_types", checkGameTypes, "game_fields.h/game_globals.h type strings, entities and functions as the tables do (Misc/quakevr/game_types.py --check; Python)"},
    {"game_bi", checkGameBi, "Quake/game/game_bi.h (the builtins' typed wrappers) is what Misc/quakevr/game_bi.py --gen writes from game_bi.txt (Python)"},
    {"game_gview", checkGameGview, "Quake/game/gview/ (each game file's view of qglobals: the globals it names) and game_gview_check.cpp match the files (Misc/quakevr/game_gview.py --check; Python)"},
    {"weapon_state", checkWeaponState, "a weapon's state is its record's, never decided by a per-hand copy (Misc/quakevr/weapon_state_check.py; Python; docs/vr-port/WEAPON_STATE.md)"},
    {"pose_table", checkPoseTable, "Quake/vr/vr_agpose.cpp shipped[]: one row per pose key code, one line per row, clang-format off (Misc/quakevr/pose_defaults.py --check; Python)"},
    {"pose_golden", checkPoseGolden, "Quake/vr/vr_agpose.cpp: the shipped pose keys and IK stretch in effect (a code's first row, as agpose's lookup) match its `// pose_golden` line (Misc/quakevr/pose_defaults.py --check-golden; Python)"},
    {"game_unity", checkGameUnity, "the game unity groups average 4 files or more at QVR_GAME_UNITY=8 (Misc/quakevr/game_unity.py --check; Python)"},
    {"game_names", checkGameNames, "the game functions the engine looks up by name, quoted or built with va(), are in game_table.cpp [--list] (Misc/quakevr/game_names.py; Python)"},
    {"engine_unity", checkEngineUnity, "the engine unity groups average 2.5 files or more at QVR_UNITY_BATCH=8 (Misc/quakevr/engine_unity.py --check; Python)"},
    {"cvar_areas", checkCvarAreas, "Quake/vr/cvars/ matches vr_cvars.inc (Misc/quakevr/includes/gen_cvar_areas.py --check; Python)"},
    {"tune_set", checkTuneSet, "no cvar_set of a tuning constant (it never applies: bi::tune_set / tunableSet; Misc/quakevr/tune_set_check.py; Python)"},
    {"tunable_areas", checkTunableAreas, "Quake/vr/tunables/ matches vr_tunables.inc (Misc/quakevr/includes/gen_tunable_areas.py --check; Python)"},
    {"gl_api", checkGlApi, "Quake/q_glapi.h declares the GL names the engine uses (Misc/quakevr/includes/gen_q_glapi.py --check; Python)"},
    {"vk_ported", checkVkPorted, "the files of Quake/ported.txt, which the Vulkan port is done with, name nothing of GL's (Misc/quakevr/vulkan/ledger.py --check; Python)"},
    {"iw_markers", checkIwMarkers, "every change to an original Ironwail file carries a QVR marker (Misc/quakevr/iw_diff.py --check --strict; Python; docs/vr-port/IRONWAIL_ISOLATION.md)"},
    {"format", checkFormat, "the first-party files in scope are clang-formatted [--all | --fix | --base REF | files...] (Misc/quakevr/clang_checks.py; Python)"},
    {"tidy", checkTidy, "clang-tidy over the first-party files in scope, no finding past the baseline [--all | --fix | files...] (Misc/quakevr/clang_checks.py; Python; not in all)"},
    // clang-format on
};

// How `all` reports a failure: how many of the check's last lines, the line after them, and whether it fails the build.
struct AllEntry
{
    const char* name;
    int         tail;   // 0: the whole output, always printed
    const char* failed; // the line after a failure
    bool        fatal;
};

constexpr AllEntry allEntries[] = {
    // clang-format off
    {"fgd", 0, "FGD CHECK FAILED (see docs/vr-port/MAPPING.md, 'Adding an entity')", false},
    {"statics", 12, "STATICS CHECK FAILED (see docs/vr-port/CODE_STYLE.md, 'Scratch buffers and caches')", true},
    {"seat_state", 12, "SEAT STATE CHECK FAILED (see docs/vr-port/SPLITSCREEN.md, 'The seat_state check')", true},
    {"toolsync", 12, "TOOLSYNC CHECK FAILED (see docs/vr-port/TOOLGUN.md, 'Sync: tool actions')", true},
    {"pose_sync", 12, "POSE SYNC CHECK FAILED (see docs/vr-port/CODE_STYLE.md, 'Body actions are per player')", true},
    {"pose_parity", 12, "POSE PARITY CHECK FAILED (a flat Rig Studio feature without a VR Pose Studio counterpart: see docs/vr-port/POSE_PARITY.md)", true},
    {"test_numbers", 12, "TEST NUMBERS CHECK FAILED (see docs/vr-port/TESTING.md, 'Test numbers')", true},
    {"test_verdicts", 12, "TEST VERDICTS CHECK FAILED (see docs/vr-port/TESTING.md, 'Writing a test')", true},
    {"canonical", 12, "CANONICAL HELPERS CHECK FAILED (see docs/vr-port/CODE_STYLE.md, 'Canonical helpers')", true},
    {"std_uses", 12, "STD USES CHECK FAILED (see docs/vr-port/ZANCLE.md)", true},
    {"client_prefs", 12, "CLIENT PREFS CHECK FAILED (see Quake/vr/vr_cvars.hpp, QVR_PREF)", true},
    {"setpos_walk", 12, "SETPOS WALK CHECK FAILED (setpos turns noclip on: see docs/vr-port/TESTING.md, 'setpos')", true},
    {"glsl_main", 12, "GLSL MAIN CHECK FAILED (a shader stage must define void main(: its program would not link)", true},
    {"glsl_bindings", 12, "GLSL BINDINGS CHECK FAILED (a binding past the smallest GPU limits we run on: see Quake/vr/vr_gllimits.cpp)", true},
    {"game_frames", 12, "GAME FRAMES CHECK FAILED (run python Misc/quakevr/game_frames.py: docs/vr-port/CODE_STYLE.md, 'Game code')", true},
    {"game_fnum", 12, "GAME FNUM CHECK FAILED (a namespace fnum constant is not its game_table.cpp line: docs/vr-port/GAME_CPP_IDIOMS.md)", true},
    {"game_types", 12, "GAME TYPES CHECK FAILED (run python Misc/quakevr/game_types.py: docs/vr-port/GAME_CPP_IDIOMS.md, step 3)", true},
    {"game_bi", 12, "GAME BI CHECK FAILED (run python Misc/quakevr/game_bi.py --gen: docs/vr-port/GAME_CPP_IDIOMS.md, step 5)", true},
    {"pose_table", 12, "POSE TABLE CHECK FAILED (python Misc/quakevr/pose_defaults.py --fix-table: Quake/vr/vr_agpose.cpp shipped[], one row per code and line)", true},
    {"weapon_state", 12, "WEAPON STATE CHECK FAILED (see docs/vr-port/WEAPON_STATE.md: one state, the record's)", true},
    {"pose_golden", 12, "POSE GOLDEN CHECK FAILED (a pose key in effect changed unrecorded: python Misc/quakevr/pose_defaults.py --golden-diff HEAD; meant: --golden)", true},
    {"game_unity", 4, "GAME UNITY CHECK FAILED (a name the game files share splits the unity groups: docs/vr-port/BUILD_SPEED.md, 'unityfix')", true},
    {"game_names", 12, "GAME NAMES CHECK FAILED (the engine looks up a game function that is not there: Misc/quakevr/game_names.py)", true},
    {"engine_unity", 4, "ENGINE UNITY CHECK FAILED (a name or using-directive the engine files share splits the unity groups: docs/vr-port/BUILD_SPEED.md, 'Unity builds for the whole engine')", true},
    {"cvar_areas", 12, "CVAR AREAS CHECK FAILED (run python Misc/quakevr/includes/gen_cvar_areas.py: Quake/vr/vr_cvars.hpp)", true},
    {"tune_set", 12, "TUNE SET CHECK FAILED (a tuning constant is no cvar: use bi::tune_set, not cvar_set)", true},
    {"tunable_areas", 12, "TUNABLE AREAS CHECK FAILED (run python Misc/quakevr/includes/gen_tunable_areas.py: Quake/vr/vr_tunables.hpp)", true},
    {"gl_api", 12, "GL API CHECK FAILED (run python Misc/quakevr/includes/gen_q_glapi.py: Quake/q_gl.h)", true},
    {"vk_ported", 12, "VK PORTED CHECK FAILED (a name of OpenGL's in a file that the Vulkan port is done with: docs/vr-port/vulkan/DESIGN.md, 9 and 11; Quake/ported.txt)", true},
    {"iw_markers", 12, "IW MARKERS CHECK FAILED (mark the change `// QVR: why`: docs/vr-port/IRONWAIL_ISOLATION.md; Misc/quakevr/iw_diff.py --check --strict lists them)", true},
    // The changed files only (since the merge base with origin/next). tidy is not here (minutes): qvr tidy, qvr_checks tidy.
    {"format", 12, "FORMAT CHECK FAILED (python Misc/quakevr/clang_checks.py format --fix, or qvr format -Fix: docs/vr-port/CODE_STYLE.md, 'Formatting and clang-tidy')", true},
    // clang-format on
};

const Check* findCheck(za::StringView name)
{
    for (const auto& c : checks)
    {
        if (name == c.name)
        {
            return &c;
        }
    }
    return nullptr;
}

// A check run, an exception from it (a std::regex error, a std::filesystem one, an allocation failure, ...) reported as
// its failure instead of ending the tool with no output (exit 3: build.sh's "BUILD FAILED" with an empty log).
int runCheck(const Check& c, const Ctx& ctx, const Args& args, Out& out)
{
    try
    {
        return c.fn(ctx, args, out);
    } catch (const Stop& s)
    {
        out.line("{}: {}", c.name, s.why);
        return 1;
    } catch (const std::exception& e)
    {
        out.line("{}: the check crashed: {}", c.name, e.what());
        return 2;
    }
}

void print(za::StringView s)
{
    fwrite(s.data(), 1, s.size(), stdout);
}

za::String lastLines(za::StringView s, int n)
{
    // (as `echo "$(cmd)" | tail -n`: the trailing newlines dropped, then the last n lines)
    while (!s.empty() && s.back() == '\n')
    {
        s.removeSuffix(1);
    }
    const auto lines = splitLines(s);
    za::String o;
    for (za::SizeT k = lines.size() > static_cast<za::SizeT>(n) ? lines.size() - n : 0; k < lines.size(); ++k)
    {
        o += lines[k];
        o += '\n';
    }
    return o;
}

int runAll(const Ctx& ctx, const Args& args)
{
    za::String qchash;
    bool       times = false;
    for (za::SizeT i = 0; i < args.size(); ++i)
    {
        if (args[i] == "--qchash" && i + 1 < args.size())
        {
            qchash = args[++i];
        }
        else if (args[i] == "--times")
        {
            times = true;
        }
    }
    const fs::path stamp   = ctx.tree / "scratch" / ".qc_precedence_pass";
    const auto     trimmed = [](za::StringView s)
    {
        while (!s.empty() && isSpace(s.back()))
        {
            s.removeSuffix(1);
        }
        return s;
    };
    // The precedence check compiles the QC twice: skipped when the QC hasn't changed since its last pass.
    const bool skipPrecedence = !qchash.empty() && trimmed(readRaw(stamp)) == qchash;

    constexpr za::SizeT count = za::getArraySize(allEntries);
    struct Result
    {
        Out    out;
        int    rc      = 0;
        double seconds = 0;
        bool   ran     = false;
    };
    Result                 results[count];
    za::Vector<za::Thread> threads;
    for (za::SizeT i = 0; i < count; ++i)
    {
        if (skipPrecedence && za::StringView(allEntries[i].name) == "qc_precedence")
        {
            continue;
        }
        threads.emplaceBack([&, i]
        {
            const za::I64 t0 = za::Clock::nowNanoseconds();
            const Check*  c  = findCheck(allEntries[i].name);
            Args          a;
            if (za::StringView(c->name) == "fgd" || za::StringView(c->name) == "cvars_qc")
            {
                a.emplaceBack("--check");
            }
            results[i].rc      = runCheck(*c, ctx, a, results[i].out);
            results[i].ran     = true;
            results[i].seconds = za::nanosecondsToSeconds(za::Clock::nowNanoseconds() - t0);
        });
    }
    for (auto& t : threads)
    {
        t.join();
    }
    int        rc = 0;
    za::String timing;
    for (za::SizeT i = 0; i < count; ++i)
    {
        const auto& e = allEntries[i];
        const auto& r = results[i];
        if (!r.ran)
        {
            continue;
        }
        appendFmt(timing, " {} {:.2f}", e.name, r.seconds);
        if (e.tail == 0)
        {
            print(r.out.text);
        }
        if (r.rc != 0)
        {
            if (e.tail != 0)
            {
                print(lastLines(r.out.text, e.tail));
            }
            print(e.failed);
            print("\n");
            if (e.fatal)
            {
                rc = 1;
            }
        }
        else if (za::StringView(e.name) == "qc_precedence" && !qchash.empty())
        {
            std::error_code ec;
            fs::create_directories(stamp.parent_path(), ec);
            writeRaw(stamp, qchash + "\n");
        }
    }
    if (times)
    {
        fprintf(stderr, "qvr_checks: seconds:%s\n", timing.cStr());
    }
    fflush(stdout);
    return rc;
}

int usage()
{
    za::String
        s = "usage: qvr_checks [--tree DIR] <check> [arguments]\n"
            "  all [--qchash HASH] [--times]   every check at once (the kit's build.sh)\n";
    for (const auto& c : checks)
    {
        appendFmt(s, "  {:<14} {}\n", c.name, c.help);
    }
    print(s);
    return 2;
}

} // namespace
} // namespace qvrc

int main(int argc, char** argv)
{
    using namespace qvrc;
    // No error dialogs: a crash or a failed DLL load ends the process quietly (the builds run unattended).
    SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX | SEM_NOOPENFILEERRORBOX);
    _set_abort_behavior(0, _WRITE_ABORT_MSG | _CALL_REPORTFAULT);

    Ctx ctx;
    ctx.tree = fs::current_path();
    za::String cmd;
    Args       args;
    for (int i = 1; i < argc; ++i)
    {
        const za::StringView a = argv[i];
        if (a == "--tree" && i + 1 < argc)
        {
            ctx.tree = argv[++i];
        }
        else if (a == "--fteqcc" && i + 1 < argc)
        {
            ++i; // (no QuakeC compiler any more: the kit's build.sh still passes it; ignored)
        }
        else if (cmd.empty() && !a.startsWith('-'))
        {
            cmd = a;
        }
        else
        {
            args.emplaceBack(a);
        }
    }
    std::error_code ec;
    ctx.tree = fs::absolute(ctx.tree, ec).lexically_normal();
    if (cmd.empty() || cmd == "help")
    {
        return usage();
    }
    if (cmd == "all")
    {
        return runAll(ctx, args);
    }
    const Check* c = findCheck(cmd);
    if (!c)
    {
        return usage();
    }
    Out       out;
    const int rc = runCheck(*c, ctx, args, out);
    print(out.text);
    fflush(stdout);
    return rc;
}
