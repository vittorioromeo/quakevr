#!/usr/bin/env bash
# menu_colourpop_test.sh [agent] -- vr_menu_colourpop_test (Quake/vr/vr_menu_colourpop_test.inc; archive/ROUND26.md, "colorpop")
# in the headset (the mock: the pointer is the laser and its trigger) and on a flat screen (-flatscreenmode: the mouse):
# the colour pop-up opened from the colour rows (colorrow: one row a colour, its text the values) Glove Colour (keys),
# Player Effects Colour (the pointer), Crosshair Colour (the gamepad) and Search's Glove Colour result; OK keeps, Cancel
# puts back. Headless, no map; each run ends on its verdict line (-QuitOn).
# Prints "menu_colourpop_test: <mode>: N passed, M failed".
AGENT=${1:-mp}
source "$(dirname "$0")/qvrtest.sh"
HERE=$(dirname "$0"); mkdir -p "$HERE/scratch"
F='^menu_colourpop: |rror|CRASH'
Q='^menu_colourpop: [0-9]+ passed'
for mode in vr flat; do
  log=$HERE/scratch/menu_colourpop_$mode.log
  args=$([ $mode = flat ] && echo "-ExtraArgs -flatscreenmode" || echo "")
  bash $KIT/run.sh $AGENT $args -Script "wait5;vr_menu_colourpop_test" -Filter "$F" -QuitOn "$Q" -Timeout 120 > "$log" 2>&1
  grep -a "^menu_colourpop: FAIL" "$log" | sed "s/^/  $mode: /"
  line=$(grep -a "^menu_colourpop: [0-9]* passed" "$log" | tail -1 | tr -d '\r')
  echo "menu_colourpop_test: $mode: ${line:-no verdict (timed out?)}"
  check $(echo "$line" | grep -q " 0 failed" && echo 1 || echo 0) "$mode: vr_menu_colourpop_test all passed (${line:-none})"
done
