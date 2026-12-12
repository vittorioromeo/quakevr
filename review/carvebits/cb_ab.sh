#!/bin/bash
# cb_ab.sh [rounds=4] -- carvebits' A/B: the carve work a frame and the pool's merge job, next's build (A) against the
# branch's (B), interleaved A B B A, real time, exclusive (run.sh waits for his game). First, both ThinLTO builds of this
# tree kept aside:
#   git checkout <base> -- Quake; build.sh round25 --lto; cp $EXE scratch/cb_A.exe; git checkout HEAD -- Quake;
#   build.sh round25 --lto; cp $EXE scratch/cb_B.exe
# Output: scratch/cb_ab.out (carveperf_* lines, each after its "CBAB <build> <scenario>"); cb_ab_table.py: the medians.
W=C:/OHWorkspace/qvr-agents/round25; KIT=C:/OHWorkspace/qvr-kit; X=vr_geomodx_test
EXE=$(ls $W/build/win-*lto*/ironwail.exe | head -1)
O=$W/scratch/cb_ab.out; : > $O
N=${1:-4}
run() {
	cp $W/scratch/cb_$1.exe $EXE
	local S="vr_geomod 1;vr_geomod_protect 0;vr_blastmat 0"
	for mp in e1m1 vrstart; do
		S="$S;map $mp;wait15;god;notarget;impulse 9;wait72;$X find;wait30;vr_geomod_perf reset;echo CBAB $1 sweep_$mp;$X perf none;$X sweep 0 40 6;$X perfcheck sweep_$mp 100;vr_geomod_perf sum sweep_$mp"
	done
	S="$S;map vrstart;wait15;god;notarget;impulse 9;wait72;$X find;wait10;vr_geomod_perf reset;echo CBAB $1 ten;$X perf ten;$X perfcheck ten 100;vr_geomod_perf sum ten"
	bash $KIT/run.sh --exclusive round25 -Lto -RealTime -Timeout 300 -Script "$S;echo cbabdone;toggleconsole;quit" -QuitOn "cbabdone" \
		-Filter "CBAB|carveperf_|TIMEOUT|ENGINE" >> $O 2>&1
}
for ((i = 0; i < N; i++)); do
	if ((i % 2)); then run B; run A; else run A; run B; fi
done
echo "CBAB DONE" >> $O
