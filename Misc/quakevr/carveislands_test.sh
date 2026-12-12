#!/bin/bash
# carveislands_test.sh <agent> [shots] -- a carve takes the pieces it leaves hanging in the air with it (carveislands,
# ROUND28; vr_carveislands.hpp), on e1m1 (vr_carveislands_test):
#   unit  -- the search on pieces made by hand: a block that hung in the air before the cut stays, one the cut made
#            hang goes;
#   two of the explosion test's walls (vr_geomodx_test find, view i), bored as the drill bores: a ring of bores leaves
#   a column in its middle, a last bore cuts its foot -- with vr_geomod_island_max too small for it the column is left
#   hanging (left: the look before), else it goes with the cut (taken).
# `shots`: each wall shot after its bores (the review's before / after). Prints PASS/FAIL per check.
AGENT=$1; KIT=${KIT:-C:/OHWorkspace/qvr-kit}
source "$(dirname "$0")/qvrtest.sh"
HERE=$(dirname "$0"); mkdir -p "$HERE/../../scratch"
X=vr_geomodx_test; G=vr_carveislands_test
SHOT=""; [ "$2" = "shots" ] && SHOT=";wait60;screenshot"
LOG="$HERE/../../scratch/carveislands.log"
S="vr_geomod 1;vr_geomod_protect 0;vr_geomod_lights 0;map e1m1;wait15;god;notarget;impulse 9;r_fullbright 1;fov 40"
S="$S;$G unit;developer 1"
S="$S;$X find;$X view 0;wait30;tune vr_geomod_island_max 100;$G left$SHOT;tune_reset vr_geomod_island_max"
S="$S;$X view 1;wait30;$G taken$SHOT;developer 0"
bash "$KIT/run.sh" "$AGENT" -ExtraArgs "-flatscreenmode" -Clean -Script "$S;echo carveislands: cases done;toggleconsole;quit" \
	-QuitOn "carveislands: cases done" -Filter "^carveislands|ENGINE|TIMEOUT|composed|full size in|exit=" -Timeout 300 \
	-Out "carveislands.png" >"$LOG" 2>&1
log=$(tr -d '\r' <"$LOG")
grep -a -E "ENGINE|TIMEOUT|^carveislands: (taken|left|unit|island)|FAIL|full size in" <<<"$log" | cut -c1-220
for c in unit left taken; do
	line=$(grep -a "^carveislands_$c:" <<<"$log" | tail -1)
	check $(grep -qE ": [0-9]+ passed, 0 failed" <<<"$line" && echo 1 || echo 0) "$c: ${line:-no verdict}"
done
verdict
exit $fail
