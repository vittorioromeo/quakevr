#!/usr/bin/env bash
# menu_quick_test.sh [agent] -- vr_menu_quick_test (vr_menu_instances.inc; archive/ROUND26.md, "menuquick") in the headset (the
# mock) and on a flat screen (-flatscreenmode): the main menu's rows (Play Tutorial, Go to Hub, Advanced Settings; VR
# Calibration only with VR on), the corner's buttons named as the menu rows that open the same (Console only with VR
# on), a long page's scrollbar 8 wide, inside its track (clear of the status box), lit hovered and dragged.
# Each run ends on the test's verdict line (-QuitOn). Prints "menu_quick_test: N passed, M failed".
AGENT=${1:-questi}
source "$(dirname "$0")/qvrtest.sh"
HERE=$(dirname "$0"); mkdir -p "$HERE/scratch"
F='^menu_quick: '
Q='^menu_quick: [0-9]+ passed'
for mode in vr flat; do
  log=$HERE/scratch/menu_quick_$mode.log
  args=$([ $mode = flat ] && echo "-ExtraArgs -flatscreenmode" || echo "")
  bash $KIT/run.sh $AGENT $args -Script "wait5;vr_menu_quick_test" -Filter "$F" -QuitOn "$Q" -Timeout 120 > "$log" 2>&1
  grep -a "^menu_quick: FAIL" "$log" | sed "s/^/  $mode: /"
  line=$(grep -a "^menu_quick: [0-9]* passed" "$log" | tail -1 | tr -d '\r')
  echo "  $mode: ${line:-no verdict (timed out?)}"
  check $(echo "$line" | grep -q " 0 failed" && echo 1 || echo 0) "$mode: vr_menu_quick_test all passed (${line:-none})"
done
verdict; exit $fail
