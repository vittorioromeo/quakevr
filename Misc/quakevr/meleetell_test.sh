#!/bin/bash
# meleetell_test.sh <agent> -- the armed humanoids' swing (ROUND28 "meleetell", "meleeonly"): the helpers' self-test
# (vr_meleetell_selftest: the times, the phase multipliers (1 the tuned swing exactly, each at 0.5 and 2 its own phase
# alone, the blow moved with the strike), hold, chamber, guards, stance, step, difficulty) and the keys' file check
# (vr_meleetell_keys check), then a knight's swings logged with the melee audit's logger (scene meleeaudit_knight, 12 s
# each) with the multipliers at 1 and with Wind-Up 0.5, Strike 2, graded by meleeaudit/meleetell_check.py (base: a late
# blow, the tip within its cap, the chamber per direction, a lower guard, planted feet; scaled: each direction's blow
# where the multipliers put it), then the unarmed attacks' multipliers in a game (vr_unarmedtell_test, "meleeunarmed").
# Ends `meleetell: N passed, M failed`.
AGENT=${1:?agent}
source "$(dirname "$0")/qvrtest.sh"
out=$(bash $KIT/run.sh $AGENT -Timeout 120 -Script "map vrtesthall; wait15; vr_meleetell_selftest; wait2; vr_meleetell_keys check; wait5; toggleconsole; quit" \
    -QuitOn "^meleetell_keys: [0-9]+ passed" -Filter "^meleetell_(selftest|keys): ([0-9]+ passed|FAIL|sword)")
echo "$out"
expect_verdict "$out" "meleetell_selftest" "the helpers: the times, the phase multipliers, as tuned"
expect_verdict "$out" "meleetell_keys" "the swing keys' file: shipped whole, read back the same"
mkdir -p "$TREE/scratch"
for mode in base scaled; do
    # every multiplier set (the shipped defaults are tuned, not 1): base all 1, scaled wind-up 0.5 and strike 2
    tune="tune vr_agrunt_tell_mul_windup 1; tune vr_agrunt_tell_mul_hold 1; tune vr_agrunt_tell_mul_strike 1; tune vr_agrunt_tell_mul_follow 1; tune vr_agrunt_tell_mul_recover 1; "
    [ "$mode" = scaled ] && tune="tune vr_agrunt_tell_mul_windup 0.5; tune vr_agrunt_tell_mul_hold 1; tune vr_agrunt_tell_mul_strike 2; tune vr_agrunt_tell_mul_follow 1; tune vr_agrunt_tell_mul_recover 1; "
    bash $KIT/run.sh $AGENT -Timeout 300 -Script "${tune}vr_scenario meleeaudit_knight; wait90; vr_meleeaudit_log 1; wait864; vr_meleeaudit_log 0; wait5; tune_reset; toggleconsole; quit" \
        -Filter "^MA\||exit=|TIMEOUT|ENGINE" > "$TREE/scratch/meleetell_test_$mode.log" 2>&1
done
chk=$(python "$TREE/Misc/quakevr/meleeaudit/meleetell_check.py" "$TREE/scratch/meleetell_test_base.log" "$TREE/scratch/meleetell_test_scaled.log")
echo "$chk"
expect_verdict "$chk" "meleetell_check" "a knight's swings, the multipliers at 1 and scaled"
# The unarmed attacks (ROUND28 "meleeunarmed"): a fist grunt's punches and shoves at you (scene unarmed_phases), each
# probed (every multiplier at 2 makes the act longer by its own phase) and timed (its blow, its end) at 1 and scaled
out=$(bash $KIT/run.sh $AGENT -Timeout 400 -Script "vr_scenario unarmed_phases; wait90; vr_unarmedtell_test" \
    -QuitOn "^unarmedtell_test: [0-9]+ passed" -Filter "^unarmedtell_test: ([0-9]+ passed|FAIL)")
echo "$out"
expect_verdict "$out" "unarmedtell_test" "a fist grunt's punches and shoves, the unarmed multipliers at 1 and scaled"
verdict
exit $fail
