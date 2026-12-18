#!/usr/bin/env bash
# fluidflow_test.sh <agent>: a flood's flow shows (vr_geomod_water.cpp Flow, vr_geomod_water_client.cpp flowEffects;
# vrliquidtest's bays, docs/vr-port/LIQUID_PROPAGATION_HANDOFF.md). Each scene a blast, then `flowwatch` every frame:
#   breach -- bay 1's wall blasted between its pool and the dry room: a flow pours out of the hole (its sheet and rush)
#             from the breach on into the room, easing as the levels meet, ending when they settle, nothing left after,
#             the rush under its cap (flowRateTotal a second)
#   drain  -- bay 3's floating pool's floor blasted from under it: its waterfall and rush from the hole, the same
#   lava   -- lava poured on bay 3's raised floor's edge: the pour's fall and rush, the same
set -u
agent=$1
QT_NAME=fluidflow
source "$(dirname "$0")/qvrtest.sh"
log="$TREE/scratch/fluidflow"
mkdir -p "$log"
T=vr_geomodwater_test
scene() {
    local file=$1 script=$2
    bash "$KIT/run.sh" "$agent" -Script "vr_geomod 1;map vrliquidtest;wait15;god;notarget;$script;wait3;toggleconsole;quit" \
        -Filter "geomodwater|exit=|TIMEOUT|ERROR" -Timeout 300 > "$log/$file.log" 2>&1
}
verdicts() { # every phase's verdict line in the scene's log passed, and there are at least $2
    local n bad
    n=$(grep -acE "^geomodwater_[a-z]+: [0-9]+ passed, [0-9]+ failed" "$log/$1.log")
    bad=$(grep -acE "^geomodwater_[a-z]+: [0-9]+ passed, [1-9][0-9]* failed" "$log/$1.log")
    grep -aq '^exit=0' "$log/$1.log" && [ "$n" -ge "$2" ] && [ "$bad" -eq 0 ] && echo 1 || echo 0
}
scene breach "$T carve -952 512 48 1 0 0;$T flowwatch -952 512 48 900 flow 64"
check "$(verdicts breach 2)" "bay 1's wall breach: a flow from the hole into the room, easing, ending, nothing left"
scene drain "$T carve 232 496 128 0 0 -1;$T flowwatch 232 496 128 900 fall 64"
check "$(verdicts drain 2)" "bay 3's floor drain: a waterfall and its rush from the hole, ending, nothing left"
verdict
