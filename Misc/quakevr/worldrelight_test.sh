#!/bin/bash
# worldrelight_test.sh <agent> [out.png] -- the world's own light round a carve made again (geomodrelight, 2026-12-10;
# vr_worldrelight.cpp; the self-test's phases: vr_worldrelight_test.cpp), headless on e1m1, one engine run:
#   find     a thin wall with a map light before it and a world surface behind it the light cannot reach;
#   blast    the wall blasted open (the light's line to the surface clear);
#   check    the surface behind lit through the hole, faded in (a value between seen), the lightmap showing the new
#            light at the end, the main thread's relight <= 0.5 ms a frame (screenshots before and after: out.png); the
#            crater's pieces' first light (their seed, geomodrelight2) within 50% of their bake a face, 25% in all;
#   again    every cell changed (a replica's boxes, a load's): the same light (hash);
#   off/on   vr_brush_bake_world 0: every surface back to compiled; 1: the same light again;
#   loaded   saved and loaded: the same light again on the loaded map;
#   same     (carvefast3; after the check, and in a second run after sweeps of 80 spheres on vrstart) every brush
#            baked again: none comes out with another light than the carves' own rebakes left it.
#   lighteven (carvelight; after that sweep) the craters' cut faces that show are lit alike.
# Prints PASS/FAIL per check; exits 1 on a failure.
AGENT=$1; OUT=${2:-worldrelight.png}; KIT=${KIT:-C:/OHWorkspace/qvr-kit}
source "$(dirname "$0")/qvrtest.sh"
T=vr_worldrelight_test
S="vr_geomod 1;vr_geomod_protect 0;vr_blastmat 0;vr_geomod_lights 0;map e1m1;wait15;god;notarget;$T find;$T view;wait5;screenshot;$T blast;$T check;$T same;$T view;wait5;screenshot"
S="$S;$T again;$T off;$T load;save qvr_worldrelight;load qvr_worldrelight;wait15;$T loaded"
S="$S;echo worldrelight: done;toggleconsole;quit"
log=$(bash $KIT/run.sh $AGENT -Script "$S" -Filter "^worldrelight|Host_Error" -Clean -Out "$OUT" \
	-QuitOn "worldrelight: done|^Host_Error:" -Timeout 300 2>&1 | tr -d '\r')
echo "$log" | grep -a "^worldrelight: \|FAIL"
expect_verdict "$log" "worldrelight_find" "a thin wall between a light and a surface"
expect_verdict "$log" "worldrelight_blast" "the wall blasted open"
expect_verdict "$log" "worldrelight_check" "the surface behind lit through the hole, faded in, <= 0.5 ms a frame, pieces seeded"
expect_verdict "$log" "worldrelight_same" "one crater: every brush's light as a full rebake gives it"
expect_verdict "$log" "worldrelight_again" "every cell changed: the same light"
expect_verdict "$log" "worldrelight_off" "off: back to the compiled light"
expect_verdict "$log" "worldrelight_on" "on again: the same light"
expect_verdict "$log" "worldrelight_loaded" "saved and loaded: the same light"
check $(grep -q "^Host_Error:" <<<"$log" && echo 0 || echo 1) "no Host_Error"
# carvefast3: the sweep on vrstart (where the brushes' fill and the pieces on the world's surfaces read light the
# relight changed after their bake)
S="vr_geomod 1;vr_geomod_protect 0;vr_blastmat 0;vr_geomod_rubble 0;r_particles 0;map vrstart;wait15;god;notarget"
# carvefast4: ... and each group's model a commit takes from the pool the same as merged at the commit (ahead)
# carvefast5: ... and each group's Box3D body updated in place the same shapes as its model's pieces (body)
S="$S;vr_geomodx_test find 12;wait30;vr_geomodx_test ahead on;vr_geomodx_test body on;vr_geomodx_test perf sweep 80;vr_geomodx_test sweep 0 40 6"
# (two more walls: the one sweep's crater shows 18 cut faces, lighteven wants 20 and more to compare)
S="$S;vr_geomodx_test sweep 4 20 6;vr_geomodx_test sweep 8 20 6"
S="$S;vr_geomodx_test perfcheck same 99;vr_geomodx_test ahead;vr_geomodx_test body;$T same;vr_geomodx_test lighteven"
S="$S;vr_geomod_net hash;echo worldrelight: done;toggleconsole;quit"
log=$(bash $KIT/run.sh $AGENT -Script "$S" -Filter "^worldrelight|^geomodx: (sweep|ahead|body|lighteven)|^geomodx_(find|sweep|perf|ahead|body|lighteven)|^geomodnet_hash|Host_Error" -Clean \
	-QuitOn "worldrelight: done|^Host_Error:" -Timeout 400 2>&1 | tr -d '\r')
echo "$log" | grep -a "^worldrelight: \|^geomodx: sweep\|^geomodx: ahead\|^geomodx: lighteven\|FAIL"
expect_verdict "$log" "geomodx_perf" "the sweep started on an uncut map"
expect_verdict "$log" "geomodx_perf_same" "80 promoted boxes, no refusals, settled within the frame budget"
expect_verdict "$log" "geomodx_sweep" "a sweep of vrstart: all of its spheres bored (40, 20 and 20)"
expect_verdict "$log" "worldrelight_same" "a sweep of vrstart: every brush's light as a full rebake gives it"
expect_verdict "$log" "geomodx_ahead" "the groups' models merged ahead: taken, and the same as merged at the commit"
expect_verdict "$log" "geomodx_body" "the groups' Box3D bodies updated in place: the shapes their models' pieces"
# carvelight: ... and the craters' cut faces that show lit alike (none black beside the others, none far brighter)
expect_verdict "$log" "geomodx_lighteven" "the sweep's crater faces lit alike"
echo "$log" | grep -a "^geomodx: body"
check $(grep -q "^Host_Error:" <<<"$log" && echo 0 || echo 1) "no Host_Error (vrstart)"
# carvefast5: the same sweep with the light's slices "still running" at half of the stops (brushlight::trySync made to
# say so: vr_geomodx_test late 1; else only when the OS holds a worker) -- the frame's light step and the craters'
# steps left for the next frame: the same pieces (the net hash) and the same light
hash1=$(grep -a "^geomodnet_hash" <<<"$log" | tail -1)
S2="${S/vr_geomodx_test ahead on;/vr_geomodx_test ahead on;vr_geomodx_test late 1;}"
S2="${S2/;vr_geomod_net hash;echo worldrelight: done/;vr_geomodx_test late;vr_geomod_net hash;echo worldrelight: done}"
log=$(bash $KIT/run.sh $AGENT -Script "$S2" -Filter "^worldrelight|^geomodx: (sweep|ahead|late)|^geomodx_(sweep|perf|ahead|late)|^geomodnet_hash|Host_Error" -Clean \
	-QuitOn "worldrelight: done|^Host_Error:" -Timeout 400 2>&1 | tr -d '\r')
echo "$log" | grep -a "^worldrelight: \|^geomodx: sweep\|^geomodx: late\|^geomodnet_hash\|FAIL"
hash2=$(grep -a "^geomodnet_hash" <<<"$log" | tail -1)
expect_verdict "$log" "geomodx_perf" "the sweep started on an uncut map"
expect_verdict "$log" "geomodx_perf_same" "80 promoted boxes, no refusals, settled within the frame budget"
expect_verdict "$log" "geomodx_sweep" "the sweep again, all of it"
expect_verdict "$log" "geomodx_late" "the light's slices late at half of the stops: steps put off, and done"
expect_verdict "$log" "worldrelight_same" "... every brush's light as a full rebake gives it"
expect_verdict "$log" "geomodx_ahead" "... the groups' models merged ahead the same"
check $([ -n "$hash1" ] && [ "$hash1" = "$hash2" ] && echo 1 || echo 0) "... the same pieces as the sweep without (${hash2:-no hash})"
check $(grep -q "^Host_Error:" <<<"$log" && echo 0 || echo 1) "no Host_Error (vrstart, late)"
verdict
exit $fail
