// pose_parity (posepar, 2026-12-03; docs/vr-port/POSE_PARITY.md): the VR Pose Studio keeps up with the flat Rig Studio.
// Every ImGui widget of the flat Rig Studio (Quake/vr/vr_rigstudio*.cpp: a call ImGui::<widget>( whose first argument
// holds a string literal: its label, up to "##") has a row in docs/vr-port/POSE_PARITY.md's table:
//   | <label> | <where> | VR / n/a / gap | <the VR counterpart, or why not> |
// It fails on a label with no row (a new flat feature), a row naming no flat widget, a VR row whose first `code` token
// is not in the VR studio's sources (Quake/vr/vr_pose*.cpp), an n/a row without a reason, or more gap rows than the
// doc's "Gap ceiling: N" (a note, not a failure, when there are fewer: lower it).

#include "common.hpp"

#include "Zancle/Container/Array.hpp"

namespace qvrc
{
namespace
{

constexpr za::Array<za::StringView, 25> widgets =
    {"Begin",         "BeginMenu",    "MenuItem",     "BeginTabItem", "CollapsingHeader",
     "SeparatorText", "Button",       "SmallButton",  "Checkbox",     "RadioButton",
     "SliderFloat",   "SliderFloat2", "SliderFloat3", "SliderInt",    "DragFloat",
     "DragFloat2",    "DragFloat3",   "DragInt",      "Combo",        "BeginCombo",
     "InputText",     "InputFloat",   "InputInt",     "ColorEdit3",   "ColorEdit4"};

[[nodiscard]] za::StringView trimmed(za::StringView s)
{
    za::SizeT a = 0, b = s.size();
    while (a < b && (s[a] == ' ' || s[a] == '\t' || s[a] == '\r'))
    {
        ++a;
    }
    while (b > a && (s[b - 1] == ' ' || s[b - 1] == '\t' || s[b - 1] == '\r'))
    {
        --b;
    }
    return s.substrByPosLen(a, b - a);
}

// The label of the call whose '(' is at `open` in `text`: the first string literal of its first argument, up to "##".
[[nodiscard]] za::String labelAt(za::StringView text, za::SizeT open)
{
    int depth = 1;
    for (za::SizeT i = open + 1; i < text.size() && depth > 0; ++i)
    {
        const char c = text[i];
        if (c == '"')
        {
            za::SizeT j = i + 1;
            while (j < text.size() && text[j] != '"')
            {
                j += text[j] == '\\' ? 2 : 1;
            }
            za::StringView  lit  = text.substrByPosLen(i + 1, j - i - 1);
            const za::SizeT hash = lit.find("##");
            return za::String{hash == npos ? lit : lit.substrByPosLen(0, hash)};
        }
        depth += (c == '(' || c == '[' || c == '{') ? 1 : (c == ')' || c == ']' || c == '}') ? -1 : 0;
        if (c == ',' && depth == 1)
        {
            break;
        }
    }
    return za::String{};
}

struct Row
{
    za::String label, status, text;
    int        line{0};
};

// The table's cells (a "\|" inside one is a "|").
[[nodiscard]] za::Vector<za::String> cells(za::StringView line)
{
    za::Vector<za::String> out;
    za::String             cur;
    for (za::SizeT i = 1; i < line.size(); ++i)
    {
        if (line[i] == '\\' && i + 1 < line.size() && line[i + 1] == '|')
        {
            cur += '|';
            ++i;
        }
        else if (line[i] == '|')
        {
            out.pushBack(za::String{trimmed(cur.toStringView())});
            cur.clear();
        }
        else
        {
            cur += line[i];
        }
    }
    return out;
}

} // namespace

int checkPoseParity(const Ctx& ctx, const Args&, Out& out)
{
    const fs::path vr = ctx.tree / "Quake" / "vr";
    // The flat widgets' labels
    za::Vector<za::String> labels;
    za::String             vrSource;
    for (const fs::path& p : listFiles(vr, {".cpp"}, false))
    {
        const za::String name = relPosix(p, vr);
        if (startsWith(name, "vr_pose"))
        {
            vrSource += readText(p);
        }
        if (!startsWith(name, "vr_rigstudio"))
        {
            continue;
        }
        const za::String     text     = readText(p);
        const za::String     stripped = stripCode(text.toStringView()); // (calls in comments not counted; same places)
        const za::StringView s{stripped.toStringView()};
        for (za::SizeT at = s.find("ImGui::"); at != npos; at = s.find("ImGui::", at + 7))
        {
            const za::SizeT id  = at + 7;
            const za::SizeT end = id + identAt(s, id);
            if (end >= s.size() || s[end] != '(' || !has(widgets, s.substrByPosLen(id, end - id)))
            {
                continue;
            }
            za::String label = labelAt(text.toStringView(), end);
            if (!label.empty() && !has(labels, label))
            {
                labels.pushBack(ZA_MOVE(label));
            }
        }
    }
    // The table
    bool             ok      = false;
    const fs::path   docPath = ctx.tree / "docs" / "vr-port" / "POSE_PARITY.md";
    const za::String doc     = readText(docPath, &ok);
    if (!ok)
    {
        out.line("pose_parity: {} missing", "docs/vr-port/POSE_PARITY.md");
        return 1;
    }
    za::Vector<Row> rows;
    int             ceiling = -1;
    int             lineNo  = 0;
    for (const za::StringView line : splitLines(doc.toStringView()))
    {
        ++lineNo;
        if (startsWith(line, "Gap ceiling:"))
        {
            ceiling = 0;
            for (const char ch : trimmed(line.substrByPosLen(12, line.size() - 12)))
            {
                ceiling = ch >= '0' && ch <= '9' ? ceiling * 10 + (ch - '0') : ceiling;
            }
            continue;
        }
        if (!startsWith(line, "| ") || startsWith(line, "| Flat feature"))
        {
            continue;
        }
        za::Vector<za::String> c = cells(line);
        if (c.size() < 4)
        {
            continue;
        }
        rows.pushBack(Row{c[0], c[2], c[3], lineNo});
    }
    int bad = 0, gaps = 0, vrRows = 0;
    for (const za::String& l : labels)
    {
        bool found = false;
        for (const Row& r : rows)
        {
            found = found || r.label == l;
        }
        if (!found)
        {
            out.line(
                "pose_parity: the flat Rig Studio's \"{}\" has no row in docs/vr-port/POSE_PARITY.md: give it a VR "
                "counterpart (or a row saying why not)",
                l);
            ++bad;
        }
    }
    for (const Row& r : rows)
    {
        if (!has(labels, r.label))
        {
            out.line("POSE_PARITY.md:{}: \"{}\" names no flat Rig Studio widget now: remove the row", r.line, r.label);
            ++bad;
        }
        if (r.status == "VR")
        {
            ++vrRows;
            const za::StringView t{r.text.toStringView()};
            const za::SizeT      a = t.find('`');
            const za::SizeT      b = a == npos ? npos : t.find('`', a + 1);
            if (b == npos || vrSource.toStringView().find(t.substrByPosLen(a + 1, b - a - 1)) == npos)
            {
                out.line("POSE_PARITY.md:{}: \"{}\": its VR counterpart's `token` is not in Quake/vr/vr_pose*.cpp",
                         r.line,
                         r.label);
                ++bad;
            }
        }
        else if (r.status == "n/a")
        {
            if (r.text.empty())
            {
                out.line("POSE_PARITY.md:{}: \"{}\" is n/a without a reason", r.line, r.label);
                ++bad;
            }
        }
        else if (r.status == "gap")
        {
            ++gaps;
        }
        else
        {
            out.line("POSE_PARITY.md:{}: \"{}\": status \"{}\" (VR, n/a or gap)", r.line, r.label, r.status);
            ++bad;
        }
    }
    if (ceiling < 0)
    {
        out.line("pose_parity: POSE_PARITY.md has no \"Gap ceiling: N\" line");
        ++bad;
    }
    else if (gaps > ceiling)
    {
        out.line("pose_parity: {} gap rows, over the ceiling of {}: a flat Rig Studio feature without a VR counterpart",
                 gaps,
                 ceiling);
        ++bad;
    }
    else if (gaps < ceiling)
    {
        out.line("pose_parity: {} gap rows, under the ceiling of {}: lower it (docs/vr-port/POSE_PARITY.md)", gaps, ceiling);
    }
    out.line("pose_parity: {} flat widgets' labels, {} in VR, {} gaps, {} problems", labels.size(), vrRows, gaps, bad);
    return bad ? 1 : 0;
}

} // namespace qvrc
