#!/bin/bash
# questr29b item 1: the look is still read live -- the brick scene of qb_shots.sh with the brick inside's brightness
# set to 0.3 and its size to 1 after the carve settled (the shot must differ from the default's), PC and ES.
T=C:/OHWorkspace/qvr-agents/docroll
KIT=C:/OHWorkspace/qvr-kit
O=$T/scratch/qb_shots/live
mkdir -p $O
X=vr_geomodx_test
S="sv_random_seed 7;vr_particle_seed 7;vr_geomod 1;vr_geomod_protect 0;vr_geomod_lights 0;vr_geomod_insides_force brick;map e1m1;wait15;god;notarget;impulse 9;$X find;$X view 0;wait30"
S="$S;$X blastat 0;$X settle;$X view 0;wait300;vr_geomod_look_brick_bright 0.3;vr_geomod_look_brick_scale 1;wait10;$X viewcheck 0;screenshot;echo qbshots: done;toggleconsole;quit"
for gl in pc es; do
  if [ $gl = es ]; then export QVR_GLES_COMPAT=1 QVR_GLES_CLIP_CONTROL=1; else unset QVR_GLES_COMPAT QVR_GLES_CLIP_CONTROL; fi
  bash $KIT/run.sh docroll -ExtraArgs "-flatscreenmode" -Clean -Script "$S" -QuitOn "qbshots: done" \
    -Filter "^geomodx_|qbshots|ENGINE|TIMEOUT|full size in|look_brick|nknown command" -Timeout 300 > $O/brick_$gl.log 2>&1
  shots=C:/OHWorkspace/qvr-kit/bases/docroll/qbase/quakevr/screenshots
  f=$(ls -t "$shots"/*.png 2>/dev/null | head -1)
  [ -n "$f" ] && cp "$f" $O/brick_$gl.png
  grep -a "nknown command\|look_brick" $O/brick_$gl.log | head -3
done
unset QVR_GLES_COMPAT QVR_GLES_CLIP_CONTROL
python $T/scratch/qb_shotcmp_live.py
