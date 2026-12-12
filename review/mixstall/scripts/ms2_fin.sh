#!/bin/bash
# mixstall pass 2, the final build: the PC tests with the targeted baseline and the release check, then the
# sample-for-sample compare: the final build's mix twice (f1, f2) against the measurement build's pool mix (p1) and
# lane mix (l1), all with the room's reverb off (it differs from run to run in one build).
T=C:/OHWorkspace/qvr-agents/docroll
bash $T/scratch/ms2_tests.sh baseline
bash $T/scratch/ms_same.sh "f1=vr_snd_reverb 0" "f2=vr_snd_reverb 0"
python $T/scratch/ms_wavdiff.py $T/scratch/ms_same f1:f2 f1:p1 f1:l1 p1:l1 p1:p2 l1:l2 >> $T/scratch/ms_same.out 2>&1
echo "MS2 FIN DONE" >> $T/scratch/ms_same.out
