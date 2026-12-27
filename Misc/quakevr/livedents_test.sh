#!/bin/bash
# livedents_test.sh <agent> [scene...] -- a living enemy keeps its flesh dents (his note 2026-12-27; vr_dents.cpp sourceOf):
# an armed ogre, grunt and knight (drawn with their authored rig's skinned copy, "#rig2") and a plain ogre (its .mdl), each
# struck (vr_wounds_test, vr_dents_test) and then drawn standing for 2 s, walking, after a stagger and dead: every one of
# those draws has the dents (vr_gore_dents_info counts them, those with and those without). Drawn, two runs at a time.
# Prints "livedents: N passed, M failed".
AGENT=${1:?agent}; shift
source "$(dirname "$0")/qvrtest.sh"
QT_NAME=livedents
S=$TREE/scratch/livedents; mkdir -p "$S"
ALL="ogre_armed agrunt_gunfall dents_alive_plain meleeaudit_slash_sword_knight"
HIT="vr_dents_test 2;wait12"
said() { echo "echo livedents: $1;vr_gore_dents_info"; }
SCR="wait60;vr_wounds_test nearest 3 40 0 12;wait6;$HIT;$(said struck);wait144;$(said standing);notarget;wait72;$(said walking);notarget"
SCR="$SCR;vr_dents_test 3;wait3;vr_dents_test 3;wait3;$(said hit);wait144;$(said staggered)"
SCR="$SCR;$HIT;$HIT;$HIT;$HIT;$HIT;$HIT;$HIT;$HIT;$HIT;$HIT;$HIT;wait30;$(said dying);wait144;$(said dead);$HIT"
one() { # <scene>
    local scene=$1 pre=""
    [ $scene = dents_alive_plain ] && scene=ogre_hall && pre="vr_agogre 0;"
    bash $KIT/run.sh $AGENT -Draw -Timeout 150 -QuitOn "^livedents: done" \
        -Filter "^livedents:|^  [0-9]+ progs.* dents, slot|^dentstest|ENGINE|_Error" \
        -Script "vr_scenario_hint_time 0;vr_bench_seed 1;${pre}vr_scenario $scene;wait60;god 1;notarget 1;$SCR;echo livedents: done;toggleconsole;quit" \
        > "$S/$1.log" 2>&1
}
n=0
for s in ${@:-$ALL}; do
    one $s &
    n=$((n + 1)); [ $((n % 2)) = 0 ] && wait
done
wait
for s in ${@:-$ALL}; do
    L=$S/$s.log
    for part in standing walking staggered dead; do
        # the first body's line after the part's mark: "  46 progs/x.mdl: 2 dents, slot 0, drawn 144 with, 0 without"
        line=$(tr -d '\r' < "$L" | awk -v p="livedents: $part" '/^livedents: /{a=(index($0, p)==1); next} a && / dents, slot/{print; exit}')
        check $(grep -qE ": [1-9][0-9]* dents, slot [0-9]+, drawn [1-9][0-9]* with, 0 without" <<<"$line" && echo 1 || echo 0) "$s, $part: drawn with its dents (${line:-no dents})"
    done
    check $(grep -q "(corpse;" "$L" && echo 1 || echo 0) "$s: struck alive, then dead"
done
verdict; exit $fail
