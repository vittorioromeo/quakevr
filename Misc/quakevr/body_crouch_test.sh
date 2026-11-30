#!/bin/bash
# body_crouch_test.sh <agent> -- crouchpose (his note e1m1_2026-11-30_17-15-22: a deep crouch put the ammo pouch out of
# reach and the feet in a weird place; the floor's lying pose): vr_body_crouch_test in a headset game (the mock), at his
# heights (vr_height_calibration 1.56; the head 1.53 m standing, 0.62 his replay's deep crouch, 0.30 on the floor) and at
# the mock's own (standing pose, 0.62, 0.30). Prints each run's "body_crouch_test: N passed, M failed"; exits 1 on a
# failure or no verdict.
AGENT=${1:?agent}
KIT=C:/OHWorkspace/qvr-kit
S=C:/OHWorkspace/qvr-agents/$AGENT/scratch
mkdir -p "$S"
RC=0
run() {
    local log="$S/body_crouch_test_$3.log"
    bash $KIT/run.sh $AGENT -QuitOn "body_crouch_test: [0-9]+ passed" -Timeout 200 \
        -Filter "^body_crouch_test: (FAIL|[0-9])|Host_Error|ENGINE CRASH" \
        -Script "$1map e1m1;wait 30;vr_body_crouch_test $2" > "$log" 2>&1
    grep -a "FAIL\|Host_Error\|ENGINE CRASH" "$log"
    local v
    v=$(grep -a "body_crouch_test: [0-9]* passed" "$log" | tail -1)
    echo "$3: ${v:-body_crouch_test: FAIL no verdict}"
    echo "$v" | grep -q " 0 failed" || RC=1
}
run "vr_height_calibration 1.56;" "1.53 0.62 0.30" his
run "" "" mock
exit $RC
