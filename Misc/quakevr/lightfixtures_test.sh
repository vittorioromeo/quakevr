#!/bin/bash
# lightfixtures_test.sh <agent> [out.png] [perf] -- a light fixture blasted away puts its lights out (geomodlights,
# 2026-12-11; vr_lightfixtures.cpp; the self-test's phases: vr_lightfixtures_test.cpp), headless on e1m1, one run:
#   find    a light held by a fixture and a surface it lights, away from the fixture;
#   blast   the fixture blasted until the light is out;
#   check   the surface's light its compiled light less the lights out's compiled share (15%), shown, <= 0.5 ms a frame
#           (screenshots before and after: out.png);
#   loaded  saved and loaded: the light out again, the same light (and hash).
# "perf" (third argument): then every light within 384 units of the surface forced out (a room), and every light of the
# map (the whole map): the relight's surfaces, traces, pool milliseconds, frames and seconds.
# Prints PASS/FAIL per check; exits 1 on a failure.
AGENT=$1; OUT=${2:-lightfixtures.png}; PERF=$3; KIT=${KIT:-C:/OHWorkspace/qvr-kit}
source "$(dirname "$0")/qvrtest.sh"
T=vr_lightfixtures_test
S="vr_geomod 1;vr_geomod_protect 0;vr_blastmat 0;map e1m1;wait15;god;notarget;$T find;$T view;wait5;screenshot;$T blast;$T check;$T view;wait5;screenshot"
S="$S;save qvr_lightfixtures;load qvr_lightfixtures;wait15;$T loaded"
if [ "$PERF" = "perf" ]; then
	S="$S;map e1m1;wait15;god;notarget;$T find;$T perf room;vr_light_fixtures auto all;map e1m1;wait15;god;notarget;$T find;$T perf map"
fi
S="$S;echo lightfixtures: done;toggleconsole;quit"
log=$(bash $KIT/run.sh $AGENT -Script "$S" -Filter "^lightfixtures|Host_Error" -Clean -Out "$OUT" \
	-QuitOn "lightfixtures: done|^Host_Error:" -Timeout 400 2>&1 | tr -d '\r')
echo "$log" | grep -a "^lightfixtures: \|FAIL"
expect_verdict "$log" "lightfixtures_find" "a light held by a fixture, lighting a surface away from it"
expect_verdict "$log" "lightfixtures_blast" "the fixture blasted: its light out"
expect_verdict "$log" "lightfixtures_check" "the surface darker by the expected factor, shown, <= 0.5 ms a frame"
expect_verdict "$log" "lightfixtures_loaded" "saved and loaded: the light out, the same light"
if [ "$PERF" = "perf" ]; then
	expect_verdict "$log" "lightfixtures_perf_room" "a room's lights out: relit"
	expect_verdict "$log" "lightfixtures_perf_map" "every light out: relit"
fi
check $(grep -q "^Host_Error:" <<<"$log" && echo 0 || echo 1) "no Host_Error"
verdict
exit $fail
