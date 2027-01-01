#!/bin/bash
# doormodels_test.sh <agent> -- the models of broken doors' pieces never stop a map (2026-12-22), headless on e1m1:
#   long    1500 pieces' models made (a long session's): the game saves, and its save loads (the list anew: only the
#           models used). A player who joins such a game: mp_test.py mp_doormodels;
#   full    as many as it gives: refused before the engine's table of models is full (Host_Error), a quarter of it left
#           for the carved world's own.
# Also the brush self-test (a brush of 16 textures: every face drawn) and vr_geomodents_test race.
# Prints PASS/FAIL; exits 1 on a failure.
AGENT=$1; KIT=${KIT:-C:/OHWorkspace/qvr-kit}
source "$(dirname "$0")/qvrtest.sh"
F="^geomod|^brush selftest|^doormodels|Host_Error|overflow|This map needs|vr_waitprint|timed out"
run() { bash $KIT/run.sh $AGENT -Script "$1;toggleconsole;quit" -Filter "$F" -QuitOn "doormodels: done" -Timeout 200 2>&1 | tr -d '\r' | grep -aE "$F"; }
has() { grep -aqE "$1" <<<"$2" && echo 1 || echo 0; }
log=$(run "vr_geomod 1;map e1m1;wait15;god;vr_brush_selftest;vr_geomoddoors fill 500;wait10;vr_geomoddoors fill 500;wait10;vr_geomoddoors fill 500;wait10;save doormodels_t;wait5;load doormodels_t;wait60;vr_geomoddoors fill 0;echo doormodels: done")
echo "$log"
expect_verdict "$log" "brush selftest" "the brush self-test"
# The starting precache count depends on the loaded games. Count the actual batches.
check $([ "$(grep -ac '^geomoddoors_fill: made=500 refused=0 ' <<<"$log")" = 3 ] && echo 1 || echo 0) "1500 pieces' models made"
check $(has "geomoddoors_fill: made=0 .*precached=[1-9][0-9][0-9] " "$log") "the save with them loads"
FILL="vr_geomoddoors fill 500;wait10;" # (over frames, as a game makes them)
log=$(run "vr_geomod 1;map e1m1;wait15;god;$FILL$FILL$FILL$FILL$FILL$FILL$FILL${FILL}vr_geomoddoors fill 0;echo doormodels: done")
echo "$log"
check $(has "geomoddoors_fill: made=[0-9]+ refused=1 " "$log") "the pieces' models stop short of the engine's table"
check $(has "geomoddoors_fill: made=0 .*known=[1-3][0-9][0-9][0-9] of 4096" "$log") "the map goes on, the table not full"
log=$(run "vr_geomod 1;vr_geomod_protect 0;map e1m6;wait15;god;vr_geomodents_test race 55;echo doormodels: done")
echo "$log"
expect_verdict "$log" "geomodents_race" "a blast's question while a crater is being made"
verdict
exit $fail
