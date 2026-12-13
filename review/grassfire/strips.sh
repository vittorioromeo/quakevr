#!/bin/bash
# grassfire: strips of burning grass over time, the same cameras before and after the change.
#   bash scratch/grassfire_strips.sh <before|after> [variant ...]
# Variants: night day (r_fullbright) sun (vrdestruct) hdr stereo gles torch (default: all). Each writes review/grassfire/<label>_<variant>.png:
# before the burn, then 0.15, 0.5, 1.0, 1.8 and 3.0 s after an explosion's burn 96 ahead on vrstart's lawn
# (torch: vr_burnfx_scene grass, its own four pictures: before, catching, mid-burn, after).
KIT=C:/OHWorkspace/qvr-kit
WT=C:/OHWorkspace/qvr-agents/mp
LABEL=${1:-after}
shift
VARIANTS="$@"
if [ -z "$VARIANTS" ]; then VARIANTS="night day sun hdr stereo gles torch"; fi
mkdir -p $WT/review/grassfire

BURN="screenshot;wait5;vr_grass_burn_here 1.5;wait11;screenshot;wait25;screenshot;wait36;screenshot;wait58;screenshot;wait86;screenshot;wait5;echo strip: done;toggleconsole;quit"
PLACE="map vrstart;wait60;god;notarget;setpos 790 556 240 0 90 0;wait90"

one() { # <variant> <extra args> <script>
	bash $KIT/run.sh mp -ExtraArgs "$2" -Clean -Script "$3" -QuitOn "strip: done|vr_burnfx_scene: done|vr_burnfx_scene: gave up|vr_burnfx_scene: no " \
		-Filter "vr_grass_burn_here|vr_burnfx_scene|composed|ENGINE|TIMEOUT|strip:" -Timeout 300 \
		-Out "$WT/review/grassfire/${LABEL}_$1.png" 2>&1 | cut -c1-200 | tail -5
}

for v in $VARIANTS; do
	echo "== $LABEL $v"
	case $v in
	night) one night "-flatscreenmode" "vr_taa 0;$PLACE;$BURN" ;;
	day) one day "-flatscreenmode" "vr_taa 0;r_fullbright 1;$PLACE;$BURN" ;;
	hdr) one hdr "-flatscreenmode" "vr_taa 0;vr_flat_hdr_force 1;$PLACE;$BURN" ;;
	stereo) one stereo "" "vr_taa 0;$PLACE;$BURN" ;;
	gles) one gles "-flatscreenmode -glescompat" "vr_taa 0;$PLACE;$BURN" ;;
	torch) one torch "" "vr_taa 0;map vrstart;wait60;god;notarget;setpos 790 556 240 0 90 0;wait90;vr_burnfx_scene grass 46 7 1 790 652 215 90 18" ;;
	sun) one sun "-flatscreenmode" "vr_taa 0;map vrdestruct;wait60;god;notarget;setpos -200 220 40 15 0 0;wait90;$BURN" ;;
	esac
done
ls $WT/review/grassfire/
