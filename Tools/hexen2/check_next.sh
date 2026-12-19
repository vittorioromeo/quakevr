#!/bin/sh
# check_next.sh <quakevr checkout> <hexenwail checkout> <work dir> -- merge both Hexen II campaigns into Quake VR's
# game code and compile them (README.md, "Checking against next").
#
#   FTEQCC=<fteqcc built by build_fteqcc.sh>  (required)
#   QVR_REV=<rev>      the Quake VR revision to merge into (default HEAD)
#   CXX=<clang++>      SDL2_INCLUDE=<dir> (else sdl2-config)      JOBS=<n> (default 8)
#
# 1. Translates <hexenwail>/gamecode/hc/h2 and portals (translate_h2.sh) into <work>/raw-h2 and <work>/raw-h2p.
# 2. Extracts what the compile reads of <quakevr> at QVR_REV (git archive) into <work>/tree, and merges h2 then h2p
#    into it (h2_merge.py, with h2_keys.txt). Every file of Quake VR's that the merge changed must only have lines
#    added (append-only). The merge runs again on a second extraction: the two trees must be the same, byte for byte.
#    Then a negative test: h2p on a tree where h2 merged, with one h2_<name> at a time taken off the shared engine
#    names (a global the code names, one it does not, a field), must fail: h2p reuses only shared engine names.
# 3. Runs Misc/quakevr/game_gview.py (the files' globals views), then game_gview.py --check and game_types.py --check.
# 4. Checks that every merged file has its row in Quake/vr/modules.txt.
# 5. Compiles with the flags of Quake VR's server files (vr.cmake, CMakeLists.txt), clang++ -fsyntax-only -Wall -Werror:
#    first five of Quake VR's own game files (if they fail, the flags are wrong, not the merge), then game_table.cpp,
#    game_defs.cpp and game_gview_check.cpp, then every merged file; and a canary (a merged file with an error in it)
#    that must fail. Prints "N files, 0 failed" and exits 0 when all is well.
set -eu
here=$(cd "$(dirname "$0")" && pwd)
[ $# -eq 3 ] || { sed -n '2,3p' "$0"; exit 2; }
[ -n "${FTEQCC:-}" ] || { echo "check_next: FTEQCC=<the fteqcc build_fteqcc.sh built> is required"; exit 2; }
qvr=$(cd "$1" && pwd)
hw=$(cd "$2" && pwd)
mkdir -p "$3"
work=$(cd "$3" && pwd)
rev=${QVR_REV:-HEAD}
py="python3 -I -B"

echo "check_next: 1. translate"
sh "$here/translate_h2.sh" "$FTEQCC" "$hw" "$work/raw-h2" h2
sh "$here/translate_h2.sh" "$FTEQCC" "$hw" "$work/raw-h2p" portals

extract() {
	rm -rf "$1"
	mkdir -p "$1"
	git -C "$qvr" archive "$rev" ':(glob)Quake/*.h' ':(glob)Quake/*.q1' ':(glob)Quake/vr/**/*.h' \
		':(glob)Quake/vr/**/*.hpp' Quake/vr/external/glm Quake/vr/external/zancle Quake/game Quake/vr/modules.txt \
		Misc/quakevr | tar -x -C "$1"
}
merge() { # <tree> <report dir>
	for c in h2 h2p; do
		$py "$here/h2_merge.py" --tree "$1" --raw "$work/raw-$c" --progs "$work/raw-$c/src/progs.dat" --campaign $c \
			--keys "$here/h2_keys.txt" --report "$2/merge-$c.txt" > "$2/merge-$c.out" ||
			{ tail -3 "$2/merge-$c.out"; exit 1; }
	done
}

echo "check_next: 2. merge into $rev"
tree=$work/tree
extract "$tree"
merge "$tree" "$work"
grep -h 'globals:\|fields:\|functions:\|game_defs.cpp:\|game_table.cpp:\|files:' "$work"/merge-h2.txt "$work"/merge-h2p.txt
again=$work/tree-again
mkdir -p "$work/again"
extract "$again"
changed=0
for f in $(cd "$again" && find Quake/game Quake/vr/modules.txt -type f); do
	cmp -s "$again/$f" "$tree/$f" && continue
	changed=$((changed + 1))
	if diff "$again/$f" "$tree/$f" | grep -q '^<'; then
		echo "check_next: the merge changed or removed lines of Quake VR's $f (it may only add)"
		exit 1
	fi
done
echo "check_next: append-only: the merge only added lines to the $changed files of Quake VR's it changed"
merge "$again" "$work/again"
diff -r -q "$tree/Quake/game" "$again/Quake/game" > /dev/null && cmp -s "$tree/Quake/vr/modules.txt" \
	"$again/Quake/vr/modules.txt" || { echo "check_next: a second merge differs"; exit 1; }
rm -rf "$again" "$work/again"
echo "check_next: a second merge writes the same tree"
neg=$work/tree-neg
extract "$neg"
$py "$here/h2_merge.py" --tree "$neg" --raw "$work/raw-h2" --progs "$work/raw-h2/src/progs.dat" --campaign h2 \
	--keys "$here/h2_keys.txt" > "$work/merge-neg.out" || { tail -3 "$work/merge-neg.out"; exit 1; }
for case in "global h2_cycle_wrapped:" "global h2_parm3 (an engine global no code names):" "field h2_abslight:"; do
	n=${case#* }
	n=${n%%[ :]*}
	for f in game_globals.h game_fields.h; do
		cp "$neg/Quake/game/$f" "$neg/$f.orig"
		sed "/h2_merge.py: shared engine names:/s/ $n\( \|\$\)/\1/" "$neg/$f.orig" > "$neg/Quake/game/$f"
	done
	cmp -s "$neg/game_globals.h.orig" "$neg/Quake/game/game_globals.h" &&
		cmp -s "$neg/game_fields.h.orig" "$neg/Quake/game/game_fields.h" &&
		{ echo "check_next: negative test: $n is not a shared engine name of h2's"; exit 1; }
	if $py "$here/h2_merge.py" --tree "$neg" --raw "$work/raw-h2p" --progs "$work/raw-h2p/src/progs.dat" \
		--campaign h2p --keys "$here/h2_keys.txt" > "$work/merge-neg.out"; then
		echo "check_next: negative test: h2p merged, reusing $n, which is not a shared engine name"
		exit 1
	fi
	grep -qF "h2_merge: FAILED: $case in the tree, but not a shared engine name" "$work/merge-neg.out" ||
		{ tail -1 "$work/merge-neg.out"; echo "check_next: negative test: h2p failed, but not on $n"; exit 1; }
	for f in game_globals.h game_fields.h; do mv "$neg/$f.orig" "$neg/Quake/game/$f"; done
done
rm -rf "$neg" "$work/merge-neg.out"
echo "check_next: h2p refuses an h2_<name> that is not a shared engine name (3 negative tests)"

echo "check_next: 3. views and types"
(cd "$tree" && $py Misc/quakevr/game_gview.py && $py Misc/quakevr/game_gview.py --check && $py Misc/quakevr/game_types.py --check)

echo "check_next: 4. modules.txt"
missing=0
for f in "$tree"/Quake/game/h2/*.cpp "$tree"/Quake/game/h2p/*.cpp; do
	m=game/$(basename "$(dirname "$f")")/$(basename "$f" .cpp)
	grep -q "^server authoritative\( .*\)* $m\( \|$\)" "$tree/Quake/vr/modules.txt" ||
		{ echo "check_next: no modules.txt row for $m"; missing=$((missing + 1)); }
done
[ "$missing" -eq 0 ] || exit 1
echo "check_next: every merged file has its modules.txt row"

echo "check_next: 5. compile"
if [ -n "${SDL2_INCLUDE:-}" ]; then sdl="-I$SDL2_INCLUDE -I$SDL2_INCLUDE/SDL2"; else sdl=$(sdl2-config --cflags); fi
T=$tree
flags="-std=c++23 -fsyntax-only -fno-exceptions -fno-strict-aliasing -ffp-contract=off -Wall -Werror
	-Wno-unused-const-variable -Wno-unused-command-line-argument -DQVR_SERVER_TU -DZA_STATIC -DUSE_SDL2
	-DUSE_CODEC_WAVE -DNDEBUG=1 -DSDL_DISABLE_MM3DNOW_H -I$T/Quake -I$T/Quake/vr -I$T/Quake/vr/external
	-I$T/Quake/vr/external/zancle/include -I$T/Quake/game $sdl"
export flags
log=$work/compile.log
: > "$log"
compile() { # <label> <files...>: prints FAIL lines, returns the failures
	label=$1
	shift
	printf '%s\n' "$@" | xargs -P "${JOBS:-8}" -I{} sh -c '${CXX:-clang++} $flags {} > {}.err 2>&1 && rm {}.err || echo "FAIL {}"' > "$work/compile-$label.log"
	cat "$work/compile-$label.log" >> "$log"
	f=$(grep -c FAIL "$work/compile-$label.log" || true)
	echo "check_next: $label: $# files, $f failed"
	[ "$f" -eq 0 ]
}
compile control "$T/Quake/game/ai.cpp" "$T/Quake/game/combat.cpp" "$T/Quake/game/honey_ai.cpp" \
	"$T/Quake/game/copper/cu_ai.cpp" "$T/Quake/game/ad/ad_chaosmode.cpp" ||
	{ echo "check_next: Quake VR's own files fail with these flags: the flags are wrong ($log)"; exit 1; }
tables="$T/Quake/game/game_table.cpp $T/Quake/game/game_defs.cpp"
[ -f "$T/Quake/game/game_gview_check.cpp" ] && tables="$tables $T/Quake/game/game_gview_check.cpp"
# shellcheck disable=SC2086
compile tables $tables || { echo "check_next: the tables fail ($log; the .err files)"; exit 1; }
# shellcheck disable=SC2046
compile merged $(ls "$T"/Quake/game/h2/*.cpp "$T"/Quake/game/h2p/*.cpp) ||
	{ head -5 "$work/compile-merged.log"; echo "check_next: merged files fail (their .err files)"; exit 1; }
# the canary: a merged file with one more line in its first function, naming a global that does not exist
canary=$T/Quake/game/h2/zz_canary.cpp
awk '{ print } /QCPP_ENTERF\(/ && !done { print "\t(void)G->h2_no_such_global;"; done = 1 }' \
	"$T/Quake/game/h2/h2_ai.cpp" > "$canary"
if compile canary "$canary" > /dev/null; then
	echo "check_next: the canary compiled: the check does not catch errors"
	exit 1
fi
rm -f "$canary" "$canary.err"
echo "check_next: the canary (a merged file naming a global that does not exist) fails, as it must"
n=$(ls "$T"/Quake/game/h2/*.cpp "$T"/Quake/game/h2p/*.cpp | wc -l)
echo "check_next: ok: $n files, 0 failed (and the 5 control files, the $(echo $tables | wc -w) tables)"
