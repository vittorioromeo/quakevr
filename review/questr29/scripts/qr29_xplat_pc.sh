#!/bin/bash
# questr29: the xplat script on the PC, fixed frames then real time, compared (the new vrstart part must not depend
# on the frames' timing); the output in scratch/qr29_xplat_pc.out, ended by "XPLAT PC DONE".
T=C:/OHWorkspace/qvr-agents/docroll
O=$T/scratch/qr29_xplat_pc.out
X=$T/Misc/quakevr/xplat_hash_check.py
S=$T/scratch
: > $O
python $X pc $T --tag pc29 2>&1 | grep -aE "passed|xplat:|TIMEOUT|ENGINE" | cut -c1-300 >> $O
python $X pc $T --tag pc29rt --realtime 2>&1 | grep -aE "passed|xplat:|TIMEOUT|ENGINE" | cut -c1-300 >> $O
python $X compare $S/xplat_pc29.log $S/xplat_pc29rt.log --dumps $S/xplat_pc29_xplat_e1m1.txt,$S/xplat_pc29rt_xplat_e1m1.txt \
  $S/xplat_pc29_xplat_e1m6.txt,$S/xplat_pc29rt_xplat_e1m6.txt $S/xplat_pc29_xplat_vrstart.txt,$S/xplat_pc29rt_xplat_vrstart.txt 2>&1 | cut -c1-300 >> $O
echo "XPLAT PC DONE" >> $O
