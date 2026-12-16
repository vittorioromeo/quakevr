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
S="vr_geomod 1;vr_geomod_protect 0;vr_geomod_lights 0;map e1m1;wait15;god;notarget;impulse 9;$T find;$T view 0;wait30"
S="$S;$T viewcheck 0;screenshot;r_fullbright 1;wait3;screenshot;r_fullbright 0;$T blastat 0;$T settle;$T view 0;wait30"
S="$S;$T viewcheck 0;screenshot;vr_geomod_test squares"
S="$S;r_fullbright 1;wait3;screenshot;r_fullbright 0;vr_brush_groups;echo geomodrender: shots done;toggleconsole;quit"
for mode in ${MODES-flat vr}; do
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
# geomoddraw: e2m1's floor, his view (a rocket into the floor at his feet), under r_lightmap 1 before the blast and 600
# frames after it settled: the crater's cell as light as the floor was (the map lights cast no shadow of the carved
# world's groups: the pieces' own tops had darkened, the "dark square"). Flat. RUNARGS: run.sh's options (--lto).
P="setpos 1542 154 -8 34 90 0"
# The nearby dog and its shadow can cross the measured cell after the explosion even with notarget on.
S="nomonsters 1;vr_geomod 1;vr_geomod_protect 0;map e2m1;wait15;god;notarget;$P;wait30;r_lightmap 1;wait3;screenshot;r_lightmap 0"
S="$S;$T blastaim;$T settle;$P;wait600;r_lightmap 1;wait3;screenshot;r_lightmap 0;nomonsters 0;echo geomodrender: floor shots done"
S="$S;toggleconsole;quit"
LOG="$HERE/../../scratch/geomodrender_floor.log"
bash "$KIT/run.sh" $RUNARGS "$AGENT" -ExtraArgs "-flatscreenmode" -Clean -Script "$S" \
	-QuitOn "geomodrender: floor shots done" -Filter "^geomodx|geomodrender|ENGINE|TIMEOUT|composed|exit=" -Timeout 300 \
	-Out "geomodrender_floor.png" >"$LOG" 2>&1
log=$(tr -d '\r' <"$LOG")
grep -a -E "ENGINE|TIMEOUT|^geomodx: settle" <<<"$log" | cut -c1-160
expect_verdict "$log" "geomodx_blastaim" "floor: the rocket fired at the floor"
expect_verdict "$log" "geomodx_settle" "floor: the blast carved and settled"
SHOTS=$(grep -a -h 'full size in' <<<"$log" | sed 's/.*full size in //' | tail -1)
res=$(python "$HERE/geomodrender_check.py" "$SHOTS" "$LOG" "floor" --floor)
grep -av ": PASS \|: FAIL " <<<"$res"
while IFS= read -r line; do
	check $(grep -q ": PASS " <<<"$line" && echo 1 || echo 0) "floor: ${line#*: [PF][AI][SI][SL] }"
done < <(grep -a ": PASS \|: FAIL " <<<"$res")
# darksquare: vrdestruct's container, a thin steel wall with a lamp and two boxes behind it. A rocket through the wall:
# the boxes' shadows from the lamp must not fall on the wall's outside (the lamp's world depth had lost the whole cell:
# a dark rectangle, x0.66), and every piece's face on the wall is lit as the wall was (vr_brush_light check).
P="setpos 60 -480 38 0 270 0"
S="vr_scenario highlight_destruction;wait60;noclip;$P;wait30;r_lightmap 1;wait3;screenshot;r_lightmap 0;$T blastview"
S="$S;$T settle;$P;wait300;r_lightmap 1;wait3;screenshot;r_lightmap 0;vr_brush_light check"
S="$S;echo geomodrender: thin wall done;toggleconsole;quit"
LOG="$HERE/../../scratch/geomodrender_thin.log"
bash "$KIT/run.sh" $RUNARGS "$AGENT" -ExtraArgs "-flatscreenmode" -Clean -Script "$S" \
	-QuitOn "geomodrender: thin wall done" -Filter "^geomodx|^brush light check|geomodrender|ENGINE|TIMEOUT|composed|exit=" \
	-Timeout 300 -Out "geomodrender_thin.png" >"$LOG" 2>&1
log=$(tr -d '\r' <"$LOG")
grep -a -E "ENGINE|TIMEOUT|^geomodx: settle" <<<"$log" | cut -c1-160
expect_verdict "$log" "geomodx_settle" "thin wall: the blast carved and settled"
g=$(grep -a -m1 "^brush light check:" <<<"$log" | cut -c1-150)
check $(grep -qE "[1-9][0-9]* points, [0-9]+ differ, 0 visibly, 0 turned" <<<"$g" && echo 1 || echo 0) \
	"thin wall: its pieces lit as the wall was ($g)"
SHOTS=$(grep -a -h 'full size in' <<<"$log" | sed 's/.*full size in //' | tail -1)
res=$(python "$HERE/geomodrender_check.py" "$SHOTS" "$LOG" "thin" --same 0.36 0.42 0.42 0.65)
grep -av ": PASS \|: FAIL " <<<"$res"
while IFS= read -r line; do
	check $(grep -q ": PASS " <<<"$line" && echo 1 || echo 0) "thin wall: ${line#*: [PF][AI][SI][SL] }"
done < <(grep -a ": PASS \|: FAIL " <<<"$res")
# geomodbridge: vrstart's wooden bridge from his quicksave's spot and view (a rocket along the view, at the bridge's
# front): the bridge breaks there and no piece is made in the air (a flat leaf under a plank had become the carve's
# whole box: a cube of planks under the bridge). Flat; shot before and after from 100 units off the bridge.
P="setpos -616.1 -670.4 129.2 3.39 94.1 0"; CAM="setpos -652 -300 140 8 90 0"
S="vr_geomod 1;vr_geomod_protect 0;map vrstart;wait15;god;notarget;impulse 9;noclip;$CAM;wait30;screenshot;$P;wait30"
S="$S;$T blastview;$T settle;$T inworld;$CAM;wait30;screenshot;echo geomodrender: bridge shots done;toggleconsole;quit"
LOG="$HERE/../../scratch/geomodrender_bridge.log"
bash "$KIT/run.sh" $RUNARGS "$AGENT" -ExtraArgs "-flatscreenmode" -Clean -Script "$S" \
	-QuitOn "geomodrender: bridge shots done" -Filter "^geomodx|geomodrender|ENGINE|TIMEOUT|composed|exit=" -Timeout 300 \
	-Out "geomodrender_bridge.png" >"$LOG" 2>&1
log=$(tr -d '\r' <"$LOG")
grep -a -E "ENGINE|TIMEOUT|^geomodx: (settle|inworld|blastview)" <<<"$log" | cut -c1-160
expect_verdict "$log" "geomodx_blastview" "bridge: the rocket fired along his view"
expect_verdict "$log" "geomodx_settle" "bridge: the blast carved and settled"
expect_verdict "$log" "geomodx_inworld" "bridge: it broke there, no piece in the air"
# geomodstyles (lmcolour): start's hall of flickering lights (styles 1 and 6 by turns), rockets into its floor and
# walls: the pieces there have maps of 3 light styles, which the shader reads as three taps (red, green, blue, a style
# a byte); written as the bake lays them (each style's RGB side by side) they drew rainbow squares. slotlight: every
# settled piece's slot read back as the shader reads it equals its bake, every style; 3+ style maps among them.
S="vr_geomod 1;vr_geomod_protect 0;map start;wait15;god;notarget;impulse 9;wait30"
# The third impact must hit the m5_5 wall. At yaw 200 the trace ends on an untextured obstruction and never carves.
for a in "10 160" "10 180" "-10 220" "30 170" "0 120" "20 140"; do
	S="$S;setpos -30 2368 60 $a 0;wait5;$T blastview;$T settle"
done
S="$S;setpos -30 2300 60 10 90 0;wait120;vr_geomod_test slotlight 20;screenshot;echo geomodrender: styles done"
S="$S;toggleconsole;quit"
LOG="$HERE/../../scratch/geomodrender_styles.log"
bash "$KIT/run.sh" $RUNARGS "$AGENT" -ExtraArgs "-flatscreenmode" -Clean -Script "$S" \
	-QuitOn "geomodrender: styles done" -Filter "^geomodx|^geomod_slotlight|^geomod: slotlight|^brush light: brush|geomodrender|ENGINE|TIMEOUT|composed|exit=" \
	-Timeout 300 -Out "geomodrender_styles.png" >"$LOG" 2>&1
log=$(tr -d '\r' <"$LOG")
grep -a -E "ENGINE|TIMEOUT|^geomod: slotlight|^brush light: brush" <<<"$log" | head -8 | cut -c1-160
n=$(grep -acE "^geomodx_settle: [0-9]+ passed, 0 failed" <<<"$log")
check $([ "$n" = 6 ] && echo 1 || echo 0) "styles: the six rockets carved and settled ($n of 6)"
expect_verdict "$log" "geomod_slotlight" "styles: the pieces' light drawn as baked, maps of 3 styles among them"
verdict
exit $fail
