#!/bin/bash
# Belt pickup, pinch, inversion, relighting, and a real fuse on the yard's rear bench.
AGENT=$1
source "$(dirname "$0")/qvrtest.sh"
run_lighter() {
    local script=$1
    shift
    bash "$KIT/run.sh" "$AGENT" "$@" -Script "developer 1;vr_lighter 1;$script;echo lighter_done" -QuitOn lighter_done -Filter "^flatthrow: fuse contact|^lighter:|^lighter loose=|^walltorch:|dynamite: .* lit|flat throw: .* thrown by|flatkeys: held|lighter_done" 2>&1 | tr -d '\r'
}
states() { grep '^lighter: ' <<<"$1" | cut -d' ' -f2-5 | paste -sd '|' -; }
closed='hand=0 open=0 frame=0 lit=0'
lit='hand=0 open=1 frame=8 lit=1'
out='hand=0 open=1 frame=8 lit=0'
belt='hand=-1 open=0 frame=0 lit=0'
take='map vrtesthall;wait70;vr_mock_hand_to off lighter;wait6;vr_mock_button off grip 1;wait6;vr_lighter_info;vr_mock_hand off -0.15 1.35 -0.4 0 0 0;wait20'
pinch='vr_mock_hand_to main -4 -277 45;wait6;vr_mock_button main trigger 1;wait4;vr_mock_button main trigger 0;wait5;vr_mock_hand main 0.3 1.2 -0.3 0 0 0;wait24;vr_lighter_info'
turn='vr_mock_hand off -0.15 1.35 -0.4 -90 0 0;wait35;vr_lighter_info;vr_mock_hand off -0.15 1.35 -0.4 0 0 0;wait30;vr_lighter_info'
letgo='vr_mock_button off grip 0;wait15;vr_lighter_info'
s=$(states "$(run_lighter "$take;$pinch;$turn;vr_lighter_toggle;wait30;vr_lighter_toggle;wait30;vr_lighter_info;$letgo")")
check $([ "$s" = "$closed|$lit|$out|$out|$lit|$belt" ] && echo 1 || echo 0) "pinch, invert, stay out, reopen and release ($s)"
s=$(states "$(run_lighter "$take;vr_mock_turn_velocity 1;vr_mock_hand_turn off 2 0 0;wait45;vr_mock_hand_turn off 48 0 0;wait24;vr_lighter_info;$letgo")")
check $([ "$s" = "$closed|$lit|$belt" ] && echo 1 || echo 0) "wrist flick ($s)"
s=$(states "$(run_lighter "$take;vr_lighter_toggle;wait30;vr_mock_hand_to main -4 -277 45;wait6;vr_mock_button main grip 1;wait6;vr_mock_button off grip 0;wait8;vr_lighter_info;vr_mock_button main grip 0;wait30;vr_lighter_info")")
check $([ "$s" = "$closed|hand=1 open=1 frame=8 lit=1|$belt" ] && echo 1 || echo 0) "transfer lit lighter ($s)"
s=$(states "$(run_lighter "$take;vr_magholster_return_time 0.8;vr_lighter_toggle;wait30;vr_mock_hand_glide 0.22;vr_mock_hand_to off -4 -250 55;wait10;vr_mock_button off grip 0;wait8;vr_lighter_info;wait300;vr_lighter_info")")
check $([ "$s" = "$closed|hand=-1 open=1 frame=8 lit=1|$belt" ] && echo 1 || echo 0) "throw lit and return closed ($s)"
s=$(run_lighter "vr_scenario highlight_destruction;wait75;setpos 9 620 27 0 90 0;wait30;vr_lighter_take;vr_lighter_toggle;wait30;vr_lighter_info;vr_mock_hand_to off 11 671 41.5;wait30;vr_lighter_info;wait8")
check $(grep -q 'vr_dynbundle lit' <<<"$s" && echo 1 || echo 0) "yard fuse catches"
# Observe the belt hover, throw faster than the former gadget-only cap, and recall in flight.
s=$(run_lighter "map vrtesthall;wait70;vr_mock_hand_to off lighter;wait6;vr_lighter_info;vr_mock_button off grip 1;wait6;vr_mock_hand off -0.15 1.35 -0.4 0 0 0;wait20;vr_magholster_return_time 0;vr_magholster_return_distance 0;vr_lighter_toggle;wait30;vr_mock_hand_glide 0.13;vr_mock_hand_to off -4 -245 55;wait8;vr_mock_button off grip 0;wait2;vr_lighter_info;wait26;vr_lighter_info;vr_magholster_return;wait35;vr_lighter_info")
check $(grep -q 'loose=0 .*hover=1' <<<"$s" && awk -F'speed=' '/loose=1/ && $2+0>3 {n++} END {exit n!=2}' <<<"$s" && [[ $(states "$s") == "$belt|hand=-1 open=1 frame=8 lit=1|hand=-1 open=1 frame=8 lit=1|$belt" ]] && echo 1 || echo 0) "belt hover, uncapped light prop throw, manual recall"
# The current grip drops the torch at (7.3, -284.9, 3.3), facing yaw 78.
# Put the wick at its head (+1.2 along the shaft) after it goes cold.
torch="map vrtesthall;wait70;god;vr_walltorch_die_time 0.1;vr_physics_spawn light_torch_small_walltorch 48 0;vr_mock_hand main 0.1 1.25 -0.25 70 0 0;vr_mock_hand off -0.25 0.85 -0.15 0 0 0;wait20;+grabright;vr_mock_button main grip 1;vr_test_walltorch_shot 24;wait30;vr_mock_hand main 0.15 0.75 -0.15 0 0 0;wait20;-grabright;vr_mock_button main grip 0;wait100;vr_lighter_take;vr_lighter_toggle;wait30;vr_mock_hand main 0.3 1.4 -0.3 0 0 0;wait20;vr_walltorch_die_time 6;vr_mock_hand_to off 7 -283 2;wait100"
for enabled in 0 1; do
    s=$(run_lighter "vr_walltorch_relight $enabled;$torch" | sed '/^lighter_done/,$d')
    check $([[ $(grep -c '^walltorch: out at' <<<"$s") == 1 && $(grep -c '^walltorch: lit again from a lighter' <<<"$s") == "$enabled" ]] && echo 1 || echo 0) "single torch ignition with relighting $enabled"
done
key='vr_mock_key l down;wait3;vr_mock_key l up;wait30;vr_lighter_info'
s=$(states "$(run_lighter "map vrtesthall;wait70;vr_flat_key_lighter l;$key;$key" -ExtraArgs -flatscreenmode)")
check $([ "$s" = "$lit|$belt" ] && echo 1 || echo 0) "flat key ($s)"
# Save during the reach, before the lighter enters the hand. Loading resumes the trip.
s=$(states "$(run_lighter "map vrtesthall;wait70;vr_flat_key_lighter l;vr_mock_key l down;wait2;vr_mock_key l up;wait1;save lighter_reach;wait40;vr_lighter_info;vr_lighter_take;wait20;vr_lighter_info;load lighter_reach;wait50;vr_lighter_info" -ExtraArgs -flatscreenmode)")
check $([ "$s" = "$lit|$belt|$lit" ] && echo 1 || echo 0) "flat key draw resumes after load ($s)"
# Change the hand and lid between snapshots. A replay of L would light the closed case.
swap='vr_mock_key 3 down;wait4;vr_mock_key 3 up;wait55;vr_lighter_info'
s=$(states "$(run_lighter "map vrtesthall;wait70;vr_flat_key_lighter l;vr_flat_key_swap 3;$key;save lighter_lit;wait8;$key;load lighter_lit;wait70;vr_lighter_info;$swap;vr_lighter_toggle;wait30;vr_lighter_info;save lighter_closed;wait8;$key;load lighter_closed;wait70;vr_lighter_info" -ExtraArgs -flatscreenmode)")
main_closed='hand=1 open=0 frame=0 lit=0'
check $([ "$s" = "$lit|$belt|$lit|hand=1 open=1 frame=8 lit=1|$main_closed|$belt|$main_closed" ] && echo 1 || echo 0) "flat save/load preserves hand and flame ($s)"
# Real carried entities on the rear bench. Use the regular hand buttons, with
# the first case held through ignition and the second tapped before winding up.
yard='vr_flat_grenade_debug 1;vr_scenario highlight_destruction;wait75;impulse 47;wait40'
grab='wait30;vr_mock_key h down;wait4;vr_mock_key h up;wait50;vr_flatkeys_test 4;wait6'
s=$(run_lighter "$yard;setpos 10 642 25 18 90 0;$key;$grab;+attack;wait90;-attack;wait30" -ExtraArgs -flatscreenmode)
contact_ok() { awk '/^flatthrow: fuse contact/ && $4+0 >= 0.5 && $4+0 < 0.7 {ok=1} END {exit !ok}' <<<"$1"; }
check $(contact_ok "$s" && grep -q 'vr_dynamite lit' <<<"$s" && grep -q 'vr_dynamite thrown by the main hand' <<<"$s" && echo 1 || echo 0) "stick in main hand, hold through ignition and release"
# Starting a new interaction with a closed lighter strikes it again without stowing.
s=$(run_lighter "$yard;setpos 10 642 25 18 90 0;$key;$grab;vr_lighter_toggle;wait24;vr_lighter_info;+attack;wait90;-attack;wait30" -ExtraArgs -flatscreenmode)
check $(grep -q 'hand=0 open=0 frame=0 lit=0' <<<"$s" && grep -q 'vr_dynamite lit' <<<"$s" && echo 1 || echo 0) "flat: fresh ignition attempt re-strikes a closed lighter"
s=$(run_lighter "$yard;setpos 10 648 25 22 90 0;$grab;impulse 48;wait40;$key;vr_mock_key mouse2 down;wait4;vr_mock_key mouse2 up;wait48;vr_flatkeys_test 4;wait6;vr_mock_key mouse2 down;wait45;vr_mock_key mouse2 up;wait35" -ExtraArgs -flatscreenmode)
check $(contact_ok "$s" && grep -q 'hand=1 open=1 frame=8 lit=1' <<<"$s" && grep -q 'vr_dynbundle lit' <<<"$s" && grep -q 'off vr_dynbundle' <<<"$s" && grep -q 'vr_dynbundle thrown by the off hand' <<<"$s" && echo 1 || echo 0) "main hand lighter, tap to light, hold and release off-hand bundle"
verdict
exit $fail
