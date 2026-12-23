# screen_verdicts_test.py <agent> [--dry] [--game <mg1,...>] [--shots] -- the breakable computer screens
# (quakevr/data/screens.txt) held to the engine. The list is the one source (the Texture Tweaks window writes it, a
# review's answers are added to it):
# - it is as the game writes it, sorted, a line a picture; what differs from the review of 2026-12-20 is listed, not a
#   failure (changed in the window since);
# - every picture of its names in the games' maps, animation and switched-off frames too: its screens exactly the list's
#   areas, each one region (a name's other pictures, and what the review called no screen: none). A `guess` line's are
#   the game's own to find: not checked here (vr_texstudio test screens);
# - on the maps' faces, shots all over each screen's glass meet that one screen, shots round it (its bezel, the wall) no
#   screen (vr_shootlights_test screens);
# - --shots (or no --game): on a map of each game one screen is shot on its frame (whole), then in a corner (all of it
#   broken, nothing else), saved and loaded (vr_shootlights_test screens_shot); Quake's buttons: shootlights6_test.sh.
# The fewest maps that hold every picture; several runs at once, each in its lane's game folder.
# Ends on "screen_verdicts_test: N passed, M failed".
import collections, concurrent.futures, os, queue, re, sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import apply_screen_verdicts as answers
import lamp_verdicts_test as lamps
import make_lamp_review as review
import qvrtest

TREE, MAPS_A_RUN, LANES = lamps.TREE, lamps.MAPS_A_RUN, 4
BASE = lamps.verdicts.base
# on these maps the faces show the bezel alone, no glass
FRAMES = {("ad_ac", "ac_console4"), ("ad_ac", "ac_console7")}
# Screens shot out: (the game, a map of it, the texture)
SHOTS = (("id1", "e1m1", "twall2_2"), ("hipnotic", "hip1m1", "twall2_1"), ("rogue", "start", "slip1"), ("mg1", "mge5m2", "comp5_4"),
         ("mg3", "map3", "mg_comp1"), ("ad", "ad_tfuma", "+0techs_1puter2"), ("quoth", "e1m1quoth", "twall2_2"),
         ("ad", "ad_crucial", "+0globe_displ"), ("ad", "ad_s1m1", "soctwall2b"), ("quoth", "e1m1quoth", "wir_la5"))


def fnv(data):
    """The engine's 64-bit FNV-1a."""
    h = 14695981039346656037
    for x in data:
        h = (h ^ x) * 1099511628211 & 0xffffffffffffffff
    return "%016x" % h


def mask_of(areas, w, h):
    """Each texel's screen (255 none), as the engine's screenMask; the first area there has it."""
    m = bytearray(b"\xff") * (w * h)
    for k, a in enumerate(areas):
        x0, y0, x1, y1, corner = (list(map(int, a.split(","))) + [0])[:5]
        for y in range(y0, y1):
            for x in range(x0, x1):
                if min(x - x0, x1 - 1 - x) + min(y - y0, y1 - 1 - y) >= corner and m[y * w + x] == 255:
                    m[y * w + x] = k
    return bytes(m)


def local_maps():
    """{(game, map): ({name, lower: (name, w, h, the picture's fnv's key)}, the faces' names)}; the pictures by that key"""
    out, pictures, loads = {}, {}, lamps.base_maps()
    for game, paks in review.SOURCES:
        for p in paks:
            for name, d in review.pak_entries(p) if os.path.exists(p) else ():
                low = os.path.basename(name.lower())
                if not (name.lower().startswith("maps/") and low.endswith(".bsp")) or low.startswith("b_") or (
                        lamps.NOT_MAPS.fullmatch(low[:-4])) or (game == "id1" and low[:-4] not in loads):
                    continue
                tex = {}
                for n, px in review.bsp_textures(d):
                    if BASE(n.lower()) in NAMES:
                        key = (px.shape, px.tobytes())
                        tex[n.lower()] = (n, px.shape[1], px.shape[0], pictures.setdefault(key, len(pictures)))
                if tex:
                    out[(game, low[:-4])] = (tex, lamps.bsp_faces(d))
    return out, {v: k[1] for k, v in pictures.items()}


HEAD, SCREENS = answers.read_screens()
AREAS, VERDICTS = answers.read_areas(), answers.read_verdicts()
NAMES = {k[0] for k in AREAS} | {k[0] for k in SCREENS}


def main(agent, dry, games, shots):
    t = qvrtest.Tally("screen_verdicts_test")
    again = "%s/scratch/screens_again.txt" % TREE
    answers.write_screens(again, HEAD, SCREENS)
    t.check(open(again, "rb").read() == open(answers.SCREENS, "rb").read(), "screens.txt sorted, a line a picture, LF")
    reviewed = {(*k[:3], AREAS[k][0]): AREAS[k][1] if v[0] == "yes" else None for k, v in VERDICTS.items()}
    since = sorted(k for k in set(reviewed) | set(SCREENS) if reviewed.get(k) != SCREENS.get(k))
    print("screen_verdicts_test: %d lines, %d other than the review of 2026-12-20: %s" % (
        len(SCREENS), len(since), " ".join("%s:%dx%d:%s" % k for k in since)))
    listed = collections.defaultdict(list)  # (name, w, h) -> [(picture, areas)], a picture's own line before the * one
    for k in sorted(SCREENS, key=lambda k: k[3] == "*"):
        listed[k[:3]].append((k[3], [] if SCREENS[k] == ["none"] else SCREENS[k]))
    maps, pictures = local_maps()
    hashes, want = {}, {}

    def wanted(low, w, h, picture):
        """What the engine is to say of that picture: 'screens texels hash'."""
        key = (BASE(low), w, h, picture)
        if key not in want:
            want[key] = "0 0 -"
            for of, areas in listed.get(key[:3], ()):
                if of != "*" and picture not in hashes:
                    hashes[picture] = fnv(pictures[picture])
                if of in ("*", hashes.get(picture)):
                    m = mask_of(areas, w, h) if areas != ["guess"] else b""
                    want[key] = ("%d %d %s" % (len(areas), len(m) - m.count(255), fnv(m)) if areas else "0 0 -") if m else None
                    break
        return want[key]

    # every picture of every frame once, on a face where some map has it on one
    at = collections.defaultdict(set)
    for m, (tex, faces) in maps.items():
        for low, (_, w, h, pic) in tex.items():
            at[(low, pic)].add((low not in faces, m))
    lines, left = collections.defaultdict(list), set(at)
    where = collections.defaultdict(set)
    for k, ms in at.items():
        faced = any(not off for off, _ in ms)
        for off, m in ms:
            if not off or not faced:
                where[m].add(k)
    while left:
        m = max(sorted(where), key=lambda x: len(where[x] & left))
        for low, pic in sorted(where[m] & left):
            n, w, h, _ = maps[m][0][low]
            if wanted(low, w, h, pic):
                lines[m].append("%s %s %s %d" % (m[1], n, wanted(low, w, h, pic), low in maps[m][1] and (m[1], low) not in FRAMES))
        left -= where[m]
    here = {BASE(low) for low, _ in at}
    yes = {k[0] for k in SCREENS}
    for n in sorted(yes - here):
        print("screen_verdicts_test: NOT CHECKED (no map of it the test base loads): %s" % n)
    print("screen_verdicts_test: %d of %d screens' names, %d pictures on %d maps" % (len(yes & here), len(yes), len(at), len(lines)))
    runs = []
    for game in sorted({g for g, _ in lines}):
        ms = sorted(m for m in lines if m[0] == game)
        if not games or game in games:
            runs += [(game, [x for m in ms[i:i + MAPS_A_RUN] for x in lines[m]], "") for i in range(0, len(ms), MAPS_A_RUN)]
    if shots or not games:
        runs += [(g, [m], x) for g, m, x in SHOTS if not games or g in games]
    lanes = queue.Queue()
    for k in range(LANES):
        lanes.put(k)

    def play(job):
        k, (game, mine, shot) = job
        start = "vr_campaign_native %s;wait30;map %s;wait15;" % (game, mine[0].split()[0])
        if shot:
            what, wait, script = "screens_shot", 240, start + "god;notarget;vr_shootlights_test screens_shot " + shot
        else:
            path = "%s/scratch/screen_verdicts_%d_%s.txt" % (TREE, k, game)
            with open(path, "w", encoding="utf-8", newline="\n") as f:
                f.write("\n".join(mine) + "\n")
            what, script = "screens", start + "vr_shootlights_test screens " + path
            wait = 90 + 20 * len({x.split()[0] for x in mine})
        if dry:
            return game, what, "%s %s %s" % (game, what, mine[0] if shot else "%d lines" % len(mine))
        lane = lanes.get()
        try:
            return game, what, qvrtest.run_sh(agent, [
                "-Filter", "^screens|ENGINE|TIMEOUT|campaign", "-QuitOn", "^%s: [0-9]+ passed" % what,
                "-Timeout", str(wait), "-Script", script], env=qvrtest.lane_env(lane))
        finally:
            lanes.put(lane)

    if not dry:
        missing = qvrtest.prepare_lanes(agent, LANES, TREE + "/scratch")
        t.check(not missing, "the lanes' game folders made %s" % missing)
    with concurrent.futures.ThreadPoolExecutor(LANES) as pool:
        for game, what, out in pool.map(play, enumerate(runs)):
            if dry:
                print(out)
                continue
            for line in out.splitlines():
                if re.search(r"FAIL|ENGINE|TIMEOUT|not read|not a texture", line):
                    print("  " + line)
            m = re.search(r"^%s: (\d+) passed, (\d+) failed" % what, out, re.M)
            t.check(m is not None, "%s %s: the engine's verdict" % (game, what))
            if m:
                t.passed, t.failed = t.passed + int(m[1]), t.failed + int(m[2])
                shot = sum(int(x) for x in re.findall(r"on the faces, (\d+) shots", out))
                print("screen_verdicts_test: %s %s: %s passed, %s failed%s" % (
                    game, what, m[1], m[2], ", %d shots" % shot if shot else ""), flush=True)
            else:
                print(out[-1500:])
    return t.verdict()


if __name__ == "__main__":
    a = sys.argv[1:]
    g = a[a.index("--game") + 1].split(",") if "--game" in a else []
    sys.exit(main(a[0], "--dry" in a, g, "--shots" in a))
