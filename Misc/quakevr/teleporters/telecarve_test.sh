#!/bin/bash
# telecarve_test.sh <agent> -- teleporters with the geometry round them blasted away (telecarve, ROUND28), headless.
# Each case: rockets' craters round a gate (vr_geomodwater_test carve), then
#   teledry  the gate's brush (water in the BSP) is no liquid to the game, the client or the floods, no flood was made;
#   at       the player walked at the gate (the mock's stick) is in the room it leads to (vr_portals_turned_test).
#   e2m1 side 0 (set in a wall, one way): its floor, its whole frame, from behind its gone wall; a save of it loaded.
#   dm5 side 3 (a free-standing sheet, paired): its floor, its plinth.
#   vrteleporters side 2 (flush in a wall, paired): its floor, one side, its whole frame; uncarved, as ever.
# Three lanes at once (a game each). Prints PASS/FAIL per check; exits 1 on a failure.
AGENT=$1; KIT=${KIT:-C:/OHWorkspace/qvr-kit}
source "$(dirname "$0")/../qvrtest.sh"
T=vr_geomodwater_test; P=vr_portals_turned_test
c() { echo -n "$T carve $1 $2 $3 $4 $5 $6 120"; }
walk() { echo -n "setpos $1;wait5;noclip 0;wait5;vr_mock_stick off 0 1;wait90;vr_mock_stick off 0 0;wait5"; }
# <map> <label> <carves> <a point in the gate's brush> <the player's setpos> <where it leads: x y> <how near>
gate() { echo -n "map $1;wait15;god;notarget;$3;$T teledry $4;$(walk "$5");$P at $2 $6 $7;"; }
E="680 1856 -10 0 0 0"; EI="756 1856 0"; EX="576 -200"
EF="$(c 728 1856 -40 0 0 1)"
EA="$EF;$(c 752 1820 0 -1 0 0);$(c 752 1892 0 -1 0 0);$(c 768 1856 0 -1 0 0);$(c 790 1856 0 -1 0 0)"
e2m1="$(gate e2m1 e2m1_floor "$EF" "$EI" "$E" "$EX" 200)$(gate e2m1 e2m1_all "$EA" "$EI" "$E" "$EX" 200)"
e2m1="${e2m1}map e2m1;wait15;god;notarget;$EA;$T teledry $EI;$(walk "792 1856 -10 0 180 0");$P at e2m1_behind $EX 200;"
e2m1="${e2m1}map e2m1;wait15;god;notarget;$EA;$T teledry $EI;save telecarve_t;wait5;load telecarve_t;wait15;$T teledry $EI;$(walk "$E");$P at e2m1_loaded $EX 200;"
D="1050 -768 240 0 0 0"; DI="1122 -768 250"; DX="888 376"
dm5="$(gate dm5 dm5_floor "$(c 1100 -768 204 0 0 1)" "$DI" "$D" "$DX" 300)"
dm5="$dm5$(gate dm5 dm5_plinth "$(c 1100 -768 204 0 0 1);$(c 1120 -768 200 0 0 1);$(c 1140 -768 204 0 0 1)" "$DI" "$D" "$DX" 300)"
V="-256 560 28 0 90 0"; VI="-256 644 48"; VX="-256 1040"
VF="$(c -256 616 0 0 0 1)"; VL="$(c -304 640 48 0 -1 0)"
vrt="$(gate vrteleporters vrt_uncarved "echo uncarved" "$VI" "$V" "$VX" 300)"
vrt="$vrt$(gate vrteleporters vrt_floor "$VF;$(c -256 596 0 0 0 1)" "$VI" "$V" "$VX" 300)"
vrt="$vrt$(gate vrteleporters vrt_left "$VL" "$VI" "$V" "$VX" 300)"
vrt="$vrt$(gate vrteleporters vrt_all "$VF;$VL;$(c -208 640 48 0 -1 0);$(c -256 640 110 0 -1 0)" "$VI" "$V" "$VX" 300)"
OUT=$(dirname "$0")/../../../scratch; mkdir -p "$OUT"
lane() { # <lane> <script>
	QVR_LANE=$1 bash $KIT/run.sh $AGENT -Script "developer 1;vr_geomod 1;$P start;$2$P end;toggleconsole;quit" \
		-Filter "^geomodwater_(teledry|carve)|^vr_portals_turned_test|teleport:" \
		-QuitOn "vr_portals_turned_test: \d+ passed" -Timeout 300 2>&1 | tr -d '\r' > "$OUT/telecarve_lane$1.txt"
}
lane 1 "$e2m1" & lane 2 "$dm5" & lane 3 "$vrt" & wait
sum() { # <lane> <teledry verdicts> <name>
	local f="$OUT/telecarve_lane$1.txt" dry
	grep -a "FAIL\|units from" "$f" | cut -c1-170
	dry=$(grep -aEc "^geomodwater_teledry: [0-9]+ passed, 0 failed" "$f")
	check $([ "$dry" = "$2" ] && echo 1 || echo 0) "$3: the teleporter dry after every carve ($dry of $2)"
	expect_verdict "$(cat "$f")" vr_portals_turned_test "$3: it still teleports"
}
sum 1 5 e2m1
sum 2 2 dm5
sum 3 4 vrteleporters
verdict
exit $fail
