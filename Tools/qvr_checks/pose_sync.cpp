// pose_sync (flatanimsync, 2026-12-01; docs/vr-port/CODE_STYLE.md, "Body actions are per player"): the body actions
// that move a player's legs and trunk (the kick, the stomp, the leg sweep, the wall kick) are posed for EVERY body from
// that player's own state (Quake/vr/vr_bodyaction.hpp: each seat's own, sent in the move's body pose, passed on in his
// avatar). The bug it guards against: the poser called them as `!posingOther() && flatkick::leg(...)`, so a kick showed
// on your own body only, never on a splitscreen seat's or a remote client's copy of you. Two rules over the poser
// (Quake/vr/vr_avatar*.cpp):
//  1. A statement that calls a body action's posing (`ns::leg(`, `legPosed(`, `footToes(`, `footTurn(`, `footPosed(`,
//     `torso(`, `torsoLean(`) does not test whose body it is (`posingOther()`, `subject`), nor does the `if` round it.
//  2. Every namespace whose posing the poser calls so is a body action (bodyActions below) whose state
//     Quake/vr/vr_bodyaction.cpp's local() takes (`ns::action(`), or a reviewed local-only source (localOnly: why the
//     others' copies cannot have it). A new leg or trunk animation fails until it is one or the other.

#include "common.hpp"

#include "Zancle/Container/Array.hpp"

#include <regex>

namespace qvrc
{
namespace
{

constexpr za::Array<za::StringView, 3> bodyActions = {"flatkick", "flatlegsweep", "walljump"};

struct LocalOnly
{
    za::StringView ns;
    za::StringView why;
};
constexpr za::Array<LocalOnly, 1> localOnly = {{
    {"bodytrack", "the headset's body trackers: another player's copy has none (his legs are his gait's)"},
}};

const std::regex whose{R"((^|[^:\w])(posingOther\s*\(\s*\)|subject\b))"};
const std::regex call{R"(\b([a-z_]+)::(leg|legPosed|footToes|footTurn|footPosed|torso|torsoLean)\s*\()"};

[[nodiscard]] bool listed(za::StringView ns)
{
    for (const auto b : bodyActions)
    {
        if (b == ns)
        {
            return true;
        }
    }
    return false;
}

[[nodiscard]] bool reviewedLocal(za::StringView ns)
{
    for (const auto& l : localOnly)
    {
        if (l.ns == ns)
        {
            return true;
        }
    }
    return false;
}

// The line without its `//` comment.
[[nodiscard]] za::StringView code(za::StringView line)
{
    const za::SizeT c = line.find("//");
    return c == npos ? line : line.substrByPosLen(0, c);
}

// The line tests whose body is posed (avatar's posingOther(), its subject; bodyaction::posingOther is the actions' own).
[[nodiscard]] bool gates(za::StringView line)
{
    const za::StringView c = code(line);
    return std::regex_search(c.data(), c.data() + c.size(), whose);
}

} // namespace

int checkPoseSync(const Ctx& ctx, const Args&, Out& out)
{
    const fs::path   vr     = ctx.tree / "Quake" / "vr";
    const za::String wiring = readText(vr / "vr_bodyaction.cpp");
    int              bad    = 0;
    int              calls  = 0;
    for (const fs::path& p : listFiles(vr, {".cpp"}, false))
    {
        const za::String name = relPosix(p, vr);
        if (!startsWith(name, "vr_avatar"))
        {
            continue;
        }
        const za::String                 text  = readText(p);
        const za::Vector<za::StringView> lines = splitLines(text);
        for (za::SizeT i = 0; i < lines.size(); ++i)
        {
            const za::StringView line = code(lines[i]);
            std::cmatch          m;
            if (!std::regex_search(line.data(), line.data() + line.size(), m, call))
            {
                continue;
            }
            const za::String ns{za::StringView{line.data() + m.position(1), static_cast<za::SizeT>(m.length(1))}};
            if (reviewedLocal(ns))
            {
                continue;
            }
            ++calls;
            za::String wired{ns};
            wired += "::action(";
            if (!listed(ns) || za::StringView{wiring}.find(za::StringView{wired}) == npos)
            {
                out.line(
                    "check_pose_sync: {}:{}: {}:: poses a leg or the trunk but is no body action: put its state in "
                    "vr_bodyaction.cpp's local() (sent with the player's body pose) and list it in "
                    "Tools/qvr_checks/pose_sync.cpp, or review it there as local-only",
                    relPosix(p, ctx.tree),
                    i + 1,
                    ns);
                ++bad;
            }
            // The statement (back to the last `;`, `{` or `}`, at most 6 lines) and the `if` that opens its block.
            bool      gated = false;
            za::SizeT first = i;
            for (za::SizeT k = i; k + 6 > i; --k)
            {
                const za::StringView c = trim(code(lines[k]));
                if (k != i && (endsWith(c, ";") || endsWith(c, "}")))
                {
                    break;
                }
                first = k;
                gated = gated || gates(c);
                if (endsWith(c, "{") || k == 0)
                {
                    break;
                }
            }
            for (za::SizeT k = first; k > 0 && k + 3 > first; --k)
            {
                const za::StringView c = trim(code(lines[k - 1]));
                if (c == "{" || startsWith(c, "if") || startsWith(c, "else"))
                {
                    gated = gated || gates(c);
                    if (startsWith(c, "if") || startsWith(c, "else"))
                    {
                        break;
                    }
                    continue;
                }
                if (!c.empty())
                {
                    break;
                }
            }
            if (gated)
            {
                out.line(
                    "check_pose_sync: {}:{}: {}:: is posed on one body only (it tests posingOther() or subject): body "
                    "actions are posed for every body from the player's own state (bodyaction::posingOther), else no "
                    "other player sees them (flatanimsync)",
                    relPosix(p, ctx.tree),
                    i + 1,
                    ns);
                ++bad;
            }
        }
    }
    if (bad)
    {
        return 1;
    }
    out.line("check_pose_sync: {} body action calls in the poser, each posed for every body", calls);
    return 0;
}

} // namespace qvrc
