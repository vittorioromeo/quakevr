#!/bin/bash
# agspear_test.sh <agent> -- an armed grunt with the spear (spearfix; archive/ROUND26.md "spearfix"): vr_agrunt_test 230
# (Quake/game/vr_armedgrunt_spear_test.cpp), headless, fast mode: held two-handed, its head at its enemy, its thrust hurts you; and
# the engine's vr_agholds_report line `agpole ...: both on the shaft` (each hand's grip within 3.5 units of the shaft).
# An eyeshot of its hold: <gamedir>/eyeshots (the first of the run). Ends `agspear: N passed, M failed`.
AGENT=${1:?agent}
source "$(dirname "$0")/qvrtest.sh"
out=$(bash $KIT/run.sh $AGENT -Timeout 300 -Script "vr_agrunt_poses \"\"; map vrtesthall; god; developer 1; wait5; setpos 0 300 25 0 0 0; wait5; vr_agrunt_test 230" \
    -QuitOn "^agtest: test 230 over" -Filter "(^agtest|^agpole|^aghold )")
echo "$out"
check $(grep -aq "^agtest: test 230 over: [0-9]* passed, 0 failed" <<<"$out" && echo 1 || echo 0) "the spear grunt's QC checks (vr_agrunt_test 230)"
check $(grep -aq "^aghold .*v_spear.mdl .*: 2 off point" <<<"$out" && echo 1 || echo 0) "the drawn spear uses a sliding two-handed grip"
check $(grep -aq "^agpole .*: both on the shaft" <<<"$out" && echo 1 || echo 0) "both its hands on the spear's shaft (agpole)"
# (agspearpose: the report again with the Pose Studio's pole class key laid on: the off hand rode the shaft)
check $([ "$(grep -ac "^agpole .*: both on the shaft" <<<"$out")" -ge 2 ] && echo 1 || echo 0) "both hands still on the shaft with the pole class's Ready key moving it (agpole, 2nd report)"
verdict
exit $fail
