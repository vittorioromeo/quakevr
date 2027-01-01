#!/bin/bash
# Keep the document across manual map changes. A different checklist scene
# must instead shed the old editor, its weapons and its stand-in.
AGENT=${1:?agent}
source "$(dirname "$0")/qvrtest.sh"
status="wait128;vr_rigstudio_status"
script="sv_random_seed 7;vr_scenario ogre_armed_studio;wait135;vr_rigstudio_pose save transient;vr_rigstudio_status"
script+=";map e1m1;$status;map hip1m1;$status;map vrtesthall;$status;vr_rigstudio_undo;vr_rigstudio_status"
script+=";vr_rigstudio_close;wait20;vr_scenario ogre_armed_studio;wait128;vr_scenario rigstudio_bayonet;$status;vr_rigstudio_posekey"
script+=";vr_scenario breach_wood;$status;vr_agrunt_freeze;vr_scenario stop;vr_map_seed 23"
script+=";vr_scenario breach_steel;wait128;vr_scenario stop;vr_weather_seed;vr_map_seed 0"
script+=";vr_scenario rigstudio_axe;wait180;vr_rigstudio_strike"
# Exercise the shipping button without the test tally. The thrust itself logs each start.
script+=";vr_scenario rigstudio_bayonet;wait128;developer 1;vr_agrunt_debug 1;vr_agrunt_bayonet_chance_normal 0.123456"
script+=";vr_rigstudio_close;vr_agrunt_test 243;wait93;edicts;wait440;vr_agrunt_test 245;wait120;edicts"
script+=";vr_agrunt_test;vr_agrunt_bayonet_chance_normal;vr_agrunt_debug 0"
script+=";vr_scenario runall quit ogre_armed_studio quest_gore_close quest_hip_flashlight rigstudio_xbow runload split_dlss"
log=$(bash "$KIT/run.sh" "$AGENT" -ExtraArgs "-flatscreenmode -loopbackonly" \
    -Games "-game hipnotic -game rogue -game ad -game quakevr" -Script "$script" -Timeout 180 -QuitOn '^SCNRUNSUM' \
    -Filter '^rigstudio: |^rigstudio posekey |^strike: |^agrunt: agp: bayonet thrust starts|^agtest: agbyloop: |^health +|^classname +vr_ag(by_dummy|_weapon)|^wi_attach |^SCN(RUN|LEAK|ERR)|^"vr_(agrunt_|weather_seed)|Host_Error|Sys_Error' 2>&1 | tr -d '\r')
check $([[ $(grep -c '^rigstudio: open, subject [1-9].*model progs/vrogre.mdl,.*undo 1 redo 0, unsaved' <<<"$log") == 4 ]] &&
    grep -q '^rigstudio: open, subject .*model progs/vrogre.mdl,.*undo 0 redo 1' <<<"$log" && echo 1 || echo 0) \
    "the ogre and the unsaved pose survive three map changes with working Undo"
check $(grep -q '^rigstudio: open (monster_vr_grunt, weapons 4 0)' <<<"$log" &&
    grep -q '^rigstudio posekey .*Bayonet Thrust).*subject 0 1' <<<"$log" &&
    grep -q '^rigstudio: open, subject .*model progs/vrgrunt.mdl,.*undo 0 redo 0, saved' <<<"$log" && echo 1 || echo 0) \
    "the bayonet scene selects the thrust without inheriting the ogre's aim or launcher"
check $(grep -q '^strike: pose 16 (Horizontal).*playing, loop, speed 0.50x' <<<"$log" && echo 1 || echo 0) \
    "the Enforcer's horizontal axe swing plays at half speed"
check $(grep -q '^rigstudio: closed, subject 0 ' <<<"$log" &&
    grep -q '^"vr_agrunt_freeze" is "0"' <<<"$log" && echo 1 || echo 0) \
    "the next checklist scene starts outside the editor with the actor gone and AI running"
check $(grep -q '^"vr_weather_seed" is "23"' <<<"$log" && echo 1 || echo 0) \
    "ending a checklist test keeps the loaded map's own weather seed"
check $([[ $(grep -c '^agrunt: agp: bayonet thrust starts' <<<"$log") -ge 3 ]] &&
    grep -Eq '^wi_attach +1( |$)' <<<"$log" && echo 1 || echo 0) \
    "Loop in the World plays repeated thrusts with a fitted blade, even without the test harness"
check $([[ $(grep -c '^classname  *vr_agby_dummy' <<<"$log") == 1 ]] &&
    [[ $(grep -c '^classname  *vr_ag_weapon' <<<"$log") == 1 ]] &&
    grep -q '^agtest: agbyloop: stopped' <<<"$log" && echo 1 || echo 0) \
    "stopping the preview removes the dummy and its opponent's weapon"
check $([[ $(grep -Ec '^health +100( |$)' <<<"$log") -ge 2 ]] &&
    ! grep -Eq '^health +500( |$)' <<<"$log" &&
    grep -q '^"vr_agrunt_test" is "0"' <<<"$log" &&
    grep -q '^"vr_agrunt_bayonet_chance_normal" is "0.123456"' <<<"$log" && echo 1 || echo 0) \
    "the preview keeps player health and the normal bayonet chance intact"
check $(grep -q '^SCNRUNSUM|6 run|0 failed|0 skipped' <<<"$log" &&
    ! grep -Eq '^SCN(ERR|LEAK)|Host_Error|Sys_Error' <<<"$log" && echo 1 || echo 0) \
    "both flatscreen campaign transitions pass in a batch"
if [ "$fail" != 0 ]; then echo "$log"; fi
verdict
exit "$fail"
