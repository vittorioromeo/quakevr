#!/bin/bash
# lightfixtures_test.sh <agent> [out.png] [perf|bench [rounds]] -- a light fixture blasted away puts its lights out
# (geomodlights, 2026-12-11; vr_lightfixtures.cpp; the self-test's phases: vr_lightfixtures_test.cpp), headless on e1m1,
# one run:
#   find     a light held by a fixture and a surface it lights, away from the fixture;
#   models before  (modellight) a monster in the lamp's pool of light; its light, the view model's and your own entity's;
#            (light styles held at their averages, r_flatlightstyles 1, until models: a flickering light near the lamp)
#   blast    the fixture blasted until the light is out;
#   models   (modellight) the models darker as the wall is, none before the wall's lightmap changed;
#   check    the surface's light its compiled light less the lights out's compiled share (15%), shown, <= 0.5 ms a frame
#            (screenshots before and after: out.png);
#   loaded   saved and loaded: the light out again, the same light (and hash);
#   minlight a map minimum (as a "_minlight") between the surface's light and its compiled light: the surface held at it
#            (geomodlights2).
# "perf" (third argument): then every light within 384 units of the surface forced out (a room), and every light of the
# map (the whole map): the relight's surfaces, traces, pool milliseconds, frames and seconds.
# "bench" (third argument; geomodlights2's A/B, run with run.sh's --exclusive and an --lto build): the relight round the
# blasted fixture's boxes (a room) made again A,B,B,A `rounds` times (default 2), then every fixture blasted (the whole
# map) and the same; A: carveDelta's skip of lines blocked outside the boxes off ("again noskip"), B: on. Every run's
# pool ms and hash on the lightfixtures_again_* lines (each mode one hash per box set; A and B within 2 surfaces: see the check).
# Stress (modellight2): rounds of the lights round the surface forced out and, while the light grid's probe jobs run
# on the pool, a world change at once: the save loaded, the map started again, the level changed (in turn). 3 rounds;
# "stress" (third argument): `rounds` (fourth, default 20). Each round's lightfixtures_stress verdict, and the run's end.
# Prints PASS/FAIL per check; exits 1 on a failure.
AGENT=$1; OUT=${2:-lightfixtures.png}; PERF=$3; ROUNDS=${4:-2}; KIT=${KIT:-C:/OHWorkspace/qvr-kit}
source "$(dirname "$0")/qvrtest.sh"
T=vr_lightfixtures_test
S="vr_geomod 1;vr_geomod_protect 0;vr_blastmat 0;map e1m1;wait15;god;notarget;$T find;$T view;wait5;r_flatlightstyles 1;$T models before;screenshot;$T blast;$T models;$T models verify;r_flatlightstyles 0;$T check;$T view;wait5;screenshot"
S="$S;save qvr_lightfixtures;load qvr_lightfixtures;wait15;$T loaded;$T minlight"
ABBA=""
for ((r = 0; r < ROUNDS; r++)); do ABBA="$ABBA;$T again noskip;$T again skip;$T again skip;$T again noskip"; done
if [ "$PERF" = "perf" ]; then
	S="$S;map e1m1;wait15;god;notarget;$T find;$T perf room;vr_light_fixtures auto all;map e1m1;wait15;god;notarget;$T find;$T perf map"
elif [ "$PERF" = "bench" ]; then
	S="$S$ABBA;$T blastall$ABBA"
fi
STRESS=3; [ "$PERF" = "stress" ] && STRESS=${4:-20}
WORLD=("load qvr_lightfixtures_stress" "map e1m1" "changelevel e1m1")
S="$S;map e1m1;wait15;god;notarget;save qvr_lightfixtures_stress"
for ((r = 0; r < STRESS; r++)); do S="$S;$T stress;${WORLD[$((r % 3))]};wait15;god;notarget"; done
S="$S;echo lightfixtures: stress end"
S="$S;echo lightfixtures: done;toggleconsole;quit"
EXTRA=()
[ "$PERF" = "bench" ] && EXTRA=(--exclusive)
log=$(bash $KIT/run.sh "${EXTRA[@]}" $AGENT -Script "$S" -Filter "^lightfixtures|Host_Error" -Clean -Out "$OUT" \
	-QuitOn "lightfixtures: done|^Host_Error:" -Timeout 900 2>&1 | tr -d '\r')
echo "$log" | grep -a "^lightfixtures: \|FAIL"
expect_verdict "$log" "lightfixtures_find" "a light held by a fixture, lighting a surface away from it"
expect_verdict "$log" "lightfixtures_models_before" "a monster under the light, lit by the light grid"
expect_verdict "$log" "lightfixtures_blast" "the fixture blasted: its light out"
expect_verdict "$log" "lightfixtures_models" "the models near the light darker as the wall, not before it"
expect_verdict "$log" "lightfixtures_models_verify" "the models lit as by a grid built anew from the relit world"
expect_verdict "$log" "lightfixtures_check" "the surface darker by the expected factor, shown, <= 0.5 ms a frame"
expect_verdict "$log" "lightfixtures_loaded" "saved and loaded: the light out, the same light"
expect_verdict "$log" "lightfixtures_minlight" "a map minimum: the relit surface held at it"
if [ "$PERF" = "perf" ]; then
	expect_verdict "$log" "lightfixtures_perf_room" "a room's lights out: relit"
	expect_verdict "$log" "lightfixtures_perf_map" "every light out: relit"
fi
if [ "$PERF" = "bench" ]; then
	# Each mode's runs one hash per box set (the room's, the map's); A against B: the surfaces a switch changed (the
	# "changed" of the first run after it). Not the same hash: where the compiled hull grazes an edge exactly (a BSP
	# corner on the line, no solid point on it), A's carved trace "opened" a line that was never shut (light added to
	# a luxel lit already); B leaves it as compiled. e1m1: 1 surface (1 luxel) in each box set.
	ab=$(grep -aoE "blastall|lightfixtures_again_(noskip|skip) -- ([0-9]+ surfaces done, [0-9]+ changed|hash [0-9a-f]+)" <<<"$log" | awk '
		/blastall/ { set++; prev = ""; next }
		/changed/  { mode = $1; ch = $6; if (prev != "" && prev != mode && ch > worst) worst = ch; next }
		/hash/     { k = set ":" mode; if (k in h && h[k] != $NF) bad++; h[k] = $NF; prev = mode; n++ }
		END        { printf "%d %d %d\n", n, bad + 0, worst + 0 }')
	read -r runs bad worst <<<"$ab"
	echo "lightfixtures: bench -- $runs runs, $bad hashes unlike their mode's, A/B switch changed at most $worst surfaces"
	check $([ "$runs" -ge 8 ] && [ "$bad" -eq 0 ] && [ "$worst" -le 2 ] && echo 1 || echo 0) \
		"each mode one light per box set, A and B within 2 surfaces ($runs runs, $bad unlike, $worst changed)"
fi
stressed=$(grep -acE "lightfixtures_stress: 1 passed, 0 failed" <<<"$log")
check $([ "$stressed" -eq "$STRESS" ] && echo 1 || echo 0) \
	"the probe jobs running as the world changed, $stressed of $STRESS rounds (a load, a map, a level change)"
check $(grep -q "^lightfixtures: stress end" <<<"$log" && echo 1 || echo 0) "the run reached its end (no crash)"
check $(grep -q "^Host_Error:" <<<"$log" && echo 0 || echo 1) "no Host_Error"
verdict
exit $fail
