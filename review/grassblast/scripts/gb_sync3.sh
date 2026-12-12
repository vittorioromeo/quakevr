#!/bin/bash
# grassblast, the warm frame on the final build under the GL sync probes (-gbglsync; probes applied locally):
#  s1: vr_geomod 1 before the map: vrstart's first crater, then e1m1 loaded in the same session and its first crater;
#  s2: vr_geomod 0 at the load, turned on in play, then the first crater.
# Shown: every GBSYNC line naming `world depth holes`, every wait of 3 ms or more that is not the swap or the load's.
# Usage: gb_sync3.sh <tag>  -> scratch/gb_sync3_<tag>_s1.log, _s2.log
KIT=C:/OHWorkspace/qvr-kit
OUT=C:/OHWorkspace/qvr-agents/round25/scratch/gb_sync3_$1
B="god;notarget;impulse 9;wait72;vr_geomodx_test find;wait10;wait72"
R="vr_geomodx_test perf rocket;vr_geomodx_test perfcheck r1 100"
S1="vr_geomod 1;vr_profile 1;map vrstart;wait150;$B;echo GB s1 vrstart r1 begin;$R;echo GB s1 vrstart r1 end"
S1="$S1;map e1m1;wait150;$B;echo GB s1 e1m1 r1 begin;$R;echo GB s1 e1m1 r1 end;echo gbsync: done;toggleconsole;quit"
S2="vr_geomod 0;vr_profile 1;map vrstart;wait150;god;notarget;impulse 9;wait72;echo GB s2 geomod on begin;vr_geomod 1;wait36;echo GB s2 geomod on end"
S2="$S2;vr_geomodx_test find;wait10;wait72;echo GB s2 vrstart r1 begin;$R;echo GB s2 vrstart r1 end;echo gbsync: done;toggleconsole;quit"
bash $KIT/run.sh --lto round25 -Clean -ExtraArgs "-gbglsync" -Script "$S1" -QuitOn "gbsync: done" \
  -Filter "GB |GBSYNC|GBFIRST.*world depth|blasts:|TIMEOUT|ENGINE|exit=" -Timeout 400 > ${OUT}_s1.log 2>&1
bash $KIT/run.sh --lto round25 -Clean -ExtraArgs "-gbglsync" -Script "$S2" -QuitOn "gbsync: done" \
  -Filter "GB |GBSYNC|GBFIRST.*world depth|blasts:|TIMEOUT|ENGINE|exit=" -Timeout 400 > ${OUT}_s2.log 2>&1
for f in ${OUT}_s1.log ${OUT}_s2.log; do
  echo "== $f"
  grep -a "GB \|world depth\|blasts:\|GBSYNC.*: [0-9][0-9]*[0-9]\.[0-9]* ms\|GBSYNC.*: [3-9]\.[0-9]* ms\|TIMEOUT\|ENGINE" $f \
    | grep -a -v "in swap\|map load\|map spawn" | cut -c1-175 | head -${2:-40}
done
echo "GB SYNC3 DONE $1"
