#!/bin/bash
# climbhands_test.sh <agent> -- flat-screen play's climbing hands and the weapons in them (climbhands, his flat note
# 2026-12-03; vr_climbhands_test in Quake/vr/vr_climbhands_test.cpp; vr_climb.cpp climbHandFree, the drawn pin's
# fromGrip): headless, fast mode, -flatscreenmode. Two runs, each ending on its verdict line (-QuitOn):
#   vrropes     the launcher in both hands walked into a rope: the off hand off the grip onto it over
#               vr_climb_2h_release_time, smoothly, and back onto the grip after the jump off; a shotgun in each hand:
#               no climb (vr_climb_free_hand); the same with vr_climb_free_hand 0: climbs; (flatspear) the spear in
#               both hands: the off hand off the pole onto the rope (drawn on it), back onto the pole smoothly after.
#   vrtesthall  its brush ladder: a shotgun in each hand: no climb; the launcher in both hands: climbs, the off hand off
#               the grip onto its rung and back.
#   vrropes (ropes3), cases 6 and 7 one a run: the axe in the main hand, the off hand closed on the rope, the swing cuts
#               it under the hand (he hangs on) or over it (he falls with the part), whooshing.
# Prints "climbhands_test: N passed, M failed".
AGENT=${1:?agent}
QT_NAME=climbhands_test
source "$(dirname "$0")/qvrtest.sh"
S=$TREE/scratch; mkdir -p "$S"
F="^climbhands|Host_Error|ENGINE CRASH|Assertion"
BASE="wait60; developer 1; god; notarget"
for m in vrropes vrtesthall; do
    out=$(bash "$KIT/run.sh" "$AGENT" -ExtraArgs "-flatscreenmode" -Timeout 240 -QuitOn "^climbhands: [0-9]+ passed" \
        -Filter "$F" -Script "map $m; $BASE; vr_climbhands_test" 2>&1)
    echo "$out" > "$S/climbhands_$m.log"
    echo "$out" | grep -a "^climbhands: \(PASS\|FAIL\)" | cut -c1-220
    expect_verdict "$out" "climbhands" "$m: the hands off a two-handed grip onto it and back; no free hand, no climb"
done
# (ropes3) The axe in the main hand on vrropes' rope, one case a run: the off hand closed on it, the swing cuts it under
# the hand (6: he hangs on) or over it (7: he falls with the part he held), and whooshes (vr_debug_sound_log: the axe's
# sound between the case's "swing" and "swung" lines; climbing, the axe hand had been a climbing hand: no blow, no sound).
for c in 6 7; do
    out=$(bash "$KIT/run.sh" "$AGENT" -ExtraArgs "-flatscreenmode" -Timeout 240 -QuitOn "^climbhands: [0-9]+ passed" \
        -Filter "$F|^sndlog: .*ent 1 .*ax1|^ropecut: rope [0-9]+ cut" \
        -Script "map vrropes; $BASE; vr_rope_debug 1; vr_debug_sound_log 1; vr_climbhands_test $c" 2>&1)
    echo "$out" > "$S/climbhands_axe$c.log"
    echo "$out" | grep -a "^climbhands: \(PASS\|FAIL\)\|^ropecut" | cut -c1-220
    expect_verdict "$out" "climbhands" "case $c: the axe on the rope: the hand closed on it, the swing cuts it"
    whoosh=$(echo "$out" | awk '/^climbhands: swing/{on=1} /^climbhands: swung/{on=0} on' | grep -ac "^sndlog: .*ax1")
    check $([ "$whoosh" -ge 1 ] && echo 1 || echo 0) "case $c: the axe's swing whooshes on the rope ($whoosh sounds)"
done
verdict
exit $fail
