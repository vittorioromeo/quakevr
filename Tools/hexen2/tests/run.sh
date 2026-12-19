#!/bin/sh
# run.sh <hexenwail checkout> [trials] -- the differential test of rt/h2_rt.h (README.md, "Tests").
# Cuts the Hexen II opcode cases out of <hexenwail>/engine/h2shared/pr_exec.c (extract_ref.py), compiles them as the
# reference (ref_vm.c, with <hexenwail>/common/pr_comp.h's opcode numbers), compiles test_h2ops.cpp on ../rt/h2_rt.h
# and runs both on [trials] (default 20000) random states per opcode. Needs cc, c++, python3 and glm
# (GLM_INCLUDE=<dir> if it is not on the include path).
set -eu
here=$(cd "$(dirname "$0")" && pwd)
hw=$1
b=$(mktemp -d)
trap 'rm -rf "$b"' EXIT
python3 -I "$here/extract_ref.py" "$hw/engine/h2shared/pr_exec.c" "$b/ref_cases.inc"
cp "$hw/common/pr_comp.h" "$b/h2_pr_comp.h"
glm=${GLM_INCLUDE:+-I$GLM_INCLUDE}
${CC:-cc} -std=c11 -O1 -ffp-contract=off -Wall -I "$here" -I "$b" -c "$here/ref_vm.c" -o "$b/ref_vm.o"
${CXX:-c++} -std=c++20 -O1 -ffp-contract=off -Wall -I "$here" -I "$here/.." $glm "$here/test_h2ops.cpp" "$b/ref_vm.o" -o "$b/test_h2ops"
"$b/test_h2ops" "${2:-20000}"
