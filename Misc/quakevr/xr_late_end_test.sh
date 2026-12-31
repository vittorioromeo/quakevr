#!/bin/bash
# xr_late_end_test.sh <agent> [cases] -- a headset of its own ends its frames on the recording thread (qvk_queue_later;
# vr_backend_openxr_internal.hpp, "collectFrame"): the real OpenXR backend on the fake runtime (Misc/quakevr/fakexr) with
# -vkmobile, under the validation layer. The fake runtime says in its log when a call comes out of turn or two are made at
# once, and which thread ended the frames. Two games at a time, a minute or two. Last line: `xr_late_end: N passed, M failed`.
#   [cases]: a regular expression of case names (below, the first word after `game`)
NAME="${1:?usage: xr_late_end_test.sh <agent> [cases]}"
ONLY="${2:-.}"
KIT=C:/OHWorkspace/qvr-kit
TREE="C:/OHWorkspace/qvr-agents/$NAME"
OUT="$TREE/scratch/xrlate"
F="$TREE/scratch/fakexr"
ST="$F/steam/steamxr_win64.json"
mkdir -p "$OUT"
if [ ! -f "$F/fakexr_steam.dll" ] || [ -n "$(find "$TREE/Misc/quakevr/fakexr" -newer "$F/fakexr_steam.dll" -type f)" ]; then
    bash "$TREE/Misc/quakevr/fakexr/build.sh" "$TREE" | tail -1
fi
export SLOTS="${SLOTS:-6}" RESERVE="${RESERVE:-0}" DISABLE_XR_APILAYER_VIRTUALDESKTOP_OCULUS_COMPATIBILITY=1
export VK_LOADER_LAYERS_DISABLE="~implicit~" VK_INSTANCE_LAYERS=VK_LAYER_KHRONOS_validation VK_LAYER_VALIDATE_SYNC=1 VK_LAYER_SYNCVAL_SHADER_ACCESSES_HEURISTIC=1
export VK_ADD_LAYER_PATH="${QVR_VULKAN_SDK:-${VULKAN_SDK:-F:/QVR-Work/gpulight/VulkanSDK}}/Bin"
unset XR_RUNTIME_JSON FAKEXR_LOST FAKEXR_END FAKEXR_IDLE_MS FAKEXR_FAIL_PANEL_IMAGES FAKEXR_UNFOCUS FAKEXR_EYE
P="vr_xr_test 1;vr_xr_runtime 2;vr_xr_runtime_fallback 0;vr_xr_test_runtimes \"$ST\";vr_xr_test_active \"$ST\";vr_xr_test_processes vrserver.exe;vr_backend openxr"
pass=0 fail=0 running=0
say() { # say <1 or 0> <what>
    if [ "$1" = 1 ]; then pass=$((pass + 1)); echo "PASS: $2"; else fail=$((fail + 1)); echo "FAIL: $2"; fi
}
has() { grep -q -a -E -- "$2" "$1" && echo 1 || echo 0; }
wanted() { [[ "$1" =~ $ONLY ]]; }
lane=61
game() { # game <case> <arguments> <script> [VAR=value...]: in the background, two at a time
    local tag="$1" args="$2" script="$3"
    shift 3
    wanted "$tag" || return
    : > "$OUT/${tag}_fake.log"
    env QVR_LANE=$lane FAKEXR_HEADSET=fakexr_steam FAKEXR_LOG="$(cygpath -w "$OUT/${tag}_fake.log")" "$@" \
        bash "$KIT/run.sh" "$NAME" -Draw -Full -Timeout 170 -ExtraArgs "-vkdebug $args" -Script "$P;$script;echo LATE_DONE;toggleconsole;quit" \
        -QuitOn "^vk validation: .* errors" -Filter "." > "$OUT/$tag.log" 2>&1 &
    lane=$((lane == 61 ? 62 : 61))
    running=$((running + 1))
    if [ $((running % 2)) = 0 ]; then wait; fi
}
clean() { # clean <case> <what> <late: 1, 0>: ended well, no call out of turn, the frames ended where they should be
    local log="$OUT/$1.log" fake="$OUT/$1_fake.log" bad=" bad |LAYER_INVALID|; bad"
    [ "$1" = lostrelease ] && bad=" bad |; bad" # (the image that it did not take back is missed by that frame's end)
    say "$(has "$log" "LATE_DONE")" "$2: the game runs to its end"
    say "$([ "$(has "$log" "ENGINE|TIMEOUT|Sys_Error|Host_Error|VUID-|SYNC-HAZARD")$(has "$log" "validation on")$(has "$log" "^vk validation: 0 errors")" = 011 ] && echo 1)" "$2: no error, the validation layer silent"
    say "$([ "$(has "$fake" "xrDestroySession")" = 1 ] && [ "$(has "$fake" "$bad")" = 0 ] && echo 1 || echo 0)" "$2: every call in its turn, never two at once"
    if [ "$3" = 1 ]; then say "$(has "$fake" "[1-9][0-9]* frames ended by another thread")" "$2: frames ended by the recording thread"
    else say "$([ "$(has "$fake" "[1-9][0-9]* frames ended by another thread")" = 0 ] && echo 1 || echo 0)" "$2: every frame ended by the main thread"; fi
}

MAPS="wait40;map start;wait60;map e1m1;wait60;vr_restart;wait60;map e1m2;wait60;vid_unlock;vid_width 800;vid_height 600;vid_restart;wait60;disconnect;wait30;map start;wait30"
game maps "-vkmobile" "$MAPS"
game slow "-vkmobile" "map start;wait200;map e1m1;wait100" FAKEXR_END_MS=6 FAKEXR_UNFOCUS=120-160
game nothread "-vkmobile -vknothread" "map start;wait100"
game pc "" "map start;wait100;map e1m1;wait30"
game restart "-vkmobile" "map start;wait400" FAKEXR_END=150:restart FAKEXR_IDLE_MS=300 FAKEXR_END_MS=2
game loss "-vkmobile" "map start;wait300" FAKEXR_END=150:loss FAKEXR_END_MS=2
game lostend "-vkmobile" "map start;wait300" FAKEXR_LOST=150:end:session
game lostrelease "-vkmobile" "map start;wait300" FAKEXR_LOST=150:release:instance
game lostpanel "-vkmobile" "map start;wait60;disconnect;wait400" FAKEXR_LOST=300:release:instance
game retry "-vkmobile" "map start;wait100" FAKEXR_WAIT_RETRY=timeout
game panel "-vkmobile" "wait60;map start;wait60" FAKEXR_FAIL_PANEL_IMAGES=fakexr_steam FAKEXR_END=100:restart
game stall "-vkmobile" "map start;wait60;developer 1;vr_debug_frame_stall_ms 40;wait20;vr_debug_frame_stall_ms 0;wait60"
wait

wanted maps && clean maps "maps, a VR restart, a renderer restart" 1
wanted slow && clean slow "a slow xrEndFrame, the focus lost and back" 1
wanted nothread && clean nothread "-vknothread" 0
wanted pc && clean pc "the PC" 0
if wanted restart; then
    clean restart "the session ended and begun again" 1
    say "$(has "$OUT/restart_fake.log" "xrEndSession$")" "... ended once the last frame was"
fi
for c in loss:"LOSS_PENDING" lostend:"xrEndFrame: the session lost" lostrelease:"xrReleaseSwapchainImage: the runtime lost" lostpanel:"the panel's release: the runtime lost"; do
    wanted "${c%%:*}" || continue
    clean "${c%%:*}" "${c#*:}" 1
    say "$(has "$OUT/${c%%:*}.log" "openxr session lost: playing flat")" "... flat, said why"
done
if wanted retry; then
    clean retry "an image's wait retried" 1
    say "$(has "$OUT/retry_fake.log" "released after wait retry")" "... the same image, given back"
fi
wanted panel && clean panel "the panel's images failing" 1
if wanted stall; then
    clean stall "held frames" 1
    say "$(has "$OUT/stall.log" "held frames: the runtime holds the frames")" "... said, with the time of the recording thread's call"
fi
echo "xr_late_end: $pass passed, $fail failed"
exit $((fail > 0))
