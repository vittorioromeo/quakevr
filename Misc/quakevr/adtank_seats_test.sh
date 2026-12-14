#!/bin/bash
# Keep both render histories alive across two reads. vr_ad_test gives to the
# first player, so route the give impulse separately through each seat.
set -eo pipefail
agent=${1:?agent}
kit=${KIT:-C:/OHWorkspace/qvr-kit}
script="deathmatch 0;coop 1;maxplayers 4;map vrtesthall;wait45;seat_mockpad 0 1;seat_join 0;wait150"
script="$script;vr_test_give_ad 1;vr_test_give_wid 26;seat 1 impulse 149;wait45;vr_test_give_wid 27;seat 2 impulse 149;wait90"
readback="seat 1 vr_adgun_hose_info;seat 2 vr_adgun_hose_info"
bash "$kit/run.sh" "$agent" -ExtraArgs -flatscreenmode \
    -Script "$script;$readback;wait45;$readback;echo tankseats_done" \
    -Timeout 120 -QuitOn "tankseats_done" -Filter "adgun back tank:|seat 2 joins|Error|tankseats_done" | awk '
    /seat 2 joins/ { joined=1 }
    /^adgun back tank:/ {
        expected = 6 + n % 2
        if (!index($0, "on the back, variant " expected ", 1 hose(s) to it, model progs/vr_fueltank.mdl#" expected)) bad=1
        print
        n++
    }
    /^tankseats_done/ { done=1 }
    END {
        ok=joined && done && n==4 && !bad
        print "adtank_seats:", ok ? "1 passed, 0 failed" : "0 passed, 1 failed"
        exit !ok
    }'
