#!/bin/bash
# modellight_test.sh <agent> -- the light direction a standing model keeps (vr_modellight.cpp), headless on e2m1, one
# engine run: three green armours behind a thin wall with a map light before it (vr_worldrelight_test's find):
#   still    the direction stays the same while nothing changes;
#   carved   the wall blasted open: every armour's direction is another, and a fresh trace gives every kept one again
#            (r_perf_off 131072: "N differ").
# Prints PASS/FAIL per check; exits 1 on a failure.
AGENT=$1; KIT=${KIT:-C:/OHWorkspace/qvr-kit}
source "$(dirname "$0")/qvrtest.sh"
T=vr_worldrelight_test
I="vr_model_light_dir_info armor.mdl"
S="vr_geomod 1;vr_geomod_protect 0;vr_blastmat 0;vr_geomod_lights 0;vr_geomod_rubble 0;map e2m1;wait15;god;notarget;$T find;$T view;wait10"
S="$S;vr_physics_spawn item_armor1 30;vr_physics_spawn item_armor1 50;vr_physics_spawn item_armor1 70;wait150;r_perf_off 131072"
S="$S;echo modellight: before;$I;wait100;echo modellight: still;$I;$T blast;wait200;$I;wait100;echo modellight: carved;$I"
S="$S;echo modellight: done;toggleconsole;quit"
log=$(bash $KIT/run.sh $AGENT -Draw -Script "$S" -Filter "^worldrelight|^light direction|^modellight|Host_Error" -Clean \
	-QuitOn "modellight: done|^Host_Error:" -Timeout 150 2>&1 | tr -d '\r')
echo "$log" | grep -a "^modellight\|^light direction\|FAIL"
part() { sed -n "/^modellight: $1/,/^light directions:/p" <<<"$log" | grep -a "$2" | sort; }
before=$(part before "^light direction of"); still=$(part still "^light direction of"); carved=$(part carved "^light direction of")
expect_verdict "$log" "worldrelight_blast" "the wall blasted open"
check $([ "$(grep -c . <<<"$before")" = 3 ] && echo 1 || echo 0) "three armours drawn"
check $([ -n "$before" ] && [ "$before" = "$still" ] && echo 1 || echo 0) "no carve: the same directions"
check $([ "$(grep -c . <<<"$carved")" = 3 ] && [ -z "$(comm -12 <(echo "$still") <(echo "$carved"))" ] && echo 1 || echo 0) "the wall open: each armour's direction another"
check $(part carved "^light directions:" | grep -q " [1-9][0-9]* kept ones checked, 0 differ" && echo 1 || echo 0) "a fresh trace gives every kept direction again"
check $(grep -q "^Host_Error:" <<<"$log" && echo 0 || echo 1) "no Host_Error"
verdict
exit $fail
