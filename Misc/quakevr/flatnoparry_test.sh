#!/bin/bash
# flatnoparry_test.sh <agent> -- flat-screen play parries only with the parry key held (flatparry, his words 2026-12-18:
# "only an intentional parry (default: right-click) should count as a parry"; QC VR_PoseParries). Headless flat runs, fast
# mode, god mode, one monster at him all the time (a knight, an ogre, a grunt with a sword, a hell knight), the weapon in
# his hands changed every few seconds: empty hands, the axe, Mjolnir, a sword, the crowbar, the super axe, the chainsaw, a
# shotgun, a sword in the flipped grip, a sword and an axe, the off hand's axe. With each: just held, then swung (V and
# the fire button's swing), the blows after the swings too.
#   held   the key never pressed: every blow lands ("parry: none"), none parried, none cut as a near parry
#          ("dirparry: ... lands: ..., cut 0.00", with vr_dirparry_partial 1), QC's probe (impulse 249) never "PARRIES";
#   key    the knight and the sword grunt on a sword with the key held: 5 blows parried by the flat guard, none landing
#          (the run ends on the 5th, or on one that lands);
#   go     the key held, then let go: every blow after it lands.
# Each run ends on its own last line (-QuitOn); the runs go side by side (QVR_LANE). Prints "flatnoparry: N passed, M failed".
AGENT=${1:?agent}
QT_NAME=flatnoparry
source "$(dirname "$0")/qvrtest.sh"
S=$TREE/scratch/flatnoparry
mkdir -p "$S"
BASE="developer 1;vr_parry_stamina 0;vr_stealth_meter 0;vr_melee_dmg_multiplier 0.01;tune vr_dirparry_partial 1"
BACK="setpos 0 300 25 0 90 0"       # (vrtesthall: the spawned monster 60 ahead)
SCENE="setpos 0 -288 25 0 90 0"     # (the scene flat_parry's own start, its grunt ahead)
# One block a weapon: both hands emptied, the weapon given (one impulse at a time: two in a frame, the last one counts),
# him put back where he stood (the blows push him about), QC's probe, blows on it just held, then swings and more blows.
#   blocks <where> <respawn: the commands that put a fresh monster ahead, or ""> <swing: 1 or 0>
blocks() {
  local w n
  for w in "fists wait" "axe impulse 152" "mjolnir impulse 153" "sword impulse 163" "flipped impulse 163;wait60;impulse 43" \
    "crowbar impulse 167" "superaxe impulse 168" "saw impulse 164" "shotgun impulse 154" \
    "dual impulse 163;wait5;impulse 172" "offaxe impulse 172"; do
    n=${w%% *}
    printf ';echo fnp: %s;impulse 150;wait5;impulse 170;wait5;%s;wait40;%s;%s;impulse 249;wait200;%s;wait200' \
      "$n" "${w#* }" "$1" "${2:-wait}" "$1"
    [ "$3" = 1 ] && printf ';vr_flat_punch v;wait90;+attack;wait4;-attack;wait150'
  done
}
fresh() { echo "vr_test_kill 1;wait5;vr_test_spawn $1;vr_test_spawn_dist 60;impulse 241;wait5"; }
monster() { echo "map vrtesthall;wait60;god;$BASE;$BACK;impulse 163;wait30;$(fresh $1)"; }
scene() { echo "$BASE;vr_scenario flat_parry;wait120"; }
game() { # lane name script [quit: the run ends on it too]
  QVR_LANE=$1 bash $KIT/run.sh $AGENT -ExtraArgs "-flatscreenmode" -Script "$3;echo fnp done;toggleconsole;quit" \
    -QuitOn "^fnp done${4:+|$4}" -Timeout 400 -Filter '^fnp|^parry|^dirparry|^flatguard|ERROR|CRASH' > "$S/$2.log" 2>&1
}
KEY=";+offhandattack;wait30;echo fnp: key;wait6000"
FIFTH="^flatguard: parry 5 |^parry: none"
GO=";+offhandattack;wait30;-offhandattack;wait30;echo fnp: let go;wait900"
game 1 knight "$(monster 5)$(blocks "$BACK" "$(fresh 5)" 1)" &
game 2 ogre "$(monster 1)$(blocks "$BACK" "$(fresh 1)" 1)" &
game 3 grunt "$(scene)$(blocks "$SCENE" "" 0);vr_flat_punch v;wait90;+attack;wait4;-attack;wait150" &
game 4 hellknight "$(monster 6)$(blocks "$BACK" "$(fresh 6)" 1)" &
wait
game 1 key_knight "$(monster 5)$KEY" "$FIFTH" &
game 2 key_grunt "$(scene)$KEY" "$FIFTH" &
game 3 go_knight "$(monster 5)$GO" &
game 4 go_grunt "$(scene)$GO" &
wait
# The lines of one block: from its marker to the next.
block() { awk -v m="fnp: $2" '$0==m || $0==m" "{on=1;next} /^fnp/{on=0} on' "$S/$1.log"; }
PARRIED='^parry: [a-z_0-9]+ (with hand|with crossed arms|again)'
for m in knight ogre grunt hellknight; do
  L=$S/$m.log
  check $(grep -aq "^fnp done" "$L" && echo 1 || echo 0) "$m: the run reached its end"
  landed=$(grep -ac "^parry: none" "$L")
  parried=$(grep -aEc "$PARRIED" "$L")
  with=$(awk '/^fnp: /{b=$2} /^parry: [a-z_0-9]+ (with hand|with crossed arms|again)/{n[b]++} END{for(k in n) printf "%s %d ", k, n[k]}' "$L")
  check $([ "$landed" -ge 20 ] && echo 1 || echo 0) "$m: $landed blows landed (20 at least)"
  check $([ "$parried" = 0 ] && echo 1 || echo 0) "$m: no blow parried with the key up ($parried: ${with:-none})"
  cut=$(grep -a "^dirparry: .* blow lands" "$L" | grep -avc "cut 0\.00")
  check $([ "$cut" = 0 ] && echo 1 || echo 0) "$m: no blow cut as a near parry ($cut; $(grep -a "^dirparry: .* blow lands" "$L" | grep -av -m1 "cut 0\.00"))"
  check $(grep -aq "^parry probe.*no parry" "$L" && ! grep -aq "^parry probe.*PARRIES" "$L" && echo 1 || echo 0) "$m: no held weapon parries QC's probe ($(grep -ac '^parry probe.*PARRIES' "$L") do)"
done
for m in knight grunt; do
  n=$(block key_$m key | grep -ac "^flatguard: parry"); l=$(block key_$m key | grep -ac "^parry: none")
  check $([ "$n" -ge 5 ] && [ "$l" = 0 ] && echo 1 || echo 0) "$m, the key held: $n blows parried (5), $l landed"
  n=$(block go_$m "let go" | grep -aEc "$PARRIED"); l=$(block go_$m "let go" | grep -ac "^parry: none")
  check $([ "$n" = 0 ] && [ "$l" -ge 5 ] && echo 1 || echo 0) "$m, the key let go: $l blows landed (5 at least), $n parried"
done
verdict
exit $fail
