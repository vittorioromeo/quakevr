#!/bin/bash
# forcegrab_aim_test.sh -- the force grab's aim on vrtutorial's shelf kit (forcegrab3, 2026-12-17; vr_fgaim_test.cpp):
# vr_pickup_test 26 (scripted hand poses: pointing, an open palm facing it, facing away, gripped, 19 degrees off, the
# shelf between; room 5's floor in reach at 200 and 260 units) and 27 (live: the mock's main hand held up open, palm to
# the kit, fingers up; the trigger and a flick back pull the kit to the hand; a screenshot halfway).
# Then 26 on a flat screen: the view's aim, its cone and distance by the player's leniency.
#   bash Misc/quakevr/forcegrab_aim_test.sh [agent] [-Out x.png]
# Ends on its verdict line "forcegrab_aim: N passed, M failed".
# (The waits: the map's first frames (wait15, then god); one frame between the two cases, each read from the cvar.)
AGENT=${1:-${AGENT:-mp}}
shift
source "$(dirname "$0")/qvrtest.sh"
F='^fgaim|ENGINE CRASH|Host_Error|SCREENSHOT|Wrote'
S='map vrtutorial;wait15;god;vr_pickup_test 26;wait2;vr_pickup_test 27'
log=$(bash "$KIT/run.sh" "$AGENT" -Timeout 300 -QuitOn "fgaim live: [0-9]+ passed" -Script "$S" -Filter "$F" "$@" 2>&1 | grep -aE "$F")
echo "$log"
expect_verdict "$log" "fgaim" "the force grab's aim from scripted hand poses (vr_pickup_test 26)"
expect_verdict "$log" "fgaim live" "the open palm's grab of the shelf kit, live (vr_pickup_test 27)"
flat=$(bash "$KIT/run.sh" "$AGENT" -Timeout 300 -ExtraArgs "-flatscreenmode" -QuitOn "fgaim: [0-9]+ passed" \
    -Script 'map vrtutorial;wait15;god;vr_pickup_test 26' -Filter "$F" 2>&1 | grep -aE "$F")
echo "$flat"
expect_verdict "$flat" "fgaim" "the flat screen's aim, by the leniency (vr_pickup_test 26)"
verdict; exit $fail
