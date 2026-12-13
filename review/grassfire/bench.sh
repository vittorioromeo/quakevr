#!/bin/bash
# grassfire: what a whole field burning costs, A (the look before: scratch/grassfire_A/ironwail.exe) against B (now:
# scratch/grassfire_B/ironwail.exe), both ThinLTO, interleaved, real-time frames on the mock headset or flat.
#   bash scratch/grassfire_bench.sh <order, e.g. ABBA> <flat|stereo> [scale 5.5]
# Each run: vrdestruct's lawn from the strips' camera, 3 s of the lawn as it is ("base"), then one blast's burn `scale`
# rockets wide and the profile's report over the seconds most of it is alight ("burn": A 0.2..1.7 s after the blast,
# B 1.5..3.5 s). Lines: <run> <A|B> <base|burn> frame cpu/gpu ms, and the grass rows.
# Flat is held at 72 frames a second (host_maxfps). The mock headset is not paced in real time (about 1.43 ms a frame
# here): its waits are that many more frames (x9.72).
KIT=C:/OHWorkspace/qvr-kit
WT=C:/OHWorkspace/qvr-agents/mp
ORDER=$1
MODE=${2:-flat}
SCALE=${3:-5.5}
ARGS=""
if [ "$MODE" = "flat" ]; then ARGS="-flatscreenmode"; fi
i=0
for c in $(echo "$ORDER" | grep -o .); do
	i=$((i + 1))
	cp $WT/scratch/grassfire_$c/ironwail.exe $WT/build/win-release-lto/ironwail.exe || exit 1
	if [ "$c" = "A" ]; then W1=122; WIN=1.5; else W1=252; WIN=2; fi
	BASE=300
	if [ "$MODE" = "stereo" ]; then
		W1=$((W1 * 972 / 100))
		BASE=2500
	fi
	S="host_maxfps 72;vr_profile 1;map vrdestruct;wait60;god;notarget;setpos -200 220 40 15 0 0;wait$BASE;echo mark: base;vr_profile_report 3"
	S="$S;vr_grass_burn_here $SCALE;wait$W1;echo mark: burn;vr_profile_report $WIN;vr_grass_info;wait400;echo bench: done;toggleconsole;quit"
	OUT=$WT/scratch/grassfire_bench_${MODE}_${i}_$c.txt
	bash $KIT/run.sh --exclusive mp -RealTime -ExtraArgs "$ARGS" -Script "$S" -QuitOn "bench: done" \
		-Filter "mark:|vr_profile_report|^frame |^grass|^  grass|ms a frame|burn map|ENGINE|TIMEOUT|^[a-z ]+ +[0-9.]+ +[0-9.]+ +[0-9.]+%" -Timeout 300 >$OUT 2>&1
	echo "== $i $c $MODE"
	grep -E "mark:|^frame |grass|burn map|ENGINE|TIMEOUT" $OUT | cut -c1-150
done
echo "AB DONE"
