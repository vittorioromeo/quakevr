#!/bin/bash
# walkover_test.sh <agent> [flat|vr] -- walking over a map's hanging weapon ("Weapons and Keys", vr_item_objects; his words
# 2026-12-20: "touch takes them" takes it "if a free hand is available -- otherwise nothing should happen"). vrtesthall, a
# weapon_nailgun spawned ahead and walked through, on the flat screen and in the mock headset:
#   take      0, both hands empty: in the main hand alone, loaded, the weapon gone
#   off       0, the main hand full: in the off hand, the main hand's as it was
#   full      0, both hands full: nothing (no line, no ammo, nothing in a hand or a holster); the main hand emptied and
#             walked over again: there still, taken
#   freed     0, both hands full, standing in it: one hand emptied takes it
#   objects   1 (the default): nothing, as before
#   coop      0 in co-op: taken, and it stays for the others; walked over again with it owned: nothing
#   dropped   0: a weapon he lets go of is not sucked back in, standing on it or walking over it
# (In the headset the hands that hold a gun have their grips pressed, the others are open: a weapon walked over stays in an
# open hand until its grip is pressed and let go of.)
AGENT=${1:?agent}; ONLY=$2
source "$(dirname "$0")/qvrtest.sh"
S=$TREE/scratch/walkover
mkdir -p "$S"
HERE=$(cd "$(dirname "$0")" && pwd -W)
REP="vr_test_weaponinst 0; impulse 120; wait5; edict 1; wait3"
WALK="+forward; wait70; -forward; wait10"
# (begin <case> <objects> [commands before the map]: the hall, the hands empty, 10 nails)
begin() { echo "$3 $OPEN; vr_item_objects $2; map vrtesthall; wait60; echo; echo walkover: $1; god; notarget; setpos 0 -300 25 0 90 0; give n 10; wait5"; }
NAIL="vr_physics_spawn weapon_nailgun 90; wait40"
ONE="+grabright; vr_mock_button main grip 1; wait3; impulse 152; wait30" # (the axe in the main hand)
LETGO="-grabright; vr_mock_button main grip 0"
OPEN="-grabright; -grableft; vr_mock_button main grip 0; vr_mock_button off grip 0"
EMPTY="-grabright; vr_mock_button main grip 0; wait3; impulse 150; wait10" # (the main hand's weapon gone)
BOTH="+grabright; +grableft; vr_mock_button main grip 1; vr_mock_button off grip 1; wait3; impulse 154; wait5; impulse 176; wait30" # (a gun in each hand)
play() { # <mode> <extra args> <lets go of the main hand's walked-over weapon> <empties the main hand, its grip held>
    local s="developer 1; deathmatch 0; coop 0; maxplayers 1"
    s="$s; $(begin take 0); $NAIL; $WALK; $REP"
    s="$s; $(begin off 0); $ONE; $NAIL; $REP; echo; echo walkover: off walked; $WALK; $REP"
    s="$s; $(begin full 0); $BOTH; $NAIL; $REP; echo; echo walkover: full walked; $WALK; $REP; echo; echo walkover: full emptied; $EMPTY; setpos 0 -300 25 0 90 0; wait5; $WALK; $REP"
    s="$s; $(begin freed 0); $BOTH; $NAIL; setpos 0 -210 25 0 90 0; wait30; $REP; echo; echo walkover: freed let go; $4; wait20; $REP"
    s="$s; $(begin objects 1); $NAIL; $WALK; $REP"
    s="$s; $(begin coop 0 'disconnect; maxplayers 2; coop 1;'); $NAIL; $WALK; $REP; echo; echo walkover: coop again; setpos 0 -300 25 0 90 0; wait5; $WALK; $REP; echo; echo walkover: coop emptied; $EMPTY; setpos 0 -300 25 0 90 0; wait5; $WALK; $REP"
    s="$s; $(begin dropped 0 'disconnect; coop 0; maxplayers 1;'); $NAIL; $WALK; $REP; echo; echo walkover: dropped let go; $3; wait60; +back; wait40; -back; $WALK; $REP"
    bash "$KIT/run.sh" "$AGENT" ${2:+-ExtraArgs "$2"} -Script "$s; echo; echo walkover: end; toggleconsole; quit" -QuitOn "^walkover: end" -Timeout 300 \
        -Filter "^walkover:|^weaponinst:|^You got|^weapon2? |ammo_nails|^flat drop:|^flat throw: .* thrown|Host_Error|Unknown command" > "$S/$1.log" 2>&1
    python "$HERE/walkover_check.py" "$S/$1.log" "$1"
}
[ "$ONLY" = vr ] || { out=$(play flat "-flatscreenmode" "vr_mock_key b down; wait2; vr_mock_key b up" "$EMPTY"); echo "$out"; expect_verdict "$out" "walkover_check flat" "flat screen"; }
[ "$ONLY" = flat ] || { out=$(play vr "" "+grabright; vr_mock_button main grip 1; wait10; $LETGO" "$LETGO"); echo "$out"; expect_verdict "$out" "walkover_check vr" "headset"; }
verdict
exit $fail
