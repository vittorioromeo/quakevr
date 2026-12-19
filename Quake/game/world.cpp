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
namespace g
{
} // namespace g
namespace fld
{
} // namespace fld
namespace qb
{
} // namespace qb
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
	// dprint("main function\n");
	bi::dprint (qstr::main_function_nl);
	// precache_sound("misc/menu1.wav");
	bi::precache_sound (qstr::misc_menu1_wav);
	// precache_sound("misc/menu2.wav");
	bi::precache_sound (qstr::misc_menu2_wav);
	// precache_sound("misc/menu3.wav");
	bi::precache_sound (qstr::misc_menu3_wav);
	// precache_sound("ambience/water1.wav");
	bi::precache_sound (qstr::ambience_water1_wav);
	// precache_sound("ambience/wind2.wav");
	bi::precache_sound (qstr::ambience_wind2_wav);
	// precache_sound("items/inv3.wav");
	bi::precache_sound (qstr::items_inv3_wav);
	// };
}

// world.qc:178
void VR_World_Precache ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_World_Precache);
	// precache_sound("vr/splash_small1.wav");
	bi::precache_sound (qstr::vr_splash_small1_wav);
	// precache_sound("vr/splash_small2.wav");
	bi::precache_sound (qstr::vr_splash_small2_wav);
	// precache_sound("vr/splash_small3.wav");
	bi::precache_sound (qstr::vr_splash_small3_wav);
	// precache_sound("vr/splash_small4.wav");
	bi::precache_sound (qstr::vr_splash_small4_wav);
	// precache_sound("vr/splash_big1.wav");
	bi::precache_sound (qstr::vr_splash_big1_wav);
	// precache_sound("vr/splash_big2.wav");
	bi::precache_sound (qstr::vr_splash_big2_wav);
	// precache_sound("vr/splash_big3.wav");
	bi::precache_sound (qstr::vr_splash_big3_wav);
	// precache_sound("vr/splash_big4.wav");
	bi::precache_sound (qstr::vr_splash_big4_wav);
	// precache_sound("vr/splash_out1.wav");
	bi::precache_sound (qstr::vr_splash_out1_wav);
	// precache_sound("vr/plip1.wav");
	bi::precache_sound (qstr::vr_plip1_wav);
	// precache_sound("vr/plip2.wav");
	bi::precache_sound (qstr::vr_plip2_wav);
	// precache_sound("vr/plip3.wav");
	bi::precache_sound (qstr::vr_plip3_wav);
	// precache_sound("vr/plip4.wav");
	bi::precache_sound (qstr::vr_plip4_wav);
	// precache_sound("vr/slosh1.wav");
	bi::precache_sound (qstr::vr_slosh1_wav);
	// precache_sound("vr/slosh2.wav");
	bi::precache_sound (qstr::vr_slosh2_wav);
	// precache_sound("vr/slosh3.wav");
	bi::precache_sound (qstr::vr_slosh3_wav);
	// precache_sound("vr/slosh4.wav");
	bi::precache_sound (qstr::vr_slosh4_wav);
	// precache_sound("vr/stroke1.wav");
	bi::precache_sound (qstr::vr_stroke1_wav);
	// precache_sound("vr/stroke2.wav");
	bi::precache_sound (qstr::vr_stroke2_wav);
	// precache_sound("vr/stroke3.wav");
	bi::precache_sound (qstr::vr_stroke3_wav);
	// precache_sound("vr/stroke4.wav");
	bi::precache_sound (qstr::vr_stroke4_wav);
	// precache_sound("vr/swim_soft1.wav"); // strokes under water (synthesised: make_sounds.py)
	bi::precache_sound (qstr::vr_swim_soft1_wav);
	// precache_sound("vr/swim_soft2.wav");
	bi::precache_sound (qstr::vr_swim_soft2_wav);
	// precache_sound("vr/swim_soft3.wav");
	bi::precache_sound (qstr::vr_swim_soft3_wav);
	// precache_sound("vr/swim_hard1.wav");
	bi::precache_sound (qstr::vr_swim_hard1_wav);
	// precache_sound("vr/swim_hard2.wav");
	bi::precache_sound (qstr::vr_swim_hard2_wav);
	// precache_sound("vr/swim_hard3.wav");
	bi::precache_sound (qstr::vr_swim_hard3_wav);
	// precache_sound("vr/headshot.wav");
	bi::precache_sound (qstr::vr_headshot_wav);
	// precache_sound("vr/shove.wav");
	bi::precache_sound (qstr::vr_shove_wav);
	// precache_sound("vr/bash.wav");
	bi::precache_sound (qstr::vr_bash_wav);
	// precache_sound("vr/bash_parry.wav");
	bi::precache_sound (qstr::vr_bash_parry_wav);
	// precache_sound("vr/parry.wav");
	bi::precache_sound (qstr::vr_parry_wav);
	// precache_sound("vr/disarm_clang.wav"); // (your weapon knocked out: vr_playerdisarm.qc VR_PD_Disarm)
	bi::precache_sound (qstr::vr_disarm_clang_wav);
	// precache_sound("vr/disarm_sting.wav");
	bi::precache_sound (qstr::vr_disarm_sting_wav);
	// precache_sound("vr/necksnap.wav"); // the neck snap's crack (vr_foegrab_throw.qc; Misc/quakevr/make_necksnap_sound.py)
	bi::precache_sound (qstr::vr_necksnap_wav);
	// precache_sound("vr/counter_open.wav"); // counter-attacks (vr_counter_sound; vr_melee.qc): the window opening,
	bi::precache_sound (qstr::vr_counter_open_wav);
	// precache_sound("vr/counter.wav");      // and a counter landing
	bi::precache_sound (qstr::vr_counter_wav);
	// precache_sound("vr/grenade_fuse.wav"); // a caught grenade lit (vr_grenade.qc),
	bi::precache_sound (qstr::vr_grenade_fuse_wav);
	// precache_sound("vr/grenade_tick.wav"); // and its ticks
	bi::precache_sound (qstr::vr_grenade_tick_wav);
	// precache_sound("vr/grenade_pouch.wav"); // a hand grenade taken from the pouch or put back (vr_grenade.qc),
	bi::precache_sound (qstr::vr_grenade_pouch_wav);
	// precache_sound("vr/grenade_pin.wav"); // its pin pulled
	bi::precache_sound (qstr::vr_grenade_pin_wav);
	// precache_sound("vr/pommel1.wav"); // pommel, hilt and butt strikes (VR_Melee_HitSound)
	bi::precache_sound (qstr::vr_pommel1_wav);
	// precache_sound("vr/pommel2.wav");
	bi::precache_sound (qstr::vr_pommel2_wav);
	// precache_sound("vr/pommel3.wav");
	bi::precache_sound (qstr::vr_pommel3_wav);
	// precache_sound("vr/slap1.wav"); // slaps (VR_Melee_HitSound, vr_melee_slap)
	bi::precache_sound (qstr::vr_slap1_wav);
	// precache_sound("vr/slap2.wav");
	bi::precache_sound (qstr::vr_slap2_wav);
	// precache_sound("vr/slap3.wav");
	bi::precache_sound (qstr::vr_slap3_wav);
	// precache_sound("vr/slap_whoosh1.wav"); // a slap's whoosh, landing or not (VR_Melee_Whoosh)
	bi::precache_sound (qstr::vr_slap_whoosh1_wav);
	// precache_sound("vr/slap_whoosh2.wav");
	bi::precache_sound (qstr::vr_slap_whoosh2_wav);
	// precache_sound("zombie/z_miss.wav"); // a thrown gib's splat
	bi::precache_sound (qstr::zombie_z_miss_wav);
	// precache_sound("fisthit.wav");
	bi::precache_sound (qstr::fisthit_wav);
	// precache_sound("knight/sword1.wav");
	bi::precache_sound (qstr::knight_sword1_wav);
	// precache_sound("knight/sword2.wav");
	bi::precache_sound (qstr::knight_sword2_wav);
	// precache_sound("vr/phys/grab_wood1.wav");
	bi::precache_sound (qstr::vr_phys_grab_wood1_wav);
	// precache_sound("vr/phys/grab_wood2.wav");
	bi::precache_sound (qstr::vr_phys_grab_wood2_wav);
	// precache_sound("vr/phys/grab_wood3.wav");
	bi::precache_sound (qstr::vr_phys_grab_wood3_wav);
	// precache_sound("vr/phys/grab_metal1.wav");
	bi::precache_sound (qstr::vr_phys_grab_metal1_wav);
	// precache_sound("vr/phys/grab_metal2.wav");
	bi::precache_sound (qstr::vr_phys_grab_metal2_wav);
	// precache_sound("vr/phys/grab_metal3.wav");
	bi::precache_sound (qstr::vr_phys_grab_metal3_wav);
	// precache_sound("vr/phys/grab_stone1.wav");
	bi::precache_sound (qstr::vr_phys_grab_stone1_wav);
	// precache_sound("vr/phys/grab_stone2.wav");
	bi::precache_sound (qstr::vr_phys_grab_stone2_wav);
	// precache_sound("vr/phys/grab_stone3.wav");
	bi::precache_sound (qstr::vr_phys_grab_stone3_wav);
	// precache_sound("vr/phys/flesh_m1.wav");
	bi::precache_sound (qstr::vr_phys_flesh_m1_wav);
	// precache_sound("vr/phys/flesh_m2.wav");
	bi::precache_sound (qstr::vr_phys_flesh_m2_wav);
	// precache_sound("vr/phys/flesh_m3.wav");
	bi::precache_sound (qstr::vr_phys_flesh_m3_wav);
	// precache_sound("vr/phys/flesh_m4.wav");
	bi::precache_sound (qstr::vr_phys_flesh_m4_wav);
	// precache_model("progs/v_ksword.mdl");
	bi::precache_model (qstr::progs_v_ksword_mdl);
	// precache_model("progs/v_hksword.mdl");
	bi::precache_model (qstr::progs_v_hksword_mdl);
	// precache_model("progs/v_dagger.mdl"); // (the dagger: a kind of the knight's sword, VR_SWORDKIND_DAGGER)
	bi::precache_model (qstr::progs_v_dagger_mdl);
	// precache_model("progs/v_spear.mdl"); // (the spear: a kind of the knight's sword, VR_SWORDKIND_SPEAR)
	bi::precache_model (qstr::progs_v_spear_mdl);
	// VR_Chainsaw_Precache(); // VR: the ogres' chainsaw (vr_chainsaw.qc)
	qc::VR_Chainsaw_Precache ();
	// VR_Crowbar_Precache(); // VR: the crowbar (vr_crowbar.qc)
	qc::VR_Crowbar_Precache ();
	// VR_Toolgun_Precache(); // VR: the toolgun (vr_toolgun.qc)
	qc::VR_Toolgun_Precache ();
	// VR_NailPistol_Precache(); // VR: the nail pistol (vr_nailpistol.qc)
	qc::VR_NailPistol_Precache ();
	// VR_FlareGun_Precache(); // VR: the flare gun (vr_flaregun.qc)
	qc::VR_FlareGun_Precache ();
	// VR_Revolver_Precache(); // VR: the heavy revolver (vr_revolver.qc)
	qc::VR_Revolver_Precache ();
	// VR_MG3_Weapons_Precache(); // VR: Dawn of the Machine's weapons, when its data is there (vr_mg3_weapons.qc)
	qc::VR_MG3_Weapons_Precache ();
	// VR_EnemyGuns_Precache(); // VR: the grunts' shotguns and the enforcers' laser rifles (vr_enemyguns.qc)
	qc::VR_EnemyGuns_Precache ();
	// VR_Debris_Precache(); // VR: rocks and bricks lying about (vr_debris.qc)
	qc::VR_Debris_Precache ();
	// VR_Bayonet_Precache(); // VR: the bayonet (vr_bayonet.qc: a prop on its own; the shotguns' attachment)
	qc::VR_Bayonet_Precache ();
	// VR_SmallGib_Precache(); // VR: small gibs' squishes (vr_smallgibs.qc)
	qc::VR_SmallGib_Precache ();
	// VR_Crates_Precache(); // VR: wooden crates (vr_crates.qc)
	qc::VR_Crates_Precache ();
	// VR_Reload_Precache(); // VR: immersive reloading's shells and sounds (vr_reload.qc)
	qc::VR_Reload_Precache ();
	// VR_AGR_Precache(); // VR: armed humanoid replacements' bodies and weapons, when on (vr_armedrepl.qc)
	qc::VR_AGR_Precache ();
	// VR_AGR_PrecacheArmour(); // VR: the armed kinds' armour debris models and break sounds (vr_armedrepl.qc)
	qc::VR_AGR_PrecacheArmour ();
	// VR_PP_Precache(); // VR: and the player's (vr_playerplates.qc)
	qc::VR_PP_Precache ();
	// };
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
	float t0, t1;
	// elitereload (2026-12-05): the skill global as StartFrame sets it, now before the map's entities spawn. StartFrame
	// runs only after them, so every spawn function read 0 (Easy): no Hard/Nightmare elite roll, no skill alternative ammo,
	// Easy's bayonet chance, whatever the skill (ROUND26 "elitereload").
	G->skill = qbi::cvar_hget (G->cvarh_skill);
	// VR_Pack_Refresh(); // (what the files on disk make available: the precaches below and every spawn function read it)
	qc::VR_Pack_Refresh ();
	// vr_save_campaign = cvar_hget(cvarh_vr_campaign);
	G->vr_save_campaign = qbi::cvar_hget (G->cvarh_vr_campaign);
	// vr_save_packmask = 1 + VR_Pack_Hipnotic() + 2 * VR_Pack_Rogue();
	t0 = 1.0f + qc::VR_Pack_Hipnotic ();
	t1 = 2.0f * qc::VR_Pack_Rogue ();
	G->vr_save_packmask = t0 + t1;
	// lastspawn = world;
	G->lastspawn = G->world;
	// self.health = 0;
	game::self ().set (&qfields::health, 0.0f);
	// vr_fire_spots = 0; // QVR: the map's flames, as they spawn (vr_walltorch.qc)
	G->vr_fire_spots = 0.0f;
	// cvar_set("vr_recording_clean_map", "0"); // QVR: recording mode is the map's own (info_vr_trailer sets it: vr_trailer.qc)
	bi::cvar_set (qstr::vr_recording_clean_map, qstr::n0);
	// if(mapname == "vrtutorial")
	if (QCPP_SEQ (G->mapname, qstr::vrtutorial))
	{
		// cvar_set("vr_tutorial_started", "1"); // QVR: the tutorial started once: VR starts in the hub from now on
		bi::cvar_set (qstr::vr_tutorial_started, qstr::n1);
	}
	// BotInit();
	qc::BotInit ();
	// InitBodyQue();
	qc::InitBodyQue ();
	// InitBulletHoles();
	qc::InitBulletHoles ();
	// if(self.model == "maps/e1m8.bsp")
	if (QCPP_SEQ (E (G->self)->model, qstr::maps_e1m8_bsp))
	{
		// cvar_set("sv_gravity", "100");
		bi::cvar_set (qstr::sv_gravity, qstr::n100);
		// else
		// cvar_set("sv_gravity", "800");
	}
	else
	{
		bi::cvar_set (qstr::sv_gravity, qstr::n800);
		// fog_global_density = world.ideal_yaw;
	}
	G->fog_global_density = E (G->world)->ideal_yaw;
	// fog_global_color  = world.view_ofs;
	G->fog_global_color = E (G->world)->view_ofs;
	// W_Precache();   // get weapon precaches
	qc::W_Precache ();
	// RunePrecache(); // precache the runes
	qc::RunePrecache ();
	// precache_sound("demon/dland2.wav");        // landing thud
	bi::precache_sound (qstr::demon_dland2_wav);
	// precache_sound("zombie/z_hit.wav");        // QVR: a ragdoll smashed into a wall or the floor (VR_RagSmash)
	bi::precache_sound (qstr::zombie_z_hit_wav);
	// precache_sound("misc/h2ohit1.wav");        // landing splash
	bi::precache_sound (qstr::misc_h2ohit1_wav);
	// VR_World_Precache(); // VR: Quake VR's own sounds and models every map has (below)
	qc::VR_World_Precache ();
	// precache_sound("items/itembk2.wav");        // item respawn sound
	bi::precache_sound (qstr::items_itembk2_wav);
	// precache_sound("player/plyrjmp8.wav");        // player jump
	bi::precache_sound (qstr::player_plyrjmp8_wav);
	// precache_sound("player/land.wav");            // player landing
	bi::precache_sound (qstr::player_land_wav);
	// precache_sound("player/land2.wav");        // player hurt landing
	bi::precache_sound (qstr::player_land2_wav);
	// precache_sound("player/drown1.wav");        // drowning pain
	bi::precache_sound (qstr::player_drown1_wav);
	// precache_sound("player/drown2.wav");        // drowning pain
	bi::precache_sound (qstr::player_drown2_wav);
	// precache_sound("player/gasp1.wav");        // gasping for air
	bi::precache_sound (qstr::player_gasp1_wav);
	// precache_sound("player/gasp2.wav");        // taking breath
	bi::precache_sound (qstr::player_gasp2_wav);
	// precache_sound("player/h2odeath.wav");        // drowning death
	bi::precache_sound (qstr::player_h2odeath_wav);
	// precache_sound("misc/talk.wav");            // talk
	bi::precache_sound (qstr::misc_talk_wav);
	// precache_sound("player/teledth1.wav");        // telefrag
	bi::precache_sound (qstr::player_teledth1_wav);
	// precache_sound("misc/r_tele1.wav");        // teleport sounds
	bi::precache_sound (qstr::misc_r_tele1_wav);
	// precache_sound("misc/r_tele2.wav");
	bi::precache_sound (qstr::misc_r_tele2_wav);
	// precache_sound("misc/r_tele3.wav");
	bi::precache_sound (qstr::misc_r_tele3_wav);
	// precache_sound("misc/r_tele4.wav");
	bi::precache_sound (qstr::misc_r_tele4_wav);
	// precache_sound("misc/r_tele5.wav");
	bi::precache_sound (qstr::misc_r_tele5_wav);
	// precache_sound("weapons/lock4.wav");        // ammo pick up
	bi::precache_sound (qstr::weapons_lock4_wav);
	// precache_sound("weapons/pkup.wav");        // weapon up
	bi::precache_sound (qstr::weapons_pkup_wav);
	// precache_sound("items/armor1.wav");        // armor up
	bi::precache_sound (qstr::items_armor1_wav);
	// precache_sound("weapons/lhit.wav");        //lightning
	bi::precache_sound (qstr::weapons_lhit_wav);
	// precache_sound("weapons/lstart.wav");        //lightning start
	bi::precache_sound (qstr::weapons_lstart_wav);
	// precache_sound("items/damage3.wav");
	bi::precache_sound (qstr::items_damage3_wav);
	// precache_sound("misc/secret.wav");
	bi::precache_sound (qstr::misc_secret_wav);
	// if(VR_GameUtil_EnableHoneyExtensions())
	t0 = qc::VR_GameUtil_EnableHoneyExtensions () != 0.0f;
	if (QI (t0))
	{
		// precache_sound("honey/ting1.wav");
		bi::precache_sound (qstr::honey_ting1_wav);
		// precache_sound("honey/ting2.wav");
		bi::precache_sound (qstr::honey_ting2_wav);
		// precache_sound("honey/ting3.wav");
		bi::precache_sound (qstr::honey_ting3_wav);
		// precache_sound("honey/ting4.wav");
		bi::precache_sound (qstr::honey_ting4_wav);
	}
	// precache_sound("buttons/switch02.wav");
	bi::precache_sound (qstr::buttons_switch02_wav);
	// precache_sound("misc/power.wav");            //lightning for boss
	bi::precache_sound (qstr::misc_power_wav);
	// precache_sound("player/gib.wav");            // player gib sound
	bi::precache_sound (qstr::player_gib_wav);
	// precache_sound("player/udeath.wav");        // player gib sound
	bi::precache_sound (qstr::player_udeath_wav);
	// precache_sound("player/tornoff2.wav");        // gib sound
	bi::precache_sound (qstr::player_tornoff2_wav);
	// precache_sound("player/pain1.wav");
	bi::precache_sound (qstr::player_pain1_wav);
	// precache_sound("player/pain2.wav");
	bi::precache_sound (qstr::player_pain2_wav);
	// precache_sound("player/pain3.wav");
	bi::precache_sound (qstr::player_pain3_wav);
	// precache_sound("player/pain4.wav");
	bi::precache_sound (qstr::player_pain4_wav);
	// precache_sound("player/pain5.wav");
	bi::precache_sound (qstr::player_pain5_wav);
	// precache_sound("player/pain6.wav");
	bi::precache_sound (qstr::player_pain6_wav);
	// precache_sound("player/death1.wav");
	bi::precache_sound (qstr::player_death1_wav);
	// precache_sound("player/death2.wav");
	bi::precache_sound (qstr::player_death2_wav);
	// precache_sound("player/death3.wav");
	bi::precache_sound (qstr::player_death3_wav);
	// precache_sound("player/death4.wav");
	bi::precache_sound (qstr::player_death4_wav);
	// precache_sound("player/death5.wav");
	bi::precache_sound (qstr::player_death5_wav);
	// precache_sound("weapons/ax1.wav");            // ax swoosh
	bi::precache_sound (qstr::weapons_ax1_wav);
	// precache_sound("player/axhit1.wav");        // ax hit meat
	bi::precache_sound (qstr::player_axhit1_wav);
	// precache_sound("vr/blade_flesh_in.wav");    // a blade going into flesh, the grapple's hook too
	bi::precache_sound (qstr::vr_blade_flesh_in_wav);
	// precache_sound("vr/blade_flesh_out.wav");   // and pulled out of it
	bi::precache_sound (qstr::vr_blade_flesh_out_wav);
	// precache_sound(QVR_SOUND_AXHIT_VOICE);      // ... a player hit by one, his grunt (his voice: vr_voice)
	bi::precache_sound (Str (G->QVR_SOUND_AXHIT_VOICE_));
	// precache_sound("player/axhit2.wav");        // ax hit world
	bi::precache_sound (qstr::player_axhit2_wav);
	// precache_sound("player/h2ojump.wav");        // player jumping into water
	bi::precache_sound (qstr::player_h2ojump_wav);
	// precache_sound("player/slimbrn2.wav");        // player enter slime
	bi::precache_sound (qstr::player_slimbrn2_wav);
	// precache_sound("player/inh2o.wav");        // player enter water
	bi::precache_sound (qstr::player_inh2o_wav);
	// precache_sound("player/inlava.wav");        // player enter lava
	bi::precache_sound (qstr::player_inlava_wav);
	// precache_sound("misc/outwater.wav");        // leaving water sound
	bi::precache_sound (qstr::misc_outwater_wav);
	// precache_sound("player/lburn1.wav");        // lava burn
	bi::precache_sound (qstr::player_lburn1_wav);
	// precache_sound("player/lburn2.wav");        // lava burn
	bi::precache_sound (qstr::player_lburn2_wav);
	// precache_sound("misc/water1.wav");            // swimming
	bi::precache_sound (qstr::misc_water1_wav);
	// precache_sound("misc/water2.wav");            // swimming
	bi::precache_sound (qstr::misc_water2_wav);
	// precache_sound("misc/flys.wav");
	bi::precache_sound (qstr::misc_flys_wav);
	// precache_sound("misc/null.wav"); // QVR: stops the flies (VR_Head_StopFlies), a fire's crackle (VR_Burn_Crackle)
	bi::precache_sound (qstr::misc_null_wav);
	// precache_sound("ambience/fire1.wav"); // QVR: a burning body's crackle (VR_Burn_Crackle; the wall torches' loop)
	bi::precache_sound (qstr::ambience_fire1_wav);
	// precache_sound("misc/shortexp.wav");
	bi::precache_sound (qstr::misc_shortexp_wav);
	// precache_sound("misc/longexpl.wav");
	bi::precache_sound (qstr::misc_longexpl_wav);
	// precache_sound("misc/foot1.wav");
	bi::precache_sound (qstr::misc_foot1_wav);
	// precache_sound("misc/foot2.wav");
	bi::precache_sound (qstr::misc_foot2_wav);
	// precache_sound("misc/foot3.wav");
	bi::precache_sound (qstr::misc_foot3_wav);
	// precache_sound("misc/foot4.wav");
	bi::precache_sound (qstr::misc_foot4_wav);
	// precache_sound("misc/foot5.wav");
	bi::precache_sound (qstr::misc_foot5_wav);
	// precache_sound("misc/foot6.wav");
	bi::precache_sound (qstr::misc_foot6_wav);
	// precache_sound("misc/foot7.wav");
	bi::precache_sound (qstr::misc_foot7_wav);
	// precache_model("progs/player.mdl");
	bi::precache_model (qstr::progs_player_mdl);
	// VR_DeathDoll_Precache(); // (the avatar's own ragdolls, each build's: vr_deathdoll.qc)
	qc::VR_DeathDoll_Precache ();
	// precache_model("progs/eyes.mdl");
	bi::precache_model (qstr::progs_eyes_mdl);
	// precache_model("progs/h_player.mdl");
	bi::precache_model (qstr::progs_h_player_mdl);
	// precache_model("progs/gib1.mdl");
	bi::precache_model (qstr::progs_gib1_mdl);
	// precache_model("progs/gib2.mdl");
	bi::precache_model (qstr::progs_gib2_mdl);
	// precache_model("progs/gib3.mdl");
	bi::precache_model (qstr::progs_gib3_mdl);
	// precache_model("progs/s_bubble.spr");    // drowning bubbles
	bi::precache_model (qstr::progs_s_bubble_spr);
	// precache_model("progs/s_explod.spr");    // sprite explosion
	bi::precache_model (qstr::progs_s_explod_spr);
	// precache_model("progs/v_axe.mdl");
	bi::precache_model (qstr::progs_v_axe_mdl);
	// precache_model("progs/v_shot.mdl");
	bi::precache_model (qstr::progs_v_shot_mdl);
	// precache_model("progs/v_nail.mdl");
	bi::precache_model (qstr::progs_v_nail_mdl);
	// precache_model("progs/v_rock.mdl");
	bi::precache_model (qstr::progs_v_rock_mdl);
	// precache_model("progs/v_shot2.mdl");
	bi::precache_model (qstr::progs_v_shot2_mdl);
	// precache_model("progs/v_nail2.mdl");
	bi::precache_model (qstr::progs_v_nail2_mdl);
	// precache_model("progs/v_rock2.mdl");
	bi::precache_model (qstr::progs_v_rock2_mdl);
	// precache_model("progs/v_laserg.mdl");
	bi::precache_model (qstr::progs_v_laserg_mdl);
	// precache_model("progs/v_hammer.mdl");
	bi::precache_model (qstr::progs_v_hammer_mdl);
	// precache_model("progs/v_prox.mdl");
	bi::precache_model (qstr::progs_v_prox_mdl);
	// precache_model("progs/proxbomb.mdl");
	bi::precache_model (qstr::progs_proxbomb_mdl);
	// precache_model("progs/bolt.mdl");        // for lightning gun
	bi::precache_model (qstr::progs_bolt_mdl);
	// precache_model("progs/bolt2.mdl");        // for lightning gun
	bi::precache_model (qstr::progs_bolt2_mdl);
	// precache_model("progs/bolt3.mdl");        // for boss shock
	bi::precache_model (qstr::progs_bolt3_mdl);
	// precache_model("progs/lavaball.mdl");    // for testing
	bi::precache_model (qstr::progs_lavaball_mdl);
	// precache_model("progs/lasrspik.mdl");
	bi::precache_model (qstr::progs_lasrspik_mdl);
	// precache_model("progs/missile.mdl");
	bi::precache_model (qstr::progs_missile_mdl);
	// precache_model("progs/grenade.mdl");
	bi::precache_model (qstr::progs_grenade_mdl);
	// precache_model("progs/spike.mdl");
	bi::precache_model (qstr::progs_spike_mdl);
	// precache_model("progs/s_spike.mdl");
	bi::precache_model (qstr::progs_s_spike_mdl);
	// precache_model("progs/backpack.mdl");
	bi::precache_model (qstr::progs_backpack_mdl);
	// precache_model("progs/zom_gib.mdl");
	bi::precache_model (qstr::progs_zom_gib_mdl);
	// precache_model("progs/v_light.mdl");
	bi::precache_model (qstr::progs_v_light_mdl);
	// precache_model("progs/hand.mdl");
	bi::precache_model (qstr::progs_hand_mdl);
	// precache_model("progs/wpnbutton.mdl");
	bi::precache_model (qstr::progs_wpnbutton_mdl);
	// precache_sound("fisthit.wav");        // fist hit world
	bi::precache_sound (qstr::fisthit_wav);
	// precache_sound("gunclick.wav");       // out of ammo
	bi::precache_sound (qstr::gunclick_wav);
	// precache_sound("forcegrab.wav");      // force grab
	bi::precache_sound (qstr::forcegrab_wav);
	// precache_sound("reload1.wav");        // reload
	bi::precache_sound (qstr::reload1_wav);
	// precache_sound("enforcer/enfstop.wav");    // shield impact
	bi::precache_sound (qstr::enforcer_enfstop_wav);
	// precache_sound("items/damage2.wav");
	bi::precache_sound (qstr::items_damage2_wav);
	// precache_model("progs/v_lava.mdl");
	bi::precache_model (qstr::progs_v_lava_mdl);
	// precache_model("progs/v_lava2.mdl");
	bi::precache_model (qstr::progs_v_lava2_mdl);
	// precache_model("progs/v_multi.mdl");
	bi::precache_model (qstr::progs_v_multi_mdl);
	// precache_model("progs/v_multi2.mdl");
	bi::precache_model (qstr::progs_v_multi2_mdl);
	// precache_model("progs/v_light_plasma.mdl");
	bi::precache_model (qstr::progs_v_light_plasma_mdl);
	// precache_model("progs/mervup.mdl");
	bi::precache_model (qstr::progs_mervup_mdl);
	// precache_model("progs/hook.mdl");
	bi::precache_model (qstr::progs_hook_mdl);
	// precache_model("progs/v_grpple.mdl");
	bi::precache_model (qstr::progs_v_grpple_mdl);
	// if(vr_have_plasma)
	if (G->vr_have_plasma != 0.0f)
	{
		// precache_sound("plasma/explode.wav");
		bi::precache_sound (qstr::plasma_explode_wav);
		// precache_sound("plasma/flight.wav");
		bi::precache_sound (qstr::plasma_flight_wav);
		// precache_sound("plasma/fire.wav");
		bi::precache_sound (qstr::plasma_fire_wav);
		// precache_model("progs/plasma.mdl");
		bi::precache_model (qstr::progs_plasma_mdl);
	}
	// if(vr_have_shield)
	if (G->vr_have_shield != 0.0f)
	{
		// precache_sound("shield/hit.wav");
		bi::precache_sound (qstr::shield_hit_wav);
		// precache_model("progs/shield.mdl");
		bi::precache_model (qstr::progs_shield_mdl);
		// precache_model("progs/p_shield.mdl");
		bi::precache_model (qstr::progs_p_shield_mdl);
	}
	// if(vr_have_belt) { precache_sound("belt/use.wav"); }
	if (G->vr_have_belt != 0.0f)
	{
		bi::precache_sound (qstr::belt_use_wav);
	}
	// if(vr_have_multirockets)
	if (G->vr_have_multirockets != 0.0f)
	{
		// precache_model("progs/rockup.mdl");
		bi::precache_model (qstr::progs_rockup_mdl);
		// precache_model("progs/rockup_d.mdl");
		bi::precache_model (qstr::progs_rockup_d_mdl);
	}
	// if(vr_have_lava) { precache_model("progs/lspike.mdl"); }
	if (G->vr_have_lava != 0.0f)
	{
		bi::precache_model (qstr::progs_lspike_mdl);
	}
	// lightstyle(0, "m");
	bi::lightstyle (0.0f, qstr::m);
	// lightstyle(1, "mmnmmommommnonmmonqnmmo");
	bi::lightstyle (1.0f, qstr::mmnmmommommnonmmonqnmmo);
	// lightstyle(2, "abcdefghijklmnopqrstuvwxyzyxwvutsrqponmlkjihgfedcba");
	bi::lightstyle (2.0f, qstr::abcdefghijklmnopqrstuvwxyzyxwvutsrqponml);
	// lightstyle(3, "mmmmmaaaaammmmmaaaaaabcdefgabcdefg");
	bi::lightstyle (3.0f, qstr::mmmmmaaaaammmmmaaaaaabcdefgabcdefg);
	// lightstyle(4, "mamamamamama");
	bi::lightstyle (4.0f, qstr::mamamamamama);
	// lightstyle(5,"jklmnopqrstuvwxyzyxwvutsrqponmlkj");
	bi::lightstyle (5.0f, qstr::jklmnopqrstuvwxyzyxwvutsrqponmlkj);
	// lightstyle(6, "nmonqnmomnmomomno");
	bi::lightstyle (6.0f, qstr::nmonqnmomnmomomno);
	// lightstyle(7, "mmmaaaabcdefgmmmmaaaammmaamm");
	bi::lightstyle (7.0f, qstr::mmmaaaabcdefgmmmmaaaammmaamm);
	// lightstyle(8, "mmmaaammmaaammmabcdefaaaammmmabcdefmmmaaaa");
	bi::lightstyle (8.0f, qstr::mmmaaammmaaammmabcdefaaaammmmabcdefmmmaa);
	// lightstyle(9, "aaaaaaaazzzzzzzz");
	bi::lightstyle (9.0f, qstr::aaaaaaaazzzzzzzz);
	// lightstyle(10, "mmamammmmammamamaaamammma");
	bi::lightstyle (10.0f, qstr::mmamammmmammamamaaamammma);
	// lightstyle(11, "abcdefghijklmnopqrrqponmlkjihgfedcba");
	bi::lightstyle (11.0f, qstr::abcdefghijklmnopqrrqponmlkjihgfedcba);
	// lightstyle(63, "a");
	bi::lightstyle (63.0f, qstr::a);
	// StopEarthQuake();
	qc::StopEarthQuake ();
	// footsteps = 1;
	G->footsteps = 1.0f;
	// AD_WorldSpawn(); // AD support: AD's world setup in an AD map (vr_ad_bridge.qc)
	qc::AD_WorldSpawn (game::self ());
	// CU_WorldSpawn(); // Copper's world setup in a Copper map (vr_copper_bridge.qc)
	qc::CU_WorldSpawn (game::self ());
	// VR_ARENA_WorldSpawn(); // QVR: Survival Arena's wave director (vr_arena.qc; nothing runs unless the map is an arena map or vr_arena is set)
	qc::VR_ARENA_WorldSpawn ();
	// };
}

// world.qc:604
void StartFrame ()
{
	QVR_TRACY_SCOPE (tracyZone, "game: StartFrame");
	QCPP_VM ();
	const FnFrame frame (fnum::StartFrame);
	// BotFrame();
	qc::BotFrame ();
	// teamplay = cvar_hget(cvarh_teamplay);
	F (OFS_PARM0) = G->cvarh_teamplay;
	QCPP_BUILTIN (339919, 1, 241); // cvar_hget
	G->teamplay = F (OFS_RETURN);
	// skill = cvar_hget(cvarh_skill);
	F (OFS_PARM0) = G->cvarh_skill;
	QCPP_BUILTIN (339922, 1, 241); // cvar_hget
	G->skill = F (OFS_RETURN);
	// VR_CVars_Frame();
	qc::VR_CVars_Frame ();
	// VR_Stealth_Frame(); // QVR: the stealth AI switched off: the monsters back to Quake's AI (vr_stealth.qc)
	qc::VR_Stealth_Frame ();
	// VR_MeleeArc_ShowFrame(); // QVR: Show Melee Arcs: the arcs and reaches the engine draws (fight.qc)
	qc::VR_MeleeArc_ShowFrame ();
	// VR_DV_Frame(); // QVR: Show Disarm Volumes: the armed humanoids' disarm volumes the engine draws (vr_disarmviz.qc)
	qc::VR_DV_Frame ();
	// VR_AimCone_ShowFrame(); // QVR: Show Aim Cones: the ranged monsters' cones the engine draws (vr_aimcone.qc)
	qc::VR_AimCone_ShowFrame ();
	// VR_Tutorial_Frame(); // QVR: Debug's Go to a Lesson (vrtutorial only: vr_tutorial.qc)
	qc::VR_Tutorial_Frame ();
	// VR_Trailer_Frame(); // QVR: the trailer scene's reset and log (vrtrailer only: vr_trailer.qc)
	qc::VR_Trailer_Frame ();
	qc::VR_Buttons_ChoiceFrame (); // the hub's chosen campaign's button held in (buttons.cpp)
	// MG_WorldFrame();
	qc::MG_WorldFrame ();
	// VR_AGR_Frame(); // QVR: armed humanoid replacements' loadouts, once a player is in (vr_armedrepl.qc)
	qc::VR_AGR_Frame ();
	// VR_ARENA_Frame(); // QVR: Survival Arena: the players down to their fists, once its clients are in (vr_arena.qc)
	qc::VR_ARENA_Frame ();
	// VR_GoreTrim_Frame(); // QVR: settled gibs, heads and limbs past Most Settled Gore, the farthest first (vr_dmloose.qc, qtune)
	qc::VR_GoreTrim_Frame ();
	// VR_DMLoose_Frame(); // QVR: deathmatch's loose gibs and dropped weapons capped, the oldest first (vr_dmloose.qc, B13b)
	qc::VR_DMLoose_Frame ();
	// MGH_PowerupFrame();
	qc::MGH_PowerupFrame ();
	// MG3_Frame();
	qc::MG3_Frame ();
	// AD_Frame(); // AD support: AD's frame in an AD map (vr_ad_bridge.qc)
	qc::AD_Frame ();
	// CU_Frame(); // Copper's frame in a Copper map (vr_copper_bridge.qc)
	qc::CU_Frame ();
	// VR_FuelTank_Frame(); // AD support: the fuelled guns lying about have their tanks (vr_ad_enemyguns.qc)
	qc::VR_FuelTank_Frame ();
	// VR_FlailHead_Frame(); // AD support: the flails lying about have their heads (vr_ad_melee.qc)
	qc::VR_FlailHead_Frame ();
	// VR_Quoth_Frame(); // Quoth support: an entity's second name (targetname2) made, once a map (vr_quoth.qc)
	qc::VR_Quoth_Frame ();
	// VR_MG3_Weapons_Frame(); // the Super Axe's glow and chain (vr_mg3_weapons.qc)
	qc::VR_MG3_Weapons_Frame ();
	// VR_DeadAnim_TestFrame(); // VR: vr_deadanim_test (vr_deadanim.qc)
	qc::VR_DeadAnim_TestFrame ();
	// VR_DeadAnim_Frame(); // VR: dead monsters animating again, logged (vr_debug_deadanim, vr_deadanim.qc)
	qc::VR_DeadAnim_Frame ();
	// VR_Liquids_Frame(); // VR: monsters in slime and lava burn (vr_liquids.qc)
	qc::VR_Liquids_Frame ();
	// VR_Buzzsaw_Frame(); // QVR: Rogue's buzzsaws cut the ragdolls in their blades (rogue_buzzsaw.qc)
	qc::VR_Buzzsaw_Frame ();
	// VR_Wounds_Frame(); // VR: wet up to where the liquid comes (vr_wounds.qc)
	qc::VR_Wounds_Frame ();
	// VR_Crates_Frame(); // VR: at a new map's first frame, its crates (vr_crates.qc; before the rocks and bricks: they keep clear)
	qc::VR_Crates_Frame ();
	// VR_Debris_Frame(); // VR: at a new map's first frame, its rocks and bricks (vr_debris.qc)
	qc::VR_Debris_Frame ();
	// VR_Reload_PropsFrame(); // VR: guns lying about load as held ones do (vr_reload.qc)
	qc::VR_Reload_PropsFrame ();
	// VR_KdTrig_Frame(); // VR: the situational knockdowns' tests (vr_kdtrig_test; vr_kdtrig.qc)
	qc::VR_KdTrig_Frame ();
	// VR_Guard_Frame(); // VR: monsters guard their heads from a hand swung at them (vr_ragdoll_active_guard, vr_hitreact.qc)
	qc::VR_Guard_Frame ();
	// VR_Burn_MapFrame(); // VR: visible mapper flames burn tracked hands/body (vr_burning.qc)
	qc::VR_Burn_MapFrame ();
	// VR_Burn_NailFrame(); // VR: nails through a torch's flame become lava nails (vr_burning.qc)
	qc::VR_Burn_NailFrame ();
	// VR_Burn_LavaFrame(); // VR: wood in lava catches fire (vr_burning.qc)
	qc::VR_Burn_LavaFrame ();
	// VR_Burn_MapBodiesFrame(); // VR: monsters and bodies touching the map's flames catch fire (vr_burning.qc)
	qc::VR_Burn_MapBodiesFrame ();
	// VR_Burn_LavaNailsWater(); // VR: lava nails going into water are put out (vr_burning.qc)
	qc::VR_Burn_LavaNailsWater ();
	// VR_Grapple_WorldFrame(); // VR: the grappling hooks whose guns lie about (vr_grapple.qc)
	qc::VR_Grapple_WorldFrame ();
	// VR_Throw_SelfFrame(); // VR: things you threw hurt you once vr_throw_self_grace is over (vr_carry.qc)
	qc::VR_Throw_SelfFrame ();
	// VR_Decap_DebugFrame(); // VR: Debug > Show Hit Zones (vr_decap.qc; hitzones: was only in the tests' frame, never shipped)
	qc::VR_Decap_DebugFrame ();
#ifdef QVR_TESTS
	// VR_TestsFrame(); // the tests' frames, once each (vr_testutil.qc)
	qc::VR_TestsFrame ();
#endif
	// framecount = framecount + 1;
	G->framecount = G->framecount + 1.0f;
	// };
}

// world.qc:663
void bodyque ()
{
	const FnFrame frame (fnum::bodyque);
	// };
}

// world.qc:668
void InitBodyQue ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::InitBodyQue);
	int t0;
	// bodyque_head = spawn();
	G->bodyque_head = Ent (bi::spawn ().ofs ());
	// bodyque_head.classname = "bodyque";
	G->bodyque_head.set (&qfields::classname, qstr::bodyque);
	// bodyque_head.owner = spawn();
	bi::spawn ();
	G->bodyque_head.set (&qfields::owner, Ent (I (OFS_RETURN)));
	// bodyque_head.owner.classname = "bodyque";
	Ent (E (G->bodyque_head)->owner).set (&qfields::classname, qstr::bodyque);
	// bodyque_head.owner.owner = spawn();
	t0 = E (G->bodyque_head)->owner.ofs ();
	Ent (t0).set (&qfields::owner, bi::spawn ());
	// bodyque_head.owner.owner.classname = "bodyque";
	Ent (E (E (G->bodyque_head)->owner)->owner).set (&qfields::classname, qstr::bodyque);
	// bodyque_head.owner.owner.owner = spawn();
	t0 = E (E (G->bodyque_head)->owner)->owner.ofs ();
	Ent (t0).set (&qfields::owner, bi::spawn ());
	// bodyque_head.owner.owner.owner.classname = "bodyque";
	Ent (E (E (E (G->bodyque_head)->owner)->owner)->owner).set (&qfields::classname, qstr::bodyque);
	// bodyque_head.owner.owner.owner.owner = bodyque_head;
	Ent (E (E (E (G->bodyque_head)->owner)->owner)->owner).set (&qfields::owner, G->bodyque_head);
	// };
}

// world.qc:684
void CopyToBodyQue (Ent ent)
{
	QCPP_VM ();
	const FnFrame frame (fnum::CopyToBodyQue);
	// bodyque_head.skin = ent.skin;
	G->bodyque_head.set (&qfields::skin, E (ent)->skin);
	// bodyque_head.angles = ent.angles;
	G->bodyque_head.set (&qfields::angles, E (ent)->angles);
	// bodyque_head.model = ent.model;
	G->bodyque_head.set (&qfields::model, E (ent)->model);
	// bodyque_head.modelindex = ent.modelindex;
	G->bodyque_head.set (&qfields::modelindex, E (ent)->modelindex);
	// bodyque_head.frame = ent.frame;
	G->bodyque_head.set (&qfields::frame, E (ent)->frame);
	// bodyque_head.colormap = ent.colormap;
	G->bodyque_head.set (&qfields::colormap, E (ent)->colormap);
	// bodyque_head.movetype = ent.movetype;
	G->bodyque_head.set (&qfields::movetype, E (ent)->movetype);
	// bodyque_head.velocity = ent.velocity;
	G->bodyque_head.set (&qfields::velocity, E (ent)->velocity);
	// bodyque_head.flags = 0;
	G->bodyque_head.set (&qfields::flags, 0.0f);
	// bodyque_head.vr_pp_type = ent.vr_pp_type; // VR: his plates as he lay dead, the body's own (vr_deathdoll.qc's too)
	G->bodyque_head.set (&qfields::vr_pp_type, E (ent)->vr_pp_type);
	// bodyque_head.vr_pp_mask = ent.vr_pp_mask;
	G->bodyque_head.set (&qfields::vr_pp_mask, E (ent)->vr_pp_mask);
	// setorigin(bodyque_head, ent.origin);
	bi::setorigin (G->bodyque_head, E (ent)->origin);
	// setsize(bodyque_head, ent.mins, ent.maxs);
	bi::setsize (G->bodyque_head, E (ent)->mins, E (ent)->maxs);
	// bodyque_head = bodyque_head.owner;
	G->bodyque_head = E (G->bodyque_head)->owner;
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void main_ ()
{
	float* const qg = qcvm->globals;
	qc::main_ ();
	QCPP_DONEG ();
}
void VR_World_Precache ()
{
	float* const qg = qcvm->globals;
	qc::VR_World_Precache ();
	QCPP_DONEG ();
}
void worldspawn ()
{
	float* const qg = qcvm->globals;
	qc::worldspawn ();
	QCPP_DONEG ();
}
void StartFrame ()
{
	float* const qg = qcvm->globals;
	qc::StartFrame ();
	QCPP_DONEG ();
}
void bodyque ()
{
	float* const qg = qcvm->globals;
	qc::bodyque ();
	QCPP_DONEG ();
}
void InitBodyQue ()
{
	float* const qg = qcvm->globals;
	qc::InitBodyQue ();
	QCPP_DONEG ();
}
void CopyToBodyQue ()
{
	float* const qg = qcvm->globals;
	qc::CopyToBodyQue (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
} // namespace qct
