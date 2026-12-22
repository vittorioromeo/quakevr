#!/bin/bash
# seat_gesture_test.sh <agent> [mixed|flat ...] -- revseat (docs/vr-port/archive/ROUND28.md "revseat"; Quake/vr/vr_seatgesture_test.cpp
# vr_seat_gesture_test): two local players' teleport aims and drills kept each one's own, coop e1m1, maxplayers 2, a dummy
# sound device. mixed: the mock headset (seat 1) and the desk player (seat 2): a teleport let go while the other turns,
# the other's, both at once; a drill each, one put away, one leaving. flat: two flat-screen players, the drills alone.
# Prints the PASS/FAIL lines and each run's "seat_gesture_test: N passed, M failed"; exits 1 on a failure.
AGENT=${1:?agent}
shift
KIT=C:/OHWorkspace/qvr-kit
S=C:/OHWorkspace/qvr-agents/$AGENT/scratch
mkdir -p "$S"
export SDL_AUDIODRIVER=dummy
bad=0
for mode in ${*:-mixed flat}; do
    LOG=$S/seat_gesture_$mode.log
    ARGS="-noudp"
    [ "$mode" = flat ] && ARGS="-flatscreenmode -noudp"
    bash $KIT/run.sh $AGENT -Sound -ExtraArgs "$ARGS" -QuitOn "seat_gesture_test: [0-9]+ passed" -Timeout 300 \
        -Filter "^seat_gesture_test|Host_Error|SV_Error|Sys_Error|ENGINE CRASH" \
        -Script "volume 0.5; bgmvolume 0; deathmatch 0; coop 1; skill 1; maxplayers 2; vr_seat_gesture_test; map e1m1" > "$LOG" 2>&1
    echo "$mode:"
    grep -a "seat_gesture_test\|Host_Error\|SV_Error\|Sys_Error\|ENGINE CRASH" "$LOG"
    grep -aq "seat_gesture_test: [0-9]* passed, 0 failed" "$LOG" || bad=1
done
exit $bad
