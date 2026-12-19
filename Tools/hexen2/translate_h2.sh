#!/bin/sh
# translate_h2.sh <fteqcc> <hexenwail checkout> <out dir> [h2|portals] -- Hexen II's gamecode as C++ (README.md).
# Copies <hexenwail>/gamecode/hc/<game> to <out dir>/src and compiles its progs.src there with -Th2 -Ffte32 -cppout
# <out dir> (so the progs.dat FTEQCC writes is <out dir>/src/progs.dat, and the checkout is left as it was). Fails on
# any statement without a C++ form, on a call argument written narrower than the parameter it fills, on a call
# without the VM's argument copies (tests/check_calls.py), and when the progs and the translation's headers and table
# disagree (h2_progs.py). check_next.sh merges the result into Quake VR's game code and compiles it. Needs python3.
set -eu
here=$(cd "$(dirname "$0")" && pwd)
fteqcc=$(cd "$(dirname "$1")" && pwd)/$(basename "$1")
hw=$(cd "$2" && pwd)
mkdir -p "$3"
out=$(cd "$3" && pwd)
game=${4:-h2}
rm -rf "$out"/qc_* "$out/src"
cp -r "$hw/gamecode/hc/$game" "$out/src"
rm -f "$out/src/progs.dat"
log=$out/fteqcc.log
(cd "$out/src" && "$fteqcc" -Th2 -Ffte32 -cppout "$out" -srcfile progs.src) > "$log" 2>&1 ||
	{ tail -20 "$log"; echo "translate_h2: the compile failed ($log)"; exit 1; }
if grep -q 'WITH ERRORS' "$log" || grep -l '#error' "$out"/*.cpp > /dev/null 2>&1; then
	grep 'qcc_cpp: ' "$log" | grep -v 'calls:\|frames:' | head -20
	echo "translate_h2: statements without a C++ form ($log)"
	exit 1
fi
grep 'qcc_cpp: .* written\|qcc_cpp: Hexen II' "$log"
grep -q 'qcc_cpp: Hexen II calls: [0-9]* arguments from b and c, 0 of them a scalar into a vector parameter' "$log" ||
	{ echo "translate_h2: a call argument narrower than its parameter ($log)"; exit 1; }
python3 -I -B "$here/tests/check_calls.py" "$out"
python3 -I -B "$here/h2_progs.py" "$out/src/progs.dat" "$out"
