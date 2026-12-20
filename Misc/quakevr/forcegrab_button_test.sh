#!/bin/bash
# forcegrab_button_test.sh -- the force grab by the grip (vr_forcegrab_button; gripgrab, 2026-12-20; vr_fgaim_test.cpp), on
# vrtutorial's shelf kit: vr_pickup_test 28 (the three buttons' rules from scripted hand states), then live with the mock
# headset, the button 1 (Grip) and 2 (Either): 29 (caught by the grip kept closed), 30 (closed again as it arrives), 31 (a
# kit in the hand's reach gripped instead); and the tutorial's words for each button (vr_msgtokens_test).
#   bash Misc/quakevr/forcegrab_button_test.sh [agent]
# The runs side by side. Ends on its verdict line "forcegrab_button: N passed, M failed".
AGENT=${1:-${AGENT:-mp}}
source "$(dirname "$0")/qvrtest.sh"
F='^fgaim|^fgbutton|^msgtokens|ENGINE CRASH|Host_Error'
OUT=$(mktemp -d)
one() # name, quit-on, script
{
    bash "$KIT/run.sh" "$AGENT" -Timeout 300 -QuitOn "$2" -Script "map vrtutorial;wait15;god;$3" -Filter "$F" > "$OUT/$1" 2>&1
}
LIVE='fgaim live: [0-9]+ passed'
one rules "fgbutton: [0-9]+ passed" "vr_pickup_test 28" &
one words "msgtokens: [0-9]+ passed" "vr_msgtokens_test" &
for b in 1 2; do
    for n in 29 30 31; do
        one "live$b.$n" "$LIVE" "vr_forcegrab_button $b;vr_pickup_test $n" &
    done
done
wait
for f in "$OUT"/*; do echo "== $(basename "$f")"; grep -aE "$F" "$f"; done
expect_verdict "$(cat "$OUT/rules")" "fgbutton" "the three buttons' rules (vr_pickup_test 28)"
expect_verdict "$(cat "$OUT/words")" "msgtokens" "the tutorial's words for each button (vr_msgtokens_test)"
for b in 1 2; do
    expect_verdict "$(cat "$OUT/live$b.29")" "fgaim live" "button $b: pulled by the grip, caught by it kept closed (29)"
    expect_verdict "$(cat "$OUT/live$b.30")" "fgaim live" "button $b: caught by a second squeeze (30)"
    expect_verdict "$(cat "$OUT/live$b.31")" "fgaim live" "button $b: a kit in reach taken instead (31)"
done
verdict; exit $fail
