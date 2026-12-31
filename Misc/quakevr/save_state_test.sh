#!/bin/bash
# Change each choice before loading. A same-process load that keeps the
# current toggle would pass a simple save followed immediately by load.
AGENT=$1
source "$(dirname "$0")/qvrtest.sh"
run_snapshot() {
    local script=$1
    shift
    bash "$KIT/run.sh" "$AGENT" "$@" -Script "sv_autosave 0;$script;echo snapshot_done" \
        -QuitOn snapshot_done -Filter 'stance: prone|ironsight:|^gear lights:|^vr_chainsaw_cord_pulled 0|^bullet time meter:|crouch toggle|^torchprobe .* mode |^toolgun: target|^vr_grass_fire_info:|geomoddoors_rocketcheck:|^doubletap state|snapshot_done' 2>&1 | tr -d '\r'
}
sequence() { sed -nE "$1" <<<"$log" | paste -sd ' ' -; }

flat='vr_flat_lean_toggle 1;vr_flat_key_lean_left k;vr_flat_aim_mode 1;vr_flat_lean 1;vr_prone 1'
flat="$flat;vr_bullettime_meter_mode 1;vr_bullettime_enabled 1;vr_bullettime_duration 20;vr_bullettime_cooldown 9"
show='vr_bullettime_meter;vr_flatplay_status;vr_gear_lights_info;vr_chainsaw_cord_pulled'
lean='vr_mock_key k down;wait4;vr_mock_key k up;wait60'
flat="$flat;map vrtesthall;wait70;vr_chainsaw_cord_pulled 1;vr_gear_lights 0;vr_prone_toggle;vr_flat_aim 1;$lean;vr_bullettime_meter 1;vr_bullettime;wait8;$show;save audit_on"
flat="$flat;wait10;vr_bullettime;vr_prone_toggle;vr_gear_lights_toggle;vr_chainsaw_cord_pulled 0;vr_flat_aim 0;$lean;$show;save audit_off"
log=$(run_snapshot "$flat;wait10;load audit_on;wait35;$show;load audit_off;wait35;$show" -ExtraArgs -flatscreenmode)
check $([ "$(sequence 's/^ *stance: prone ([01])\.00, lean (-?[01])\.00/\1,\2/p')" = '1,-1 0,0 1,-1 0,0' ] && echo 1 || echo 0) "saved prone and lean toggles"
check $([ "$(sequence 's/^ *ironsight: (asked|off).*/\1/p')" = 'asked off asked off' ] && echo 1 || echo 0) "aim toggle"
check $([ "$(sequence 's/^gear lights: (on|off) .*/\1/p')" = 'off on off on' ] && echo 1 || echo 0) "gear lights"
check $([ "$(sequence 's/^vr_chainsaw_cord_pulled 0[|]1: ([01]).*/\1/p')" = '1 0 1 0' ] && echo 1 || echo 0) "chainsaw cord hint"
check $([ "$(sequence 's/^bullet time meter: .*\((running|off), kept, cooldown ([0-9]).*/\1\2/p' | sed -E 's/off[1-9]/cooling/g')" = 'running0 cooling running0 cooling' ] && echo 1 || echo 0) "active bullet time and remaining cooldown"

log=$(run_snapshot 'map vrtesthall;wait70;vr_crouch_toggle;wait60;vr_seated_status;save audit_down;wait8;vr_crouch_toggle;wait60;vr_seated_status;save audit_up;wait8;load audit_down;wait35;vr_seated_status;load audit_up;wait35;vr_seated_status')
check $([ "$(sequence 's/^seated: .*crouch toggle (on|off) .*/\1/p')" = 'on off on off' ] && echo 1 || echo 0) "headset crouch"
lamp='vr_flashlight 1;map vrtesthall;wait70;vr_magholster_return_time 0;vr_magholster_return_distance 0;vr_mock_hand off -0.15 1.35 -0.4 0 0 0;wait20;vr_flashlight_give left;vr_mock_button off grip 1;wait20;vr_flashlight_toggle;wait10;vr_flashlight_probe held'
log=$(run_snapshot "$lamp;vr_mock_hand_glide 0.13;vr_mock_hand_to off -4 -245 55;wait10;vr_mock_button off grip 0;wait3;vr_flashlight_probe dropped;save audit_lamp;wait30;vr_magholster_return;wait60;vr_flashlight_probe back;load audit_lamp;wait45;vr_flashlight_probe loaded;vr_magholster_return;wait60;vr_flashlight_probe done")
check $([ "$(sequence 's/^torchprobe [a-z]+ mode ([a-z]+).* on 1 .*/\1/p')" = 'held returning mounted returning mounted' ] && echo 1 || echo 0) "loose flashlight, on and recallable after load"

log=$(run_snapshot 'vr_sprint_toggle 1;map vrtesthall;wait70;+speed;wait3;-speed;wait10;vr_doubletap_test state armed;save audit_sprint;wait8;+speed;wait3;-speed;wait10;vr_doubletap_test state disarmed;save audit_walk;wait8;load audit_sprint;wait50;vr_doubletap_test state sprint;load audit_walk;wait50;vr_doubletap_test state walk')
check $([ "$(sequence 's/^doubletap state .* toggle ([01]) .*/\1/p')" = '1 0 1 0' ] && echo 1 || echo 0) "sprint toggle armed while standing"

# The beam's grip is temporary. A frozen crate and its weld are durable.
world='map vrtesthall;wait70;god;notarget;vr_crate_health 0;impulse 169;vr_weapon_grip_mode 1;wait20;setpos 0 -200 25 0 90 0;wait15;vr_toolgun_tool 2;vr_physics_spawn vr_crate 96 0;vr_physics_spawn vr_crate 96 75;wait90'
aim='vr_toolgun_test_aim ahead 96 -8'
world="$world;$aim;wait15;vr_toolgun_status;vr_mock_button main trigger 1;wait15;vr_toolgun_status;save audit_drag;wait8;vr_mock_button off trigger 1;wait6;vr_mock_button off trigger 0;vr_mock_button main trigger 0;wait15;vr_toolgun_status"
shoot='vr_mock_button main trigger 1;wait5;vr_mock_button main trigger 0'
world="$world;vr_toolgun_tool 4;wait15;$shoot;wait15;vr_toolgun_test_aim -75 -104 16;wait15;vr_toolgun_status;$shoot;wait30;vr_toolgun_status;save audit_world;wait15"
clear='vr_toolgun_unfreeze_all;vr_toolgun_unjoin_all;wait30'
log=$(run_snapshot "$world;$clear;load audit_world;wait75;$aim;wait20;vr_toolgun_status;$clear;load audit_drag;wait75;$aim;wait20;vr_toolgun_status")
check $([ "$(sequence 's/^toolgun: target .* (pinned|loose), ([0-9]+) joints.*/\1\2/p' | awk '{print $(NF-1),$NF}')" = "pinned1 loose0" ] && echo 1 || echo 0) "frozen crate and joint persist, active drag releases"

log=$(run_snapshot 'vr_grass 1;vr_grass_burn_time 10;map e1m1;wait70;god;notarget;setpos 228 1003 -199 27 0 0;wait20;vr_grass_burn_clear;wait10;vr_grass_burn_here 2;wait4;vr_grass_fire_info;save audit_heat;wait10;vr_grass_burn_clear;wait10;vr_grass_fire_info;load audit_heat;wait35;vr_grass_fire_info' -ExtraArgs -flatscreenmode)
check $(sequence 's/^vr_grass_fire_info: .*, ([0-9]+) alight now.*/\1/p' | awk 'NF==3 && $1>0 && $2==0 && $3>0 {ok=1} END{exit !ok}' && echo 1 || echo 0) "active grass fire resumes"
log=$(run_snapshot 'sv_random_seed 1;vr_geomod 1;map e1m1;wait50;god;notarget;give r 50;wait5;vr_geomoddoors_test before;vr_geomoddoors_test rocket;wait50;save audit_door;wait12;load audit_door;wait70;vr_geomoddoors_test rocket;wait50;vr_geomoddoors_test rocketcheck')
expect_verdict "$log" geomoddoors_rocketcheck "first rocket's door damage carries through to the second"
verdict
exit $fail
