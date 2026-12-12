#!/bin/bash
# geomodphys_test.sh <agent> [--shots] -- the carved world's physics, light and grass (geomodphys; DEFORMATION.md
# "Path 3", vr_box3d_carve.cpp, vr_lighting.cpp's carved discard, vr_carvedecor.hpp), headless, one engine run of the
# self-test's phases (vr_geomodphys_test, vr_geomodphys_test.cpp):
#   e1m1  seam, seamgo, seamcheck, then seamwhole and the same (geomodbox3d): a pickup slid across a seam of the
#         level's Box3D chunks rests where it does with the level one shape (vr_box3d_level_chunk 0); floorwait and
#         wallwait: the carve made again only the chunks it met.
#   e1m1  floor, floorwait, floorcheck: a blast on the floor; Box3D's level shape made again (a line down the crater
#         passes, one 160 away meets the floor); a pickup dropped over it lies in the crater, under the old floor;
#         light: the head torch over the crater, its shadow tiles drawn with the carve's discard;
#         wall, wallwait, wallcheck: a hole through a thin wall; a line through it passes, one beside it stops; a
#         pickup thrown at it goes through.
#   e1m3  grass, grassblast, grasscheck: a blast on the widest grassy floor; the blades in its middle gone, those 100
#         units out all there; grassundo, grassundoback, grassundocheck: a piece of the carved floor removed (its
#         blades left out), the removal undone (the brush tool's undo): its blades shown again in place; moss, mosscheck: a moss strand's ceiling carved, the strands there gone, those 200
#         units away as they were; webs, webscheck: a cobweb's surfaces carved, it is gone, those 200 away stay.
# --shots: screenshots too (scratch/geomodphys_shots.png): the torch into the floor crater, through the hole, the grass
# crater.
# Prints PASS/FAIL per check; exits 1 on a failure.
AGENT=$1; KIT=${KIT:-C:/OHWorkspace/qvr-kit}
source "$(dirname "$0")/qvrtest.sh"
T=vr_geomodphys_test
SHOT=""; OUT=()
if [ "$2" = "--shots" ]; then SHOT="screenshot;"; OUT=(-Out geomodphys_shots.png -Clean); fi
log=$(bash $KIT/run.sh $AGENT -Script "vr_geomod 0;map e1m1;wait15;$T geomodoff;vr_geomod 1;map e1m1;wait15;god;notarget;$T seam;$T seamgo;$T seamcheck;\
map e1m1;wait15;god;notarget;$T seamwhole;$T seamgo;$T seamcheck;vr_box3d_level_chunk 1024;\
map e1m1;wait15;god;notarget;vr_flashlight 2;$T floor;$T floorwait;\
$T floorcheck;$T lightstart;$T viewfloor;wait10;$T light;${SHOT}$T wall;$T wallwait;$T wallcheck;$T viewwall;wait10;\
${SHOT}map e1m3;wait15;god;notarget;$T grass;wait30;$T grassclips;wait;$T grassclips;wait;$T grassclips;wait;$T grassclips;wait;$T grassclips;wait;$T grassclips;wait90;$T grassblast;wait10;$T grasscheck;wait90;$T grassclipscheck;$T viewgrass;wait10;${SHOT}$T grassundo;wait10;$T grassundoback;wait10;$T grassundocheck;\
$T moss;wait10;$T mosscheck;vr_amb_webs 3;wait30;$T webs;wait10;$T webscheck;toggleconsole;quit" "${OUT[@]}" \
	-Filter "^geomodphys" -QuitOn "geomodphys_webscheck: \d+ passed" -Timeout 300 2>&1 | tr -d '\r')
echo "$log" | grep -a "^geomodphys: \|FAIL"
for p in geomodoff seam seamgo seamcheck seamwhole seamgo_whole seamcheck_whole floor floorwait floorcheck light wall wallwait wallcheck grass grassblast grasscheck grassclipscheck grassundo grassundoback grassundocheck moss mosscheck webs webscheck; do
	expect_verdict "$log" "geomodphys_$p" "vr_geomodphys_test $p"
done
verdict
exit $fail
