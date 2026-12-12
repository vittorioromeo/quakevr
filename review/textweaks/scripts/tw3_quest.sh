#!/bin/bash
# textweaks: the cost runs: W a warm-up of each (caches), C the measured rounds, mirrored
S=C:/OHWorkspace/qvr-agents/fs6base/scratch
F="X:X Y:N0 Y:NS Y:NA"
R="Y:NA Y:NS Y:N0 X:X"
bash $S/twq_session.sh W - X:X Y:NS Y:NA
tail -3 $S/twq_session.log | grep -q STOP && { echo "== QUEST DONE (stopped)"; exit 1; }
bash $S/twq_session.sh C - $F $R $F $R
echo "== QUEST DONE"
