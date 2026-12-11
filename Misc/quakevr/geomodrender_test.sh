#!/bin/bash
# geomodrender_test.sh <agent> -- a rocket's crater is drawn (geomodfix, ROUND28): the world's pieces a blast makes
# are seen in the frame, not only made and solid. A rocket at a wall's middle (vr_geomodx_test blastat 0: the real
# W_FireRocket, the staged swap's path), waited out (settle), seen from 112 units (view 0), the same place shot before
# and after, lit and fullbright; geomodrender_check.py: the crater's middle not a black void, lit, its faces textured.
# In engine: vr_brush_groups -- the crater's pieces in groups, every one built in world space (the group entity sits at
# the origin: a piece built about its own origin is drawn off near the map's origin -- the 2026-12-11 void).
# Two runs: flat (-flatscreenmode) and the mock headset (VR's stereo targets). Prints PASS/FAIL per check.
AGENT=$1; KIT=${KIT:-C:/OHWorkspace/qvr-kit}
source "$(dirname "$0")/qvrtest.sh"
HERE=$(dirname "$0"); mkdir -p "$HERE/../../scratch"
T=vr_geomodx_test
# (geomodsquares: view 0 now stands clear of the wall's pillar -- the physics had put the player back at the start:
# the shots from there --; viewcheck proves each shot is from the view's spot; squares: no square, by the pieces)
S="vr_geomod 1;vr_geomod_protect 0;map e1m1;wait15;god;notarget;impulse 9;$T find;$T view 0;wait30"
S="$S;$T viewcheck 0;screenshot;r_fullbright 1;wait3;screenshot;r_fullbright 0;$T blastat 0;$T settle;$T view 0;wait30"
S="$S;$T viewcheck 0;screenshot;vr_geomod_test squares"
S="$S;r_fullbright 1;wait3;screenshot;r_fullbright 0;vr_brush_groups;echo geomodrender: shots done;toggleconsole;quit"
for mode in flat vr; do
	EXTRA=(); [ $mode = flat ] && EXTRA=(-ExtraArgs "-flatscreenmode")
	LOG="$HERE/../../scratch/geomodrender_$mode.log"
	bash "$KIT/run.sh" "$AGENT" "${EXTRA[@]}" -Clean -Script "$S" -QuitOn "geomodrender: shots done" \
		-Filter "^geomodx|^geomod_squares|^geomod: square|^brush groups|geomodrender|ENGINE|TIMEOUT|composed|exit=" -Timeout 300 \
		-Out "geomodrender_$mode.png" >"$LOG" 2>&1
	log=$(tr -d '\r' <"$LOG")
	grep -a -E "ENGINE|TIMEOUT|^geomodx: settle|^brush groups" <<<"$log" | cut -c1-160
	expect_verdict "$log" "geomodx_blastat" "$mode: the rocket fired at wall 0"
	expect_verdict "$log" "geomodx_settle" "$mode: the blast carved and settled"
	expect_verdict "$log" "geomod_squares" "$mode: no square (the crater's faces on the wall each the wall's texture)"
	n=$(grep -acE "^geomodx_viewcheck: [0-9]+ passed, 0 failed" <<<"$log")
	check $([ "$n" = 2 ] && echo 1 || echo 0) "$mode: both shots from the view's spot ($n of 2 viewchecks passed)"
	g=$(grep -a "^brush groups:" <<<"$log" | tail -1)
	check $(grep -qE "[1-9][0-9]* in groups" <<<"$g" && grep -q ", 0 not in world space" <<<"$g" && echo 1 || echo 0) \
		"$mode: the crater's pieces in groups, all in world space (${g:-no vr_brush_groups line})"
	SHOTS=$(grep -a -h 'full size in' <<<"$log" | sed 's/.*full size in //' | tail -1)
	res=$(python "$HERE/geomodrender_check.py" "$SHOTS" "$LOG" "$mode")
	grep -av ": PASS \|: FAIL " <<<"$res"
	while IFS= read -r line; do
		check $(grep -q ": PASS " <<<"$line" && echo 1 || echo 0) "$mode: ${line#*: [PF][AI][SI][SL] }"
	done < <(grep -a ": PASS \|: FAIL " <<<"$res")
done
verdict
exit $fail
