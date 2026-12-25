#!/usr/bin/env python3
"""pose_defaults.py -- the author's Pose Studio poses, strike keys and grips as shipped defaults.

Input: his config (quakevr/ironwail.cfg: the archived vr_agrunt_poses and vr_agrunt_grips) and/or a Pose Studio Done
file (quakevr/proposed_defaults/agrunt_poses_<time>.txt or agrunt_grips_<time>.txt: the dumps' rows). With both, the
two are compared (a key or grip that differs is reported) and the config is used: it holds his latest edits.

Output: the source rows that ship them (archive/ROUND22.md, "His Pose Studio poses and strikes as defaults"):

  - Quake/vr/vr_agpose.cpp `shipped[]`: the shipped keys with his keys laid in (a key replaces the shipped one of its
    code: agpose::get takes the archived key, else the shipped one; an all-zero key drops the row: QC's pose as it is);
  - Quake/vr/vr_aggrip.cpp `globalDefaults` (his Every Weapon grips, "*") and `defaults` (a weapon's own): the rows
    of the same kind and hand (and weapon) replaced, new ones added (aggrip::offset takes the archived entry, else the
    default: a replacement too);
  - Quake/vr/vr_agpose.cpp `shippedStretch[]`: the IK stretch per kind and class (his vr_agrunt_ik_stretch, a Done
    file's {kind, class, factor} rows) laid in, a factor of 1 dropping its row.

Without --write the new blocks are printed for review; --write puts them into the two files. Afterwards his archived
cvars equal the defaults (the studio's set() drops an entry equal to its default the next time it stores one; Reset
Pose / Reset Grips fall back to these); clearing them is his choice (vr_agrunt_poses ""; vr_agrunt_grips "").

Usage: python Misc/quakevr/pose_defaults.py [--cfg quakevr/ironwail.cfg] [--done <Done file> ...] [--keep-pickup-overrides] [--poses-only] [--write]

The ship promotes his pose keys on every ship (his words 2026-11-29: "promote them automatically from now on"): the
kit's scratch/pose_promote.py runs this with --poses-only (--write) on the shipping tree and commits the change.
"""

import argparse
import os
import re
import sys

NUM_PARTS = 11  # (agpose::NumParts: the first 7, then the off hand's: its grip offset place and turn (the gun's frame), its mode;
                # then a strike key's Time: its place in the act, 1 when set (agent/posekeys))
OLD_PARTS = 7   # (agpose::numOldParts: older text and rows carry these only; the rest zero)
TURN_PARTS = (1, 3, 6, 8)  # RTurn, LTurn, Torso, GripTurn: degrees (a tenth); the rest units (a hundredth)

# (agpose::Class: 1 the rifle, the gun categories from 17; 10..16 never a class: an old-format enforcer code's digits)
CLASSES = {0: "fists", 1: "a rifle", 2: "a one-handed melee weapon", 3: "a two-handed melee weapon", 4: "a chainsaw",
           5: "two melee weapons", 6: "two guns", 17: "a pistol", 18: "a shoulder launcher", 19: "a sprayer",
           20: "the laser cannon", 21: "the Widowmaker", 22: "a pole weapon", 23: "a one-handed sword",
           24: "a one-handed axe", 25: "a one-handed hammer", 7: "every weapon (the shared Pickup)"}
# The Pickup (agent/sharedpickup; vr_agpose.hpp): class 7 each kind's shared key; a class's own Pickup row (phase 0) an
# override, kept even all zero; its phase 2 row (all zero) a "no override" mark: archived, it drops the class's override
# row, and ships only for a kind that follows another (SHIPPED_FROM) where that kind ships an override.
SHARED_CLASS = 7


def is_class_pickup(code):
    return (code // 10) % 100 == 3 and code % 10 == 0 and (code // 1000) % 100 != SHARED_CLASS


def is_no_override(code):
    return (code // 10) % 100 == 3 and code % 10 == 2
GUN_CLASSES = (1, 6, 17, 18, 19, 20, 21)
KIND_STRIDE = 100000  # agpose::code: kind * 100000 + class * 1000 + pose * 10 + phase (before 2026-10-27 kind * 10000)
KIND_NAMES = ["grunt", "enforcer", "knight", "death knight", "AD Death Guard", "AD Crossbow Knight", "ogre"]  # (agpose::kindTitle
                                                                     # but the first four; 4, 5: AD's, each its own)
# vr_agpose.cpp shippedFrom: the kind whose shipped keys and IK stretch a kind follows (fitted) where it has no row of
# its own (the knight and the death knight: the grunt's; AD's death guard and crossbow knight: their own since
# unsharead2, every value a row). A key or
# stretch of its own replaces only its own code.
SHIPPED_FROM = [0, 1, 0, 0, 4, 5]  # (AD's: the knight's until unsharead2, 2026-12-03: his then copied, each its own)
GUN_CATEGORIES = (17, 18, 19, 20, 21)  # (agpose::gunCategories but the rifle: with no row, the rifle's row of the kind)


def fallback_nonzero(code, shipped):
    """Whether code `code` with no row of its own still ships a key (vr_agpose.cpp shippedOf): a kind that follows
    another's that kind's row (or its rifle row); a gun category its kind's rifle row."""
    kind, within = code // KIND_STRIDE, code % KIND_STRIDE
    # (the Dazzle Shield, pose 5: each kind its own, never another kind's: shippedOf; dazzlerig)
    src = (kind if (within // 10) % 100 == DAZZLE else SHIPPED_FROM[kind]) * KIND_STRIDE + within
    cls = (within // 1000) % 100
    rifle = src - cls * 1000 + 1000 if cls in GUN_CATEGORIES and (within // 10) % 100 != 3 else -1  # (no Pickup)
    cands = [src, rifle] if src != code else [rifle]
    return any(c in shipped and any(x != 0 for x in shipped[c]) for c in cands if c >= 0)


def new_code(c):
    """agpose::codeFromOld: an old-format (kind * 10000) enforcer code in the new format; any other as it is."""
    return (c // 10000) * KIND_STRIDE + c % 10000 if 10000 <= c < KIND_STRIDE and 10 <= (c // 1000) % 100 <= 16 else c
DAZZLE = 5  # (agpose::Dazzle: the flashlight dazzle's shield, a stance key per kind and dazzle class; dazzlerig)
POSES = {0: "Idle / Carry", 1: "Aim", 2: "Run", 3: "Pickup", 4: "Cast", 5: "Dazzle Shield", 10: "Jab", 11: "Cross", 12: "Hook", 13: "Uppercut",
         14: "Overhead", 15: "Diagonal", 16: "Horizontal", 17: "Backhand", 18: "Saw Thrust", 19: "Dual Strike",
         20: "Shove", 21: "Bayonet Thrust"}
PHASES = ["wind-up", "blow", "follow-through"]
SHOVE_PHASES = ["wind-up", "push", "recover"]  # (agpose::phaseName(Shove, phase))
BAYONET_PHASES = ["draw back", "extension", "follow-through"]  # (agpose::phaseName(Bayonet, phase))
HANDS = {"Main": 0, "Off": 1, "Second": 2}
HAND_NAMES = {v: k for k, v in HANDS.items()}

CVAR = re.compile(r'^(vr_agrunt_poses|vr_agrunt_grips|vr_agrunt_ik_stretch)\s+"([^"]*)"')
POSE_ROW = re.compile(r'^\s*\{(\d+),\s*\{([^}]*)\}\}')
# A shipped[] row's text, its lines joined (comments cut): clang-format wrapped rows over two lines once (posefix,
# 2026-12-02: the line parser then missed every wrapped row and the ship appended his ~139 keys again each time), so the
# table is read row by row, however a row is laid out (table_rows), and kept one row per line (clang-format off).
ROW_TEXT = re.compile(r'^\s*\{\s*(-?\d+)\s*,\s*\{([^{}]*)\}\s*\}\s*,?\s*$')
# The IK stretch per kind and class (vr_agpose.cpp shippedStretch[]: {kind, class, factor}; vr_agrunt_ik_stretch
# "kind class factor;" each; a kind and class with no row: 1)
STRETCH_ROW = re.compile(r'^\s*\{(\d+),\s*(\d+),\s*([0-9.]+)f?\},')
GLOBAL_ROW = re.compile(r'^\s*\{(-?\d+),\s*aggrip::(\w+),\s*([^}]*)\}')
WEAPON_ROW = re.compile(r'^\s*\{(-?\d+),\s*"([^"]+)",\s*aggrip::(\w+),\s*([^}]*)\}')


def floats(text):
    return [float(x.strip().rstrip("f")) for x in text.split(",") if x.strip()]


def padded(v):
    """A key's numbers, all NUM_PARTS * 3 (an older one's off-hand parts zero)."""
    return list(v) + [0.0] * (NUM_PARTS * 3 - len(v))


def trimmed(v):
    """The numbers a row carries: the first OLD_PARTS * 3, the off hand's too when any is set (agpose partsOf)."""
    return v if any(x != 0 for x in v[OLD_PARTS * 3:]) else v[:OLD_PARTS * 3]


def fmt(x):
    s = ("%.4f" % x).rstrip("0")
    if s in ("-0.", "-"):
        s = "0."
    return s + "f"


def pose_name(code):
    kind, cls, pose, phase = code // KIND_STRIDE, (code // 1000) % 100, (code // 10) % 100, code % 10
    if pose == 3 and phase == 1:
        # (vr_aglegs: the pickup's legs, agpose::legCode: pelvis place, pelvis turn, planted foot, kneeling knee's pole,
        # kneeling foot, planted knee's pole; the same 21 numbers as any key)
        return "%s, the pickup's legs (any weapon)" % KIND_NAMES[kind]
    if pose == 3 and phase == 2:
        return "%s, %s, Pickup: no override (the shared key)" % (KIND_NAMES[kind], CLASSES.get(cls, "?"))
    name = POSES.get(pose, "?")
    if cls == 0 and pose == 0:
        name = "Idle"
    elif cls == 3 and pose == 0:
        name = "Port Arms"
    elif pose == 1:
        name = "Guard" if cls == 0 else "Aim" if cls in GUN_CLASSES else "Ready"
    text = "%s, %s, %s" % (KIND_NAMES[kind], CLASSES.get(cls, "?"), name)
    if pose >= 10 and phase >= 3:
        return text + ", in-between"  # (a strike's in-between key: phases 3..9, agent/posekeys)
    return text + (", " + (SHOVE_PHASES if pose == 20 else BAYONET_PHASES if pose == 21 else PHASES)[phase] if pose >= 10 and phase < 3 else "")


def read_cfg(path, stretch=None):
    poses, grips = {}, {}
    with open(path, encoding="utf-8", errors="replace") as f:
        for line in f:
            m = CVAR.match(line)
            if not m:
                continue
            for entry in m.group(2).split(";"):
                parts = entry.split()
                if not parts:
                    continue
                if m.group(1) == "vr_agrunt_poses" and 1 + OLD_PARTS * 3 <= len(parts) <= 1 + NUM_PARTS * 3:
                    poses[new_code(int(parts[0]))] = padded([float(x) for x in parts[1:]])
                elif m.group(1) == "vr_agrunt_grips" and len(parts) == 9:
                    grips[(int(parts[0]), parts[1], int(parts[2]))] = [float(x) for x in parts[3:]]
                elif m.group(1) == "vr_agrunt_ik_stretch" and len(parts) == 3 and stretch is not None:
                    stretch[(int(parts[0]), int(parts[1]))] = float(parts[2])
    return poses, grips


def read_done(path, stretch=None):
    poses, grips = {}, {}
    with open(path, encoding="utf-8", errors="replace") as f:
        for line in f:
            if line.lstrip().startswith("//"):
                continue
            m = STRETCH_ROW.match(line)
            if m and stretch is not None:
                stretch[(int(m.group(1)), int(m.group(2)))] = float(m.group(3))
                continue
            m = POSE_ROW.match(line)
            if m:
                poses[new_code(int(m.group(1)))] = padded(floats(m.group(2)))
                continue
            m = WEAPON_ROW.match(line)
            if m:
                grips[(int(m.group(1)), m.group(2), HANDS[m.group(3)])] = floats(m.group(4))
                continue
            m = GLOBAL_ROW.match(line)
            if m:
                grips[(int(m.group(1)), "*", HANDS[m.group(2)])] = floats(m.group(3))
    return poses, grips


def close(a, b):
    return len(a) == len(b) and all(abs(x - y) < 0.006 for x, y in zip(a, b))


def compare(what, cfg, done, namer):
    differ = 0
    for k in sorted(set(cfg) | set(done), key=str):
        if k not in cfg:
            print("// %s %s: only in the Done file (not in the cfg: reset or undone since; left out)" % (what, namer(k)), file=sys.stderr)
            differ += 1
        elif k not in done:
            print("// %s %s: only in the cfg (edited after the Done; the cfg's taken)" % (what, namer(k)), file=sys.stderr)
            differ += 1
        elif not close(cfg[k], done[k]):
            print("// %s %s: differs (the cfg's taken): cfg %s / Done %s" % (what, namer(k), cfg[k], done[k]), file=sys.stderr)
            differ += 1
    print("// %s: cfg %d, Done %d, %d differ" % (what, len(cfg), len(done), differ), file=sys.stderr)


def block(text, start_pat):
    """(start, end) of the lines of the constexpr array whose first line matches start_pat: its rows, up to '};'."""
    lines = text.split("\n")
    for i, line in enumerate(lines):
        if re.match(start_pat, line):
            for j in range(i + 1, len(lines)):
                if lines[j].startswith("};"):
                    return lines, i + 1, j
    sys.exit("pose_defaults.py: no block %r" % start_pat)


def table_rows(lines):
    """shipped[]'s rows in `lines` (the block's lines), however they wrap: (code, numbers' texts, first line, last line)
    each, in order; a line that is a comment only is no row."""
    rows, i = [], 0
    while i < len(lines):
        part = lines[i].split("//", 1)[0]
        if not part.strip().startswith("{"):
            i += 1
            continue
        j, text, depth = i, part, part.count("{") - part.count("}")
        while depth > 0 and j + 1 < len(lines):
            j += 1
            more = lines[j].split("//", 1)[0]
            text += " " + more
            depth += more.count("{") - more.count("}")
        m = ROW_TEXT.match(text)
        if not m:
            sys.exit("pose_defaults.py: shipped[] line %d: not a row: %r" % (i + 1, text.strip()[:80]))
        rows.append((int(m.group(1)), [t.strip() for t in m.group(2).split(",") if t.strip()], i, j))
        i = j + 1
    return rows


def row_line(code, tokens, lines, last):
    """A row as one line, its numbers as written (`tokens`), the comment after its last line kept."""
    tail = lines[last].split("//", 1)
    return "    {%d, {%s}}," % (code, ", ".join(tokens)) + (" //" + tail[1] if len(tail) > 1 else "")


def drop_row(lines, rows, r):
    """Takes row `r` (of table_rows(lines)) out of `lines`, with its own one-line name above it (a comment line right
    after the block's start or another row's last line)."""
    _, _, i, j = r
    ends = {e for _, _, _, e in rows}
    single = i > 0 and lines[i - 1].lstrip().startswith("//") and (i == 1 or (i - 2) in ends)
    del lines[i - 1 if single else i:j + 1]


def table_problems(lines):
    """What is wrong with shipped[]'s rows: a code with more than one row (agpose's lookup takes the first: the others
    are dead, and a promotion that missed the first wrote one of them), a row over more than one line."""
    rows, seen, out = table_rows(lines), {}, []
    for code, _, i, j in rows:
        if code >= 0 and code in seen:
            out.append("code %d (%s): a second row (lines %d and %d of the block)" % (code, pose_name(code), seen[code] + 1, i + 1))
        seen.setdefault(code, i)
        if j > i:
            out.append("code %d: its row wraps over %d lines (keep one row per line: the table is clang-format off)" % (code, j - i + 1))
    return out


def fix_table(lines):
    """shipped[]'s lines with each code's rows made one: the first row's numbers (the one agpose's lookup takes, his
    latest promotion's) in the last row's place (the code's place before the duplicates, its name comment above it),
    the others dropped; every row on one line. Returns (lines, codes deduplicated)."""
    lines = list(lines)
    rows = table_rows(lines)
    first, last = {}, {}
    for r in rows:
        if r[0] >= 0:
            first.setdefault(r[0], r)
            last[r[0]] = r
    dups = sorted(c for c in first if first[c] is not last[c])
    for r in reversed(rows):
        code, tokens, i, j = r
        if code >= 0 and r is not last[code]:
            drop_row(lines, rows, r)  # (only the lines below changed so far: the rows above stand where they were)
        else:
            lines[i:j + 1] = [row_line(code, first[code][1] if code >= 0 else tokens, lines, j)]
    return lines, dups


def pose_block(src_lines, a, b, new, keep_pickup_overrides=False):
    shipped = {}
    for code, tokens, _, _ in table_rows(src_lines[a:b]):
        if code >= 0 and code not in shipped:  # (the first row of a code: the one agpose's lookup takes)
            shipped[code] = padded(floats(", ".join(tokens)))
    before = dict(shipped)
    for c, v in new.items():
        shipped[c] = v
    # (an all-zero key drops its row, QC's pose as it is, unless the code would then ship another's: then the zero row
    # is kept, as the archived zero key replaced that)
    for c in [c for c, v in new.items() if all(x == 0 for x in v) and not is_class_pickup(c)]:
        del shipped[c]
        if is_no_override(c):
            # (the class back on the shared key: its own override row goes; the mark ships only over a followed kind's)
            shipped.pop(c - 2, None)
            if c // KIND_STRIDE != SHIPPED_FROM[c // KIND_STRIDE] and fallback_nonzero(c - 2, shipped):
                shipped[c] = new[c]
        elif fallback_nonzero(c, shipped):
            shipped[c] = new[c]
    for c in [c for c in new if is_class_pickup(c) and c + 2 in shipped and c + 2 not in new]:
        del shipped[c + 2]  # (an override set again: its old mark goes)
    if not keep_pickup_overrides:
        # (one Pickup per kind, his ask 2026-10-31: no class ships its own Pickup row or "no override" mark; the
        # in-game override mechanism stays, and --keep-pickup-overrides ships his overrides again)
        for c in [c for c in shipped if is_class_pickup(c) or is_no_override(c)]:
            del shipped[c]
    # (the codes whose shipped row this changes, added or dropped: a key equal to its shipped row, or an all-zero key
    # with no row to drop, counts none, so a promotion with nothing new says 0)
    changed = {c for c in set(before) | set(shipped)
               if c not in before or c not in shipped or not close(before[c], shipped[c])}
    out = []
    for c in sorted(shipped):
        out.append("    // %s" % pose_name(c))
        out.append("    {%d, {%s}}," % (c, ", ".join(fmt(x) for x in trimmed(shipped[c]))))
    out.append("    {-1, {}}, // (the end)")
    return out, shipped, changed


def row_text(c, v):
    return "    {%d, {%s}}," % (c, ", ".join(fmt(x) for x in trimmed(v)))


def pose_in_place(src_lines, a, b, shipped, changed):
    """shipped[]'s lines a..b with only the changed codes' rows touched (the ship's auto-promote: every other row, its
    comments and the block's layout kept): a changed row's numbers replaced; a new code's row (with its name) put after
    the row of the nearest smaller code; a dropped code's row taken out (with its own one-line name above it)."""
    lines = src_lines[a:b]
    if table_problems(lines):
        # (a code's second row or a wrapped row: fix_table first, so a code is never written twice: posefix)
        lines, _ = fix_table(lines)

    for c in sorted(changed):
        rows = table_rows(lines)
        at = [r for r in rows if r[0] == c]
        if c in shipped and at:
            lines[at[0][2]:at[0][3] + 1] = [row_text(c, shipped[c])]
        elif c in shipped:
            after, best = -1, -1
            for code, _, _, j in rows:
                if best < code < c:
                    best, after = code, j
            lines[after + 1:after + 1] = ["    // %s" % pose_name(c), row_text(c, shipped[c])]
        elif at:
            drop_row(lines, rows, at[0])
    return lines


def stretch_block(src_lines, a, b, new):
    """shippedStretch[]'s rows with `new` ((kind, class) -> factor) laid in: a factor of 1 drops its row."""
    shipped = {}
    for line in src_lines[a:b]:
        m = STRETCH_ROW.match(line)
        if m:
            shipped[(int(m.group(1)), int(m.group(2)))] = float(m.group(3))
    changed = {k for k, v in new.items() if abs(shipped.get(k, 1.0) - v) > 0.004}
    for k, v in new.items():
        shipped[k] = v
    # (a factor of 1 drops its row, unless the kind then follows another kind's factor that is not 1: kept)
    for k in [k for k, v in new.items() if abs(v - 1.0) < 0.004]:
        del shipped[k]
        src = (SHIPPED_FROM[k[0]], k[1])
        if src != k and abs(shipped.get(src, 1.0) - 1.0) >= 0.004:
            shipped[k] = new[k]
    out = ["    {%d, %d, %.2ff}, // %s, %s" % (k[0], k[1], shipped[k], KIND_NAMES[k[0]],
                                              CLASSES.get(k[1], "?")) for k in sorted(shipped)]
    out.append("    {-1, -1, 1.f}, // (the end)")
    return out, changed


def grip_rows(src_lines, a, b, new, weapon):
    """The block's lines with `new`'s rows put in: a row of the same key replaced (its comment kept), others added."""
    out, seen, changed = [], set(), set()
    pat = WEAPON_ROW if weapon else GLOBAL_ROW
    for line in src_lines[a:b]:
        m = pat.match(line)
        if not m:
            out.append(line)
            continue
        key = (int(m.group(1)), m.group(2), HANDS[m.group(3)]) if weapon else (int(m.group(1)), "*", HANDS[m.group(2)])
        seen.add(key)
        if key in new:
            old = floats(m.group(4) if weapon else m.group(3))
            comment = line[line.index("//"):] if "//" in line[m.end():] else ""
            line = "    " + row(key, new[key], weapon) + (" " + comment if comment else "")
            if not close(old, new[key]):
                changed.add(key)
        out.append(line)
    for key in sorted(k for k in new if k not in seen):
        out.append("    " + row(key, new[key], weapon))
        changed.add(key)
    return out, changed


def row(key, v, weapon):
    kind, ident, hand = key
    nums = ", ".join(("%.2ff" if i < 3 else "%.1ff") % x for i, x in enumerate(v))
    if weapon:
        return '{%d, "%s", aggrip::%s, %s},' % (kind, ident, HAND_NAMES[hand], nums)
    return "{%d, aggrip::%s, %s}," % (kind, HAND_NAMES[hand], nums)


SHIPPED_START = r"^constexpr ShippedRow shipped\[\] = \{"
STRETCH_START = r"^constexpr StretchRow shippedStretch\[\] = \{"

# The golden fingerprint of the shipped keys and IK stretch in effect (posecheck, 2026-12-02): one comment line above
# shipped[], `// pose_golden <hash>: <n> keys, <m> IK stretch rows`. qvr_checks pose_golden recomputes it from the
# tables with agpose's own precedence (a code's FIRST row: shippedRowOf; a kind and class's first stretch row:
# shippedStretchOf) and fails when they differ: a table edit that changes a value in effect without recording it (a
# reformat or dedupe that picked another row, a promotion by another tool) is caught. A promotion here (--write)
# checks that what it wrote reads back as the keys it meant, then records the new fingerprint; a deliberate hand edit
# records it with --golden; --golden-diff <rev> lists the keys in effect that differ from a git revision's.
GOLDEN = re.compile(r"^// pose_golden ([0-9a-f]{16}): (\d+) keys, (\d+) IK stretch rows")


def effective_keys(rows_lines):
    """shipped[]'s keys in effect (its rows' lines): each code's first row (agpose shippedRowOf), padded."""
    keys = {}
    for code, tokens, _, _ in table_rows(rows_lines):
        if code >= 0 and code not in keys:
            keys[code] = padded(floats(", ".join(tokens)))
    return keys


def effective_stretch(rows_lines):
    """shippedStretch[]'s factors in effect: each kind and class's first row (agpose shippedStretchOf)."""
    out = {}
    for line in rows_lines:
        m = STRETCH_ROW.match(line)
        if m:
            out.setdefault((int(m.group(1)), int(m.group(2))), float(m.group(3)))
    return out


def effective_of(text):
    lines, a, b = block(text, SHIPPED_START)
    keys = effective_keys(lines[a:b])
    lines, a, b = block(text, STRETCH_START)
    return keys, effective_stretch(lines[a:b])


def norm(x, places):
    v = round(x, places)
    return 0.0 if v == 0 else v  # (no -0)


def fingerprint(keys, stretch):
    import hashlib
    h = hashlib.sha1()
    for c in sorted(keys):
        h.update(("%d %s\n" % (c, " ".join("%.4f" % norm(x, 4) for x in keys[c]))).encode())
    for k in sorted(stretch):
        h.update(("s %d %d %.2f\n" % (k[0], k[1], norm(stretch[k], 2))).encode())
    return h.hexdigest()[:16]


def golden_line(keys, stretch):
    return "// pose_golden %s: %d keys, %d IK stretch rows" % (fingerprint(keys, stretch), len(keys), len(stretch))


def with_golden(text):
    """`text` (vr_agpose.cpp) with its pose_golden line recorded from its tables (put above shipped[]'s clang-format
    off line when it has none)."""
    keys, stretch = effective_of(text)
    line = golden_line(keys, stretch)
    lines = text.split("\n")
    for i, l in enumerate(lines):
        if GOLDEN.match(l):
            lines[i] = line
            return "\n".join(lines)
    _, a, _ = block(text, SHIPPED_START)
    at = a - 1  # (the shipped[] line; above its clang-format off line when it has one)
    if lines[at - 1].strip() == "// clang-format off":
        at -= 1
    lines[at:at] = [line]
    return "\n".join(lines)


def key_diff(old, new, namer):
    """The codes whose values differ between two {code: numbers} maps, one line each."""
    out = []
    for c in sorted(set(old) | set(new)):
        a, b = old.get(c), new.get(c)
        if a is None or b is None:
            out.append("%s: %s" % (namer(c), "added" if a is None else "dropped"))
        elif isinstance(a, float):
            if abs(a - b) > 0.004:
                out.append("%s: %.2f -> %.2f" % (namer(c), a, b))
        elif not close(a, b):
            parts = ["%d: %g -> %g" % (i, a[i], b[i]) for i in range(len(a)) if abs(a[i] - b[i]) >= 0.006]
            out.append("%s: %s" % (namer(c), ", ".join(parts)))
    return out


def stretch_name(k):
    return "IK stretch %s, %s" % (KIND_NAMES[k[0]] if 0 <= k[0] < len(KIND_NAMES) else k[0], CLASSES.get(k[1], k[1]))


def check_golden(pose_path):
    """--check-golden (qvr_checks pose_golden): the tables' values in effect match the pose_golden line."""
    with open(pose_path, encoding="utf-8", newline="") as f:
        text = f.read()
    keys, stretch = effective_of(text)
    want = golden_line(keys, stretch)
    have = next((l for l in text.split("\n") if GOLDEN.match(l)), None)
    if have is None:
        print("pose_golden: no `// pose_golden` line above shipped[] (record it: python Misc/quakevr/pose_defaults.py --golden)")
        return 1
    if GOLDEN.match(have).group(1) != GOLDEN.match(want).group(1):
        print("pose_golden: the shipped pose keys / IK stretch in effect changed without being recorded")
        print("pose_golden:   recorded %s" % have[len("// pose_golden "):])
        print("pose_golden:   now      %s" % want[len("// pose_golden "):])
        print("pose_golden: which keys: python Misc/quakevr/pose_defaults.py --golden-diff HEAD (agpose's lookup takes a"
              " code's FIRST row); meant: --golden records it; a promotion (--write) records it itself")
        return 1
    print("pose_golden: %d keys, %d IK stretch rows in effect, as recorded" % (len(keys), len(stretch)))
    return 0


def golden_diff(pose_path, rev):
    """--golden-diff <rev>: the keys and IK stretch in effect that differ between git revision `rev` and the file."""
    import subprocess
    root = os.path.normpath(os.path.join(os.path.dirname(pose_path), "..", ".."))
    p = subprocess.run(["git", "-C", root, "show", "%s:Quake/vr/vr_agpose.cpp" % rev], capture_output=True,
                       text=True, encoding="utf-8", errors="replace")
    if p.returncode != 0:
        print("pose_golden: git show %s failed: %s" % (rev, p.stderr.strip()[:200]))
        return 1
    with open(pose_path, encoding="utf-8", newline="") as f:
        text = f.read()
    ok, os_ = effective_of(p.stdout)
    nk, ns = effective_of(text)
    out = key_diff(ok, nk, lambda c: "%d (%s)" % (c, pose_name(c))) + key_diff(os_, ns, stretch_name)
    for line in out:
        print("pose_golden: " + line)
    print("pose_golden: %d keys and IK stretch rows in effect differ from %s (%d keys there, %d here)"
          % (len(out), rev, len(ok), len(nk)))
    return 0


def check_table(pose_path, fix):
    """--check / --fix-table: shipped[]'s problems (table_problems), and its clang-format off / on round it."""
    with open(pose_path, encoding="utf-8", newline="") as f:
        text = f.read()
    lines, a, b = block(text, SHIPPED_START)
    if fix:
        rows, dups = fix_table(lines[a:b])
        lost = key_diff(effective_keys(lines[a:b]), effective_keys(rows), lambda c: "%d (%s)" % (c, pose_name(c)))
        if lost:
            # (a dedupe or reflow must keep every value in effect: the lookup's first row of each code)
            for line in lost[:20]:
                print("pose_table: --fix-table would change " + line)
            print("pose_table: --fix-table not written: %d keys in effect would change" % len(lost))
            return 1
        with open(pose_path, "w", encoding="utf-8", newline="") as f:
            f.write("\n".join(lines[:a] + rows + lines[b:]))
        print("pose_table: %d codes deduplicated, %d lines -> %d" % (len(dups), b - a, len(rows)))
        return 0
    problems = table_problems(lines[a:b])
    if lines[a - 2].strip() != "// clang-format off" or lines[b + 1].strip() != "// clang-format on":
        problems.append("shipped[] is not between `// clang-format off` and `// clang-format on` lines (keeps one row per line)")
    for p in problems[:20]:
        print("pose_table: " + p)
    if len(problems) > 20:
        print("pose_table: ... %d more" % (len(problems) - 20))
    print("pose_table: %d rows, %d problems%s" % (len(table_rows(lines[a:b])), len(problems),
                                                   " (fix: python Misc/quakevr/pose_defaults.py --fix-table)" if problems else ""))
    return 1 if problems else 0


def main():
    here =os.path.dirname(os.path.abspath(__file__))
    src = os.path.join(here, "..", "..", "Quake", "vr")
    ap = argparse.ArgumentParser()
    ap.add_argument("--cfg", help="his config (vr_agrunt_poses, vr_agrunt_grips)")
    ap.add_argument("--done", nargs="*", default=[], help="Pose Studio Done files (agrunt_poses_*.txt, agrunt_grips_*.txt)")
    ap.add_argument("--src", default=src, help="the Quake/vr folder")
    ap.add_argument("--write", action="store_true", help="put the new rows into vr_agpose.cpp and vr_aggrip.cpp")
    ap.add_argument("--keep-pickup-overrides", action="store_true",
                    help="ship the classes' own Pickup rows (by default each kind ships its shared Pickup key only)")
    ap.add_argument("--poses-only", action="store_true",
                    help="his pose keys (vr_agrunt_poses) only: the grips and IK stretch left as shipped (the ship's"
                         " auto-promote before 2026-11-29)")
    ap.add_argument("--in-place", action="store_true",
                    help="his pose keys, grips (vr_agrunt_grips) and IK stretch (vr_agrunt_ik_stretch), the pose keys'"
                         " changed rows only touched in place as --poses-only does (the ship's auto-promote since"
                         " retarget2, 2026-11-29: the kit's pose_promote.py)")
    ap.add_argument("--check", action="store_true",
                    help="only check shipped[] (qvr_checks pose_table): one row per code, one line per row, the table"
                         " clang-format off; exit 1 on a problem")
    ap.add_argument("--fix-table", action="store_true",
                    help="make shipped[] one row per code (the first row's numbers, agpose's lookup's, in the last"
                         " row's place) and one line per row, and write it")
    ap.add_argument("--check-golden", action="store_true",
                    help="only check that the pose keys and IK stretch in effect match the `// pose_golden` line"
                         " (qvr_checks pose_golden); exit 1 if not")
    ap.add_argument("--golden", action="store_true",
                    help="record the `// pose_golden` line from the tables as they are (after a deliberate hand edit)")
    ap.add_argument("--golden-diff", metavar="REV",
                    help="list the pose keys and IK stretch in effect that differ from git revision REV's")
    args = ap.parse_args()
    pose_path = os.path.join(args.src, "vr_agpose.cpp")
    if args.check or args.fix_table:
        return check_table(pose_path, args.fix_table)
    if args.check_golden:
        return check_golden(pose_path)
    if args.golden_diff:
        return golden_diff(pose_path, args.golden_diff)
    if args.golden:
        with open(pose_path, encoding="utf-8", newline="") as f:
            text = with_golden(f.read())
        with open(pose_path, "w", encoding="utf-8", newline="") as f:
            f.write(text)
        print(next(l for l in text.split("\n") if GOLDEN.match(l)))
        return 0
    if not args.cfg and not args.done:
        ap.error("give --cfg and/or --done")

    done_poses, done_grips, stretch = {}, {}, {}
    for d in args.done:
        p, g = read_done(d, stretch)
        done_poses.update(p)
        done_grips.update(g)
    if args.cfg:
        poses, grips = read_cfg(args.cfg, stretch)  # (the cfg's IK stretch over a Done file's)
        if args.done:
            compare("pose key", poses, done_poses, lambda c: "%d (%s)" % (c, pose_name(c)))
            compare("grip", grips, done_grips, lambda k: "%d %s %s" % (k[0], k[1], HAND_NAMES.get(k[2], k[2])))
    else:
        poses, grips = done_poses, done_grips
    if args.poses_only:
        grips, stretch = {}, {}  # (the shipped grips and IK stretch kept as they are)

    grip_path = os.path.join(args.src, "vr_aggrip.cpp")
    with open(pose_path, encoding="utf-8", newline="") as f:
        pose_text = f.read()
    with open(grip_path, encoding="utf-8", newline="") as f:
        grip_text = f.read()

    lines, a, b = block(pose_text, SHIPPED_START)
    rows, shipped, changed = pose_block(lines, a, b, poses, args.keep_pickup_overrides)
    if args.poses_only or args.in_place:
        rows = pose_in_place(lines, a, b, shipped, changed)  # (only the changed rows touched: a small diff)
    pose_text = "\n".join(lines[:a] + rows + lines[b:])
    srows, grows, wrows, schanged, gchanged, wchanged, weap = [], [], [], set(), set(), set(), {}
    if not args.poses_only:
        lines, a, b = block(pose_text, r"^constexpr StretchRow shippedStretch\[\] = \{")
        srows, schanged = stretch_block(lines, a, b, stretch)
        pose_text = "\n".join(lines[:a] + srows + lines[b:])

        glob = {k: v for k, v in grips.items() if k[1] == "*"}
        weap = {k: v for k, v in grips.items() if k[1] != "*"}
        lines, a, b = block(grip_text, r"^constexpr GlobalRow globalDefaults\[\] = \{")
        grows, gchanged = grip_rows(lines, a, b, glob, False)
        grip_text = "\n".join(lines[:a] + grows + lines[b:])
        lines, a, b = block(grip_text, r"^constexpr Row defaults\[\] = \{")
        wrows, wchanged = grip_rows(lines, a, b, weap, True)
        grip_text = "\n".join(lines[:a] + wrows + lines[b:])

    # (what is written must read back, with agpose's precedence, as the keys meant: his where he set them, the rest as
    # they were in effect; then its golden fingerprint recorded)
    wrong = key_diff(shipped, effective_of(pose_text)[0], lambda c: "%d (%s)" % (c, pose_name(c)))
    if wrong:
        for line in wrong[:20]:
            print("// promotion would ship, instead of the key meant: " + line, file=sys.stderr)
        print("// not written: %d keys would read back otherwise than meant" % len(wrong), file=sys.stderr)
        return 1
    pose_text = with_golden(pose_text)

    counts = {}
    for c in changed:
        k = (c // KIND_STRIDE, (c // 1000) % 100, (c // 10) % 100)
        counts[k] = counts.get(k, 0) + 1
    print("// pose keys: %d shipped, %d new or changed" % (len(shipped), len(changed)), file=sys.stderr)
    for (kind, cls, pose), n in sorted(counts.items()):
        name = pose_name(kind * KIND_STRIDE + cls * 1000 + pose * 10).replace(", " + PHASES[0], "")
        print("//   %s: %d key%s" % (name, n, "s" if n > 1 else ""), file=sys.stderr)
    print("// grips: %d Every Weapon and %d weapon rows changed" % (len(gchanged), len(wchanged)), file=sys.stderr)
    print("// IK stretch: %d kinds and classes changed" % len(schanged), file=sys.stderr)
    if weap:
        print("// (a weapon's own rows: vr_aggrip.cpp defaults, found by defaultOf on top of its kind's Every Weapon one)",
              file=sys.stderr)

    if args.write:
        with open(pose_path, "w", encoding="utf-8", newline="") as f:
            f.write(pose_text)
        if not args.poses_only:
            with open(grip_path, "w", encoding="utf-8", newline="") as f:
                f.write(grip_text)
        print("// written: %s%s" % (pose_path, "" if args.poses_only else ", " + grip_path), file=sys.stderr)
    else:
        print("// == vr_agpose.cpp shipped[] ==")
        print("\n".join(rows))
        print("// == vr_aggrip.cpp globalDefaults ==")
        print("\n".join(grows))
        print("// == vr_aggrip.cpp defaults ==")
        print("\n".join(wrows))
        print("// == vr_agpose.cpp shippedStretch[] ==")
        print("\n".join(srows))


if __name__ == "__main__":
    sys.exit(main())
