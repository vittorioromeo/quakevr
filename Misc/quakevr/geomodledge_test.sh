#!/bin/bash
# geomodledge_test.sh <agent> -- blasted ledges and ladders stop being climbable (geomodledge: vr_ledges.hpp carvedAway,
# vr_climb.cpp ladderBacked), headless on maps/vrmantle.bsp, vr_geomodledge_test's phases (vr_geomodledge_test.cpp):
#   before  block 1's lip taken and mantled onto; no hold on block 2's face at 48; a ladder volume on block 5 held;
#   carve   block 1's lip, block 2's front down to a step at 48, block 5's face behind the ladder carved;
#   after   nothing at the carved lip (exact, lenient), the uncarved lip still taken (world, and a promoted piece); the new
#           step's lip taken and mantled onto; the ladder not held at the hole, still held below it.
# Prints PASS/FAIL per phase; exits 1 on a failure.
AGENT=$1; KIT=${KIT:-C:/OHWorkspace/qvr-kit}
source "$(dirname "$0")/qvrtest.sh"
T=vr_geomodledge_test
log=$(bash $KIT/run.sh $AGENT -Script "vr_geomod 1;map vrmantle;wait15;god;notarget;$T before;$T carve;$T after;toggleconsole;quit" \
	-Filter "^geomodledge" -QuitOn "geomodledge_after: \d+ passed" -Timeout 200 2>&1 | tr -d '\r')
echo "$log" | grep -a "^geomodledge\|timed out"
for p in before carve after; do
	expect_verdict "$log" "geomodledge_$p" "vr_geomodledge_test $p"
done
verdict
exit $fail
