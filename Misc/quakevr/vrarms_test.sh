#!/bin/bash
# vrarms_test.sh <agent> -- the full body's arms and wrist gadget drawn in the headset (vrarms, ROUND28; his report
# 2026-12-11: "Even though 'full body' is enabled, I can only see my hands in VR, I cannot see my arms nor the wrist
# gadget"; his config had vr_bodycal_shoulders_back 10, the measured shoulders 10 m behind him). The mock headset in
# e1m1, the head looking down at the hands, the left wrist turned up to the eyes (vr_body_mode 3), both eyes saved
# (vr_eyeshot) for vrarms_check.py:
#   1 the default body; 2 the same, the gadget shrunk (vr_gadget_scale 0.01): 1 against 2, the wrist gadget's pixels;
#   3 vr_body_mode 0 (only hands): 1 against 3, the arms' and torso's pixels;
#   4 his body calibration (shoulders_back 10); 5 the same, the gadget shrunk; 6 the same, only hands: 4 against 6, the
#   arms drawn with his config, 4 against 5 its wrist gadget.
# And the console's warning about the measured shoulders. Ends on "vrarms: N passed, M failed".
AGENT=${1:?agent}
source "$(dirname "$0")/qvrtest.sh"
HERE=$(dirname "$0"); mkdir -p "$TREE/scratch"
SHOT="wait10;vr_eyeshot 1;wait5"
HIS="vr_bodycal_upper_arm 24.8;vr_bodycal_forearm 24.8;vr_bodycal_shoulders_back 10;vr_bodycal_shoulders_up -0.024"
HIS="$HIS;vr_bodycal_shoulders_out -0.014;vr_bodycal_shoulder_swing 24.3"
GADGET="vr_gadget_scale 0.01;$SHOT;reset vr_gadget_scale"
S="map e1m1;wait15;god;notarget;vr_body_mode 3;vr_mock_hand head 0 1.6 0 -50 0 0"
S="$S;vr_mock_hand off -0.1 1.25 -0.3 0 30 -90;wait60;echo vrarms: shots start"
S="$S;$SHOT;$GADGET;vr_body_mode 0;$SHOT;vr_body_mode 3;$HIS;wait60;$SHOT;$GADGET;vr_body_mode 0;$SHOT"
S="$S;echo vrarms: shots done;toggleconsole;quit"
LOG="$TREE/scratch/vrarms.log"
bash "$KIT/run.sh" "$AGENT" -Script "$S" -QuitOn "vrarms: shots done" -Timeout 240 \
	-Filter "vrarms|Body: the measured shoulders|ENGINE|TIMEOUT|timed out|exit=" >"$LOG" 2>&1
log=$(tr -d '\r' <"$LOG")
grep -a -E "ENGINE|TIMEOUT|timed out" <<<"$log" | cut -c1-160
check $(grep -q "vrarms: shots done" <<<"$log" && echo 1 || echo 0) "the run reached its end"
check $(grep -q "Body: the measured shoulders (vr_bodycal_shoulders_back 10," <<<"$log" && echo 1 || echo 0) \
	"his shoulders_back 10 warned about in the console"
EYES="$KIT/bases/$AGENT/qbase${QVR_LANE:+.lane$QVR_LANE}/quakevr/eyeshots"
res=$(python "$HERE/vrarms_check.py" "$EYES")
echo "$res" | grep -a -v ": PASS \|: FAIL "
while IFS= read -r line; do
	check $(grep -q ": PASS " <<<"$line" && echo 1 || echo 0) "${line#*: [PF][AI][SI][SL] }"
done < <(grep -a ": PASS \|: FAIL " <<<"$res")
verdict
exit $fail
