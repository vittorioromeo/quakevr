#!/bin/bash
# geomodprotect_test.sh <agent> -- protected progression (geomodprotect: vr_geomod.hpp "Protected progression"),
# headless, vr_geomodprotect_test's phases (vr_geomodprotect_test.cpp) on e1m1 (a lift, secret doors) and e1m2 (key
# doors, a lift, trains):
#   on   the walls next to each kind blasted three times deeper: stripped to the core, never a hole, the core's look.
#   off  vr_geomod_protect 0, the map loaded again, the same blasts: deeper than the depth (holes as before).
#   hug  (geomodprotect2) e1m1: the green armour room's wall opens; the secret door *23's own wall keeps its core.
#   extreme  (vr_geomod 2) e1m2: no zones, the walls by a key door and a secret door open, no door stays for a key.
# Prints PASS/FAIL per phase; exits 1 on a failure.
AGENT=$1; KIT=${KIT:-C:/OHWorkspace/qvr-kit}
source "$(dirname "$0")/qvrtest.sh"
T=vr_geomodprotect_test
for m in e1m1 e1m2; do
	log=$(bash $KIT/run.sh $AGENT -Script "vr_geomod 1;map $m;wait15;god;$T on;map $m;wait15;god;$T off;vr_geomod_protect 1;toggleconsole;quit" \
		-Filter "^geomodprotect" -QuitOn "geomodprotect_off: \d+ passed" -Timeout 300 2>&1 | tr -d '\r')
	echo "$log" | grep -a "^geomodprotect\|timed out"
	for p in on off; do
		expect_verdict "$log" "geomodprotect_$p" "$m: vr_geomodprotect_test $p"
	done
done
# geomodprotect2: e1m1's green armour wall opens, its secret door's wall doesn't (hug); vr_geomod 2 (Extreme) on e1m2:
# no zones, a key door's and a secret door's walls open, no door stays for its key (extreme).
log=$(bash $KIT/run.sh $AGENT -Script "vr_geomod 1;map e1m1;wait15;god;$T hug;vr_geomod 2;map e1m2;wait15;god;$T extreme;vr_geomod 1;toggleconsole;quit" \
	-Filter "^geomodprotect" -QuitOn "geomodprotect_extreme: \d+ passed" -Timeout 300 2>&1 | tr -d '\r')
echo "$log" | grep -a "^geomodprotect\|timed out"
expect_verdict "$log" "geomodprotect_hug" "e1m1: vr_geomodprotect_test hug"
expect_verdict "$log" "geomodprotect_extreme" "e1m2: vr_geomodprotect_test extreme"
verdict
exit $fail
