#!/bin/bash
# telecarve_test.sh <agent> [lanes: 123456] -- teleporters with the geometry round them blasted away (telecarve, ROUND28),
# headless. Each case: rockets' craters round a gate (vr_geomodwater_test carve), then
#   teledry  the gate's brush (water in the BSP) is no liquid to the game, the client or the floods, no flood was made;
#   at       the player walked at the gate is in the room it leads to (vr_portals_turned_test);
#   trips    he went through a teleporter once: walked through and Quake's teleport counted together.
#   1  e2m1 side 0 (set in a wall, one way): its floor, its whole frame, from behind its gone wall; a save of it loaded.
#   2  dm5 side 3 (a free-standing sheet, paired): its floor, its plinth; e1m3's two gates, the floor of each.
#   3  vrteleporters side 2 (flush in a wall, paired): its floor, one side, its whole frame; uncarved, as ever.
#   4  a locked gate (a targetname: shut until fired), blasted round and not, player and grunt: shut, then fired, through.
#   5  no second trip: the far end blasted (rubble in the exit), both ends; a destination standing in the blasted gate's surface; the VR teleport's arrival;
#      a grunt fired into such a destination, then awake; a grunt's chase through.
#   6  flat screen: e2m1's and vrteleporters' gate untouched and blasted (frame, floor, wall): from the front, at an
#      angle, from inside the crater.
# A lane a game, all at once. Prints PASS/FAIL per check; exits 1 on a failure.
AGENT=$1; LANES=${2:-123456}; KIT=${KIT:-C:/OHWorkspace/qvr-kit}
source "$(dirname "$0")/../qvrtest.sh"
T=vr_geomodwater_test; P=vr_portals_turned_test
c() { echo -n "$T carve $1 $2 $3 $4 $5 $6 120"; }
walk() { echo -n "setpos $1;wait5;$P mark;noclip 0;wait5;vr_mock_stick off 0 1;wait90;vr_mock_stick off 0 0;wait5"; }
flatwalk() { echo -n "setpos $1;wait5;noclip 0;wait${2:-5};$P mark;+forward;wait70;-forward;wait5"; }
# <map> <label> <carves> <a point in the gate's brush> <the player's setpos> <where it leads: x y> <how near>
gate() { echo -n "map $1;wait15;god;notarget;$3;$T teledry $4;$(walk "$5");$P at $2 $6 $7;$P trips $2 1;"; }
# <map> <label> <carves> <setpos> <frames to settle> <where it leads: x y> <how near>
flat() { echo -n "map $1;wait15;god;notarget;$3;$(flatwalk "$4" "$5");$P at $2 $6 $7;$P trips $2 1;"; }

E="680 1856 -10 0 0 0"; EI="756 1856 0"; EX="576 -200"
EF="$(c 728 1856 -40 0 0 1)"
# Aim the last blast up at the lip. The fourth can clear the centre of the back wall.
EA="$EF;$(c 752 1820 0 -1 0 0);$(c 752 1892 0 -1 0 0);$(c 768 1856 0 -1 0 0);$(c 790 1856 8 -1 0 0)"
s1="$(gate e2m1 e2m1_floor "$EF" "$EI" "$E" "$EX" 200)$(gate e2m1 e2m1_all "$EA" "$EI" "$E" "$EX" 200)"
s1="${s1}map e2m1;wait15;god;notarget;$EA;$T teledry $EI;$(walk "806 1856 -4 0 180 0");$P at e2m1_behind $EX 200;$P trips e2m1_behind 1;"
s1="${s1}map e2m1;wait15;god;notarget;$EA;$T teledry $EI;save telecarve_t;wait5;load telecarve_t;wait15;$T teledry $EI;$(walk "$E");$P at e2m1_loaded $EX 200;$P trips e2m1_loaded 1;"

D="1050 -768 240 0 0 0"; DI="1122 -768 250"; DX="888 376"
s2="$(gate dm5 dm5_floor "$(c 1100 -768 204 0 0 1)" "$DI" "$D" "$DX" 300)"
s2="$s2$(gate dm5 dm5_plinth "$(c 1100 -768 204 0 0 1);$(c 1120 -768 200 0 0 1);$(c 1140 -768 204 0 0 1)" "$DI" "$D" "$DX" 300)"
# (e1m3's stand in niches behind secret doors, over a 20-unit sill: started inside, the door shut behind him)
s2="$s2$(gate e1m3 e1m3_east "$(c 1764 128 -160 0 0 1)" "1778 128 -95" "1768 128 -134 0 0 0" "1360 900" 250)"
s2="$s2$(gate e1m3 e1m3_south "$(c 1608 -660 -160 0 0 1)" "1608 -682 -95" "1608 -657 -134 0 270 0" "1612 -200" 200)"

V="-256 560 28 0 90 0"; VI="-256 644 48"; VX="-256 1040"
VF="$(c -256 616 0 0 0 1)"; VL="$(c -304 640 48 0 -1 0)"
VA="$VF;$VL;$(c -208 640 48 0 -1 0);$(c -256 640 110 0 -1 0)"
s3="$(gate vrteleporters vrt_uncarved "echo uncarved" "$VI" "$V" "$VX" 300)"
s3="$s3$(gate vrteleporters vrt_floor "$VF;$(c -256 596 0 0 0 1)" "$VI" "$V" "$VX" 300)"
s3="$s3$(gate vrteleporters vrt_left "$VL" "$VI" "$V" "$VX" 300)"
s3="$s3$(gate vrteleporters vrt_all "$VA" "$VI" "$V" "$VX" 300)"

# A grunt put with its box in gate side 2's surface (its torso 12 in front of the plane), asleep (notarget).
grunt="setpos -256 400 30 0 90 0;wait5;noclip 0;wait5;vr_test_spawn 0;vr_test_spawn_dist 100;impulse 241;wait30;vr_portals_monster_stick monster_army 2 -12;wait30"
s4=""
for k in plain blasted; do
	C="echo plain"; [ $k = blasted ] && C="$VA"
	S0="map vrteleporters;wait30;god;notarget;$C;$P lock 2"
	s4="$s4$S0;$(walk "$V");$P at player_${k}_shut -256 620 60;$P trips player_${k}_shut 0;$P fire 2;wait30;$P at player_${k}_fired $VX 300;$P trips player_${k}_fired 1;"
	s4="$s4$S0;$P mark;$grunt;$P mat grunt_${k}_shut -256 620 60;$P mtrips grunt_${k}_shut 0;$P fire 2;wait30;$P mat grunt_${k}_fired $VX 300;$P mtrips grunt_${k}_fired 1;"
done

VB="$VA;$(c -256 952 0 0 0 1);$(c -304 928 48 0 1 0);$(c -208 928 48 0 1 0)" # (both ends)
B0="map vrteleporters;wait30;god;notarget;$VB"
s5="map vrteleporters;wait30;god;notarget;$(c -256 952 0 0 0 1);$(c -304 928 48 0 1 0);$(c -208 928 48 0 1 0);$(walk "$V");wait120;$P at far_end $VX 400;$P trips far_end 1;"
s5="$s5$B0;$(walk "$V");wait120;$P at both_ends $VX 400;$P trips both_ends 1;"
s5="$s5$B0;$P dest 2 -256 940;$(walk "$V");wait120;$P at dest_in_gate $VX 400;$P trips dest_in_gate 1;"
s5="${s5}map vrteleporters;wait30;god;notarget;$VL;$(c -208 640 48 0 -1 0);$(c -304 928 48 0 1 0);$P dest 2 -256 940;vr_teleport_enabled 1;setpos -256 540 30 0 90 0;wait5;noclip 0;wait10;vr_mock_hand off -0.2 1.2 -0.3 60 0 0;wait10;$P mark;+teleport;wait40;-teleport;wait120;$P at arrival $VX 400;$P trips arrival 1;vr_mock_hand off;vr_teleport_enabled 0;"
s5="$s5$B0;$P dest 2 -256 946;$P lock 2;$grunt;$P mark;$P fire 2;wait30;$P mtrips grunt_dest_in_gate 1;setpos -256 1150 30 0 270 0;wait5;noclip 0;notarget;wait240;$P mtrips grunt_awake 1;"
s5="${s5}vr_agrunt_repl 0;sv_random_seed 1;map vrteleporters;wait60;god;vr_stealth_meter 0;$VB;setpos -256 590 40 0 270 0;wait5;noclip 0;wait5;vr_test_spawn 0;vr_test_spawn_dist 200;impulse 241;wait40;$P mark;setpos -256 1150 30 0 270 0;wait5;noclip 0;wait720;$P mat grunt_chase $VX 400;$P mtrips grunt_chase 1;"

s6=""
for k in plain blasted; do
	C="echo plain"; CV="$C"; [ $k = blasted ] && C="$EA" && CV="$VA"
	s6="$s6$(flat e2m1 flat_e2m1_${k}_front "$C" "680 1856 -10 0 0 0" 5 "$EX" 400)"
	s6="$s6$(flat e2m1 flat_e2m1_${k}_angle "$C" "692 1808 -10 0 40 0" 5 "$EX" 400)"
	s6="$s6$(flat vrteleporters flat_vrt_${k}_front "$CV" "-256 560 30 0 90 0" 5 "$VX" 400)"
	s6="$s6$(flat vrteleporters flat_vrt_${k}_angle "$CV" "-316 566 30 0 50 0" 5 "$VX" 400)"
done
s6="$s6$(flat e2m1 flat_e2m1_crater "$EA" "722 1856 -10 0 0 0" 40 "$EX" 400)"
s6="$s6$(flat vrteleporters flat_vrt_crater "$VA" "-256 612 34 0 90 0" 40 "$VX" 400)"

OUT=$(dirname "$0")/../../../scratch; mkdir -p "$OUT"
lane() { # <lane> <script> [run.sh arguments]
	local l=$1 s=$2; shift 2
	[[ $LANES == *$l* ]] || return
	QVR_LANE=$l bash $KIT/run.sh $AGENT "$@" -Script "developer 1;vr_geomod 1;vr_fixed_frames 1;$P start;$s$P end;toggleconsole;quit" \
		-Filter "^geomodwater_(teledry|carve)|^vr_portals_turned_test|teleport:|Unstuck|VR portal: (carried|unstuck)" \
		-QuitOn "vr_portals_turned_test: \d+ passed" -Timeout 400 2>&1 | tr -d '\r' > "$OUT/telecarve_lane$l.txt"
}
lane 1 "$s1" & lane 2 "$s2" & lane 3 "$s3" & lane 4 "$s4" & lane 5 "$s5" & lane 6 "$s6" -ExtraArgs -flatscreenmode & wait
sum() { # <lane> <teledry verdicts> <name>
	local f="$OUT/telecarve_lane$1.txt" dry
	[[ $LANES == *$1* ]] || return
	grep -a "FAIL" "$f" | cut -c1-170
	if [ "$2" -gt 0 ]; then
		dry=$(grep -aEc "^geomodwater_teledry: [0-9]+ passed, 0 failed" "$f")
		check $([ "$dry" = "$2" ] && echo 1 || echo 0) "$3: the teleporter dry after every carve ($dry of $2)"
	fi
	expect_verdict "$(cat "$f")" vr_portals_turned_test "$3: there after one trip"
}
sum 1 5 e2m1
sum 2 4 "dm5, e1m3"
sum 3 4 vrteleporters
sum 4 0 "locked until fired"
sum 5 0 "no second trip"
sum 6 0 "flat screen"
verdict
exit $fail
