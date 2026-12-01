#!/bin/bash
# crawl_sounds_test.sh <agent> -- crawl2 (his words 2026-12-01: "crawling shouldn't make footstep sounds, but sliding sounds
# synchronized with the animation. Also check that VR doesn't make footstep sounds while crawling"): lying down and crawling
# forward (flat-screen: vr_prone_toggle, 3 s; VR: the mock's head down at 0.28 m, 6 s: the headset's crawl is slower), the
# player's walk report (vr_playersteps.cpp, vr_body_step_report <label> crawl): no touchdown counted, no step heard from the
# feet or the old trigger, a soft slide on each push of the crawl's cycle (one either way), each within 15 degrees of its
# phase (vr_footstep_crawl_phase). Each run ends on "playersteps_test: N passed, M failed"; then the script's own total.
AGENT=${1:?agent}
KIT=C:/OHWorkspace/qvr-kit
S=C:/OHWorkspace/qvr-agents/$AGENT/scratch
mkdir -p "$S"
P=0; F=0
one() { # <label> <extra args> <lie down> <frames>
    LOG=$S/crawl_sounds_$1.log
    bash $KIT/run.sh $AGENT -ExtraArgs "$2" -QuitOn "^playersteps_test: [0-9]+ passed" -Timeout 240 \
        -Filter "^playersteps|Host_Error|SV_Error|Sys_Error|ENGINE CRASH" \
        -Script "vr_scenario flat_tp_body; wait90; god; vr_stamina_speed 0; $3; wait144; vr_body_step_report reset; +forward; wait$4; vr_body_step_report $1 crawl; -forward; vr_body_step_report done; wait30000; toggleconsole; quit" \
        > "$LOG" 2>&1
    echo "== $1"
    grep -a "^playersteps\|Host_Error\|SV_Error\|Sys_Error\|ENGINE CRASH" "$LOG"
    V=$(grep -a "playersteps_test: [0-9]* passed" "$LOG" | tail -1)
    if [ -z "$V" ]; then F=$((F + 1)); echo "playersteps_test: FAIL $1: no verdict (see $LOG)"; return; fi
    P=$((P + $(echo "$V" | sed 's/.*: \([0-9]*\) passed.*/\1/')))
    F=$((F + $(echo "$V" | sed 's/.* \([0-9]*\) failed.*/\1/')))
}
one flat_crawl -flatscreenmode vr_prone_toggle 216
one vr_crawl "" "vr_mock_hand head 0 0.28 0 0 0 0" 432
echo "crawl_sounds_test.sh: $P passed, $F failed"
[ $F -eq 0 ]
