#!/bin/bash
# geomodtrace_test.sh <agent> -- the world's traces through the carved world's holes (geomodtraces; vr_geomodtrace_test.cpp),
# headless: on e1m1 and start (his note's map), a flat wall before the player carved, then each site's line through the
# hole goes past the old surface and through the intact wall beside it stops at it (SV_Move, the toolgun's aim, the
# teleport's box, the client's world lines, the carved line the tips and panels use, chase.c's TraceLine, contents).
# Prints PASS/FAIL per map; exits 1 on a failure.
AGENT=$1; KIT=${KIT:-C:/OHWorkspace/qvr-kit}
source "$(dirname "$0")/qvrtest.sh"
T=vr_geomodtrace_test
for m in e1m1 start; do
	log=$(bash $KIT/run.sh $AGENT -Script "vr_geomod 1;map $m;wait15;god;vr_hull_trace_test;$T;toggleconsole;quit" \
		-Filter "^geomodtrace|^hull_trace_test" -QuitOn "^geomodtrace: \d+ passed" -Timeout 240 2>&1 | tr -d '\r')
	echo "$log" | grep -a "FAIL\|^geomodtrace: \|^hull_trace_test: \|timed out"
	expect_verdict "$log" "hull_trace_test" "$m: vr_hull_trace_test"
	expect_verdict "$log" "geomodtrace" "$m: vr_geomodtrace_test"
done
verdict
exit $fail
