#!/bin/bash
# drill_test.sh <agent> [vr|flat|save|aim|wall|arms|pvp|hold|through|flatpit ...] -- the drill (drillgun, ROUND28 "drill"; vr_drill_test, Quake/vr/vr_drill_test.cpp).
# vr   (the mock headset, vrstart): the drill given and started (the cord's start), held as the drill and drawn as it
#      (not the chainsaw), named Drill lying and in the holsters; the drawn drill measured against its model (the
#      server's bore scale the drawn one's, the muzzle at the pilot's tip, the fist on the rear
#      D-handle), and the other hand taking each of its two grips (its drawn fist round the handlebar); a grunt ground (hurt, bled) and a shambler (a foe of 200 health or more binds the bit); then a
#      wall faced in e1m1 (the player moved till the bit's own line meets one head-on); the spinning bit pressed into
#      it with nothing carved (drawn in it; held out with vr_drill_penetrate 0: drill6); the eye shot before, the
#      bit pressed on it with vr_geomod 1 as it bores, the hole's spheres (carved, a radius deep, each
#      vr_drill_bore_radius, none refused, the wall whole round it) and the eye shot after (scratch/drill_hole.png,
#      fullbright, seeded: the same pixels each run).
# flat (-flatscreenmode, e1m1): the drill held and started, its trigger runs the bit, pressed into a wall, a wall bored.
# spin (drillfeel, in the three's bore): the spiral bit turning as drawn, slowed by the wall, at rest after.
# save (the mock headset, e1m1): the drill running and spinning saved and loaded: still the drill, its engine running,
#      its bit spinning (the trigger still held), and a wall bored after the load.
# fx (drillfx, all three): the bore's carves burst; vr and flat: the bit held pressed into a wall (metal in vr, stone in
#      flat) makes its sparks, dust, chips, smoke and glow, shakes, buzzes (vr) or shakes the view (flat), heats the bit
#      glowing within the budget; then cools.
# wall (flat drill note, 14 Dec): walk right up to the test hall wall, fire and release without moving.
#      Compare the idle, transition, running and released poses in scratch/drill_wall.png.
# aim  (drillflat; -flatscreenmode, e1m1): the drill stood before the wall the crosshair is on -- its bit's line on the
#      crosshair's point (idle off the crosshair, running on it, then walked into the wall with its trigger held: the hole's centre on the crosshair's
#      ray, the bit heated and glowing, the other hand never off the bar); the view pitched 70 down (the floor at his
#      feet bored on the crosshair) and 60 up. Shots: scratch/drill_aim.png (idle, boring the wall, the floor, up).
# arms (drillfeel; -flatscreenmode, e1m1): the view swept from 80 up to 80 down over 3 s, the bit idle and boring, stood
#      and crouched (the floor bored: stood in its hole); three walls bored from where he stands, then walked into; swept in
#      the hole; strafed: neither arm drawn stretched past ARMS_MOST (main, other; what the other two-handed weapons take),
#      no hand off its wrist, the other hand never off the bar. ARMS_WID, ARMS_FLAGS: another weapon's numbers.
# Prints PASS/FAIL per check and "drill: N passed, M failed".
AGENT=$1; shift; KIT=${KIT:-C:/OHWorkspace/qvr-kit}
source "$(dirname "$0")/qvrtest.sh"
HERE=$(dirname "$0"); mkdir -p "$HERE/../../scratch"
T=vr_drill_test
# (the mock hand's pose: the bit level ahead, pitch 75 in its tracking frame)
GIVE="god;notarget;vr_weapon_grip_mode 1;vr_mock_hand main 0.2 1.1 -0.3 75 0 0;wait20;vr_test_give_wid 14;vr_test_give_flags 1;impulse 149;wait15;impulse 230;wait20"
# The bit pressed on as it bores: the tip put at the hole's bottom every 6 frames (drill6: a sphere a carve; drillburn s2:
# each once the bit was held on its spot for the material's time, stone 0.5 s: 60 presses, 5 s).
PRESS=""; for _ in $(seq 1 ${PRESSES:-60}); do PRESS="$PRESS;wait6;$T press"; done
HOLD=""; for _ in $(seq 1 60); do HOLD="$HOLD;wait3;$T foe"; done
# The other hand taking each two-handed grip in turn, as Misc/quakevr/weaponpose_test.sh's.
OFFGRIP="vr_mock_hand off -0.2 1.1 -0.3 75 0 0;wait30"
for i in 0 1; do OFFGRIP="$OFFGRIP;vr_mock_hand_to off heldspot $i;wait10;+graboff;vr_mock_button off grip 1;wait40;$T offgrip;-graboff;vr_mock_button off grip 0;wait10"; done
OFFGRIP="$OFFGRIP;vr_mock_hand off;wait20"
# (the bit raised to the chest and level for the wall: held low it dips into the floor before most walls)
LEVEL="vr_mock_hand main 0.2 1.4 -0.3 83 0 0;wait20"
# (the wall bored: the plain flat one to the right of e1m1's start, from the room's floor; the start's own plate is 16
# units over it, a step on the way to any wall, and ahead are a low wall and pits)
FACE="$T flataim at 480 -296 72 0 0;wait40;$T face;wait30"
# drill6: the spinning bit pressed 6 units into the faced wall (nothing carved: vr_geomod 0) goes in
# (vr_drill_penetrate 1); in a headset, with vr_drill_penetrate 0 it is held out (flat's hold eases a weapon back
# over time: each press -6 puts the player deeper first). (wait45: the bit's let-in outlasts its spin 0.5 s.)
PIN="$T approach;wait10;$T press -6;wait20;$T press -6;wait5"
PIERCE="vr_geomod 0;+attack;wait20;$PIN;$T pierced 3;-attack;wait45;vr_geomod 1"
PIERCEVR="vr_geomod 0;+attack;wait20;$PIN;$T pierced 3;vr_drill_penetrate 0;wait45;$PIN;$T pierced held 1.5"
PIERCEVR="$PIERCEVR;vr_drill_penetrate 1;-attack;wait45;vr_geomod 1"
# drillfx: the bit held pressed 6 units into the untouched wall for 2 s with nothing carved (vr_geomod 0), as the
# material given (vr_drill_fx_force): its sparks, dust, chips, smoke and glow, its shake, the controllers' buzz (vr) or
# the view's shake (flat), the bit hot and glowing; 1.5 s after, cooler.
FXHOLD=""; for _ in $(seq 1 8); do FXHOLD="$FXHOLD;wait18;$T press -6"; done
fxrun() { echo "vr_drill_fx_force $1;vr_geomod 0;+attack;wait20;$T approach;wait10;$T fxreset$FXHOLD;$T fx;-attack;wait108;$T fxcool;vr_drill_fx_force -1;vr_geomod 1"; }
BORE="$LEVEL;$FACE;$PIERCE;$(fxrun 1);$T approach;wait10;vr_debug_chainsaw 1;$T fxreset;$T spin reset;+attack;wait45;$T sound spin;$T spin run$PRESS;$T press -4;wait10;$T spin bore;-attack;wait30;vr_debug_chainsaw 0;$T bore;$T sound bore;$T fx carved;wait150;$T spin rest"
FLT="^drill_|ENGINE|TIMEOUT|composed|exit=|drill: done|geomodnet_hash${DRILL_FLT:+|$DRILL_FLT}"
for mode in ${@:-vr flat save aim wall arms pvp hold through flatpit}; do
	LOG="$HERE/../../scratch/drill_$mode.log"
	case $mode in
	vr)
		S="${DRILL_PRE:-}sv_random_seed 7;vr_particle_seed 7;vr_taa 0;r_fullbright 1"
		S="$S;vr_geomod 1;vr_geomod_protect 0;map vrstart;wait15;$GIVE;$T held;$T measure;$OFFGRIP"
		S="$S;vr_physics_spawn weapon_drill reach;wait40;$T lying"
		S="$S;vr_test_spawn 0;impulse 241;wait10;$T foe;+attack$HOLD;-attack;wait5;$T grind"
		# (the shambler: the bit raised to its chest; at the hip it meets the gap between its legs)
		S="$S;vr_mock_hand main 0.2 1.6 -0.3 83 0 0;wait20;vr_test_spawn 3;impulse 241;wait10;$T foe;+attack;wait20;$T running spin;$T foe$HOLD;-attack;wait5;$T grind bind"
		# (the hole in e1m1: vrstart's walls by the start are thin planks, a button, rock: bored through or rough)
		S="$S;map e1m1;wait15;$GIVE;$LEVEL;$FACE;$PIERCEVR;$(fxrun 0);$T approach;wait10;$T back;wait10;r_drawviewmodel 0;wait5"
		S="$S;screenshot;r_drawviewmodel 1;wait10;vr_geomod_net hash;$T approach;wait10;$T fxreset;$T spin reset;+attack;wait45;$T sound spin;$T spin run$PRESS;$T press -4;wait10;$T spin bore;-attack;wait30;$T bore;$T sound bore;$T fx carved;wait150;$T spin rest;${DRILL_POST:-}vr_geomod_net hash"
		S="$S;$T back;wait60;r_drawviewmodel 0;wait5;screenshot;r_drawviewmodel 1;echo drill: done;toggleconsole;quit"
		bash "$KIT/run.sh" ${DRILL_RUN:-} "$AGENT" -Clean -Script "$S" -QuitOn "drill: done" -Filter "$FLT" -Timeout 300 \
			-Out "drill_hole.png" >"$LOG" 2>&1
		names="held measure offgrip lying grind face pierced back bore sound spin fxreset fx fxcool"
		;;
	flat)
		S="${DRILL_PRE:-}vr_geomod 1;vr_geomod_protect 0;map e1m1;wait15;$GIVE;$T held;$T running;$BORE;echo drill: done;toggleconsole;quit"
		bash "$KIT/run.sh" "$AGENT" -ExtraArgs "-flatscreenmode" -Clean -Script "$S" -QuitOn "drill: done" -Filter "$FLT" \
			-Timeout 300 >"$LOG" 2>&1
		names="held running face approach pierced bore sound spin fxreset fx fxcool"
		;;
	save)
		S="${DRILL_PRE:-}vr_geomod 1;vr_geomod_protect 0;map e1m1;wait15;$GIVE;+attack;wait20;$T running spin;save drill_test;wait5"
		S="$S;load drill_test;wait30;$T held;$T running spin;-attack;wait5;$BORE;echo drill: done;toggleconsole;quit"
		bash "$KIT/run.sh" "$AGENT" -Clean -Script "$S" -QuitOn "drill: done" -Filter "$FLT" -Timeout 300 >"$LOG" 2>&1
		names="held running face approach pierced bore sound spin fxreset fx fxcool"
		;;
	wall)
		S="${DRILL_PRE:-}sv_random_seed 7;r_fullbright 1;vr_geomod 0;map vrtesthall;wait15;$GIVE;$T held"
		S="$S;$T flataim at -226.625 550 88.062 88.901 7;wait30;+forward;wait100;-forward;wait45"
		S="$S;$T flataim reset;wait60;$T flataim idle;screenshot;+attack;wait5;screenshot"
		S="$S;wait30;$T flataim reset;wait60;$T flataim;screenshot;-attack;wait30;$T flataim reset;wait60;$T flataim idle;screenshot"
		S="$S;wait5;echo drill: done;toggleconsole;quit"
		bash "$KIT/run.sh" "$AGENT" -ExtraArgs "-flatscreenmode" -Clean -Script "$S" -QuitOn "drill: done" -Filter "$FLT" \
			-Timeout 120 -Out "drill_wall.png" >"$LOG" 2>&1
		names="held flataim"
		;;
	aim)
		# (the wall behind the faced one: the crosshair's ray passes over the faced one, a low wall under the eye)
		S="${DRILL_PRE:-}sv_random_seed 7;vr_particle_seed 7;r_fullbright 1;vr_geomod 1;vr_geomod_protect 0;map e1m1;wait15;$GIVE;$T held"
		S="$S;$T face;wait30;$T face;wait20;$T flataim look 0 90;wait30;$T flataim stand 56;wait45;$T flataim reset;wait60;$T flataim idle;screenshot"
		S="$S;+attack;wait20;$T flataim reset;wait60;$T flataim;$T fxreset;+forward;wait216;$T fx carved;screenshot;-forward;wait45;$T flataim carved 1.5 ${AIM_HOLE:-4}"
		S="$S;-attack;wait108;$T fxcool"
		S="$S;$T flataim look 70;wait45;$T flataim reset;+attack;wait150;$T flataim carved;screenshot;-attack;wait20"
		S="$S;$T flataim look -60;wait45;$T flataim reset;+attack;wait150;$T flataim;screenshot;-attack;wait20"
		S="$S;echo drill: done;toggleconsole;quit"
		bash "$KIT/run.sh" "$AGENT" -ExtraArgs "-flatscreenmode" -Clean -Script "$S" -QuitOn "drill: done" -Filter "$FLT" \
			-Timeout 300 -Out "drill_aim.png" >"$LOG" 2>&1
		grep -a -E "^drill_(flataim|fx|fxcool): [a-z0-9]" <"$LOG" | tr -d '\r' | grep -av "passed," | cut -c1-240
		names="held face flataim fxreset fx fxcool"
		;;
	hold)
		# drillburn s2 (the mock headset, e1m1): the bit held on a spot of the faced wall. As stone: moved 8 units aside
		# after 0.35 s (the progress lost, no hole), then held: the hole after its 0.5 s; at the hole's bottom as metal:
		# no hole at 0.55 s (the strain rising), the hole after 0.8 s; as dirt, in the wall opposite (a third
		# sphere deep the player's own box meets the first wall before the bit does): after 0.3 s. The effects build from few to many.
		S="${DRILL_PRE:-}sv_random_seed 7;vr_particle_seed 7;vr_geomod 1;vr_geomod_protect 0;map e1m1;wait15;$GIVE;$LEVEL;$FACE"
		S="$S;vr_drill_fx_force 1;$T approach;wait10;$T hold reset;+attack;wait25;$T hold shift;wait25;$T hold lost;wait50;$T hold gave 0.5;-attack;wait40"
		S="$S;vr_drill_fx_force 0;$T press;wait5;$T hold reset;+attack;wait40;$T hold none;wait50;$T hold gave 0.8;-attack;wait40"
		S="$S;vr_drill_fx_force 3;$T flataim at 480 -296 72 180 0;wait40;$T face;wait30;$T approach;wait10;$T hold reset;+attack;wait18;$T hold none;wait40;$T hold gave 0.3;-attack;wait40"
		S="$S;vr_drill_fx_force -1;echo drill: done;toggleconsole;quit"
		bash "$KIT/run.sh" "$AGENT" -Clean -Script "$S" -QuitOn "drill: done" -Filter "$FLT" -Timeout 300 >"$LOG" 2>&1
		grep -a -E "^drill_hold: [a-z]" <"$LOG" | tr -d '\r' | grep -av "passed," | cut -c1-200
		names="face hold"
		;;
	through)
		# drilldecal s0 (the mock headset): the bit put on a line from the eye and bored on along it, its tip pressed 10
		# units in (the whole bit: the hold lets a hand push it that far before the wall gives), 22 (flat play's share of
		# the drill let in) or on the face: through
		# a thick wall, a corner, the ceiling and the floor of e1m1's start, then in the destruction yard a thin wall, a
		# corner, the roof and the ground. No closed pocket, no gap, the spheres a radius apart (as many a metre as
		# before the hold), each as wide as the bore's radius, none refused.
		TH() { echo "$T through start $1 $2;vr_waitprint 900 \"drill_through: the line\";wait40;$T through check $3"; }
		# (drillfloor: no fuel burnt here. A tank of 100 is 18.2 s of trigger, 5.5 a second; e1m1's four cases are 17
		# spheres on one press, 17.5 to 19 s by how many frames the pool takes over each carve: on a busy PC the tank
		# ran dry in the floor, the last case, in a third of the runs -- "its engine stopped", no line's end. A stall
		# says what the bit did: the drill_why lines, drill::whyDump.)
		S="${DRILL_PRE:-}sv_random_seed 7;vr_geomod 1;vr_geomod_protect 0;vr_chainsaw_fuel_use 0;vr_chainsaw_idle_fuel_use 0"
		S="$S;map e1m1;wait15;$GIVE;+attack;wait30"
		S="$S;$(TH thick 10 5);$(TH corner 22 2);$(TH ceiling 0 1);$(TH floor 22 4);-attack;wait20"
		S="$S;map vrdestruct;wait15;$GIVE;+attack;wait30"
		S="$S;$(TH thin 10 1);$(TH corner 0 1);$(TH ceiling 22 1);$(TH floor 10 4);-attack;wait20;echo drill: done;toggleconsole;quit"
		bash "$KIT/run.sh" "$AGENT" -Clean -Script "$S" -QuitOn "drill: done" -Filter "$FLT|vr_waitprint" -Timeout 600 >"$LOG" 2>&1
		grep -a -E "^drill_through: [a-z0-9]|vr_waitprint: timed" <"$LOG" | tr -d '\r' | grep -av "passed," | cut -c1-260
		names="through"
		;;
	flatpit)
		# drillfloor (-flatscreenmode, the real drill, a solid player; never setpos: it turns noclip on): in the
		# destruction yard walked up to the stone wall with the trigger held and on into it: the pit under the bit held
		# and part grown before the wall gives (the eye's picture then); the trigger pressed again there (walking in, the
		# bit climbs the wall by 12 units and its spot starts over with it: how full the strain gets needs it settled),
		# the pit gone with the hole after the stone's 0.5 s; in
		# e1m1 stood on the open floor looking straight down (88), the trigger held: the floor's pit laid, gone with its
		# hole. (88, not the aim mode's 70: at 70 the arms' reach -- vr_drill_flat_arm -- leaves the bit 3 units above an
		# open floor, nothing bored: ROUND28 "drillfloor f2", open.)
		# Shots: scratch/drill_flatpit.png (the wall's pit part grown; the hole; the floor's hole).
		S="${DRILL_PRE:-}sv_random_seed 7;vr_particle_seed 7;vr_geomod 1;vr_geomod_protect 0;map vrdestruct;wait30;$GIVE;$T held"
		S="$S;$T flataim at -560 560 24 -90 0;wait30;$T flataim stand 56;wait45;$T hold reset;+attack;wait20;+forward;wait48"
		S="$S;$T hold none;screenshot;-attack;wait30;$T hold reset;+attack;wait60;$T hold gave 0.5;screenshot;-forward;-attack;wait40"
		S="$S;map e1m1;wait15;$GIVE;$T flataim look 88;wait45;$T hold reset;+attack;wait150;$T hold pitgone;screenshot;-attack;wait20"
		S="$S;echo drill: done;toggleconsole;quit"
		bash "$KIT/run.sh" "$AGENT" -ExtraArgs "-flatscreenmode" -Clean -Script "$S" -QuitOn "drill: done" -Filter "$FLT" \
			-Timeout 300 -Out "drill_flatpit.png" >"$LOG" 2>&1
		grep -a -E "^drill_hold: [a-z]" <"$LOG" | tr -d '\r' | grep -av "passed," | cut -c1-200
		names="held hold"
		;;
	pvp)
		# drillburn s1 (-flatscreenmode, splitscreen co-op, e1m1): a second seat joins; stood on the bit, the drill's
		# and then the chainsaw's cut of him against a gun's shot and a sword's blow in every mode (co-op, teamplay
		# 1 and 2, deathmatch, teams); the drill binds no player, the holder is never cut; the chainsaw's cut kills him.
		# Allow co-op hits here so teamplay, including its no-damage case, controls the comparison.
		S="${DRILL_PRE:-}vr_mp_friendly_fire 1;deathmatch 0;coop 1;maxplayers 4;map e1m1;wait15;$GIVE;$T held;seat_fill 2;wait150;$T pvp"
		S="$S;vr_test_give_flags 0;impulse 149;wait15;impulse 230;wait20;$T pvp kill;wait30;echo drill: done;toggleconsole;quit"
		bash "$KIT/run.sh" "$AGENT" -ExtraArgs "-flatscreenmode -noudp" -Clean -Script "$S" -QuitOn "drill: done" \
			-Filter "$FLT|teammate|killed by" -Timeout 300 >"$LOG" 2>&1
		grep -a -E "^drill_pvp: [a-z]|teammate|killed by" <"$LOG" | tr -d '\r' | grep -av "passed," | cut -c1-200
		names="held pvp"
		;;
	arms)
		MOST="${ARMS_MOST:-1.1 1.27}"
		sweep() { echo "$T flataim look -80;wait60;$T arms reset;$T arms sweep -80 80 216;wait220;$T arms $1 $MOST;$T flataim look 0;wait30"; }
		bore() { echo "$T flataim stand $1;wait45;$T arms reset;+attack;wait200;$T arms wall$1 $MOST;-attack;wait60"; }
		CROUCH="vr_mock_key ctrl down;wait60"; UP="vr_mock_key ctrl up;wait60"
		S="${DRILL_PRE:-}sv_random_seed 7;vr_particle_seed 7;r_fullbright 1;vr_geomod 1;vr_geomod_protect 0;map e1m1;wait15"
		S="$S;god;notarget;vr_test_give_wid ${ARMS_WID:-14};vr_test_give_flags ${ARMS_FLAGS:-1};impulse 149;wait15;impulse 230;wait60"
		S="$S;$(sweep stand);$CROUCH;$(sweep crouch);$UP;+attack;wait30;$(sweep stand_bore);$CROUCH;$(sweep crouch_bore);$UP;-attack;wait60"
		S="$S;$T face;wait30;$T face;wait20;$T flataim look 0 90;wait30;$(bore 80);$(bore 60);$(bore 40)"
		S="$S;$T arms reset;+attack;+forward;wait300;$T arms walkin $MOST;-forward;wait60;$(sweep hole);$CROUCH;$(sweep hole_crouch);$UP"
		S="$S;$T arms reset;+moveleft;$T arms sweep 0 40 72;wait80;-moveleft;+moveright;$T arms sweep 40 -40 144;wait150;-moveright;$T arms strafe $MOST;-attack"
		S="$S;echo drill: done;toggleconsole;quit"
		bash "$KIT/run.sh" "$AGENT" -ExtraArgs "-flatscreenmode" -Clean -Script "$S" -QuitOn "drill: done" -Filter "$FLT" \
			-Timeout 300 >"$LOG" 2>&1
		grep -a -E "^drill_arms: [a-z0-9_]+: " <"$LOG" | tr -d '\r' | grep -av "passed,"
		names="arms"
		;;
	esac
	log=$(tr -d '\r' <"$LOG")
	grep -a -E "ENGINE|TIMEOUT|^drill_(measure|bore|grind|foe|face|lying|held|running|sound|spin): [a-z]" <<<"$log" | grep -av "passed," | cut -c1-170
	for n in $names; do
		# (each phase's every verdict line: a phase run twice (grind, running) must pass both times)
		bad=$(grep -aE "^drill_$n: [0-9]+ passed, [0-9]+ failed" <<<"$log" | grep -cv ", 0 failed")
		cnt=$(grep -acE "^drill_$n: [0-9]+ passed, [0-9]+ failed" <<<"$log")
		check $([ "$cnt" -gt 0 ] && [ "$bad" = 0 ] && echo 1 || echo 0) "$mode: drill_$n ($cnt verdicts, $bad failing)"
	done
	press_bad=$(grep -aE "^drill_press: [0-9]+ passed, [0-9]+ failed" <<<"$log" | grep -cv ", 0 failed")
	check $([ "$press_bad" = 0 ] && echo 1 || echo 0) "$mode: every press met the wall ($press_bad did not)"
done
verdict; exit $fail
