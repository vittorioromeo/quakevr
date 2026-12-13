#!/bin/bash
# armjitter_test.sh <agent> -- the armed humanoids' hands and weapons while they run (ROUND28 "meleesmooth"). Scene
# armjitter_run (a sword grunt, a knight and an axe grunt running at you from far off), every arm solved every frame
# (vr_agarms_lod 0: as near you). vr_armjitter_test measures, over 3.5 s, the change of step a frame (the second
# difference, in units at 72 Hz) of each right wrist and weapon tip in its humanoid's own space while it moves and is
# in no act, and bounds its rms, 99 of 100 frames and its most. Then the same with the old ways (vr_armjitter_old 15:
# the elbow's samples alone, the turn out of the torso by its deepest vertex and at once, the anchor between two
# poses), which must fail it: the bound tells the two apart. Ends `armjitter: N passed, M failed`.
AGENT=${1:?agent}
source "$(dirname "$0")/qvrtest.sh"
run_it() {
    bash $KIT/run.sh $AGENT -Timeout 240 -Script "vr_agarms_lod 0; ${1}vr_scenario armjitter_run; wait120; vr_armjitter_test 3.5" \
        -QuitOn "^armjitter_test: [0-9]+ passed" -Filter "^armjitter(_test)?: "
}
out=$(run_it "")
echo "$out"
expect_verdict "$out" "armjitter_test" "the running humanoids' wrists and weapon tips: no steps, no shaking"
old=$(run_it "vr_armjitter_old 15; ")
echo "$old" | sed 's/^/old ways: /'
v=$(grep -aE "armjitter_test: [0-9]+ passed, [0-9]+ failed" <<<"$old" | tail -1)
check $([ -n "$v" ] && ! grep -q ", 0 failed" <<<"$v" && echo 1 || echo 0) "the old ways fail the same bound (${v:-no verdict line})"
verdict
exit $fail
