#!/bin/bash
# glchip_test.sh <agent> -- the two Vulkan device profiles and a Quest with black eye images.
# -vkmobile requests Vulkan 1.1 + extensions and caps descriptor sets, pushes and push constants like the Quest Pro.
# -vkold makes the same device report Vulkan 1.0, so that each profile must refuse it and tell the player why.
# The eyes are the mock's actual images. Only the live tests paint them black, at the end of drawing.
AGENT=${1:?worktree name}
QT_NAME=glchip
source "${0%/*}/qvrtest.sh"
mkdir -p "$TREE/scratch"
F="VK_DEVICE:|Vulkan 1\\.|graphics driver|newer driver|vr_igpu_test:|vr_eyecheck_test:|eyes drawn straight|eyes through|black eye recovery|eyes check:|vr_eyecheck:|G6_DONE|qvk:|vk error|vk validation: [0-9]+ errors|VUID-|SYNC-HAZARD|Host_Error|Sys_Error|ENGINE CRASH|TIMEOUT|exit="
play() {
    LOG="$TREE/scratch/glchip_$1.log"
    bash "$KIT/run.sh" "$AGENT" -Draw -Full -Timeout 400 -Filter "$F" -ExtraArgs "-novkwindow $2" \
        -Script "$3;echo G6_DONE;toggleconsole;quit" > "$LOG" 2>&1
}
saw() { if grep -qaE "$1" "$LOG"; then check 1 "$2"; else check 0 "$2"; fi; }
clean() {
    saw 'G6_DONE' "$1 drew to the end"
    if grep -qaE 'qvk:|vk error|vk validation: [1-9]|VUID-|SYNC-HAZARD|Host_Error|Sys_Error|ENGINE CRASH|TIMEOUT' "$LOG"; then
        check 0 "$1 Vulkan checks"
    else
        check 1 "$1 Vulkan checks"
    fi
}
old() {
    play "old$1" "-flatscreenmode -noudp -vkold $2" 'echo SHOULD_NOT_START'
    if grep -qa 'SHOULD_NOT_START\|G6_DONE' "$LOG"; then check 0 "$1 refused Vulkan 1.0"; else check 1 "$1 refused Vulkan 1.0"; fi
    saw "lacks: Vulkan 1\\.$3 \\(it has 1\\.0\\)" "$1 reports the required version"
    saw 'newer driver' "$1 suggests a driver update"
}
old desktop "" 3
old mobile "-vkmobile" 1
play desktop "-vkgoon" 'map e1m1;wait60;vr_igpu_test;vr_eyecheck_test'
clean desktop
saw 'Vulkan 1\.3 of' 'the PC profile requested Vulkan 1.3'
saw 'vr_igpu_test: [1-9][0-9]* passed, 0 failed' 'the first preset on Adreno 650 and 740'
saw 'vr_eyecheck_test: [1-9][0-9]* passed, 0 failed' 'black loading frames, fallback order, saved result, Vulkan eye readback'

P='vr_preset_revert_fps 0;vr_standalone_preset 2;wait30;vr_dynres 0;vr_stereo_single 1;vr_eye_subimage 1;vr_render_scale 0.75;vr_mirror_hz 0'
play normal "-vkmobile -vkgoon" "$P;vr_eyecheck_test live 0;map vrstart;wait500;vr_eyecheck"
clean "Quest 2 / Pro"
saw 'Vulkan 1\.1 of' 'the mobile profile requested Vulkan 1.1'
saw 'vr_eyecheck_test: [1-9][0-9]* passed, 0 failed' 'a picture without falling back after loading the hub'
saw 'eyes drawn straight' 'the ordinary path draws directly'
play recover "-vkmobile -vkgoon" "$P;map vrstart;wait150;vr_eyecheck_test live 2;wait2500;vr_eyecheck"
clean "recovery"
saw 'black eye recovery' 'plain eyes leave the direct path'
saw 'vr_eyecheck_test: [1-9][0-9]* passed, 0 failed' 'the third way gives a picture and is remembered'
play black "-vkmobile -vkgoon" 'vr_preset_revert_fps 0;vr_standalone_preset 0;wait30;vr_dynres 0;map vrstart;wait150;vr_eyecheck_test live 3;wait3000;vr_eyecheck'
clean "Quest 3 / 3S"
saw 'vr_eyecheck_test: [1-9][0-9]* passed, 0 failed' 'black every way returns to normal and is remembered'
verdict
exit $fail
