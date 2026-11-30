// ad_world.cpp -- the game code of QuakeC's ad/ad_world.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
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
namespace g
{
} // namespace g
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
namespace qb
{
constexpr int dprint = 22;
constexpr int cvar = 38;
constexpr int precache_sound = 18;
constexpr int precache_model = 19;
constexpr int ad_checkextension = 9669;
constexpr int cvar_set = 49;
constexpr int addstat = 9662;
constexpr int ftos = 23;
constexpr int particleeffectnum = 9676;
constexpr int spawn = 13;
constexpr int setorigin = 3;
constexpr int setsize = 5;
constexpr int remove = 14;
} // namespace qb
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
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// ad/ad_world.qc:21
void ad_main ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_main, 2);
	// dprint ("\b[MAIN]\b function started ...\n");
	I(OFS_PARM0) = QSTR(67670, "...... function started ...\n");
	QCPP_BUILTIN(482801, 1, 22); // dprint
	// precache_file ("progs.dat");
	I(OFS_PARM0) = QSTR(67671, "progs.dat");
	QCPP_BUILTIN(482803, 1, 46); // precache_file
	// precache_file ("gfx.wad");
	I(OFS_PARM0) = QSTR(67672, "gfx.wad");
	QCPP_BUILTIN(482805, 1, 46); // precache_file
	// precache_file ("quake.rc");
	I(OFS_PARM0) = QSTR(67673, "quake.rc");
	QCPP_BUILTIN(482807, 1, 46); // precache_file
	// precache_file ("default.cfg");
	I(OFS_PARM0) = QSTR(67674, "default.cfg");
	QCPP_BUILTIN(482809, 1, 46); // precache_file
	// precache_file ("end1.bin");
	I(OFS_PARM0) = QSTR(67675, "end1.bin");
	QCPP_BUILTIN(482811, 1, 46); // precache_file
	// precache_file2 ("end2.bin");
	I(OFS_PARM0) = QSTR(67676, "end2.bin");
	QCPP_BUILTIN(482813, 1, 53); // precache_file2
	// precache_file ("gfx/palette.lmp");
	I(OFS_PARM0) = QSTR(67677, "gfx/palette.lmp");
	QCPP_BUILTIN(482815, 1, 46); // precache_file
	// precache_file ("gfx/colormap.lmp");
	I(OFS_PARM0) = QSTR(67678, "gfx/colormap.lmp");
	QCPP_BUILTIN(482817, 1, 46); // precache_file
	// precache_file2 ("gfx/pop.lmp");
	I(OFS_PARM0) = QSTR(67679, "gfx/pop.lmp");
	QCPP_BUILTIN(482819, 1, 53); // precache_file2
	// precache_file ("gfx/complete.lmp");
	I(OFS_PARM0) = QSTR(67680, "gfx/complete.lmp");
	QCPP_BUILTIN(482821, 1, 46); // precache_file
	// precache_file ("gfx/inter.lmp");
	I(OFS_PARM0) = QSTR(67681, "gfx/inter.lmp");
	QCPP_BUILTIN(482823, 1, 46); // precache_file
	// precache_file ("gfx/ranking.lmp");
	I(OFS_PARM0) = QSTR(67682, "gfx/ranking.lmp");
	QCPP_BUILTIN(482825, 1, 46); // precache_file
	// precache_file ("gfx/vidmodes.lmp");
	I(OFS_PARM0) = QSTR(67683, "gfx/vidmodes.lmp");
	QCPP_BUILTIN(482827, 1, 46); // precache_file
	// precache_file ("gfx/finale.lmp");
	I(OFS_PARM0) = QSTR(67684, "gfx/finale.lmp");
	QCPP_BUILTIN(482829, 1, 46); // precache_file
	// precache_file ("gfx/conback.lmp");
	I(OFS_PARM0) = QSTR(67685, "gfx/conback.lmp");
	QCPP_BUILTIN(482831, 1, 46); // precache_file
	// precache_file ("gfx/qplaque.lmp");
	I(OFS_PARM0) = QSTR(67686, "gfx/qplaque.lmp");
	QCPP_BUILTIN(482833, 1, 46); // precache_file
	// precache_file ("gfx/menudot1.lmp");
	I(OFS_PARM0) = QSTR(67687, "gfx/menudot1.lmp");
	QCPP_BUILTIN(482835, 1, 46); // precache_file
	// precache_file ("gfx/menudot2.lmp");
	I(OFS_PARM0) = QSTR(67688, "gfx/menudot2.lmp");
	QCPP_BUILTIN(482837, 1, 46); // precache_file
	// precache_file ("gfx/menudot3.lmp");
	I(OFS_PARM0) = QSTR(67689, "gfx/menudot3.lmp");
	QCPP_BUILTIN(482839, 1, 46); // precache_file
	// precache_file ("gfx/menudot4.lmp");
	I(OFS_PARM0) = QSTR(67690, "gfx/menudot4.lmp");
	QCPP_BUILTIN(482841, 1, 46); // precache_file
	// precache_file ("gfx/menudot5.lmp");
	I(OFS_PARM0) = QSTR(67691, "gfx/menudot5.lmp");
	QCPP_BUILTIN(482843, 1, 46); // precache_file
	// precache_file ("gfx/menudot6.lmp");
	I(OFS_PARM0) = QSTR(67692, "gfx/menudot6.lmp");
	QCPP_BUILTIN(482845, 1, 46); // precache_file
	// precache_file ("gfx/menuplyr.lmp");
	I(OFS_PARM0) = QSTR(67693, "gfx/menuplyr.lmp");
	QCPP_BUILTIN(482847, 1, 46); // precache_file
	// precache_file ("gfx/bigbox.lmp");
	I(OFS_PARM0) = QSTR(67694, "gfx/bigbox.lmp");
	QCPP_BUILTIN(482849, 1, 46); // precache_file
	// precache_file ("gfx/dim_modm.lmp");
	I(OFS_PARM0) = QSTR(67695, "gfx/dim_modm.lmp");
	QCPP_BUILTIN(482851, 1, 46); // precache_file
	// precache_file ("gfx/dim_drct.lmp");
	I(OFS_PARM0) = QSTR(67696, "gfx/dim_drct.lmp");
	QCPP_BUILTIN(482853, 1, 46); // precache_file
	// precache_file ("gfx/dim_ipx.lmp");
	I(OFS_PARM0) = QSTR(67697, "gfx/dim_ipx.lmp");
	QCPP_BUILTIN(482855, 1, 46); // precache_file
	// precache_file ("gfx/dim_tcp.lmp");
	I(OFS_PARM0) = QSTR(67698, "gfx/dim_tcp.lmp");
	QCPP_BUILTIN(482857, 1, 46); // precache_file
	// precache_file ("gfx/dim_mult.lmp");
	I(OFS_PARM0) = QSTR(67699, "gfx/dim_mult.lmp");
	QCPP_BUILTIN(482859, 1, 46); // precache_file
	// precache_file ("gfx/mainmenu.lmp");
	I(OFS_PARM0) = QSTR(67700, "gfx/mainmenu.lmp");
	QCPP_BUILTIN(482861, 1, 46); // precache_file
	// precache_file ("gfx/box_tl.lmp");
	I(OFS_PARM0) = QSTR(67701, "gfx/box_tl.lmp");
	QCPP_BUILTIN(482863, 1, 46); // precache_file
	// precache_file ("gfx/box_tm.lmp");
	I(OFS_PARM0) = QSTR(67702, "gfx/box_tm.lmp");
	QCPP_BUILTIN(482865, 1, 46); // precache_file
	// precache_file ("gfx/box_tr.lmp");
	I(OFS_PARM0) = QSTR(67703, "gfx/box_tr.lmp");
	QCPP_BUILTIN(482867, 1, 46); // precache_file
	// precache_file ("gfx/box_ml.lmp");
	I(OFS_PARM0) = QSTR(67704, "gfx/box_ml.lmp");
	QCPP_BUILTIN(482869, 1, 46); // precache_file
	// precache_file ("gfx/box_mm.lmp");
	I(OFS_PARM0) = QSTR(67705, "gfx/box_mm.lmp");
	QCPP_BUILTIN(482871, 1, 46); // precache_file
	// precache_file ("gfx/box_mm2.lmp");
	I(OFS_PARM0) = QSTR(67706, "gfx/box_mm2.lmp");
	QCPP_BUILTIN(482873, 1, 46); // precache_file
	// precache_file ("gfx/box_mr.lmp");
	I(OFS_PARM0) = QSTR(67707, "gfx/box_mr.lmp");
	QCPP_BUILTIN(482875, 1, 46); // precache_file
	// precache_file ("gfx/box_bl.lmp");
	I(OFS_PARM0) = QSTR(67708, "gfx/box_bl.lmp");
	QCPP_BUILTIN(482877, 1, 46); // precache_file
	// precache_file ("gfx/box_bm.lmp");
	I(OFS_PARM0) = QSTR(67709, "gfx/box_bm.lmp");
	QCPP_BUILTIN(482879, 1, 46); // precache_file
	// precache_file ("gfx/box_br.lmp");
	I(OFS_PARM0) = QSTR(67710, "gfx/box_br.lmp");
	QCPP_BUILTIN(482881, 1, 46); // precache_file
	// precache_file ("gfx/sp_menu.lmp");
	I(OFS_PARM0) = QSTR(67711, "gfx/sp_menu.lmp");
	QCPP_BUILTIN(482883, 1, 46); // precache_file
	// precache_file ("gfx/ttl_sgl.lmp");
	I(OFS_PARM0) = QSTR(67712, "gfx/ttl_sgl.lmp");
	QCPP_BUILTIN(482885, 1, 46); // precache_file
	// precache_file ("gfx/ttl_main.lmp");
	I(OFS_PARM0) = QSTR(67713, "gfx/ttl_main.lmp");
	QCPP_BUILTIN(482887, 1, 46); // precache_file
	// precache_file ("gfx/ttl_cstm.lmp");
	I(OFS_PARM0) = QSTR(67714, "gfx/ttl_cstm.lmp");
	QCPP_BUILTIN(482889, 1, 46); // precache_file
	// precache_file ("gfx/mp_menu.lmp");
	I(OFS_PARM0) = QSTR(67715, "gfx/mp_menu.lmp");
	QCPP_BUILTIN(482891, 1, 46); // precache_file
	// precache_file ("gfx/netmen1.lmp");
	I(OFS_PARM0) = QSTR(67716, "gfx/netmen1.lmp");
	QCPP_BUILTIN(482893, 1, 46); // precache_file
	// precache_file ("gfx/netmen2.lmp");
	I(OFS_PARM0) = QSTR(67717, "gfx/netmen2.lmp");
	QCPP_BUILTIN(482895, 1, 46); // precache_file
	// precache_file ("gfx/netmen3.lmp");
	I(OFS_PARM0) = QSTR(67718, "gfx/netmen3.lmp");
	QCPP_BUILTIN(482897, 1, 46); // precache_file
	// precache_file ("gfx/netmen4.lmp");
	I(OFS_PARM0) = QSTR(67719, "gfx/netmen4.lmp");
	QCPP_BUILTIN(482899, 1, 46); // precache_file
	// precache_file ("gfx/netmen5.lmp");
	I(OFS_PARM0) = QSTR(67720, "gfx/netmen5.lmp");
	QCPP_BUILTIN(482901, 1, 46); // precache_file
	// precache_file ("gfx/sell.lmp");
	I(OFS_PARM0) = QSTR(67721, "gfx/sell.lmp");
	QCPP_BUILTIN(482903, 1, 46); // precache_file
	// precache_file ("gfx/help0.lmp");
	I(OFS_PARM0) = QSTR(67722, "gfx/help0.lmp");
	QCPP_BUILTIN(482905, 1, 46); // precache_file
	// precache_file ("gfx/help1.lmp");
	I(OFS_PARM0) = QSTR(67723, "gfx/help1.lmp");
	QCPP_BUILTIN(482907, 1, 46); // precache_file
	// precache_file ("gfx/help2.lmp");
	I(OFS_PARM0) = QSTR(67724, "gfx/help2.lmp");
	QCPP_BUILTIN(482909, 1, 46); // precache_file
	// precache_file ("gfx/help3.lmp");
	I(OFS_PARM0) = QSTR(67725, "gfx/help3.lmp");
	QCPP_BUILTIN(482911, 1, 46); // precache_file
	// precache_file ("gfx/help4.lmp");
	I(OFS_PARM0) = QSTR(67726, "gfx/help4.lmp");
	QCPP_BUILTIN(482913, 1, 46); // precache_file
	// precache_file ("gfx/help5.lmp");
	I(OFS_PARM0) = QSTR(67727, "gfx/help5.lmp");
	QCPP_BUILTIN(482915, 1, 46); // precache_file
	// precache_file ("gfx/pause.lmp");
	I(OFS_PARM0) = QSTR(67728, "gfx/pause.lmp");
	QCPP_BUILTIN(482917, 1, 46); // precache_file
	// precache_file ("gfx/loading.lmp");
	I(OFS_PARM0) = QSTR(67729, "gfx/loading.lmp");
	QCPP_BUILTIN(482919, 1, 46); // precache_file
	// precache_file ("gfx/p_option.lmp");
	I(OFS_PARM0) = QSTR(67730, "gfx/p_option.lmp");
	QCPP_BUILTIN(482921, 1, 46); // precache_file
	// precache_file ("gfx/p_load.lmp");
	I(OFS_PARM0) = QSTR(67731, "gfx/p_load.lmp");
	QCPP_BUILTIN(482923, 1, 46); // precache_file
	// precache_file ("gfx/p_save.lmp");
	I(OFS_PARM0) = QSTR(67732, "gfx/p_save.lmp");
	QCPP_BUILTIN(482925, 1, 46); // precache_file
	// precache_file ("gfx/p_multi.lmp");
	I(OFS_PARM0) = QSTR(67733, "gfx/p_multi.lmp");
	QCPP_BUILTIN(482927, 1, 46); // precache_file
	// precache_sound ("misc/menu1.wav");
	I(OFS_PARM0) = QSTR(61125, "misc/menu1.wav");
	QCPP_BUILTIN(482929, 1, 18); // precache_sound
	// precache_sound ("misc/menu2.wav");
	I(OFS_PARM0) = QSTR(61126, "misc/menu2.wav");
	QCPP_BUILTIN(482931, 1, 18); // precache_sound
	// precache_sound ("misc/menu3.wav");
	I(OFS_PARM0) = QSTR(61127, "misc/menu3.wav");
	QCPP_BUILTIN(482933, 1, 18); // precache_sound
	// precache_sound ("ambience/water1.wav");
	I(OFS_PARM0) = QSTR(61128, "ambience/water1.wav");
	QCPP_BUILTIN(482935, 1, 18); // precache_sound
	// precache_sound ("ambience/wind2.wav");
	I(OFS_PARM0) = QSTR(61129, "ambience/wind2.wav");
	QCPP_BUILTIN(482937, 1, 18); // precache_sound
	// precache_file ("maps/start.bsp");
	I(OFS_PARM0) = QSTR(53881, "maps/start.bsp");
	QCPP_BUILTIN(482939, 1, 46); // precache_file
	// precache_file2 ("gfx/pop.lmp");
	I(OFS_PARM0) = QSTR(67679, "gfx/pop.lmp");
	QCPP_BUILTIN(482941, 1, 53); // precache_file2
	// };
}

// ad/ad_world.qc:292
void ad_worldspawn ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_worldspawn, 2);
	const Ent self = game::self ();
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	int t0;
	// dprint ("\b[WORLDSPAWN]\b function started ...\n");
	QBUILTIN(qb::dprint, QSTR(67734, "............ function started ...\n"));
	// ad_lastspawn = world;
	G->ad_lastspawn = G->world;
	// ad_InitBodyQue ();
	qc::ad_InitBodyQue();
	// ad_developer = cvar("developer");
	G->ad_developer = QBUILTINF(qb::cvar, QSTR(51092, "developer"));
	// self.ad_classtype = ad_CT_WORLD;
	self.set (&qfields::ad_classtype, G->TRUE_);
	// ad_mod_version = 1.80;
	G->ad_mod_version = 1.79999995f;
	// ad_mod_patch = 1;
	G->ad_mod_patch = 1.0f;
	// ad_mod_beta = 0;
	G->ad_mod_beta = 0.0f;
	// if (self.angles_y != 0) self.angles = '0 0 0';
	if (self->angles.y != 0.0f)
	{
		self.set (&qfields::angles, glm::vec3(0.0f, 0.0f, 0.0f));
	}
	// ad_Client_SyncEvilmode();
	qc::ad_Client_SyncEvilmode();
	// precache_sound ("weapons/r_exp3.wav");  // Hardcoded Explosion (null)
	QBUILTIN(qb::precache_sound, QSTR(55486, "weapons/r_exp3.wav"));
	// precache_sound ("weapons/rocket1i.wav"); // spike gun
	QBUILTIN(qb::precache_sound, QSTR(56741, "weapons/rocket1i.wav"));
	// precache_sound ("weapons/sgun1.wav");  // Rocket launcher!?!
	QBUILTIN(qb::precache_sound, QSTR(56737, "weapons/sgun1.wav"));
	// precache_sound ("weapons/sg1.wav");   // Original SG (reduced hiss/noise)
	QBUILTIN(qb::precache_sound, QSTR(67735, "weapons/sg1.wav"));
	// precache_sound ("weapons/sg2.wav");   // New SG (with shell casing)
	QBUILTIN(qb::precache_sound, QSTR(67736, "weapons/sg2.wav"));
	// precache_sound ("weapons/ric1.wav");  // ricochet (used in c code)
	QBUILTIN(qb::precache_sound, QSTR(56971, "weapons/ric1.wav"));
	// precache_sound ("weapons/ric2.wav");  // ricochet (used in c code)
	QBUILTIN(qb::precache_sound, QSTR(56972, "weapons/ric2.wav"));
	// precache_sound ("weapons/ric3.wav");  // ricochet (used in c code)
	QBUILTIN(qb::precache_sound, QSTR(56973, "weapons/ric3.wav"));
	// precache_sound ("weapons/spike2.wav");  // super spikes
	QBUILTIN(qb::precache_sound, QSTR(56731, "weapons/spike2.wav"));
	// precache_sound ("weapons/tink1.wav");  // spikes tink (used in c code)
	QBUILTIN(qb::precache_sound, QSTR(54603, "weapons/tink1.wav"));
	// precache_sound ("weapons/grenade.wav");  // grenade launcher
	QBUILTIN(qb::precache_sound, QSTR(56878, "weapons/grenade.wav"));
	// precache_sound ("weapons/gl_loadshort.wav");// MONSTER grenade launcher
	QBUILTIN(qb::precache_sound, QSTR(67668, "weapons/gl_loadshort.wav"));
	// precache_sound ("weapons/bounce.wav");  // grenade bounce
	QBUILTIN(qb::precache_sound, QSTR(54643, "weapons/bounce.wav"));
	// precache_sound ("weapons/ssg1.wav");  // Original SSG (reduced hiss/noise)
	QBUILTIN(qb::precache_sound, QSTR(67737, "weapons/ssg1.wav"));
	// precache_sound ("weapons/ssg2.wav");  // Projectile shells or Shotgun upgrade
	QBUILTIN(qb::precache_sound, QSTR(67738, "weapons/ssg2.wav"));
	// precache_sound (ad_SOUND_PLASMA_LOAD);   // plasma load (eliminator)
	QBUILTIN(qb::precache_sound, G->ad_SOUND_PLASMA_LOAD);
	// precache_sound (ad_SOUND_PLASMA_FIRE);   // Player PG (eliminator)
	QBUILTIN(qb::precache_sound, G->ad_SOUND_PLASMA_FIRE);
	// precache_sound (ad_SOUND_PLASMA_HIT);   // New fire/impact sounds
	QBUILTIN(qb::precache_sound, G->ad_SOUND_PLASMA_HIT);
	// precache_sound (ad_SOUND_MISFIRE);    // Weapon jams/noammo/broken
	QBUILTIN(qb::precache_sound, G->ad_SOUND_MISFIRE);
	// precache_sound (ad_SOUND_REXP3);    // Original explosion
	QBUILTIN(qb::precache_sound, G->ad_SOUND_REXP3);
	// precache_sound (ad_SOUND_RESIST_ROCKET);  // Resist Rockets
	QBUILTIN(qb::precache_sound, G->ad_SOUND_RESIST_ROCKET);
	// precache_sound ("demon/dland2.wav");  // landing thud
	QBUILTIN(qb::precache_sound, QSTR(53818, "demon/dland2.wav"));
	// precache_sound ("misc/h2ohit1.wav");  // landing splash
	QBUILTIN(qb::precache_sound, QSTR(61168, "misc/h2ohit1.wav"));
	// precache_sound (ad_SOUND_RESPAWN);    // item respawn sound
	QBUILTIN(qb::precache_sound, G->ad_SOUND_RESPAWN);
	// precache_sound (ad_SOUND_PLAYER_JUMP);   // player jump
	QBUILTIN(qb::precache_sound, G->ad_SOUND_PLAYER_JUMP);
	// precache_sound ("player/land.wav");   // player landing
	QBUILTIN(qb::precache_sound, QSTR(53912, "player/land.wav"));
	// precache_sound ("player/land2.wav");  // player hurt landing
	QBUILTIN(qb::precache_sound, QSTR(56591, "player/land2.wav"));
	// precache_sound ("player/drown1.wav");  // drowning pain
	QBUILTIN(qb::precache_sound, QSTR(56801, "player/drown1.wav"));
	// precache_sound ("player/drown2.wav");  // drowning pain
	QBUILTIN(qb::precache_sound, QSTR(56802, "player/drown2.wav"));
	// precache_sound ("player/gasp1.wav");  // gasping for air
	QBUILTIN(qb::precache_sound, QSTR(54521, "player/gasp1.wav"));
	// precache_sound ("player/gasp2.wav");  // taking breath
	QBUILTIN(qb::precache_sound, QSTR(54522, "player/gasp2.wav"));
	// precache_sound ("player/h2odeath.wav");  // drowning death
	QBUILTIN(qb::precache_sound, QSTR(56814, "player/h2odeath.wav"));
	// precache_sound (ad_SOUND_EMPTY);    // Empty sound
	QBUILTIN(qb::precache_sound, G->ad_SOUND_EMPTY);
	// precache_sound (ad_SOUND_TALK);    // talk message/trigger
	QBUILTIN(qb::precache_sound, G->ad_SOUND_TALK);
	// precache_sound ("player/teledth1.wav");  // telefrag
	QBUILTIN(qb::precache_sound, QSTR(56800, "player/teledth1.wav"));
	// precache_sound ("misc/r_tele1.wav");  // teleport sounds
	QBUILTIN(qb::precache_sound, QSTR(56854, "misc/r_tele1.wav"));
	// precache_sound ("misc/r_tele2.wav");
	QBUILTIN(qb::precache_sound, QSTR(56855, "misc/r_tele2.wav"));
	// precache_sound ("misc/r_tele3.wav");
	QBUILTIN(qb::precache_sound, QSTR(56856, "misc/r_tele3.wav"));
	// precache_sound ("misc/r_tele4.wav");
	QBUILTIN(qb::precache_sound, QSTR(53948, "misc/r_tele4.wav"));
	// precache_sound ("misc/r_tele5.wav");
	QBUILTIN(qb::precache_sound, QSTR(56857, "misc/r_tele5.wav"));
	// precache_sound ("weapons/lock4.wav");  // ammo pick up
	QBUILTIN(qb::precache_sound, QSTR(53947, "weapons/lock4.wav"));
	// precache_sound ("weapons/pkup.wav");  // weapon up
	QBUILTIN(qb::precache_sound, QSTR(53931, "weapons/pkup.wav"));
	// precache_sound ("items/armor1.wav");  // armor up
	QBUILTIN(qb::precache_sound, QSTR(53900, "items/armor1.wav"));
	// precache_sound ("weapons/lhit.wav");  // lightning
	QBUILTIN(qb::precache_sound, QSTR(57012, "weapons/lhit.wav"));
	// precache_sound ("weapons/lstart.wav");  // lightning start
	QBUILTIN(qb::precache_sound, QSTR(57019, "weapons/lstart.wav"));
	// precache_sound ("weapons/shellc.wav");  // Shotgun shell falling to floor
	QBUILTIN(qb::precache_sound, QSTR(67669, "weapons/shellc.wav"));
	// precache_sound (ad_SOUND_ARTQUAD3);   // Quad firing
	QBUILTIN(qb::precache_sound, G->ad_SOUND_ARTQUAD3);
	// precache_sound (ad_SOUND_ARTPENT3);   // God mode on, taking damage
	QBUILTIN(qb::precache_sound, G->ad_SOUND_ARTPENT3);
	// precache_sound (ad_SOUND_ARTSHARP3);   // Sharp Shooter firing
	QBUILTIN(qb::precache_sound, G->ad_SOUND_ARTSHARP3);
	// precache_sound (ad_SOUND_ARTNAILP3);   // Nail Piercer firing
	QBUILTIN(qb::precache_sound, G->ad_SOUND_ARTNAILP3);
	// precache_sound (ad_SOUND_ARTBLASTBELT3);  // Blast belt active
	QBUILTIN(qb::precache_sound, G->ad_SOUND_ARTBLASTBELT3);
	// precache_sound (ad_SOUND_ARTLSHIELD3);   // Lava shield active
	QBUILTIN(qb::precache_sound, G->ad_SOUND_ARTLSHIELD3);
	// precache_sound ("misc/power.wav");   //lightning for boss
	QBUILTIN(qb::precache_sound, QSTR(55499, "misc/power.wav"));
	// precache_sound ("player/gib.wav");   // Used for players only
	QBUILTIN(qb::precache_sound, QSTR(56829, "player/gib.wav"));
	// precache_sound (ad_GIB_SOUND_UDEATH);   // Used for monsters and players (sounds player)
	QBUILTIN(qb::precache_sound, G->ad_GIB_SOUND_UDEATH);
	// precache_sound ("player/tornoff2.wav");  // Exit sound for client disconnect
	QBUILTIN(qb::precache_sound, QSTR(55763, "player/tornoff2.wav"));
	// precache_sound ("player/pain1.wav");
	QBUILTIN(qb::precache_sound, QSTR(56805, "player/pain1.wav"));
	// precache_sound ("player/pain2.wav");
	QBUILTIN(qb::precache_sound, QSTR(56806, "player/pain2.wav"));
	// precache_sound ("player/pain3.wav");
	QBUILTIN(qb::precache_sound, QSTR(56807, "player/pain3.wav"));
	// precache_sound ("player/pain4.wav");
	QBUILTIN(qb::precache_sound, QSTR(56808, "player/pain4.wav"));
	// precache_sound ("player/pain5.wav");
	QBUILTIN(qb::precache_sound, QSTR(56809, "player/pain5.wav"));
	// precache_sound ("player/pain6.wav");
	QBUILTIN(qb::precache_sound, QSTR(56810, "player/pain6.wav"));
	// precache_sound ("player/death1.wav");
	QBUILTIN(qb::precache_sound, QSTR(56815, "player/death1.wav"));
	// precache_sound ("player/death2.wav");
	QBUILTIN(qb::precache_sound, QSTR(56816, "player/death2.wav"));
	// precache_sound ("player/death3.wav");
	QBUILTIN(qb::precache_sound, QSTR(56817, "player/death3.wav"));
	// precache_sound ("player/death4.wav");
	QBUILTIN(qb::precache_sound, QSTR(56818, "player/death4.wav"));
	// precache_sound ("player/death5.wav");
	QBUILTIN(qb::precache_sound, QSTR(56819, "player/death5.wav"));
	// precache_sound(ad_SOUND_AXE_SWIPE1);   // Axe swipe 1
	QBUILTIN(qb::precache_sound, G->ad_SOUND_AXE_SWIPE1);
	// precache_sound(ad_SOUND_AXE_SWIPE2);   // Axe swipe 2
	QBUILTIN(qb::precache_sound, G->ad_SOUND_AXE_SWIPE2);
	// precache_sound(ad_SOUND_AXE_PLAYER);   // axe hit player
	QBUILTIN(qb::precache_sound, G->ad_SOUND_AXE_PLAYER);
	// precache_sound(ad_SOUND_AXE_STONE);   // stone impact
	QBUILTIN(qb::precache_sound, G->ad_SOUND_AXE_STONE);
	// precache_sound(ad_SOUND_AXE_WOOD);    // wood impact
	QBUILTIN(qb::precache_sound, G->ad_SOUND_AXE_WOOD);
	// precache_sound(ad_SOUND_AXE_GLASS);   // glass impact
	QBUILTIN(qb::precache_sound, G->ad_SOUND_AXE_GLASS);
	// precache_sound(ad_SOUND_AXE_METAL);   // metal impact
	QBUILTIN(qb::precache_sound, G->ad_SOUND_AXE_METAL);
	// precache_sound(ad_SOUND_AXE_FLESH);   // flesh impact
	QBUILTIN(qb::precache_sound, G->ad_SOUND_AXE_FLESH);
	// precache_sound(ad_SOUND_AXE_CERAMIC);   // Ceramic impact
	QBUILTIN(qb::precache_sound, G->ad_SOUND_AXE_CERAMIC);
	// precache_sound(ad_GIB_SOUND_HEAVY);   // fleshy
	QBUILTIN(qb::precache_sound, G->ad_GIB_SOUND_HEAVY);
	// precache_sound(ad_GIB_SOUND_HEAVY2);   // harder flesh!
	QBUILTIN(qb::precache_sound, G->ad_GIB_SOUND_HEAVY2);
	// precache_sound ("player/h2ojump.wav");  // player jumping into water
	QBUILTIN(qb::precache_sound, QSTR(56590, "player/h2ojump.wav"));
	// precache_sound ("player/slimbrn2.wav");  // player enter slime
	QBUILTIN(qb::precache_sound, QSTR(56567, "player/slimbrn2.wav"));
	// precache_sound ("player/inh2o.wav");  // player enter water
	QBUILTIN(qb::precache_sound, QSTR(56566, "player/inh2o.wav"));
	// precache_sound ("player/inlava.wav");  // player enter lava
	QBUILTIN(qb::precache_sound, QSTR(56565, "player/inlava.wav"));
	// precache_sound ("misc/outwater.wav");  // leaving water sound
	QBUILTIN(qb::precache_sound, QSTR(56564, "misc/outwater.wav"));
	// precache_sound ("player/lburn1.wav");  // lava burn
	QBUILTIN(qb::precache_sound, QSTR(56803, "player/lburn1.wav"));
	// precache_sound ("player/lburn2.wav");  // lava burn
	QBUILTIN(qb::precache_sound, QSTR(56804, "player/lburn2.wav"));
	// precache_sound ("misc/water1.wav");   // swimming
	QBUILTIN(qb::precache_sound, QSTR(56559, "misc/water1.wav"));
	// precache_sound ("misc/water2.wav");   // swimming
	QBUILTIN(qb::precache_sound, QSTR(56560, "misc/water2.wav"));
	// precache_sound (ad_SOUND_HEARTBEAT);   // Heartbeat (fast 1s)
	QBUILTIN(qb::precache_sound, G->ad_SOUND_HEARTBEAT);
	// precache_model (ad_MODEL_PLAYER);
	QBUILTIN(qb::precache_model, G->ad_MODEL_PLAYER);
	// precache_model (ad_MODEL_PLAYER_EYES);
	QBUILTIN(qb::precache_model, G->ad_MODEL_PLAYER_EYES);
	// precache_model (ad_MODEL_PLAYER_HEAD);
	QBUILTIN(qb::precache_model, G->ad_MODEL_PLAYER_HEAD);
	// precache_model (ad_SBUBBLE_DROWN);   // player drowning bubbles
	QBUILTIN(qb::precache_model, G->ad_SBUBBLE_DROWN);
	// precache_model (ad_SEXP_SMALL);   // Fire explosion (ID)
	QBUILTIN(qb::precache_model, G->ad_SEXP_SMALL);
	// precache_model (ad_SEXP_MED);    // Fire explosion (Quoth)
	QBUILTIN(qb::precache_model, G->ad_SEXP_MED);
	// precache_model (ad_SEXP_BIG);    // Fire explosion (Quoth)
	QBUILTIN(qb::precache_model, G->ad_SEXP_BIG);
	// precache_model (ad_SEXP_PLASMA_SMALL);  // Plasma explosion (Marcher)
	QBUILTIN(qb::precache_model, G->ad_SEXP_PLASMA_SMALL);
	// precache_model (ad_SEXP_PLASMA_BIG);  // Plasma explosion (Marcher)
	QBUILTIN(qb::precache_model, G->ad_SEXP_PLASMA_BIG);
	// precache_model (ad_SEXP_POISON_SMALL);  // Poison explosion (Marcher)
	QBUILTIN(qb::precache_model, G->ad_SEXP_POISON_SMALL);
	// precache_model (ad_SEXP_POISON_MED);  // Poison explosion (Quoth)
	QBUILTIN(qb::precache_model, G->ad_SEXP_POISON_MED);
	// precache_model (ad_SEXP_ELECTRIC);   // Impact explosion (Quoth)
	QBUILTIN(qb::precache_model, G->ad_SEXP_ELECTRIC);
	// precache_model (ad_SBURST_SMOKE);   // Small puff of smoke (Rubicon2)
	QBUILTIN(qb::precache_model, G->ad_SBURST_SMOKE);
	// precache_model (ad_MODEL_PROJ_SMOKE);  // Empty model + smoke trail
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_SMOKE);
	// precache_model (ad_MODEL_PROJ_FLESH);  // SpawnMeatSpray - projectiles.qc
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_FLESH);
	// precache_model (ad_MODEL_PROJ_FLESHP);  // Poisonous version of meat
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_FLESHP);
	// precache_model (ad_MODEL_VWEAP_AXE);  // regular
	QBUILTIN(qb::precache_model, G->ad_MODEL_VWEAP_AXE);
	// precache_model (ad_MODEL_VWEAP_UPAXE);  // Upgrade - Shadow
	QBUILTIN(qb::precache_model, G->ad_MODEL_VWEAP_UPAXE);
	// precache_model (ad_MODEL_VWEAP_GHOOK);  // Upgrade - Grapple Hook
	QBUILTIN(qb::precache_model, G->ad_MODEL_VWEAP_GHOOK);
	// precache_model (ad_MODEL_VWEAP_SG);
	QBUILTIN(qb::precache_model, G->ad_MODEL_VWEAP_SG);
	// precache_model (ad_MODEL_VWEAP_SSG);
	QBUILTIN(qb::precache_model, G->ad_MODEL_VWEAP_SSG);
	// precache_model (ad_MODEL_VWEAP_UPSSG);  // Upgrade - Widowmaker
	QBUILTIN(qb::precache_model, G->ad_MODEL_VWEAP_UPSSG);
	// precache_model (ad_MODEL_VWEAP_NG);
	QBUILTIN(qb::precache_model, G->ad_MODEL_VWEAP_NG);
	// precache_model (ad_MODEL_VWEAP_SNG);
	QBUILTIN(qb::precache_model, G->ad_MODEL_VWEAP_SNG);
	// precache_model (ad_MODEL_VWEAP_GL);
	QBUILTIN(qb::precache_model, G->ad_MODEL_VWEAP_GL);
	// precache_model (ad_MODEL_VWEAP_RL);
	QBUILTIN(qb::precache_model, G->ad_MODEL_VWEAP_RL);
	// precache_model (ad_MODEL_VWEAP_LG);
	QBUILTIN(qb::precache_model, G->ad_MODEL_VWEAP_LG);
	// precache_model (ad_MODEL_VWEAP_UPLG);  // Upgrade - Plasma Gun
	QBUILTIN(qb::precache_model, G->ad_MODEL_VWEAP_UPLG);
	// precache_model ("progs/bolt.mdl");  // for lightning gun
	QBUILTIN(qb::precache_model, QSTR(55595, "progs/bolt.mdl"));
	// precache_model ("progs/bolt2.mdl");  // for lightning gun
	QBUILTIN(qb::precache_model, QSTR(61176, "progs/bolt2.mdl"));
	// precache_model ("progs/bolt3.mdl");  // for boss shock
	QBUILTIN(qb::precache_model, QSTR(61177, "progs/bolt3.mdl"));
	// precache_model (ad_MODEL_PROJ_PGPLASMA); // Plasma bolt for PG
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_PGPLASMA);
	// precache_model (ad_MODEL_PROJ_LIGHTNING2); // reflected lightning
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_LIGHTNING2);
	// precache_model (ad_MODEL_PROJ_BEAM);  // Hardcoded grapple beam
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_BEAM);
	// precache_model (ad_MODEL_PROJ_GHOOK);  // Grapple Hook projectile
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_GHOOK);
	// precache_sound (ad_SOUND_GHOOKFIRE);  // Firing sound
	QBUILTIN(qb::precache_sound, G->ad_SOUND_GHOOKFIRE);
	// precache_model (ad_MODEL_PROJ_SHELLC);  // Launch_ShellCasing - projectiles.qc
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_SHELLC);
	// precache_model (ad_MODEL_PROJ_DIAM2);  // Projectile bullets
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_DIAM2);
	// precache_model (ad_MODEL_PROJ_NG);
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_NG);
	// precache_model (ad_MODEL_PROJ_NGRED);  // Reflected nails
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_NGRED);
	// precache_model (ad_MODEL_PROJ_SNG);
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_SNG);
	// precache_model (ad_MODEL_PROJ_GRENADE);
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_GRENADE);
	// precache_model (ad_MODEL_PROJ_ROCKET);
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_ROCKET);
	// precache_model (ad_MODEL_BACKPACK);  // DropBackpack - items.qc
	QBUILTIN(qb::precache_model, G->ad_MODEL_BACKPACK);
	// precache_model (ad_MODEL_BROKEN);   // Broken model error
	QBUILTIN(qb::precache_model, G->ad_MODEL_BROKEN);
	// precache_model (ad_MODEL_EMPTY);   // Used for info_intermission cameras
	QBUILTIN(qb::precache_model, G->ad_MODEL_EMPTY);
	// precache_model (ad_MODEL_CORNER1);   // Dev spawn angle marker
	QBUILTIN(qb::precache_model, G->ad_MODEL_CORNER1);
	// precache_model (ad_GIB1_BLOOD);   // New gib - arm/leg
	QBUILTIN(qb::precache_model, G->ad_GIB1_BLOOD);
	// precache_model (ad_GIB2_BLOOD);   // New gib - body
	QBUILTIN(qb::precache_model, G->ad_GIB2_BLOOD);
	// precache_model (ad_GIB3_BLOOD);   // New gib - slice
	QBUILTIN(qb::precache_model, G->ad_GIB3_BLOOD);
	// precache_model (ad_GIB4_BLOOD);   // New gib - small chunk/ball
	QBUILTIN(qb::precache_model, G->ad_GIB4_BLOOD);
	// precache_model (ad_GIB5_BLOOD);   // New gib - large chunk/ball
	QBUILTIN(qb::precache_model, G->ad_GIB5_BLOOD);
	// precache_sound (ad_GIB1_SOUND);   // Monster Gib 1
	QBUILTIN(qb::precache_sound, G->ad_GIB1_SOUND);
	// precache_sound (ad_GIB3_SOUND);   // Monster Gib 3
	QBUILTIN(qb::precache_sound, G->ad_GIB3_SOUND);
	// precache_sound (ad_GIB5_SOUND);   // Monster Gib 5
	QBUILTIN(qb::precache_sound, G->ad_GIB5_SOUND);
	// precache_sound (ad_GIBHIT1_SOUND);   // Gib Impact sound 1
	QBUILTIN(qb::precache_sound, G->ad_GIBHIT1_SOUND);
	// precache_sound (ad_GIBHIT2_SOUND);   // Gib Impact sound 2
	QBUILTIN(qb::precache_sound, G->ad_GIBHIT2_SOUND);
	// precache_sound (ad_GIBHIT3_SOUND);   // Gib Impact sound 3
	QBUILTIN(qb::precache_sound, G->ad_GIBHIT3_SOUND);
	// precache_sound (ad_GIBHIT4_SOUND);   // Gib Impact sound 4
	QBUILTIN(qb::precache_sound, G->ad_GIBHIT4_SOUND);
	// precache_sound (ad_GIBHIT5_SOUND);   // Gib Impact sound 5
	QBUILTIN(qb::precache_sound, G->ad_GIBHIT5_SOUND);
	// precache_sound (ad_GIBHIT1_STONESOUND); // long roll
	QBUILTIN(qb::precache_sound, G->ad_GIBHIT1_STONESOUND);
	// precache_sound (ad_GIBHIT3_STONESOUND); // quick roll
	QBUILTIN(qb::precache_sound, G->ad_GIBHIT3_STONESOUND);
	// precache_sound (ad_GIBHIT5_STONESOUND); // slow roll
	QBUILTIN(qb::precache_sound, G->ad_GIBHIT5_STONESOUND);
	// precache_sound (ad_GIBHIT1_METALSOUND); // small clink
	QBUILTIN(qb::precache_sound, G->ad_GIBHIT1_METALSOUND);
	// precache_sound (ad_GIBHIT3_METALSOUND); // large clank
	QBUILTIN(qb::precache_sound, G->ad_GIBHIT3_METALSOUND);
	// precache_sound (ad_GIBHIT5_METALSOUND); // gigantic clonk
	QBUILTIN(qb::precache_sound, G->ad_GIBHIT5_METALSOUND);
	// precache_sound (ad_GIB_SOUND_HEAVY);  // Large gib
	QBUILTIN(qb::precache_sound, G->ad_GIB_SOUND_HEAVY);
	// precache_sound (ad_GIB_SOUND_METALA);  // Sword impact
	QBUILTIN(qb::precache_sound, G->ad_GIB_SOUND_METALA);
	// precache_sound (ad_GIB_SOUND_METALB);  // Sword impact
	QBUILTIN(qb::precache_sound, G->ad_GIB_SOUND_METALB);
	// precache_sound (ad_GIB_SOUND_CHAIN);  // Chain impact
	QBUILTIN(qb::precache_sound, G->ad_GIB_SOUND_CHAIN);
	// precache_sound (ad_GIB_SOUND_WOOD);  // Wooden impact
	QBUILTIN(qb::precache_sound, G->ad_GIB_SOUND_WOOD);
	// precache_sound (ad_GIB_SOUND_ACID);  // Acid burning
	QBUILTIN(qb::precache_sound, G->ad_GIB_SOUND_ACID);
	// precache_sound (ad_GIB_SOUND_SDEATH);  // Stone death
	QBUILTIN(qb::precache_sound, G->ad_GIB_SOUND_SDEATH);
	// precache_sound (ad_SOUND_FS_SLOW1);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_FS_SLOW1);
	// precache_sound (ad_SOUND_FS_SLOW2);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_FS_SLOW2);
	// precache_sound (ad_SOUND_FS_SLOW3);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_FS_SLOW3);
	// precache_sound (ad_SOUND_FS_SLOW4);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_FS_SLOW4);
	// precache_sound (ad_SOUND_FS_SLOW5);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_FS_SLOW5);
	// precache_sound (ad_SOUND_FS_DRAG1);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_FS_DRAG1);
	// precache_sound (ad_SOUND_FS_DRAG2);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_FS_DRAG2);
	// precache_sound (ad_SOUND_FS_DRAG3);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_FS_DRAG3);
	// precache_sound (ad_SOUND_FS_DRAG4);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_FS_DRAG4);
	// precache_sound (ad_SOUND_FS_DRAG5);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_FS_DRAG5);
	// precache_sound (ad_SOUND_FS_LIGHT1);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_FS_LIGHT1);
	// precache_sound (ad_SOUND_FS_LIGHT2);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_FS_LIGHT2);
	// precache_sound (ad_SOUND_FS_LIGHT3);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_FS_LIGHT3);
	// precache_sound (ad_SOUND_FS_LIGHT4);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_FS_LIGHT4);
	// precache_sound (ad_SOUND_FS_LIGHT5);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_FS_LIGHT5);
	// precache_sound (ad_SOUND_FS_MEDIUM1);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_FS_MEDIUM1);
	// precache_sound (ad_SOUND_FS_MEDIUM2);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_FS_MEDIUM2);
	// precache_sound (ad_SOUND_FS_MEDIUM3);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_FS_MEDIUM3);
	// precache_sound (ad_SOUND_FS_MEDIUM4);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_FS_MEDIUM4);
	// precache_sound (ad_SOUND_FS_MEDIUM5);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_FS_MEDIUM5);
	// precache_sound (ad_SOUND_FS_HEAVY1);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_FS_HEAVY1);
	// precache_sound (ad_SOUND_FS_HEAVY2);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_FS_HEAVY2);
	// precache_sound (ad_SOUND_FS_HEAVY3);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_FS_HEAVY3);
	// precache_sound (ad_SOUND_FS_HEAVY4);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_FS_HEAVY4);
	// precache_sound (ad_SOUND_FS_HEAVY5);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_FS_HEAVY5);
	// precache_sound (ad_SOUND_FS_LARGE1);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_FS_LARGE1);
	// precache_sound (ad_SOUND_FS_LARGE2);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_FS_LARGE2);
	// precache_sound (ad_SOUND_FS_LARGE3);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_FS_LARGE3);
	// precache_sound (ad_SOUND_FS_LARGE4);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_FS_LARGE4);
	// precache_sound (ad_SOUND_FS_LARGE5);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_FS_LARGE5);
	// precache_sound (ad_SOUND_FS_GIANT1);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_FS_GIANT1);
	// precache_sound (ad_SOUND_FS_GIANT2);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_FS_GIANT2);
	// precache_sound (ad_SOUND_FS_GIANT3);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_FS_GIANT3);
	// precache_sound (ad_SOUND_FS_GIANT4);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_FS_GIANT4);
	// precache_sound (ad_SOUND_FS_GIANT5);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_FS_GIANT5);
	// ad_engine = ad_ENG_FITZ;      // Default engine type (no extensions)
	G->ad_engine = G->TRUE_;
	// ad_ext_active = VR_AD_Extensions(); // Check for extra extensions
	G->ad_ext_active = qc::VR_AD_Extensions();
	// if (ad_ext_active) {
	if (G->ad_ext_active != 0.0f)
	{
		// ad_engine = ad_ENG_DPEXT;
		G->ad_engine = G->VR_ATT_DAGGER_;
		// ad_ext_dppart = ad_checkextension("DP_SV_POINTPARTICLES");
		G->ad_ext_dppart = QBUILTINF(qb::ad_checkextension, QSTR(67739, "DP_SV_POINTPARTICLES"));
		// ad_ext_ftepart = ad_checkextension("FTE_SV_POINTPARTICLES");
		G->ad_ext_ftepart = QBUILTINF(qb::ad_checkextension, QSTR(67286, "FTE_SV_POINTPARTICLES"));
		// ad_ext_dpfog = ad_checkextension("DP_GFX_FOG");
		G->ad_ext_dpfog = QBUILTINF(qb::ad_checkextension, QSTR(67740, "DP_GFX_FOG"));
		// ad_ext_dpsurf = ad_checkextension("DP_QC_GETSURFACE");
		G->ad_ext_dpsurf = QBUILTINF(qb::ad_checkextension, QSTR(67741, "DP_QC_GETSURFACE"));
		// ad_ext_dprain = ad_checkextension("DP_TE_PARTICLERAIN");
		G->ad_ext_dprain = QBUILTINF(qb::ad_checkextension, QSTR(67742, "DP_TE_PARTICLERAIN"));
		// ad_ext_dpsnow = ad_checkextension("DP_TE_PARTICLESNOW");
		G->ad_ext_dpsnow = QBUILTINF(qb::ad_checkextension, QSTR(67743, "DP_TE_PARTICLESNOW"));
		// if (ad_ext_dprain || ad_ext_dpsnow) ad_weathersys = ad_TRUE;
		if (G->ad_ext_dprain || G->ad_ext_dpsnow)
		{
			G->ad_weathersys = G->TRUE_;
		}
		// ad_ext_dprot = ad_checkextension("DP_SV_ROTATINGBMODEL");
		G->ad_ext_dprot = QBUILTINF(qb::ad_checkextension, QSTR(67744, "DP_SV_ROTATINGBMODEL"));
		// ad_ext_fteskin = ad_checkextension("FTE_ENT_SKIN_CONTENTS");
		G->ad_ext_fteskin = QBUILTINF(qb::ad_checkextension, QSTR(67745, "FTE_ENT_SKIN_CONTENTS"));
		// ad_ext_frikfile = ad_checkextension("FRIK_FILE");
		G->ad_ext_frikfile = QBUILTINF(qb::ad_checkextension, QSTR(67746, "FRIK_FILE"));
		// ad_ext_ftestrings = ad_checkextension("FTE_STRINGS");
		G->ad_ext_ftestrings = QBUILTINF(qb::ad_checkextension, QSTR(67747, "FTE_STRINGS"));
		// ad_ext_sprintf = ad_checkextension("DP_QC_SPRINTF");
		G->ad_ext_sprintf = QBUILTINF(qb::ad_checkextension, QSTR(67748, "DP_QC_SPRINTF"));
		// if (cvar("scratch1") < 0) cvar_set("cl_nocsqc", "1");
		t0 = QI(QBUILTINF(qb::cvar, QSTR(51103, "scratch1")) < 0.0f);
		if (t0)
		{
			QBUILTIN(qb::cvar_set, QSTR(67098, "cl_nocsqc"), QSTR(54853, "1"));
		}
		// addstat(ad_CLIENT_MODITEMS, ad_EV_FLOAT, ad_moditems);
		QBUILTIN(qb::addstat, G->IID_ANTIGRAV_, G->VR_ATT_DAGGER_, fld::ad_moditems);
		// addstat(ad_CLIENT_CKEYNAME1, ad_EV_STRING, ad_ckeyname1);
		QBUILTIN(qb::addstat, G->MG3_BASE_HEALTH_, G->TRUE_, fld::ad_ckeyname1);
		// addstat(ad_CLIENT_CKEYNAME2, ad_EV_STRING, ad_ckeyname2);
		QBUILTIN(qb::addstat, G->ad_BMODTYPE_BRICK2, G->TRUE_, fld::ad_ckeyname2);
		// addstat(ad_CLIENT_CKEYNAME3, ad_EV_STRING, ad_ckeyname3);
		QBUILTIN(qb::addstat, G->VR_DUMMY_TYPES_, G->TRUE_, fld::ad_ckeyname3);
		// addstat(ad_CLIENT_CKEYNAME4, ad_EV_STRING, ad_ckeyname4);
		QBUILTIN(qb::addstat, G->MG3_DEMON_DEATH9_, G->TRUE_, fld::ad_ckeyname4);
		// addstat(ad_CLIENT_CKEYSKIN1, ad_EV_FLOAT, ad_ckeyskin1);
		QBUILTIN(qb::addstat, G->ad_BMODTYPE_BRICK6, G->VR_ATT_DAGGER_, fld::ad_ckeyskin1);
		// addstat(ad_CLIENT_CKEYSKIN2, ad_EV_FLOAT, ad_ckeyskin2);
		QBUILTIN(qb::addstat, G->AR_NAV_NEAR_, G->VR_ATT_DAGGER_, fld::ad_ckeyskin2);
		// addstat(ad_CLIENT_CKEYSKIN3, ad_EV_FLOAT, ad_ckeyskin3);
		QBUILTIN(qb::addstat, G->ad_BMODTYPE_BRICK8, G->VR_ATT_DAGGER_, fld::ad_ckeyskin3);
		// addstat(ad_CLIENT_CKEYSKIN4, ad_EV_FLOAT, ad_ckeyskin4);
		QBUILTIN(qb::addstat, G->ad_CLIENT_CKEYSKIN4, G->VR_ATT_DAGGER_, fld::ad_ckeyskin4);
	}
	// dprint("\n\b[ENGINE]\b ");
	QBUILTIN(qb::dprint, QSTR(67750, "\n........ "));
	// if (ad_engine == ad_ENG_FITZ) dprint("Fitz Compatible\n");
	if (G->ad_engine == G->TRUE_)
	{
		QBUILTIN(qb::dprint, QSTR(67751, "Fitz Compatible\n"));
		// else if (ad_engine == ad_ENG_DPEXT) dprint("Advanced Engine\n");
	}
	else if (G->ad_engine == G->VR_ATT_DAGGER_)
	{
		QBUILTIN(qb::dprint, QSTR(67752, "Advanced Engine\n"));
		// else dprint("Unknown\n");
	}
	else
	{
		QBUILTIN(qb::dprint, QSTR(67753, "Unknown\n"));
		// if (self.ad_no_surfacecheck == ad_TRUE) ad_ext_dpsurf = 0;
	}
	if (self->ad_no_surfacecheck == G->TRUE_)
	{
		G->ad_ext_dpsurf = 0.0f;
	}
	// if (self.ad_water_alpha) {
	if (self->ad_water_alpha != 0.0f)
	{
		// ad_liquid_alpha = self.ad_water_alpha;
		G->ad_liquid_alpha = self->ad_water_alpha;
		// VR_AD_WaterAlpha(ad_liquid_alpha);
		qc::VR_AD_WaterAlpha(G->ad_liquid_alpha);
	}
	// ad_autoaim_cvar = 1;
	G->ad_autoaim_cvar = 1.0f;
	// ad_playerprojsize = world.ad_no_bigprojectiles;
	G->ad_playerprojsize = E(G->world)->ad_no_bigprojectiles;
	// if (self.ad_no_trackondeath == ad_TRUE) ad_map_notrackondeath = ad_TRUE;
	if (self->ad_no_trackondeath == G->TRUE_)
	{
		G->ad_map_notrackondeath = G->TRUE_;
		// else ad_map_notrackondeath = ad_FALSE;
	}
	else
	{
		G->ad_map_notrackondeath = G->cVR_OffHand;
		// if (self.ad_hazard_dmg_x <= 0) ad_map_hazarddmg_x = ad_WATER_DAMAGE;
	}
	if (self->ad_hazard_dmg.x <= 0.0f)
	{
		G->ad_map_hazarddmg_x = G->VR_ATT_DAGGER_;
		// else ad_map_hazarddmg_x = self.ad_hazard_dmg_x;
	}
	else
	{
		G->ad_map_hazarddmg_x = self->ad_hazard_dmg.x;
		// if (self.ad_hazard_dmg_y <= 0) ad_map_hazarddmg_y = ad_SLIME_DAMAGE;
	}
	if (self->ad_hazard_dmg.y <= 0.0f)
	{
		G->ad_map_hazarddmg_y = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
		// else ad_map_hazarddmg_y = self.ad_hazard_dmg_y;
	}
	else
	{
		G->ad_map_hazarddmg_y = self->ad_hazard_dmg.y;
		// if (self.ad_hazard_dmg_z <= 0) ad_map_hazarddmg_z = ad_LAVA_DAMAGE;
	}
	if (self->ad_hazard_dmg.z <= 0.0f)
	{
		G->ad_map_hazarddmg_z = G->MOVETYPE_BOUNCE_;
		// else ad_map_hazarddmg_z = self.ad_hazard_dmg_z;
	}
	else
	{
		G->ad_map_hazarddmg_z = self->ad_hazard_dmg.z;
		// if (!self.gravity) ad_map_gravity = ad_DEF_GRAVITY;
	}
	if (!QI(self->gravity))
	{
		G->ad_map_gravity = G->ad_DEF_GRAVITY;
		// else ad_map_gravity = self.gravity;
	}
	else
	{
		G->ad_map_gravity = self->gravity;
		// if (self.model == "maps/e1m8.bsp") ad_map_gravity = 100; // Ziggy secret map
	}
	if (QCPP_SEQ(self->model, QSTR(61165, "maps/e1m8.bsp")))
	{
		G->ad_map_gravity = 100.0f;
	}
	// cvar_set ("sv_gravity", ftos(ad_map_gravity));
	QBUILTIN(qb::ftos, G->ad_map_gravity);
	QBUILTIN(qb::cvar_set, QSTR(51111, "sv_gravity"), F(OFS_RETURN));
	// ad_player_fallspeed_reset();
	qc::ad_player_fallspeed_reset();
	// ad_player_fallspeed_setup();
	qc::ad_player_fallspeed_setup();
	// if (!ad_CheckZeroVector(world.ad_plasmagun_dmg)) ad_map_plasmagundmg = world.ad_plasmagun_dmg;
	t0 = QI(qc::ad_CheckZeroVector(E(G->world)->ad_plasmagun_dmg));
	if (!t0)
	{
		G->ad_map_plasmagundmg = E(G->world)->ad_plasmagun_dmg;
		// else ad_map_plasmagundmg = ad_DAMAGE_PGPLAYER;
	}
	else
	{
		G->ad_map_plasmagundmg = G->ad_DAMAGE_PGPLAYER;
		// if (!ad_CheckZeroVector(world.ad_bleeding_dmg)) ad_map_bleedingdmg = world.ad_bleeding_dmg;
	}
	t0 = QI(qc::ad_CheckZeroVector(E(G->world)->ad_bleeding_dmg));
	if (!t0)
	{
		G->ad_map_bleedingdmg = E(G->world)->ad_bleeding_dmg;
		// else ad_map_bleedingdmg = ad_DAMAGE_BLEEDING;
	}
	else
	{
		G->ad_map_bleedingdmg = G->ad_DAMAGE_BLEEDING;
		// if (ad_map_bleedingdmg_x <= 0.05) ad_map_bleedingdmg_x = 0.05;
	}
	if (G->ad_map_bleedingdmg.x <= 0.0500000007f)
	{
		G->ad_map_bleedingdmg.x = 0.0500000007f;
		// else if (ad_map_bleedingdmg_x >= 0.75) ad_map_bleedingdmg_x = 0.75;
	}
	else if (G->ad_map_bleedingdmg.x >= 0.75f)
	{
		G->ad_map_bleedingdmg.x = 0.75f;
	}
	// if (ad_map_bleedingdmg_y <= 1) ad_map_bleedingdmg_y = 1;
	if (G->ad_map_bleedingdmg.y <= 1.0f)
	{
		G->ad_map_bleedingdmg.y = 1.0f;
		// else if (ad_map_bleedingdmg_y >= 10) ad_map_bleedingdmg_y = 10;
	}
	else if (G->ad_map_bleedingdmg.y >= 10.0f)
	{
		G->ad_map_bleedingdmg.y = 10.0f;
	}
	// if (ad_map_bleedingdmg_z <= 0.1) ad_map_bleedingdmg_z = 0.1;
	if (G->ad_map_bleedingdmg.z <= 0.100000001f)
	{
		G->ad_map_bleedingdmg.z = 0.100000001f;
		// else if (ad_map_bleedingdmg_z >= 10) ad_map_bleedingdmg_z = 10;
	}
	else if (G->ad_map_bleedingdmg.z >= 10.0f)
	{
		G->ad_map_bleedingdmg.z = 10.0f;
	}
	// if (self.ad_bodyflrcheck == 1) ad_map_bodyflrcheck = ad_TRUE;
	if (self->ad_bodyflrcheck == 1.0f)
	{
		G->ad_map_bodyflrcheck = G->TRUE_;
		// else ad_map_bodyflrcheck = ad_FALSE;
	}
	else
	{
		G->ad_map_bodyflrcheck = G->cVR_OffHand;
		// if (self.ad_bodyfadeaway > 0) ad_map_bodyfadeaway = self.ad_bodyfadeaway;
	}
	if (self->ad_bodyfadeaway > 0.0f)
	{
		G->ad_map_bodyfadeaway = self->ad_bodyfadeaway;
		// else ad_map_bodyfadeaway = ad_FALSE;
	}
	else
	{
		G->ad_map_bodyfadeaway = G->cVR_OffHand;
		// if (self.ad_passive_state == 1) ad_map_passivestate = ad_TRUE;
	}
	if (self->ad_passive_state == 1.0f)
	{
		G->ad_map_passivestate = G->TRUE_;
		// else ad_map_passivestate = ad_FALSE;
	}
	else
	{
		G->ad_map_passivestate = G->cVR_OffHand;
		// ad_configflag = cvar("temp1");
	}
	G->ad_configflag = QBUILTINF(qb::cvar, QSTR(51115, "temp1"));
	// ad_sycn_worldspawn();
	qc::ad_sycn_worldspawn();
	// ad_temp1flag = ad_configflag;
	G->ad_temp1flag = G->ad_configflag;
	// dprint("\b[WORLD]\b TEMP1 + Worldspawn (");
	QBUILTIN(qb::dprint, QSTR(67754, "....... TEMP1 + Worldspawn ("));
	// dprint(ftos(ad_temp1flag)); dprint(")\n");
	QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, G->ad_temp1flag));
	QBUILTIN(qb::dprint, QSTR(62831, ")\n"));
	// if (ad_query_configflag(ad_SVR_PARTICLES) == ad_SVR_PARTICLES) {
	F(OFS_RETURN) = qc::ad_query_configflag(G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_);
	if (F(OFS_RETURN) == G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_)
	{
		// if (self.ad_particlemax > ad_PARTICLE_MAXENTS) ad_part_max = self.ad_particlemax;
		if (self->ad_particlemax > G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_)
		{
			G->ad_part_max = self->ad_particlemax;
			// else ad_part_max = ad_PARTICLE_MAXENTS;
		}
		else
		{
			G->ad_part_max = G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_;
			// if (ad_engine == ad_ENG_DPEXT && ad_query_configflag(ad_SVR_SPRPARTON) == ad_FALSE
		}
		t0 = QI(G->ad_engine == G->VR_ATT_DAGGER_);
		if (t0)
		{
			F(OFS_RETURN) = qc::ad_query_configflag(G->FL_ONGROUND_);
			t1 = F(OFS_RETURN) == G->cVR_OffHand;
		}
		t0 = QI(QF(t0) && t1);
		// && self.ad_sprite_particles == ad_FALSE)
		if (t0)
		{
			t1 = self->ad_sprite_particles == G->cVR_OffHand;
		}
		if (QF(t0) && t1)
		{
			// ad_part_multiplier = 0.5;
			G->ad_part_multiplier = 0.5f;
			// else ad_part_multiplier = 1;
		}
		else
		{
			G->ad_part_multiplier = 1.0f;
			// ad_part_max = ad_part_max * ad_part_multiplier;
		}
		G->ad_part_max = G->ad_part_max * G->ad_part_multiplier;
		// dprint("\b[WORLD]\b Max particles (");
		QBUILTIN(qb::dprint, QSTR(67755, "....... Max particles ("));
		// dprint(ftos(ad_part_max)); dprint(")\n");
		QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, G->ad_part_max));
		QBUILTIN(qb::dprint, QSTR(62831, ")\n"));
		// ad_setup_particlechain();  // Setup intial particle chain
		qc::ad_setup_particlechain();
	}
	// if (ad_ext_ftepart == ad_TRUE) {
	if (G->ad_ext_ftepart == G->TRUE_)
	{
		// if (ad_query_configflag(ad_SVR_SPRPARTON) == ad_SVR_SPRPARTON) {
		F(OFS_RETURN) = qc::ad_query_configflag(G->FL_ONGROUND_);
		if (F(OFS_RETURN) == G->FL_ONGROUND_)
		{
			// particleeffectnum("effectvanilla.txt");
			QBUILTIN(qb::particleeffectnum, QSTR(67756, "effectvanilla.txt"));
			// ad_ext_dppart = ad_ext_ftepart = ad_FALSE;
			G->ad_ext_ftepart = G->cVR_OffHand;
			G->ad_ext_dppart = G->cVR_OffHand;
			// ad_weathersys = ad_FALSE;
			G->ad_weathersys = G->cVR_OffHand;
			// else {
			// ad_ext_dppart = ad_ext_ftepart = ad_TRUE;
		}
		else
		{
			G->ad_ext_ftepart = G->TRUE_;
			G->ad_ext_dppart = G->TRUE_;
			// if (ad_checkextension("FTE_PART_NAMESPACE_EFFECTINFO")) {
			t0 = QI(QBUILTINF(qb::ad_checkextension, QSTR(67757, "FTE_PART_NAMESPACE_EFFECTINFO")) != 0.0f);
			if (t0)
			{
				// particleeffectnum("effectinfo.txt");
				QBUILTIN(qb::particleeffectnum, QSTR(67758, "effectinfo.txt"));
				// particleeffectnum("fte_weather.cfg");
				QBUILTIN(qb::particleeffectnum, QSTR(67759, "fte_weather.cfg"));
			}
			// ad_light_style_boundary();
		}
	}
	qc::ad_light_style_boundary();
	// dprint("\b[WORLD]\b Switchable lights start (");
	QBUILTIN(qb::dprint, QSTR(67760, "....... Switchable lights start ("));
	// dprint(ftos(ad_mapstyle_start)); dprint(")\n");
	QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, G->ad_mapstyle_start));
	QBUILTIN(qb::dprint, QSTR(62831, ")\n"));
	// dprint("\b[WORLD]\b Setup Light style array\n");
	QBUILTIN(qb::dprint, QSTR(67761, "....... Setup Light style array\n"));
	// ad_light_style_setuparray();
	qc::ad_light_style_setuparray();
	// dprint("\b[WORLD]\b Setup Pendulum vector array\n");
	QBUILTIN(qb::dprint, QSTR(67762, "....... Setup Pendulum vector array\n"));
	// ad_pendulum_setuparray();
	qc::ad_pendulum_setuparray();
	// dprint("\b[WORLD]\b Setup Map Var bitflag array\n");
	QBUILTIN(qb::dprint, QSTR(67763, "....... Setup Map Var bitflag array\n"));
	// ad_mapvar_setuparray();
	qc::ad_mapvar_setuparray();
	// dprint("\b[WORLD]\b Setup Shadow lightstyle array\n");
	QBUILTIN(qb::dprint, QSTR(67764, "....... Setup Shadow lightstyle array\n"));
	// ad_switch_shadow_setuparray();
	qc::ad_switch_shadow_setuparray();
	// };
}

// ad/ad_world.qc:806
void ad_StartFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_StartFrame, 2);
	// ad_skill = cvar("skill");
	I(OFS_PARM0) = QSTR(51107, "skill");
	QCPP_BUILTIN(483650, 1, 38); // cvar
	G->ad_skill = F(OFS_RETURN);
	// ad_developer = cvar("developer");
	I(OFS_PARM0) = QSTR(51092, "developer");
	QCPP_BUILTIN(483653, 1, 38); // cvar
	G->ad_developer = F(OFS_RETURN);
	// teamplay = cvar("teamplay");
	I(OFS_PARM0) = QSTR(51114, "teamplay");
	QCPP_BUILTIN(483656, 1, 38); // cvar
	G->teamplay = F(OFS_RETURN);
	// coop = cvar("coop");
	I(OFS_PARM0) = QSTR(56024, "coop");
	QCPP_BUILTIN(483659, 1, 38); // cvar
	G->coop = F(OFS_RETURN);
	// ad_framecount = ad_framecount + 1;
	G->ad_framecount = G->ad_framecount + 1.0f;
	// };
}

// ad/ad_world.qc:823
void ad_bodyque ()
{
	const FnFrame frame (fnum::ad_bodyque, 1);
	// void() ad_bodyque = {};
}

// ad/ad_world.qc:829
void ad_InitBodyQue ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_InitBodyQue, 4);
	float ad_numBodies, ad_num;
	int ad_e, ad_prev;
	// ad_num = 0;
	ad_num = 0.0f;
	// ad_numBodies = 10;
	ad_numBodies = 10.0f;
	// ad_prev = world;
	ad_prev = G->world.ofs ();
	// ad_bodyque_head = world;
	G->ad_bodyque_head = G->world;
	// while(ad_num < ad_numBodies) {
	for (;;)
	{
		frame.loop (2);
		if (!(ad_num < ad_numBodies)) break;
		// ad_e = spawn();
		ad_e = QBUILTINI(qb::spawn);
		// ad_e.classname = "bodyque";
		Ent (ad_e).set (&qfields::classname, game::Str (QSTR(57280, "bodyque")));
		// if(ad_bodyque_head == world) ad_bodyque_head = ad_e;
		if (G->ad_bodyque_head == G->world)
		{
			G->ad_bodyque_head = Ent (ad_e);
		}
		// if(ad_prev != world) ad_e.owner = ad_prev;
		if (ad_prev != G->world.ofs ())
		{
			Ent (ad_e).set (&qfields::owner, Ent (ad_prev));
		}
		// ad_prev = ad_e;
		ad_prev = ad_e;
		// ad_num = ad_num + 1;
		ad_num = ad_num + 1.0f;
	}
	// }
	// ad_bodyque_head.owner = ad_prev;
	Ent (G->ad_bodyque_head).set (&qfields::owner, Ent (ad_prev));
	// };
}

// ad/ad_world.qc:864
void ad_CopyToBodyQue (int ad_ent)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_CopyToBodyQue, 26);
	// ad_bodyque_head.angles = ad_ent.angles;
	Ent (G->ad_bodyque_head).set (&qfields::angles, E(ad_ent)->angles);
	// ad_bodyque_head.model = ad_ent.model;
	Ent (G->ad_bodyque_head).set (&qfields::model, E(ad_ent)->model);
	// ad_bodyque_head.modelindex = ad_ent.modelindex;
	Ent (G->ad_bodyque_head).set (&qfields::modelindex, E(ad_ent)->modelindex);
	// ad_bodyque_head.frame = ad_ent.frame;
	Ent (G->ad_bodyque_head).set (&qfields::frame, E(ad_ent)->frame);
	// ad_bodyque_head.colormap = ad_ent.colormap;
	Ent (G->ad_bodyque_head).set (&qfields::colormap, E(ad_ent)->colormap);
	// ad_bodyque_head.movetype = ad_ent.movetype;
	Ent (G->ad_bodyque_head).set (&qfields::movetype, E(ad_ent)->movetype);
	// ad_bodyque_head.velocity = ad_ent.velocity;
	Ent (G->ad_bodyque_head).set (&qfields::velocity, E(ad_ent)->velocity);
	// ad_bodyque_head.flags = 0;
	Ent (G->ad_bodyque_head).set (&qfields::flags, 0.0f);
	// setorigin (ad_bodyque_head, ad_ent.origin);
	QBUILTIN(qb::setorigin, G->ad_bodyque_head, E(ad_ent)->origin);
	// setsize (ad_bodyque_head, ad_ent.mins, ad_ent.maxs);
	QBUILTIN(qb::setsize, G->ad_bodyque_head, E(ad_ent)->mins, E(ad_ent)->maxs);
	// ad_bodyque_head = ad_bodyque_head.owner;
	G->ad_bodyque_head = E(G->ad_bodyque_head)->owner;
	// };
}

// ad/ad_world.qc:892
void ad_item_weapon ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_weapon, 2);
	// void() ad_item_weapon = { remove(self); };
	I(OFS_PARM0) = G->self.ofs ();
	QCPP_BUILTIN(483720, 1, 14); // remove
}

// ad/ad_world.qc:893
void ad_misc_noisemaker ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_noisemaker, 2);
	// void() ad_misc_noisemaker = { remove(self); };
	I(OFS_PARM0) = G->self.ofs ();
	QCPP_BUILTIN(483723, 1, 14); // remove
}

// ad/ad_world.qc:894
void ad_noclass ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_noclass, 2);
	// void() ad_noclass = { remove(self); };
	I(OFS_PARM0) = G->self.ofs ();
	QCPP_BUILTIN(483726, 1, 14); // remove
}

// ad/ad_world.qc:896
void ad_test_fodder ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_test_fodder, 2);
	// void() ad_test_fodder = { remove(self); };
	I(OFS_PARM0) = G->self.ofs ();
	QCPP_BUILTIN(483729, 1, 14); // remove
}

// ad/ad_world.qc:897
void ad_test_goaway ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_test_goaway, 2);
	// void() ad_test_goaway = { remove(self); };
	I(OFS_PARM0) = G->self.ofs ();
	QCPP_BUILTIN(483732, 1, 14); // remove
}

// ad/ad_world.qc:898
void ad_test_spawn ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_test_spawn, 2);
	// void() ad_test_spawn = { remove(self); };
	I(OFS_PARM0) = G->self.ofs ();
	QCPP_BUILTIN(483735, 1, 14); // remove
}

// ad/ad_world.qc:899
void ad_test_teleport ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_test_teleport, 2);
	// void() ad_test_teleport = { remove(self); };
	I(OFS_PARM0) = G->self.ofs ();
	QCPP_BUILTIN(483738, 1, 14); // remove
}

// ad/ad_world.qc:901
void ad_testplayerstart ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_testplayerstart, 2);
	// void() ad_testplayerstart = { remove(self); };
	I(OFS_PARM0) = G->self.ofs ();
	QCPP_BUILTIN(483741, 1, 14); // remove
}

// ad/ad_world.qc:902
void ad_viewthing ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_viewthing, 2);
	// void() ad_viewthing = { remove(self); };
	I(OFS_PARM0) = G->self.ofs ();
	QCPP_BUILTIN(483744, 1, 14); // remove
}

// ad/ad_world.qc:909
void ad_trigger_onlyregistered_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_onlyregistered_touch, 3);
	const Ent self = game::self ();
	float t0;
	// if ( !(other.flags & ad_FL_CLIENT) ) return;
	if (!QI((float)((int)E(G->other)->flags & (int)G->FL_CLIENT_)))
	{
		return;
	}
	// if (self.ad_attack_finished > time) return;
	if (self->ad_attack_finished > G->time)
	{
		return;
	}
	// self.ad_attack_finished = time + 2;
	self.set (&qfields::ad_attack_finished, G->time + 2.0f);
	// if (cvar("registered")) {
	t0 = QBUILTINF(qb::cvar, QSTR(51097, "registered")) != 0.0f;
	if (QI(t0))
	{
		// self.message = "";
		self.set (&qfields::message, game::Str (QSTR(53425, "")));
		// ad_SUB_UseTargets ();
		qc::ad_SUB_UseTargets();
		// remove (self);
		QBUILTIN(qb::remove, G->self);
		// };
		return;
	}
	// if (self.message != "") {
	if (QI(QCPP_SNE(self->message, QSTR(53425, ""))))
	{
		// ad_centerprint (other, self.message);
		qc::ad_centerprint(G->other.ofs (), QI(self->message.bits ()));
		// sound (other, ad_CHAN_BODY, ad_SOUND_TALK, 1, ad_ATTN_NORM);
		qc::sound(G->other.ofs (), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, G->ad_SOUND_TALK, 1.0f, G->TRUE_);
	}
	// };
}

// ad/ad_world.qc:929
void ad_trigger_onlyregistered ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_onlyregistered, 1);
	const Ent self = game::self ();
	// ad_InitTrigger ();
	qc::ad_InitTrigger();
	// self.touch = ad_trigger_onlyregistered_touch;
	self.set (&qfields::touch, G->ad_trigger_onlyregistered_touch);
	// };
}

// ad/ad_world.qc:938
void ad_dpcompiler_errors ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dpcompiler_errors, 12);
	// ad_worldstatus = "";
	G->ad_worldstatus = game::Str (QSTR(53425, ""));
	// ad_gettaginfo_parent = 0;
	G->ad_gettaginfo_parent = 0.0f;
	// ad_gettaginfo_name = "";
	G->ad_gettaginfo_name = game::Str (QSTR(53425, ""));
	// ad_gettaginfo_offset = '0 0 0';
	G->ad_gettaginfo_offset = glm::vec3(0.0f, 0.0f, 0.0f);
	// ad_gettaginfo_forward = '0 0 0';
	G->ad_gettaginfo_forward = glm::vec3(0.0f, 0.0f, 0.0f);
	// ad_gettaginfo_right = '0 0 0';
	G->ad_gettaginfo_right = glm::vec3(0.0f, 0.0f, 0.0f);
	// ad_gettaginfo_up = '0 0 0';
	G->ad_gettaginfo_up = glm::vec3(0.0f, 0.0f, 0.0f);
	// ad_trace_dpstartcontents = 0;
	G->ad_trace_dpstartcontents = 0.0f;
	// ad_trace_dphitcontents = 0;
	G->ad_trace_dphitcontents = 0.0f;
	// ad_trace_dphitq3surfaceflags = 0;
	G->ad_trace_dphitq3surfaceflags = 0.0f;
	// ad_trace_dphittexturename = "";
	G->ad_trace_dphittexturename = game::Str (QSTR(53425, ""));
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_main ()
{
	float *const qg = qcvm->globals;
	qc::ad_main ();
	QCPP_DONEG();
}
void ad_worldspawn ()
{
	float *const qg = qcvm->globals;
	qc::ad_worldspawn ();
	QCPP_DONEG();
}
void ad_StartFrame ()
{
	float *const qg = qcvm->globals;
	qc::ad_StartFrame ();
	QCPP_DONEG();
}
void ad_bodyque ()
{
	float *const qg = qcvm->globals;
	qc::ad_bodyque ();
	QCPP_DONEG();
}
void ad_InitBodyQue ()
{
	float *const qg = qcvm->globals;
	qc::ad_InitBodyQue ();
	QCPP_DONEG();
}
void ad_CopyToBodyQue ()
{
	float *const qg = qcvm->globals;
	qc::ad_CopyToBodyQue (I(OFS_PARM0));
	QCPP_DONEG();
}
void ad_item_weapon ()
{
	float *const qg = qcvm->globals;
	qc::ad_item_weapon ();
	QCPP_DONEG();
}
void ad_misc_noisemaker ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_noisemaker ();
	QCPP_DONEG();
}
void ad_noclass ()
{
	float *const qg = qcvm->globals;
	qc::ad_noclass ();
	QCPP_DONEG();
}
void ad_test_fodder ()
{
	float *const qg = qcvm->globals;
	qc::ad_test_fodder ();
	QCPP_DONEG();
}
void ad_test_goaway ()
{
	float *const qg = qcvm->globals;
	qc::ad_test_goaway ();
	QCPP_DONEG();
}
void ad_test_spawn ()
{
	float *const qg = qcvm->globals;
	qc::ad_test_spawn ();
	QCPP_DONEG();
}
void ad_test_teleport ()
{
	float *const qg = qcvm->globals;
	qc::ad_test_teleport ();
	QCPP_DONEG();
}
void ad_testplayerstart ()
{
	float *const qg = qcvm->globals;
	qc::ad_testplayerstart ();
	QCPP_DONEG();
}
void ad_viewthing ()
{
	float *const qg = qcvm->globals;
	qc::ad_viewthing ();
	QCPP_DONEG();
}
void ad_trigger_onlyregistered_touch ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_onlyregistered_touch ();
	QCPP_DONEG();
}
void ad_trigger_onlyregistered ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_onlyregistered ();
	QCPP_DONEG();
}
void ad_dpcompiler_errors ()
{
	float *const qg = qcvm->globals;
	qc::ad_dpcompiler_errors ();
	QCPP_DONEG();
}
} // namespace qct
