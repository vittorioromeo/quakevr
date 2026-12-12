#!/bin/bash
# grassblast: a map's first, second and later blasts (rocket x3 at one wall, a grenade, a triple, ten), each one's
# worst frame (geomodx perf), the profile's grass rows, and vr_grass_info's "carve refresh" lines.
# Usage: gb_blast.sh <tag> [map] [tree] [extra run.sh flag e.g. --exclusive]  -> <round25>/scratch/gb_blast_<tag>.log
KIT=C:/OHWorkspace/qvr-kit
OUTDIR=C:/OHWorkspace/qvr-agents/round25/scratch
TAG=$1
MAP=${2:-vrstart}
TREE=${3:-round25}
MODE=${4:---lto}
L=$OUTDIR/gb_blast_$TAG.log
S="vr_geomod 1;vr_profile 1;vr_profile_hitch 0.2;vr_walltime gbload0;map $MAP;vr_walltime gbload1;wait150;god;notarget;impulse 9;wait72"
S="$S;vr_geomodx_test find;wait10;vr_grass_info;vr_walltime gbready"
for b in "r1 rocket" "r2 rocket" "r3 rocket" "g1 grenade" "t1 triple" "x1 ten"; do
  set -- $b
  S="$S;wait72;echo GB $1 begin;vr_geomodx_test perf $2;vr_geomodx_test perfcheck $1 100;vr_profile_report 1;vr_grass_info;echo GB $1 end"
done
S="$S;wait72;vr_profile_report 1;echo GB idle end;vr_grass_info;vr_grass_carve_check;echo gbblast: done;toggleconsole;quit"
bash $KIT/run.sh $MODE $TREE -Clean -Script "$S" -QuitOn "gbblast: done" \
  -Filter "GB |vr_grass_carve_check|gbload|gbready|carve refresh|streamed:|geomodx: perf|^frame |^  grass |^  render other|^  carve|^  geomod|vr_profile_report:|TIMEOUT|ENGINE|exit=" -Timeout 400 > $L 2>&1
grep -a -c "" $L
echo "GB BLAST DONE $TAG"
