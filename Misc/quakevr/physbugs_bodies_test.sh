#!/bin/bash
# physbugs_bodies_test.sh <agent> [case] -- vr_physbugs_bodies_test (Quake/vr/vr_box3d_bodiestest.cpp; ROUND30
# "physbugs"), headless, on vrtesthall: the bodies' mended bugs, a case each. The last line: "physbugs_bodies: N passed,
# M failed".
AGENT=$1
QT_NAME=physbugs_bodies
source "$(dirname "$0")/qvrtest.sh"
mkdir -p "$TREE/scratch"
log="$TREE/scratch/physbugs_bodies_test.log"
bash "$KIT/run.sh" "$AGENT" -Script "sv_random_seed 7;map vrtesthall;wait30;notarget;vr_physbugs_bodies_test $2" -Filter "^physbugs_bodies: |ENGINE|TIMEOUT|exit=" -QuitOn "^physbugs_bodies: [0-9]+ passed" -Timeout 300 > "$log" 2>&1
out=$(cat "$log")
grep -a "^physbugs_bodies: " "$log" | grep -av "passed, "
expect_verdict "$out" "physbugs_bodies" "vr_physbugs_bodies_test"
check $(grep -aq "ENGINE\|TIMEOUT" "$log" && echo 0 || echo 1) "no engine error, crash or timeout"
verdict
exit $fail
