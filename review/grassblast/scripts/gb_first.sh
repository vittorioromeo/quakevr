#!/bin/bash
# grassblast: the first blast alone, with the GBTMP split lines. Usage: gb_first.sh <tag> [map] [tree] [mode]
KIT=C:/OHWorkspace/qvr-kit
OUTDIR=C:/OHWorkspace/qvr-agents/round25/scratch
TAG=$1
MAP=${2:-vrstart}
TREE=${3:-round25}
MODE=${4:---lto}
L=$OUTDIR/gb_first_$TAG.log
S="vr_geomod 1;vr_profile 1;map $MAP;wait150;god;notarget;impulse 9;wait72"
S="$S;vr_geomodx_test find;wait10;vr_grass_info"
S="$S;wait72;echo GB r1 begin;vr_geomodx_test perf rocket;vr_geomodx_test perfcheck r1 100;vr_profile_report 1;vr_grass_info;echo GB r1 end"
S="$S;echo gbfirst: done;toggleconsole;quit"
bash $KIT/run.sh $MODE $TREE -Clean -Script "$S" -QuitOn "gbfirst: done" \
  -Filter "GB |GBTMP|carve refresh|frame CPU worst|^frame |^  grass |TIMEOUT|ENGINE|exit=" -Timeout 300 > $L 2>&1
grep -a "GBTMP\|carve refresh\|ms); \|frame CPU\|^  grass\|TIMEOUT\|ENGINE" $L | grep -v ": 0 of" | cut -c1-230 | head -${5:-40}
echo "GB FIRST DONE $TAG"
