#!/bin/bash
# spectator_third_test.sh <agent> -- the spectator camera in third person and the menus' preview with its quick buttons
# (vr_window.cpp placeThird, vr_menuui.cpp placePreview; ROUND26 "specthird"; his note vrtesthall_2026-12-05_02-56-57).
# The mock headset in vrtesthall, the window on the spectator camera (vr_window_view 2):
# - vr_spectator_third 0: the camera at the head (as before); 1: behind and over the shoulder, as far out as the
#   settings ask in the open, never in a wall, its own field of view; 300 units back: never in a wall (pulled in where
#   the hall's wall is nearer);
# - the main menu: no room beside the bindings reminder, so the preview takes its place and the reminder is not shown
#   (Vittorio, 2026-12-18: "Fine as it is now"): the preview inside the reminder's box, larger than the switch's width,
#   the four quick buttons over it (above its frame, in its column); each pressed with the laser changes its setting
#   (3rd Person, FOV, HUD, Clean);
# - Graphics > Recording: the same there.
# Pictures: scratch/specthird/window_third.png (the window in third person), eye_main.png, eye_recording.png (the
# headset's left eye with the menus). Ends "spectator_third: N passed, M failed".
AGENT=${1:?agent}
QT_NAME=spectator_third
source "$(dirname "$0")/qvrtest.sh"
S=C:/OHWorkspace/qvr-agents/$AGENT/scratch/specthird
mkdir -p "$S"
PRESS="vr_mock_button main trigger 1; wait3; vr_mock_button main trigger 0; wait5"
SCRIPT="developer 1; map vrtesthall; wait30; vr_window_view 2; vr_spectator_third 0; vr_recording_clean 0; vr_window_hud_spectator 0; vr_spectator_fov 130; wait10; echo st_off; vr_spectator_third_report"
SCRIPT="$SCRIPT; vr_spectator_third 1; wait20; echo st_on; vr_spectator_third_report; screenshot"
SCRIPT="$SCRIPT; vr_spectator_third_dist 300; wait40; echo st_far; vr_spectator_third_report; vr_spectator_third_dist 72"
SCRIPT="$SCRIPT; togglemenu; wait30; echo st_main; vr_spectator_preview_report; vr_eyeshot 3; wait5"
SCRIPT="$SCRIPT; vr_mock_laser spec0; wait5; $PRESS; echo st_p0; vr_spectator_preview_report"
SCRIPT="$SCRIPT; vr_mock_laser spec1; wait5; $PRESS; echo st_p1; vr_spectator_preview_report"
SCRIPT="$SCRIPT; vr_mock_laser spec2; wait5; $PRESS; echo st_p2; vr_spectator_preview_report"
SCRIPT="$SCRIPT; vr_mock_laser spec3; wait5; $PRESS; echo st_p3; vr_spectator_preview_report"
SCRIPT="$SCRIPT; vr_recording_clean 0; vr_window_hud_spectator 0; vr_spectator_third 0"
SCRIPT="$SCRIPT; vr_mock_laser recording; wait5; $PRESS; wait30; echo st_rec; vr_spectator_preview_report; vr_eyeshot 3; wait5"
SCRIPT="$SCRIPT; vr_mock_laser off; echo st_end; toggleconsole; quit"
bash $KIT/run.sh $AGENT -Script "$SCRIPT" -QuitOn "^st_end" -Timeout 180 -Out "$S/window_third.png" \
    -Filter "^(st_|spectator |Wrote eyeshots)|rror" > "$S/run.log" 2>&1
part() { sed -n "/^$1/,/^$2/p" "$S/run.log"; }
OFF=$(part st_off st_on); ON=$(part st_on st_far); FAR=$(part st_far st_main); MAIN=$(part st_main st_p0)
P0=$(part st_p0 st_p1); P1=$(part st_p1 st_p2); P2=$(part st_p2 st_p3); P3=$(part st_p3 st_rec); REC=$(part st_rec st_end)
num() { grep -oE "$2" <<<"$1" | head -1 | grep -oE -- '-?[0-9]+(\.[0-9]+)?' | head -1; }
off() { num "$1" 'off the head [0-9.]+'; }
check $(grep -q '^spectator third: off,' <<<"$OFF" && awk -v d="$(off "$OFF")" 'BEGIN { print (d != "" && d < 2) ? 1 : 0 }' || echo 0) "off: the camera at the head ($(off "$OFF") u)"
# (72 back, 10 up, 16 aside: 75 u off the head in the open)
check $(grep -q '^spectator third: on,' <<<"$ON" && grep -qE '^spectator third: off the head .*, out 1\.00, the sweep allows 1\.00, in a wall 0, fov 100\.0' <<<"$ON" && echo 1 || echo 0) "on, in the open: all the way out, not in a wall, its own field of view"
check $(awk -v d="$(off "$ON")" 'BEGIN { print (d > 65 && d < 85) ? 1 : 0 }') "on: as far off the head as the settings ask ($(off "$ON") u)"
check $(grep -q '^spectator third: on,' <<<"$FAR" && grep -qE '^spectator third: .*in a wall 0,' <<<"$FAR" && awk -v d="$(off "$FAR")" 'BEGIN { print (d > 0 && d < 305) ? 1 : 0 }' || echo 0) "300 back: not in a wall ($(off "$FAR") u off the head; $(grep -oE 'the sweep allows [0-9.]+' <<<"$FAR"))"
# The main menu: in the reminder's place, the reminder not shown.
FR=$(grep -oE 'frame -?[0-9.]+ -?[0-9.]+ \.\. -?[0-9.]+ -?[0-9.]+' <<<"$MAIN" | head -1 | grep -oE -- '-?[0-9]+([.][0-9]+)?' | tr '\n' ' ')
BOX=$(grep -oE "reminder the spectator preview's place, box "'-?[0-9.]+ -?[0-9.]+ \.\. -?[0-9.]+ -?[0-9.]+' <<<"$MAIN" | grep -oE -- '-?[0-9]+([.][0-9]+)?' | tr '\n' ' ')
check $(grep -q "^spectator preview: shown, in the reminder's place" <<<"$MAIN" && ! grep -q 'reminder shown' <<<"$MAIN" && echo 1 || echo 0) "main menu: the preview shown in the reminder's place, the reminder not shown"
check $(echo "$FR $BOX" | awk 'NF == 8 { t = 0.11; print ($1 >= $5 - t && $2 >= $6 - t && $3 <= $7 + t && $4 <= $8 + t) ? 1 : 0; exit } { print 0 }') "main menu: the preview inside the reminder's box (frame $FR, box $BOX)"
check $(echo "$FR" | awk 'NF == 4 { print ($3 - $1 > 150) ? 1 : 0; exit } { print 0 }') "main menu: larger than the switch's width (150 menu units)"
BT=$(grep -cE '^spectator preview: button [a-z]+ "[^"]+" (on|off), shown' <<<"$MAIN")
check $([ "$BT" = 4 ] && echo 1 || echo 0) "main menu: four quick buttons shown ($BT)"
ABOVE=$(grep -E '^spectator preview: button [a-z]+ .*, shown' <<<"$MAIN" | grep -oE -- '-?[0-9.]+ -?[0-9.]+ \.\. -?[0-9.]+ -?[0-9.]+$' | grep -oE -- '-?[0-9]+([.][0-9]+)?' | tr '\n' ' ')
check $(echo "$FR | $BOX | $ABOVE" | awk -F'|' '{ split($1, f, " "); split($2, b, " "); n = split($3, a, " "); ok = n == 16; for (i = 1; i + 3 <= n; i += 4) { if (a[i+3] > f[2] + 0.01 || a[i] < b[1] - 0.11 || a[i+2] > b[3] + 0.11) ok = 0 } print ok ? 1 : 0 }') "main menu: the buttons above the preview, in the reminder's column"
# Presses by the laser.
check $(grep -q 'button third "3rd Person" off' <<<"$P0" && grep -q 'spectator quick button third pressed: 3rd Person off' "$S/run.log" && echo 1 || echo 0) "laser on 3rd Person: third person off (was on)"
check $(grep -qE 'button fov "FOV 150" off' <<<"$P1" && echo 1 || echo 0) "laser on FOV: 130 -> 150 ($(grep -oE 'FOV [0-9]+' <<<"$P1" | head -1))"
check $(grep -q 'button hud "HUD" on' <<<"$P2" && echo 1 || echo 0) "laser on HUD: the flat HUD over the camera on"
check $(grep -q 'button clean "Clean" on' <<<"$P3" && echo 1 || echo 0) "laser on Clean: Recording Mode on"
# Graphics > Recording: the reminder steps aside.
check $(grep -qE "^spectator preview: shown, in the reminder's place" <<<"$REC" && grep -q "reminder the spectator preview's place" <<<"$REC" && echo 1 || echo 0) "Recording page: the reminder steps aside, the preview in its place"
BR=$(grep -cE '^spectator preview: button [a-z]+ "[^"]+" (on|off), shown' <<<"$REC")
check $([ "$BR" = 4 ] && echo 1 || echo 0) "Recording page: its quick buttons shown ($BR)"
check $(grep -q "rror" "$S/run.log" && echo 0 || echo 1) "no errors"
# The eyes' pictures (the menus, the left eye), cropped to the menu's lower part.
EYES=$(grep -oE 'eyeshots/[A-Za-z0-9_]+_L\.png' "$S/run.log" | tr '\n' ' ')
py -3 -c "import sys; from PIL import Image
base = 'C:/OHWorkspace/qvr-kit/bases/$AGENT/qbase${QVR_LANE:+.lane$QVR_LANE}/quakevr/'
for src, dst in zip(sys.argv[1].split(), ('eye_main.png', 'eye_recording.png')):
    Image.open(base + src).crop((0, 400, 1024, 800)).resize((768, 300)).save('$S/' + dst)" "$EYES" 2>/dev/null
verdict
exit $fail
