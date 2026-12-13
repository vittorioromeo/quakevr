#!/bin/bash
# floodtime: what flooding craters costs a carve on the PC's mock headset (stereo), A (5950b077b0: geoflood m1, before
# m2's lit mesh) against B (this branch = origin/next + the cost readout). Both ThinLTO, the same readout patched into A
# (scratch/floodtime_edit1.py), run one after another in the kit's exclusive slot, real-time frames at 72.
#   bash scratch/floodtime_bench.sh <tag> <order, e.g. ABBA> <hall|e1m1> [explore]
# explore: one run of the worktree's normal build in a shared slot, fixed frames, a screenshot at each mark (no timing).
# A run: the map, the view on the pool's rim; mark c0 (no crater), then 30 carves by the pool, each waited for
# (`vr_geomodwater_test wet`: worked out, risen, 40 frames quiet, every joined carved point wet) and 10 frames more
# (the wave mesh's second build, when the rise ends); marks c1, c8, c30: 160 frames later the profile's report over
# the last 2 s (the frame's CPU and GPU with the floods on screen). Then `vr_geomod_water cost` (a row a carve) and
# `vr_geomod_perf sum` (the carve frames' own CPU). Every line kept: scratch/floodtime_bench_<tag>_<n>_<A|B>.txt.
KIT=C:/OHWorkspace/qvr-kit
WT=C:/OHWorkspace/qvr-agents/mp
TAG=${1:?tag}
ORDER=${2:?order}
MAP=${3:?hall or e1m1}
MODE=${4:-bench}
T=vr_geomodwater_test
SHOT=""
if [ "$MODE" = "explore" ]; then SHOT="screenshot;"; fi
mark() { echo "wait160;echo mark: $1;vr_profile_report 2;$SHOT"; }
if [ "$MAP" = "hall" ]; then
	# the test hall's pool, its west rim: geomodwater_test's eight (r1..r8), then the rest of a grid of 30
	PTS="212,-256,0 180,-256,0 150,-256,0 212,-216,0 212,-176,0 196,-256,-30 120,-256,0 160,-216,0"
	PTS="$PTS 180,-216,0 180,-176,0 180,-136,0 150,-176,0 150,-136,0 120,-216,0 120,-176,0 120,-136,0"
	PTS="$PTS 212,-136,0 212,-96,0 212,-56,0 180,-96,0 180,-56,0 150,-96,0 150,-56,0 120,-96,0 120,-56,0"
	PTS="$PTS 60,-176,0 90,-216,0 90,-176,0 90,-136,0 90,-96,0"
	START="map vrtesthall;wait15;god;notarget;$T viewat -80 -150 70 180 -170 0"
	CARVES=()
	for p in $PTS; do CARVES+=("$T carve ${p//,/ } 0 0 1"); done
else
	# e1m1's slime: the edge geomodwater_test finds, then rockets on the floor behind and along it
	START="map e1m1;wait15;god;notarget"
	CARVES=("$T blast slime edge;$T settle;$T edgeview 200 90 0")
	# (back,side pairs with a floor there, found by a first run; the last row's are tried: those with none carve nothing)
	for p in 45,0 45,-55 100,0 100,-55 100,-110 100,-165 100,-220 155,0 155,-55 155,-110 155,-165 155,-220 \
		210,0 210,-55 210,-110 210,-165 265,0 265,-55 320,0 320,-55 320,-110 320,-165 \
		320,-220 375,0 375,-55 375,-110 375,-165 375,-220 430,0; do
		CARVES+=("$T edgemore ${p//,/ }")
	done
fi
S="host_maxfps 72;vr_profile 1;vr_geomod 1;$START;wait60;$(mark c0)vr_geomod_perf reset;vr_geomod_water cost clear"
n=0
for c in "${CARVES[@]}"; do
	n=$((n + 1))
	if [ $n -gt 30 ]; then break; fi
	if [ $n -eq 1 ] && [ "$MAP" = "e1m1" ]; then S="$S;$c;wait10"; else S="$S;$c;$T wet;wait10"; fi
	if [ $n -eq 1 ] || [ $n -eq 8 ] || [ $n -eq 30 ]; then S="$S;$(mark c$n)echo marked"; fi
done
S="$S;vr_geomod_water cost;vr_geomod_perf sum $MAP;vr_geomod_water;echo bench: done;toggleconsole;quit"
if [ "$MODE" = "explore" ]; then
	OUT=$WT/scratch/floodtime_explore_${MAP}.txt
	bash $KIT/run.sh mp -Script "$S" -QuitOn "bench: done" -Filter "." -Timeout 600 -Out floodtime_explore_${MAP}.png >$OUT 2>&1
	grep -a -c "mark:" $OUT
	exit 0
fi
i=0
for c in $(echo "$ORDER" | grep -o .); do
	i=$((i + 1))
	cp $WT/scratch/floodtime_$c/ironwail.exe $WT/build/win-release-lto/ironwail.exe || exit 1
	OUT=$WT/scratch/floodtime_bench_${TAG}_${i}_$c.txt
	bash $KIT/run.sh --exclusive mp -RealTime -Script "$S" -QuitOn "bench: done" -Filter "." -Timeout 900 >$OUT 2>&1
	echo "== $TAG $i $c: $(grep -a -c "mark:" $OUT) marks, $(grep -a -c "^geomodwater_cost: carve" $OUT) carve rows $(grep -a -i -o "low-impact[^.]*" $OUT | head -1)"
done
cp $WT/scratch/floodtime_B/ironwail.exe $WT/build/win-release-lto/ironwail.exe
echo "BENCH $TAG DONE"
