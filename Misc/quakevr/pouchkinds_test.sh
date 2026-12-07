#!/bin/bash
# pouchkinds_test.sh <agent> -- the ammo pouch in halves only with both kinds carried, and the magazine reload's
# leniency straight from the pouch (pouch; archive/ROUND26.md "pouch"), headless: vr_reload_test 56 (vr_pouchkinds_test.cpp),
# at once: plain nails only (whole), both (halves), lava only (whole, lava); the well 1 cm past the contact (nothing),
# just past the old tolerance (6.5 cm, 47 deg: seated). Ends on its verdict line "pouchkinds: N passed, M failed".
AGENT=$1; KIT=${KIT:-C:/OHWorkspace/qvr-kit}
SET="map e1m1;wait60;developer 1;god;notarget;vr_weapon_grip_mode 1;vr_holster_mode 0;vr_reload_mode 3;wait10"
MOCK="vr_mock_hand main 0.25 1.1 -0.3 0 0 0;wait3;vr_reload_test 56;impulse 125"
log=$(bash "$KIT/run.sh" "$AGENT" -Script "$SET;$MOCK;wait30;toggleconsole;quit" -QuitOn "^pouchkinds: [0-9]+ passed" \
	-Filter "^pouchkinds:|FAIL" 2>&1)
echo "$log" | grep -E "^pouchkinds:|FAIL"
if echo "$log" | grep -qE "^pouchkinds: [1-9][0-9]* passed, 0 failed"; then echo "pouchkinds_test: PASS"; exit 0; fi
echo "pouchkinds_test: FAIL"; exit 1
