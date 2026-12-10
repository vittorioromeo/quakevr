#!/bin/bash
# geomodprotect_test.sh <agent> -- protected progression (geomodprotect: vr_geomod.hpp "Protected progression"),
# headless, vr_geomodprotect_test's phases (vr_geomodprotect_test.cpp) on e1m1 (a lift, secret doors) and e1m2 (key
# doors, a lift, trains):
#   on   the walls next to each kind blasted three times deeper: stripped to the core, never a hole, the core's look.
#   off  vr_geomod_protect 0, the map loaded again, the same blasts: deeper than the depth (holes as before).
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
verdict
exit $fail
