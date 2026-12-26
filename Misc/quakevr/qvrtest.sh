#!/bin/bash
# qvrtest.sh -- the shell tests' library (qvrtest.py's verdict grammar; docs/vr-port/TESTING.md, "Writing a test").
# Sourced by a test script under Misc/quakevr after it reads its agent:
#   AGENT=$1
#   source "$(dirname "$0")/qvrtest.sh"            # (from a subfolder: "$(dirname "$0")/../qvrtest.sh")
#   check $(grep -q "^foo: ok" <<<"$log" && echo 1 || echo 0) "foo is ok"   # `<name>: PASS foo is ok` (or FAIL)
#   verdict; exit $fail                             # `<name>: N passed, M failed`
# <name> is QT_NAME (default: the script's name without .sh and _test). KIT and TREE are set if they are not.
KIT=${KIT:-C:/OHWorkspace/qvr-kit}
TREE=${TREE:-$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd -W)}
if [ -z "$QT_NAME" ]; then QT_NAME=$(basename "$0" .sh); QT_NAME=${QT_NAME%_test}; QT_NAME=${QT_NAME%_tests}; fi
source "$(dirname "${BASH_SOURCE[0]}")/vulkan/not_drawn.sh" # (the port to Vulkan: what needs a drawn picture is skipped)
fail=0
qt_passed=0
qt_failed=0
# check <1|0> <what>: one check's line; a FAIL sets fail=1 (the script's exit status).
check() { if [ "$1" = "1" ]; then echo "$QT_NAME: PASS $2"; qt_passed=$((qt_passed + 1)); elif not_drawn "$2"; then :; else echo "$QT_NAME: FAIL $2"; qt_failed=$((qt_failed + 1)); fail=1; fi; }
# verdict: the test's last line.
verdict() { echo "$QT_NAME: $qt_passed passed, $qt_failed failed"; }
# expect_verdict <output> <tag> <what>: one check that the output's `<tag>: N passed, M failed` line has no failure.
expect_verdict() { local v; v=$(grep -aE "$2: [0-9]+ passed, [0-9]+ failed" <<<"$1" | tail -1); check $([ -n "$v" ] && grep -q ", 0 failed" <<<"$v" && echo 1 || echo 0) "$3 (${v:-no verdict line})"; }
# shipped_lock / shipped_unlock: one test at a time changes the tree's shipped files (quakevr/progs, data/weapons.txt) and
# puts them back: two side by side would save and put back each other's changed copy (blend_autoexport, blend_texflow,
# blend_md5). Lock before the files are saved, unlock after they are back (in the EXIT trap). The lock of a test that was
# killed (its process gone) is taken over, once (the .took_ folder), with a line that says so.
shipped_lock() {
    local L=$TREE/scratch/shipped_files.lock o said=0
    mkdir -p "$TREE/scratch"
    until mkdir "$L" 2>/dev/null; do
        o=$(cat "$L.owner" 2>/dev/null)
        if [ -n "$o" ] && ! kill -0 "${o%%_*}" 2>/dev/null && mkdir "$L.took_$o" 2>/dev/null; then
            echo "$QT_NAME: the shipped files' lock of a killed test ($o) taken over: check git status for what it left changed"
            : > "$L.owner"
            rmdir "$L"
            continue
        fi
        [ $said = 0 ] && echo "$QT_NAME: waiting for the test that has the shipped files ($o)" && said=1
        sleep 0.5
    done
    echo "$$_$(date +%s)" > "$L.owner"
}
shipped_unlock() { : > "$TREE/scratch/shipped_files.lock.owner"; rmdir "$TREE/scratch/shipped_files.lock"; }
