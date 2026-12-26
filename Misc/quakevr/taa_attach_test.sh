#!/bin/bash
# Motion vectors must follow both eyes through changes of scale, dynamic
# resolution, and a stop and restart of VR. Reusing the image handle alone
# once lost the motion attachment when the target generation changed.
# Use enough work to saturate a fast desktop card under the mock headset,
# then release the load and give it the full frame budget for recovery.
# Check the actual scale changes as well as every attachment.
# taa_attach_test.sh <agent> on Windows (the kit's run.sh). Linux (the game run directly, hidden, as resets_test.sh):
# QVR_ENGINE the game (default build/ironwail), QUAKE_DIR Quake's data (default Steam's).
AGENT=${1:-}
TREE=${TREE:-$(cd "$(dirname "$0")/../.." && pwd)}
QT_NAME=taa_attach
source "$TREE/Misc/quakevr/qvrtest.sh"
ENGINE="${QVR_ENGINE:-$TREE/build/ironwail}"
QUAKE_DIR="${QUAKE_DIR:-$HOME/.local/share/Steam/steamapps/common/Quake}"
OUT="$TREE/scratch/taa_attach"
mkdir -p "$OUT"

# game <tag> <script> [args...]: one hidden run (waitN: N waits), its console in $OUT/<tag>.log.
game() {
    local tag="$1" script="$2" expanded="" c i
    shift 2
    if [ ! -x "$ENGINE" ] && [ -f "$KIT/run.sh" ]; then # (Windows: the kit's run of the agent's build)
        bash "$KIT/run.sh" "$AGENT" -Draw -ExtraArgs "-loopbackonly $*" -Timeout 300 -Filter "." -Script "$script" 2>&1 | tr -d '\r' > "$OUT/$tag.log"
        return
    fi
    IFS=';' read -ra parts <<<"$script"
    for c in "${parts[@]}"; do
        if [[ "$c" =~ ^wait([0-9]+)$ ]]; then
            for ((i = 0; i < BASH_REMATCH[1]; i++)); do expanded+="wait;"; done
        else
            expanded+="$c;"
        fi
    done
    (cd "$TREE" && env QVR_TEST_HIDDEN=1 QVR_TEST_BACKGROUND=1 QVR_NO_ERROR_DIALOG=1 \
        timeout 300 "$ENGINE" -nosound -noconfigwrite -basedir "$QUAKE_DIR" -basedir . -game quakevr "$@" \
        +"${expanded%;}" > "$OUT/$tag.log" 2>&1
    echo "exit=$?" >> "$OUT/$tag.log")
}

game play "vr_backend mock;vr_enabled 1;vr_taa 1;vid_fsaa 0;vr_dynres 0;vr_setup_pending 0;map start;wait60;\
vr_temporal_attachcheck start;vr_render_scale 0.5;wait30;vr_temporal_attachcheck render-scale-0.5;\
vr_render_scale 1;wait30;vr_temporal_attachcheck render-scale-1;\
vr_dynres_min 0.8;vr_dynres_target 0.6;vr_dynres 2;vr_dynres_log 1;vr_dynres_test_load 220;wait150;vr_temporal_attachcheck dynres-loaded;\
vr_dynres_test_load 0;vr_dynres_target 1;wait300;vr_temporal_attachcheck dynres-unloaded;vr_dynres 0;wait30;\
vr_temporal_attachcheck dynres-off;vr_enabled 0;wait10;vr_enabled 1;wait30;vr_temporal_attachcheck vr-restarted;\
vr_temporal_attachcheck end;quit"

grep -a -E "^taa_attach: (PASS|FAIL)" "$OUT/play.log" | sed "s/^taa_attach: /  (game) /"
expect_verdict "$(cat "$OUT/play.log")" "taa_attach" "the game's vr_temporal_attachcheck checks"
steps=$(grep -a -c -E "^dynres: [0-9.]+ -> [0-9.]+" "$OUT/play.log")
check $([ "$steps" -ge 1 ] && echo 1 || echo 0) "dynamic resolution stepped the eye size ($steps steps logged)"
check "$(awk '
    /^dynres: [0-9.]+ -> [0-9.]+/ {
        if (!loaded && $4 + 0 < $2 + 0) down = 1
        if (loaded && !unloaded && $4 + 0 > $2 + 0 && $4 + 0 == 1) up = 1
    }
    /^taa_attach: PASS dynres-loaded:/ { loaded = 1 }
    /^taa_attach: PASS dynres-unloaded:/ { unloaded = 1 }
    END { print (down && up && unloaded) ? 1 : 0 }
' "$OUT/play.log")" "both eyes reduced under load and returned to full scale after it"
check $(grep -q -a "^exit=0" "$OUT/play.log" && echo 1 || echo 0) "the game ran to its quit"
verdict
exit $fail
