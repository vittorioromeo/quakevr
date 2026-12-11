#!/bin/bash
# brushgrow_test.sh <agent> -- the brush reserve grows in place (brushgrow, ROUND28): a growth (vr_brush_grow: what a
# carve that finds no free slot does) leaves the world's lightmap rows and vertices as they are, makes the lightmap
# texture taller on the GPU and the brush buffers larger with the world's part copied, and the frame looks the same.
# Flat, destruction on, a rocket's crater at wall 0 (vr_geomodx_test blastat 0, settle), seen from view 0: three lit
# shots 2 frames apart, the reserve grown between the second and the third; then three under r_lightmap 1 about a
# second growth. brushgrow_check.py: the frame across a growth changed no more than across the control's 2 frames.
# In the log (developer 1): both growths "grown in place" (no "rebuilt": the old path), the texture taller after
# (lightmap v scale under 1). Runs: e1m1 on the PC's path and under the Quest's ES profile (QVR_GLES_COMPAT=1
# QVR_GLES_CLIP_CONTROL=1: the bound path, the texture arrays, the lit commands), vrstart (BSP2) on the PC's.
# RUNARGS: run.sh's options (--lto). Prints PASS/FAIL lines and `brushgrow: N passed, M failed`.
AGENT=$1; KIT=${KIT:-C:/OHWorkspace/qvr-kit}
source "$(dirname "$0")/qvrtest.sh"
HERE=$(dirname "$0"); mkdir -p "$HERE/../../scratch"
T=vr_geomodx_test
for run in ${RUNS-e1m1:pc e1m1:es vrstart:pc}; do
	MAP=${run%%:*}; MODE=${run#*:}
	ENV=(); [ "$MODE" = es ] && ENV=(QVR_GLES_COMPAT=1 QVR_GLES_CLIP_CONTROL=1)
	S="vr_geomod 1;vr_geomod_protect 0;map $MAP;wait15;god;notarget;impulse 9;$T find;$T blastat 0;$T settle"
	S="$S;$T view 0;r_flatlightstyles 1;wait60;developer 1;screenshot;wait2;screenshot;${BG_GROW-vr_brush_grow};wait2;screenshot"
	S="$S;r_lightmap 1;wait3;screenshot;wait2;screenshot;${BG_GROW-vr_brush_grow};wait2;screenshot;r_lightmap 0;developer 0"
	S="$S;echo brushgrow: shots done;toggleconsole;quit"
	LOG="$HERE/../../scratch/brushgrow_${MAP}_$MODE.log"
	env "${ENV[@]}" bash "$KIT/run.sh" $RUNARGS "$AGENT" -ExtraArgs "-flatscreenmode" -Clean -Script "$S" \
		-QuitOn "brushgrow: shots done" -Filter "^geomodx|^brushes: (grow|rebuilt|room)|brushgrow|ENGINE|TIMEOUT|composed|exit=" \
		-Timeout 400 -Out "brushgrow_${MAP}_$MODE.png" >"$LOG" 2>&1
	log=$(tr -d '\r' <"$LOG")
	grep -a -E "ENGINE|TIMEOUT|^brushes: (grow|rebuilt)" <<<"$log" | cut -c1-200
	expect_verdict "$log" "geomodx_blastat" "$MAP $MODE: the rocket fired at wall 0"
	expect_verdict "$log" "geomodx_settle" "$MAP $MODE: the blast carved and settled"
	n=$(grep -ac "^brushes: grow done" <<<"$log")
	check $([ "$n" = 2 ] && echo 1 || echo 0) "$MAP $MODE: the reserve grew twice ($n of 2)"
	n=$(grep -ac "^brushes: grown in place" <<<"$log"); r=$(grep -ac "^brushes: rebuilt" <<<"$log")
	check $([ "$n" = 2 ] && [ "$r" = 0 ] && echo 1 || echo 0) "$MAP $MODE: both grown in place, none rebuilt ($n in place, $r rebuilt)"
	sc=$(grep -a "^brushes: grow done" <<<"$log" | tail -1 | sed 's/.*lightmap v scale //')
	check $(awk -v s="${sc:-1}" 'BEGIN { print (s > 0 && s < 1) ? 1 : 0 }') \
		"$MAP $MODE: the lightmap texture taller than the world's vertices know after (v scale ${sc:-none})"
	SHOTS=$(grep -a -h 'full size in' <<<"$log" | sed 's/.*full size in //' | tail -1)
	res=$(python "$HERE/brushgrow_check.py" "$SHOTS" "$MAP $MODE")
	grep -av ": PASS \|: FAIL " <<<"$res"
	while IFS= read -r line; do
		check $(grep -q ": PASS " <<<"$line" && echo 1 || echo 0) "$MAP $MODE: ${line#*: [PF][AI][SI][SL] }"
	done < <(grep -a ": PASS \|: FAIL " <<<"$res")
done
verdict
exit $fail
