#!/bin/bash
# box3d_door_test.sh <agent> -- vr_box3d_door_test (Quake/vr/vr_box3d_doortest.cpp), headless, on vrfiringrange: crates
# ride a platform that starts, stops and jumps away; a ragdoll thrown at resting slabs 4, 8 and 16 units thick at 300 to
# 1200 units/s leaves no part beyond them. Prints the engine's PASS/FAIL lines and one verdict line; exits 1 on a failure.
AGENT=$1
QT_NAME=box3d_door
source "$(dirname "$0")/qvrtest.sh"
mkdir -p "$TREE/scratch"
log="$TREE/scratch/box3d_door_test.log"
bash "$KIT/run.sh" "$AGENT" \
    -Script "vr_mock_fast 2;vr_fixed_frames 1;vr_fixed_frames_rate 72;vr_mock_refresh 72;sv_random_seed 7;map vrfiringrange;wait45;vr_box3d_door_test" \
    -Filter "^solidmovers: |ENGINE|TIMEOUT|exit=" -QuitOn "^solidmovers: [0-9]+ passed" -Timeout 300 > "$log" 2>&1
out=$(cat "$log")
grep -a "^solidmovers: " "$log" | grep -av "passed, "
expect_verdict "$out" "solidmovers" "vr_box3d_door_test on vrfiringrange"
check $(grep -aq "ENGINE\|TIMEOUT" "$log" && echo 0 || echo 1) "no engine error, crash or timeout"
verdict
exit $fail
