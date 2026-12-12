"""questr29: a Quest launch's logcat summed up. Usage: qr29_parse.py <logcat> [...]
Per "QR T <label>" / "QR AB <label>" / "QR BASE" block: the perf test's lines (worst carve frame, the frame's CPU, the
hole's frames and ms, the frame periods over 27.8 ms), carveperf_sum (carve p99 / worst), each vr_profile_report
(fps, worst, missed, CPU busy, GPU avg/max, draws), VrApi's seconds (FPS, App GPU ms, clocks, temperature), the
verdict lines, the hashes, the hitch lines over 27.8 ms and the compositor's fence timeouts."""
import re
import sys

REP = re.compile(r"vr_profile_report: (\S+), the last ([\d.]+) s: (\d+) frames, ([\d.]+) ms apart \(([\d.]+) fps; "
                 r"worst ([\d.]+)\).*?; (\d+) missed a refresh, (\d+) hitches")
VRAPI = re.compile(r"FPS=(\d+)/(\d+).*?CPU4/GPU=([\d-]+)/([\d-]+),(\d+)/(\d+)MHz.*?Temp=([\d.]+)C.*?App=([\d.]+)ms.*?"
                   r"CPU&GPU=([\d.]+)ms")
KEEP = re.compile(r"geomodx: (perf|sweep)|carveperf_(sum|worst|steps)|[a-z_0-9]+: [0-9]+ passed, [0-9]+ failed|geomodnet_(hash|xplat)|"
                  r"^drill_|^MA\|.*(swing|hit)|Unknown command|hitch [0-9.]+ ms|\"vr_(dynres|render_scale)\" is|FAIL")


def body(ln):
    i = ln.find("): ")
    return ln[i + 3:] if i >= 0 else ln


def med(v):
    v = sorted(v)
    return v[len(v) // 2] if v else 0.0


def main():
    for path in sys.argv[1:]:
        print("==", path.replace("\\", "/").split("/")[-1])
        raw = [l.rstrip("\n") for l in open(path, encoding="utf-8", errors="replace")]
        vr, rep, fences, crashes, fps_all = [], None, 0, 0, []
        # (VrApi's lines come from the shell's process too: only the game's count)
        pm = next((re.search(r"QuakeVR \(\s*(\d+)\)", r) for r in raw if "I/QuakeVR" in r), None)
        pid = pm.group(1) if pm else None
        raw = [r for r in raw if "VrApi" not in r or pid is None or re.search(r"VrApi\s+\(\s*%s\)" % pid, r)]
        gpu, busy = ("?", "?"), ("?", "?")
        hitch = 0
        for r in raw:
            ln = body(r)
            if "FenceChecker" in r and "timed out" in r:
                fences += 1
                continue
            if re.search(r"Fatal signal|Abort message", r):
                crashes += 1
                print("  CRASH " + ln[:200])
            m = VRAPI.search(r)
            if m:
                vr.append(m.groups())
                fps_all.append(int(m.group(1)))
                continue
            m = re.search(r"echo: QR (T|AB|BASE)(.*)|^QR (T|AB|BASE)(.*)", ln)
            if m:
                print(" -- " + ln.strip()[:80])
                continue
            m = REP.search(ln)
            if m:
                rep = m.groups()
                recent = vr[-4:]
                continue
            if rep is not None:
                s = ln.strip()
                fm = re.match(r"frame\s+([\d.]+)\s+([\d.]+)\s+[\d.]+%\s+([\d.]+)\s+([\d.]+)", s)
                if fm:
                    gpu = (fm.group(3), fm.group(4))
                bm = re.search(r"CPU busy \(less waiting\) ([\d.]+), worst ([\d.]+)", s)
                if bm:
                    busy = bm.groups()
                dm = re.search(r"draw calls (\d+)/(\d+)", s)
                if dm:
                    app = [float(x[7]) for x in recent]
                    clk = "%s/%s MHz T%s lvl %s/%s" % (recent[-1][4], recent[-1][5], recent[-1][6], recent[-1][2],
                                                       recent[-1][3]) if recent else "-"
                    print("  report %ss: %s fps (%s ms, worst %s), missed %s, hitches %s | CPU busy %s (worst %s) | GPU %s "
                          "(max %s) | draws %s | VrApi App med %.2f, %s"
                          % (rep[1], rep[4], rep[3], rep[5], rep[6], rep[7], busy[0], busy[1], gpu[0], gpu[1],
                             dm.group(1), med(app), clk))
                    rep = None
                continue
            if KEEP.search(ln):
                hm = re.search(r"hitch ([\d.]+) ms", ln)
                if hm:
                    if float(hm.group(1)) < 27.8:
                        continue
                    hitch += 1
                    if hitch > 12:
                        continue
                print("  " + ln.strip()[:250])
        print("  VrApi: %d seconds, FPS median %s, min %s; fence timeouts %d; hitch lines over 27.8 ms: %d; crashes %d"
              % (len(fps_all), med(fps_all), min(fps_all) if fps_all else 0, fences, hitch, crashes))


main()
