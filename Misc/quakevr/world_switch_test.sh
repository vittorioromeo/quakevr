#!/bin/bash
# Needs rogue. Change campaign straight after carving a submerged wall, without waiting for a flood to settle.
AGENT=${1:?agent name}
source "$(dirname "$0")/qvrtest.sh"
script="volume 0;bgmvolume 0;vr_geomod 1;map e1m1;wait30;god;notarget;vr_geomodwater_test diagnostics 1"
script="$script;vr_geomodwater_test blast water 2;vr_campaign_select rogue;wait30;map r2m6;wait60;status"
script="$script;vr_campaign_select id1;wait30;map e1m1;wait60;status;vr_hand_reload;vr_model_space_test;echo world_switch_done;quit"
log=$(bash "$KIT/run.sh" "$AGENT" -Script "$script" -QuitOn "world_switch_done" \
    -Filter "geomodwater|Host_Error|Sys_Error|world_switch_done|vr_model_space_test|Unknown command|FAIL|map:|map +:" -Timeout 180)
echo "$log"
expect_verdict "$log" geomodwater_blast "the underwater carve ran"
check $(grep -aqE 'map *: +r2m6' <<<"$log" && echo 1 || echo 0) "the mission pack loaded"
check $(grep -aqE 'map *: +e1m1' <<<"$log" && echo 1 || echo 0) "the base campaign loaded again"
expect_verdict "$log" vr_model_space_test "model data after the switch and rig reload"
verdict
exit "$fail"
