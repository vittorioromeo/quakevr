#!/bin/bash
# obs_spectator_tip_test.sh <agent> -- the Spectator Camera suggested when OBS runs (ROUND28 "flashobs"; his words
# 2026-12-17: "perhaps detect if OBS is open and prompt the user to turn on spectator camera"). OBS as if running
# (vr_obs_process_check 2), one game (one session): not with the window already the Spectator Camera (vr_window_view 2),
# not with the tip turned off (vr_obs_spectator_tip 0), shown on the next level with both right, then never again that
# session. The tip on the wrist gadget's hologram, the gadget in view: a pair of eye images (vr_eyeshot 3) in
# <base>/quakevr/eyeshots. Prints "obs_spectator_tip_test: N passed, M failed".
AGENT=${1:?agent}
KIT=C:/OHWorkspace/qvr-kit
WRIST="vr_mock_hand off -0.1 1.3 -0.4 0 0 -90;vr_mock_look 40 0"
NEXT="wait120;echo obstiptest"
OUT=$(bash $KIT/run.sh $AGENT -Clean -Timeout 300 -Filter "obs: the Spectator Camera suggested|obstiptest|Wrote eyeshots|ENGINE|exit=|TIMEOUT" \
    -Script "developer 1;vr_obs_process_check 2;vr_window_view 2;map e1m1;$NEXT spectator_on;vr_window_view 0;vr_obs_spectator_tip 0;map e1m2;$NEXT tip_off;vr_obs_spectator_tip 1;$WRIST;map e1m3;$NEXT shown;$WRIST;wait150;vr_eyeshot 3;wait5;map e1m4;$NEXT once;toggleconsole;quit" 2>&1)
echo "$OUT" | grep -E "ENGINE|TIMEOUT|exit=[1-9]|Wrote eyeshots"
# Each phase's suggestions (the lines before its marker): spectator_on 0, tip_off 0, shown 1, once 0.
echo "$OUT" | awk '
    /obs: the Spectator Camera suggested/ { n++ }
    /obstiptest/ {
        split($0, w, "obstiptest "); tag = w[2]; sub(/[ \r].*$/, "", tag)
        want = (tag == "shown") ? 1 : 0
        if (n == want) { pass++; print "obs_spectator_tip_test: PASS " tag ": " n+0 " suggestion(s)" } else { fail++; print "obs_spectator_tip_test: FAIL " tag ": " n+0 " suggestion(s), want " want }
        n = 0; seen[tag] = 1
    }
    END {
        split("spectator_on tip_off shown once", all, " ")
        for (i in all) if (!(all[i] in seen)) { fail++; print "obs_spectator_tip_test: FAIL " all[i] ": never reached" }
        printf "obs_spectator_tip_test: %d passed, %d failed\n", pass, fail
        exit fail > 0
    }'
