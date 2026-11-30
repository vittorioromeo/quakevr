#!/bin/bash
# ladder_test.sh <agent> [case ...] -- the toolgun's ladders (Quake/vr/vr_ladders.cpp; docs/vr-port/TOOLGUN.md, "Ladders"),
# headless, in e1m1, each case its own game, each ending on its verdict line:
#   flat_wood, flat_metal  (-flatscreenmode) vr_ladder_test flat: a ladder made against a wall the player faces (or turns
#                          to), walked into with forward held: the flat ladder climbs it 64 units; its brushes there once,
#                          not drawn
#   vr_wood, vr_metal      (the mock headset) vr_ladder_test vr: the same ladder climbed hand over hand by the mock's hands
#                          (climb_plays.py ladderclimb: both hands on its rungs, hand over hand 40 units up)
#   permanent              vr_toolgun_permanent_test: a ladder kept permanent with a rope, a crate and armour (reloads,
#                          saves, a coop server: each once, the ladder's brushes once); the crate and the ladder moved by
#                          the physgun: their entries follow, the reload puts them at their new places
# Prints each case's FAIL lines and verdict; exits 1 on a failure.
AGENT=${1:?agent}; shift
CASES=${*:-flat_wood flat_metal vr_wood vr_metal permanent}
KIT=${KIT:-C:/OHWorkspace/qvr-kit}
HERE=$(cd "$(dirname "$0")" && pwd -W 2>/dev/null || pwd)
D=C:/OHWorkspace/qvr-agents/$AGENT/scratch/climb
mkdir -p "$D"
(cd "$D" && python "$HERE/climb/climb_plays.py" ladderclimb > /dev/null) || exit 1
status=0
for c in $CASES; do
    echo "== $c"
    case $c in
    flat_*)
        out=$(bash "$KIT/run.sh" "$AGENT" -ExtraArgs "-flatscreenmode" -Script "map e1m1; god; notarget; vr_ladder_test flat ${c#flat_}" \
            -Filter "vr_ladder_test" -QuitOn "vr_ladder_test: [0-9]+ passed" -Timeout 120)
        tag=vr_ladder_test ;;
    vr_*)
        out=$(bash "$KIT/run.sh" "$AGENT" -Script "map e1m1; god; notarget; vr_ladder_test vr ${c#vr_} \"$D/ladderclimb.txt\"" \
            -Filter "vr_ladder_test" -QuitOn "vr_ladder_test: [0-9]+ passed" -Timeout 120)
        tag=vr_ladder_test ;;
    permanent)
        out=$(bash "$KIT/run.sh" "$AGENT" -Script "vr_toolgun_permanent_dir permanent_test; map e1m1; wait; vr_toolgun_permanent_test" \
            -Filter "permanent" -QuitOn "vr_toolgun_permanent_test: [0-9]+ passed" -Timeout 240)
        tag=vr_toolgun_permanent_test ;;
    *) echo "unknown case $c"; status=1; continue ;;
    esac
    echo "$out" | grep -a "$tag: \(FAIL\|ok climbed\|[0-9]* passed\)\|$tag: .* ladder .* at "
    echo "$out" | grep -aq "$tag: [0-9]* passed, 0 failed" || status=1
done
exit $status
