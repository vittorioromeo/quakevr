#!/bin/bash
# aglod_test.sh -- a far, unseen armed grunt wakes and fights as before (vr_agrunt_test 228, Quake/game/vr_armedgrunt_lod_test.cpp;
# archive/ROUND25.md "Armed grunts' cost on crowded maps"). From one seed on vrarena, compare the default
# eight-frame pose interval with two frames, posing every frame, and the default pose with thinking every
# frame. Check each run, the wake traces, the reactions and the worn pack in test 229.
# Last line reads `aglod_test: N passed, M failed`.
#   bash Misc/quakevr/aglod_test.sh [agent]
set -u
K=C:/OHWorkspace/qvr-kit
W=$(cd "$(dirname "$0")/../.." && pwd)
NAME=${1:-$(basename "$W")}
OUT=$W/scratch/aglod_test
mkdir -p "$OUT"
S="developer 0;skill 1;coop 0;maxplayers 1;vr_findradius_movercheck 1"
for c in "vr_agrunt_pose_lod 1;vr_agrunt_pose_lod_frames 8" "vr_agrunt_pose_lod 1;vr_agrunt_pose_lod_frames 2" "vr_agrunt_pose_lod 0;vr_agrunt_pose_lod_frames 8" "vr_agrunt_think_lod_frames 1;vr_agrunt_pose_lod 1;vr_agrunt_pose_lod_frames 8"; do
    S="$S;$c;echo aglod_test: run $c;sv_random_seed 7;map vrarena;wait30;god;vr_agrunt_test 228;vr_waitprint 3000 \"test 228 over\";vr_findradius_stats"
done
# (229: a worn pack's LOD as its wearer walks into view; the pack's near distance set here, QC's cvar_set does not take)
S="$S;vr_agrunt_think_lod_frames 4;vr_agrunt_pose_lod 1;vr_agrunt_pose_lod_frames 8;sv_random_seed 7;map vrarena;wait30;god;vr_worn_backpack_lod_near 128"
S="$S;vr_agrunt_test 229;vr_waitprint 3000 \"test 229 over\";vr_worn_backpack_lod_near 1500;echo aglod_test: done;toggleconsole;quit"
bash "$K/run.sh" "$NAME" -Timeout 600 -QuitOn "aglod_test: done" -Script "$S" \
    -Filter "aglod|findradius movers:|agtest: (PASS|FAIL)|test 22[89] over|Host_Error|SV_Error|TIMEOUT|timed out" > "$OUT/run.log" 2>&1
python -I "$W/Misc/quakevr/aglod_test.py" "$OUT/run.log"
