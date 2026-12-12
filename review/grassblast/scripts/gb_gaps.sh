#!/bin/bash
# grassblast, the coordinator's gaps (release exe, no timing): 1) a carve reset (a save from before the carves loaded
# after them; a restart) then a new carve, vr_grass_carve_check each time; 2) which maps have no grass; 3) the scope
# tree's grass lines after rocket 3 (vr_profile_dump). Usage: gb_gaps.sh <tag> -> scratch/gb_gaps_<tag>_{reset,maps,dump}.log
KIT=C:/OHWorkspace/qvr-kit
T=C:/OHWorkspace/qvr-agents/round25
P=$T/scratch/gb_gaps_$1
B="god;notarget;impulse 9;wait36;vr_geomodx_test find;wait10"
S="vr_geomod 1;map vrstart;wait150;$B;save gb_clean;wait10"
S="$S;vr_geomodx_test perf grenade;vr_geomodx_test perfcheck g 100;vr_geomodx_test perf ten;vr_geomodx_test perfcheck x 100;wait36;vr_grass_info;echo GBR carved;vr_grass_carve_check"
S="$S;load gb_clean;wait150;echo GBR reset by load;vr_grass_info;vr_grass_carve_check"
S="$S;$B;vr_geomodx_test perf grenade;vr_geomodx_test perfcheck g2 100;wait36;echo GBR carved again;vr_grass_info;vr_grass_carve_check"
S="$S;restart;wait150;echo GBR reset by restart;vr_grass_info;vr_grass_carve_check"
S="$S;$B;vr_geomodx_test perf grenade;vr_geomodx_test perfcheck g3 100;wait36;echo GBR carved after restart;vr_grass_carve_check;echo gbgaps: done;toggleconsole;quit"
bash $KIT/run.sh round25 -Script "$S" -QuitOn "gbgaps: done" -Filter "GBR |vr_grass_carve_check|carve refresh|ms in all|blasts:|TIMEOUT|ENGINE|exit=" -Timeout 400 > ${P}_reset.log 2>&1
S=""
for m in e1m2 e1m7 e2m1 e3m1 e4m1 dm2 dm4 end vrgeomodwater vrcalibration; do
  S="$S;map $m;wait30;echo GBM $m;vr_grass_info"
done
bash $KIT/run.sh round25 -Script "vr_geomod 1$S;echo gbgaps: done;toggleconsole;quit" -QuitOn "gbgaps: done" -Filter "GBM |streamed:|TIMEOUT|ENGINE|exit=" -Timeout 400 > ${P}_maps.log 2>&1
S="vr_geomod 1;vr_profile 1;map vrstart;wait150;$B;wait72;vr_geomodx_test perf rocket;vr_geomodx_test perfcheck r1 100;wait72;vr_geomodx_test perf rocket;vr_geomodx_test perfcheck r2 100"
S="$S;wait72;echo GBD r3 begin;vr_geomodx_test perf rocket;vr_geomodx_test perfcheck r3 100;vr_profile_report 1;echo GBD dump;vr_profile_dump;echo GBD end;echo gbgaps: done;toggleconsole;quit"
bash $KIT/run.sh round25 -Script "$S" -QuitOn "gbgaps: done" -Filter "GBD |grass|TIMEOUT|ENGINE|exit=" -Timeout 400 > ${P}_dump.log 2>&1
echo "GB GAPS DONE $1" > ${P}_done.log
