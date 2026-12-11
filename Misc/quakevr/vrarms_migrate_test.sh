#!/bin/bash
# vrarms_migrate_test.sh <agent> -- round 21's shoulder settings (vr_body_shoulders_*) moved once into the measured
# shoulders and the tweaks (bodycal::migrate, split; vrarms2, ROUND28). The Body > Placement row wrote the legacy
# vr_body_shoulders_back, which went straight into the measured place (his vr_bodycal_shoulders_back 10: the arms 10 m
# behind him). Cases, each read back from the console (the cvars' "is" lines):
#   typed  calibrated (back 0.004), vr_body_shoulders_back 0.05: the measurement kept, the tweak 0.046
#   cm     the same, vr_body_shoulders_back 10 (centimetres): 0.1 m, the tweak 0.096
#   apply  round 21's Apply (both lengths and the place in one line): measured -0.03, the tweak 0
#   far    an Apply's place 30 (cm: 0.3 m): the measurement at most 0.25
#   uncal  uncalibrated, vr_body_shoulders_back 0.02: the tweak 0.06 on the default body's -0.04
#   gone   the legacy cvar empty again after each.
# Ends on "vrarms_migrate: N passed, M failed".
AGENT=${1:?agent}
source "$(dirname "$0")/qvrtest.sh"
mkdir -p "$TREE/scratch"
CAL="vr_bodycal_upper_arm 24.8;vr_bodycal_forearm 24.8;vr_bodycal_shoulders_back 0.004;vr_body_tweak_shoulders_back 0"
SHOW="wait3;vr_bodycal_shoulders_back;vr_body_tweak_shoulders_back;vr_body_shoulders_back"
S="map e1m1;wait15"
S="$S;$CAL;echo vrm case typed;vr_body_shoulders_back 0.05;$SHOW"
S="$S;$CAL;echo vrm case cm;vr_body_shoulders_back 10;$SHOW"
S="$S;$CAL;echo vrm case apply;vr_body_upper_arm 30;vr_body_forearm 25;vr_body_shoulders_back -0.03;$SHOW"
S="$S;$CAL;echo vrm case far;vr_body_upper_arm 30;vr_body_forearm 25;vr_body_shoulders_back 30;$SHOW"
S="$S;vr_bodycal_upper_arm 0;vr_bodycal_forearm 0;vr_bodycal_shoulders_back 0;vr_body_tweak_shoulders_back 0"
S="$S;echo vrm case uncal;vr_body_shoulders_back 0.02;$SHOW"
S="$S;echo vrm cases done;toggleconsole;quit"
LOG="$TREE/scratch/vrarms_migrate.log"
bash "$KIT/run.sh" "$AGENT" -Script "$S" -QuitOn "vrm cases done" -Timeout 180 \
	-Filter "vrm |\"vr_body|\"vr_bodycal|ENGINE|TIMEOUT|timed out" >"$LOG" 2>&1
log=$(tr -d '\r' <"$LOG")
check $(grep -q "vrm cases done" <<<"$log" && echo 1 || echo 0) "the run reached its end"
# case <name> <measured back> <tweak back>: the values after it, within 0.0005; the legacy cvar empty.
case_check() {
	local block m t l
	block=$(awk -v c="vrm case $1" '$0 ~ /vrm case/ {on = index($0, c) > 0} on' <<<"$log")
	m=$(grep -a '"vr_bodycal_shoulders_back" is' <<<"$block" | head -1 | sed 's/.* is "\([^"]*\)".*/\1/')
	t=$(grep -a '"vr_body_tweak_shoulders_back" is' <<<"$block" | head -1 | sed 's/.* is "\([^"]*\)".*/\1/')
	l=$(grep -a '"vr_body_shoulders_back" is' <<<"$block" | head -1 | sed 's/.* is "\([^"]*\)".*/\1/')
	ok=$(awk -v m="$m" -v t="$t" -v em="$2" -v et="$3" 'BEGIN {
		d1 = m - em; d2 = t - et; if (d1 < 0) d1 = -d1; if (d2 < 0) d2 = -d2
		print (m != "" && t != "" && d1 < 0.0005 && d2 < 0.0005) ? 1 : 0 }')
	check "$ok" "$1: measured back ${m:-?} (want $2), tweak ${t:-?} (want $3)"
	check $([ -z "$l" ] && grep -q '"vr_body_shoulders_back" is' <<<"$block" && echo 1 || echo 0) \
		"$1: the legacy vr_body_shoulders_back emptied (\"$l\")"
}
case_check typed 0.004 0.046
case_check cm 0.004 0.096
case_check apply -0.03 0
case_check far 0.25 0
case_check uncal 0 0.06
verdict
exit $fail
