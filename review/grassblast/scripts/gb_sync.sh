#!/bin/bash
# grassblast: the first blast with a GL sync point at every profile scope's ends (-gbglsync, GBTMP build): which scope
# queued the driver work the grass's glGenBuffers waited for. Usage: gb_sync.sh <tag> [map] [extra args]
KIT=C:/OHWorkspace/qvr-kit
OUTDIR=C:/OHWorkspace/qvr-agents/round25/scratch
TAG=$1
MAP=${2:-vrstart}
ARGS=${3:--gbglsync}
L=$OUTDIR/gb_sync_$TAG.log
S="vr_geomod 1;vr_profile 1;map $MAP;wait150;god;notarget;impulse 9;wait72"
S="$S;vr_geomodx_test find;wait10;vr_grass_info"
S="$S;wait72;echo GB r1 begin;vr_geomodx_test perf rocket;vr_geomodx_test perfcheck r1 100;vr_profile_report 1;vr_grass_info;echo GB r1 end"
S="$S;wait72;echo GB r3 begin;vr_geomodx_test perf triple;vr_geomodx_test perfcheck r3 100;vr_profile_report 1;vr_grass_info;echo GB r3 end"
S="$S;echo gbsync: done;toggleconsole;quit"
bash $KIT/run.sh --lto round25 -Clean -ExtraArgs "$ARGS" -Script "$S" -QuitOn "gbsync: done" \
  -Filter "GB |GBTMP|GBSYNC|carve refresh|frame CPU worst|^frame |^  grass |TIMEOUT|ENGINE|exit=" -Timeout 300 > $L 2>&1
grep -a -n "GB r1 begin" $L | head -1
grep -a -A60 "GB r1 begin" $L | grep -a "GB \|GBTMP\|GBSYNC\|frame CPU\|^  grass\|TIMEOUT\|ENGINE\|grown again (1" | cut -c1-200 | head -${4:-60}
echo "GB SYNC DONE $TAG"
