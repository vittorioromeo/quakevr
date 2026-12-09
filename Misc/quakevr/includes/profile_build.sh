#!/usr/bin/env bash
# profile_build.sh <tree> <label> [cmake -D options...] -- a timed full rebuild of the tree (CMake + Ninja, the preset
# release's settings in a folder of its own: <tree>/build/prof; all threads, no kit CPU pool, no compile cache), every
# clang-cl call with -ftime-trace (inline through CMAKE_CXX_FLAGS/CMAKE_C_FLAGS: the _CL_ env route is broken with
# VS2026's clang-cl under ninja -- it reads _CL_ and takes its tokens for input files, "no such file or directory:
# '/clang:-ftime-trace'"; a direct clang-cl call applies them fine, and inline /clang: flags work everywhere), so that
# cpu_sum.py can add the compile CPU-s and ClangBuildAnalyzer can
# rank the headers. Extra arguments are configure options (e.g. -DQVR_PCH=OFF: no precompiled headers, as under ccache;
# QVR_PRESET=release-lto picks another preset). Numbers from before 2026-12-01 are another build system's (BUILD_SPEED.md): not comparable.
#   Output: <tree>/scratch/inc_prof/<label>.log, <label>_cpu.csv (machine load), <label>_cba.txt (the analysis),
#   one line appended to <tree>/scratch/inc_prof/times.txt: label, rc, wall, mean machine load, compile CPU-s.
# Also writes reports/<time>_<label>/report.md (cba_report.py; cba_report.ps1 is the same from a plain checkout).
# Needs ClangBuildAnalyzer (QVR_CBA, default C:/OHWorkspace/tools/ClangBuildAnalyzer/build/Release/ClangBuildAnalyzer.exe).
set -u
T="C:/OHWorkspace/qvr-agents/$1"
[ -d "$1" ] && T="$1"
LABEL=$2
shift 2
HERE="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
OUT="$T/scratch/inc_prof"
mkdir -p "$OUT"
PRESET="${QVR_PRESET:-release}"
OBJ="$T/build/prof"
CMAKE="$(python "$T/Misc/quakevr/qvr_paths.py" cmake)" || exit 1
CBA="${QVR_CBA:-C:/OHWorkspace/tools/ClangBuildAnalyzer/build/Release/ClangBuildAnalyzer.exe}"
TRACE="/clang:-ftime-trace /clang:-ftime-trace-granularity=500"
# the defines repeat CMake's MSVC-like defaults for the two flag lists (the cache's values), so the trace flags are the only addition
(cd "$T" && "$CMAKE" --preset "$PRESET" -B "$OBJ" "-DCMAKE_CXX_FLAGS=/DWIN32 /D_WINDOWS /W3 /GR /EHsc $TRACE" "-DCMAKE_C_FLAGS=/DWIN32 /D_WINDOWS /W3 $TRACE" "$@") > "$OUT/${LABEL}_configure.log" 2>&1 || { echo "configure failed: $OUT/${LABEL}_configure.log"; exit 1; }
export QVR_STABLE_DATE=1
typeperf "\\Processor(_Total)\\% Processor Time" -si 2 -sc 1800 -y -o "$(cygpath -w "$OUT/${LABEL}_cpu.csv")" > /dev/null 2>&1 &
TP=$!
T0=$(date +%s.%N)
"$CMAKE" --build "$OBJ" --clean-first > "$OUT/${LABEL}.log" 2>&1
RC=$?
T1=$(date +%s.%N)
kill $TP 2> /dev/null
wall=$(python -c "print(round($T1-$T0,1))")
load=$(python "$HERE/load_mean.py" "$OUT/${LABEL}_cpu.csv")
python "$HERE/cpu_sum.py" "$OBJ" "$T0" "$OUT/${LABEL}_traces" > "$OUT/${LABEL}_cpu.txt"
cpu=$(head -1 "$OUT/${LABEL}_cpu.txt")
echo "$LABEL rc=$RC wall=${wall}s load=${load}% $(date +%Y-%m-%d_%H:%M) $cpu args: $PRESET $*" | tee -a "$OUT/times.txt"
grep -E " error |error:|FAILED" "$OUT/${LABEL}.log" | head -3 | cut -c1-250
if [ -x "$CBA" ]; then
	(cd "$OUT" && "$CBA" --all "${LABEL}_traces" "${LABEL}.cba" > /dev/null 2>&1 && "$CBA" --analyze "${LABEL}.cba" > "${LABEL}_cba.txt" 2>&1)
	# the same report cba_report.ps1 writes (report.md, compared with the previous one in reports/)
	RUN="$OUT/reports/$(date +%Y-%m-%d_%H%M%S)_${LABEL}"
	mkdir -p "$RUN"
	cp "$OUT/${LABEL}_cba.txt" "$RUN/analyze.txt"
	cp "$OUT/${LABEL}_cpu.txt" "$RUN/cpu.txt"
	python "$HERE/cba_report.py" "$RUN" --wall "$wall" --args "$PRESET $*"
fi
