#!/bin/bash
# carveislands_test.sh <agent> [shots] -- a carve takes the pieces it leaves hanging in the air with it (carveislands,
# ROUND28; vr_carveislands.hpp), on e1m1 (vr_carveislands_test):
#   unit  -- the search on pieces made by hand: flakes that hold only each other, or on a hair, go; a ledge, a plank
#            and a lamp on a chain stay;
#   two of the explosion test's walls (vr_geomodx_test find, view i), bored as the drill bores: a ring of bores leaves
#   a column in its middle, a last bore cuts its foot -- with vr_geomod_island_max too small for it the column is left
#   hanging (left: the look before), else it goes with the cut (taken). The game with the column hanging saved and
#   loaded with the search on: the column is gone (audit: nothing hangs in the air).
#   sweep -- the drill swept over vrstart's bridge boards and an e1m1 wall (a second game; below).
#   sweeps -- random strokes and holes of the drill, and craters, on three maps (the second game too): nothing loose
#            hangs in the air anywhere after them.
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
S="$S;save carveislandstest;wait10;load carveislandstest;wait30;$G audit;map e1m1;wait15;god;notarget;$X find"
S="$S;$X view 1;wait30;$G taken$SHOT;developer 0"
bash "$KIT/run.sh" "$AGENT" -ExtraArgs "-flatscreenmode" -Clean -Script "$S;echo carveislands: cases done;toggleconsole;quit" \
	-QuitOn "carveislands: cases done" -Filter "^carveislands|^audit: least 0.00|ENGINE|TIMEOUT|composed|full size in|exit=" -Timeout 300 \
	-Out "carveislands.png" >"$LOG" 2>&1
log=$(tr -d '\r' <"$LOG")
grep -a -E "ENGINE|TIMEOUT|^carveislands: (taken|left|unit|island)|FAIL|full size in" <<<"$log" | cut -c1-220
for c in unit left taken; do
	line=$(grep -a "^carveislands_$c:" <<<"$log" | tail -1)
	check $(grep -qE ": [0-9]+ passed, 0 failed" <<<"$line" && echo 1 || echo 0) "$c: ${line:-no verdict}"
done
load=$(grep -a "^carveislands: the loaded game's" <<<"$log" | tail -1)
check $(grep -qE ": [1-9][0-9]* hanging in the air taken" <<<"$load" && echo 1 || echo 0) "load: ${load:-nothing said}"
hang=$(grep -a "^audit: least 0.00: [0-9]* groups" <<<"$log" | tail -1)
check $(grep -q ": 0 groups" <<<"$hang" && echo 1 || echo 0) "after the load: ${hang:-no audit}"
# The drill swept over a surface (sweep: rows of bores, the drill's radius or a smaller one that leaves more between
# them): vrstart's bridge boards (the map author's planks, which hang in the air as built: none goes) and an e1m1 wall;
# what the cuts took, and nothing of the surface gone past an island's reach.
LOG2="$HERE/../../scratch/carveislands_sweep.log"
S="vr_geomod 1;vr_geomod_protect 0;vr_geomod_lights 0;map vrstart;wait15;god;notarget;noclip;r_fullbright 1"
S="$S;setpos -560 -235 180 60 90 0;wait60;$G sweep 12 4 4 22 7$SHOT"
S="$S;map e1m1;wait15;god;notarget;$X find;$X view 0;wait30;$G sweep 18 8 4 14 6$SHOT"
for m in vrstart e2m1 e1m2; do S="$S;map $m;wait15;god;notarget;$G sweeps 25 7"; done
bash "$KIT/run.sh" "$AGENT" -ExtraArgs "-flatscreenmode" -Clean -Script "$S;echo carveislands: cases done;toggleconsole;quit" \
	-QuitOn "carveislands: cases done" -Filter "^carveislands|ENGINE|TIMEOUT|composed|full size in|exit=" -Timeout 300 \
	-Out "carveislands_sweep.png" >"$LOG2" 2>&1
log=$(tr -d '\r' <"$LOG2")
grep -a -E "ENGINE|TIMEOUT|^carveislands: sweeps? |FAIL|full size in" <<<"$log" | cut -c1-260
n=$(grep -a -c -E "^carveislands_sweep: [0-9]+ passed, 0 failed" <<<"$log")
check $([ "$n" = "2" ] && echo 1 || echo 0) "sweep: $n of 2 surfaces passed (the boards, the wall)"
n=$(grep -a -c -E "^carveislands_sweeps: [0-9]+ passed, 0 failed" <<<"$log")
check $([ "$n" = "3" ] && echo 1 || echo 0) "sweeps: nothing loose left hanging on $n of 3 maps"
verdict
exit $fail
