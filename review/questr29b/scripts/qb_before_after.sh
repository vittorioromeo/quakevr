#!/bin/bash
# questr29b item 1: the "before" shots (the parent commit's renderer sources built, shot, the committed ones put back
# and built again), a second set of the new build (the scene's own noise), then the compare and the two PC tests.
# Output: scratch/qb_before_after.out, ended by "QB BA DONE".
T=C:/OHWorkspace/qvr-agents/docroll
S=$T/scratch
O=$S/qb_before_after.out
FILES="Quake/gl_rmain.c Quake/gl_shaders.h Quake/glquake.h Quake/r_world.c Quake/vr/vr_api_render.h Quake/vr/vr_geomod_rock.cpp Quake/vr/vr_glsl.h Quake/vr/vr_glsl_world.h"
: > $O
cd $T
[ -z "$(git status --short --untracked-files=no)" ] || { echo "tree not clean: commit first" >> $O; echo "QB BA DONE" >> $O; exit 1; }
git checkout HEAD~1 -- $FILES
bash C:/OHWorkspace/qvr-kit/build.sh docroll 2>&1 | tail -1 >> $O
bash $S/qb_shots.sh old >> $O 2>&1
git checkout HEAD -- $FILES
git status --short --untracked-files=no | head -3 >> $O
bash C:/OHWorkspace/qvr-kit/build.sh docroll 2>&1 | tail -1 >> $O
bash $S/qb_shots.sh new2 >> $O 2>&1
python $S/qb_shotcmp.py >> $O 2>&1
echo "== geomodrender_test" >> $O
bash Misc/quakevr/geomodrender_test.sh docroll 2>&1 | grep -aE "FAIL|passed, [0-9]+ failed|TIMEOUT|ENGINE" | cut -c1-200 | tail -8 >> $O
echo "== gles_render_test" >> $O
bash Misc/quakevr/gles_render_test.sh docroll 2>&1 | grep -aE "FAIL|passed, [0-9]+ failed|TIMEOUT|ENGINE|shader errors" | cut -c1-200 | tail -12 >> $O
echo "QB BA DONE" >> $O
