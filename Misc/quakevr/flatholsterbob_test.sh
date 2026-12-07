#!/bin/bash
# flatholsterbob_test.sh <agent> -- flat-screen play: the hip holsters' and the ammo pouch's sway with the walking legs,
# scaled across and up and down apart by vr_flat_holster_bob_h / _v (his words 2026-11-28, item 2; archive/ROUND26.md
# "flatmisc3"). Headless flat run on vrtesthall, fast mode: four walks forward (0.8 s each), one per pair of values
# (1 1, 0 0, 1 0, 0 1), with vr_flat_holster_bob_report every 3 frames while walking (how far the legs carry each, across
# and up and down, world units). 1 1: they sway both ways; 0 0: still; 1 0: across only; 0 1: up and down only.
# flatfix4 (his words 2026-11-28 item 1: at 0 "the ammo pouch still goes up and down a lot"): the pouch as drawn off the drawn
# eye (holsterbob: pouchcam fwd right up): the drawn body rides the view's bob, the gear now by the share the sliders leave out
# (body::drawnGearRide): its range over each walk: 0 0: still up and down and across (<= 0.05), forward and back only with the
# drawn body's own forward bob (vr_flat_bob_fwd, which the body, arms and gun ride; a fifth walk at 0 0 with it 0: still on the
# screen each way); 1 0: still up and down; 0 1 and 1 1: up and down against the view by the view's bob, as before (> 1).
# flatfix5 (his words 2026-11-29: the chest holsters "also go up and down a lot"): vr_flat_chest_bob_h / _v set as the hip
# pair in each walk; the right chest holster as drawn off the eye (holsterbob: chestcam), the same ranges as the pouch's.
# flatholsterleg: the sliders' walks with the hip holsters off the thighs (vr_flat_holster_on_thigh 0: the sliders are
# theirs then); a sixth walk at 0 0 on the thighs (1): the hips ride the walking thighs anyway, the pouch still still.
# beltgear (his decision 2026-12-07: in flat-screen play the pouch and the chest holsters "stay attached to the belt and
# follow the belt's motions"; since flatbob the drawn body no longer rides the view's bob, so "still on the screen" no
# longer holds and is not checked): the pouch off the drawn pelvis bone and the right chest holster off the drawn chest
# bone, in the bone's axes (holsterbob: pouchbelt, chestbody): at 0 0 each gap's range over the walk <= 0.05 each way
# (walking, with vr_flat_bob_fwd 0, crouched: a walk at 0 0 holding +flatcrouch); at 1 1 the pouch moves on the belt
# by the legs' sway the sliders add on top (> 0.1).
# Ends on its own last line (-QuitOn); prints "flatholsterbob: N passed, M failed".
AGENT=${1:?agent}
QT_NAME=flatholsterbob
source "$(dirname "$0")/qvrtest.sh"
S=$TREE/scratch/flatholsterbob
mkdir -p "$S"
L="$S/run.log"
reports() { local r=""; for i in 1 2 3 4 5 6 7 8 9 10 11 12; do r="$r; wait3; vr_flat_holster_bob_report"; done; echo "$r"; }
walk() { echo "tune vr_flat_holster_bob_h $1; tune vr_flat_holster_bob_v $2; tune vr_flat_chest_bob_h $1; tune vr_flat_chest_bob_v $2; setpos 0 100 25 0 90 0; noclip 0; wait10; echo hb: case $1 $2$3; +forward; wait20 $(reports); -forward; wait10"; }
SC="map vrtesthall; god; notarget; tune vr_flat_holster_on_thigh 0; wait10"
SC="$SC; $(walk 1 1); $(walk 0 0); $(walk 1 0); $(walk 0 1); tune vr_flat_bob_fwd 0; $(walk 0 0 " nofwd"); tune_reset vr_flat_bob_fwd"
SC="$SC; +flatcrouch; wait30; $(walk 0 0 " crouched"); -flatcrouch; wait30"
SC="$SC; tune vr_flat_holster_on_thigh 1; $(walk 0 0 " onthigh"); tune_reset vr_flat_holster_on_thigh; tune_reset vr_flat_holster_bob_h; tune_reset vr_flat_holster_bob_v; tune_reset vr_flat_chest_bob_h; tune_reset vr_flat_chest_bob_v"
SC="$SC; echo hb: done; toggleconsole; quit"
bash $KIT/run.sh $AGENT -ExtraArgs "-flatscreenmode" -Script "$SC" -QuitOn "^hb: done" -Timeout 180 \
    -Filter '^hb:|^holsterbob:|ERROR|CRASH' > "$L" 2>&1
block() { awk -v m="hb: case $1" '$0==m || $0==m" " {on=1;next} /^hb:/{on=0} on' "$L"; }
# The most of one measure (lhip/rhip/pouch, h or v) over a case's reports.
most() { block "$1" | grep -a "^holsterbob:" | awk -v k="$2" -v c="$3" '{ for(i = 1; i < NF; i++) if($i == k) { v = (c == "h" ? $(i+2) : $(i+4)) + 0; if(v > m) m = v } } END { printf "%.3f", m + 0 }'; }
ok() { awk "BEGIN { exit !(${1}) }" && echo 1 || echo 0; }
check $(grep -aq "^hb: done" "$L" && echo 1 || echo 0) "the run reached its end"
n=$(block "1 1" | grep -ac "^holsterbob: lhip")
spd=$(block "1 1" | grep -a "^holsterbob:" | tail -1 | grep -ao "speed [0-9]*")
check $(ok "$n >= 10") "1 1: $n reports while walking (${spd:-no speed})"
for c in "1 1" "0 0" "1 0" "0 1"; do
  set -- $c
  for part in lhip rhip pouch; do
    h=$(most "$c" $part h); v=$(most "$c" $part v)
    if [ "$1" = 1 ]; then hc="$h > 0.05"; else hc="$h <= 0.001"; fi
    if [ "$2" = 1 ]; then vc="$v > 0.02"; else vc="$v <= 0.001"; fi
    check $(ok "$hc && $vc") "bob_h $1 bob_v $2: $part sways across at most $h, up and down $v (want across $([ "$1" = 1 ] && echo '> 0.05' || echo 0), up and down $([ "$2" = 1 ] && echo '> 0.02' || echo 0))"
  done
done
# A measure's range (most - least) over a case's walk (pouchcam/chestcam: each axis; lhip: across).
range() { block "$1" | grep -a "^holsterbob: $3" | awk -v c="$2" '{ v = $(c + 2) + 0; if(NR == 1 || v < lo) lo = v; if(NR == 1 || v > hi) hi = v } END { printf "%.3f", hi - lo }'; }
# (flatholsterleg) On the thighs (vr_flat_holster_on_thigh 1, the default): the hips ride the walking thighs whatever the
# sliders (0 0), the pouch still by them.
for part in lhip rhip; do
  h=$(most "0 0 onthigh" $part h)
  check $(ok "$h > 0.05") "on the thigh, bob 0 0: $part rides the thigh across $h (want > 0.05)"
done
h=$(range "0 0 onthigh" 2 lhip)
check $(ok "$h > 0.05") "on the thigh, bob 0 0: the left hip's move across changes with the stride by $h (want > 0.05)"
h=$(most "0 0 onthigh" pouch h); v=$(most "0 0 onthigh" pouch v)
check $(ok "$h <= 0.001 && $v <= 0.001") "on the thigh, bob 0 0: the pouch still by the sliders ($h across, $v up and down)"
# (beltgear) On the drawn belt and chest: pouchbelt's columns 1-3 the pouch's gap, 5-7 the chest holster's (chestbody).
for what in pouch chest; do
  [ $what = pouch ] && { thing="the pouch"; on="pelvis (belt)"; k=0; } || { thing="the right chest holster"; on="chest"; k=4; }
  for c in "0 0" "0 0 nofwd" "0 0 crouched"; do
    a=$(range "$c" $((k + 1)) pouchbelt); s=$(range "$c" $((k + 2)) pouchbelt); f=$(range "$c" $((k + 3)) pouchbelt)
    check $(ok "$a <= 0.05 && $s <= 0.05 && $f <= 0.05") "bob 0 0${c#0 0}: $thing off the drawn $on bone ranges along $a, side $s, forward $f over the walk: on the drawn $on, its gap as standing (<= 0.05 each way)"
  done
done
a=$(range "1 1" 1 pouchbelt); s=$(range "1 1" 2 pouchbelt); f=$(range "1 1" 3 pouchbelt)
check $(ok "$a > 0.1 || $s > 0.1 || $f > 0.1") "bob 1 1: the pouch off the drawn belt ranges along $a, side $s, forward $f: the legs' sway the sliders add on top (one > 0.1)"
n=$(block "0 0 crouched" | grep -ac "^holsterbob: pouchbelt")
check $(ok "$n >= 10") "crouched walk: $n reports on the drawn body"
verdict
exit $fail
