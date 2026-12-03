#!/bin/bash
# split_hotplug_test.sh <agent> [shots dir] -- splitfix (Quake/vr/vr_splithotplug_test.cpp): controllers plugged into a
# running flat splitscreen game (SDL virtual controllers through SDL's hotplug path), headless, -flatscreenmode, a coop
# game of 4 slots on e1m1 in the grid. Two runs: his settings (DLSS Quality, frame generation 1, Reflex boost: the
# present through Direct3D 12, where a third controller froze his window) and plain GL. Each: seats 2-4 join one by one,
# the frames go on, the present and DLSS never fail; the grid's empty fourth tile drawn with three; one unplugged; a
# controller whose device-added event was lost found by the rescan; (D3D12 run) the present failed on purpose lets the
# window go. Pictures: <shots>/split_hotplug_<run>.png (3 and 4 players). Verdict per run
# "split_hotplug_test: N passed, M failed"; the script's last line "split_hotplug_test.sh: N passed, M failed".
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
        -Filter "^split_hotplug_test|^seat |^d3dbridge|^dlss|^Gamepad|Host_Error|SV_Error|Sys_Error|ENGINE CRASH" \
        -Script "volume 0; bgmvolume 0; vid_fsaa 0; $2; scr_splitlayout 4; deathmatch 0; coop 1; maxplayers 4; vr_split_hotplug_test; map e1m1" \
        > "$LOG" 2>&1
    echo "== $1"
    grep -a "split_hotplug_test: FAIL\|split_hotplug_test: SKIP\|split_hotplug_test: [0-9]* passed\|^d3dbridge\|^dlss: [A-Z]\|Host_Error\|SV_Error\|Sys_Error\|ENGINE CRASH" "$LOG"
    V=$(grep -a "split_hotplug_test: [0-9]* passed" "$LOG" | tail -1)
    if [ -z "$V" ]; then F=$((F + 1)); echo "split_hotplug_test: FAIL $1: no verdict (see $LOG)"; return; fi
    P=$((P + $(echo "$V" | sed 's/.*: \([0-9]*\) passed.*/\1/')))
    F=$((F + $(echo "$V" | sed 's/.* \([0-9]*\) failed.*/\1/')))
}
one dlss "vr_flat_upscale 4; vr_flat_dlss_mode 0; vr_flat_dlss_fg 1; vr_flat_reflex 2; vr_flat_taa 0; vr_flat_render_scale 1"
one gl "vr_flat_upscale 0; vr_flat_dlss_fg 0; vr_flat_reflex 0"
echo "split_hotplug_test.sh: $P passed, $F failed"
[ $F -eq 0 ]
