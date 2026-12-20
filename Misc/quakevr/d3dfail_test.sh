#!/bin/bash
# d3dfail_test.sh <agent> [kinds] -- d3dfail (2026-12-04): Debug > Splitscreen: Fail the Direct3D 12 Present
# (vr_d3dbridge_fail) with his settings (DLSS Quality, frame generation 1, Reflex 2: the window presented through the
# D3D12 bridge), flat, headless, single player and a 2-seat splitscreen coop game. After the failure: the bridge let
# the window go and GL presents into a new window (a window that held a flip swapchain stayed frozen), the frames keep
# coming (host_framecount up by the frames waited), Reflex, DLSS and frame generation off. Needs an NVIDIA RTX card
# (else SKIP: the bridge never runs). Then (astragpu) the same after each kind of failed signal (main present ready
# shared idle all) and after a queue held back 7 s (late latepresent: there it may also go on as it was). With "idle"
# and "all" nothing says the GPU is done: the textures it may use are kept. "single" runs the fence waits' own test too.
# [kinds]: only those ("single main ..."). Three at a time, a lane each. Last line "d3dfail_test: N passed, M failed".
AGENT=${1:?agent}
KINDS=${2:-single split main present ready shared idle all late latepresent}
KIT=C:/OHWorkspace/qvr-kit
S=C:/OHWorkspace/qvr-agents/$AGENT/scratch
mkdir -p "$S"
P=0; F=0
# After the failure: the window resized, frame generation off and on, twice (what is kept must not grow)
AFTER="vr_d3dbridge_resize 1280 720; wait30; vr_flat_dlss_fg 0; wait30; vr_flat_dlss_fg 1; wait30; vr_d3dbridge_resize 960 540; wait30; vr_flat_dlss_fg 0; wait30; vr_flat_dlss_fg 1; wait30;"
ok() { if [ "$1" = 1 ]; then P=$((P + 1)); echo "d3dfail_test: PASS $2"; else F=$((F + 1)); echo "d3dfail_test: FAIL $2"; fi; }
play() { # <name> <mode settings> <vr_d3dbridge_fail's arguments> <lane>
    QVR_LANE=$4 bash $KIT/run.sh $AGENT -ExtraArgs "-flatscreenmode -noudp" -QuitOn "d3dfail_test: end" -Timeout 120 \
        -Filter "d3dbridge|^dlss: [A-Z]|^seat |Host_Error|SV_Error|Sys_Error|ENGINE CRASH|TIMEOUT|d3dfail_test" \
        -Script "volume 0; bgmvolume 0; vid_fsaa 0; vr_flat_upscale 4; vr_flat_dlss_mode 0; vr_flat_dlss_fg 1; vr_flat_reflex 2; vr_flat_taa 0; vr_flat_render_scale 1; $2; map e1m1; wait180; vr_d3dbridge_fencetest; vr_d3dbridge_check; vr_d3dbridge_fail $3; wait120; vr_d3dbridge_check; $AFTER vr_d3dbridge_check; echo d3dfail_test: end; toggleconsole; quit" \
        2>&1 | cat > "$S/d3dfail_test_$1.log"
}
judge() { # <name>
    LOG=$S/d3dfail_test_$1.log
    B=$(grep -a "^d3dbridge_check: frame" "$LOG" | head -1)
    A=$(grep -a "^d3dbridge_check: frame" "$LOG" | sed -n 2p)
    echo "== $1"; echo "  before: $B"; echo "  after:  $A"
    if ! echo "$B" | grep -q "running 1"; then echo "d3dfail_test: SKIP $1: the D3D12 present didn't run (not an RTX card?)"; return; fi
    [ "$1" = single ] && ok "$(grep -aq "^vr_d3dbridge_fencetest: 1 passed, 0 failed" "$LOG" && echo 1)" "$1: a wait that ran out doesn't end the next one early"
    FB=$(echo "$B" | sed 's/.*frame \([0-9]*\),.*/\1/'); FA=$(echo "$A" | sed 's/.*frame \([0-9]*\),.*/\1/')
    ok "$( [ -n "$FA" ] && [ $((FA - FB)) -ge 120 ] && echo 1)" "$1: the frames keep coming after the failure ($FB -> $FA)"
    ok "$(grep -aq "Host_Error\|Sys_Error\|ENGINE CRASH\|TIMEOUT" "$LOG" || echo 1)" "$1: no error"
    TB=$(echo "$B" | sed 's/.*, \([0-9]*\)\.[0-9] s,.*/\1/'); TA=$(echo "$A" | sed 's/.*, \([0-9]*\)\.[0-9] s,.*/\1/')
    case $1 in
        late*)
            ok "$( [ -n "$TA" ] && [ $((TA - TB)) -le 20 ] && echo 1)" "$1: going on within 20 s of the queue held back 7 s ($TB -> $TA s)"
            if echo "$A" | grep -q "running 1"; then return; fi ;;
        *)
            MS=$(grep -a -A3 "present let go after" "$LOG" | tr -d '\r\n' | sed 's/.*(\([0-9]*\) ms:.*/\1/')
            ok "$( [ -n "$MS" ] && [ "$MS" -lt 1000 ] && echo 1)" "$1: letting go took under a second (${MS:-?} ms; was ~5200 with presents still queued)"
            ok "$( [ -n "$TA" ] && [ $((TA - TB)) -le 10 ] && echo 1)" "$1: no long wait ($TB -> $TA s)" ;;
    esac
    ok "$(echo "$A" | grep -q "running 0, let go 1, new window 1" && echo 1)" "$1: the present let go, GL presents into a new window"
    ok "$(echo "$A" | grep -q "reflex 0, dlss 0, fg 1x" && echo 1)" "$1: Reflex, DLSS and frame generation off after the failure"
    KEPT=$(grep -a "^d3dbridge_check: [0-9]* textures kept" "$LOG" | sed 's/d3dbridge_check: \([0-9]*\) .*/\1/' | head -1)
    LAST=$(grep -a "^d3dbridge_check: [0-9]* textures kept" "$LOG" | sed 's/d3dbridge_check: \([0-9]*\) .*/\1/' | tail -1)
    ok "$( [ -n "$KEPT" ] && [ "$KEPT" = "$LAST" ] && echo 1)" "$1: no more kept by resizes and frame generation switched after it (${KEPT:-?}, then ${LAST:-?})"
    case $1 in
        idle|all) ok "$( [ "${KEPT:-0}" -ge 1 ] && echo 1)" "$1: what the GPU may still use is kept (${KEPT:-?} textures)" ;;
        late*) ;;
        *) ok "$( [ "$KEPT" = 0 ] && echo 1)" "$1: the GPU done, nothing kept (${KEPT:-?} textures)" ;;
    esac
}
n=0
for k in $KINDS; do
    LANE=$((1 + n % 3))
    case $k in
        single) play $k "maxplayers 1" "" $LANE & ;;
        split) play $k "scr_splitlayout 4; deathmatch 0; coop 1; maxplayers 4; seat_fill 2" "" $LANE & ;;
        late*) play $k "maxplayers 1" "$k 7000" $LANE & ;;
        *) play $k "maxplayers 1" "$k" $LANE & ;;
    esac
    n=$((n + 1))
    [ $((n % 3)) -eq 0 ] && wait
done
wait
for k in $KINDS; do judge $k; done
echo "d3dfail_test: $P passed, $F failed"
[ $F -eq 0 ]
