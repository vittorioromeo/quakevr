#!/bin/bash
# flatitems_test.sh <agent> -- pickups in flat-screen play (docs/vr-port/FLATPLAY.md, "Pickups"), headless, through the real
# paths: the map's spawn functions, E (impulse 46), +attack, +forward. QC side: vr_flatitems_test.qc.
#   hold    what stays in the off hand with the shotgun fired through it: no assertion, the shot goes, the hand keeps it
#   give    armour in the left hand, the shotgun from 2, `give n 40`, the shot: the ammo id stays an id, no assertion
#   headset the same give and shot in a headset game (vr_reload_mode 0): no assertion; it showed none before the fix either
#           (the magazine takes the shot), so it guards against a regression only
#   walk    every kind walked over is taken (armour, keys, the suit, a rune, powerups, ammo, health, megahealth,
#           a monster's backpack), a box of what he is full of is left lying, and so is a floating weapon (a hand or a force
#           grab takes it, since dc5f81255b, 2026-12-17); armour puts the plates on
#   better  E on armour better than his: on him at once, nothing left in a hand, the plates on
#   vrwalk  headset: walking over armour still leaves it lying (his rule unchanged)
#   palm    E's palm turns out before the grab; two quick presses never send two objects at one hand (test 6)
#   prop    a brick force-grabbed beside the shotgun: one-handed gun, the brick in the guard, V swings and punches with it, a
#           torch turned flame up (test 7); RMB swings it too
#   route   the mouse by what the hands hold: a prop in a hand makes the buttons the hands' own, as dual wielding (test 10)
# Prints PASS/FAIL, exits 1 on a failure; ends with `flatitems_sh: N passed, M failed`.
AGENT=${1:?agent}
KIT=${KIT:-C:/OHWorkspace/qvr-kit}
source "$(dirname "$0")/qvrtest.sh"
# (its runs played as batches: many cases a game, copies in parallel; TESTING.md "Batched test cases")
source "$(dirname "$0")/testbatch/testbatch.sh"
# (the batch at run.sh's own clock: vr_fixed_frames_rate 72, a tick a frame, as each run alone; and the collect
# pass without its awk/grep checks)
export TB_RATE=${TB_RATE-72} TB_COLLECT_STUBS=${TB_COLLECT_STUBS-2}
# (the batch's frames undrawn, vr_mock_fast 2: its checks are QC-measured, none reads the drawing; the same verdicts
# drawn and undrawn, testbatch3. TB_NODRAW=0: drawn)
export TB_NODRAW=${TB_NODRAW-1}
S=$TREE/scratch; mkdir -p "$S"
QT_NAME=flatitems_sh
F="^flatitems:|^flatplates:|^flatfgrab: (off|main) (hand: idle|prop:)|Assertion|ENGINE CRASH|Host_Error|^ff_done"
# (vr_flat_autoreload 1: since the flat reload, e1m1's shotgun starts with an empty clip and +attack only clicks; the shot
# these cases fire is the point, not the reload.)
P="map e1m1; wait60; developer 1; god; notarget; vr_flat_autoreload 1"
run() # run <tag> <flat|vr> <script> <quit-on>
{
    local extra=()
    [ "$2" = flat ] && extra=(-ExtraArgs "-flatscreenmode")
    tb_run_sh -Low "${extra[@]}" -Timeout 180 -QuitOn "$4" -Script "$3" -Filter "$F" > "$S/$1.log" 2>&1
}
V="flatitems: [0-9]+ passed"
noassert() { grep -aq "Assertion failure" "$S/$1.log" && echo 0 || echo 1; }

tb_body() {
run fi_hold flat "$P; vr_flatitems_test 1" "$V"
expect_verdict "$(cat "$S/fi_hold.log")" "flatitems" "held in the off hand, the shotgun fired"
check $(noassert fi_hold) "... and no assertion ($(grep -ac 'Assertion failure' "$S/fi_hold.log"))"

run fi_give flat "$P; vr_flatitems_test 5" "$V"
expect_verdict "$(cat "$S/fi_give.log")" "flatitems" "armour in the left hand, give, the shot"
check $(noassert fi_give) "... and no assertion ($(grep -ac 'Assertion failure' "$S/fi_give.log"))"

run fi_headset vr "$P; vr_reload_mode 0; impulse 154; wait20; give n 40; wait5; +attack; wait40; -attack; wait5; echo ff_done" "^ff_done"
check $(noassert fi_headset) "headset, no magazine: give and a shot: no assertion ($(grep -ac 'Assertion failure' "$S/fi_headset.log"))"

run fi_walk flat "$P; vr_flatitems_test 2" "$V"
grep -a "FAIL" "$S/fi_walk.log" | cut -c1-140
expect_verdict "$(cat "$S/fi_walk.log")" "flatitems" "each kind of pickup walked over"

run fi_better flat "$P; vr_flatitems_test 3" "$V"
grep -a "FAIL" "$S/fi_better.log" | cut -c1-140
expect_verdict "$(cat "$S/fi_better.log")" "flatitems" "E on better armour"

# E's palm first (vr_flatfgrab.cpp): the key flies only after the palm's turn, two quick presses never send two at one hand.
run fi_palm flat "$P; vr_flatitems_test 6" "$V"
grep -a "FAIL" "$S/fi_palm.log" | cut -c1-160
expect_verdict "$(cat "$S/fi_palm.log")" "flatitems" "E: palm first, no double grab"

# A prop force-grabbed beside the two-handed shotgun (vr_flatfgrab.cpp, vr_flatplay.cpp; his notes 2026-11-10, test 7): the
# off hand leaves the fore-end for good, the brick in its fist in the guard, V's swing and punch with it hurt a grunt, a
# torch turned flame up. The report (vr_flat_fg_report) after the catch: the off hand came from the grip, fist prop, fist 1.
run fi_prop flat "$P; vr_flatitems_test 7" "$V"
grep -a "FAIL\|torch in the off hand\|came .* units" "$S/fi_prop.log" | cut -c1-160
expect_verdict "$(cat "$S/fi_prop.log")" "flatitems" "a prop in the fist beside the shotgun, its blows, the torch upright"
grip=$(grep -a "flatfgrab: off hand: idle" "$S/fi_prop.log" | head -1 | grep -c "from the grip")
fist=$(grep -a "flatfgrab: off prop:" "$S/fi_prop.log" | head -1 | grep -c "in fist 1, fist 1.00")
check $([ "$grip$fist" = 11 ] && echo 1 || echo 0) "... the off hand came off the fore-end (from the grip: $grip) into the guard, its fist closed on the brick ($fist)"

# The mouse by what the hands hold (his notes 2026-11-11, test 10): gun+brick, brick+gun, two bricks, two guns, brick+nothing,
# gun+nothing, nothing+gun: LMB the right hand's and RMB the left's as soon as it holds anything (the server's triggers, the
# engine's routing, the brick's hand strikes); RMB the ironsight only with one gun and the other hand empty.
run fi_route flat "$P; vr_flatitems_test 10" "$V"
grep -a "FAIL" "$S/fi_route.log" | cut -c1-160
expect_verdict "$(cat "$S/fi_route.log")" "flatitems" "the mouse by what the hands hold: props as dual wielding, the ironsight with an empty hand"

# Backpacks (his notes 2026-11-10, test 8): E on one takes it at once (vr_forcegrab_pack_collect); an empty one says nothing.
run fi_packs flat "$P; vr_flatitems_test 8" "$V"
grep -a "FAIL" "$S/fi_packs.log" | cut -c1-160
expect_verdict "$(cat "$S/fi_packs.log")" "flatitems" "backpacks: force-grabbed taken at once, an empty one silent"
check $(grep -aq "^You get *$" "$S/fi_packs.log" && echo 0 || echo 1) "... and no bare \"You get\" line"

# The headset's rule stands: armour stays until a hand takes it (the same walk: test 2 in a headset game; every armour and
# key FAILs there by design, what is checked is that they are left).
run fi_vrwalk vr "$P; vr_body_interactions 0; vr_flatitems_test 2" "$V"
left=$(grep -ac "walked over the .*armour: taken 0\|walked over the .*key: taken 0\|walked over the biosuit: taken 0\|walked over the \(shells\|health\|rockets\|cells\|nails\|megahealth\|backpack\): taken 0" "$S/fi_vrwalk.log")
check $([ "$left" = 13 ] && echo 1 || echo 0) "headset: armour, keys, the suit and the boxes walked over are left lying, as they were (left: $left of 13)"

verdict
}
tb_main "$AGENT" tb_body
exit $fail
