# lamp_verdicts_test.py <agent> [--dry] [--game <mg1,...>] -- his lamp review (lampverdicts, 2026-12-18) held to the
# engine: every texture of his exports (lamp_verdicts_1218.txt; lamp_verdicts_rest_1218.txt and _rest2_, the shorter
# page's, partial) he called a light has lamps a shot breaks, with the very mask the page showed him (..._masks.txt),
# every one he called wrong has none; and the marks shipped are his verdicts. One he called "repaint" (a light, the
# page's mask wrong) has lamps, with any mask; if the page showed none on it, none until lamp_paint.txt has it.
# - The maps: the fewest that hold every texture (each pixel variant of a name), and for every light's animation frame
#   that a map's faces carry a map of it (an unlit frame: its lit frame's lamps, lamps on the faces).
# - One engine run a game (vr_campaign_native; Arcane Dimensions: vr_campaign_native ad), vr_shootlights_test verdicts
#   going map after map. Textures whose game is not on this machine are listed, and not counted as passed.
# lamp_verdicts_1218_same.txt: textures he did not mark with the very pixels of ones he did, given the same verdict.
# Ends on "lamp_verdicts_test: N passed, M failed".
import collections, concurrent.futures, hashlib, os, queue, re, sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import apply_lamp_verdicts as verdicts
import make_lamp_review as review
import qvrtest

TREE = os.path.dirname(os.path.dirname(HERE)).replace("\\", "/")
MAPS_A_RUN = 8
# on these maps the light's faces show none of its lamps (bz2_5g's: 8% of a strip of 8 texels): nothing to break there
UNLIT_FACES = {("ad_tfuma", "bz2_5g"), ("ad_mountain", "bblight"), ("hip1m4", "comp1_6"), ("e1m6", "light1_7"),
               ("ad_tfuma", "speedbz_mtrimly"), ("start", "sym10_2"), ("tim14", "tlight02"), ("horde7", "baselt_c")}
NOT_MAPS = re.compile(r"glass\d+")  # (Arcane Dimensions' glass pieces: brush models, the game does not spawn them)
LANES = 4  # runs at once, each in its lane's game folder
# his verdicts, and the pictures he gave them on
ROWS = ("lamp_verdicts_1218.txt", "lamp_verdicts_1218_same.txt", "lamp_verdicts_rest_1218.txt", "lamp_verdicts_rest2_1218.txt",
        "lamp_verdicts_1220.txt")
MASKS = ("lamp_verdicts_1218_masks.txt", "lamp_verdicts_rest_1218_masks.txt", "lamp_verdicts_rest2_1218_masks.txt")
PAINTED_MASKS = "lamp_verdicts_1220_masks.txt"  # his words on lights the page did not show: their paint, to the texel
TAKE = {"button_0": "wrong", "light_sf24": "light", "r_cruxluminis": "light", "slip": "light"}  # (the author's words; slip: their own change of 2026-12-20, 57c66e4d49)

# his decision over his own rows (2026-12-18, after the review): "No button should break". Pictures of a button or a
# switch you press: no lamps on any brush. (A light's own texture that a map also puts on a func_button keeps its
# verdict: the engine never breaks a button's faces, vr_shootlights_server.cpp's isButton, shootlights6_test.sh.)
NO_BUTTON_BREAKS = {"_switch_1": "wrong", "newspd_but1": "wrong", "speedbz_but1": "wrong"}


def bsp_faces(b):
    """The names (lower) of the textures the map's faces carry."""
    lump = lambda i: review.struct.unpack_from("<ii", b, 4 + i * 8)
    to, tl = lump(2)
    if tl <= 0:
        return set()
    get = review.struct.unpack_from
    names = []
    for i in range(get("<i", b, to)[0]):
        o = get("<i", b, to + 4 + i * 4)[0]
        names.append(b[to + o:to + o + 16].split(b"\0")[0].decode("latin-1").lower() if o >= 0 else "")
    io, il = lump(6)
    info = [get("<i", b, io + i * 40 + 32)[0] for i in range(il // 40)]
    fo, fl = lump(7)
    size, at, kind = (28, 16, "<i") if b[:4] in (b"BSP2", b"2PSB") else (20, 10, "<h")
    used = {get(kind, b, fo + i * size + at)[0] for i in range(fl // size)}
    return {names[info[t]] for t in used if 0 <= t < len(info) and 0 <= info[t] < len(names)}


def base_maps():
    """The maps of the test base's id1: an older release's, without the newer one's own (dm8, test_obstacles)."""
    paks = ["%s/qbase/id1/pak%d.pak" % (qvrtest.KIT, i) for i in (0, 1)]
    return {os.path.basename(n.lower())[:-4] for p in paks if os.path.exists(p) for n, _ in review.pak_entries(p)
            if n.lower().startswith("maps/") and n.lower().endswith(".bsp")}


def local_maps():
    """{(game, map): ({name, lower: (name, pixels' hash)}, the faces' names)} of the paks here."""
    out, loads = {}, base_maps()
    for game, paks in review.SOURCES:
        for p in paks:
            if os.path.exists(p):
                for name, d in review.pak_entries(p):
                    low = name.lower()
                    if low.startswith("maps/") and low.endswith(".bsp") and not os.path.basename(low).startswith("b_") and (
                            not NOT_MAPS.fullmatch(os.path.basename(low)[:-4])) and (
                            game != "id1" or os.path.basename(low)[:-4] in loads):
                        tex = {n.lower(): (n, hashlib.md5(px.tobytes()).hexdigest()[:12]) for n, px in review.bsp_textures(d)}
                        out[(game, os.path.basename(low)[:-4])] = (tex, bsp_faces(d))
    return out


def main(agent, dry, games):
    t = qvrtest.Tally("lamp_verdicts_test")
    rows = [r for name in ROWS for r in verdicts.read_rows(HERE + "/" + name)]
    marks, liquids, noted, refused = verdicts.decide(rows, {**TAKE, **NO_BUTTON_BREAKS})
    t.check(not refused and not noted, "every row decided %s" % (refused + noted))
    shipped = {}
    for line in open(verdicts.MARKS, encoding="utf-8"):
        w = line.split()
        if w and not w[0].startswith("//"):
            shipped[w[0].lower()] = dict(zip(w[1::2], w[2::2])).get("lightshoot")
    wrong_marks = [n for low, (n, v) in marks.items() if shipped.get(low) != v]
    t.check(not wrong_marks, "geomod_textures.txt has his verdicts (not: %s)" % wrong_marks)

    masks = {}  # (name, hash) -> (texels, fnv)
    for name in MASKS:
        for line in open(HERE + "/" + name, encoding="utf-8"):
            if not line.startswith("# "):
                n, h, _, _, texels, fnv = line.split()
                masks[(n.lower(), h)] = (n, texels, fnv)
    # (a texture he painted lamps on by hand in vr_texstudio, after the page: his paint is the later word -- lamps there,
    # not the page's mask; shootlights6: mg_tech04_8g, "Paint" 20dd3fc77e)
    painted = {x.split()[0].lower() for x in open(TREE + "/quakevr/data/lamp_paint.txt", encoding="utf-8")
               if x.strip() and not x.startswith("//")}
    repaint = {n.lower() for n, v, _ in rows if v == "repaint"}
    unpainted = set()  # (repaint, the page showed no lamp on it, and not painted yet)
    for k, (n, texels, _) in list(masks.items()):
        if k[0] in painted or k[0] in repaint:
            masks[k] = (n, "-", "-")
            if k[0] not in painted and texels == "0":
                unpainted.add(k[0])
    for line in open(HERE + "/" + PAINTED_MASKS, encoding="utf-8"):
        if not line.startswith("# "):
            n, h, _, _, texels, fnv = line.split()
            t.check(n.lower() in painted, "%s painted in lamp_paint.txt" % n)
            masks[(n.lower(), h)] = (n, texels, fnv)
    if unpainted:
        print("lamp_verdicts_test: lights still to be painted, no lamps until then: %s" % " ".join(sorted(unpainted)))
    lit = lambda low: low not in unpainted and verdicts.base(low) in marks and marks[verdicts.base(low)][1] == "1"
    maps = local_maps()
    lines = collections.defaultdict(list)  # (game, map) -> lines
    # the rows' textures: the fewest maps
    where = collections.defaultdict(set)
    for m, (tex, _) in maps.items():
        for low, (_, h) in tex.items():
            if (low, h) in masks:
                where[m].add((low, h))
    left = set(masks)
    while left:
        m = max(sorted(where), key=lambda x: len(where[x] & left), default=None)
        if m is None or not where[m] & left:
            break
        for low, h in sorted(where[m] & left):
            n, texels, fnv = masks[(low, h)]
            on = "1" if low in maps[m][1] and (m[1], low) not in UNLIT_FACES else "0"
            lines[m].append("%s %s %s %s %s %s" % (m[1], n, *(("1", texels, fnv) if lit(low) else ("0", "-", "-")), on))
        left -= where[m]
    # a light whose map above has it on no face, or on faces that show no lamp: on one that does, if any
    seen = {x.split()[1].lower() for v in lines.values() for x in v if x.endswith(" 1")}
    for low, h in sorted(masks):
        if lit(low) and low not in seen:
            m = next((m for m in sorted(maps, key=lambda m: (m not in lines, m))
                      if low in maps[m][1] and maps[m][0].get(low, ("", ""))[1] == h and (m[1], low) not in UNLIT_FACES), None)
            if m:
                seen.add(low)
                lines[m].append("%s %s 1 %s %s 1" % (m[1], masks[(low, h)][0], *masks[(low, h)][1:]))
            else:
                print("lamp_verdicts_test: no map here shows its lamps on a face: %s" % masks[(low, h)][0])
    # a light's frames on faces: each once, with lamps there
    done = set()
    for m in sorted(maps, key=lambda m: (m not in lines, m)):
        tex, faces = maps[m]
        for low in sorted(faces):
            if low[:1] in ("+", "-") and lit(low) and low in tex and (low, tex[low][1]) not in done:
                done.add((low, tex[low][1]))
                lines[m].append("%s %s 1 - - 1" % (m[1], tex[low][0]))
    print("lamp_verdicts_test: %d rows, %d marks; %d textures on %d maps; %d frames on faces" % (
        len(rows), len(marks), len(masks) - len(left), len(lines), len(done)))
    for k in sorted(left):
        print("lamp_verdicts_test: NOT CHECKED (no map of it the test base loads): %s %s" % (masks[k][0], k[1]))
    runs = []  # (game, its lines): a few maps a run (a run keeps every map's models: Arcane Dimensions' 14th ran out)
    for game in sorted({g for g, _ in lines}):
        if games and game not in games:
            continue
        ms = sorted(m for m in lines if m[0] == game)
        runs += [(game, [x for m in ms[i:i + MAPS_A_RUN] for x in lines[m]]) for i in range(0, len(ms), MAPS_A_RUN)]
    lanes = queue.Queue()
    for k in range(LANES):
        lanes.put(k)

    def play(job):
        """One run: (game, its maps, the engine's lines)."""
        k, (game, mine) = job
        path = "%s/scratch/lamp_verdicts_%d_%s.txt" % (TREE, k, game)
        with open(path, "w", encoding="utf-8", newline="\n") as f:
            f.write("\n".join(mine) + "\n")
        nmaps = len({x.split()[0] for x in mine})
        if dry:
            return game, nmaps, "%s %d maps %d lines" % (game, nmaps, len(mine))
        script = "vr_campaign_native %s;wait30;map %s;wait15;vr_shootlights_test verdicts %s" % (game, mine[0].split()[0], path)
        lane = lanes.get()
        try:
            return game, nmaps, qvrtest.run_sh(agent, [
                "-Filter", "lamp_verdicts|ENGINE|TIMEOUT|campaign", "-QuitOn", "^lamp_verdicts: [0-9]+ passed",
                "-Timeout", str(90 + 20 * nmaps), "-Script", script], env=qvrtest.lane_env(lane))
        finally:
            lanes.put(lane)

    if not dry:
        missing = qvrtest.prepare_lanes(agent, LANES, TREE + "/scratch")
        t.check(not missing, "the lanes' game folders made %s" % missing)
    with concurrent.futures.ThreadPoolExecutor(LANES) as pool:
        for game, nmaps, out in pool.map(play, enumerate(runs)):
            if dry:
                print(out)
                continue
            for line in out.splitlines():
                if re.search(r"FAIL|ENGINE|TIMEOUT|  face ", line):
                    print("  " + line)
            m = re.search(r"^lamp_verdicts: (\d+) passed, (\d+) failed", out, re.M)
            maps_done = len(re.findall(r"^lamp_verdicts: (?!- )\S+ done", out, re.M))
            t.check(m and maps_done == nmaps, "%s: the engine's verdict (%d of %d maps)" % (game, maps_done, nmaps))
            if m:
                t.passed, t.failed = t.passed + int(m[1]), t.failed + int(m[2])
                print("lamp_verdicts_test: %s: %s passed, %s failed, %d maps" % (game, m[1], m[2], nmaps), flush=True)
            else:
                print(out[-1500:])
    print("lamp_verdicts_test: %d textures not checked" % len(left))
    return t.verdict()


if __name__ == "__main__":
    a = sys.argv[1:]
    g = a[a.index("--game") + 1].split(",") if "--game" in a else []
    sys.exit(main(a[0], "--dry" in a, g))
