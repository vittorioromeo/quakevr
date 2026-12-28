// ad_world.cpp -- the game code of QuakeC's ad/ad_world.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/ad.h"
#include "decls/ad_client.h"
#include "decls/ad_triggers.h"
#include "decls/frikbot.h"
#include "decls/vr_ad.h"
#include "gview/ad/ad_world.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace fld
{
constexpr int ad_moditems = 3188;
constexpr int ad_ckeyname1 = 3266;
constexpr int ad_ckeyname2 = 3267;
constexpr int ad_ckeyname3 = 3268;
constexpr int ad_ckeyname4 = 3269;
constexpr int ad_ckeyskin1 = 3270;
constexpr int ad_ckeyskin2 = 3271;
constexpr int ad_ckeyskin3 = 3272;
constexpr int ad_ckeyskin4 = 3273;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_main = 10314;
constexpr int ad_worldspawn = 10315;
constexpr int ad_StartFrame = 10316;
constexpr int ad_bodyque = 10317;
constexpr int ad_InitBodyQue = 10318;
constexpr int ad_CopyToBodyQue = 10319;
constexpr int ad_item_weapon = 10320;
constexpr int ad_misc_noisemaker = 10321;
constexpr int ad_noclass = 10322;
constexpr int ad_test_fodder = 10323;
constexpr int ad_test_goaway = 10324;
constexpr int ad_test_spawn = 10325;
constexpr int ad_test_teleport = 10326;
constexpr int ad_testplayerstart = 10327;
constexpr int ad_viewthing = 10328;
constexpr int ad_trigger_onlyregistered_touch = 10329;
constexpr int ad_trigger_onlyregistered = 10330;
constexpr int ad_dpcompiler_errors = 10331;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm advanced_engine_nl {67752}; // "Advanced Engine\n"
constexpr game::StrImm ambience_water1_wav {61128}; // "ambience/water1.wav"
constexpr game::StrImm ambience_wind2_wav {61129}; // "ambience/wind2.wav"
constexpr game::StrImm bodyque {57280}; // "bodyque"
constexpr game::StrImm cl_nocsqc {67098}; // "cl_nocsqc"
constexpr game::StrImm coop {56024}; // "coop"
constexpr game::StrImm default_cfg {67674}; // "default.cfg"
constexpr game::StrImm demon_dland2_wav {53818}; // "demon/dland2.wav"
constexpr game::StrImm developer {51092}; // "developer"
constexpr game::StrImm dp_gfx_fog {67740}; // "DP_GFX_FOG"
constexpr game::StrImm dp_qc_getsurface {67741}; // "DP_QC_GETSURFACE"
constexpr game::StrImm dp_qc_sprintf {67748}; // "DP_QC_SPRINTF"
constexpr game::StrImm dp_sv_pointparticles {67739}; // "DP_SV_POINTPARTICLES"
constexpr game::StrImm dp_sv_rotatingbmodel {67744}; // "DP_SV_ROTATINGBMODEL"
constexpr game::StrImm dp_te_particlerain {67742}; // "DP_TE_PARTICLERAIN"
constexpr game::StrImm dp_te_particlesnow {67743}; // "DP_TE_PARTICLESNOW"
constexpr game::StrImm effectinfo_txt {67758}; // "effectinfo.txt"
constexpr game::StrImm effectvanilla_txt {67756}; // "effectvanilla.txt"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm end1_bin {67675}; // "end1.bin"
constexpr game::StrImm end2_bin {67676}; // "end2.bin"
constexpr game::StrImm fitz_compatible_nl {67751}; // "Fitz Compatible\n"
constexpr game::StrImm frik_file {67746}; // "FRIK_FILE"
constexpr game::StrImm fte_ent_skin_contents {67745}; // "FTE_ENT_SKIN_CONTENTS"
constexpr game::StrImm fte_part_namespace_effectinfo {67757}; // "FTE_PART_NAMESPACE_EFFECTINFO"
constexpr game::StrImm fte_strings {67747}; // "FTE_STRINGS"
constexpr game::StrImm fte_sv_pointparticles {67286}; // "FTE_SV_POINTPARTICLES"
constexpr game::StrImm fte_weather_cfg {67759}; // "fte_weather.cfg"
constexpr game::StrImm function_started_nl {67670}; // "...... function started ...\n"
constexpr game::StrImm function_started_nl_2 {67734}; // "............ function started ...\n"
constexpr game::StrImm gfx_bigbox_lmp {67694}; // "gfx/bigbox.lmp"
constexpr game::StrImm gfx_box_bl_lmp {67708}; // "gfx/box_bl.lmp"
constexpr game::StrImm gfx_box_bm_lmp {67709}; // "gfx/box_bm.lmp"
constexpr game::StrImm gfx_box_br_lmp {67710}; // "gfx/box_br.lmp"
constexpr game::StrImm gfx_box_ml_lmp {67704}; // "gfx/box_ml.lmp"
constexpr game::StrImm gfx_box_mm2_lmp {67706}; // "gfx/box_mm2.lmp"
constexpr game::StrImm gfx_box_mm_lmp {67705}; // "gfx/box_mm.lmp"
constexpr game::StrImm gfx_box_mr_lmp {67707}; // "gfx/box_mr.lmp"
constexpr game::StrImm gfx_box_tl_lmp {67701}; // "gfx/box_tl.lmp"
constexpr game::StrImm gfx_box_tm_lmp {67702}; // "gfx/box_tm.lmp"
constexpr game::StrImm gfx_box_tr_lmp {67703}; // "gfx/box_tr.lmp"
constexpr game::StrImm gfx_colormap_lmp {67678}; // "gfx/colormap.lmp"
constexpr game::StrImm gfx_complete_lmp {67680}; // "gfx/complete.lmp"
constexpr game::StrImm gfx_conback_lmp {67685}; // "gfx/conback.lmp"
constexpr game::StrImm gfx_dim_drct_lmp {67696}; // "gfx/dim_drct.lmp"
constexpr game::StrImm gfx_dim_ipx_lmp {67697}; // "gfx/dim_ipx.lmp"
constexpr game::StrImm gfx_dim_modm_lmp {67695}; // "gfx/dim_modm.lmp"
constexpr game::StrImm gfx_dim_mult_lmp {67699}; // "gfx/dim_mult.lmp"
constexpr game::StrImm gfx_dim_tcp_lmp {67698}; // "gfx/dim_tcp.lmp"
constexpr game::StrImm gfx_finale_lmp {67684}; // "gfx/finale.lmp"
constexpr game::StrImm gfx_help0_lmp {67722}; // "gfx/help0.lmp"
constexpr game::StrImm gfx_help1_lmp {67723}; // "gfx/help1.lmp"
constexpr game::StrImm gfx_help2_lmp {67724}; // "gfx/help2.lmp"
constexpr game::StrImm gfx_help3_lmp {67725}; // "gfx/help3.lmp"
constexpr game::StrImm gfx_help4_lmp {67726}; // "gfx/help4.lmp"
constexpr game::StrImm gfx_help5_lmp {67727}; // "gfx/help5.lmp"
constexpr game::StrImm gfx_inter_lmp {67681}; // "gfx/inter.lmp"
constexpr game::StrImm gfx_loading_lmp {67729}; // "gfx/loading.lmp"
constexpr game::StrImm gfx_mainmenu_lmp {67700}; // "gfx/mainmenu.lmp"
constexpr game::StrImm gfx_menudot1_lmp {67687}; // "gfx/menudot1.lmp"
constexpr game::StrImm gfx_menudot2_lmp {67688}; // "gfx/menudot2.lmp"
constexpr game::StrImm gfx_menudot3_lmp {67689}; // "gfx/menudot3.lmp"
constexpr game::StrImm gfx_menudot4_lmp {67690}; // "gfx/menudot4.lmp"
constexpr game::StrImm gfx_menudot5_lmp {67691}; // "gfx/menudot5.lmp"
constexpr game::StrImm gfx_menudot6_lmp {67692}; // "gfx/menudot6.lmp"
constexpr game::StrImm gfx_menuplyr_lmp {67693}; // "gfx/menuplyr.lmp"
constexpr game::StrImm gfx_mp_menu_lmp {67715}; // "gfx/mp_menu.lmp"
constexpr game::StrImm gfx_netmen1_lmp {67716}; // "gfx/netmen1.lmp"
constexpr game::StrImm gfx_netmen2_lmp {67717}; // "gfx/netmen2.lmp"
constexpr game::StrImm gfx_netmen3_lmp {67718}; // "gfx/netmen3.lmp"
constexpr game::StrImm gfx_netmen4_lmp {67719}; // "gfx/netmen4.lmp"
constexpr game::StrImm gfx_netmen5_lmp {67720}; // "gfx/netmen5.lmp"
constexpr game::StrImm gfx_p_load_lmp {67731}; // "gfx/p_load.lmp"
constexpr game::StrImm gfx_p_multi_lmp {67733}; // "gfx/p_multi.lmp"
constexpr game::StrImm gfx_p_option_lmp {67730}; // "gfx/p_option.lmp"
constexpr game::StrImm gfx_p_save_lmp {67732}; // "gfx/p_save.lmp"
constexpr game::StrImm gfx_palette_lmp {67677}; // "gfx/palette.lmp"
constexpr game::StrImm gfx_pause_lmp {67728}; // "gfx/pause.lmp"
constexpr game::StrImm gfx_pop_lmp {67679}; // "gfx/pop.lmp"
constexpr game::StrImm gfx_qplaque_lmp {67686}; // "gfx/qplaque.lmp"
constexpr game::StrImm gfx_ranking_lmp {67682}; // "gfx/ranking.lmp"
constexpr game::StrImm gfx_sell_lmp {67721}; // "gfx/sell.lmp"
constexpr game::StrImm gfx_sp_menu_lmp {67711}; // "gfx/sp_menu.lmp"
constexpr game::StrImm gfx_ttl_cstm_lmp {67714}; // "gfx/ttl_cstm.lmp"
constexpr game::StrImm gfx_ttl_main_lmp {67713}; // "gfx/ttl_main.lmp"
constexpr game::StrImm gfx_ttl_sgl_lmp {67712}; // "gfx/ttl_sgl.lmp"
constexpr game::StrImm gfx_vidmodes_lmp {67683}; // "gfx/vidmodes.lmp"
constexpr game::StrImm gfx_wad {67672}; // "gfx.wad"
constexpr game::StrImm items_armor1_wav {53900}; // "items/armor1.wav"
constexpr game::StrImm maps_e1m8_bsp {61165}; // "maps/e1m8.bsp"
constexpr game::StrImm maps_start_bsp {53881}; // "maps/start.bsp"
constexpr game::StrImm max_particles {67755}; // "....... Max particles ("
constexpr game::StrImm misc_h2ohit1_wav {61168}; // "misc/h2ohit1.wav"
constexpr game::StrImm misc_menu1_wav {61125}; // "misc/menu1.wav"
constexpr game::StrImm misc_menu2_wav {61126}; // "misc/menu2.wav"
constexpr game::StrImm misc_menu3_wav {61127}; // "misc/menu3.wav"
constexpr game::StrImm misc_outwater_wav {56564}; // "misc/outwater.wav"
constexpr game::StrImm misc_power_wav {55499}; // "misc/power.wav"
constexpr game::StrImm misc_r_tele1_wav {56854}; // "misc/r_tele1.wav"
constexpr game::StrImm misc_r_tele2_wav {56855}; // "misc/r_tele2.wav"
constexpr game::StrImm misc_r_tele3_wav {56856}; // "misc/r_tele3.wav"
constexpr game::StrImm misc_r_tele4_wav {53948}; // "misc/r_tele4.wav"
constexpr game::StrImm misc_r_tele5_wav {56857}; // "misc/r_tele5.wav"
constexpr game::StrImm misc_water1_wav {56559}; // "misc/water1.wav"
constexpr game::StrImm misc_water2_wav {56560}; // "misc/water2.wav"
constexpr game::StrImm n1 {54853}; // "1"
constexpr game::StrImm nl {67750}; // "\n........ "
constexpr game::StrImm nl_2 {62831}; // ")\n"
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
constexpr game::StrImm player_slimbrn2_wav {56567}; // "player/slimbrn2.wav"
constexpr game::StrImm player_teledth1_wav {56800}; // "player/teledth1.wav"
constexpr game::StrImm player_tornoff2_wav {55763}; // "player/tornoff2.wav"
constexpr game::StrImm progs_bolt2_mdl {61176}; // "progs/bolt2.mdl"
constexpr game::StrImm progs_bolt3_mdl {61177}; // "progs/bolt3.mdl"
constexpr game::StrImm progs_bolt_mdl {55595}; // "progs/bolt.mdl"
constexpr game::StrImm progs_dat {67671}; // "progs.dat"
constexpr game::StrImm quake_rc {67673}; // "quake.rc"
constexpr game::StrImm registered {51097}; // "registered"
constexpr game::StrImm scratch1 {51103}; // "scratch1"
constexpr game::StrImm setup_light_style_array_nl {67761}; // "....... Setup Light style array\n"
constexpr game::StrImm setup_map_var_bitflag_array_nl {67763}; // "....... Setup Map Var bitflag array\n"
constexpr game::StrImm setup_pendulum_vector_array_nl {67762}; // "....... Setup Pendulum vector array\n"
constexpr game::StrImm setup_shadow_lightstyle_array_nl {67764}; // "....... Setup Shadow lightstyle array\n"
constexpr game::StrImm skill {51107}; // "skill"
constexpr game::StrImm sv_gravity {51111}; // "sv_gravity"
constexpr game::StrImm switchable_lights_start {67760}; // "....... Switchable lights start ("
constexpr game::StrImm teamplay {51114}; // "teamplay"
constexpr game::StrImm temp1 {51115}; // "temp1"
constexpr game::StrImm temp1_worldspawn {67754}; // "....... TEMP1 + Worldspawn ("
constexpr game::StrImm unknown_nl {67753}; // "Unknown\n"
constexpr game::StrImm weapons_bounce_wav {54643}; // "weapons/bounce.wav"
constexpr game::StrImm weapons_gl_loadshort_wav {67668}; // "weapons/gl_loadshort.wav"
constexpr game::StrImm weapons_grenade_wav {56878}; // "weapons/grenade.wav"
constexpr game::StrImm weapons_lhit_wav {57012}; // "weapons/lhit.wav"
constexpr game::StrImm weapons_lock4_wav {53947}; // "weapons/lock4.wav"
constexpr game::StrImm weapons_lstart_wav {57019}; // "weapons/lstart.wav"
constexpr game::StrImm weapons_pkup_wav {53931}; // "weapons/pkup.wav"
constexpr game::StrImm weapons_r_exp3_wav {55486}; // "weapons/r_exp3.wav"
constexpr game::StrImm weapons_ric1_wav {56971}; // "weapons/ric1.wav"
constexpr game::StrImm weapons_ric2_wav {56972}; // "weapons/ric2.wav"
constexpr game::StrImm weapons_ric3_wav {56973}; // "weapons/ric3.wav"
constexpr game::StrImm weapons_rocket1i_wav {56741}; // "weapons/rocket1i.wav"
constexpr game::StrImm weapons_sg1_wav {67735}; // "weapons/sg1.wav"
constexpr game::StrImm weapons_sg2_wav {67736}; // "weapons/sg2.wav"
constexpr game::StrImm weapons_sgun1_wav {56737}; // "weapons/sgun1.wav"
constexpr game::StrImm weapons_shellc_wav {67669}; // "weapons/shellc.wav"
constexpr game::StrImm weapons_spike2_wav {56731}; // "weapons/spike2.wav"
constexpr game::StrImm weapons_ssg1_wav {67737}; // "weapons/ssg1.wav"
constexpr game::StrImm weapons_ssg2_wav {67738}; // "weapons/ssg2.wav"
constexpr game::StrImm weapons_tink1_wav {54603}; // "weapons/tink1.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// ad/ad_world.qc:21
void ad_main ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_main);
	bi::dprint (qstr::function_started_nl);
	I (OFS_PARM0) = qstr::progs_dat.id ();
	QCPP_BUILTIN (482803, 1, 46); // precache_file
	I (OFS_PARM0) = qstr::gfx_wad.id ();
	QCPP_BUILTIN (482805, 1, 46); // precache_file
	I (OFS_PARM0) = qstr::quake_rc.id ();
	QCPP_BUILTIN (482807, 1, 46); // precache_file
	I (OFS_PARM0) = qstr::default_cfg.id ();
	QCPP_BUILTIN (482809, 1, 46); // precache_file
	I (OFS_PARM0) = qstr::end1_bin.id ();
	QCPP_BUILTIN (482811, 1, 46); // precache_file
	I (OFS_PARM0) = qstr::end2_bin.id ();
	QCPP_BUILTIN (482813, 1, 53); // precache_file2
	I (OFS_PARM0) = qstr::gfx_palette_lmp.id ();
	QCPP_BUILTIN (482815, 1, 46); // precache_file
	I (OFS_PARM0) = qstr::gfx_colormap_lmp.id ();
	QCPP_BUILTIN (482817, 1, 46); // precache_file
	I (OFS_PARM0) = qstr::gfx_pop_lmp.id ();
	QCPP_BUILTIN (482819, 1, 53); // precache_file2
	I (OFS_PARM0) = qstr::gfx_complete_lmp.id ();
	QCPP_BUILTIN (482821, 1, 46); // precache_file
	I (OFS_PARM0) = qstr::gfx_inter_lmp.id ();
	QCPP_BUILTIN (482823, 1, 46); // precache_file
	I (OFS_PARM0) = qstr::gfx_ranking_lmp.id ();
	QCPP_BUILTIN (482825, 1, 46); // precache_file
	I (OFS_PARM0) = qstr::gfx_vidmodes_lmp.id ();
	QCPP_BUILTIN (482827, 1, 46); // precache_file
	I (OFS_PARM0) = qstr::gfx_finale_lmp.id ();
	QCPP_BUILTIN (482829, 1, 46); // precache_file
	I (OFS_PARM0) = qstr::gfx_conback_lmp.id ();
	QCPP_BUILTIN (482831, 1, 46); // precache_file
	I (OFS_PARM0) = qstr::gfx_qplaque_lmp.id ();
	QCPP_BUILTIN (482833, 1, 46); // precache_file
	I (OFS_PARM0) = qstr::gfx_menudot1_lmp.id ();
	QCPP_BUILTIN (482835, 1, 46); // precache_file
	I (OFS_PARM0) = qstr::gfx_menudot2_lmp.id ();
	QCPP_BUILTIN (482837, 1, 46); // precache_file
	I (OFS_PARM0) = qstr::gfx_menudot3_lmp.id ();
	QCPP_BUILTIN (482839, 1, 46); // precache_file
	I (OFS_PARM0) = qstr::gfx_menudot4_lmp.id ();
	QCPP_BUILTIN (482841, 1, 46); // precache_file
	I (OFS_PARM0) = qstr::gfx_menudot5_lmp.id ();
	QCPP_BUILTIN (482843, 1, 46); // precache_file
	I (OFS_PARM0) = qstr::gfx_menudot6_lmp.id ();
	QCPP_BUILTIN (482845, 1, 46); // precache_file
	I (OFS_PARM0) = qstr::gfx_menuplyr_lmp.id ();
	QCPP_BUILTIN (482847, 1, 46); // precache_file
	I (OFS_PARM0) = qstr::gfx_bigbox_lmp.id ();
	QCPP_BUILTIN (482849, 1, 46); // precache_file
	I (OFS_PARM0) = qstr::gfx_dim_modm_lmp.id ();
	QCPP_BUILTIN (482851, 1, 46); // precache_file
	I (OFS_PARM0) = qstr::gfx_dim_drct_lmp.id ();
	QCPP_BUILTIN (482853, 1, 46); // precache_file
	I (OFS_PARM0) = qstr::gfx_dim_ipx_lmp.id ();
	QCPP_BUILTIN (482855, 1, 46); // precache_file
	I (OFS_PARM0) = qstr::gfx_dim_tcp_lmp.id ();
	QCPP_BUILTIN (482857, 1, 46); // precache_file
	I (OFS_PARM0) = qstr::gfx_dim_mult_lmp.id ();
	QCPP_BUILTIN (482859, 1, 46); // precache_file
	I (OFS_PARM0) = qstr::gfx_mainmenu_lmp.id ();
	QCPP_BUILTIN (482861, 1, 46); // precache_file
	I (OFS_PARM0) = qstr::gfx_box_tl_lmp.id ();
	QCPP_BUILTIN (482863, 1, 46); // precache_file
	I (OFS_PARM0) = qstr::gfx_box_tm_lmp.id ();
	QCPP_BUILTIN (482865, 1, 46); // precache_file
	I (OFS_PARM0) = qstr::gfx_box_tr_lmp.id ();
	QCPP_BUILTIN (482867, 1, 46); // precache_file
	I (OFS_PARM0) = qstr::gfx_box_ml_lmp.id ();
	QCPP_BUILTIN (482869, 1, 46); // precache_file
	I (OFS_PARM0) = qstr::gfx_box_mm_lmp.id ();
	QCPP_BUILTIN (482871, 1, 46); // precache_file
	I (OFS_PARM0) = qstr::gfx_box_mm2_lmp.id ();
	QCPP_BUILTIN (482873, 1, 46); // precache_file
	I (OFS_PARM0) = qstr::gfx_box_mr_lmp.id ();
	QCPP_BUILTIN (482875, 1, 46); // precache_file
	I (OFS_PARM0) = qstr::gfx_box_bl_lmp.id ();
	QCPP_BUILTIN (482877, 1, 46); // precache_file
	I (OFS_PARM0) = qstr::gfx_box_bm_lmp.id ();
	QCPP_BUILTIN (482879, 1, 46); // precache_file
	I (OFS_PARM0) = qstr::gfx_box_br_lmp.id ();
	QCPP_BUILTIN (482881, 1, 46); // precache_file
	I (OFS_PARM0) = qstr::gfx_sp_menu_lmp.id ();
	QCPP_BUILTIN (482883, 1, 46); // precache_file
	I (OFS_PARM0) = qstr::gfx_ttl_sgl_lmp.id ();
	QCPP_BUILTIN (482885, 1, 46); // precache_file
	I (OFS_PARM0) = qstr::gfx_ttl_main_lmp.id ();
	QCPP_BUILTIN (482887, 1, 46); // precache_file
	I (OFS_PARM0) = qstr::gfx_ttl_cstm_lmp.id ();
	QCPP_BUILTIN (482889, 1, 46); // precache_file
	I (OFS_PARM0) = qstr::gfx_mp_menu_lmp.id ();
	QCPP_BUILTIN (482891, 1, 46); // precache_file
	I (OFS_PARM0) = qstr::gfx_netmen1_lmp.id ();
	QCPP_BUILTIN (482893, 1, 46); // precache_file
	I (OFS_PARM0) = qstr::gfx_netmen2_lmp.id ();
	QCPP_BUILTIN (482895, 1, 46); // precache_file
	I (OFS_PARM0) = qstr::gfx_netmen3_lmp.id ();
	QCPP_BUILTIN (482897, 1, 46); // precache_file
	I (OFS_PARM0) = qstr::gfx_netmen4_lmp.id ();
	QCPP_BUILTIN (482899, 1, 46); // precache_file
	I (OFS_PARM0) = qstr::gfx_netmen5_lmp.id ();
	QCPP_BUILTIN (482901, 1, 46); // precache_file
	I (OFS_PARM0) = qstr::gfx_sell_lmp.id ();
	QCPP_BUILTIN (482903, 1, 46); // precache_file
	I (OFS_PARM0) = qstr::gfx_help0_lmp.id ();
	QCPP_BUILTIN (482905, 1, 46); // precache_file
	I (OFS_PARM0) = qstr::gfx_help1_lmp.id ();
	QCPP_BUILTIN (482907, 1, 46); // precache_file
	I (OFS_PARM0) = qstr::gfx_help2_lmp.id ();
	QCPP_BUILTIN (482909, 1, 46); // precache_file
	I (OFS_PARM0) = qstr::gfx_help3_lmp.id ();
	QCPP_BUILTIN (482911, 1, 46); // precache_file
	I (OFS_PARM0) = qstr::gfx_help4_lmp.id ();
	QCPP_BUILTIN (482913, 1, 46); // precache_file
	I (OFS_PARM0) = qstr::gfx_help5_lmp.id ();
	QCPP_BUILTIN (482915, 1, 46); // precache_file
	I (OFS_PARM0) = qstr::gfx_pause_lmp.id ();
	QCPP_BUILTIN (482917, 1, 46); // precache_file
	I (OFS_PARM0) = qstr::gfx_loading_lmp.id ();
	QCPP_BUILTIN (482919, 1, 46); // precache_file
	I (OFS_PARM0) = qstr::gfx_p_option_lmp.id ();
	QCPP_BUILTIN (482921, 1, 46); // precache_file
	I (OFS_PARM0) = qstr::gfx_p_load_lmp.id ();
	QCPP_BUILTIN (482923, 1, 46); // precache_file
	I (OFS_PARM0) = qstr::gfx_p_save_lmp.id ();
	QCPP_BUILTIN (482925, 1, 46); // precache_file
	I (OFS_PARM0) = qstr::gfx_p_multi_lmp.id ();
	QCPP_BUILTIN (482927, 1, 46); // precache_file
	bi::precache_sound (qstr::misc_menu1_wav);
	bi::precache_sound (qstr::misc_menu2_wav);
	bi::precache_sound (qstr::misc_menu3_wav);
	bi::precache_sound (qstr::ambience_water1_wav);
	bi::precache_sound (qstr::ambience_wind2_wav);
	I (OFS_PARM0) = qstr::maps_start_bsp.id ();
	QCPP_BUILTIN (482939, 1, 46); // precache_file
	I (OFS_PARM0) = qstr::gfx_pop_lmp.id ();
	QCPP_BUILTIN (482941, 1, 53); // precache_file2
}

// ad/ad_world.qc:292
void ad_worldspawn (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_worldspawn);
	bi::dprint (qstr::function_started_nl_2);
	G->ad_lastspawn = G->world;
	qc::ad_InitBodyQue ();
	G->ad_developer = bi::cvar (qstr::developer);
	self.set (&qfields::ad_classtype, qk::ad_CT_WORLD);
	G->ad_mod_version = 1.79999995f;
	G->ad_mod_patch = 1.0f;
	G->ad_mod_beta = 0.0f;
	if (self->angles.y != 0.0f)
	{
		self.set (&qfields::angles, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	qc::ad_Client_SyncEvilmode ();
	// Hardcoded Explosion (null)
	bi::precache_sound (qstr::weapons_r_exp3_wav);
	// spike gun
	bi::precache_sound (qstr::weapons_rocket1i_wav);
	// Rocket launcher!?!
	bi::precache_sound (qstr::weapons_sgun1_wav);
	// Original SG (reduced hiss/noise)
	bi::precache_sound (qstr::weapons_sg1_wav);
	// New SG (with shell casing)
	bi::precache_sound (qstr::weapons_sg2_wav);
	// ricochet (used in c code)
	bi::precache_sound (qstr::weapons_ric1_wav);
	// ricochet (used in c code)
	bi::precache_sound (qstr::weapons_ric2_wav);
	// ricochet (used in c code)
	bi::precache_sound (qstr::weapons_ric3_wav);
	// super spikes
	bi::precache_sound (qstr::weapons_spike2_wav);
	// spikes tink (used in c code)
	bi::precache_sound (qstr::weapons_tink1_wav);
	// grenade launcher
	bi::precache_sound (qstr::weapons_grenade_wav);
	// MONSTER grenade launcher
	bi::precache_sound (qstr::weapons_gl_loadshort_wav);
	// grenade bounce
	bi::precache_sound (qstr::weapons_bounce_wav);
	// Original SSG (reduced hiss/noise)
	bi::precache_sound (qstr::weapons_ssg1_wav);
	// Projectile shells or Shotgun upgrade
	bi::precache_sound (qstr::weapons_ssg2_wav);
	// plasma load (eliminator)
	bi::precache_sound (Str (G->ad_SOUND_PLASMA_LOAD));
	// Player PG (eliminator)
	bi::precache_sound (Str (G->ad_SOUND_PLASMA_FIRE));
	// New fire/impact sounds
	bi::precache_sound (Str (G->ad_SOUND_PLASMA_HIT));
	// Weapon jams/noammo/broken
	bi::precache_sound (Str (G->ad_SOUND_MISFIRE));
	// Original explosion
	bi::precache_sound (Str (G->ad_SOUND_REXP3));
	// Resist Rockets
	bi::precache_sound (Str (G->ad_SOUND_RESIST_ROCKET));
	// landing thud
	bi::precache_sound (qstr::demon_dland2_wav);
	// landing splash
	bi::precache_sound (qstr::misc_h2ohit1_wav);
	// item respawn sound
	bi::precache_sound (Str (G->ad_SOUND_RESPAWN));
	// player jump
	bi::precache_sound (Str (G->ad_SOUND_PLAYER_JUMP));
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
	// Empty sound
	bi::precache_sound (Str (G->ad_SOUND_EMPTY));
	// talk message/trigger
	bi::precache_sound (Str (G->ad_SOUND_TALK));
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
	// Shotgun shell falling to floor
	bi::precache_sound (qstr::weapons_shellc_wav);
	// Quad firing
	bi::precache_sound (Str (G->ad_SOUND_ARTQUAD3));
	// God mode on, taking damage
	bi::precache_sound (Str (G->ad_SOUND_ARTPENT3));
	// Sharp Shooter firing
	bi::precache_sound (Str (G->ad_SOUND_ARTSHARP3));
	// Nail Piercer firing
	bi::precache_sound (Str (G->ad_SOUND_ARTNAILP3));
	// Blast belt active
	bi::precache_sound (Str (G->ad_SOUND_ARTBLASTBELT3));
	// Lava shield active
	bi::precache_sound (Str (G->ad_SOUND_ARTLSHIELD3));
	// lightning for boss
	bi::precache_sound (qstr::misc_power_wav);
	// Used for players only
	bi::precache_sound (qstr::player_gib_wav);
	// Used for monsters and players (sounds player)
	bi::precache_sound (Str (G->ad_GIB_SOUND_UDEATH));
	// Exit sound for client disconnect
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
	// Axe swipe 1
	bi::precache_sound (Str (G->ad_SOUND_AXE_SWIPE1));
	// Axe swipe 2
	bi::precache_sound (Str (G->ad_SOUND_AXE_SWIPE2));
	// axe hit player
	bi::precache_sound (Str (G->ad_SOUND_AXE_PLAYER));
	// stone impact
	bi::precache_sound (Str (G->ad_SOUND_AXE_STONE));
	// wood impact
	bi::precache_sound (Str (G->ad_SOUND_AXE_WOOD));
	// glass impact
	bi::precache_sound (Str (G->ad_SOUND_AXE_GLASS));
	// metal impact
	bi::precache_sound (Str (G->ad_SOUND_AXE_METAL));
	// flesh impact
	bi::precache_sound (Str (G->ad_SOUND_AXE_FLESH));
	// Ceramic impact
	bi::precache_sound (Str (G->ad_SOUND_AXE_CERAMIC));
	// fleshy
	bi::precache_sound (Str (G->ad_GIB_SOUND_HEAVY));
	// harder flesh!
	bi::precache_sound (Str (G->ad_GIB_SOUND_HEAVY2));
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
	// Heartbeat (fast 1s)
	bi::precache_sound (Str (G->ad_SOUND_HEARTBEAT));
	bi::precache_model (Str (G->ad_MODEL_PLAYER));
	bi::precache_model (Str (G->ad_MODEL_PLAYER_EYES));
	bi::precache_model (Str (G->ad_MODEL_PLAYER_HEAD));
	// player drowning bubbles
	bi::precache_model (Str (G->ad_SBUBBLE_DROWN));
	// Fire explosion (ID)
	bi::precache_model (Str (G->ad_SEXP_SMALL));
	// Fire explosion (Quoth)
	bi::precache_model (Str (G->ad_SEXP_MED));
	// Fire explosion (Quoth)
	bi::precache_model (Str (G->ad_SEXP_BIG));
	// Plasma explosion (Marcher)
	bi::precache_model (Str (G->ad_SEXP_PLASMA_SMALL));
	// Plasma explosion (Marcher)
	bi::precache_model (Str (G->ad_SEXP_PLASMA_BIG));
	// Poison explosion (Marcher)
	bi::precache_model (Str (G->ad_SEXP_POISON_SMALL));
	// Poison explosion (Quoth)
	bi::precache_model (Str (G->ad_SEXP_POISON_MED));
	// Impact explosion (Quoth)
	bi::precache_model (Str (G->ad_SEXP_ELECTRIC));
	// Small puff of smoke (Rubicon2)
	bi::precache_model (Str (G->ad_SBURST_SMOKE));
	// Empty model + smoke trail
	bi::precache_model (Str (G->ad_MODEL_PROJ_SMOKE));
	// SpawnMeatSpray - projectiles.qc
	bi::precache_model (Str (G->ad_MODEL_PROJ_FLESH));
	// Poisonous version of meat
	bi::precache_model (Str (G->ad_MODEL_PROJ_FLESHP));
	// regular
	bi::precache_model (Str (G->ad_MODEL_VWEAP_AXE));
	// Upgrade - Shadow
	bi::precache_model (Str (G->ad_MODEL_VWEAP_UPAXE));
	// Upgrade - Grapple Hook
	bi::precache_model (Str (G->ad_MODEL_VWEAP_GHOOK));
	bi::precache_model (Str (G->ad_MODEL_VWEAP_SG));
	bi::precache_model (Str (G->ad_MODEL_VWEAP_SSG));
	// Upgrade - Widowmaker
	bi::precache_model (Str (G->ad_MODEL_VWEAP_UPSSG));
	bi::precache_model (Str (G->ad_MODEL_VWEAP_NG));
	bi::precache_model (Str (G->ad_MODEL_VWEAP_SNG));
	bi::precache_model (Str (G->ad_MODEL_VWEAP_GL));
	bi::precache_model (Str (G->ad_MODEL_VWEAP_RL));
	bi::precache_model (Str (G->ad_MODEL_VWEAP_LG));
	// Upgrade - Plasma Gun
	bi::precache_model (Str (G->ad_MODEL_VWEAP_UPLG));
	// for lightning gun
	bi::precache_model (qstr::progs_bolt_mdl);
	// for lightning gun
	bi::precache_model (qstr::progs_bolt2_mdl);
	// for boss shock
	bi::precache_model (qstr::progs_bolt3_mdl);
	// Plasma bolt for PG
	bi::precache_model (Str (G->ad_MODEL_PROJ_PGPLASMA));
	// reflected lightning
	bi::precache_model (Str (G->ad_MODEL_PROJ_LIGHTNING2));
	// Hardcoded grapple beam
	bi::precache_model (Str (G->ad_MODEL_PROJ_BEAM));
	// Grapple Hook projectile
	bi::precache_model (Str (G->ad_MODEL_PROJ_GHOOK));
	// Firing sound
	bi::precache_sound (Str (G->ad_SOUND_GHOOKFIRE));
	// Launch_ShellCasing - projectiles.qc
	bi::precache_model (Str (G->ad_MODEL_PROJ_SHELLC));
	// Projectile bullets
	bi::precache_model (Str (G->ad_MODEL_PROJ_DIAM2));
	bi::precache_model (Str (G->ad_MODEL_PROJ_NG));
	// Reflected nails
	bi::precache_model (Str (G->ad_MODEL_PROJ_NGRED));
	bi::precache_model (Str (G->ad_MODEL_PROJ_SNG));
	bi::precache_model (Str (G->ad_MODEL_PROJ_GRENADE));
	bi::precache_model (Str (G->ad_MODEL_PROJ_ROCKET));
	// DropBackpack - items.qc
	bi::precache_model (Str (G->ad_MODEL_BACKPACK));
	// Broken model error
	bi::precache_model (Str (G->ad_MODEL_BROKEN));
	// Used for info_intermission cameras
	bi::precache_model (Str (G->ad_MODEL_EMPTY));
	// Dev spawn angle marker
	bi::precache_model (Str (G->ad_MODEL_CORNER1));
	// New gib - arm/leg
	bi::precache_model (Str (G->ad_GIB1_BLOOD));
	// New gib - body
	bi::precache_model (Str (G->ad_GIB2_BLOOD));
	// New gib - slice
	bi::precache_model (Str (G->ad_GIB3_BLOOD));
	// New gib - small chunk/ball
	bi::precache_model (Str (G->ad_GIB4_BLOOD));
	// New gib - large chunk/ball
	bi::precache_model (Str (G->ad_GIB5_BLOOD));
	// Monster Gib 1
	bi::precache_sound (Str (G->ad_GIB1_SOUND));
	// Monster Gib 3
	bi::precache_sound (Str (G->ad_GIB3_SOUND));
	// Monster Gib 5
	bi::precache_sound (Str (G->ad_GIB5_SOUND));
	// Gib Impact sound 1
	bi::precache_sound (Str (G->ad_GIBHIT1_SOUND));
	// Gib Impact sound 2
	bi::precache_sound (Str (G->ad_GIBHIT2_SOUND));
	// Gib Impact sound 3
	bi::precache_sound (Str (G->ad_GIBHIT3_SOUND));
	// Gib Impact sound 4
	bi::precache_sound (Str (G->ad_GIBHIT4_SOUND));
	// Gib Impact sound 5
	bi::precache_sound (Str (G->ad_GIBHIT5_SOUND));
	// long roll
	bi::precache_sound (Str (G->ad_GIBHIT1_STONESOUND));
	// quick roll
	bi::precache_sound (Str (G->ad_GIBHIT3_STONESOUND));
	// slow roll
	bi::precache_sound (Str (G->ad_GIBHIT5_STONESOUND));
	// small clink
	bi::precache_sound (Str (G->ad_GIBHIT1_METALSOUND));
	// large clank
	bi::precache_sound (Str (G->ad_GIBHIT3_METALSOUND));
	// gigantic clonk
	bi::precache_sound (Str (G->ad_GIBHIT5_METALSOUND));
	// Large gib
	bi::precache_sound (Str (G->ad_GIB_SOUND_HEAVY));
	// Sword impact
	bi::precache_sound (Str (G->ad_GIB_SOUND_METALA));
	// Sword impact
	bi::precache_sound (Str (G->ad_GIB_SOUND_METALB));
	// Chain impact
	bi::precache_sound (Str (G->ad_GIB_SOUND_CHAIN));
	// Wooden impact
	bi::precache_sound (Str (G->ad_GIB_SOUND_WOOD));
	// Acid burning
	bi::precache_sound (Str (G->ad_GIB_SOUND_ACID));
	// Stone death
	bi::precache_sound (Str (G->ad_GIB_SOUND_SDEATH));
	bi::precache_sound (Str (G->ad_SOUND_FS_SLOW1));
	bi::precache_sound (Str (G->ad_SOUND_FS_SLOW2));
	bi::precache_sound (Str (G->ad_SOUND_FS_SLOW3));
	bi::precache_sound (Str (G->ad_SOUND_FS_SLOW4));
	bi::precache_sound (Str (G->ad_SOUND_FS_SLOW5));
	bi::precache_sound (Str (G->ad_SOUND_FS_DRAG1));
	bi::precache_sound (Str (G->ad_SOUND_FS_DRAG2));
	bi::precache_sound (Str (G->ad_SOUND_FS_DRAG3));
	bi::precache_sound (Str (G->ad_SOUND_FS_DRAG4));
	bi::precache_sound (Str (G->ad_SOUND_FS_DRAG5));
	bi::precache_sound (Str (G->ad_SOUND_FS_LIGHT1));
	bi::precache_sound (Str (G->ad_SOUND_FS_LIGHT2));
	bi::precache_sound (Str (G->ad_SOUND_FS_LIGHT3));
	bi::precache_sound (Str (G->ad_SOUND_FS_LIGHT4));
	bi::precache_sound (Str (G->ad_SOUND_FS_LIGHT5));
	bi::precache_sound (Str (G->ad_SOUND_FS_MEDIUM1));
	bi::precache_sound (Str (G->ad_SOUND_FS_MEDIUM2));
	bi::precache_sound (Str (G->ad_SOUND_FS_MEDIUM3));
	bi::precache_sound (Str (G->ad_SOUND_FS_MEDIUM4));
	bi::precache_sound (Str (G->ad_SOUND_FS_MEDIUM5));
	bi::precache_sound (Str (G->ad_SOUND_FS_HEAVY1));
	bi::precache_sound (Str (G->ad_SOUND_FS_HEAVY2));
	bi::precache_sound (Str (G->ad_SOUND_FS_HEAVY3));
	bi::precache_sound (Str (G->ad_SOUND_FS_HEAVY4));
	bi::precache_sound (Str (G->ad_SOUND_FS_HEAVY5));
	bi::precache_sound (Str (G->ad_SOUND_FS_LARGE1));
	bi::precache_sound (Str (G->ad_SOUND_FS_LARGE2));
	bi::precache_sound (Str (G->ad_SOUND_FS_LARGE3));
	bi::precache_sound (Str (G->ad_SOUND_FS_LARGE4));
	bi::precache_sound (Str (G->ad_SOUND_FS_LARGE5));
	bi::precache_sound (Str (G->ad_SOUND_FS_GIANT1));
	bi::precache_sound (Str (G->ad_SOUND_FS_GIANT2));
	bi::precache_sound (Str (G->ad_SOUND_FS_GIANT3));
	bi::precache_sound (Str (G->ad_SOUND_FS_GIANT4));
	bi::precache_sound (Str (G->ad_SOUND_FS_GIANT5));
	// Default engine type (no extensions)
	G->ad_engine = qk::ad_ENG_FITZ;
	// Check for extra extensions
	G->ad_ext_active = qc::VR_AD_Extensions ();
	if (G->ad_ext_active != 0.0f)
	{
		G->ad_engine = qk::ad_ENG_DPEXT;
		G->ad_ext_dppart = bi::ad_checkextension (qstr::dp_sv_pointparticles.id ());
		G->ad_ext_ftepart = bi::ad_checkextension (qstr::fte_sv_pointparticles.id ());
		G->ad_ext_dpfog = bi::ad_checkextension (qstr::dp_gfx_fog.id ());
		G->ad_ext_dpsurf = bi::ad_checkextension (qstr::dp_qc_getsurface.id ());
		G->ad_ext_dprain = bi::ad_checkextension (qstr::dp_te_particlerain.id ());
		G->ad_ext_dpsnow = bi::ad_checkextension (qstr::dp_te_particlesnow.id ());
		if (G->ad_ext_dprain || G->ad_ext_dpsnow)
		{
			G->ad_weathersys = 1.0f;
		}
		G->ad_ext_dprot = bi::ad_checkextension (qstr::dp_sv_rotatingbmodel.id ());
		G->ad_ext_fteskin = bi::ad_checkextension (qstr::fte_ent_skin_contents.id ());
		G->ad_ext_frikfile = bi::ad_checkextension (qstr::frik_file.id ());
		G->ad_ext_ftestrings = bi::ad_checkextension (qstr::fte_strings.id ());
		G->ad_ext_sprintf = bi::ad_checkextension (qstr::dp_qc_sprintf.id ());
		if (bi::cvar (qstr::scratch1) < 0.0f)
		{
			bi::cvar_set (qstr::cl_nocsqc, qstr::n1);
		}
		bi::addstat (qk::ad_CLIENT_MODITEMS, qk::ad_EV_FLOAT, fld::ad_moditems);
		bi::addstat (qk::ad_CLIENT_CKEYNAME1, qk::ad_EV_STRING, fld::ad_ckeyname1);
		bi::addstat (qk::ad_CLIENT_CKEYNAME2, qk::ad_EV_STRING, fld::ad_ckeyname2);
		bi::addstat (qk::ad_CLIENT_CKEYNAME3, qk::ad_EV_STRING, fld::ad_ckeyname3);
		bi::addstat (qk::ad_CLIENT_CKEYNAME4, qk::ad_EV_STRING, fld::ad_ckeyname4);
		bi::addstat (qk::ad_CLIENT_CKEYSKIN1, qk::ad_EV_FLOAT, fld::ad_ckeyskin1);
		bi::addstat (qk::ad_CLIENT_CKEYSKIN2, qk::ad_EV_FLOAT, fld::ad_ckeyskin2);
		bi::addstat (qk::ad_CLIENT_CKEYSKIN3, qk::ad_EV_FLOAT, fld::ad_ckeyskin3);
		bi::addstat (qk::ad_CLIENT_CKEYSKIN4, qk::ad_EV_FLOAT, fld::ad_ckeyskin4);
	}
	bi::dprint (qstr::nl);
	if (G->ad_engine == qk::ad_ENG_FITZ)
	{
		bi::dprint (qstr::fitz_compatible_nl);
	}
	else if (G->ad_engine == qk::ad_ENG_DPEXT)
	{
		bi::dprint (qstr::advanced_engine_nl);
	}
	else
	{
		bi::dprint (qstr::unknown_nl);
	}
	if (self->ad_no_surfacecheck == 1.0f)
	{
		G->ad_ext_dpsurf = 0.0f;
	}
	if (self->ad_water_alpha != 0.0f)
	{
		G->ad_liquid_alpha = self->ad_water_alpha;
		qc::VR_AD_WaterAlpha (G->ad_liquid_alpha);
	}
	G->ad_autoaim_cvar = 1.0f;
	G->ad_playerprojsize = E (G->world)->ad_no_bigprojectiles;
	if (self->ad_no_trackondeath == 1.0f)
	{
		G->ad_map_notrackondeath = 1.0f;
	}
	else
	{
		G->ad_map_notrackondeath = 0.0f;
	}
	if (self->ad_hazard_dmg.x <= 0.0f)
	{
		G->ad_map_hazarddmg_x = qk::ad_WATER_DAMAGE;
	}
	else
	{
		G->ad_map_hazarddmg_x = self->ad_hazard_dmg.x;
	}
	if (self->ad_hazard_dmg.y <= 0.0f)
	{
		G->ad_map_hazarddmg_y = qk::ad_SLIME_DAMAGE;
	}
	else
	{
		G->ad_map_hazarddmg_y = self->ad_hazard_dmg.y;
	}
	if (self->ad_hazard_dmg.z <= 0.0f)
	{
		G->ad_map_hazarddmg_z = qk::ad_LAVA_DAMAGE;
	}
	else
	{
		G->ad_map_hazarddmg_z = self->ad_hazard_dmg.z;
	}
	if (!QI (self->gravity))
	{
		G->ad_map_gravity = qk::ad_DEF_GRAVITY;
	}
	else
	{
		G->ad_map_gravity = self->gravity;
		// Ziggy secret map
	}
	if (QCPP_SEQ (self->model, qstr::maps_e1m8_bsp))
	{
		G->ad_map_gravity = 100.0f;
	}
	bi::cvar_set (qstr::sv_gravity, Str (QI (bi::ftos (G->ad_map_gravity).bits ())));
	qc::ad_player_fallspeed_reset ();
	qc::ad_player_fallspeed_setup (self);
	if (!QI (qc::ad_CheckZeroVector (E (G->world)->ad_plasmagun_dmg)))
	{
		G->ad_map_plasmagundmg = E (G->world)->ad_plasmagun_dmg;
	}
	else
	{
		G->ad_map_plasmagundmg = qk::ad_DAMAGE_PGPLAYER;
	}
	if (!QI (qc::ad_CheckZeroVector (E (G->world)->ad_bleeding_dmg)))
	{
		G->ad_map_bleedingdmg = E (G->world)->ad_bleeding_dmg;
	}
	else
	{
		G->ad_map_bleedingdmg = qk::ad_DAMAGE_BLEEDING;
	}
	if (G->ad_map_bleedingdmg.x <= 0.0500000007f)
	{
		G->ad_map_bleedingdmg.x = 0.0500000007f;
	}
	else if (G->ad_map_bleedingdmg.x >= 0.75f)
	{
		G->ad_map_bleedingdmg.x = 0.75f;
	}
	if (G->ad_map_bleedingdmg.y <= 1.0f)
	{
		G->ad_map_bleedingdmg.y = 1.0f;
	}
	else if (G->ad_map_bleedingdmg.y >= 10.0f)
	{
		G->ad_map_bleedingdmg.y = 10.0f;
	}
	if (G->ad_map_bleedingdmg.z <= 0.100000001f)
	{
		G->ad_map_bleedingdmg.z = 0.100000001f;
	}
	else if (G->ad_map_bleedingdmg.z >= 10.0f)
	{
		G->ad_map_bleedingdmg.z = 10.0f;
	}
	if (self->ad_bodyflrcheck == 1.0f)
	{
		G->ad_map_bodyflrcheck = 1.0f;
	}
	else
	{
		G->ad_map_bodyflrcheck = 0.0f;
	}
	if (self->ad_bodyfadeaway > 0.0f)
	{
		G->ad_map_bodyfadeaway = self->ad_bodyfadeaway;
	}
	else
	{
		G->ad_map_bodyfadeaway = 0.0f;
	}
	if (self->ad_passive_state == 1.0f)
	{
		G->ad_map_passivestate = 1.0f;
	}
	else
	{
		G->ad_map_passivestate = 0.0f;
	}
	G->ad_configflag = bi::cvar (qstr::temp1);
	qc::ad_sycn_worldspawn (self);
	G->ad_temp1flag = G->ad_configflag;
	bi::dprint (qstr::temp1_worldspawn);
	bi::dprint (bi::ftos (G->ad_temp1flag));
	bi::dprint (qstr::nl_2);
	if (qc::ad_query_configflag (qk::ad_SVR_PARTICLES) == qk::ad_SVR_PARTICLES)
	{
		if (self->ad_particlemax > qk::ad_PARTICLE_MAXENTS)
		{
			G->ad_part_max = self->ad_particlemax;
		}
		else
		{
			G->ad_part_max = qk::ad_PARTICLE_MAXENTS;
			// if (ad_engine == ad_ENG_DPEXT && ad_query_configflag(ad_SVR_SPRPARTON) == ad_FALSE
		}
		if ((G->ad_engine == qk::ad_ENG_DPEXT) && (qc::ad_query_configflag (qk::ad_SVR_SPRPARTON) == 0.0f) &&
		    (self->ad_sprite_particles == 0.0f))
		{
			G->ad_part_multiplier = 0.5f;
		}
		else
		{
			G->ad_part_multiplier = 1.0f;
		}
		G->ad_part_max = G->ad_part_max * G->ad_part_multiplier;
		bi::dprint (qstr::max_particles);
		bi::dprint (bi::ftos (G->ad_part_max));
		bi::dprint (qstr::nl_2);
		// Setup intial particle chain
		qc::ad_setup_particlechain ();
	}
	if (G->ad_ext_ftepart == 1.0f)
	{
		if (qc::ad_query_configflag (qk::ad_SVR_SPRPARTON) == qk::ad_SVR_SPRPARTON)
		{
			bi::particleeffectnum (qstr::effectvanilla_txt);
			G->ad_ext_ftepart = 0.0f;
			G->ad_ext_dppart = 0.0f;
			G->ad_weathersys = 0.0f;
		}
		else
		{
			G->ad_ext_ftepart = 1.0f;
			G->ad_ext_dppart = 1.0f;
			if (bi::ad_checkextension (qstr::fte_part_namespace_effectinfo.id ()) != 0.0f)
			{
				bi::particleeffectnum (qstr::effectinfo_txt);
				bi::particleeffectnum (qstr::fte_weather_cfg);
			}
		}
	}
	qc::ad_light_style_boundary ();
	bi::dprint (qstr::switchable_lights_start);
	bi::dprint (bi::ftos (G->ad_mapstyle_start));
	bi::dprint (qstr::nl_2);
	bi::dprint (qstr::setup_light_style_array_nl);
	qc::ad_light_style_setuparray ();
	bi::dprint (qstr::setup_pendulum_vector_array_nl);
	qc::ad_pendulum_setuparray ();
	bi::dprint (qstr::setup_map_var_bitflag_array_nl);
	qc::ad_mapvar_setuparray ();
	bi::dprint (qstr::setup_shadow_lightstyle_array_nl);
	qc::ad_switch_shadow_setuparray ();
}

// ad/ad_world.qc:806
void ad_StartFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_StartFrame);
	G->ad_skill = bi::cvar (qstr::skill);
	G->ad_developer = bi::cvar (qstr::developer);
	G->teamplay = bi::cvar (qstr::teamplay);
	G->coop = bi::cvar (qstr::coop);
	G->ad_framecount = G->ad_framecount + 1.0f;
}

// ad/ad_world.qc:823
void ad_bodyque ()
{
	const FnFrame frame (fnum::ad_bodyque);
}

// ad/ad_world.qc:829
void ad_InitBodyQue ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_InitBodyQue);
	float ad_num = 0.0f;
	float ad_numBodies = 10.0f;
	int ad_prev = G->world.ofs ();
	G->ad_bodyque_head = G->world;
	while (frame.turn () && (ad_num < ad_numBodies))
	{
		int ad_e = bi::spawn ().ofs ();
		Ent (ad_e).set (&qfields::classname, qstr::bodyque);
		if (G->ad_bodyque_head == G->world)
		{
			G->ad_bodyque_head = Ent (ad_e);
		}
		if (ad_prev != G->world.ofs ())
		{
			Ent (ad_e).set (&qfields::owner, Ent (ad_prev));
		}
		ad_prev = ad_e;
		ad_num = ad_num + 1.0f;
	}
	G->ad_bodyque_head.set (&qfields::owner, Ent (ad_prev));
}

// ad/ad_world.qc:864
void ad_CopyToBodyQue (Ent ad_ent)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_CopyToBodyQue);
	G->ad_bodyque_head.set (&qfields::angles, E (ad_ent)->angles);
	G->ad_bodyque_head.set (&qfields::model, E (ad_ent)->model);
	G->ad_bodyque_head.set (&qfields::modelindex, E (ad_ent)->modelindex);
	G->ad_bodyque_head.set (&qfields::frame, E (ad_ent)->frame);
	G->ad_bodyque_head.set (&qfields::colormap, E (ad_ent)->colormap);
	G->ad_bodyque_head.set (&qfields::movetype, E (ad_ent)->movetype);
	G->ad_bodyque_head.set (&qfields::velocity, E (ad_ent)->velocity);
	G->ad_bodyque_head.set (&qfields::flags, 0.0f);
	bi::setorigin (G->ad_bodyque_head, E (ad_ent)->origin);
	bi::setsize (G->ad_bodyque_head, E (ad_ent)->mins, E (ad_ent)->maxs);
	G->ad_bodyque_head = E (G->ad_bodyque_head)->owner;
}

// ad/ad_world.qc:892
void ad_item_weapon (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_weapon);
	bi::remove (self);
}

// ad/ad_world.qc:893
void ad_misc_noisemaker (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_noisemaker);
	bi::remove (self);
}

// ad/ad_world.qc:894
void ad_noclass (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_noclass);
	bi::remove (self);
}

// ad/ad_world.qc:896
void ad_test_fodder (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_test_fodder);
	bi::remove (self);
}

// ad/ad_world.qc:897
void ad_test_goaway (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_test_goaway);
	bi::remove (self);
}

// ad/ad_world.qc:898
void ad_test_spawn (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_test_spawn);
	bi::remove (self);
}

// ad/ad_world.qc:899
void ad_test_teleport (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_test_teleport);
	bi::remove (self);
}

// ad/ad_world.qc:901
void ad_testplayerstart (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_testplayerstart);
	bi::remove (self);
}

// ad/ad_world.qc:902
void ad_viewthing (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_viewthing);
	bi::remove (self);
}

// ad/ad_world.qc:909
void ad_trigger_onlyregistered_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_onlyregistered_touch);
	const Ent self = game::self ();
	if (!QI ((float)((int)E (G->other)->flags & (int)qk::FL_CLIENT)))
	{
		return;
	}
	if (self->ad_attack_finished > G->time)
	{
		return;
	}
	self.set (&qfields::ad_attack_finished, G->time + 2.0f);
	if (bi::cvar (qstr::registered) != 0.0f)
	{
		self.set (&qfields::message, qstr::empty);
		qc::ad_SUB_UseTargets ();
		bi::remove (G->self);
		return;
	}
	if (QI (QCPP_SNE (self->message, qstr::empty)))
	{
		qc::ad_centerprint (G->other, self->message);
		qc::sound (G->other, qk::CHAN_BODY, Str (G->ad_SOUND_TALK), 1.0f, qk::ATTN_NORM);
	}
}

// ad/ad_world.qc:929
void ad_trigger_onlyregistered (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_onlyregistered);
	qc::ad_InitTrigger (self);
	self.set (&qfields::touch, game::Fn (fnum::ad_trigger_onlyregistered_touch));
}

// ad/ad_world.qc:938
void ad_dpcompiler_errors ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dpcompiler_errors);
	G->ad_worldstatus = qstr::empty;
	G->ad_gettaginfo_parent = 0.0f;
	G->ad_gettaginfo_name = qstr::empty;
	G->ad_gettaginfo_offset = glm::vec3 (0.0f, 0.0f, 0.0f);
	G->ad_gettaginfo_forward = glm::vec3 (0.0f, 0.0f, 0.0f);
	G->ad_gettaginfo_right = glm::vec3 (0.0f, 0.0f, 0.0f);
	G->ad_gettaginfo_up = glm::vec3 (0.0f, 0.0f, 0.0f);
	G->ad_trace_dpstartcontents = 0.0f;
	G->ad_trace_dphitcontents = 0.0f;
	G->ad_trace_dphitq3surfaceflags = 0.0f;
	G->ad_trace_dphittexturename = qstr::empty;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
