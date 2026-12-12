#!/bin/bash
# body_stairs_test.sh <agent> [verbose|""] ["vr flat flat3p flatcrouch"] -- vrbody (his VR note start_2026-12-12_17-11-15: standing between two stair
# steps the IK body dropped and the headset's camera stayed: the head off the body, the shoulders, arms and hands too
# low): vr_body_stairs_test on map start, in a headset game (the mock) and flat-screen (-flatscreenmode: first person,
# third person, crouched). Prints each run's "bodystairs: N passed, M failed"; exits 1 on a failure or no verdict.
AGENT=${1:?agent}
ARGS=${2:-} # (verbose: each spot's numbers)
MODES=${3:-vr flat flat3p flatcrouch} # (which runs)
KIT=C:/OHWorkspace/qvr-kit
S=C:/OHWorkspace/qvr-agents/$AGENT/scratch
mkdir -p "$S"
RC=0
run() {
    local log="$S/body_stairs_test_$1.log"
    bash $KIT/run.sh $AGENT $2 -QuitOn "bodystairs: [0-9]+ passed" -Timeout 400 \
        -Filter "^bodystairs: |Host_Error|ENGINE CRASH" \
        -Script "map start;wait 15;god;vr_body_mode 3;$3;wait 5;vr_body_stairs_test $ARGS" >"$log" 2>&1
    grep -a "FAIL\|Host_Error\|ENGINE CRASH" "$log"
    local v
    v=$(grep -a "bodystairs: [0-9]* passed" "$log" | tail -1)
    echo "$1: ${v:-bodystairs: FAIL no verdict}"
    echo "$v" | grep -q " 0 failed" || RC=1
}
want() { case " $MODES " in *" $1 "*) return 0 ;; esac; return 1; }
want vr && run vr "" "wait 1"
want flat && run flat "-ExtraArgs -flatscreenmode" "wait 1"
want flat3p && run flat3p "-ExtraArgs -flatscreenmode" "vr_flat_tp_toggle"
want flatcrouch && run flatcrouch "-ExtraArgs -flatscreenmode" "+flatcrouch"
exit $RC
