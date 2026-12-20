#!/bin/bash
# gunsfx_test.sh <agent> -- the command vr_gunsfx_test (Quake/vr/vr_gunsfx_test.inc: the shots' layers and room tails,
# the burst rifle's rounds on any channel, the variation, casings, dry click, each weapon's punch) in VR and flat, with
# sound (-Sound: the layers are made as they load) and the shotgun in the main hand: given (vr_test_give_wid 4;
# impulse 149), in VR in sticky grip mode first (vr_weapon_grip_mode 1: the mock's hands never grip, and impulse 9/2
# alone left the hand empty, so the punch checks after "a gun held in the main hand" never ran).
# Prints each mode's verdict and "gunsfx_test: N passed, M failed" (the modes' sums); exits 1 on a failure.
AGENT=$1; KIT=${KIT:-C:/OHWorkspace/qvr-kit}
SETUP="map e1m1;wait15;god;vr_weapon_grip_mode 1;impulse 9;wait5;vr_test_give_wid 4;impulse 149;wait20"
passed=0; failed=0
for mode in vr flat; do
    extra=""; [ "$mode" = flat ] && extra="-flatscreenmode"
    out=$(bash $KIT/run.sh $AGENT -Sound -ExtraArgs "$extra" -Script "$SETUP;vr_gunsfx_test;wait5;toggleconsole;quit" \
        -Filter "vr_gunsfx_test|ERROR|TIMEOUT" -QuitOn "vr_gunsfx_test: [0-9]+ passed" -Timeout 200 2>&1)
    echo "$out" | grep "FAIL" | sed "s/^/  $mode: /"
    line=$(echo "$out" | grep -o "vr_gunsfx_test: [0-9]* passed, [0-9]* failed" | tail -1)
    echo "  $mode: ${line:-no verdict}"
    p=$(echo "$line" | awk '{ print $2 + 0 }'); f=$(echo "$line" | awk '{ print $4 + 0 }')
    [ -z "$line" ] && f=1
    passed=$((passed + p)); failed=$((failed + f))
done
echo "gunsfx_test: $passed passed, $failed failed"
[ "$failed" -eq 0 ]
