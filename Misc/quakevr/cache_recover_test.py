"""cache_recover_test.py <agent> -- a start after an interrupted one (questcache, ROUND28): no cache file can stop it.

Three starts of e1m1 with their own cache folder (vr_cache_dir: <tree>/scratch/cache_recover_test, kept between runs;
the game prunes it):
  1. fills the cache (whatever is there already is read);
  2. after every cache file was damaged as a killed or interrupted write would leave it (cut in half, one byte changed,
     emptied, in turn), an hour-old unfinished write (`*.tmp`) put beside each, and gl_startup.log made to say the last
     start crashed after programs from their binaries: the start reaches the map, says it made damaged files again
     (`VR: N damaged <kind> cache file(s) made again`, vr_cache_info's "rejected") and set the program pack aside,
     and sweeps the stale temp files of the folders it uses;
  3. a normal start after it: the cache read (hits), nothing rejected, no pack set aside.
Ends on "cache_recover_test: N passed, M failed".
"""
import os
import re
import sys
from pathlib import Path

import qvrtest

TREE = Path(__file__).resolve().parents[2]
CACHE = TREE / "scratch" / "cache_recover_test"
STALE_SECONDS = 2 * 3600
# the products (vr_diskcache.cpp): a file each, or packs (a damaged pack's records made again)
KINDS = ["normalmaps", "gunpieces", "hulls", "ao", "rigs", "reliefmaps", "lightgrid", "navmesh"]
PACKED = ["dequant", "skinedges"]


def start(agent, tag):
    # (vr_cache_dir by the script: a command line's + isn't run before it; the program pack, read in VID_Init, stays in
    # the game folder's cache: the set-aside acts there)
    script = ("vr_cache_dir %s;volume 0;bgmvolume 0;map e1m1;wait15;god;wait90;vr_ao_finish;vr_glsafe_status;vr_cache_info;"
              "echo RECOVER_%s;quit" % (CACHE.as_posix(), tag))
    return qvrtest.run_sh(agent, ["-ExtraArgs", "-noudp",
                                  "-Script", script, "-Timeout", "300", "-QuitOn", "RECOVER_%s" % tag,
                                  "-Filter", "RECOVER_|Start-up log:|vr_cache_info|  [a-z]+ .*rejected|damaged|"
                                             "set aside|Host_Error|Sys_Error|rror"],
                          timeout=360)


def counts(text):
    """vr_cache_info's per-product lines: {kind: (read, rejected)}."""
    out = {}
    flat = re.sub(r"\s*\n\s*", " ", text)  # (run.sh wraps long lines)
    for m in re.finditer(r"\b(%s) +[^:]{0,80}?: \d+ files, [^;]*; this session (\d+) read .*? (\d+) rejected"
                         % "|".join(KINDS + PACKED), flat):
        out[m.group(1)] = (int(m.group(2)), int(m.group(3)))
    return out


def cache_files():
    return [p for p in CACHE.rglob("*") if p.is_file() and p.parent != CACHE and not p.name.endswith(".tmp")]


def damage(files):
    """Each file damaged in turn: cut in half, a byte in its middle changed, emptied."""
    for i, p in enumerate(sorted(files)):
        data = p.read_bytes()
        if i % 3 == 0:
            data = data[: len(data) // 2]
        elif i % 3 == 1 and data:
            mid = len(data) // 2
            data = data[:mid] + bytes([data[mid] ^ 0x41]) + data[mid + 1:]
        else:
            data = b""
        p.write_bytes(data)


def stale_temps(folders):
    made = []
    for d in folders:
        t = d / ("%s.0123.4567.tmp" % d.name)
        t.write_bytes(b"half a write")
        old = t.stat().st_mtime - STALE_SECONDS
        os.utime(t, (old, old))
        made.append(t)
    return made


def main(agent):
    passed, failed = 0, 0

    def check(ok, what):
        nonlocal passed, failed
        passed, failed = passed + (1 if ok else 0), failed + (0 if ok else 1)
        print("cache_recover_test: %s: %s" % ("PASS" if ok else "FAIL", what))

    CACHE.mkdir(parents=True, exist_ok=True)
    first = start(agent, "1")
    check("RECOVER_1" in first and "Host_Error" not in first, "the first start reaches the map")
    files = cache_files()
    check(len(files) >= 5, "the cache filled (%d files)" % len(files))
    check(any((CACHE / "ao").glob("*/seg-*.qpk")), "model occlusion bakes persisted as a pack")
    log = re.search(r"Start-up log: (.+)", first)
    check(log is not None, "the start-up log's path said")

    damage(files)
    temps = stale_temps(sorted({p.parent for p in files}))
    if log:
        Path(log.group(1).strip()).write_text(
            "== Quake VR test GL start-up log (cache_recover_test)\n"
            "      0.0 ms  safe mode: off\n"
            "    500.0 ms  shaders: set 1 begun (start-up)\n"
            "    600.0 ms  program world from its binary\n"
            "== crashed\n")
    second = start(agent, "2")
    (CACHE / "second_start.txt").write_text(second)
    c2 = counts(second)
    check("RECOVER_2" in second and "Host_Error" not in second and "Sys_Error" not in second,
          "after the damage, the start reaches the map")
    check(sum(r for _, r in c2.values()) > 0 and "damaged" in second,
          "damaged files refused and made again (%s)" % ", ".join("%s %d" % (k, v[1]) for k, v in c2.items() if v[1]))
    # (said in VID_Init, before the console's log: its own line in gl_startup.log; the second start's, read before the
    # third start writes it again)
    log2 = Path(log.group(1).strip()).read_text(errors="replace") if log else ""
    check("packs of the program cache set aside" in log2 and "== ended" in log2,
          "the program pack set aside after the crash with binaries (gl_startup.log), the start ended well")
    swept = [t for t in temps if not t.exists()]
    check(len(swept) >= 1, "stale temp files swept (%d of %d; the rest in folders this start didn't use)"
          % (len(swept), len(temps)))

    third = start(agent, "3")
    (CACHE / "third_start.txt").write_text(third)
    c3 = counts(third)
    check("RECOVER_3" in third and "Host_Error" not in third, "the next start reaches the map")
    check(sum(r for r, _ in c3.values()) > 0, "the next start reads the cache (%d hits)" % sum(r for r, _ in c3.values()))
    check(c3.get("ao", (0, 0))[0] > 0, "model occlusion records read after recovery")
    log3 = Path(log.group(1).strip()).read_text(errors="replace") if log else ""
    check("set aside" not in log3, "no pack set aside on the next start")
    # A damaged file is refused, then made again: the next start refuses none of what every load of the map reads
    # (its skins, trees, rigs, light grid, poses); only occlusion bakes and gun pieces the second start didn't ask for
    # (they differ from start to start), fewer than the second refused.
    again = [k for k in ("normalmaps", "hulls", "rigs", "reliefmaps", "lightgrid") + tuple(PACKED)
             if c3.get(k, (0, 0))[1]]
    r2, r3 = sum(r for _, r in c2.values()), sum(r for _, r in c3.values())
    check(not again and r3 < r2, "the files made again read on the next start (refused again: %s; %d < %d)"
          % (again, r3, r2))
    print("cache_recover_test: %d passed, %d failed" % (passed, failed))
    sys.exit(1 if failed else 0)


if __name__ == "__main__":
    main(sys.argv[1])
