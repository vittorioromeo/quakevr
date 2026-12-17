#!/bin/bash
# box3d_water_test.sh <agent> -- vr_box3d_water_test (Quake/vr/vr_box3d_watertest.cpp; ROUND28 "box3dpre2"), headless,
# one engine run on vrliquidtest with vr_geomod 1: crates dropped and thrown into a pool float and bob near the player,
# rest asleep far from him (over vr_box3d_float_rest), wake when he comes near, when touched and when the floods change;
# a thrown axe and a thrown crate hurt a grunt on land and one standing in water.
# Prints the engine's PASS/FAIL lines and one verdict line; exits 1 on a failure.
AGENT=$1
QT_NAME=box3d_water
source "$(dirname "$0")/qvrtest.sh"
mkdir -p "$TREE/scratch"
log="$TREE/scratch/box3d_water_test.log"
bash "$KIT/run.sh" "$AGENT" -Script "vr_geomod 1;map vrliquidtest;wait15;vr_box3d_water_test" \
    -Filter "^box3dwater: |ENGINE|TIMEOUT|exit=" -QuitOn "^box3dwater: [0-9]+ passed" -Timeout 300 > "$log" 2>&1
out=$(cat "$log")
grep -a "^box3dwater: " "$log" | grep -av "passed, "
expect_verdict "$out" "box3dwater" "vr_box3d_water_test"
check $(grep -aq "ENGINE\|TIMEOUT" "$log" && echo 0 || echo 1) "no engine error, crash or timeout"
verdict
exit $fail
