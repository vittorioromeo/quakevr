#!/usr/bin/env bash
# Disposable profile only. Verify blast cover, shore seeking and submerged rigid projectiles.
set -eu
agent=$1
QT_NAME=carve_liquid
source "$(dirname "$0")/qvrtest.sh"
log="$TREE/scratch/carve_liquid"
mkdir -p "$log"
scene() {
    local file=$1 script=$2
    bash "$KIT/run.sh" "$agent" -ExtraArgs -flatscreenmode -Script "wait30;$script;wait3;toggleconsole;quit" -Timeout 90 > "$log/$file.log" 2>&1
    grep -aq '^exit=0' "$log/$file.log"
    if grep -aE 'Host_Error|ENGINE ERROR|Unknown command|: FAIL' "$log/$file.log"; then exit 1; fi
}
# The one point probe prints health. An unobstructed control catches accidentally disabling every blast.
base="vr_geomod 1;map vrmantle;wait60;notarget;vr_geomodledge_test before;vr_geomodledge_test carve;wait30;noclip"
scene cover "$base;setpos 224 112 24 0 90 0;wait5;vr_physics_blast 224 48 45 120;wait5;vr_hurt 1"
grep -aq 'geomodledge_carve: 4 passed, 0 failed' "$log/cover.log"
grep -aq 'at 99 health' "$log/cover.log"
scene open "$base;setpos 224 -70 24 0 90 0;wait5;vr_physics_blast 224 -5 48 120;wait5;vr_hurt 1"
grep -aEq 'at [1-8]?[0-9] health' "$log/open.log"
check 1 "carved cover and unobstructed control"

pool="map vrtesthall;wait80;notarget;god;noclip"
scene sink "$pool;setpos 220 -256 -80 0 0 0;wait5;vr_test_projectile 4;impulse 246;wait5;setpos 180 -256 200 0 0 0;vr_physics_list;wait90;vr_physics_list;wait40;vr_physics_list"
awk '$2=="ogre_grenade" {if (!count++) first=$5; last=$5} END {exit !(count>=2 && last < -110 && first-last>45)}' "$log/sink.log"
check 1 "ogre projectile descends to the pool floor"

scene shore "$pool;vr_enemy_liquid_damage 1;setpos 180 -145 200 0 0 0;wait5;vr_test_spawn 1;vr_test_spawn_dist 248;impulse 241;wait120;edicts;wait300;edicts"
awk '/^origin / {z=$5+0} /^classname +monster_ogre/ {if(!seen++) first=z; last=z} END {exit !(seen>=2 && first < -35 && last > -24)}' "$log/shore.log"
check 1 "idle ogre reaches the shallow steps"
scene request "developer 1;reset vr_death_menu;vr_death_menu_delay 0.5;map e1m1;wait120;notarget;vr_hurt 500;wait260;echo BEFORE_PRESS;+attack;wait5;-attack;wait5;vr_mock_key enter;wait40"
awk '/^BEFORE_PRESS/ {requested=1} /^Death menu: opening/ {if(!requested) exit 1; opened=1} /^vr_mock_key: enter, menu 26,/ {guarded=1} END {if(!opened || !guarded) exit 1}' "$log/request.log"
check 1 "On Request waits and ignores an immediate second press"
scene automatic "developer 1;vr_death_menu 1;vr_death_menu_delay 0.5;map e1m1;wait120;notarget;vr_mock_key mouse1 down;vr_hurt 500;wait160;vr_mock_key mouse1 up;wait30;vr_mock_mouse 0 -107 click;wait10"
grep -aq '^vr_mock_key: mouse1, menu 26,' "$log/automatic.log"
grep -aq '^vr_mock_mouse: clicked, menu 26' "$log/automatic.log"
check 1 "automatic popup survives held Fire and a click above the list"
verdict
