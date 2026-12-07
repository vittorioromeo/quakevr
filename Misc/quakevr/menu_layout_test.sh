#!/usr/bin/env bash
# menu_layout_test.sh [agent] -- vr_menu_layout_test (vr_menuui.cpp; archive/ROUND26.md, "menulayout") in the headset (the mock)
# and on a flat screen (-flatscreenmode): the sidebar at the panel's left edge with OBS and Recording after Relighting,
# the zoom buttons over the version box, the bindings in their box in the bottom left corner (flat), the logo at the
# right edge, nothing overlapping; the main menu, then Options. Each run ends on the test's verdict line (-QuitOn).
# Prints "menu_layout_test: N passed, M failed".
AGENT=${1:-questi}
source "$(dirname "$0")/qvrtest.sh"
HERE=$(dirname "$0"); mkdir -p "$HERE/scratch"
F='^menu_layout: '
Q='^menu_layout: [0-9]+ passed'
for mode in vr flat; do
  log=$HERE/scratch/menu_layout_$mode.log
  args=$([ $mode = flat ] && echo "-ExtraArgs -flatscreenmode" || echo "")
  bash $KIT/run.sh $AGENT $args -Script "wait5;vr_menu_layout_test" -Filter "$F" -QuitOn "$Q" -Timeout 120 > "$log" 2>&1
  grep -a "^menu_layout: FAIL\|overlaps\|off the panel" "$log" | sed "s/^/  $mode: /"
  line=$(grep -a "^menu_layout: [0-9]* passed" "$log" | tail -1 | tr -d '\r')
  echo "  $mode: ${line:-no verdict (timed out?)}"
  check $(echo "$line" | grep -q " 0 failed" && echo 1 || echo 0) "$mode: vr_menu_layout_test all passed (${line:-none})"
done
verdict; exit $fail
