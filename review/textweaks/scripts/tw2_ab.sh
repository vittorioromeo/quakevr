#!/bin/bash
# tw2_ab.sh [rounds=4]: textweaks' PC cost: next (A) against the branch with no look (N0), 12 (NS) and all 95 textures of
# e1m1 and vrstart (NA), interleaved A N0 NS NA | NA NS N0 A..., real time, ThinLTO, exclusive (waits for his game), the
# mock headset; per launch one map: its load (the start-up log's) and three 5 s windows of vr_profile_report.
# Output: scratch/tw2_ab.out; the medians: tw2_ab_table.py.
W=C:/OHWorkspace/qvr-agents/fs6base; KIT=C:/OHWorkspace/qvr-kit
EXE=$(ls -t $W/build/win-*lto*/ironwail.exe | head -1)
O=$W/scratch/tw2_ab.out; : > $O
L=$KIT/scratch/pcprof.lock
[ -e $L ] && { echo "TWAB BUSY: $(head -1 $L)" | tee -a $O; echo "TWAB DONE" >> $O; exit 1; }
echo "textweaks: PC cost A/B, from $(date +%T), under 40 min" > $L
trap 'mv $L $W/scratch/old_pcprof_textweaks.lock; echo "TWAB DONE" >> $O' EXIT
for f in none some all; do cp $W/scratch/twq_files/twq_$f.txt $W/quakevr/data/texture_tweaks_test.txt.$f; done
run() { # <variant> <map>
	local e=B t=""
	case $1 in
		A) e=A ;;
		N0) t="vr_textweaks_file data/texture_tweaks_test.txt.none;vr_textweaks_reload;" ;;
		NS) t="vr_textweaks_file data/texture_tweaks_test.txt.some;vr_textweaks_reload;" ;;
		NA) t="vr_textweaks_file data/texture_tweaks_test.txt.all;vr_textweaks_reload;" ;;
	esac
	cp $W/scratch/tw_$e.exe $EXE
	echo "TWAB $1 $2 $(date +%T)" >> $O
	local w="wait360;vr_profile_report 5"
	bash $KIT/run.sh --exclusive fs6base -Lto -RealTime -Timeout 240 \
		-Script "vr_dynres 0;vr_profile 1;${t}map $2;wait15;god;notarget;wait400;$w;$w;$w;echo twabdone;toggleconsole;quit" -QuitOn "twabdone" \
		-Filter "map load .*end|^frame |CPU busy .less|vr_textweaks_reload|vr_profile_report|TIMEOUT|ENGINE" >> $O 2>&1
}
for ((i = 0; i < ${1:-4}; i++)); do
	if ((i % 2)); then o="NA NS N0 A"; else o="A N0 NS NA"; fi
	for m in e1m1 vrstart; do for v in $o; do run $v $m; done; done
done
