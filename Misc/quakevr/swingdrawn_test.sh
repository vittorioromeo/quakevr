#!/bin/bash
# swingdrawn_test.sh <agent> -- in a blow an armed enemy's drawn hand keeps up with the weapon the game has (ROUND28
# "swings4"). Scene swingdrawn (a death knight with its sword, one with an axe, an enforcer with a sword, one with an
# axe come at you and swing; god), 2200 frames (in 1100 the enforcer's sword now and then never swings) of vr_armjitter_log's MJ lines read by meleeaudit/swingdrawn.py: for
# each of the four, over its frames inside an act whose hand goal moves 3 units a frame or more (its blows and the
# fast part of its wind-up), the drawn grip from its goal less what the arm cannot reach (the solver's `reach`, the authored
# rig's joint limits' move): under BOUND units (2). Then the same play with a strike's hands eased as before (vr_armjitter_old 32): the death knight's
# axe must fail the bound (it trailed its blow by 19.9 units). Prints the full table (the acts' most, what held the
# hand, the weapon in the world as drawn against the game's). Ends `swingdrawn: N passed, M failed`.
AGENT=${1:?agent}
BOUND=${2:-2}
source "$(dirname "$0")/qvrtest.sh"
PY="$(dirname "$0")/meleeaudit/swingdrawn.py"
LOG=$(cd "$(dirname "$0")/../.." && pwd)/scratch
mkdir -p "$LOG"
play() {
    bash $KIT/run.sh $AGENT -Timeout 300 \
        -Script "sv_random_seed 1; vr_agarms_lod 0; ${1}vr_armjitter_log 1; vr_scenario swingdrawn; wait2200; echo swingdrawn_play_done; quit" \
        -QuitOn "^swingdrawn_play_done" -Filter "MJ\||swingdrawn_play_done" > "$LOG/swingdrawn_test_$2.log" 2>&1
    python "$PY" "$LOG/swingdrawn_test_$2.log" 67="death knight, sword" 75="death knight, axe" 79="enforcer, sword" \
        83="enforcer, axe" --bound $BOUND
}
out=$(play "" new)
echo "$out" | grep -av "^swingdrawn: " | cut -c1-320
for who in "death knight, sword" "death knight, axe" "enforcer, sword" "enforcer, axe"; do
    line=$(grep -a "^swingdrawn check: .* $who:" <<<"$out" | tail -1)
    msg=${line#swingdrawn check: PASS }
    msg=${msg#swingdrawn check: FAIL }
    check $(grep -q "^swingdrawn check: PASS" <<<"$line" && echo 1 || echo 0) "${msg:-$who: no line (its swings not in the play)}"
done
out=$(play "vr_armjitter_old 32; " old)
line=$(grep -a "^swingdrawn check: .* death knight, axe:" <<<"$out" | tail -1)
msg=${line#swingdrawn check: FAIL }
check $(grep -q "^swingdrawn check: FAIL" <<<"$line" && echo 1 || echo 0) "a strike's hands eased as before fail the same bound (${msg:-no line})"
verdict
exit $fail
