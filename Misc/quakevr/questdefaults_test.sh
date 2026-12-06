#!/bin/bash
# questdefaults_test.sh <agent> (ROUND26.md, "questdefaults"): the Quest's per-map values and light shafts off there.
# Run 1 (-game ad; the Quest's values set on the PC, Render Scale 1, Dynamic Lowest 0.65): ad_tears caps the ceiling,
# at vr_render_scale_ad_max 0.9; vrstart (back in Quake's campaign) lowers the floor to vr_dynres_min_hub 0.55; e1m1
# afterwards has neither (the player's own values, never written: back on the next map); vrstart again lowers it again.
# Run 2 (the PC's defaults): no per-map value. Run 3 (-fakeandroid, Android's checks on the PC): vr_amb_shafts 3 set,
# the shafts stay at level 0 on e1m5 (its sky shafts). Verdict line "questdefaults_test: N passed, M failed".
AGENT=${1:-questdefaults}
KIT=C:/OHWorkspace/qvr-kit
W=C:/OHWorkspace/qvr-agents/$AGENT
LOG=$W/scratch/questdefaults_test.log
: > $LOG
S1="vr_render_scale 1; vr_dynres_max -1; vr_dynres_min 0.65; vr_dynres_min_hub 0.55; vr_render_scale_ad_max 0.9"
S1="$S1; map ad_tears; wait60; vr_dynres_rules ad 0.65 0.9"
S1="$S1; map vrstart; wait60; vr_dynres_rules hub 0.55 1"
S1="$S1; map e1m1; wait30; vr_dynres_rules none 0.65 1"
S1="$S1; map vrstart; wait30; vr_dynres_rules hub 0.55 1; echo qd_run_end; toggleconsole; quit"
bash $KIT/run.sh $AGENT -ExtraArgs "-game ad" -Script "$S1" -QuitOn "qd_run_end" -Filter "vr_dynres_rules|qd_run_end" -Timeout 300 >> $LOG 2>&1
S2="vr_render_scale 1; vr_dynres_max -1; vr_dynres_min 0.6; map vrstart; wait30; vr_dynres_rules hub 0.6 1; map e1m1; wait30; vr_dynres_rules none 0.6 1; echo qd_run_end; toggleconsole; quit"
bash $KIT/run.sh $AGENT -Script "$S2" -QuitOn "qd_run_end" -Filter "vr_dynres_rules|qd_run_end" -Timeout 200 >> $LOG 2>&1
S3="vr_amb_shafts 3; map e1m5; wait30; vr_amb_shafts_info; echo qd_run_end; toggleconsole; quit"
bash $KIT/run.sh $AGENT -ExtraArgs "-fakeandroid" -Script "$S3" -QuitOn "qd_run_end" -Filter "vr_amb_shafts_info|qd_run_end" -Timeout 200 >> $LOG 2>&1
pass=$(grep -c "vr_dynres_rules: PASS" $LOG)
fail=$(grep -c "vr_dynres_rules: FAIL" $LOG)
grep -E "vr_dynres_rules: (map|FAIL)" $LOG | cut -c1-160
if grep -q "vr_amb_shafts_info: level 0:" $LOG; then
  pass=$((pass + 1))
  echo "shafts on -fakeandroid with vr_amb_shafts 3: level 0 (PASS)"
else
  fail=$((fail + 1))
  echo "FAIL: shafts on -fakeandroid: $(grep -m1 'vr_amb_shafts_info: level' $LOG | cut -c1-80)"
fi
# Six rule checks and the shafts' one: fewer lines than that is a run that ended early.
if [ $((pass + fail)) -lt 7 ]; then
  fail=$((fail + 7 - pass - fail))
  echo "FAIL: $((pass + fail)) checks expected 7 (a run ended early: $LOG)"
fi
echo "questdefaults_test: $pass passed, $fail failed"
