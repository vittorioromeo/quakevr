#!/bin/bash
# grassblast: the geomod suites that touch the grass and the world's draw, then the grass's own self-tests, then a
# save/load with carves and the carve check. Usage: gb_tests.sh <tag>  -> scratch/gb_tests_<tag>.log (verdict lines)
KIT=C:/OHWorkspace/qvr-kit
T=C:/OHWorkspace/qvr-agents/round25
L=$T/scratch/gb_tests_$1.log
: > $L
for s in geomodphys geomod geomodrender geomodsave geomodx; do
  echo "== $s" >> $L
  bash $T/Misc/quakevr/${s}_test.sh round25 2>&1 | grep -a -E "passed|failed|FAIL|TIMEOUT|ENGINE" | tail -6 >> $L
done
for c in vr_grass_test vr_grass_stream_test vr_cells_test; do
  echo "== $c" >> $L
  bash $KIT/run.sh round25 -Script "vr_geomod 1;map vrstart;wait15;god;$c" -QuitOn "$c: [0-9]+ passed, [0-9]+ failed" \
    -Filter "$c: [0-9]+ passed|FAIL|TIMEOUT|ENGINE" -Timeout 300 2>&1 | tail -4 >> $L
done
echo "== save/load with carves, carve check" >> $L
S="vr_geomod 1;map vrstart;wait150;god;notarget;impulse 9;wait72;vr_geomodx_test find;wait10"
S="$S;vr_geomodx_test perf grenade;vr_geomodx_test perfcheck g 100;vr_geomodx_test perf ten;vr_geomodx_test perfcheck x 100"
S="$S;wait36;echo GBS before;vr_grass_carve_check;save gb_carves;wait10;load gb_carves;wait150;echo GBS loaded;vr_grass_carve_check"
S="$S;vr_grass 0;wait5;vr_grass 1;wait20;echo GBS regrown;vr_grass_carve_check;echo gbsave: done;toggleconsole;quit"
bash $KIT/run.sh round25 -Script "$S" -QuitOn "gbsave: done" -Filter "GBS |vr_grass_carve_check|TIMEOUT|ENGINE" -Timeout 300 2>&1 | tail -8 >> $L
echo "GB TESTS DONE $1" >> $L
