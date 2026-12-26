// The small checks: fgd, toolgun_weapons, client_prefs, setpos_walk (progs_format and builtins retired with the
// QuakeC at the source switch).
#include "common.hpp"
#include "maps.hpp"

#include <regex>

namespace qvrc
{

namespace
{
// A Python script of the tree run as a process with these arguments, its output to out; 0 (skipped) without Python or
// the script.
int runPython(const Ctx& ctx, const char* rel, const Args& args, Out& out)
{
    const fs::path  script = ctx.tree / rel;
    std::error_code ec;
    fs::path        python = which("python");
    if (python.empty())
    {
        python = which("py");
    }
    if (!fs::is_regular_file(script, ec) || python.empty())
    {
        return 0;
    }
    za::Vector<za::String> cmd = {pathStr(python), pathStr(script)};
    for (const auto& a : args)
    {
        cmd.pushBack(a);
    }
    const ProcResult r = runProcess(cmd, ctx.tree, true);
    out.text += withoutCr(r.out);
    return r.started ? r.rc : 1;
}
} // namespace

// fgd: TrenchBroom's entity definitions (Misc/trenchbroom/fgdgen.py, still Python: a generator with its own FGD parser
// and model() expression evaluator) run as a process, so `all` runs it beside the others. Skipped without Python or
// the script.
int fgdgen(const Ctx& ctx, const Args& args, Out& out)
{
    return runPython(ctx, "Misc/trenchbroom/fgdgen.py", args, out);
}

// game_frames: Quake/vr/vr_mdl_frames.inc (the dequant's frame table) is what Misc/quakevr/game_frames.py writes from
// the game code now (vmimage: a frame function added without rerunning it). Skipped without Python.
int checkGameFrames(const Ctx& ctx, const Args& args, Out& out)
{
    (void)args;
    return runPython(ctx, "Misc/quakevr/game_frames.py", Args{"--check"}, out);
}

// game_types: game_fields.h's and game_globals.h's members are game::Str / game::Ent / game::Fn where game_table.cpp's
// fields and game_defs.cpp's globals type them a string, an entity or a function (Misc/quakevr/game_types.py --check:
// a field or global added as an int; GAME_CPP_IDIOMS.md step 3). Skipped without Python.
int checkGameTypes(const Ctx& ctx, const Args& args, Out& out)
{
    (void)args;
    return runPython(ctx, "Misc/quakevr/game_types.py", Args{"--check"}, out);
}

// game_bi: Quake/game/game_bi.h (game::bi::, the builtins as typed calls) is what Misc/quakevr/game_bi.py --gen writes
// from Misc/quakevr/game_bi.txt, the signature table (a row edited without regenerating; GAME_CPP_IDIOMS.md step 5).
// Skipped without Python.
int checkGameBi(const Ctx& ctx, const Args& args, Out& out)
{
    (void)args;
    return runPython(ctx, "Misc/quakevr/game_bi.py", Args{"--check"}, out);
}

// game_gview: each game file's view of the globals (Quake/game/gview/<file>.h: the qglobals members it names, at their
// offsets; BUILD_SPEED.md "globsplit") is what Misc/quakevr/game_gview.py writes now (a global named in a file without
// rerunning it fails that file's compile anyway; this also catches a view left with globals the file no longer names).
int checkGameGview(const Ctx& ctx, const Args& args, Out& out)
{
    (void)args;
    return runPython(ctx, "Misc/quakevr/game_gview.py", Args{"--check"}, out);
}

// pose_table: Quake/vr/vr_agpose.cpp's shipped[] (the shipped pose keys) has one row per code, each on one line, between
// clang-format off and on (Misc/quakevr/pose_defaults.py --check; posefix, 2026-12-02: clang-format wrapped the rows,
// the ship's promotion no longer found them and appended his ~139 keys again on every ship). Skipped without Python.
int checkPoseTable(const Ctx& ctx, const Args& args, Out& out)
{
    (void)args;
    return runPython(ctx, "Misc/quakevr/pose_defaults.py", Args{"--check"}, out);
}

// weapon_state (wpnstate, his VR notes vrtesthall_2026-12-02_17-36-33 .. 17-38-46): a weapon's state is its record's,
// one copy wherever the weapon is (docs/vr-port/WEAPON_STATE.md): no record's state written through another entity's
// remembered record (a per-hand copy deciding it), and the files writing records' state as the reviewed baseline
// (Misc/quakevr/weapon_state_check.py; Python).
int checkWeaponState(const Ctx& ctx, const Args& args, Out& out)
{
    (void)args;
    return runPython(ctx, "Misc/quakevr/weapon_state_check.py", Args{"--check"}, out);
}

// pose_golden: the shipped pose keys and IK stretch in effect (each code's FIRST row, as agpose's shippedRowOf and
// shippedStretchOf take it) match vr_agpose.cpp's `// pose_golden` fingerprint line, which a promotion records
// (Misc/quakevr/pose_defaults.py --check-golden; posecheck, 2026-12-02: a table rewrite must never move a value in
// effect unseen). Skipped without Python.
int checkPoseGolden(const Ctx& ctx, const Args& args, Out& out)
{
    (void)args;
    return runPython(ctx, "Misc/quakevr/pose_defaults.py", Args{"--check-golden"}, out);
}

// game_unity: the game unity groups at the build's default size (QVR_GAME_UNITY=8) average 4 files or more
// (Misc/quakevr/game_unity.py --check; unityfix: a name every file defines had left 701 groups of one file each, which
// only showed as a slow build). Skipped without Python.
int checkGameUnity(const Ctx& ctx, const Args& args, Out& out)
{
    (void)args;
    return runPython(ctx, "Misc/quakevr/game_unity.py", Args{"--check"}, out);
}

// game_names: the game functions the engine looks up by name, in quotes or built with va(), have their row in
// game_table.cpp (Misc/quakevr/game_names.py: a function only such a lookup names looks unused). Skipped without Python.
int checkGameNames(const Ctx& ctx, const Args& args, Out& out)
{
    return runPython(ctx, "Misc/quakevr/game_names.py", args, out);
}

// engine_unity: the engine's unity groups (CMake's UNITY_BUILD, QVR_UNITY) at the default size (QVR_UNITY_BATCH=8)
// average 2.5 files or more (Misc/quakevr/engine_unity.py --check; unityall: a file-local name or using-directive
// many files share can cut every group, which only shows as a slow build). Skipped without Python.
int checkEngineUnity(const Ctx& ctx, const Args& args, Out& out)
{
    (void)args;
    return runPython(ctx, "Misc/quakevr/engine_unity.py", Args{"--check"}, out);
}

// cvar_areas: Quake/vr/cvars/vr_cvars_<area>.hpp (the cvars by area, includes-8) are what
// Misc/quakevr/includes/gen_cvar_areas.py writes from vr_cvars.inc now (a cvar added without rerunning it). Skipped
// without Python.
int checkCvarAreas(const Ctx& ctx, const Args& args, Out& out)
{
    (void)args;
    return runPython(ctx, "Misc/quakevr/includes/gen_cvar_areas.py", Args{"--check"}, out);
}

// tunable_areas: Quake/vr/tunables/vr_tunables_<area>.hpp (the tuning constants by area, includes-9) are what
// Misc/quakevr/includes/gen_tunable_areas.py writes from vr_tunables.inc now (a constant added or a default promoted
// without rerunning it; vr_tunables.cpp's static_asserts catch the same at compile time). Skipped without Python.
int checkTunableAreas(const Ctx& ctx, const Args& args, Out& out)
{
    (void)args;
    return runPython(ctx, "Misc/quakevr/includes/gen_tunable_areas.py", Args{"--check"}, out);
}

// tune_set: no cvar_set / Cvar_Set* of a tuning constant (it silently never applied: test 237, ragfire4); the game code
// uses bi::tune_set (Misc/quakevr/tune_set_check.py). Skipped without Python.
int checkTuneSet(const Ctx& ctx, const Args& args, Out& out)
{
    (void)args;
    return runPython(ctx, "Misc/quakevr/tune_set_check.py", Args{}, out);
}

// gl_api: Quake/q_glapi.h (the GL enums, types and functions the engine names, out of SDL_opengl.h: includes13) is
// what Misc/quakevr/includes/gen_q_glapi.py writes now (a GL name used without rerunning it, or one no longer
// used). Skipped without Python.
int checkGlApi(const Ctx& ctx, const Args& args, Out& out)
{
    (void)args;
    return runPython(ctx, "Misc/quakevr/includes/gen_q_glapi.py", Args{"--check"}, out);
}

// vk_ported: a file of Quake/ported.txt (the Vulkan port is done with it) that names a gl* function, a GL_* constant or
// type, or a wrapper of the engine's that is GL under another name: such a call ends in gl_null.c and draws nothing,
// silently (Misc/quakevr/vulkan/ledger.py --check has the names). Skipped without Python.
int checkVkPorted(const Ctx& ctx, const Args& args, Out& out)
{
    (void)args;
    return runPython(ctx, "Misc/quakevr/vulkan/ledger.py", Args{"--check"}, out);
}

// iw_markers: every hunk of our changes to the original Ironwail files carries a QVR marker (IRONWAIL_ISOLATION.md;
// B1-B9 are 100% marked). Misc/quakevr/iw_diff.py --check --strict lists the unmarked ones. Skipped without Python.
int checkIwMarkers(const Ctx& ctx, const Args& args, Out& out)
{
    (void)args;
    return runPython(ctx, "Misc/quakevr/iw_diff.py", Args{"--check", "--strict"}, out);
}

// format: the first-party files in scope (Misc/quakevr/clang_scope.txt) are clang-formatted (.clang-format; clang-format
// --dry-run --Werror through Misc/quakevr/clang_checks.py format: the changed files by default, --all, --fix, or the
// files given; CODE_STYLE.md "Formatting and clang-tidy"). Skipped without Python.
int checkFormat(const Ctx& ctx, const Args& args, Out& out)
{
    Args a{"format"};
    for (const auto& x : args)
    {
        a.pushBack(x);
    }
    return runPython(ctx, "Misc/quakevr/clang_checks.py", a, out);
}

// tidy: clang-tidy (.clang-tidy, compile_commands.json) over the changed first-party files in scope, no finding past
// Misc/quakevr/clang_tidy_baseline.txt (Misc/quakevr/clang_checks.py tidy; --all for every file). Not in `all`: a
// minute or more for a few files. Skipped without Python.
int checkTidy(const Ctx& ctx, const Args& args, Out& out)
{
    Args a{"tidy"};
    for (const auto& x : args)
    {
        a.pushBack(x);
    }
    return runPython(ctx, "Misc/quakevr/clang_checks.py", a, out);
}

namespace
{

// re.sub(r"/\*.*?\*/", " ", s, flags=re.S) then re.sub(r"//[^\n]*", "", s)
za::String stripCommentsLoose(za::StringView s)
{
    za::String a;
    a.reserve(s.size());
    za::SizeT i = 0;
    while (i < s.size())
    {
        if (s[i] == '/' && i + 1 < s.size() && s[i + 1] == '*')
        {
            const za::SizeT e = s.find("*/", i + 2);
            if (e != npos)
            {
                a += ' ';
                i = e + 2;
                continue;
            }
        }
        a += s[i++];
    }
    za::String b;
    b.reserve(a.size());
    i = 0;
    while (i < a.size())
    {
        if (a[i] == '/' && i + 1 < a.size() && a[i + 1] == '/')
        {
            while (i < a.size() && a[i] != '\n')
            {
                ++i;
            }
            continue;
        }
        b += a[i++];
    }
    return b;
}

// A regex match's group as text.
za::StringView group(const std::cmatch& m, int g)
{
    return za::StringView(m[g].first, static_cast<za::SizeT>(m[g].length()));
}

} // namespace

// toolgun_weapons: every weapon id (Quake/vr/vr_weapon_ids.h) has a row in the toolgun's Weapons section.
//
// The spawn lists are hand-kept (vr_toolgun.cpp, vr_toolgun_packs.inc, vr_ad_spawnguns.inc); a new weapon id (WID_*)
// with no row is a weapon the toolgun cannot spawn (the grappling gun was). A row spells its id as `"weapon", <n>.f`
// or as QVR_AD_GUN's third argument. WID_FIST (0) is the empty hand, WID_ADELIMINATOR (24) is gone.
int checkToolgunWeapons(const Ctx& ctx, const Args&, Out& out)
{
    const Set<long long> exempt = {0, 24};
    Set<long long>       rows;
    const std::regex     plainRe(R"re("weapon"\s*,\s*(\d+)\.f)re");
    const std::regex     adRe(R"re(QVR_AD_GUN\([^,]*,[^,]*,\s*(\d+)\s*,)re");
    for (const char* f : {"Quake/vr/vr_toolgun.cpp", "Quake/vr/vr_toolgun_packs.inc", "Quake/vr/vr_ad_spawnguns.inc"})
    {
        const za::String text = readText(ctx.tree / f);
        for (const std::regex* re : {&plainRe, &adRe})
        {
            for (std::cregex_iterator it(text.begin(), text.end(), *re), end; it != end; ++it)
            {
                rows.insert(toInt(group(*it, 1)));
            }
        }
    }
    const za::String ids = readText(ctx.tree / "Quake/vr/vr_weapon_ids.h");
    const std::regex idRe(R"re(#define\s+(WID_\w+)\s+(\d+))re");
    int              checked = 0, missing = 0;
    for (std::cregex_iterator it(ids.begin(), ids.end(), idRe), end; it != end; ++it)
    {
        const long long n = toInt(group(*it, 2));
        if (exempt.contains(n))
        {
            continue;
        }
        ++checked;
        if (!rows.contains(n))
        {
            out.line("check_toolgun_weapons: {} ({}) has no row in the toolgun's Weapons section", group(*it, 1), n);
            ++missing;
        }
    }
    if (missing)
    {
        return 1;
    }
    out.line("check_toolgun_weapons: {} weapon ids, all in the toolgun", checked);
    return 0;
}

// client_prefs: the per-player preferences sent to the server (Quake/vr/vr_prefs_wire.hpp's prefNames) against the
// settings that say QVR_PREF in Quake/vr/vr_cvars.inc: each QVR_PREF setting is in the list, and each setting of the
// list with a vr_cvars.inc row says QVR_PREF (a tuning constant in the list has no row). The engine warns about the
// same at start-up (vr_clientprefs_server.cpp resolve); this makes it a build failure instead of a console line nobody reads.
int checkClientPrefs(const Ctx& ctx, const Args&, Out& out)
{
    const za::String     prefsText = readText(ctx.tree / "Quake/vr/vr_prefs_wire.hpp");
    const za::StringView prefs(prefsText);
    const za::SizeT      at    = prefs.find("prefNames[] = {");
    const za::SizeT      close = at == npos ? npos : prefs.find('}', at);
    if (close == npos)
    {
        out.line("check_client_prefs: no prefNames list in Quake/vr/vr_prefs_wire.hpp");
        return 1;
    }
    Set<za::String>      sent;
    const za::String     body = stripCommentsLoose(prefs.substrByPosLen(at, close - at));
    const za::StringView bodyView(body);
    for (za::SizeT q = bodyView.find('"'); q != npos; q = bodyView.find('"', q))
    {
        const za::SizeT e = bodyView.find('"', q + 1);
        if (e == npos)
        {
            break;
        }
        sent.insert(za::String{bodyView.substrByPosLen(q + 1, e - q - 1)});
        q = e + 1;
    }
    const za::String cvars = readText(ctx.tree / "Quake/vr/vr_cvars.inc");
    int              rows = 0, bad = 0;
    for (const za::StringView line : splitLines(cvars))
    {
        // QVR_CVAR(name, "default", flags) // comment
        if (!startsWith(line, "QVR_CVAR("))
        {
            continue;
        }
        const za::SizeT comma = line.find(',');
        const za::SizeT q1    = line.find('"');
        const za::SizeT q2    = q1 == npos ? npos : line.find('"', q1 + 1);
        const za::SizeT end   = q2 == npos ? npos : line.find(')', q2);
        if (comma == npos || end == npos)
        {
            continue;
        }
        const za::String name{trim(line.substrByPosLen(9, comma - 9))};
        const bool       pref = line.substrByPosLen(q2, end - q2).find("QVR_PREF") != npos;
        rows += pref ? 1 : 0;
        if (pref && !sent.contains(name))
        {
            out.line(
                "check_client_prefs: {} says QVR_PREF in vr_cvars.inc but is not in vr_prefs_wire.hpp's prefNames "
                "(add it there if the server reads it; else it is QVR_OWN)",
                name);
            ++bad;
        }
        else if (!pref && sent.contains(name))
        {
            out.line(
                "check_client_prefs: {} is in vr_prefs_wire.hpp's prefNames but its vr_cvars.inc row does not say "
                "QVR_PREF",
                name);
            ++bad;
        }
    }
    if (bad)
    {
        return 1;
    }
    out.line("check_client_prefs: {} QVR_PREF settings, all sent ({} names in prefNames)", rows, sent.size());
    return 0;
}

// setpos_walk: no test walks in noclip by accident. Quake's setpos turns noclip on ("noclip ON", host_cmd.c), so a test that
// puts the player somewhere with setpos and then walks (+forward, +back, +moveleft, +moveright) flies along the view: with
// the view pitched down, through the floor (flatsink, ROUND26: z 25 -> -24 over 28 frames at pitch 40), level, through
// walls and over drops. A `noclip 0` after the setpos turns it off (or the toggle, a bare `noclip`). Each line of the
// test scripts (Misc/quakevr/*.sh and *.py, backslash-continued lines joined) is read as its `;`-separated commands. A line
// that means to walk in noclip says `setpos-noclip-walk` (in a comment on its first line).
namespace
{

bool wordChar(char c)
{
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '_';
}

// `word` in `cmd` as a whole word (not inside vr_setpos or +forwardx); `at` set past it.
bool hasWord(za::StringView cmd, za::StringView word, za::SizeT& at)
{
    for (za::SizeT f = cmd.find(word); f != npos; f = cmd.find(word, f + 1))
    {
        const za::SizeT e = f + word.size();
        if ((f == 0 || !wordChar(cmd[f - 1])) && (e == cmd.size() || !wordChar(cmd[e])))
        {
            at = e;
            return true;
        }
    }
    return false;
}

// A setpos with its coordinates (not a bare "setpos", which only prints them).
bool isSetpos(za::StringView cmd)
{
    za::SizeT at = 0;
    if (!hasWord(cmd, "setpos", at) || at >= cmd.size() || (cmd[at] != ' ' && cmd[at] != '\t'))
    {
        return false;
    }
    const za::StringView rest = trim(cmd.substrByPosLen(at, cmd.size() - at));
    return !rest.empty() && rest[0] != '"' && rest[0] != '\'';
}

// The command turns noclip off after a setpos: `noclip 0` (or the toggle, a bare `noclip`; quotes, brackets and spaces
// round it allowed).
bool isNoclip(za::StringView cmd)
{
    const za::StringView edge = " \t\"'$(){}";
    za::SizeT            b = 0, e = cmd.size();
    while (b < e && edge.find(cmd[b]) != npos)
    {
        ++b;
    }
    while (e > b && edge.find(cmd[e - 1]) != npos)
    {
        --e;
    }
    const za::StringView c = cmd.substrByPosLen(b, e - b);
    return c == "noclip" || c == "noclip 0";
}

bool isWalk(za::StringView cmd)
{
    za::SizeT at = 0;
    for (const za::StringView k :
         {za::StringView{"+forward"}, za::StringView{"+back"}, za::StringView{"+moveleft"}, za::StringView{"+moveright"}})
    {
        if (hasWord(cmd, k, at))
        {
            return true;
        }
    }
    return false;
}

} // namespace

int checkSetposWalk(const Ctx& ctx, const Args&, Out& out)
{
    int files = 0, bad = 0;
    for (const fs::path& p : listFiles(ctx.tree / "Misc/quakevr", {".sh", ".py"}, false))
    {
        ++files;
        const za::String                 text  = readText(p);
        const za::Vector<za::StringView> lines = splitLines(text);
        for (za::SizeT i = 0; i < lines.size(); ++i)
        {
            const za::SizeT first = i;
            za::String      joined{lines[i]};
            while (i + 1 < lines.size() && endsWith(trim(lines[i]), "\\"))
            {
                joined += ' ';
                joined += lines[++i];
            }
            const za::StringView line(joined);
            if (line.find("setpos") == npos || line.find("setpos-noclip-walk") != npos)
            {
                continue;
            }
            bool inNoclip = false;
            for (za::SizeT at = 0; at <= line.size();)
            {
                const za::SizeT      semi = line.find(';', at);
                const za::SizeT      end  = semi == npos ? line.size() : semi;
                const za::StringView cmd  = line.substrByPosLen(at, end - at);
                at                        = end + 1;
                if (isSetpos(cmd))
                {
                    inNoclip = true;
                }
                else if (isNoclip(cmd))
                {
                    inNoclip = false;
                }
                else if (inNoclip && isWalk(cmd))
                {
                    out.line(
                        "check_setpos_walk: {}:{}: walks after a setpos with noclip still on (setpos turns noclip on: "
                        "add `noclip 0` after it, or say setpos-noclip-walk on the line)",
                        relPosix(p, ctx.tree),
                        first + 1);
                    ++bad;
                    break;
                }
            }
        }
    }
    if (bad)
    {
        return 1;
    }
    out.line("check_setpos_walk: {} test scripts, none walks in setpos's noclip", files);
    return 0;
}

// game_fnum: a rewritten game file's function numbers (its `namespace fnum` constants: FnFrame's frames, think
// references; docs/vr-port/GAME_CPP_IDIOMS.md) are its functions' game_table.cpp lines, by name and index. The table is
// append-only, but a constant typed or copied wrong would give a function another's VM frame (PR_RunError's trace, the
// profiler's credit) or set another think.
int checkGameFnum(const Ctx& ctx, const Args&, Out& out)
{
    const za::String table = readText(ctx.tree / "Quake/game/game_table.cpp");
    const za::SizeT  start = table.find("qcpp_functions[");
    if (start == npos)
    {
        out.line("check_game_fnum: Quake/game/game_table.cpp has no qcpp_functions table");
        return 1;
    }
    za::Vector<za::StringView> names;
    {
        const za::Vector<za::StringView> lines = splitLines(
            za::StringView(table).substrByPosLen(start, table.size() - start));
        for (za::SizeT i = 1; i < lines.size() && lines[i] != "};"; ++i)
        {
            const za::StringView l = lines[i];
            const za::SizeT      q = l.find('"');
            const za::SizeT      e = q == npos ? npos : l.find('"', q + 1);
            names.pushBack(e == npos ? za::StringView() : l.substrByPosLen(q + 1, e - q - 1));
        }
    }
    // (any spacing: the game files are clang-formatted, a block of constants aligned at its `=`; clang-format keeps the
    // `namespace fnum` / `{` lines and writes the `} // namespace fnum` comment itself)
    const std::regex constRe(R"re(constexpr\s+int\s+(\w+)\s*=\s*(\d+)\s*;)re");
    int              files = 0, constants = 0, bad = 0;
    for (const fs::path& p : listFiles(ctx.tree / "Quake/game", {".cpp"}, true))
    {
        const za::String text = readText(p);
        const za::SizeT  k    = text.find("namespace fnum\n{");
        if (k == npos)
        {
            continue;
        }
        const za::SizeT end = text.find("} // namespace fnum", k);
        if (end == npos)
        {
            out.line("check_game_fnum: {}: namespace fnum without its `}} // namespace fnum` line", relPosix(p, ctx.tree));
            ++bad;
            continue;
        }
        ++files;
        const char* const b = text.data() + k;
        const char* const e = text.data() + end;
        for (std::cregex_iterator it(b, e, constRe), last; it != last; ++it)
        {
            ++constants;
            const long long      n    = toInt(group(*it, 2));
            const za::StringView name = group(*it, 1);
            if (n <= 0 || n >= (long long)names.size() || names[(za::SizeT)n] != name)
            {
                out.line("check_game_fnum: {}: fnum::{} = {} but game_table.cpp's line {} is \"{}\"",
                         relPosix(p, ctx.tree),
                         name,
                         n,
                         n,
                         n > 0 && n < (long long)names.size() ? names[(za::SizeT)n] : za::StringView("(none)"));
                ++bad;
            }
        }
    }
    if (bad)
    {
        return 1;
    }
    out.line("check_game_fnum: {} rewritten game files, {} function numbers, all their game_table.cpp lines", files, constants);
    return 0;
}

// --- glsl_main: every GLSL shader stage defines `void main(`.
//
// A mechanical rename once turned `main` into `<file>Main` inside 30 raw-string shaders (17 files): each program failed
// to link at runtime and its effect (shadows, envmap, decals, tonemap, upscale, visor, water...) silently fell back.
// The sources checked: the raw strings R"delim(...)delim" of the C/C++ files under Quake/ (not external/) that contain
// `#version`, and every .glsl/.vert/.frag/.comp file. A stage must contain `void main(`; and no such string may
// declare `void <name>Main(` (the rename's shape).
namespace
{

bool wordAt(za::StringView s, za::SizeT i)
{
    return i < s.size() && isWord(s[i]);
}

// `void main(` in `s` (any spacing).
bool definesMain(za::StringView s)
{
    for (za::SizeT at = s.find("main"); at != npos; at = s.find("main", at + 1))
    {
        if (at > 0 && isWord(s[at - 1]))
        {
            continue;
        }
        za::SizeT after = at + 4;
        while (after < s.size() && isSpace(s[after]))
        {
            ++after;
        }
        if (after >= s.size() || s[after] != '(')
        {
            continue;
        }
        za::SizeT before = at;
        while (before > 0 && isSpace(s[before - 1]))
        {
            --before;
        }
        if (before >= 4 && s.substrByPosLen(before - 4, 4) == "void" && (before == 4 || !isWord(s[before - 5])))
        {
            return true;
        }
    }
    return false;
}

// The first `void <word>Main(` (a renamed entry point): its offset in `s`, or npos.
za::SizeT findRenamedMain(za::StringView s)
{
    for (za::SizeT at = s.find("Main"); at != npos; at = s.find("Main", at + 1))
    {
        if (at == 0 || !isWord(s[at - 1]) || wordAt(s, at + 4))
        {
            continue;
        }
        za::SizeT after = at + 4;
        while (after < s.size() && isSpace(s[after]))
        {
            ++after;
        }
        if (after >= s.size() || s[after] != '(')
        {
            continue;
        }
        za::SizeT start = at;
        while (start > 0 && isWord(s[start - 1]))
        {
            --start;
        }
        while (start > 0 && isSpace(s[start - 1]))
        {
            --start;
        }
        if (start >= 4 && s.substrByPosLen(start - 4, 4) == "void")
        {
            return at;
        }
    }
    return npos;
}

int checkGlslText(za::StringView text, bool wholeFile, const za::String& rel, Out& out, int& stages)
{
    int  bad   = 0;
    auto judge = [&](za::StringView body, za::SizeT offset, bool prelude)
    {
        if (body.find("#version") == npos)
        {
            return;
        }
        ++stages;
        const int line = lineAt(text, offset);
        if (findRenamedMain(body) != npos)
        {
            out.line("glsl_main: {}:{}: a shader's entry point is renamed (`<name>Main(`): GLSL needs `void main(`", rel, line);
            ++bad;
        }
        else if (!definesMain(body) && !prelude)
        {
            out.line("glsl_main: {}:{}: a shader stage (#version) with no `void main(`: its program will not link", rel, line);
            ++bad;
        }
    };
    if (wholeFile)
    {
        judge(text, 0, false);
        return bad;
    }
    for (za::SizeT at = text.find("R\""); at != npos; at = text.find("R\"", at + 2))
    {
        if (at > 0 && isWord(text[at - 1]))
        {
            continue;
        }
        const za::SizeT open = text.find('(', at);
        if (open == npos || open - at > 20)
        {
            continue;
        }
        za::String close = ")";
        close += text.substrByPosLen(at + 2, open - at - 2);
        close += '"';
        const za::SizeT end = text.find(za::StringView(close), open);
        if (end == npos)
        {
            continue;
        }
        // (a shader is often R"(...)" MACRO R"(...)": the pieces up to the statement's end are one source)
        za::String body{text.substrByPosLen(open + 1, end - open - 1)};
        za::SizeT  next = end + close.size();
        while (true)
        {
            za::SizeT q = next;
            while (q < text.size() && isSpace(text[q]))
            {
                ++q;
            }
            if (text.substrByPosLen(q, 2) == "R\"")
            {
                const za::SizeT o2 = text.find('(', q);
                if (o2 == npos || o2 - q > 20)
                {
                    break;
                }
                za::String c2 = ")";
                c2 += text.substrByPosLen(q + 2, o2 - q - 2);
                c2 += '"';
                const za::SizeT e2 = text.find(za::StringView(c2), o2);
                if (e2 == npos)
                {
                    break;
                }
                body += '\n';
                body += text.substrByPosLen(o2 + 1, e2 - o2 - 1);
                next = e2 + c2.size();
            }
            else if (q < text.size() && isWord(text[q]))
            {
                while (q < text.size() && isWord(text[q]))
                {
                    ++q;
                }
                next = q;
            }
            else
            {
                break;
            }
        }
        // (a string named ...Prelude is a shared head, a runtime-joined stage's main comes from elsewhere)
        const za::SizeT lineStart = text.rfind('\n', at) == npos ? 0 : text.rfind('\n', at);
        judge(body, open, text.substrByPosLen(lineStart, at - lineStart).find("Prelude") != npos);
        at = next - 1;
    }
    return bad;
}

} // namespace

int checkGlslMain(const Ctx& ctx, const Args&, Out& out)
{
    int stages = 0, bad = 0, files = 0;
    for (const fs::path& p :
         listFiles(ctx.tree / "Quake", {".c", ".cpp", ".h", ".hpp", ".inc", ".glsl", ".vert", ".frag", ".comp"}, true))
    {
        const za::String rel = relPosix(p, ctx.tree);
        if (rel.find("/external/") != npos ||
            rel.find("Quake/shaders/") != npos) // (Vulkan's own texts: vulkan/pack.py's checks)
        {
            continue;
        }
        const bool       code = endsWith(rel, ".c") || endsWith(rel, ".cpp") || endsWith(rel, ".h") ||
                                endsWith(rel, ".hpp") || endsWith(rel, ".inc");
        const za::String text = readText(p);
        if (code && text.find("#version") == npos)
        {
            continue;
        }
        ++files;
        bad += checkGlslText(text, !code, rel, out, stages);
    }
    if (bad)
    {
        return 1;
    }
    out.line("glsl_main: {} shader stages in {} files, each defines void main(", stages, files);
    return 0;
}

namespace
{

// glsl_bindings (ssbo16): the smallest limits we run on (Quake/vr/vr_gllimits.cpp: Intel's 16 storage bindings; ES
// 3.1's 24 uniform buffer bindings and 8 image units).
constexpr int glslStorageBindings = 16, glslUniformBindings = 24, glslImageUnits = 8;

// The words after a layout(...) up to its declaration's '{' or ';' (C string literals' quotes, escapes and line
// continuations skipped), and that end character (0: none within reach).
char layoutWords(za::StringView text, za::SizeT at, za::Vector<za::String>& words)
{
    za::String      word;
    const za::SizeT end = text.size() < at + 400 ? text.size() : at + 400;
    for (za::SizeT i = at; i < end; i++)
    {
        const char c = text[i];
        if (c == '\\' && i + 1 < end)
        {
            ++i; // (\n, \t, a line continuation)
        }
        else if (isWord(c))
        {
            word += c;
            continue;
        }
        if (!word.empty())
        {
            words.pushBack(word);
            word = za::String();
        }
        if (c == '{' || c == ';' || c == '(' || c == ')' || c == '=')
        {
            return c;
        }
    }
    return 0;
}

// A number at text[d] (after spaces, '=' and line ends); -1: none (a macro's, a name).
int bindingNumber(za::StringView text, za::SizeT d)
{
    while (d < text.size() && (text[d] == ' ' || text[d] == '=' || text[d] == '\n' || text[d] == '\r'))
    {
        ++d;
    }
    if (d >= text.size() || text[d] < '0' || text[d] > '9')
    {
        return -1;
    }
    int binding = 0;
    for (; d < text.size() && text[d] >= '0' && text[d] <= '9'; d++)
    {
        binding = binding * 10 + (text[d] - '0');
    }
    return d < text.size() && isWord(text[d]) ? -1 : binding;
}

int checkBindingsText(za::StringView text, const za::String& rel, Out& out, int& found)
{
    int bad = 0;
    for (za::SizeT at = text.find("layout"); at != npos; at = text.find("layout", at + 6))
    {
        if ((at > 0 && isWord(text[at - 1])) || at + 6 >= text.size() || isWord(text[at + 6]))
        {
            continue;
        }
        za::SizeT open = at + 6;
        while (open < text.size() && (text[open] == ' ' || text[open] == '\t'))
        {
            ++open;
        }
        const za::SizeT close = open < text.size() && text[open] == '(' ? text.find(')', open) : npos;
        if (close == npos || close - open > 200)
        {
            continue;
        }
        const za::StringView quals   = text.substrByPosLen(open, close - open);
        const za::SizeT      b       = quals.find("binding");
        const int            binding = b == npos ? -1 : bindingNumber(quals, b + 7);
        if (binding < 0)
        {
            continue;
        }
        za::Vector<za::String> words;
        const char             ends    = layoutWords(text, close + 1, words);
        bool                   storage = false, uniform = false, image = false, sampler = false;
        for (const za::String& w : words)
        {
            storage = storage || w == "buffer";
            uniform = uniform || w == "uniform";
            image   = image || w.find("image") != npos;
            sampler = sampler || w.find("sampler") != npos;
        }
        const char* kind  = storage                                ? "storage buffer"
                            : image                                ? "image unit"
                            : (uniform && !sampler && ends == '{') ? "uniform block"
                                                                   : nullptr;
        const int   limit = storage ? glslStorageBindings : image ? glslImageUnits : glslUniformBindings;
        if (!kind)
        {
            continue;
        }
        ++found;
        if (binding >= limit)
        {
            out.line("glsl_bindings: {}:{}: {} binding {} (the limit we target: under {}; Quake/vr/vr_gllimits.cpp)",
                     rel,
                     lineAt(text, at),
                     kind,
                     binding,
                     limit);
            ++bad;
        }
    }
    // The engine's own binds: GL_BindBufferRange/Base(GL_SHADER_STORAGE_BUFFER, N, ...) and bindStorage(N, ...).
    const za::StringView calls[] = {"GL_SHADER_STORAGE_BUFFER,", "bindStorage("};
    for (const za::StringView call : calls)
    {
        for (za::SizeT at = text.find(call); at != npos; at = text.find(call, at + call.size()))
        {
            const int binding = bindingNumber(text, at + call.size());
            if (binding < 0)
            {
                continue;
            }
            ++found;
            if (binding >= glslStorageBindings)
            {
                out.line("glsl_bindings: {}:{}: a storage buffer bound at {} (the limit we target: under {}; Quake/vr/vr_gllimits.cpp)",
                         rel,
                         lineAt(text, at),
                         binding,
                         glslStorageBindings);
                ++bad;
            }
        }
    }
    return bad;
}

} // namespace

int checkGlslBindings(const Ctx& ctx, const Args& args, Out& out)
{
    int                  bad = 0, found = 0, files = 0;
    za::Vector<fs::path> all;
    for (const za::String& a : args)
    {
        all.pushBack(fs::absolute(toPath(a)));
    }
    if (all.empty())
    {
        all = listFiles(ctx.tree / "Quake", {".c", ".cpp", ".h", ".hpp", ".inc", ".glsl", ".vert", ".frag", ".comp"}, true);
    }
    for (const fs::path& p : all)
    {
        const za::String rel = relPosix(p, ctx.tree);
        if (rel.find("/external/") != npos || rel.find("/thirdparty/") != npos || rel.find("Quake/shaders/") != npos) // (as above)
        {
            continue;
        }
        ++files;
        bad += checkBindingsText(readText(p), rel, out, found);
    }
    if (bad)
    {
        return 1;
    }
    out.line("glsl_bindings: {} bindings in {} files, each under the limits we target (storage {}, uniform blocks {}, images {})",
             found,
             files,
             glslStorageBindings,
             glslUniformBindings,
             glslImageUnits);
    return 0;
}

} // namespace qvrc
