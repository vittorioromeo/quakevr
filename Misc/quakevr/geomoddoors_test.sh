#!/bin/bash
# geomoddoors_test.sh <agent> -- unlocked doors blown off their hinges (geomoddoors: vr_geomoddoors.cpp; geomoddoors2:
# broken in pieces, vr_geomoddoors_frac.cpp), headless on e1m1 with vr_geomod 1, vr_geomoddoors_test's phases
# (vr_geomoddoors_test.cpp):
#   before  which doors can come off (the first double door and three more; the pillar, the bridge, the lift, the secret
#           doors, the trap spikes stay); the shut door blocks a player's box; a counter made its target;
#   key     a door given a key stays under a blast of 500;
#   blast   two rocket blasts before the first double door: both leaves off after the second, each in 6 to 8 solid pieces thrown away,
#           their sounds stopped, its target fired once, the door no longer shuts the doorway, a third blast fires
#           nothing more;
#   rest    (once the pieces are at rest) on the ground, inside the map, Box3D's;
#   block   a piece stops a player's box and a missile's trace; rocketbit(check): a real rocket bursts on it;
#   rebreak a blast breaks a piece in 3-4 again, and one of those: the last break's pieces are debris; fade: gone;
#   sound   the door *5 opened, blown off while it moves: its sound stops (soundoff, soundcheck);
#   frame   door *38's frame carved: the top alone keeps it on, the sides too and it falls out in pieces;
#   loaded  save, map, load: all still off, the pieces there and Box3D's.
# Then e1m2: a real key door stays (keyreal). Prints PASS/FAIL per phase; exits 1 on a failure.
AGENT=$1; KIT=${KIT:-C:/OHWorkspace/qvr-kit}
source "$(dirname "$0")/qvrtest.sh"
SEED=${GD_SEED:-1} # (sv_random_seed: how the pieces fall and which one the hand meets, the same every run; GD_SEED=n: another throw, its own saves: seeds run beside each other)
T=vr_geomoddoors_test
# The grip pressed as the fist arrives, the mock hand staying on the thing (which slides a little as it is touched)
# while it closes, six frames, as a player's does: on <main|off|both> <the grip's commands>.
on() { local f="wait;$T reach $1 4 on"; printf '%s' "$T reach $1 4 on;$2;$f;$f;$f;$f;$f;wait"; }
log=$(bash $KIT/run.sh $AGENT -Script "sv_random_seed $SEED;vr_geomod 1;map e1m1;wait15;god;notarget;tune vr_geomod_door_bits_light 48;$T before;vr_geomoddoors warm *1;vr_waitprint 900 geomoddoors: pieces' models ready;$T key;$T blast;\
vr_waitprint 1200 geomoddoors: bodies at rest;$T rest;$T props 1;vr_geomod_door_weight 2;wait5;$T props 2;vr_geomod_door_weight 1;wait5;$T props 1;\
$T bitsound metal;$T block;$T rocketbit;vr_waitprint 300 geomoddoors: blast at;$T rocketbitcheck;\
vr_mock_hand_to_absolute 1;$T face heavy 4;wait10;$T reach main 4;$(on main "+grabright;vr_mock_button main grip 1");wait6;$T took 1 the-heaviest-by-touch;$T hold;wait20;$T holding;\
$T holdbreak;wait10;-grabright;vr_mock_button main grip 0;wait10;\
$T rebreak;vr_waitprint 1200 geomoddoors: bodies at rest;$T face bit 4;wait10;$T reach main 4;$(on main "+grabright;vr_mock_button main grip 1");wait6;$T took 1 a-light-piece-by-touch;$T holdlight;wait20;$T holding;tune vr_geomod_door_bits_light 0;vr_waitprint 1200 geomoddoors: light pieces picked;vr_waitprint 1200 geomoddoors: debris gone;$T fade;\
tune_reset vr_geomod_door_bits_light;$T props 1;$T sound;wait10;$T soundoff;wait10;\
$T soundcheck;$T frame;$T holdlight;save geomoddoors_t$SEED;wait5;map e1m1;wait15;load geomoddoors_t$SEED;wait30;$T loaded;toggleconsole;quit" \
	-Filter "^geomoddoors|vr_waitprint" -QuitOn "geomoddoors_loaded: \d+ passed" -Timeout 400 2>&1 | tr -d '\r')
echo "$log" | grep -a "^geomoddoors\|timed out\|vr_waitprint"
for p in before key blast rest bitsound block rocketbit rocketbitcheck hold holdbreak rebreak holdlight fade sound soundoff soundcheck frame loaded; do
	expect_verdict "$log" "geomoddoors_$p" "vr_geomoddoors_test $p"
done
# expect_all <output> <tag> <count> <what>: a phase run <count> times, each verdict without a failure.
expect_all() {
	local n bad
	n=$(grep -acE "^$2: [0-9]+ passed, [0-9]+ failed" <<<"$1"); bad=$(grep -aE "^$2: [0-9]+ passed, [0-9]+ failed" <<<"$1" | grep -vc ", 0 failed")
	check $([ "$n" = "$3" ] && [ "$bad" = "0" ] && echo 1 || echo 0) "$4 ($n of $3 verdicts, $bad with failures)"
}
# doorgrab: the pieces are props by size and material (props: at 1.00x, 2.00x live, 1.00x again, and after the breaks),
# a hand holds one (took, hold, holding: the heaviest solid piece, the mock hand put on its drawn surface and the grip
# pressed -- the hand's own touch takes it, VR_Carry_Handtouch, nothing handed over: doorgrab3), it breaks in the hand
# (holdbreak),
# a light one never fades in the hand (holdlight, holding, fade with vr_geomod_door_bits_light 0; 48 until then, so
# that the default's dozen takes none of them first: doorgrab6), held through the
# save (loaded). Dragging, lifting and throwing it against the two crates by the same steps is measured, not asserted
# here (a piece in the heap may be wedged under its neighbours): Misc/quakevr/doorweigh_table.sh, ROUND28 "doorgrab2".
expect_all "$log" geomoddoors_props 4 "the pieces weigh by size, material and Door Debris Weight, live (props x4)"
expect_all "$log" geomoddoors_holding 2 "a piece in the hand stays in it, never fading (holding x2)"
expect_all "$log" geomoddoors_took 2 "the heaviest solid piece and a light one taken by the mock hand's own touch and grip (took x2)"
# doorgrab3, the grab by touch: the mock hand put on the thing as it is drawn (reach: the part of its surface nearest
# the chest, 4 units in) and the grip pressed as it arrives; one hand takes it, keeps it 20 frames, lets go; then one
# hand takes it and the other hand's grip takes it too (both), both let go. The same steps on a wooden crate (the
# yardstick), the lightest solid piece (9 kg), the heaviest (67 kg), and after a second break a light piece (1-3 kg).
# (A hand's point used to stop at a solid piece's entity box, the bounds of a panel lying tilted: no fist reached it.)
GM="+grabright;vr_mock_button main grip 1"; GMU="-grabright;vr_mock_button main grip 0"
GO="+graboff;vr_mock_button off grip 1"; GOU="-graboff;vr_mock_button off grip 0"
PARK="vr_mock_hand main 0.25 1.1 -0.2 0 0 0;vr_mock_hand off -0.25 1.1 -0.2 0 0 0"
touch() { # <what to face> <label>
	printf '%s' "$T face $1 4;wait10;$T reach main 4;$(on main "$GM");wait6;$T took 1 $2-1h;wait20;$T took 1 $2-1h-kept;$GMU;wait40;$T took 0 $2-1h-letgo;$PARK;wait20;"
	printf '%s' "$T face $1 4;wait10;$T reach both 4;$(on both "$GM");wait6;$T took 1 $2-2h-main;$(on off "$GO");wait9;$T took 2 $2-2h;$GMU;$GOU;wait40;$T took 0 $2-2h-letgo;$PARK;wait20;"
}
log=$(bash $KIT/run.sh $AGENT -Script "sv_random_seed $SEED;vr_geomod 1;map e1m1;wait15;god;notarget;vr_mock_hand_to_absolute 1;vr_test_spawn 107;vr_test_spawn_dist 80;impulse 241;wait60;\
$(touch crate crate)$T before;vr_geomoddoors warm *1;vr_waitprint 900 geomoddoors: pieces' models ready;$T blast;vr_waitprint 1200 geomoddoors: bodies at rest;\
$(touch light middle)$(touch heavy biggest)$T rebreak;vr_waitprint 1200 geomoddoors: bodies at rest;$(touch bit small)\
tune vr_geomod_door_bits_light 2;$T keepmark;vr_waitprint 1200 geomoddoors: light pieces picked;vr_waitprint 1200 geomoddoors: debris gone;$T kept;tune_reset vr_geomod_door_bits_light;\
$T face heavy 4;wait10;$T letby;$T face crate 4;wait10;vr_debug_box3d 1;$T wedged;wait3;vr_debug_box3d 0;$T wedged check;wait30;$T through;wait5;vr_mock_stick off 0 1;wait300;vr_mock_stick off 0 0;wait5;$T through check;echo geomoddoors: touch done;toggleconsole;quit" \
	-Filter "^geomoddoors|vr_waitprint|^box3d: \d+ in player" -QuitOn "geomoddoors: touch done" -Timeout 400 2>&1 | tr -d '\r')
echo "$log" | grep -aE "^geomoddoors: (facing|the [0-9.]+ kg thing|light piece|[0-9]+ light pieces|piece [0-9]+: before|thing [0-9]+ sunk|the wedged)|^geomoddoors_(took|kept|keepmark|letby|wedged): FAIL|timed out"
# doorgrab6: by default only vr_geomod_door_bits_light light pieces stay (12; here 2, more than that lie after one
# more break): the one just let go of and the highest ranked (keepOf: size, a player near, once in a hand) are the
# ones left once the others fade (keepmark names them, kept finds them; the wait is for the pick, then for the
# fade's end: the last break's rubble says "debris gone" too). The give-way rule's limits asked of the
# move's own hook (letby): a piece beside a player is passed only once he is let by, one under his feet never. A
# solid prop wedged in the level with a player in it is not pushed (wedged: the crate sunk into the floor; the
# first thing unstickProps says of it).
expect_all "$log" geomoddoors_keepmark 1 "more light pieces lie than are kept; the one just let go of is not to be picked"
expect_all "$log" geomoddoors_kept 1 "the light pieces the rule keeps are the ones left, the others faded"
expect_all "$log" geomoddoors_letby 1 "let by, a player passes the piece beside him; what is under his feet stays solid"
expect_all "$log" geomoddoors_wedged 2 "a prop sunk into the floor is wedged in the level"
check $(grep -a -m1 "^box3d: [0-9]* in player 1's body" <<<"$log" | grep -c "wedged in the level, not pushed") "a prop wedged in the level with the player in it is not pushed"
expect_all "$log" geomoddoors_face 10 "touch: a crate, the lightest and heaviest solid piece and a light piece faced (x8), and for letby and wedged"
expect_all "$log" geomoddoors_took 24 "touch: each taken by one hand's own touch, kept, let go; then by both hands (took x24)"
# doorgrab4: the player walks through the blown door's doorway and out of its far side (through, through check): its
# solid pieces lie in and past it; held up by them he is let by (vr_box3d_giveway_after; vr_box3d_standing.cpp
# noteHeldUp). In VR by the stick here, after the touch steps; in flat right after the blast, below.
echo "$log" | grep -aE "^geomoddoors: the player's back"
expect_all "$log" geomoddoors_through 2 "VR: the player walks through the blown door's doorway, its pieces give way"
# Flat: a solid piece pushed by walking into it (moved <least units> <in a carrying hand 0|1>), then the real keys: H
# takes the piece under the crosshair (the game's own line: dragged by its surface with both hands, as a crate; it may
# be the faced piece's neighbour), a held B throws it. Not checked: how far a drag pulls it (the dragged piece is not
# the one the phase tracks).
HD="vr_mock_key h down;wait3;vr_mock_key h up"
log=$(bash $KIT/run.sh $AGENT -ExtraArgs "-flatscreenmode -loopbackonly" -Script "sv_random_seed $SEED;vr_geomod 1;map e1m1;wait15;god;notarget;developer 1;\
vr_flat_grab_reach 1.25;vr_flat_grab_hold_down 0.18;vr_flat_grab_hold 0;$T before;vr_geomoddoors warm *1;vr_waitprint 900 geomoddoors: pieces' models ready;$T blast;\
vr_waitprint 1200 geomoddoors: bodies at rest;$T through;wait5;+forward;wait300;-forward;wait5;$T through check;wait20;\
$T face light 6;wait10;+forward;wait60;-forward;wait20;$T moved 4 0;\
vr_geomod_door_weight 0.05;wait5;$T face heavy 4;wait10;$HD;wait20;$T letby dragged;+back;wait35;-back;wait10;$HD;wait30;vr_geomod_door_weight 1;wait5;$T face light 4;wait10;$HD;wait20;\
vr_mock_key b down;wait85;vr_mock_key b up;wait60;echo geomoddoors: flat one hand;\
$T face heavy 4;wait10;$T take;wait10;$T took 1 the-heaviest-handed-to-one-hand;vr_mock_key b down;wait85;vr_mock_key b up;wait60;$T took 0 thrown;\
echo geomoddoors: flat done;toggleconsole;quit" \
	-Filter "^geomoddoors|vr_waitprint|^flat (grab|throw)|^carry: stopped" -QuitOn "geomoddoors: flat done" -Timeout 300 2>&1 | tr -d '\r')
echo "$log" | grep -aE "^geomoddoors|timed out|vr_waitprint|^flat (grab|throw): [a-z_ ]*vr_door_bit" | uniq -c
expect_all "$log" geomoddoors_face 4 "flat: a solid piece faced (x4)"
expect_all "$log" geomoddoors_moved 1 "flat: a piece pushed by walking into it"
check $(grep -aq "^flat grab: drags vr_door_bit ([0-9] kg) by its surface" <<<"$log" && echo 1 || echo 0) "flat: H drags even a sub-10 kg solid piece by its surface, as a crate"
check $(grep -aq "^flat throw: vr_door_bit thrown" <<<"$log" && echo 1 || echo 0) "flat: a held B throws the piece"
expect_all "$log" geomoddoors_through 2 "flat: the player walks through the blown door's doorway, its pieces give way"
expect_all "$log" geomoddoors_letby 1 "flat: the piece a player drags with H gives way to no other player let by, a piece nobody has does"
# doorway: at seed 7 a panel jammed against the doorway's frame ends up in the player's body, and each step deeper into it
# is stopped with no bump: uncounted by the give-way rule, he stood there for good (vr_box3d_standing.cpp noteHeldUp).
if [ "$SEED" != 7 ]; then
	log7=$(bash $KIT/run.sh $AGENT -ExtraArgs "-flatscreenmode -loopbackonly" -Script "sv_random_seed 7;vr_geomod 1;map e1m1;wait15;god;notarget;\
$T before;vr_geomoddoors warm *1;vr_waitprint 900 geomoddoors: pieces' models ready;$T blast;vr_waitprint 1200 geomoddoors: bodies at rest;\
$T through;wait5;+forward;wait300;-forward;wait5;$T through check;echo geomoddoors: jammed done;toggleconsole;quit" \
		-Filter "^geomoddoors|vr_waitprint" -QuitOn "geomoddoors: jammed done" -Timeout 200 2>&1 | tr -d '\r')
	echo "$log7" | grep -aE "^geomoddoors: (the player's back|he is at)|timed out"
	expect_all "$log7" geomoddoors_through 2 "flat, seed 7: a piece jammed in his body against the frame gives way too"
fi
# doorgrab4: a piece in ONE hand thrown with B. The throw's wind-up swings the hand back past the shoulder: a wide piece
# met the player's body there and the carry let go of it mid wind-up, nothing thrown (geomoddoors_test 35/1 on
# 05054d2ce6). The heaviest piece handed to the main hand (take) is the likeliest to meet the body (3 frames of
# "carry: stopped at the body, kept: the flat throw has it" right after the blast; none when it lies otherwise: said,
# not asserted): the throw keeps it (VR_Carry_Follow) and throws it, never "let go".
one=$(sed -n '/^geomoddoors: flat one hand/,$p' <<<"$log")
echo "geomoddoors: flat: the wound-up piece met the body in $(grep -ac "^carry: stopped at the body, kept" <<<"$one") frames (kept each time)"
check $(grep -aq "^flat throw: vr_door_bit thrown by the main hand" <<<"$one" && ! grep -aq "^carry: stopped at the body, let go" <<<"$one" && echo 1 || echo 0) "flat: B throws a piece held in one hand"
expect_all "$one" geomoddoors_took 2 "flat: in one hand before the throw, in none after"
log=$(bash $KIT/run.sh $AGENT -Script "sv_random_seed $SEED;vr_geomod 1;map e1m2;wait15;god;notarget;$T keyreal;wait5;map e1m1;wait15;god;notarget;$T before;$T rocket;vr_waitprint 300 geomoddoors: blast at;wait10;\
$T rocket;vr_waitprint 300 geomoddoors: blast at;wait10;$T rocketcheck;toggleconsole;quit" \
	-Filter "geomoddoors|vr_waitprint" -QuitOn "geomoddoors_rocketcheck: \d+ passed" -Timeout 120 2>&1 | tr -d '\r')
echo "$log" | grep -a "^geomoddoors\|timed out"
# Both real rockets travel into the door. The second launch checks that the first left it standing.
expect_all "$log" geomoddoors_rocket 2 "both rockets launched at a standing door"
expect_verdict "$log" geomoddoors_rocketcheck "the second direct rocket breaks both panels"
expect_verdict "$log" "geomoddoors_keyreal" "vr_geomoddoors_test keyreal (e1m2)"
# Arcane Dimensions (geomoddoors3): ad_sepulcher's double door *4/*5 (AD's func_door, the native game) as e1m1's.
log=$(bash $KIT/run.sh $AGENT -Games '-game ad -game quakevr' -ExtraArgs '-nomapindex -noaddons' \
	-Script "sv_random_seed $SEED;vr_geomod 1;map ad_sepulcher;wait15;god;notarget;vr_geomoddoors warm *4;vr_waitprint 900 geomoddoors: pieces' models ready;$T adbreak *4;vr_waitprint 1200 geomoddoors: bodies at rest;\
$T rest;$T props 1;$T block;$T rebreak;tune vr_geomod_door_bits_light 0;vr_waitprint 1200 geomoddoors: debris gone;$T fade;tune_reset vr_geomod_door_bits_light;$T count;save geomoddoors_ad$SEED;wait5;\
map ad_sepulcher;wait15;load geomoddoors_ad$SEED;wait30;$T loaded;toggleconsole;quit" \
	-Filter "^geomoddoors|vr_waitprint" -QuitOn "geomoddoors_loaded: \d+ passed" -Timeout 400 2>&1 | tr -d '\r')
echo "$log" | grep -a "^geomoddoors\|timed out\|vr_waitprint"
for p in adbreak rest props block rebreak fade count loaded; do
	expect_verdict "$log" "geomoddoors_$p" "AD ad_sepulcher: vr_geomoddoors_test $p"
done
verdict
exit $fail
