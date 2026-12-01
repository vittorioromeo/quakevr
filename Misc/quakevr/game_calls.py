#!/usr/bin/env python3
"""game_calls.py -- GAME_CPP_IDIOMS.md step 6: the statement-form calls of the game's C++ as typed direct calls.

    python Misc/quakevr/game_calls.py [--dry] [--stats] [--no-calls] [--no-bi] <files or dirs...>

Two rewrites, each only where it proves the behaviour unchanged (the rest is left as it was and counted):

1. A game function called through its table thunk with the VM's parameter stores before it,

       I(OFS_PARM0) = G->self.ofs ();
       F(OFS_PARM1) = 7.0f;
       QCPP_CALL(369563, 2, qct::f);
       x = F(OFS_RETURN);

   becomes `x = qc::f (G->self.ofs (), 7.0f);`: the arguments in the callee's C++ parameter types (the thunk's reads,
   `I`/`F`/`QV(OFS_PARMk)`, name them; a store of the other kind is bit cast: `QF (...)` / `QI (...)`), the return as
   the thunk wrote it. What the thunk did besides the call is dropped: the parameter stores, `vm->xstatement` and
   `vm->argc` (read only by error traces and by builtins, which set their own), and OFS_RETURN's write. So:
   - the stores must be the statements just before the call (QuakeC comments between them are kept, moved before it),
     one per parameter, in order;
   - the arguments' evaluation order: C++ leaves it open, the stores made it left to right. At most one argument may
     have an effect (a call: anything but the pure casts, constructors and math), and then the others read no state
     (`G->`, `->`, `E(`, `F(`/`I(`/`QV(`): they could see what it changed;
   - the return reader: the next statement, exactly one `F`/`I`/`QV(OFS_RETURN)` read in it, and its shape such that
     the call still runs before anything else in it that reads state: `<lhs> = <expr>;` (C++17: the right side first),
     `self.set (&qfields::f, <expr>);` / `Ent (<local>).set (...)`, `if (<expr>)`, where <expr> holds the call and
     otherwise only locals, literals and pure casts;
   - OFS_RETURN is no longer written by the call: every other OFS_RETURN read in the function must have a writer it
     still reads (walking back from it: a thunk call, a builtin, a store to OFS_RETURN) before any converted call. A
     block closed before the read is skipped (a converted call in it fails the read); a label, or leaving a loop's
     body, before a writer is found fails every converted call in the function. A failing call is left as it was.

2. A builtin called bare (`bi::x (args);`, step 5's statement form) whose value the next statement reads from
   OFS_RETURN: the read becomes the call (`self.set (&qfields::v_angle, bi::vectoangles (dir));`), named for the
   reader's kind (`.ofs ()` / `.id ()` / `.num ()` for an int read of an Ent / Str / Fn, `.bits ()` for a float one,
   `QI (...)` for an int read of a float). The wrapper still writes OFS_RETURN, so later readers are unaffected; the
   order rule for the reader statement is 1.'s.

Idempotent: a converted file has nothing left that matches (or only what fails the rules). Proof per batch:
Misc/quakevr/game_idiom_hash.sh (the 5 scenes' state hashes identical to the base) and the build.
"""
import os
import re
import sys
from collections import Counter

ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
GAME = os.path.join(ROOT, "Quake", "game")

# ---- the thunks: qct::<name> -> (parameter read kinds, return kind) ----
THUNK = re.compile(r"^void (\w+) \(\)\n\{\n((?:\t.*\n)*?)\}", re.M)
TH_BODY = [
    (re.compile(r"^\tfloat \*const qg = qcvm->globals;\n\tqc::(\w+) \((.*)\);\n\tQCPP_DONEG\(\);\n$"), "void"),
    (re.compile(r"^\tfloat \*const qg = qcvm->globals;\n\tqc::(\w+) \((.*)\);\n$"), "void"),
    (re.compile(r"^\tfloat \*const qg = qcvm->globals;\n\tF\(OFS_RETURN\) = qc::(\w+) \((.*)\);\n$"), "F"),
    (re.compile(r"^\tfloat \*const qg = qcvm->globals;\n\tI\(OFS_RETURN\) = qc::(\w+) \((.*)\);\n$"), "I"),
    (re.compile(r"^\tfloat \*const qg = qcvm->globals;\n\tconst glm::vec3 r = qc::(\w+) \((.*)\);\n\tQSETV\(OFS_RETURN, r\);\n$"), "V"),
]
# a thunk's argument: F/I/QV(OFS_PARMn), or a typed parameter's `Ent (I(OFS_PARMn))` (game_params.py, step 6)
TH_ARG = re.compile(r"^(?:(F|I|QV)\(OFS_PARM(\d)\)|(?:game::)?(Ent|Str|Fn) \(I\(OFS_PARM(\d)\)\))$")


def load_thunks():
    th = {}
    for dp, dn, fn in os.walk(GAME):
        for f in fn:
            if not f.endswith(".cpp"):
                continue
            t = open(os.path.join(dp, f), encoding="utf-8").read()
            i = t.find("namespace qct\n{")
            if i < 0:
                continue
            j = t.find("} // namespace qct", i)
            for m in THUNK.finditer(t[i:j]):
                name, body = m.group(1), m.group(2)
                for rx, ret in TH_BODY:
                    b = rx.match(body)
                    if b and b.group(1) == name:
                        kinds = []
                        ok = True
                        args = [a.strip() for a in b.group(2).split(",")] if b.group(2).strip() else []
                        for k, a in enumerate(args):
                            am = TH_ARG.match(a)
                            if not am or int(am.group(2) or am.group(4)) != k:
                                ok = False
                                break
                            kinds.append({"F": "F", "I": "I", "QV": "V"}[am.group(1)] if am.group(1)
                                         else "T" + am.group(3))
                        if ok:
                            th[name] = (kinds, ret)
                        break
    return th


def load_bi():
    """game_bi.h: each wrapper's return type (by name; overloads agree)."""
    r = {}
    t = open(os.path.join(GAME, "game_bi.h"), encoding="utf-8").read()
    for m in re.finditer(r"^inline ([\w:]+) (\w+) \(", t, re.M):
        r[m.group(2)] = m.group(1)
    return r


def load_bi_table():
    """game_bi.txt by progs function number: (name, [param types], optional count, variadic)"""
    sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
    import game_bi
    out = {}
    for num, s in game_bi.load_table().items():
        out[num] = (s.name, [p[0] for p in s.params], sum(1 for p in s.params if p[2]), s.varargs)
    return out


BI_TABLE = {}  # --builtins: game_bi.txt by function number (rule 4)
BUILTIN = re.compile(r"^QCPP_BUILTIN\((\d+), (\d+), (\d+)\);$")
BI_KIND = {"float": "F", "vec3": "V", "int": "I", "Ent": "TEnt", "Str": "TStr", "Fn": "TFn"}
ACCS = {"TEnt": ".ofs ()", "TStr": ".id ()", "TFn": ".num ()"}


def typed_of(e):
    """the type of a typed member read (`G->self`, `E(x)->enemy`, `self->target`): TEnt / TStr / TFn, or None"""
    sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
    import game_types_explicit as gte
    if not re.match(r"^(?:G|E\(\w+\)|\w+)->\w+$", e):
        return None
    t = gte.lhs_type(e)
    return {"game::Ent": "TEnt", "game::Str": "TStr", "game::Fn": "TFn"}.get(t)


def bi_arg(store_kind, param_kind, e):
    """a builtin's argument in its wrapper parameter's type, from the store that wrote its slot (bit-preserving)"""
    if param_kind in ("F", "V", "I"):
        if store_kind == "I" and typed_of(e):
            return None  # (a typed value stored through I: its own kind decides; left)
        return arg_expr(store_kind, param_kind, e)
    # a typed parameter
    short = param_kind[1:]
    if store_kind == "I":
        if typed_of(e) == param_kind:
            return e
        if e.endswith(ACCS[param_kind]) and typed_of(e[: -len(ACCS[param_kind])].rstrip()) == param_kind:
            return e[: -len(ACCS[param_kind])].rstrip()
        if typed_of(e):
            return None
        return "%s (%s)" % (short, e)
    if store_kind == "F":
        if e.endswith(".bits ()") and typed_of(e[: -len(".bits ()")]) == param_kind:
            return e[: -len(".bits ()")]
        return "%s (QI (%s))" % (short, e)
    return None


def take_stores(out, n):
    """the n parameter stores just before the call in out (comments between them allowed): (args, taken) or None"""
    args = [None] * n
    k = len(out) - 1
    taken = 0
    want = n - 1
    while want >= 0 and k >= 0:
        p = out[k]
        if p.kind == "comment" and p.text.startswith("//"):
            k -= 1
            continue
        sm = STORE.match(p.text) if p.kind == "code" else None
        vm = STOREV.match(p.text) if p.kind == "code" and not sm else None
        if sm and int(sm.group(2)) == want:
            args[want] = (sm.group(1), sm.group(3))
        elif vm and int(vm.group(1)) == want:
            args[want] = ("V", vm.group(2))
        else:
            break
        taken = len(out) - k
        want -= 1
        k -= 1
    if want >= 0:
        return None
    return args, taken


# ---- statements ----
def code_part(line):
    """The line without a trailing // comment (strings and chars skipped), and its paren balance."""
    out = []
    depth = 0
    i = 0
    n = len(line)
    while i < n:
        c = line[i]
        if c == '"' or c == "'":
            q = c
            j = i + 1
            while j < n and line[j] != q:
                j += 2 if line[j] == "\\" else 1
            out.append(line[i : j + 1])
            i = j + 1
            continue
        if c == "/" and i + 1 < n and line[i + 1] == "/":
            break
        if c == "(":
            depth += 1
        elif c == ")":
            depth -= 1
        out.append(c)
        i += 1
    return "".join(out).rstrip(), depth


HEADS = re.compile(r"^(if|while|for|switch|else if|else|do)\b")
LABEL = re.compile(r"^(?:\w+|case .*|default):$")


class Stmt:
    __slots__ = ("lines", "text", "indent", "kind", "conv", "orig")

    def __init__(self, lines, text, indent, kind):
        self.lines = lines
        self.text = text
        self.indent = indent
        self.kind = kind
        self.conv = None
        self.orig = None


def split(lines):
    st = []
    i = 0
    n = len(lines)
    while i < n:
        l = lines[i]
        s = l.strip()
        ind = l[: len(l) - len(l.lstrip())]
        if not s:
            st.append(Stmt([l], "", ind, "blank"))
            i += 1
            continue
        if s.startswith("//") or s.startswith("#"):
            st.append(Stmt([l], s, ind, "comment"))
            i += 1
            continue
        if s in ("{", "}", "};") or s.startswith("} //") or LABEL.match(s):
            st.append(Stmt([l], s, ind, "brace" if s[0] in "{}" else "label"))
            i += 1
            continue
        acc = []
        depth = 0
        j = i
        while j < n:
            c, d = code_part(lines[j])
            depth += d
            acc.append(c.strip())
            j += 1
            if depth <= 0:
                cs = c.strip()
                if cs.endswith((";", "{", "}")) or HEADS.match(acc[0]) or cs.endswith(")") and not acc[0].startswith(("F(", "I(", "QSETV(", "bi::", "qc::")):
                    break
        text = " ".join(a for a in acc if a)
        st.append(Stmt(lines[i:j], text, ind, "code"))
        i = j
    return st


STORE = re.compile(r"^(F|I)\(OFS_PARM(\d)\) = (.*);$")
STOREV = re.compile(r"^QSETV\(OFS_PARM(\d), (.*)\);$")
CALL = re.compile(r"^QCPP_CALL\((\d+), (\d+), qct::(\w+)\);$")
BICALL = re.compile(r"^bi::(\w+) \((.*)\);$")
READER = re.compile(r"(?:(?:game::)?(Ent|Str|Fn) \(I\(OFS_RETURN\)\))|(?:\b(F|I|QV)\(OFS_RETURN\))")
ANYRET = re.compile(r"OFS_RETURN")
RET_STORE = re.compile(r"^(?:(?:F|I)\(OFS_RETURN\) = |QSETV\(OFS_RETURN, )(.*?)\)?;$")
PURE_CALLS = {"F", "I", "QV", "QF", "QI", "QSTR", "QSTRS", "E", "Ent", "Str", "Fn", "float", "int", "vec3", "if",
              "ofs", "id", "num", "bits", "truthy", "sizeof", "vlen", "normalize", "fabs", "floor", "ceil", "rint",
              "qdot", "while", "switch", "return"}
CALLRX = re.compile(r"([\w:]+)\s*\(")
STATE = re.compile(r"->|\bE\(|\b(?:F|I|QV)\(")


def impure(e):
    for m in CALLRX.finditer(e):
        w = m.group(1)
        if w.startswith("qbi::") and w != "qbi::random":
            continue
        if w.split("::")[-1] in PURE_CALLS and not w.startswith(("qc::", "bi::", "qct::")):
            continue
        return True
    return False


def balanced(e):
    d = 0
    for c in e:
        d += c == "("
        d -= c == ")"
        if d < 0:
            return False
    return d == 0


def bal_ok(s):
    return balanced(re.sub(r'"(?:[^"\\]|\\.)*"', '""', s))


# value builtins that change no game state but the RNG and tempstrings: a read of a global or a field beside their
# call in the reader statement sees the same value before or after it
BI_STATELESS = {"pointcontents", "vlen", "vectoyaw", "vectoangles", "random", "find", "cvar", "ftos", "vtos", "etos",
                "fabs", "rint", "floor", "ceil", "stof", "nextent", "strlen", "checkbottom", "infokey", "stov",
                "strcat", "substring", "strzone", "sqrt", "sin", "cos", "pow", "min", "max", "bound", "ftoi", "itof",
                "vectoangles2", "normalize", "crandom", "sprintf", "@pure"}


def reader_shell(text, callee):
    """The reader statement with its single OFS_RETURN read: (prefix, read kind, suffix) when the call may take the
    read's place (1.'s order rule), else None. callee: "qc" or the builtin's name."""
    ms = list(READER.finditer(text))
    if len(ms) != 1 or len(ANYRET.findall(text)) != 1:
        return None
    m = ms[0]
    rk = ("T" + m.group(1)) if m.group(1) else m.group(2)
    pre, suf = text[: m.start()], text[m.end() :]
    rest = pre + "@" + suf
    is_bi = callee != "qc"
    # the shell
    sm = re.match(r"^(self|Ent \(\w+\)|Ent \(G->self\)|game::self \(\))\.set \(&qfields::\w+, (.*)\);$", rest)
    if sm:
        if sm.group(1) in ("Ent (G->self)", "game::self ()") and not is_bi:
            return None
        expr = sm.group(2)
    else:
        sm = (re.match(r"^if \((.*)\)$", rest) or re.match(r"^QSETV\((?:OFS_PARM\d|\w+), (.*)\);$", rest)
              or re.match(r"^return (.*);$", rest) or re.match(r"^(?:bi|qc)::\w+ ?\((.*)\);$", rest))
        if sm:
            expr = sm.group(1)
        else:
            sm = re.match(r"^([\w>\-\.\[\]]+|E\(\w+\)->\w+|E\(G->\w+\)->\w+|(?:F|I)\(OFS_PARM\d\)) = (.*);$", rest)
            if not sm or impure(sm.group(1)):
                return None
            expr = sm.group(2)
    # a call around the read runs after all its arguments: only the arguments beside the read need the rule
    while expr.count("@") == 1 and is_primary(expr) and "(" in expr and expr.endswith(")"):
        inner = expr[expr.find("(") + 1 : -1]
        if "@" not in inner:
            break
        expr = inner
    if expr.count("@") != 1 or impure(expr.replace("@", "0")):
        return None
    if STATE.search(expr.replace("@", "0")) and not (is_bi and callee in BI_STATELESS):
        return None
    if not bal_ok(expr):
        return None
    return pre, rk, suf


def ret_expr(call, ret, rk):
    """The call as the reader read it (ret: the callee's kind F/I/V or a bi type)."""
    if ret in ("F", "float"):
        return {"F": call, "I": "QI (%s)" % call}.get(rk)
    if ret == "I":
        return {"I": call, "F": "QF (%s)" % call, "TEnt": "game::Ent (%s)" % call, "TStr": "game::Str (%s)" % call,
                "TFn": "game::Fn (%s)" % call}.get(rk)
    if ret in ("V", "glm::vec3"):
        return {"QV": call, "F": "(%s).x" % call}.get(rk)
    if ret in ("Ent", "Str", "Fn"):
        if rk == "T" + ret:
            return call
        return {"I": "%s.%s ()" % (call, {"Ent": "ofs", "Str": "id", "Fn": "num"}[ret]), "F": "%s.bits ()" % call}.get(rk)
    if ret == "int":
        return {"I": call, "F": "QF (%s)" % call}.get(rk)
    return None


def arg_expr(store_kind, param_kind, e):
    if param_kind in ("TEnt", "TStr", "TFn"):
        return bi_arg(store_kind, param_kind, e)
    if store_kind == param_kind:
        return e
    if store_kind == "I" and param_kind == "F":
        return "QF (%s)" % e
    if store_kind == "F" and param_kind == "I":
        return "QI (%s)" % e
    return None


def is_writer(s, bi):
    t = s.text
    if "QCPP_CALL(" in t or "QCPP_BUILTIN(" in t or "QCALLD" in t or "QCPP_CALLD" in t or "qct::" in t:
        return True
    if re.match(r"^(?:F|I)\(OFS_RETURN\) = |^QSETV\(OFS_RETURN, ", t):
        return True
    for m in re.finditer(r"\bbi::(\w+) \(", t):
        if bi.get(m.group(1), "void") != "void":
            return True
    return False


def is_reader(s):
    t = s.text
    if "OFS_RETURN" not in t:
        return False
    m = re.match(r"^(?:(?:F|I)\(OFS_RETURN\) = (.*);|QSETV\(OFS_RETURN, (.*)\);)$", t)
    if m:
        return "OFS_RETURN" in (m.group(1) or m.group(2) or "")
    return True


def check_function(body, bi):
    """The converted statements whose dropped OFS_RETURN write a later read still needed (indices into body)."""
    bad = set()
    convs = [k for k, s in enumerate(body) if s.conv == "call"]
    if not convs:
        return bad
    for r, s in enumerate(body):
        if not is_reader(s) or s.conv:
            continue
        k = r - 1
        depth = 0  # >0: inside a block closed before the read (skipped)
        while k >= 0:
            p = body[k]
            if p.kind == "label":
                return set(convs)
            if p.kind == "brace" and p.text.startswith("}"):
                depth += 1
            elif p.kind == "brace" and p.text == "{":
                if depth:
                    depth -= 1
                else:
                    # leaving the read's own block: a loop's body may be re-entered from below
                    h = k - 1
                    while h >= 0 and body[h].kind in ("comment", "blank"):
                        h -= 1
                    if h >= 0 and re.match(r"^(while|for|do)\b", body[h].text):
                        return set(convs)
            elif p.conv == "call":
                bad.add(k)
                if not depth:
                    break
            elif not depth and p.kind == "code" and not HEADS.match(p.text) and is_writer(p, bi):
                break
            k -= 1
    return bad


def functions(st):
    """(start, end) statement index ranges of the col-0 { ... } bodies."""
    out = []
    i = 0
    while i < len(st):
        s = st[i]
        h = i - 1
        while h >= 0 and st[h].kind in ("blank", "comment"):
            h -= 1
        head = st[h].text if h >= 0 else ""
        if s.kind == "brace" and s.lines[0].startswith("{") and head.endswith(")") and not head.startswith(
                ("namespace", "struct", "enum", "class")):
            j = i + 1
            while j < len(st) and not (st[j].kind == "brace" and st[j].lines[0].startswith("}")):
                j += 1
            out.append((i + 1, j))
            i = j
        i += 1
    return out


RET_TEMP = re.compile(r"^(?:(F|I)\(OFS_RETURN\) = (.*);|(QSETV)\(OFS_RETURN, (.*)\);)$")
# an expression that needs no parentheses where the read stood: a name, a number, or one call / cast spanning it
PRIMARY = re.compile(r"^(?:[\w:.]+|-?[0-9.]+f?|[\w:]+ ?\(.*\))$")


def is_primary(e):
    if not PRIMARY.match(e):
        return False
    k = e.find("(")
    if k < 0:
        return True
    s = re.sub(r'"(?:[^"\\]|\\.)*"', lambda m: '"' + "x" * (len(m.group(0)) - 2) + '"', e)
    d = 0
    for p in range(k, len(s)):
        d += s[p] == "("
        d -= s[p] == ")"
        if d == 0:
            return p == len(s) - 1
    return False


def convert_body(body, th, bi, banned, stats, do_calls, do_bi, do_temps=True):
    """One pass over a function's statements: the new list (converted statements marked)."""
    out = []
    i = 0
    while i < len(body):
        s = body[i]
        m = CALL.match(s.text) if s.kind == "code" and do_calls else None
        b = BICALL.match(s.text) if s.kind == "code" and do_bi and not m else None
        if b and not bal_ok(b.group(2)):
            b = None
        r = RET_TEMP.match(s.text) if s.kind == "code" and do_temps and not m and not b else None
        if r and id(s) not in banned and "OFS_RETURN" not in (r.group(2) or r.group(4)) and bal_ok(r.group(2) or r.group(4)):
            # 3. OFS_RETURN as a temporary: `F(OFS_RETURN) = <e>;` read by the next statement only
            e = r.group(2) or r.group(4)
            j = i + 1
            pend = []
            while j < len(body) and body[j].kind == "comment":
                pend.append(body[j])
                j += 1
            rs = None
            if j < len(body) and body[j].kind == "code":
                rs = reader_shell(body[j].text, "qc" if impure(e) else "@pure")
            ex = ret_expr(e if is_primary(e) else "(%s)" % e,
                          {"F": "F", "I": "I", "QSETV": "V"}[r.group(1) or r.group(3)], rs[1]) if rs else None
            if ex:
                ns = Stmt(None, rs[0] + ex + rs[2], body[j].indent, "code")
                ns.conv = "call"
                ns.orig = (id(s),)
                out.extend(pend)
                out.append(ns)
                stats["ret_temp"] += 1
                i = j + 1
                continue
            stats["ret_temp_kept"] += 1
        elif r:
            stats["ret_temp_kept"] += 1
        q = BUILTIN.match(s.text) if s.kind == "code" and BI_TABLE and not m and not b and not r else None
        if q:
            # 4. a builtin's statement call: its stores and QCPP_BUILTIN -> `bi::name (args);` (the wrapper stores the
            # same bits in the same slots, sets argc and calls the same function: OFS_RETURN is still written, so the
            # reader rule is 2.'s, nothing for check_function)
            n, num = int(q.group(2)), int(q.group(3))
            sig = BI_TABLE.get(num)
            got = take_stores(out, n) if sig else None
            ae = None
            if got:
                name, ptypes, nopt, varargs = sig
                if (n <= len(ptypes) and n >= len(ptypes) - nopt) or (varargs and n >= len(ptypes)):
                    ae = []
                    for kk in range(n):
                        sk, e = got[0][kk]
                        pk = BI_KIND.get(ptypes[kk]) if kk < len(ptypes) else sk
                        a = bi_arg(sk, pk, e) if pk else None
                        if a is None or not bal_ok(a):
                            ae = None
                            break
                        ae.append(a)
            if ae is not None:
                imp = [impure(a) for a in ae]
                if sum(imp) > 1 or (sum(imp) == 1 and any(STATE.search(a) for a, x in zip(ae, imp) if not x)):
                    ae = None
                    stats["builtin_arg_order"] += 1
            if ae is None:
                stats["builtin_kept"] += 1
                out.append(s)
                i += 1
                continue
            first = len(out) - got[1]
            kept = [p for p in out[first:] if p.kind == "comment"]
            del out[first:]
            out.extend(kept)
            # the call's own trailing comment (`// precache_model`) names the builtin: the call says it now
            ns = Stmt(None, "bi::%s (%s);" % (sig[0], ", ".join(ae)), s.indent, "code")
            ns.conv = "bi"
            out.append(ns)
            stats["builtin"] += 1
            i += 1
            continue
        if m:
            key = id(s)
            name, n = m.group(3), int(m.group(2))
            t = th.get(name)
            if key in banned:
                stats["call_kept_ofs_return"] += 1
                out.append(s)
                i += 1
                continue
            if not t or len(t[0]) != n:
                stats["call_no_thunk"] += 1
                out.append(s)
                i += 1
                continue
            kinds, ret = t
            # the stores before it (in out: already converted statements count as what they are now)
            args = [None] * n
            comments = []
            k = len(out) - 1
            taken = 0
            want = n - 1
            while want >= 0 and k >= 0:
                p = out[k]
                if p.kind == "comment" and p.text.startswith("//"):
                    comments.insert(0, p)
                    k -= 1
                    continue
                sm = STORE.match(p.text) if p.kind == "code" else None
                vm = STOREV.match(p.text) if p.kind == "code" and not sm else None
                if sm and int(sm.group(2)) == want:
                    args[want] = (sm.group(1), sm.group(3))
                elif vm and int(vm.group(1)) == want:
                    args[want] = ("V", vm.group(2))
                else:
                    break
                taken = len(out) - k
                want -= 1
                k -= 1
            if want >= 0:
                stats["call_stores_not_adjacent"] += 1
                out.append(s)
                i += 1
                continue
            # trailing comments after the last store and before the call stay where they are
            ae = []
            for kk in range(n):
                a = arg_expr(args[kk][0], kinds[kk], args[kk][1])
                if a is None or not bal_ok(a):
                    ae = None
                    break
                ae.append(a)
            if ae is None:
                stats["call_kind_mismatch"] += 1
                out.append(s)
                i += 1
                continue
            imp = [impure(a) for a in ae]
            if sum(imp) > 1 or (sum(imp) == 1 and any(STATE.search(a) for a, x in zip(ae, imp) if not x)):
                stats["call_arg_order"] += 1
                out.append(s)
                i += 1
                continue
            call = "qc::%s (%s)" % (name, ", ".join(ae))
            # drop the stores (keep the comments between them, in order)
            first = len(out) - taken
            kept = [p for p in out[first:] if p.kind == "comment"]
            del out[first:]
            out.extend(kept)
            # the reader
            j = i + 1
            pend = []
            while j < len(body) and body[j].kind in ("comment",):
                pend.append(body[j])
                j += 1
            new = None
            if ret != "void" and j < len(body) and body[j].kind == "code":
                rs = reader_shell(body[j].text, "qc")
                if rs:
                    e = ret_expr(call, ret, rs[1])
                    if e:
                        new = Stmt(None, rs[0] + e + rs[2], body[j].indent, "code")
            if new:
                out.extend(pend)
                new.conv = "call"
                new.orig = (s, body[j], kept, first)
                out.append(new)
                stats["call_with_return"] += 1
                i = j + 1
            else:
                ns = Stmt(None, call + ";", s.indent, "code")
                ns.conv = "call"
                ns.orig = (s, None, kept, first)
                out.append(ns)
                stats["call"] += 1
                i += 1
            ns_ = out[-1]
            ns_.orig = ns_.orig + (args, id(s))
            continue
        if b:
            ret = bi.get(b.group(1), "void")
            j = i + 1
            pend = []
            while j < len(body) and body[j].kind == "comment":
                pend.append(body[j])
                j += 1
            if ret != "void" and j < len(body) and body[j].kind == "code" and "OFS_RETURN" in body[j].text:
                rs = reader_shell(body[j].text, b.group(1))
                e = ret_expr(s.text[:-1], ret, rs[1]) if rs else None
                if e:
                    ns = Stmt(None, rs[0] + e + rs[2], body[j].indent, "code")
                    ns.conv = "bi"
                    out.extend(pend)
                    out.append(ns)
                    stats["bi_reader"] += 1
                    i = j + 1
                    continue
                stats["bi_reader_kept"] += 1
        out.append(s)
        i += 1
    return out


def render(st):
    out = []
    for s in st:
        if s.lines is None:
            out.append(s.indent + s.text)
        else:
            out.extend(s.lines)
    return out


# a function in the translation's frame mode whose locals alias the parameter or return globals
# (`constexpr int l_return = 1;`) or that reads them by number (`F(4)`, `qg[...]`): the rules can't follow those
FRAME_MODE = re.compile(r"constexpr int l_\w+ = (?:[0-9]|1[0-9]|2[0-7]);|\b(?:F|I|QV|V)\((?:[0-9]|1[0-9]|2[0-7])\)|qg\[")


def process(path, th, bi, stats, dry, do_calls, do_bi):
    src = open(path, encoding="utf-8", newline="").read()
    nl = "\r\n" if "\r\n" in src else "\n"
    lines = src.split(nl)
    st = split(lines)
    res = []
    last = 0
    changed = False
    for a, e in functions(st):
        res.extend(st[last:a])
        body = st[a:e]
        banned = set()
        if any(FRAME_MODE.search(s.text) for s in body):
            stats["func_frame_mode_skipped"] += 1
            res.extend(body)
            last = e
            continue
        while True:
            fst = Counter()
            new = convert_body(body, th, bi, banned, fst, do_calls, do_bi)
            bad = check_function(new, bi)
            if not bad:
                break
            for k in bad:
                banned.add(new[k].orig[-1])
        stats.update(fst)
        if any(s.conv for s in new):
            changed = True
        res.extend(new)
        last = e
    res.extend(st[last:])
    if changed and not dry:
        open(path, "w", encoding="utf-8", newline="").write(nl.join(render(res)))
    return changed


def main():
    args = sys.argv[1:]
    dry = "--dry" in args
    do_calls = "--no-calls" not in args
    do_bi = "--no-bi" not in args
    files = []
    for a in args:
        if a.startswith("--"):
            continue
        if os.path.isdir(a):
            for dp, dn, fn in os.walk(a):
                files += [os.path.join(dp, f) for f in fn if f.endswith(".cpp")]
        else:
            files.append(a)
    th = load_thunks()
    bi = load_bi()
    if "--builtins" in args:
        BI_TABLE.update(load_bi_table())
    stats = Counter()
    nch = 0
    for f in sorted(files):
        if os.path.basename(f) in ("game_table.cpp", "game_defs.cpp", "game_frames.cpp"):
            continue
        if process(f, th, bi, stats, dry, do_calls, do_bi):
            nch += 1
    print("game_calls: %d files %s, %d thunks" % (nch, "would change" if dry else "changed", len(th)))
    for k in sorted(stats):
        print("  %-28s %d" % (k, stats[k]))


if __name__ == "__main__":
    main()
