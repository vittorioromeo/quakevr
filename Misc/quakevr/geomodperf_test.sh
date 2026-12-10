#!/bin/bash
# geomodperf_test.sh <agent> -- the carved world's explosions' cost a frame (geomodperf 1-3; vr_carveperf.hpp,
# DEFORMATION.md "Perf notes"), headless, on vrstart (the worst map: big brushes, many surfaces) and e1m1, each case on
# the map loaded fresh, REPS times: a real rocket at a wall, a real grenade on a floor, three rockets at three walls at
# once (vr_geomodx_test perf <kind>). perfcheck waits (a frame at a time) until every blast's crater is carved, merged,
# uploaded and baked, then prints the frames' carve work (vr_carveperf: the worst frame's steps, each step's worst, the
# frame's own CPU, the pieces' hash, the frames from a blast to its hole) and checks every blast carved and no frame's
# carve work over FRAME ms (default 100: a busy machine stalls a frame now and then). This script then checks the median
# over the REPS runs of each case's worst frame against BUDGET ms (default 5: geomodperf3's medians are 0.6-2.4 ms on a
# PC, vrstart's three rockets the most; geomodperf2's were 1-13 ms; the 2 ms goal is printed beside it, not checked).
AGENT=$1; KIT=${KIT:-C:/OHWorkspace/qvr-kit}; BUDGET=${BUDGET:-5}; FRAME=${FRAME:-100}; REPS=${REPS:-3}
source "$(dirname "$0")/qvrtest.sh"
T=vr_geomodx_test
script="vr_geomod 1;" # (the destructible world on: geomodflag)
for rep in $(seq 1 $REPS); do
	for map in vrstart e1m1; do
		for kind in rocket grenade triple; do
			script="${script}map $map;wait15;god;notarget;impulse 9;$T perf $kind;$T perfcheck ${map}_${kind}_$rep $FRAME;"
		done
	done
done
log=$(bash $KIT/run.sh $AGENT -Script "${script}toggleconsole;quit" \
	-Filter "^geomodx" -QuitOn "geomodx_perf_e1m1_triple_$REPS: \d+ passed" -Timeout 900 2>&1 | tr -d '\r')
echo "$log" | grep -a "^geomodx: perf .*\(worst\|hash\|hole\)\|FAIL"
for map in vrstart e1m1; do
	for kind in rocket grenade triple; do
		for rep in $(seq 1 $REPS); do
			expect_verdict "$log" "geomodx_perf_${map}_${kind}_$rep" "carve cost: $map $kind (run $rep)"
		done
		# (the median of the runs' worst frames)
		med=$(echo "$log" | grep -a "^geomodx: perf ${map}_${kind}_[0-9]* -- [0-9]* frames" |
			sed 's/.*worst \([0-9.]*\) ms.*/\1/' | sort -g | awk '{v[NR]=$1} END {if (NR) print v[int((NR+1)/2)]; else print "none"}')
		ok=$([ "$med" != "none" ] && awk -v m="$med" -v b="$BUDGET" 'BEGIN {exit !(m <= b)}' && echo 1 || echo 0)
		check $ok "carve cost: $map $kind, the median worst frame $med ms (budget $BUDGET ms; the goal 2)"
	done
done
verdict
exit $fail
