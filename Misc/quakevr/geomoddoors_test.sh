#!/bin/bash
# geomoddoors_test.sh <agent> -- unlocked doors blown off their hinges (geomoddoors: vr_geomoddoors.cpp), headless on
# e1m1 with vr_geomod 1, vr_geomoddoors_test's phases (vr_geomoddoors_test.cpp):
#   before  which doors can come off (the first double door and three more; the pillar, the bridge, the lift, the secret
#           doors, the trap spikes stay); the shut door blocks a player's box; a counter made its target;
#   key     a door given a key stays under a blast of 500;
#   blast   a rocket's blast before the first double door: both pieces off, two Box3D bodies thrown away, its target
#           fired once, the doorway passable both ways, a second blast fires nothing more;
#   rest    (once the bodies are at rest) off the doorway, inside the map, asleep;
#   frame   door *38's frame carved: the top alone keeps it on, the sides too and it falls out;
#   loaded  save, map, load: all still off, their bodies there and Box3D's.
# Then e1m2: a real key door stays (keyreal). Prints PASS/FAIL per phase; exits 1 on a failure.
AGENT=$1; KIT=${KIT:-C:/OHWorkspace/qvr-kit}
source "$(dirname "$0")/qvrtest.sh"
T=vr_geomoddoors_test
log=$(bash $KIT/run.sh $AGENT -Script "vr_geomod 1;map e1m1;wait15;god;notarget;$T before;$T key;$T blast;\
vr_waitprint 1200 geomoddoors: bodies at rest;$T rest;$T frame;save geomoddoors_t;wait5;map e1m1;wait15;load geomoddoors_t;\
wait30;$T loaded;toggleconsole;quit" \
	-Filter "^geomoddoors|vr_waitprint" -QuitOn "geomoddoors_loaded: \d+ passed" -Timeout 300 2>&1 | tr -d '\r')
echo "$log" | grep -a "^geomoddoors\|timed out\|vr_waitprint"
for p in before key blast rest frame loaded; do
	expect_verdict "$log" "geomoddoors_$p" "vr_geomoddoors_test $p"
done
log=$(bash $KIT/run.sh $AGENT -Script "vr_geomod 1;map e1m2;wait15;god;notarget;$T keyreal;toggleconsole;quit" \
	-Filter "^geomoddoors" -QuitOn "geomoddoors_keyreal: \d+ passed" -Timeout 120 2>&1 | tr -d '\r')
echo "$log" | grep -a "^geomoddoors\|timed out"
expect_verdict "$log" "geomoddoors_keyreal" "vr_geomoddoors_test keyreal (e1m2)"
verdict
exit $fail
