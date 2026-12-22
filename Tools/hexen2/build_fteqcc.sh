#!/bin/sh
# build_fteqcc.sh <fteqw qclib dir> <out exe> -- FTEQCC with the C++ backend and Hexen II (README.md).
# <fteqw qclib dir>: engine/qclib of github.com/vittorioromeo/fteqw, qcc-perf-parseerror-null 6cfe93f4 (the FTEQCC
# Tools/fteqcc built, the fte32 flag included). Copies it next to <out exe> (qclib-h2/), applies cpp.patch (the
# -cppout hook, as Tools/fteqcc had it) and h2.patch (Hexen II in the fte32 container; the (-) fix), adds qcc_cpp.c and
# builds: cc on Linux/macOS, VS 2026's (or 2022's) clang-cl on Windows (MSYS). The binary is stamped with the upstream
# revision as Tools/fteqcc's was (FTEQCC writes it into progs.dat).
set -eu
SRC=$1; OUT=$2
HERE=$(cd "$(dirname "$0")" && pwd)
WORK="$(cd "$(dirname "$OUT")" && pwd)/qclib-h2"
rm -rf "$WORK"
mkdir -p "$WORK"
cp -r "$SRC"/. "$WORK"/
cp "$HERE/qcc_cpp.c" "$WORK/"
patch -s -d "$WORK" -p3 < "$HERE/cpp.patch"
patch -s -d "$WORK" -p3 < "$HERE/h2.patch"
FILES="qcctui.c comprout.c hash.c qcc_cmdlib.c qcc_pr_comp.c qcc_pr_lex.c qccmain.c qcd_main.c decomp.c packager.c qcc_cpp.c"
DEFS="-DNDEBUG -DNO_ZLIB -DSVNREVISION=git-6729-f937b9d88 -DSVNDATE=2026-06-04"
cd "$WORK"
case "$(uname -s)" in
MINGW*|MSYS*|CYGWIN*)
	CLANG=/f/VS2026/VC/Tools/Llvm/x64/bin/clang-cl.exe
	[ -x "$CLANG" ] || CLANG="/c/Program Files/Microsoft Visual Studio/2022/Community/VC/Tools/Llvm/x64/bin/clang-cl.exe"
	MSYS2_ARG_CONV_EXCL="*" "$CLANG" /O2 /w -Wno-incompatible-pointer-types -Wno-int-conversion /D_CRT_SECURE_NO_WARNINGS \
		$(echo "$DEFS" | sed 's/-D/\/D/g') $FILES /Fe:"$OUT" /link /OPT:REF /OPT:ICF > build_fteqcc.log 2>&1 ||
		{ tail -20 build_fteqcc.log; exit 1; }
	;;
*)
	# (gcc 14 makes these three errors by default: FTEQCC's C predates it)
	${CC:-cc} -O2 -w -Wno-incompatible-pointer-types -Wno-int-conversion -Wno-implicit-function-declaration $DEFS \
		$FILES -o "$OUT" -lm > build_fteqcc.log 2>&1 || { tail -20 build_fteqcc.log; exit 1; }
	;;
esac
echo "built $OUT"
