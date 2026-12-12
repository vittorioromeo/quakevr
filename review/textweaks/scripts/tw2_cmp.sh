#!/bin/bash
# textweaks: tw2_cmp.sh <tag>: e1m1, vrstart and e1m1 with replacement textures (qrp), fixed 1/72 s frames; flat: four
# turned views, the mock headset's mirror: one. What moves by chance (entities' flames, particles, foam dots) off, the
# world, sky, water, grass, moss and light as they are. Kept as scratch/cmp/<tag>_<map>_<mode><k>.png
W=C:/OHWorkspace/qvr-agents/fs6base
R=/c/OHWorkspace/qvr-kit/run.sh
mkdir -p $W/scratch/cmp
OFF="r_drawentities 0;r_particles 0;vr_particles 0;vr_fire_particles 0;vr_water_foam 0;vr_water_foam_on 0;vr_water_foam_particles 0;vr_amb_motes 0;vr_amb_flies 0;vr_amb_embers 0"
V="vr_screenshot_frames 1;wait6"
T="+right;wait30;-right;wait12"
TAG=$1
shots() { # <map> <label> <mode> <views> [args]
	local m="$1" l="$2" mode="$3" v="$4"; shift 4
	bash $R fs6base -Low -Clean -Script "$OFF;vr_mock_eye_size 1024;map $m;wait80;god;notarget;wait30;$v;toggleconsole;quit" \
		-Filter "rror|CRASH|too old" -Timeout 240 "$@" | grep -v "^$" | grep -v "^exit=0" | tail -8
	local k=0
	for f in $W/quakevr/screenshots/*.png; do
		k=$((k+1)); mv "$f" $W/scratch/cmp/${TAG}_${l}_$mode$k.png
	done
	echo "== $TAG $l $mode: $k views"
}
for c in "e1m1 e1m1 qbase" "vrstart vrstart qbase" "e1m1 qrp qrp"; do
	set -- $c
	shots $1 $2 flat "$V;$T;$V;$T;$V;$T;$V" -Base $3 -ExtraArgs "-flatscreenmode"
	shots $1 $2 mock "$V" -Base $3
done
echo "== CMP DONE $TAG"
