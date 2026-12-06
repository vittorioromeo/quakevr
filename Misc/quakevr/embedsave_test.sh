#!/bin/bash
# embedsave_test.sh <agent>: embedded blades across a save and its load (roughedges, 2026-12-06). vr_embed_test 3 sticks a
# sword in a wall, a grunt's corpse and a living grunt (vrtesthall), prints "embedsave: ready"; the game is saved, loaded
# (once straight away, once from another map), and vr_embed_test 4 checks each blade: stuck by its point, held there, the
# wall's where it was, a body's still on its body (the body moves after the load). Each run ends on
# `embedload: N passed, M failed`; the script ends `embedsave: N passed, M failed`.
# (The setup's throws are seeded by the run: a throw that fails to stick before the save fails "the three blades there".)
AGENT=${1:?agent}
source "$(dirname "$0")/qvrtest.sh"
START="map vrtesthall; god; notarget; wait5; setpos 0 300 25 0 90 0; wait5; vr_embed_test 3; vr_waitprint 4000 embedsave: ready"
F="^embedload|Host_Error|ENGINE CRASH"
same=$(bash $KIT/run.sh $AGENT -Timeout 300 -Script "$START; save embedsave_test; wait10; load embedsave_test; wait60; vr_embed_test 4" \
    -QuitOn "^embedload: [0-9]+ passed" -Filter "$F")
echo "$same"
other=$(bash $KIT/run.sh $AGENT -Timeout 300 \
    -Script "$START; save embedsave_test2; wait10; map e1m1; wait10; load embedsave_test2; wait60; vr_embed_test 4" \
    -QuitOn "^embedload: [0-9]+ passed" -Filter "$F")
echo "$other"
# Each blade's own checks pass, and every blade stuck before the save is there after the load. (vr_embed_test 4's "the
# three blades there" also fails when a setup throw didn't stick before the save: a note here, not the load's fault.)
judge() {
    local out=$1 what=$2 b a bad
    b=$(grep -ac "^embedload: before:" <<<"$out")
    a=$(grep -ac "^embedload: after:" <<<"$out")
    bad=$(grep -a "^embedload: FAIL" <<<"$out" | grep -avc "the three blades there")
    check $([ "$b" -ge 2 ] && [ "$a" = "$b" ] && [ "$bad" = "0" ] && echo 1 || echo 0) \
        "$what: every blade stuck as it was, on its body or in the wall ($a of $b after the load; $bad failed checks)"
    [ "$b" -lt 3 ] && echo "$QT_NAME: note: the setup stuck $b of its 3 blades before the save"
}
judge "$same" "a save loaded at once"
judge "$other" "a save loaded from another map"
verdict
exit $fail
