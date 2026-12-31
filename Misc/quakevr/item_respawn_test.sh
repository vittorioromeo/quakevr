#!/bin/bash
# item_respawn_test.sh <agent> -- a map's taken items come back where the map put them, as they were, with their physics
# (vr_pickup_test 32, vr_itemrespawn_test.cpp; issue 95): on e2m1 in co-op (the host's rules), in deathmatch and alone
# (the items' own waits), side by side. Ends "item_respawn: N passed, M failed".
AGENT=${1:?agent}
source "$(dirname "$0")/qvrtest.sh"
OUT="$TREE/scratch/itemrespawn"; mkdir -p "$OUT"
LANE0=${QVR_LANE:-9}
one() { # <case> <lane> <game rules>
    QVR_LANE=$((LANE0 * 10 + $2)) bash "$KIT/run.sh" "$AGENT" -ExtraArgs "-noudp" -Timeout 300 -QuitOn "^itemrespawn: [0-9]+ passed" \
        -Script "$3;map e2m1;wait200;god;notarget;vr_pickup_test 32" \
        -Filter "^itemrespawn|ENGINE CRASH|Host_Error|SV_Error" > "$OUT/$1.log" 2>&1
}
one coop 1 "deathmatch 0;coop 1;maxplayers 4" &
one deathmatch 2 "coop 0;deathmatch 1;maxplayers 4" &
one alone 3 "coop 0;deathmatch 0" &
wait
for mode in coop deathmatch alone; do
    grep -aE "FAIL|ENGINE CRASH|_Error" "$OUT/$mode.log" | sed "s/^/  $mode: /"
    expect_verdict "$(cat "$OUT/$mode.log")" "^itemrespawn" "$mode: every item back at its place as it was"
done
verdict; exit $fail
