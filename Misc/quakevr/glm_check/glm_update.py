"""glm_update.py -- updates Quake VR's GLM fork (Quake/vr/external/glm, README.QVR.md) to a new upstream release by a
3-way merge: base = the upstream release the fork is on, ours = the fork (git HEAD), theirs = the new release.
Base and theirs first get the fork's mechanical edits (std::<name> -> glm::qstd::<name> for the names qvr_std.hpp
provides, the eight standard includes dropped, <cassert> -> <assert.h>), so the merge only has to carry the fork's
hand-made changes. Writes the merged files into the fork's working tree (LF); conflicts keep git's markers.

    python Misc/quakevr/glm_check/glm_update.py <old release's glm/ folder> <new release's glm/ folder> [--dry]

Used for 1.0.1 -> 1.0.3 (2026-11-30, glmup). Files a release renamed: `git mv` them first and list them in RENAMES
(the fork side is read from HEAD by the old name)."""
import os, re, subprocess, sys

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", "..", "..")).replace("\\", "/")
BASE = sys.argv[1]
UP = sys.argv[2]
FORK = ROOT + "/Quake/vr/external/glm"
TMP = ROOT + "/scratch/glm_update_tmp"
SKIP = {"CMakeLists.txt", "copying.txt", "detail/glm.cpp", "COPYING.txt", "README.QVR.md", "detail/qvr_std.hpp"}
# fork (old upstream) path -> new upstream path (1.0.1 -> 1.0.3's renames)
RENAMES = {"detail/type_vec4_simd.inl": "detail/type_vec_simd.inl", "gtx/float_notmalize.inl": "gtx/float_normalize.inl"}
NAMES = ("numeric_limits memcpy size_t sin nextafter fmin fmax fmod sqrt isinf floor uint8_t uint64_t uint32_t "
         "uint16_t log isnan int8_t int64_t int32_t int16_t exp cos ldexp frexp ceil atan2 acos abs trunc tanh tan "
         "sinh round pow modf memcmp make_unsigned log2 fma fabs exp2 cosh atanh atan asinh asin acosh").split()
RX = re.compile(r"(?<![\w:])(?:::)?std::(" + "|".join(NAMES) + r")\b")
INC = re.compile(r"^[ \t]*#[ \t]*include[ \t]*<(limits|cmath|cfloat|climits|cstddef|cstdint|cstring|type_traits)>[^\n]*\n", re.M)
dry = "--dry" in sys.argv


def files(root):
    out = set()
    for d, _, fs in os.walk(root):
        for f in fs:
            out.add(os.path.relpath(os.path.join(d, f), root).replace("\\", "/"))
    return out


def rd(p):
    if not os.path.exists(p):
        return None
    with open(p, "rb") as f:
        return f.read().replace(b"\r\n", b"\n")


def norm(data):
    if data is None:
        return None
    s = data.decode("latin-1")
    s = RX.sub(r"glm::qstd::\1", s)
    s = INC.sub("", s)
    s = re.sub(r"#([ \t]*)include[ \t]*<cassert>", r"#\1include <assert.h>", s)
    return s.encode("latin-1")


def head(rel):
    r = subprocess.run(["git", "-C", ROOT, "show", f"HEAD:Quake/vr/external/glm/{rel}"], capture_output=True)
    return r.stdout.replace(b"\r\n", b"\n") if r.returncode == 0 else None


def wr(p, data):
    if dry:
        return
    os.makedirs(os.path.dirname(p), exist_ok=True)
    with open(p, "wb") as f:
        f.write(data)


os.makedirs(TMP, exist_ok=True)
allf = (files(BASE) | files(UP) | files(FORK)) - SKIP - set(RENAMES.values())
stats = {"same": 0, "take_up": 0, "keep_fork": 0, "merged": [], "conflict": [], "new_up": [], "gone": []}
for rel in sorted(allf):
    up_rel = RENAMES.get(rel, rel)
    out = f"{FORK}/{up_rel}"
    b, f, u = norm(rd(f"{BASE}/{rel}")), head(rel), norm(rd(f"{UP}/{up_rel}"))
    if f is None and b is None:
        stats["new_up"].append(rel)
        wr(out, u)
        continue
    if u is None:
        stats["gone"].append(rel)
        continue
    if f == u:
        stats["same"] += 1
        wr(out, f)
    elif f == b:
        stats["take_up"] += 1
        wr(out, u)
    elif u == b:
        stats["keep_fork"] += 1
        wr(out, f)
    else:
        for n, d in (("o", f), ("b", b), ("t", u)):
            with open(f"{TMP}/{n}", "wb") as fh:
                fh.write(d)
        r = subprocess.run(["git", "merge-file", "-p", "-L", "fork", "-L", "old", "-L", "new",
                            f"{TMP}/o", f"{TMP}/b", f"{TMP}/t"], capture_output=True)
        (stats["conflict"] if r.returncode else stats["merged"]).append(f"{up_rel}" + (f" ({r.returncode})" if r.returncode else ""))
        wr(out, r.stdout)
for k, v in stats.items():
    print(k, v)
