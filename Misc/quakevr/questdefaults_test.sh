#!/bin/bash
# questdefaults_test.sh <agent> (archive/ROUND26.md, "questdefaults"): the Quest's per-map values and light shafts off there.
# Run 1 (-game ad; vr_render_scale and vr_dynres_min at their defaults, the Quest's per-map values set): ad_tears caps
# the ceiling at vr_render_scale_ad_max 0.9; vrstart (back in Quake's campaign) lowers the floor to vr_dynres_min_hub
# 0.55; e1m1 has neither (nothing written into the player's cvars). Run 1b (the Standalone preset applied, as on the
# Quest): ad_tears at the preset's 0.9; the player's own floor 0.7 and Render Scale 1.0 win (ad_tears keeps 1.0, the hub
# 0.7: the rules apply only to a default or preset value, presetcore::playerSet: the value a preset last wrote); set back to the preset's values, the
# hub lowers its 0.65 floor to 0.55 again. (AD first: a map change from Quake's campaign to AD fails in the test base.)
# Run 2 (the PC's defaults): no per-map value. Run 3 (-fakeandroid, Android's checks on the PC): vr_amb_shafts 3 set,
# the shafts stay at level 0 on e1m5 (its sky shafts). Verdict line "questdefaults_test: N passed, M failed".
AGENT=${1:-questdefaults}
KIT=C:/OHWorkspace/qvr-kit
W=C:/OHWorkspace/qvr-agents/$AGENT
LOG=$W/scratch/questdefaults_test.log
: > $LOG
S1="vr_dynres_max -1; vr_dynres_min_hub 0.55; vr_render_scale_ad_max 0.9"
S1="$S1; map ad_tears; wait60; vr_dynres_rules ad 0.6 0.9"
S1="$S1; map vrstart; wait60; vr_dynres_rules hub 0.55 1"
S1="$S1; map e1m1; wait30; vr_dynres_rules none 0.6 1; echo qd_run_end; toggleconsole; quit"
bash $KIT/run.sh $AGENT -ExtraArgs "-game ad" -Script "$S1" -QuitOn "qd_run_end" -Filter "vr_dynres_rules|qd_run_end" -Timeout 300 >> $LOG 2>&1
S1B="vr_standalone_preset 0; vr_dynres_max -1; vr_dynres_min_hub 0.55; vr_render_scale_ad_max 0.9"
S1B="$S1B; map ad_tears; wait60; vr_dynres_rules ad 0.65 0.9"
S1B="$S1B; vr_dynres_min 0.7; vr_render_scale 1; wait3; vr_dynres_rules ad 0.7 1"
S1B="$S1B; map vrstart; wait60; vr_dynres_rules hub 0.7 1"
S1B="$S1B; vr_dynres_min 0.65; vr_render_scale 0.9; wait3; vr_dynres_rules hub 0.55 0.9; echo qd_run_end; toggleconsole; quit"
bash $KIT/run.sh $AGENT -ExtraArgs "-game ad" -Script "$S1B" -QuitOn "qd_run_end" -Filter "vr_dynres_rules|qd_run_end" -Timeout 300 >> $LOG 2>&1
S2="vr_render_scale 1; vr_dynres_max -1; vr_dynres_min 0.6; map vrstart; wait30; vr_dynres_rules hub 0.6 1; map e1m1; wait30; vr_dynres_rules none 0.6 1"
# An explicit dynamic resolution ceiling is independent of the selected preset.
S2="$S2; vr_dynres_max 0.75; vr_standalone_preset 3; wait3; vr_dynres_rules none 0.5 0.75"
S2="$S2; vr_dynres_max -1; wait3; vr_dynres_rules none 0.5 1; echo qd_run_end; toggleconsole; quit"
bash $KIT/run.sh $AGENT -Script "$S2" -QuitOn "qd_run_end" -Filter "vr_dynres_rules|qd_run_end" -Timeout 200 >> $LOG 2>&1
# Run 2b (Restore My Settings): the player's floor 0.7 kept as theirs, the Standalone preset (0.65: the hub lowers it),
# then "mine" sets 0.7 back: the player's own (its record "mine"), the hub keeps 0.7.
S2B="vr_render_scale 1; vr_dynres_max -1; vr_dynres_min 0.7; vr_dynres_min_hub 0.55; vr_standalone_preset save"
S2B="$S2B; vr_standalone_preset 0; map vrstart; wait30; vr_dynres_rules hub 0.55 0.9"
S2B="$S2B; vr_standalone_preset mine; wait3; vr_dynres_rules hub 0.7 1; echo qd_run_end; toggleconsole; quit"
bash $KIT/run.sh $AGENT -Script "$S2B" -QuitOn "qd_run_end" -Filter "vr_dynres_rules|qd_run_end" -Timeout 200 >> $LOG 2>&1
# Run 2c (gemrev4 3): a pick put back as too slow (vr_preset_revert_test 500: each frame counted as 500 ms) restores the
# preset records too: the player's own floor 0.7 is theirs again (the hub keeps 0.7; before, the revert wrote it as the
# preset's and the hub lowered it to 0.55).
S2C="vr_render_scale 1; vr_dynres_max -1; vr_dynres_min 0.7; vr_dynres_min_hub 0.55; map vrstart; wait30; vr_dynres_rules hub 0.7 1"
S2C="$S2C; vr_preset_revert_test 500; vr_standalone_preset 0; wait20; vr_preset_revert_test 0; wait3"
S2C="$S2C; vr_dynres_rules hub 0.7 1; echo qd_run_end; toggleconsole; quit"
bash $KIT/run.sh $AGENT -Script "$S2C" -QuitOn "qd_run_end" -Filter "vr_dynres_rules|put back|qd_run_end" -Timeout 200 >> $LOG 2>&1
S3="vr_amb_shafts 3; map e1m5; wait30; vr_amb_shafts_info; echo qd_run_end; toggleconsole; quit"
bash $KIT/run.sh $AGENT -ExtraArgs "-fakeandroid" -Script "$S3" -QuitOn "qd_run_end" -Filter "vr_amb_shafts_info|qd_run_end" -Timeout 200 >> $LOG 2>&1
# Run 4 (questvox, his approval 2026-12-07: P11): the spatial voices. The PC's default 32; the player's own 28 kept as
# "mine"; the Standalone preset sets 24 (the Quest's default too: a compile-time default there, not seen here); "mine"
# sets 28 back.
S4="echo qv_check pc_default 32; vr_snd_voices; vr_snd_voices 28; vr_standalone_preset save"
S4="$S4; vr_standalone_preset 0; wait3; echo qv_check standalone 24; vr_snd_voices"
S4="$S4; vr_standalone_preset mine; wait3; echo qv_check mine 28; vr_snd_voices; echo qd_run_end; toggleconsole; quit"
LOG4=$W/scratch/questdefaults_test_voices.log
bash $KIT/run.sh $AGENT -Script "$S4" -QuitOn "qd_run_end" -Filter "qv_check|\"vr_snd_voices\" is|qd_run_end" -Timeout 200 > $LOG4 2>&1
cat $LOG4 >> $LOG
# Run 5 (preset90, his OK 2026-12-06): the Standalone levels' refresh rate. "Quest 3 (90 Hz)" asks for 90
# (vr_xr_refresh_rate 90) and still reads as itself; a 72 Hz level picked after it sets 0 again (the runtime's 72).
S5="vr_standalone_preset 3; wait3; echo qv_check q3_120 120; vr_xr_refresh_rate; vr_graphics_preset_status"
S5="$S5; echo qv_check q3_scale 1; vr_render_scale; echo qv_check q3_dynamic 1; vr_dynres; echo qv_check q3_edges 5; vr_xr_foveation"
S5="$S5; vr_standalone_preset 1; wait3; echo qv_check q3_90 90; vr_xr_refresh_rate; vr_graphics_preset_status"
S5="$S5; echo qv_check q3_high 3; vr_xr_foveation"
S5="$S5; vr_standalone_preset 0; wait3; echo qv_check q3_72 0; vr_xr_refresh_rate; vr_graphics_preset_status"
S5="$S5; vr_standalone_preset 1; wait3; vr_standalone_preset 2; wait3; echo qv_check q2_72 0; vr_xr_refresh_rate"
S5="$S5; vr_graphics_preset_status; echo qd_run_end; toggleconsole; quit"
# Run 6: the refresh rate by the map: 120 in the campaign, at most vr_xr_refresh_rate_big (90) on the hub and in AD, none asked for by
# the 72 Hz preset; 0 lifts the limit.
S6="vr_standalone_preset 3; map ad_tears; wait30; echo rr_check ad 90; vr_dynres_rules"
S6="$S6; map vrstart; wait30; echo rr_check hub 90; vr_dynres_rules; map e1m1; wait30; echo rr_check e1m1 120; vr_dynres_rules"
S6="$S6; vr_xr_refresh_rate_big 0; map vrstart; wait30; echo rr_check nolimit 120; vr_dynres_rules; vr_xr_refresh_rate_big 90"
S6="$S6; vr_standalone_preset 0; wait3; echo rr_check q3_72 0; vr_dynres_rules; echo qd_run_end; toggleconsole; quit"
LOG6=$W/scratch/questdefaults_test_rate.log
bash $KIT/run.sh $AGENT -ExtraArgs "-game ad" -Script "$S6" -QuitOn "qd_run_end" -Filter "rr_check|refresh rate|qd_run_end" -Timeout 300 > $LOG6 2>&1
LOG5=$W/scratch/questdefaults_test_refresh.log
bash $KIT/run.sh $AGENT -Script "$S5" -QuitOn "qd_run_end" -Filter "qv_check|\"vr_(xr_refresh_rate|render_scale|dynres|xr_foveation)\" is|graphics preset|qd_run_end" -Timeout 200 > $LOG5 2>&1
cat $LOG5 >> $LOG4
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
while read -r what want; do
  if grep -A2 "rr_check $what $want" $LOG6 | tr -d '\r\n' | grep -q "refresh rate $want\b"; then pass=$((pass + 1)); echo "refresh rate, $what: $want (PASS)"
  else fail=$((fail + 1)); echo "FAIL: refresh rate, $what: not $want"; fi
done <<< "ad 90
hub 90
e1m1 120
nolimit 120
q3_72 0"
# The voices: each "qv_check <what> <want>" line followed by the cvar's print ("vr_snd_voices" is "<value>" ...).
want=""
what=""
while IFS= read -r line; do
  case "$line" in
    *qv_check*)
      what=$(echo "$line" | sed 's/.*qv_check \([a-z0-9_]*\) \([0-9]*\).*/\1/')
      want=$(echo "$line" | sed 's/.*qv_check \([a-z0-9_]*\) \([0-9]*\).*/\2/')
      ;;
    *'"vr_snd_voices" is'*|*'"vr_xr_refresh_rate" is'*|*'"vr_render_scale" is'*|*'"vr_dynres" is'*|*'"vr_xr_foveation" is'*)
      [ -n "$want" ] || continue
      name=$(echo "$line" | sed 's/.*"\(vr_[a-z_]*\)" is ".*/\1/')
      got=$(echo "$line" | sed 's/.*"vr_[a-z_]*" is "\([^"]*\)".*/\1/')
      if [ "$got" = "$want" ]; then
        pass=$((pass + 1))
        echo "$name $what: $got (PASS)"
      else
        fail=$((fail + 1))
        echo "FAIL: $name $what: $got, expected $want"
      fi
      want=""
      ;;
  esac
done < $LOG4
# The presets' names after each pick (the refresh rate a row: each still reads as itself, not Custom).
for want in "Quest 3 (120 Hz)" "Quest 3 (90 Hz)" "Quest 3 (72 Hz)" "Quest 2 / Quest Pro (72 Hz)"; do
  if grep -qF "graphics preset: Standalone, $want" $LOG5; then
    pass=$((pass + 1))
    echo "status after the pick: Standalone, $want (PASS)"
  else
    fail=$((fail + 1))
    echo "FAIL: status after picking $want: $(grep -m1 'graphics preset' $LOG5 | cut -c1-80)"
  fi
done
# 15 rules, shafts, 3 voices, 4 refresh rates, 4 scale or foveation checks and 4 status checks.
if [ $((pass + fail)) -lt 31 ]; then
  fail=$((fail + 31 - pass - fail))
  echo "FAIL: $((pass + fail)) checks expected 31 (a run ended early: $LOG)"
fi
echo "questdefaults_test: $pass passed, $fail failed"
