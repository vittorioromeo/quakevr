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
stone;-340 170 38 0 180 0;wiz1_4;stone;qvrinstone
concrete;190 -580 38 0 0 0;qd_concrete;stone;qvrinconcrete
metal;16 -480 28 0 270 0;wizmet1_3;metal;qvrinmetal
wood;0 -20 38 18 270 0;wood1_1;wood;qvrinwood
rock;-668 -330 28 0 270 0;rock1_2;rock;qvrbedrock
dirt;150 380 48 60 270 0;ground1_6;dirt;qvrindirt"

S="vr_geomod 0;vr_scenario highlight_destruction;wait60;noclip;echo vrdestruct: the yard has;vr_geomod;vr_maptex"
while IFS=';' read -r name pos tex mat inside; do
	S="$S;echo vrdestruct: spot $name;setpos $pos;wait6;$T blastview;$T settle"
done <<<"$SPOTS"
# skylight: the lights room -- each of its four lamps blasted in turn (<name>;<setpos>;<the floor by it>; the wall
# strips first: a hole in those walls lets no sun in, one in the roof does), the floor by each lamp read before and
# after every blast (vr_brush_bake_world_info: "now R G B")
P=vr_brush_bake_world_info
LAMPS="north strip;-200 190 36 0 270 0;-200 146
east strip;-240 184 36 0 180 0;-278 184
panel a;-148 184 40 -89 0 0;-148 184
panel b;-244 184 40 -89 0 0;-244 184"
PROBES="$P -200 146 3 0 0 1;$P -278 184 3 0 0 1;$P -148 184 3 0 0 1;$P -244 184 3 0 0 1;vr_light_fixtures"
S="$S;echo vrdestruct: lights lit;$PROBES"
while IFS=';' read -r name pos at; do
	S="$S;setpos $pos;wait6;$T blastview;$T settle;vr_worldrelight_test same;echo vrdestruct: lights $name;$PROBES"
done <<<"$LAMPS"
# Two direct rockets at each door before the lamp, so a blast inside the store cannot weaken its door.
S="$S;echo vrdestruct: doors before;vr_geomoddoors list;echo vrdestruct: doors;setpos 230 272 48 0 0 0;wait6;$T blastview;wait150;$T blastview;wait150;setpos 512 -320 48 0 270 0;wait6"
S="$S;$T blastview;wait150;$T blastview;wait150;vr_geomoddoors list;vr_geomoddoors_test bitsound wood"
S="$S;echo vrdestruct: torch;setpos -500 600 66 0 270 0;wait6;$T blastview;$T settle;vr_carve_support"
S="$S;echo vrdestruct: flame;setpos -650 296 8 0 180 0;wait6;$T blastview;$T settle;wait30;vr_carve_support"
S="$S;echo vrdestruct: lamp;setpos 430 272 58 -70 0 0;wait6;$T blastview;$T settle;wait30;vr_light_fixtures"
S="$S;echo vrdestruct: water;setpos -60 -176 -168 0 270 0;wait6;$T blastview;$T settle;wait60;vr_geomod_water"
S="$S;map start;wait30;echo vrdestruct: after it;vr_geomod;echo vrdestruct: run over;toggleconsole;quit"
LOG="$HERE/../../scratch/vrdestruct_test.log"
bash "$KIT/run.sh" "$AGENT" -ExtraArgs "-flatscreenmode" -Script "$S" -QuitOn "vrdestruct: run over" -Timeout 360 \
	-Filter "^geomod|^maptex|^vr_carve|^vr_light|still burning|\) OUT:|^vrdestruct|^world relight probe|\"vr_geomod\"|ENGINE|TIMEOUT|exit=|ouldn't" >"$LOG" 2>&1
log=$(tr -d '\r' <"$LOG")
part() { sed -n "/^vrdestruct: $1 *\$/,/^vrdestruct: /p" <<<"$log" | sed '1d;$d'; } # what the run printed after a mark
has() { grep -qE "$2" <<<"$1" && echo 1 || echo 0; }
# nowat <mark> <x y> [channel 1-3]: the floor's light there after that mark (0 if not printed); wasat: as compiled
nowat() { part "$1" | grep -a -m1 "probe $2 3:" | sed -E 's/.*now ([0-9]+) ([0-9]+) ([0-9]+),.*/\'"${3:-1}"'/' | grep -E '^[0-9]+$' || echo 0; }
wasat() { part "$1" | grep -a -m1 "probe $2 3:" | sed -E 's/.*compiled ([0-9]+) ([0-9]+) ([0-9]+),.*/\'"${3:-1}"'/' | grep -E '^[0-9]+$' || echo 0; }
outs() { part "$1" | grep -a -m1 "fixture surfaces" | sed -E 's/.* ([0-9]+) out.*/\1/' | grep -E '^[0-9]+$' || echo 0; }

# skylight: the lights room
prev="lit"; out0=$(outs "lights lit"); n=0
while IFS=';' read -r name pos at; do
	lit=$(nowat "lights lit" "$at"); before=$(nowat "lights $prev" "$at"); after=$(nowat "lights $name" "$at")
	check $([ "$lit" -ge 15 ] && echo 1 || echo 0) "the lights room, $name: its part is lit (the floor by it $lit)"
	check $([ $((before - after)) -ge 8 ] && echo 1 || echo 0) "the lights room, $name blasted: its part goes dark (the floor by it $before -> $after)"
	n=$((n + 1))
	check $([ "$(outs "lights $name")" -eq $((out0 + n)) ] && echo 1 || echo 0) "the lights room, $name blasted: one more light out ($(outs "lights $name") of the map's, $out0 before)"
	prev=$name
done <<<"$LAMPS"
a0=$(nowat "lights lit" "-148 184"); a1=$(nowat "lights east strip" "-148 184")
check $([ $((a0 - a1)) -le 6 ] && [ $((a1 - a0)) -le 6 ] && echo 1 || echo 0) "the lights room: the strips out, the floor under a panel stays as it was ($a0 -> $a1)"
la=$(nowat "lights panel b" "-148 184"); lb=$(nowat "lights panel b" "-244 184")
check $([ "$la" -ge 18 ] && [ "$la" -le 30 ] && [ "$lb" -ge 18 ] && [ "$lb" -le 30 ] && echo 1 || echo 0) \
	"the lights room: all four out, enough light is left to find his way (18..30: $la and $lb under the panels)"
# what is left in place of a blasted lamp doesn't glow (vr_light_fixtures: "N fixtures dark, M faces ... without glow")
darks() { part "$1" | grep -a -m1 "fixtures dark" | sed -E 's/.* ([0-9]+) fixtures dark, ([0-9]+) faces.*/\'"$2"'/' | grep -E '^[0-9]+$' || echo -1; }
check $([ "$(darks "lights lit" 1)" -eq 0 ] && [ "$(darks "lights lit" 2)" -eq 0 ] && echo 1 || echo 0) \
	"the lights room, lit: no fixture dark, every lamp's pieces glow ($(darks "lights lit" 1) dark, $(darks "lights lit" 2) faces without glow)"
check $([ "$(darks "lights north strip" 1)" -eq 1 ] && echo 1 || echo 0) \
	"the lights room, the north strip blasted: that fixture alone is dark, the lamps still lit keep their glow ($(darks "lights north strip" 1) dark)"
check $([ "$(darks "lights panel b" 1)" -eq 4 ] && [ "$(darks "lights panel b" 2)" -ge 1 ] && echo 1 || echo 0) \
	"the lights room, all four out: what is left of the lamps is drawn without glow ($(darks "lights panel b" 1) dark, $(darks "lights panel b" 2) faces without glow)"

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
# (the lights room's door is blown off by the rocket at the panel beside it, before these)
check $(has "$(part 'doors before')" "2 groups standing; off: 1 blown") "the store's and the bunker's doors stand before their own rockets (the lights room's went with its lamps)"
check $(has "$(part doors)" "1 groups standing; off: 2 blown") "the store's door is blown off, the locked one stays"
check $(has "$(part doors)" "needs a key") "the one that stays is the key door"
check $(has "$(part doors)" "^geomoddoors_bitsound: 3 passed, 0 failed") "the wooden door's pieces sound as wood ($(grep -a -m1 'pieces, the last of' <<<"$(part doors)"))"
check $(has "$(part 'after it')" '"vr_geomod" is "0"') "his own setting is back after the map"

S="vr_geomod 0;vr_scenario highlight_destruction_extreme;wait60;noclip;echo vrdestruct: extreme has;vr_geomod"
S="$S;echo vrdestruct: extreme door;setpos 512 -320 48 0 270 0;wait6;$T blastview;wait150;$T blastview;wait150;vr_geomoddoors list;vr_geomoddoors_test bitsound metal"
S="$S;map start;wait30;echo vrdestruct: after it;vr_geomod;echo vrdestruct: run over;toggleconsole;quit"
bash "$KIT/run.sh" "$AGENT" -ExtraArgs "-flatscreenmode" -Script "$S" -QuitOn "vrdestruct: run over" -Timeout 180 \
	-Filter "^geomod|^vrdestruct|\"vr_geomod\"|ENGINE|TIMEOUT|exit=|ouldn't" >>"$LOG" 2>&1
log=$(tr -d '\r' <"$LOG" | sed '1,/^vrdestruct: run over/d')
check $(has "$(part 'extreme has')" '"vr_geomod" is "2"') "the Extreme scenario protects nothing"
check $(has "$(part 'extreme door')" "off: 1 blown") "Extreme: the locked door is blown off"
check $(has "$(part 'extreme door')" "^geomoddoors_bitsound: 3 passed, 0 failed") "Extreme: the steel door's pieces sound as metal ($(grep -a -m1 'pieces, the last of' <<<"$(part 'extreme door')"))"

# skylight: the store's roof holed by four rockets from inside: the sun's patch falls where its slanted line meets the
# floor (the sky's dome light was measured and left out: ROUND28 "skylight"), and the hole throws its soft light into
# the room (vr_skyholes.cpp, ROUND28 "skylight2": one light under the hole, vr_light_fixtures prints it).
S="vr_geomod 0;vr_scenario highlight_destruction;wait60;noclip;god"
for at in "600 280" "540 280" "660 280" "600 220"; do S="$S;setpos $at 40 -89 0 0;wait6;$T blastview;$T settle"; done
S="$S;vr_worldrelight_test same;echo vrdestruct: roof;$P 600 280 3 0 0 1;$P 494 184 3 0 0 1;vr_light_fixtures"
# (skylight3: saved and loaded: the same hole light found again from the loaded boxes, the floor lit as before)
S="$S;save qvr_skyhole;load qvr_skyhole;wait30;$T settle;wait40;echo vrdestruct: roof loaded;$P 600 280 3 0 0 1;vr_light_fixtures"
# Change both controls in one frame. The old cache key gain + 3 * cap gave (3, 0.5) and (0, 1.5) the same key.
S="$S;vr_skyhole_gain 0;vr_skyhole_cap 1.5;wait40;$T settle;wait20;echo vrdestruct: roof unlit;$P 600 280 3 0 0 1;vr_light_fixtures;vr_skyhole_gain 3;vr_skyhole_cap 0.5"
S="$S;map start;wait30;echo vrdestruct: run over;toggleconsole;quit"
bash "$KIT/run.sh" "$AGENT" -ExtraArgs "-flatscreenmode" -Script "$S" -QuitOn "vrdestruct: run over" -Timeout 240 \
	-Filter "^vrdestruct|^world relight probe|^worldrelight_same|^sky holes|ENGINE|TIMEOUT|exit=|ouldn't" >>"$LOG" 2>&1
log=$(tr -d '\r' <"$LOG" | sed '1,/^vrdestruct: run over/d' | sed '1,/^vrdestruct: run over/d')
check $([ $(($(nowat roof "494 184") - $(wasat roof "494 184"))) -ge 50 ] && echo 1 || echo 0) \
	"the store's roof holed: the sun's patch on the floor ($(wasat roof "494 184") -> $(nowat roof "494 184"))"
check $(has "$log" "^worldrelight_same: [0-9]+ passed, 0 failed") "... and every brush's light as a full rebake gives it"
check $(has "$(part roof)" "^sky holes: 1 lights") "the store's roof holed: one soft light for the hole ($(grep -a -m1 '^sky holes' <<<"$(part roof)" | cut -c1-20))"
check $([ $(($(nowat roof "600 280") - $(wasat roof "600 280"))) -ge 12 ] && echo 1 || echo 0) \
	"... the floor under the hole lit by it ($(wasat roof "600 280") -> $(nowat roof "600 280"))"
check $([ $(($(nowat roof "600 280") - $(wasat roof "600 280"))) -le 100 ] && echo 1 || echo 0) \
	"... not brighter than the yard's shade (+$(($(nowat roof "600 280") - $(wasat roof "600 280"))), the yard about 100)"
sign() { part "$1" | grep -a -m1 "^sky holes: [0-9]* lights, sign" | sed -E 's/^sky holes: ([0-9]+) lights, sign ([0-9a-f]+).*/\1 \2/'; }
check $([ -n "$(sign roof)" ] && [ "$(sign roof)" = "$(sign 'roof loaded')" ] && echo 1 || echo 0) \
	"... saved and loaded: the same hole light, found again from the boxes (lights and sign: $(sign roof) -> $(sign 'roof loaded'))"
d=$(($(nowat 'roof loaded' "600 280") - $(nowat roof "600 280")))
check $([ ${d#-} -le 2 ] && echo 1 || echo 0) \
	"... and the floor under the hole lit as before the save ($(nowat roof "600 280") -> $(nowat 'roof loaded' "600 280"))"
check $([ "$(nowat 'roof unlit' "600 280")" -eq "$(wasat 'roof unlit' "600 280")" ] && [ "$(has "$(part 'roof unlit')" "^sky holes: 0 lights")" = 1 ] && echo 1 || echo 0) \
	"... switched off (vr_skyhole_gain 0): no light, the floor under the hole as compiled ($(nowat 'roof unlit' "600 280"))"
log=$(tr -d '\r' <"$LOG" | sed '1,/^vrdestruct: run over/d') # (the Extreme run's last check, below, reads its part)
check $(has "$(part 'after it')" '"vr_geomod" is "0"') "his own setting is back after the Extreme yard"
verdict; exit $fail
