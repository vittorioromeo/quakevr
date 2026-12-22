// statics: fails on any function-local `static` or `thread_local` variable in Quake/vr that is not `constexpr`
// (docs/vr-port/CODE_STYLE.md, "Scratch buffers and caches").
//
// The rule: inside a function body (a lambda's too) a `static` variable must be `static constexpr`. `constexpr` is the
// compiler's own proof that the variable is constant-initialised and read-only: no hidden state, no first-call
// initialisation and no thread-safe guard (MSVC's `_Init_thread_header`/`$TSS` guard is emitted for every local static
// that is dynamically initialised or has a destructor). A `static const` is rejected too, even when it happens to be
// constant-initialised (`static const int n = 3`): from the source alone `static const T x = f();` (guarded, built on
// the first call) looks the same, so the rule is spelled `constexpr`. Everything else is state and goes where it is
// visible: the file's `mem::Scratch`/`mem::Cache` set, a named struct at file scope, or a namespace-scope `const`.
//
// A function-local `thread_local` is rejected the same way (a file-scope one is a worker's state by design:
// `vr_decals.cpp`'s RNG). Class members (`static` member functions and data) and namespace-scope `static`s are not
// function-local and are not checked.
//
// A line that must stay ends with the comment `// statics-ok: <why>`.
//
// Usage: qvr_checks statics [files or folders...]   (default: Quake/vr; exit 1 and the sites when any is found)
//
// seat_state (the same scanner; docs/vr-port/SPLITSCREEN.md, "The seat_state check"): fails on a new mutable
// file-scope variable in VR, game and native engine sources (generated game views and vendored code left
// out). Legacy declarations and ambient reads are frozen in seat_state_legacy.txt. Comments grant no exemptions.
// Shared state requires a classified type and a review in seat_state_allowlist.txt. --tighten only removes debt.
#include "common.hpp"
#include "maps.hpp"

#include "Zancle/Container/Array.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Vocabulary/Pair.hpp"

namespace qvrc
{
namespace
{

// The source with comments, strings and character literals blanked (newlines kept, so line numbers hold).
za::String strip(za::StringView text)
{
    za::String out;
    out.reserve(text.size());
    const za::SizeT n         = text.size();
    za::SizeT       i         = 0;
    za::SizeT       lineStart = 0; // where the current line starts (for a preprocessor line's `#`)
    auto            blank     = [&](za::SizeT a, za::SizeT b)
    {
        for (za::SizeT k = a; k < b; ++k)
        {
            out += text[k] == '\n' ? '\n' : ' ';
        }
    };
    while (i < n)
    {
        const char c = text[i];
        if (c == '\n')
        {
            lineStart = i + 1;
        }
        if (c == '/' && i + 1 < n && text[i + 1] == '/')
        {
            za::SizeT j = text.find('\n', i);
            j           = j == npos ? n : j;
            out.append(j - i, ' ');
            i = j;
        }
        else if (c == '/' && i + 1 < n && text[i + 1] == '*')
        {
            za::SizeT j = text.find("*/", i + 2);
            j           = j == npos ? n : j + 2;
            blank(i, j);
            for (za::SizeT k = i; k < j; ++k)
            {
                if (text[k] == '\n')
                {
                    lineStart = k + 1;
                }
            }
            i = j;
        }
        else if (c == 'R' && i + 1 < n && text[i + 1] == '"' && (i == 0 || !(isAlnum(text[i - 1]) || text[i - 1] == '_')))
        {
            // R"delim( ... )delim": the delimiter is up to 16 characters, none of ` ()\` tab newline.
            za::SizeT d = i + 2;
            while (d < n && d - (i + 2) < 16 && za::StringView(" ()\\\t\n").find(text[d]) == npos)
            {
                ++d;
            }
            if (d >= n || text[d] != '(')
            {
                out += c;
                ++i;
                continue;
            }
            za::String close = ")";
            close += text.substrByPosLen(i + 2, d - (i + 2));
            close += '"';
            const za::SizeT end = text.find(close, i);
            const za::SizeT j   = end == npos ? n : end + close.size();
            out += "\"\"";
            blank(i + 2, j);
            for (za::SizeT k = i; k < j; ++k)
            {
                if (text[k] == '\n')
                {
                    lineStart = k + 1;
                }
            }
            i = j;
        }
        else if (c == '"' || c == '\'')
        {
            if (c == '\'' && i > 0 && isAlnum(text[i - 1])) // digit separator: 1'000
            {
                out += ' ';
                ++i;
                continue;
            }
            za::SizeT j = i + 1;
            while (j < n && text[j] != c && text[j] != '\n')
            {
                j += text[j] == '\\' ? 2 : 1;
            }
            j = za::min(j + 1, n);
            if (j - i >= 2)
            {
                out += c;
                out.append(j - i - 2, ' ');
                out += c;
            }
            else
            {
                out += c;
            }
            for (za::SizeT k = i; k < j; ++k)
            {
                if (text[k] == '\n')
                {
                    lineStart = k + 1;
                }
            }
            i = j;
        }
        else if (c == '#' && trim(text.substrByPosLen(lineStart, i - lineStart)).empty())
        {
            // a preprocessor line (and its continuations): not code for this purpose
            za::SizeT j = i;
            za::SizeT k;
            while (true)
            {
                k = text.find('\n', j);
                if (k == npos)
                {
                    k = n;
                    break;
                }
                if (text[k - 1] != '\\')
                {
                    break;
                }
                j = k + 1;
            }
            blank(i, k);
            i = k;
        }
        else
        {
            out += c;
            ++i;
        }
    }
    return out;
}

struct Tok
{
    za::StringView t;
    int            line;
};

// [A-Za-z_]\w* | \d[\w.]* | :: | -> | && | \S
za::Vector<Tok> tokenize(za::StringView code)
{
    za::Vector<Tok> toks;
    int             line = 1;
    za::SizeT       i    = 0;
    const za::SizeT n    = code.size();
    while (i < n)
    {
        const char c = code[i];
        if (c == '\n')
        {
            ++line;
            ++i;
            continue;
        }
        if (isSpace(c))
        {
            ++i;
            continue;
        }
        za::SizeT e = i + 1;
        if (isWord(c) && !isDigit(c))
        {
            while (e < n && isWord(code[e]))
            {
                ++e;
            }
        }
        else if (isDigit(c))
        {
            while (e < n && (isWord(code[e]) || code[e] == '.'))
            {
                ++e;
            }
        }
        else if (i + 1 < n && ((c == ':' && code[i + 1] == ':') || (c == '-' && code[i + 1] == '>') ||
                               (c == '&' && code[i + 1] == '&')))
        {
            e = i + 2;
        }
        toks.pushBack({code.substrByPosLen(i, e - i), line});
        i = e;
    }
    return toks;
}

enum class Kind
{
    ns,
    cls,
    fn,
    init
};

constexpr za::Array<za::StringView, 8> fnTail = {"const", "noexcept", "override", "final", "mutable", "volatile", "&", "&&"};
constexpr za::Array<za::StringView, 4> classKeys = {"class", "struct", "union", "enum"};
constexpr za::Array<za::StringView, 9> specifiers =
    {"static", "thread_local", "constexpr", "constinit", "const", "inline", "volatile", "mutable", "extern"};

bool contains(const za::Vector<za::StringView>& v, za::StringView t, za::SizeT from = 0)
{
    for (za::SizeT k = from; k < v.size(); ++k)
    {
        if (v[k] == t)
        {
            return true;
        }
    }
    return false;
}

// What a `{` opens, from the tokens of its statement before it: (kind, is it inside an expression).
za::Pair<Kind, bool> classify(const za::Vector<za::StringView>& head, Kind parent)
{
    if (head.empty())
    {
        return {parent == Kind::init ? Kind::init : parent, false}; // a block (in a function) or a nested initialiser
    }
    const za::StringView prev = head.back();
    if ((head.size() == 3 && head[0] == "extern" && head[1] == "\"" && head[2] == "\"") ||
        (contains(head, "namespace") && !contains(head, "(")))
    {
        return {Kind::ns, false};
    }
    // a class definition: `struct X {`, `class X : public Y<T> {`, `enum class E : int {`, `static const struct {`
    int depth = 0;
    for (za::SizeT k = 0; k < head.size(); ++k)
    {
        const auto x = head[k];
        if (x == "(" || x == "[" || x == "<")
        {
            ++depth;
        }
        else if (x == ")" || x == "]" || x == ">")
        {
            --depth;
        }
        else if (has(classKeys, x) && depth == 0 && !contains(head, "=", k + 1) && !contains(head, "(", k + 1))
        {
            return {Kind::cls, false};
        }
    }
    if (prev == "=" || prev == "," || prev == "(" || prev == "return" || prev == "?" || prev == "[" || prev == "{")
    {
        return {Kind::init, false};
    }
    // a function's body: `) {`, `) const noexcept {`, `-> T {`, `] {` (a lambda without parameters)
    const auto   size  = static_cast<za::PtrDiffT>(head.size());
    za::PtrDiffT j     = size - 1;
    za::PtrDiffT arrow = size;
    for (za::PtrDiffT k = 0; k < size; ++k)
    {
        if (head[static_cast<za::SizeT>(k)] == "->")
        {
            arrow = k;
            break;
        }
    }
    if (arrow != size)
    {
        za::PtrDiffT lastClose = -1;
        for (za::PtrDiffT k = size - 1; k >= 0; --k)
        {
            if (head[static_cast<za::SizeT>(k)] == ")")
            {
                lastClose = k;
                break;
            }
        }
        if (arrow > lastClose)
        {
            j = arrow - 1;
        }
    }
    while (j >= 0 && has(fnTail, head[static_cast<za::SizeT>(j)]))
    {
        --j;
    }
    if (j >= 0 && head[static_cast<za::SizeT>(j)] == "]")
    {
        return {Kind::fn, true};
    }
    if (j >= 0 && head[static_cast<za::SizeT>(j)] == ")")
    {
        int          d = 0;
        za::PtrDiffT k = j;
        while (k >= 0)
        {
            const auto x = head[static_cast<za::SizeT>(k)];
            d += x == ")" ? 1 : x == "(" ? -1 : 0;
            if (d == 0)
            {
                break;
            }
            --k;
        }
        const bool lam = k > 0 && head[static_cast<za::SizeT>(k - 1)] == "]";
        return {Kind::fn, lam};
    }
    if (prev == "else" || prev == "do" || prev == "try" || prev == "}")
    {
        return {Kind::fn, false}; // `} {`: a constructor's body after a braced member initialiser
    }
    return {Kind::init, false}; // `T name{...}`, `return T{...}`: a braced initialiser
}

struct Frame
{
    Kind      kind;
    za::SizeT start;
    int       paren;
    bool      expr;
};

bool inFunction(const za::Vector<Frame>& stack)
{
    for (za::SizeT k = stack.size(); k-- > 0;)
    {
        if (stack[k].kind != Kind::init)
        {
            return stack[k].kind == Kind::fn;
        }
    }
    return false;
}

struct Found
{
    int        line;
    za::String text;
};

// A file-scope variable's declaration: its tokens (after a class body: the class's head, then the declarators).
struct FileScopeDecl
{
    za::Vector<za::StringView> toks;
    int                        nameLine = 0;
    za::StringView             storage; // points only at literals below, never the temporary source tokens
    za::Vector<za::String>     names;   // the mutable variables it defines (mutableNames)
};

// The exact outer wrapper is also its inventory tag. Keep the two namespaces distinct.
za::StringView wrapper(za::StringView space, za::StringView type)
{
    constexpr za::Array<za::StringView, 5> seatTypes = {"PerSeat", "PerConnection", "PerMapConnection", "SharedWorld", "LocalSink"};
    constexpr za::Array<za::StringView, 8> memTypes =
        {"ClientMetrics", "ClientScene", "ReplicatedMap", "AssetCache", "Process", "Device", "Scratch", "Cache"};
    if (space == "seat")
        for (auto name : seatTypes)
            if (name == type)
                return name;
    if (space == "mem")
        for (auto name : memTypes)
            if (name == type)
                return name;
    return {};
}

struct Scan
{
    za::Vector<Found>         statics; // function-local static/thread_local, not constexpr
    Map<za::String, int>      accesses;
    Set<za::String>           mutableTypes;
    za::Vector<FileScopeDecl> fileScope; // every namespace-scope statement ending in `;` (judged by mutableNames)
};

bool isIdent(za::StringView t)
{
    return !t.empty() && (isWord(t[0]) && !isDigit(t[0]));
}

constexpr za::Array<za::StringView, 11> notVariables =
    {"typedef", "using", "template", "friend", "static_assert", "namespace", "return", "operator", "export", "import", "module"};

// The names a namespace-scope statement defines as mutable variables (none for a function, a declaration, a constant,
// a cvar).
za::Vector<za::StringView> mutableNames(const za::Vector<za::StringView>& t)
{
    za::Vector<za::StringView> names;
    if (t.empty() || !isIdent(t[0]) || has(notVariables, t[0]) ||
        (t[0] == "extern" && !contains(t, "=") && !contains(t, "{")) || contains(t, "operator") || contains(t, "cvar_t"))
    {
        return names;
    }
    const bool      scopedEnum = t.size() >= 3 && t[0] == "enum" && (t[1] == "class" || t[1] == "struct");
    const za::SizeT afterName  = scopedEnum ? 3 : 2;
    if (has(classKeys, t[0]) && (t.size() <= afterName || (t[0] == "enum" && t[afterName] == ":")) && !contains(t, "@body"))
    {
        return names; // a forward declaration: `struct X;`, `enum class E : int;`
    }
    // The declarators: split at depth-0 commas; a declarator's name is the last identifier before its `=`, `[` or `{`.
    // Templates' `<...>` count as depth only before the first `=` (after it, `<` is a comparison).
    int            depth        = 0;
    bool           init         = false;
    bool           named        = false;
    bool           sawConst     = false;
    bool           pointeeConst = false;
    bool           sawStar      = false;
    za::StringView last;
    za::SizeT      declarator = 0;
    for (za::SizeT k = 0; k < t.size(); ++k)
    {
        const auto x     = t[k];
        const bool open  = x == "(" || x == "[" || x == "{" || (!init && x == "<");
        const bool close = x == ")" || x == "]" || x == "}" || (!init && x == ">");
        if (depth == 0 && !init && !named)
        {
            if (x == "(")
            {
                // A literal in the first position is a direct initializer, never a parameter type.
                const auto isDirectInitFirst = [&](za::SizeT p)
                {
                    if (p >= t.size())
                        return false;
                    const auto v = t[p];
                    // One identifier can be a value or a prototype's unnamed type.
                    // Treat a lower-case name as a value unless it is a builtin or typedef.
                    constexpr za::Array<za::StringView, 17> types =
                        {"void",
                         "char",
                         "int",
                         "unsigned",
                         "long",
                         "short",
                         "float",
                         "double",
                         "bool",
                         "signed",
                         "byte",
                         "qboolean",
                         "string",
                         "size_t",
                         "wchar_t",
                         "auto",
                         "..."};
                    if (isIdent(v) && p + 2 < t.size() && t[p + 1] == "(" && t[p + 2] == ")" && !has(types, v))
                        return true;
                    if (isIdent(v) && p + 1 < t.size() && t[p + 1] == ")" &&
                        ((v[0] >= 'a' && v[0] <= 'z') || v.find('_') != npos) && !has(types, v) &&
                        !(v.size() > 2 && v.substrByPosLen(v.size() - 2, 2) == "_t"))
                        return true;
                    if (v == "\"" || v == "'" || v == "true" || v == "false" || v == "nullptr" || isDigit(v[0]))
                        return true;
                    if ((v == "-" || v == "+" || v == ".") && p + 1 < t.size())
                    {
                        const auto n = t[p + 1];
                        return isDigit(n[0]) || (n == "." && p + 2 < t.size() && isDigit(t[p + 2][0]));
                    }
                    return false;
                };
                if (k > 1 && isIdent(last) && last != "__declspec" && last != "alignas" && last != "FUNC_PRINTF" &&
                    isDirectInitFirst(k + 1))
                    names.pushBack(last);
                else if (declarator == 0)
                    return {}; // function prototype or macro
                named = true;
            }
            else if (x == "=" || x == "[" || x == "{")
            {
                if (isIdent(last))
                {
                    names.pushBack(last);
                }
                named = true;
                init  = x == "=";
            }
            else if (x == "constexpr")
            {
                return {};
            }
            else if (declarator == 0 && x == "const")
            {
                sawConst = true;
            }
            else if (declarator == 0 && x == "*")
            {
                pointeeConst = sawConst && !sawStar;
                sawStar      = true;
            }
            else
            {
                last = x;
            }
        }
        else if (depth == 0 && x == "=")
        {
            init = true;
        }
        if (depth == 0 && x == ",")
        {
            if (!named && isIdent(last))
            {
                names.pushBack(last);
            }
            ++declarator;
            named = false;
            init  = false;
            last  = {};
            continue;
        }
        depth += open ? 1 : close ? -1 : 0;
        depth = depth < 0 ? 0 : depth;
    }
    if (!named && isIdent(last) && last != t[0])
    {
        names.pushBack(last); // `int x;`, `struct X {...} x;` (not `QVR_MACRO;` alone, nor `struct X {...};`)
    }
    // Const handles do not make their pointees immutable.
    const bool isConst = sawConst && (!sawStar || (pointeeConst && contains(t, "const", 1) && t[0] == "const")) &&
                         !contains(t, "UniquePtr") && !contains(t, "SharedPtr");
    if (isConst)
    {
        names.clear();
    }
    za::Vector<za::StringView> unique;
    for (const auto n : names)
    {
        if (!has(unique, n))
        {
            unique.pushBack(n);
        }
    }
    return unique;
}

// A ClientState reset is one player's (mem::Reset hands it the SeatCtx): forEachStored in it, or in the function it
// names, would clear the other players' state too. Never allowed: no source has a count for it. (Deeper down: PerSeat
// itself refuses as it runs.)
void everySeatInSeatReset(Scan& result, const za::Vector<Tok>& toks)
{
    const auto at = [&](za::SizeT i) { return i < toks.size() ? toks[i].t : za::StringView{}; };
    // The tokens from `i` to the end of the braces or parentheses it is in (`depth` 0) or opens (1).
    const auto visits = [&](za::SizeT i, int depth, Set<za::String>* handlers)
    {
        bool every = false;
        for (; i < toks.size(); ++i)
        {
            const auto t = at(i);
            depth += (t == "{" || t == "(") - (t == "}" || t == ")");
            if (depth < 0)
                break;
            every |= t == "forEachStored";
            if (handlers && t == "&" && (at(i - 1) == "," || at(i - 1) == "("))
            {
                auto name = i + 1;
                while (at(name + 1) == "::")
                    name += 2;
                handlers->insert(za::String{at(name)});
            }
        }
        return every;
    };
    Set<za::String> handlers;
    int             found = 0;
    for (za::SizeT i = 2; i < toks.size(); ++i)
        if (at(i) == "ClientState" && at(i - 1) == "::" && at(i - 2) == "ResetEvent")
            found += visits(i, 0, &handlers);
    for (za::SizeT i = 0; i < toks.size(); ++i)
    {
        if (!handlers.contains(za::String{at(i)}) || at(i + 1) != "(" || at(i + 2) != "const" || at(i + 3) != "SeatCtx")
            continue;
        auto body = i + 4;
        while (body < toks.size() && at(body) != "{" && at(body) != ";")
            ++body;
        if (at(body) == "{")
            found += visits(body + 1, 0, nullptr);
    }
    if (found)
        result.accesses["forEachStored in a ClientState reset"] = found;
}

// Count ambient access separately per kind and source. Loop keys also include the header, so removing one
// player loop cannot buy a different one. Ignore strings, comments and formatting as elsewhere in scan().
void seatAccesses(Scan& result, const za::Vector<Tok>& toks, bool game)
{
    const auto at = [&](za::SizeT i) { return i < toks.size() ? toks[i].t : za::StringView{}; };
    // A cached player bound still enumerates players. Track direct local
    // assignments to maxclients, including common clamps and getters,
    // just within their block. Deliberately avoid arbitrary data flow.
    struct Bound
    {
        za::StringView name;
        int            scope;
        bool           players;
    };
    za::Vector<Bound> bounds;
    bool              usingSeat = false;
    Set<za::String>   dispatchAliases, seatAliases;
    int               scope = 0;
    for (za::SizeT i = 0; i < toks.size(); ++i)
    {
        const auto t            = at(i);
        const bool memberAccess = i > 0 && (at(i - 1) == "." || at(i - 1) == "->");
        if (t == "namespace" && at(i + 2) == "=" &&
            (at(i + 3) == "seat" || (at(i + 3) == "qvr" && at(i + 4) == "::" && at(i + 5) == "seat")))
            seatAliases.insert(za::String{at(i + 1)});
        if (at(i + 1) == "::" && (at(i + 2) == "current" || at(i + 2) == "at") && seatAliases.contains(za::String{t}))
            ++result.accesses[fmt("seat::{}", at(i + 2))];
        if (t == "using" && at(i + 1) == "namespace" &&
            (at(i + 2) == "seat" || (at(i + 2) == "qvr" && at(i + 4) == "seat")))
            usingSeat = true;
        if (t == "using" && at(i + 2) == "=" &&
            (at(i + 3) == "Dispatch" || at(i + 5) == "Dispatch" || at(i + 7) == "Dispatch"))
            dispatchAliases.insert(za::String{at(i + 1)});
        if (usingSeat && !memberAccess && (t == "at" || t == "current") && at(i + 1) == "(" && (!i || at(i - 1) != "::"))
            ++result.accesses[fmt("seat::{}", t)];
        if (at(i + 1) == "::" && at(i + 2) == "view" && dispatchAliases.contains(za::String{t}))
            ++result.accesses["Dispatch::view"];
        // Game functions execute inside the server VM. Its globals and the server world are
        // their inputs. Game code also uses cls for class names, never for the client singleton.
        const bool engineState = !game && (t == "sv" || t == "qcvm" || t == "cls");
        if (!memberAccess && (engineState || (t == "cls" && (at(i + 1) == "." || at(i + 1) == "->")) ||
                              t == "playerEdict" || t == "seatPlayer" || t == "cl" || t == "cl_entities" ||
                              t == "r_refdef" || t == "cl_seat" || t == "currentCtx" || t == "cl_visedicts" ||
                              t == "cl_numvisedicts" || t == "SV_Move" || (t == "localPlayer" && at(i + 1) == "(")))
            ++result.accesses[za::String{t}];
        // Offline storage visits are for resource management, never view selection.
        if (memberAccess && t == "forEachStored")
            ++result.accesses[za::String{t}];
        if ((t == "seat" && at(i + 1) == "::" && (at(i + 2) == "current" || at(i + 2) == "at")) ||
            (t == "Dispatch" && at(i + 1) == "::" && at(i + 2) == "view"))
            ++result.accesses[fmt("{}::{}", t, at(i + 2))];
        if (t == "{")
            ++scope;
        if (t == "}")
        {
            --scope;
            while (!bounds.empty() && bounds.back().scope > scope)
                bounds.popBack();
        }
        const bool declaration = i && (at(i - 1) == "int" || at(i - 1) == "auto" || at(i - 1) == "unsigned" ||
                                       at(i - 1) == "SizeT");
        const bool assign      = at(i + 1) == "=" && at(i + 2) != "=";
        if (scope > 0 && !memberAccess && isIdent(t) && (assign || (declaration && (at(i + 1) == "{" || at(i + 1) == ";"))))
        {
            // Match a direct member or a getter, optionally wrapped in min/max/clamp.
            // Passing maxclients to an unrelated function (e.g. snprintf) is not a bound.
            bool limit = false;
            if (at(i + 1) != ";")
                for (auto k = i + 2; k < toks.size(); ++k)
                {
                    const auto token = at(k);
                    if (token == "maxclients" && (at(k - 1) == "." || at(k - 1) == "->"))
                    {
                        // The first non-player edict is a lower bound for scanning the world.
                        const bool afterPlayers = (at(k - 2) == "svs" || at(k - 2) == "cl") && at(k + 1) == "+" &&
                                                  at(k + 2) == "1";
                        const auto next         = at(k + 1);
                        limit = !afterPlayers &&
                                (next == "+" || next == "-" || next == ";" || next == "}" || next == "," || next == ")");
                        break;
                    }
                    if (token == "(" && at(k + 1) != ")" && at(k - 1) != "min" && at(k - 1) != "max" &&
                        at(k - 1) != "int" && at(k - 1) != "clamp" && at(k - 1) != "q_min" && at(k - 1) != "q_max")
                        break;
                    if (!isIdent(token) && token != "." && token != "->" && token != "::" && token != "(" &&
                        token != ")" && token != ",")
                        break;
                }
            // An inner declaration masks the outer name until the block ends.
            Bound* existing = nullptr;
            for (auto& b : bounds)
                if (b.name == t)
                    existing = &b;
            if (existing && existing->scope == scope)
                existing->players = limit;
            else if (limit || (declaration && existing))
                bounds.pushBack(Bound{t, scope, limit});
        }
        if ((t != "for" && t != "while") || at(i + 1) != "(")
            continue;
        int       depth   = 1;
        bool      players = false;
        za::SizeT j       = i + 2;
        for (; j < toks.size() && depth; ++j)
        {
            const auto part = at(j);
            depth += (part == "(") - (part == ")");
            if (j > 0 && at(j - 1) != "." && at(j - 1) != "->")
                for (auto k = bounds.size(); k > 0; --k)
                    if (bounds[k - 1].name == part)
                    {
                        players |= bounds[k - 1].players;
                        break;
                    }
            players |= part == "cl_visedicts" || part == "cl_numvisedicts" ||
                       (part == "maxclients" && j >= 2 && (at(j - 1) == "." || at(j - 1) == "->") &&
                        at(j - 2) != "svs" && at(j - 2) != "sv") ||
                       (part == "num_entities" && j >= 2 && at(j - 2) == "cl");
        }
        if (players)
        {
            za::String key{"loop:"};
            for (auto k = i; k < j; ++k)
                key += at(k);
            ++result.accesses[key];
        }
    }
    everySeatInSeatReset(result, toks);
}

Scan scan(const fs::path& path, bool seats = false, bool game = false, bool native = false)
{
    const za::String raw   = readText(path);
    const auto       lines = splitLines(raw);
    const za::String code  = strip(raw);
    const auto       toks  = tokenize(code);
    // The scope stack: ns (namespace or file), cls, fn (a function's or lambda's body, and every block in one), init
    // (a braced initialiser: holds no declarations; a lambda in it is fn). Each entry keeps the statement and the
    // parenthesis depth it interrupted: an initialiser or a lambda is part of its enclosing statement.
    za::Vector<Frame> stack;
    stack.pushBack({Kind::ns, 0, 0, false});
    Scan result;
    if (seats || native)
        seatAccesses(result, toks, game);
    if (seats)
    {
        // A macro can define state even without an initializer. Join continuations
        // before stripping comments and inspecting the replacement tokens.
        for (za::SizeT row = 0; row < lines.size(); ++row)
        {
            const auto body = trim(lines[row]);
            if (!startsWith(body, "#define "))
                continue;
            za::String expanded{body};
            while (endsWith(expanded, "\\") && row + 1 < lines.size())
            {
                expanded.popBack();
                expanded += lines[++row];
            }
            const auto def   = trim(za::StringView{expanded}.substrByPosLen(8, expanded.size() - 8));
            auto       space = def.find(' ');
            if (def.find('(') < space)
                space = def.find(')');
            if (space == npos)
                continue;
            const auto statement = strip(def.substrByPosLen(space + 1, def.size() - space - 1));
            // Token pasting, statement macros and X-macro field lists are not standalone definitions.
            if (statement.find('#') != npos || (statement.find('.') != npos && statement.find('=') == npos))
                continue;
            const auto macroName = def.substrByPosLen(0, def.find('(') < space ? def.find('(') : space);
            bool       used      = false;
            for (const auto& tok : toks)
                if (tok.t == macroName)
                {
                    used = true;
                    break;
                }
            if (!used)
                continue;
            const auto tokens = tokenize(statement);
            if (tokens.empty() || tokens.back().t != ";")
                continue;
            FileScopeDecl decl;
            for (const auto& tok : tokens)
                if (tok.t != ";")
                    decl.toks.pushBack(tok.t);
            for (const auto name : mutableNames(decl.toks))
                decl.names.pushBack(za::String{name});
            decl.toks.clear();
            result.fileScope.pushBack(ZA_MOVE(decl));
        }
    }
    // Only the positive branch of an explicit test guard can own a reviewed test fixture.
    Set<int> fixtureLines;
    if (endsWith(genericStr(path.filename()), "_test.cpp"))
    {
        int depth = 0, guard = 0, line = 0;
        for (auto source : lines)
        {
            ++line;
            source = trim(source);
            if (startsWith(source, "#if"))
            {
                ++depth;
                if (!guard && source == (game ? "#ifdef QVR_TESTS" : "#ifdef QVR_INTERACTIVE_TEST_TU"))
                    guard = depth;
            }
            else if (startsWith(source, "#endif"))
            {
                if (guard == depth)
                    guard = 0;
                --depth;
            }
            else if (guard == depth && (startsWith(source, "#else") || startsWith(source, "#elif")))
                guard = 0;
            else if (guard)
                fixtureLines.insert(line);
        }
    }
    za::Vector<Found>&         found = result.statics;
    za::SizeT                  start = 0; // the first token of the current statement or declaration
    int                        paren = 0;
    za::Vector<za::StringView> head;
    // A class body just closed at namespace scope: its head (`static struct Foo`) and where the body ended, so that
    // `struct Foo {...} name;` is judged as one statement.
    za::Vector<za::StringView> clsHead;

    za::SizeT clsEnd = static_cast<za::SizeT>(-1);
    for (za::SizeT i = 0; i < toks.size(); ++i)
    {
        const auto t = toks[i].t;
        if (t == "(" || t == "[")
        {
            ++paren;
        }
        else if (t == ")" || t == "]")
        {
            --paren;
        }
        else if (t == "{")
        {
            // After a comma in an aggregate a braced row is another initializer. Avoid
            // copying the entire prefix per row of the large VM tables (quadratic).
            head.clear();
            const bool row = stack.back().kind == Kind::init && i > start && toks[i - 1].t == ",";
            for (za::SizeT k = row ? i : start; k < i; ++k)
            {
                head.pushBack(toks[k].t);
            }
            const auto [kind, expr] = classify(head, stack.back().kind);
            stack.pushBack({kind, start, paren, expr});
            start = i + 1;
            paren = 0;
        }
        else if (t == "}")
        {
            if (stack.size() > 1)
            {
                const Frame f = stack.back();
                stack.popBack();
                if (f.kind == Kind::cls && stack.back().kind == Kind::ns)
                {
                    clsHead.clear();
                    za::SizeT k = f.start;
                    while (k < toks.size() && toks[k].t != "{")
                    {
                        clsHead.pushBack(toks[k].t);
                        ++k;
                    }
                    clsHead.pushBack("@body");

                    clsEnd = i;
                }
                if (f.kind == Kind::init || f.expr)
                {
                    start = f.start; // the statement goes on: `T x{...};`, `f([] {...});`
                    paren = f.paren;
                }
                else
                {
                    start = i + 1;
                    paren = 0;
                }
            }
        }
        else if (t == ";" && paren == 0)
        {
            const bool member = stack.back().kind == Kind::cls;
            if (stack.back().kind == Kind::ns || member)
            {
                FileScopeDecl d;
                const bool    afterClass = clsEnd != static_cast<za::SizeT>(-1) && start == clsEnd + 1;
                if (afterClass)
                {
                    d.toks = clsHead;
                }
                d.nameLine      = toks[i].line;
                bool beforeInit = true;
                for (za::SizeT k = start; k < i; ++k)
                {
                    d.toks.pushBack(toks[k].t);
                    beforeInit &= toks[k].t != "=" && toks[k].t != "[" && toks[k].t != "{";
                    d.nameLine = beforeInit ? toks[k].line : d.nameLine; // the name's line: before its initialiser
                }
                bool mutableMember = contains(d.toks, "mutable") ||
                                     (seats && contains(d.toks, "*") && !contains(d.toks, "const") &&
                                      !contains(d.toks, "(") && !contains(d.toks, "="));
                for (const auto& token : d.toks)
                    if (!result.mutableTypes.empty() && result.mutableTypes.contains(za::String{token}))
                        mutableMember = true;
                if (!member && (mutableMember || contains(d.toks, "*")) && d.toks.size() > 2 && d.toks[0] == "using" &&
                    d.toks[2] == "=")
                    result.mutableTypes.insert(za::String{d.toks[1]});
                if (member && mutableMember)
                {
                    const auto h = stack.back().start;
                    if (h + 1 < i && has(classKeys, toks[h].t))
                        result.mutableTypes.insert(za::String{toks[h + 1].t});
                }
                if (member && !contains(d.toks, "static") && !contains(d.toks, "thread_local"))
                {
                    start = i + 1;
                    continue;
                }
                // Peel complete attribute, alignment and template prefixes.
                za::SizeT skip = 0;
                while (skip + 1 < d.toks.size())
                {
                    const auto prefix = d.toks[skip];
                    if (prefix != "alignas" && prefix != "template" && prefix != "[")
                        break;
                    if (prefix != "[")
                        ++skip;
                    const auto           left    = d.toks[skip];
                    const za::StringView right   = left == "[" ? "]" : left == "(" ? ")" : ">";
                    int                  balance = 0;
                    do
                    {
                        const auto part = d.toks[skip++];
                        balance += part == left ? 1 : part == right ? -1 : 0;
                    } while (balance && skip < d.toks.size());
                }
                if (skip || !result.mutableTypes.empty())
                {
                    za::Vector<za::StringView> clean;
                    bool                       hidden = false;
                    for (auto k = skip; k < d.toks.size() && d.toks[k] != "=" && d.toks[k] != "{"; ++k)
                        hidden |= result.mutableTypes.contains(za::String{d.toks[k]});
                    for (auto k = skip; k < d.toks.size(); ++k)
                        if (!hidden || d.toks[k] != "const")
                            clean.pushBack(d.toks[k]);
                    d.toks = ZA_MOVE(clean);
                }
                // Only the declared outer type counts. Nested templates and initialisers cannot grant an exemption.
                const auto& dt  = d.toks;
                za::SizeT   pos = 0;
                while (pos < dt.size() && (dt[pos] == "static" || dt[pos] == "inline" || dt[pos] == "constinit"))
                    ++pos;
                if (pos < dt.size() && dt[pos] == "::")
                    ++pos;
                if (pos + 1 < dt.size() && dt[pos] == "qvr" && dt[pos + 1] == "::")
                    pos += 2;
                if (pos + 3 < dt.size() && dt[pos + 1] == "::" && dt[pos + 3] == "<" &&
                    (dt[pos] == "seat" || dt[pos] == "mem"))
                {
                    // Skip the balanced template argument list and reject pointers/references to wrappers.
                    int       tdepth = 0;
                    za::SizeT after  = pos + 3;
                    for (; after < dt.size(); ++after)
                    {
                        if (dt[after] == "<")
                            ++tdepth;
                        else if (dt[after] == ">")
                        {
                            --tdepth;
                            if (tdepth == 0)
                            {
                                ++after;
                                break;
                            }
                        }
                    }
                    bool indirect = (tdepth != 0);
                    int  ddepth   = 0;
                    bool inInit   = false;
                    for (za::SizeT k = after; k < dt.size() && !indirect; ++k)
                    {
                        const auto x = dt[k];
                        if (ddepth == 0 && (x == "=" || x == "{"))
                            inInit = true;
                        else if (ddepth == 0 && x == ",")
                            inInit = false;
                        else if (ddepth == 0 && !inInit && (x == "*" || x == "&" || x == "&&"))
                            indirect = true;
                        if (x == "(" || x == "[" || x == "{")
                            ++ddepth;
                        else if (x == ")" || x == "]" || x == "}")
                            ddepth = ddepth > 0 ? ddepth - 1 : 0;
                    }
                    if (!indirect && after < dt.size() && isIdent(dt[after]))
                        d.storage = wrapper(dt[pos], dt[pos + 2]);
                }
                if (!member && !dt.empty() && dt[0] == "extern" && dt.size() > 2 && dt[1] == "\"" && dt[2] == "\"")
                    d.storage = "CLinkage";
                if (member && !contains(dt, "inline") && !contains(dt, "=") && !contains(dt, "{"))
                    d.toks.clear(); // out of line definition is scanned separately
                for (const auto n : mutableNames(d.toks))
                {
                    if (member)
                        found.pushBack({d.nameLine, za::String{n}});
                    d.names.pushBack(za::String{n}); // judged here: the tokens view this function's text
                }
                // Direct registrations hold worker counters or reset callbacks. Require a review
                // for each. Pointers, references and nested types remain ordinary state.
                if (pos + 4 < dt.size() && dt[pos + 1] == "::" && d.names.size() == 1 && dt[pos + 3] == d.names[0] &&
                    dt[pos + 4] == "{")
                {
                    if (dt[pos] == "jobs" && dt[pos + 2] == "Site")
                        d.storage = "jobs::Site";
                    if (dt[pos] == "mem" && dt[pos + 2] == "ServerCounter")
                        d.storage = "ServerCounter";
                    if (dt[pos] == "mem" && dt[pos + 2] == "Reset")
                        d.storage = "mem::Reset";
                }
                // Engine worker scratch and profiler counters are per-thread, never per player.
                // Keep requiring a review for every name including comma-separated declarations.
                if (pos < dt.size() && dt[pos] == "thread_local")
                    d.storage = "thread_local";
                if (d.storage.empty() && fixtureLines.contains(d.nameLine))
                    d.storage = "TestFixture";
                d.toks.clear();
                result.fileScope.pushBack(ZA_MOVE(d));
            }
            start = i + 1;
        }
        else if (t == ":" && i > 0 &&
                 (toks[i - 1].t == "public" || toks[i - 1].t == "private" || toks[i - 1].t == "protected" ||
                  toks[i - 1].t == "default"))
        {
            start = i + 1;
        }
        else if ((t == "static" || t == "thread_local") && inFunction(stack))
        {
            // Anywhere in a function's body, parentheses included: `if(static bool once = false; !once)`. The
            // declaration's specifiers are the run of them around this one (counted once, at its first).
            za::SizeT j = i;
            while (j > start && has(specifiers, toks[j - 1].t))
            {
                --j;
            }
            bool second = false;
            for (za::SizeT k = j; k < i; ++k)
            {
                second |= toks[k].t == "static" || toks[k].t == "thread_local";
            }
            if (second)
            {
                continue; // the same declaration's second specifier
            }
            bool isConstexpr   = false;
            bool isThreadLocal = false;
            while (j < toks.size() && has(specifiers, toks[j].t))
            {
                isConstexpr |= toks[j].t == "constexpr";
                isThreadLocal |= toks[j].t == "thread_local";
                ++j;
            }
            if (isConstexpr && !isThreadLocal)
            {
                continue;
            }
            const int            ln   = toks[i].line;
            const za::StringView text = static_cast<za::SizeT>(ln - 1) < lines.size() ? lines[ln - 1] : "";
            if (text.find("statics-ok") != npos)
            {
                continue;
            }
            found.pushBack({ln, za::String{trim(text)}});
        }
    }
    return result;
}

za::Vector<fs::path> treeFiles(const fs::path& root)
{
    za::Vector<fs::path> out;
    for (auto& p : listFiles(root, {".cpp", ".hpp", ".h", ".inc", ".c"}, true))
    {
        bool external = false;
        for (const auto& part : p.lexically_relative(root))
        {
            external |= part == "external";
        }
        if (!external)
        {
            out.pushBack(ZA_MOVE(p));
        }
    }
    sortPaths(out);
    return out;
}

} // namespace

za::String stripCode(za::StringView text)
{
    return strip(text);
}

int checkStatics(const Ctx& ctx, const Args& args, Out& out)
{
    const fs::path       root = ctx.tree / "Quake" / "vr";
    za::Vector<fs::path> files;
    if (args.empty())
    {
        files = treeFiles(root);
    }
    for (const auto& a : args)
    {
        std::error_code ec;
        const fs::path  p = fs::absolute(toPath(a), ec).lexically_normal();
        if (fs::is_directory(p, ec))
        {
            for (auto& f : treeFiles(p))
            {
                files.pushBack(ZA_MOVE(f));
            }
        }
        else
        {
            files.pushBack(p);
        }
    }
    za::Vector<za::String> found;
    for (const auto& path : files)
    {
        const auto       rel  = path.lexically_relative(ctx.tree);
        const za::String name = rel.empty() || *rel.begin() == ".." ? genericStr(path) : genericStr(rel);
        for (const auto& f : scan(path).statics)
        {
            found.pushBack(fmt("{}:{}: {}", name, f.line, f.text));
        }
    }
    for (const auto& f : found)
    {
        out.raw(f);
    }
    if (!found.empty())
    {
        out.line(
            "{} function-local static/thread_local that is not constexpr (see docs/vr-port/CODE_STYLE.md, "
            "'Scratch buffers and caches')",
            found.size());
        return 1;
    }
    return 0;
}

// seat_state's "local player" half (seatlocal, docs/vr-port/SPLITSCREEN.md section 40, "The local player"). Splitscreen
// bugs of one class: code meaning "the local player" kept one state for every seat (a knock on the hands, the buzzes
// due) or read one source for every seat (the one sound mix's level for every pad's rumble). Two rules:
//  1. An allowlisted (legacy, unmarked) client file-scope variable whose name looks like a player's own state (a hit, a
//     buzz, a flash, a view effect, his speed or health...) is reviewed one by one:
//     Misc/quakevr/seat_local_reviewed.txt lists each with its verdict (`path|name  why it is shared`); a new one fails
//     until it is moved into a seat or reviewed there.
//  2. A source that is one for every seat although it reads as "the player's" is read only where it is made into each
//     seat's (localSources: the file that owns it); anywhere else fails.
namespace
{
constexpr za::Array<za::StringView, 23> localNameParts =
    {"haptic", "rumble", "impact", "punch", "kick",   "recoil", "flash", "fov",    "wound", "hurt",  "pain",  "damage",
     "parry",  "guard",  "veloc",  "speed", "health", "blend",  "shake", "cshift", "bonus", "torch", "gadget"};

struct LocalSource
{
    za::StringView               token;
    za::StringView               why;
    za::Array<za::StringView, 2> owners; // the files that may read it (its own, and its header)
};
constexpr za::Array<LocalSource, 2> localSources = {{
    {"S_GetLoFreqLevel",
     "the one sound mix's level: S_GetSeatFreqLevels gives each seat's (a pad's rumble)",
     {"Quake/snd_mix.c", "Quake/q_sound.h"}},
    {"S_GetHiFreqLevel",
     "the one sound mix's level: S_GetSeatFreqLevels gives each seat's (a pad's rumble)",
     {"Quake/snd_mix.c", "Quake/q_sound.h"}},
}};

[[nodiscard]] bool looksLocal(za::StringView name)
{
    char            low[256];
    const za::SizeT n = za::min(name.size(), sizeof(low) - 1);
    for (za::SizeT i = 0; i < n; i++)
    {
        const char c = name[i];
        low[i]       = c >= 'A' && c <= 'Z' ? static_cast<char>(c - 'A' + 'a') : c;
    }
    const za::StringView l{low, n};
    for (const auto part : localNameParts)
    {
        if (l.find(part) != npos)
        {
            return true;
        }
    }
    return false;
}

// The problems of the two rules (printed), their count.
int seatLocalReview(const Ctx& ctx, const Set<za::String>& legacy, const za::Vector<fs::path>& files, Out& out)
{
    const fs::path  reviewedPath = ctx.tree / "Misc" / "quakevr" / "seat_local_reviewed.txt";
    Set<za::String> reviewed;
    for (const auto line : splitLines(readText(reviewedPath)))
    {
        const auto l = trim(line);
        if (l.empty() || startsWith(l, "#"))
        {
            continue;
        }
        za::SizeT end = 0;
        while (end < l.size() && l[end] != ' ' && l[end] != '\t')
        {
            ++end;
        }
        reviewed.insert(za::String{l.substrByPosLen(0, end)});
    }
    int problems = 0;
    for (const auto& key : sortedItems(legacy))
    {
        const za::StringView k{key};
        const za::SizeT      bar = k.find('|');
        if (bar != npos && looksLocal(k.substrByPosLen(bar + 1, k.size() - bar - 1)) && !reviewed.contains(key))
        {
            out.raw(
                fmt("{}: looks like a player's own state (a seat's?): move it into the seat (vr_seat.hpp) or give it its "
                    "verdict in Misc/quakevr/seat_local_reviewed.txt",
                    key));
            ++problems;
        }
    }
    for (const auto& path : files)
    {
        const za::String rel  = relPosix(path, ctx.tree);
        const za::String text = stripCode(readText(path));
        for (const auto& src : localSources)
        {
            if (has(src.owners, za::StringView{rel}) || za::StringView{text}.find(src.token) == npos)
            {
                continue;
            }
            out.raw(fmt("{}: reads {}, {}", rel, src.token, src.why));
            ++problems;
        }
    }
    if (problems > 0)
    {
        out.line(
            "seat_state: {} \"local player\" problem(s): each seat's own state in its seat, each seat's own source read "
            "(docs/vr-port/SPLITSCREEN.md section 40)",
            problems);
    }
    return problems;
}
} // namespace

int checkSeatState(const Ctx& ctx, const Args& args, Out& out)
{
    if (has(args, za::StringView{"--accept"}))
    {
        out.line("seat_state: --accept removed, see SPLITSCREEN.md");
        return 1;
    }
    const bool tighten = has(args, za::StringView{"--tighten"});
    // Include gameplay implementations. Generated gview headers describe the VM layout.
    za::Vector<fs::path> files = treeFiles(ctx.tree / "Quake" / "vr");
    const auto           game  = ctx.tree / "Quake" / "game";
    for (auto& p : treeFiles(game))
        if (!startsWith(relPosix(p, game), "gview/"))
            files.pushBack(ZA_MOVE(p));
    constexpr za::Array<za::StringView, 4> vendored = {"lodepng.c", "miniz.c", "strlcat.c", "strlcpy.c"};
    for (auto& p : listFiles(ctx.tree / "Quake", {".c", ".h", ".cpp"}, false))
    {
        const za::String file = genericStr(p.filename());
        if (!has(vendored, za::StringView{file}))
        {
            files.pushBack(ZA_MOVE(p));
        }
    }
    const auto                  dir    = ctx.tree / "Misc" / "quakevr";
    const auto                  frozen = dir / "seat_state_legacy.txt";
    Set<za::String>             legacy, kept;
    Map<za::String, za::String> reviews;
    Map<za::String, long long>  limits;
    const auto                  nativeFile = dir / "native_state.txt";
    const auto                  loadLimits = [&](const fs::path& file)
    {
        const auto baseline = readText(file);
        for (const auto line : splitLines(baseline))
        {
            const auto words = splitWords(line);
            if (words.empty() || startsWith(words[0], "#"))
                continue;
            limits[za::String{words[0]}] = words.size() > 1 ? toInt(words[1]) : 1;
        }
    };
    loadLimits(frozen);
    loadLimits(nativeFile);
    Set<za::String> nativeKept;
    const auto      allow = readText(dir / "seat_state_allowlist.txt");
    for (const auto line : splitLines(allow))
    {
        const auto words = splitWords(line);
        if (words.empty() || startsWith(words[0], "#"))
            continue;
        if (words.size() < 3 || reviews.contains(za::String{words[0]}))
        {
            out.line("seat_state: expected one storage type and rationale for {}", words[0]);
            return 1;
        }
        reviews[za::String{words[0]}] = za::String{words[1]};
    }
    Set<za::String> processModules, clientModules, replicatedMaps;
    const auto      registry = readText(ctx.tree / "Quake" / "vr" / "modules.txt");
    for (const auto line : splitLines(registry))
    {
        const auto words = splitWords(line);
        if (words.size() >= 3 && words[0] == "shared" && words[1] == "process")
            for (za::SizeT i = 2; i < words.size(); ++i)
                processModules.insert(fmt("Quake/{}.cpp", words[i]));
        if (words.size() >= 3 && words[0] == "shared" && words[1] == "replicated")
            for (za::SizeT i = 2; i < words.size(); ++i)
                replicatedMaps.insert(fmt("Quake/{}.cpp", words[i]));
        if (words.size() >= 3 && words[0] == "client")
            for (za::SizeT i = 2; i < words.size(); ++i)
                clientModules.insert(fmt("Quake/{}.cpp", words[i]));
    }
    // Native C has no mem::Process<T>. Only a shared engine unit may
    // own reviewed process state, and each name requires its own rationale.
    Set<za::String> sharedC;
    const auto      engine = readText(ctx.tree / "Quake" / "vr" / "engine_modules.txt");
    for (const auto line : splitLines(engine))
    {
        const auto words = splitWords(line);
        if (!words.empty() && words[0] == "shared")
            for (za::SizeT i = 1; i < words.size(); ++i)
                sharedC.insert(fmt("Quake/{}.c", words[i]));
    }
    const auto reviewedCount = reviews.size();
    int        problems      = 0;
    for (const auto& path : files)
    {
        const auto           rel      = relPosix(path, ctx.tree);
        const bool           gameplay = startsWith(rel, "Quake/game/");
        const bool           native   = endsWith(rel, ".c") && !startsWith(rel, "Quake/vr/") && !gameplay;
        const auto           source   = scan(path, startsWith(rel, "Quake/vr/") || gameplay, gameplay, native);
        Map<za::String, int> counts;
        if (native && !source.statics.empty())
            counts[fmt("{}|@localStatic", rel)] = static_cast<int>(source.statics.size());
        if (gameplay || startsWith(rel, "Quake/vr/"))
            for (const auto& local : source.statics)
            {
                out.line("{}:{}: local static storage: {}", rel, local.line, local.text);
                ++problems;
            }
        for (const auto& d : source.fileScope)
        {
            if (d.storage == "PerSeat")
                continue;
            for (const auto& name : d.names)
            {
                auto key = fmt("{}|{}", rel, name);
                if (d.storage == "Process" && !processModules.contains(rel))
                {
                    out.line("{}:{}: {} requires a shared process module", rel, d.nameLine, key);
                    ++problems;
                    continue;
                }
                if (d.storage == "ReplicatedMap" && !replicatedMaps.contains(rel))
                {
                    out.line("{}:{}: {} requires a shared replicated module", rel, d.nameLine, key);
                    ++problems;
                    continue;
                }
                if ((d.storage == "Device" || d.storage == "ClientScene" || d.storage == "ClientMetrics") &&
                    !clientModules.contains(rel))
                {
                    out.line("{}:{}: {} requires a client module", rel, d.nameLine, key);
                    ++problems;
                    continue;
                }
                if (!d.storage.empty())
                {
                    const auto kind   = d.storage;
                    const auto review = reviews.find(key);
                    if (review == reviews.end() || review->second != kind)
                    {
                        out.line("{}:{}: review {} {} in seat_state_allowlist.txt", rel, d.nameLine, kind, key);
                        ++problems;
                    }
                    else
                        reviews.erase(key);
                    continue;
                }
                if (native && sharedC.contains(rel))
                {
                    const auto review = reviews.find(key);
                    if (review != reviews.end() && review->second == "NativeProcess")
                    {
                        reviews.erase(key);
                        continue;
                    }
                }
                ++counts[key];
            }
        }
        for (const auto& [kind, count] : source.accesses)
            counts[fmt("{}|@{}", rel, kind)] = count;
        for (const auto& [key, count] : counts)
        {
            const auto prior    = fmt("reviewed:{}", key);
            const bool reviewed = limits.contains(prior);
            const auto limit    = limits.find(reviewed ? prior : key);
            if (limit == limits.end() || count > limit->second)
            {
                out.line("{}: {} uses (allowed {}). Use SeatCtx, forEachVisiblePlayer, PerSeat or reviewed SharedWorld.",
                         key,
                         count,
                         limit == limits.end() ? 0 : limit->second);
                ++problems;
                continue;
            }
            auto& destination = native && key.find("|@") != npos ? nativeKept : kept;
            destination.insert(fmt("{} {}", reviewed ? prior : key, count));
            if (!reviewed && key.find("|@") == npos)
                legacy.insert(key);
        }
    }
    for (const auto& [key, kind] : reviews)
    {
        out.line("seat_state: unused {} review for {}", kind, key);
        ++problems;
    }
    if (problems)
        return 1;
    if (seatLocalReview(ctx, legacy, files, out) > 0)
        return 1;
    if (tighten)
    {
        za::String content{
            "# Existing state and ambient access ceilings. Only shrink with qvr_checks seat_state --tighten.\n"};
        for (const auto& k : sortedItems(kept))
        {
            content += k;
            content += "\n";
        }
        writeRaw(frozen, content);
        za::String nativeText{
            "# Native C ambient accesses and local static counts. Only shrink with seat_state --tighten.\n"};
        for (const auto& k : sortedItems(nativeKept))
        {
            nativeText += k;
            nativeText += "\n";
        }
        writeRaw(nativeFile, nativeText);
    }
    out.line("seat_state: {} legacy entries, {} reviewed shared values", kept.size(), reviewedCount);
    return 0;
}

} // namespace qvrc
