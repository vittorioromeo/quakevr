#!/bin/bash
# body_plank_test.sh <agent> -- bodysink (his flat note vrstart_2026-12-11_13-45-59: standing on vrstart's bridge or in
# the hut the body sank and the head floated over the neck): vr_body_plank_test on vrstart, flat-screen
# (-flatscreenmode) and in a headset game (the mock). Prints each run's "bodyplank: N passed, M failed"; exits 1 on a
# failure or no verdict.
AGENT=${1:?agent}
ARGS=${2:-} # (verbose: each spot's numbers)
KIT=C:/OHWorkspace/qvr-kit
S=C:/OHWorkspace/qvr-agents/$AGENT/scratch
mkdir -p "$S"
RC=0
run() {
    local log="$S/body_plank_test_$1.log"
    bash $KIT/run.sh $AGENT $2 -QuitOn "bodyplank: [0-9]+ passed" -Timeout 200 \
        -Filter "^bodyplank: |Host_Error|ENGINE CRASH" \
        -Script "map vrstart;wait 15;god;vr_body_mode 3;vr_body_plank_test $ARGS" >"$log" 2>&1
    grep -a "FAIL\|Host_Error\|ENGINE CRASH" "$log"
    local v
    v=$(grep -a "bodyplank: [0-9]* passed" "$log" | tail -1)
    echo "$1: ${v:-bodyplank: FAIL no verdict}"
    echo "$v" | grep -q " 0 failed" || RC=1
}
run flat "-ExtraArgs -flatscreenmode"
run vr ""
exit $RC
