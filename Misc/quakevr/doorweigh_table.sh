#!/bin/bash
# doorgrab step 2: what a hand, two hands and the flat H / B do with a thing by its weight: the two crates and one door
# piece at several Door Debris Weights, the same steps. usage: bash dg_weigh.sh <agent> [vr|flat|all] [weights]
A=${1:?agent}; MODE=${2:-all}; WEIGHTS=${3:-"0.4 1 2 4"}
KIT=C:/OHWorkspace/qvr-kit; T=vr_geomoddoors_test
rep() { local s="" i; for ((i = 0; i < $1; i++)); do s="$s$2;"; done; printf '%s' "$s"; }
GM="+grabright;vr_mock_button main grip 1"; GMU="-grabright;vr_mock_button main grip 0"
GO="+graboff;vr_mock_button off grip 1"; GOU="-graboff;vr_mock_button off grip 0"
PARK="vr_mock_hand main 0.25 1.1 -0.2 0 0 0;vr_mock_hand off -0.25 1.1 -0.2 0 0 0"
steps_vr() { # <what to face> <label>
	local s=""
	# one hand: the hand put on it, the grip pressed (its own touch; "touch" says whether that took it), else handed
	# over (VR_Carry_Start, as the crate tests do); dragged 18 toward the player, lifted 24, thrown
	s="$s$T face $1 20;wait10;$T reach both 3;wait10;$GM;wait12;$T took 1 $2/1h-touch;$T take;wait10;$T took 1 $2/1h-grab;$T mark;"
	s="$s$(rep 12 "$T pull main 1.5 0;wait2")wait40;$T went 0 0 0 $2/1h-drag18;"
	s="$s$(rep 12 "$T pull main 0 2;wait2")wait40;$T went 0 0 0 $2/1h-lift24;"
	s="$s$(rep 6 "$T pull main -5 2;wait1")$GMU;wait120;$T went 0 0 0 $2/1h-throw;$PARK;wait20;"
	# both hands: the main hand as above, then the off hand's grip too (its own touch)
	s="$s$T face $1 20;wait10;$T reach both 3;wait10;$GM;wait12;$T take;wait10;$GO;wait15;$T took 2 $2/2h-grab;$T mark;"
	s="$s$(rep 12 "$T pull both 1.5 0;wait2")wait40;$T went 0 0 0 $2/2h-drag18;"
	s="$s$(rep 12 "$T pull both 0 2;wait2")wait40;$T went 0 0 0 $2/2h-lift24;"
	s="$s$(rep 6 "$T pull both -5 2;wait1")$GMU;$GOU;wait120;$T went 0 0 0 $2/2h-throw;$PARK;wait20;"
	printf '%s' "$s"
}
HD="vr_mock_key h down;wait3;vr_mock_key h up"
steps_flat() { # <what to face> <label>: H takes it, backing away 35 frames drags it, a held B throws it
	printf '%s' "$T face $1 4;wait10;$T mark;$HD;wait20;+back;wait35;-back;wait10;$T went 0 0 0 $2/flat-drag;vr_mock_key b down;wait85;vr_mock_key b up;wait120;$T went 0 0 0 $2/flat-throw;"
}
DOOR="vr_geomod 1;map e1m1;wait15;god;notarget;$T before;$T blast;vr_waitprint 1200 geomoddoors: bodies at rest;"
CRATE() { printf '%s' "map e1m1;wait15;god;notarget;vr_test_spawn $1;vr_test_spawn_dist 80;impulse 241;wait60;"; }
F="^geomoddoors: (the [0-9.]+ kg thing|facing)|^flat (grab|throw): |^carry: (lost|let go|stuck|both|dead|stopped)"
run() { # <label> <extra args> <script>
	echo "== $1"
	bash $KIT/run.sh $A ${2:+-ExtraArgs "$2"} -Script "$3echo geomoddoors: weigh done;toggleconsole;quit" -Filter "$F|weigh done" -QuitOn "geomoddoors: weigh done" -Timeout 400 2>&1 | tr -d '\r' | grep -a "^geomoddoors\|^flat\|^carry\|TIMEOUT\|ENGINE" | cut -c1-200
}
VRC="developer 1;vr_mock_hand_to_absolute 1;"
if [ "$MODE" != flat ]; then
	run "VR small crate" "" "$VRC$(CRATE 107)$(steps_vr crate crate40)"
	run "VR big crate" "" "$VRC$(CRATE 108)$(steps_vr crate crate65)"
	S="$DOOR$VRC"
	for w in $WEIGHTS; do S="${S}vr_geomod_door_weight $w;wait5;$(steps_vr heavy heavy@$w)"; done
	run "VR door piece (the heaviest) at $WEIGHTS" "" "$S"
fi
if [ "$MODE" != vr ]; then
	FL="-flatscreenmode -loopbackonly"; FC="developer 1;vr_flat_grab_reach 1.25;vr_flat_grab_hold_down 0.18;vr_flat_grab_hold 0;"
	run "flat small crate" "$FL" "$FC$(CRATE 107)$(steps_flat crate crate40)"
	run "flat big crate" "$FL" "$FC$(CRATE 108)$(steps_flat crate crate65)"
	S="$DOOR$FC"
	for w in $WEIGHTS; do S="${S}vr_geomod_door_weight $w;wait5;$(steps_flat heavy heavy@$w)"; done
	run "flat door piece (the heaviest) at $WEIGHTS" "$FL" "$S"
fi
