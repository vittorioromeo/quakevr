#!/bin/bash
# crouch_test.sh <agent> [crouch|holster|swim|life ...] -- vr_crouch_toggle_test's four runs (vr_seated.cpp; ROUND28 "crouchtut"),
# each on its map, the mock headset: crouch (vrtesthall: the toggle standing and seated, a real crouch letting it go,
# the turning stick pulled down, Off, running fast, the old seated button's migration), holster (vrfiringrange: the
# kick's click at a holster), swim (vrtutorial's lesson 4 pool: the stick down still swims down), life (vrtesthall: a
# death, the next level, a save loaded, a disconnect, a new map). Each run ends on
# "vr_crouch_toggle_test: N passed, M failed"; the last line here sums them.
AGENT=$1
shift
KIT=${KIT:-C:/OHWorkspace/qvr-kit}
MODES=${*:-crouch holster swim life}
PASS=0
FAIL=0
for MODE in $MODES; do
    GOD="god;"
    [ "$MODE" = life ] && GOD="" # (he dies in it)
    case $MODE in
        crouch) MAP=vrtesthall ;;
        holster) MAP=vrfiringrange ;;
        swim) MAP=vrtutorial ;;
        life) MAP=vrtesthall ;;
        *) echo "crouch_test: unknown mode $MODE"; exit 2 ;;
    esac
    OUT=$(bash $KIT/run.sh $AGENT -Script "map $MAP;wait15;${GOD}notarget;vr_crouch_toggle_test $MODE" \
        -Filter "vr_crouch_toggle|screen dump|wrote|exit=|ERROR|CRASH" -QuitOn "vr_crouch_toggle_test: [0-9]+ passed" -Timeout 240)
    echo "$OUT" | sed "s/^/[$MODE] /"
    LINE=$(echo "$OUT" | grep -E "vr_crouch_toggle_test: [0-9]+ passed, [0-9]+ failed" | tail -1)
    if [ -z "$LINE" ]; then
        FAIL=$((FAIL + 1))
        continue
    fi
    P=$(echo "$LINE" | sed -E 's/.*: ([0-9]+) passed, ([0-9]+) failed.*/\1/')
    F=$(echo "$LINE" | sed -E 's/.*: ([0-9]+) passed, ([0-9]+) failed.*/\2/')
    PASS=$((PASS + P))
    FAIL=$((FAIL + F))
done
echo "crouch_test: $PASS passed, $FAIL failed"
