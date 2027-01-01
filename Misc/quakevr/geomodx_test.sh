#!/bin/bash
# geomodx_test.sh <agent> -- the carved world's explosions, Path 3 stage C (vr_blastcarve.cpp, vr_rubble.cpp;
# DEFORMATION.md "Path 3 stage C"), headless on e1m1, one engine run of the self-test's phases (vr_geomodx_test,
# vr_geomodx_test.cpp):
#   find        34 world walls 160 apart, no sky near (from the map's lights, items and start);
#   det1, det2  the same blast on a fresh map before and after the map loads again: the same pieces;
#   plan        the same crater plan from the same blast, another elsewhere, rough, 14..26 facets;
#   rocket      a real rocket (W_FireRocket) sent at a wall, a real grenade (W_FireGrenade) put on a floor; rocketcheck:
#               both carved through T_RadiusDamage, the surfaces open, rubble thrown and capped, none refused;
#   big         a blast twice the size at a wall's foot: a player's box stands 12 units into the old wall;
#   off         vr_geomod_explosions 0: nothing carved;
#   budget      30 walls blasted: none refused half made, within the brush cap (said: brushes after 30), three
#               overlapping blasts with every ray from their middle stopping on something; the steps' times;
#   rubble      the live rubble capped; rubblegone: none left after its life.
# geomodkinds (vr_blastkinds.hpp), on a fresh e1m1 in the same run:
#   classify    the inflictors' kinds by classname and owner, the textures' materials;
#   kinds       each kind's blast carves with its own strength (radius 40 x strength); 0 carves nothing; a vore's
#               ball through T_RadiusDamage;
#   material    the walls' textures read; the same rocket at a metal wall and a softer one: the metal's crater smaller;
#   menu        the rows on World > Destructible World > Explosion Strength / Materials, greyed while vr_geomod is 0
#               (the material sliders while Materials Matter is off), their sliders setting the cvars;
#               vr_menu_path_check maps/vrcalibration.map: 0 missing.
# A second run (-game ad, ad_crucial): ad -- Arcane Dimensions' own radius damage carves, as an AD rocket.
# Prints PASS/FAIL per check; exits 1 on a failure.
AGENT=$1; KIT=${KIT:-C:/OHWorkspace/qvr-kit}
source "$(dirname "$0")/qvrtest.sh"
T=vr_geomodx_test
R="vr_menu_row vr_blastkind_rocket vr_blastkind_ad_other vr_blastmat vr_blastmat_metal vr_blastmat_dirt"
log=$(bash $KIT/run.sh $AGENT -Script "vr_geomod 1;vr_geomod_protect 0;vr_blastmat 0;map e1m1;wait15;god;notarget;$T find;$T det1;map e1m1;wait15;god;notarget;\
impulse 9;vr_geomod_rubble_keep 0;$T det2;$T plan;$T rocket;wait240;$T rocketcheck;$T big;$T off;$T budget;wait5;$T rubble;wait600;\
$T rubblegone;vr_blastmat 1;map e1m1;wait15;god;notarget;$T classify;$T kinds;$T material;\
echo geomodx_menu off;vr_geomod 0;$R;echo geomodx_menu on;vr_geomod 1;vr_geomod_protect 0;vr_blastmat 0;$R;echo geomodx_menu mat;vr_blastmat 1;$R;\
vr_menu_slider_step vr_blastkind_rocket 1;vr_menu_slider_step vr_blastmat_metal 1;\
vr_menu_slider_step vr_blastkind_rocket -1;vr_menu_slider_step vr_blastmat_metal -1;\
echo geomodx_menu done;toggleconsole;quit" \
	-Filter "^geomodx|^deform|^geomod:|^vr_menu_row|^vr_menu_slider_step|menu_paths.txt|MENU PATHS" -QuitOn "geomodx_menu done" -Timeout 400 2>&1 | tr -d '\r')
echo "$log" | grep -a "^geomodx: \|FAIL\|^deform\|^geomod:\|^vr_menu_\|^menu paths"
for p in find det1 det2 plan rocket rocketcheck big off budget rubble rubblegone classify kinds material; do
	expect_verdict "$log" "geomodx_$p" "vr_geomodx_test $p"
done
# The menu: each block of rows after its marker.
part() { echo "$log" | sed -n "/^geomodx_menu $1/,/^geomodx_menu /p"; }
off=$(part off); on=$(part on); mat=$(part mat)
check $(grep -q 'vr_blastkind_rocket on "Explosion Strength" "Your Rockets" unav 1' <<<"$off" && echo 1 || echo 0) "menu: Your Rockets on Explosion Strength, greyed with vr_geomod 0"
check $(grep -q 'vr_blastkind_ad_other on "Explosion Strength" .* unav 1' <<<"$off" && echo 1 || echo 0) "menu: AD Other on Explosion Strength, greyed"
check $(grep -q 'vr_blastmat on "Materials" "Materials Matter" unav 1' <<<"$off" && echo 1 || echo 0) "menu: Materials Matter on Materials, greyed with vr_geomod 0"
check $(grep -q 'vr_blastmat_dirt on "Materials" "Dirt" unav 1' <<<"$off" && echo 1 || echo 0) "menu: Dirt on Materials, greyed with vr_geomod 0"
check $(grep -q 'vr_blastkind_rocket on "Explosion Strength" "Your Rockets" unav 0' <<<"$on" && echo 1 || echo 0) "menu: Your Rockets live with vr_geomod 1"
check $(grep -q 'vr_blastmat on "Materials" "Materials Matter" unav 0' <<<"$on" && echo 1 || echo 0) "menu: Materials Matter live"
check $(grep -q 'vr_blastmat_metal on "Materials" "Metal" unav 1' <<<"$on" && echo 1 || echo 0) "menu: Metal greyed while Materials Matter is off"
check $(grep -q 'vr_blastmat_metal on "Materials" "Metal" unav 0' <<<"$mat" && echo 1 || echo 0) "menu: Metal live with Materials Matter on"
check $(grep -q 'vr_menu_slider_step: vr_blastkind_rocket "1.05"' <<<"$log" && echo 1 || echo 0) "menu: the Your Rockets slider sets vr_blastkind_rocket (1.05)"
check $(grep -q 'vr_menu_slider_step: vr_blastmat_metal "0.55"' <<<"$log" && echo 1 || echo 0) "menu: the Metal slider sets vr_blastmat_metal (0.55)"
# AD support: Arcane Dimensions' own radius damage (ad_T_RadiusDamage) on ad_crucial.
adlog=$(bash $KIT/run.sh $AGENT -Games '-game ad -game quakevr' -ExtraArgs '-nomapindex -noaddons' \
	-Script "vr_geomod 1;vr_geomod_protect 0;vr_campaign_native ad;wait30;map ad_crucial;wait180;god;notarget;$T ad;vr_menu_path_check maps/vrcalibration.map;toggleconsole;quit" \
	-Filter "^geomodx|^menu paths|menu_paths.txt|MENU PATHS|Host_Error|SV_Error" -QuitOn "^menu paths: " -Timeout 300 2>&1 | tr -d '\r')
echo "$adlog" | grep -a "^geomodx: \|FAIL\|^menu paths\|menu_paths.txt\|MENU PATHS\|Host_Error\|SV_Error"
expect_verdict "$adlog" "geomodx_ad" "vr_geomodx_test ad (AD's radius damage carves)"
check $(grep -q 'menu paths: [0-9]* found, 0 missing' <<<"$adlog" && echo 1 || echo 0) "menu: vrcalibration.map, 0 missing"
verdict
exit $fail
