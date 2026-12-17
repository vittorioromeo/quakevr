#!/bin/bash
# carvedidx_test.sh <agent> -- the carved brushes' pieces found by place (carvedidx: vr_hull_query.cpp's piece trees),
# headless: on e1m1 the floor at the start blasted ten times (a brush of dozens of pieces), then vr_hull_carved check:
# 20000 random points, boxes at rest and sweeps round the craters and at the pieces' edges, each asked through the trees
# and by walking every piece; the contents and the traces must be the same bit for bit. Exits 1 on a failure.
AGENT=$1
source "$(dirname "$0")/qvrtest.sh"
blasts=""
for at in "480 -352" "520 -330" "440 -380" "500 -400" "460 -320" "540 -370" "420 -340" "490 -300" "530 -410" "450 -410"; do
	blasts="$blasts;vr_physics_blast $at 70 240;wait24"
done
log=$(bash $KIT/run.sh $AGENT -Script "vr_geomod 1;map e1m1;wait15;god$blasts;wait72;vr_hull_carved check 20000;toggleconsole;quit" \
	-Filter "^vr_hull_carved|^carvedidx_test" -QuitOn "^carvedidx_test: \d+ passed" -Timeout 240 2>&1 | tr -d '\r')
echo "$log" | grep -a "FAIL\|^carvedidx_test: \|^vr_hull_carved: \|timed out" | cut -c1-240
trees=$(echo "$log" | tr -d '\n' | grep -ao "[0-9]* trees" | head -1 | grep -o "[0-9]*")
check $([ "${trees:-0}" -gt 0 ] && echo 1 || echo 0) "the blasted floor's brushes have trees (${trees:-0})"
expect_verdict "$log" "carvedidx_test" "e1m1: vr_hull_carved check"
verdict
exit $fail
