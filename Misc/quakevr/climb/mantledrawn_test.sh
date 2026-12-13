#!/bin/bash
# mantledrawn_test.sh <agent> [case ...] (ROUND28 "vrfeel2"; his VR notes vrmantle 2026-12-12 23:27 and 23:28: with
# Automatic Mantling "the hands and the weapons very easily penetrate the geometry ... almost my entire arm and almost
# the entirety of the shotgun is inside the wall"). Map vrmantle; the plays mantledrawn_plays.py's and
# vrmantle_plays.py's; the numbers vr_climb_debug_drawn's "climbdrawn:" lines (vr_climbdrawn.cpp: how deep the drawn
# fist, the weapon and the forearm were in the level from the hold to 0.75 s past the climb, the drawn hand's largest
# step in a frame against its controller, when it was back at its own place). Each case runs twice: the hands as
# before (vr_climb_debug_drawn 3) for the "before" number, then as they are. Cases:
#   hang_<wid>   his note's case with weapon <wid> (2 axe, 4 shotgun, 5 super shotgun, 6 nailgun, 8, 10 rocket
#                launcher, 13 sword): pushed down on the 48 block's top 16 units in from its lip, hanging from it, the
#                wrist turned 35 degrees down, then pushed on into the mantle
#   push_<wid>   vrmantle_test's armed push onto the 48 block (straight into the mantle)
#   both         both hands pushed down on the 48 block, the main one armed, Only With Weapons off (an empty push hand)
#   fists        both empty hands the same (drawn closed round the lip, then through the mantle)
#   grip         an empty hand gripping the 48 block's lip and pulling up into the mantle
#   waist        the armed push onto the 32 block
#   fire         hang with the shotgun, three real shots (vr_debug_shots' lines; mantledrawn_shots.py): before the
#                hold, hanging with the controller level, hanging with the wrist down: a resting shot starts outside
#                the block, along the controller's own direction, the level one's line over the top
#   take2        his note 23:28's take (quakevr/notes, NOTES=<folder>; skipped without it), its last 6 s: the shotgun
#                slammed on the 64 block's top in a jump, then hanging from it, the wrist turning the gun down
#   take1        his note 23:27's take from 25.2 s: the shotgun and the nail pistol pushed down together, the mantle
#                (the takes' checks: "settled" as the plays' depth; "landing", a hold's first 5 frames, reported;
#                mantledrawn_frames.py, mantledrawn_take.sh, mantledrawn_cut.py)
# Checks, the hands as they are: the weapon, the fist and the forearm at most MOST_CM deep (2; a hold's first 5 frames, its landing, apart and reported), the drawn hand's
# largest step STEP units (3.5), back at its own place within 0.5 s of the climb's end; and the same mantle as before
# (the same "mantled onto" line: the function untouched).
# Prints "mantledrawn: PASS|FAIL ..." per check and "mantledrawn: N passed, M failed"; each game ends on VM_DONE.
AGENT=${1:?agent}
shift
KIT=${KIT:-C:/OHWorkspace/qvr-kit}
HERE=$(cd "$(dirname "$0")" && pwd -W 2>/dev/null || pwd)
W=C:/OHWorkspace/qvr-agents/$AGENT
D=$W/scratch/mantledrawn
mkdir -p "$D"
python "$HERE/mantledrawn_plays.py" "$D"
python "$HERE/vrmantle_plays.py" "$D"
MOST_CM=${MOST_CM:-2}
STEP=${STEP:-3.5}
ALL="hang_2 hang_4 hang_5 hang_6 hang_8 hang_10 hang_13 push_5 push_13 both fists grip waist fire take2 take1"
NOTES=${NOTES:-C:/OHWorkspace/quakevr-iw/quakevr/notes}
# take <name> <file> <t0> <t1> <dx>: the cut replayed with the hands as before and as they are, each run's takestats
take() {
  local src=$NOTES/$2
  if [ ! -f "$src" ]; then
    echo "mantledrawn: SKIP $1: no $src"
    return
  fi
  python "$HERE/mantledrawn_cut.py" "$src" "$3" "$4" "$D/$1.csv" >/dev/null
  DX=$5 bash "$HERE/mantledrawn_take.sh" "$AGENT" "$D/$1.csv" 4 >"$D/$1_before.txt" 2>&1
  DX=$5 bash "$HERE/mantledrawn_take.sh" "$AGENT" "$D/$1.csv" 2 >"$D/$1_after.txt" 2>&1
  local b a
  b=$(python "$HERE/mantledrawn_frames.py" "$D/$1_before.txt")
  a=$(python "$HERE/mantledrawn_frames.py" "$D/$1_after.txt")
  f() { echo "$1" | sed -n "s/.* $2 \([-0-9.]*\).*/\1/p"; }
  check $([ "$(f "$a" holds)" -ge 1 ] && echo 1 || echo 0) "$1: his take replayed: $(f "$a" holds) holds"
  check $(le "$(f "$a" settled)" "$MOST_CM") "$1: the hand, weapon and forearm at most $MOST_CM cm in the level once settled: $(f "$a" settled) cm (before $(f "$b" settled)); landing (a hold's first 5 frames) $(f "$a" landing) cm (before $(f "$b" landing))"
  check $(le "$(f "$a" step)" "$STEP") "$1: no pop: the largest step in a frame $(f "$a" step) units (before $(f "$b" step))"
  check $([ "$(grep -c "pushes at\|mantled onto" "$D/$1_after.txt")" = "$(grep -c "pushes at\|mantled onto" "$D/$1_before.txt")" ] && echo 1 || echo 0) \
    "$1: the same holds and mantles as before ($(grep -c "pushes at" "$D/$1_after.txt") holds, $(grep -c "mantled onto" "$D/$1_after.txt") mantles)"
}
CASES=${*:-$ALL}
QT_NAME=mantledrawn
source "$HERE/../qvrtest.sh"
PRE="wait15; god; notarget; vr_climb_debug 1; vr_weapon_grip_mode 0; vr_water_jump 0; vr_climb_push 1; vr_climb_push_weapons 1; vr_climb_push_water 0; vr_climb_push_strict 1"
AT48="setpos 48 -18 24 0 90 0; noclip; wait40"
gun() { echo "+grabmain; wait2; vr_test_give_wid $1; impulse 149; wait10"; }
run() { # run <drawn mode> <script>
  bash "$KIT/run.sh" "$AGENT" -Script "map vrmantle; $PRE; vr_climb_debug_drawn $1; $2" -QuitOn VM_DONE -Timeout 240 -Filter "climb:|climbdrawn:|mdfire:|VM_DONE" 2>&1 |
    grep -a "climb:\|climbdrawn:\|mdfire:\|VM_DONE" | grep -v "grunt\|hold search\|eases onto" | tr -d '\r'
}
# worst <log> <field>: the largest of a "climbdrawn:" field over the log's lines (fist, gun, arm: cm; step: units; back: s)
worst() { echo "$1" | grep "^climbdrawn:" | sed -n "s/.* $2 \([-0-9.]*\).*/\1/p" | sort -g | tail -1; }
least() { echo "$1" | grep "^climbdrawn:" | sed -n "s/.* $2 \([-0-9.]*\).*/\1/p" | sort -g | head -1; }
mantle_of() { echo "$1" | grep "mantled onto" | head -1; }
le() { awk -v a="$1" -v b="$2" 'BEGIN { exit !(a != "" && a + 0 <= b + 0) }' && echo 1 || echo 0; }
judge() { # judge <case> <before log> <after log> <what>
  local c=$1 b=$2 a=$3
  local n
  n=$(echo "$a" | grep -c "^climbdrawn:")
  check $([ "$n" -ge 1 ] && echo 1 || echo 0) "$c: $4: a hand held and was measured ($n lines)"
  check $(le "$(worst "$a" gun)" "$MOST_CM") "$c: the weapon at most $MOST_CM cm in the level: $(worst "$a" gun) cm (before $(worst "$b" gun)); landing $(worst "$a" landing) cm (before $(worst "$b" landing))"
  # (grip: a gripping hand's fingers are drawn closed round the lip, in its corner: the grip's own look, 4 cm)
  check $(le "$(worst "$a" fist)" "$([ "$c" = grip ] && echo 4.5 || echo "$MOST_CM")") "$c: the drawn fist: $(worst "$a" fist) cm (before $(worst "$b" fist))"
  check $(le "$(worst "$a" arm)" "$MOST_CM") "$c: the forearm: $(worst "$a" arm) cm (before $(worst "$b" arm))"
  check $(le "$(worst "$a" step)" "$STEP") "$c: no pop: the drawn hand's largest step in a frame $(worst "$a" step) units (before $(worst "$b" step))"
  check $(awk -v lo="$(least "$a" back)" -v hi="$(worst "$a" back)" 'BEGIN { exit !(lo != "" && lo + 0 >= 0 && hi + 0 <= 0.5) }' && echo 1 || echo 0) \
    "$c: no sticking: back at its own place $(worst "$a" back) s after the climb (before $(worst "$b" back))"
  check $([ "$(mantle_of "$a")" = "$(mantle_of "$b")" ] && echo 1 || echo 0) "$c: the climb itself the same as before ($(mantle_of "$a" | cut -c1-60))"
}
# fire: hang_fire.txt's shots with the hands as before (4) and as they are (2); impulse 154's shotgun, held without the grip
fire() {
  local s="vr_weapon_grip_mode 1; developer 1; vr_debug_shots 1; impulse 9; wait2; impulse 154; wait10; $AT48; vr_mock_play $D/hang_fire.txt"
  local m
  for m in 4 2; do
    bash "$KIT/run.sh" "$AGENT" -Script "map vrmantle; $PRE; vr_climb_debug_drawn $m; $s" -QuitOn VM_DONE -Timeout 240 -Filter "shot: from|climb:|VM_DONE" 2>&1 |
      tr -d '\r' >"$D/fire_$m.txt"
  done
  local v text
  while read -r v text; do
    check $([ "$v" = ok ] && echo 1 || echo 0) "fire: $text"
  done < <(python "$HERE/mantledrawn_shots.py" "$D/fire_4.txt" "$D/fire_2.txt")
  check $([ "$(grep -a "mantled onto" "$D/fire_2.txt")" = "$(grep -a "mantled onto" "$D/fire_4.txt")" ] && echo 1 || echo 0) "fire: the climb itself the same as before"
}
for c in $CASES; do
  case $c in
    hang_*) s="$(gun ${c#hang_}); $AT48; vr_mock_play $D/hang_m.txt"; what="weapon ${c#hang_} pushed on the 48 block, hung from, turned down, mantled" ;;
    push_*) s="$(gun ${c#push_}); $AT48; vr_mock_play $D/push_m_133.txt"; what="weapon ${c#push_} pushed on the 48 block" ;;
    both) s="vr_climb_push_weapons 0; $(gun 5); $AT48; vr_mock_play $D/hang_mo.txt"; what="both hands, the main one armed" ;;
    fists) s="vr_climb_push_weapons 0; $AT48; vr_mock_play $D/hang_mo.txt"; what="both empty hands pushed down" ;;
    grip) s="$AT48; vr_mock_play $D/grip.txt"; what="an empty hand gripping the lip" ;;
    waist) s="$(gun 5); setpos 48 -418 24 0 90 0; noclip; wait40; vr_mock_play $D/waist.txt"; what="the armed push onto the 32 block" ;;
    fire) fire; continue ;;
    take2) take take2 vrmantle_2026-12-12_23-28-26_replay.csv 24.0 30.0 33; continue ;;
    take1) take take1 vrmantle_2026-12-12_23-27-49_replay.csv 25.2 29.0 0; continue ;;
    *) echo "unknown case $c"; continue ;;
  esac
  before=$(run 3 "$s")
  after=$(run 1 "$s")
  judge "$c" "$before" "$after" "$what"
  echo "== $c"
  echo "$after" | grep "climbdrawn:\|mantled onto\|pushes at" | cut -c1-200
done
verdict
exit $fail
