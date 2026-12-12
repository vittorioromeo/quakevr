#!/bin/bash
# mixstall: the mix compared sample for sample. The same scripted scene (e1m1, four grunts spawned and firing, the
# player firing and walking; fixed 1/72 s frames) with the mix's clock counted from the frames (snd_testclock 72), 8 s
# of the final mix captured (vr_snd_capture) per variant; then the WAVs' hashes.
# Usage: ms_same.sh <tag>=<console commands> ...   -> scratch/ms_same/<tag>.wav, scratch/ms_same.out
T=C:/OHWorkspace/qvr-agents/docroll
KIT=C:/OHWorkspace/qvr-kit
mkdir -p $T/scratch/ms_same
O=$T/scratch/ms_same.out
: > $O
for V in "$@"; do
  TAG=${V%%=*}; CMDS=${V#*=}
  S="volume 0.5;vr_snd_spatial 2;snd_testclock 72;$CMDS;map e1m1;wait150;god;wait30"
  S="$S;notarget"
  S="$S;vr_snd_capture 8 $TAG;play weapons/r_exp3.wav;wait40;play weapons/sgun1.wav;wait25;play weapons/rocket1i.wav;wait30;play soldier/sight1.wav;wait50;play weapons/guncock.wav;wait20;play dog/dattack1.wav;wait60;play soldier/death1.wav;wait50;play weapons/rocket1i.wav;wait40;play weapons/r_exp3.wav;wait35;vr_snd_burst weapons/r_exp3.wav 1 200 0;wait45;vr_snd_burst weapons/sgun1.wav 1 250 0;wait40;+forward;wait60;-forward;wait300;snd_mixstats;echo sameend"
  bash $KIT/run.sh docroll -Sound -Clean -Script "$S" -QuitOn "sameend" \
    -Filter "vr_snd_capture|snd_mixstats:|underrun|TIMEOUT|ENGINE|mix race" -Timeout 300 > $T/scratch/ms_same_$TAG.log 2>&1
  echo "--- $TAG: $CMDS" >> $O
  grep -a "vr_snd_capture\|underrun\|TIMEOUT\|ENGINE" $T/scratch/ms_same_$TAG.log | cut -c1-230 | tail -4 >> $O
  F=$(find $T -name "capture_$TAG.wav" -newer $T/scratch/ms_same.sh 2>/dev/null | head -1)
  if [ -n "$F" ]; then mv "$F" $T/scratch/ms_same/$TAG.wav; fi
done
echo "--- hashes" >> $O
md5sum $T/scratch/ms_same/*.wav | sed "s|$T/scratch/ms_same/||" >> $O
echo "MS SAME DONE" >> $O
