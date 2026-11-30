#!/bin/bash
# flush_mantle_test.sh <agent> (ROUND26 "mantle"; his note e1m1_2026-11-30_17-07-52: flush against a ledge's wall, a pull
# straight up must mantle): e1m1's ledge north of the start's courtyard (its lip along y 704, top z 64; the face under it
# at y 712), both hands onto its lip and pulled straight down 0.8 m (the body straight up, not in over the top):
#   flush  the body against the face (setpos 433 695.5): it mantles (pmove::mantleFlushEase: the head needs Mantle
#          Height less 8 over the top)
#   back   the same pull 10 units back from the face (setpos 433 686): the head not high enough, no mantle (he falls)
# Prints the climb lines, PASS/FAIL per case and "flush_mantle_test: N passed, M failed"; each game ends on its own line.
AGENT=${1:?agent}
KIT=${KIT:-C:/OHWorkspace/qvr-kit}
HERE=$(cd "$(dirname "$0")" && pwd -W 2>/dev/null || pwd)
W=C:/OHWorkspace/qvr-agents/$AGENT
D=$W/scratch/climb
mkdir -p "$D"
python -c "import sys; sys.path.insert(0, sys.argv[1]); import climb_plays as c; L, t = c.pullup(1.95, 1.15, -0.69, -0.69, 4.0); c.write(sys.argv[2], L)" "$HERE" "$D/flush_pull.txt"
pass=0; fail=0
for c in flush back; do
  case $c in
    flush) y=695.5;;
    back) y=686;;
  esac
  log=$(bash $KIT/run.sh $AGENT -Script "vr_climb 1;map e1m1;wait30;god;notarget;vr_climb_debug 1;setpos 433 $y 24 0 90 0;noclip;wait40;vr_mock_play $D/flush_pull.txt;wait330;viewpos;echo FLUSH_DONE;toggleconsole;quit" \
    -QuitOn FLUSH_DONE -Timeout 200 -Filter "climb:|Player pos|ENGINE" 2>&1 | grep "climb:\|Player pos\|ENGINE" | grep -v "grunt\|hold search\|eases onto" | tr -d '\r')
  echo "== $c"
  echo "$log"
  ok=0
  case $c in
    flush) echo "$log" | grep -q "mantled onto" && echo "$log" | grep -q "Player pos: ([0-9.-]* [0-9.-]* 8[6-9]" && ok=1;;
    back)  echo "$log" | grep -q "hand holds" && ! echo "$log" | grep -q "mantle from" && ok=1;;
  esac
  if [ $ok = 1 ]; then echo "PASS $c"; pass=$((pass + 1)); else echo "FAIL $c"; fail=$((fail + 1)); fi
done
echo "flush_mantle_test: $pass passed, $fail failed"
[ $fail = 0 ]
