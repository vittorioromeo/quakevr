#!/bin/bash
# geomod_test.sh <agent> -- the carved world, Path 3 stage A (vr_geomod.cpp; DEFORMATION.md "Path 3"), headless on
# e1m1, one engine run of the self-test's phases (vr_geomod_test, vr_geomod_test.cpp):
#   find     a real wall between two open spaces (flat, 4..128 thick, breakable, room for a player both sides);
#   carve    vr_test_carve_world's promote + cut through it: the player's box (narrowed) and Quake's 32 box walk
#            through start to end in 2-unit steps, never starting in solid, both ways; a box beside the hole is still
#            blocked; point contents empty in the crater, solid in the wall left; a shot passes through the hole;
#   overlap  a second carve overlapping the first: nothing in the first box promoted again, both holes open;
#   outside  a carve on an outside (unbreakable) wall: promoted unbreakable, never cut, still solid;
#   light    once baked (300 frames), the pieces that show are lit: the wall's near and far faces, the crater's sides
#            none black (the bake reads the carved world; a crater face gets the light of the openings it sees);
#   place, +forward, walked: the player really walks through the hole (SV_Physics), and SV_CheckStuck never fires
#            (developer 1: no "Unstuck." / "player is stuck." line);
#   save, map, load, check: a saved game keeps the boxes and the hole.
# Prints PASS/FAIL per check; exits 1 on a failure.
AGENT=$1; KIT=${KIT:-C:/OHWorkspace/qvr-kit}
source "$(dirname "$0")/qvrtest.sh"
T=vr_geomod_test
log=$(bash $KIT/run.sh $AGENT -Script "map e1m1;wait15;god;notarget;developer 1;$T find;$T carve;$T overlap;$T outside;wait300;$T light;\
$T place;wait5;+forward;wait150;-forward;wait5;$T walked;save geomod_t;wait5;map e1m1;wait15;load geomod_t;wait30;\
$T check;developer 0;toggleconsole;quit" -Filter "^geomod|Unstuck|player is stuck" -QuitOn "geomod_check: \d+ passed" \
	-Timeout 300 2>&1 | tr -d '\r')
echo "$log" | grep -a "^geomod: wall at\|^geomod: carve --\|^geomod: overlap --\|^geomod: outside --\|^geomod: the player is at\|FAIL"
for p in find carve overlap outside light place walked check; do
	expect_verdict "$log" "geomod_$p" "vr_geomod_test $p"
done
stuck=$(echo "$log" | grep -ac "Unstuck\|player is stuck")
check "$([ "$stuck" = 0 ] && echo 1)" "SV_CheckStuck never nudged the player ($stuck lines)"
verdict
exit $fail
