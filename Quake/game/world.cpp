// world.cpp -- the game code of QuakeC's world.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "vr/vr_tracy.h" // (QVR_TRACY_SCOPE: the game functions' zones)
#include "decls/base.h"
#include "decls/frikbot.h"
#include "decls/hip.h"
#include "decls/rogue.h"
#include "decls/vr.h"
#include "decls/vr_ad.h"
#include "decls/vr_arena.h"
#include "decls/vr_carry.h"
#include "decls/vr_grapple.h"
#include "decls/vr_mg.h"
#include "decls/vr_mg3.h"
#include "decls/vr_reload.h"
#include "decls/vr_smallgibs.h"
#include "decls/vr_stealth.h"
#include "decls/weapons.h"
#include "gview/world.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int main = 4631;
constexpr int VR_World_Precache = 4632;
constexpr int worldspawn = 4633;
constexpr int StartFrame = 4634;
constexpr int bodyque = 4635;
constexpr int InitBodyQue = 4636;
constexpr int CopyToBodyQue = 4637;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a {55407}; // "a"
constexpr game::StrImm aaaaaaaazzzzzzzz {55430}; // "aaaaaaaazzzzzzzz"
constexpr game::StrImm abcdefghijklmnopqrrqponmlkjihgfedcba {55432}; // "abcdefghijklmnopqrrqponmlkjihgfedcba"
constexpr game::StrImm abcdefghijklmnopqrstuvwxyzyxwvutsrqponml {55423}; // "abcdefghijklmnopqrstuvwxyzyxwvutsrqponmlkjihgfedcba"
constexpr game::StrImm ambience_fire1_wav {55271}; // "ambience/fire1.wav"
constexpr game::StrImm ambience_water1_wav {61128}; // "ambience/water1.wav"
constexpr game::StrImm ambience_wind2_wav {61129}; // "ambience/wind2.wav"
constexpr game::StrImm belt_use_wav {56576}; // "belt/use.wav"
constexpr game::StrImm bodyque {57280}; // "bodyque"
constexpr game::StrImm buttons_switch02_wav {56436}; // "buttons/switch02.wav"
constexpr game::StrImm demon_dland2_wav {53818}; // "demon/dland2.wav"
constexpr game::StrImm enforcer_enfstop_wav {55590}; // "enforcer/enfstop.wav"
constexpr game::StrImm fisthit_wav {53746}; // "fisthit.wav"
constexpr game::StrImm forcegrab_wav {54190}; // "forcegrab.wav"
constexpr game::StrImm gunclick_wav {54712}; // "gunclick.wav"
constexpr game::StrImm honey_ting1_wav {61169}; // "honey/ting1.wav"
constexpr game::StrImm honey_ting2_wav {61170}; // "honey/ting2.wav"
constexpr game::StrImm honey_ting3_wav {61171}; // "honey/ting3.wav"
constexpr game::StrImm honey_ting4_wav {61172}; // "honey/ting4.wav"
constexpr game::StrImm items_armor1_wav {53900}; // "items/armor1.wav"
constexpr game::StrImm items_damage2_wav {54017}; // "items/damage2.wav"
constexpr game::StrImm items_damage3_wav {53834}; // "items/damage3.wav"
constexpr game::StrImm items_inv3_wav {54013}; // "items/inv3.wav"
constexpr game::StrImm items_itembk2_wav {53877}; // "items/itembk2.wav"
constexpr game::StrImm jklmnopqrstuvwxyzyxwvutsrqponmlkj {55426}; // "jklmnopqrstuvwxyzyxwvutsrqponmlkj"
constexpr game::StrImm knight_sword1_wav {54513}; // "knight/sword1.wav"
constexpr game::StrImm knight_sword2_wav {54237}; // "knight/sword2.wav"
constexpr game::StrImm m {55419}; // "m"
constexpr game::StrImm main_function_nl {61124}; // "main function\n"
constexpr game::StrImm mamamamamama {61183}; // "mamamamamama"
constexpr game::StrImm maps_e1m8_bsp {61165}; // "maps/e1m8.bsp"
constexpr game::StrImm misc_flys_wav {56820}; // "misc/flys.wav"
constexpr game::StrImm misc_foot1_wav {56775}; // "misc/foot1.wav"
constexpr game::StrImm misc_foot2_wav {56777}; // "misc/foot2.wav"
constexpr game::StrImm misc_foot3_wav {56779}; // "misc/foot3.wav"
constexpr game::StrImm misc_foot4_wav {56781}; // "misc/foot4.wav"
constexpr game::StrImm misc_foot5_wav {56782}; // "misc/foot5.wav"
constexpr game::StrImm misc_foot6_wav {56783}; // "misc/foot6.wav"
constexpr game::StrImm misc_foot7_wav {56784}; // "misc/foot7.wav"
constexpr game::StrImm misc_h2ohit1_wav {61168}; // "misc/h2ohit1.wav"
constexpr game::StrImm misc_longexpl_wav {61175}; // "misc/longexpl.wav"
constexpr game::StrImm misc_menu1_wav {61125}; // "misc/menu1.wav"
constexpr game::StrImm misc_menu2_wav {61126}; // "misc/menu2.wav"
constexpr game::StrImm misc_menu3_wav {61127}; // "misc/menu3.wav"
constexpr game::StrImm misc_null_wav {54326}; // "misc/null.wav"
constexpr game::StrImm misc_outwater_wav {56564}; // "misc/outwater.wav"
constexpr game::StrImm misc_power_wav {55499}; // "misc/power.wav"
constexpr game::StrImm misc_r_tele1_wav {56854}; // "misc/r_tele1.wav"
constexpr game::StrImm misc_r_tele2_wav {56855}; // "misc/r_tele2.wav"
constexpr game::StrImm misc_r_tele3_wav {56856}; // "misc/r_tele3.wav"
constexpr game::StrImm misc_r_tele4_wav {53948}; // "misc/r_tele4.wav"
constexpr game::StrImm misc_r_tele5_wav {56857}; // "misc/r_tele5.wav"
constexpr game::StrImm misc_secret_wav {56845}; // "misc/secret.wav"
constexpr game::StrImm misc_shortexp_wav {61174}; // "misc/shortexp.wav"
constexpr game::StrImm misc_talk_wav {54050}; // "misc/talk.wav"
constexpr game::StrImm misc_water1_wav {56559}; // "misc/water1.wav"
constexpr game::StrImm misc_water2_wav {56560}; // "misc/water2.wav"
constexpr game::StrImm mmamammmmammamamaaamammma {55431}; // "mmamammmmammamamaaamammma"
constexpr game::StrImm mmmaaaabcdefgmmmmaaaammmaamm {55428}; // "mmmaaaabcdefgmmmmaaaammmaamm"
constexpr game::StrImm mmmaaammmaaammmabcdefaaaammmmabcdefmmmaa {55429}; // "mmmaaammmaaammmabcdefaaaammmmabcdefmmmaaaa"
constexpr game::StrImm mmmmmaaaaammmmmaaaaaabcdefgabcdefg {55424}; // "mmmmmaaaaammmmmaaaaaabcdefgabcdefg"
constexpr game::StrImm mmnmmommommnonmmonqnmmo {55422}; // "mmnmmommommnonmmonqnmmo"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n1 {54853}; // "1"
constexpr game::StrImm n100 {61166}; // "100"
constexpr game::StrImm n800 {61167}; // "800"
constexpr game::StrImm nmonqnmomnmomomno {55427}; // "nmonqnmomnmomomno"
constexpr game::StrImm plasma_explode_wav {61179}; // "plasma/explode.wav"
constexpr game::StrImm plasma_fire_wav {61181}; // "plasma/fire.wav"
constexpr game::StrImm plasma_flight_wav {61180}; // "plasma/flight.wav"
constexpr game::StrImm player_axhit1_wav {61173}; // "player/axhit1.wav"
constexpr game::StrImm player_axhit2_wav {53747}; // "player/axhit2.wav"
constexpr game::StrImm player_death1_wav {56815}; // "player/death1.wav"
constexpr game::StrImm player_death2_wav {56816}; // "player/death2.wav"
constexpr game::StrImm player_death3_wav {56817}; // "player/death3.wav"
constexpr game::StrImm player_death4_wav {56818}; // "player/death4.wav"
constexpr game::StrImm player_death5_wav {56819}; // "player/death5.wav"
constexpr game::StrImm player_drown1_wav {56801}; // "player/drown1.wav"
constexpr game::StrImm player_drown2_wav {56802}; // "player/drown2.wav"
constexpr game::StrImm player_gasp1_wav {54521}; // "player/gasp1.wav"
constexpr game::StrImm player_gasp2_wav {54522}; // "player/gasp2.wav"
constexpr game::StrImm player_gib_wav {56829}; // "player/gib.wav"
constexpr game::StrImm player_h2odeath_wav {56814}; // "player/h2odeath.wav"
constexpr game::StrImm player_h2ojump_wav {56590}; // "player/h2ojump.wav"
constexpr game::StrImm player_inh2o_wav {56566}; // "player/inh2o.wav"
constexpr game::StrImm player_inlava_wav {56565}; // "player/inlava.wav"
constexpr game::StrImm player_land2_wav {56591}; // "player/land2.wav"
constexpr game::StrImm player_land_wav {53912}; // "player/land.wav"
constexpr game::StrImm player_lburn1_wav {56803}; // "player/lburn1.wav"
constexpr game::StrImm player_lburn2_wav {56804}; // "player/lburn2.wav"
constexpr game::StrImm player_pain1_wav {56805}; // "player/pain1.wav"
constexpr game::StrImm player_pain2_wav {56806}; // "player/pain2.wav"
constexpr game::StrImm player_pain3_wav {56807}; // "player/pain3.wav"
constexpr game::StrImm player_pain4_wav {56808}; // "player/pain4.wav"
constexpr game::StrImm player_pain5_wav {56809}; // "player/pain5.wav"
constexpr game::StrImm player_pain6_wav {56810}; // "player/pain6.wav"
constexpr game::StrImm player_plyrjmp8_wav {56561}; // "player/plyrjmp8.wav"
constexpr game::StrImm player_slimbrn2_wav {56567}; // "player/slimbrn2.wav"
constexpr game::StrImm player_teledth1_wav {56800}; // "player/teledth1.wav"
constexpr game::StrImm player_tornoff2_wav {55763}; // "player/tornoff2.wav"
constexpr game::StrImm player_udeath_wav {53745}; // "player/udeath.wav"
constexpr game::StrImm progs_backpack_mdl {54033}; // "progs/backpack.mdl"
constexpr game::StrImm progs_bolt2_mdl {61176}; // "progs/bolt2.mdl"
constexpr game::StrImm progs_bolt3_mdl {61177}; // "progs/bolt3.mdl"
constexpr game::StrImm progs_bolt_mdl {55595}; // "progs/bolt.mdl"
constexpr game::StrImm progs_eyes_mdl {56552}; // "progs/eyes.mdl"
constexpr game::StrImm progs_gib1_mdl {53702}; // "progs/gib1.mdl"
constexpr game::StrImm progs_gib2_mdl {53703}; // "progs/gib2.mdl"
constexpr game::StrImm progs_gib3_mdl {53704}; // "progs/gib3.mdl"
constexpr game::StrImm progs_grenade_mdl {54214}; // "progs/grenade.mdl"
constexpr game::StrImm progs_h_player_mdl {53722}; // "progs/h_player.mdl"
constexpr game::StrImm progs_hand_mdl {54083}; // "progs/hand.mdl"
constexpr game::StrImm progs_hook_mdl {55840}; // "progs/hook.mdl"
constexpr game::StrImm progs_lasrspik_mdl {56963}; // "progs/lasrspik.mdl"
constexpr game::StrImm progs_lavaball_mdl {56721}; // "progs/lavaball.mdl"
constexpr game::StrImm progs_lspike_mdl {53426}; // "progs/lspike.mdl"
constexpr game::StrImm progs_mervup_mdl {54215}; // "progs/mervup.mdl"
constexpr game::StrImm progs_missile_mdl {56739}; // "progs/missile.mdl"
constexpr game::StrImm progs_p_shield_mdl {53440}; // "progs/p_shield.mdl"
constexpr game::StrImm progs_plasma_mdl {53429}; // "progs/plasma.mdl"
constexpr game::StrImm progs_player_mdl {55482}; // "progs/player.mdl"
constexpr game::StrImm progs_proxbomb_mdl {54216}; // "progs/proxbomb.mdl"
constexpr game::StrImm progs_rockup_d_mdl {53428}; // "progs/rockup_d.mdl"
constexpr game::StrImm progs_rockup_mdl {53427}; // "progs/rockup.mdl"
constexpr game::StrImm progs_s_bubble_spr {56742}; // "progs/s_bubble.spr"
constexpr game::StrImm progs_s_explod_spr {57005}; // "progs/s_explod.spr"
constexpr game::StrImm progs_s_spike_mdl {57018}; // "progs/s_spike.mdl"
constexpr game::StrImm progs_shield_mdl {53439}; // "progs/shield.mdl"
constexpr game::StrImm progs_spike_mdl {57017}; // "progs/spike.mdl"
constexpr game::StrImm progs_v_axe_mdl {54087}; // "progs/v_axe.mdl"
constexpr game::StrImm progs_v_dagger_mdl {53585}; // "progs/v_dagger.mdl"
constexpr game::StrImm progs_v_grpple_mdl {54085}; // "progs/v_grpple.mdl"
constexpr game::StrImm progs_v_hammer_mdl {54090}; // "progs/v_hammer.mdl"
constexpr game::StrImm progs_v_hksword_mdl {54126}; // "progs/v_hksword.mdl"
constexpr game::StrImm progs_v_ksword_mdl {53589}; // "progs/v_ksword.mdl"
constexpr game::StrImm progs_v_laserg_mdl {54123}; // "progs/v_laserg.mdl"
constexpr game::StrImm progs_v_lava2_mdl {54105}; // "progs/v_lava2.mdl"
constexpr game::StrImm progs_v_lava_mdl {54101}; // "progs/v_lava.mdl"
constexpr game::StrImm progs_v_light_mdl {54119}; // "progs/v_light.mdl"
constexpr game::StrImm progs_v_light_plasma_mdl {54120}; // "progs/v_light_plasma.mdl"
constexpr game::StrImm progs_v_multi2_mdl {54115}; // "progs/v_multi2.mdl"
constexpr game::StrImm progs_v_multi_mdl {54109}; // "progs/v_multi.mdl"
constexpr game::StrImm progs_v_nail2_mdl {54104}; // "progs/v_nail2.mdl"
constexpr game::StrImm progs_v_nail_mdl {54100}; // "progs/v_nail.mdl"
constexpr game::StrImm progs_v_prox_mdl {54112}; // "progs/v_prox.mdl"
constexpr game::StrImm progs_v_rock2_mdl {54114}; // "progs/v_rock2.mdl"
constexpr game::StrImm progs_v_rock_mdl {54108}; // "progs/v_rock.mdl"
constexpr game::StrImm progs_v_shot2_mdl {54097}; // "progs/v_shot2.mdl"
constexpr game::StrImm progs_v_shot_mdl {54094}; // "progs/v_shot.mdl"
constexpr game::StrImm progs_v_spear_mdl {53586}; // "progs/v_spear.mdl"
constexpr game::StrImm progs_wpnbutton_mdl {61178}; // "progs/wpnbutton.mdl"
constexpr game::StrImm progs_zom_gib_mdl {55616}; // "progs/zom_gib.mdl"
constexpr game::StrImm reload1_wav {57261}; // "reload1.wav"
constexpr game::StrImm shield_hit_wav {61182}; // "shield/hit.wav"
constexpr game::StrImm sv_gravity {51111}; // "sv_gravity"
constexpr game::StrImm vr_bash_parry_wav {54565}; // "vr/bash_parry.wav"
constexpr game::StrImm vr_bash_wav {54566}; // "vr/bash.wav"
constexpr game::StrImm vr_blade_flesh_in_wav {55829}; // "vr/blade_flesh_in.wav"
constexpr game::StrImm vr_blade_flesh_out_wav {58314}; // "vr/blade_flesh_out.wav"
constexpr game::StrImm vr_counter_open_wav {54537}; // "vr/counter_open.wav"
constexpr game::StrImm vr_counter_wav {54542}; // "vr/counter.wav"
constexpr game::StrImm vr_disarm_clang_wav {61157}; // "vr/disarm_clang.wav"
constexpr game::StrImm vr_disarm_sting_wav {61158}; // "vr/disarm_sting.wav"
constexpr game::StrImm vr_grenade_fuse_wav {54635}; // "vr/grenade_fuse.wav"
constexpr game::StrImm vr_grenade_pin_wav {54639}; // "vr/grenade_pin.wav"
constexpr game::StrImm vr_grenade_pouch_wav {54680}; // "vr/grenade_pouch.wav"
constexpr game::StrImm vr_grenade_tick_wav {54663}; // "vr/grenade_tick.wav"
constexpr game::StrImm vr_headshot_wav {56958}; // "vr/headshot.wav"
constexpr game::StrImm vr_necksnap_wav {61159}; // "vr/necksnap.wav"
constexpr game::StrImm vr_parry_wav {53825}; // "vr/parry.wav"
constexpr game::StrImm vr_phys_flesh_m1_wav {61160}; // "vr/phys/flesh_m1.wav"
constexpr game::StrImm vr_phys_flesh_m2_wav {61161}; // "vr/phys/flesh_m2.wav"
constexpr game::StrImm vr_phys_flesh_m3_wav {61162}; // "vr/phys/flesh_m3.wav"
constexpr game::StrImm vr_phys_flesh_m4_wav {61163}; // "vr/phys/flesh_m4.wav"
constexpr game::StrImm vr_phys_grab_metal1_wav {54225}; // "vr/phys/grab_metal1.wav"
constexpr game::StrImm vr_phys_grab_metal2_wav {54226}; // "vr/phys/grab_metal2.wav"
constexpr game::StrImm vr_phys_grab_metal3_wav {54227}; // "vr/phys/grab_metal3.wav"
constexpr game::StrImm vr_phys_grab_stone1_wav {54228}; // "vr/phys/grab_stone1.wav"
constexpr game::StrImm vr_phys_grab_stone2_wav {54229}; // "vr/phys/grab_stone2.wav"
constexpr game::StrImm vr_phys_grab_stone3_wav {54230}; // "vr/phys/grab_stone3.wav"
constexpr game::StrImm vr_phys_grab_wood1_wav {54231}; // "vr/phys/grab_wood1.wav"
constexpr game::StrImm vr_phys_grab_wood2_wav {54232}; // "vr/phys/grab_wood2.wav"
constexpr game::StrImm vr_phys_grab_wood3_wav {54233}; // "vr/phys/grab_wood3.wav"
constexpr game::StrImm vr_plip1_wav {61139}; // "vr/plip1.wav"
constexpr game::StrImm vr_plip2_wav {61140}; // "vr/plip2.wav"
constexpr game::StrImm vr_plip3_wav {61141}; // "vr/plip3.wav"
constexpr game::StrImm vr_plip4_wav {61142}; // "vr/plip4.wav"
constexpr game::StrImm vr_pommel1_wav {54506}; // "vr/pommel1.wav"
constexpr game::StrImm vr_pommel2_wav {54236}; // "vr/pommel2.wav"
constexpr game::StrImm vr_pommel3_wav {54507}; // "vr/pommel3.wav"
constexpr game::StrImm vr_recording_clean_map {61164}; // "vr_recording_clean_map"
constexpr game::StrImm vr_shove_wav {54567}; // "vr/shove.wav"
constexpr game::StrImm vr_slap1_wav {54502}; // "vr/slap1.wav"
constexpr game::StrImm vr_slap2_wav {54503}; // "vr/slap2.wav"
constexpr game::StrImm vr_slap3_wav {54504}; // "vr/slap3.wav"
constexpr game::StrImm vr_slap_whoosh1_wav {54511}; // "vr/slap_whoosh1.wav"
constexpr game::StrImm vr_slap_whoosh2_wav {54510}; // "vr/slap_whoosh2.wav"
constexpr game::StrImm vr_slosh1_wav {61143}; // "vr/slosh1.wav"
constexpr game::StrImm vr_slosh2_wav {61144}; // "vr/slosh2.wav"
constexpr game::StrImm vr_slosh3_wav {61145}; // "vr/slosh3.wav"
constexpr game::StrImm vr_slosh4_wav {61146}; // "vr/slosh4.wav"
constexpr game::StrImm vr_splash_big1_wav {61134}; // "vr/splash_big1.wav"
constexpr game::StrImm vr_splash_big2_wav {61135}; // "vr/splash_big2.wav"
constexpr game::StrImm vr_splash_big3_wav {61136}; // "vr/splash_big3.wav"
constexpr game::StrImm vr_splash_big4_wav {61137}; // "vr/splash_big4.wav"
constexpr game::StrImm vr_splash_out1_wav {61138}; // "vr/splash_out1.wav"
constexpr game::StrImm vr_splash_small1_wav {61130}; // "vr/splash_small1.wav"
constexpr game::StrImm vr_splash_small2_wav {61131}; // "vr/splash_small2.wav"
constexpr game::StrImm vr_splash_small3_wav {61132}; // "vr/splash_small3.wav"
constexpr game::StrImm vr_splash_small4_wav {61133}; // "vr/splash_small4.wav"
constexpr game::StrImm vr_stroke1_wav {61147}; // "vr/stroke1.wav"
constexpr game::StrImm vr_stroke2_wav {61148}; // "vr/stroke2.wav"
constexpr game::StrImm vr_stroke3_wav {61149}; // "vr/stroke3.wav"
constexpr game::StrImm vr_stroke4_wav {61150}; // "vr/stroke4.wav"
constexpr game::StrImm vr_swim_hard1_wav {61154}; // "vr/swim_hard1.wav"
constexpr game::StrImm vr_swim_hard2_wav {61155}; // "vr/swim_hard2.wav"
constexpr game::StrImm vr_swim_hard3_wav {61156}; // "vr/swim_hard3.wav"
constexpr game::StrImm vr_swim_soft1_wav {61151}; // "vr/swim_soft1.wav"
constexpr game::StrImm vr_swim_soft2_wav {61152}; // "vr/swim_soft2.wav"
constexpr game::StrImm vr_swim_soft3_wav {61153}; // "vr/swim_soft3.wav"
constexpr game::StrImm vr_tutorial_started {53371}; // "vr_tutorial_started"
constexpr game::StrImm vrtutorial {54064}; // "vrtutorial"
constexpr game::StrImm weapons_ax1_wav {54512}; // "weapons/ax1.wav"
constexpr game::StrImm weapons_lhit_wav {57012}; // "weapons/lhit.wav"
constexpr game::StrImm weapons_lock4_wav {53947}; // "weapons/lock4.wav"
constexpr game::StrImm weapons_lstart_wav {57019}; // "weapons/lstart.wav"
constexpr game::StrImm weapons_pkup_wav {53931}; // "weapons/pkup.wav"
constexpr game::StrImm zombie_z_hit_wav {55623}; // "zombie/z_hit.wav"
constexpr game::StrImm zombie_z_miss_wav {55197}; // "zombie/z_miss.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// world.qc:2
void main_ ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::main);
	bi::dprint (qstr::main_function_nl);
	bi::precache_sound (qstr::misc_menu1_wav);
	bi::precache_sound (qstr::misc_menu2_wav);
	bi::precache_sound (qstr::misc_menu3_wav);
	bi::precache_sound (qstr::ambience_water1_wav);
	bi::precache_sound (qstr::ambience_wind2_wav);
	bi::precache_sound (qstr::items_inv3_wav);
}

// world.qc:178
void VR_World_Precache ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_World_Precache);
	bi::precache_sound (qstr::vr_splash_small1_wav);
	bi::precache_sound (qstr::vr_splash_small2_wav);
	bi::precache_sound (qstr::vr_splash_small3_wav);
	bi::precache_sound (qstr::vr_splash_small4_wav);
	bi::precache_sound (qstr::vr_splash_big1_wav);
	bi::precache_sound (qstr::vr_splash_big2_wav);
	bi::precache_sound (qstr::vr_splash_big3_wav);
	bi::precache_sound (qstr::vr_splash_big4_wav);
	bi::precache_sound (qstr::vr_splash_out1_wav);
	bi::precache_sound (qstr::vr_plip1_wav);
	bi::precache_sound (qstr::vr_plip2_wav);
	bi::precache_sound (qstr::vr_plip3_wav);
	bi::precache_sound (qstr::vr_plip4_wav);
	bi::precache_sound (qstr::vr_slosh1_wav);
	bi::precache_sound (qstr::vr_slosh2_wav);
	bi::precache_sound (qstr::vr_slosh3_wav);
	bi::precache_sound (qstr::vr_slosh4_wav);
	bi::precache_sound (qstr::vr_stroke1_wav);
	bi::precache_sound (qstr::vr_stroke2_wav);
	bi::precache_sound (qstr::vr_stroke3_wav);
	bi::precache_sound (qstr::vr_stroke4_wav);
	// strokes under water (synthesised: make_sounds.py)
	bi::precache_sound (qstr::vr_swim_soft1_wav);
	bi::precache_sound (qstr::vr_swim_soft2_wav);
	bi::precache_sound (qstr::vr_swim_soft3_wav);
	bi::precache_sound (qstr::vr_swim_hard1_wav);
	bi::precache_sound (qstr::vr_swim_hard2_wav);
	bi::precache_sound (qstr::vr_swim_hard3_wav);
	bi::precache_sound (qstr::vr_headshot_wav);
	bi::precache_sound (qstr::vr_shove_wav);
	bi::precache_sound (qstr::vr_bash_wav);
	bi::precache_sound (qstr::vr_bash_parry_wav);
	bi::precache_sound (qstr::vr_parry_wav);
	// (your weapon knocked out: vr_playerdisarm.qc VR_PD_Disarm)
	bi::precache_sound (qstr::vr_disarm_clang_wav);
	bi::precache_sound (qstr::vr_disarm_sting_wav);
	// the neck snap's crack (vr_foegrab_throw.qc; Misc/quakevr/make_necksnap_sound.py)
	bi::precache_sound (qstr::vr_necksnap_wav);
	// counter-attacks (vr_counter_sound; vr_melee.qc): the window opening,
	bi::precache_sound (qstr::vr_counter_open_wav);
	// and a counter landing
	bi::precache_sound (qstr::vr_counter_wav);
	// a caught grenade lit (vr_grenade.qc),
	bi::precache_sound (qstr::vr_grenade_fuse_wav);
	// and its ticks
	bi::precache_sound (qstr::vr_grenade_tick_wav);
	// a hand grenade taken from the pouch or put back (vr_grenade.qc),
	bi::precache_sound (qstr::vr_grenade_pouch_wav);
	// its pin pulled
	bi::precache_sound (qstr::vr_grenade_pin_wav);
	// pommel, hilt and butt strikes (VR_Melee_HitSound)
	bi::precache_sound (qstr::vr_pommel1_wav);
	bi::precache_sound (qstr::vr_pommel2_wav);
	bi::precache_sound (qstr::vr_pommel3_wav);
	// slaps (VR_Melee_HitSound, vr_melee_slap)
	bi::precache_sound (qstr::vr_slap1_wav);
	bi::precache_sound (qstr::vr_slap2_wav);
	bi::precache_sound (qstr::vr_slap3_wav);
	// a slap's whoosh, landing or not (VR_Melee_Whoosh)
	bi::precache_sound (qstr::vr_slap_whoosh1_wav);
	bi::precache_sound (qstr::vr_slap_whoosh2_wav);
	// a thrown gib's splat
	bi::precache_sound (qstr::zombie_z_miss_wav);
	bi::precache_sound (qstr::fisthit_wav);
	bi::precache_sound (qstr::knight_sword1_wav);
	bi::precache_sound (qstr::knight_sword2_wav);
	bi::precache_sound (qstr::vr_phys_grab_wood1_wav);
	bi::precache_sound (qstr::vr_phys_grab_wood2_wav);
	bi::precache_sound (qstr::vr_phys_grab_wood3_wav);
	bi::precache_sound (qstr::vr_phys_grab_metal1_wav);
	bi::precache_sound (qstr::vr_phys_grab_metal2_wav);
	bi::precache_sound (qstr::vr_phys_grab_metal3_wav);
	bi::precache_sound (qstr::vr_phys_grab_stone1_wav);
	bi::precache_sound (qstr::vr_phys_grab_stone2_wav);
	bi::precache_sound (qstr::vr_phys_grab_stone3_wav);
	bi::precache_sound (qstr::vr_phys_flesh_m1_wav);
	bi::precache_sound (qstr::vr_phys_flesh_m2_wav);
	bi::precache_sound (qstr::vr_phys_flesh_m3_wav);
	bi::precache_sound (qstr::vr_phys_flesh_m4_wav);
	bi::precache_model (qstr::progs_v_ksword_mdl);
	bi::precache_model (qstr::progs_v_hksword_mdl);
	// (the dagger: a kind of the knight's sword, VR_SWORDKIND_DAGGER)
	bi::precache_model (qstr::progs_v_dagger_mdl);
	// (the spear: a kind of the knight's sword, VR_SWORDKIND_SPEAR)
	bi::precache_model (qstr::progs_v_spear_mdl);
	// VR: the ogres' chainsaw (vr_chainsaw.qc)
	qc::VR_Chainsaw_Precache ();
	// VR: the crowbar (vr_crowbar.qc)
	qc::VR_Crowbar_Precache ();
	// VR: the toolgun (vr_toolgun.qc)
	qc::VR_Toolgun_Precache ();
	// VR: the nail pistol (vr_nailpistol.qc)
	qc::VR_NailPistol_Precache ();
	// VR: the flare gun (vr_flaregun.qc)
	qc::VR_FlareGun_Precache ();
	// VR: the heavy revolver (vr_revolver.qc)
	qc::VR_Revolver_Precache ();
	// VR: Dawn of the Machine's weapons, when its data is there (vr_mg3_weapons.qc)
	qc::VR_MG3_Weapons_Precache ();
	// VR: the grunts' shotguns and the enforcers' laser rifles (vr_enemyguns.qc)
	qc::VR_EnemyGuns_Precache ();
	// VR: rocks and bricks lying about (vr_debris.qc)
	qc::VR_Debris_Precache ();
	// VR: the bayonet (vr_bayonet.qc: a prop on its own; the shotguns' attachment)
	qc::VR_Bayonet_Precache ();
	// VR: small gibs' squishes (vr_smallgibs.qc)
	qc::VR_SmallGib_Precache ();
	// VR: wooden crates (vr_crates.qc)
	qc::VR_Crates_Precache ();
	// VR: immersive reloading's shells and sounds (vr_reload.qc)
	qc::VR_Reload_Precache ();
	// VR: armed humanoid replacements' bodies and weapons, when on (vr_armedrepl.qc)
	qc::VR_AGR_Precache ();
	// VR: the armed kinds' armour debris models and break sounds (vr_armedrepl.qc)
	qc::VR_AGR_PrecacheArmour ();
	// VR: and the player's (vr_playerplates.qc)
	qc::VR_PP_Precache ();
}

/*QUAKED worldspawn (0 0 0) ?
Only used for the world entity.
Set message to the level name.
Set sounds to the cd track to play.

World Types:
0: medieval
1: metal
2: base
*/
// world.qc:290
void worldspawn ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::worldspawn);
	// elitereload (2026-12-05): the skill global as StartFrame sets it, now before the map's entities spawn. StartFrame
	// runs only after them, so every spawn function read 0 (Easy): no Hard/Nightmare elite roll, no skill alternative ammo,
	// Easy's bayonet chance, whatever the skill (ROUND26 "elitereload").
	G->skill = qbi::cvar_hget (G->cvarh_skill);
	// (what the files on disk make available: the precaches below and every spawn function read it)
	qc::VR_Pack_Refresh ();
	G->vr_save_campaign = qbi::cvar_hget (G->cvarh_vr_campaign);
	float t0 = 1.0f + qc::VR_Pack_Hipnotic ();
	G->vr_save_packmask = t0 + (2.0f * qc::VR_Pack_Rogue ());
	G->lastspawn = G->world;
	game::self ().set (&qfields::health, 0.0f);
	// QVR: the map's flames, as they spawn (vr_walltorch.qc)
	G->vr_fire_spots = 0.0f;
	// QVR: recording mode is the map's own (info_vr_trailer sets it: vr_trailer.qc)
	bi::cvar_set (qstr::vr_recording_clean_map, qstr::n0);
	if (QCPP_SEQ (G->mapname, qstr::vrtutorial))
	{
		// QVR: the tutorial started once: VR starts in the hub from now on
		bi::cvar_set (qstr::vr_tutorial_started, qstr::n1);
	}
	qc::BotInit ();
	qc::InitBodyQue ();
	qc::InitBulletHoles ();
	if (QCPP_SEQ (E (G->self)->model, qstr::maps_e1m8_bsp))
	{
		bi::cvar_set (qstr::sv_gravity, qstr::n100);
	}
	else
	{
		bi::cvar_set (qstr::sv_gravity, qstr::n800);
	}
	G->fog_global_density = E (G->world)->ideal_yaw;
	G->fog_global_color = E (G->world)->view_ofs;
	// get weapon precaches
	qc::W_Precache ();
	// precache the runes
	qc::RunePrecache ();
	// landing thud
	bi::precache_sound (qstr::demon_dland2_wav);
	// QVR: a ragdoll smashed into a wall or the floor (VR_RagSmash)
	bi::precache_sound (qstr::zombie_z_hit_wav);
	// landing splash
	bi::precache_sound (qstr::misc_h2ohit1_wav);
	// VR: Quake VR's own sounds and models every map has (below)
	qc::VR_World_Precache ();
	// item respawn sound
	bi::precache_sound (qstr::items_itembk2_wav);
	// player jump
	bi::precache_sound (qstr::player_plyrjmp8_wav);
	// player landing
	bi::precache_sound (qstr::player_land_wav);
	// player hurt landing
	bi::precache_sound (qstr::player_land2_wav);
	// drowning pain
	bi::precache_sound (qstr::player_drown1_wav);
	// drowning pain
	bi::precache_sound (qstr::player_drown2_wav);
	// gasping for air
	bi::precache_sound (qstr::player_gasp1_wav);
	// taking breath
	bi::precache_sound (qstr::player_gasp2_wav);
	// drowning death
	bi::precache_sound (qstr::player_h2odeath_wav);
	// talk
	bi::precache_sound (qstr::misc_talk_wav);
	// telefrag
	bi::precache_sound (qstr::player_teledth1_wav);
	// teleport sounds
	bi::precache_sound (qstr::misc_r_tele1_wav);
	bi::precache_sound (qstr::misc_r_tele2_wav);
	bi::precache_sound (qstr::misc_r_tele3_wav);
	bi::precache_sound (qstr::misc_r_tele4_wav);
	bi::precache_sound (qstr::misc_r_tele5_wav);
	// ammo pick up
	bi::precache_sound (qstr::weapons_lock4_wav);
	// weapon up
	bi::precache_sound (qstr::weapons_pkup_wav);
	// armor up
	bi::precache_sound (qstr::items_armor1_wav);
	// lightning
	bi::precache_sound (qstr::weapons_lhit_wav);
	// lightning start
	bi::precache_sound (qstr::weapons_lstart_wav);
	bi::precache_sound (qstr::items_damage3_wav);
	bi::precache_sound (qstr::misc_secret_wav);
	if (qc::VR_GameUtil_EnableHoneyExtensions () != 0.0f)
	{
		bi::precache_sound (qstr::honey_ting1_wav);
		bi::precache_sound (qstr::honey_ting2_wav);
		bi::precache_sound (qstr::honey_ting3_wav);
		bi::precache_sound (qstr::honey_ting4_wav);
	}
	bi::precache_sound (qstr::buttons_switch02_wav);
	// lightning for boss
	bi::precache_sound (qstr::misc_power_wav);
	// player gib sound
	bi::precache_sound (qstr::player_gib_wav);
	// player gib sound
	bi::precache_sound (qstr::player_udeath_wav);
	// gib sound
	bi::precache_sound (qstr::player_tornoff2_wav);
	bi::precache_sound (qstr::player_pain1_wav);
	bi::precache_sound (qstr::player_pain2_wav);
	bi::precache_sound (qstr::player_pain3_wav);
	bi::precache_sound (qstr::player_pain4_wav);
	bi::precache_sound (qstr::player_pain5_wav);
	bi::precache_sound (qstr::player_pain6_wav);
	bi::precache_sound (qstr::player_death1_wav);
	bi::precache_sound (qstr::player_death2_wav);
	bi::precache_sound (qstr::player_death3_wav);
	bi::precache_sound (qstr::player_death4_wav);
	bi::precache_sound (qstr::player_death5_wav);
	// ax swoosh
	bi::precache_sound (qstr::weapons_ax1_wav);
	// ax hit meat
	bi::precache_sound (qstr::player_axhit1_wav);
	// a blade going into flesh, the grapple's hook too
	bi::precache_sound (qstr::vr_blade_flesh_in_wav);
	// and pulled out of it
	bi::precache_sound (qstr::vr_blade_flesh_out_wav);
	// precache_sound(QVR_SOUND_AXHIT_VOICE);      // ... a player hit by one, his grunt (his voice: vr_voice)
	bi::precache_sound (Str (G->QVR_SOUND_AXHIT_VOICE_));
	// ax hit world
	bi::precache_sound (qstr::player_axhit2_wav);
	// player jumping into water
	bi::precache_sound (qstr::player_h2ojump_wav);
	// player enter slime
	bi::precache_sound (qstr::player_slimbrn2_wav);
	// player enter water
	bi::precache_sound (qstr::player_inh2o_wav);
	// player enter lava
	bi::precache_sound (qstr::player_inlava_wav);
	// leaving water sound
	bi::precache_sound (qstr::misc_outwater_wav);
	// lava burn
	bi::precache_sound (qstr::player_lburn1_wav);
	// lava burn
	bi::precache_sound (qstr::player_lburn2_wav);
	// swimming
	bi::precache_sound (qstr::misc_water1_wav);
	// swimming
	bi::precache_sound (qstr::misc_water2_wav);
	bi::precache_sound (qstr::misc_flys_wav);
	// QVR: stops the flies (VR_Head_StopFlies), a fire's crackle (VR_Burn_Crackle)
	bi::precache_sound (qstr::misc_null_wav);
	// QVR: a burning body's crackle (VR_Burn_Crackle; the wall torches' loop)
	bi::precache_sound (qstr::ambience_fire1_wav);
	bi::precache_sound (qstr::misc_shortexp_wav);
	bi::precache_sound (qstr::misc_longexpl_wav);
	bi::precache_sound (qstr::misc_foot1_wav);
	bi::precache_sound (qstr::misc_foot2_wav);
	bi::precache_sound (qstr::misc_foot3_wav);
	bi::precache_sound (qstr::misc_foot4_wav);
	bi::precache_sound (qstr::misc_foot5_wav);
	bi::precache_sound (qstr::misc_foot6_wav);
	bi::precache_sound (qstr::misc_foot7_wav);
	bi::precache_model (qstr::progs_player_mdl);
	// (the avatar's own ragdolls, each build's: vr_deathdoll.qc)
	qc::VR_DeathDoll_Precache ();
	bi::precache_model (qstr::progs_eyes_mdl);
	bi::precache_model (qstr::progs_h_player_mdl);
	bi::precache_model (qstr::progs_gib1_mdl);
	bi::precache_model (qstr::progs_gib2_mdl);
	bi::precache_model (qstr::progs_gib3_mdl);
	// drowning bubbles
	bi::precache_model (qstr::progs_s_bubble_spr);
	// sprite explosion
	bi::precache_model (qstr::progs_s_explod_spr);
	bi::precache_model (qstr::progs_v_axe_mdl);
	bi::precache_model (qstr::progs_v_shot_mdl);
	bi::precache_model (qstr::progs_v_nail_mdl);
	bi::precache_model (qstr::progs_v_rock_mdl);
	bi::precache_model (qstr::progs_v_shot2_mdl);
	bi::precache_model (qstr::progs_v_nail2_mdl);
	bi::precache_model (qstr::progs_v_rock2_mdl);
	bi::precache_model (qstr::progs_v_laserg_mdl);
	bi::precache_model (qstr::progs_v_hammer_mdl);
	bi::precache_model (qstr::progs_v_prox_mdl);
	bi::precache_model (qstr::progs_proxbomb_mdl);
	// for lightning gun
	bi::precache_model (qstr::progs_bolt_mdl);
	// for lightning gun
	bi::precache_model (qstr::progs_bolt2_mdl);
	// for boss shock
	bi::precache_model (qstr::progs_bolt3_mdl);
	// for testing
	bi::precache_model (qstr::progs_lavaball_mdl);
	bi::precache_model (qstr::progs_lasrspik_mdl);
	bi::precache_model (qstr::progs_missile_mdl);
	bi::precache_model (qstr::progs_grenade_mdl);
	bi::precache_model (qstr::progs_spike_mdl);
	bi::precache_model (qstr::progs_s_spike_mdl);
	bi::precache_model (qstr::progs_backpack_mdl);
	bi::precache_model (qstr::progs_zom_gib_mdl);
	bi::precache_model (qstr::progs_v_light_mdl);
	bi::precache_model (qstr::progs_hand_mdl);
	bi::precache_model (qstr::progs_wpnbutton_mdl);
	// fist hit world
	bi::precache_sound (qstr::fisthit_wav);
	// out of ammo
	bi::precache_sound (qstr::gunclick_wav);
	// force grab
	bi::precache_sound (qstr::forcegrab_wav);
	// reload
	bi::precache_sound (qstr::reload1_wav);
	// shield impact
	bi::precache_sound (qstr::enforcer_enfstop_wav);
	bi::precache_sound (qstr::items_damage2_wav);
	bi::precache_model (qstr::progs_v_lava_mdl);
	bi::precache_model (qstr::progs_v_lava2_mdl);
	bi::precache_model (qstr::progs_v_multi_mdl);
	bi::precache_model (qstr::progs_v_multi2_mdl);
	bi::precache_model (qstr::progs_v_light_plasma_mdl);
	bi::precache_model (qstr::progs_mervup_mdl);
	bi::precache_model (qstr::progs_hook_mdl);
	bi::precache_model (qstr::progs_v_grpple_mdl);
	if (G->vr_have_plasma != 0.0f)
	{
		bi::precache_sound (qstr::plasma_explode_wav);
		bi::precache_sound (qstr::plasma_flight_wav);
		bi::precache_sound (qstr::plasma_fire_wav);
		bi::precache_model (qstr::progs_plasma_mdl);
	}
	if (G->vr_have_shield != 0.0f)
	{
		bi::precache_sound (qstr::shield_hit_wav);
		bi::precache_model (qstr::progs_shield_mdl);
		bi::precache_model (qstr::progs_p_shield_mdl);
	}
	if (G->vr_have_belt != 0.0f)
	{
		bi::precache_sound (qstr::belt_use_wav);
	}
	if (G->vr_have_multirockets != 0.0f)
	{
		bi::precache_model (qstr::progs_rockup_mdl);
		bi::precache_model (qstr::progs_rockup_d_mdl);
	}
	if (G->vr_have_lava != 0.0f)
	{
		bi::precache_model (qstr::progs_lspike_mdl);
	}
	bi::lightstyle (0.0f, qstr::m);
	bi::lightstyle (1.0f, qstr::mmnmmommommnonmmonqnmmo);
	bi::lightstyle (2.0f, qstr::abcdefghijklmnopqrstuvwxyzyxwvutsrqponml);
	bi::lightstyle (3.0f, qstr::mmmmmaaaaammmmmaaaaaabcdefgabcdefg);
	bi::lightstyle (4.0f, qstr::mamamamamama);
	bi::lightstyle (5.0f, qstr::jklmnopqrstuvwxyzyxwvutsrqponmlkj);
	bi::lightstyle (6.0f, qstr::nmonqnmomnmomomno);
	bi::lightstyle (7.0f, qstr::mmmaaaabcdefgmmmmaaaammmaamm);
	bi::lightstyle (8.0f, qstr::mmmaaammmaaammmabcdefaaaammmmabcdefmmmaa);
	bi::lightstyle (9.0f, qstr::aaaaaaaazzzzzzzz);
	bi::lightstyle (10.0f, qstr::mmamammmmammamamaaamammma);
	bi::lightstyle (11.0f, qstr::abcdefghijklmnopqrrqponmlkjihgfedcba);
	bi::lightstyle (63.0f, qstr::a);
	qc::StopEarthQuake ();
	G->footsteps = 1.0f;
	// AD support: AD's world setup in an AD map (vr_ad_bridge.qc)
	qc::AD_WorldSpawn (game::self ());
	// Copper's world setup in a Copper map (vr_copper_bridge.qc)
	qc::CU_WorldSpawn (game::self ());
	// QVR: Survival Arena's wave director (vr_arena.qc; nothing runs unless the map is an arena map or vr_arena is set)
	qc::VR_ARENA_WorldSpawn ();
}

// world.qc:604
void StartFrame ()
{
	QVR_TRACY_SCOPE (tracyZone, "game: StartFrame");
	QCPP_VM ();
	const FnFrame frame (fnum::StartFrame);
	qc::BotFrame ();
	F (OFS_PARM0) = G->cvarh_teamplay;
	QCPP_BUILTIN (339919, 1, 241); // cvar_hget
	G->teamplay = F (OFS_RETURN);
	F (OFS_PARM0) = G->cvarh_skill;
	QCPP_BUILTIN (339922, 1, 241); // cvar_hget
	G->skill = F (OFS_RETURN);
	qc::VR_CVars_Frame ();
	// QVR: the stealth AI switched off: the monsters back to Quake's AI (vr_stealth.qc)
	qc::VR_Stealth_Frame ();
	// QVR: Show Melee Arcs: the arcs and reaches the engine draws (fight.qc)
	qc::VR_MeleeArc_ShowFrame ();
	// QVR: Show Disarm Volumes: the armed humanoids' disarm volumes the engine draws (vr_disarmviz.qc)
	qc::VR_DV_Frame ();
	// QVR: Show Aim Cones: the ranged monsters' cones the engine draws (vr_aimcone.qc)
	qc::VR_AimCone_ShowFrame ();
	// QVR: Debug's Go to a Lesson (vrtutorial only: vr_tutorial.qc)
	qc::VR_Tutorial_Frame ();
	// QVR: the trailer scene's reset and log (vrtrailer only: vr_trailer.qc)
	qc::VR_Trailer_Frame ();
	qc::VR_Buttons_ChoiceFrame (); // the hub's chosen campaign's button held in (buttons.cpp)
	qc::MG_WorldFrame ();
	// QVR: armed humanoid replacements' loadouts, once a player is in (vr_armedrepl.qc)
	qc::VR_AGR_Frame ();
	// QVR: Survival Arena: the players down to their fists, once its clients are in (vr_arena.qc)
	qc::VR_ARENA_Frame ();
	// QVR: settled gibs, heads and limbs past Most Settled Gore, the farthest first (vr_dmloose.qc, qtune)
	qc::VR_GoreTrim_Frame ();
	// QVR: deathmatch's loose gibs and dropped weapons capped, the oldest first (vr_dmloose.qc, B13b)
	qc::VR_DMLoose_Frame ();
	qc::MGH_PowerupFrame ();
	qc::MG3_Frame ();
	// AD support: AD's frame in an AD map (vr_ad_bridge.qc)
	qc::AD_Frame ();
	// Copper's frame in a Copper map (vr_copper_bridge.qc)
	qc::CU_Frame ();
	// AD support: the fuelled guns lying about have their tanks (vr_ad_enemyguns.qc)
	qc::VR_FuelTank_Frame ();
	// AD support: the flails lying about have their heads (vr_ad_melee.qc)
	qc::VR_FlailHead_Frame ();
	// Quoth support: an entity's second name (targetname2) made, once a map (vr_quoth.qc)
	qc::VR_Quoth_Frame ();
	// the Super Axe's glow and chain (vr_mg3_weapons.qc)
	qc::VR_MG3_Weapons_Frame ();
	// VR: vr_deadanim_test (vr_deadanim.qc)
	qc::VR_DeadAnim_TestFrame ();
	// VR: dead monsters animating again, logged (vr_debug_deadanim, vr_deadanim.qc)
	qc::VR_DeadAnim_Frame ();
	// VR: monsters in slime and lava burn (vr_liquids.qc)
	qc::VR_Liquids_Frame ();
	// QVR: Rogue's buzzsaws cut the ragdolls in their blades (rogue_buzzsaw.qc)
	qc::VR_Buzzsaw_Frame ();
	// VR: wet up to where the liquid comes (vr_wounds.qc)
	qc::VR_Wounds_Frame ();
	// VR: at a new map's first frame, its crates (vr_crates.qc; before the rocks and bricks: they keep clear)
	qc::VR_Crates_Frame ();
	// VR: at a new map's first frame, its rocks and bricks (vr_debris.qc)
	qc::VR_Debris_Frame ();
	// VR: guns lying about load as held ones do (vr_reload.qc)
	qc::VR_Reload_PropsFrame ();
	// VR: the situational knockdowns' tests (vr_kdtrig_test; vr_kdtrig.qc)
	qc::VR_KdTrig_Frame ();
	// VR: monsters guard their heads from a hand swung at them (vr_ragdoll_active_guard, vr_hitreact.qc)
	qc::VR_Guard_Frame ();
	// VR: visible mapper flames burn tracked hands/body (vr_burning.qc)
	qc::VR_Burn_MapFrame ();
	// VR: nails through a torch's flame become lava nails (vr_burning.qc)
	qc::VR_Burn_NailFrame ();
	// VR: wood in lava catches fire (vr_burning.qc)
	qc::VR_Burn_LavaFrame ();
	// VR: monsters and bodies touching the map's flames catch fire (vr_burning.qc)
	qc::VR_Burn_MapBodiesFrame ();
	// VR: lava nails going into water are put out (vr_burning.qc)
	qc::VR_Burn_LavaNailsWater ();
	// VR: the grappling hooks whose guns lie about (vr_grapple.qc)
	qc::VR_Grapple_WorldFrame ();
	// VR: things you threw hurt you once vr_throw_self_grace is over (vr_carry.qc)
	qc::VR_Throw_SelfFrame ();
	// VR: Debug > Show Hit Zones (vr_decap.qc; hitzones: was only in the tests' frame, never shipped)
	qc::VR_Decap_DebugFrame ();
#ifdef QVR_TESTS
	// the tests' frames, once each (vr_testutil.qc)
	qc::VR_TestsFrame ();
#endif
	G->framecount = G->framecount + 1.0f;
}

// world.qc:663
void bodyque ()
{
	const FnFrame frame (fnum::bodyque);
}

// world.qc:668
void InitBodyQue ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::InitBodyQue);
	G->bodyque_head = Ent (bi::spawn ().ofs ());
	G->bodyque_head.set (&qfields::classname, qstr::bodyque);
	bi::spawn ();
	G->bodyque_head.set (&qfields::owner, Ent (I (OFS_RETURN)));
	Ent (E (G->bodyque_head)->owner).set (&qfields::classname, qstr::bodyque);
	int t0 = E (G->bodyque_head)->owner.ofs ();
	Ent (t0).set (&qfields::owner, bi::spawn ());
	Ent (E (E (G->bodyque_head)->owner)->owner).set (&qfields::classname, qstr::bodyque);
	t0 = E (E (G->bodyque_head)->owner)->owner.ofs ();
	Ent (t0).set (&qfields::owner, bi::spawn ());
	Ent (E (E (E (G->bodyque_head)->owner)->owner)->owner).set (&qfields::classname, qstr::bodyque);
	Ent (E (E (E (G->bodyque_head)->owner)->owner)->owner).set (&qfields::owner, G->bodyque_head);
}

// world.qc:684
void CopyToBodyQue (Ent ent)
{
	QCPP_VM ();
	const FnFrame frame (fnum::CopyToBodyQue);
	G->bodyque_head.set (&qfields::skin, E (ent)->skin);
	G->bodyque_head.set (&qfields::angles, E (ent)->angles);
	G->bodyque_head.set (&qfields::model, E (ent)->model);
	G->bodyque_head.set (&qfields::modelindex, E (ent)->modelindex);
	G->bodyque_head.set (&qfields::frame, E (ent)->frame);
	G->bodyque_head.set (&qfields::colormap, E (ent)->colormap);
	G->bodyque_head.set (&qfields::movetype, E (ent)->movetype);
	G->bodyque_head.set (&qfields::velocity, E (ent)->velocity);
	G->bodyque_head.set (&qfields::flags, 0.0f);
	// VR: his plates as he lay dead, the body's own (vr_deathdoll.qc's too)
	G->bodyque_head.set (&qfields::vr_pp_type, E (ent)->vr_pp_type);
	G->bodyque_head.set (&qfields::vr_pp_mask, E (ent)->vr_pp_mask);
	bi::setorigin (G->bodyque_head, E (ent)->origin);
	bi::setsize (G->bodyque_head, E (ent)->mins, E (ent)->maxs);
	G->bodyque_head = E (G->bodyque_head)->owner;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
