#!/usr/bin/env bash
# profile_build.sh <tree> <label> [msbuild args...] -- a timed full rebuild of ironwail.sln (Release|x64, VS 2026 MSBuild,
# -m: all threads, no kit CPU pool, no compile cache), every clang-cl call with -ftime-trace (through _CL_), so that
# cpu_sum.py can add the compile CPU-s and ClangBuildAnalyzer can rank the headers. Mirrors buildprof2's bp2_ms.sh
# (docs/vr-port/BUILD_SPEED.md, "buildprof2"), so the numbers compare. Extra MSBuild arguments are passed on
# (e.g. -p:QvrNoPch=1: no precompiled headers, as under the kit's ccache).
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
MSB="/f/VS2026/MSBuild/Current/Bin/MSBuild.exe"
CBA="${QVR_CBA:-C:/OHWorkspace/tools/ClangBuildAnalyzer/build/Release/ClangBuildAnalyzer.exe}"
export _CL_="/clang:-ftime-trace /clang:-ftime-trace-granularity=500"
typeperf "\\Processor(_Total)\\% Processor Time" -si 2 -sc 1800 -y -o "$(cygpath -w "$OUT/${LABEL}_cpu.csv")" > /dev/null 2>&1 &
TP=$!
T0=$(date +%s.%N)
"$MSB" "$T/Windows/VisualStudio/ironwail.sln" -t:Rebuild -p:Configuration=Release -p:Platform=x64 -p:QvrStableDate=1 \
	-m -nr:false -nologo -v:m "$@" > "$OUT/${LABEL}.log" 2>&1
RC=$?
T1=$(date +%s.%N)
kill $TP 2> /dev/null
wall=$(python -c "print(round($T1-$T0,1))")
load=$(python "$HERE/load_mean.py" "$OUT/${LABEL}_cpu.csv")
python "$HERE/cpu_sum.py" "$T" "$T0" "$OUT/${LABEL}_traces" > "$OUT/${LABEL}_cpu.txt"
cpu=$(head -1 "$OUT/${LABEL}_cpu.txt")
echo "$LABEL rc=$RC wall=${wall}s load=${load}% $(date +%Y-%m-%d_%H:%M) $cpu args: $*" | tee -a "$OUT/times.txt"
grep -E " error |error :" "$OUT/${LABEL}.log" | head -3 | cut -c1-250
if [ -x "$CBA" ]; then
	(cd "$OUT" && "$CBA" --all "${LABEL}_traces" "${LABEL}.cba" > /dev/null 2>&1 && "$CBA" --analyze "${LABEL}.cba" > "${LABEL}_cba.txt" 2>&1)
	# the same report cba_report.ps1 writes (report.md, compared with the previous one in reports/)
	RUN="$OUT/reports/$(date +%Y-%m-%d_%H%M%S)_${LABEL}"
	mkdir -p "$RUN"
	cp "$OUT/${LABEL}_cba.txt" "$RUN/analyze.txt"
	cp "$OUT/${LABEL}_cpu.txt" "$RUN/cpu.txt"
	python "$HERE/cba_report.py" "$RUN" --wall "$wall" --args "Release $*"
fi
