"""upgrade11_test.sh's checks: 1.1.0's config and saves after a 1.2 build loaded them.
usage: python check.py --extract <tree>     fixtures.zip's files into the tree's quakevr folder (git-ignored names)
       python check.py <tree> <console log>
Ends with the verdict line `upgrade11_test: N passed, M failed`; exit 1 on a failure."""
import os, re, sys, collections, zipfile

if sys.argv[1] == "--extract":
    zipfile.ZipFile(os.path.join(os.path.dirname(os.path.abspath(__file__)), "fixtures.zip")).extractall(
        sys.argv[2] + "/quakevr")
    sys.exit(0)
tree, logpath = sys.argv[1], sys.argv[2]
Q = tree + "/quakevr/"
LINE = re.compile(r'^(\S+) "(.*)"$')
passed = failed = 0


def check(ok, what, details=()):
    global passed, failed
    if ok:
        passed += 1
        print("upgrade11_test: PASS %s" % what)
    else:
        failed += 1
        print("upgrade11_test: FAIL %s" % what)
        for d in list(details)[:60]:
            print("    %s" % d)


def values(path):
    out = {}
    for l in open(path, errors="replace").read().splitlines():
        m = LINE.match(l)
        if m and m.group(1) != "bind":
            out[m.group(1)] = m.group(2)
    return out


def same(a, b):
    if a == b:
        return True
    try:
        return abs(float(a) - float(b)) < 1e-4
    except ValueError:
        return False


# Settings a 1.1 config's line no longer keeps, on purpose (vr_cvars.cpp migrateConfig, vr_input.cpp checkBindings_f):
# name -> the value 1.2 must hold (None: any; a retired setting has no value). The version settings move on.
CHANGED = {
    "vr_cfg_version": "236",
    "vr_bindings_version": "5",
    "r_scale": None,  # retired 2026-11-30 (flatscale): 227 moves r_scale N >= 2 into vr_flat_render_scale 1/N, Nearest
}
USER = {
    # 226: Always Run Vanilla (cl_alwaysrun 0 with speeds 400) became Run (1, speeds 200); the angle limits moved to the
    # flat Look Up/Down Limit settings (vr_flat_pitch_up/down), cl_minpitch/maxpitch back to +-90
    "cl_alwaysrun": "1", "cl_forwardspeed": "200", "cl_backspeed": "200", "cl_minpitch": "-90", "cl_maxpitch": "90",
    "vr_flat_pitch_up": lambda v: "%g" % min(float(v), 70), "vr_flat_pitch_down": lambda v: "%g" % min(float(v), 80),
    "vr_flat_render_scale": "0.5", "vr_flat_upscale": "3",  # 227: r_scale 2
}

# Settings 1.1 had that are gone (vr_cvars.cpp retiredCvars: their lines dropped quietly), nothing to carry over.
RETIRED = {"vr_particle_saturate", "vr_climb", "vr_menu_big_hl", "vr_menu_big_hl_scale", "vr_menu_flat_shortcuts", "vr_menu_fold",
           "vr_menu_group_tags", "vr_menu_hl_fit", "vr_menu_icons", "vr_menu_recolor", "vr_menu_vr_style",
           "vr_runsetup_groups", "vr_menu_main_mods", "vr_qcexec", "vr_flat_reload",
           "vr_grapple_rope_sim", "vr_grapple_sag"}
# (each monster's own ragdoll settings but the mass: VR_RetiredCvar)
RETIRED_RAGDOLL = re.compile(r"vr_ragdoll_(army|knight|ogre|enforcer|hknight|dog|wizard|zombie|demon|shambler|gremlin|mummy|vore|centroid)_"
                             r"(start|friction|joint_friction|joint_stiffness|limits|damping|blast|inherit)$")

log = open(logpath, errors="replace").read()
bad = [l for l in log.splitlines() if re.search(
    r"Unknown command|names a function this progs lacks|Host_Error|couldn't exec|not loaded|different mission-pack|"
    r"SV_Error|CRASH|is not a field", l)]
check(not bad, "the configs' exec and the saves' loads printed no unknown command, missing function or error", bad)

for kind in ("user", "scrambled"):
    expect = values(Q + "upg11_%s_expect.cfg" % kind)
    got = values(Q + "upg12_%s_full.cfg" % kind)
    want = dict(CHANGED, **USER)  # (the scrambled config was written in the user config's session: its cl_ lines too)
    diffs = []
    for name, v in sorted(expect.items()):
        if name in RETIRED or RETIRED_RAGDOLL.match(name):
            continue
        if name.startswith("vr_flat_key_") and name in got and re.fullmatch(re.escape(v) + r" [A-Z_]+", got[name]):
            continue  # (padflat: a flat-screen gamepad's button added once to a key list without one: fillPadDefaults)
        if name in want:
            w = want[name](v) if callable(want[name]) else want[name]
            if w is not None and not same(got.get(name, "(gone)"), w):
                diffs.append('%s "%s": "%s", the migration should make it "%s"' % (name, v, got.get(name, "(gone)"), w))
        elif name not in got:
            diffs.append('%s "%s": gone (not an archived setting in 1.2, not listed as retired)' % (name, v))
        elif not same(got[name], v):
            diffs.append('%s "%s" in 1.1: "%s" in 1.2' % (name, v, got[name]))
    for name, w in want.items():
        if name not in expect and w is not None and not callable(w) and not same(got.get(name, "(gone)"), w):
            diffs.append('%s: "%s", the migration should make it "%s"' % (name, got.get(name, "(gone)"), w))
    check(not diffs, "%s config: each of its %d settings as 1.1 held it, or as its migration says (%d differ)" %
          (kind, len(expect), len(diffs)), diffs)

# Binds: each of the user config's as it was, but the gone reload commands (cleared: bindings 5), the right stick's
# shipped +reloadmain (vr_kick: bindings 4, before 5 clears it) and F10's old default quit (vr_flat_tp_toggle).
BIND = re.compile(r'^bind "?([^" ]+)"? "(.*)"$')
old = dict(BIND.match(l).groups() for l in open(Q + "upg11_user.cfg").read().splitlines() if BIND.match(l))
new = dict(BIND.match(l).groups() for l in open(Q + "upg12_user_written.cfg").read().splitlines() if BIND.match(l))
diffs = []
for k, c in sorted(old.items()):
    if c.lower() in ("+reloadoff", "+reloadmain", "+reloadleft", "+reloadright"):
        w = "vr_kick" if k == "RTHUMB" and c.lower() == "+reloadmain" else None
    elif k == "F10" and c == "quit":
        w = "vr_flat_tp_toggle"
    else:
        w = c
    if new.get(k) != w:
        diffs.append('%s: "%s" in 1.1, %s in 1.2 (expected %s)' % (k, c, '"%s"' % new[k] if k in new else "unbound",
                                                                     '"%s"' % w if w else "unbound"))
check(not diffs and len(old) > 40, "user config: its %d binds kept, the reload ones cleared (%d differ)" %
      (len(old), len(diffs)), diffs)

# Saves: each loaded, played a moment and saved again by 1.2: the player's inventory, the armed grunts, their guns,
# the props and the monsters as they were.
TOK = re.compile(r'"([^"]*)"|([{}])')


def ents(path):
    out, cur, key = [], None, None
    for m in TOK.finditer(open(path, errors="replace").read()):
        if m.group(2) == "{":
            cur, key = {}, None
        elif m.group(2) == "}":
            if cur is not None:
                out.append(cur)
            cur = None
        elif cur is not None:
            if key is None:
                key = m.group(1)
            else:
                cur[key], key = m.group(1), None
    return out[1:]  # (the first block: the globals)


INV = re.compile(r"^(items|health|max_health|armorvalue|armortype|weapon|ammo_\w+|currentammo|.*holster\w*|.*slot\w*)$")
SKIP = re.compile(r"pos|rot|org|dir|vel|ang|time|throw|box|pouch|frame|_x$|_y$|_z$|alpha|scale|dist", re.I)
KINDS = re.compile(r"^(monster_\w+|ad_monster_\w+|vr_ag_\w+|weapon_inst|weapon_\w+|thrown_weapon|vr_crate|phys_obj|"
                   r"vr_wornpack|item_\w+)$")
for name in ("e1m1", "agrunts", "adcrowd", "adcrucial"):
    try:
        a, b = ents(Q + "upg11_%s.sav" % name), ents(Q + "upg12_%s.sav" % name)
    except OSError as e:
        check(False, "save %s: %s" % (name, e))
        continue
    pa = next((e for e in a if e.get("classname") == "player"), {})
    pb = next((e for e in b if e.get("classname") == "player"), {})
    diffs = ['player %s "%s" -> "%s"' % (k, v, pb.get(k, "(none)")) for k, v in sorted(pa.items())
             if INV.match(k) and not SKIP.search(k) and not same(v, pb.get(k, "0"))]
    ca = collections.Counter(e.get("classname") for e in a if KINDS.match(e.get("classname", "")))
    cb = collections.Counter(e.get("classname") for e in b if KINDS.match(e.get("classname", "")))
    diffs += ["%s: %d -> %d" % (k, ca[k], cb[k]) for k in sorted(set(ca) | set(cb)) if ca[k] != cb[k]]
    if name == "adcrucial":
        waiting = sum(1 for e in b if e.get("use") == "VR_SF_MonsterActivate")
        before = sum(1 for e in a if e.get("use") == "AD_MonsterActivate")
        if waiting < before or before == 0:
            diffs.append("delayed monsters waiting for their trigger: %d in 1.1, %d in 1.2" % (before, waiting))
    check(bool(pa) and bool(pb) and not diffs, "save %s: the player's inventory (%d fields) and %d monsters, guns and "
          "props as in 1.1" % (name, sum(1 for k in pa if INV.match(k) and not SKIP.search(k)), sum(ca.values())), diffs)

print("upgrade11_test: %d passed, %d failed" % (passed, failed))
sys.exit(1 if failed else 0)
