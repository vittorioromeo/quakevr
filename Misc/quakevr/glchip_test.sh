#!/bin/bash
# glchip_test.sh <agent> -- the renderer on a headset chip we don't have (the Quest 2's Adreno 650), headless, drawn:
#   its storage limits (-gllimits 24 4 4 24) under the ES form: every program of the Quest 2 level, of the whole shaders
#     (the eye check's last way) and of the Quest 3 level within them, and within OpenGL ES's 16 samplers a stage
#     (vr_gl_limits_audit; vr_gltexels.cpp); no shader error;
#   the eye check (vr_eyecheck.cpp) on the run's own eyes, painted black: a picture at the third way, and none at all;
#   the ladder and its memory on made-up looks, the shaders' text (vr_eyecheck_test, vr_gltexels_test), the PC's own limits.
# A new storage block or texture in a shader fails here. Ends "glchip: N passed, M failed"; exits 1 on a failure.
AGENT=${1:?worktree name}
QT_NAME=glchip
source "$(dirname "$0")/qvrtest.sh"
F="vr_gl_limits_audit: |limits_audit: heaviest|vr_eyecheck_test: |vr_gltexels_test: |vr_gles_report: |samplers in a stage|OVER|STALE"
game() { bash "$KIT/run.sh" "$AGENT" -Draw -Timeout 400 -Filter "$F" -QuitOn "^vr_gl_limits_audit: [0-9]" "$@" 2>&1; }
es() { QVR_GLES_COMPAT=1 QVR_GLES_CLIP_CONTROL=1 game -ExtraArgs "-gllimits 24 4 4 24" "$@"; }
has() { grep -qaE "$2" <<<"$1" && echo 1 || echo 0; }
compiled() { has "$1" "limits_audit: heaviest vertex stage [1-9]"; } # (a program with no storage block at all: no text was compiled)
fits() { # fits <output> <what>: the audit's verdict (its line can be wrapped after "blocks")
    check "$(($(compiled "$1") & $(has "$1" "^vr_gl_limits_audit: [1-9][0-9]* programs, 0 over")))" "$2: every program within the limits"
}
no_errors() { check "$(($(compiled "$1") & $(has "$1" "vr_gles_report: .*, 0 shader errors")))" "$2: no shader error"; }

out=$(es -Script "vr_standalone_preset 2; map vrstart; wait150; vr_gltexels_test; vr_eyecheck_test live 2; wait2500; vr_gles_report; vr_gl_limits_audit; quit")
check "$(has "$out" "storage are on in this run")" "4 blocks a shader: the arrays are read as buffer textures"
expect_verdict "$out" "vr_eyecheck_test" "black eyes: the third way gives a picture, and is remembered"
no_errors "$out" "the Quest 2 level"
fits "$out" "the Quest 2 level"

out=$(es -Script "vr_standalone_preset 2; map vrstart; wait150; vr_gl_world_dlmap 0; vr_gl_world_lite 0; wait400; vr_eyecheck_test live 3; wait3000; vr_gles_report; vr_gl_limits_audit; quit")
expect_verdict "$out" "vr_eyecheck_test" "black every way: the usual one again, and remembered"
no_errors "$out" "the whole shaders"
fits "$out" "the whole shaders"

out=$(es -Script "vr_standalone_preset 0; map e1m1; wait150; vr_gl_limits_audit; quit")
fits "$out" "the Quest 3 level on that chip"

out=$(game -Script "map e1m1; wait100; vr_eyecheck_test; vr_gltexels_test; vr_gl_limits_audit; quit")
expect_verdict "$out" "vr_eyecheck_test" "the ladder of ways and its memory"
expect_verdict "$out" "vr_gltexels_test" "the shaders' text"
check "$(has "$out" "storage are off in this run")" "the PC's shaders are left as they are"
fits "$out" "the PC"
verdict
exit $fail
