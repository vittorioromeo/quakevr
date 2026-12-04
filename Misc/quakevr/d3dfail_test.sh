#!/bin/bash
# d3dfail_test.sh <agent> -- d3dfail (2026-12-04): Debug > Splitscreen: Fail the Direct3D 12 Present
# (vr_d3dbridge_fail) with his settings (DLSS Quality, frame generation 1, Reflex 2: the window presented through the
# D3D12 bridge), flat, headless, single player and a 2-seat splitscreen coop game. After the failure: the bridge let
# the window go and GL presents into a new window (a window that held a flip swapchain stayed frozen), the frames keep
# coming (host_framecount up by the frames waited), Reflex, DLSS and frame generation off. Needs an NVIDIA RTX card
# (else SKIP: the bridge never runs). Last line "d3dfail_test: N passed, M failed".
AGENT=${1:?agent}
KIT=C:/OHWorkspace/qvr-kit
S=C:/OHWorkspace/qvr-agents/$AGENT/scratch
mkdir -p "$S"
P=0; F=0
ok() { if [ "$1" = 1 ]; then P=$((P + 1)); echo "d3dfail_test: PASS $2"; else F=$((F + 1)); echo "d3dfail_test: FAIL $2"; fi; }
one() { # <name> <mode settings>
    LOG=$S/d3dfail_test_$1.log
    bash $KIT/run.sh $AGENT -ExtraArgs "-flatscreenmode -noudp" -QuitOn "d3dfail_test: end" -Timeout 240 \
        -Filter "^d3dbridge|^dlss: [A-Z]|^seat |Host_Error|SV_Error|Sys_Error|ENGINE CRASH|d3dfail_test" \
        -Script "volume 0; bgmvolume 0; vid_fsaa 0; vr_flat_upscale 4; vr_flat_dlss_mode 0; vr_flat_dlss_fg 1; vr_flat_reflex 2; vr_flat_taa 0; vr_flat_render_scale 1; $2; map e1m1; wait180; vr_d3dbridge_check; vr_d3dbridge_fail; wait120; vr_d3dbridge_check; echo d3dfail_test: end; toggleconsole; quit" \
        > "$LOG" 2>&1
    B=$(grep -a "^d3dbridge_check: frame" "$LOG" | head -1)
    A=$(grep -a "^d3dbridge_check: frame" "$LOG" | sed -n 2p)
    echo "== $1"; echo "  before: $B"; echo "  after:  $A"
    if ! echo "$B" | grep -q "running 1"; then echo "d3dfail_test: SKIP $1: the D3D12 present didn't run (not an RTX card?)"; return; fi
    ok "$(echo "$A" | grep -q "running 0, let go 1, new window 1" && echo 1)" "$1: the present let go, GL presents into a new window"
    ok "$(echo "$A" | grep -q "reflex 0, dlss 0, fg 1x" && echo 1)" "$1: Reflex, DLSS and frame generation off after the failure"
    FB=$(echo "$B" | sed 's/.*frame \([0-9]*\),.*/\1/'); FA=$(echo "$A" | sed 's/.*frame \([0-9]*\),.*/\1/')
    ok "$( [ -n "$FA" ] && [ $((FA - FB)) -ge 120 ] && echo 1)" "$1: the frames keep coming after the failure ($FB -> $FA)"
    MS=$(grep -a "GL presents into" "$LOG" | sed 's/.*(\([0-9]*\) ms:.*/\1/' | head -1)
    ok "$( [ -n "$MS" ] && [ "$MS" -lt 1000 ] && echo 1)" "$1: letting go took under a second (${MS:-?} ms; was ~5200 with presents still queued)"
    ok "$(grep -aq "Host_Error\|Sys_Error\|ENGINE CRASH" "$LOG" || echo 1)" "$1: no error"
}
one single "maxplayers 1"
one split "scr_splitlayout 4; deathmatch 0; coop 1; maxplayers 4; seat_fill 2"
echo "d3dfail_test: $P passed, $F failed"
[ $F -eq 0 ]
