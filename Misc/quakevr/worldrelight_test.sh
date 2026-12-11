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
#   same     (carvefast3; after the check, and in a second run after a sweep of 17 craters on vrstart) every brush
#            baked again: none comes out with another light than the carves' own rebakes left it.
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
S="$S;vr_geomodx_test find;wait30;vr_geomodx_test ahead on;vr_geomodx_test sweep 0 40 6"
S="$S;vr_geomodx_test perfcheck same 99;vr_geomodx_test ahead;$T same"
S="$S;echo worldrelight: done;toggleconsole;quit"
log=$(bash $KIT/run.sh $AGENT -Script "$S" -Filter "^worldrelight|^geomodx: (sweep|ahead)|^geomodx_ahead|Host_Error" -Clean \
	-QuitOn "worldrelight: done|^Host_Error:" -Timeout 400 2>&1 | tr -d '\r')
echo "$log" | grep -a "^worldrelight: \|^geomodx: sweep\|^geomodx: ahead\|FAIL"
expect_verdict "$log" "worldrelight_same" "a sweep of vrstart: every brush's light as a full rebake gives it"
expect_verdict "$log" "geomodx_ahead" "the groups' models merged ahead: taken, and the same as merged at the commit"
check $(grep -q "^Host_Error:" <<<"$log" && echo 0 || echo 1) "no Host_Error (vrstart)"
verdict
exit $fail
