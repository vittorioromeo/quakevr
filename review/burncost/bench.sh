#!/bin/bash
# burncost: what unlit and burning moss and cobwebs cost on the PC's mock headset (stereo), before burnfire against now.
#   bash review/burncost/bench.sh <tag> <order, e.g. ABBAABBA> [flat]
# A = scratch/burncost_A/ironwail.exe (origin/next before burnfire, 4aecf8455e, plus the profile's rows and the two debug
# arguments: scratch/burncost_lto.sh), B = scratch/burncost_B/ironwail.exe (this branch); both ThinLTO, run one after
# another in the kit's exclusive slot, real-time frames. A script's `wait` is 1/72 s there whatever the frame rate
# (measured: vr_walltime prints when each mark really was), so the waits are seconds times 72.
# Each run: vrstart's mossy ledge (3900 strands and 7 webs in view), 3.5 s as it is, then
#   mark base : the profile's report over the last 3 s: unlit moss and webs on screen (the idle cost)
#   a blast's burn twice as wide at the strands (898 alight) and every web within 1500 units set on fire (29)
#   mark burn1: 1.1 s on, the report over the last 1 s (the webs alight in both; A's moss all orange, B's front going out)
#   mark burn2: 2 s more, the report over the last 2 s (B's moss alight; A's charred after 1.8 s)
# Every line is kept (review/burncost/bench_rows.py reads the reports' rows).
KIT=C:/OHWorkspace/qvr-kit
WT=C:/OHWorkspace/qvr-agents/mp
TAG=${1:?tag}
ORDER=${2:?order}
MODE=${3:-stereo}
ARGS=""
if [ "$MODE" = "flat" ]; then ARGS="-flatscreenmode"; fi
PLACE="host_maxfps 72;vr_burnfx_glow 1;vr_profile 1;map vrstart;wait60;god;notarget;noclip;setpos -238 -576 185 0 135 0"
i=0
for c in $(echo "$ORDER" | grep -o .); do
	i=$((i + 1))
	cp $WT/scratch/burncost_$c/ironwail.exe $WT/build/win-release-lto/ironwail.exe || exit 1
	S="$PLACE;wait252;echo mark: base;vr_profile_report 3"
	S="$S;vr_moss_burn_here 2 40;vr_amb_webs_burn_nearest all 1500;vr_walltime ignite"
	S="$S;wait79;vr_walltime burn1;echo mark: burn1;vr_profile_report 1"
	S="$S;wait144;vr_walltime burn2;echo mark: burn2;vr_profile_report 2"
	S="$S;wait20;echo bench: done;toggleconsole;quit"
	OUT=$WT/scratch/burncost_bench_${TAG}_${i}_$c.txt
	bash $KIT/run.sh --exclusive mp -RealTime -ExtraArgs "$ARGS" -Script "$S" -QuitOn "bench: done" -Filter "." -Timeout 900 >$OUT 2>&1
	echo "== $TAG $i $c: $(grep -a -c "mark:" $OUT) marks $(grep -a -i -o "low-impact[^.]*" $OUT | head -1)"
done
cp $WT/scratch/burncost_B/ironwail.exe $WT/build/win-release-lto/ironwail.exe
python $WT/review/burncost/bench_rows.py $TAG --swing
echo "BENCH $TAG DONE"
