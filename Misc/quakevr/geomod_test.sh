#!/bin/bash
# geomod_test.sh <agent> -- the carved world, Path 3 (vr_geomod.cpp; DEFORMATION.md "Path 3"), headless on e1m1, one
# engine run of the self-test's phases (vr_geomod_test, vr_geomod_test.cpp):
#   find     a real wall between two open spaces (flat, 4..128 thick, breakable, room for a player both sides);
#   carve    vr_test_carve_world's promote + cut through it: the player's box (narrowed) and Quake's 32 box walk
#            through start to end in 2-unit steps, never starting in solid, both ways; a box beside the hole is still
#            blocked; point contents empty in the crater, solid in the wall left; a shot passes through the hole;
#   overlap  a second carve overlapping the first: nothing in the first box promoted again, both holes open; every ray
#            from both craters stops on something drawn (a piece, or a world face outside the boxes: no gap);
#   outside  an outer wall (bedrock behind it) carved: the wall cut, the bedrock promoted but not cut, the tunnel ends on
#            its face, no ray from the crater reaches the void or the far rooms;
#   light    once baked (300 frames), the pieces that show are lit: the wall's near and far faces, the crater's sides
#            none black; the bedrock lit and darker than the crater's sides;
#            and every bedrock face is the bedrock texture (the built-in dark rock), world-aligned;
#   vis      the PVS through the carve (vr_geomod_vis.cpp): from the crater (its leaf solid) both rooms, not the whole
#            map; room A sees room B through the hole, a far leaf stays culled; the door/lift room A sees is sent from
#            the crater; a leafless entity in the crater is sent; the cost a view;
#   shown    every world piece is on the client (sent past the PVS: drawn wherever the player stands);
#   placecrater, visclient: the player's eye in the crater: the door on the client and in the view's PVS (drawn);
#   place, +forward, walked: the player really walks through the hole (SV_Physics), and SV_CheckStuck never fires
#            (developer 1: no "Unstuck." / "player is stuck." line);
#   save, map, load, check: a saved game keeps the boxes and the hole;
#   aim      the mock hand turned (pitched down, yawed) and the body turned away: vr_test_carve_world's sphere and
#            cylinder centre on the crosshair's target within a unit (crosshair::target, what the drawn crosshair uses).
# Prints PASS/FAIL per check; exits 1 on a failure.
AGENT=$1; KIT=${KIT:-C:/OHWorkspace/qvr-kit}
source "$(dirname "$0")/qvrtest.sh"
T=vr_geomod_test
log=$(bash $KIT/run.sh $AGENT -Script "vr_geomod 1;map e1m1;wait15;god;notarget;developer 1;$T find;$T carve;$T overlap;$T outside;$T vis;wait300;$T light;\
$T shown;$T placecrater;wait10;$T visclient;$T place;wait5;+forward;wait150;-forward;wait5;$T walked;save geomod_t;wait5;map e1m1;wait15;load geomod_t;wait30;\
$T check;developer 0;vr_mock_hand main 0.25 1.1 -0.3 85 20 0;wait10;$T aim;toggleconsole;quit" \
	-Filter "^geomod|Unstuck|player is stuck" -QuitOn "geomod_aim: \d+ passed" -Timeout 300 2>&1 | tr -d '\r')
echo "$log" | grep -a "^geomod: wall at\|^geomod: carve --\|^geomod: overlap --\|^geomod: outside\|^geomod: light\|^geomod: aim --\|^geomod: [0-9]* of\|^geomod: the player is at\|^geomod: vis\|FAIL"
for p in find carve overlap outside vis light shown placecrater visclient place walked check aim; do
	expect_verdict "$log" "geomod_$p" "vr_geomod_test $p"
done
stuck=$(echo "$log" | grep -ac "Unstuck\|player is stuck")
check "$([ "$stuck" = 0 ] && echo 1)" "SV_CheckStuck never nudged the player ($stuck lines)"
verdict
exit $fail
