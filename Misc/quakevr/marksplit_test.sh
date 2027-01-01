#!/bin/bash
# marksplit_test.sh <agent> -- the unlit world's faces without a mark drawn by the program without the marks' code
# (r_world_marksplit.c; the Quest's): the same picture as with every face drawn by the whole program
# (r_perf_off 536870912), the game paused, both eyes (vr_eyeshot), each view shot split, whole, split again, and with no
# mark drawn at all (r_perf_off 25165824: that the view has marks to lose):
#  - live: marks just laid on vrclimb's floor, walls, lift and platform (the live ring);
#  - baked: the same marks settled into the permanent layer, and a few live ones on top;
#  - crater: a crater blasted in e1m1 (the carved world, its runtime brushes), blood and holes round it;
#  - pcforms: baked again, the PC's own shader with vr_gl_pc_forms 4.
#  - torch: a real cut under a torch in vrdestruct, compared to the same brick before the hit.
# The Standalone preset (no map light's shadow: the world unlit), the wrist gadget far away (its glass moves while paused).
# The first three under -vkmobile. Four games at once unless QVR_LANE names one lane. Ends on "marksplit: N passed, M failed".
AGENT=${1:?agent}
source "$(dirname "$0")/qvrtest.sh"
S=C:/OHWorkspace/qvr-agents/$AGENT/scratch/marksplit
mkdir -p "$S"
S="$S/run.$BASHPID.$RANDOM"
mkdir "$S" || exit 1
F="drew last with|breach: 20 hits|vr_gl_world_dlmap 1: active|vr_gl_world_dlmap_verify|PIPELINE MISSED|qvk:|vk error|vr_decal_at|world decal reach|world decals: |permdecals: [0-9]+ stamps|Wrote|Host_Error|Sys_Error|ENGINE CRASH|exit="
X='vr_standalone_preset 1;wait3;vr_gadget_z -2000;vr_fixed_frames 1;vr_dither 0;vr_taa 0;r_particles 0;vr_particles 0;con_notifytime 0;vr_dynres 0;vr_gl_world_dlmap 1'
# (a view: split, whole, split, no marks)
view() { echo "wait5;vr_eyeshot 1;wait5;r_perf_off 536870912;wait5;vr_eyeshot 1;wait5;r_perf_off 0;wait5;vr_eyeshot 1;wait5;r_perf_off 25165824;wait5;vr_eyeshot 1;wait5;r_perf_off 0;wait5"; }
CLIMB='map vrclimb;wait20;god;setpos 20 0 24 0 0 0;noclip;wait5;vr_mock_look 30 0;wait200'
LAY='vr_decal_stress 32 40;wait3;vr_decal_stress 32 30 wall;wait3;vr_decal_at -330 88 40 1 0 0 blood 30;vr_decal_at -330 88 40 1 0.15 -0.1 hole 8;vr_decal_at -285 88 160 0 0 -1 blood 40'
END='vr_world_culled;vr_decal_count;echo MARKSPLIT_END;toggleconsole;quit'

run() { # run <lane> <name> <script> [run options...]
    local lane=$1 name=$2 script=$3; shift 3
    touch "$S/$name.started"
    env QVR_LANE="$lane" bash $KIT/run.sh $AGENT "$@" -Clean -Timeout 240 -QuitOn "MARKSPLIT_END" -Filter "$F" -Script "$script" > "$S/$name.log" 2>&1
    mkdir "$S/$name"
    find "$KIT/bases/$AGENT/qbase.lane$lane/quakevr/eyeshots" -newer "$S/$name.started" -name "*.png" -exec cp {} "$S/$name/" \;
}
# Use one lane in a serial test run. Each run copies only the pictures it just wrote.
play() {
    if [ -n "$QVR_LANE" ]; then
        shift
        run "$QVR_LANE" "$@"
    else
        run "$@" &
    fi
}
TWO="$(view);pause;wait3;setpos -375 88 100 0 0 0;wait200;pause;wait100;$(view)"
play 1 live "$X;$CLIMB;$LAY;wait5;pause;wait100;$TWO;$END" -ExtraArgs "-vkmobile"
play 2 baked "$X;vr_decal_max 16;$CLIMB;$LAY;wait400;vr_decal_stress 8 20;wait5;pause;wait100;$TWO;$END" -ExtraArgs "-vkmobile"
play 3 crater "$X;map e1m1;wait60;god;notarget;vr_geomodx_test find;vr_geomodx_test blastat 0;wait120;vr_geomodx_test settle;vr_geomodx_test view 0;wait20;vr_decal_stress 24 40;wait10;pause;wait100;$(view);$END" -ExtraArgs "-vkmobile"
play 4 pcforms "vr_gl_pc_forms 4;$X;vr_decal_max 16;$CLIMB;$LAY;wait400;vr_decal_stress 8 20;wait5;pause;wait100;$TWO;$END"
wait

for N in live baked crater pcforms; do
    LOG="$S/$N.log"
    check "$(grep -c "unmarked faces without the marks" "$LOG")" "$N: the world drawn split ($(grep -ao 'drew last with.*;' "$LOG" | tail -1))"
    if grep -aqE 'PIPELINE MISSED [^ ]+ +(world|cull_)|qvk:|vk error|ENGINE CRASH' "$LOG"; then ready=0; else ready=1; fi
    check "$ready" "$N: every world pipeline ready"
    R=$(python "$(dirname "$0")/marksplit_check.py" "$LOG" "$S/$N" 2>&1); echo "$R"
    check "$(echo "$R" | tail -1 | grep -c '^same')" "$N: the same picture split and whole, with marks in it"
    grep -ahE "Host_Error|Sys_Error|ENGINE CRASH" "$LOG"
done
# The standalone light texture covers the original wall. Its replacement
# must still catch the torch. Compare with the intact wall in both eyes.
run "${QVR_LANE:-1}" torch "$X;vr_geomod 1;sv_random_seed 4;map vrdestruct;wait95;god;notarget;vr_ao_finish;vr_flashlight 0;setpos 245 397 50 0 0 0;wait40;vr_eyeshot 1;wait10;vr_breach_test strike pellet 5 20 245 397 64 1 0 0;wait160;vr_breach_test check;pause;wait100;vr_gl_world_dlmap_info;vr_eyeshot 1;wait5;pause;vr_gl_world_dlmap_testlight 236 396 72 256 2 0.6 0.1;wait15;vr_gl_world_dlmap_verify;map vrdestruct;wait95;vr_gl_world_dlmap_verify;$END" -ExtraArgs "-vkmobile"
LOG="$S/torch.log"
R=$(python "$(dirname "$0")/marksplit_check.py" "$LOG" "$S/torch" torch 2>&1); echo "$R"
check "$(grep -ac 'breach: 20 hits, .* 1 cuts' "$LOG")" "torch: cut the brick beside the flame"
check "$(grep -ac 'vr_gl_world_dlmap 1: active' "$LOG")" "torch: dynamic light texture active"
check "$(echo "$R" | tail -1 | grep -c '^same')" "torch: the new faces stay lit in both eyes"
check "$(( $(grep -ac 'vr_gl_world_dlmap_verify: same' "$LOG") == 2 ))" "torch: no stale blast light after reloading the same map"
if grep -aqE 'PIPELINE MISSED [^ ]+ +(world|cull_)|qvk:|vk error|ENGINE CRASH' "$LOG"; then ready=0; else ready=1; fi
check "$ready" "torch: every world pipeline ready"
verdict; exit $fail
