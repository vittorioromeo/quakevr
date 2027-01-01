#!/bin/bash
# physbugs_items_test.sh <agent> -- the item and gib bugs of the physics review (docs/vr-port/BOX3D_REVIEW_2026-12-31.md),
# each fixed one a number of vr_physbugs_items_test (vr_physbugs_items_test.cpp), side by side with the mock headset.
# Ends "physbugs_items: N passed, M failed".
AGENT=${1:?agent}
ONLY=$2 # (a case's name: that one alone)
source "$(dirname "$0")/qvrtest.sh"
OUT="$TREE/scratch/physbugs_items"; mkdir -p "$OUT"
LANE0=${QVR_LANE:-7}
CASES=""
one() { # <case> <lane> <map> <number> [<run arguments>]
    [ -n "$ONLY" ] && [ "$ONLY" != "$1" ] && return
    CASES="$CASES $1"
    QVR_LANE=$((LANE0 * 10 + $2)) bash "$KIT/run.sh" "$AGENT" -ExtraArgs "-noudp $5" -Timeout 100 -QuitOn "^physbugs_items: [0-9]+ passed" \
        -Script "map $3;wait60;god;notarget;vr_physbugs_items_test $4" \
        -Filter "^physbugs_items|ENGINE CRASH|Host_Error|SV_Error" > "$OUT/$1.log" 2>&1 &
}
one buzz 1 e1m1 1
one wallgib 2 e1m1 2
one board 3 e1m1 3
one hidden 4 e1m1 4 -flatscreenmode
one yank 5 e1m1 5
one tuned 6 e1m1 6
wait
for c in $CASES; do
    grep -aE "PASS|FAIL|ENGINE CRASH|_Error|TIMEOUT" "$OUT/$c.log" | sed "s/^/  $c: /"
    expect_verdict "$(cat "$OUT/$c.log")" "^physbugs_items" "$c"
done
verdict; exit $fail
