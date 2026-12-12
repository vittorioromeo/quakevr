#!/bin/bash
# mixstall: vr_snd_nowait_test on the PC (sound on, a map with voices). Usage: ms_nowait.sh <tag> [map] [extra run.sh args]
T=C:/OHWorkspace/qvr-agents/docroll
KIT=C:/OHWorkspace/qvr-kit
TAG=$1; MAP=${2:-e1m1}; shift; shift
L=$T/scratch/ms_nowait_$TAG.log
S="volume 0.5;vr_snd_spatial 2;map $MAP;wait150;god;notarget;wait30;vr_snd_nowait_test"
bash $KIT/run.sh docroll -Sound -Clean "$@" -Script "$S" -QuitOn "vr_snd_nowait_test: [0-9]+ passed" \
  -Filter "vr_snd_nowait_test|joined at|frame updates left|TIMEOUT|ENGINE|mix race" -Timeout 200 > $L 2>&1
grep -a "vr_snd_nowait_test\|joined at\|frame updates left\|TIMEOUT\|ENGINE\|mix race" $L | cut -c1-260
echo "MS NOWAIT DONE $TAG"
