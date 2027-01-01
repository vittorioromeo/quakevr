# make_vrfoeslopes_map.py [--compile]: writes quakevr/maps/vrfoeslopes.map, where the foe tactics are tried on stairs and
# slopes (docs/vr-port/FOE_TACTICS.md), and with --compile builds it (qbsp, vis, light; C:\OHWorkspace\ericw-tools-2.0.0-alpha11-win64).
# A level yard (y under 0) before a row of lanes along x, each LANE wide and rising in +y to the same plateau, H high:
# LANES below; `setpos <x> -200 24 0 90 0` looks up each. West of them a hilly strip: waves of 15 degrees.
import math, os, shutil, subprocess, sys

sys.path.insert(0, os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "maps")))
from mapgeom import box, hull  # noqa: E402

ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", ".."))
NAME = "vrfoeslopes"
OUT = os.path.join(ROOT, "quakevr", "maps", NAME + ".map")
TOOLS = r"C:\OHWorkspace\ericw-tools-2.0.0-alpha11-win64"

FLOOR, WALL, CEIL = "qvr_floor", "qvr_wall", "qvr_ceiling"
LANE, H, BACK = 256, 96, 960  # a lane's width, the plateau's height, its far end
# (name, what: degrees of a slope, or (rise, run) of stairs, or "landing": stairs, a landing, stairs)
LANES = [("stairs 8/16", (8, 16)), ("stairs 16/16", (16, 16)), ("landing", "landing"), ("slope 10", 10), ("slope 20", 20),
         ("slope 30", 30), ("slope 45", 45)]
HILLS, WAVE, TOP = 320, 192, 24  # the hilly strip: its width, a wave's length, its crests' height


def stairs(x0, y, z, rise, run, top):
    """Steps from (y, z) up to `top`; the y they end at."""
    out = []
    while z < top:
        z = min(top, z + rise)
        out.append((y, z))
        y += run
    return [box(x0, a, -16, x0 + LANE, a + run, h, FLOOR) for a, h in out], y


def lane(i, what):
    x0 = i * LANE
    x1 = x0 + LANE
    if what == "landing":
        low, y = stairs(x0, 0, 0, 12, 20, H // 2)
        out = low + [box(x0, y, -16, x1, y + 176, H // 2, FLOOR)]
        high, y = stairs(x0, y + 176, H // 2, 12, 20, H)
        out += high
    elif isinstance(what, tuple):
        out, y = stairs(x0, 0, 0, what[0], what[1], H)
    else:
        y = round(H / math.tan(math.radians(what)) / 8) * 8
        out = [hull([(x0, 0, -16), (x1, 0, -16), (x0, y, -16), (x1, y, -16), (x0, 0, 0), (x1, 0, 0), (x0, y, H), (x1, y, H)], FLOOR)]
    return out + [box(x0, y, -16, x1, BACK, H, FLOOR)]


def hills():
    """Ridges across the strip's way, up and down at about 15 degrees."""
    out, half = [], WAVE // 2
    for k in range(int((BACK + 512) // WAVE)):
        y = -512 + k * WAVE
        out.append(hull([(-HILLS, y, -16), (0, y, -16), (-HILLS, y + WAVE, -16), (0, y + WAVE, -16), (-HILLS, y, 0), (0, y, 0),
                         (-HILLS, y + half, TOP), (0, y + half, TOP), (-HILLS, y + WAVE, 0), (0, y + WAVE, 0)], FLOOR))
    return out


def build():
    x0, x1, y0, y1, z1 = -HILLS, len(LANES) * LANE, -512, BACK, 352
    out = [box(x0 - 16, y0 - 16, -32, x1 + 16, y1 + 16, -16, FLOOR), box(x0 - 16, y0 - 16, z1, x1 + 16, y1 + 16, z1 + 16, CEIL),
           box(x0 - 16, y0 - 16, -16, x0, y1 + 16, z1, WALL), box(x1, y0 - 16, -16, x1 + 16, y1 + 16, z1, WALL),
           box(x0, y0 - 16, -16, x1, y0, z1, WALL), box(x0, y1, -16, x1, y1 + 16, z1, WALL),
           box(0, y0, -16, x1, 0, 0, FLOOR)]
    for i, (_, what) in enumerate(LANES):
        out += lane(i, what)
    out += hills()
    ents = [{"classname": "info_player_start", "origin": "1152 -400 24", "angle": "90"}]
    for x in range(x0 + 128, x1, 256):
        for y in (-256, 128, 512, 832):
            ents.append({"classname": "light", "origin": f"{x} {y} 300", "light": "700"})
    return out, ents


def main():
    brushes, ents = build()
    world = {"classname": "worldspawn", "mapversion": "220", "wad": "quakevr/wads/quakevr_dev.wad", "_tb_mod": "hipnotic;rogue;quakevr",
             "message": "Quake VR stairs and slopes", "worldtype": "2", "light": "150"}
    with open(OUT, "w", newline="\n") as f:
        f.write("// Game: Quake VR\n// Format: Valve\n// entity 0\n{\n" + "".join(f'"{k}" "{v}"\n' for k, v in world.items()))
        f.write("\n".join(TEXT(b) for b in brushes) + "\n}\n")
        for i, e in enumerate(ents):
            f.write(f"// entity {i + 1}\n{{\n" + "".join(f'"{k}" "{v}"\n' for k, v in e.items()) + "}\n")
    for i, (name, _) in enumerate(LANES):
        print(f"{name}: x {i * LANE + LANE // 2}")
    if "--compile" not in sys.argv:
        return 0
    work = os.path.join(ROOT, "scratch", NAME + "_build")
    os.makedirs(work, exist_ok=True)
    src, bsp = os.path.join(work, NAME + ".map"), os.path.join(work, NAME + ".bsp")
    shutil.copyfile(OUT, src)
    for cmd in ([os.path.join(TOOLS, "qbsp.exe"), "-nolog", "-nopercent", "-wadpath", ROOT, src, bsp],
                [os.path.join(TOOLS, "vis.exe"), "-nolog", "-nopercent", bsp],
                [os.path.join(TOOLS, "light.exe"), "-nolog", "-nopercent", "-lit", bsp]):
        r = subprocess.run(cmd, capture_output=True, text=True)
        bad = [l for l in (r.stdout + r.stderr).splitlines() if "WARNING" in l.upper() or "ERROR" in l.upper()]
        print(f"{os.path.basename(cmd[0])}: exit {r.returncode}" + "".join("\n  " + w for w in bad[:8]))
        if r.returncode:
            return 1
    for ext in (".bsp", ".lit"):
        shutil.copyfile(os.path.join(work, NAME + ext), os.path.join(ROOT, "quakevr", "maps", NAME + ext))
    return 0


def TEXT(b):
    """A brush as the .map has it."""
    return b if isinstance(b, str) else b.text()


if __name__ == "__main__":
    sys.exit(main())
