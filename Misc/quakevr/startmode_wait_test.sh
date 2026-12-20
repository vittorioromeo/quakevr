#!/bin/bash
# startmode_wait_test.sh <agent> -- the input made while the game waits for SteamVR it started (Astra's review of next,
# follow-up 4; Quake/vr/vr_startmode_waittest.cpp): presses that began in the wait reach the game in neither half,
# a key or pad button held across its end is no stray press or release, a press from before keeps its release. Both
# endings: `cancel` (Escape stops the wait) and `found` (SteamVR finds the headset). Headless, flat screen, e1m1.
# Verdict per ending "startmode_wait_test: N passed, M failed"; the script's last line "startmode_wait_test.sh: N passed, M failed".
AGENT=${1:?agent}
KIT=C:/OHWorkspace/qvr-kit
S=C:/OHWorkspace/qvr-agents/$AGENT/scratch
mkdir -p "$S"
P=0; F=0
for END in cancel found; do
    LOG=$S/startmode_wait_test_$END.log
    bash $KIT/run.sh $AGENT -ExtraArgs "-flatscreenmode -noudp" -QuitOn "startmode_wait_test: [0-9]+ passed" -Timeout 120 \
        -Clean -Filter "^startmode_wait_test|Host_Error|Sys_Error|ENGINE CRASH|ssertion" \
        -Script "map e1m1; wait30; god; notarget; vr_startmode_wait_test $END" > "$LOG" 2>&1
    echo "== $END"
    grep -a -E "startmode_wait_test: (FAIL|[0-9]+ passed)|Host_Error|Sys_Error|ENGINE CRASH|ssertion" "$LOG"
    V=$(grep -a "startmode_wait_test: [0-9]* passed" "$LOG" | tail -1)
    if [ -z "$V" ]; then F=$((F + 1)); echo "startmode_wait_test: FAIL $END: no verdict (see $LOG)"; continue; fi
    P=$((P + $(echo "$V" | sed 's/.*: \([0-9]*\) passed.*/\1/')))
    F=$((F + $(echo "$V" | sed 's/.* \([0-9]*\) failed.*/\1/')))
done
echo "startmode_wait_test.sh: $P passed, $F failed"
[ $F -eq 0 ]
