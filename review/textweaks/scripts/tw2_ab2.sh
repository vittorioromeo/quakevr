#!/bin/bash
# tw2_ab2.sh [blocks=4]: e1m1 only, next (A) against the branch with nothing tweaked (N0: its own file, as shipped), blocks
# of A N0 N0 A / N0 A A N0, with every row of vr_profile_report. Output: scratch/tw2_ab2.out; tw2_ab2_table.py.
W=C:/OHWorkspace/qvr-agents/fs6base; KIT=C:/OHWorkspace/qvr-kit
EXE=$(ls -t $W/build/win-*lto*/ironwail.exe | head -1)
O=$W/scratch/tw2_ab2.out; : > $O
L=$KIT/scratch/pcprof.lock
[ -e $L ] && { echo "TWAB BUSY: $(head -1 $L)" | tee -a $O; echo "TWAB DONE" >> $O; exit 1; }
echo "textweaks: PC cost A/B on e1m1, from $(date +%T), under 15 min" > $L
trap 'mv $L $W/scratch/old_pcprof_textweaks2.lock; echo "TWAB DONE" >> $O' EXIT
run() {
	local e=B; [ $1 = A ] && e=A
	cp $W/scratch/tw_$e.exe $EXE
	echo "TWAB $1 e1m1 $(date +%T)" >> $O
	local w="wait360;vr_profile_report 5"
	bash $KIT/run.sh --exclusive fs6base -Lto -RealTime -Timeout 240 \
		-Script "vr_dynres 0;vr_profile 1;map e1m1;wait15;god;notarget;wait400;$w;$w;$w;echo twabdone;toggleconsole;quit" -QuitOn "twabdone" \
		-Filter "map load .*end|[0-9.]+% |CPU busy .less|TIMEOUT|ENGINE" >> $O 2>&1
}
for ((i = 0; i < ${1:-4}; i++)); do
	if ((i % 2)); then o="N0 A A N0"; else o="A N0 N0 A"; fi
	for v in $o; do run $v; done
done
