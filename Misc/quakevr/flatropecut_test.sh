#!/bin/bash
# flatropecut_test.sh <agent> -- flat-screen play cuts ropes (flatrope, his flat note 2026-12-04: "I don't seem to be able
# to cut ropes in flatscreen mode"). The ropecut scene (vrropes: an axe in the main hand, a sword in the off hand), one
# headless run under -flatscreenmode, the CUT ME rope ahead and the flat overhead swing (vr_flat_punch) thrown at it:
#   axe22, axe26   the axe from 22 and 26 units: the rope cut by the main hand, its face slanted (the blade's tilt)
#   sword30        the sword from 30 units: cut by the off hand
#   gun            a blunt weapon (the shotgun, impulse 154) swung from 22 units: it pushes the rope, never cuts it
# It failed on three counts: the hands' Box3D bodies named the next edict as their player (sharpAt: no player, no
# cut, VR too), a flat hand's sphere pushed the rope out of its own blade's way (the swing ends where the crosshair
# meets the rope), and the CUT ME rope hung 83 units up, over the flat eye. Each case reloads the scene (its counted
# frames: the map's load, the swing's 0.79 s); ends on its own last line (-QuitOn); prints "flatropecut: N passed, M failed".
AGENT=${1:?agent}
QT_NAME=flatropecut
source "$(dirname "$0")/qvrtest.sh"
S=C:/OHWorkspace/qvr-agents/$AGENT/scratch/flatropecut
mkdir -p "$S"
L="$S/run.log"
# case <name> <hand> <distance south of the rope> [extra]: the scene loaded, the player that far south facing it, a swing.
case_() { echo "echo frc: $1;vr_scenario ropecut;wait120;$4 setpos -200 $((-560 - $3)) 24 0 90 0;wait40;vr_flat_punch $2;wait70"; }
SCRIPT="developer 1;vr_rope_debug 1"
SCRIPT="$SCRIPT;$(case_ axe22 main 22)"
SCRIPT="$SCRIPT;$(case_ axe26 main 26)"
SCRIPT="$SCRIPT;$(case_ sword30 off 30)"
SCRIPT="$SCRIPT;$(case_ gun main 22 'impulse 154;wait30;')"
SCRIPT="$SCRIPT;echo flatropecut done;toggleconsole;quit"
bash $KIT/run.sh $AGENT -ExtraArgs '-flatscreenmode' -Script "$SCRIPT" -QuitOn "^flatropecut done" -Timeout 240 \
  -Filter '^frc:|^ropecut: rope [0-9]+ cut|^flatropecut done|ERROR|CRASH' > "$L" 2>&1
block() { awk -v m="frc: $1" 'index($0,m)==1{on=1;next} /^frc:|^flatropecut done/{on=0} on' "$L"; }
slant() { block $1 | grep -ao "face slanted [0-9]*" | head -1 | awk '{ print $3 + 0 }'; }
check $(grep -aq "^flatropecut done" "$L" && echo 1 || echo 0) "the run reached its end"
for c in axe22 axe26; do
  check $(block $c | grep -aq "by 1's main hand" && [ "$(slant $c)" -ge 5 ] && echo 1 || echo 0) "$c: the axe's flat swing cut the CUT ME rope, its face slanted $(slant $c) (5 or more)"
done
check $(block sword30 | grep -aq "by 1's off hand" && echo 1 || echo 0) "sword30: the sword's flat swing cut it"
check $(block gun | grep -aq "cut" && echo 0 || echo 1) "gun: the shotgun's swing did not cut it"
verdict
exit $fail
