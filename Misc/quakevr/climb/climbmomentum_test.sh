#!/bin/bash
# climbmomentum_test.sh <agent> [case ...] (ROUND28 "climbmomentum"; a player's note 2026-12-11: no momentum pulling
# yourself up, hands pass through ledges, out of the water only by gripping). Each case once with its switches on (_on:
# vr_climb_momentum 1, vr_climb_push 1) or off (_off: both 0, the old climb), the plays climbmomentum_plays.py's:
#   fling     e1m1's ledge (setpos 433 686: 10 units back from its face, no mantle), gripped and pulled down hard (4 m/s),
#             let go at the pull's end: the fling (climb: falls, flung at) and its apex over the release (climb: fling
#             apex). on: flung faster up and higher than off; off: the old caps (150 up)
#   push2     vrmantle's 48-high block (chest high), both hands (the main holding the shotgun) pushed down onto its top,
#             no grip: on, a push's hold (pushing down on it) and a mantle onto the top; off, neither
#   pushmain  the same with the main hand (the shotgun) alone: on, it holds and mantles
#   grip2     the push2 play with both grips pressed as the hands reach the top (off: the old climb's time to get over)
#   high      vrmantle's 96-high block, the push2 play: on, no push (the top over the eyes: vr_climbpush_high)
#   water     the start map's pool: swimming to its west edge, the main hand (the shotgun) pushed down on the edge's
#             top, no grip: on, climbed out by hand; off, not
# Prints each case's climb lines, "climbmomentum: PASS|FAIL ..." per check and "climbmomentum: N passed, M failed"; each game ends on
# the play's own CM_DONE line.
AGENT=${1:?agent}
shift
KIT=${KIT:-C:/OHWorkspace/qvr-kit}
HERE=$(cd "$(dirname "$0")" && pwd -W 2>/dev/null || pwd)
W=C:/OHWorkspace/qvr-agents/$AGENT
D=$W/scratch/climbmomentum
mkdir -p "$D"
python "$HERE/climbmomentum_plays.py" "$D"
CASES=${*:-"fling_on fling_off push2_on push2_off pushmain_on grip2_off high_on water_on water_off"}
source "$HERE/../qvrtest.sh"
num() { # num <log> <regex with one (group)>: the group's first match
  echo "$1" | sed -n "s/$2/\1/p" | head -1
}
for c in $CASES; do
  sw=${c##*_}
  name=${c%_*}
  on=1
  [ "$sw" = off ] && on=0
  set="vr_climb_momentum $on; vr_climb_push $on; vr_climb_debug 1"
  case $name in
    fling) S="map e1m1; wait15; god; notarget; $set; setpos 433 686 24 0 90 0; noclip; wait40; vr_mock_play $D/fling.txt" ;;
    push2) S="map vrmantle; wait15; god; notarget; $set; setpos 48 -18 24 0 90 0; noclip; wait40; vr_mock_play $D/push2.txt" ;;
    pushmain) S="map vrmantle; wait15; god; notarget; $set; setpos 48 -18 24 0 90 0; noclip; wait40; vr_mock_play $D/pushmain.txt" ;;
    grip2) S="map vrmantle; wait15; god; notarget; $set; setpos 48 -18 24 0 90 0; noclip; wait40; vr_mock_play $D/grip2.txt" ;;
    high) S="map vrmantle; wait15; god; notarget; $set; setpos 528 -18 24 0 90 0; noclip; wait40; vr_mock_play $D/push2.txt" ;;
    water) S="map start; wait15; god; notarget; vr_water_jump 0; developer 1; $set; setpos 1313 1681 86 0 180 0; noclip; wait40; vr_mock_play $D/water.txt" ;;
    *) echo "unknown case $c"; continue ;;
  esac
  log=$(bash "$KIT/run.sh" "$AGENT" -Script "$S" -QuitOn CM_DONE -Timeout 240 -Filter "climb:|Player pos|waterjump|CM_DONE" 2>&1 |
    grep -a "climb:\|Player pos\|waterjump\|CM_DONE" | grep -v "grunt\|hold search\|eases onto" | tr -d '\r')
  echo "== $c"
  echo "$log"
  done=$(echo "$log" | grep -c CM_DONE)
  case $c in
    fling_on | fling_off)
      fz=$(num "$log" '.*flung at ([-0-9]* [-0-9]* \([-0-9]*\)).*')
      ap=$(num "$log" '.*fling apex \([-0-9.]*\) units.*')
      eval "fz_$sw=\${fz:-0}; ap_$sw=\${ap:-0}"
      check $([ "$done" -ge 1 ] && [ -n "$fz" ] && echo 1 || echo 0) "$c: let go mid-pull, flung up at ${fz:-?} units/s, apex ${ap:-?} units over the release"
      ;;
    push2_on | pushmain_on)
      check $(echo "$log" | grep -q "hand pushes at" && echo "$log" | grep -q "mantled onto" && echo 1 || echo 0) \
        "$c: the hands pushed down on the chest-high top hold it and mantle onto it ($(num "$log" '.*over the top at \([0-9.]*\) s.*') s)"
      ;;
    push2_off)
      check $(! echo "$log" | grep -q "hand pushes at\|mantled onto" && [ "$done" -ge 1 ] && echo 1 || echo 0) \
        "$c: off, no push and no mantle (the old climb: a grip only)"
      ;;
    grip2_off)
      check $(echo "$log" | grep -q "mantled onto" && echo 1 || echo 0) \
        "$c: the old climb, gripping, mantles ($(num "$log" '.*over the top at \([0-9.]*\) s.*') s)"
      ;;
    high_on)
      check $(! echo "$log" | grep -q "hand pushes at" && [ "$done" -ge 1 ] && echo 1 || echo 0) "$c: a top over the eyes takes no push"
      ;;
    water_on)
      check $(echo "$log" | grep -q "climbed out by hand" && echo 1 || echo 0) "$c: the hand pushed down on the pool's edge climbs out"
      ;;
    water_off)
      check $(! echo "$log" | grep -q "climbed out by hand" && [ "$done" -ge 1 ] && echo 1 || echo 0) "$c: off, no grip, no climb out"
      ;;
  esac
done
if [ -n "${fz_on:-}" ] && [ -n "${fz_off:-}" ]; then
  check $(awk -v a="$fz_on" -v b="$fz_off" -v x="$ap_on" -v y="$ap_off" 'BEGIN{exit !(a > b && x > y + 5 && b <= 150)}' && echo 1 || echo 0) \
    "fling: on flings faster up ($fz_on vs $fz_off units/s; off within the old 150) and higher ($ap_on vs $ap_off units)"
fi
verdict
exit $fail
