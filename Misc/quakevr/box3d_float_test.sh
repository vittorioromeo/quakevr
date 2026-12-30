#!/bin/bash
# box3d_float_test.sh <agent> -- vr_box3d_float_test (Quake/vr/vr_box3d_floattest.cpp; ROUND28 "floatcrate"), headless:
#   vrteleporters: a crate made asleep in the air falls; a stack's upper crate falls when the lower one goes or is moved;
#     a stack left alone stays asleep;
#   start with the content seed of his 2026-12-19 save (a crate on a barrel beside a ledge, left 15 units over it): no
#     prop asleep with nothing under it, and that crate on its barrel. The entity numbers can change as the map gains props.
# Prints the engine's PASS/FAIL lines and one verdict line; exits 1 on a failure.
AGENT=$1
QT_NAME=box3d_float
source "$(dirname "$0")/qvrtest.sh"
mkdir -p "$TREE/scratch"
log="$TREE/scratch/box3d_float_test.log"
bash "$KIT/run.sh" "$AGENT" -Script "map vrteleporters;wait15;god;vr_box3d_float_test" \
    -Filter "^floatprops: |ENGINE|TIMEOUT|exit=" -QuitOn "^floatprops: [0-9]+ passed" -Timeout 300 > "$log" 2>&1
out=$(cat "$log")
grep -a "^floatprops: " "$log" | grep -av "passed, "
expect_verdict "$out" "floatprops" "vr_box3d_float_test on vrteleporters"
check $(grep -aq "ENGINE\|TIMEOUT" "$log" && echo 0 || echo 1) "no engine error, crash or timeout"
log="$TREE/scratch/box3d_float_test_start.log"
bash "$KIT/run.sh" "$AGENT" -Script "vr_map_seed 14597029;map start;wait20;vr_crates_list;vr_box3d_float_test" \
    -Filter "^floatprops: |^crates: [0-9]+ (vr_crate1|vr_barrel)[.]mdl |ENGINE|TIMEOUT|exit=" -QuitOn "^floatprops: [0-9]+ passed" -Timeout 300 > "$log" 2>&1
out=$(cat "$log")
grep -a "^floatprops: " "$log" | grep -av "passed, "
expect_verdict "$out" "floatprops" "vr_box3d_float_test on start"
check $(grep -aq "^crates: [0-9][0-9]* vr_barrel[.]mdl .* at (887[.]4 390[.]6 -31[.]9) .*resting" "$log" &&
    grep -aq "^crates: [0-9][0-9]* vr_crate1[.]mdl .* at (887[.]1 388[.]6 0[.]1) .*resting" "$log" &&
    echo 1 || echo 0) "start: the crate stands on its barrel"
check $(grep -aq "ENGINE\|TIMEOUT" "$log" && echo 0 || echo 1) "start: no engine error, crash or timeout"
verdict
exit $fail
