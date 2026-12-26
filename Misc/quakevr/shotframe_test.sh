#!/bin/bash
# shotframe_test.sh <agent> -- shotframe: a screenshot shows the frame just drawn, whether it was presented or not
# (gl_vidsdl_loading.c VID_ReadLastFrame; vr_shotframe_test stamps each frame with a colour of its own and reads it back
# as `screenshot` does): in the headset and on a flat screen. Prints each run's "shotframe_test: N passed, M failed", then
# "shotframe_test.sh: N passed, M failed"; exits 1 on a failure.
source "$(dirname "$0")/vulkan/not_drawn.sh"
AGENT=${1:?agent}
KIT=C:/OHWorkspace/qvr-kit
S=C:/OHWorkspace/qvr-agents/$AGENT/scratch
mkdir -p "$S"
P=0; F=0
run() {
    NAME=$1; EXTRA=$2
    LOG=$S/shotframe_test_$NAME.log
    bash $KIT/run.sh $AGENT $EXTRA -QuitOn "shotframe_test: [0-9]+ passed" -Timeout 120 \
        -Filter "^shotframe_test|Error|ENGINE CRASH" -Script "map start; wait60; vr_shotframe_test" > "$LOG" 2>&1
    grep -a "shotframe_test:" "$LOG" | grep -v "exit=" | sed "s/^/$NAME: /"
    V=$(grep -a "^shotframe_test: [0-9]* passed" "$LOG" | tail -1)
    if [ -z "$V" ]; then F=$((F + 1)); echo "shotframe_test.sh: FAIL $NAME: no verdict (see $LOG)"; return; fi
    P=$((P + $(echo "$V" | sed 's/.*: \([0-9]*\) passed.*/\1/')))
    F=$((F + $(echo "$V" | sed 's/.* \([0-9]*\) failed.*/\1/')))
}
run vr ""
run flat "-ExtraArgs -flatscreenmode"
echo "shotframe_test.sh: $P passed, $F failed"
[ $F -eq 0 ]
