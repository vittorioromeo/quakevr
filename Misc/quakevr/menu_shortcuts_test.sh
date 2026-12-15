#!/usr/bin/env bash
# Run only against the kit's disposable game profile, never a player's folder.
set -eu
agent=$1
QT_NAME=menu_shortcuts
source "$(dirname "$0")/qvrtest.sh"
log="$TREE/scratch/menu-shortcuts"
mkdir -p "$log"
run_menu() {
    local file=$1 script=$2
    shift 2
    bash "$KIT/run.sh" "$agent" "$@" -Script "wait30;$script;wait3;toggleconsole;quit" -Timeout 90 > "$log/$file.log" 2>&1
    grep -aq '^exit=0' "$log/$file.log"
    if grep -aE 'menu expect: FAIL|Host_Error|ENGINE ERROR' "$log/$file.log"; then exit 1; fi
}
# Contrast is on the same row in both modes. Exercise the pointer and the controller toggle independently.
for mode in flat vr; do
    args=()
    var=vr_contrast
    click="vr_mock_laser 195 -17;wait5;vr_mock_button main trigger 1;wait5;vr_mock_button main trigger 0;wait5;vr_mock_laser off"
    if [ "$mode" = flat ]; then
        args=(-ExtraArgs -flatscreenmode)
        var=contrast
        click="vr_mock_mouse 195 -20 click"
    fi
    page="menu_vr title Options - Display and Graphics;wait10"
    run_menu "$mode" "$page;menu_vr shortcuts;echo before_end;$click;wait3;menu_vr shortcuts;echo click_end;vr_mock_key LSHOULDER down;vr_mock_key XBUTTON;vr_mock_key LSHOULDER up;wait3;menu_vr shortcuts reload;echo toggle_end;vr_mock_key rightarrow;wait3;menu_vr title Recently Changed;wait5;menu_vr pos;menu_vr shortcuts;vr_mock_key del;wait3;$var" "${args[@]}"
    file="$log/$mode.log"
    # If already pinned, the click removes it and LB+X restores it. Otherwise the reverse.
    awk -v key="$var" -F'|' 'BEGIN{s=0} /^before_end/{s=1} /^click_end/{s=2} /^toggle_end/{s=3}
        $1=="MPIN" && $2==key {pins[s]++}
        END{exit !(pins[0]+pins[1]==1 && pins[2]==pins[0])}' "$file"
    grep -aEq '^menu_vr pos: page .*"Recently Changed".*"Contrast"' "$file"
    grep -aFq "MEDIT|$var|Options - Display and Graphics" "$file"
    grep -aF "\"$var\" is " "$file" | grep -q '(default)'
    check 1 "$mode pointer, controller, persistence and recent edit"
done
run_menu search "menu_vr;wait5;vr_mock_key ctrl down;vr_mock_key f;vr_mock_key ctrl up;wait3;menu_vr expect Search;vr_menu_search -open gamma;wait3;vr_mock_key mouse2;wait3;menu_vr expect Search;vr_menu_search destruction;vr_menu_search smooth turning;vr_menu_search resolution;vr_menu_search grass;vr_menu_search brightness" -ExtraArgs -flatscreenmode
grep -aq 'vr_menu_search -open "gamma": Gamma' "$log/search.log"
test "$(grep -ac 'menu expect: PASS Search' "$log/search.log")" -eq 2
awk '
/^vr_menu_search "/ {q=$0}
/^ *1 [0-9.]+ Destructible World/ && q ~ /"destruction"/ {d=1}
/^ *1 [0-9.]+ Turning Mode/ && q ~ /"smooth turning"/ {t=1}
/^ *1 [0-9.]+ Render Scale/ && q ~ /"resolution"/ {r=1}
/^ *1 [0-9.]+ Grass / && q ~ /"grass"/ {g=1}
/^ *[12] [0-9.]+ Gamma / && q ~ /"brightness"/ {b=1}
END {exit !(d && t && r && g && b)}' "$log/search.log"
check 1 "Ctrl+F, search ranking and Back"
verdict
