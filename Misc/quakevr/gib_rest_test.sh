#!/usr/bin/env bash
# gib_rest_test.sh <agent>: rvrag H1's vr_gore_gibrest_test (Quake/vr/vr_wounds_diag.cpp): a gib lying still against
# you strikes you (blood painted on you, vr_gore_spatter_gibs) once, not every frame. e1m1's start, a gib put at the
# player's middle; the strikes counted over one second (72 fixed frames). Prints the test's lines and the verdict
# "gib_rest_test: N passed, M failed"; exits 1 without a verdict.
AGENT=${1:?agent}
KIT=C:/OHWorkspace/qvr-kit
WT=C:/OHWorkspace/qvr-agents/$AGENT
S=$WT/scratch
mkdir -p "$S"
LOG=$S/gib_rest_test.log
bash $KIT/run.sh $AGENT -QuitOn "gib_rest_test: [0-9]+ passed" -Timeout 200 \
    -Filter "^gib_rest_test|Host_Error|SV_Error|Sys_Error|ENGINE CRASH|ssertion" \
    -Script "vr_wounds 1; vr_gore_spatter_gibs 1; map e1m1; wait30; god; vr_gore_gibrest_test spawn; wait10; vr_gore_gibrest_test begin; wait72; vr_gore_gibrest_test end; toggleconsole; quit" > "$LOG" 2>&1
grep -a -E "gib_rest_test|Host_Error|SV_Error|Sys_Error|ENGINE CRASH|ssertion" "$LOG"
V=$(grep -a "gib_rest_test: [0-9]* passed" "$LOG" | tail -1)
[ -n "$V" ] || { echo "gib_rest_test: FAIL no verdict (see $LOG)"; exit 1; }
case "$V" in *" 0 failed"*) exit 0 ;; *) exit 1 ;; esac
