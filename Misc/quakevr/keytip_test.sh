#!/bin/bash
# keytip_test.sh <agent> -- the tutorial's keycard tip (vr_pickup_test 13, VR_KeyTipTest_*: vrtutorial's keycard crate
# broken, the card held, its tip t2_key_held let out at once, kept at a holster), headless, in VR (the mock) and flat.
# In VR the test puts the card in the main hand as a grab would, so +grabmain must be held through it (ROUND24's run;
# without it the carry ends the next frame: "held in the main hand ... FAIL", "still held FAIL", 6/2). Exits 1 on a failure.
AGENT=$1
source "$(dirname "$0")/qvrtest.sh"
S="map vrtutorial;wait60;vr_tips 1"
log=$(bash $KIT/run.sh $AGENT -Script "$S;+grabmain;vr_pickup_test 13;wait3000;toggleconsole;quit" \
    -QuitOn "keytip test: [0-9]+ passed" -Timeout 240 -Filter "keytip test" 2>&1 | tr -d '\r')
echo "$log" | grep -a "keytip test: FAIL" | head -5
expect_verdict "$log" "keytip test" "VR: the card held with the grip, its tip let out, kept at a holster"
log=$(bash $KIT/run.sh $AGENT -ExtraArgs "-flatscreenmode" -Script "$S;vr_pickup_test 13;wait3000;toggleconsole;quit" \
    -QuitOn "keytip test: [0-9]+ passed" -Timeout 240 -Filter "keytip test" 2>&1 | tr -d '\r')
echo "$log" | grep -a "keytip test: FAIL" | head -5
expect_verdict "$log" "keytip test" "flat: the card taken at once, its tip never let out"
verdict
exit $fail
