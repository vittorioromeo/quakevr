#!/bin/bash
# vrmantle_test.sh <agent> [case ...] (ROUND28 "vrmantle"; his VR notes 2026-12-12 17:22 and 17:25: Automatic Mantling
# too lenient with empty hands, dead with weapons, its hand left open; the player lifted out of pools by himself).
# Map vrmantle (make_vrmantle_map.py: its 48 block, its second row, its pools), the plays vrmantle_plays.py's. Cases:
#   armed_hold    the super shotgun's hand, the grip held as the hold grip mode has it, pushed down on the 48 block: it
#                 holds and mantles (his note: weapons never worked)       armed_toggle  the same, no grip held
#   empty_default both empty hands pushed down, the defaults (Only With Weapons): no hold
#   empty_all     Only With Weapons off, palms down: they hold, are drawn closed (the fingers' curl) and mantle
#   empty_palmup  ... palms up: no hold          water_only  Only in Water on, on land, the armed push: no hold
#   off           Automatic Mantling off: no hold
#   slow, strike  the armed push at 0.3 m/s and at 5 m/s: no hold           easy  0.3 m/s with Strictness 0.5: holds
#   swing         the hand swung down and forward over the top: no hold
#   waist         the armed push onto the 32 block: holds and mantles
#   rung, trim    the armed push onto a brush ladder's rung and a 4-deep trim: no hold (real ledges only)
#   pool_grip_N   pool N (edges 8, 16, 24, 32 over the water; 4: shallow): an empty hand grips the edge and pulls: out
#   pool_push_N   ... the super shotgun's hand pushed down on the edge, no grip: out
#   pool_swim_N   ... both hands stroking down in the water at the edge, no grip: not lifted out (no scripted jump)
#   pool_jump     pool 1 with Jump Out of Water on: swimming against the edge jumps him out (Quake's)
#   sweep         the false-grab sweep beside the waist-high block (walking arms, hands rested on it, a reach to the
#                 hip, weapon chops, punches; 6 each): the holds taken with the old rules (round 28's, set by the
#                 tunables: an approximation), with the defaults, and with Only With Weapons off; none wanted
# Prints "vrmantle: PASS|FAIL ..." per check and "vrmantle: N passed, M failed"; each game ends on the play's VM_DONE.
AGENT=${1:?agent}
shift
KIT=${KIT:-C:/OHWorkspace/qvr-kit}
HERE=$(cd "$(dirname "$0")" && pwd -W 2>/dev/null || pwd)
W=C:/OHWorkspace/qvr-agents/$AGENT
D=$W/scratch/vrmantle
mkdir -p "$D"
python "$HERE/vrmantle_plays.py" "$D"
POOLS="0 1 2 3 4"
ALL="armed_hold armed_toggle empty_default empty_all empty_palmup water_only off slow strike easy swing waist rung trim"
for n in $POOLS; do ALL="$ALL pool_grip_$n pool_push_$n pool_swim_$n"; done
ALL="$ALL pool_jump sweep"
CASES=${*:-$ALL}
source "$HERE/../qvrtest.sh"
PRE="wait15; god; notarget; vr_climb_debug ${DBG:-1}; vr_weapon_grip_mode 0; vr_water_jump 0; vr_climb_push 1; vr_climb_push_weapons 1; vr_climb_push_water 0; vr_climb_push_strict 1"
# (the hold grip mode, the default: a weapon stays in the hand while its grip is held)
GUN="+grabmain; wait2; vr_test_give_wid 5; impulse 149; wait10"
AT48="setpos 48 -18 24 0 90 0; noclip; wait40"
OLD="vr_climb_push_weapons 0; vr_climbpush_speed 0.3; vr_climbpush_speed_max 0; vr_climbpush_down 0; vr_climbpush_palm 180; vr_climbpush_weapon 90; vr_climbpush_over 0; vr_climbpush_depth 0"
run() { # run <script>: the game's climb lines
  bash "$KIT/run.sh" "$AGENT" -Script "$1" -QuitOn VM_DONE -Timeout 240 -Filter "climb:|climbpush:|Player pos|hand: trigger|VM_DONE" 2>&1 |
    grep -a "climb:\|climbpush:\|Player pos\|hand: trigger\|VM_DONE" | grep -v "grunt\|hold search\|eases onto" | tr -d '\r'
}
pushed() { echo "$1" | grep -q "hand pushes at"; }
mantled() { echo "$1" | grep -q "mantled onto"; }
ended() { [ "$(echo "$1" | grep -c VM_DONE)" -ge 1 ]; }
zof() { echo "$1" | sed -n 's/.*Player pos: (\([-0-9.]*\) \([-0-9.]*\) \([-0-9.]*\)).*/\3/p' | tail -1; }
out_of_pool() { awk -v z="$(zof "$1")" 'BEGIN { exit !(z != "" && z + 0 >= 20) }'; }
yes() { "$@" && echo 1 || echo 0; }
holds_and_mantles() { pushed "$1" && mantled "$1"; }
no_hold() { ! pushed "$1" && ! mantled "$1" && ended "$1"; }
for c in $CASES; do
  case $c in
    armed_hold) log=$(run "map vrmantle; $PRE; $GUN; $AT48; vr_mock_play $D/push_m_133.txt")
      check $(yes holds_and_mantles "$log") "$c: the shotgun's hand, its grip held (hold grip mode), pushed down on the chest-high top holds it and mantles" ;;
    armed_toggle) log=$(run "map vrmantle; $PRE; vr_weapon_grip_mode 1; vr_test_give_wid 5; impulse 149; wait10; $AT48; vr_mock_play $D/push_m_133.txt")
      check $(yes holds_and_mantles "$log") "$c: the same in the toggle grip mode, no grip held" ;;
    empty_default) log=$(run "map vrmantle; $PRE; $AT48; vr_mock_play $D/push_mo_133.txt")
      check $(yes no_hold "$log") "$c: empty hands pushed down, Only With Weapons on (the default): no hold" ;;
    empty_all) log=$(run "map vrmantle; $PRE; vr_climb_push_weapons 0; $AT48; vr_mock_play $D/push_mo_133.txt; wait95; vr_dumpview")
      check $(yes holds_and_mantles "$log") "$c: Only With Weapons off, empty hands palms down hold the top and mantle"
      curl=$(echo "$log" | sed -n 's/.*main hand: trigger [0-9.]* grip \([0-9.]*\) thumb [0-9]*, curls [0-9.]* [0-9.]* \([0-9.]*\) .*/\1 \2/p' | head -1)
      check $(echo "$curl" | awk '{ print ($1 != "" && $1 + 0 < 0.5 && $2 + 0 >= 3) ? 1 : 0 }') "$c: the pushing hand is drawn closed round the lip (grip pressed and middle finger's curl of 5: ${curl:-?})" ;;
    empty_palmup) log=$(run "map vrmantle; $PRE; vr_climb_push_weapons 0; $AT48; vr_mock_play $D/pushup.txt")
      check $(yes no_hold "$log") "$c: palms up: no hold" ;;
    water_only) log=$(run "map vrmantle; $PRE; vr_climb_push_water 1; $GUN; $AT48; vr_mock_play $D/push_m_133.txt")
      check $(yes no_hold "$log") "$c: Only in Water on, on land: no hold" ;;
    off) log=$(run "map vrmantle; $PRE; vr_climb_push 0; $GUN; $AT48; vr_mock_play $D/push_m_133.txt")
      check $(yes no_hold "$log") "$c: Automatic Mantling off: no hold" ;;
    slow) log=$(run "map vrmantle; $PRE; $GUN; $AT48; vr_mock_play $D/push_m_030.txt")
      check $(yes no_hold "$log") "$c: a hand lowered at 0.3 m/s: no hold" ;;
    strike) log=$(run "map vrmantle; $PRE; $GUN; $AT48; vr_mock_play $D/push_m_500.txt")
      check $(yes no_hold "$log") "$c: a hand struck down at 5 m/s: no hold" ;;
    easy) log=$(run "map vrmantle; $PRE; vr_climb_push_strict 0.5; $GUN; $AT48; vr_mock_play $D/push_m_030.txt")
      check $(yes pushed "$log") "$c: Strictness 0.5, the hand lowered at 0.3 m/s: holds" ;;
    swing) log=$(run "map vrmantle; $PRE; $GUN; $AT48; vr_mock_play $D/swing.txt")
      check $(yes no_hold "$log") "$c: a hand swung down and forward over the top: no hold" ;;
    waist) log=$(run "map vrmantle; $PRE; $GUN; setpos 48 -418 24 0 90 0; noclip; wait40; vr_mock_play $D/waist.txt")
      check $(yes holds_and_mantles "$log") "$c: the waist-high block: holds and mantles" ;;
    rung) log=$(run "map vrmantle; $PRE; $GUN; setpos 208 -418 24 0 90 0; noclip; wait40; vr_mock_play $D/rung.txt")
      check $(yes no_hold "$log") "$c: a brush ladder's rungs: no hold" ;;
    trim) log=$(run "map vrmantle; $PRE; $GUN; setpos 368 -418 24 0 90 0; noclip; wait40; vr_mock_play $D/trim.txt")
      check $(yes no_hold "$log") "$c: a 4-deep trim: no hold" ;;
    pool_grip_* | pool_push_* | pool_swim_*)
      n=${c##*_}
      how=${c#pool_}
      how=${how%_*}
      surf=$(echo "8 16 24 32 16" | cut -d' ' -f$((n + 1)))
      gun=""
      [ "$how" = push ] && gun="$GUN;"
      log=$(run "map vrmantle; $PRE; $gun setpos $((n * 192 + 64)) -548 $((-surf - 10)) 0 90 0; noclip; wait20; vr_mock_play $D/pool_${how}_$n.txt")
      case $how in
        grip) check $(yes out_of_pool "$log") "$c: the edge $surf over the water: an empty hand grips it and pulls, out of the pool (z $(zof "$log"))" ;;
        push) check $(yes out_of_pool "$log") "$c: the edge $surf over the water: the shotgun's hand pushed down on it, out of the pool (z $(zof "$log"))" ;;
        swim) check $(! out_of_pool "$log" && ended "$log" && echo 1 || echo 0) "$c: the edge $surf over the water: strokes at the edge, no grip: still in the pool (z $(zof "$log"))" ;;
      esac ;;
    pool_jump) log=$(run "map vrmantle; $PRE; vr_water_jump 1; setpos 256 -548 -26 0 90 0; noclip; wait20; vr_mock_play $D/pool_swim_1.txt")
      check $(yes out_of_pool "$log") "$c: Jump Out of Water on: swimming against the edge jumps him out (z $(zof "$log"))" ;;
    sweep)
      for kind in walk rest holster chop punch; do
        gun=""
        [ "$kind" = chop ] && gun="$GUN;"
        for rules in old new all; do
          set=""
          [ "$rules" = old ] && set="$OLD;"
          [ "$rules" = all ] && set="vr_climb_push_weapons 0;"
          log=$(run "map vrmantle; $PRE; $set $gun setpos 48 -418 24 0 90 0; noclip; wait40; vr_mock_play $D/sweep_$kind.txt")
          eval "n_$rules=$(echo "$log" | grep -c "hand pushes at")"
        done
        check $([ "$n_new" = 0 ] && [ "$n_all" = 0 ] && echo 1 || echo 0) "sweep $kind: unwanted holds in 6 goes: old rules $n_old, defaults $n_new, Only With Weapons off $n_all"
      done ;;
    *) echo "unknown case $c" ;;
  esac
  echo "== $c"
  echo "$log" | cut -c1-200 | awk '!seen[$0]++' | head -12
done
verdict
exit $fail
