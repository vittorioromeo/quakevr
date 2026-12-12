#!/bin/bash
# revquest: the headset's xplat capture against the PC's run of the same tree. Usage: rq_xcmp.sh <quest run> <pc tag>
T=C:/OHWorkspace/qvr-agents/round25
S=$T/scratch
Q=$S/rq_shots/$1
python $T/Misc/quakevr/xplat_hash_check.py compare $S/xplat_$2.log $S/rq_logs/$1.log --dumps \
  $S/xplat_$2_xplat_e1m1.txt,$Q/xplat_e1m1.txt \
  $S/xplat_$2_xplat_e1m1_loaded.txt,$Q/xplat_e1m1_loaded.txt \
  $S/xplat_$2_xplat_e1m6.txt,$Q/xplat_e1m6.txt \
  $S/xplat_$2_xplat_vrstart.txt,$Q/xplat_vrstart.txt > $S/rq_xcmp.out 2>&1
echo "compare exit $?"
cut -c1-240 $S/rq_xcmp.out | tail -40
