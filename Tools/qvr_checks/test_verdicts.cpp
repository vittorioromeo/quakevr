// qvr_checks test_verdicts (testspeed2): every *_test / *_selftest console command ends on a verdict line,
// "<name>: N passed, M failed" (testkit::verdict or Tally::verdict; Quake/vr/vr_testverdict.cpp prints it under the
// command's own name too), so a run can always wait for "<command>: \d+ passed, \d+ failed". A command that only shows
// or places something, with nothing to pass, has a line in Misc/quakevr/test_verdicts_allowlist.txt, with why.
//
// A command passes when a file that defines its handler holds a verdict, or a file beside it of the same module does
// (vr_walljump_view.cpp's command, vr_walljump.cpp's verdict). It finds a command with no verdict at all, not one that
// misses it on some path.
#include "common.hpp"

#include "Zancle/Math/MinMax.hpp"

namespace qvrc
{
namespace
{

struct Source
{
    za::String rel;
    za::String text;
    bool       verdict = false;
};

struct Command
{
    za::String name;
    za::String handler; // its last name ("" for a lambda)
    za::SizeT  file;
    int        line;
};

// "passed, %d failed", or a call of something named ...verdict.
bool holdsVerdict(za::StringView t)
{
    for (za::SizeT i = 0; (i = t.find(" passed, ", i)) != npos; ++i)
    {
        const za::StringView rest = t.substrByPosLen(i + 9);
        if (rest.startsWith("%d failed") || rest.startsWith("%i failed") || rest.startsWith("%zu failed"))
        {
            return true;
        }
    }
    for (const za::StringView word : {za::StringView("erdict("), za::StringView("erdict (")})
    {
        if (t.find(word) != npos)
        {
            return true;
        }
    }
    return false;
}

// Does `text` define a function `name` (its parameters, then its body)?
bool defines(za::StringView text, za::StringView name)
{
    for (za::SizeT i = 0; (i = text.find(name, i)) != npos; i += name.size())
    {
        if (!wordStart(text, i) || !wordEnd(text, i + name.size()))
        {
            continue;
        }
        const za::SizeT open = skipSpace(text, i + name.size());
        if (open >= text.size() || text[open] != '(')
        {
            continue;
        }
        const za::SizeT close = matchClose(text, open, '(', ')');
        if (close == npos)
        {
            continue;
        }
        za::SizeT after = skipSpace(text, close + 1);
        if (text.substrByPosLen(za::min(after, text.size())).startsWith("noexcept"))
        {
            after = skipSpace(text, after + 8);
        }
        if (after < text.size() && text[after] == '{')
        {
            return true;
        }
    }
    return false;
}

// A file's module: its name to the second '_' ("vr_walljump_view.cpp": "vr_walljump"), its directory with it. The
// physics' many files are a module each to their third ("vr_box3d_diag_perf.cpp": "vr_box3d_diag").
za::StringView moduleOf(za::StringView rel)
{
    const za::SizeT slash = rel.rfind('/');
    const za::SizeT start = slash == npos ? 0 : slash + 1;
    za::SizeT       end   = rel.find('_', start);
    end                   = end == npos ? npos : end + 1;
    const auto toNext     = [&]
    {
        while (end != npos && end < rel.size() && rel[end] != '_' && rel[end] != '.')
        {
            ++end;
        }
    };
    toNext();
    if (rel.substrByPosLen(start).startsWith("vr_box3d_"))
    {
        ++end;
        toNext();
    }
    return end == npos ? rel : rel.substrByPosLen(0, end);
}

} // namespace

int checkTestVerdicts(const Ctx& ctx, const Args& args, Out& out)
{
    za::Vector<Source> files;
    for (const fs::path& p : listFiles(ctx.tree / "Quake", {".c", ".cpp", ".inc"}, true))
    {
        za::String rel = relPosix(p, ctx.tree);
        if (rel.find("/external/") != npos || rel.find("Quake/game/") != npos)
        {
            continue;
        }
        Source s{ZA_MOVE(rel), readText(p)};
        s.verdict = holdsVerdict(s.text);
        files.pushBack(ZA_MOVE(s));
    }

    za::Vector<Command> commands;
    for (za::SizeT f = 0; f < files.size(); ++f)
    {
        const za::StringView text = files[f].text;
        for (za::SizeT i = 0; (i = text.find("Cmd_AddCommand", i)) != npos; ++i)
        {
            const za::SizeT open = text.find('(', i);
            const za::SizeT name = open == npos ? npos : skipSpace(text, open + 1);
            if (name == npos || name >= text.size() || text[name] != '"')
            {
                continue;
            }
            const za::SizeT end = text.find('"', name + 1);
            if (end == npos)
            {
                continue;
            }
            const za::StringView cmd = text.substrByPosLen(name + 1, end - name - 1);
            if (!endsWith(cmd, "_test") && !endsWith(cmd, "_selftest"))
            {
                continue;
            }
            za::SizeT at = skipSpace(text, end + 1);
            at           = at < text.size() && text[at] == ',' ? skipSpace(text, at + 1) : at;
            za::StringView handler;
            for (;;)
            {
                at += at < text.size() && text[at] == '&' ? 1 : 0;
                const za::SizeT n = identAt(text, at);
                handler           = text.substrByPosLen(za::min(at, text.size()), n);
                if (n == 0 || !text.substrByPosLen(at + n).startsWith("::"))
                {
                    break;
                }
                at += n + 2;
            }
            commands.pushBack({za::String{cmd}, za::String{handler}, f, lineAt(text, i)});
        }
    }

    // <command>  # why it has no verdict
    za::Vector<za::String> allowed;
    const za::String       list = readText(ctx.tree / "Misc/quakevr/test_verdicts_allowlist.txt");
    int                    bad  = 0;
    for (const za::StringView raw : splitLines(list))
    {
        const za::StringView row = trim(raw);
        if (row.empty() || row[0] == '#')
        {
            continue;
        }
        const za::SizeT hash = row.find('#');
        const auto      name = trim(row.substrByPosLen(0, hash == npos ? row.size() : hash));
        if (hash == npos || trim(row.substrByPosLen(hash + 1)).empty())
        {
            out.line("test_verdicts: test_verdicts_allowlist.txt: {}: say why it has no verdict (<command>  # why)", name);
            ++bad;
        }
        allowed.emplaceBack(name);
    }

    for (const Command& c : commands)
    {
        bool found = false, known = c.handler.empty();
        for (za::SizeT pass = 0; pass < 2 && !found; ++pass) // (the registering file's own function first)
        {
            if (pass == 1 && known)
            {
                break;
            }
            for (za::SizeT f = 0; f < files.size() && !found; ++f)
            {
                if ((f == c.file) != (pass == 0) || (!c.handler.empty() && !defines(files[f].text, c.handler)))
                {
                    continue;
                }
                known                   = true;
                const za::StringView in = moduleOf(files[f].rel);
                for (const Source& s : files)
                {
                    if (s.verdict && moduleOf(s.rel) == in)
                    {
                        found = true;
                        break;
                    }
                }
            }
        }
        const bool listed = has(allowed, c.name);
        if (has(args, za::String{"--list"}))
        {
            out.line("{} {} {}", found ? "verdict" : listed ? "allowed" : "NONE", c.name, files[c.file].rel);
        }
        if (found || listed)
        {
            continue;
        }
        out.line(
            "test_verdicts: {}:{}: {} ends on no verdict ({}): testkit::Tally / testkit::verdict (vr_testkit.hpp), or a "
            "row in Misc/quakevr/test_verdicts_allowlist.txt with why",
            files[c.file].rel,
            c.line,
            c.name,
            known ? "none in its module" : "its handler was not found");
        ++bad;
    }
    for (const za::String& name : allowed)
    {
        bool is = false;
        for (const Command& c : commands)
        {
            is = is || c.name == name;
        }
        if (!is)
        {
            out.line("test_verdicts: test_verdicts_allowlist.txt: {}: no such command: take the row out", name);
            ++bad;
        }
    }
    if (bad)
    {
        return 1;
    }
    out.line("test_verdicts: {} test commands, {} of them without a verdict by the list", commands.size(), allowed.size());
    return 0;
}

} // namespace qvrc
