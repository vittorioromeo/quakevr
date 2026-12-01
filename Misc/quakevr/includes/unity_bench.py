"""unity_bench.py -- game unity groups ON vs OFF, timed builds (docs/vr-port/BUILD_SPEED.md, "unitybench").

    python unity_bench.py <on_tree> <off_tree> <rep> [steps] [--stats] [--keep]

<on_tree> builds with QVR_GAME_UNITY default (8), <off_tree> (a second checkout of the same commit, e.g.
`git worktree add --detach <on_tree>/scratch/ub_off HEAD`) with QVR_GAME_UNITY=0: two trees, so both stay incremental.
steps: comma list of kit_cold,kit_warm,kit_inc,vs_full,vs_inc,prime (default all but prime; run prime once first).
kit path: CMake + Ninja with ccache (QVR_CCACHE) and the kit build.sh ccache environment (Release no-LTO, no PCH, ccache; cold = CCACHE_RECACHE),
no CPU pool or checks. vs path: his Visual Studio path (Release no-LTO, PCH on, no cache).
kit_inc / vs_inc: one engine .cpp, one VR header, one game .cpp, one game header (EDITS), each with a new unused constant
appended (a code change: a comment-only edit is a ccache preprocessed-mode hit); the files are restored at the end.
Each build runs in a Windows job object: wall, total CPU of every process (Ninja, ccache, clang-cl, link), the
other processes' load on the machine meanwhile. --stats: ccache's per-compile results (stats_log) too, for counting
hits and misses only (the file tracker logs the stats file, and a Rebuild's Clean deletes it). One JSON line a build in
<on_tree>/scratch/unity_bench/results[_stats].jsonl (unity_bench_table.py prints the medians). A/B order alternates by
rep (odd: ON first). Each call well under 40 min: the kit and vs halves of a rep as separate calls on a busy machine.
"""
import ctypes, ctypes.wintypes as wt, json, os, subprocess, sys, time

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), ".."))
import qvr_paths  # noqa: E402

CMAKE = qvr_paths.find_cmake()
CCACHE = r"C:\OHWorkspace\tools\ccache\masq\ccache.exe"
ON = os.path.abspath(sys.argv[1])
OFF = os.path.abspath(sys.argv[2])
LOGS = os.path.join(ON, "scratch", "unity_bench")
OUT = os.path.join(LOGS, "results.jsonl")
EDITS = {  # case -> file (relative to the tree)
    "eng_cpp": r"Quake\vr\vr_hands.cpp",
    "vr_hdr": r"Quake\vr\vr_hands.hpp",
    "game_cpp": r"Quake\game\combat.cpp",
    "game_hdr": r"Quake\game\decls\vr_melee.h",
}
k32 = ctypes.WinDLL("kernel32", use_last_error=True)
k32.CreateJobObjectW.restype = wt.HANDLE
k32.AssignProcessToJobObject.argtypes = [wt.HANDLE, wt.HANDLE]
k32.QueryInformationJobObject.argtypes = [wt.HANDLE, ctypes.c_int, ctypes.c_void_p, wt.DWORD, ctypes.c_void_p]


class Acct(ctypes.Structure):
    _fields_ = [("TotalUserTime", ctypes.c_int64), ("TotalKernelTime", ctypes.c_int64),
                ("ThisPeriodTotalUserTime", ctypes.c_int64), ("ThisPeriodTotalKernelTime", ctypes.c_int64),
                ("TotalPageFaultCount", wt.DWORD), ("TotalProcesses", wt.DWORD), ("ActiveProcesses", wt.DWORD),
                ("TotalTerminatedProcesses", wt.DWORD)]


def sys_times():
    i, k, u = ctypes.c_uint64(), ctypes.c_uint64(), ctypes.c_uint64()
    ctypes.windll.kernel32.GetSystemTimes(ctypes.byref(i), ctypes.byref(k), ctypes.byref(u))
    return i.value, k.value + u.value  # kernel includes idle


def statslog(path):
    hit = miss = other = 0
    if os.path.exists(path):
        for line in open(path, encoding="utf-8", errors="replace"):
            line = line.strip()
            if not line or line.startswith("#"):
                continue
            if line in ("direct_cache_hit", "preprocessed_cache_hit"):
                hit += 1
            elif line == "cache_miss":
                miss += 1
            elif line in ("recache",):
                miss += 1
    return hit, miss


def build(cfg, path, case, rebuild, recache=False):
    tree = ON if cfg == "on" else OFF
    label = f"{path}_{case}_{cfg}_r{REP}"
    # (CMake + Ninja, the preset release's settings, a folder per path: build/ub-kit, build/ub-vs; configured once)
    bdir = os.path.join(tree, "build", "ub-" + path)
    if not os.path.isfile(os.path.join(bdir, "build.ninja")):
        conf = [CMAKE, "--preset", "release", "-B", bdir] + (["-DQVR_GAME_UNITY=0"] if cfg == "off" else [])
        if path == "kit":
            conf += ["-DQVR_CCACHE=" + CCACHE, "-DQVR_PCH=OFF"]
        subprocess.run(conf, cwd=tree, check=True, stdout=subprocess.DEVNULL)
    args = [CMAKE, "--build", bdir] + (["--clean-first"] if rebuild else [])
    env = dict(os.environ)
    for k in ("CCACHE_RECACHE", "CCACHE_STATSLOG", "_CL_"):
        env.pop(k, None)
    env["QVR_STABLE_DATE"] = "1"
    slog = os.path.join(LOGS, label + ".stats")
    if path == "kit":
        env.update(CCACHE_DIR=r"F:\ccache\cache", CCACHE_MAXSIZE="40G", CCACHE_BASEDIR=tree, CCACHE_NOHASHDIR="1",
                   CCACHE_DEPEND="1", CCACHE_SLOPPINESS="pch_defines,time_macros", TEMP=r"F:\ccache",
                   TMP=r"F:\ccache")
        if STATS:  # accounting runs only: the tracker logs the stats file (Clean deletes it), and it may cost time
            env["CCACHE_STATSLOG"] = slog
        if recache:
            env["CCACHE_RECACHE"] = "1"
    log = open(os.path.join(LOGS, label + ".log"), "w")
    job = k32.CreateJobObjectW(None, None)
    i0, t0 = sys_times()
    w0 = time.perf_counter()
    p = subprocess.Popen(args, cwd=tree, env=env, stdout=log, stderr=subprocess.STDOUT)
    k32.AssignProcessToJobObject(job, int(p._handle))
    rc = p.wait()
    wall = time.perf_counter() - w0
    i1, t1 = sys_times()
    a = Acct()
    k32.QueryInformationJobObject(job, 1, ctypes.byref(a), ctypes.sizeof(a), None)
    cpu = (a.TotalUserTime + a.TotalKernelTime) / 1e7
    busy = ((t1 - t0) - (i1 - i0)) / 1e7
    ncpu = os.cpu_count()
    others = max(0.0, busy - cpu) / (wall * ncpu) * 100
    hit, miss = statslog(slog)
    rec = dict(label=label, rep=REP, path=path, case=case, cfg=cfg, rc=rc, wall=round(wall, 1), cpu=round(cpu, 1),
               others_load=round(others, 1), procs=a.TotalProcesses, hit=hit, miss=miss, t=time.strftime("%H:%M:%S"))
    with open(OUT, "a") as f:
        f.write(json.dumps(rec) + "\n")
    print(json.dumps(rec), flush=True)


def edit(cfg, case):
    path = os.path.join(ON if cfg == "on" else OFF, EDITS[case])
    orig_path = os.path.join(LOGS, "orig_" + cfg + "_" + os.path.basename(path))
    if not os.path.exists(orig_path):
        with open(path, "rb") as f, open(orig_path, "wb") as g:
            g.write(f.read())
    with open(orig_path, "rb") as g:
        data = g.read()
    with open(path, "wb") as f:
        # a code change (a comment-only edit is a ccache preprocessed-mode hit, not an edit's real cost)
        f.write(data + b"[[maybe_unused]] static constexpr int ub_bench_" + str(time.time_ns()).encode() + b" = 0;\n")


def restore():
    for cfg in ("on", "off"):
        for case, rel in EDITS.items():
            path = os.path.join(ON if cfg == "on" else OFF, rel)
            orig_path = os.path.join(LOGS, "orig_" + cfg + "_" + os.path.basename(path))
            if os.path.exists(orig_path):
                with open(orig_path, "rb") as g, open(path, "wb") as f:
                    f.write(g.read())


REP = int(sys.argv[3])
STATS = "--stats" in sys.argv
if STATS:
    OUT = OUT.replace(".jsonl", "_stats.jsonl")
pos = [a for a in sys.argv[4:] if not a.startswith("--")]
steps = (pos[0] if pos else "kit_cold,kit_warm,kit_inc,vs_full,vs_inc").split(",")
os.makedirs(LOGS, exist_ok=True)
order = ["on", "off"] if REP % 2 else ["off", "on"]
try:
    for step in steps:
        if step == "prime":
            for cfg in order:
                build(cfg, "kit", "prime", False)
                build(cfg, "vs", "prime", False)
        elif step == "kit_cold":
            for cfg in order:
                build(cfg, "kit", "cold", True, recache=True)
        elif step == "kit_warm":
            for cfg in order:
                build(cfg, "kit", "warm", True)
        elif step == "vs_full":
            for cfg in order:
                build(cfg, "vs", "full", True)
        elif step in ("kit_inc", "vs_inc"):
            path = step[:-4]
            for case in EDITS:
                for cfg in order:
                    edit(cfg, case)
                    build(cfg, path, case, False)
finally:
    if "--keep" not in sys.argv:
        restore()
print(f"ub_bench rep {REP}: done", flush=True)
