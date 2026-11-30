"""zancle_builtins.py (zanclelib, 2026-11-30): C++ files' libc math/string calls and <stdint.h>/<float.h> names ->
Zancle's builtin macros and types, the libc includes dropped where nothing else of theirs is used (BUILD_SPEED.md,
"Zancle builtins").

usage:
  zancle_builtins.py probe  <filelist>             unsuffixed math calls -> ZLP_<name>( and the probe header on line 1
  (then build with deprecations as warnings: QVR_CCACHE=0 _CL_=/clang:-Wno-error=deprecated-declarations build.sh;
   the link fails, the compile's warnings are what counts; copy build.log aside)
  zancle_builtins.py apply  <buildlog|-> <filelist> resolves the probes from the warnings (float -> ZA_MATH_XF, double
                                                   or integer -> ZA_MATH_X; unresolved: back to the libc name, listed
                                                   in <filelist>.report.txt), then the exact conversions and includes
  zancle_builtins.py includes - <filelist>         adds the Zancle header of every ZA_ macro the files call
  zancle_builtins.py unprobe <filelist>            undoes a probe
Absolute paths only (filelist: one absolute path per line).
"""
import collections
import os
import re

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))).replace('\\', '/')
import sys

MATH1 = "sqrt cbrt sin cos tan asin acos atan exp exp2 log log2 log10 floor ceil trunc round lround llround fabs rint cosh tanh".split()
MATH2 = "atan2 pow hypot fmod fmin fmax copysign remainder nextafter".split()
MATH = MATH1 + MATH2
MATHHDR = {n: n[0].upper() + n[1:] for n in MATH}
STR = {"strcmp": "Strcmp", "strncmp": "Strncmp", "strlen": "Strlen", "strstr": "Strstr", "strncpy": "Strncpy",
       "memcpy": "Memcpy", "memset": "Memset", "memcmp": "Memcmp", "memmove": "Memmove", "memchr": "Memchr",
       "strchr": "Strchr", "strrchr": "Strrchr", "strcspn": "Strcspn", "strspn": "Strspn", "strcpy": "Strcpy",
       "strpbrk": "Strpbrk", "strnlen": "Strnlen", "strdup": "Strdup", "wcsncmp": "Wcsncmp"}
FLT = {"FLT_MAX": "ZA_FLOAT_MAX", "FLT_MIN": "ZA_FLOAT_MIN", "FLT_EPSILON": "ZA_FLOAT_EPSILON",
       "FLT_TRUE_MIN": "ZA_FLOAT_TRUE_MIN", "FLT_MANT_DIG": "ZA_FLOAT_MANT_DIG", "DBL_MAX": "ZA_DOUBLE_MAX",
       "DBL_MIN": "ZA_DOUBLE_MIN", "DBL_EPSILON": "ZA_DOUBLE_EPSILON", "DBL_TRUE_MIN": "ZA_DOUBLE_TRUE_MIN",
       "DBL_MANT_DIG": "ZA_DOUBLE_MANT_DIG"}
FORCE = False
PROBE_INC = '#include "' + ROOT + '/Misc/quakevr/includes/zancle_builtins_probe.hpp" // ZLPROBE\n'
PROBE_INC_RX = re.compile(r'^#include "[^"]*_probe\.hpp" // ZLPROBE\r?\n')

MATH_LEFT = re.compile(r'(?<![\w.>:])(?:std::|::)?(?:' + '|'.join(
    sorted([m + s for m in MATH for s in ("", "f", "l")] + "isnan isinf isfinite signbit fpclassify modf modff nan nanf frexp ldexp sinh tanh asinh acosh atanh expm1 log1p erf erfc tgamma lgamma ilogb scalbn nearbyint lrint llrint fdim fma remquo sinhf tanhf".split(), key=len, reverse=True))
    + r')\s*\(|\b(?:HUGE_VALF?|INFINITY|NAN|M_PI\w*|M_E|M_SQRT\w*|M_LN\w*|M_LOG\w*|FP_\w+|MATH_ERR\w*)\b')
STR_LEFT = re.compile(r'(?<![\w.>:])(?:std::|::)?(?:strchr|strrchr|strcspn|strspn|strcpy|strcat|strncat|strpbrk|strtok|strtok_r|strtok_s|strerror|strerror_s|strcoll|strxfrm|strnlen|strdup|_strdup|_?stricmp|_?strnicmp|strcasecmp|strncasecmp|memccpy|strlcpy|strlcat|strsep|strcpy_s|strncpy_s|strcat_s|memcpy_s|memmove_s|wcs\w*|_wcs\w*|_mem\w*|_str\w*)\s*\(')
INT_LEFT = re.compile(r'\b(?:std::)?(?:u?intptr_t|u?intmax_t|u?int_(?:least|fast)\d+_t|U?INT(?:8|16|32|64|PTR|MAX)_(?:MAX|MIN|C)|SIZE_MAX|PTRDIFF_(?:MAX|MIN)|WCHAR_\w+)\b')
FLT_LEFT = re.compile(r'\b(?:FLT|DBL|LDBL|DECIMAL)_\w+\b')

INC_RE = re.compile(r'^[ \t]*#[ \t]*include[ \t]*[<"]([^>"]+)[>"].*$', re.M)


def code_mask(t):
    """True where t[i] is code (not a comment, string or char literal)."""
    n = len(t)
    m = bytearray(b'\x01') * n
    i = 0
    while i < n:
        c = t[i]
        if c == '/' and i + 1 < n and t[i + 1] == '/':
            j = t.find('\n', i)
            j = n if j < 0 else j
            m[i:j] = b'\x00' * (j - i)
            i = j
        elif c == '/' and i + 1 < n and t[i + 1] == '*':
            j = t.find('*/', i + 2)
            j = n if j < 0 else j + 2
            m[i:j] = b'\x00' * (j - i)
            i = j
        elif c == '"':
            # raw string?
            k = i - 1
            while k >= 0 and (t[k].isalnum() or t[k] == '_'):
                k -= 1
            prefix = t[k + 1:i]
            if prefix.endswith('R') and prefix in ('R', 'u8R', 'uR', 'UR', 'LR'):
                p = t.find('(', i)
                delim = t[i + 1:p]
                end = t.find(')' + delim + '"', p)
                j = n if end < 0 else end + len(delim) + 2
            else:
                j = i + 1
                while j < n and t[j] != '"':
                    if t[j] == '\\':
                        j += 1
                    elif t[j] == '\n':
                        break
                    j += 1
                j += 1
            m[i:j] = b'\x00' * (j - i)
            i = j
        elif c == "'":
            k = i - 1
            while k >= 0 and (t[k].isalnum() or t[k] in '_.'):
                k -= 1
            tok = t[k + 1:i]
            if tok and tok[0].isdigit():
                i += 1  # digit separator
                continue
            j = i + 1
            while j < n and t[j] != "'":
                if t[j] == '\\':
                    j += 1
                elif t[j] == '\n':
                    break
                j += 1
            j += 1
            m[i:j] = b'\x00' * (j - i)
            i = j
        else:
            i += 1
    return m


def finditer_code(rx, t, m):
    for x in rx.finditer(t):
        if m[x.start()]:
            yield x


def read(p):
    with open(p, encoding='utf-8', newline='') as f:
        return f.read()


def write(p, t):
    with open(p, 'w', encoding='utf-8', newline='') as f:
        f.write(t)


def nl_of(t):
    return '\r\n' if '\r\n' in t else '\n'


PROBE_RX = re.compile(r'(?<![\w.>:])(?:std::|::)?(' + '|'.join(sorted(MATH, key=len, reverse=True)) + r')(\s*\()')


def probe(paths):
    total = 0
    for p in paths:
        t = read(p)
        if 'ZLPROBE' in t:
            continue
        m = code_mask(t)
        out, last, cnt = [], 0, 0
        for x in finditer_code(PROBE_RX, t, m):
            # skip a definition/declaration: preceded by a type word
            before = t[max(0, x.start() - 40):x.start()]
            if re.search(r'\b(?:float|double|int|long|auto|inline|static|constexpr|void|bool|char)\s*[*&]?\s*$', before):
                continue
            out.append(t[last:x.start()])
            out.append('ZLP_' + x.group(1) + x.group(2))
            last = x.end()
            cnt += 1
        if not cnt:
            continue
        out.append(t[last:])
        write(p, PROBE_INC.replace('\n', nl_of(t)) + ''.join(out))
        total += cnt
        print(f"probe {cnt:4d} {p}")
    print("probed calls:", total)


def unprobe_text(t):
    t = PROBE_INC_RX.sub('', t)
    return re.sub(r'\bZLP_(\w+)', r'\1', t)


WARN_RX = re.compile(r'^\s*(.+?)\((\d+),(\d+)\)\s*:\s*warning\s*:.*?ZLP_(\w+).*?is deprecated: ZLP ([FDL])')


def load_probes(log):
    res = collections.defaultdict(set)
    with open(log, encoding='utf-8', errors='replace') as f:
        for line in f:
            w = WARN_RX.match(line)
            if w:
                path = os.path.normcase(os.path.abspath(os.path.join(ROOT + "/Windows/VisualStudio", w.group(1).strip())))
                res[(path, int(w.group(2)))].add((int(w.group(3)), w.group(4), w.group(5)))
    return res


def line_starts(t):
    s = [0]
    for i, c in enumerate(t):
        if c == '\n':
            s.append(i + 1)
    return s


def resolve_probes(p, t, probes, rep):
    """t is the probed text (line 1 = the probe include). Returns text with ZLP_ calls resolved or reverted."""
    key = os.path.normcase(os.path.abspath(p))
    ls = line_starts(t)
    occ = collections.defaultdict(list)
    for x in re.finditer(r'\bZLP_(\w+)\(', t):
        ln = next_line(ls, x.start())
        occ[ln].append(x)
    repl = {}
    for ln, xs in occ.items():
        ws = sorted(probes.get((key, ln), set()))
        # exact column match first (clang columns are 1-based bytes)
        bycol = collections.defaultdict(set)
        for col, name, ty in ws:
            bycol[col].add((name, ty))
        cols_ok = True
        for x in xs:
            col = x.start() - ls[ln - 1] + 1
            got = {ty for name, ty in bycol.get(col, ()) if name == x.group(1)}
            if len(got) == 1:
                repl[x.start()] = got.pop()
            else:
                cols_ok = False
        if not cols_ok:
            # fall back: same names in the same order, one type each
            names = [x.group(1) for x in xs]
            seen = collections.OrderedDict()
            for col, name, ty in ws:
                seen.setdefault(col, set()).add((name, ty))
            seq = [s for _, s in sorted(seen.items())]
            if len(seq) == len(xs) and all(len(s) == 1 and next(iter(s))[0] == nm for s, nm in zip(seq, names)):
                for x, s in zip(xs, seq):
                    repl[x.start()] = next(iter(s))[1]
    out, last = [], 0
    for x in re.finditer(r'\bZLP_(\w+)\(', t):
        out.append(t[last:x.start()])
        ty = repl.get(x.start())
        name = x.group(1)
        if ty == 'F':
            out.append('ZA_MATH_' + name.upper() + 'F(')
            rep['math_resolved'][name + ' float'] += 1
        elif ty == 'D':
            out.append('ZA_MATH_' + name.upper() + '(')
            rep['math_resolved'][name + ' double'] += 1
        elif ty == 'L':
            out.append('ZA_MATH_' + name.upper() + 'L(')
            rep['math_resolved'][name + ' long double'] += 1
        else:
            out.append(name + '(')
            rep['unresolved'].append(f"{p}:{next_line(ls, x.start()) - 1}: {name}")
        last = x.end()
    out.append(t[last:])
    t = ''.join(out)
    return PROBE_INC_RX.sub('', t)


def next_line(ls, pos):
    lo, hi = 0, len(ls)
    while lo + 1 < hi:
        mid = (lo + hi) // 2
        if ls[mid] <= pos:
            lo = mid
        else:
            hi = mid
    return lo + 1


def directive_depths(t):
    """[(line_start, line_end, depth, include_name_or_None)] for every #include line."""
    res = []
    depth = 0
    pos = 0
    m = code_mask(t)
    for line in t.splitlines(keepends=True):
        s = line.strip()
        if m[pos] if pos < len(m) else False:
            pass
        if s.startswith('#'):
            d = s[1:].strip()
            if re.match(r'(if|ifdef|ifndef)\b', d):
                depth += 1
            elif re.match(r'endif\b', d):
                depth -= 1
            elif re.match(r'include\b', d):
                inc = re.match(r'include\s*[<"]([^>"]+)[>"]', d)
                res.append((pos, pos + len(line), depth, inc.group(1) if inc else None, line))
        pos += len(line)
    return res


def fix_includes(t, add, drop, rep, p):
    nl = nl_of(t)
    incs = directive_depths(t)
    # drop
    for start, end, depth, name, line in sorted(incs, reverse=True):
        if name in drop:
            t = t[:start] + t[end:]
            rep['dropped'][name] += 1
    incs = directive_depths(t)
    have = {i[3] for i in incs}
    add = sorted(a for a in add if a not in have)
    if not add:
        return t
    if not incs:
        mm = re.search(r'^#pragma once.*\n', t, re.M)
        pos = mm.end() if mm else 0
        return t[:pos] + ''.join(f'#include "{a}"{nl}' for a in add) + t[pos:]
    base = min(i[2] for i in incs)
    based = [i for i in incs if i[2] == base]
    zan = [i for i in based if i[3] and i[3].startswith('Zancle/')]
    if zan:
        # the contiguous run of Zancle includes containing the first one
        first = zan[0]
        run = [first]
        for i in based[based.index(first) + 1:]:
            if i[3] and i[3].startswith('Zancle/') and i[0] == run[-1][1]:
                run.append(i)
            else:
                break
        lines = [i[4].rstrip('\r\n') for i in run] + [f'#include "{a}"' for a in add]
        lines.sort(key=lambda s: re.search(r'[<"]([^>"]+)', s).group(1).lower())
        return t[:run[0][0]] + ''.join(l + nl for l in lines) + t[run[-1][1]:]
    last = based[-1]
    return t[:last[1]] + nl + ''.join(f'#include "{a}"{nl}' for a in add) + t[last[1]:]


def apply(log, paths):
    probes = load_probes(log) if log != '-' else {}
    rep = {'math_resolved': collections.Counter(), 'unresolved': [], 'suffixed': collections.Counter(),
           'str': collections.Counter(), 'dropped': collections.Counter(), 'ints': 0, 'flts': 0, 'kept': collections.Counter(),
           'files': 0}
    for p in paths:
        t0 = read(p)
        t = t0
        if 'ZLPROBE' in t:
            t = resolve_probes(p, t, probes, rep)
        add, drop = set(), set()
        m = code_mask(t)
        # suffixed math (exact): sqrtf( -> ZA_MATH_SQRTF(
        rx = re.compile(r'(?<![\w.>:])(?:std::|::)?(' + '|'.join(sorted(MATH, key=len, reverse=True)) + r')([fl])(\s*\()')
        out, last = [], 0
        for x in finditer_code(rx, t, m):
            out += [t[last:x.start()], 'ZA_MATH_' + x.group(1).upper() + x.group(2).upper() + x.group(3)]
            last = x.end()
            rep['suffixed'][x.group(1) + x.group(2)] += 1
        out.append(t[last:])
        t = ''.join(out)
        m = code_mask(t)
        rx = re.compile(r'(?<![\w.>:])(?:std::|::)?(' + '|'.join(sorted(STR, key=len, reverse=True)) + r')(\s*\()')
        out, last = [], 0
        for x in finditer_code(rx, t, m):
            out += [t[last:x.start()], 'ZA_' + x.group(1).upper() + x.group(2)]
            last = x.end()
            rep['str'][x.group(1)] += 1
        out.append(t[last:])
        t = ''.join(out)
        m = code_mask(t)
        incnames = {i[3] for i in directive_depths(t)}
        # int types, only where the file includes <stdint.h>/<cstdint> itself
        if incnames & {'stdint.h', 'cstdint'}:
            rx = re.compile(r'\b(?:std::)?(u?)int(8|16|32|64|ptr)_t\b')
            out, last, k = [], 0, 0
            for x in finditer_code(rx, t, m):
                if x.group(2) == 'ptr':
                    if not x.group(1):
                        continue  # intptr_t: no Zancle alias
                    out += [t[last:x.start()], 'za::UIntPtrT']
                else:
                    out += [t[last:x.start()], 'za::' + ('U' if x.group(1) else 'I') + x.group(2)]
                last = x.end()
                k += 1
            out.append(t[last:])
            t = ''.join(out)
            rep['ints'] += k
            m = code_mask(t)
            if any(True for _ in finditer_code(INT_LEFT, t, m)):
                rep['kept']['stdint.h'] += 1
            else:
                drop |= {'stdint.h', 'cstdint'}
        if incnames & {'float.h', 'cfloat'}:
            rx = re.compile(r'\b(' + '|'.join(FLT) + r')\b')
            out, last, k = [], 0, 0
            for x in finditer_code(rx, t, m):
                out += [t[last:x.start()], FLT[x.group(1)]]
                last = x.end()
                k += 1
            out.append(t[last:])
            t = ''.join(out)
            rep['flts'] += k
            m = code_mask(t)
            if any(True for _ in finditer_code(FLT_LEFT, t, m)):
                rep['kept']['float.h'] += 1
            else:
                drop |= {'float.h', 'cfloat'}
        # isfinite (on a float or a double: ZA_ISFINITE_BITS takes only those, so anything else fails to build) and
        # M_PI (a double: za::piDouble is the same value), in any file
        for rx, to in ((re.compile(r'(?<![\w.>:])(?:std::|::)?isfinite(\s*\()'), r'ZA_ISFINITE_BITS\1'),
                       (re.compile(r'\bM_PI\b'), 'za::piDouble')):
            out, last = [], 0
            for x in finditer_code(rx, t, m):
                out += [t[last:x.start()], x.expand(to)]
                last = x.end()
                rep['flts'] += 1
            out.append(t[last:])
            t = ''.join(out)
            m = code_mask(t)
        if incnames & {'math.h', 'cmath'}:
            rx = re.compile(r'\bINFINITY\b')
            out, last = [], 0
            for x in finditer_code(rx, t, m):
                out += [t[last:x.start()], 'ZA_FLOAT_INFINITY']
                last = x.end()
                rep['flts'] += 1
            out.append(t[last:])
            t = ''.join(out)
            m = code_mask(t)
            if any(True for _ in finditer_code(MATH_LEFT, t, m)):
                rep['kept']['math.h'] += 1
            else:
                drop |= {'math.h', 'cmath'}
        if incnames & {'string.h', 'cstring'}:
            if any(True for _ in finditer_code(STR_LEFT, t, m)):
                rep['kept']['string.h'] += 1
            else:
                drop |= {'string.h', 'cstring'}
        # includes needed
        code = ''.join(c if m[i] else ' ' for i, c in enumerate(t))
        if not FORCE and not (drop & incnames) and t == PROBE_INC_RX.sub('', unprobe_text(t0)):
            if t != t0:
                write(p, t)
            continue
        for x in re.finditer(r'\bZA_MATH_([A-Z0-9]+)\s*\(', code):
            nm = x.group(1).lower()
            for cand in (nm, nm[:-1]):
                if cand in MATHHDR:
                    add.add('Zancle/Math/' + MATHHDR[cand] + '.hpp')
                    break
        for nm, h in STR.items():
            if re.search(r'\bZA_' + nm.upper() + r'\b', code):
                add.add('Zancle/Base/' + h + '.hpp')
        if re.search(r'\bZA_STRN?ICMP\b', code):
            add.add('Zancle/Base/Stricmp.hpp')
        if re.search(r'\bza::[UI](8|16|32|64)\b', code):
            add.add('Zancle/Base/IntTypes.hpp')
        if re.search(r'\bza::UIntPtrT\b', code):
            add.add('Zancle/Base/UIntPtrT.hpp')
        if re.search(r'\bZA_(FLOAT|DOUBLE)_', code):
            add.add('Zancle/Base/Limits.hpp')
        if re.search(r'\bZA_ISFINITE_BITS\b', code):
            add.add('Zancle/Base/IsFiniteBits.hpp')
        if re.search(r'\bza::piDouble\b', code):
            add.add('Zancle/Math/Constants.hpp')
        # only add a header the file did not reach before through a changed call: always fine to add
        t = fix_includes(t, add, drop, rep, p)
        if t != t0:
            write(p, t)
            rep['files'] += 1
    print("files changed:", rep['files'])
    print("math resolved (unsuffixed):", sum(rep['math_resolved'].values()), dict(rep['math_resolved']))
    print("math suffixed:", sum(rep['suffixed'].values()))
    print("string calls:", sum(rep['str'].values()), dict(rep['str']))
    print("int types renamed:", rep['ints'], " float.h macros:", rep['flts'])
    print("includes dropped:", dict(rep['dropped']), " kept (still used):", dict(rep['kept']))
    print("unresolved probes:", len(rep['unresolved']))
    with open(sys.argv[-1] + '.report.txt', 'w', encoding='utf-8') as f:
        f.write('\n'.join(rep['unresolved']) + '\n')


def main():
    mode = sys.argv[1]
    paths = [l.strip() for l in open(sys.argv[-1], encoding='utf-8') if l.strip()]
    if mode == 'probe':
        probe(paths)
    elif mode == 'unprobe':
        for p in paths:
            t = read(p)
            if 'ZLPROBE' in t:
                write(p, unprobe_text(t))
    elif mode in ('apply', 'includes'):
        global FORCE
        FORCE = mode == 'includes'
        apply(sys.argv[2], paths)


if __name__ == '__main__':
    main()
