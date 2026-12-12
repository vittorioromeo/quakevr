#!/bin/bash
# questr29b item 1: the same crater shot by a build, for a pixel compare between builds (qb_shotcmp.py): e1m1's wall 0
# blasted by a rocket (geomodrender's scene), settled, 300 frames later, lit; with the insides as the rules give them
# (the concrete: its look's brightness 0.65) and forced to brick (its size 0.5: the texture coordinates' scale), on
# the PC's GL and under the Quest's ES profile. Usage: qb_shots.sh <tag>  -> scratch/qb_shots/<tag>/<scene>_<gl>.png
T=C:/OHWorkspace/qvr-agents/docroll
KIT=C:/OHWorkspace/qvr-kit
tag=$1
O=$T/scratch/qb_shots/$tag
mkdir -p $O
X=vr_geomodx_test
for scene in rules brick; do
  force=""; [ $scene = brick ] && force="vr_geomod_insides_force brick;"
  S="sv_random_seed 7;vr_particle_seed 7;vr_geomod 1;vr_geomod_protect 0;vr_geomod_lights 0;${force}map e1m1;wait15;god;notarget;impulse 9;$X find;$X view 0;wait30"
  S="$S;$X blastat 0;$X settle;$X view 0;wait300;$X viewcheck 0;screenshot;echo qbshots: done;toggleconsole;quit"
  for gl in pc es; do
    if [ $gl = es ]; then export QVR_GLES_COMPAT=1 QVR_GLES_CLIP_CONTROL=1; else unset QVR_GLES_COMPAT QVR_GLES_CLIP_CONTROL; fi
    bash $KIT/run.sh docroll -ExtraArgs "-flatscreenmode" -Clean -Script "$S" -QuitOn "qbshots: done" \
      -Filter "^geomodx_|qbshots|ENGINE|TIMEOUT|composed|full size in|shader errors" -Timeout 300 -Out "qb_${tag}_${scene}_${gl}.png" > $O/${scene}_${gl}.log 2>&1
    shots=$(grep -a -h 'full size in' $O/${scene}_${gl}.log | sed 's/.*full size in //' | tail -1 | tr -d '\r')
    f=$(ls -t "$shots"/*.png 2>/dev/null | head -1)
    [ -n "$f" ] && cp "$f" $O/${scene}_${gl}.png
    echo "$scene $gl: $(grep -a -c 'passed, 0 failed' $O/${scene}_${gl}.log) verdicts ok, $(grep -a -c 'TIMEOUT\|ENGINE' $O/${scene}_${gl}.log) bad, shot ${f:-NONE}"
  done
done
unset QVR_GLES_COMPAT QVR_GLES_CLIP_CONTROL
echo "QB SHOTS DONE $tag"
