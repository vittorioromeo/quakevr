#!/bin/bash
# geomodbatch_test.sh <agent> -- the carved world's pieces drawn in the world's draws on the bound path (geomodbatch;
# ROUND28 "geomodbatch"): under the Quest's Vulkan profile (-vkmobile: the world's textures in arrays, the arrays'
# merge), e1m1 carved by 30 blasts (vr_geomodx_test capfill 30), then vr_world_texarrays_report and the left eye
# (vr_eyeshot 1, from 112 units off the first blasted wall: vr_geomodx_test view 0) with the arrays on, then the same frame's scene with them off (vr_world_texarrays 0: a draw a texture,
# the bound path as before). Checks: the pieces merge (calls alone at most 5% of the calls in the draws of many: before
# geomodbatch every piece's texture was a draw of its own: ~1100 after the same carve seen from the start); the bound path's calls left are few (the cut
# faces' built-in rock is in the arrays: at most 40); the eye with the arrays the same as without (pixels moved by more
# than 60 of 765 under 0.5%, mean difference under 1 per channel: each piece's texture, layer and place right).
# Prints PASS/FAIL lines and `geomodbatch: N passed, M failed`; exits 1 on a failure.
AGENT=${1:-quest}
source "$(dirname "$0")/qvrtest.sh"
QT_NAME=geomodbatch
S=$TREE/scratch/geomodbatch; mkdir -p "$S/on" "$S/off"
GAME=$KIT/bases/$AGENT/qbase${QVR_LANE:+.lane$QVR_LANE}/quakevr
: > "$S/on/eye.png"; : > "$S/off/eye.png" # (this run's, not an earlier one's: emptied until copied)
started="$S/started"; touch "$started"
SCRIPT="sv_random_seed 7; vr_particle_seed 7; vr_map_seed 7; vr_taa 0; vr_geomod 1; map e1m1; wait15; god; notarget; vr_geomodx_test find; vr_geomodx_test capfill 30; wait600; vr_geomodx_test view 0; wait30; vr_world_texarrays_report; vr_eyeshot 1; wait3; vr_world_texarrays 0; wait3; vr_world_texarrays_report; vr_eyeshot 1; wait3; echo geomodbatch run done; toggleconsole; quit"
bash "$KIT/run.sh" "$AGENT" -ExtraArgs "-vkmobile" -Timeout 600 -Filter "world arrays|vr_world_texarrays:|geomodx: cap|Wrote|rror" -QuitOn "geomodbatch run done" -Script "$SCRIPT" > "$S/run.log" 2>&1
shots=$(ls -t "$GAME"/eyeshots/*_L.png 2>/dev/null | head -2)
newest=$(echo "$shots" | sed -n 1p); older=$(echo "$shots" | sed -n 2p)
[ -n "$older" ] && [ "$older" -nt "$started" ] && cp "$older" "$S/on/eye.png"
[ -n "$newest" ] && [ "$newest" -nt "$started" ] && cp "$newest" "$S/off/eye.png"
grep -a "geomodx: cap\|world arrays last frame" "$S/run.log"
read -r _ _ _ _ many _ _ _ calls _ _ _ alone _ bound _ < <(grep -a "^world arrays last frame" "$S/run.log" | head -1)
offOn=$(grep -ac "^vr_world_texarrays: off" "$S/run.log")
python "$TREE/Misc/quakevr/render_image_check.py" "$S/on" "$S/off" > "$S/check.txt" 2>&1
read -r _ diff moved _ _ < <(grep "^eye " "$S/check.txt")
echo "eye on/off: mean diff $diff, moved $moved"
check $([ "${calls:-0}" -ge 150 ] && echo 1 || echo 0) "the carve's pieces drawn from the arrays (${calls:-?} calls in ${many:-?} draws of many; measured 354)"
check $([ -n "$alone" ] && [ "$alone" -le $(( ${calls:-0} / 20 )) ] && echo 1 || echo 0) "calls alone at most 5% of them (${alone:-?})"
check $([ -n "$bound" ] && [ "$bound" -le 40 ] && echo 1 || echo 0) "calls on the bound path at most 40 (${bound:-?}; the cut faces' rock in the arrays)"
check $([ "${offOn:-0}" -ge 1 ] && echo 1 || echo 0) "the second eye with the arrays off (vr_world_texarrays_report: off)"
check $(python -c "import sys; d,m=float(sys.argv[1]),float(sys.argv[2]); print(1 if 0<=d<1 and 0<=m<0.005 else 0)" "${diff:--1}" "${moved:--1}") "the eye the same with the arrays as without (mean ${diff:-?}, moved ${moved:-?})"
if grep -aq "^world arrays last frame: 0 draws of many, 0 calls in them" "$S/run.log"; then
    check 1 "no stale merged draws after switching arrays off"
else
    check 0 "no stale merged draws after switching arrays off"
fi
verdict
exit $fail
