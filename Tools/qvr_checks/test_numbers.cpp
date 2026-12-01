// test_numbers: the numbered test dispatchers against their registry (Quake/game/test_numbers.txt).
//
// The numbered test cvars (`vr_agrunt_test N`, `vr_ad_test N`, ...) are dispatched by game functions (Quake/game) as
// chains of `if(t == N)` / `if(t >= A && t <= B)` branches (read from the QuakeC line the C++ keeps above each
// statement, the extent from the C++ block) or `switch (qcpp_case(t))` cases. Parallel workers picking "the next free
// number" have clashed (the second branch on a number is dead code). This check fails when:
//   - two registry lines claim the same number of the same cvar;
//   - two dispatch branches (not nested in one another) take the same number;
//   - a dispatched number is not in the registry, or a registry line is dispatched by nothing;
//   - a Debug menu / scenario command (Quake/vr: `command("...", "... vr_x_test N ...")`) runs a number that is not
//     registered.
// The registry's format is in Quake/game/test_numbers.txt's header. Exit 1 on a problem. `--list` prints each cvar's
// dispatched numbers (for a new registry line).
#include "common.hpp"
#include "maps.hpp"

#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Vocabulary/Optional.hpp"
#include "Zancle/Vocabulary/Pair.hpp"

#include <regex>

namespace qvrc
{
namespace
{

constexpr const char* registryPath = "Quake/game/test_numbers.txt";
constexpr long long   inf          = 1LL << 30;

using Range = za::Pair<long long, long long>;

za::String fmtRange(long long lo, long long hi)
{
    if (hi >= inf)
    {
        return fmt("{}+", lo);
    }
    return lo == hi ? fmt("{}", lo) : fmt("{}-{}", lo, hi);
}

// "48", "20-39", "100+"
za::Optional<Range> parseNumbers(za::StringView spec)
{
    za::SizeT k = 0;
    while (k < spec.size() && isDigit(spec[k]))
    {
        ++k;
    }
    if (k == 0)
    {
        return za::nullOpt;
    }
    const long long lo   = toInt(spec.substrByPosLen(0, k));
    long long       hi   = lo;
    const auto      rest = spec.substrByPosLen(k);
    if (rest == "+")
    {
        hi = inf;
    }
    else if (!rest.empty())
    {
        if (rest[0] != '-' || !allDigits(rest.substrByPosLen(1)))
        {
            return za::nullOpt;
        }
        hi = toInt(rest.substrByPosLen(1));
    }
    if (hi < lo)
    {
        return za::nullOpt;
    }
    return za::Optional<Range>{Range{lo, hi}};
}

struct Dispatcher
{
    za::String          cvar, file, func, var;
    za::Optional<Range> within;
    int                 line;
    bool                loose;
};

struct Entry
{
    long long lo, hi;
    int       line;
    bool      fallthrough;
};

za::String stripComments(za::StringView text)
{
    za::String out;
    out.reserve(text.size());
    za::SizeT i = 0;
    while (i < text.size())
    {
        if (text[i] == '/' && i + 1 < text.size() && text[i + 1] == '/')
        {
            const za::SizeT j = text.find('\n', i);
            i                 = j == npos ? text.size() : j;
        }
        else if (text[i] == '/' && i + 1 < text.size() && text[i + 1] == '*')
        {
            const za::SizeT j = text.find("*/", i + 2);
            const za::SizeT k = j == npos ? text.size() : j + 2;
            out += blankKeepNewlines(text.substrByPosLen(i, k - i));
            i = k;
        }
        else if (text[i] == '"')
        {
            za::SizeT j = i + 1;
            while (j < text.size() && text[j] != '"')
            {
                j += text[j] == '\\' ? 2 : 1;
            }
            out += '"';
            out.append(j - i - 1, ' ');
            out += '"';
            i = j + 1;
        }
        else
        {
            out += text[i++];
        }
    }
    return out;
}

struct Branch
{
    za::Vector<Range> nums;
    za::SizeT         start, end;
    int               lineOffset;
};

za::StringView stripParens(za::StringView s)
{
    s = trim(s);
    while (!s.empty() && (s.front() == '(' || s.front() == ')'))
    {
        s.removePrefix(1);
    }
    while (!s.empty() && (s.back() == '(' || s.back() == ')'))
    {
        s.removeSuffix(1);
    }
    return trim(s);
}

za::Vector<za::StringView> splitOn(za::StringView s, za::StringView sep)
{
    za::Vector<za::StringView> out;
    za::SizeT                  a = 0;
    while (true)
    {
        const za::SizeT e = s.find(sep, a);
        if (e == npos)
        {
            out.pushBack(s.substrByPosLen(a));
            return out;
        }
        out.pushBack(s.substrByPosLen(a, e - a));
        a = e + sep.size();
    }
}

// The numbers a condition takes if it tests only `var` against numbers (an || of ==, >=, <=, ranges); nullOpt if it is
// anything else (another variable in it: a refinement, not a dispatch).
za::Optional<za::Vector<Range>> conditionNumbers(za::StringView cond, za::StringView var)
{
    // (re.sub(r"\bvar\b", "", cond), then no letter or underscore may be left)
    for (za::SizeT i = 0; i < cond.size();)
    {
        if (cond.substrByPosLen(i, var.size()) == var && wordStart(cond, i) && wordEnd(cond, i + var.size()))
        {
            i += var.size();
            continue;
        }
        const char c = cond[i];
        if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == '_')
        {
            return za::nullOpt;
        }
        ++i;
    }
    za::Vector<Range> out;
    for (auto alt : splitOn(cond, "||"))
    {
        alt          = stripParens(alt);
        long long lo = -inf;
        long long hi = inf;
        bool      ok = false;
        for (auto term : splitOn(alt, "&&"))
        {
            term = stripParens(term);
            // var \s* (==|>=|<=|>|<) \s* (\d+), the whole term
            if (term.substrByPosLen(0, var.size()) != var)
            {
                return za::nullOpt;
            }
            za::SizeT      p = skipSpace(term, var.size());
            za::StringView op;
            for (za::StringView o : {"==", ">=", "<=", ">", "<"})
            {
                if (term.substrByPosLen(p, o.size()) == o)
                {
                    op = o;
                    break;
                }
            }
            if (op.empty())
            {
                return za::nullOpt;
            }
            p                 = skipSpace(term, p + op.size());
            const auto digits = term.substrByPosLen(p);
            if (!allDigits(digits))
            {
                return za::nullOpt;
            }
            const long long k = toInt(digits);
            ok                = true;
            if (op == "==")
            {
                lo = za::max(lo, k);
                hi = za::min(hi, k);
            }
            else if (op == ">=")
            {
                lo = za::max(lo, k);
            }
            else if (op == ">")
            {
                lo = za::max(lo, k + 1);
            }
            else if (op == "<=")
            {
                hi = za::min(hi, k);
            }
            else
            {
                hi = za::min(hi, k - 1);
            }
        }
        if (!ok || lo > hi)
        {
            return za::nullOpt;
        }
        out.pushBack(Range{za::max(lo, 0LL), hi});
    }
    return za::Optional<za::Vector<Range>>{ZA_MOVE(out)};
}

// The text with its comments and string contents blanked (the same length and lines: offsets stay the raw text's).
za::String blankComments(za::StringView text)
{
    za::String out{text};
    za::SizeT  i = 0;
    while (i < text.size())
    {
        if (text[i] == '/' && i + 1 < text.size() && text[i + 1] == '/')
        {
            while (i < text.size() && text[i] != '\n')
            {
                out[i++] = ' ';
            }
        }
        else if (text[i] == '/' && i + 1 < text.size() && text[i + 1] == '*')
        {
            const za::SizeT j = text.find("*/", i + 2);
            const za::SizeT k = j == npos ? text.size() : j + 2;
            for (; i < k; ++i)
            {
                if (text[i] != '\n')
                {
                    out[i] = ' ';
                }
            }
        }
        else if (text[i] == '"')
        {
            za::SizeT j = i + 1;
            while (j < text.size() && text[j] != '"')
            {
                j += text[j] == '\\' ? 2 : 1;
            }
            for (za::SizeT k = i + 1; k < j && k < text.size(); ++k)
            {
                out[k] = ' ';
            }
            i = j + 1;
        }
        else
        {
            ++i;
        }
    }
    return out;
}

// The dispatcher's body in its C++ file (Quake/game, the game code since the source switch): the raw text from the
// `{` after its definition (`<type> <func> (<parameters>)` at a line's start; the first one, the qc:: function, comes
// before the function table's thunk of the same name) to its `}`; line0 the `{`'s line. Empty: not found.
za::String dispatcherBody(za::StringView raw, za::StringView func, int& line0)
{
    const za::String     text  = blankComments(raw);
    const za::StringView tv    = text;
    za::SizeT            start = npos;
    for (za::SizeT i = 0; start == npos && (i = tv.find(func, i)) != npos; ++i)
    {
        const za::SizeT p = skipSpace(tv, i + func.size()); // (`f (`, `f(`: any spacing, the game is clang-formatted)
        if (!wordStart(tv, i) || p >= tv.size() || tv[p] != '(')
        {
            continue;
        }
        za::SizeT ls = i;
        while (ls > 0 && tv[ls - 1] != '\n')
        {
            --ls;
        }
        if (ls == i || !(isWord(tv[ls]) && !isDigit(tv[ls])))
        {
            continue; // (a call or a declaration inside code: not at a line's start)
        }
        const za::SizeT q = matchClose(tv, p, '(', ')');
        if (q == npos)
        {
            continue;
        }
        const za::SizeT r = skipSpace(tv, q + 1);
        if (r < tv.size() && tv[r] == '{')
        {
            start = r;
        }
    }
    if (start == npos)
    {
        return {};
    }
    const za::SizeT end = matchClose(tv, start, '{', '}');
    if (end == npos)
    {
        return {};
    }
    line0 = lineAt(tv, start);
    return za::String{raw.substrByPosLen(start, end + 1 - start)};
}

// The case labels of each `switch (qcpp_case(var))` (the C++ of a QuakeC if-else chain on var), in the blanked
// body: a branch per group of labels (consecutive labels share their statements), from the first label to the next
// group (or the switch's end).
void switchBranches(za::StringView body, za::StringView var, za::Vector<Branch>& found)
{
    for (za::SizeT i = 0; (i = body.find("switch", i)) != npos; i += 6)
    {
        if (!wordStart(body, i))
        {
            continue;
        }
        const za::SizeT c0 = skipSpace(body, i + 6);
        if (c0 >= body.size() || body[c0] != '(')
        {
            continue;
        }
        const za::SizeT c1 = matchClose(body, c0, '(', ')');
        if (c1 == npos)
        {
            continue;
        }
        za::String inner;
        for (char c : body.substrByPosLen(c0 + 1, c1 - c0 - 1))
        {
            if (!isSpace(c))
            {
                inner += c;
            }
        }
        if (inner != fmt("qcpp_case({})", var))
        {
            continue;
        }
        const za::SizeT b0 = skipSpace(body, c1 + 1);
        if (b0 >= body.size() || body[b0] != '{')
        {
            continue;
        }
        const za::SizeT b1 = matchClose(body, b0, '{', '}');
        if (b1 == npos)
        {
            continue;
        }
        struct Label
        {
            za::SizeT pos;
            long long num; // -1: default, -2: not a whole number
            za::SizeT after;
        };
        za::Vector<Label> labels;
        int               depth = 0;
        for (za::SizeT k = b0 + 1; k < b1; ++k)
        {
            const char c = body[k];
            if (c == '{' || c == '(')
            {
                ++depth;
            }
            else if (c == '}' || c == ')')
            {
                --depth;
            }
            else if (depth == 0 && wordStart(body, k) &&
                     (body.substrByPosLen(k, 5) == "case " || body.substrByPosLen(k, 8) == "default:"))
            {
                const za::SizeT colon = body.find(':', k);
                if (colon == npos || colon > b1)
                {
                    break;
                }
                long long num = -1;
                if (body.substrByPosLen(k, 5) == "case ")
                {
                    const auto d = trim(body.substrByPosLen(k + 5, colon - k - 5));
                    num          = allDigits(d) ? toInt(d) : -2;
                }
                labels.pushBack({k, num, colon + 1});
                k = colon;
            }
        }
        for (za::SizeT g = 0; g < labels.size();)
        {
            za::SizeT h = g + 1;
            while (h < labels.size() &&
                   trim(body.substrByPosLen(labels[h - 1].after, labels[h].pos - labels[h - 1].after)).empty())
            {
                ++h;
            }
            Branch br{{}, labels[g].pos, (h < labels.size() ? labels[h].pos : b1) - 1, lineAt(body, labels[g].pos) - 1};
            bool   ok = true;
            for (za::SizeT k = g; k < h; ++k)
            {
                if (labels[k].num == -2)
                {
                    ok = false;
                }
                else if (labels[k].num >= 0)
                {
                    br.nums.pushBack(Range{labels[k].num, labels[k].num});
                }
            }
            if (ok && !br.nums.empty())
            {
                found.pushBack(ZA_MOVE(br));
            }
            g = h;
        }
    }
}

int indentOf(za::StringView line)
{
    int n = 0;
    while (static_cast<za::SizeT>(n) < line.size() && (line[n] == '\t' || line[n] == ' '))
    {
        ++n;
    }
    return n;
}

// A temp assignment (`t0 = ...;`, `t12 = ...;`): the C++ evaluating a QuakeC condition before its `if`.
bool isTempAssign(za::StringView s)
{
    if (s.size() < 4 || s[0] != 't' || !isDigit(s[1]))
    {
        return false;
    }
    za::SizeT k = 1;
    while (k < s.size() && isDigit(s[k]))
    {
        ++k;
    }
    k = skipSpace(s, k);
    return k + 1 < s.size() && s[k] == '=' && s[k + 1] != '=' && endsWith(s, ";");
}

// The branches of a dispatcher's C++ body testing only `var`. Each QuakeC `if(...)` / `else if(...)` (the comment the
// generator keeps above its statements) whose condition tests only var gives the numbers; its extent is the C++
// `if`/`else if` block it governs: the first one after the comment, not indented deeper than it, past the temps'
// assignments and the blocks that only assign temps (the C++ evaluating `||`/`&&` chains). A `switch
// (qcpp_case(var))` gives a branch per case. (ranges, start, end of its block, line offset)
za::Vector<Branch> branches(za::StringView body, za::StringView var)
{
    za::Vector<Branch> found;
    const za::String   blank = blankComments(body);
    switchBranches(blank, var, found);
    za::Vector<za::SizeT>      starts; // each line's offset
    za::Vector<za::StringView> lines;
    for (za::SizeT a = 0; a <= body.size();)
    {
        const za::SizeT e    = body.find('\n', a);
        const za::SizeT stop = e == npos ? body.size() : e;
        starts.pushBack(a);
        lines.pushBack(body.substrByPosLen(a, stop - a));
        if (e == npos)
        {
            break;
        }
        a = e + 1;
    }
    // the line of the brace that closes the block opened on line j's next `{` line at its indent
    auto blockEnd = [&](za::SizeT j) -> za::SizeT
    {
        if (j + 1 >= lines.size() || trim(lines[j + 1]) != "{")
        {
            return npos;
        }
        const int ind = indentOf(lines[j + 1]);
        for (za::SizeT k = j + 2; k < lines.size(); ++k)
        {
            if (indentOf(lines[k]) == ind && trim(lines[k]) == "}")
            {
                return k;
            }
        }
        return npos;
    };
    for (za::SizeT i = 0; i < lines.size(); ++i)
    {
        const za::StringView s = trim(lines[i]);
        if (!startsWith(s, "// "))
        {
            continue;
        }
        const za::String qc = stripComments(s.substrByPosLen(3));
        za::StringView   q  = trim(qc);
        while (!q.empty() && (q.front() == '}' || isSpace(q.front())))
        {
            q.removePrefix(1); // (`} else if(...)`)
        }
        if (startsWith(q, "else"))
        {
            q = trim(q.substrByPosLen(4));
        }
        if (!startsWith(q, "if") || (q.size() > 2 && isWord(q[2])))
        {
            continue;
        }
        const za::SizeT c0 = skipSpace(q, 2);
        if (c0 >= q.size() || q[c0] != '(')
        {
            continue;
        }
        const za::SizeT c1 = matchClose(q, c0, '(', ')');
        if (c1 == npos)
        {
            continue;
        }
        auto nums = conditionNumbers(q.substrByPosLen(c0 + 1, c1 - c0 - 1), var);
        if (!nums)
        {
            continue;
        }
        const int ci = indentOf(lines[i]);
        for (za::SizeT j = i + 1; j < lines.size(); ++j)
        {
            const za::StringView t   = trim(lines[j]);
            const int            ind = indentOf(lines[j]);
            if (t.empty() || t == "}" || t == "{" || t == "else" || (ind > ci && !startsWith(t, "//")) ||
                (endsWith(t, ";") && !startsWith(t, "//")))
            {
                continue; // (the previous block's end, its rest, a statement evaluating the condition)
            }
            if (startsWith(t, "//") || startsWith(t, "case ") || startsWith(t, "default:") || startsWith(t, "switch") ||
                startsWith(t, "for") || startsWith(t, "while") || startsWith(t, "do"))
            {
                if (startsWith(t, "//") && ind > ci)
                {
                    continue;
                }
                break; // (another statement first: no block of its own here)
            }
            if (!(startsWith(t, "if (") || startsWith(t, "else if (")))
            {
                break;
            }
            const za::SizeT k = blockEnd(j);
            if (k == npos)
            {
                break;
            }
            bool temps = true;
            for (za::SizeT m = j + 2; m < k && temps; ++m)
            {
                const za::StringView u = trim(lines[m]);
                temps                  = u.empty() || isTempAssign(u);
            }
            if (temps)
            {
                j = k;
                continue; // (it only evaluates the condition)
            }
            // (a QuakeC line of several ifs, `if(r == 2) a(); else if(r == 3) b();`, is kept above each one's C++: the
            // numbers then are the C++ condition's, `r == 3.0f` read as `r == 3`)
            if (q.find("if", c1) != npos)
            {
                const za::SizeT p0 = t.find('(');
                const za::SizeT p1 = p0 == npos ? npos : matchClose(t, p0, '(', ')');
                if (p1 != npos)
                {
                    za::String           cond;
                    const za::StringView cv = t.substrByPosLen(p0 + 1, p1 - p0 - 1);
                    for (za::SizeT m = 0; m < cv.size(); ++m)
                    {
                        if (cv.substrByPosLen(m, 3) == ".0f" && m > 0 && isDigit(cv[m - 1]))
                        {
                            m += 2;
                            continue;
                        }
                        cond += cv[m];
                    }
                    if (auto own = conditionNumbers(cond, var))
                    {
                        nums = ZA_MOVE(own);
                    }
                }
            }
            found.pushBack({ZA_MOVE(*nums), starts[j], starts[k] + lines[k].size() - 1, static_cast<int>(j)});
            break;
        }
    }
    // (a branch inside another's block refines it: not a dispatch of its own)
    za::Vector<Branch> top;
    for (za::SizeT b = 0; b < found.size(); ++b)
    {
        bool inner = false;
        for (za::SizeT o = 0; o < found.size() && !inner; ++o)
        {
            inner = o != b && found[o].start < found[b].start &&
                    static_cast<long long>(found[b].end) <= static_cast<long long>(found[o].end);
        }
        if (!inner)
        {
            top.pushBack(found[b]);
        }
    }
    return top;
}

// Every identifier followed by `(` in body[start..end].
Set<za::String> callsIn(za::StringView body, za::SizeT start, za::SizeT end)
{
    Set<za::String> out;
    const auto      s = body.substrByPosLen(start, end == static_cast<za::SizeT>(-1) ? 0 : end + 1 - start);
    for (za::SizeT i = 0; i < s.size();)
    {
        const za::SizeT n = identAt(s, i);
        if (n == 0 || !wordStart(s, i))
        {
            ++i;
            continue;
        }
        const za::SizeT p = skipSpace(s, i + n);
        if (p < s.size() && s[p] == '(')
        {
            out.emplace(s.substrByPosLen(i, n));
        }
        i += n;
    }
    return out;
}

bool overlap(long long alo, long long ahi, long long blo, long long bhi)
{
    return alo <= bhi && blo <= ahi;
}

struct Leaf
{
    long long  lo, hi;
    za::String where;
    za::String looseFunc; // empty: not loose
};

// A C string literal's text at s[i] (the opening quote), escapes kept as written; i past its closing quote. nullOpt if
// s[i] is not a quote or the literal doesn't close on the line.
za::Optional<za::String> quoted(za::StringView s, za::SizeT& i)
{
    if (i >= s.size() || s[i] != '"')
    {
        return za::nullOpt;
    }
    za::String text;
    for (za::SizeT k = i + 1; k < s.size(); ++k)
    {
        if (s[k] == '\\' && k + 1 < s.size())
        {
            text += s[k];
            text += s[++k];
        }
        else if (s[k] == '"')
        {
            i = k + 1;
            return za::Optional<za::String>{ZA_MOVE(text)};
        }
        else
        {
            text += s[k];
        }
    }
    return za::nullOpt;
}

// The commands of a line's `command("<label>", "<command>"` menu rows (the second literal of each). By hand, not by
// a regex: an alternation repeated over a long literal (a 700-character row) runs VS 2022's STL out of stack
// (regex_error error_stack, make_release's build), where VS 2026's copes.
za::Vector<za::String> commandRowCommands(za::StringView line)
{
    za::Vector<za::String> cmds;
    auto                   skipWs = [&](za::SizeT i)
    {
        while (i < line.size() && (line[i] == ' ' || line[i] == '\t'))
        {
            ++i;
        }
        return i;
    };
    for (za::SizeT at = line.find("command("); at != npos; at = line.find("command(", at + 1))
    {
        // (isalnum in the "C" locale: ASCII letters and digits)
        const char before    = at == 0 ? ' ' : line[at - 1];
        const bool wordStart = !((isAlnum(before) && static_cast<unsigned char>(before) < 0x80) || before == '_');
        za::SizeT  i         = skipWs(at + 8);
        if (!wordStart || !quoted(line, i))
        {
            continue;
        }
        i = skipWs(i);
        if (i >= line.size() || line[i] != ',')
        {
            continue;
        }
        i = skipWs(i + 1);
        if (auto cmd = quoted(line, i))
        {
            cmds.pushBack(ZA_MOVE(*cmd));
        }
    }
    return cmds;
}

} // namespace

int checkTestNumbers(const Ctx& ctx, const Args& args, Out& out)
{
    za::Vector<za::String>             errors;
    za::Vector<Dispatcher>             dispatchers;
    Map<za::String, za::Vector<Entry>> entries;
    bool                               ok  = false;
    const za::String                   reg = readText(ctx.tree / registryPath, &ok);
    if (!ok)
    {
        out.line("test numbers: {} not found", registryPath);
        return 1;
    }
    int n = 0;
    for (auto rawLine : splitLines(reg))
    {
        ++n;
        const auto cut  = rawLine.find('#');
        const auto line = trim(cut == npos ? rawLine : rawLine.substrByPosLen(0, cut));
        if (line.empty())
        {
            continue;
        }
        auto words = splitWords(line);
        if (words[0] == "dispatch")
        {
            // the options after the 5 words, the first `loose` taken out
            za::Vector<za::StringView> opts;
            bool                       loose = false;
            for (za::SizeT k = za::min<za::SizeT>(5, words.size()); k < words.size(); ++k)
            {
                if (!loose && words[k] == "loose")
                {
                    loose = true;
                    continue;
                }
                opts.pushBack(words[k]);
            }
            if (words.size() < 5 || (opts.size() != 0 && opts.size() != 2) || (!opts.empty() && opts[0] != "within"))
            {
                errors.pushBack(
                    fmt("{}:{}: dispatch <cvar> <file> <function> <variable> [within A-B] [loose]", registryPath, n));
                continue;
            }
            Dispatcher d{za::String{words[1]},
                         za::String{words[2]},
                         za::String{words[3]},
                         za::String{words[4]},
                         za::nullOpt,
                         n,
                         loose};
            if (!opts.empty())
            {
                d.within = parseNumbers(opts[1]);
            }
            dispatchers.pushBack(ZA_MOVE(d));
            continue;
        }
        if (words.size() < 3)
        {
            errors.pushBack(fmt("{}:{}: <cvar> <number|A-B|A+> <file> <what it tests>", registryPath, n));
            continue;
        }
        // (N*: the dispatcher's fall-through, e.g. `if(req) { ... }` past its numbered branches: no branch of its own)
        const bool fallthrough = endsWith(words[1], "*");
        auto       spec        = words[1];
        while (!spec.empty() && spec.back() == '*')
        {
            spec.removeSuffix(1);
        }
        const auto r = parseNumbers(spec);
        if (!r)
        {
            errors.pushBack(fmt("{}:{}: bad number '{}'", registryPath, n, words[1]));
            continue;
        }
        entries[za::String{words[0]}].pushBack({r->first, r->second, n, fallthrough});
    }

    Map<za::String, Set<za::String>> subsOf;
    for (const auto& d : dispatchers)
    {
        subsOf[d.cvar].insert(d.func);
    }
    Map<za::String, za::Vector<Leaf>> leaves;
    za::Vector<za::String>            leafOrder; // (Python dicts keep insertion order)
    for (const auto& d : dispatchers)
    {
        bool             fileOk = false;
        const za::String raw    = readText(ctx.tree / toPath(d.file), &fileOk);
        if (!fileOk)
        {
            errors.pushBack(fmt("{}: dispatcher file {} not found", registryPath, d.file));
            continue;
        }
        int              line0 = 0;
        const za::String text  = dispatcherBody(raw, d.func, line0);
        if (text.empty())
        {
            errors.pushBack(fmt("{}: dispatcher {} not found in {}", registryPath, d.func, d.file));
            continue;
        }
        const za::StringView body   = text;
        Set<za::String>      others = subsOf[d.cvar];
        others.erase(d.func);
        for (const auto& b : branches(body, d.var))
        {
            const za::String where   = fmt("{}:{} ({})", d.file, line0 + b.lineOffset, d.func);
            bool             handsOn = false;
            for (const auto& c : callsIn(body, b.start, b.end))
            {
                handsOn |= others.contains(c);
            }
            if (handsOn)
            {
                continue; // (it hands these numbers to a sub-dispatcher of its own registry line)
            }
            for (const auto& [lo, hi] : b.nums)
            {
                if (lo == 0 && hi == 0)
                {
                    continue; // (0: no test)
                }
                if (d.within && !(d.within->first <= lo && hi <= d.within->second))
                {
                    errors.pushBack(fmt("{}: {} {} outside its dispatcher's range {}",
                                        where,
                                        d.cvar,
                                        fmtRange(lo, hi),
                                        fmtRange(d.within->first, d.within->second)));
                }
                if (!leaves.contains(d.cvar))
                {
                    leafOrder.pushBack(d.cvar);
                }
                leaves[d.cvar].pushBack({lo, hi, where, d.loose ? d.func : za::String()});
            }
        }
    }
    if (has(args, "--list"))
    {
        for (const auto* e : qza::sortedByKey(leaves))
        {
            const auto& [cvar, ls] = *e;
            // (the specs ordered by their first number, then their text; each printed once)
            za::Vector<za::Pair<long long, za::String>> specs;
            for (const auto& l : ls)
            {
                specs.pushBack({l.lo, fmtRange(l.lo, l.hi)});
            }
            za::quickSort(specs.begin(), specs.end(), [](const auto& a, const auto& b) { return a < b; });
            za::String line = cvar;
            line += ':';
            Set<za::String> seenSpec;
            for (const auto& [lo, s] : specs)
            {
                if (seenSpec.insert(s).second)
                {
                    line += ' ';
                    line += s;
                }
            }
            out.raw(line);
        }
        return 0;
    }
    // Dispatch clashes (a `loose` dispatcher's own branches may share numbers: set-up branches, then the cases).
    for (const auto& cvar : leafOrder)
    {
        const auto& ls = leaves[cvar];
        for (za::SizeT i = 0; i < ls.size(); ++i)
        {
            for (za::SizeT j = i + 1; j < ls.size(); ++j)
            {
                if (!ls[i].looseFunc.empty() && ls[i].looseFunc == ls[j].looseFunc)
                {
                    continue;
                }
                if (overlap(ls[i].lo, ls[i].hi, ls[j].lo, ls[j].hi))
                {
                    errors.pushBack(fmt("{} test number clash: {} takes {} and {} takes {}",
                                        cvar,
                                        ls[i].where,
                                        fmtRange(ls[i].lo, ls[i].hi),
                                        ls[j].where,
                                        fmtRange(ls[j].lo, ls[j].hi)));
                }
            }
        }
    }
    // Registry clashes, coverage both ways. (Python's dict order: the cvars in their first registry line's order.)
    za::Vector<za::String> entryOrder;
    {
        za::Vector<za::Pair<int, za::String>> firsts;
        for (const auto& [cvar, es] : entries)
        {
            firsts.pushBack({es.front().line, cvar});
        }
        za::quickSort(firsts.begin(), firsts.end(), [](const auto& a, const auto& b) { return a < b; });
        for (auto& f : firsts)
        {
            entryOrder.pushBack(f.second);
        }
    }
    for (const auto& cvar : entryOrder)
    {
        const auto& es = entries[cvar];
        for (za::SizeT i = 0; i < es.size(); ++i)
        {
            for (za::SizeT j = i + 1; j < es.size(); ++j)
            {
                if (overlap(es[i].lo, es[i].hi, es[j].lo, es[j].hi))
                {
                    errors.pushBack(fmt("{}:{} and :{} both claim {} {}",
                                        registryPath,
                                        es[i].line,
                                        es[j].line,
                                        cvar,
                                        fmtRange(za::max(es[i].lo, es[j].lo), za::min(es[i].hi, es[j].hi))));
                }
            }
        }
        for (const auto& e : es)
        {
            bool run = false;
            if (const auto it = leaves.find(cvar); it != leaves.end())
            {
                for (const auto& l : it->second)
                {
                    run |= overlap(e.lo, e.hi, l.lo, l.hi);
                }
            }
            if (!e.fallthrough && !run)
            {
                errors.pushBack(fmt("{}:{}: {} {} is registered but no dispatcher runs it",
                                    registryPath,
                                    e.line,
                                    cvar,
                                    fmtRange(e.lo, e.hi)));
            }
        }
    }
    // (lo..hi within the union of the cvar's registry lines)
    const auto covered = [&](const za::String& cvar, long long lo, long long hi)
    {
        const auto it  = entries.find(cvar);
        long long  pos = lo;
        while (pos <= hi)
        {
            const Entry* e = nullptr;
            if (it != entries.end())
            {
                for (const auto& x : it->second)
                {
                    if (x.lo <= pos && pos <= x.hi)
                    {
                        e = &x;
                        break;
                    }
                }
            }
            if (!e)
            {
                return false;
            }
            if (e->hi >= inf)
            {
                return true;
            }
            pos = e->hi + 1;
        }
        return true;
    };
    for (const auto& cvar : leafOrder)
    {
        for (const auto& l : leaves[cvar])
        {
            if (!covered(cvar, l.lo, l.hi))
            {
                errors.pushBack(
                    fmt("{}: {} {} is not in {} (claim it there)", l.where, cvar, fmtRange(l.lo, l.hi), registryPath));
            }
        }
    }
    // The menus' commands.
    Set<za::String> cvars;
    for (const auto& [c, _] : entries)
    {
        cvars.insert(c);
    }
    for (const auto& [c, _] : leaves)
    {
        cvars.insert(c);
    }
    const std::regex testRe(R"(\b(vr_\w+_test)\s+(\d+))");
    for (const char* ext : {".inc", ".cpp", ".hpp"})
    {
        za::Vector<za::String> paths;
        for (const auto& p : listFiles(ctx.tree / "Quake/vr", {ext}, false))
        {
            paths.pushBack("Quake/vr\\" + pathStr(p.filename())); // (sorted as Python's glob paths)
        }
        sortStrings(paths);
        for (auto& path : paths)
        {
            replaceChar(path, '\\', '/');
            const za::String text = readText(ctx.tree / toPath(path));
            if (text.find("command(") == npos)
            {
                continue;
            }
            int ln = 0;
            for (auto line : splitLines(text))
            {
                ++ln;
                if (line.find("command(") == npos)
                {
                    continue;
                }
                for (const za::String& cmd : commandRowCommands(line))
                {
                    for (std::cregex_iterator t(cmd.begin(), cmd.end(), testRe), tend; t != tend; ++t)
                    {
                        const za::String cvar{za::StringView((*t)[1].first, static_cast<za::SizeT>((*t)[1].length()))};
                        const long long k = toInt(za::StringView((*t)[2].first, static_cast<za::SizeT>((*t)[2].length())));
                        bool reg2 = false;
                        if (const auto e = entries.find(cvar); e != entries.end())
                        {
                            for (const auto& x : e->second)
                            {
                                reg2 |= x.lo <= k && k <= x.hi;
                            }
                        }
                        if (cvars.contains(cvar) && k != 0 && !reg2)
                        {
                            errors.pushBack(fmt("{}:{}: the menu runs {} {}: not in {}", path, ln, cvar, k, registryPath));
                        }
                    }
                }
            }
        }
    }
    for (const auto& e : errors)
    {
        out.line("test numbers: {}", e);
    }
    za::SizeT total = 0;
    for (const auto& [_, es] : entries)
    {
        total += es.size();
    }
    za::SizeT branchCount = 0;
    for (const auto& [_, ls] : leaves)
    {
        branchCount += ls.size();
    }
    out.line("test numbers: {} registered, {} dispatch branches, {} problems", total, branchCount, errors.size());
    return errors.empty() ? 0 : 1;
}

} // namespace qvrc
