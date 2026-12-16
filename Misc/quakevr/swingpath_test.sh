#!/bin/bash
# swingpath_test.sh <agent> -- an enemy's sword or axe between two posed keys goes the straight way (ROUND28 "swings").
# The Rig Studio's subject (a sword grunt, an axe enforcer) held in its Overhead and its Horizontal strike, scrubbed a
# frame a step (vr_rigstudio_test_swingpath 14,16): between each two keys (the act's start, its keys, its end) the
# weapon's tip, as the pose sends it and as it is drawn, stays within 0.75 units of one plane through the two ends.
# Then the sword grunt again with the old blend (vr_swingpath_old 1: the keys' numbers mixed on the swing), which must
# fail the same bound. Ends `swingpath: N passed, M failed`.
AGENT=${1:?agent}
source "$(dirname "$0")/qvrtest.sh"
run_it() {
    bash $KIT/run.sh $AGENT -Timeout 240 -ExtraArgs -flatscreenmode \
        -Script "sv_random_seed 1; map vrtesthall; wait30; god; notarget; vr_rigstudio $1 $2; wait60; ${3}vr_rigstudio_test_swingpath 14,16" \
        -QuitOn "^rigstudio swingpath: [0-9]+ passed" -Filter "^rigstudio swingpath: "
}
out=$(run_it monster_vr_grunt 13 "")
echo "$out" | grep -a "worst\|FAIL\|passed"
expect_verdict "$out" "rigstudio swingpath" "a sword grunt's overhead and horizontal swings: the tip in one plane between two keys"
out=$(run_it monster_vr_enforcer 2 "")
echo "$out" | grep -a "worst\|FAIL\|passed"
expect_verdict "$out" "rigstudio swingpath" "an axe enforcer's overhead and horizontal swings: the tip in one plane between two keys"
# The comparison switch belongs to the world. Enable it after the studio loads its map.
out=$(run_it monster_vr_grunt 13 "vr_swingpath_old 1; ")
echo "$out" | grep -a "worst\|FAIL\|passed" | sed 's/^/the old blend: /'
v=$(grep -aE "rigstudio swingpath: [0-9]+ passed, [0-9]+ failed" <<<"$out" | tail -1)
check $([ -n "$v" ] && ! grep -q ", 0 failed" <<<"$v" && echo 1 || echo 0) "the old blend fails the same bound (${v:-no verdict line})"
verdict
exit $fail
