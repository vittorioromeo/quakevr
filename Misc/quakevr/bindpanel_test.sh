#!/bin/bash
# bindpanel_test.sh <agent> -- the bindings reminder panels (vr_bindpanel.cpp; ROUND26 "wheelui", "bindpanel2").
# Flat (-flatscreenmode): its rows and their keys as bound now (the defaults: R reloads, C and CTRL crouch, LMB fires, 1
# and 2 hold the wheel), shown in flat play; the main menu's panel (a screenshot) and its Setup Bindings
# (vr_bindpanel_setup: Options > Controls at the flat keys while no controller screen opens); with a pad the device in
# use (vr_bindpanel_device xboxone / playstation: as if one were connected) the rows are its bound buttons with that pad's
# glyphs (Kenney's Xbox ones; our drawn PlayStation ones), the main menu's too (a second screenshot).
# VR (the mock headset): the weapon wheel's panel for a Quest 3 and an Index: both hands' pictures, every bound button a
# callout with its glyph (quest_*, index_*) and its action (weaponwheel_test.sh checks it is drawn over the open wheel).
# panelfix: twenty-two rows (the hands' number keys, next ammo, attach, the front kick, lie down: minor, in groups;
# flatkick d45e4bcdd added the front kick on MMB); the menus' panel on
# Options too, above the bottom corner's rows (OBS's: the mock), nothing else under Setup Bindings, the keyboard's and
# the pad's ending at the same place.
# Screenshots: scratch/bindpanel/main.png (keyboard, a pad, Options: composed). Ends "bindpanel_test: N passed, M failed".
AGENT=${1:?agent}
QT_NAME=bindpanel_test
source "$(dirname "$0")/qvrtest.sh"
S=C:/OHWorkspace/qvr-agents/$AGENT/scratch/bindpanel
mkdir -p "$S"
SCRIPT="developer 1; map vrtesthall; wait30; vr_bindpanel_report; togglemenu; wait30; screenshot; echo bindpanel_kb; vr_bindpanel_report; vr_bindpanel_setup; wait5; echo bindpanel_setup; vr_bindpanel_report; vr_bindpanel_device xboxone; menu_main; wait30; screenshot; echo bindpanel_pad; vr_bindpanel_report; vr_bindpanel_device playstation; echo bindpanel_ps; vr_bindpanel_report; vr_bindpanel_device auto; menu_options; wait30; screenshot; echo bindpanel_opts; vr_bindpanel_report; vr_obs_mock 1; menu_main; wait60; echo bindpanel_obs; vr_bindpanel_report; vr_obs_mock 0; vr_menu_bind_panel_scale 0.5; wait10; echo bindpanel_small; vr_bindpanel_report; vr_menu_bind_panel_scale 1.5; echo bindpanel_test_end; toggleconsole; quit"
bash $KIT/run.sh $AGENT -ExtraArgs -flatscreenmode -Script "$SCRIPT" -QuitOn "^bindpanel_test_end" -Timeout 120 \
    -Filter "^(bindpanel)" -Out "$S/main.png" > "$S/run.log" 2>&1
L=$(cat "$S/run.log")
has() { grep -qE "$1" <<<"$L" && echo 1 || echo 0; }
# A part of the log, from marker $1 to marker $2.
part() { sed -n "/^$1/,/^$2/p" "$S/run.log"; }
check $(has "^bindpanel: 22 rows, shown 1, menu none, device keyboard") "twenty-two rows, shown in flat play, no menu, the keyboard"
check $(has '^bindpanel: row 0 "Fire" keys "(LMB|CTRL)"') "fire on LMB"
check $(has '^bindpanel: row 2 "Reload" keys "R" ""$') "reload on R (a main row)"
check $(has '^bindpanel: row 3 "Wheel \(hold\)" keys "1" "2"$') "the wheel on 1 and 2"
check $(has '^bindpanel: row 8 "Crouch / slide" keys "C" "CTRL"$') "crouch on C and CTRL (two keys)"
check $(has '^bindpanel: row 1 "Aim / off hand" keys "RMB" ""$') "no gamepad key listed"
# panelfix: the hands' number keys, next ammo, attach / detach, lie down: minor rows in their groups.
check $(has '^bindpanel: row 9 "Cycle L / R" keys "1" "2" minor group Hands$') "cycle: 1 and 2, the Hands group's first (minor)"
check $(has '^bindpanel: row 10 "Holster L / R" keys "4" "5" minor$') "holster: 4 and 5"
check $(has '^bindpanel: row 11 "Drop L / R" keys "6" "7" minor$') "drop: 6 and 7"
check $(has '^bindpanel: row 13 "Next ammo" keys "N" "" minor$') "next ammo on N"
check $(has '^bindpanel: row 14 "Attach / detach" keys "J" "" minor$') "attach / detach on J"
check $(has '^bindpanel: row 15 "Force grab" keys "M4" "" minor group More$') "force grab: the More group's first"
check $(has '^bindpanel: row 18 "Front kick" keys "MMB" "" minor$') "the front kick on MMB (flatkick)"
check $(has '^bindpanel: row 19 "Lie down" keys "X" "" minor$') "lie down on X"
check $(has '^bindpanel: row 20 "Lighter" keys "L" "" minor$') "lighter on L"
check $(has '^bindpanel: row 21 "Flashlight" keys "F" "" minor$') "flashlight on F"
check $(has "^bindpanel: 22 rows, shown 1, menu keys") "Setup Bindings opens Options > Controls"
check $(has "^bindpanel: Setup Bindings: Options > Controls") "Setup Bindings said where it went"
# The menus' panel (panelfix): the main menu, Options too, clear of the bottom corner's rows (OBS's shown: the mock),
# nothing else under Setup Bindings, the keyboard's and the pad's bottom at the same place.
K=$(part bindpanel_kb bindpanel_setup)
O=$(part bindpanel_opts bindpanel_obs)
B=$(part bindpanel_obs bindpanel_small)
SM=$(part bindpanel_small bindpanel_test_end)
P=$(part bindpanel_pad bindpanel_ps)
kb() { grep -qE "$1" <<<"$K" && echo 1 || echo 0; }
check $(kb '^bindpanel: menu panel drawn: 22 rows, .* page main, corner hits 0, obs row 0, clear (-0|[0-9])') "main menu: the keyboard's panel drawn, nothing under Setup Bindings, above the corner's rows"
check $(grep -qE '^bindpanel: menu panel drawn: 22 rows, .* page options, corner hits 0' <<<"$O" && echo 1 || echo 0) "Options: the panel drawn too"
check $(grep -qE '^bindpanel: menu panel drawn: 22 rows, .* page main, corner hits 0, obs row 1, clear (-0|[0-9])' <<<"$B" && echo 1 || echo 0) "OBS's row shown: the panel above it, nothing under Setup Bindings"
kbBottom=$(grep -oE '^bindpanel: menu panel room .* button [-0-9]+ [-0-9]+ \.\. [-0-9]+ [-0-9]+' <<<"$K" | grep -oE '[-0-9]+$' | head -1)
padBottom=$(grep -oE '^bindpanel: menu panel room .* button [-0-9]+ [-0-9]+ \.\. [-0-9]+ [-0-9]+' <<<"$P" | grep -oE '[-0-9]+$' | head -1)
kbLeft=$(grep -oE '^bindpanel: menu panel room .* button [-0-9]+' <<<"$K" | grep -oE '[-0-9]+$' | head -1)
padLeft=$(grep -oE '^bindpanel: menu panel room .* button [-0-9]+' <<<"$P" | grep -oE '[-0-9]+$' | head -1)
check $([ -n "$kbBottom" ] && [ "$kbBottom" = "$padBottom" ] && [ "$kbLeft" = "$padLeft" ] && echo 1 || echo 0) "the keyboard's and the pad's panels in the same bottom left corner (Setup Bindings's left and bottom $kbLeft $kbBottom / $padLeft $padBottom)"
# panelsize: the panel's extent inside its room (left, top, right, bottom), at the main menu (keyboard, OBS's row, a pad)
# and Options (a stretched canvas); the letters larger than before (8 or more on the main menu); two columns when one
# is too tall; vr_menu_bind_panel_scale 0.5 halves the letters' limit.
inside() { # $1 a part: the room line and the extent line
    local r e
    r=$(grep -oE 'menu panel room -?[0-9]+ -?[0-9]+ \.\. -?[0-9]+ -?[0-9]+' <<<"$1" | head -1 | grep -oE -- '-?[0-9]+' | tr '\n' ' ')
    e=$(grep -oE 'menu panel extent -?[0-9]+ -?[0-9]+ \.\. -?[0-9]+ -?[0-9]+' <<<"$1" | head -1 | grep -oE -- '-?[0-9]+' | tr '\n' ' ')
    if [ -n "$r" ] && [ -n "$e" ]; then echo "$r $e" | awk '{ print ($5>=$1-1 && $7<=$3+1 && $6>=$2-1 && $8<=$4+1) ? 1 : 0 }'; else echo 0; fi
}
check $(inside "$K") "main menu (keyboard): the panel inside its room"
check $(inside "$O") "Options (stretched canvas): the panel inside its room"
check $(inside "$B") "main menu with OBS's row: the panel inside its room"
check $(inside "$P") "main menu (a pad): the panel inside its room"
letters() { grep -oE 'menu panel drawn: [0-9]+ rows, letters [0-9.]+' <<<"$1" | grep -oE '[0-9.]+$' | head -1; }
LK=$(letters "$K"); LS=$(letters "$SM")
# (redmenu 2026-12-02: 7.75, was 8: the box is at menulayout3's caps, vr_menu_bindpanel_max_width 220 x _max_height
# 300, and flatkick's twenty-first row gives 7.81 there, one column; a row more or a smaller box fails it again.
# astrapanels 2026-12-20: the twenty-second row gave 7.53; the caps are 228 x 320 now: 8.06, one column. Two columns need
# some 370 across and the main menu leaves 225 left of its labels.)
check $(awk -v a="${LK:-0}" 'BEGIN { print (a >= 7.75) ? 1 : 0 }') "main menu: the main rows' letters large ($LK menu units)"
check $(awk -v a="${LK:-0}" -v b="${LS:-0}" 'BEGIN { print (b > 0 && b < a) ? 1 : 0 }') "vr_menu_bind_panel_scale 0.5: smaller letters ($LS)"
# (menulayout: the room is taller now -- no build label under it -- so one column may give the larger letters: either.)
check $(grep -qE 'menu panel extent .*, columns [12]' <<<"$K" && echo 1 || echo 0) "the keyboard's twenty-two rows: one or two columns, whichever gives the larger letters"
check $(grep -qE 'menu panel extent .*, columns 1' <<<"$P" && echo 1 || echo 0) "a pad's rows: one column"
# A pad (bindpanel2): its part of the log, between bindpanel_pad and bindpanel_ps.
pad() { grep -qE "$1" <<<"$P" && echo 1 || echo 0; }
check $(pad '^bindpanel: row [0-9]+ "[^"]+" keys "RT" "" glyph "xbox_rt"') "an Xbox pad: RT's row with Kenney's Xbox glyph"
check $(pad '^bindpanel: ([4-9]|1[0-9]|2[0-4]) rows, shown [01], menu main, device xboxone, glyphs \1$') "an Xbox pad: its bound buttons as rows, each a glyph"
check $(pad '^bindpanel: menu panel drawn: ([4-9]|1[0-9]|2[0-4]) rows') "the main menu's panel drawn with the pad's rows"
check $(has '^bindpanel: row [0-9]+ "[^"]+" keys "R2" "" glyph "drawn_playstation_rt"') "a PlayStation pad: its own (drawn) glyphs"
# VR: the headset's panel for a Quest 3 and an Index.
SCRIPT="developer 1; map vrtesthall; wait30; vr_bindpanel_device quest3; echo bindpanel_q3; vr_bindpanel_report; vr_bindpanel_device index; echo bindpanel_index; vr_bindpanel_report; vr_bindpanel_device auto; echo bindpanel_test_end; toggleconsole; quit"
bash $KIT/run.sh $AGENT -Script "$SCRIPT" -QuitOn "^bindpanel_test_end" -Timeout 120 -Filter "^(bindpanel)" > "$S/run_vr.log" 2>&1
Q=$(sed -n '/^bindpanel_q3/,/^bindpanel_index/p' "$S/run_vr.log")
I=$(sed -n '/^bindpanel_index/,/^bindpanel_test_end/p' "$S/run_vr.log")
q3() { grep -qE "$1" <<<"$Q" && echo 1 || echo 0; }
ix() { grep -qE "$1" <<<"$I" && echo 1 || echo 0; }
check $(q3 '^bindpanel: headset panel on: quest3, pictures 2, callouts ([0-9]+), glyphs \1;') "Quest 3: both hands' pictures, every callout a glyph"
check $(q3 '^bindpanel: callout [0-9]+ hand 1 "Trigger" glyph "quest_trigger_right" "') "Quest 3: the right trigger's callout, Kenney's Quest glyph"
# (noreloadbtn b9e8ff401 unbound X, the left hand's reload: no callout for it; Y, Previous weapon, is the left face button's.)
check $(q3 '^bindpanel: callout [0-9]+ hand 0 "Y" glyph "quest_button_y" "') "Quest 3: the left hand's Y"
check $(q3 '^bindpanel: callout [0-9]+ hand 0 "X" ' | sed 's/1/x/;s/0/1/;s/x/0/') "Quest 3: no callout for the unbound X"
check $(ix '^bindpanel: headset panel on: index, pictures 2, callouts ([0-9]+), glyphs \1;') "Index: both hands' pictures, every callout a glyph"
check $(ix '^bindpanel: callout [0-9]+ hand 1 "Trigger" glyph "index_rt" "') "Index: the right trigger, Kenney's Index glyph"
check $(grep -q "(missing)" "$S/run_vr.log" && echo 0 || echo 1) "no glyph missing"
verdict
exit $fail
