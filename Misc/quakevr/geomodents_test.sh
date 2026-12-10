#!/bin/bash
# geomodents_test.sh <agent> -- static brush entities carve as the world (geomodents, 2026-12-10; vr_geomod.hpp "Static
# brush entities"), headless, vr_geomodents_test's phases (vr_geomodents_test.cpp), vr_geomod 1, protection off:
#   id1 e1m6   func_wall *55 (no targetname): carved (its own pieces, the probe through the hole, its brushes outside
#              the box still blocking, drawn as the world), saved and loaded (after: the same pieces, the hole), then
#              its edict freed (remove: the pieces go with it);
#   id1 e2m1   func_illusionary *4 (made static by id1's QC): carved, its pieces ghosts, none solid;
#   AD ad_ac   func_wall *33 carved; func_wall *53 (a targetname: AD's entity states) left whole.
# Prints PASS/FAIL per phase; exits 1 on a failure.
AGENT=$1; KIT=${KIT:-C:/OHWorkspace/qvr-kit}
source "$(dirname "$0")/qvrtest.sh"
T=vr_geomodents_test
F="^geomodents|vr_waitprint|timed out|Host_Error|SV_Error|ENGINE ERROR"
log=$(bash $KIT/run.sh $AGENT -Script "vr_geomod 1;vr_geomod_protect 0;map e1m6;wait15;god;$T carve 55;vr_nav_settle;vr_waitprint 2000 nav: settled;$T nav 55;save geomodents_t;load geomodents_t;wait15;$T after 55;$T remove 55;map e2m1;wait15;god;$T ghost 4;toggleconsole;quit" \
	-Filter "$F" -QuitOn "geomodents_ghost: \d+ passed" -Timeout 300 2>&1 | tr -d '\r')
echo "$log" | grep -a "^geomodents\|timed out\|Error"
for p in carve nav after remove ghost; do
	expect_verdict "$log" "geomodents_$p" "id1: vr_geomodents_test $p"
done
log=$(bash $KIT/run.sh $AGENT -Games '-game ad -game quakevr' -ExtraArgs '-nomapindex -noaddons' \
	-Script "vr_geomod 1;vr_geomod_protect 0;map ad_ac;wait15;god;$T carve 33;$T untouched 53;toggleconsole;quit" \
	-Filter "$F" -QuitOn "geomodents_untouched: \d+ passed" -Timeout 300 2>&1 | tr -d '\r')
echo "$log" | grep -a "^geomodents\|timed out\|Error"
for p in carve untouched; do
	expect_verdict "$log" "geomodents_$p" "AD ad_ac: vr_geomodents_test $p"
done
verdict
exit $fail
