#!/bin/bash
# propshadow_test.sh <agent> [run.sh options...] -- map lights' shadows on models (archive/ROUND26.md, "propshadow"): the scene
# quakevr/scenarios/propshadow.txt (e1m1, between a ceiling light and a crate, his quicksave's spot), seen from a camera
# behind and above you (vr_mock_camera), four eyeshots: vr_shadow_maplight_models 0 / 1 with your shadow
# (vr_shadow_self 2), then 1 / 0 without it (vr_shadow_self 0). propshadow_check.py compares them: your shadow darkens
# the crate with the setting on (and nothing gets brighter); without you casting, the setting changes next to nothing
# (no model shadows itself wrongly). Prints PASS/FAIL lines and `propshadow: N passed, M failed`; exits 1 on a failure.
AGENT=${1:-round25}
shift
source "$(dirname "$0")/qvrtest.sh"
S=$TREE/scratch/propshadow; mkdir -p "$S"
GAME=$KIT/bases/$AGENT/qbase${QVR_LANE:+.lane$QVR_LANE}/quakevr
STEP="wait10; vr_eyeshot 1; wait3"
SCRIPT="vr_scenario propshadow; wait120; vr_mock_camera 0.4 2.6 1.6 40 0; vr_shadow_self 2; vr_shadow_maplight_models 0; $STEP; vr_shadow_maplight_models 1; $STEP; vr_shadow_self 0; $STEP; vr_shadow_maplight_models 0; $STEP; echo propshadow: shots taken; toggleconsole; quit"
started="$S/run.started"
touch "$started"
bash $KIT/run.sh $AGENT -Timeout 300 -Filter "Wrote eyeshots|propshadow:|rror|ENGINE|TIMEOUT" -QuitOn "^propshadow: shots taken" -Script "$SCRIPT" "$@" > "$S/run.log" 2>&1
grep -E "rror|ENGINE|TIMEOUT" "$S/run.log" | head -5
python "$TREE/Misc/quakevr/propshadow_check.py" "$GAME/eyeshots" "$started" "$S"
