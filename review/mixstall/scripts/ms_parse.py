"""mixstall: snd_mixtrace's lines of one or more logs (PC console logs, Quest logcats), by block ("QR T <label>" /
"MST blast <tag>" opens one, "QR E" / "MST end" closes it). Per block: the mixes traced, their sums, the `top` longest
on a line each, the joins that waited, snd_mixstats' worst line and the profile's sound row.
Usage: ms_parse.py [--top N] [--csv out.csv] <log> [<log> ...]"""
import re
import sys

top = 3
csv = None
logs = []
a = sys.argv[1:]
while a:
    x = a.pop(0)
    if x == "--top":
        top = int(a.pop(0))
    elif x == "--csv":
        csv = a.pop(0)
    else:
        logs.append(x)

R_HEAD = re.compile(r"mixtrace (mix|longest) paint (\d+): ([\d.]+) ms on (.*?), ([\d.]+) queued; lock ([\d.]+) clock ([\d.]+) paint ([\d.]+) submit ([\d.]+)")
R_SOUND = re.compile(r"mixtrace   sound: (\d+) samples \(([\d.]+) ms\), lead (-?[\d.]+) ms, the device moved (-?[\d.]+) ms, (\d+) channels")
R_VOICES = re.compile(r"mixtrace   voices: ([\d.]+) ms \(choice ([\d.]+) render ([\d.]+)\), (\d+) voices x (\d+) frames, (\d+) started, (\d+) held")
R_LOOPS = re.compile(r"mixtrace   loops: sources (\d+) here \+ (\d+) helpers \(idle ([\d.]+) ms\), lanes (\d+) \+ (\d+) \(idle ([\d.]+) ms\)")
R_THREAD = re.compile(r"mixtrace   thread: cpu (-?[\d.]+) ms, preempted (-?\d+), waits (-?\d+), page faults (-?\d+)")
R_POOL = re.compile(r"mixtrace   (pool: .*)")
R_JOIN = re.compile(r"mixtrace join at (\S+) waited ([\d.]+) ms")
R_OPEN = re.compile(r"(?:QR T|MST blast) (\S+)")
R_CLOSE = re.compile(r"QR E|MST end")
R_WORST = re.compile(r"the worst: a mix ([\d.]+) ms, a join's wait ([\d.]+) ms.*at\s*$|the worst: a mix ([\d.]+) ms, a join's wait ([\d.]+) ms")
R_STATS = re.compile(r"snd_mixstats: .*?(\d+) paints, (\d+) underruns")
R_SOUNDROW = re.compile(r"^\s*(?:.*: )?\s*sound\s+([\d.]+)\s+([\d.]+)\s")

rows = []
for path in logs:
    name = path.replace("\\", "/").split("/")[-1].replace(".log", "")
    block = None
    blocks = {}
    order = []
    cur = None
    after = None  # the block just closed: its stats lines follow
    for ln in open(path, errors="replace"):
        ln = ln.rstrip("\r\n")
        m = R_OPEN.search(ln)
        if m and "mixtrace" not in ln:
            block = m.group(1)
            blocks[block] = {"mix": [], "join": [], "worst": None, "under": None, "sound": None, "longest": None}
            order.append(block)
            after = None
            continue
        if R_CLOSE.search(ln) and "mixtrace" not in ln:
            after = block
            block = None
            continue
        b = blocks.get(block or after)
        if b is None:
            continue
        m = R_HEAD.search(ln)
        if m:
            cur = {"kind": m.group(1), "seq": int(m.group(2)), "ms": float(m.group(3)), "thread": m.group(4),
                   "queued": float(m.group(5)), "lock": float(m.group(6)), "paint": float(m.group(8)), "pool": ""}
            if cur["kind"] == "mix":
                b["mix"].append(cur)
            else:
                b["longest"] = cur
            continue
        m = R_SOUND.search(ln)
        if m and cur:
            cur.update(samples=int(m.group(1)), soundms=float(m.group(2)), lead=float(m.group(3)), moved=float(m.group(4)),
                       channels=int(m.group(5)))
            continue
        m = R_VOICES.search(ln)
        if m and cur:
            cur.update(voicems=float(m.group(1)), choice=float(m.group(2)), render=float(m.group(3)), voices=int(m.group(4)),
                       frames=int(m.group(5)), started=int(m.group(6)), held=int(m.group(7)))
            continue
        m = R_LOOPS.search(ln)
        if m and cur:
            cur.update(srcHere=int(m.group(1)), srcHelp=int(m.group(2)), srcIdle=float(m.group(3)), laneHere=int(m.group(4)),
                       laneHelp=int(m.group(5)), laneIdle=float(m.group(6)))
            continue
        m = R_THREAD.search(ln)
        if m and cur:
            cur.update(cpu=float(m.group(1)), preempted=int(m.group(2)), waits=int(m.group(3)), faults=int(m.group(4)))
            continue
        m = R_POOL.search(ln)
        if m and cur:
            cur["pool"] = m.group(1)
            continue
        m = R_JOIN.search(ln)
        if m:
            b["join"].append((m.group(1), float(m.group(2))))
            continue
        if after:
            m = R_WORST.search(ln)
            if m and b["worst"] is None:
                g = [x for x in m.groups() if x is not None]
                b["worst"] = (float(g[0]), float(g[1]))
            m = R_STATS.search(ln)
            if m and b["under"] is None:
                b["under"] = int(m.group(2))
            m = R_SOUNDROW.search(ln)
            if m and b["sound"] is None and "spatial" not in ln:
                b["sound"] = (float(m.group(1)), float(m.group(2)))

    def one(r):
        return ("%6.2f ms %-16s q %5.2f | %4d smp moved %5.1f lead %5.1f | %2d v x %2d fr = %6.2f ms, %d new | src %d+%d lanes %d+%d idle %.2f"
                " | cpu %6.2f pre %d wait %d flt %d | %s"
                % (r["ms"], r["thread"], r["queued"], r.get("samples", 0), r.get("moved", 0), r.get("lead", 0), r.get("voices", 0),
                   r.get("frames", 0), r.get("voicems", 0), r.get("started", 0), r.get("srcHere", 0), r.get("srcHelp", 0),
                   r.get("laneHere", 0), r.get("laneHelp", 0), r.get("srcIdle", 0) + r.get("laneIdle", 0), r.get("cpu", -1),
                   r.get("preempted", 0), r.get("waits", 0), r.get("faults", 0), r["pool"][:70]))

    for lab in order:
        b = blocks[lab]
        mixes = b["mix"]
        painted = [r for r in mixes if r.get("samples", 0) > 0]
        worst = max([r["ms"] for r in mixes], default=0.0)
        jw = max([j[1] for j in b["join"]], default=0.0)
        print("== %s / %s: %d mixes traced (%d painted), longest %.2f ms; joins traced %d, longest %.2f ms; mixstats worst %s, underruns %s, "
              "profile sound avg/max %s" % (name, lab, len(mixes), len(painted), worst, len(b["join"]), jw, b["worst"], b["under"], b["sound"]))
        if painted:
            fr = sorted(r.get("frames", 0) for r in painted)
            mv = sorted(r.get("moved", 0) for r in mixes if r.get("moved", 0) > 0)
            print("   painted mixes: frames median %d max %d; device steps (ms) %s; on main %d of %d; with helpers %d of %d"
                  % (fr[len(fr) // 2], fr[-1], sorted(set(round(x, 1) for x in mv))[:6],
                     sum(1 for r in painted if r["thread"].startswith("main")), len(painted),
                     sum(1 for r in painted if r.get("srcHelp", 0) + r.get("laneHelp", 0) > 0), len(painted)))
        for r in sorted(mixes, key=lambda r: -r["ms"])[:top]:
            print("   " + one(r))
        if b["longest"]:
            print("   longest (stats): " + one(b["longest"]))
        for j in sorted(b["join"], key=lambda j: -j[1])[:3]:
            print("   join %s waited %.2f ms" % j)
        rows.append((name, lab, len(mixes), worst, jw, b["worst"], b["under"], b["sound"]))

if csv:
    with open(csv, "w") as f:
        f.write("log,block,mixes,worst_traced_mix_ms,worst_traced_join_ms,stats_worst_mix_ms,stats_worst_join_ms,underruns,sound_avg_ms,sound_max_ms\n")
        for name, lab, n, worst, jw, w, u, s in rows:
            f.write("%s,%s,%d,%.3f,%.3f,%s,%s,%s,%s,%s\n" % (name, lab, n, worst, jw, w[0] if w else "", w[1] if w else "",
                                                           u if u is not None else "", s[0] if s else "", s[1] if s else ""))
