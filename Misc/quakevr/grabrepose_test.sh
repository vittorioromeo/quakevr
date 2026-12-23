#!/bin/bash
# grabrepose_test.sh <agent> -- flat play's Grab / Pull (H) hands laid on what they hold find a better place on it as it
# moves and turns (his flat note 2026-11-30: "as I drag or move objects around and they rotate or move as they're being
# grabbed, it feels like my hands also rotate and move a little bit too much with them. So I think they should smoothly and
# periodically find another pose which is the best for that particular object as it's being dragged, and try to keep the
# palms away from the player ... try to do it smoothly so that there is no abrupt movement or rotation of the hands").
# A crate, a barrel and a dead grunt's upper arm each taken with H and dragged on a path (turned right, backed off, turned
# left past where it started, walked on), once as before (vr_flat_grab_repose 0) and once re-posed (1, the default), each
# measured by vr_flat_grab_repose_probe over the path: the hand's turn off its hold pose at most (the wrist), its palm's
# facing away from the eyes, its palm off the surface, a frame's move and turn on the thing (no pops) and the re-poses made.
# Screenshots: scratch/grabrepose_before.png, scratch/grabrepose_after.png (each case mid-path and at its end).
# Prints "grabrepose: N passed, M failed".
AGENT=${1:?agent}
QT_NAME=grabrepose
source "$(dirname "$0")/qvrtest.sh"
S=$TREE/scratch/grabrepose
mkdir -p "$S"
HD="vr_mock_key h down"; HU="vr_mock_key h up"
FILTER='^(grabrepose:|flat grab repose:|flat ?grab:)'
# (Each case: taken, eased on over 20 frames, the probe cleared; the path in counted frames at cl_yawspeed 60; measured.)
path() { # <case>
    echo "vr_flat_grab_repose_probe; +right; wait45; -right; vr_flat_grab_repose_probe move; +back; wait40; -back; screenshot; +left; wait90; -left; \
vr_flat_grab_repose_probe move; +forward; wait30; -forward; wait10; screenshot; echo grabrepose: probe $1; vr_flat_grab_repose_probe; echo grabrepose: probe end;"
}
run() { # <repose 0|1> <log> <png>
    bash $KIT/run.sh $AGENT -ExtraArgs "-flatscreenmode -loopbackonly" -Timeout 300 -Out "$3" \
        -Script "map vrtesthall; god; notarget; developer 1; vr_flat_grab_reach 1.25; vr_flat_grab_hold 0; cl_yawspeed 60; vr_flat_grab_repose $1; wait15; \
setpos 0 -200 25 28 90 0; noclip 0; wait5; vr_physics_spawn vr_crate 28; wait25; $HD; wait3; $HU; wait20; $(path crate) $HD; wait3; $HU; wait20; \
setpos 200 -200 25 28 90 0; noclip 0; wait5; vr_physics_spawn vr_barrel 28; wait25; $HD; wait3; $HU; wait20; $(path barrel) $HD; wait3; $HU; wait20; \
setpos -200 -200 25 0 90 0; noclip 0; wait5; vr_physics_spawn monster_army 56; wait20; vr_test_kill 1; wait150; \
vr_ragdoll_aim upperarm_r 26; wait2; vr_ragdoll_aim upperarm_r; wait2; $HD; wait3; $HU; wait20; $(path grunt) $HD; wait3; $HU; wait20; \
echo grabrepose: run done; toggleconsole; quit" \
        -QuitOn "^grabrepose: run done" -Filter "$FILTER" > "$2" 2>&1
}
run 0 "$S/before.log" "$TREE/scratch/grabrepose_before.png"
run 1 "$S/after.log" "$TREE/scratch/grabrepose_after.png"
B=$S/before.log; A=$S/after.log
check $(grep -aq 'grabrepose: run done' "$B" && echo 1 || echo 0) "the run as before completed"
check $(grep -aq 'grabrepose: run done' "$A" && echo 1 || echo 0) "the re-posed run completed"
# field <log> <case> <hand> <n>: the probe line's n-th number for that hand (1 frames, 2 re-poses, 3 wrist, 4 palm away at
# least, 5 its mean, 6 gap, 7 jump cm, 8 jump degrees); empty if the hand wasn't laid.
field() {
    local h="flat grab repose: $3 hand: [0-9]" n=$4
    [ "$n" -gt 5 ] && h="flat grab repose: $3 hand: gap" && n=$((n - 5))
    awk -v a="grabrepose: probe $2" -v h="$h" -v n="$n" '
        index($0,a){f=1;next} /grabrepose: probe/{f=0}
        f && $0 ~ h { sub(/re-poses/,""); gsub(/[^-0-9.]+/," "); split($0,v," "); print v[n]; exit }' "$1"
}
le() { awk -v a="$1" -v b="$2" 'BEGIN{exit !(a != "" && a + 0 <= b + 0)}' && echo 1 || echo 0; }
ge() { awk -v a="$1" -v b="$2" 'BEGIN{exit !(a != "" && a + 0 >= b + 0)}' && echo 1 || echo 0; }
WRIST=105  # degrees: the most a laid hand's wrist bends (its fingers off the shoulder's way to it; a palm flat on a wall ahead: 90)
PALM=0.2   # the least mean facing of the palm away from the eyes (1 straight away)
GAP=1.5    # cm: the most the palm is off (or in) the surface
JUMP=3     # cm: the most a hand moves on the thing in a frame (1/72 s)
JUMPT=10   # degrees: likewise its turn
for c in crate barrel grunt; do
    laid=0
    for h in main off; do
        fa=$(field "$A" $c $h 1)
        [ -z "$fa" ] && continue
        laid=1
        echo "grabrepose: $c $h: as before: $(field "$B" $c $h 1) frames, wrist $(field "$B" $c $h 3) deg, palm away $(field "$B" $c $h 4) (mean $(field "$B" $c $h 5)), gap $(field "$B" $c $h 6) cm, jump $(field "$B" $c $h 7) cm $(field "$B" $c $h 8) deg"
        echo "grabrepose: $c $h: re-posed: $fa frames, $(field "$A" $c $h 2) re-poses, wrist $(field "$A" $c $h 3) deg, palm away $(field "$A" $c $h 4) (mean $(field "$A" $c $h 5)), gap $(field "$A" $c $h 6) cm, jump $(field "$A" $c $h 7) cm $(field "$A" $c $h 8) deg"
        check $(le "$(field "$A" $c $h 3)" $WRIST) "$c $h: the wrist bent at most ${WRIST} deg ($(field "$A" $c $h 3); $(field "$B" $c $h 3) as before)"
        # (The props only: the grunt's body lands differently in each run, so its two runs hold different arms.)
        [ $c != grunt ] && check $(le "$(field "$A" $c $h 3)" "$(awk -v b="$(field "$B" $c $h 3)" 'BEGIN{print b + 10}')") "$c $h: the wrist no more bent than as before (10 deg spare)"
        check $(ge "$(field "$A" $c $h 5)" $PALM) "$c $h: the palm kept away from the eyes (mean $(field "$A" $c $h 5), at least $PALM; $(field "$B" $c $h 5) as before)"
        check $(le "$(field "$A" $c $h 6)" $GAP) "$c $h: the palm on the surface (at most $(field "$A" $c $h 6) cm off it, under $GAP)"
        check $(le "$(field "$A" $c $h 7)" $JUMP) "$c $h: no pop (a frame's move on it at most $(field "$A" $c $h 7) cm, under $JUMP)"
        check $(le "$(field "$A" $c $h 8)" $JUMPT) "$c $h: no snap (a frame's turn on it at most $(field "$A" $c $h 8) deg, under $JUMPT)"
    done
    check $laid "$c: a hand laid on it over the path"
done
# (Each path moves each laid hand to another place twice, vr_flat_grab_repose_probe move, (to the best place 3 cm or more off, if not much worse) so eased moves are in the jump
# checks above; on this path the margin leaves them where they are otherwise: a big crate's other faces lie further from the
# hold than vr_view_hands.cpp's layReach, and the drag keeps the held side towards you.)
m=0
for c in crate barrel grunt; do for h in main off; do m=$((m + $(field "$A" $c $h 2 | awk '{sum+=$1} END{print sum+0}'))); done; done
check $([ "$m" -ge 2 ] && echo 1 || echo 0) "the hands moved to other places, eased ($m moves in all, at least 2)"
verdict
exit $fail
