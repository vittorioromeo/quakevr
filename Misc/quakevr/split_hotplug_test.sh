#!/bin/bash
# Virtual hotplug, reconnect and Vulkan surface recovery with DLSS and native resolution.
# The optional second argument is the output folder for the 3- and 4-player screenshots.
AGENT=${1:?agent}
KIT=C:/OHWorkspace/qvr-kit
WT=C:/OHWorkspace/qvr-agents/$AGENT
S=$WT/scratch
SHOTS=${2:-$S}
mkdir -p "$S" "$SHOTS"
P=0; F=0
one() { # <name> <settings>
    LOG=$S/split_hotplug_test_$1.log
    bash $KIT/run.sh $AGENT -ExtraArgs "-flatscreenmode -noudp" -QuitOn "split_hotplug_test: [0-9]+ passed" -Timeout 300 -Clean \
        -Out "$SHOTS/split_hotplug_$1.png" \
        -Filter "^split_hotplug_test|^seat |^VK_WINDOW|^dlss|^Gamepad|Host_Error|SV_Error|Sys_Error|ENGINE CRASH" \
        -Script "volume 0; bgmvolume 0; vid_fsaa 0; $2; scr_splitlayout 4; deathmatch 0; coop 1; maxplayers 4; vr_split_hotplug_test; map e1m1" \
        > "$LOG" 2>&1
    echo "== $1"
    grep -a "split_hotplug_test: FAIL\|split_hotplug_test: SKIP\|split_hotplug_test: [0-9]* passed\|^VK_WINDOW\|^dlss: [A-Z]\|Host_Error\|SV_Error\|Sys_Error\|ENGINE CRASH" "$LOG"
    V=$(grep -a "split_hotplug_test: [0-9]* passed" "$LOG" | tail -1)
    if [ -z "$V" ]; then F=$((F + 1)); echo "split_hotplug_test: FAIL $1: no verdict (see $LOG)"; return; fi
    P=$((P + $(echo "$V" | sed 's/.*: \([0-9]*\) passed.*/\1/')))
    F=$((F + $(echo "$V" | sed 's/.* \([0-9]*\) failed.*/\1/')))
}
one dlss "vr_flat_upscale 4; vr_flat_dlss_mode 0; vr_flat_dlss_fg 1; vr_flat_reflex 2; vr_flat_taa 0; vr_flat_render_scale 1"
one native "vr_flat_upscale 0; vr_flat_dlss_fg 0; vr_flat_reflex 0"
echo "split_hotplug_test.sh: $P passed, $F failed"
[ $F -eq 0 ]
