#!/bin/bash
# geomodtex_test.sh <agent> -- each texture's destruction marks (texmarksmat; vr_geomodtex.hpp), headless on e1m1, one
# engine run of vr_geomodx_test's phases (vr_geomodx_test.cpp texmatCase), in its own marks file
# (quakevr/data/geomod_textures_test.txt):
#   texmat       two plain walls of different textures far apart (A, B); the aim (Debug > Grass > Texture Marks) on A;
#   texmatrows   A's Destruction rows loaded (Auto, x1); set as the menu sets them: another material, size 1.5,
#                rubble 0, door weight 2;
#   texmatcheck  the marks kept and written (A's line in the file), the page says it is marked; a rocket at A breaks it
#                as the marked material, its crater the material's x1.5; A throws no rubble, B does; A's inside and a
#                door's weight follow its material; B's resistance 2 from the console: a weak blast carves nothing, a
#                strong one half its crater; the file read back; Back to Its Material's drops A's line, keeps B's.
# Then the rows on Debug > Grass > Texture Marks (vr_menu_row) and vr_menu_path_check maps/vrcalibration.map: 0 missing.
# Prints PASS/FAIL per check; exits 1 on a failure.
AGENT=$1; KIT=${KIT:-C:/OHWorkspace/qvr-kit}
source "$(dirname "$0")/qvrtest.sh"
T=vr_geomodx_test
log=$(bash $KIT/run.sh $AGENT -Script "vr_geomod 1;vr_geomod_protect 0;vr_blastmat 1;map e1m1;wait15;god;notarget;$T find;$T texmat;wait5;\
$T texmatrows;wait5;$T texmatcheck;vr_menu_row vr_geomod_tex_material vr_geomod_tex_size vr_geomod_tex_resist vr_geomod_tex_debris vr_geomod_tex_weight;\
vr_menu_path_check maps/vrcalibration.map;toggleconsole;quit" \
	-Filter "^geomodx|^vr_menu_row|^menu paths|menu_paths.txt|MENU PATHS|^vr_geomod_tex|Host_Error|SV_Error" -QuitOn "^menu paths: " -Timeout 300 2>&1 | tr -d '\r')
echo "$log" | grep -a "^geomodx: texmat\|FAIL\|^vr_menu_row\|^menu paths\|^vr_geomod_tex\|Host_Error\|SV_Error"
for p in find texmat texmatrows texmatcheck; do
	expect_verdict "$log" "geomodx_$p" "vr_geomodx_test $p"
done
check $(grep -q 'vr_geomod_tex_material on "Grass - Texture Marks" "Material"' <<<"$log" && echo 1 || echo 0) "menu: Material on Texture Marks"
check $(grep -q 'vr_geomod_tex_size on "Grass - Texture Marks" "Crater Size"' <<<"$log" && echo 1 || echo 0) "menu: Crater Size on Texture Marks"
check $(grep -q 'vr_geomod_tex_weight on "Grass - Texture Marks" "Door Weight"' <<<"$log" && echo 1 || echo 0) "menu: Door Weight on Texture Marks"
check $(grep -q 'menu paths: [0-9]* found, 0 missing' <<<"$log" && echo 1 || echo 0) "menu: vrcalibration.map, 0 missing"
verdict
exit $fail
