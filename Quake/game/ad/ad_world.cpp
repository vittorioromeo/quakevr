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
	QCPP_FN (ad_main);
	bi::dprint (QS ("\333\315\301\311\316\335 function started ...\n"));
	I (OFS_PARM0) = QS ("progs.dat").id ();
	QCPP_BUILTIN (482803, 1, 46); // precache_file
	I (OFS_PARM0) = QS ("gfx.wad").id ();
	QCPP_BUILTIN (482805, 1, 46); // precache_file
	I (OFS_PARM0) = QS ("quake.rc").id ();
	QCPP_BUILTIN (482807, 1, 46); // precache_file
	I (OFS_PARM0) = QS ("default.cfg").id ();
	QCPP_BUILTIN (482809, 1, 46); // precache_file
	I (OFS_PARM0) = QS ("end1.bin").id ();
	QCPP_BUILTIN (482811, 1, 46); // precache_file
	I (OFS_PARM0) = QS ("end2.bin").id ();
	QCPP_BUILTIN (482813, 1, 53); // precache_file2
	I (OFS_PARM0) = QS ("gfx/palette.lmp").id ();
	QCPP_BUILTIN (482815, 1, 46); // precache_file
	I (OFS_PARM0) = QS ("gfx/colormap.lmp").id ();
	QCPP_BUILTIN (482817, 1, 46); // precache_file
	I (OFS_PARM0) = QS ("gfx/pop.lmp").id ();
	QCPP_BUILTIN (482819, 1, 53); // precache_file2
	I (OFS_PARM0) = QS ("gfx/complete.lmp").id ();
	QCPP_BUILTIN (482821, 1, 46); // precache_file
	I (OFS_PARM0) = QS ("gfx/inter.lmp").id ();
	QCPP_BUILTIN (482823, 1, 46); // precache_file
	I (OFS_PARM0) = QS ("gfx/ranking.lmp").id ();
	QCPP_BUILTIN (482825, 1, 46); // precache_file
	I (OFS_PARM0) = QS ("gfx/vidmodes.lmp").id ();
	QCPP_BUILTIN (482827, 1, 46); // precache_file
	I (OFS_PARM0) = QS ("gfx/finale.lmp").id ();
	QCPP_BUILTIN (482829, 1, 46); // precache_file
	I (OFS_PARM0) = QS ("gfx/conback.lmp").id ();
	QCPP_BUILTIN (482831, 1, 46); // precache_file
	I (OFS_PARM0) = QS ("gfx/qplaque.lmp").id ();
	QCPP_BUILTIN (482833, 1, 46); // precache_file
	I (OFS_PARM0) = QS ("gfx/menudot1.lmp").id ();
	QCPP_BUILTIN (482835, 1, 46); // precache_file
	I (OFS_PARM0) = QS ("gfx/menudot2.lmp").id ();
	QCPP_BUILTIN (482837, 1, 46); // precache_file
	I (OFS_PARM0) = QS ("gfx/menudot3.lmp").id ();
	QCPP_BUILTIN (482839, 1, 46); // precache_file
	I (OFS_PARM0) = QS ("gfx/menudot4.lmp").id ();
	QCPP_BUILTIN (482841, 1, 46); // precache_file
	I (OFS_PARM0) = QS ("gfx/menudot5.lmp").id ();
	QCPP_BUILTIN (482843, 1, 46); // precache_file
	I (OFS_PARM0) = QS ("gfx/menudot6.lmp").id ();
	QCPP_BUILTIN (482845, 1, 46); // precache_file
	I (OFS_PARM0) = QS ("gfx/menuplyr.lmp").id ();
	QCPP_BUILTIN (482847, 1, 46); // precache_file
	I (OFS_PARM0) = QS ("gfx/bigbox.lmp").id ();
	QCPP_BUILTIN (482849, 1, 46); // precache_file
	I (OFS_PARM0) = QS ("gfx/dim_modm.lmp").id ();
	QCPP_BUILTIN (482851, 1, 46); // precache_file
	I (OFS_PARM0) = QS ("gfx/dim_drct.lmp").id ();
	QCPP_BUILTIN (482853, 1, 46); // precache_file
	I (OFS_PARM0) = QS ("gfx/dim_ipx.lmp").id ();
	QCPP_BUILTIN (482855, 1, 46); // precache_file
	I (OFS_PARM0) = QS ("gfx/dim_tcp.lmp").id ();
	QCPP_BUILTIN (482857, 1, 46); // precache_file
	I (OFS_PARM0) = QS ("gfx/dim_mult.lmp").id ();
	QCPP_BUILTIN (482859, 1, 46); // precache_file
	I (OFS_PARM0) = QS ("gfx/mainmenu.lmp").id ();
	QCPP_BUILTIN (482861, 1, 46); // precache_file
	I (OFS_PARM0) = QS ("gfx/box_tl.lmp").id ();
	QCPP_BUILTIN (482863, 1, 46); // precache_file
	I (OFS_PARM0) = QS ("gfx/box_tm.lmp").id ();
	QCPP_BUILTIN (482865, 1, 46); // precache_file
	I (OFS_PARM0) = QS ("gfx/box_tr.lmp").id ();
	QCPP_BUILTIN (482867, 1, 46); // precache_file
	I (OFS_PARM0) = QS ("gfx/box_ml.lmp").id ();
	QCPP_BUILTIN (482869, 1, 46); // precache_file
	I (OFS_PARM0) = QS ("gfx/box_mm.lmp").id ();
	QCPP_BUILTIN (482871, 1, 46); // precache_file
	I (OFS_PARM0) = QS ("gfx/box_mm2.lmp").id ();
	QCPP_BUILTIN (482873, 1, 46); // precache_file
	I (OFS_PARM0) = QS ("gfx/box_mr.lmp").id ();
	QCPP_BUILTIN (482875, 1, 46); // precache_file
	I (OFS_PARM0) = QS ("gfx/box_bl.lmp").id ();
	QCPP_BUILTIN (482877, 1, 46); // precache_file
	I (OFS_PARM0) = QS ("gfx/box_bm.lmp").id ();
	QCPP_BUILTIN (482879, 1, 46); // precache_file
	I (OFS_PARM0) = QS ("gfx/box_br.lmp").id ();
	QCPP_BUILTIN (482881, 1, 46); // precache_file
	I (OFS_PARM0) = QS ("gfx/sp_menu.lmp").id ();
	QCPP_BUILTIN (482883, 1, 46); // precache_file
	I (OFS_PARM0) = QS ("gfx/ttl_sgl.lmp").id ();
	QCPP_BUILTIN (482885, 1, 46); // precache_file
	I (OFS_PARM0) = QS ("gfx/ttl_main.lmp").id ();
	QCPP_BUILTIN (482887, 1, 46); // precache_file
	I (OFS_PARM0) = QS ("gfx/ttl_cstm.lmp").id ();
	QCPP_BUILTIN (482889, 1, 46); // precache_file
	I (OFS_PARM0) = QS ("gfx/mp_menu.lmp").id ();
	QCPP_BUILTIN (482891, 1, 46); // precache_file
	I (OFS_PARM0) = QS ("gfx/netmen1.lmp").id ();
	QCPP_BUILTIN (482893, 1, 46); // precache_file
	I (OFS_PARM0) = QS ("gfx/netmen2.lmp").id ();
	QCPP_BUILTIN (482895, 1, 46); // precache_file
	I (OFS_PARM0) = QS ("gfx/netmen3.lmp").id ();
	QCPP_BUILTIN (482897, 1, 46); // precache_file
	I (OFS_PARM0) = QS ("gfx/netmen4.lmp").id ();
	QCPP_BUILTIN (482899, 1, 46); // precache_file
	I (OFS_PARM0) = QS ("gfx/netmen5.lmp").id ();
	QCPP_BUILTIN (482901, 1, 46); // precache_file
	I (OFS_PARM0) = QS ("gfx/sell.lmp").id ();
	QCPP_BUILTIN (482903, 1, 46); // precache_file
	I (OFS_PARM0) = QS ("gfx/help0.lmp").id ();
	QCPP_BUILTIN (482905, 1, 46); // precache_file
	I (OFS_PARM0) = QS ("gfx/help1.lmp").id ();
	QCPP_BUILTIN (482907, 1, 46); // precache_file
	I (OFS_PARM0) = QS ("gfx/help2.lmp").id ();
	QCPP_BUILTIN (482909, 1, 46); // precache_file
	I (OFS_PARM0) = QS ("gfx/help3.lmp").id ();
	QCPP_BUILTIN (482911, 1, 46); // precache_file
	I (OFS_PARM0) = QS ("gfx/help4.lmp").id ();
	QCPP_BUILTIN (482913, 1, 46); // precache_file
	I (OFS_PARM0) = QS ("gfx/help5.lmp").id ();
	QCPP_BUILTIN (482915, 1, 46); // precache_file
	I (OFS_PARM0) = QS ("gfx/pause.lmp").id ();
	QCPP_BUILTIN (482917, 1, 46); // precache_file
	I (OFS_PARM0) = QS ("gfx/loading.lmp").id ();
	QCPP_BUILTIN (482919, 1, 46); // precache_file
	I (OFS_PARM0) = QS ("gfx/p_option.lmp").id ();
	QCPP_BUILTIN (482921, 1, 46); // precache_file
	I (OFS_PARM0) = QS ("gfx/p_load.lmp").id ();
	QCPP_BUILTIN (482923, 1, 46); // precache_file
	I (OFS_PARM0) = QS ("gfx/p_save.lmp").id ();
	QCPP_BUILTIN (482925, 1, 46); // precache_file
	I (OFS_PARM0) = QS ("gfx/p_multi.lmp").id ();
	QCPP_BUILTIN (482927, 1, 46); // precache_file
	bi::precache_sound (QS ("misc/menu1.wav"));
	bi::precache_sound (QS ("misc/menu2.wav"));
	bi::precache_sound (QS ("misc/menu3.wav"));
	bi::precache_sound (QS ("ambience/water1.wav"));
	bi::precache_sound (QS ("ambience/wind2.wav"));
	I (OFS_PARM0) = QS ("maps/start.bsp").id ();
	QCPP_BUILTIN (482939, 1, 46); // precache_file
	I (OFS_PARM0) = QS ("gfx/pop.lmp").id ();
	QCPP_BUILTIN (482941, 1, 53); // precache_file2
}

// ad/ad_world.qc:292
void ad_worldspawn (Ent self)
{
	QCPP_FN (ad_worldspawn);
	bi::dprint (QS ("\333\327\317\322\314\304\323\320\301\327\316\335 function started ...\n"));
	G->ad_lastspawn = G->world;
	qc::ad_InitBodyQue ();
	G->ad_developer = bi::cvar (QS ("developer"));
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
	bi::precache_sound (QS ("weapons/r_exp3.wav"));
	// spike gun
	bi::precache_sound (QS ("weapons/rocket1i.wav"));
	// Rocket launcher!?!
	bi::precache_sound (QS ("weapons/sgun1.wav"));
	// Original SG (reduced hiss/noise)
	bi::precache_sound (QS ("weapons/sg1.wav"));
	// New SG (with shell casing)
	bi::precache_sound (QS ("weapons/sg2.wav"));
	// ricochet (used in c code)
	bi::precache_sound (QS ("weapons/ric1.wav"));
	// ricochet (used in c code)
	bi::precache_sound (QS ("weapons/ric2.wav"));
	// ricochet (used in c code)
	bi::precache_sound (QS ("weapons/ric3.wav"));
	// super spikes
	bi::precache_sound (QS ("weapons/spike2.wav"));
	// spikes tink (used in c code)
	bi::precache_sound (QS ("weapons/tink1.wav"));
	// grenade launcher
	bi::precache_sound (QS ("weapons/grenade.wav"));
	// MONSTER grenade launcher
	bi::precache_sound (QS ("weapons/gl_loadshort.wav"));
	// grenade bounce
	bi::precache_sound (QS ("weapons/bounce.wav"));
	// Original SSG (reduced hiss/noise)
	bi::precache_sound (QS ("weapons/ssg1.wav"));
	// Projectile shells or Shotgun upgrade
	bi::precache_sound (QS ("weapons/ssg2.wav"));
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
	bi::precache_sound (QS ("demon/dland2.wav"));
	// landing splash
	bi::precache_sound (QS ("misc/h2ohit1.wav"));
	// item respawn sound
	bi::precache_sound (Str (G->ad_SOUND_RESPAWN));
	// player jump
	bi::precache_sound (Str (G->ad_SOUND_PLAYER_JUMP));
	// player landing
	bi::precache_sound (QS ("player/land.wav"));
	// player hurt landing
	bi::precache_sound (QS ("player/land2.wav"));
	// drowning pain
	bi::precache_sound (QS ("player/drown1.wav"));
	// drowning pain
	bi::precache_sound (QS ("player/drown2.wav"));
	// gasping for air
	bi::precache_sound (QS ("player/gasp1.wav"));
	// taking breath
	bi::precache_sound (QS ("player/gasp2.wav"));
	// drowning death
	bi::precache_sound (QS ("player/h2odeath.wav"));
	// Empty sound
	bi::precache_sound (Str (G->ad_SOUND_EMPTY));
	// talk message/trigger
	bi::precache_sound (Str (G->ad_SOUND_TALK));
	// telefrag
	bi::precache_sound (QS ("player/teledth1.wav"));
	// teleport sounds
	bi::precache_sound (QS ("misc/r_tele1.wav"));
	bi::precache_sound (QS ("misc/r_tele2.wav"));
	bi::precache_sound (QS ("misc/r_tele3.wav"));
	bi::precache_sound (QS ("misc/r_tele4.wav"));
	bi::precache_sound (QS ("misc/r_tele5.wav"));
	// ammo pick up
	bi::precache_sound (QS ("weapons/lock4.wav"));
	// weapon up
	bi::precache_sound (QS ("weapons/pkup.wav"));
	// armor up
	bi::precache_sound (QS ("items/armor1.wav"));
	// lightning
	bi::precache_sound (QS ("weapons/lhit.wav"));
	// lightning start
	bi::precache_sound (QS ("weapons/lstart.wav"));
	// Shotgun shell falling to floor
	bi::precache_sound (QS ("weapons/shellc.wav"));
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
	bi::precache_sound (QS ("misc/power.wav"));
	// Used for players only
	bi::precache_sound (QS ("player/gib.wav"));
	// Used for monsters and players (sounds player)
	bi::precache_sound (Str (G->ad_GIB_SOUND_UDEATH));
	// Exit sound for client disconnect
	bi::precache_sound (QS ("player/tornoff2.wav"));
	bi::precache_sound (QS ("player/pain1.wav"));
	bi::precache_sound (QS ("player/pain2.wav"));
	bi::precache_sound (QS ("player/pain3.wav"));
	bi::precache_sound (QS ("player/pain4.wav"));
	bi::precache_sound (QS ("player/pain5.wav"));
	bi::precache_sound (QS ("player/pain6.wav"));
	bi::precache_sound (QS ("player/death1.wav"));
	bi::precache_sound (QS ("player/death2.wav"));
	bi::precache_sound (QS ("player/death3.wav"));
	bi::precache_sound (QS ("player/death4.wav"));
	bi::precache_sound (QS ("player/death5.wav"));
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
	bi::precache_sound (QS ("player/h2ojump.wav"));
	// player enter slime
	bi::precache_sound (QS ("player/slimbrn2.wav"));
	// player enter water
	bi::precache_sound (QS ("player/inh2o.wav"));
	// player enter lava
	bi::precache_sound (QS ("player/inlava.wav"));
	// leaving water sound
	bi::precache_sound (QS ("misc/outwater.wav"));
	// lava burn
	bi::precache_sound (QS ("player/lburn1.wav"));
	// lava burn
	bi::precache_sound (QS ("player/lburn2.wav"));
	// swimming
	bi::precache_sound (QS ("misc/water1.wav"));
	// swimming
	bi::precache_sound (QS ("misc/water2.wav"));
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
	bi::precache_model (QS ("progs/bolt.mdl"));
	// for lightning gun
	bi::precache_model (QS ("progs/bolt2.mdl"));
	// for boss shock
	bi::precache_model (QS ("progs/bolt3.mdl"));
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
		G->ad_ext_dppart = bi::ad_checkextension (QS ("DP_SV_POINTPARTICLES").id ());
		G->ad_ext_ftepart = bi::ad_checkextension (QS ("FTE_SV_POINTPARTICLES").id ());
		G->ad_ext_dpfog = bi::ad_checkextension (QS ("DP_GFX_FOG").id ());
		G->ad_ext_dpsurf = bi::ad_checkextension (QS ("DP_QC_GETSURFACE").id ());
		G->ad_ext_dprain = bi::ad_checkextension (QS ("DP_TE_PARTICLERAIN").id ());
		G->ad_ext_dpsnow = bi::ad_checkextension (QS ("DP_TE_PARTICLESNOW").id ());
		if (G->ad_ext_dprain || G->ad_ext_dpsnow)
		{
			G->ad_weathersys = 1.0f;
		}
		G->ad_ext_dprot = bi::ad_checkextension (QS ("DP_SV_ROTATINGBMODEL").id ());
		G->ad_ext_fteskin = bi::ad_checkextension (QS ("FTE_ENT_SKIN_CONTENTS").id ());
		G->ad_ext_frikfile = bi::ad_checkextension (QS ("FRIK_FILE").id ());
		G->ad_ext_ftestrings = bi::ad_checkextension (QS ("FTE_STRINGS").id ());
		G->ad_ext_sprintf = bi::ad_checkextension (QS ("DP_QC_SPRINTF").id ());
		if (bi::cvar (QS ("scratch1")) < 0.0f)
		{
			bi::cvar_set (QS ("cl_nocsqc"), QS ("1"));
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
	bi::dprint (QS ("\n\333\305\316\307\311\316\305\335 "));
	if (G->ad_engine == qk::ad_ENG_FITZ)
	{
		bi::dprint (QS ("Fitz Compatible\n"));
	}
	else if (G->ad_engine == qk::ad_ENG_DPEXT)
	{
		bi::dprint (QS ("Advanced Engine\n"));
	}
	else
	{
		bi::dprint (QS ("Unknown\n"));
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
	if (QCPP_SEQ (self->model, QS ("maps/e1m8.bsp")))
	{
		G->ad_map_gravity = 100.0f;
	}
	bi::cvar_set (QS ("sv_gravity"), Str (QI (bi::ftos (G->ad_map_gravity).bits ())));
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
	G->ad_configflag = bi::cvar (QS ("temp1"));
	qc::ad_sycn_worldspawn (self);
	G->ad_temp1flag = G->ad_configflag;
	bi::dprint (QS ("\333\327\317\322\314\304\335 TEMP1 + Worldspawn ("));
	bi::dprint (bi::ftos (G->ad_temp1flag));
	bi::dprint (QS (")\n"));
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
		bi::dprint (QS ("\333\327\317\322\314\304\335 Max particles ("));
		bi::dprint (bi::ftos (G->ad_part_max));
		bi::dprint (QS (")\n"));
		// Setup intial particle chain
		qc::ad_setup_particlechain ();
	}
	if (G->ad_ext_ftepart == 1.0f)
	{
		if (qc::ad_query_configflag (qk::ad_SVR_SPRPARTON) == qk::ad_SVR_SPRPARTON)
		{
			bi::particleeffectnum (QS ("effectvanilla.txt"));
			G->ad_ext_ftepart = 0.0f;
			G->ad_ext_dppart = 0.0f;
			G->ad_weathersys = 0.0f;
		}
		else
		{
			G->ad_ext_ftepart = 1.0f;
			G->ad_ext_dppart = 1.0f;
			if (bi::ad_checkextension (QS ("FTE_PART_NAMESPACE_EFFECTINFO").id ()) != 0.0f)
			{
				bi::particleeffectnum (QS ("effectinfo.txt"));
				bi::particleeffectnum (QS ("fte_weather.cfg"));
			}
		}
	}
	qc::ad_light_style_boundary ();
	bi::dprint (QS ("\333\327\317\322\314\304\335 Switchable lights start ("));
	bi::dprint (bi::ftos (G->ad_mapstyle_start));
	bi::dprint (QS (")\n"));
	bi::dprint (QS ("\333\327\317\322\314\304\335 Setup Light style array\n"));
	qc::ad_light_style_setuparray ();
	bi::dprint (QS ("\333\327\317\322\314\304\335 Setup Pendulum vector array\n"));
	qc::ad_pendulum_setuparray ();
	bi::dprint (QS ("\333\327\317\322\314\304\335 Setup Map Var bitflag array\n"));
	qc::ad_mapvar_setuparray ();
	bi::dprint (QS ("\333\327\317\322\314\304\335 Setup Shadow lightstyle array\n"));
	qc::ad_switch_shadow_setuparray ();
}

// ad/ad_world.qc:806
void ad_StartFrame ()
{
	QCPP_FN (ad_StartFrame);
	G->ad_skill = bi::cvar (QS ("skill"));
	G->ad_developer = bi::cvar (QS ("developer"));
	G->teamplay = bi::cvar (QS ("teamplay"));
	G->coop = bi::cvar (QS ("coop"));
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
	QCPP_FN (ad_InitBodyQue);
	float ad_num = 0.0f;
	float ad_numBodies = 10.0f;
	int ad_prev = G->world.ofs ();
	G->ad_bodyque_head = G->world;
	while (frame.turn () && (ad_num < ad_numBodies))
	{
		int ad_e = bi::spawn ().ofs ();
		Ent (ad_e).set (&qfields::classname, QS ("bodyque"));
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
	QCPP_FN (ad_CopyToBodyQue);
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
	QCPP_FN (ad_item_weapon);
	bi::remove (self);
}

// ad/ad_world.qc:893
void ad_misc_noisemaker (Ent self)
{
	QCPP_FN (ad_misc_noisemaker);
	bi::remove (self);
}

// ad/ad_world.qc:894
void ad_noclass (Ent self)
{
	QCPP_FN (ad_noclass);
	bi::remove (self);
}

// ad/ad_world.qc:896
void ad_test_fodder (Ent self)
{
	QCPP_FN (ad_test_fodder);
	bi::remove (self);
}

// ad/ad_world.qc:897
void ad_test_goaway (Ent self)
{
	QCPP_FN (ad_test_goaway);
	bi::remove (self);
}

// ad/ad_world.qc:898
void ad_test_spawn (Ent self)
{
	QCPP_FN (ad_test_spawn);
	bi::remove (self);
}

// ad/ad_world.qc:899
void ad_test_teleport (Ent self)
{
	QCPP_FN (ad_test_teleport);
	bi::remove (self);
}

// ad/ad_world.qc:901
void ad_testplayerstart (Ent self)
{
	QCPP_FN (ad_testplayerstart);
	bi::remove (self);
}

// ad/ad_world.qc:902
void ad_viewthing (Ent self)
{
	QCPP_FN (ad_viewthing);
	bi::remove (self);
}

// ad/ad_world.qc:909
void ad_trigger_onlyregistered_touch ()
{
	QCPP_FN (ad_trigger_onlyregistered_touch);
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
	if (bi::cvar (QS ("registered")) != 0.0f)
	{
		self.set (&qfields::message, QS (""));
		qc::ad_SUB_UseTargets ();
		bi::remove (G->self);
		return;
	}
	if (QI (QCPP_SNE (self->message, QS (""))))
	{
		qc::ad_centerprint (G->other, self->message);
		qc::sound (G->other, qk::CHAN_BODY, Str (G->ad_SOUND_TALK), 1.0f, qk::ATTN_NORM);
	}
}

// ad/ad_world.qc:929
void ad_trigger_onlyregistered (Ent self)
{
	QCPP_FN (ad_trigger_onlyregistered);
	qc::ad_InitTrigger (self);
	self.set (&qfields::touch, game::Fn (fnum::ad_trigger_onlyregistered_touch));
}

// ad/ad_world.qc:938
void ad_dpcompiler_errors ()
{
	QCPP_FN (ad_dpcompiler_errors);
	G->ad_worldstatus = QS ("");
	G->ad_gettaginfo_parent = 0.0f;
	G->ad_gettaginfo_name = QS ("");
	G->ad_gettaginfo_offset = glm::vec3 (0.0f, 0.0f, 0.0f);
	G->ad_gettaginfo_forward = glm::vec3 (0.0f, 0.0f, 0.0f);
	G->ad_gettaginfo_right = glm::vec3 (0.0f, 0.0f, 0.0f);
	G->ad_gettaginfo_up = glm::vec3 (0.0f, 0.0f, 0.0f);
	G->ad_trace_dpstartcontents = 0.0f;
	G->ad_trace_dphitcontents = 0.0f;
	G->ad_trace_dphitq3surfaceflags = 0.0f;
	G->ad_trace_dphittexturename = QS ("");
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
