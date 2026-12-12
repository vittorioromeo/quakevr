#!/bin/bash
# questr29: the PC's side of the hole-delay table: the Quest scenes' same commands on the tree's PC build, real time
# (the frames 1/72 s apart as the headset's), not exclusive (a ratio, not a timing claim). Output: scratch/qr29_pc_ref.out
T=C:/OHWorkspace/qvr-agents/docroll
KIT=C:/OHWorkspace/qvr-kit
O=$T/scratch/qr29_pc_ref.out
X=vr_geomodx_test
: > $O
mv $T/quakevr/xplat_e1m1.txt $T/quakevr/xplat_e1m1_loaded.txt $T/quakevr/xplat_e1m6.txt $T/quakevr/xplat_vrstart.txt $T/scratch/ 2>/dev/null
for mp in e1m1 vrstart; do
  S="vr_geomod 1;vr_geomod_protect 0;vr_blastmat 0;map $mp;wait15;god;notarget;impulse 9;wait72;$X find;wait30;vr_geomod_perf reset;$X perf none;echo QR T ${mp}_sweep;$X sweep 0 40 6;$X perfcheck ${mp}_sweep 100;vr_geomod_perf sum ${mp}_sweep;wait30;vr_geomod_perf reset;echo QR T ${mp}_sliverrocket;$X perf rocket;$X perfcheck ${mp}_sliverrocket 100;vr_geomod_perf sum ${mp}_sliverrocket;vr_geomod_net hash;toggleconsole;quit"
  bash $KIT/run.sh docroll -RealTime -Timeout 300 -Script "$S" -Filter "QR T|geomodx: (perf|sweep)|carveperf_|geomodnet_hash|passed, |exit=|TIMEOUT|ENGINE" 2>&1 | cut -c1-500 >> $O
  S="vr_geomod 1"
  for kind in rocket grenade triple; do
    S="$S;map $mp;wait15;god;notarget;impulse 9;wait72;$X find;wait10;vr_geomod_perf reset;echo QR T ${mp}_$kind;$X perf $kind;$X perfcheck ${mp}_$kind 100;vr_geomod_perf sum ${mp}_$kind"
  done
  bash $KIT/run.sh docroll -RealTime -Timeout 300 -Script "$S;toggleconsole;quit" -Filter "QR T|geomodx: (perf|sweep)|carveperf_|geomodnet_hash|passed, |exit=|TIMEOUT|ENGINE" 2>&1 | cut -c1-500 >> $O
done
echo "PC REF DONE" >> $O
