#!/bin/bash
# shellrot_test.sh <agent> -- a shell sliding into the gun turns to lie as the receiver takes it (his words_1201a item 2;
# vr_collectfx.cpp turnGoingIn, vr_reload_insert_turn_time), headless. Each run ends on the copy's "turned in" line
# (vr_debug_collect_fx 1: its axis's degrees off the receiver's way on its first frame drawn and on its last), -QuitOn:
#   1. VR, the shotgun in the off hand, a shell let go of at its port held turned off the tube: off on its first frame,
#      under 3 degrees on its last (the slide's 0.13 s, about four time constants);
#   2. the same with the turn off (tune vr_reload_insert_turn_time 0, the old way): it stays as it was let go of;
#   3. VR, the super shotgun broken open: the pouch's pair into its chambers, under 3 degrees on its last frame;
#   4. flat-screen (-flatscreenmode), the procedural reload of the shotgun: the free hand's round, the same code.
# Prints PASS/FAIL per check and the verdict `shellrot: N passed, M failed`; exits 1 on a failure.
AGENT=$1; KIT=${KIT:-C:/OHWorkspace/qvr-kit}
fail=0
source "$(dirname "$0")/../qvrtest.sh"
QT_NAME=shellrot
S=${SCRATCH:-C:/OHWorkspace/qvr-agents/$AGENT/scratch}
TURNED="collect fx: turned in"
PRE="vr_reload_shell_pairs 0;map e1m1;wait60;developer 1;vr_reload_debug 1;vr_debug_collect_fx 1;vr_weapon_grip_mode 1;impulse 9;wait2;impulse 154;wait3;vr_test_weaponinst 7;impulse 120;wait3;give s 30;vr_reload_test 5;impulse 125;wait2;vr_mock_hand off -0.15 1.25 -0.40 50 0 0;vr_mock_hand main 0.25 1.1 -0.3 0 0 0;wait10"
SSG="map e1m1;wait60;developer 1;vr_reload_debug 1;vr_debug_collect_fx 1;vr_weapon_grip_mode 1;vr_reload_ssg_open_flick 1;impulse 9;wait2;impulse 155;wait3;vr_test_weaponinst 7;impulse 120;wait3;give s 30;vr_mock_hand off -0.15 1.25 -0.40 50 0 0;vr_mock_hand main 0.25 1.1 -0.3 0 0 0;wait10"
FIRE="+offhandattack;wait10;-offhandattack;wait70"
BY="vr_mock_button off secondary 1;wait3;vr_mock_button off secondary 0;wait40"
POUCH="vr_mock_hand_to main ammopouch;wait5;vr_mock_hand_to main ammopouch;wait5"
GRIP="+grabmain;vr_mock_button main grip 1;wait10"
# (The held shell turned well off the tube's way: the main hand yawed and rolled before it goes to the port.)
TWIST="vr_mock_hand main 0.25 1.1 -0.3 10 50 40;wait5"
INS="vr_mock_hand_to main lport 6;wait5;vr_mock_hand_to main lport 6;wait10;vr_mock_hand_to main lport;wait3"
AT="vr_mock_hand_to main lport 8;wait5;vr_mock_hand_to main lport 8;wait10;vr_mock_hand_to main lport;wait5;vr_mock_hand_to main lport;wait10"
FBASE="vr_flat_holsters 0;map vrtesthall;god;notarget;developer 1;vr_debug_collect_fx 1;vr_flat_autoreload 0;vr_flat_proc_reload 1;wait5;setpos 0 300 25 0 90 0;wait5;impulse 154;wait20;+attack;wait300;-attack;wait10;vr_mock_key r down;wait2;vr_mock_key r up"
run() { # <tag> <script> [run.sh options]: the run's turned-in line into $tag's log
    local tag=$1 script=$2; shift 2
    bash $KIT/run.sh $AGENT "$@" -Script "$script;wait600;echo shellrot: $tag timed out;toggleconsole;quit" \
        -QuitOn "$TURNED|^shellrot: $tag timed out" -Timeout 240 -Filter "$TURNED|^shellrot:|collect fx: progs" > "$S/shellrot_$tag.log" 2>&1
    grep -a "^$TURNED" "$S/shellrot_$tag.log" | head -1
}
nums() { echo "$1" | sed 's/.* \([0-9.-]*\) deg off .*, \([0-9.-]*\) after \([0-9]*\) frames.*/\1 \2 \3/'; }

now=$(run now "$PRE;$POUCH;$GRIP;$TWIST;$INS"); n=$(nums "$now")
before=$(run before "$PRE;tune vr_reload_insert_turn_time 0;$POUCH;$GRIP;$TWIST;$INS"); b=$(nums "$before")
echo "shellrot: shotgun before (turn off): first, last, frames: ${b:-none}; now: ${n:-none}"
check $(echo "$n" | awk 'NF == 3 && $1 >= 10 && $2 >= 0 && $2 < 3 && $3 >= 5 { ok = 1 } END { print ok ? 1 : 0 }') "VR shotgun: the shell turns into the tube's way (first, last degrees, frames: ${n:-none})"
check $(echo "$b" | awk 'NF == 3 && $1 >= 10 && ($1 - $2)^2 < 1 { ok = 1 } END { print ok ? 1 : 0 }') "the turn off (the old way): it stays as let go of (${b:-none})"
ssg=$(run ssg "$SSG;$FIRE;$BY;$POUCH;$GRIP;$TWIST;$AT"); s=$(nums "$ssg")
check $(echo "$ssg" | grep -q "vr_shell_pair" && echo "$s" | awk 'NF == 3 && $2 >= 0 && $2 < 3 { ok = 1 } END { print ok ? 1 : 0 }') "VR super shotgun: the pair turns into its chambers (${s:-none}; $(echo "$ssg" | sed 's/.*turned in: \([^ ]*\).*/\1/'))"
flat=$(run flat "$FBASE" -ExtraArgs -flatscreenmode); f=$(nums "$flat")
check $(echo "$f" | awk 'NF == 3 && $2 >= 0 && $2 < 3 { ok = 1 } END { print ok ? 1 : 0 }') "flat-screen procedural reload: the round turns in as in VR (${f:-none}; $(echo "$flat" | sed 's/.*turned in: \([^ ]*\).*/\1/'))"
verdict
exit $fail
