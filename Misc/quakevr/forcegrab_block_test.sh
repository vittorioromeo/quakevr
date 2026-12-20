#!/bin/bash
# forcegrab_block_test.sh <agent> [pitch] -- a force grab past a body (archive/ROUND22.md, "Force grabs: bodies block the view"):
# on the firing range a health box 150 units ahead, the empty main hand pointing down at it, the trigger pulled and
# the hand flicked up 0.3 m in 0.1 s, then the grip 0.1 s before it arrives (the mock's force grab): caught with nothing
# between; nothing pulled with a grunt 80 units ahead (alive, notarget: "forcegrab: ... behind monster_army, skipped" at
# developer 2); caught past the grunt with vr_forcegrab_bodies_block 0; past a corpse (vr_test_spawn_dead 1) nothing while
# its ragdoll stands there, pulled once it lies down. Then the button Grip (vr_forcegrab_button 1), nothing between: a fist closed at the
# box, drawn back 0.3 m in 0.15 s and punched: nothing pulled; the same fist flicked up: the box flies.
# The runs side by side, each in a lane of its own. Ends "forcegrab_block: N passed, M failed".
NAME="$1"; P="${2:-60}"
source "$(dirname "$0")/qvrtest.sh"
OUT="$TREE/scratch/fgblock"; mkdir -p "$OUT"
printf '%s\n' "0.000 main 0.2 1.2 -0.3 $P 0 0" "0.000 off -0.25 1.1 -0.2 70 0 0" "0.300 cmd +attack" \
    "0.400 main 0.2 1.2 -0.3 $P 0 0" "0.500 main 0.2 1.5 -0.25 $P 0 0" "0.600 cmd -attack" "0.800 cmd +grabright" \
    "0.800 grip main 1" "2.000 main 0.2 1.5 -0.25 $P 0 0" > "$OUT/flick.txt"
printf '%s\n' "0.000 main 0.2 1.2 -0.45 $P 0 0" "0.000 off -0.25 1.1 -0.2 70 0 0" "0.300 cmd +grabright" \
    "0.300 grip main 1" "0.500 main 0.2 1.2 -0.45 $P 0 0" "0.650 main 0.2 1.2 -0.15 $P 0 0" \
    "0.750 main 0.2 1.2 -0.15 $P 0 0" "0.900 main 0.2 1.2 -0.65 $P 0 0" "2.000 main 0.2 1.2 -0.65 $P 0 0" > "$OUT/punch.txt"
printf '%s\n' "0.000 main 0.2 1.2 -0.45 $P 0 0" "0.000 off -0.25 1.1 -0.2 70 0 0" "0.300 cmd +grabright" \
    "0.300 grip main 1" "0.500 main 0.2 1.2 -0.45 $P 0 0" "0.600 main 0.2 1.5 -0.40 $P 0 0" \
    "2.000 main 0.2 1.5 -0.40 $P 0 0" > "$OUT/up.txt"
BASE="map vrfiringrange;wait60;god;notarget;developer 2;vr_test_spawn_facing 1;vr_mock_hand main 0.2 1.2 -0.3 $P 0 0;vr_mock_hand off -0.25 1.1 -0.2 70 0 0;vr_test_spawn 100;vr_test_spawn_dist 150;impulse 241;wait20"
GRUNT="vr_test_spawn 0;vr_test_spawn_dist 80"
LANE0=${QVR_LANE:-9}
one() { # <case> <lane> <play> <commands before the grab>
    QVR_LANE=$((LANE0 * 10 + $2)) bash "$KIT/run.sh" "$NAME" -Timeout 300 -QuitOn "^fgblock: done" \
        -Script "$BASE;$4;wait30;echo fgblock: play;vr_mock_play $OUT/$3.txt;wait300;echo fgblock: done;toggleconsole;quit" \
        -Filter "^force grab: |behind .*skipped|^fgblock|ENGINE CRASH|Host_Error" > "$OUT/$1.log" 2>&1
}
one clear 1 flick "vr_forcegrab_button 0" &
one grunt 2 flick "$GRUNT;impulse 241" &
one noblock 3 flick "vr_forcegrab_bodies_block 0;$GRUNT;impulse 241" &
one corpse 4 flick "$GRUNT;vr_test_spawn_dead 1;impulse 241;wait60" &
one punch 5 punch "vr_forcegrab_button 1" &
one up 6 up "vr_forcegrab_button 1" &
wait
has() { grep -aqE "$2" "$OUT/$1.log"; }                             # <case> <pattern>
whole() { has "$1" "^fgblock: play" && has "$1" "^fgblock: done"; } # (a run that never got there proves nothing)
ok() { "$@" && echo 1 || echo 0; }
pulled() { whole "$1" && has "$1" "^force grab: .*flies"; }
caught() { pulled "$1" && has "$1" "^force grab: caught"; }
kept() { whole "$1" && ! has "$1" "^force grab: .*flies"; }
# (the last skip before the pull: nothing in the way by then)
cleared() { pulled "$1" && has "$1" "behind .*skipped" &&
    awk '/behind .*skipped/ { if (f) bad = 1 } /^force grab: .*flies/ { f = 1 } END { exit bad || !f }' "$OUT/$1.log"; }
blocked() { kept "$1" && has "$1" "behind .*skipped"; }
check $(ok caught clear) "nothing between: the box pulled and caught"
check $(ok blocked grunt) "a grunt between: skipped, nothing pulled"
check $(ok caught noblock) "a grunt between, vr_forcegrab_bodies_block 0: pulled past him and caught"
check $(ok cleared corpse) "a corpse's ragdoll between: skipped while it stands, pulled once it lies down"
check $(ok kept punch) "Grip: a fist drawn back and punched at the box: nothing pulled"
check $(ok pulled up) "Grip: the same fist flicked up: the box flies"
verdict; exit $fail
