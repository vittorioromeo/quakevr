#!/bin/bash
# physbugs_bodies_test.sh <agent> [case] -- vr_physbugs_bodies_test (Quake/vr/vr_box3d_bodiestest.cpp; ROUND30
# "physbugs"), headless, on vrtesthall: the bodies' mended bugs, a case each. The last line: "physbugs_bodies: N passed,
# M failed".
AGENT=$1
QT_NAME=physbugs_bodies
source "$(dirname "$0")/qvrtest.sh"
mkdir -p "$TREE/scratch"
log="$TREE/scratch/physbugs_bodies_test.log"
drawn="$TREE/scratch/physbugs_bodies_drawn.log"
# (the drawn case beside the others: a headset's 144 Hz frames between the server's 72 ticks)
[ -z "$2" ] || [ "$2" = worn_tank ] && bash "$KIT/run.sh" "$AGENT" -Draw -Script "sv_random_seed 7;map vrtesthall;wait30;notarget;vr_fixed_frames_rate 144;vr_physbugs_bodies_test worn_tank" -Filter "^physbugs_bodies: |^  ragdoll|ENGINE|TIMEOUT|exit=" -QuitOn "^physbugs_bodies: [0-9]+ passed" -Timeout 120 > "$drawn" 2>&1 &
bash "$KIT/run.sh" "$AGENT" -Script "sv_random_seed 7;map vrtesthall;wait30;notarget;vr_physbugs_bodies_test $2" -Filter "^physbugs_bodies: |ENGINE|TIMEOUT|exit=" -QuitOn "^physbugs_bodies: [0-9]+ passed" -Timeout 300 > "$log" 2>&1
out=$(cat "$log")
grep -a "^physbugs_bodies: " "$log" | grep -av "passed, "
expect_verdict "$out" "physbugs_bodies" "vr_physbugs_bodies_test"
wait
if [ -z "$2" ] || [ "$2" = worn_tank ]; then
    grep -a "pelvis:" "$drawn"
    expect_verdict "$(cat "$drawn")" "physbugs_bodies" "vr_physbugs_bodies_test worn_tank"
    # "<n> stalls": the frames of 60 that show the falling body where the last one did
    stalls=$(grep -a "pelvis:" "$drawn" | sed -E 's/.* ([0-9]+) stalls.*/\1/')
    check $([ -n "$stalls" ] && [ "$stalls" -le 3 ] && echo 1 || echo 0) "worn_tank: the falling wearer drawn in even steps (${stalls:-no} frames of 60 shown twice)"
fi
check $(grep -aqs "ENGINE\|TIMEOUT" "$log" "$drawn" && echo 0 || echo 1) "no engine error, crash or timeout"
verdict
exit $fail
