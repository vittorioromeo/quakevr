#!/bin/bash
# armjitter_test.sh <agent> -- the armed humanoids' hands and weapons while they run (ROUND28 "meleesmooth" and
# "meleesmooth2 s1"). Scene armjitter_run (a sword grunt, a knight and an axe grunt running at you from far off), every
# arm solved every frame (vr_agarms_lod 0: as near you). vr_armjitter_test measures the change of step a frame (the
# second difference, in units at 72 Hz) of each right wrist and weapon tip in its humanoid's own space while it moves
# and is in no act, and bounds its rms, 99 of 100 frames and its most. Twice:
# - far off (the first seconds of the run, 3.5 s), and the same with the old ways (vr_armjitter_old 31), which must fail;
# - near you (you back off for 3 s as they arrive, they run on within the range of their stance's turn; 2.5 s), and
#   the same with the waist the stance turns about at the origin (vr_armjitter_old 16: the hands stepped 1-2 units ten
#   times a second there), which must fail.
# Ends `armjitter: N passed, M failed`.
AGENT=${1:?agent}
source "$(dirname "$0")/qvrtest.sh"
FAR="wait120; vr_armjitter_test 3.5"
NEAR="wait500; +back; wait220; -back; wait40; vr_armjitter_test 2.5"
run_it() {
    bash $KIT/run.sh $AGENT -Timeout 240 -Script "sv_random_seed 1; vr_agarms_lod 0; ${1}vr_scenario armjitter_run; ${2}" \
        -QuitOn "^armjitter_test: [0-9]+ passed" -Filter "^armjitter(_test)?: "
}
must_fail() {
    echo "$1" | sed "s/^/$2: /"
    v=$(grep -aE "armjitter_test: [0-9]+ passed, [0-9]+ failed" <<<"$1" | tail -1)
    check $([ -n "$v" ] && ! grep -q ", 0 failed" <<<"$v" && echo 1 || echo 0) "$2 fail the same bound (${v:-no verdict line})"
}
out=$(run_it "" "$FAR")
echo "$out"
expect_verdict "$out" "armjitter_test" "running far off, the wrists and weapon tips: no steps, no shaking"
must_fail "$(run_it "vr_armjitter_old 31; " "$FAR")" "far off, the old ways"
out=$(run_it "" "$NEAR")
echo "$out" | sed 's/^/near: /'
expect_verdict "$out" "armjitter_test" "running near you, the wrists and weapon tips: no steps, no shaking"
must_fail "$(run_it "vr_armjitter_old 16; " "$NEAR")" "near you, the waist at the origin"
verdict
exit $fail
