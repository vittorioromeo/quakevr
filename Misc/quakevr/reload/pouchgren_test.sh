#!/bin/bash
# pouchgren_test.sh <agent> -- one grenade from either pouch (QC vr_grenade.qc VR_HandGrenade_Make; archive/ROUND21.md, "One
# grenade from either pouch"), headless:
#   1. the ammo pouch shows the launchers' rounds as many as the reserve has (0, 1, 3, 9 rockets: up to 3 rockets, 4
#      grenades, 4 proximity grenades; vr_dumpview's vrpouch_ammo.mdl frame), the multi-grenades on its skin 1;
#   2. a grenade from the ammo pouch armed by its trigger (the pin) and let go of goes off as the back pouch's does;
#      armed, it is not loaded at the grenade launcher's muzzle;
#   3. a grenade from the back pouch (the grenade launcher in the other hand) goes into the grenade launcher; B/Y held
#      there gives a multi-grenade, which goes in too (the empty launcher takes the other kind: ammomags); one from the
#      ammo pouch goes back into the
#      back pouch (its rocket refunded);
#   4. a proximity grenade from the back pouch (the proximity launcher in the other hand) goes into the proximity
#      launcher; one from the ammo pouch armed and let go of is a mine, which goes off as the player stands by it;
#   5. a grenade lying about (unarmed), shot: it goes off.
#   6. the proximity grenade's own size (vr_prox_scale 0.47; the author's note vrfiringrange_2026-10-08_14-30-12: 35-40%
#      smaller): drawn 0.6 of its size at the other grenades' 0.78, its box with it; the grenade's own unchanged.
# Prints PASS/FAIL per check; exits 1 on a failure.
AGENT=$1; KIT=${KIT:-C:/OHWorkspace/qvr-kit}
export TB_COLLECT_STUBS=${TB_COLLECT_STUBS-1} # (the collect pass without its log-reading tools: testbatch.sh)
export TB_NODRAW=${TB_NODRAW-1} # (batched frames not drawn: no check here reads the drawing; testbatch.sh)
# (The body: tb_main plays its runs as batches, testbatch.sh; TB_SLOW=1: each alone by run.sh, as before.)
tb_body() {
fail=0
source "$(dirname "$0")/../qvrtest.sh"
REP="vr_reload_test 0;impulse 125;wait2"
F="^reload: (off hand|rockets|[0-9] into)|^grenade: (hand|proximity|the proximity|grenade|vr_ammo_front|an unarmed|let go)|^ammo pouch: frame"
POUCH="vr_mock_hand_to main ammopouch;wait5;vr_mock_hand_to main ammopouch;wait5"
BACK="vr_mock_hand_to main grenadepouch;wait5;vr_mock_hand_to main grenadepouch;wait5"
GRIP="+grabmain;vr_mock_button main grip 1;wait10"
LETGO="vr_mock_button main grip 0;-grabmain;wait5"
PIN="+attack;wait3;-attack;wait3"
AWAY="vr_mock_hand main 0.25 1.1 -0.3 0 0 0;wait5"
# (The back pouch's grenade comes out turned to be thrown, along the hand: brought to the muzzle by the mock as the
# ammo pouch's is, it lies across the barrel; test step 17 holds it there the right way, as a hand turned to it would.)
HELD="vr_reload_test 17;impulse 125;wait10"
LPORT="vr_mock_hand_to main lport 6;wait5;vr_mock_hand_to main lport 6;wait10;vr_mock_hand_to main lport;wait5;vr_mock_hand_to main lport;wait20"

# The off hand holding the launcher (impulse $1), its muzzle up ahead, emptied into the reserve; the main hand empty.
setup() {
    echo "map e1m1;wait60;developer 1;god;vr_reload_debug 1;vr_weapon_grip_mode 1;impulse 9;wait2;impulse $1;wait3;vr_test_weaponinst 7;impulse 120;wait3;give r 30;vr_mock_hand main 0.25 1.1 -0.3 0 0 0;vr_mock_hand off -0.15 1.0 ${OFFZ:--0.40} 140 0 0;wait10;vr_reload_test 5;impulse 125;wait2"
}
last() { echo "$1" | grep "^reload: off hand" | tail -1; }
clip() { last "$1" | sed -E 's/^reload: off hand weapon [0-9]+ clip ([0-9]+) .*/\1/'; }
# (vr_dumpview's "ammo pouch: frame F rounds N skin S <model>": the leather's frame, the rounds drawn in it, their skin.)
frames() { echo "$1" | grep "^ammo pouch: frame" | sed -E 's/^ammo pouch: frame ([0-9]+) rounds ([0-9]+) skin ([0-9]+) .*/\1\/\2\/\3/' | tr -d '\r' | tr '\n' ' ' | sed 's/ $//'; }
model() { echo "$1" | grep "^ammo pouch: frame" | tail -1 | sed -E 's/.* (progs\/[a-z_]+\.mdl).*/\1/' | tr -d '\r'; }

# 1. The pouch's rounds by the reserve: 0, 1, 3, 9 (frame/rounds/skin: the empty pouch 0; the leather's frame by the
# kind, rockets 6, grenades 4, proximity grenades 5; a round each up to 5, the grenades muted, skin 1; vr_pouchitems.cpp).
# The rocket and grenade launchers (ammomags, QVR_NET_VERSION 50): the pouch in two halves, up to two a half: the left
# the multi-rockets' (impulse 9's 100: always 2, the first round drawn while the right is empty: skin 1), the right the
# rockets' (0, 1, 2, 2). The proximity launcher has no other kind: one pouch, as before. (Since 1429293b6, halves only
# while both kinds are carried: at 0 rockets the multi-rockets alone fill the whole pouch, 5 rounds, skin 1.)
for row in "160 rocket_launcher 6/5/1_6/3/0_6/4/0_6/4/0" "158 grenade_launcher 4/5/1_4/3/1_4/4/1_4/4/1" "159 proximity_launcher 0/0/0_5/1/1_5/3/1_5/5/1"; do
    set -- $row; name=${2//_/ }; want=${3//_/ }
    S="$(setup $1)"
    log=$(tb_run_sh -Script "$S;give r 0;wait5;vr_dumpview;give r 1;wait5;vr_dumpview;give r 3;wait5;vr_dumpview;give r 9;wait5;vr_dumpview;toggleconsole;quit" -Filter "$F" 2>&1)
    check $([ "$(frames "$log")" = "$want" ] && echo 1 || echo 0) "$name: the pouch shows 0, 1, 3, 9 rounds as frames.skins $(frames "$log") (want $want)"
done
# (No rockets: the multi-grenades alone, the whole pouch, up to five (1429293b6: halves only with both kinds carried).
# The ammo button's switch, impulse 42, is refused in the headset since ammomags: the halves show both kinds instead.)
log=$(tb_run_sh -Script "$(setup 158);give r 0;wait5;$REP;vr_dumpview;toggleconsole;quit" -Filter "$F" 2>&1)
m=$(echo "$log" | grep "^reload: rockets" | tail -1 | sed -E 's/.*multi-rockets ([0-9]+).*/\1/')
want="4/$((m < 5 ? m : 5))/1 progs/mervup.mdl"; [ "$m" = 0 ] && want="0/0/0 -"
got="$(frames "$log") $(model "$log")"; [ "$m" = 0 ] && got="$(frames "$log") -"
check $([ "$got" = "$want" ] && echo 1 || echo 0) "the pouch, no rockets: $m multi-rockets shown as $got (want $want: the multi-grenades)"

# 2. The ammo pouch's grenade armed by hand goes off; armed, it doesn't load.
log=$(tb_run_sh -Script "$(setup 158);$POUCH;$GRIP;$PIN;$AWAY;$LETGO;wait400;$REP;toggleconsole;quit" -Filter "$F" 2>&1)
check $(echo "$log" | grep -q "hand grenade armed (the pin pulled)" && echo "$log" | grep -q "^grenade: grenade goes off" && echo 1 || echo 0) "the ammo pouch's grenade: the pin pulled, let go of, it goes off ($(echo "$log" | grep -m1 "goes off" | cut -c1-60))"
blog=$(tb_run_sh -Script "$(setup 158);$BACK;$GRIP;$PIN;$AWAY;$LETGO;wait400;$REP;toggleconsole;quit" -Filter "$F" 2>&1)
check $(echo "$blog" | grep -q "hand grenade armed (the pin pulled)" && echo "$blog" | grep -q "^grenade: grenade goes off" && echo 1 || echo 0) "the back pouch's grenade: the same"
log=$(tb_run_sh -Script "$(setup 158);$POUCH;$GRIP;$PIN;$LPORT;$REP;toggleconsole;quit" -Filter "$F" 2>&1)
check $(echo "$log" | grep -q "hand grenade armed" && [ "$(clip "$log")" = 0 ] && ! echo "$log" | grep -q "^reload: 1 into" && echo 1 || echo 0) "an armed grenade at the muzzle is not loaded (clip $(clip "$log"))"

# 3. The back pouch's grenade into the grenade launcher; the multi-grenade; the ammo pouch's back into the back pouch.
log=$(tb_run_sh -Script "$(setup 158);$REP;$BACK;$GRIP;$REP;$HELD;$REP;toggleconsole;quit" -Filter "$F" 2>&1)
check $(echo "$log" | grep -q "^grenade: hand grenade taken from the pouch" && echo "$log" | grep -q "^reload: rockets 33 " && [ "$(clip "$log")" = 1 ] && echo 1 || echo 0) "the back pouch's grenade goes into the grenade launcher (rockets 34 -> 33, clip $(clip "$log"))"
# (The multi-grenade from the back pouch: the hand's B/Y held as it grips (VR_HandGrenade_WantsMulti; the launcher's
# ammo mode no longer switches by its button in the headset, ammomags); the empty launcher takes the other kind.)
log=$(tb_run_sh -Script "$(setup 158);$REP;vr_mock_button main secondary 1;wait3;$BACK;$GRIP;vr_mock_button main secondary 0;wait3;$REP;$HELD;$REP;toggleconsole;quit" -Filter "$F" 2>&1)
m0=$(echo "$log" | grep "^reload: rockets" | head -1 | sed -E 's/.*multi-rockets ([0-9]+).*/\1/')
m1=$(echo "$log" | grep "^reload: rockets" | tail -1 | sed -E 's/.*multi-rockets ([0-9]+).*/\1/')
check $(echo "$log" | grep -q "^grenade: hand multi-grenade taken" && [ $((m0 - m1)) = 1 ] && [ "$(clip "$log")" = 1 ] && echo 1 || echo 0) "B/Y held: the back pouch's multi-grenade goes in (multi-rockets $m0 -> $m1)"
log=$(tb_run_sh -Script "$(setup 158);$POUCH;$GRIP;$REP;$BACK;$LETGO;$REP;toggleconsole;quit" -Filter "$F" 2>&1)
check $(echo "$log" | grep -q "put back in the pouch" && echo "$log" | grep "^reload: rockets" | tail -1 | grep -q "^reload: rockets 34 " && echo 1 || echo 0) "the ammo pouch's grenade let go of at the back pouch goes in (rockets 34)"

# 4. Proximity grenades: the back pouch's into the proximity launcher; the ammo pouch's armed and let go of: a mine.
log=$(tb_run_sh -Script "$(setup 159);$BACK;$GRIP;$REP;$HELD;$REP;toggleconsole;quit" -Filter "$F" 2>&1)
check $(echo "$log" | grep -q "^grenade: hand proximity grenade taken" && [ "$(clip "$log")" = 1 ] && echo 1 || echo 0) "the back pouch's proximity grenade goes into the proximity launcher (clip $(clip "$log"))"
log=$(tb_run_sh -Script "$(setup 159);$POUCH;$GRIP;$PIN;$AWAY;$LETGO;wait20;$REP;wait400;$REP;toggleconsole;quit" -Filter "$F" 2>&1)
mines=$(echo "$log" | grep "^reload: rockets" | sed -E 's/.* ([0-9]+) mines.*/\1/' | tr '\n' ' ')
check $(echo "$log" | grep -q "proximity grenade armed" && echo "$log" | grep -q "a mine" && [ "$mines" = "0 1 0 " ] && echo 1 || echo 0) "the ammo pouch's proximity grenade armed, let go of: a mine, gone off by the player (mines $mines)"
log=$(tb_run_sh -Script "$(setup 159);$POUCH;$GRIP;$PIN;$LPORT;$REP;toggleconsole;quit" -Filter "$F" 2>&1)
check $(echo "$log" | grep -q "proximity grenade armed" && [ "$(clip "$log")" = 0 ] && echo 1 || echo 0) "an armed proximity grenade is not loaded (clip $(clip "$log"))"

# 5. A grenade lying about, shot (test step 19): it goes off.
log=$(tb_run_sh -Script "$(OFFZ=-0.2 setup 158);vr_reload_test 12;impulse 125;wait60;vr_reload_test 19;impulse 125;wait30;$REP;toggleconsole;quit" -Filter "$F|set off" 2>&1)
check $(echo "$log" | grep -q "^grenade: grenade goes off" && echo "$log" | grep -q "rockets [0-9]* .*, 0 rounds lying" && echo 1 || echo 0) "a grenade lying about, shot, goes off"

# 6. The proximity grenade's size: the back pouch's, as drawn (VR_GrenShot_Make's print), at vr_prox_scale 0.47 and 0.78.
size() { echo "$1" | grep -m1 "^grenade: .*($2) drawn" | sed -E "s/.* drawn ([-0-9.]+) .*/\1/"; }
p47=$(size "$(tb_run_sh -Script "$(setup 159);$BACK;$GRIP;toggleconsole;quit" -Filter "drawn" 2>&1)" progs/proxbomb.mdl)
p78=$(size "$(tb_run_sh -Script "vr_prox_scale 0.78;$(setup 159);$BACK;$GRIP;toggleconsole;quit" -Filter "drawn" 2>&1)" progs/proxbomb.mdl)
g78=$(size "$(tb_run_sh -Script "$(setup 158);$BACK;$GRIP;toggleconsole;quit" -Filter "drawn" 2>&1)" progs/grenade.mdl)
check $(awk -v a="$p47" -v b="$p78" -v g="$g78" 'BEGIN { r = a / b; print (a > 0 && b > 0 && g > 0 && r > 0.58 && r < 0.63) ? 1 : 0 }') "the proximity grenade 40% smaller than at 0.78 (drawn $p47 against $p78 units across; the grenade $g78)"
verdict
exit $fail
}
source "$(dirname "$0")/../testbatch/testbatch.sh"
tb_main "$AGENT" tb_body "$@"
