#!/bin/bash
# geomodflag_test.sh <agent> -- the destructible world's switch (vr_geomod, experimental, Normal by default; geomodflag,
# DEFORMATION.md), headless on e1m1, one engine run with vr_geomod 0 from before the map's load (vr_geomodx_test's
# phases, vr_geomodx_test.cpp):
#   startoff    the map's brushes not classified at its start (no job on the pool), no carved box;
#   the carve command refuses, saying so (vr_test_carve_world: "the destructible world is off");
#   rocket      a real rocket and grenade at the walls (T_RadiusDamage); rocketoff: neither carved, the wall whole;
#   master      a blast carves nothing; vr_geomod 1 for one blast: it carves; 0 again: the next carves nothing.
# (Traces with no carve are the 1.1 world's: crouchfps_test, the hull tests. On: geomod_test, geomodx_test,
# geomodperf_test, geomodphys_test, mp_test.py geomod, each setting vr_geomod 1.)
# Prints PASS/FAIL per check; exits 1 on a failure.
AGENT=$1; KIT=${KIT:-C:/OHWorkspace/qvr-kit}
source "$(dirname "$0")/qvrtest.sh"
T=vr_geomodx_test
log=$(bash $KIT/run.sh $AGENT -Script "vr_geomod 0;map e1m1;wait15;god;notarget;$T startoff;vr_test_carve_world;\
impulse 9;$T rocket;wait240;$T rocketoff;$T master;toggleconsole;quit" \
	-Filter "^geomodx|^deform|^geomod:" -QuitOn "geomodx_master: \d+ passed" -Timeout 240 2>&1 | tr -d '\r')
echo "$log" | grep -a "^geomodx: \|FAIL\|^deform"
for p in startoff rocket rocketoff master; do
	expect_verdict "$log" "geomodx_$p" "vr_geomodx_test $p"
done
check $(grep -aq "^deform: the destructible world is off" <<<"$log" && echo 1 || echo 0) \
	"vr_test_carve_world refuses while the destructible world is off, saying so"
verdict
exit $fail
