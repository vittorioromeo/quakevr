#!/bin/bash
# grassblast: ABBA on vrstart (A: next + the measuring, B: the fix), the blast script each, exclusive runs under the
# PC timing lock; then A, B on a second map. Usage: gb_abba.sh <prefix> [second map]
KIT=C:/OHWorkspace/qvr-kit
T=C:/OHWorkspace/qvr-agents/round25
LOCK=$KIT/scratch/pcprof.lock
if [ -f $LOCK ]; then echo "timing lock held: $(cat $LOCK)"; exit 3; fi
echo "grassblast (round25): ABBA of the first blast on vrstart, started $(date +%H:%M)" > $LOCK
i=0
for c in A B B A; do
  i=$((i+1))
  bash $T/scratch/gb_keep_exe.sh use $c
  bash $T/scratch/gb_blast.sh ${1}_${i}_${c} vrstart round25 --exclusive
done
M2=${2:-e1m1}
for c in A B; do
  bash $T/scratch/gb_keep_exe.sh use $c
  bash $T/scratch/gb_blast.sh ${1}_${M2}_${c} $M2 round25 --exclusive
done
bash $T/scratch/gb_keep_exe.sh use B
mv $LOCK $T/scratch/old_pcprof_$(date +%H%M%S).lock
echo "ABBA DONE $1"
