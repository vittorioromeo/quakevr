#!/bin/bash
# physbugs_bodies_test.sh <agent> -- vr_physbugs_bodies_test (Quake/vr/vr_box3d_bodiestest.cpp; ROUND30 "physbugs"),
# headless, on vrtesthall: the bodies' mended bugs, a case each. Five runs side by side: the server's cases, those that
# read what is drawn (a headset's 144 Hz frames between the server's 72 ticks), those with two players, those in
# water (vrliquidtest), the loose stones (e1m3). The last line: "physbugs_bodies: N passed, M failed".
AGENT=$1
QT_NAME=physbugs_bodies
source "$(dirname "$0")/qvrtest.sh"
mkdir -p "$TREE/scratch"
log="$TREE/scratch/physbugs_bodies_test.log"
drawn="$TREE/scratch/physbugs_bodies_drawn.log"
two="$TREE/scratch/physbugs_bodies_two.log"
water="$TREE/scratch/physbugs_bodies_water.log"
stones="$TREE/scratch/physbugs_bodies_stones.log"
PRE="sv_random_seed 7;map vrtesthall;wait30;notarget"
SHOW="^physbugs_bodies: |^  ragdoll|^reach: |ENGINE|TIMEOUT|exit="
END="^physbugs_bodies: [0-9]+ passed"
bash "$KIT/run.sh" "$AGENT" -Draw -Script "$PRE;vr_fixed_frames_rate 144;vr_physbugs_bodies_test drawn" -Filter "$SHOW" -QuitOn "$END" -Timeout 120 > "$drawn" 2>&1 &
bash "$KIT/run.sh" "$AGENT" -ExtraArgs "-flatscreenmode -noudp" -Script "deathmatch 0;coop 1;maxplayers 4;$PRE;seat_mockpad 0 1;seat_join 0;wait150;vr_physbugs_bodies_test two" -Filter "$SHOW" -QuitOn "$END" -Timeout 120 > "$two" 2>&1 &
bash "$KIT/run.sh" "$AGENT" -Script "sv_random_seed 7;map vrliquidtest;wait30;notarget;vr_physbugs_bodies_test water" -Filter "$SHOW" -QuitOn "$END" -Timeout 200 > "$water" 2>&1 &
bash "$KIT/run.sh" "$AGENT" -Script "sv_random_seed 7;map e1m3;wait30;god;notarget;vr_physbugs_bodies_test stones" -Filter "$SHOW" -QuitOn "$END" -Timeout 200 > "$stones" 2>&1 &
bash "$KIT/run.sh" "$AGENT" -Script "$PRE;vr_physbugs_bodies_test" -Filter "$SHOW" -QuitOn "$END" -Timeout 300 > "$log" 2>&1
wait
grep -ah "^physbugs_bodies: " "$log" "$drawn" "$two" "$water" "$stones" | grep -av "passed, "
expect_verdict "$(cat "$log")" "physbugs_bodies" "vr_physbugs_bodies_test"
expect_verdict "$(cat "$drawn")" "physbugs_bodies" "vr_physbugs_bodies_test drawn"
expect_verdict "$(cat "$two")" "physbugs_bodies" "vr_physbugs_bodies_test two"
expect_verdict "$(cat "$water")" "physbugs_bodies" "vr_physbugs_bodies_test water"
expect_verdict "$(cat "$stones")" "physbugs_bodies" "vr_physbugs_bodies_test stones"
# worn_tank: "<n> stalls": the frames of 60 that show the falling body where the last one did
grep -a "pelvis:" "$drawn"
stalls=$(grep -a "pelvis:" "$drawn" | sed -E 's/.* ([0-9]+) stalls.*/\1/')
check $([ -n "$stalls" ] && [ "$stalls" -le 3 ] && echo 1 || echo 0) "worn_tank: the falling wearer drawn in even steps (${stalls:-no} frames of 60 shown twice)"
# claw: "<n> of <m> corners missed, the farthest <d> units out", as it falls and lies
grep -a "^reach: " "$drawn" | sort -t, -k2 | tail -1
read -r looks missed far <<< "$(grep -a "^reach: .* corners missed" "$drawn" | awk '{ n++; m += $4; if ($(NF-2) > f) f = $(NF-2) } END { print n + 0, m + 0, f + 0 }')"
check $([ "$looks" -ge 10 ] && [ "$far" -gt 90 ] && [ "$missed" = 0 ] && echo 1 || echo 0) "claw: a fist finds the dead shambler wherever it is drawn ($missed corners missed in $looks looks, out to $far units)"
check $(grep -aqs "ENGINE\|TIMEOUT" "$log" "$drawn" "$two" "$water" "$stones" && echo 0 || echo 1) "no engine error, crash or timeout"
verdict
exit $fail
