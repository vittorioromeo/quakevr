#!/bin/bash
# cratergrip_test.sh <agent> [flat|vr] -- walking out of a blasted hole (slopegrip: vr_geomod_grip, vr_geomod_trace.cpp
# carvedGround; vr_cratergrip_test.cpp), headless, as the flat player (SV_WalkMove) and with the mock headset (pmove::walkMove):
#   holes    on the floors of vrdestruct, e1m1 and start: a rocket's hole, a grenade's, a stick of dynamite's: out of each single blast's hole 7 of 8 ways at least by walking alone and no fewer than with Quake's
#            grip, not hurt, no landing heard, no bouncing
#            (Quake's grip, 0, measured beside it: its lines say how it was);
#   seams    prediction and server agree on the ground normal where two carved floors meet
#   slopes   e1m3's and e2m2's own slopes steeper than Quake's walkable 0.7, made pieces as beside a hole: he slides off them along the
#            very same way as with Quake's grip.
# Each game ends on its own verdict; prints PASS/FAIL a phase and `cratergrip: N passed, M failed`.
AGENT=$1; MODES=${2:-flat vr}; KIT=${KIT:-C:/OHWorkspace/qvr-kit}
source "$(dirname "$0")/qvrtest.sh"
T=vr_cratergrip_test
GRIPS=${GRIPS:-0,0.45}
run() { # mode, map, phase and its arguments
	local extra=(); [ "$1" = flat ] && extra=(-ExtraArgs "-flatscreenmode")
	local phase=${3%% *}
	log=$(bash "$KIT/run.sh" "$AGENT" "${extra[@]}" -Script "nomonsters 1;vr_geomod 1;vr_geomod_protect 0;${4:-}map $2;wait15;notarget;$T $3" \
		-Filter "^cratergrip" -QuitOn "cratergrip_$phase: \d+ passed" -Timeout 300 2>&1 | tr -d '\r')
	echo "$log" | grep -a "^cratergrip: HOLE\|^cratergrip: slope\|FAIL\|timed out" | sort | uniq -c | sed "s/^/$1 $2 /"
	expect_verdict "$log" "cratergrip_$phase" "$1, $2: $phase"
}
for m in $MODES; do
	run $m vrdestruct "seams r,g,d 200" "sv_random_seed 4;"
	run $m vrdestruct "holes r,g,d $GRIPS"
	run $m e1m1 "holes r,g,d $GRIPS"
	run $m start "holes r,g,d $GRIPS"
	run $m e1m3 "slopes"
	run $m e2m2 "slopes"
done
verdict
exit $fail
