#!/bin/bash
# gearanchor_test.sh <agent> -- Equipment Anchor Headset (vr_gear_anchor 1; GitHub #85 item 1, archive/ROUND26.md "holsteranchor"):
# the holsters and pouches keep their place from the headset. Headless VR on e1m1, fast mode: vr_gear_anchor_test still
# (every holster and pouch leant 30 degrees, the hips turned 45, walked 100 units and all three: each one's offset from the
# head in the gear's yaw within 1 unit; the head pitched and rolled about the neck: none moved; Body mode: the hips' turn
# moves them), then a 40 degree glance for 0.3 s (22 frames): the gear turned less than its deadzone (vr_gear_anchor_deadzone,
# 45); then the head kept 90 degrees round for 2 s: the gear faces it. vr_seated_status in Body mode before and after (the
# lines `gearanchor: body ...`: compare them against a build before the branch by hand; this test does not).
# Ends on the engine's verdict line (-QuitOn); prints "gearanchor: N passed, M failed".
AGENT=${1:?agent}
QT_NAME=gearanchor
source "$(dirname "$0")/qvrtest.sh"
S=$TREE/scratch/gearanchor
mkdir -p "$S"
L="$S/run.log"
SC="map e1m1; god; notarget; wait100; vr_seated_status"
SC="$SC; vr_gear_anchor 1; wait3; vr_gear_anchor_test still"
SC="$SC; vr_gear_anchor_test mark; vr_mock_look 0 40; wait22; vr_mock_look 0 0; wait36; vr_gear_anchor_test flick"
SC="$SC; vr_mock_look 0 90; wait144; vr_gear_anchor_test follow 2"
SC="$SC; vr_mock_look 0 0; vr_gear_anchor 0; vr_gear_anchor_test verdict; toggleconsole; quit"
bash $KIT/run.sh $AGENT -Script "$SC" -QuitOn "^vr_gear_anchor_test: [0-9]+ passed" -Timeout 180 \
    -Filter '^vr_gear_anchor_test:|^seated:|ERROR|CRASH' > "$L" 2>&1
grep -a "^vr_gear_anchor_test:\|ERROR\|CRASH" "$L"
grep -a "^seated: .*fwd" "$L" | sed 's/^seated:/gearanchor: body/'
out=$(cat "$L")
expect_verdict "$out" "vr_gear_anchor_test" "the engine's checks"
check $(grep -aq "CRASH\|ENGINE ERROR" "$L" && echo 0 || echo 1) "no crash"
verdict
exit $fail
