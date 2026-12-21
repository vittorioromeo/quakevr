#!/bin/bash
# snd_hands_test.sh <agent> -- the command vr_snd_hands_test (Quake/vr/vr_audio_cmds.cpp; flatownsound): your gun's
# sound (the shotgun's, on your channel 1 as QC's sound() starts it) played from the hand as a spatial voice, flat and
# in VR; with vr_snd_flat_hands 0 flat goes back to Quake's middle of the head and VR stays as it is. The shotgun given
# as gunsfx_test.sh gives it (the hands posed with a gun). With sound (-Sound: the spatial mixer runs).
# Prints each mode's verdict and "snd_hands_test: N passed, M failed" (the modes' sums); exits 1 on a failure.
AGENT=$1; KIT=${KIT:-C:/OHWorkspace/qvr-kit}
SETUP="map e1m1;wait15;god;vr_weapon_grip_mode 1;impulse 9;wait5;vr_test_give_wid 4;impulse 149;wait20"
PEEK="vr_snd_hands_test peek;wait1"
PLAY="vr_snd_play_own weapons/guncock.wav 1 1;$PEEK;$PEEK;$PEEK;$PEEK;$PEEK;$PEEK;$PEEK;$PEEK;$PEEK;$PEEK;$PEEK;$PEEK"
passed=0; failed=0
for mode in vr flat; do
    extra=""; off=1; [ "$mode" = flat ] && extra="-flatscreenmode" && off=0
    S="$SETUP;$PLAY;vr_snd_hands_test 1 $mode;tune vr_snd_flat_hands 0;wait5;$PLAY;vr_snd_hands_test $off ${mode}_flat_hands_0"
    S="$S;tune vr_snd_flat_hands 1;wait5;vr_snd_hands_test done;wait5;toggleconsole;quit"
    out=$(bash $KIT/run.sh $AGENT -Sound -ExtraArgs "$extra" -Script "$S" \
        -Filter "snd_hands_test|ERROR|TIMEOUT" -QuitOn "snd_hands_test: [0-9]+ passed" -Timeout 200 2>&1)
    echo "$out" | grep "snd_hands_test: [a-z]" | grep -v "passed" | sed "s/^/  $mode: /"
    line=$(echo "$out" | grep -o "snd_hands_test: [0-9]* passed, [0-9]* failed" | tail -1)
    echo "  $mode: ${line:-no verdict}"
    p=$(echo "$line" | awk '{ print $2 + 0 }'); f=$(echo "$line" | awk '{ print $4 + 0 }')
    [ -z "$line" ] && f=1
    passed=$((passed + p)); failed=$((failed + f))
done
echo "snd_hands_test: $passed passed, $failed failed"
[ "$failed" -eq 0 ]
