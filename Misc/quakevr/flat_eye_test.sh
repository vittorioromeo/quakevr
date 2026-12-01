#!/bin/bash
# flat_eye_test.sh <agent> [extra script] -- deskcam (his words 2026-12-01: "Let's try lifting the camera and un-shortening
# the legs"): single-player flat play on vrtesthall, standing still: the view and the posed head at the flat body's own eye
# height over the box's feet (vr_flat_eye_from_body 1: vr_flat_body_height times the world scale's units, 48.8 at the
# defaults), the lower foot on the floor (Quake/vr/vr_flatfeet.cpp vr_flat_eye_test). The splitscreen seats: flat_feet_test.sh;
# the mixed desk seat: seat_mixed_test.sh. Prints "flat_eye_test: N passed, M failed"; exits 1 on a failure or no verdict.
AGENT=${1:?agent}
EXTRA=${2:-}
KIT=C:/OHWorkspace/qvr-kit
S=C:/OHWorkspace/qvr-agents/$AGENT/scratch
mkdir -p "$S"
LOG=$S/flat_eye_test.log
# (wait120: the spawn's drop to the floor and the body's first poses; the test reads the last drawn frame)
bash $KIT/run.sh $AGENT -ExtraArgs "-flatscreenmode" -QuitOn "flat_eye_test: [0-9]+ passed" -Timeout 120 \
    -Filter "^flat_eye_test|^vr_feet_floor|Host_Error|SV_Error|Sys_Error|ENGINE CRASH" \
    -Script "map vrtesthall; $EXTRA wait120; vr_feet_floor; vr_flat_eye_test" > "$LOG" 2>&1
grep -a "flat_eye_test\|vr_feet_floor\|Host_Error\|SV_Error\|Sys_Error\|ENGINE CRASH" "$LOG"
V=$(grep -a "flat_eye_test: [0-9]* passed" "$LOG" | tail -1)
[ -n "$V" ] || { echo "flat_eye_test: FAIL no verdict (see $LOG)"; exit 1; }
echo "$V" | grep -q " 0 failed"
