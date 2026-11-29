#!/bin/bash
# flatgrabhands_test.sh <agent> -- flat play's Grab / Pull (H) hands laid on what they hold, as a VR hand's are (his flat note
# 2026-11-30: "the hands should sit on the grabbed object's mesh and the fingers should adapt to the object ... At the moment,
# the hands stay in a closed grip pose and penetrate the object significantly"), and no hand slot mismatch when a held knight
# gets up ("handslot: mismatch: off hand holds monster_knight, kind 2, its kind 1").
# Run A: a crate and a barrel dragged by their tops, a dead grunt's upper arm, each held and measured with the hands laid
# (vr_flat_grab_lay 1, the default) and as before (0): vr_ragdoll_hand_probe's "sink" (the drawn hand's mesh vertices in the
# held thing's, the deepest, cm) and the grasp's fingers met. Run B: a knocked-down knight held by a limb with H until it rises
# in the hands (held past vr_knockdown's longest), no "handslot: mismatch" line. Screenshots: scratch/flatgrabhands_a.png (each
# case as before, then laid), scratch/flatgrabhands_b.png.
# (Before the fix: crate 2.3 cm in (the back of the fist), barrel 7.1 (fingers), grunt's arm 5.8 (fingers); the knight's rise:
# the mismatch line for both hands.)
# Prints "flatgrabhands: N passed, M failed".
AGENT=${1:?agent}
QT_NAME=flatgrabhands
source "$(dirname "$0")/qvrtest.sh"
S=$TREE/scratch/flatgrabhands
mkdir -p "$S"
HD="vr_mock_key h down"; HU="vr_mock_key h up"
FILTER='^(flatgrabhands:|ragdoll hand|  grasp|flat ?grab:|handslot|ragdoll aim:|vr_ragdoll_hand_probe|handback:)'
# (Each case held, then measured as before and laid: the lay eased in over 30 frames.)
measure() { # <case>
    echo "vr_flat_grab_lay 0; wait30; echo flatgrabhands: probe $1 lay0; vr_ragdoll_hand_probe; screenshot; \
vr_flat_grab_lay 1; wait30; echo flatgrabhands: probe $1 lay1; vr_ragdoll_hand_probe; screenshot; echo flatgrabhands: probe end;"
}
bash $KIT/run.sh $AGENT -ExtraArgs "-flatscreenmode -loopbackonly" -Timeout 240 -Out "$TREE/scratch/flatgrabhands_a.png" \
    -Script "map vrtesthall; god; notarget; developer 1; vr_flat_grab_hold 0; wait15; \
setpos 0 -200 25 35 90 0; noclip 0; wait5; vr_physics_spawn vr_crate 14; wait25; $HD; wait3; $HU; wait20; $(measure crate) $HD; wait3; $HU; wait20; \
setpos 200 -200 25 35 90 0; noclip 0; wait5; vr_physics_spawn vr_barrel 14; wait25; $HD; wait3; $HU; wait20; $(measure barrel) $HD; wait3; $HU; wait20; \
setpos -200 -200 25 0 90 0; noclip 0; wait5; vr_physics_spawn monster_army 56; wait20; vr_test_kill 1; wait150; \
vr_ragdoll_aim upperarm_r 26; wait2; vr_ragdoll_aim upperarm_r; wait2; $HD; wait3; $HU; wait20; $(measure grunt) $HD; wait3; $HU; wait20; \
echo flatgrabhands: a done; toggleconsole; quit" \
    -QuitOn "^flatgrabhands: a done" -Filter "$FILTER" > "$S/a.log" 2>&1
bash $KIT/run.sh $AGENT -ExtraArgs "-flatscreenmode -loopbackonly" -Timeout 240 -Out "$TREE/scratch/flatgrabhands_b.png" \
    -Script "map vrtesthall; god; notarget; developer 1; vr_flat_grab_hold 0; wait15; \
setpos 0 -200 25 0 90 0; noclip 0; wait5; vr_physics_spawn monster_knight 64; wait20; vr_knockdown_test 0; wait40; \
vr_ragdoll_aim upperarm_r 18; wait2; vr_ragdoll_aim upperarm_r; wait2; $HD; wait3; $HU; wait20; $(measure knight) \
echo flatgrabhands: waiting for the rise; vr_knockdown_debug 1; wait700; echo flatgrabhands: b done; toggleconsole; quit" \
    -QuitOn "^flatgrabhands: b done" -Filter "$FILTER" > "$S/b.log" 2>&1
A=$S/a.log; B=$S/b.log
check $(grep -aq 'flatgrabhands: a done' "$A" && echo 1 || echo 0) "run A completed"
check $(grep -aq 'flatgrabhands: b done' "$B" && echo 1 || echo 0) "run B completed"
seg() { awk -v a="flatgrabhands: probe $2" 'index($0,a){f=1;next} /flatgrabhands: probe/{f=0} f' "$1"; }
sink() { seg "$1" "$2" | sed -n 's/.*sink: the hand.s mesh \([0-9.]*\) cm.*/\1/p' | sort -g | tail -1; }
met() { seg "$1" "$2" | sed -n 's/.*, \([0-9]\) of 5 fingers met it.*/\1/p' | sort -g | tail -1; }
for c in crate barrel grunt; do
    b=$(sink "$A" "$c lay0"); a=$(sink "$A" "$c lay1"); m=$(met "$A" "$c lay1")
    echo "flatgrabhands: $c: the deepest hand vertex in it ${b:-?} cm as before, ${a:-?} cm laid; ${m:-?} fingers met it"
done
for c in crate barrel; do
    b=$(sink "$A" "$c lay0"); a=$(sink "$A" "$c lay1"); m=$(met "$A" "$c lay1")
    check $(awk -v a="$a" 'BEGIN{exit !(a != "" && a < 1.5)}' && echo 1 || echo 0) "$c: the laid hands sit on it (the deepest vertex ${a:-?} cm in, under 1.5; ${b:-?} as before)"
    check $(awk -v m="$m" 'BEGIN{exit !(m != "" && m >= 3)}' && echo 1 || echo 0) "$c: the fingers close onto it (${m:-?} of 5 met it, at least 3)"
    check $(awk -v a="$a" -v b="$b" 'BEGIN{exit !(a != "" && b != "" && a < b)}' && echo 1 || echo 0) "$c: laid, the hands are less in it than as before (${a:-?} < ${b:-?} cm)"
done
# (The grunt's arm: as the body lands, differently each run; laid 0-3.4 cm in its low-poly arm at the fingertips against
# 4.5-6.3 as before: under 1.5, or well under as before.)
b=$(sink "$A" "grunt lay0"); a=$(sink "$A" "grunt lay1")
check $(awk -v a="$a" -v b="$b" 'BEGIN{exit !(a != "" && b != "" && (a < 1.5 || a < b * 0.75))}' && echo 1 || echo 0) "grunt's arm: the laid hand less in it (${a:-?} cm, under 1.5 or three quarters of ${b:-?} as before)"
check $(grep -aq 'took ragdoll monster_knight (active)' "$B" && echo 1 || echo 0) "H takes the knocked-down knight by a limb"
k=$(sink "$B" "knight lay1")
check $(awk -v a="$k" 'BEGIN{exit !(a != "" && a < 1.5)}' && echo 1 || echo 0) "knight: the laid hands not in its limb (${k:-?} cm, under 1.5)"
check $(grep -aq 'handback: [0-9]* monster_knight' "$B" && echo 1 || echo 0) "the knight rises while held"
check $(grep -aq 'handslot: mismatch' "$A" "$B" && echo 0 || echo 1) "no hand slot mismatch ($(grep -ac 'handslot: mismatch' "$A" "$B" | tr '\n' ' '))"
verdict
exit $fail
