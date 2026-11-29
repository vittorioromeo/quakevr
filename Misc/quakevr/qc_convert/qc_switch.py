#!/usr/bin/env python3
"""qc_switch.py <tree> [--apply --park DIR] -- step 3 (and 5's file part) of the conversion (QC_TO_CPP.md sections 6
and 7): the source switch. Without --apply it prints the plan (what is copied in, what leaves, which files need
edits and where); with --apply it does the mechanical part, deleting nothing (the house rule: files are moved):
  1. the generated C++ (build/qccpp, after the readable passes) copied to Quake/game/, one file per old .qc in the
     same folders (qc_ad_ad_ai_checkattack_qc.cpp, "from ad/ad_ai_checkattack.qc" -> Quake/game/ad/ad_ai_checkattack.cpp;
     a second unit of the same .qc keeps its suffix), qc_funcs.h, qc_table.cpp, qc_image.cpp, qc_tests.inc; git add.
     Quake/vr/qccpp/qccpp_rt.h -> Quake/game/game_rt.h (git mv; the includes rewritten).
  2. what leaves the tree moved under --park (default F:/QVR-Parked/qc-final/<tree>) and the removals staged
     (git add -A on those paths): QC/ (QC/test_numbers.txt first moved to Quake/game/test_numbers.txt, git mv),
     Misc/cmake/QuakeC.cmake, Misc/linux/flatpak/fteqcc.json. quakevr/progs.dat is a build output (untracked): parked.
  3. the edits printed as a checklist (file: line: what), done by hand from it: they need judgement.
Ends with "qc_switch: N files in, M parked, K edits listed".
"""
import os
import re
import shutil
import subprocess
import sys

LEAVE = ["QC", "Misc/cmake/QuakeC.cmake", "Misc/linux/flatpak/fteqcc.json"]
UNTRACKED_LEAVE = ["quakevr/progs.dat"]
# (file, pattern, what to do): the build and packaging edits (step 3/5) and the checks to re-point (step 4)
EDITS = [
    ("Windows/VisualStudio/ironwail.vcxproj", r"QvrCompileQC|QvrQcCpp|QvrQcSource|QvrProgsDat|QvrQcCompiler|qccpp",
     "drop the QuakeC targets (QvrCompileQC, QvrQcCppGenerate, QvrQcCppImage, QvrQcCppSources) and the QvrQcCpp "
     "option; add Quake/game/**/*.cpp as ClCompile items with today's QvrQcCppItem metadata (C++23, "
     "-ffp-contract=off, no PCH) and QVR_QC_CPP always defined (vr_qccpp.cpp); the tracking-log block for QC inputs goes"),
    ("Windows/VisualStudio/ironwail.vcxproj.filters", r"qccpp|QC\\", "a Quake\\game filter for the new files"),
    ("CMakeLists.txt", r"QuakeC\.cmake", "drop include(Misc/cmake/QuakeC.cmake)"),
    ("CMakePresets.json", r"progs\.dat|QuakeC", "the description: no progs.dat output"),
    ("Quake/vr/vr.cmake", r"QVR_QC_CPP|qccpp", "QVR_QC_CPP's sources from Quake/game (GLOB_RECURSE), always on; "
     "-ffp-contract=off on them"),
    ("Android/build_native.sh", r"QVR_QC", "drop -DQVR_QC_CPP/-DQVR_QC (the game code is always built in)"),
    ("Android/README.md", r"progs\.dat|QVR_QC_CPP", "no staged progs.dat"),
    ("Misc/linux/flatpak/build.sh", r"fteqcc|QVR_QC|progs\.dat", "no fteqcc, no -DQVR_QC*, no progs.dat in "
     "game-files.lst or its check"),
    ("Misc/linux/flatpak/io.github.vittorioromeo.QuakeVR.yml", r"fteqcc", "drop the fteqcc module"),
    (".github/workflows/flatpak.yml", r"fteqcc", "the cache key without fteqcc.json"),
    ("Misc/linux/tarball/make_tarball.sh", r"progs\.dat", "no progs.dat in the file list"),
    ("Misc/release/make_release.ps1", r"Fteqcc|qc_precedence|release_qc|QvrQcCompiler",
     "drop -Fteqcc, the QuakeC checks (qc_precedence, release_qc) and -p:QvrQcCompiler"),
    ("Windows/package-quakevr.ps1", r"Fteqcc|progs\.dat", "no progs.dat in the allowlist, no -Fteqcc"),
    ("Misc/release/make_shipped_cache.py", r"progs\.dat", "the game folder without progs.dat"),
    ("Tools/qvr_checks/qvr_checks.targets", r"qc_compiles|progs_format|qc_precedence|test_numbers|cvars_qc",
     "retire qc_compiles, progs_format, qc_precedence; re-point test_numbers and cvars_qc"),
    ("Tools/qvr_checks/test_numbers.cpp", r"QC/|\.qc", "Quake/game/test_numbers.txt; dispatch branches in the C++ "
     "(the generated `if (... == N)` keeps QuakeC's comment line above it: match the comment)"),
    ("Tools/qvr_checks/cvars_qc.cpp", r"QC/|\.qc", "read the cvar names from Quake/game"),
    ("Tools/qvr_checks/canonical.cpp", r"\.qc\b", "the QuakeC helper rules: retire or point at Quake/game"),
    ("Tools/qvr_checks/qc_compiles.cpp", r".", "retired (kept in history): remove from qvr_checks.vcxproj"),
    ("Misc/trenchbroom/fgdgen.py", r"QC/|\.qc", "spawn functions and their comments from Quake/game (the QuakeC "
     "line comments are kept above each statement) or from qc_table.cpp"),
    ("Misc/quakevr/tests_for.py", r"\.qc", "map Quake/game/<file>.cpp to the tests its .qc mapped to"),
    ("Misc/quakevr/qc_cpp_compare.py", r"vr_qc_cpp", "retired with vr_qc_cpp (the proof is done; the scenes stay "
     "as vr_bench_statehash baselines)"),
    ("Quake/vr/vr_qccpp.cpp", r"vr_qc_cpp|hash", "no switch and no hash check: the C++ is the game; keep "
     "CallDynamic, Runaway, WorldError, the builtin-progs image (always on for the quakevr game)"),
]


def git(tree, *args):
    return subprocess.run(["git", "-C", tree] + list(args), capture_output=True, text=True)


def target_for(path):
    """build/qccpp/qc_x.cpp -> Quake/game/<qc path>.cpp from its header line."""
    with open(path, encoding="utf-8") as fh:
        head = fh.readline()
    m = re.search(r" from (\S+)\.qc:", head)
    if not m:
        return None
    suffix = re.search(r"_qc(_\d+)\.cpp$", os.path.basename(path))
    return m.group(1) + (suffix.group(1) if suffix else "") + ".cpp"


def main():
    tree = sys.argv[1]
    apply = "--apply" in sys.argv
    park = (sys.argv[sys.argv.index("--park") + 1] if "--park" in sys.argv
            else "F:/QVR-Parked/qc-final/" + os.path.basename(tree.rstrip("/\\")))
    gen = os.path.join(tree, "build", "qccpp")
    game = os.path.join(tree, "Quake", "game")
    copies = []
    for f in sorted(os.listdir(gen)):
        src = os.path.join(gen, f)
        if f.startswith("qc_") and f.endswith(".cpp") and f not in ("qc_table.cpp", "qc_image.cpp"):
            t = target_for(src)
            copies.append((src, os.path.join(game, t) if t else None))
        elif f in ("qc_funcs.h", "qc_table.cpp", "qc_image.cpp", "qc_tests.inc"):
            copies.append((src, os.path.join(game, f)))
    bad = [s for s, t in copies if t is None]
    tracked = [p for p in LEAVE if git(tree, "ls-files", p).stdout.strip()]
    print(f"in: {len(copies)} files to Quake/game ({len(bad)} without a source line)")
    print("out (parked under %s): %s" % (park, ", ".join(tracked + UNTRACKED_LEAVE)))
    nedits = 0
    for f, pat, what in EDITS:
        p = os.path.join(tree, f)
        if not os.path.exists(p):
            print(f"edit {f}: (not in this tree) {what}")
            continue
        with open(p, encoding="utf-8", errors="replace") as fh:
            hits = [i + 1 for i, l in enumerate(fh) if re.search(pat, l)]
        nedits += 1
        print(f"edit {f}: lines {','.join(map(str, hits[:12]))}{'...' if len(hits) > 12 else ''}: {what}")
    if apply:
        if bad:
            print("qc_switch: FAIL (generated files without their source line: " + ", ".join(bad[:5]) + ")")
            return 1
        for src, dst in copies:
            os.makedirs(os.path.dirname(dst), exist_ok=True)
            shutil.copy2(src, dst)
        git(tree, "mv", "QC/test_numbers.txt", "Quake/game/test_numbers.txt")
        git(tree, "mv", "Quake/vr/qccpp/qccpp_rt.h", "Quake/game/game_rt.h")
        for _, dst in copies:
            with open(dst, encoding="utf-8", newline="") as fh:
                text = fh.read()
            text = text.replace('#include "qccpp_rt.h"', '#include "game_rt.h"')
            with open(dst, "w", encoding="utf-8", newline="") as fh:
                fh.write(text)
        git(tree, "add", "Quake/game")
        for p in tracked + UNTRACKED_LEAVE:
            src = os.path.join(tree, p)
            if os.path.exists(src):
                dst = os.path.join(park, p)
                os.makedirs(os.path.dirname(dst), exist_ok=True)
                shutil.move(src, dst)
        git(tree, "add", "-A", "--", *tracked)
    print(f"qc_switch: {len(copies)} files in, {len(tracked) + len(UNTRACKED_LEAVE)} parked, {nedits} edits listed"
          + ("" if apply else " (plan only: --apply to do it)"))
    return 0


if __name__ == "__main__":
    sys.exit(main())
