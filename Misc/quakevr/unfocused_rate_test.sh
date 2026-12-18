#!/bin/bash
# unfocused_rate_test.sh <agent> [part...] -- Window Frame Rate When Not Focused (vr_window_unfocused_rate; vr_main.cpp
# VR_SkipSwap, vr_mirrorcap.cpp, cl_main.c CL_IdleWindow): the desktop window's presents and the frames, focused and not
# (vr_debug_window_unfocused), measured by vr_debug_clock. In real time (-RealTime): what it measures is a throttle by
# the wall clock. In VR the mock headset's frames are paced as a 72 Hz headset's (vr_mock_pace), a present each frame
# (vr_mirror_hz 0, the hardest case) unless said. The parts (default: all):
#   sim    vr_mirrorcap_test: the rule on a simulated clock: exactly how many frames a cap holds, at 72, 90 and 120 Hz;
#          slow swaps and a slow GPU that are no cap
#   rule   automatic (the default): unfocused as focused, at vr_mirror_hz 0 and 30; a config with the old default's 0 is
#          automatic; Same as When Focused; Always Reduced: 4 a second; the setting written to a config and read back
#   swap   the driver's cap acted out in the swap (vr_debug_mirror_bgcap) at 10, 30 and 60 Hz: found after 3 held
#          presents, the headset's frames on time from then on, the presents just under the cap; back at the full rate
#          once the cap is gone; and under Same as When Focused the headset is held (the cap acted out is a real one)
#   end    the same, the wait in the next frame's end call (the driver on its own thread: what the 2026-10-16 log showed)
#   hitch  slow swaps that are no cap: one, three alike, and a runtime whose end call always takes 5 ms
#   flat   the flat screen: 16 ms more sleep a frame unfocused (automatic), none with Same
# Another job on the PC makes frames and swaps late (a build: swaps of 300 ms with no cap at all), so whether the cap
# still holds the headset is judged by the waits the acted-out cap itself made (exact; 'same30' shows that it counts),
# not by the frames' mean or median, which are printed.
## exits 1 on a failure. Writes quakevr/cfgtest_unfocused*.cfg (git-ignored).
AGENT=${1:?worktree name}
shift
PARTS=${*:-sim rule swap end hitch flat}
source "$(dirname "$0")/qvrtest.sh"

# holds <what> <awk condition>: a check that the numbers satisfy it
holds() { check $(awk "BEGIN { print ($2) ? 1 : 0 }") "$1 ($2)"; }

# clock <label> <waits>: the script's measure of so many waits (72 a second), its row named
clock() { echo "vr_debug_clock;wait$2;echo row $1;vr_debug_clock;"; }

# play <extra args> <script>: OUT (one line: run.sh wraps long ones), and R[label,field] from its rows
declare -A R
play() {
    OUT=$(bash "$KIT/run.sh" "$AGENT" -RealTime -ExtraArgs "$1" \
        -Script "$2 echo unfocused_rate done;toggleconsole;quit" \
        -Filter "^row |^vr_debug_clock:.*since|driver cap|vr_window_unfocused_rate\"? is|GPU driver holds|CRASH|Host_Error" \
        -QuitOn "^unfocused_rate done" -Timeout 240 2>&1 | tr -d '\r\n')
    local label frames ms presents swapmax state hz held longest found trials probes median waits waited
    while read -r label frames ms presents swapmax state hz held longest found trials probes median waits waited; do
        R[$label,frames]=$frames; R[$label,ms]=$ms; R[$label,presents]=$presents; R[$label,swapmax]=$swapmax
        R[$label,state]=$state; R[$label,hz]=$hz; R[$label,held]=$held; R[$label,longest]=$longest
        R[$label,found]=$found; R[$label,trials]=$trials; R[$label,probes]=$probes
        R[$label,median]=$median; R[$label,waits]=$waits; R[$label,waited]=$waited
        R[$label,fps]=$(awk "BEGIN { print $presents * 1000 / ($frames * $ms) }")
        echo "row $label: $frames frames of $ms ms (median $median), ${R[$label,fps]} presents/s, swap max $swapmax; cap $state $hz Hz, $held held (longest $longest), found in $found ms, $trials trials, $probes probes; acted out $waits waits, $waited ms so far"
    done < <(echo "$OUT" | python "$(dirname "$0")/unfocused_rate_rows.py" | tr -d '\r')
}

START="vr_mock_refresh 72;vr_mock_pace 1;vr_mirror_hz 0;vr_window_unfocused_rate 0;map start;wait60;god;"
lose="vr_debug_window_unfocused 1;"
gain="vr_debug_window_unfocused 0;"

for part in $PARTS; do
    case $part in
    sim)
        SIM=$(bash "$KIT/run.sh" "$AGENT" -Filter "^mirrorcap_test" -QuitOn "^mirrorcap_test: [0-9]+ passed" -Script "vr_mirrorcap_test;toggleconsole;quit" 2>&1 | tr -d '\r')
        grep -E "FAIL" <<<"$SIM"
        expect_verdict "$SIM" mirrorcap_test "the rule on a simulated clock"
        ;;
    rule)
        printf 'vr_cfg_version 231\nvr_window_unfocused_rate "0"\n' >"$TREE/quakevr/cfgtest_unfocused_old.cfg"
        play "" "$START${gain}wait10;$(clock focused 216)${lose}wait10;$(clock auto 216)vr_mirror_hz 30;wait10;$(clock auto30 216)vr_mirror_hz 0;vr_window_unfocused_rate 2;wait10;$(clock reduced 216)writeconfig cfgtest_unfocused;exec cfgtest_unfocused_old.cfg;wait10;$(clock oldcfg 144)vr_window_unfocused_rate 1;wait10;$(clock same 144)vr_window_unfocused_rate 0;exec cfgtest_unfocused.cfg;vr_window_unfocused_rate;"
        holds "rule: six measures" "${R[focused,frames]:-0} > 0 && ${R[auto,frames]:-0} > 0 && ${R[auto30,frames]:-0} > 0 && ${R[reduced,frames]:-0} > 0 && ${R[oldcfg,frames]:-0} > 0 && ${R[same,frames]:-0} > 0"
        [ -n "${R[same,fps]}" ] || continue
        holds "focused: a present each of the headset's frames" "${R[focused,presents]} >= 0.97 * ${R[focused,frames]} && ${R[focused,median]} <= 16"
        holds "unfocused, automatic: the focused window's presents a second" "${R[auto,presents]} >= 0.9 * ${R[auto,frames]}"
        holds "unfocused, automatic: the headset's pace as focused" "${R[auto,median]} <= 1.1 * ${R[focused,median]}"
        holds "unfocused, automatic, vr_mirror_hz 30: its presents a second" "${R[auto30,presents]} >= 0.28 * ${R[auto30,frames]} && ${R[auto30,fps]} <= 31"
        holds "unfocused, Always Reduced: 4 presents a second" "${R[reduced,fps]} >= 3 && ${R[reduced,fps]} <= 4.8"
        holds "a config with the old default's 0: automatic" "${R[oldcfg,presents]} >= 0.9 * ${R[oldcfg,frames]}"
        holds "unfocused, Same as When Focused: as focused" "${R[same,presents]} >= 0.97 * ${R[same,frames]}"
        check $(grep -qE "vr_window_unfocused_rate\"? *is *\"2" <<<"$OUT" && echo 1 || echo 0) "Always Reduced read back from a config"
        ;;
    swap | end)
        sign=
        [ $part = end ] && sign=-
        s="$START"
        s+="$(clock before 5)"
        for hz in 10 30 60; do
            # (found, probed a second later: both in "find"; "steady" has no probe, the next one a minute off)
            s+="${gain}vr_debug_mirror_bgcap $sign$hz;vr_debug_mirror_probe forget;wait20;$lose$(clock find$hz 144)$(clock steady$hz 144)"
            s+="vr_debug_mirror_bgcap 0;vr_debug_mirror_probe;wait150;$(clock gone$hz 108)"
        done
        s+="vr_window_unfocused_rate 1;vr_debug_mirror_bgcap ${sign}30;wait10;$(clock same30 72)vr_debug_mirror_bgcap 0;"
        play "" "$s"
        last=before
        for hz in 10 30 60; do
            holds "$part, $hz Hz: three measures" "${R[find$hz,frames]:-0} > 0 && ${R[steady$hz,frames]:-0} > 0 && ${R[gone$hz,frames]:-0} > 0"
            [ -n "${R[gone$hz,fps]}" ] || continue
            check $([ "${R[steady$hz,state]}" = found ] && echo 1 || echo 0) "$part, $hz Hz: the cap found"
            holds "$part, $hz Hz: its rate" "${R[steady$hz,hz]} >= 0.9 * $hz && ${R[steady$hz,hz]} <= 1.1 * $hz"
            n=$((R[find$hz,waits] - R[$last,waits]))
            holds "$part, $hz Hz: the acted-out cap made presents wait" "$n >= 3"
            holds "$part, $hz Hz: found within a second (exactly: sim)" "${R[steady$hz,found]} > 0 && ${R[steady$hz,found]} <= 1000"
            holds "$part, $hz Hz: then it holds none of the headset's frames" "${R[steady$hz,waits]} <= ${R[find$hz,waits]} + 1"
            holds "$part, $hz Hz: presents just under the cap" "${R[steady$hz,fps]} <= $hz && ${R[steady$hz,presents]} >= 0.4 * $hz * ${R[steady$hz,frames]} * ${R[steady$hz,median]} / 1000"
            holds "$part, $hz Hz gone: a present each frame again" "${R[gone$hz,presents]} >= 0.85 * ${R[gone$hz,frames]}"
            last=gone$hz
        done
        holds "$part: Same as When Focused under a 30 Hz cap: the headset held" "${R[same30,median]:-0} >= 27 && ${R[same30,waits]:-0} >= ${R[gone60,waits]:-0} + 50"
        check $(grep -qE "GPU driver *holds" <<<"$OUT" && echo 1 || echo 0) "$part: the player told (once for each cap: sim)"
        ;;
    hitch)
        play "" "$START${gain}vr_debug_mirror_probe forget;wait20;${lose}wait20;vr_debug_swap_hitch 150 1;$(clock one 72)vr_debug_swap_hitch 40 3;wait150;$(clock three 108)vr_debug_frame_stall_ms 5;wait40;$(clock stall 108)vr_debug_frame_stall_ms 0;"
        holds "hitch: three measures" "${R[one,frames]:-0} > 0 && ${R[three,frames]:-0} > 0 && ${R[stall,frames]:-0} > 0"
        [ -n "${R[stall,fps]}" ] || continue
        holds "one slow swap: no trial, every frame presented" "${R[one,presents]} >= ${R[one,frames]} - 1"
        holds "one slow swap: it was one (150 ms)" "${R[one,longest]} >= 140"
        holds "three alike: every frame presented again two seconds later" "${R[three,presents]} >= 0.9 * ${R[three,frames]}"
        holds "a slow end call: every frame presented but a trial's six" "${R[stall,presents]} >= 0.85 * ${R[stall,frames]}"
        check $([ "${R[stall,state]}" = none ] && echo 1 || echo 0) "a slow end call is no cap"
        check $(grep -q "GPU driver holds" <<<"$OUT" && echo 0 || echo 1) "nothing told to the player"
        ;;
    flat)
        play "-flatscreenmode" "vid_vsync 0;host_maxfps 250;vr_window_unfocused_rate 0;map start;wait60;${gain}wait10;$(clock ffocused 250)${lose}wait10;$(clock fauto 120)vr_window_unfocused_rate 1;wait10;$(clock fsame 250)vr_window_unfocused_rate 0;"
        holds "flat: three measures" "${R[ffocused,frames]:-0} > 0 && ${R[fauto,frames]:-0} > 0 && ${R[fsame,frames]:-0} > 0"
        [ -n "${R[fsame,fps]}" ] || continue
        holds "flat focused: no sleep" "${R[ffocused,ms]} < 12"
        holds "flat unfocused, automatic: 16 ms of sleep a frame" "${R[fauto,ms]} >= 15.5"
        holds "flat unfocused, Same: no sleep" "${R[fsame,ms]} < 12"
        ;;
    *)
        check 0 "no such part: $part"
        ;;
    esac
done
verdict
exit $fail
