#!/bin/bash
# mixstall pass 2: the sample-for-sample compare without what differs from run to run in one build (the room's
# reverb, simulated on its own clock; then the occlusion's rays too): the pool's mix twice and the lane's twice.
T=C:/OHWorkspace/qvr-agents/docroll
R="vr_snd_reverb 0"
Q="vr_snd_reverb 0;vr_snd_occlusion 0"
bash $T/scratch/ms_same.sh "p1=snd_mixthread 0;$R" "p2=snd_mixthread 0;$R" "l1=snd_mixthread 1;$R" "l2=snd_mixthread 1;$R" \
  "q1=snd_mixthread 0;$Q" "q2=snd_mixthread 0;$Q" "m1=snd_mixthread 1;$Q" "m2=snd_mixthread 1;$Q"
python $T/scratch/ms_wavdiff.py $T/scratch/ms_same p1:p2 l1:l2 p1:l1 q1:q2 m1:m2 q1:m1 >> $T/scratch/ms_same.out 2>&1
echo "MS2 SAME3 DONE" >> $T/scratch/ms_same.out
