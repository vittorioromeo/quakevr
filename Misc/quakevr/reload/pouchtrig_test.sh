#!/bin/bash
# pouchtrig_test.sh <agent> -- the Pouch Grab Button (vr_pouch_grab_button; GitHub #85 item 2, ROUND26 "pouchtrigger"):
# an empty hand's trigger takes from the pouches, headless. The shotgun in the off hand, the main hand empty:
#   1. each mode (0 Grip, 1 Trigger, 2 Either) x {the off hand's gun at the ammo pouch, its trigger; the empty main hand
#      at the pouch, its trigger, then let go; its grip there; its trigger away from the pouch; its trigger held before it
#      came to the pouch}: the armed trigger fires and takes nothing; the empty hand's trigger takes a shell (Trigger,
#      Either) held while the trigger is, back in the pouch when let go of there; the grip takes (Grip, Either) or not
#      (Trigger); away, or held on the way in: nothing;
#   2. Trigger mode: the shotgun reloaded twice, shells taken by the trigger and loaded at its port; the nailgun's
#      magazine dropped (B/Y), a fresh one taken by the trigger and seated, the gun firing again; a grenade from the
#      grenade pouch by the trigger, kept by the grip as the trigger lets go, its pin then pulled by the trigger.
# Prints PASS/FAIL per check and `pouchtrig: N passed, M failed`; exits 1 on a failure.
AGENT=$1; KIT=${KIT:-C:/OHWorkspace/qvr-kit}
export TB_NODRAW=${TB_NODRAW-1} # (batched frames not drawn: no check here reads the drawing; testbatch.sh)
tb_body() {
fail=0
source "$(dirname "$0")/../qvrtest.sh"
F="^reload: (off hand|mode|a shell|a magazine|1 into)"
# (The shotgun in the off hand, loaded (8); vr_reload_pouch_shot 0: its port at the pouch does not top it up, so a shot
# shows as 7.)
PRE="vr_reload_shell_pairs 0;vr_reload_pouch_shot 0;map e1m1;wait60;developer 1;vr_reload_debug 1;vr_weapon_grip_mode 1;impulse 9;wait2;impulse 154;wait3;vr_test_weaponinst 7;impulse 120;wait3;give s 30;vr_mock_hand off -0.15 1.25 -0.40 50 0 0;vr_mock_hand main 0.25 1.1 -0.3 0 0 0;wait10"
POUCH="vr_mock_hand_to main ammopouch;wait5;vr_mock_hand_to main ammopouch;wait5"
OPOUCH="vr_mock_hand_to off ammopouch;wait5;vr_mock_hand_to off ammopouch;wait5"
OBACK="vr_mock_hand off -0.15 1.25 -0.40 50 0 0;wait5"
EMPTY="vr_reload_test 5;impulse 125;wait2" # (the off hand's gun emptied into the reserve)
REP="vr_reload_test 0;impulse 125;wait3"
TRIG="+attack;vr_mock_button main trigger 1;wait10"
UNTRIG="vr_mock_button main trigger 0;-attack;wait5"
OTRIG="+offhandattack;vr_mock_button off trigger 1;wait10;vr_mock_button off trigger 0;-offhandattack;wait5"
GRIP="+grabmain;vr_mock_button main grip 1;wait10"
LETGO="vr_mock_button main grip 0;-grabmain;wait5"
AWAY="vr_mock_hand main 0.25 1.1 -0.3 0 0 0;wait5"
LATE="wait20" # (the trigger held 0.28 s before the hand reaches the pouch: past a press's 0.125 s)

# 1. The table. The holds rows (`reload: off hand ...`): 1 start, 2 after the armed trigger at the pouch, 3 emptied (vr_reload_test 5's own),
# 4 the trigger held at the pouch, 5 let go of there, 6 the grip there, 7 let go, 8 the trigger away, 9 held on the way in.
holds() { echo "$1" | grep "^reload: off hand" | sed -n "$2p"; }
main() { holds "$1" "$2" | grep -q "main hand weapon 0 clip 0 holds a round of 1" && echo take || echo nothing; }
for row in "0 nothing take" "1 take nothing" "2 take take"; do
    set -- $row; m=$1; wtrig=$2; wgrip=$3
    log=$(tb_run_sh -Script "vr_pouch_grab_button $m;$PRE;$REP;$OPOUCH;$OTRIG;$REP;$OBACK;$EMPTY;$POUCH;$TRIG;$REP;$UNTRIG;$REP;$AWAY;$POUCH;$GRIP;$REP;$LETGO;$REP;$AWAY;$TRIG;$REP;$UNTRIG;$TRIG;$LATE;$POUCH;$REP;$UNTRIG;toggleconsole;quit" -Filter "$F" 2>&1)
    echo "$log" > "${OUT:-/dev/null}"
    n=$(echo "$log" | grep -c "^reload: off hand")
    check $([ "$n" = 9 ] && echo 1 || echo 0) "mode $m: the run's 9 reports ($n)"
    check $(holds "$log" 1 | grep -q "off hand weapon 4 clip 8 " && holds "$log" 2 | grep -q "off hand weapon 4 clip 7 .*main hand weapon 0 clip 0 holds nothing" && ! echo "$log" | grep -q "taken from the pouch by hand 0" && echo 1 || echo 0) "mode $m: the armed hand's trigger at the pouch fires (clip 8 -> $(holds "$log" 2 | sed -E 's/.*weapon 4 clip ([0-9]+) .*/\1/')), takes nothing"
    check $([ "$(main "$log" 4)" = "$wtrig" ] && echo 1 || echo 0) "mode $m: the empty hand's trigger at the pouch: $(main "$log" 4) (want $wtrig)"
    if [ "$wtrig" = take ]; then
        check $(echo "$log" | grep -q "a shell back in the pouch (hand 1)" && [ "$(main "$log" 5)" = nothing ] && echo 1 || echo 0) "mode $m: the trigger let go of at the pouch: the shell back in it"
    fi
    check $([ "$(main "$log" 6)" = "$wgrip" ] && echo 1 || echo 0) "mode $m: the empty hand's grip at the pouch: $(main "$log" 6) (want $wgrip)"
    check $([ "$(main "$log" 8)" = nothing ] && echo 1 || echo 0) "mode $m: the empty hand's trigger away from the pouch: $(main "$log" 8)"
    check $([ "$(main "$log" 9)" = nothing ] && echo 1 || echo 0) "mode $m: the trigger held before reaching the pouch (no fresh press): $(main "$log" 9)"
done

# 2. Trigger mode: whole reloads.
# The shotgun emptied, then two shells, each taken by the trigger and loaded at the port with the trigger still held.
LPORT="vr_mock_hand_to main lport 6;wait5;vr_mock_hand_to main lport 6;wait10;vr_mock_hand_to main lport;wait5;vr_mock_hand_to main lport;wait10"
ONE="$POUCH;$TRIG;$LPORT;$UNTRIG;$AWAY"
log=$(tb_run_sh -Script "vr_pouch_grab_button 1;$PRE;$EMPTY;$ONE;$REP;$ONE;$REP;toggleconsole;quit" -Filter "$F" 2>&1)
check $([ $(echo "$log" | grep -c "a shell taken from the pouch by hand 1") = 2 ] && holds "$log" 2 | grep -q "off hand weapon 4 clip 1 .*main hand weapon 0 clip 0 holds nothing" && holds "$log" 3 | grep -q "off hand weapon 4 clip 2 .*main hand weapon 0 clip 0 holds nothing" && echo 1 || echo 0) "Trigger: the shotgun loaded shell by shell from the pouch (clip $(holds "$log" 1 | sed -E 's/.*weapon 4 clip ([0-9]+) .*/\1/') -> $(holds "$log" 2 | sed -E 's/.*weapon 4 clip ([0-9]+) .*/\1/') -> $(holds "$log" 3 | sed -E 's/.*weapon 4 clip ([0-9]+) .*/\1/'))"
# The nailgun (100 nails): its magazine dropped by B/Y, a fresh one taken by the trigger, seated at the well, fired.
MPRE="map e1m1;wait60;developer 1;vr_reload_debug 1;vr_weapon_grip_mode 1;impulse 9;wait2;impulse 156;wait3;vr_test_weaponinst 7;impulse 120;wait3;give n 100;vr_mock_hand off -0.15 1.25 -0.40 50 0 0;vr_mock_hand main 0.25 1.1 -0.3 0 0 0;wait10"
WELL="vr_mock_hand_to main lport;wait5;vr_mock_hand_to main lport;wait10"
log=$(tb_run_sh -Script "vr_pouch_grab_button 1;$MPRE;vr_mock_button off secondary 1;wait3;vr_mock_button off secondary 0;wait10;$REP;$POUCH;$TRIG;$REP;$WELL;$REP;$UNTRIG;$AWAY;+offhandattack;wait15;-offhandattack;wait10;$REP;toggleconsole;quit" -Filter "$F" 2>&1)
echo "$log" > "${OUT2:-/dev/null}"
fired=$(holds "$log" 4 | sed -E 's/.*weapon 6 clip ([0-9]+) .*/\1/')
check $(holds "$log" 1 | grep -q "weapon 6 clip 0 mag 0" && echo "$log" | grep -q "a magazine of 24 taken from the pouch by hand 1: 76 left" && holds "$log" 2 | grep -q "holds a round of 24" && echo 1 || echo 0) "Trigger: the nailgun's magazine dropped, a fresh one (24) taken by the trigger"
check $(echo "$log" | grep -q "a magazine of 24 seated (hand 0): the gun holds 24" && holds "$log" 3 | grep -q "clip 24 mag 1 holds nothing | main hand weapon 0 clip 0 holds nothing" && echo 1 || echo 0) "Trigger: seated at the well (24), the hand empty"
check $([ -n "$fired" ] && [ "$fired" -lt 24 ] 2>/dev/null && echo 1 || echo 0) "Trigger: the reloaded nailgun fires (24 -> $fired)"
# The grenade pouch (the grenade launcher in the off hand): a grenade taken by the trigger; the grip squeezed, the trigger
# let go of: still held (the grip now); the trigger again pulls its pin.
GPRE="map e1m1;wait60;developer 1;god;vr_reload_debug 1;vr_weapon_grip_mode 1;impulse 9;wait2;impulse 158;wait3;vr_test_weaponinst 7;impulse 120;wait3;give r 30;vr_mock_hand main 0.25 1.1 -0.3 0 0 0;vr_mock_hand off -0.15 1.0 -0.40 140 0 0;wait10"
BACK="vr_mock_hand_to main grenadepouch;wait5;vr_mock_hand_to main grenadepouch;wait5"
log=$(tb_run_sh -Script "vr_pouch_grab_button 1;$GPRE;$BACK;$TRIG;$GRIP;$UNTRIG;$AWAY;$TRIG;$UNTRIG;$LETGO;toggleconsole;quit" -Filter "^grenade: (hand|grenade)" 2>&1)
check $(echo "$log" | grep -q "^grenade: hand grenade taken from the pouch" && echo "$log" | grep -q "hand grenade armed (the pin pulled)" && echo 1 || echo 0) "Trigger: a grenade from the grenade pouch by the trigger, kept by the grip, its pin pulled by the trigger"
verdict
exit $fail
}
source "$(dirname "$0")/../testbatch/testbatch.sh"
tb_main "$AGENT" tb_body "$@"
