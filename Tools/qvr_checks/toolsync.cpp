// toolsync (2026-12-03; Quake/vr/vr_toolact.hpp, docs/vr-port/TOOLGUN.md "Sync: tool actions"): the toolgun changes the
// game through ONE path, the tool actions, served by the server for the player who sent them, so every change reaches
// every seat and every client (splitscreen, the desk seat, remote clients). The bug it guards against: the toolgun's
// frame changed the listen server's entities directly from the client (single player only; a splitscreen seat's or a
// remote client's toolgun could not work, and a new tool's change reached nobody else).
//
// The rule, over the toolgun's files (Quake/vr/vr_toolgun*.cpp, vr_toolgun*.inc, vr_toolact.cpp): a function whose body
// changes the game (spawns, removes, links, writes an entity's fields, pins, joins, makes or changes boxes, writes
// permanent entries) begins with TOOLACT_SERVES() (a serve function: run inside a dispatch) or names why it may not
// (TOOLACT_HOST_ONLY("..."): the host's own console test commands, the ghost's probe). A new tool's change fails until
// it is an action's serve function, or reviewed as the host's own.

#include "common.hpp"

#include "Zancle/Container/Array.hpp"

#include <regex>

namespace qvrc
{
namespace
{

const std::regex change{
    R"(\b(box3d::spawnClass|PR_ExecuteProgram|ED_Free|SV_LinkEdict|permanent::record|permanent::removing|)"
    R"(permanent::moved|ladders::make|box3d::addToolJoint|box3d::removeToolJoints|box3d::setPinned|)"
    R"(box3d::physgunRagdoll(Grab|Move|Release)|brushes::create|brushes::change|brushes::remove|brushes::undo|)"
    R"(climbrope::toolgunPlaced|climbrope::toolgunStrung|setFieldVec|VR_FindRadius_MayMove)\s*\()"
    R"(|->v\.\w+(\[\d\])?\s*=[^=]|VectorCopy\s*\([^,]+,\s*\w+->v\.)"};

// The line without its `//` comment.
[[nodiscard]] za::StringView code(za::StringView line)
{
    const za::SizeT c = line.find("//");
    return c == npos ? line : line.substrByPosLen(0, c);
}

[[nodiscard]] bool toolFile(za::StringView name)
{
    return (startsWith(name, "vr_toolgun") && (endsWith(name, ".cpp") || endsWith(name, ".inc"))) ||
           name == "vr_toolact.cpp";
}

} // namespace

int checkToolSync(const Ctx& ctx, const Args&, Out& out)
{
    const fs::path vr        = ctx.tree / "Quake" / "vr";
    int            bad       = 0;
    int            functions = 0;
    for (const fs::path& p : listFiles(vr, {".cpp", ".inc"}, false))
    {
        const za::String name = relPosix(p, vr);
        if (!toolFile(name))
        {
            continue;
        }
        const za::String                 text  = readText(p);
        const za::Vector<za::StringView> lines = splitLines(text);
        // A function's body: a "{" alone at the line's start after its signature (a line with a ')'), to the next "}".
        for (za::SizeT i = 1; i < lines.size(); ++i)
        {
            if (lines[i] != "{")
            {
                continue;
            }
            za::SizeT sig = i - 1;
            while (sig > 0 && trim(lines[sig]).empty())
            {
                --sig;
            }
            const za::StringView signature = code(lines[sig]);
            if (signature.find(")") == npos || startsWith(trim(signature), "namespace"))
            {
                continue;
            }
            za::SizeT end = i + 1;
            while (end < lines.size() && lines[end] != "}")
            {
                ++end;
            }
            bool      marked = false;
            za::SizeT first  = 0;
            for (za::SizeT k = i + 1; k < end; ++k)
            {
                const za::StringView c = code(lines[k]);
                marked = marked || c.find("TOOLACT_SERVES()") != npos || c.find("TOOLACT_HOST_ONLY(") != npos;
                if (!first && std::regex_search(c.data(), c.data() + c.size(), change))
                {
                    first = k;
                }
            }
            if (first)
            {
                ++functions;
            }
            if (first && !marked)
            {
                out.line(
                    "check_toolsync: {}:{}: `{}` changes the game outside a tool action: make the change an action's "
                    "serve function (TOOLACT_SERVES(), vr_toolact.hpp) and submit the action, or mark the host's own "
                    "code TOOLACT_HOST_ONLY(\"why\")",
                    relPosix(p, ctx.tree),
                    first + 1,
                    trim(signature));
                ++bad;
            }
            i = end;
        }
    }
    // (toolsync3) A client command the server's allow list (sv_user.c, clc_stringcmd) leaves out never runs: the server
    // logs "tried to" (developer only) and drops it -- every remote player's toolgun action did, unseen. Every
    // Cmd_AddCommand_ClientCommand("x") in Quake/vr is on the list ("x " or "x").
    const za::String         svUser = readText(ctx.tree / "Quake" / "sv_user.c");
    constexpr za::StringView adder{"Cmd_AddCommand_ClientCommand(\""};
    int                      commands = 0;
    for (const fs::path& p : listFiles(vr, {".cpp"}, false))
    {
        const za::String     text = readText(p);
        const za::StringView all{text.data(), text.size()};
        for (za::SizeT at = all.find(adder); at != npos; at = all.find(adder, at + 1))
        {
            const za::SizeT from = at + adder.size();
            const za::SizeT to   = all.find("\"", from);
            if (to == npos)
            {
                break;
            }
            const za::StringView name = all.substrByPosLen(from, to - from);
            ++commands;
            za::String spaced{"\""}, whole{"\""};
            spaced += name;
            spaced += ' ';
            whole += name;
            whole += '"';
            if (svUser.find(spaced) == npos && svUser.find(whole) == npos)
            {
                out.line(
                    "check_toolsync: {}: client command `{}` is not on the server's allow list (Quake/sv_user.c, "
                    "clc_stringcmd): a remote client's would be dropped",
                    relPosix(p, ctx.tree),
                    name);
                ++bad;
            }
        }
    }
    if (bad)
    {
        return 1;
    }
    out.line(
        "check_toolsync: {} toolgun functions change the game, each a served action or the host's own; {} client "
        "commands, each on the server's allow list",
        functions,
        commands);
    return 0;
}

} // namespace qvrc
