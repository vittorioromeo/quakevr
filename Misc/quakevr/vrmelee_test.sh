#!/bin/bash
# vrmelee_test.sh <agent> [flat|vr] -- the melee practice room (the map vrmelee, Quake/vr/vr_meleeroom.cpp; ROUND28
# "yardmaps s4"; his note vrarena_2026-12-12_21-01-41): the scenario highlight_melee opens it; no enemy until a press;
# the panel's choice makes that enemy with that weapon, one at a time; random ones are valid; Clear and Refill Health;
# the panel's own Spawn button and Enemy row pressed with the pointer. Default: both modes. Prints PASS/FAIL, ends on its verdict.
AGENT=$1; KIT=${KIT:-C:/OHWorkspace/qvr-kit}
source "$(dirname "$0")/qvrtest.sh"
has() { grep -qaE "$2" <<<"$1" && echo 1 || echo 0; }
part() { sed -n "/^vrmelee: $1 *\$/,/^vrmelee: /p" <<<"$log"; }
I="wait8;vr_melee_room_info"
for mode in ${2:-flat vr}; do
	args=$([ $mode = flat ] && echo "-ExtraArgs -flatscreenmode" || echo "")
	S="vr_scenario highlight_melee;wait60;god 1;notarget;vr_melee_room_random_enemy 0;vr_melee_room_random_weapon 0"
	S="$S;echo vrmelee: start;vr_maptex;vr_worldui_dump;$I"
	S="$S;echo vrmelee: pick;vr_melee_room_enemy 0;vr_melee_room_weapon -1;vr_melee_room_next enemy;vr_melee_room_next weapon;vr_melee_spawn;$I"
	S="$S;echo vrmelee: again;vr_melee_spawn;$I"
	S="$S;echo vrmelee: random;vr_melee_room_random_enemy 1;vr_melee_room_random_weapon 1;vr_melee_spawn;wait8;vr_melee_spawn;wait8;vr_melee_spawn;$I"
	S="$S;echo vrmelee: clear;vr_melee_clear;$I"
	S="$S;echo vrmelee: heal;god 0;wait8;vr_hurt 40;wait5;vr_melee_heal;wait8;god 1;wait5"
	S="$S;echo vrmelee: panel;vr_melee_room_random_enemy 0;vr_melee_room_random_weapon 0;vr_worldui_point 0 0.5 row Spawn;wait20;+attack;wait3;-attack;wait20;vr_worldui_point off;$I"
	S="$S;echo vrmelee: rows;vr_worldui_point 0 0.3 row Enemy;wait20;+attack;wait3;-attack;wait20;vr_worldui_point 0 0.5 0.6;wait20;+attack;wait3;-attack;wait20;vr_worldui_point off;$I"
	S="$S;echo vrmelee: over;toggleconsole;quit"
	log=$(bash "$KIT/run.sh" "$AGENT" $args -Timeout 300 -Script "$S" -QuitOn "^vrmelee: over" \
		-Filter "^vrmelee|^meleeroom|^maptex|^worldui|Melee Practice|ENGINE|TIMEOUT|Host_Error|Unknown command" 2>&1 | tr -d '\r')
	mkdir -p "$(dirname "$0")/../../scratch"; echo "$log" > "$(dirname "$0")/../../scratch/vrmelee_$mode.log"
	p=$(part start)
	check $(has "$p" "^maptex: maps/vrmelee.bsp: [1-9][0-9]* textures filled from your Quake maps, 0 not found") "$mode: the room's textures are filled in by name, none missing"
	check $(has "$p" "Melee Practice") "$mode: the room has its panel ($(grep -a -m1 'Melee Practice' <<<"$p" | cut -c1-90))"
	check $(has "$p" "^meleeroom: 0 monsters alive in vrmelee") "$mode: no enemy until a press"
	check $(has "$p" "^meleeroom: [4-9] enemies") "$mode: the panel lists the armed enemies ($(grep -a -m1 'enemies;' <<<"$p" | cut -c1-60))"
	check $(( $(grep -ac "^meleeroom: enemy [0-9]* .*: Fists, " <<<"$p") >= 4 )) "$mode: each with its melee weapons ($(grep -a -m1 '^meleeroom: enemy 1 ' <<<"$p" | cut -c1-120))"
	p=$(part pick)
	want=$(grep -a "^meleeroom: Enemy: " <<<"$p" | tail -1 | sed 's/^meleeroom: Enemy: \(.*\); Weapon: \(.*\)$/\1 with \2/')
	check $(has "$p" "^meleeroom: spawned $want \(kind 1, weapon [1-9]") "$mode: the rows' next enemy and next weapon picked, Spawn makes that one ($want)"
	check $(has "$p" "^meleeroom: 1 monsters alive") "$mode: one enemy stands"
	p=$(part again)
	check $(( $(has "$p" "^meleeroom: spawned $want ") && $(has "$p" "^meleeroom: 1 monsters alive") )) "$mode: a second press: still one enemy (the one before left)"
	p=$(part random)
	check $(( $(grep -acE "^meleeroom: spawned .* with .* \(kind" <<<"$p") == 3 && $(has "$p" "^meleeroom: 1 monsters alive") )) \
		"$mode: three random ones made, one stands ($(grep -a '^meleeroom: spawned' <<<"$p" | sed 's/^meleeroom: spawned \(.*\) (kind.*/\1/' | paste -sd, | cut -c1-140))"
	check $(( 1 - $(has "$p" "could not be made") )) "$mode: every random weapon was one its enemy may hold"
	p=$(part clear)
	check $(( $(has "$p" "^meleeroom: cleared \(its enemy removed\)") && $(has "$p" "^meleeroom: 0 monsters alive") )) "$mode: Clear removes the enemy"
	check $(has "$(part heal)" "^meleeroom: health 100 \(was [1-9][0-9]\)") "$mode: Refill Health: 100 again after a hurt ($(grep -a -m1 '^meleeroom: health' <<<"$log"))"
	p=$(part panel)
	check $(( $(has "$p" "^meleeroom: spawned $want ") && $(has "$p" "^meleeroom: 1 monsters alive") )) "$mode: the panel's Spawn button, pressed with the pointer, makes the enemy"
	p=$(part rows)
	check $(( $(has "$p" "^meleeroom: [4-9] enemies; chosen ") && 1 - $(has "$p" "^meleeroom: [4-9] enemies; chosen ${want%% with *} with") )) \
		"$mode: the panel's Enemy row, pressed with the pointer, opens its list; a press there picks another enemy ($(grep -a -m1 'enemies; chosen' <<<"$p" | sed 's/^meleeroom: [0-9]* enemies; \(chosen [^;]*\);.*/\1/'))"
	check $(( 1 - $(has "$log" "ENGINE|Host_Error|TIMEOUT|Unknown command") )) "$mode: the run ends on its own, no error"
done
verdict; exit $fail
