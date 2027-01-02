#!/bin/bash
# Save Default uses the same tunables writer as quit. Check the file while the
# scenario still runs, before a normal stop can put the player's values back.
AGENT=${1:?agent}
source "$(dirname "$0")/qvrtest.sh"
S="developer 1;tune vr_foeai_evade_rest 4.25;vr_scenario foe_evade;wait120"
S="$S;tune vr_throw_gain_lo 1.77;vr_propose_defaults"
S="$S;vr_config_test hasline tunables.cfg tune vr_foeai_evade_rest 4.25"
S="$S;vr_config_test hasline tunables.cfg tune vr_throw_gain_lo 1.77"
S="$S;vr_config_test done;tune vr_foeai_evade_rest;wait15;quit"
F='^SCNPLACED|^vr_foeai_evade_rest |^config_test:|^Wrote tunables|^Saved your settings'
log=$(QVR_KEEP_TUNABLES= QVR_TEST_WRITE_TUNABLES=1 bash "$KIT/run.sh" "$AGENT" -NoDraw \
      -ExtraArgs "-flatscreenmode" -Script "$S" -Timeout 180 -Filter "$F" 2>&1)
echo "$log"
check "$(grep -q '^SCNPLACED|foe_evade|.*|0 problems|' <<<"$log" && echo 1 || echo 0)" "scene started"
check "$(grep -q '^vr_foeai_evade_rest = "1" ' <<<"$log" && echo 1 || echo 0)" "scene setting still live after save"
check "$(grep -q '^Wrote tunables.cfg (2 tuning constants)' <<<"$log" && echo 1 || echo 0)" "no extra scene overrides"
check "$(grep -q '^config_test: 4 passed, 0 failed' <<<"$log" && echo 1 || echo 0)" "saved the previous value and the unrelated edit"
verdict
exit "$fail"
