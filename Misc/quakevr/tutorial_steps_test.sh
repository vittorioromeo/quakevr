#!/bin/bash
# tutorial_steps_test.sh <agent> [shots] -- a walk through crouchtut's tutorial steps (vrtutorial_gen.py
# build_crouchtut; ROUND28 "crouchtut"): the mock headset is put where each step is (setpos, noclip 0) and, for the
# triggered ones, where its trigger is (lesson 7's enemy, its death by impulse 205, lesson 9's dark course, lesson
# 13's enemy), the chainsaw by lesson 12's table. Each step must be shown
# ("tips: \"<name>\"", developer 1), and the changed parry and rifle tips too. With "shots": screenshots of the
# crouch and kick steps into the game's screenshots folder (tut_crouch.png, tut_kick.png).
# Ends on "tutorial_steps: N passed, M failed".
AGENT=${1:-${AGENT:-mp}}
SHOTS=$2
source "$(dirname "$0")/qvrtest.sh"
LOW=-120 # (the lower floor -144, the origin 24 over it)
SHOT_CROUCH=""
SHOT_KICK=""
if [ "$SHOTS" = "shots" ]; then
    SHOT_CROUCH="screenshot tut_crouch;"
    SHOT_KICK="screenshot tut_kick;"
fi
S="developer 1;map vrtutorial;wait30;god;notarget;"
S+="setpos 560 330 24 0 90 0;noclip 0;wait700;${SHOT_CROUCH}wait1500;"
S+="setpos 380 160 24 0 270 0;noclip 0;wait1500;"
S+="setpos 4928 260 $LOW 0 90 0;noclip 0;wait2200;"
S+="setpos 5216 860 $LOW 0 270 0;noclip 0;wait2600;impulse 205;wait200;setpos 5216 700 $LOW 0 270 0;noclip 0;wait2400;"
S+="setpos 4380 256 $LOW 0 270 0;noclip 0;wait1800;"
S+="setpos 1720 -340 $LOW 0 270 0;noclip 0;wait1500;"
S+="setpos 2256 -560 $LOW 0 0 0;noclip 0;wait1300;${SHOT_KICK}wait1200;echo END;toggleconsole;quit"
F='^tips: |^spawner|hand_to|^END|ENGINE CRASH|Host_Error'
log=$(bash "$KIT/run.sh" "$AGENT" -Timeout 400 -QuitOn "^END" -Script "$S" -Filter "$F" 2>&1 | grep -aE "$F")
echo "$log" | grep -aE "^tips: |^spawner|hand_to" | cut -c1-150
echo
has() { grep -qaE "^tips: \"$1\"" <<<"$log" && echo 1 || echo 0; }
for t in t1_crouch t1_spectator t2_magholster t2_parry t2_limbs t2_rifle t2_oneuse t2_beam t3_chainsaw t3_kick; do
    check "$(has $t)" "the step $t shown"
done
check "$(grep -qa '^END' <<<"$log" && echo 1 || echo 0)" "the walk reached its end"
verdict; exit $fail
