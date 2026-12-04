#!/bin/bash
# toolgun_tworope_test.sh <agent> [vr|flat|climb ...] (docs/vr-port/TOOLGUN.md, "Two-point ropes and poles"; tworope):
#   vr    vr_toolgun_tworope_test in vrropes with the mock headset: the Two-Point Rope strung wall to wall (level: a monkey
#         traverse) and the Two-Point Pole from the floor to a wall (slanted), each by two trigger presses at the ends
#         aimed at; their ends checked, a hold found on each, kept by Permanent; a first end cancelled by the panel and by
#         another tile; the map loaded again: both back from the companion file, then removed
#   flat  the same in flat-screen play (-flatscreenmode; +attack the trigger)
#   climb the ropes strung as the two-point tiles string them (climbrope::toolgunStrung), climbed and hung from:
#         flat-screen `vr_rope_flat_test strung toolgun`, `strungpole toolgun` and (twochain) `strungchain toolgun` (jumped up to, a monkey traverse along
#         it, dropped from) and the mock headset's monkey_drop and pole_monkey plays (climb/rope_climb_test.sh's)
# Each run ends on its verdict line; the summary prints them.
AGENT=${1:?agent}; shift
MODES=${*:-vr flat climb}
KIT=${KIT:-C:/OHWorkspace/qvr-kit}
HERE=$(cd "$(dirname "$0")" && pwd -W 2>/dev/null || pwd)
T="vr_toolgun_tworope_test"
P="vr_rope_spawn_slack 0.02;vr_toolgun_permanent_dir permanent_test;map vrropes"
for mode in $MODES; do
    echo "== $mode"
    case $mode in
    vr)
        bash "$KIT/run.sh" "$AGENT" -Script "$P;$T" -Filter "$T|toolgun: (spawned|two-point|.*first end)" \
            -QuitOn "$T: [0-9]+ passed" -Timeout 180
        ;;
    flat)
        bash "$KIT/run.sh" "$AGENT" -ExtraArgs "-flatscreenmode" -Script "$P;$T flat" \
            -Filter "$T|toolgun: (spawned|two-point|.*first end)" -QuitOn "$T: [0-9]+ passed" -Timeout 180
        ;;
    shots)
        # flat with a screenshot of the two strung (scratch/toolgun_tworope.png)
        bash "$KIT/run.sh" "$AGENT" -Clean -ExtraArgs "-flatscreenmode" -Script "$P;$T flat shots" -Out toolgun_tworope.png \
            -Filter "$T: [0-9]+ passed|$T: FAIL" -QuitOn "$T: [0-9]+ passed" -Timeout 180
        ;;
    vrshots)
        # (twochain) the same shot through the mock headset (scratch/toolgun_tworope_vr.png)
        bash "$KIT/run.sh" "$AGENT" -Clean -Script "$P;$T shots" -Out toolgun_tworope_vr.png \
            -Filter "$T: [0-9]+ passed|$T: FAIL" -QuitOn "$T: [0-9]+ passed" -Timeout 180
        ;;
    climb)
        for m in strung strungpole strungchain; do
            bash "$KIT/run.sh" "$AGENT" -ExtraArgs "-flatscreenmode" -Script "vr_rope_spawn_slack 0.02;map vrropes;vr_rope_flat_test $m toolgun" \
                -Filter "vr_rope_flat_test" -QuitOn "vr_rope_flat_test: [0-9]+ passed" -Timeout 120 |
                grep "vr_rope_flat_test: \(FAIL\|PASS\|[0-9]* passed\)"
        done
        D=C:/OHWorkspace/qvr-agents/$AGENT/scratch/climb
        python "$HERE/climb/rope_plays.py" "$D" > /dev/null || exit 1
        bash "$KIT/run.sh" "$AGENT" -Script "vr_rope_spawn_slack 0.003;map vrropes;vr_rope_climb_test \"$D/monkey_drop.txt\" 0 strung toolgun" \
            -Filter "vr_rope_climb_test" -QuitOn "vr_rope_climb_test: [0-9]+ passed" -Timeout 120 |
            grep "vr_rope_climb_test: \(FAIL\|[0-9]* passed\)"
        bash "$KIT/run.sh" "$AGENT" -Script "map vrropes;vr_rope_climb_test \"$D/pole_monkey.txt\" 0 strungpole toolgun" \
            -Filter "vr_rope_climb_test" -QuitOn "vr_rope_climb_test: [0-9]+ passed" -Timeout 120 |
            grep "vr_rope_climb_test: \(FAIL\|[0-9]* passed\)"
        ;;
    esac
done
