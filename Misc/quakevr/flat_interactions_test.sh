#!/bin/bash
# flat_interactions_test.sh <agent> -- desktop controls, pausing, and the first map after a multiplayer scene.
AGENT=${1:?agent}
source "$(dirname "$0")/qvrtest.sh"
run() {
    local script="$1"
    shift
    log=$(bash "$KIT/run.sh" "$AGENT" -Draw -ExtraArgs "-flatscreenmode -loopbackonly" -Timeout 180 \
        -Script "$script;echo flat_checks_done;quit" -QuitOn '^flat_checks_done' \
        -Filter '^flat_checks_done|^vr_mock_mouse|^Death menu|^flatkeys:|^force grab:|^AUD|^SOLO_START|^L:.*vr/gore/pour|^SCNPLACED|^humlook:|^client elite|^vr_attr_set:|^runarmed|^agrunt: replacement|^vr_run_armed_check: grunts|^flat dual reload:' \
        "$@" 2>&1 | tr -d '\r')
    check $(grep -q '^flat_checks_done' <<<"$log" && echo 1 || echo 0) "finished $label"
}
has() { grep -Eq "$1" <<<"$log" && echo 1 || echo 0; }

label="contextual grab"
base="map vrtesthall;god;notarget;developer 1;vr_flat_grab_reach 1.25;wait45"
press="vr_mock_key e down;wait4;vr_mock_key e up"
run "$base;setpos 0 -200 25 19 90 0;noclip 0;wait5;vr_physics_spawn item_shells 100;wait30;$press;wait95;\
$base;setpos 0 -200 25 28 90 0;noclip 0;wait5;vr_physics_spawn vr_crate 28;wait20;$press;wait20;vr_flatkeys_test 4;wait5"
check "$(has '^force grab: caught item_shells')" "E pulls highlighted shells"
check "$(has '^flatkeys: held main vr_crate .* off vr_crate .* grab 3')" "E grips a nearby crate with both hands"

label="compact death menu"
run "developer 1;vr_death_menu 1;vr_death_menu_delay 0.5;map e1m1;wait120;notarget;vr_mock_key enter down;vr_hurt 500;wait160;\
vr_mock_mouse eye click;wait10;vr_mock_mouse 155 -70 click;wait5;vr_mock_key enter up;wait40"
check "$(has '^Death menu: Respawn')" "fresh mouse click while Enter is still down"

label="blood audio"
run "developer 1;map e1m1;wait120;god;notarget;vr_gore_sound_test pour 1;wait4;snd_show 2;echo AUDSTART;wait6;\
togglemenu;wait32;echo AUDPAUSED;wait40;echo AUDCLOSE;togglemenu;wait24;echo AUDRESUME;wait10;snd_show 0"
check $(awk '/^AUDSTART/{s=1} /^AUDPAUSED/{s=2} /^AUDCLOSE/{s=0} /^AUDRESUME/{s=3}
    /^L:.*vr\/gore\/pour/{a[s]++} END{print a[1] && !a[2] && a[3] ? 1 : 0}' <<<"$log") "pour audible before and after the menu only"

label="elite lineups"
s="developer 1"
for group in creatures packs ad knights; do
    s="$s;vr_scenario elite_$group;wait130;vr_humlook_info;vr_attr_set elite 0;vr_attr_set elite 1;wait6"
done
run "$s" -Games "-game hipnotic -game rogue -game ad -game quakevr"
for n in 6 9 10 11; do
    check "$(has "^humlook: .*[, ] $n elites,")" "all $n monsters in the lineup are elite"
done
check $(awk '/^vr_attr_set: .* no longer elite:/{hp=$NF} /^vr_attr_set: .* now elite:/ && hp==$NF{n++}
    END{print n==4 ? 1 : 0}' <<<"$log") "elite toggles preserve health in all four lineups"

label="campaign loadouts"
run "developer 1;vr_agrunt_debug 1;vr_scenario mp_coop_restock;wait160;vr_scenario mp_dm_door;wait160;vr_scenario mp_obsidian;wait160;\
vr_runpick_startmelee 1;vr_maps_skill 2;vr_runpick_startgun 1;vr_run start;disconnect;maxplayers 1;deathmatch 0;coop 0;campaign 1;\
scratch1 0;map start;wait150;echo SOLO_START;changelevel e1m1;wait140;vr_run_armed_check 0 0 0;vr_run_armed_check verdict"
check "$(has '^runarmed: [0-9]+ passed, 0 failed')" "campaign weapon eligibility rolls"
check $(awk '/^SOLO_START/{solo=1} solo && /^agrunt: replacement rolled:/{n++; if (/Super Shotgun|Nailgun/) bad++}
    END{print n && !bad ? 1 : 0}' <<<"$log") "actual first-map rolls respect the starting guns"
verdict
exit $fail
