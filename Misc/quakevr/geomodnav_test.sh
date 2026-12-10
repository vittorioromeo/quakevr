#!/bin/bash
# geomodnav_test.sh <agent> -- the navmesh through the carved world (geomodnav: vr_nav.cpp, NAVMESH.md 26), headless
# on e1m1, vr_geomod_test's nav phases (vr_geomod_test.cpp), each after vr_nav_settle's "nav: settled":
#   find       a real wall between two open spaces (geomod_test's);
#   navbefore  a grunt-size path from before the wall to behind it does not cross the wall;
#   navcarve   the hole carved through it;
#   navafter   the path now goes through the hole, whole and short; the tiles the carve flagged were rebuilt, as many,
#              and no other (no whole rebuild);
#   navfloor   a ramp's trough carved into the floor (a sloped cylinder): before it, the path to its place ends on the
#              floor; navdown: after it, the path goes down the ramp into it (its end under the floor).
# Prints PASS/FAIL per check; exits 1 on a failure.
AGENT=$1; KIT=${KIT:-C:/OHWorkspace/qvr-kit}
source "$(dirname "$0")/qvrtest.sh"
T=vr_geomod_test
S="vr_nav_settle;vr_waitprint 2000 nav: settled"
log=$(bash $KIT/run.sh $AGENT -Script "vr_geomod 1;map e1m1;wait15;god;notarget;developer 1;$T find;$S;$T navbefore;$T navcarve;\
$S;$T navafter;$T navfloor;$S;$T navdown;toggleconsole;quit" \
	-Filter "^geomod|^nav: (carve|settled)|vr_waitprint" -QuitOn "geomod_navdown: \d+ passed" -Timeout 300 2>&1 | tr -d '\r')
echo "$log" | grep -a "^geomod: wall at\|^geomod: nav\|^nav: carve\|^nav: settled\|timed out\|FAIL"
for p in find navbefore navcarve navafter navfloor navdown; do
	expect_verdict "$log" "geomod_$p" "vr_geomod_test $p"
done
verdict
exit $fail
