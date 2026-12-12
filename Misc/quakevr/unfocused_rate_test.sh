#!/bin/bash
# unfocused_rate_test.sh <agent> -- Window Frame Rate When Not Focused (vr_window_unfocused_rate; vr_main.cpp
# VR_SkipSwap, main_sdl.c): the desktop window's presents and the frames, focused and not (vr_debug_window_unfocused),
# in VR (the mock headset, a few ms a frame) and on a flat screen (host_maxfps 250), measured by vr_debug_clock. In real
# time (-RealTime): what it measures is a throttle by the wall clock. And the setting written to a config and read back.
#   VR:   vr_mirror_hz 30 (Window Frame Rate's rule): focused: at most 30 presents a second; unfocused, Reduced: 4 a
#         second; Same: as when focused.
#         The headset's frames keep their pace in all three.
#   flat: focused: near 4 ms a frame; unfocused, Reduced: 16 ms more sleep a frame; Same: as when focused.
# The bounds are wide (another job may be running). Ends on the verdict line "unfocused_rate_test: N passed, M failed";
# exits 1 on a failure. Writes quakevr/cfgtest_unfocused.cfg (git-ignored).
AGENT=${1:?worktree name}
KIT=${KIT:-C:/OHWorkspace/qvr-kit}
PASS=0
FAIL=0

# check <what> <awk condition>
check() {
    if awk "BEGIN { exit !($2) }"; then
        PASS=$((PASS + 1)); echo "PASS $1 ($2)"
    else
        FAIL=$((FAIL + 1)); echo "FAIL $1 ($2)"
    fi
}

# measure <frames> <extra args> <script before>: FRAMES, PERIOD (ms) and PRESENTS of focused, Reduced, Same, in arrays
measure() {
    local n=$1 args=$2 before=$3 clock
    clock="wait10;vr_debug_clock;wait$n;vr_debug_clock"
    OUT=$(bash "$KIT/run.sh" "$AGENT" -RealTime -ExtraArgs "$args" \
        -Script "$before;map start;wait60;vr_window_unfocused_rate 0;vr_debug_window_unfocused 0;$clock;vr_debug_window_unfocused 1;$clock;vr_window_unfocused_rate 1;$clock;writeconfig cfgtest_unfocused;vr_window_unfocused_rate 0;exec cfgtest_unfocused.cfg;vr_window_unfocused_rate;echo unfocused_rate done;toggleconsole;quit" \
        -Filter "^vr_debug_clock:.*since|vr_window_unfocused_rate\"? is|CRASH|Host_Error" -QuitOn "^unfocused_rate done" -Timeout 180 2>&1 | tr -d '\r\n')
    # (one line: run.sh wraps long ones). Every second measure is the settling between two (wait10).
    mapfile -t ROWS < <(echo "$OUT" | grep -oE "[0-9]+ frames since, period +[0-9.]+ ms \(VR (on|off), window +(un)?focused\); +[0-9]+ +presents" \
        | awk '{ if ($1 >= '"$n"') print $1, $5, $8, $10, $11 }')
    printf '%s\n' "${ROWS[@]}"
}

# field <row> <column>
field() { echo "${ROWS[$1]}" | awk -v c="$2" '{ gsub(/[(),;]/, "", $c); print $c + 0 }'; }

measure 288 "" "vr_mirror_hz 30"
echo "VR rows (frames, ms a frame, VR, window, presents): ${#ROWS[@]}"
check "VR: three measures" "${#ROWS[@]} == 3"
if [ ${#ROWS[@]} = 3 ]; then
    persec() { awk "BEGIN { print $(field "$1" 5) * 1000 / ($(field "$1" 1) * $(field "$1" 2)) }"; }
    check "VR focused: vr_mirror_hz 30's presents a second" "$(persec 0) >= 18 && $(persec 0) <= 31"
    secs=$(awk "BEGIN { print $(field 1 1) * $(field 1 2) / 1000 }")
    check "VR unfocused, Reduced: 4 presents a second" "$(field 1 5) >= 3 * $secs && $(field 1 5) <= 4 * $secs + 1.5"
    check "VR unfocused, Same: the focused window's presents a second" "$(persec 2) >= 0.85 * $(persec 0) && $(persec 2) <= 1.15 * $(persec 0)"
    check "VR unfocused, Reduced: the headset's pace as focused" "$(field 1 2) <= 1.5 * $(field 0 2)"
    check "VR unfocused, Same: the headset's pace as focused" "$(field 2 2) <= 1.5 * $(field 0 2)"
fi
echo "$OUT" | grep -qE "vr_window_unfocused_rate\"? is \"1"
check "VR: the setting read back from a config" "$? == 0"

measure 250 "-flatscreenmode" "vid_vsync 0;host_maxfps 250"
echo "flat rows: ${#ROWS[@]}"
check "flat: three measures" "${#ROWS[@]} == 3"
if [ ${#ROWS[@]} = 3 ]; then
    check "flat focused: no sleep" "$(field 0 2) < 12"
    check "flat unfocused, Reduced: 16 ms of sleep a frame" "$(field 1 2) >= 15.5"
    check "flat unfocused, Same: no sleep" "$(field 2 2) < 12"
fi
echo "unfocused_rate_test: $PASS passed, $FAIL failed"
[ "$FAIL" = 0 ]
