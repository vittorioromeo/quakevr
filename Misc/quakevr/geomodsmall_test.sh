#!/bin/bash
# geomodsmall_test.sh <agent> -- small round carves keep a closed wall round their hole (geomodslot, ROUND28): a
# cylinder, a capsule, a sphere and the drill's stepped bore (radii 0.8-2.5, a few carves each deeper, some tilted, the
# drill's merged after each step) into e1m1's walls and vrstart's bridge planks (vr_geomodsmall_test bore: each carve
# made, the wall's volume taken no more than the shape's, the hole open, lines round it to 10 units past the radius
# stopping on the old surface). Each spot shot before and after from the same place, fullbright (the reach promoted before: the same pieces drawn in both), zoomed (fov 15-20,
# flat); geomodsmall_check.py: the frame changed within the hole only (the slot the wall's face had lost the hole's width
# up and down it changed it far outside). Prints PASS/FAIL per check.
AGENT=$1; KIT=${KIT:-C:/OHWorkspace/qvr-kit}
source "$(dirname "$0")/qvrtest.sh"
HERE=$(dirname "$0"); mkdir -p "$HERE/../../scratch"
X=vr_geomodx_test; G=vr_geomodsmall_test
# one bore: the spot aimed at, shot, bored, settled, shot again
bore() { echo "wait60;$G aim;$G reach $1;$G settle;screenshot;wait30;screenshot;$G bore $1;$G settle;screenshot"; }
run() { # <label> <pairs> <script>
	local LOG="$HERE/../../scratch/geomodsmall_$1.log"
	bash "$KIT/run.sh" "$AGENT" -ExtraArgs "-flatscreenmode" -Clean -Script "$3;echo geomodsmall: shots done;toggleconsole;quit" \
		-QuitOn "geomodsmall: shots done" -Filter "^geomodsmall|^geomodx_(find|view)|ENGINE|TIMEOUT|composed|exit=" -Timeout 300 \
		-Out "geomodsmall_$1.png" >"$LOG" 2>&1
	local log; log=$(tr -d '\r' <"$LOG")
	grep -a -E "ENGINE|TIMEOUT|^geomodsmall: (bore|FAIL)" <<<"$log" | cut -c1-200
	n=$(grep -acE "^geomodsmall_bore: [0-9]+ passed, 0 failed" <<<"$log")
	check $([ "$n" = "$2" ] && echo 1 || echo 0) "$1: every bore's checks ($n of $2 bores passed)"
	n=$(grep -acE "^geomodsmall_reach: [0-9]+ passed, 0 failed" <<<"$log")
	check $([ "$n" = "$2" ] && echo 1 || echo 0) "$1: every spot found, its reach promoted, wall round it ($n of $2)"
	local SHOTS; SHOTS=$(grep -a -h 'full size in' <<<"$log" | sed 's/.*full size in //' | tail -1)
	local res; res=$(python "$HERE/geomodsmall_check.py" "$SHOTS" "$LOG" "$1" "$2")
	grep -av ": PASS \|: FAIL " <<<"$res"
	while IFS= read -r line; do
		check $(grep -q ": PASS " <<<"$line" && echo 1 || echo 0) "${line#*: [PF][AI][SI][SL] }"
	done < <(grep -a ": PASS \|: FAIL " <<<"$res")
}
# e1m1: four of the explosion test's walls (vr_geomodx_test find, view i: 150 units before each), fov 15
S="vr_geomod 1;vr_geomod_protect 0;vr_geomod_lights 0;map e1m1;wait15;god;notarget;impulse 9;r_fullbright 1;fov 15"
S="$S;$X find;$X view 0;$(bore 'cylinder 2.5 10 4')"
S="$S;$X view 1;$(bore 'capsule 1.5 8 3 15 0')"
S="$S;$X view 2;$(bore 'sphere 2 6 3')"
S="$S;$X view 9;$(bore 'drill 3.7 10.3 15 10 -6 1')"
run e1m1 4 "$S"
# vrstart: the bridge's planks (woodflr1_2), from 60 units up and to the side, fov 20
# Keep moving raindrops out of the before/after pixel comparison.
S="vr_rain 0;vr_geomod 1;vr_geomod_protect 0;vr_geomod_lights 0;map vrstart;wait15;god;notarget;noclip;r_fullbright 1;fov 20"
S="$S;setpos -652 -235 180 35 90 0;$(bore 'drill 2.5 10.3 15 0 0 1')"
S="$S;setpos -620 -235 180 35 90 0;$(bore 'cylinder 0.8 6 3')"
S="$S;setpos -680 -235 180 35 90 0;$(bore 'sphere 1.5 4 2')"
run vrstart 3 "$S"
verdict
exit $fail
