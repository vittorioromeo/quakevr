#!/bin/bash
# flat_interactions_test.sh <agent> -- desktop controls, pausing, and the first map after a multiplayer scene.
AGENT=${1:?agent}
source "$(dirname "$0")/qvrtest.sh"
run() {
    local script="$1"
    shift
    log=$(bash "$KIT/run.sh" "$AGENT" -Draw -ExtraArgs "-flatscreenmode -loopbackonly" -Timeout 180 \
        -Script "$script;echo flat_checks_done;quit" -QuitOn '^flat_checks_done' \
        -Filter '^flat_checks_done|^BASH_TOOL |^flat bash: hand|^weaponmodel |^button0 |^vr_goto_exit:|^vr_wind: the last:|^vr_rain_info: [0-9]|^vr_mock_mouse|^Death menu|^flatkeys:|^force grab:|^AUD|^SOLO_START|^L:.*vr/gore/pour|^SCNPLACED|^humlook:|^client elite|^vr_attr_set:|^runarmed|^agrunt: replacement|^vr_run_armed_check: grunts|^flat dual reload:|^nav: class .*radius|^meleearc:|^brush trace:|^health |^origin |^barrelmask draw|^barrelmask slot|^grenade: hand|^flat grenade: G|^burning: (monster_army|test 3:)' \
        "$@" 2>&1 | tr -d '\r')
    check $(grep -q '^flat_checks_done' <<<"$log" && echo 1 || echo 0) "finished $label"
}
has() { grep -Eq "$1" <<<"$log" && echo 1 || echo 0; }

label="wind during the E1M1 intermission"
# Keep the same gust alive across both samples. A hidden hand rig used to freeze the wind
# while the drops continued down, leaving the drawn streaks pointing the wrong way.
run "skill 2;sv_random_seed 3;vr_rain 1;map e1m1;wait60;god;notarget;vr_weather gust 0.75 gustmin 20 gustmax 22 gustlength 6;vr_wind gust;wait60;vr_goto_exit;wait120;vr_wind;vr_rain_info;wait100;vr_wind"
check $(awk '/^vr_goto_exit: player in the exit/ {exited=1}
    /^vr_rain_info: [1-9][0-9]* drops shown/ {rain=1}
    /^vr_wind: the last:/ {if (++n==1) first=$4; else elapsed=$4-first}
    END {print (exited && rain && n==2 && elapsed>0.5) ? 1 : 0}' <<<"$log") "wind advances with the falling rain"

label="chainsaw and drill parry bashes"
# Check the actual server bash and the attack bit in three snapshots per weapon. Lowering
# the guard while still holding attack must not start the motor. A fresh press should.
bash_press="+offhandattack;wait30;+attack;wait20;edict 1;-offhandattack;wait30;edict 1;-attack;wait15;+attack;wait15;edict 1;-attack;wait25"
run "map e1m1;wait60;god;notarget;developer 1;vr_flatplay_debug 1;vr_test_give_wid 14;echo BASH_TOOL chainsaw;vr_test_give_flags 0;impulse 149;wait15;impulse 230;wait35;$bash_press;echo BASH_TOOL drill;vr_test_give_flags 1;impulse 149;wait15;impulse 230;wait35;$bash_press"
for tool in chainsaw drill; do
    check $(awk -v tool="$tool" '
        /^BASH_TOOL / {active=($2==tool)}
        !active {next}
        /^weaponmodel / && $2==("progs/v_" tool ".mdl") {n++}
        /^flat bash: hand 1,/ {bashes++}
        /^button0 / && $2==1 {if (n<3) leak=1; else attack=1}
        END {print (n==3 && bashes==1 && !leak && attack) ? 1 : 0}' <<<"$log") "$tool bashes from guard and fires only on a fresh press"
done

label="fiend at the E1M2 alcove"
# Stand on the button while the train clears the saved position. Only release
# the fiend once navigation is ready and the player is 40 units below it.
run "vr_freeze_monsters 1;vr_scenario fiend_alcove;wait440;vr_nav_info;\
vr_brush_trace -236.46 352.29 320 -211.93 326.93 305;vr_brush_trace -236.46 352.29 320 -211.93 326.93 280;\
setpos -211.934 326.935 280.03125 -20 135 0;noclip 0;wait20;vr_enemy_melee_arc_debug 1;god 0;vr_freeze_monsters 0;wait120;edict 1"
check $(awk '/^nav: class .*radius 16 height 56: ready/ {nav=1}
    /^brush trace:/ {if (++n==1) head=($4=="1.000,"); else waist=($4!="1.000,")}
    /^meleearc: monster_demon1 blow .*lands/ {hit=1}
    /^origin / {low=($5==280)}
    /^health / {hurt=($2>0 && $2<100)}
    END {print (nav && head && waist && hit && low && hurt) ? 1 : 0}' <<<"$log") "fiend damages the player below the lip"

label="corpse fire spreading and burning out"
run "developer 1;vr_scenario corpse_burnout;wait430;vr_burn_test 4;wait8;vr_burn_test 3;wait15;save qvr_burnout;wait15;load qvr_burnout;wait55;vr_burn_test 3;wait15"
check $(awk '/^burning: monster_army lit / {lit++} /^burning: monster_army out \(burnt out\)/ {out++}
    /charred 1: not burning/ {charred=1} /^burning: test 3: monster_army can.*t burn/ {blocked++}
    END {print (lit==2 && out==2 && charred && blocked==2) ? 1 : 0}' <<<"$log") "two bodies burn once and stay charred across reload"

label="desktop barrel painter"
run "developer 1;vr_scenario barrel_quench;wait140;vr_barrelpaint main;wait15;vr_barrelmask_report 4;vr_barrelpaint_press 1;wait4;vr_barrelpaint_mouse 0;wait;vr_barrelpaint_mouse 1;wait;vr_barrelpaint_mouse 0;wait4;vr_barrelmask_report 4;vr_barrelpaint_mouse 0;wait;vr_barrelpaint_mouse 2;wait;vr_barrelpaint_mouse 0;wait4;vr_barrelmask_report 4;vr_barrelpaint_press 0;vr_barrelmask_report 4;vr_barrelpaint_cancel;wait5;vr_barrelmask_report 4"
check $(awk '/^barrelmask slot 4 / {marks[++n]=$NF}
    END {print (n==5 && marks[1]>1 && marks[2]==1 && marks[3]==0 && marks[4]==1 && marks[5]==marks[1]) ? 1 : 0}' <<<"$log") \
    "left paints one visible triangle, right erases, undo and cancel restore"

label="grenade fallback and nailgun heat"
g="vr_mock_key g down;wait2;vr_mock_key g up;wait55"
run "developer 1;vr_scenario axe_corpse;wait120;vr_barrelmask_report 4 16.25 -10 -10 25 10 10;vr_barrelmask_report 12 16.25 -10 -10 25 10 10;\
give r 0;give m 3;wait5;$g;$g;$g;$g;give r 2;wait5;$g;$g;give m 0;give r 0;wait5;$g"
check $(awk '/^grenade: hand multi-grenade taken .* 2 multi-rockets left/ {multi++}
    /^grenade: hand grenade taken .* 1 rockets left/ {plain++} /^flat grenade: G: the pouch is empty/ {empty++}
    END {print (multi==2 && plain==1 && empty==1) ? 1 : 0}' <<<"$log") "G draws and returns clusters, keeps normal priority and handles empty"
check $(awk '/^barrelmask draw slot .* 0 mismatches after/ {good++} END {print good==2 ? 1 : 0}' <<<"$log") "both nailgun masks match every uploaded triangle"
check $(awk '/^barrelmask slot .* box [1-9][0-9]* marked / {if ($(NF-2)==$NF) covered++}
    END {print covered==2 ? 1 : 0}' <<<"$log") "both nailgun variants heat every muzzle triangle"

label="contextual grab"
base="map vrtesthall;god;notarget;developer 1;vr_flat_grab_reach 1.25;wait45"
press="vr_mock_key e down;wait4;vr_mock_key e up"
run "$base;setpos 0 -200 25 19 90 0;noclip 0;wait5;vr_physics_spawn item_shells 100;wait30;$press;wait95;\
$base;setpos 0 -200 25 28 90 0;noclip 0;wait5;vr_physics_spawn vr_crate 28;wait20;$press;wait20;vr_flatkeys_test 4;wait5"
check "$(has '^force grab: caught item_shells')" "E pulls highlighted shells"
check "$(has '^flatkeys: held main vr_crate .* off vr_crate .* grab 3')" "E grips a nearby crate with both hands"

run "$base;vr_flat_grab_preview 0;setpos 0 -200 25 19 90 0;noclip 0;wait5;vr_physics_spawn item_shells 100;wait30;$press;wait95"
check "$(has '^force grab: caught item_shells')" "E still pulls shells with preview hidden"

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
