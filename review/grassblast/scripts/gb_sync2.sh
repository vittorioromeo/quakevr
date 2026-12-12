#!/bin/bash
# grassblast: the first blast on vrstart, on e1m1 and on vrstart again in one session, GL sync probes on (-gbglsync,
# GBTMP build): is the first blast's driver stall once a session or once a map? Usage: gb_sync2.sh <tag> [extra args]
KIT=C:/OHWorkspace/qvr-kit
OUTDIR=C:/OHWorkspace/qvr-agents/round25/scratch
TAG=$1
ARGS=${2:--gbglsync}
L=$OUTDIR/gb_sync2_$TAG.log
S="vr_geomod 1;vr_profile 1"
for m in vrstart e1m1 vrstart; do
  S="$S;map $m;wait150;god;notarget;impulse 9;wait72;vr_geomodx_test find;wait10"
  S="$S;wait72;echo GB $m r1 begin;vr_geomodx_test perf rocket;vr_geomodx_test perfcheck r1 100;vr_grass_info;echo GB $m r1 end"
  S="$S;wait72;echo GB $m r2 begin;vr_geomodx_test perf triple;vr_geomodx_test perfcheck r2 100;vr_grass_info;echo GB $m r2 end"
done
S="$S;echo gbsync: done;toggleconsole;quit"
bash $KIT/run.sh --lto round25 -Clean -ExtraArgs "$ARGS" -Script "$S" -QuitOn "gbsync: done" \
  -Filter "GB |GBTMP|GBSYNC|carve refresh|frame CPU worst|TIMEOUT|ENGINE|exit=" -Timeout 400 > $L 2>&1
grep -a "GB \|GBTMP\|GBSYNC.*: [0-9][0-9]*[0-9]\.[0-9]* ms\|GBSYNC.*: [3-9]\.[0-9]* ms\|frame CPU\|TIMEOUT\|ENGINE" $L | grep -a -v "in swap\|map load\|map spawn" | cut -c1-200 | head -${3:-70}
echo "GB SYNC2 DONE $TAG"
