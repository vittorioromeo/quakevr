#!/bin/bash
# gun_drops_test.sh <agent> -- vr_gun_drops_test (Quake/vr/vr_box3d_gundropstest.cpp) on e1m1, headless: every weapon the map
#   can give is dropped as a monster drops it, and then the size of a lying and a held shotgun is changed; no gun's convex
#   pieces are cut or read in play, and both shotguns' bodies follow the size.
#   -Draw: a held weapon has a body only where the view draws it.
# Prints the engine's PASS/FAIL lines and one verdict line; exits 1 on a failure.
AGENT=$1
QT_NAME=gun_drops
source "$(dirname "$0")/qvrtest.sh"
mkdir -p "$TREE/scratch"
log="$TREE/scratch/gun_drops_test.log"
bash "$KIT/run.sh" "$AGENT" -Draw -Script "map e1m1;wait60;god;notarget;vr_weapon_grip_mode 1;impulse 9;wait5;impulse 154;wait60;vr_gun_drops_test" \
    -Filter "^gundrops: |ENGINE|TIMEOUT|exit=" -QuitOn "^gundrops: [0-9]+ passed" -Timeout 300 > "$log" 2>&1
out=$(cat "$log")
grep -a "^gundrops: " "$log" | grep -av "passed, "
expect_verdict "$out" "gundrops" "vr_gun_drops_test"
check $(grep -aq "ENGINE\|TIMEOUT" "$log" && echo 0 || echo 1) "no engine error, crash or timeout"
verdict
exit $fail
