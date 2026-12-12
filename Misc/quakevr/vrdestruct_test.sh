#!/bin/bash
# vrdestruct_test.sh <agent> -- the destruction yard (make_vrdestruct_map.py; ROUND28 "destructmap"), as its scenario
# highlight_destruction opens it:
#   its settings: the destructible world on there, the player's own value back after he leaves the map;
#   every material: a real rocket (vr_geomodx_test blastview) at a wall of each carves it, and the inside is that
#     material's own (quakevr/data/geomod_insides.txt);
#   the doors: the store's is blown off, the bunker's locked one stays; with highlight_destruction_extreme it goes too;
#   what hangs: a wall torch and the pedestal's flame lose their support, the store's lamp goes out;
#   the stream: a hole under its water floods.
# Flat (-flatscreenmode): the carving, the doors and the support are the server's, the same in VR. Prints PASS/FAIL.
AGENT=$1; KIT=${KIT:-C:/OHWorkspace/qvr-kit}
source "$(dirname "$0")/qvrtest.sh"
HERE=$(dirname "$0"); mkdir -p "$HERE/../../scratch"
T=vr_geomodx_test

# <name> <setpos's six numbers> <texture> <material> <inside>: the spots, each facing what is blasted
SPOTS="brick;560 560 38 0 270 0;city2_1;brick;qvrinbrick
stone;-270 170 38 0 180 0;wiz1_4;stone;qvrinstone
concrete;190 -580 38 0 0 0;qd_concrete;stone;qvrinconcrete
metal;16 -480 28 0 270 0;wizmet1_3;metal;qvrinmetal
wood;0 -20 38 18 270 0;wood1_1;wood;qvrinwood
rock;-668 -330 28 0 270 0;rock1_2;rock;qvrbedrock
dirt;150 380 48 60 270 0;ground1_6;dirt;qvrindirt"

S="vr_geomod 0;vr_scenario highlight_destruction;wait60;noclip;echo vrdestruct: the yard has;vr_geomod;vr_maptex"
while IFS=';' read -r name pos tex mat inside; do
	S="$S;echo vrdestruct: spot $name;setpos $pos;wait6;$T blastview;$T settle"
done <<<"$SPOTS"
# (the doors before the lamp: its rocket, inside the store, blows the store's door off as well)
S="$S;echo vrdestruct: doors before;vr_geomoddoors list;echo vrdestruct: doors;setpos 230 272 48 0 0 0;wait6;$T blastview;wait150;setpos 512 -320 48 0 270 0;wait6"
S="$S;$T blastview;wait150;vr_geomoddoors list;vr_geomoddoors_test bitsound wood"
S="$S;echo vrdestruct: torch;setpos -500 600 66 0 270 0;wait6;$T blastview;$T settle;vr_carve_support"
S="$S;echo vrdestruct: flame;setpos -650 296 8 0 180 0;wait6;$T blastview;$T settle;wait30;vr_carve_support"
S="$S;echo vrdestruct: lamp;setpos 430 272 58 -70 0 0;wait6;$T blastview;$T settle;wait30;vr_light_fixtures"
S="$S;echo vrdestruct: water;setpos -60 -176 -168 0 270 0;wait6;$T blastview;$T settle;wait60;vr_geomod_water"
S="$S;map start;wait30;echo vrdestruct: after it;vr_geomod;echo vrdestruct: run over;toggleconsole;quit"
LOG="$HERE/../../scratch/vrdestruct_test.log"
bash "$KIT/run.sh" "$AGENT" -ExtraArgs "-flatscreenmode" -Script "$S" -QuitOn "vrdestruct: run over" -Timeout 280 \
	-Filter "^geomod|^maptex|^vr_carve|^vr_light|still burning|\) OUT:|^vrdestruct|\"vr_geomod\"|ENGINE|TIMEOUT|exit=|ouldn't" >"$LOG" 2>&1
log=$(tr -d '\r' <"$LOG")
part() { sed -n "/^vrdestruct: $1 *\$/,/^vrdestruct: /p" <<<"$log" | sed '1d;$d'; } # what the run printed after a mark
has() { grep -qE "$2" <<<"$1" && echo 1 || echo 0; }

check $(has "$(part 'the yard has')" '"vr_geomod" is "1"') "the scenario turns the destructible world on"
check $(has "$(part 'the yard has')" "^maptex: maps/vrdestruct.bsp: 1[0-9] textures filled from your Quake maps, 0 not found") \
	"id's textures are filled in by name, none missing ($(grep -a -m1 '^maptex' <<<"$(part 'the yard has')"))"
while IFS=';' read -r name pos tex mat inside; do
	p=$(part "spot $name")
	check $(has "$p" "blastview meets $tex \($mat -> $inside\)") \
		"$name: $tex is $mat, its inside $inside ($(grep -a -m1 'blastview meets' <<<"$p"))"
	check $(has "$p" "^geomodx_settle: [0-9]+ passed, 0 failed") "$name: the rocket carved it"
done <<<"$SPOTS"
check $(has "$(part torch)" "1 lost their support") "a wall torch falls when its wall is blown out"
check $(has "$(part flame)" "still burning: 0") "the flame goes out with its pedestal"
check $(has "$(part lamp)" "\) OUT:") "the store's lamp goes out when blasted"
check $(has "$(part water)" "floods=[1-9]") "a hole under the stream's water floods"
check $(has "$(part 'doors before')" "2 groups standing; off: 0 blown") "both doors stand before their own rockets"
check $(has "$(part doors)" "1 groups standing; off: 1 blown") "the store's door is blown off, the locked one stays"
check $(has "$(part doors)" "needs a key") "the one that stays is the key door"
check $(has "$(part doors)" "^geomoddoors_bitsound: 3 passed, 0 failed") "the wooden door's pieces sound as wood ($(grep -a -m1 'pieces, the last of' <<<"$(part doors)"))"
check $(has "$(part 'after it')" '"vr_geomod" is "0"') "his own setting is back after the map"

S="vr_geomod 0;vr_scenario highlight_destruction_extreme;wait60;noclip;echo vrdestruct: extreme has;vr_geomod"
S="$S;echo vrdestruct: extreme door;setpos 512 -320 48 0 270 0;wait6;$T blastview;wait150;vr_geomoddoors list;vr_geomoddoors_test bitsound metal"
S="$S;map start;wait30;echo vrdestruct: after it;vr_geomod;echo vrdestruct: run over;toggleconsole;quit"
bash "$KIT/run.sh" "$AGENT" -ExtraArgs "-flatscreenmode" -Script "$S" -QuitOn "vrdestruct: run over" -Timeout 180 \
	-Filter "^geomod|^vrdestruct|\"vr_geomod\"|ENGINE|TIMEOUT|exit=|ouldn't" >>"$LOG" 2>&1
log=$(tr -d '\r' <"$LOG" | sed '1,/^vrdestruct: run over/d')
check $(has "$(part 'extreme has')" '"vr_geomod" is "2"') "the Extreme scenario protects nothing"
check $(has "$(part 'extreme door')" "off: 1 blown") "Extreme: the locked door is blown off"
check $(has "$(part 'extreme door')" "^geomoddoors_bitsound: 3 passed, 0 failed") "Extreme: the steel door's pieces sound as metal ($(grep -a -m1 'pieces, the last of' <<<"$(part 'extreme door')"))"
check $(has "$(part 'after it')" '"vr_geomod" is "0"') "his own setting is back after the Extreme yard"
verdict; exit $fail
