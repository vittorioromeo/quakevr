#!/bin/bash
# ssgcup_test.sh <agent> -- the super shotgun "teacup" (GitHub #87, ROUND28 "issue87"): the other hand cupping the pistol
# grip (its cup hotspot, heldspot 1) never breaks it open, whichever way it then leaves: pushed down fast (the pry's own
# motion), lifted, pulled back, pushed forward, out to either side, let go of halfway down, or slid from the cup onto
# the foregrip and pushed down there, or pulled well away (the hold let go) and brought back onto the foregrip and pushed
# down, its grip held all along; a real pry on the foregrip (heldspot 0) still breaks it open. The pry and lift at 40 deg (reload_test.sh's EASY: the mock hands' reach), the strictest. One run, every path in
# turn (each from the gun shut, the hands at rest). Exits 1 on a failure.
AGENT=$1
QT_NAME=ssgcup_test
fail=0
source "$(dirname "$0")/../qvrtest.sh"
KIT=${KIT:-C:/OHWorkspace/qvr-kit}
SSG="map e1m1;wait60;developer 1;vr_reload_debug 1;vr_debug_2h_grip 1;vr_weapon_grip_mode 1;vr_reload_ssg_pry_angle 40;vr_reload_ssg_lift_angle 40;impulse 9;wait2;impulse 155;wait3;vr_test_weaponinst 7;impulse 120;wait3;give s 30;vr_mock_hand off -0.15 1.25 -0.40 50 0 0;vr_mock_hand main 0.25 1.1 -0.3 0 0 0;wait10"
REST="vr_mock_hand main 0.25 1.1 -0.3 0 0 0"
REP="vr_reload_test 0;impulse 125;wait3"
GRIP="+grabmain;vr_mock_button main grip 1;wait10"
LETGO="vr_mock_button main grip 0;-grabmain;wait5"
CUP="vr_mock_hand_to main heldspot 1;wait3;vr_mock_hand_to main heldspot 1;wait10"
FORE="vr_mock_hand_to main heldspot 0;wait3;vr_mock_hand_to main heldspot 0;wait10"
# steps <n> <dx> <dy> <dz>: the main hand moved n times by (dx dy dz) cm, a frame each (fast: the pry's speed).
steps() { local i; for i in $(seq "$1"); do printf "vr_mock_hand_to main by %s %s %s;wait1;" "$2" "$3" "$4"; done; }
# path <label> <moves>: the hand cups the grip, moves so (grip held), lets go; the gun's state reported.
path() { printf "echo ssgcup path %s;%s;%s;%s;%s wait30;%s;%s;wait30;%s;" "$1" "$REST" "$CUP" "$GRIP" "$2" "$LETGO" "$REST" "$REP"; }
P=""
P+=$(path down "$(steps 6 0 0 -4)")
P+=$(path downslow "$(steps 12 0 0 -2)")
P+=$(path up "$(steps 9 0 0 4)")
P+=$(path back "$(steps 6 -4 0 0)")
P+=$(path forward "$(steps 8 4 0 0)")
P+=$(path left "$(steps 6 0 4 0)")
P+=$(path right "$(steps 6 0 -4 0)")
P+=$(path downup "$(steps 6 0 0 -4)$(steps 9 0 0 4)")
P+=$(path letgohalf "$(steps 3 0 0 -4)vr_mock_button main grip 0;-grabmain;$(steps 3 0 0 -4)")
P+=$(path tofore "$FORE;$(steps 6 0 0 -4)")
P+=$(path awayfore "$(steps 8 0 0 -5)$FORE;$(steps 6 0 0 -4)")
FOREPRY="echo ssgcup path foregrip;$REST;$FORE;$GRIP;$(steps 6 0 0 -4) wait30;$LETGO;$REST;wait30;$REP"
log=$(bash $KIT/run.sh $AGENT -Script "$SSG;$REP;${P}${FOREPRY};toggleconsole;quit" -Timeout 600 \
    -Filter "^ssgcup|^reload: the super shotgun open|^ssg: (both|pried|the barrels)|broken open|2h grip|exit=" 2>&1 | tr -d '\r')
echo "$log" | grep -E "^ssgcup path|^ssg: (both|pried|the barrels)|^reload: the super shotgun open|2h grip" | cut -c1-140
# The state after each path: "open 0" (shut) for every cup path, "open 1" after the foregrip's pry.
states=$(echo "$log" | grep "^reload: the super shotgun open" | sed 's/.*open \([01]\).*/\1/' | tr -d '\n')
check $([ "${#states}" = 13 ] && echo 1 || echo 0) "every path reported (13 states: $states)"
check $([ "${states:0:12}" = 000000000000 ] && echo 1 || echo 0) "a cup hold never breaks it open, whichever way the hand leaves ($states)"
check $([ "${states:12:1}" = 1 ] && echo 1 || echo 0) "a pry on the foregrip still breaks it open"
check $(echo "$log" | grep -c "^ssg: pried open" | grep -qx 1 && echo 1 || echo 0) "one pry in all ($(echo "$log" | grep -c '^ssg: pried open'))"
check $(grep -q "exit=" <<<"$log" && echo 1 || echo 0) "the run ended (not a timeout or a crash)"
verdict
exit $fail
