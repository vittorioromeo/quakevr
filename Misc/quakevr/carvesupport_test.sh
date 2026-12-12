#!/bin/bash
# carvesupport_test.sh <agent> [out.png] -- a wall torch falls when its wall is carved away at its mount, a standing
# flame goes out when what it stands on is (attachfall, 2026-12-12; vr_carvesupport.cpp; the self-test's phases:
# vr_carvesupport_test.cpp), headless on vrstart, flat-screen play (the screenshots look where the player does), one run:
#   find    a wall torch on its wall with its mount, a standing flame (a static entity) with its support;
#   torch   the wall bored at the torch's mount (the drill's hole): the torch off its wall, a taken one, still lit,
#           fallen; the map light at its mount out (screenshots before and after);
#   flame   what the flame stands on bored away: its static entity drawn no more, its crackle silenced, its map light
#           out, one fire spot fewer (screenshots before and after);
#   loaded  saved and loaded: both as they were left.
# The sound is on (-Sound, at volume 0): the flame's crackle is a static sound, silenced with it.
# Prints PASS/FAIL per check; exits 1 on a failure. The screenshots (torch before, after; flame before, after): out.png.
AGENT=$1; OUT=${2:-carvesupport.png}; KIT=${KIT:-C:/OHWorkspace/qvr-kit}
source "$(dirname "$0")/qvrtest.sh"
T=vr_carvesupport_test
S="volume 0;vr_tips 0;vr_geomod 1;vr_geomod_protect 0;map vrstart;wait15;god;notarget;$T find"
S="$S;$T view torch;wait5;screenshot;$T torch;$T view torch;wait30;screenshot"
S="$S;$T view flame;wait5;screenshot;$T flame;$T view flame;wait30;screenshot"
S="$S;save qvr_carvesupport;load qvr_carvesupport;wait15;$T loaded"
S="$S;vr_carve_support;echo carvesupport: done;toggleconsole;quit"
log=$(bash $KIT/run.sh $AGENT -Sound -ExtraArgs "-flatscreenmode" -Script "$S" -Filter "^carvesupport|^vr_carve_support|Host_Error" -Clean -Out "$OUT" \
	-QuitOn "carvesupport: done|^Host_Error:" -Timeout 300 2>&1 | tr -d '\r')
echo "$log" | grep -a "^carvesupport: \|^vr_carve_support\|FAIL"
expect_verdict "$log" "carvesupport_find" "a wall torch with its mount, a standing flame with its support"
expect_verdict "$log" "carvesupport_torch" "the wall bored at its mount: the torch falls, still lit, its map light out"
expect_verdict "$log" "carvesupport_flame" "its pedestal bored away: the flame out, silent, unlit, its fire spot gone"
expect_verdict "$log" "carvesupport_loaded" "saved and loaded: the torch fallen, the flame out"
check $(grep -q "^carvesupport: done" <<<"$log" && echo 1 || echo 0) "the run reached its end (no crash)"
check $(grep -q "^Host_Error:" <<<"$log" && echo 0 || echo 1) "no Host_Error"
verdict
exit $fail
