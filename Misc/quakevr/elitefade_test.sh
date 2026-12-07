#!/bin/bash
# elitefade_test.sh <agent> -- dead elites lose their marker smoothly (archive/ROUND26.md "elitefade"; vr_humlook.cpp
# vr_humlook_fadetest): the elite_marker scene's three armoured grunts all made elite, one killed, one overkilled, one left
# alive; the dead ones' marker eases from full to 0 within vr_elite_death_fade (1.5 s), the living one's stays, the dead
# one's dye pulse stops, its gold trim stays. Ends on its verdict line, `humlook fadetest: N passed, M failed`.
AGENT=${1:?worktree name}; shift
KIT=${KIT:-C:/OHWorkspace/qvr-kit}
bash "$KIT/run.sh" "$AGENT" -Script "vr_scenario elite_marker;vr_humlook_fadetest" \
    -QuitOn "humlook fadetest: [0-9]+ passed" -Filter "^humlook fadetest|rror|CRASH|NULL" -Timeout 240 "$@" 2>&1 | grep -v "^$\|^exit="
