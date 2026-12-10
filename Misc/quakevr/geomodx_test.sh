#!/bin/bash
# geomodx_test.sh <agent> -- the carved world's explosions, Path 3 stage C (vr_blastcarve.cpp, vr_rubble.cpp;
# DEFORMATION.md "Path 3 stage C"), headless on e1m1, one engine run of the self-test's phases (vr_geomodx_test,
# vr_geomodx_test.cpp):
#   find        34 world walls 160 apart, no sky near (from the map's lights, items and start);
#   det1, det2  the same blast on a fresh map before and after the map loads again: the same pieces;
#   plan        the same crater plan from the same blast, another elsewhere, rough, 14..26 facets;
#   rocket      a real rocket (W_FireRocket) sent at a wall, a real grenade (W_FireGrenade) put on a floor; rocketcheck:
#               both carved through T_RadiusDamage, the surfaces open, rubble thrown and capped, none refused;
#   big         a blast twice the size at a wall's foot: a player's box stands 12 units into the old wall;
#   off         vr_geomod_explosions 0: nothing carved;
#   budget      30 walls blasted: none refused half made, within the brush cap (said: brushes after 30), three
#               overlapping blasts with every ray from their middle stopping on something; the steps' times;
#   rubble      the live rubble capped; rubblegone: none left after its life.
# Prints PASS/FAIL per check; exits 1 on a failure.
AGENT=$1; KIT=${KIT:-C:/OHWorkspace/qvr-kit}
source "$(dirname "$0")/qvrtest.sh"
T=vr_geomodx_test
log=$(bash $KIT/run.sh $AGENT -Script "vr_geomod 1;map e1m1;wait15;god;notarget;$T find;$T det1;map e1m1;wait15;god;notarget;\
impulse 9;$T det2;$T plan;$T rocket;wait240;$T rocketcheck;$T big;$T off;$T budget;wait5;$T rubble;wait600;\
$T rubblegone;toggleconsole;quit" \
	-Filter "^geomodx|^deform|^geomod:" -QuitOn "geomodx_rubblegone: \d+ passed" -Timeout 300 2>&1 | tr -d '\r')
echo "$log" | grep -a "^geomodx: \|FAIL\|^deform\|^geomod:"
for p in find det1 det2 plan rocket rocketcheck big off budget rubble rubblegone; do
	expect_verdict "$log" "geomodx_$p" "vr_geomodx_test $p"
done
verdict
exit $fail
