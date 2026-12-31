#!/bin/bash
# fistcontact_test.sh <agent> -- vr_fistcontact_test (Quake/vr/vr_fistcontact_test.cpp) on e1m1, headless: the fist's gap to
# every gun loaded against a brute-force reference, and the grab's yes or no (held::fistTouches) against that gap, on the
# guns and the loaded boxes. Prints the engine's FAIL lines and one verdict line; exits 1 on a failure.
AGENT=$1
QT_NAME=fistcontact
source "$(dirname "$0")/qvrtest.sh"
mkdir -p "$TREE/scratch"
log="$TREE/scratch/fistcontact_test.log"
bash "$KIT/run.sh" "$AGENT" -Draw -Script "map e1m1;wait60;god;notarget;wait10;vr_fistcontact_test" \
    -Filter "^fistcontact: |^  the fist|ENGINE|TIMEOUT|exit=" -QuitOn "^fistcontact: [0-9]+ passed" -Timeout 400 > "$log" 2>&1
out=$(cat "$log")
grep -a "FAIL\|the grab's yes or no: \|^fistcontact: totals" "$log" | grep -av "PASS"
expect_verdict "$out" "fistcontact" "vr_fistcontact_test"
check $(grep -aq "ENGINE\|TIMEOUT" "$log" && echo 0 || echo 1) "no engine error, crash or timeout"
verdict
exit $fail
