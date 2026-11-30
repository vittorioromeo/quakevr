#!/bin/bash
# rvinterrupt_test.sh <agent> [empty|part|all] -- flat-screen play: the heavy revolver's procedural reload cut short by a
# shot at N points (rvreload, his words 2026-12-01: "Interrupting the flatscreen revolver reload by firing seems to
# sometimes leave it in an inconsistent state where the ammo counter says 0 but there are rounds loaded that I can fire").
# Each cycle: the revolver reloaded full (R), fired 6 times (empty: it swings out and drops its shells by itself) or 2
# (part), R, a shot N frames into the reload, settled (the cylinder home: the server's 1 s close or the end's flick), the
# HUD's clip read (vr_flathud_report), then 7 trigger pulls. The check: the counter (the clip) equals the rounds that fire
# before the first click (vr_debug_shots' "fired" lines before a click, a dry click or the fired-empty swing-out): the
# cylinder swings home with its live rounds lined up behind the hammer (QC/C++ VR_Revolver_LineUp, vr_revolver.cpp).
# Points (fixed frames, vr_fixed_frames 1: the same every run): empty 12 (swung out, before the eject), 55 (the first pair
# in the hand), 70, 85 (1 pair in), 115, 130 (2 pairs in), 170 (just after the full reload closed); part 8 (before its
# 2 spent are out), 30 (after), 60 (a pair in the hand). Each run ends on its own end line (-QuitOn); the verdict
# `rvinterrupt: N passed, M failed`; exits 1 on a failure.
AGENT=${1:?agent}
MODE=${2:-all}
source "$(dirname "$0")/../qvrtest.sh"
S=C:/OHWorkspace/qvr-agents/$AGENT/scratch/rvinterrupt
mkdir -p "$S"
HERE=$(cd "$(dirname "$0")" && pwd -W)
BASE="vr_flat_holsters 0; map vrtesthall; god; notarget; developer 1; vr_debug_shots 1; vr_reload_debug 1; vr_flat_proc_reload_debug 1; vr_flat_autoreload 0; vr_flat_proc_reload 1; wait5; setpos 0 300 25 0 90 0; wait5; vr_test_give_wid 31; impulse 149; give s 100; wait80"
SHOT="+attack; wait5; -attack; wait90"
R="vr_mock_key r down; wait2; vr_mock_key r up"
sweep() { # <tag> <shots fired before R> <N...>: one run, a cycle per N
    local tag=$1 fired=$2; shift 2
    local script="$BASE" n i
    for n in "$@"; do
        script="$script; echo rvint: cycle $n; give s 100; $R; wait700"
        for i in $(seq "$fired"); do script="$script; $SHOT"; done
        script="$script; wait30; $R; wait$n; +attack; wait3; -attack; wait200; vr_flathud_report; echo rvint: pulls"
        for i in 1 2 3 4 5 6 7; do script="$script; $SHOT"; done
    done
    bash $KIT/run.sh $AGENT -ExtraArgs -flatscreenmode -Script "$script; echo rvint: end; wait600; echo rvint: $tag timed out; toggleconsole; quit" \
        -QuitOn "^rvint: end|^rvint: $tag timed out" -Timeout 600 \
        -Filter "^flathud: right|^revolver:|^flat proc reload|^rvint|swung|dry click|shells out|lined up" > "$S/$tag.log" 2>&1
    python "$HERE/rvinterrupt_check.py" "$S/$tag.log" "$tag"
}
out=""
[ "$MODE" = empty ] || [ "$MODE" = all ] && out="$out$(sweep empty 6 12 55 70 85 115 130 170)"$'\n'
[ "$MODE" = part ] || [ "$MODE" = all ] && out="$out$(sweep part 2 8 30 60)"$'\n'
while IFS= read -r line; do
    case "$line" in
        PASS*) check 1 "${line#PASS }" ;;
        FAIL*) check 0 "${line#FAIL }" ;;
    esac
done <<<"$out"
verdict
exit $fail
