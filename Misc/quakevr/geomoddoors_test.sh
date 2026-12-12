#!/bin/bash
# geomoddoors_test.sh <agent> -- unlocked doors blown off their hinges (geomoddoors: vr_geomoddoors.cpp; geomoddoors2:
# broken in pieces, vr_geomoddoors_frac.cpp), headless on e1m1 with vr_geomod 1, vr_geomoddoors_test's phases
# (vr_geomoddoors_test.cpp):
#   before  which doors can come off (the first double door and three more; the pillar, the bridge, the lift, the secret
#           doors, the trap spikes stay); the shut door blocks a player's box; a counter made its target;
#   key     a door given a key stays under a blast of 500;
#   blast   a rocket's blast before the first double door: both leaves off, each in 6 to 8 solid pieces thrown away,
#           their sounds stopped, its target fired once, the door no longer shuts the doorway, a second blast fires
#           nothing more;
#   rest    (once the pieces are at rest) on the ground, inside the map, Box3D's;
#   block   a piece stops a player's box and a missile's trace; rocketbit(check): a real rocket bursts on it;
#   rebreak a blast breaks a piece in 3-4 again, and one of those: the last break's pieces are debris; fade: gone;
#   sound   the door *5 opened, blown off while it moves: its sound stops (soundoff, soundcheck);
#   frame   door *38's frame carved: the top alone keeps it on, the sides too and it falls out in pieces;
#   loaded  save, map, load: all still off, the pieces there and Box3D's.
# Then e1m2: a real key door stays (keyreal). Prints PASS/FAIL per phase; exits 1 on a failure.
AGENT=$1; KIT=${KIT:-C:/OHWorkspace/qvr-kit}
source "$(dirname "$0")/qvrtest.sh"
T=vr_geomoddoors_test
log=$(bash $KIT/run.sh $AGENT -Script "vr_geomod 1;map e1m1;wait15;god;notarget;$T before;vr_geomoddoors warm *1;vr_waitprint 900 geomoddoors: pieces' models ready;$T key;$T blast;\
vr_waitprint 1200 geomoddoors: bodies at rest;$T rest;$T bitsound metal;$T block;$T rocketbit;vr_waitprint 300 geomoddoors: blast at;\
$T rocketbitcheck;$T rebreak;vr_waitprint 1200 geomoddoors: debris gone;$T fade;$T sound;wait10;$T soundoff;wait10;\
$T soundcheck;$T frame;save geomoddoors_t;wait5;map e1m1;wait15;load geomoddoors_t;wait30;$T loaded;toggleconsole;quit" \
	-Filter "^geomoddoors|vr_waitprint" -QuitOn "geomoddoors_loaded: \d+ passed" -Timeout 400 2>&1 | tr -d '\r')
echo "$log" | grep -a "^geomoddoors\|timed out\|vr_waitprint"
for p in before key blast rest bitsound block rocketbit rocketbitcheck rebreak fade sound soundoff soundcheck frame loaded; do
	expect_verdict "$log" "geomoddoors_$p" "vr_geomoddoors_test $p"
done
log=$(bash $KIT/run.sh $AGENT -Script "vr_geomod 1;map e1m2;wait15;god;notarget;$T keyreal;toggleconsole;quit" \
	-Filter "^geomoddoors" -QuitOn "geomoddoors_keyreal: \d+ passed" -Timeout 120 2>&1 | tr -d '\r')
echo "$log" | grep -a "^geomoddoors\|timed out"
expect_verdict "$log" "geomoddoors_keyreal" "vr_geomoddoors_test keyreal (e1m2)"
# Arcane Dimensions (geomoddoors3): ad_sepulcher's double door *4/*5 (AD's func_door, the native game) as e1m1's.
log=$(bash $KIT/run.sh $AGENT -Games '-game ad -game quakevr' -ExtraArgs '-nomapindex -noaddons' \
	-Script "vr_geomod 1;map ad_sepulcher;wait15;god;notarget;vr_geomoddoors warm *4;vr_waitprint 900 geomoddoors: pieces' models ready;$T adbreak *4;vr_waitprint 1200 geomoddoors: bodies at rest;\
$T rest;$T block;$T rebreak;vr_waitprint 1200 geomoddoors: debris gone;$T fade;$T count;save geomoddoors_ad;wait5;\
map ad_sepulcher;wait15;load geomoddoors_ad;wait30;$T loaded;toggleconsole;quit" \
	-Filter "^geomoddoors|vr_waitprint" -QuitOn "geomoddoors_loaded: \d+ passed" -Timeout 400 2>&1 | tr -d '\r')
echo "$log" | grep -a "^geomoddoors\|timed out\|vr_waitprint"
for p in adbreak rest block rebreak fade count loaded; do
	expect_verdict "$log" "geomoddoors_$p" "AD ad_sepulcher: vr_geomoddoors_test $p"
done
verdict
exit $fail
