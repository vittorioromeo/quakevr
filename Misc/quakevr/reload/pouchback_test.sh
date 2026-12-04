#!/bin/bash
# pouchback_test.sh <tree> -- pouchspeed (his note vrtesthall_2026-12-04_00-57-11: "if I detach a magazine, like a normal
# nail magazine from the gun and try to put it back into the ammo pouch, it gets rejected"), the mock end to end:
# vr_reload_test 52's setup (an empty nailgun in the off hand, nails and lava nails: the pouch split), a plain
# magazine taken from the right half and seated, then impulse 9 (every reserve full, as his holster_ammo scene), the
# magazine pulled out by the main hand and let go at the pouch's left (lava) half: back in the pouch at once, the
# nails one magazine over full. Ends on "pouchback_test: PASS|FAIL".
AGENT=$1; KIT=${KIT:-C:/OHWorkspace/qvr-kit}
REP="vr_reload_test 0;impulse 125;wait3"
GRIP="+grabmain;vr_mock_button main grip 1;wait10"
LETGO="vr_mock_button main grip 0;-grabmain;wait5"
WELL="vr_mock_hand_to main lport;wait5;vr_mock_hand_to main lport;wait10"
SET="map e1m1;wait60;developer 1;vr_reload_debug 1;god;notarget;vr_weapon_grip_mode 1;vr_holster_mode 0;vr_reload_mode 3;wait10"
MOCK="vr_reload_test 52;impulse 125;wait5;vr_mock_hand main 0.25 1.1 -0.3 0 0 0;wait3"
TAKE="vr_mock_hand_to main ammopouch -2;wait3;vr_mock_hand_to main ammopouch -2;wait3;$GRIP"
SEAT="$WELL;$LETGO;wait10;impulse 9;wait3"
PULL="$GRIP;vr_mock_hand_to main lport;wait3;vr_mock_hand main 0.45 0.85 -0.1 0 0 70;wait1;vr_mock_hand main 0.5 0.8 -0.05 0 0 90;wait10"
POUCH="vr_mock_hand_to main ammopouch 2;wait5;vr_mock_hand_to main ammopouch 2;wait5"
log=$(bash "$KIT/run.sh" "$AGENT" -Script "$SET;$MOCK;$TAKE;$SEAT;$PULL;$REP;$POUCH;$LETGO;wait5;$REP;echo pouchback done;toggleconsole;quit" \
	-QuitOn "pouchback done" -Timeout 300 -Filter "^reload: (a magazine|the pouch is full|mode 3)|^carry: full up|pouchback done" 2>&1)
echo "$log" | grep -E "^reload: (a magazine|the pouch is full|mode 3)|^carry: full up" | cut -c1-160
if echo "$log" | grep -q "back in the pouch" && ! echo "$log" | grep -qE "the pouch is full|carry: full up" &&
	echo "$log" | grep -q "nails 224"; then
	echo "pouchback_test: PASS"; exit 0
fi
echo "pouchback_test: FAIL"; exit 1
