"""game_src.py -- reading the game code's C++ (Quake/game) as tokens, not as spacing (docs/vr-port/CODE_STYLE.md,
"Formatting and clang-tidy"). The game files are clang-formatted (Quake/game/.clang-format), so a tool that reads them
must not depend on where the spaces, tabs, alignment or line breaks are:

    tight(s)              s with no whitespace but one space between two word characters (identifiers, numbers): one
                          text for every spacing of the same tokens (`f (a, b)`, `f(a,b)` -> `f(a,b)`; `x   = 1` ->
                          `x=1`); string and character literals and comments are kept as written
    logical_lines(lines)  a function body's physical lines (its comment-only lines left out) -> its statements: a line
                          that ends inside one (a `,`, an open bracket or a binary operator at its end; the next line
                          starting with `?`, `:`, a closing bracket, `.`, `->` or a binary operator) is joined to the
                          next, so a call clang-format wrapped reads as the one line it was
    ns_block(text, name)  the text of a file's `namespace <name> { ... } // namespace <name>` block, or None
"""
import re

_TOKEN = re.compile(r'"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'|//[^\n]*|/\*.*?\*/|[ \t\r\n\f\v]+|\w+|.', re.S)


def _word(c):
    return c.isalnum() or c == "_"


def tight(s):
    out, prev, gap = [], "", False
    for m in _TOKEN.finditer(s):
        t = m.group(0)
        if t[0] in " \t\r\n\f\v":
            gap = True
            continue
        if gap and prev and _word(prev[-1]) and _word(t[0]):
            out.append(" ")
        out.append(t)
        prev, gap = t, False
    return "".join(out)


def code_part(line):
    """The line without its trailing // comment (a // inside a string kept) and the whitespace around it."""
    for m in _TOKEN.finditer(line):
        if m.group(0).startswith("//"):
            return line[:m.start()].strip()
    return line.strip()


_OPEN_END = re.compile(r"(?:[,(\[=+\-*/%&|^<>?]|&&|\|\|)$")
_LABEL = re.compile(r"^(?:case\b.*|default|[A-Za-z_]\w*)\s*:$")
_CONT_START = re.compile(r"^(?:\?|:(?!:)|[)\].,+\-*/%&|^<>=]|&&|\|\||->)")


def _open(code):
    return bool(code) and not code.startswith("#") and (_OPEN_END.search(code) is not None
                                                        or code.endswith(":") and not _LABEL.match(code))


def _joins(prev, s):
    """Whether line s continues the statement prev (its code) is in."""
    if not prev or prev.startswith("#") or s.startswith("#") or prev.endswith((";", "{", "}")):
        return False
    return _open(prev) or _CONT_START.match(s) is not None


def logical_lines(lines):
    out = []
    for line in lines:
        s = line.strip()
        if out and _joins(code_part(out[-1]), s):
            out[-1] = code_part(out[-1]) + " " + s  # (a // comment inside the wrapped statement: left out)
        else:
            out.append(line)
    return out


def ns_block(text, name):
    m = re.search(r"^namespace\s+%s\s*\{" % re.escape(name), text, re.M)
    if not m:
        return None
    e = re.compile(r"^\}\s*//\s*namespace\s+%s\b" % re.escape(name), re.M).search(text, m.end())
    return text[m.start():e.start() if e else len(text)]
