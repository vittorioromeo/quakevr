#!/bin/bash
# meleetell_test.sh <agent> -- the armed humanoids' readable swing (ROUND28 "meleetell"; vr_agrunt_meleetell): the
# helpers' self-test (vr_meleetell_selftest: off, the old swing's numbers exactly; on, the times, hold, chamber, guards,
# stance, step, difficulty), then a knight's swings logged with the melee audit's logger (scene meleeaudit_knight, 12 s
# each) on and off, graded by meleeaudit/meleetell_check.py (off: the audit's old timing and one guard; on: a later blow,
# the tip within its cap, the chamber per direction, a lower guard, planted feet). Ends `meleetell: N passed, M failed`.
AGENT=${1:?agent}
source "$(dirname "$0")/qvrtest.sh"
out=$(bash $KIT/run.sh $AGENT -Timeout 120 -Script "map vrtesthall; wait15; vr_meleetell_selftest; wait5; toggleconsole; quit" \
    -QuitOn "^meleetell_selftest: [0-9]+ passed" -Filter "^meleetell_selftest: ([0-9]+ passed|FAIL|sword)")
echo "$out"
expect_verdict "$out" "meleetell_selftest" "the helpers: off the old swing exactly, on as tuned"
mkdir -p "$TREE/scratch"
for mode in 1 0; do
    bash $KIT/run.sh $AGENT -Timeout 300 -Script "vr_agrunt_meleetell $mode; vr_scenario meleeaudit_knight; wait90; vr_meleeaudit_log 1; wait864; vr_meleeaudit_log 0; wait5; toggleconsole; quit" \
        -Filter "^MA\||exit=|TIMEOUT|ENGINE" > "$TREE/scratch/meleetell_test_$mode.log" 2>&1
done
chk=$(python "$TREE/Misc/quakevr/meleeaudit/meleetell_check.py" "$TREE/scratch/meleetell_test_1.log" "$TREE/scratch/meleetell_test_0.log")
echo "$chk"
expect_verdict "$chk" "meleetell_check" "a knight's swings on and off"
verdict
exit $fail
