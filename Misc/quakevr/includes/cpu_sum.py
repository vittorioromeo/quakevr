"""cpu_sum.py <build-dir> <since-epoch> [copy-to-dir]: compile CPU-s from the clang -ftime-trace JSONs written after
<since-epoch> under a CMake build folder's CMakeFiles/<target>.dir (cba_report.ps1, profile_build.sh): the total, then
frontend / backend / TU count by part (engine-c, engine-vr: the VR module, ImGui and Box3D, game, the other libraries).
With copy-to-dir, the JSONs it counted are copied there (ClangBuildAnalyzer --all then sees only this build's traces, not
older ones left beside files no longer compiled)."""
import json
import os
import shutil
import sys

build_dir, since = sys.argv[1], float(sys.argv[2])
copy_to = sys.argv[3] if len(sys.argv) > 3 else None
if copy_to:
    os.makedirs(copy_to, exist_ok=True)
root = os.path.join(build_dir, "CMakeFiles")
parts = {}
for d in os.listdir(root):
    if not d.endswith(".dir"):
        continue
    for dp, _dn, fn in os.walk(os.path.join(root, d)):
        for f in fn:
            if not f.endswith(".json"):
                continue
            p = os.path.join(dp, f)
            if os.path.getmtime(p) < since:
                continue
            try:
                with open(p, encoding="utf-8") as fh:
                    ev = json.load(fh).get("traceEvents", [])
            except (OSError, ValueError):
                continue
            tot = fe = be = 0.0
            for e in ev:
                n = e.get("name")
                if n == "Total ExecuteCompiler":
                    tot = e["dur"] / 1e6
                elif n == "Total Frontend":
                    fe = e["dur"] / 1e6
                elif n == "Total Backend":
                    be = e["dur"] / 1e6
            if not tot:
                continue
            rel = os.path.relpath(p, root).replace("\\", "/").lower()
            if copy_to:
                shutil.copyfile(p, os.path.join(copy_to, rel.replace("/", "__")))
            if rel.startswith(("qvr_imgui.dir", "qvr_box3d.dir")):
                part = "engine-vr"
            elif not rel.startswith("ironwail.dir"):
                part = rel.split("/")[0][:-4].replace("qvr_", "")
            elif "/game/" in rel or "/gameunity/" in rel or "/gu_" in rel:
                part = "game"
            elif "/vr" in rel or "imgui" in rel or "box3d" in rel:
                part = "engine-vr"
            else:
                part = "engine-c"
            s = parts.setdefault(part, [0, 0.0, 0.0, 0.0, 0.0])
            s[0] += 1
            s[1] += tot
            s[2] += fe
            s[3] += be
            s[4] = max(s[4], tot)
alls = [sum(v[i] for v in parts.values()) for i in range(4)]
print("cpu=%.0f fe=%.0f be=%.0f tus=%d" % (alls[1], alls[2], alls[3], alls[0]))
for k, v in sorted(parts.items(), key=lambda kv: -kv[1][1]):
    print("  %-12s tus=%4d cpu=%6.1f fe=%6.1f be=%6.1f max=%.1f" % (k, v[0], v[1], v[2], v[3], v[4]))
