#!/bin/bash
# tutorial_skill_test.sh -- the tutorial always plays on Easy with the basic run setup (his VR session 2026-11-30: with
# All Elites on in the Run Setup its first enemy was an elite); his picks and his skill are back after leaving it
# (runsetup::newGame / beforeMapLoad, vr_runsetup.cpp).
#   bash Misc/quakevr/tutorial_skill_test.sh [agent]
# Ends on its verdict line "tutorial_skill: N passed, M failed".
AGENT=${1:-${AGENT:-mp}}
source "$(dirname "$0")/qvrtest.sh"
F='^"(skill|vr_run_allelites|vr_runpick_allelites)" is|^Run setup: (the tutorial|left the tutorial)|^END|ENGINE CRASH|Host_Error'
S='vr_runpick_allelites 1;vr_run_allelites 1;skill 3;map vrtutorial;wait60;skill;vr_run_allelites;vr_runpick_allelites;map e1m1;wait60;skill;vr_run_allelites;vr_runpick_allelites;echo END;toggleconsole;quit'
log=$(bash "$KIT/run.sh" "$AGENT" -Timeout 240 -QuitOn "^END" -Script "$S" -Filter "$F" 2>&1 | grep -aE "$F")
echo "$log"
nth() { grep -aE "$1" <<<"$log" | sed -n "$2p"; }
has() { grep -qaE "$1" <<<"$log" && echo 1 || echo 0; }
check "$(has '^Run setup: the tutorial')" "the tutorial's setup ran"
check "$(nth '^"skill" is' 1 | grep -qa '"0"' && echo 1 || echo 0)" "the tutorial: skill 0 (Easy) with 3 set before"
check "$(nth '^"vr_run_allelites" is' 1 | grep -qa '"0"' && echo 1 || echo 0)" "the tutorial: no all elites"
check "$(nth '^"vr_runpick_allelites" is' 1 | grep -qa '"1"' && echo 1 || echo 0)" "the tutorial: his pick untouched (1)"
check "$(has '^Run setup: left the tutorial')" "leaving it ran the restore"
check "$(nth '^"skill" is' 2 | grep -qa '"3"' && echo 1 || echo 0)" "after: his skill back (3)"
check "$(nth '^"vr_run_allelites" is' 2 | grep -qa '"1"' && echo 1 || echo 0)" "after: all elites back on"
verdict; exit $fail
