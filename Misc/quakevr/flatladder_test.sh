#!/bin/bash
# flatladder_test.sh <agent> -- flatscreen play's ledge ladders (-flatscreenmode; vr_flat_ladder; Quake/vr/vr_climb.cpp
# flatLadder, flatLadderFrame, flatLadderMount; docs/vr-port/FLATPLAY.md, "Ladders"), headless. Prints PASS/FAIL lines
# and a verdict, exits 1 on a failure.
#   vr_flatladder_test in vrtutorial (its lesson 3 ladder: rungs every 20 up a 156 high block): walked into with forward
#   held, climbed hand over hand (the hold serials change) and mantled over the top; backed off its top (lowered onto
#   it, the mantle's way backwards) and climbed down to the ground; climbed up then down looking down; climbed up then
#   pushed off with jump. And no ladder: a plain wall, single ledges 48 and 96 high, the 100 high jump wall, the pit's
#   stairs (walked up). Then vr_flat_ladder 0: the ladder walked into, no climb.
#   The same in vrtesthall (its brush ladder: rungs flush on the platform's face, no gap behind them).
AGENT=${1:-dagger}
QT_NAME=flatladder
source "$(dirname "$0")/qvrtest.sh"
# (its runs played as batches: many cases a game, copies in parallel; TESTING.md "Batched test cases")
source "$(dirname "$0")/testbatch/testbatch.sh"
# (the batch at run.sh's own clock: vr_fixed_frames_rate 72, a tick a frame, as each run alone; and the collect
# pass without its awk/grep checks)
export TB_RATE=${TB_RATE-72} TB_COLLECT_STUBS=${TB_COLLECT_STUBS-2}
# (the batch's frames undrawn, vr_mock_fast 2: its checks are QC-measured, none reads the drawing; the same verdicts
# drawn and undrawn, testbatch3. TB_NODRAW=0: drawn)
export TB_NODRAW=${TB_NODRAW-1}
F=(-ExtraArgs "-flatscreenmode")
H="map vrtutorial; wait60; god; notarget"

tb_body() {
out=$(tb_run_sh "${F[@]}" -QuitOn "^flatladder: [0-9]+ passed" -Timeout 180 -Filter "^flatladder" \
    -Script "$H; vr_flatladder_test; wait9000; toggleconsole; quit" 2>&1)
echo "$out" | grep -a "^flatladder: \(PASS\|FAIL\)"
expect_verdict "$out" "flatladder" "ledge ladder: up and over, down from the top, down looking down, push off; no ladder at a wall, single ledges, stairs"

out=$(tb_run_sh "${F[@]}" -QuitOn "^flatladder: [0-9]+ passed" -Timeout 120 -Filter "^flatladder" \
    -Script "$H; vr_flat_ladder 0; vr_flatladder_test 9; wait3000; toggleconsole; quit" 2>&1)
echo "$out" | grep -a "^flatladder: \(PASS\|FAIL\)"
expect_verdict "$out" "flatladder" "ledge ladder: vr_flat_ladder 0, walked into: no climb"

# vrtesthall's brush ladder: rungs flush on the platform's face (no gap behind them): up and over, down from the top,
# down looking down, push off; the face beside it no ladder; then vr_flat_ladder 0 (case 5 alone): no climb.
HT="map vrtesthall; wait60; god; notarget"
out=$(tb_run_sh "${F[@]}" -QuitOn "^flatladder: [0-9]+ passed" -Timeout 180 -Filter "^flatladder" \
    -Script "$HT; vr_flatladder_test; wait9000; toggleconsole; quit" 2>&1)
echo "$out" | grep -a "^flatladder: \(PASS\|FAIL\)"
expect_verdict "$out" "flatladder" "vrtesthall's brush ladder: up and over, down from the top, down looking down, push off; no ladder beside it"

out=$(tb_run_sh "${F[@]}" -QuitOn "^flatladder: [0-9]+ passed" -Timeout 120 -Filter "^flatladder" \
    -Script "$HT; vr_flat_ladder 0; vr_flatladder_test 5; wait3000; toggleconsole; quit" 2>&1)
echo "$out" | grep -a "^flatladder: \(PASS\|FAIL\)"
expect_verdict "$out" "flatladder" "vrtesthall's brush ladder: vr_flat_ladder 0, walked into: no climb"

# vrstart's lookout ladder (lookout; his flat note 2026-12-03: the hands took the tower's beams and braces behind it): up
# and over, down from its top, down looking down, push off, every grip's hold on a rung (or the top's lip off the top).
HS="map vrstart; wait60; god; notarget"
out=$(tb_run_sh "${F[@]}" -QuitOn "^flatladder: [0-9]+ passed" -Timeout 180 -Filter "^flatladder" \
    -Script "$HS; vr_flatladder_test; wait9000; toggleconsole; quit" 2>&1)
echo "$out" | grep -a "^flatladder: \(PASS\|FAIL\)"
expect_verdict "$out" "flatladder" "vrstart's lookout ladder: up and over, down from the top, down looking down, push off; every hold on a rung"

# vrstart's lookout's rope beam (lookout; lookout2: on a doorway frame on the deck): a toolgun rope (Length 352) under
# its end hangs from it to the ground, is taken, climbed to its top (the feet over the deck), and a jump off it looking
# ahead lands on the deck through the doorway, no mantle (vr_lookout_test). Then the same with a headset (the mock
# hands' play, rope_plays.py lookout_climb.txt): hand over hand up it, a jump onto the deck.
out=$(tb_run_sh "${F[@]}" -QuitOn "^lookoutrope: [0-9]+ passed" -Timeout 120 -Filter "^lookoutrope" \
    -Script "$HS; vr_lookout_test; wait9000; toggleconsole; quit" 2>&1)
echo "$out" | grep -a "^lookoutrope: \(PASS\|FAIL\)"
expect_verdict "$out" "lookoutrope" "vrstart's lookout: a toolgun rope from its doorway beam to the ground, climbed, a jump onto the deck"

PLAYS=C:/OHWorkspace/qvr-agents/$AGENT/scratch/climb
python "$(dirname "$0")/climb/rope_plays.py" "$PLAYS" > /dev/null
out=$(tb_run_sh -QuitOn "^lookoutrope: [0-9]+ passed" -Timeout 180 -Filter "^lookoutrope" \
    -Script "$HS; vr_lookout_test vr \"$PLAYS/lookout_climb.txt\"; wait9000; toggleconsole; quit" 2>&1)
echo "$out" | grep -a "^lookoutrope: \(PASS\|FAIL\)"
expect_verdict "$out" "lookoutrope" "vrstart's lookout (VR, the mock hands): the rope climbed hand over hand, a jump onto the deck"
verdict
}
tb_main "$AGENT" tb_body
exit $fail
