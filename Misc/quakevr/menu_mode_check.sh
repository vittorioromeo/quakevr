#!/bin/bash
# menu_mode_check.sh <agent> -- menumerge (docs/vr-port/MENUS.md, "Mode tags"): every VR menu row has a mode tag (VR only,
# flat only or both; none left untagged after its page is built), at Menu Detail: Developer (every page's rows), in the
# headset and in flatscreen play; the counts printed. menuvis3: under Hide every page opened shows no row of the other
# mode (MHIDE lines name any), and a submenu of one mode's rows is that mode (MSUB lines). Verdict "menu_mode_check: N
# passed, M failed" for each run.
AGENT=${1:-questi}
source "$(dirname "$0")/qvrtest.sh"
HERE=$(dirname "$0"); mkdir -p "$HERE/scratch"
F='^menu modes:|^menu_mode_check: |^menu_hide_check: |^MHIDE|^MSUB'
Q='^menu_mode_check: [0-9]+ passed'
for mode in vr flat; do
  log=$HERE/scratch/menu_mode_check_$mode.log
  args=$([ $mode = flat ] && echo "-ExtraArgs -flatscreenmode" || echo "")
  bash $KIT/run.sh $AGENT $args -Script "vr_menu_level 2;menu_vr;wait5;menu_vr modes;toggleconsole;quit" -Filter "$F" -QuitOn "$Q" -Timeout 180 > "$log" 2>&1
  grep -a "^menu modes:\|^menu_hide_check: \|^MHIDE\|^menu_mode_check: FAIL" "$log" | sed "s/^/  $mode: /"
  line=$(grep -a "^menu_mode_check: [0-9]* passed" "$log" | tail -1 | tr -d '\r')
  echo "  $mode: ${line:-no verdict (timed out?)}"
done
