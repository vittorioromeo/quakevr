#!/bin/bash
# geomodsoak_test.sh <agent> -- the carved world under a run of explosions (geomodperf4; DEFORMATION.md "Perf notes,
# pass 5"): on each map loaded fresh, N real rockets (default 200), one every 0.1 s of game time, at the map's walls in
# turn (vr_geomodx_test soak), then soakcheck keeps every frame from the first rocket until every blast is carved and 60
# frames pass with no carve work, and prints the clean frames' median CPU before, the worst frame over it (CPU; the GPU
# where the profiler times it), the 99th percentile, the frames 1 and 2 ms over, and the steady frames after (every
# piece there) against the clean ones. Checks: every rocket fired and blew, the 99th percentile frame over the clean
# ones by at most BUDGET ms (default 30: a regression guard, origin/next is at 8-15 with ~1000 pieces; the goal is 1 ms
# for every frame, the worst printed: a shared GPU makes a frame wait 100-600 ms now and then), the steady frame within
# STEADY % of the clean map's (default 600; origin/next 50-550 with ~1000 pieces, the goal 10). Fixed frames by default;
# REALTIME=1 plays it at wall-clock pace (the author's way: what a player sees), FLAT=1 flat-screen (-flatscreenmode),
# MAPS="e1m1 vrstart", N=200.
AGENT=$1; KIT=${KIT:-C:/OHWorkspace/qvr-kit}; BUDGET=${BUDGET:-30}; STEADY=${STEADY:-600}; N=${N:-200}
MAPS=${MAPS:-"e1m1 vrstart"}
source "$(dirname "$0")/qvrtest.sh"
T=vr_geomodx_test
script="vr_geomod 1;" # (the destructible world on: geomodflag)
last=""
for map in $MAPS; do
	script="${script}map $map;wait15;god;notarget;impulse 9;wait300;$T soak $N 0.1;$T soakcheck $map $BUDGET $STEADY;"
	last=$map
done
extra=""
[ "${FLAT:-0}" = "1" ] && extra="-flatscreenmode"
rt=""
[ "${REALTIME:-0}" = "1" ] && rt="-RealTime" # (a real-time measurement: the frames' pacing as played)
log=$(bash $KIT/run.sh $AGENT $rt -ExtraArgs "$extra" -Script "${script}toggleconsole;quit" \
	-Filter "^geomodx" -QuitOn "geomodx_soak_${last}: \d+ passed" -Timeout 1200 2>&1 | tr -d '\r')
echo "$log" | grep -a "^geomodx: soak\|FAIL"
for map in $MAPS; do
	expect_verdict "$log" "geomodx_soak_$map" "soak: $map, $N rockets (goal: no frame over the clean ones by more than 1 ms, the steady frame within 10%)"
done
verdict
exit $fail
