#!/bin/bash
# split_upscale_test.sh <agent> [shots folder] -- splitdlss (Quake/vr/vr_splitupscale_test.cpp; TEMPORAL.md 9a.9): DLSS
# and FSR in flat splitscreen, 2 and 4 seats in a coop game on e1m1 (maxplayers 4, -flatscreenmode, fast mode):
#  - DLSS (Quality; needs an RTX card, the module built with the DLSS SDK and nvngx_dlss.dll next to the exe): each
#    seat's tile through its own DLSS feature every frame, the output its tile's view, the render size the mode's, its
#    history never restarted (the seats look 90 degrees apart: a shared one would restart at every tile);
#  - FSR (Render Scale 0.75, flat TAA on): each tile resampled by FSR from its render size into its view, its own TAA
#    history at that size, never restarted.
# Each run's screenshot: <shots folder>/split_upscale_<mode>_<n>seats.png (default: the worktree's scratch folder).
# Each run ends on "split_upscale_test: N passed, M failed"; then "split_upscale_test.sh: N passed, M failed".
AGENT=${1:?agent}
KIT=C:/OHWorkspace/qvr-kit
WT=C:/OHWorkspace/qvr-agents/$AGENT
S=$WT/scratch
SHOTS=${2:-$S}
mkdir -p "$S"
P=0; F=0
one() { # <seats> <dlss|fsr> <settings> [tag]
    LOG=$S/split_upscale_$2_$1$4.log
    bash $KIT/run.sh $AGENT -ExtraArgs "-flatscreenmode -noudp" -QuitOn "split_upscale_test: [0-9]+ passed" -Timeout 240 \
        -Clean -Out "$SHOTS/split_upscale_$2_$1seats$4.png" -Filter "^split_upscale_test|^dlss|Host_Error|SV_Error|Sys_Error|ENGINE CRASH" \
        -Script "volume 0; bgmvolume 0; vid_fsaa 0; $3; deathmatch 0; coop 1; maxplayers 4; vr_split_upscale_test $1 $2; map e1m1" \
        > "$LOG" 2>&1
    echo "== $1 seats, $2"
    grep -a "split_upscale_test\|^dlss\|Host_Error\|SV_Error\|Sys_Error\|ENGINE CRASH" "$LOG"
    V=$(grep -a "split_upscale_test: [0-9]* passed" "$LOG" | tail -1)
    if [ -z "$V" ]; then F=$((F + 1)); echo "split_upscale_test: FAIL $1 seats $2: no verdict (see $LOG)"; return; fi
    P=$((P + $(echo "$V" | sed 's/.*: \([0-9]*\) passed.*/\1/')))
    F=$((F + $(echo "$V" | sed 's/.* \([0-9]*\) failed.*/\1/')))
}
for N in 2 4; do
    one $N dlss "vr_flat_upscale 4; vr_flat_dlss_mode 1; vr_flat_taa 0; vr_flat_render_scale 1"
    one $N fsr "vr_flat_upscale 1; vr_flat_render_scale 0.75; vr_flat_taa 1"
done
# audit_pc: three seats, one wide tile on top (tiles of two sizes): each tile's upscaled view in a target of its own
one 3 fsr "vr_flat_upscale 1; vr_flat_render_scale 0.75; vr_flat_taa 1; scr_splitlayout 3"
# splitshadow (P-B): FSR without TAA: nothing warps the views, each upscaled from the scene's own image
one 2 fsr "vr_flat_upscale 1; vr_flat_render_scale 0.75; vr_flat_taa 0" _notaa
echo "split_upscale_test.sh: $P passed, $F failed"
[ $F -eq 0 ]
