#!/bin/bash
# geomodperf_test.sh <agent> -- the carved world's explosions' cost a frame (geomodperf; vr_carveperf.hpp,
# DEFORMATION.md "geomodperf"), headless, on vrstart (the worst map: big brushes, many surfaces) and e1m1, each case on
# the map loaded fresh: a real rocket at a wall, a real grenade on a floor, three rockets at three walls at once
# (vr_geomodx_test perf <kind>). perfcheck waits (a frame at a time) until every blast's crater is carved, merged,
# uploaded and baked, then prints the frames' carve work (vr_carveperf: the steps' times, the worst frame, the frame's
# own CPU, the pieces' hash) and checks every blast carved and no frame's carve work over BUDGET ms (default 100: the
# promote and classify hitches of 0.1-1 s this branch removed; the 2 ms goal is printed against, not checked yet:
# the bake slice, the rubble and the slots' upload still take 3-15 ms in a blast's frames on vrstart).
AGENT=$1; KIT=${KIT:-C:/OHWorkspace/qvr-kit}; BUDGET=${BUDGET:-100}
source "$(dirname "$0")/qvrtest.sh"
T=vr_geomodx_test
script=""
for map in vrstart e1m1; do
	for kind in rocket grenade triple; do
		script="${script}map $map;wait15;god;notarget;impulse 9;$T perf $kind;$T perfcheck ${map}_$kind $BUDGET;"
	done
done
log=$(bash $KIT/run.sh $AGENT -Script "${script}toggleconsole;quit" \
	-Filter "^geomodx" -QuitOn "geomodx_perf_e1m1_triple: \d+ passed" -Timeout 600 2>&1 | tr -d '\r')
echo "$log" | grep -a "^geomodx: perf\|FAIL"
for map in vrstart e1m1; do
	for kind in rocket grenade triple; do
		expect_verdict "$log" "geomodx_perf_${map}_$kind" "carve cost: $map $kind"
	done
done
verdict
exit $fail
