// vr_ad_monsters.cpp -- the game code of QuakeC's vr_ad_monsters.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr_ad.h"
#include "decls/vr_mg3.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_items.h"
#include "decls/ad_mon.h"
#include "decls/ad_mon_boil.h"
#include "decls/ad_mon_bossboglord.h"
#include "decls/ad_mon_bossicegolem.h"
#include "decls/ad_mon_bossjudicator.h"
#include "decls/ad_mon_bossnour.h"
#include "decls/ad_mon_centurion.h"
#include "decls/ad_mon_dcrossbow.h"
#include "decls/ad_mon_deflector.h"
#include "decls/ad_mon_dfury.h"
#include "decls/ad_mon_dguard.h"
#include "decls/ad_mon_dguardquoth.h"
#include "decls/ad_mon_dknight.h"
#include "decls/ad_mon_dlord.h"
#include "decls/ad_mon_dprince.h"
#include "decls/ad_mon_drole.h"
#include "decls/ad_mon_dsergeant.h"
#include "decls/ad_mon_enforcer.h"
#include "decls/ad_mon_floyd.h"
#include "decls/ad_mon_freddie.h"
#include "decls/ad_mon_gargoyle.h"
#include "decls/ad_mon_gaunt.h"
#include "decls/ad_mon_golem.h"
#include "decls/ad_mon_hknight.h"
#include "decls/ad_mon_hogre.h"
#include "decls/ad_mon_hogreham.h"
#include "decls/ad_mon_hogremac.h"
#include "decls/ad_mon_knight.h"
#include "decls/ad_mon_minotaur.h"
#include "decls/ad_mon_ogre.h"
#include "decls/ad_mon_pyro.h"
#include "decls/ad_mon_scorpion.h"
#include "decls/ad_mon_skullwiz.h"
#include "decls/ad_mon_soldier.h"
#include "decls/ad_mon_spider.h"
#include "decls/ad_mon_steelclaw.h"
#include "decls/ad_mon_swampling.h"
#include "decls/ad_mon_voreling.h"
#include "decls/ad_mon_wraith.h"
#include "decls/ad_mon_zombie.h"
#include "decls/ad_mon_zombiek.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "decls/vr_carry.h"
#include "decls/vr_smallgibs.h"
#include "decls/vr_stealth.h"
#include "gview/vr_ad_monsters.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int health = 48;
constexpr int classname = 28;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_PainCrySound = 19544;
constexpr int VR_AD_Mon = 19545;
constexpr int VR_AD_MonKd = 19546;
constexpr int VR_AD_ZombiePain = 19547;
constexpr int VR_AD_DeathPrecache = 19548;
constexpr int VR_AD_MonsterSetup = 19549;
constexpr int VR_AD_PositionalHead = 19550;
constexpr int VR_AD_HeadModel = 19551;
constexpr int VR_AD_CorpseParts = 19552;
constexpr int VR_AD_Pain = 19553;
constexpr int VR_AD_ZombieDie = 19554;
constexpr int VR_AD_ZombieKilled = 19555;
constexpr int VR_AD_NeckSnapKilled = 19556;
constexpr int VR_AD_IsRunning = 19557;
constexpr int VR_AD_RunNow = 19558;
constexpr int VR_AD_KdSave = 19559;
constexpr int VR_AD_PainDown = 19560;
constexpr int VR_AD_DropChainsaw = 19561;
constexpr int VR_AD_Dying = 19562;
constexpr int VR_AD_Died = 19563;
constexpr int VR_AD_BodySolid = 19564;
constexpr int VR_AD_GibsOurs = 19565;
constexpr int VR_AD_FleshGibs = 19566;
constexpr int VR_AD_Gibbed = 19567;
constexpr int VR_AD_GibThrown = 19568;
constexpr int VR_AD_DispenserModel = 19569;
constexpr int VR_AD_DispenserSpawn = 19570;
constexpr int VR_AD_DispenserBossPrepare = 19571;
constexpr int VR_AD_DispenserBossWake = 19572;
constexpr int VR_AD_LiveBossStart = 19573;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm admon_no_ad_monster_g_nl {70611}; // "admon: no AD monster %g\n"
constexpr game::StrImm admon_s_woken_a_scripted_boss {70613}; // "admon: %s woken (a scripted boss: its map's trigger's use..."
constexpr game::StrImm adogre_s_drops_its_chainsaw_nl {70579}; // "adogre: %s drops its chainsaw\n"
constexpr game::StrImm demon_dland2_wav {53818}; // "demon/dland2.wav"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm func_weapon_grabbable {58193}; // "func_weapon_grabbable"
constexpr game::StrImm gibbed_s_ad_s_nl {70580}; // "gibbed: %s (AD's)\n"
constexpr game::StrImm hit {53771}; // "hit"
constexpr game::StrImm item_artifact_airtank {70533}; // "item_artifact_airtank"
constexpr game::StrImm item_artifact_blastbelt {70534}; // "item_artifact_blastbelt"
constexpr game::StrImm item_artifact_jumpboots {70535}; // "item_artifact_jumpboots"
constexpr game::StrImm item_artifact_lavashield {70532}; // "item_artifact_lavashield"
constexpr game::StrImm item_artifact_nail_piercer {70540}; // "item_artifact_nail_piercer"
constexpr game::StrImm item_artifact_sharp_shooter {70536}; // "item_artifact_sharp_shooter"
constexpr game::StrImm item_artifact_tomeofpower {70609}; // "item_artifact_tomeofpower"
constexpr game::StrImm item_backpack {68207}; // "item_backpack"
constexpr game::StrImm item_backpack_armour {67011}; // "item_backpack_armour"
constexpr game::StrImm item_healthgem {70456}; // "item_healthgem"
constexpr game::StrImm item_healthvial {70455}; // "item_healthvial"
constexpr game::StrImm monster_army_grenade {57085}; // "monster_army_grenade"
constexpr game::StrImm monster_army_plasma {57090}; // "monster_army_plasma"
constexpr game::StrImm monster_army_rocket {57089}; // "monster_army_rocket"
constexpr game::StrImm monster_boglord {57109}; // "monster_boglord"
constexpr game::StrImm monster_boil {57110}; // "monster_boil"
constexpr game::StrImm monster_centurion {57098}; // "monster_centurion"
constexpr game::StrImm monster_dcrossbow {57078}; // "monster_dcrossbow"
constexpr game::StrImm monster_death_guard {57111}; // "monster_death_guard"
constexpr game::StrImm monster_death_lord {57112}; // "monster_death_lord"
constexpr game::StrImm monster_defender {57086}; // "monster_defender"
constexpr game::StrImm monster_deflector {57093}; // "monster_deflector"
constexpr game::StrImm monster_dfury {57100}; // "monster_dfury"
constexpr game::StrImm monster_dguard {57079}; // "monster_dguard"
constexpr game::StrImm monster_dknight {53864}; // "monster_dknight"
constexpr game::StrImm monster_dprince {57102}; // "monster_dprince"
constexpr game::StrImm monster_drole {57104}; // "monster_drole"
constexpr game::StrImm monster_dsergeant {57101}; // "monster_dsergeant"
constexpr game::StrImm monster_eel {53522}; // "monster_eel"
constexpr game::StrImm monster_eliminator {57091}; // "monster_eliminator"
constexpr game::StrImm monster_floyd {57113}; // "monster_floyd"
constexpr game::StrImm monster_freddie {57114}; // "monster_freddie"
constexpr game::StrImm monster_fumigator {57115}; // "monster_fumigator"
constexpr game::StrImm monster_gargoyle {57096}; // "monster_gargoyle"
constexpr game::StrImm monster_gaunt {57097}; // "monster_gaunt"
constexpr game::StrImm monster_golem {53867}; // "monster_golem"
constexpr game::StrImm monster_gug {57116}; // "monster_gug"
constexpr game::StrImm monster_hell_knight {53638}; // "monster_hell_knight"
constexpr game::StrImm monster_hogre {57094}; // "monster_hogre"
constexpr game::StrImm monster_hogreham {57099}; // "monster_hogreham"
constexpr game::StrImm monster_hogremac {57095}; // "monster_hogremac"
constexpr game::StrImm monster_icegolem {57117}; // "monster_icegolem"
constexpr game::StrImm monster_jim {57088}; // "monster_jim"
constexpr game::StrImm monster_judicator {57118}; // "monster_judicator"
constexpr game::StrImm monster_justice {57119}; // "monster_justice"
constexpr game::StrImm monster_knight {53524}; // "monster_knight"
constexpr game::StrImm monster_lostsoul {57087}; // "monster_lostsoul"
constexpr game::StrImm monster_minotaur {57103}; // "monster_minotaur"
constexpr game::StrImm monster_mummy {53721}; // "monster_mummy"
constexpr game::StrImm monster_nour {57121}; // "monster_nour"
constexpr game::StrImm monster_ogre_fishing {57122}; // "monster_ogre_fishing"
constexpr game::StrImm monster_ogre_flak {57123}; // "monster_ogre_flak"
constexpr game::StrImm monster_polyp {57124}; // "monster_polyp"
constexpr game::StrImm monster_pyro {57092}; // "monster_pyro"
constexpr game::StrImm monster_scorpion {57083}; // "monster_scorpion"
constexpr game::StrImm monster_seeker {57125}; // "monster_seeker"
constexpr game::StrImm monster_sentinel {57126}; // "monster_sentinel"
constexpr game::StrImm monster_skullwiz {53868}; // "monster_skullwiz"
constexpr game::StrImm monster_spider {57080}; // "monster_spider"
constexpr game::StrImm monster_steelclaw {57084}; // "monster_steelclaw"
constexpr game::StrImm monster_swampling {57082}; // "monster_swampling"
constexpr game::StrImm monster_vermis {57129}; // "monster_vermis"
constexpr game::StrImm monster_voreling {57081}; // "monster_voreling"
constexpr game::StrImm monster_wizard {53633}; // "monster_wizard"
constexpr game::StrImm monster_wraith {53869}; // "monster_wraith"
constexpr game::StrImm monster_zombiek {57077}; // "monster_zombiek"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm progs_artifact_airtank_mdl {68172}; // "progs/artifact_airtank.mdl"
constexpr game::StrImm progs_artifact_blastbelt_mdl {68176}; // "progs/artifact_blastbelt.mdl"
constexpr game::StrImm progs_artifact_jumpboots_mdl {68178}; // "progs/artifact_jumpboots.mdl"
constexpr game::StrImm progs_artifact_lavashield_mdl {68174}; // "progs/artifact_lavashield.mdl"
constexpr game::StrImm progs_artifact_piercer_mdl {68170}; // "progs/artifact_piercer.mdl"
constexpr game::StrImm progs_artifact_sharp_mdl {68168}; // "progs/artifact_sharp.mdl"
constexpr game::StrImm progs_artifact_tome_mdl {68160}; // "progs/artifact_tome.mdl"
constexpr game::StrImm progs_g_plasma_mdl {66923}; // "progs/g_plasma.mdl"
constexpr game::StrImm progs_g_shadaxe_mdl {66921}; // "progs/g_shadaxe.mdl"
constexpr game::StrImm progs_g_shot3_mdl {66922}; // "progs/g_shot3.mdl"
constexpr game::StrImm progs_health_5_mdl {66915}; // "progs/health_5.mdl"
constexpr game::StrImm progs_mon_boil_mdl {68868}; // "progs/mon_boil.mdl"
constexpr game::StrImm progs_mon_bossboglord_mdl {70127}; // "progs/mon_bossboglord.mdl"
constexpr game::StrImm progs_mon_bossicegolem_mdl {70236}; // "progs/mon_bossicegolem.mdl"
constexpr game::StrImm progs_mon_bossnour_mdl {70350}; // "progs/mon_bossnour.mdl"
constexpr game::StrImm progs_mon_centurion_mdl {68883}; // "progs/mon_centurion.mdl"
constexpr game::StrImm progs_mon_dcrossbow_mdl {68891}; // "progs/mon_dcrossbow.mdl"
constexpr game::StrImm progs_mon_deflector_mdl {68913}; // "progs/mon_deflector.mdl"
constexpr game::StrImm progs_mon_dfury_mdl {68935}; // "progs/mon_dfury.mdl"
constexpr game::StrImm progs_mon_dguard_mdl {68951}; // "progs/mon_dguard.mdl"
constexpr game::StrImm progs_mon_dguardq_mdl {68960}; // "progs/mon_dguardq.mdl"
constexpr game::StrImm progs_mon_dknight_mdl {68453}; // "progs/mon_dknight.mdl"
constexpr game::StrImm progs_mon_dlord_mdl {68977}; // "progs/mon_dlord.mdl"
constexpr game::StrImm progs_mon_dprince_mdl {68984}; // "progs/mon_dprince.mdl"
constexpr game::StrImm progs_mon_drole_mdl {68997}; // "progs/mon_drole.mdl"
constexpr game::StrImm progs_mon_dsergeant_mdl {69011}; // "progs/mon_dsergeant.mdl"
constexpr game::StrImm progs_mon_eel_mdl {69020}; // "progs/mon_eel.mdl"
constexpr game::StrImm progs_mon_enforcer_mdl {68761}; // "progs/mon_enforcer.mdl"
constexpr game::StrImm progs_mon_floyd_mdl {69034}; // "progs/mon_floyd.mdl"
constexpr game::StrImm progs_mon_freddie_mdl {69135}; // "progs/mon_freddie.mdl"
constexpr game::StrImm progs_mon_fumigator_mdl {69383}; // "progs/mon_fumigator.mdl"
constexpr game::StrImm progs_mon_gargoyle_mdl {69170}; // "progs/mon_gargoyle.mdl"
constexpr game::StrImm progs_mon_gaunt_mdl {69191}; // "progs/mon_gaunt.mdl"
constexpr game::StrImm progs_mon_golem_mdl {69208}; // "progs/mon_golem.mdl"
constexpr game::StrImm progs_mon_hknight_mdl {68581}; // "progs/mon_hknight.mdl"
constexpr game::StrImm progs_mon_hogre_mdl {69221}; // "progs/mon_hogre.mdl"
constexpr game::StrImm progs_mon_hogreham_mdl {69227}; // "progs/mon_hogreham.mdl"
constexpr game::StrImm progs_mon_hogremac_mdl {69231}; // "progs/mon_hogremac.mdl"
constexpr game::StrImm progs_mon_jim_mdl {69243}; // "progs/mon_jim.mdl"
constexpr game::StrImm progs_mon_judge_mdl {70272}; // "progs/mon_judge.mdl"
constexpr game::StrImm progs_mon_justice_mdl {70299}; // "progs/mon_justice.mdl"
constexpr game::StrImm progs_mon_knight_mdl {68573}; // "progs/mon_knight.mdl"
constexpr game::StrImm progs_mon_lostsoul_mdl {69258}; // "progs/mon_lostsoul.mdl"
constexpr game::StrImm progs_mon_minotaur_mdl {69353}; // "progs/mon_minotaur.mdl"
constexpr game::StrImm progs_mon_ogre_mdl {68740}; // "progs/mon_ogre.mdl"
constexpr game::StrImm progs_mon_ogrefish_mdl {68755}; // "progs/mon_ogrefish.mdl"
constexpr game::StrImm progs_mon_pyro_mdl {69375}; // "progs/mon_pyro.mdl"
constexpr game::StrImm progs_mon_scorpion_mdl {69399}; // "progs/mon_scorpion.mdl"
constexpr game::StrImm progs_mon_seeker_mdl {69463}; // "progs/mon_seeker.mdl"
constexpr game::StrImm progs_mon_sentinel_mdl {69479}; // "progs/mon_sentinel.mdl"
constexpr game::StrImm progs_mon_skullwiz_mdl {69532}; // "progs/mon_skullwiz.mdl"
constexpr game::StrImm progs_mon_soldier_mdl {68844}; // "progs/mon_soldier.mdl"
constexpr game::StrImm progs_mon_spiderg_mdl {69545}; // "progs/mon_spiderg.mdl"
constexpr game::StrImm progs_mon_steelclaw_mdl {69570}; // "progs/mon_steelclaw.mdl"
constexpr game::StrImm progs_mon_swampling_mdl {69591}; // "progs/mon_swampling.mdl"
constexpr game::StrImm progs_mon_voreling_mdl {69609}; // "progs/mon_voreling.mdl"
constexpr game::StrImm progs_mon_wizard_mdl {68578}; // "progs/mon_wizard.mdl"
constexpr game::StrImm progs_mon_wraith_mdl {69682}; // "progs/mon_wraith.mdl"
constexpr game::StrImm progs_mon_zombie_mdl {68582}; // "progs/mon_zombie.mdl"
constexpr game::StrImm progs_mon_zombiek_mdl {69696}; // "progs/mon_zombiek.mdl"
constexpr game::StrImm progs_w {70581}; // "progs/w_"
constexpr game::StrImm progs_w_backpack_mdl {66912}; // "progs/w_backpack.mdl"
constexpr game::StrImm progs_w_blueflail_mdl {69012}; // "progs/w_blueflail.mdl"
constexpr game::StrImm progs_w_chainsaw_mdl {68741}; // "progs/w_chainsaw.mdl"
constexpr game::StrImm progs_w_dcrossbow_mdl {68893}; // "progs/w_dcrossbow.mdl"
constexpr game::StrImm progs_w_dfurysword1_mdl {68938}; // "progs/w_dfurysword1.mdl"
constexpr game::StrImm progs_w_dguardsword_mdl {68953}; // "progs/w_dguardsword.mdl"
constexpr game::StrImm progs_w_dknightsword_mdl {68454}; // "progs/w_dknightsword.mdl"
constexpr game::StrImm progs_w_ogreham_mdl {69229}; // "progs/w_ogreham.mdl"
constexpr game::StrImm progs_w_ogremac_mdl {69232}; // "progs/w_ogremac.mdl"
constexpr game::StrImm progs_w_zombiesword_mdl {69697}; // "progs/w_zombiesword.mdl"
constexpr game::StrImm vr_test_boss {70612}; // "vr_test_boss"
constexpr game::StrImm weapons_gl_loadshort_wav {67668}; // "weapons/gl_loadshort.wav"
constexpr game::StrImm weapons_shellc_wav {67669}; // "weapons/shellc.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_ad_monsters.qc:8
Str VR_PainCrySound (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PainCrySound);
	float t1 = F (86632); // (read before written on a path: the VM's slot)
	float t;
	int ternary, ternary_77502, t0;
	// if(m.ad_pain_sound != "")
	if (QI (QCPP_SNE (E (m)->ad_pain_sound, qstr::empty)))
	{
		// return (m.ad_pain_sound2 != "" && random() < 0.5) ? m.ad_pain_sound2 : m.ad_pain_sound;
		t0 = QI (QCPP_SNE (E (m)->ad_pain_sound2, qstr::empty));
		if (t0)
		{
			t1 = qbi::random () < 0.5f;
		}
		if (QF (t0) && t1)
		{
			ternary = E (m)->ad_pain_sound2.id ();
			return Str (ternary);
		}
		ternary = E (m)->ad_pain_sound.id ();
		return Str (ternary);
	}
	// for(float t = 0; t < VR_DUMMY_TYPES; t++)
	t = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(t < G->VR_DUMMY_TYPES_))
			break;
		// VR_Dummy_Type(t);
		qc::VR_Dummy_Type (t);
		// if(vr_dt_class == m.classname)
		if (QCPP_SEQ (G->vr_dt_class, E (m)->classname))
		{
			// return (vr_dt_snd2 != "" && random() < 0.5) ? vr_dt_snd2 : vr_dt_snd1;
			t0 = QI (QCPP_SNE (G->vr_dt_snd2, qstr::empty));
			if (t0)
			{
				t1 = qbi::random () < 0.5f;
			}
			if (QF (t0) && t1)
			{
				ternary_77502 = G->vr_dt_snd2.id ();
				return Str (ternary_77502);
			}
			ternary_77502 = G->vr_dt_snd1.id ();
			return Str (ternary_77502);
		}
		// }
		t = t + 1.0f;
	}
	// return "";
	return qstr::empty;
}

// vr_ad_monsters.qc:41
void VR_AD_Mon (Ent self, float xBits, float xForward, float xUp, float xRadius, float xCorpseH)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_Mon);
	// self.vr_ad_mon = VR_ADM_ON | xBits;
	self.set (&qfields::vr_ad_mon, (float)((int)G->TRUE_ | (int)xBits));
	// self.vr_ad_headf = xForward;
	self.set (&qfields::vr_ad_headf, xForward);
	// self.vr_ad_headu = xUp;
	self.set (&qfields::vr_ad_headu, xUp);
	// self.vr_ad_headr = xRadius;
	self.set (&qfields::vr_ad_headr, xRadius);
	// self.vr_ad_headl = 0;
	self.set (&qfields::vr_ad_headl, 0.0f);
	// self.vr_ad_corpseh = xCorpseH;
	self.set (&qfields::vr_ad_corpseh, xCorpseH);
	// };
}

// vr_ad_monsters.qc:54
void VR_AD_MonKd ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_MonKd);
	float xBits = F (OFS_PARM0);
	float xForward = F (OFS_PARM1);
	float xUp = F (OFS_PARM2);
	float xRadius = F (OFS_PARM3);
	float xCorpseH = F (OFS_PARM4);
	float xKdH = F (OFS_PARM5);
	float xLastA = F (OFS_PARM6);
	float xFirstA = F (OFS_PARM7);
	float xLastB, xFirstB;
	// float xLastB, float xFirstB) VR_AD_MonKd =
	xLastB = F (54559);
	xFirstB = F (54562);
	// VR_AD_Mon(xBits, xForward, xUp, xRadius, xCorpseH);
	qc::VR_AD_Mon (game::self (), xBits, xForward, xUp, xRadius, xCorpseH);
	// VR_Knockdown_SetupReverse(xKdH, xLastA, xFirstA, xLastB, xFirstB);
	qc::VR_Knockdown_SetupReverse (game::self (), xKdH, xLastA, xFirstA, xLastB, xFirstB);
	// };
	QCPP_DONE ();
	return;
}

// vr_ad_monsters.qc:63
void VR_AD_ZombiePain (Ent xInflictor, Ent xAttacker, float xTake)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_ZombiePain);
	const Ent self = game::self ();
	float t0;
	int t;
	// if(self.ad_classtype == ad_CT_MONZOMBIEK)
	if (self->ad_classtype == G->ad_CT_MONZOMBIEK)
	{
		// ad_zombiek_pain(xInflictor, xAttacker, xTake);
		qc::ad_zombiek_pain (xInflictor, xAttacker, xTake);
		// else
		// ad_zombie_pain(xInflictor, xAttacker, xTake);
	}
	else
	{
		qc::ad_zombie_pain (xInflictor, xAttacker, xTake);
		// if(self.health <= 0 || self.vr_knockdown)
	}
	if ((self->health <= 0.0f) || self->vr_knockdown)
	{
		// return;
		return;
	}
	// void() t = self.think;
	t = self->think.num ();
	// if(t == ad_zombie_paine2 || t == ad_zombie_painb2 || t == ad_zombiek_paine2 || t == ad_zombiek_paind2)
	t0 = (t == G->ad_zombie_paine2.num ()) || (t == G->ad_zombie_painb2.num ());
	t0 = t0 || (t == G->ad_zombiek_paine2.num ());
	if (t0 || (t == G->ad_zombiek_paind2.num ()))
	{
		// VR_Knockdown_ZombieFall(self, xAttacker);
		qc::VR_Knockdown_ZombieFall (G->self, xAttacker);
	}
	// };
}

// vr_ad_monsters.qc:91
void VR_AD_DeathPrecache ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_DeathPrecache);
	// if(vr_ad_deathprecached || AD_Rules() || !vr_ad_data)
	if (!(G->vr_ad_deathprecached != 0.0f))
	{
		F (OFS_RETURN) = qc::AD_Rules ();
	}
	if ((G->vr_ad_deathprecached || F (OFS_RETURN)) || (!G->vr_ad_data))
	{
		// return;
		return;
	}
	// vr_ad_deathprecached = TRUE;
	G->vr_ad_deathprecached = G->TRUE_;
	// precache_model(ad_MODEL_BACKPACK);
	bi::precache_model (Str (G->ad_MODEL_BACKPACK));
	// precache_model(ad_GIB1_BLOOD);
	bi::precache_model (Str (G->ad_GIB1_BLOOD));
	// precache_model(ad_GIB2_BLOOD);
	bi::precache_model (Str (G->ad_GIB2_BLOOD));
	// precache_model(ad_GIB3_BLOOD);
	bi::precache_model (Str (G->ad_GIB3_BLOOD));
	// precache_model(ad_GIB4_BLOOD);
	bi::precache_model (Str (G->ad_GIB4_BLOOD));
	// precache_model(ad_GIB5_BLOOD);
	bi::precache_model (Str (G->ad_GIB5_BLOOD));
	// precache_model(ad_MODEL_EMPTY);
	bi::precache_model (Str (G->ad_MODEL_EMPTY));
	// precache_model(ad_SEXP_SMALL);
	bi::precache_model (Str (G->ad_SEXP_SMALL));
	// precache_model(ad_SEXP_MED);
	bi::precache_model (Str (G->ad_SEXP_MED));
	// precache_model(ad_SEXP_BIG);
	bi::precache_model (Str (G->ad_SEXP_BIG));
	// precache_model(ad_SEXP_PLASMA_SMALL);
	bi::precache_model (Str (G->ad_SEXP_PLASMA_SMALL));
	// precache_model(ad_SEXP_PLASMA_BIG);
	bi::precache_model (Str (G->ad_SEXP_PLASMA_BIG));
	// precache_model(ad_SEXP_POISON_SMALL);
	bi::precache_model (Str (G->ad_SEXP_POISON_SMALL));
	// precache_model(ad_SEXP_POISON_MED);
	bi::precache_model (Str (G->ad_SEXP_POISON_MED));
	// precache_model(ad_SEXP_ELECTRIC);
	bi::precache_model (Str (G->ad_SEXP_ELECTRIC));
	// precache_model(ad_SBURST_SMOKE);
	bi::precache_model (Str (G->ad_SBURST_SMOKE));
	// precache_model(ad_MODEL_PROJ_SMOKE);
	bi::precache_model (Str (G->ad_MODEL_PROJ_SMOKE));
	// precache_model(ad_MODEL_PROJ_FLESH);
	bi::precache_model (Str (G->ad_MODEL_PROJ_FLESH));
	// precache_model(ad_MODEL_PROJ_FLESHP);
	bi::precache_model (Str (G->ad_MODEL_PROJ_FLESHP));
	// precache_model(ad_MODEL_PROJ_DIAM2); // (its first load in a fight: 160 ms)
	bi::precache_model (Str (G->ad_MODEL_PROJ_DIAM2));
	// precache_model(ad_MODEL_PROJ_SHELLC);
	bi::precache_model (Str (G->ad_MODEL_PROJ_SHELLC));
	// precache_model(ad_MODEL_PROJ_NG);
	bi::precache_model (Str (G->ad_MODEL_PROJ_NG));
	// precache_model(ad_MODEL_PROJ_SNG);
	bi::precache_model (Str (G->ad_MODEL_PROJ_SNG));
	// precache_model(ad_MODEL_PROJ_GRENADE);
	bi::precache_model (Str (G->ad_MODEL_PROJ_GRENADE));
	// precache_model(ad_MODEL_PROJ_ROCKET);
	bi::precache_model (Str (G->ad_MODEL_PROJ_ROCKET));
	// precache_sound(ad_SOUND_REXP3);
	bi::precache_sound (Str (G->ad_SOUND_REXP3));
	// precache_sound(ad_SOUND_RESIST_ROCKET);
	bi::precache_sound (Str (G->ad_SOUND_RESIST_ROCKET));
	// precache_sound("weapons/gl_loadshort.wav");
	bi::precache_sound (qstr::weapons_gl_loadshort_wav);
	// precache_sound("weapons/shellc.wav"); // (the soldiers' shell casings falling)
	bi::precache_sound (qstr::weapons_shellc_wav);
	// precache_sound("demon/dland2.wav");
	bi::precache_sound (qstr::demon_dland2_wav);
	// precache_sound(ad_GIB_SOUND_UDEATH);
	bi::precache_sound (Str (G->ad_GIB_SOUND_UDEATH));
	// precache_sound(ad_GIB_SOUND_HEAVY);
	bi::precache_sound (Str (G->ad_GIB_SOUND_HEAVY));
	// precache_sound(ad_GIB_SOUND_HEAVY2);
	bi::precache_sound (Str (G->ad_GIB_SOUND_HEAVY2));
	// precache_sound(ad_GIB1_SOUND);
	bi::precache_sound (Str (G->ad_GIB1_SOUND));
	// precache_sound(ad_GIB3_SOUND);
	bi::precache_sound (Str (G->ad_GIB3_SOUND));
	// precache_sound(ad_GIB5_SOUND);
	bi::precache_sound (Str (G->ad_GIB5_SOUND));
	// precache_sound(ad_GIBHIT1_SOUND);
	bi::precache_sound (Str (G->ad_GIBHIT1_SOUND));
	// precache_sound(ad_GIBHIT2_SOUND);
	bi::precache_sound (Str (G->ad_GIBHIT2_SOUND));
	// precache_sound(ad_GIBHIT3_SOUND);
	bi::precache_sound (Str (G->ad_GIBHIT3_SOUND));
	// precache_sound(ad_GIBHIT4_SOUND);
	bi::precache_sound (Str (G->ad_GIBHIT4_SOUND));
	// precache_sound(ad_GIBHIT5_SOUND);
	bi::precache_sound (Str (G->ad_GIBHIT5_SOUND));
	// precache_sound(ad_GIBHIT1_STONESOUND);
	bi::precache_sound (Str (G->ad_GIBHIT1_STONESOUND));
	// precache_sound(ad_GIBHIT3_STONESOUND);
	bi::precache_sound (Str (G->ad_GIBHIT3_STONESOUND));
	// precache_sound(ad_GIBHIT5_STONESOUND);
	bi::precache_sound (Str (G->ad_GIBHIT5_STONESOUND));
	// precache_sound(ad_GIBHIT1_METALSOUND);
	bi::precache_sound (Str (G->ad_GIBHIT1_METALSOUND));
	// precache_sound(ad_GIBHIT3_METALSOUND);
	bi::precache_sound (Str (G->ad_GIBHIT3_METALSOUND));
	// precache_sound(ad_GIBHIT5_METALSOUND);
	bi::precache_sound (Str (G->ad_GIBHIT5_METALSOUND));
	// precache_sound(ad_GIB_SOUND_METALA);
	bi::precache_sound (Str (G->ad_GIB_SOUND_METALA));
	// precache_sound(ad_GIB_SOUND_METALB);
	bi::precache_sound (Str (G->ad_GIB_SOUND_METALB));
	// precache_sound(ad_GIB_SOUND_CHAIN);
	bi::precache_sound (Str (G->ad_GIB_SOUND_CHAIN));
	// precache_sound(ad_GIB_SOUND_WOOD);
	bi::precache_sound (Str (G->ad_GIB_SOUND_WOOD));
	// precache_sound(ad_GIB_SOUND_ACID);
	bi::precache_sound (Str (G->ad_GIB_SOUND_ACID));
	// precache_sound(ad_GIB_SOUND_SDEATH);
	bi::precache_sound (Str (G->ad_GIB_SOUND_SDEATH));
	// precache_sound(ad_SOUND_FS_SLOW1);
	bi::precache_sound (Str (G->ad_SOUND_FS_SLOW1));
	// precache_sound(ad_SOUND_FS_SLOW2);
	bi::precache_sound (Str (G->ad_SOUND_FS_SLOW2));
	// precache_sound(ad_SOUND_FS_SLOW3);
	bi::precache_sound (Str (G->ad_SOUND_FS_SLOW3));
	// precache_sound(ad_SOUND_FS_SLOW4);
	bi::precache_sound (Str (G->ad_SOUND_FS_SLOW4));
	// precache_sound(ad_SOUND_FS_SLOW5);
	bi::precache_sound (Str (G->ad_SOUND_FS_SLOW5));
	// precache_sound(ad_SOUND_FS_DRAG1);
	bi::precache_sound (Str (G->ad_SOUND_FS_DRAG1));
	// precache_sound(ad_SOUND_FS_DRAG2);
	bi::precache_sound (Str (G->ad_SOUND_FS_DRAG2));
	// precache_sound(ad_SOUND_FS_DRAG3);
	bi::precache_sound (Str (G->ad_SOUND_FS_DRAG3));
	// precache_sound(ad_SOUND_FS_DRAG4);
	bi::precache_sound (Str (G->ad_SOUND_FS_DRAG4));
	// precache_sound(ad_SOUND_FS_DRAG5);
	bi::precache_sound (Str (G->ad_SOUND_FS_DRAG5));
	// precache_sound(ad_SOUND_FS_LIGHT1);
	bi::precache_sound (Str (G->ad_SOUND_FS_LIGHT1));
	// precache_sound(ad_SOUND_FS_LIGHT2);
	bi::precache_sound (Str (G->ad_SOUND_FS_LIGHT2));
	// precache_sound(ad_SOUND_FS_LIGHT3);
	bi::precache_sound (Str (G->ad_SOUND_FS_LIGHT3));
	// precache_sound(ad_SOUND_FS_LIGHT4);
	bi::precache_sound (Str (G->ad_SOUND_FS_LIGHT4));
	// precache_sound(ad_SOUND_FS_LIGHT5);
	bi::precache_sound (Str (G->ad_SOUND_FS_LIGHT5));
	// precache_sound(ad_SOUND_FS_MEDIUM1);
	bi::precache_sound (Str (G->ad_SOUND_FS_MEDIUM1));
	// precache_sound(ad_SOUND_FS_MEDIUM2);
	bi::precache_sound (Str (G->ad_SOUND_FS_MEDIUM2));
	// precache_sound(ad_SOUND_FS_MEDIUM3);
	bi::precache_sound (Str (G->ad_SOUND_FS_MEDIUM3));
	// precache_sound(ad_SOUND_FS_MEDIUM4);
	bi::precache_sound (Str (G->ad_SOUND_FS_MEDIUM4));
	// precache_sound(ad_SOUND_FS_MEDIUM5);
	bi::precache_sound (Str (G->ad_SOUND_FS_MEDIUM5));
	// precache_sound(ad_SOUND_FS_HEAVY1);
	bi::precache_sound (Str (G->ad_SOUND_FS_HEAVY1));
	// precache_sound(ad_SOUND_FS_HEAVY2);
	bi::precache_sound (Str (G->ad_SOUND_FS_HEAVY2));
	// precache_sound(ad_SOUND_FS_HEAVY3);
	bi::precache_sound (Str (G->ad_SOUND_FS_HEAVY3));
	// precache_sound(ad_SOUND_FS_HEAVY4);
	bi::precache_sound (Str (G->ad_SOUND_FS_HEAVY4));
	// precache_sound(ad_SOUND_FS_HEAVY5);
	bi::precache_sound (Str (G->ad_SOUND_FS_HEAVY5));
	// precache_sound(ad_SOUND_FS_LARGE1);
	bi::precache_sound (Str (G->ad_SOUND_FS_LARGE1));
	// precache_sound(ad_SOUND_FS_LARGE2);
	bi::precache_sound (Str (G->ad_SOUND_FS_LARGE2));
	// precache_sound(ad_SOUND_FS_LARGE3);
	bi::precache_sound (Str (G->ad_SOUND_FS_LARGE3));
	// precache_sound(ad_SOUND_FS_LARGE4);
	bi::precache_sound (Str (G->ad_SOUND_FS_LARGE4));
	// precache_sound(ad_SOUND_FS_LARGE5);
	bi::precache_sound (Str (G->ad_SOUND_FS_LARGE5));
	// precache_sound(ad_SOUND_FS_GIANT1);
	bi::precache_sound (Str (G->ad_SOUND_FS_GIANT1));
	// precache_sound(ad_SOUND_FS_GIANT2);
	bi::precache_sound (Str (G->ad_SOUND_FS_GIANT2));
	// precache_sound(ad_SOUND_FS_GIANT3);
	bi::precache_sound (Str (G->ad_SOUND_FS_GIANT3));
	// precache_sound(ad_SOUND_FS_GIANT4);
	bi::precache_sound (Str (G->ad_SOUND_FS_GIANT4));
	// precache_sound(ad_SOUND_FS_GIANT5);
	bi::precache_sound (Str (G->ad_SOUND_FS_GIANT5));
	// };
}

// vr_ad_monsters.qc:190
void VR_AD_MonsterSetup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_MonsterSetup);
	const Ent self = game::self ();
	float t;
	int t0;
	// float t = self.ad_classtype;
	t = self->ad_classtype;
	// VR_AD_DeathPrecache();
	qc::VR_AD_DeathPrecache ();
	// self.vr_ad_mon = 0;
	self.set (&qfields::vr_ad_mon, 0.0f);
	// VR_ADGun_Prepare(t); // (an armed soldier's gun: made and precached as it spawns, not at its death: vr_ad_enemyguns.qc)
	qc::VR_ADGun_Prepare (t);
	// VR_ADMelee_Prepare(t); // (a melee monster's weapons likewise: vr_ad_melee.qc)
	qc::VR_ADMelee_Prepare (t);
	// if(t == ad_CT_MONDKNIGHT || t == ad_CT_MONDPRINCE)
	if ((t == G->ad_CT_MONDKNIGHT) || (t == G->ad_CT_MONDPRINCE))
	{
		// cvarh_vr_knockdown_chance_hknight, 223, 212, 243, 224);
		F (54559) = 243.0f;
		F (54562) = 224.0f;
		QCALL (qc::VR_AD_MonKd,
		       6.0f,
		       7.0f,
		       32.0f,
		       7.0f,
		       G->cvarh_vr_corpse_health_hellknight,
		       G->cvarh_vr_knockdown_chance_hknight,
		       223.0f,
		       212.0f);
		// };
		return;
	}
	// else if(t == ad_CT_MONARMYROCKET || t == ad_CT_MONARMYGRENADE || t == ad_CT_MONARMYPLASMA || t == ad_CT_MONARMY)
	t0 = QI ((t == G->ad_CT_MONARMYROCKET) || (t == G->ad_CT_MONARMYGRENADE));
	t0 = QI (QF (t0) || (t == G->ad_CT_MONARMYPLASMA));
	if (QF (t0) || (t == G->VR_DUMMY_HEALTH_))
	{
		// VR_AD_MonKd(0, 3, 23, 7.2, cvarh_vr_corpse_health_grunt, cvarh_vr_knockdown_chance_army, 17, 8, 28, 18);
		F (54559) = 28.0f;
		F (54562) = 18.0f;
		QCALL (qc::VR_AD_MonKd,
		       0.0f,
		       3.0f,
		       23.0f,
		       7.19999981f,
		       G->cvarh_vr_corpse_health_grunt,
		       G->cvarh_vr_knockdown_chance_army,
		       17.0f,
		       8.0f);
		// };
		return;
	}
	// else if(t == ad_CT_MONZOMBIEK)
	if (t == G->ad_CT_MONZOMBIEK)
	{
		// VR_AD_Mon(VR_ADM_MELEE | VR_ADM_ARMOUR | VR_ADM_ZOMBIE, 3, 21.5, 7, cvarh_vr_corpse_health_zombie);
		qc::VR_AD_Mon (self, 14.0f, 3.0f, 21.5f, 7.0f, G->cvarh_vr_corpse_health_zombie);
		// self.vr_ad_headl = 3;
		self.set (&qfields::vr_ad_headl, 3.0f);
		// VR_Knockdown_SetupOwn(cvarh_vr_knockdown_chance_zombie, 132, ad_zombiek_paine13);
		qc::VR_Knockdown_SetupOwn (self, G->cvarh_vr_knockdown_chance_zombie, 132.0f, G->ad_zombiek_paine13);
		// if(self.ad_th_pain == ad_zombiek_pain)
		if (!(self->ad_th_pain == G->ad_zombiek_pain))
		{
			return;
		}
		// self.ad_th_pain = VR_AD_ZombiePain; // (its fall a ragdoll's)
		self.set (&qfields::ad_th_pain, G->VR_AD_ZombiePain);
		// };
		return;
	}
	// else if(t == ad_CT_MONDCROSS)
	if (t == G->ad_CT_MONDCROSS)
	{
		// cvarh_vr_knockdown_chance_knight, 235, 225, 255, 236);
		F (54559) = 255.0f;
		F (54562) = 236.0f;
		QCALL (qc::VR_AD_MonKd,
		       6.0f,
		       4.5f,
		       21.5f,
		       6.0f,
		       G->cvarh_vr_corpse_health_knight,
		       G->cvarh_vr_knockdown_chance_knight,
		       235.0f,
		       225.0f);
		// };
		return;
	}
	// else if(t == ad_CT_MONHOGRE)
	if (t == G->ad_CT_MONHOGRE)
	{
		// cvarh_vr_knockdown_chance_ogre, 173, 164, 187, 174);
		F (54559) = 187.0f;
		F (54562) = 174.0f;
		QCALL (qc::VR_AD_MonKd,
		       G->VR_ATT_DAGGER_,
		       10.5f,
		       27.0f,
		       7.5f,
		       G->cvarh_vr_corpse_health_ogre,
		       G->cvarh_vr_knockdown_chance_ogre,
		       173.0f,
		       164.0f);
		// };
		return;
	}
	// else if(t == ad_CT_MONHOGREMAC)
	if (t == G->VR_RT_GIVEUP_)
	{
		// cvarh_vr_knockdown_chance_ogre, 141, 132, 155, 142);
		F (54559) = 155.0f;
		F (54562) = 142.0f;
		QCALL (qc::VR_AD_MonKd,
		       G->VR_ATT_DAGGER_,
		       10.0f,
		       26.5f,
		       7.5f,
		       G->cvarh_vr_corpse_health_ogre,
		       G->cvarh_vr_knockdown_chance_ogre,
		       141.0f,
		       132.0f);
		// };
		return;
	}
	// else if(t == ad_CT_MONSPIDER || t == ad_CT_MINIONSPIDER)
	if ((t == G->ad_CT_MONSPIDER) || (t == G->ad_CT_MINIONSPIDER))
	{
		// cvarh_vr_knockdown_chance_crawler, 133, 114, -1, -1);
		F (54559) = -1.0f;
		F (54562) = -1.0f;
		QCALL (qc::VR_AD_MonKd,
		       18.0f,
		       6.0f,
		       -15.0f,
		       6.0f,
		       G->cvarh_vr_corpse_health_scourge,
		       G->cvarh_vr_knockdown_chance_crawler,
		       133.0f,
		       114.0f);
		// };
		return;
	}
	// else if(t == ad_CT_MONDGUARD)
	if (t == G->VR_LEAN_RANGE_)
	{
		// cvarh_vr_knockdown_chance_hknight, 206, 195, 226, 207);
		F (54559) = 226.0f;
		F (54562) = 207.0f;
		QCALL (qc::VR_AD_MonKd,
		       6.0f,
		       6.0f,
		       22.5f,
		       5.5f,
		       G->cvarh_vr_corpse_health_hellknight,
		       G->cvarh_vr_knockdown_chance_hknight,
		       206.0f,
		       195.0f);
		// };
		return;
	}
	// else if(t == ad_CT_MONSKULLW)
	if (t == G->ad_CT_MONSKULLW)
	{
		// VR_AD_Mon(VR_ADM_NOHEAD, 5, 25, 7, cvarh_vr_corpse_health_grunt); // (its death throws its skull: never beheaded)
		qc::VR_AD_Mon (self, G->QVR_VRBITS0_MAINHAND_PREVGRABBING_, 5.0f, 25.0f, 7.0f, G->cvarh_vr_corpse_health_grunt);
		// VR_Knockdown_SetupReverse(cvarh_vr_knockdown_chance_army, 14, 0, -1, -1);
		qc::VR_Knockdown_SetupReverse (self, G->cvarh_vr_knockdown_chance_army, 14.0f, 0.0f, -1.0f, -1.0f);
		// };
		return;
	}
	// else if(t == ad_CT_MONHOGREHAM)
	if (t == G->ad_CT_MONHOGREHAM)
	{
		// cvarh_vr_knockdown_chance_ogre, 146, 137, 160, 147);
		F (54559) = 160.0f;
		F (54562) = 147.0f;
		QCALL (qc::VR_AD_MonKd,
		       G->VR_ATT_DAGGER_,
		       7.0f,
		       28.5f,
		       7.5f,
		       G->cvarh_vr_corpse_health_ogre,
		       G->cvarh_vr_knockdown_chance_ogre,
		       146.0f,
		       137.0f);
		// };
		return;
	}
	// else if(t == ad_CT_MONMINOTAUR)
	if (t == G->ad_CT_MONMINOTAUR)
	{
		// cvarh_vr_knockdown_chance_shambler, 60, 36, -1, -1);
		F (54559) = -1.0f;
		F (54562) = -1.0f;
		QCALL (qc::VR_AD_MonKd,
		       G->VR_ATT_DAGGER_,
		       14.0f,
		       58.0f,
		       11.0f,
		       G->cvarh_vr_corpse_health_shambler,
		       G->cvarh_vr_knockdown_chance_shambler,
		       60.0f,
		       36.0f);
		// };
		return;
	}
	// else if(t == ad_CT_MONDFURY)
	if (t == G->ad_CT_MONDFURY)
	{
		// cvarh_vr_knockdown_chance_hknight, 240, 224, 254, 241);
		F (54559) = 254.0f;
		F (54562) = 241.0f;
		QCALL (qc::VR_AD_MonKd,
		       6.0f,
		       4.0f,
		       36.5f,
		       7.0f,
		       G->cvarh_vr_corpse_health_hellknight,
		       G->cvarh_vr_knockdown_chance_hknight,
		       240.0f,
		       224.0f);
		// };
		return;
	}
	// else if(t == ad_CT_MONDEFENDER || t == ad_CT_MONELIMATOR || t == ad_CT_MONENFORCER)
	t0 = QI ((t == G->ad_CT_MONDEFENDER) || (t == G->ad_CT_MONELIMATOR));
	if (QF (t0) || (t == G->ad_CT_MONENFORCER))
	{
		// cvarh_vr_knockdown_chance_enforcer, 54, 41, 65, 55);
		F (54559) = 65.0f;
		F (54562) = 55.0f;
		QCALL (qc::VR_AD_MonKd,
		       G->QVR_HS_RIGHT_SHOULDER_HOLSTER_,
		       -4.0f,
		       29.0f,
		       6.0f,
		       G->cvarh_vr_corpse_health_enforcer,
		       G->cvarh_vr_knockdown_chance_enforcer,
		       54.0f,
		       41.0f);
		// };
		return;
	}
	// else if(t == ad_CT_MONGARGOYLE || t == ad_CT_MINIONGARGOYLE)
	if ((t == G->ad_CT_MONGARGOYLE) || (t == G->ad_CT_MINIONGARGOYLE))
	{
		// VR_AD_Mon(VR_ADM_MELEE, 10, 21, 8, cvarh_vr_corpse_health_scrag);
		qc::VR_AD_Mon (self, G->VR_ATT_DAGGER_, 10.0f, 21.0f, 8.0f, G->cvarh_vr_corpse_health_scrag);
		// };
		return;
	}
	// else if(t == ad_CT_MONGAUNT || t == ad_CT_MINIONGAUNT)
	if ((t == G->ad_CT_MONGAUNT) || (t == G->ad_CT_MINIONGAUNT))
	{
		// VR_AD_Mon(0, 8, 3, 6, cvarh_vr_corpse_health_scrag);
		qc::VR_AD_Mon (self, 0.0f, 8.0f, 3.0f, 6.0f, G->cvarh_vr_corpse_health_scrag);
		// };
		return;
	}
	// else if(t == ad_CT_MONSWAMPLING || t == ad_CT_MONVORELING || t == ad_CT_MINIONVORELING)
	t0 = QI ((t == G->ad_CT_MONSWAMPLING) || (t == G->ad_CT_MONVORELING));
	if (QF (t0) || (t == G->ad_CT_MINIONVORELING))
	{
		// cvarh_vr_knockdown_chance_dog, 63, 58, 70, 64);
		F (54559) = 70.0f;
		F (54562) = 64.0f;
		QCALL (qc::VR_AD_MonKd,
		       G->VR_ATT_DAGGER_,
		       0.0f,
		       -4.5f,
		       4.0f,
		       G->cvarh_vr_corpse_health_dog,
		       G->cvarh_vr_knockdown_chance_dog,
		       63.0f,
		       58.0f);
		// };
		return;
	}
	// else if(t == ad_CT_MONCENTURION)
	if (t == G->ad_CT_MONCENTURION)
	{
		// VR_AD_Mon(VR_ADM_ARMOUR, 0, 36.5, 5.5, cvarh_vr_corpse_health_enforcer);
		qc::VR_AD_Mon (self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, 0.0f, 36.5f, 5.5f, G->cvarh_vr_corpse_health_enforcer);
		// };
		return;
	}
	// else if(t == ad_CT_MONDROLE)
	if (t == G->ad_CT_MONDROLE)
	{
		// cvarh_vr_knockdown_chance_shambler, 194, 169, -1, -1);
		F (54559) = -1.0f;
		F (54562) = -1.0f;
		QCALL (qc::VR_AD_MonKd,
		       G->VR_ATT_DAGGER_,
		       17.0f,
		       51.0f,
		       7.0f,
		       G->cvarh_vr_corpse_health_shambler,
		       G->cvarh_vr_knockdown_chance_shambler,
		       194.0f,
		       169.0f);
		// };
		return;
	}
	// else if(t == ad_CT_MONSCORPION || t == ad_CT_MINIONSCORPION)
	if ((t == G->ad_CT_MONSCORPION) || (t == G->ad_CT_MINIONSCORPION))
	{
		// cvarh_vr_knockdown_chance_crawler, 94, 74, -1, -1);
		F (54559) = -1.0f;
		F (54562) = -1.0f;
		QCALL (qc::VR_AD_MonKd,
		       18.0f,
		       14.0f,
		       -9.5f,
		       6.0f,
		       G->cvarh_vr_corpse_health_scourge,
		       G->cvarh_vr_knockdown_chance_crawler,
		       94.0f,
		       74.0f);
		// };
		return;
	}
	// else if(t == ad_CT_MONGOLEM)
	if (t == G->ad_CT_MONGOLEM)
	{
		// cvarh_vr_knockdown_chance_shambler, 178, 157, -1, -1);
		F (54559) = -1.0f;
		F (54562) = -1.0f;
		QCALL (qc::VR_AD_MonKd,
		       6.0f,
		       8.0f,
		       74.0f,
		       10.0f,
		       G->cvarh_vr_corpse_health_shambler,
		       G->cvarh_vr_knockdown_chance_shambler,
		       178.0f,
		       157.0f);
		// };
		return;
	}
	// else if(t == ad_CT_MONDSERG)
	if (t == G->ad_CT_MONDSERG)
	{
		// cvarh_vr_knockdown_chance_hknight, 234, 223, 254, 235);
		F (54559) = 254.0f;
		F (54562) = 235.0f;
		QCALL (qc::VR_AD_MonKd,
		       6.0f,
		       7.0f,
		       32.0f,
		       7.0f,
		       G->cvarh_vr_corpse_health_hellknight,
		       G->cvarh_vr_knockdown_chance_hknight,
		       234.0f,
		       223.0f);
		// };
		return;
	}
	// else if(t == ad_CT_MONBOGLORD)
	if (t == G->ad_CT_MONBOGLORD)
	{
		// cvarh_vr_knockdown_chance_shambler, 93, 83, -1, -1);
		F (54559) = -1.0f;
		F (54562) = -1.0f;
		QCALL (qc::VR_AD_MonKd,
		       G->VR_ATT_DAGGER_,
		       18.0f,
		       81.0f,
		       15.5f,
		       G->cvarh_vr_corpse_health_shambler,
		       G->cvarh_vr_knockdown_chance_shambler,
		       93.0f,
		       83.0f);
		// };
		return;
	}
	// else if(t == ad_CT_MONSEEKER)
	if (t == G->ad_CT_MONSEEKER)
	{
		// cvarh_vr_knockdown_chance_enforcer, 70, 59, 196, 185);
		F (54559) = 196.0f;
		F (54562) = 185.0f;
		QCALL (qc::VR_AD_MonKd,
		       6.0f,
		       24.0f,
		       48.5f,
		       5.0f,
		       G->cvarh_vr_corpse_health_enforcer,
		       G->cvarh_vr_knockdown_chance_enforcer,
		       70.0f,
		       59.0f);
		// };
		return;
	}
	// else if(t == ad_CT_MONPYRO || t == ad_CT_MONFUMIGATOR)
	if ((t == G->ad_CT_MONPYRO) || (t == G->ad_CT_MONFUMIGATOR))
	{
		// cvarh_vr_knockdown_chance_enforcer, 54, 41, 65, 55);
		F (54559) = 65.0f;
		F (54562) = 55.0f;
		QCALL (qc::VR_AD_MonKd,
		       G->QVR_HS_RIGHT_SHOULDER_HOLSTER_,
		       -4.5f,
		       29.0f,
		       5.5f,
		       G->cvarh_vr_corpse_health_enforcer,
		       G->cvarh_vr_knockdown_chance_enforcer,
		       54.0f,
		       41.0f);
		// };
		return;
	}
	// else if(t == ad_CT_MONFREDDIE)
	if (t == G->ad_CT_MONFREDDIE)
	{
		// cvarh_vr_knockdown_chance_ogre, 146, 112, -1, -1);
		F (54559) = -1.0f;
		F (54562) = -1.0f;
		QCALL (qc::VR_AD_MonKd,
		       6.0f,
		       7.5f,
		       49.5f,
		       6.0f,
		       G->cvarh_vr_corpse_health_ogre,
		       G->cvarh_vr_knockdown_chance_ogre,
		       146.0f,
		       112.0f);
		// };
		return;
	}
	// else if(t == ad_CT_MONJUSTICE)
	if (t == G->ad_CT_MONJUSTICE)
	{
		// cvarh_vr_knockdown_chance_hknight, 121, 112, 111, 103);
		F (54559) = 111.0f;
		F (54562) = 103.0f;
		QCALL (qc::VR_AD_MonKd,
		       6.0f,
		       3.0f,
		       45.5f,
		       7.5f,
		       G->cvarh_vr_corpse_health_hellknight,
		       G->cvarh_vr_knockdown_chance_hknight,
		       121.0f,
		       112.0f);
		// };
		return;
	}
	// else if(t == ad_CT_MONEEL)
	if (t == G->ad_CT_MONEEL)
	{
		// VR_AD_Mon(VR_ADM_MELEE, 18, 0, 4.5, cvarh_vr_corpse_health_eel);
		qc::VR_AD_Mon (self, G->VR_ATT_DAGGER_, 18.0f, 0.0f, 4.5f, G->cvarh_vr_corpse_health_eel);
		// };
		return;
	}
	// else if(t == ad_CT_MONHELLK || t == ad_CT_MONDLORD || t == ad_CT_MONDGUARDQ)
	t0 = QI ((t == G->VR_ESHOVE_DECEL_) || (t == G->ad_CT_MONDLORD));
	if (QF (t0) || (t == G->ad_CT_MONDGUARDQ))
	{
		// cvarh_vr_knockdown_chance_hknight, 53, 42, 62, 54);
		F (54559) = 62.0f;
		F (54562) = 54.0f;
		QCALL (qc::VR_AD_MonKd,
		       6.0f,
		       8.0f,
		       33.0f,
		       7.0f,
		       G->cvarh_vr_corpse_health_hellknight,
		       G->cvarh_vr_knockdown_chance_hknight,
		       53.0f,
		       42.0f);
		// };
		return;
	}
	// else if(t == ad_CT_MONKNIGHT)
	if (t == G->ad_CT_MONKNIGHT)
	{
		// cvarh_vr_knockdown_chance_knight, 75, 66, 86, 76);
		F (54559) = 86.0f;
		F (54562) = 76.0f;
		QCALL (qc::VR_AD_MonKd,
		       6.0f,
		       3.0f,
		       22.0f,
		       5.5f,
		       G->cvarh_vr_corpse_health_knight,
		       G->cvarh_vr_knockdown_chance_knight,
		       75.0f,
		       66.0f);
		// };
		return;
	}
	// else if(t == ad_CT_MONOGRE)
	if (t == G->ad_CT_MONOGRE)
	{
		// cvarh_vr_knockdown_chance_ogre, 125, 112, 135, 126);
		F (54559) = 135.0f;
		F (54562) = 126.0f;
		QCALL (qc::VR_AD_MonKd,
		       G->VR_ATT_DAGGER_,
		       10.5f,
		       28.5f,
		       7.5f,
		       G->cvarh_vr_corpse_health_ogre,
		       G->cvarh_vr_knockdown_chance_ogre,
		       125.0f,
		       112.0f);
		// };
		return;
	}
	// else if(t == ad_CT_MONDEFLECTOR)
	if (t == G->ad_CT_MONDEFLECTOR)
	{
		// cvarh_vr_knockdown_chance_enforcer, 64, 51, 75, 65);
		F (54559) = 75.0f;
		F (54562) = 65.0f;
		QCALL (qc::VR_AD_MonKd,
		       G->QVR_HS_RIGHT_SHOULDER_HOLSTER_,
		       -4.0f,
		       29.0f,
		       6.0f,
		       G->cvarh_vr_corpse_health_enforcer,
		       G->cvarh_vr_knockdown_chance_enforcer,
		       64.0f,
		       51.0f);
		// };
		return;
	}
	// else if(t == ad_CT_MONWRAITH)
	if (t == G->ad_CT_MONWRAITH)
	{
		// VR_AD_Mon(0, -1, 36, 6, 0);
		qc::VR_AD_Mon (self, 0.0f, -1.0f, 36.0f, 6.0f, 0.0f);
		// };
		return;
	}
	// else if(t == ad_CT_MONOGREFISH)
	if (t == G->ad_CT_MONOGREFISH)
	{
		// VR_AD_Mon(VR_ADM_NOHEAD, -8.5, 29, 7, 0);
		qc::VR_AD_Mon (self, G->QVR_VRBITS0_MAINHAND_PREVGRABBING_, -8.5f, 29.0f, 7.0f, 0.0f);
		// };
		return;
	}
	// else if(t == ad_CT_MONLOSTSOUL || t == ad_CT_MINIONLOSTSOUL)
	if ((t == G->ad_CT_MONLOSTSOUL) || (t == G->ad_CT_MINIONLOSTSOUL))
	{
		// VR_AD_Mon(VR_ADM_MELEE, 0, 0, 0, 0); // (its bite: parried)
		qc::VR_AD_Mon (self, G->VR_ATT_DAGGER_, 0.0f, 0.0f, 0.0f, 0.0f);
		// };
		return;
	}
	// else if(t == ad_CT_MONBOIL || t == ad_CT_MONJIM || t == ad_CT_MONJIMROCKET)
	t0 = QI ((t == G->ad_CT_MONBOIL) || (t == G->ad_CT_MONJIM));
	if (QF (t0) || (t == G->ad_CT_MONJIMROCKET))
	{
		// VR_AD_Mon(0, 0, 0, 0, 0);
		qc::VR_AD_Mon (self, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
		// };
		return;
	}
	// else if(t == ad_CT_MONELF || t == ad_CT_MONRAINDEER || t == ad_CT_MONSANTA || t == ad_CT_MONSNOWMAN)
	t0 = QI ((t == G->ad_CT_MONELF) || (t == G->ad_CT_MONRAINDEER));
	t0 = QI (QF (t0) || (t == G->ad_CT_MONSANTA));
	if (QF (t0) || (t == G->ad_CT_MONSNOWMAN))
	{
		// self.vr_ad_parried = TRUE;
		self.set (&qfields::vr_ad_parried, G->TRUE_);
		// };
		return;
	}
	// else if(t == ad_CT_MONJUDGE)
	if (t == G->ad_CT_MONJUDGE)
	{
		// VR_AD_Mon(VR_ADM_MELEE | VR_ADM_ARMOUR, 4, 63.5, 9, 0);
		qc::VR_AD_Mon (self, 6.0f, 4.0f, 63.5f, 9.0f, 0.0f);
		// };
		return;
	}
	// else if(t == ad_CT_MONICEGOLEM || t == ad_CT_MONICEGOLEMWAVE)
	if ((t == G->ad_CT_MONICEGOLEM) || (t == G->ad_CT_MONICEGOLEMWAVE))
	{
		// VR_AD_Mon(VR_ADM_MELEE | VR_ADM_ARMOUR, 8, 74, 10, 0);
		qc::VR_AD_Mon (self, 6.0f, 8.0f, 74.0f, 10.0f, 0.0f);
		// };
		return;
	}
	// else if(t == ad_CT_MONNOUR)
	if (t == G->ad_CT_MONNOUR)
	{
		// VR_AD_Mon(0, 8, 30, 8, 0);
		qc::VR_AD_Mon (self, 0.0f, 8.0f, 30.0f, 8.0f, 0.0f);
		// };
		return;
	}
	// else if(t == ad_CT_MONWIZARD || t == ad_CT_MINIONWIZARD)
	if ((t == G->ad_CT_MONWIZARD) || (t == G->ad_CT_MINIONWIZARD))
	{
		// VR_AD_Mon(0, 7, 25, 6, cvarh_vr_corpse_health_scrag);
		qc::VR_AD_Mon (self, 0.0f, 7.0f, 25.0f, 6.0f, G->cvarh_vr_corpse_health_scrag);
		// };
		return;
	}
	// else if(t == ad_CT_MONSTEELCLAW)
	if (t == G->ad_CT_MONSTEELCLAW)
	{
		// cvarh_vr_knockdown_chance_dog, 133, 114, -1, -1);
		F (54559) = -1.0f;
		F (54562) = -1.0f;
		QCALL (qc::VR_AD_MonKd,
		       22.0f,
		       6.0f,
		       -15.0f,
		       6.0f,
		       G->cvarh_vr_corpse_health_dog,
		       G->cvarh_vr_knockdown_chance_dog,
		       133.0f,
		       114.0f);
		// };
		return;
	}
	// else if(t == ad_CT_MONZOMBIE || t == ad_CT_MONMUMMY)
	if ((t == G->ad_CT_MONZOMBIE) || (t == G->ad_CT_MONMUMMY))
	{
		// VR_AD_Mon(VR_ADM_MELEE | VR_ADM_ZOMBIE, 0, 21.5, 5.5, cvarh_vr_corpse_health_zombie);
		qc::VR_AD_Mon (self, 10.0f, 0.0f, 21.5f, 5.5f, G->cvarh_vr_corpse_health_zombie);
		// VR_Knockdown_SetupOwn(cvarh_vr_knockdown_chance_zombie, 173, ad_zombie_paine13);
		qc::VR_Knockdown_SetupOwn (self, G->cvarh_vr_knockdown_chance_zombie, 173.0f, G->ad_zombie_paine13);
		// if(self.ad_th_pain == ad_zombie_pain)
		if (self->ad_th_pain == G->ad_zombie_pain)
		{
			// self.ad_th_pain = VR_AD_ZombiePain; // (its fall a ragdoll's; not a crucified one's pain)
			self.set (&qfields::ad_th_pain, G->VR_AD_ZombiePain);
		}
		// };
	}
}

// vr_ad_monsters.qc:478
float VR_AD_PositionalHead (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_PositionalHead);
	// if(e.vr_ad_headr <= 0)
	if (E (e)->vr_ad_headr <= 0.0f)
	{
		// return FALSE;
		return 0.0f;
	}
	// xHeadForward = e.vr_ad_headf;
	G->xHeadForward = E (e)->vr_ad_headf;
	// xHeadUp = e.vr_ad_headu;
	G->xHeadUp = E (e)->vr_ad_headu;
	// xHeadRadius = e.vr_ad_headr;
	G->xHeadRadius = E (e)->vr_ad_headr;
	// xHeadLeft = e.vr_ad_headl;
	G->xHeadLeft = E (e)->vr_ad_headl;
	// return TRUE;
	return G->TRUE_;
}

// vr_ad_monsters.qc:492
Str VR_AD_HeadModel (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_HeadModel);
	float t0;
	int t1 = I (86632); // (read before written on a path: the VM's slot)
	// if(e.vr_ad_headr <= 0 || e.ad_headmdl == "" || (e.vr_ad_mon & VR_ADM_NOHEAD))
	t0 = E (e)->vr_ad_headr <= 0.0f;
	if (!QI (t0))
	{
		t1 = QI (QCPP_SEQ (E (e)->ad_headmdl, qstr::empty));
	}
	t0 = t0 || QF (t1);
	if (!QI (t0))
	{
		t1 = QI ((float)((int)E (e)->vr_ad_mon & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_));
	}
	if (t0 || QF (t1))
	{
		// return "";
		return qstr::empty;
	}
	// return e.ad_headmdl;
	return E (e)->ad_headmdl;
}

// vr_ad_monsters.qc:502
float VR_AD_CorpseParts (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_CorpseParts);
	// if(!e.vr_ad_corpseh)
	if (!QI (E (e)->vr_ad_corpseh))
	{
		// return FALSE;
		return 0.0f;
	}
	// vr_corpse_head = e.ad_headmdl;
	G->vr_corpse_head = E (e)->ad_headmdl;
	// if(e.ad_gib1mdl != "")
	if (QI (QCPP_SNE (E (e)->ad_gib1mdl, qstr::empty)))
	{
		// vr_corpse_gib1 = e.ad_gib1mdl;
		G->vr_corpse_gib1 = E (e)->ad_gib1mdl;
	}
	// vr_corpse_healthh = e.vr_ad_corpseh;
	G->vr_corpse_healthh = E (e)->vr_ad_corpseh;
	// return TRUE;
	return G->TRUE_;
}

// vr_ad_monsters.qc:519
void VR_AD_Pain (Ent e, Ent attacker, float damage, float xStagger)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_Pain);
	float t1 = F (86632); // (read before written on a path: the VM's slot)
	int t0;
	// if(!e.ad_th_pain || e.health <= 0)
	t0 = QI (!(E (e)->ad_th_pain));
	if (!t0)
	{
		t1 = E (e)->health <= 0.0f;
	}
	if (QF (t0) || t1)
	{
		// return;
		return;
	}
	// entity oldSelf = self;
	// self = e;
	const SelfScope selfScope (e);
	// e.ad_pain_finished = 0;
	e.set (&qfields::ad_pain_finished, 0.0f);
	// e.ad_th_pain(attacker, attacker, damage);
	QCALLD (E (e)->ad_th_pain, attacker, attacker, damage);
	// if(xStagger > 0)
	if (xStagger > 0.0f)
	{
		// e.ad_attack_finished = max(e.ad_attack_finished, time + xStagger);
		e.set (&qfields::ad_attack_finished, qbi::max_ (E (e)->ad_attack_finished, G->time + xStagger));
	}
	// self = oldSelf;
	// };
}

// vr_ad_monsters.qc:537
void VR_AD_ZombieDie ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_ZombieDie);
	// ad_monster_death_precheck(); // (dead, no think; its health -1 gibs nothing)
	qc::ad_monster_death_precheck ();
	// self.ad_inpain = 0;
	game::self ().set (&qfields::ad_inpain, 0.0f);
	// self.solid = SOLID_NOT;
	game::self ().set (&qfields::solid, 0.0f);
	// self.use = ad_SUB_Null;
	game::self ().set (&qfields::use, G->ad_SUB_Null);
	// };
}

// vr_ad_monsters.qc:547
void VR_AD_ZombieKilled (Ent e, Ent by)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_ZombieKilled);
	// e.ad_th_die = VR_AD_ZombieDie;
	e.set (&qfields::ad_th_die, G->VR_AD_ZombieDie);
	// ad_Killed(e, by);
	qc::ad_Killed (e, by);
	// };
}

// vr_ad_monsters.qc:555
float VR_AD_NeckSnapKilled (Ent e, Ent by)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_NeckSnapKilled);
	float t0;
	// if(!VR_AD_Code(e))
	t0 = qc::VR_AD_Code (e);
	if (!QI (t0))
	{
		// return FALSE;
		return 0.0f;
	}
	// if(VR_Limb_IsZombie(e))
	t0 = qc::VR_Limb_IsZombie (e) != 0.0f;
	if (QI (t0))
	{
		// VR_AD_ZombieKilled(e, by);
		qc::VR_AD_ZombieKilled (e, by);
		// return TRUE;
		return G->TRUE_;
	}
	// ad_Killed(e, by);
	qc::ad_Killed (e, by);
	// return TRUE;
	return G->TRUE_;
}

// vr_ad_monsters.qc:572
float VR_AD_IsRunning (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_IsRunning);
	float t0, t1;
	// return VR_AD_Code(e) && e.ad_th_run && e.think == e.ad_th_run;
	t0 = qc::VR_AD_Code (e);
	t1 = E (e)->ad_th_run.bits ();
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = E (e)->think == E (e)->ad_th_run;
	}
	return t0 && t1;
}

// vr_ad_monsters.qc:577
void VR_AD_RunNow (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_RunNow);
	// self.think = self.ad_th_run;
	self.set (&qfields::think, self->ad_th_run);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// vr_ad_monsters.qc:594
void VR_AD_KdSave (Ent targ, Ent inflictor)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_KdSave);
	// vr_ad_inflictor = inflictor;
	G->vr_ad_inflictor = inflictor;
	// if(!targ.vr_knockdown)
	if (!QI (E (targ)->vr_knockdown))
	{
		// return;
		return;
	}
	// vr_ad_kd_ent = targ;
	G->vr_ad_kd_ent = targ;
	// vr_ad_kd_frame = targ.frame;
	G->vr_ad_kd_frame = E (targ)->frame;
	// vr_ad_kd_think = targ.think;
	G->vr_ad_kd_think = E (targ)->think;
	// vr_ad_kd_next = targ.nextthink;
	G->vr_ad_kd_next = E (targ)->nextthink;
	// };
}

// vr_ad_monsters.qc:609
float VR_AD_PainDown (Ent targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_PainDown);
	float t0, t1;
	// if(!targ.vr_knockdown || targ != vr_ad_kd_ent)
	t1 = targ != G->vr_ad_kd_ent;
	if ((!E (targ)->vr_knockdown) || t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// vr_ad_kd_ent = world;
	G->vr_ad_kd_ent = G->world;
	// targ.frame = vr_ad_kd_frame;
	targ.set (&qfields::frame, G->vr_ad_kd_frame);
	// targ.think = vr_ad_kd_think;
	targ.set (&qfields::think, G->vr_ad_kd_think);
	// targ.nextthink = vr_ad_kd_next;
	targ.set (&qfields::nextthink, G->vr_ad_kd_next);
	// if(targ.vr_knockdown == 1)
	if (E (targ)->vr_knockdown == 1.0f)
	{
		// VR_Knockdown_Keep(targ, cvar_hget(cvarh_vr_knockdown_hit_time), "hit");
		qc::VR_Knockdown_Keep (targ, qbi::cvar_hget (G->cvarh_vr_knockdown_hit_time), qstr::hit);
	}
	// if(targ.vr_ad_mon & VR_ADM_ZOMBIE)
	if ((float)((int)E (targ)->vr_ad_mon & (int)G->FL_CLIENT_) != 0.0f)
	{
		// targ.health = targ.max_health; // (a zombie's rule down there too: only one hit of its whole health gibs it)
		t1 = QF (QCPP_ADDRESS (targ, fld::health, 624949));
		QCPP_STOREP (QI (t1), QI (E (targ)->max_health));
	}
	// if(targ.ad_pain_sound != "" && targ.ad_pain_finished < time)
	t0 = QCPP_SNE (E (targ)->ad_pain_sound, qstr::empty);
	if (QI (t0))
	{
		t1 = E (targ)->ad_pain_finished < G->time;
	}
	if (t0 && t1)
	{
		// sound(targ, CHAN_VOICE, targ.ad_pain_sound, 1, ATTN_NORM);
		qc::sound (targ, G->VR_ATT_DAGGER_, E (targ)->ad_pain_sound, 1.0f, G->TRUE_);
		// targ.ad_pain_finished = time + 0.6;
		targ.set (&qfields::ad_pain_finished, G->time + 0.600000024f);
	}
	// return TRUE;
	return G->TRUE_;
}

// vr_ad_monsters.qc:645
void VR_AD_DropChainsaw (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_DropChainsaw);
	// if(self.ad_classtype != ad_CT_MONOGRE && self.ad_classtype != ad_CT_MONHOGRE)
	if (self->ad_classtype != G->ad_CT_MONOGRE && self->ad_classtype != G->ad_CT_MONHOGRE)
	{
		// return;
		return;
	}
	// VR_DropOgreChainsaw();
	qc::VR_DropOgreChainsaw (self);
	// if(self.ad_gib1mdl == "progs/w_chainsaw.mdl")
	if (QCPP_SEQ (self->ad_gib1mdl, qstr::progs_w_chainsaw_mdl))
	{
		// self.ad_gib1mdl = ad_string_null;
		self.set (&qfields::ad_gib1mdl, G->ad_string_null);
	}
	// dprint(sprintf("adogre: %s drops its chainsaw\n", self.classname));
	bi::dprint (bi::sprintf (qstr::adogre_s_drops_its_chainsaw_nl, self->classname.bits ()));
	// };
}

// vr_ad_monsters.qc:659
// mpgame (his MP notes 2026-12-07: "Killing an AD Crossbow Knight infected with a dog: the dog appeared as a ragdoll,
// could not be damaged, yet navigated and attacked"): AD's death (ad_Killed) never turned its infected monsters, so the
// knight died whole, and a later blow on its corpse turned it there (combat.cpp Killed from VR_Corpse_Damage): a dog
// with the corpse's death and AD's identity (its damage AD's: the knight's). Now `self`, an infected monster of AD's,
// turns as it dies, as Quake VR's do: its weapons dropped, AD's identity forgotten (the risen monster is Quake VR's,
// hurt and killed by T_Damage), MG3_Infected_Turn. False: not infected (its own death goes on).
float VR_AD_InfectedTurn (Ent self, Ent attacker)
{
	QCPP_VM ();
	if (self->vr_mg3_infected == 0.0f || !((int)self->flags & (int)G->FL_MONSTER_) || self->vr_corpse != 0.0f)
		return 0.0f;
	qc::VR_ADMelee_Drop (self); // (its own weapons: as its death drops them, VR_AD_Dying)
	qc::VR_AD_DropChainsaw (self);
	if (self->vr_ad_mon != 0.0f)
		qc::VR_ADGun_Drop (self);
	self.set (&qfields::ad_classtype, 0.0f);
	self.set (&qfields::ad_th_die, game::Fn {});
	self.set (&qfields::ad_th_pain, game::Fn {});
	self.set (&qfields::vr_ad_mon, 0.0f);
	qc::MG3_Infected_Turn (attacker);
	return G->TRUE_;
}

void VR_AD_Dying (Ent attacker)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_Dying);
	float t0, t1;
	// vr_ad_kd_down = FALSE;
	G->vr_ad_kd_down = G->cVR_OffHand;
	// vr_ad_hl_score = 0;
	G->vr_ad_hl_score = 0.0f;
	// VR_ADMelee_Drop(); // its own weapons, a melee monster's (vr_ad_melee.qc; Quoth's too, not set up as ours)
	qc::VR_ADMelee_Drop (game::self ());
	// VR_AD_DropChainsaw(); // an ogre's chainsaw
	qc::VR_AD_DropChainsaw (game::self ());
	// if(!self.vr_ad_mon)
	if (!QI (E (G->self)->vr_ad_mon))
	{
		// return;
		return;
	}
	// vr_ad_hl_score = VR_Highlight_Kill(self, vr_ad_inflictor, attacker, vr_ad_melee);
	G->vr_ad_hl_score = qc::VR_Highlight_Kill (G->self, G->vr_ad_inflictor, attacker, G->vr_ad_melee);
	// vr_ad_hl_what = vr_hl_what;
	G->vr_ad_hl_what = G->vr_hl_what;
	// VR_Stealth_Died(self);
	qc::VR_Stealth_Died (G->self);
	// VR_ADGun_Drop(); // its own gun, an armed soldier's (vr_ad_enemyguns.qc)
	qc::VR_ADGun_Drop (game::self ());
	// self.vr_ai_gate = 0;
	game::self ().set (&qfields::vr_ai_gate, 0.0f);
	// VR_Parry_Unsway(self);
	qc::VR_Parry_Unsway (G->self);
	// VR_Corpse_DieWhole(self);
	qc::VR_Corpse_DieWhole (G->self);
	// VR_Decap_Killed(self); // (the armed blow beheads it or cuts a limb off; an explosion's pops limbs)
	qc::VR_Decap_Killed (G->self);
	// if(self.vr_headless && (self.vr_ad_mon & VR_ADM_ZOMBIE))
	t0 = E (G->self)->vr_headless;
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = (float)((int)E (G->self)->vr_ad_mon & (int)G->FL_CLIENT_);
	}
	if (t0 && t1)
	{
		// self.ad_th_die = VR_AD_ZombieDie; // (its own death gibs it)
		game::self ().set (&qfields::ad_th_die, G->VR_AD_ZombieDie);
	}
	// VR_Shock_Killed(self);
	qc::VR_Shock_Killed (G->self);
	// vr_ad_kd_down = self.vr_knockdown == 1;
	G->vr_ad_kd_down = E (G->self)->vr_knockdown == 1.0f;
	// vr_ad_kd_model = self.modelindex;
	G->vr_ad_kd_model = E (G->self)->modelindex;
	// self.vr_knockdown = 0;
	game::self ().set (&qfields::vr_knockdown, 0.0f);
	// };
}

// vr_ad_monsters.qc:688
void VR_AD_Died ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_Died);
	float t0;
	// if(!self.vr_ad_mon)
	if (!QI (E (G->self)->vr_ad_mon))
	{
		// return;
		return;
	}
	// if(vr_ad_kd_down && self.modelindex == vr_ad_kd_model && !self.ad_gibbed)
	t0 = G->vr_ad_kd_down != 0.0f;
	if (QI (t0))
	{
		t0 = E (G->self)->modelindex == G->vr_ad_kd_model;
	}
	if ((G->vr_ad_kd_down && t0) && !E (G->self)->ad_gibbed)
	{
		// VR_Knockdown_FastForwardDeath(); // (its ragdoll stays as it lies)
		qc::VR_Knockdown_FastForwardDeath ();
	}
	// vr_ad_kd_down = FALSE;
	G->vr_ad_kd_down = G->cVR_OffHand;
	// VR_Highlight_Killed(self, vr_ad_hl_score, vr_ad_hl_what);
	qc::VR_Highlight_Killed (G->self, G->vr_ad_hl_score, G->vr_ad_hl_what);
	// vr_ad_hl_score = 0;
	G->vr_ad_hl_score = 0.0f;
	// if(!self.ad_gibbed)
	if (!QI (E (G->self)->ad_gibbed))
	{
		// VR_Corpse_Watch(self);
		qc::VR_Corpse_Watch (G->self);
		// if(self.vr_corpse == 1 && self.solid == SOLID_NOT_BUT_TOUCHABLE && cvar_hget(cvarh_vr_corpse_dying))
		if ((E (G->self)->vr_corpse == 1.0f && E (G->self)->solid == G->AID_LAVA_NAILS_) &&
		    qbi::cvar_hget (G->cvarh_vr_corpse_dying))
		{
			// VR_Corpse_ArmDying(self); // (its death over already: knocked down, VR_AD_BodySolid made it so)
			qc::VR_Corpse_ArmDying (G->self);
		}
		// VR_Gore_Killed(self);
		qc::VR_Gore_Killed (G->self);
	}
	// };
}

// vr_ad_monsters.qc:714
void VR_AD_BodySolid (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_BodySolid);
	float t0, t1;
	// if(self.vr_ad_mon && !self.ad_gibbed)
	t0 = self->vr_ad_mon;
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = !self->ad_gibbed;
	}
	if (t0 && t1)
	{
		// self.solid = SOLID_NOT_BUT_TOUCHABLE;
		self.set (&qfields::solid, G->AID_LAVA_NAILS_);
		// if(self.vr_corpse == 1 && cvar_hget(cvarh_vr_corpse_dying))
		if (self->vr_corpse == 1.0f && qbi::cvar_hget (G->cvarh_vr_corpse_dying))
		{
			// VR_Corpse_ArmDying(self); // (not solid now: as Quake VR's when its death code makes it so, VR_Corpse_Think2)
			qc::VR_Corpse_ArmDying (self);
		}
		// };
	}
}

// vr_ad_monsters.qc:736
float VR_AD_GibsOurs (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_GibsOurs);
	float t0;
	// return ((m.flags & FL_MONSTER) || m.vr_ad_mon) && cvar_hget(cvarh_vr_grab_gibs);
	t0 = (float)((int)E (m)->flags & (int)G->FL_MONSTER_);
	t0 = t0 || E (m)->vr_ad_mon;
	if (QI (t0))
	{
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_grab_gibs);
	}
	return t0 && F (OFS_RETURN);
}

// vr_ad_monsters.qc:743
float VR_AD_FleshGibs (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_FleshGibs);
	float t1 = F (86632); // (read before written on a path: the VM's slot)
	float t0;
	// return (m.ad_gibtype == ad_GIBTYPE_BLOOD || m.ad_gibtype == ad_GIBTYPE_POISON) && m.ad_classtype != ad_CT_MONFLOYD &&
	t0 = E (m)->ad_gibtype == G->cVR_OffHand;
	if (!QI (t0))
	{
		t1 = E (m)->ad_gibtype == G->MOVETYPE_BOUNCE_;
	}
	t0 = t0 || t1;
	if (QI (t0))
	{
		t1 = E (m)->ad_classtype != G->ad_CT_MONFLOYD;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		// m.ad_classtype != ad_CT_MONSNOWMAN;
		t1 = E (m)->ad_classtype != G->ad_CT_MONSNOWMAN;
	}
	return t0 && t1;
}

// vr_ad_monsters.qc:749
void VR_AD_Gibbed (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_Gibbed);
	// VR_ADGun_FreddieGibbed(); // (his super nailgun, whoever's gibs: vr_ad_enemyguns.qc)
	qc::VR_ADGun_FreddieGibbed (self);
	// if(!VR_AD_GibsOurs(self) || !VR_AD_FleshGibs(self))
	if (!qc::VR_AD_GibsOurs (self) || !qc::VR_AD_FleshGibs (self))
	{
		// return;
		return;
	}
	// dprint(sprintf("gibbed: %s (AD's)\n", self.classname));
	bi::dprint (bi::sprintf (qstr::gibbed_s_ad_s_nl, self->classname.bits ()));
	// VR_Gore_Gibbed();
	qc::VR_Gore_Gibbed (self);
	// VR_SmallGib_Gibbed(self.health);
	qc::VR_SmallGib_Gibbed (self, self->health);
	// VR_Limb_GibAll(self.health);
	qc::VR_Limb_GibAll (self, self->health);
	// };
}

// vr_ad_monsters.qc:762
void VR_AD_GibThrown (Ent self, Ent g_, float xNo)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_GibThrown);
	float t1 = F (86632); // (read before written on a path: the VM's slot)
	float t2 = F (86633); // (read before written on a path: the VM's slot)
	float t3 = F (86634); // (read before written on a path: the VM's slot)
	float head, t0;
	int t4 = I (86635); // (read before written on a path: the VM's slot)
	// if(!VR_AD_GibsOurs(self) || g.ad_gib1dmg > 0 || !VR_AD_FleshGibs(self))
	t0 = !qc::VR_AD_GibsOurs (self);
	if (!QI (t0))
	{
		t1 = E (g_)->ad_gib1dmg > 0.0f;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = !qc::VR_AD_FleshGibs (self);
	}
	if (t0 || t1)
	{
		// return;
		return;
	}
	// if(xNo >= 11 && (substring(g.mdl, 0, 8) == "progs/w_" || (xNo <= 13 && (g.weapon >= ad_GIB_IMPACT_STONE ||
	t0 = xNo >= 11.0f;
	if (QI (t0))
	{
		t1 = QCPP_SEQ (bi::substring (E (g_)->mdl, 0.0f, 8.0f).id (), qstr::progs_w);
		if (!QI (t1))
		{
			t2 = xNo <= 13.0f;
			if (QI (t2))
			{
				t3 = E (g_)->weapon >= G->MOVETYPE_BOUNCE_;
				if (!QI (t3))
				{
					// g.noise != ""))))
					t4 = QI (QCPP_SNE (E (g_)->noise, qstr::empty));
				}
				t3 = t3 || QF (t4);
			}
			t2 = t2 && t3;
		}
		t1 = t1 || t2;
	}
	if (t0 && t1)
	{
		// return; // (a weapon or armour: its own impact sound, AD's)
		return;
	}
	// if(xNo < 10 && !VR_Limb_GibsWanted())
	if (xNo < 10.0f && !qc::VR_Limb_GibsWanted (self))
	{
		// setmodel(g, ""); // (its limbs instead of the meat gibs: vr_gib_limbs 2, as ThrowGib)
		bi::setmodel (g_, qstr::empty);
		// g.think = SUB_Remove;
		g_.set (&qfields::think, G->SUB_Remove);
		// g.nextthink = time;
		g_.set (&qfields::nextthink, G->time);
		// return;
		return;
	}
	// float head = xNo == 25;
	head = xNo == 25.0f;
	// if(head && self.vr_headless)
	if (head && self->vr_headless)
	{
		// setmodel(g, ""); // (its head cut off already: vr_decap.qc threw it)
		bi::setmodel (g_, qstr::empty);
		// g.think = SUB_Remove;
		g_.set (&qfields::think, G->SUB_Remove);
		// g.nextthink = time;
		g_.set (&qfields::nextthink, G->time);
		// return;
		return;
	}
	// g.flags = 0;
	g_.set (&qfields::flags, 0.0f);
	// g.ad_gibpartstyle = 0; // (AD's floor checks and particles: its think, no longer run)
	g_.set (&qfields::ad_gibpartstyle, 0.0f);
	// g.stl_notice = STL_NOTICE_BODY; // (monsters seeing it are alerted: vr_stealth.qc)
	g_.set (&qfields::stl_notice, G->TRUE_);
	// if(head)
	if (head != 0.0f)
	{
		// g.classname = self.classname;
		g_.set (&qfields::classname, self->classname);
		// g.gorging = TRUE;
		g_.set (&qfields::gorging, G->TRUE_);
		// g.view_ofs = '0 0 8';
		g_.set (&qfields::view_ofs, glm::vec3 (0.0f, 0.0f, 8.0f));
		// g.think = HeadThink;
		g_.set (&qfields::think, G->HeadThink);
		// g.nextthink = time + 1.5;
		g_.set (&qfields::nextthink, G->time + 1.5f);
		// VR_MakeGibGrabbable(g);
		qc::VR_MakeGibGrabbable (g_);
		// VR_Gib_MakeDestroyable(g, 1.5);
		qc::VR_Gib_MakeDestroyable (g_, 1.5f);
		// VR_Limb_SetMass(g, self, -1); // (its share of its ragdoll's mass, as a head cut off; no rig: its hull's)
		qc::VR_Limb_SetMass (g_, self, -1.0f);
		// else
		// g.think = SUB_Remove; // (VR_MakeGibGrabbable: they lie about longer, to be played with)
	}
	else
	{
		g_.set (&qfields::think, G->SUB_Remove);
		// VR_MakeGibGrabbable(g);
		qc::VR_MakeGibGrabbable (g_);
		// VR_Gib_MakeDestroyable(g, 1);
		qc::VR_Gib_MakeDestroyable (g_, 1.0f);
		// VR_SmallGib_CarryMults(self, g); // (it carries this monster's small gib and brain counts: vr_smallgibs.qc)
	}
	qc::VR_SmallGib_CarryMults (self, g_);
	// VR_Gore_WatchFling(g); // (it may stick to a ceiling or a wall: vr_gore_stick)
	qc::VR_Gore_WatchFling (g_);
	// };
}

// vr_ad_monsters.qc:818
Str VR_AD_DispenserModel (float choice)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_DispenserModel);
	// if(choice == 200) { return "progs/mon_dknight.mdl"; }
	if (choice == 200.0f)
	{
		return qstr::progs_mon_dknight_mdl;
	}
	// if(choice == 201) { return "progs/mon_zombiek.mdl"; }
	if (choice == 201.0f)
	{
		return qstr::progs_mon_zombiek_mdl;
	}
	// if(choice == 202) { return "progs/mon_dcrossbow.mdl"; }
	if (choice == 202.0f)
	{
		return qstr::progs_mon_dcrossbow_mdl;
	}
	// if(choice == 203) { return "progs/mon_hogre.mdl"; }
	if (choice == 203.0f)
	{
		return qstr::progs_mon_hogre_mdl;
	}
	// if(choice == 204) { return "progs/mon_spiderg.mdl"; }
	if (choice == 204.0f)
	{
		return qstr::progs_mon_spiderg_mdl;
	}
	// if(choice == 205) { return "progs/mon_dguard.mdl"; }
	if (choice == 205.0f)
	{
		return qstr::progs_mon_dguard_mdl;
	}
	// if(choice == 206) { return "progs/mon_skullwiz.mdl"; }
	if (choice == 206.0f)
	{
		return qstr::progs_mon_skullwiz_mdl;
	}
	// if(choice == 207) { return "progs/mon_lostsoul.mdl"; }
	if (choice == 207.0f)
	{
		return qstr::progs_mon_lostsoul_mdl;
	}
	// if(choice == 208) { return "progs/mon_hogremac.mdl"; }
	if (choice == 208.0f)
	{
		return qstr::progs_mon_hogremac_mdl;
	}
	// if(choice == 209) { return "progs/mon_boil.mdl"; }
	if (choice == 209.0f)
	{
		return qstr::progs_mon_boil_mdl;
	}
	// if(choice == 210) { return "progs/mon_gaunt.mdl"; }
	if (choice == 210.0f)
	{
		return qstr::progs_mon_gaunt_mdl;
	}
	// if(choice == 211) { return "progs/mon_soldier.mdl"; }
	if (choice == 211.0f)
	{
		return qstr::progs_mon_soldier_mdl;
	}
	// if(choice == 212) { return "progs/mon_enforcer.mdl"; }
	if (choice == 212.0f)
	{
		return qstr::progs_mon_enforcer_mdl;
	}
	// if(choice == 213) { return "progs/mon_hogreham.mdl"; }
	if (choice == 213.0f)
	{
		return qstr::progs_mon_hogreham_mdl;
	}
	// if(choice == 214) { return "progs/mon_gargoyle.mdl"; }
	if (choice == 214.0f)
	{
		return qstr::progs_mon_gargoyle_mdl;
	}
	// if(choice == 215) { return "progs/mon_minotaur.mdl"; }
	if (choice == 215.0f)
	{
		return qstr::progs_mon_minotaur_mdl;
	}
	// if(choice == 216) { return "progs/mon_dfury.mdl"; }
	if (choice == 216.0f)
	{
		return qstr::progs_mon_dfury_mdl;
	}
	// if(choice == 217) { return "progs/mon_enforcer.mdl"; }
	if (choice == 217.0f)
	{
		return qstr::progs_mon_enforcer_mdl;
	}
	// if(choice == 218) { return "progs/mon_jim.mdl"; }
	if (choice == 218.0f)
	{
		return qstr::progs_mon_jim_mdl;
	}
	// if(choice == 219) { return "progs/mon_swampling.mdl"; }
	if (choice == 219.0f)
	{
		return qstr::progs_mon_swampling_mdl;
	}
	// if(choice == 220) { return "progs/mon_centurion.mdl"; }
	if (choice == 220.0f)
	{
		return qstr::progs_mon_centurion_mdl;
	}
	// if(choice == 221) { return "progs/mon_voreling.mdl"; }
	if (choice == 221.0f)
	{
		return qstr::progs_mon_voreling_mdl;
	}
	// if(choice == 222) { return "progs/mon_golem.mdl"; }
	if (choice == 222.0f)
	{
		return qstr::progs_mon_golem_mdl;
	}
	// if(choice == 223) { return "progs/mon_soldier.mdl"; }
	if (choice == 223.0f)
	{
		return qstr::progs_mon_soldier_mdl;
	}
	// if(choice == 224) { return "progs/mon_wraith.mdl"; }
	if (choice == 224.0f)
	{
		return qstr::progs_mon_wraith_mdl;
	}
	// if(choice == 225) { return "progs/mon_dsergeant.mdl"; }
	if (choice == 225.0f)
	{
		return qstr::progs_mon_dsergeant_mdl;
	}
	// if(choice == 226) { return "progs/mon_drole.mdl"; }
	if (choice == 226.0f)
	{
		return qstr::progs_mon_drole_mdl;
	}
	// if(choice == 227) { return "progs/mon_soldier.mdl"; }
	if (choice == 227.0f)
	{
		return qstr::progs_mon_soldier_mdl;
	}
	// if(choice == 228) { return "progs/mon_bossboglord.mdl"; }
	if (choice == 228.0f)
	{
		return qstr::progs_mon_bossboglord_mdl;
	}
	// if(choice == 229) { return "progs/mon_scorpion.mdl"; }
	if (choice == 229.0f)
	{
		return qstr::progs_mon_scorpion_mdl;
	}
	// if(choice == 230) { return "progs/mon_seeker.mdl"; }
	if (choice == 230.0f)
	{
		return qstr::progs_mon_seeker_mdl;
	}
	// if(choice == 231) { return "progs/mon_justice.mdl"; }
	if (choice == 231.0f)
	{
		return qstr::progs_mon_justice_mdl;
	}
	// if(choice == 232) { return "progs/mon_pyro.mdl"; }
	if (choice == 232.0f)
	{
		return qstr::progs_mon_pyro_mdl;
	}
	// if(choice == 233) { return "progs/mon_eel.mdl"; }
	if (choice == 233.0f)
	{
		return qstr::progs_mon_eel_mdl;
	}
	// if(choice == 234) { return "progs/mon_freddie.mdl"; }
	if (choice == 234.0f)
	{
		return qstr::progs_mon_freddie_mdl;
	}
	// if(choice == 235) { return "progs/mon_fumigator.mdl"; }
	if (choice == 235.0f)
	{
		return qstr::progs_mon_fumigator_mdl;
	}
	// if(choice == 236) { return "progs/mon_ogrefish.mdl"; }
	if (choice == 236.0f)
	{
		return qstr::progs_mon_ogrefish_mdl;
	}
	// if(choice == 237) { return "progs/mon_bossnour.mdl"; }
	if (choice == 237.0f)
	{
		return qstr::progs_mon_bossnour_mdl;
	}
	// if(choice == 238) { return "progs/mon_zombie.mdl"; }
	if (choice == 238.0f)
	{
		return qstr::progs_mon_zombie_mdl;
	}
	// if(choice == 239) { return "progs/mon_bossicegolem.mdl"; }
	if (choice == 239.0f)
	{
		return qstr::progs_mon_bossicegolem_mdl;
	}
	// if(choice == 241) { return "progs/mon_steelclaw.mdl"; }
	if (choice == 241.0f)
	{
		return qstr::progs_mon_steelclaw_mdl;
	}
	// if(choice == 242) { return "progs/mon_judge.mdl"; }
	if (choice == 242.0f)
	{
		return qstr::progs_mon_judge_mdl;
	}
	// if(choice == 245) { return "progs/mon_wizard.mdl"; }
	if (choice == 245.0f)
	{
		return qstr::progs_mon_wizard_mdl;
	}
	// if(choice == 250) { return "progs/mon_hknight.mdl"; }
	if (choice == 250.0f)
	{
		return qstr::progs_mon_hknight_mdl;
	}
	// if(choice == 251) { return "progs/mon_bossboglord.mdl"; }
	if (choice == 251.0f)
	{
		return qstr::progs_mon_bossboglord_mdl;
	}
	// if(choice == 252) { return "progs/mon_gaunt.mdl"; }
	if (choice == 252.0f)
	{
		return qstr::progs_mon_gaunt_mdl;
	}
	// if(choice == 253) { return "progs/mon_ogre.mdl"; }
	if (choice == 253.0f)
	{
		return qstr::progs_mon_ogre_mdl;
	}
	// if(choice == 254) { return "progs/mon_floyd.mdl"; }
	if (choice == 254.0f)
	{
		return qstr::progs_mon_floyd_mdl;
	}
	// if(choice == 255) { return "progs/mon_deflector.mdl"; }
	if (choice == 255.0f)
	{
		return qstr::progs_mon_deflector_mdl;
	}
	// if(choice == 256) { return "progs/mon_dprince.mdl"; }
	if (choice == 256.0f)
	{
		return qstr::progs_mon_dprince_mdl;
	}
	// if(choice == 257) { return "progs/mon_bossnour.mdl"; }
	if (choice == 257.0f)
	{
		return qstr::progs_mon_bossnour_mdl;
	}
	// if(choice == 258) { return "progs/mon_dguardq.mdl"; }
	if (choice == 258.0f)
	{
		return qstr::progs_mon_dguardq_mdl;
	}
	// if(choice == 259) { return "progs/mon_dlord.mdl"; }
	if (choice == 259.0f)
	{
		return qstr::progs_mon_dlord_mdl;
	}
	// if(choice == 260) { return "progs/mon_sentinel.mdl"; }
	if (choice == 260.0f)
	{
		return qstr::progs_mon_sentinel_mdl;
	}
	// if(choice == 261) { return "progs/mon_knight.mdl"; }
	if (choice == 261.0f)
	{
		return qstr::progs_mon_knight_mdl;
	}
	// if(choice == 300) { return "progs/artifact_tome.mdl"; }
	if (choice == 300.0f)
	{
		return qstr::progs_artifact_tome_mdl;
	}
	// if(choice == 301) { return "progs/artifact_sharp.mdl"; }
	if (choice == 301.0f)
	{
		return qstr::progs_artifact_sharp_mdl;
	}
	// if(choice == 302) { return "progs/artifact_piercer.mdl"; }
	if (choice == 302.0f)
	{
		return qstr::progs_artifact_piercer_mdl;
	}
	// if(choice == 303) { return "progs/artifact_airtank.mdl"; }
	if (choice == 303.0f)
	{
		return qstr::progs_artifact_airtank_mdl;
	}
	// if(choice == 304) { return "progs/artifact_lavashield.mdl"; }
	if (choice == 304.0f)
	{
		return qstr::progs_artifact_lavashield_mdl;
	}
	// if(choice == 305) { return "progs/artifact_blastbelt.mdl"; }
	if (choice == 305.0f)
	{
		return qstr::progs_artifact_blastbelt_mdl;
	}
	// if(choice == 306) { return "progs/artifact_jumpboots.mdl"; }
	if (choice == 306.0f)
	{
		return qstr::progs_artifact_jumpboots_mdl;
	}
	// if(choice == 307) { return "progs/health_5.mdl"; }
	if (choice == 307.0f)
	{
		return qstr::progs_health_5_mdl;
	}
	// if(choice == 308) { return "progs/health_5.mdl"; }
	if (choice == 308.0f)
	{
		return qstr::progs_health_5_mdl;
	}
	// if(choice == 309) { return "progs/g_shadaxe.mdl"; }
	if (choice == 309.0f)
	{
		return qstr::progs_g_shadaxe_mdl;
	}
	// if(choice == 310) { return "progs/g_shot3.mdl"; }
	if (choice == 310.0f)
	{
		return qstr::progs_g_shot3_mdl;
	}
	// if(choice == 311) { return "progs/g_plasma.mdl"; }
	if (choice == 311.0f)
	{
		return qstr::progs_g_plasma_mdl;
	}
	// if(choice == 320) { return "progs/w_backpack.mdl"; }
	if (choice == 320.0f)
	{
		return qstr::progs_w_backpack_mdl;
	}
	// if(choice == 321) { return "progs/w_backpack.mdl"; }
	if (choice == 321.0f)
	{
		return qstr::progs_w_backpack_mdl;
	}
	// if(choice == 322) { return "progs/w_backpack.mdl"; }
	if (choice == 322.0f)
	{
		return qstr::progs_w_backpack_mdl;
	}
	// if(choice == 323) { return "progs/w_backpack.mdl"; }
	if (choice == 323.0f)
	{
		return qstr::progs_w_backpack_mdl;
	}
	// if(choice == 324) { return "progs/w_backpack.mdl"; }
	if (choice == 324.0f)
	{
		return qstr::progs_w_backpack_mdl;
	}
	// if(choice == 312) { return "progs/mon_soldier.mdl"; }
	if (choice == 312.0f)
	{
		return qstr::progs_mon_soldier_mdl;
	}
	// if(choice == 313) { return "progs/mon_soldier.mdl"; }
	if (choice == 313.0f)
	{
		return qstr::progs_mon_soldier_mdl;
	}
	// if(choice == 314) { return "progs/mon_soldier.mdl"; }
	if (choice == 314.0f)
	{
		return qstr::progs_mon_soldier_mdl;
	}
	// if(choice == 315) { return "progs/mon_enforcer.mdl"; }
	if (choice == 315.0f)
	{
		return qstr::progs_mon_enforcer_mdl;
	}
	// if(choice == 317) { return "progs/mon_centurion.mdl"; }
	if (choice == 317.0f)
	{
		return qstr::progs_mon_centurion_mdl;
	}
	// if(choice == 318) { return "progs/mon_pyro.mdl"; }
	if (choice == 318.0f)
	{
		return qstr::progs_mon_pyro_mdl;
	}
	// if(choice == 319) { return "progs/mon_fumigator.mdl"; }
	if (choice == 319.0f)
	{
		return qstr::progs_mon_fumigator_mdl;
	}
	// if(choice == 325) { return "progs/w_dcrossbow.mdl"; }
	if (choice == 325.0f)
	{
		return qstr::progs_w_dcrossbow_mdl;
	}
	// if(choice == 340) { return "progs/w_dfurysword1.mdl"; }
	if (choice == 340.0f)
	{
		return qstr::progs_w_dfurysword1_mdl;
	}
	// if(choice == 341) { return "progs/w_dknightsword.mdl"; }
	if (choice == 341.0f)
	{
		return qstr::progs_w_dknightsword_mdl;
	}
	// if(choice == 342) { return "progs/w_zombiesword.mdl"; }
	if (choice == 342.0f)
	{
		return qstr::progs_w_zombiesword_mdl;
	}
	// if(choice == 343) { return "progs/w_dguardsword.mdl"; }
	if (choice == 343.0f)
	{
		return qstr::progs_w_dguardsword_mdl;
	}
	// if(choice == 344) { return "progs/w_ogreham.mdl"; }
	if (choice == 344.0f)
	{
		return qstr::progs_w_ogreham_mdl;
	}
	// if(choice == 345) { return "progs/w_ogremac.mdl"; }
	if (choice == 345.0f)
	{
		return qstr::progs_w_ogremac_mdl;
	}
	// if(choice == 346) { return "progs/w_blueflail.mdl"; }
	if (choice == 346.0f)
	{
		return qstr::progs_w_blueflail_mdl;
	}
	// return "";
	return qstr::empty;
}

// vr_ad_monsters.qc:910
float VR_AD_DispenserSpawn (float choice)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_DispenserSpawn);
	float t0;
	bool t1;
	// if(choice < 200 || choice >= 400)
	t1 = choice >= 400.0f;
	if ((choice < 200.0f) || t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(!cvar_hget(cvarh_vr_ad_mounted) || (!AD_Rules() && !cvar_hget(cvarh_vr_ad_everywhere)))
	t0 = !qbi::cvar_hget (G->cvarh_vr_ad_mounted);
	if (!QI (t0))
	{
		t1 = !qc::AD_Rules () && !qbi::cvar_hget (G->cvarh_vr_ad_everywhere);
	}
	if (t0 || t1)
	{
		// remove(self);
		bi::remove (G->self);
		// return TRUE;
		return G->TRUE_;
	}
	// if(!AD_Rules() && (choice == 320 || choice == 321 || choice == 322 || choice == 323 || choice == 324)) // (only in an AD map: QVR_AD_SPAWN_MAP)
	t0 = !qc::AD_Rules ();
	if (QI (t0))
	{
		t1 = (choice == 320.0f) || (choice == 321.0f);
		t1 = t1 || (choice == 322.0f);
		t1 = t1 || (choice == 323.0f);
		t1 = t1 || (choice == 324.0f);
	}
	if (t0 && t1)
	{
		// remove(self);
		bi::remove (G->self);
		// return TRUE;
		return G->TRUE_;
	}
	// if(!AD_Rules()) { VR_AD_WorldOnDemand(); }
	t0 = qc::AD_Rules ();
	if (!QI (t0))
	{
		qc::VR_AD_WorldOnDemand ();
	}
	// if(choice == 200) { self.classname = "monster_dknight"; ad_monster_dknight(); }
	if (choice == 200.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_dknight);
		qc::ad_monster_dknight ();
		// return TRUE;
		return G->TRUE_;
	}
	// else if(choice == 201) { self.classname = "monster_zombiek"; ad_monster_zombiek(); }
	if (choice == 201.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_zombiek);
		qc::ad_monster_zombiek ();
		// return TRUE;
		return G->TRUE_;
	}
	// else if(choice == 202) { self.classname = "monster_dcrossbow"; ad_monster_dcrossbow(); }
	if (choice == 202.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_dcrossbow);
		qc::ad_monster_dcrossbow ();
		// return TRUE;
		return G->TRUE_;
	}
	// else if(choice == 203) { self.classname = "monster_hogre"; ad_monster_hogre(); }
	if (choice == 203.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_hogre);
		qc::ad_monster_hogre ();
		// return TRUE;
		return G->TRUE_;
	}
	// else if(choice == 204) { self.classname = "monster_spider"; ad_monster_spider(); }
	if (choice == 204.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_spider);
		qc::ad_monster_spider ();
		// return TRUE;
		return G->TRUE_;
	}
	// else if(choice == 205) { self.classname = "monster_dguard"; ad_monster_dguard(); }
	if (choice == 205.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_dguard);
		qc::ad_monster_dguard ();
		// return TRUE;
		return G->TRUE_;
	}
	// else if(choice == 206) { self.classname = "monster_skullwiz"; ad_monster_skullwiz(); }
	if (choice == 206.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_skullwiz);
		qc::ad_monster_skullwiz ();
		// return TRUE;
		return G->TRUE_;
	}
	// else if(choice == 207) { self.classname = "monster_lostsoul"; ad_monster_lostsoul(); }
	if (choice == 207.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_lostsoul);
		qc::ad_monster_lostsoul ();
		// return TRUE;
		return G->TRUE_;
	}
	// else if(choice == 208) { self.classname = "monster_hogremac"; ad_monster_hogremac(); }
	if (choice == 208.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_hogremac);
		qc::ad_monster_hogremac ();
		// return TRUE;
		return G->TRUE_;
	}
	// else if(choice == 209) { self.classname = "monster_boil"; ad_monster_boil(); }
	if (choice == 209.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_boil);
		qc::ad_monster_boil ();
		// return TRUE;
		return G->TRUE_;
	}
	// else if(choice == 210) { self.classname = "monster_gaunt"; ad_monster_gaunt(); }
	if (choice == 210.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_gaunt);
		qc::ad_monster_gaunt ();
		// return TRUE;
		return G->TRUE_;
	}
	// else if(choice == 211) { self.classname = "monster_army_rocket"; ad_monster_army_rocket(); }
	if (choice == 211.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_army_rocket);
		qc::ad_monster_army_rocket ();
		// return TRUE;
		return G->TRUE_;
	}
	// else if(choice == 212) { self.classname = "monster_defender"; ad_monster_defender(); }
	if (choice == 212.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_defender);
		qc::ad_monster_defender ();
		// return TRUE;
		return G->TRUE_;
	}
	// else if(choice == 213) { self.classname = "monster_hogreham"; ad_monster_hogreham(); }
	if (choice == 213.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_hogreham);
		qc::ad_monster_hogreham ();
		// return TRUE;
		return G->TRUE_;
	}
	// else if(choice == 214) { self.classname = "monster_gargoyle"; ad_monster_gargoyle(); }
	if (choice == 214.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_gargoyle);
		qc::ad_monster_gargoyle ();
		// return TRUE;
		return G->TRUE_;
	}
	// else if(choice == 215) { self.classname = "monster_minotaur"; ad_monster_minotaur(); }
	if (choice == 215.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_minotaur);
		qc::ad_monster_minotaur ();
		// return TRUE;
		return G->TRUE_;
	}
	// else if(choice == 216) { self.classname = "monster_dfury"; ad_monster_dfury(); }
	if (choice == 216.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_dfury);
		qc::ad_monster_dfury ();
		// return TRUE;
		return G->TRUE_;
	}
	// else if(choice == 217) { self.classname = "monster_eliminator"; ad_monster_eliminator(); }
	if (choice == 217.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_eliminator);
		qc::ad_monster_eliminator ();
		// return TRUE;
		return G->TRUE_;
	}
	// else if(choice == 218) { self.classname = "monster_jim"; ad_monster_jim(); }
	if (choice == 218.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_jim);
		qc::ad_monster_jim ();
		// return TRUE;
		return G->TRUE_;
	}
	// else if(choice == 219) { self.classname = "monster_swampling"; ad_monster_swampling(); }
	if (choice == 219.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_swampling);
		qc::ad_monster_swampling ();
		// return TRUE;
		return G->TRUE_;
	}
	// else if(choice == 220) { self.classname = "monster_centurion"; ad_monster_centurion(); }
	if (choice == 220.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_centurion);
		qc::ad_monster_centurion ();
		// return TRUE;
		return G->TRUE_;
	}
	// else if(choice == 221) { self.classname = "monster_voreling"; ad_monster_voreling(); }
	if (choice == 221.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_voreling);
		qc::ad_monster_voreling ();
		// return TRUE;
		return G->TRUE_;
	}
	// else if(choice == 222) { self.classname = "monster_golem"; ad_monster_golem(); }
	if (choice == 222.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_golem);
		qc::ad_monster_golem ();
		// return TRUE;
		return G->TRUE_;
	}
	// else if(choice == 223) { self.classname = "monster_army_plasma"; ad_monster_army_plasma(); }
	if (choice == 223.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_army_plasma);
		qc::ad_monster_army_plasma ();
		// return TRUE;
		return G->TRUE_;
	}
	// else if(choice == 224) { self.classname = "monster_wraith"; ad_monster_wraith(); }
	if (choice == 224.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_wraith);
		qc::ad_monster_wraith ();
		// return TRUE;
		return G->TRUE_;
	}
	// else if(choice == 225) { self.classname = "monster_dsergeant"; ad_monster_dsergeant(); }
	if (choice == 225.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_dsergeant);
		qc::ad_monster_dsergeant ();
		// return TRUE;
		return G->TRUE_;
	}
	// else if(choice == 226) { self.classname = "monster_drole"; ad_monster_drole(); }
	if (choice == 226.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_drole);
		qc::ad_monster_drole ();
		// return TRUE;
		return G->TRUE_;
	}
	// else if(choice == 227) { self.classname = "monster_army_grenade"; ad_monster_army_grenade(); }
	if (choice == 227.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_army_grenade);
		qc::ad_monster_army_grenade ();
		// return TRUE;
		return G->TRUE_;
	}
	// else if(choice == 228) { self.classname = "monster_boglord"; ad_monster_boglord(); }
	if (choice == 228.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_boglord);
		qc::ad_monster_boglord ();
		// return TRUE;
		return G->TRUE_;
	}
	// else if(choice == 229) { self.classname = "monster_scorpion"; ad_monster_scorpion(); }
	if (choice == 229.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_scorpion);
		qc::ad_monster_scorpion ();
		// return TRUE;
		return G->TRUE_;
	}
	// else if(choice == 230) { self.classname = "monster_seeker"; ad_monster_seeker(); }
	if (choice == 230.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_seeker);
		qc::ad_monster_seeker ();
		// return TRUE;
		return G->TRUE_;
	}
	// else if(choice == 231) { self.classname = "monster_justice"; ad_monster_justice(); }
	if (choice == 231.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_justice);
		qc::ad_monster_justice ();
		// return TRUE;
		return G->TRUE_;
	}
	// else if(choice == 232) { self.classname = "monster_pyro"; ad_monster_pyro(); }
	if (choice == 232.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_pyro);
		qc::ad_monster_pyro ();
		// return TRUE;
		return G->TRUE_;
	}
	// else if(choice == 233) { self.classname = "monster_eel"; ad_monster_eel(); }
	if (choice == 233.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_eel);
		qc::ad_monster_eel ();
		// return TRUE;
		return G->TRUE_;
	}
	// else if(choice == 234) { self.classname = "monster_freddie"; ad_monster_freddie(); }
	if (choice == 234.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_freddie);
		qc::ad_monster_freddie ();
		// return TRUE;
		return G->TRUE_;
	}
	// else if(choice == 235) { self.classname = "monster_fumigator"; ad_monster_fumigator(); }
	if (choice == 235.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_fumigator);
		qc::ad_monster_fumigator ();
		// return TRUE;
		return G->TRUE_;
	}
	// else if(choice == 236) { self.classname = "monster_ogre_fishing"; ad_monster_ogre_fishing(); }
	if (choice == 236.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_ogre_fishing);
		qc::ad_monster_ogre_fishing ();
		// return TRUE;
		return G->TRUE_;
	}
	// else if(choice == 237) { self.classname = "monster_nour"; ad_monster_nour(); }
	if (choice == 237.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_nour);
		qc::ad_monster_nour ();
		// return TRUE;
		return G->TRUE_;
	}
	// else if(choice == 238) { self.classname = "monster_mummy"; ad_monster_mummy(); }
	if (choice == 238.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_mummy);
		qc::ad_monster_mummy ();
		// return TRUE;
		return G->TRUE_;
	}
	// else if(choice == 239) { self.classname = "monster_icegolem"; ad_monster_icegolem(); }
	if (choice == 239.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_icegolem);
		qc::ad_monster_icegolem (game::self ());
		// return TRUE;
		return G->TRUE_;
	}
	// else if(choice == 241) { self.classname = "monster_steelclaw"; ad_monster_steelclaw(); }
	if (choice == 241.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_steelclaw);
		qc::ad_monster_steelclaw ();
		// return TRUE;
		return G->TRUE_;
	}
	// else if(choice == 242) { self.classname = "monster_judicator"; ad_monster_judicator(); }
	if (choice == 242.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_judicator);
		qc::ad_monster_judicator (game::self ());
		// return TRUE;
		return G->TRUE_;
	}
	// else if(choice == 245) { self.classname = "monster_wizard"; ad_monster_wizard(); }
	if (choice == 245.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_wizard);
		qc::ad_monster_wizard ();
		// return TRUE;
		return G->TRUE_;
	}
	// else if(choice == 250) { self.classname = "monster_hell_knight"; ad_monster_hell_knight(); }
	if (choice == 250.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_hell_knight);
		qc::ad_monster_hell_knight ();
		// return TRUE;
		return G->TRUE_;
	}
	// else if(choice == 251) { self.classname = "monster_gug"; ad_monster_gug(); }
	if (choice == 251.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_gug);
		qc::ad_monster_gug ();
		// return TRUE;
		return G->TRUE_;
	}
	// else if(choice == 252) { self.classname = "monster_polyp"; ad_monster_polyp(); }
	if (choice == 252.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_polyp);
		qc::ad_monster_polyp ();
		// return TRUE;
		return G->TRUE_;
	}
	// else if(choice == 253) { self.classname = "monster_ogre_flak"; ad_monster_ogre_flak(); }
	if (choice == 253.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_ogre_flak);
		qc::ad_monster_ogre_flak ();
		// return TRUE;
		return G->TRUE_;
	}
	// else if(choice == 254) { self.classname = "monster_floyd"; ad_monster_floyd(); }
	if (choice == 254.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_floyd);
		qc::ad_monster_floyd ();
		// return TRUE;
		return G->TRUE_;
	}
	// else if(choice == 255) { self.classname = "monster_deflector"; ad_monster_deflector(); }
	if (choice == 255.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_deflector);
		qc::ad_monster_deflector ();
		// return TRUE;
		return G->TRUE_;
	}
	// else if(choice == 256) { self.classname = "monster_dprince"; ad_monster_dprince(); }
	if (choice == 256.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_dprince);
		qc::ad_monster_dprince ();
		// return TRUE;
		return G->TRUE_;
	}
	// else if(choice == 257) { self.classname = "monster_vermis"; ad_monster_vermis(); }
	if (choice == 257.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_vermis);
		qc::ad_monster_vermis ();
		// return TRUE;
		return G->TRUE_;
	}
	// else if(choice == 258) { self.classname = "monster_death_guard"; ad_monster_death_guard(); }
	if (choice == 258.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_death_guard);
		qc::ad_monster_death_guard ();
		// return TRUE;
		return G->TRUE_;
	}
	// else if(choice == 259) { self.classname = "monster_death_lord"; ad_monster_death_lord(); }
	if (choice == 259.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_death_lord);
		qc::ad_monster_death_lord ();
		// return TRUE;
		return G->TRUE_;
	}
	// else if(choice == 260) { self.classname = "monster_sentinel"; ad_monster_sentinel(); }
	if (choice == 260.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_sentinel);
		qc::ad_monster_sentinel ();
		// return TRUE;
		return G->TRUE_;
	}
	// else if(choice == 261) { self.classname = "monster_knight"; ad_monster_knight(); }
	if (choice == 261.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_knight);
		qc::ad_monster_knight ();
		// return TRUE;
		return G->TRUE_;
	}
	// else if(choice == 300) { self.classname = "item_artifact_tomeofpower"; ad_item_artifact_tomeofpower(); }
	if (choice == 300.0f)
	{
		game::self ().set (&qfields::classname, qstr::item_artifact_tomeofpower);
		qc::ad_item_artifact_tomeofpower ();
		// return TRUE;
		return G->TRUE_;
	}
	// else if(choice == 301) { self.classname = "item_artifact_sharp_shooter"; ad_item_artifact_sharp_shooter(); }
	if (choice == 301.0f)
	{
		game::self ().set (&qfields::classname, qstr::item_artifact_sharp_shooter);
		qc::ad_item_artifact_sharp_shooter ();
		// return TRUE;
		return G->TRUE_;
	}
	// else if(choice == 302) { self.classname = "item_artifact_nail_piercer"; ad_item_artifact_nail_piercer(); }
	if (choice == 302.0f)
	{
		game::self ().set (&qfields::classname, qstr::item_artifact_nail_piercer);
		qc::ad_item_artifact_nail_piercer ();
		// return TRUE;
		return G->TRUE_;
	}
	// else if(choice == 303) { self.classname = "item_artifact_airtank"; ad_item_artifact_airtank(); }
	if (choice == 303.0f)
	{
		game::self ().set (&qfields::classname, qstr::item_artifact_airtank);
		qc::ad_item_artifact_airtank ();
		// return TRUE;
		return G->TRUE_;
	}
	// else if(choice == 304) { self.classname = "item_artifact_lavashield"; ad_item_artifact_lavashield(); }
	if (choice == 304.0f)
	{
		game::self ().set (&qfields::classname, qstr::item_artifact_lavashield);
		qc::ad_item_artifact_lavashield ();
		// return TRUE;
		return G->TRUE_;
	}
	// else if(choice == 305) { self.classname = "item_artifact_blastbelt"; ad_item_artifact_blastbelt(); }
	if (choice == 305.0f)
	{
		game::self ().set (&qfields::classname, qstr::item_artifact_blastbelt);
		qc::ad_item_artifact_blastbelt ();
		// return TRUE;
		return G->TRUE_;
	}
	// else if(choice == 306) { self.classname = "item_artifact_jumpboots"; ad_item_artifact_jumpboots(); }
	if (choice == 306.0f)
	{
		game::self ().set (&qfields::classname, qstr::item_artifact_jumpboots);
		qc::ad_item_artifact_jumpboots ();
		// return TRUE;
		return G->TRUE_;
	}
	// else if(choice == 307) { self.classname = "item_healthvial"; item_healthvial(); }
	if (choice == 307.0f)
	{
		game::self ().set (&qfields::classname, qstr::item_healthvial);
		qc::item_healthvial (game::self ());
		// return TRUE;
		return G->TRUE_;
	}
	// else if(choice == 308) { self.classname = "item_healthgem"; item_healthgem(); }
	if (choice == 308.0f)
	{
		game::self ().set (&qfields::classname, qstr::item_healthgem);
		qc::item_healthgem (game::self ());
		// return TRUE;
		return G->TRUE_;
	}
	// else if(choice == 309) { AD_UpgradeProp(WID_AXE); }
	if (choice == 309.0f)
	{
		qc::AD_UpgradeProp (game::self (), 2.0f);
		// return TRUE;
		return G->TRUE_;
	}
	// else if(choice == 310) { AD_UpgradeProp(WID_SUPER_SHOTGUN); }
	if (choice == 310.0f)
	{
		qc::AD_UpgradeProp (game::self (), 5.0f);
		// return TRUE;
		return G->TRUE_;
	}
	// else if(choice == 311) { AD_UpgradeProp(WID_LIGHTNING); }
	if (choice == 311.0f)
	{
		qc::AD_UpgradeProp (game::self (), 11.0f);
		// return TRUE;
		return G->TRUE_;
	}
	// else if(choice == 320) { self.classname = "item_backpack"; self.spawnflags = 15; ad_item_backpack(); }
	if (choice == 320.0f)
	{
		game::self ().set (&qfields::classname, qstr::item_backpack);
		game::self ().set (&qfields::spawnflags, 15.0f);
		qc::ad_item_backpack (game::self ());
		// return TRUE;
		return G->TRUE_;
	}
	// else if(choice == 321) { self.classname = "item_backpack_armour"; self.spawnflags = 0; ad_item_backpack_armour(); }
	if (choice == 321.0f)
	{
		game::self ().set (&qfields::classname, qstr::item_backpack_armour);
		game::self ().set (&qfields::spawnflags, 0.0f);
		qc::ad_item_backpack_armour (game::self ());
		// return TRUE;
		return G->TRUE_;
	}
	// else if(choice == 322) { self.classname = "item_backpack_armour"; self.spawnflags = 1; ad_item_backpack_armour(); }
	if (choice == 322.0f)
	{
		game::self ().set (&qfields::classname, qstr::item_backpack_armour);
		game::self ().set (&qfields::spawnflags, 1.0f);
		qc::ad_item_backpack_armour (game::self ());
		// return TRUE;
		return G->TRUE_;
	}
	// else if(choice == 323) { self.classname = "item_backpack_armour"; self.spawnflags = 2; ad_item_backpack_armour(); }
	if (choice == 323.0f)
	{
		game::self ().set (&qfields::classname, qstr::item_backpack_armour);
		game::self ().set (&qfields::spawnflags, 2.0f);
		qc::ad_item_backpack_armour (game::self ());
		// return TRUE;
		return G->TRUE_;
	}
	// else if(choice == 324) { self.classname = "item_backpack_armour"; self.spawnflags = 4; ad_item_backpack_armour(); }
	if (choice == 324.0f)
	{
		game::self ().set (&qfields::classname, qstr::item_backpack_armour);
		game::self ().set (&qfields::spawnflags, 4.0f);
		qc::ad_item_backpack_armour (game::self ());
		// return TRUE;
		return G->TRUE_;
	}
	// else if(choice == 312) { self.classname = "func_weapon_grabbable"; self.weapon = 20; func_weapon_grabbable(); }
	if (choice == 312.0f)
	{
		game::self ().set (&qfields::classname, qstr::func_weapon_grabbable);
		game::self ().set (&qfields::weapon, 20.0f);
		qc::func_weapon_grabbable (game::self ());
		// return TRUE;
		return G->TRUE_;
	}
	// else if(choice == 313) { self.classname = "func_weapon_grabbable"; self.weapon = 21; func_weapon_grabbable(); }
	if (choice == 313.0f)
	{
		game::self ().set (&qfields::classname, qstr::func_weapon_grabbable);
		game::self ().set (&qfields::weapon, 21.0f);
		qc::func_weapon_grabbable (game::self ());
		// return TRUE;
		return G->TRUE_;
	}
	// else if(choice == 314) { self.classname = "func_weapon_grabbable"; self.weapon = 22; func_weapon_grabbable(); }
	if (choice == 314.0f)
	{
		game::self ().set (&qfields::classname, qstr::func_weapon_grabbable);
		game::self ().set (&qfields::weapon, 22.0f);
		qc::func_weapon_grabbable (game::self ());
		// return TRUE;
		return G->TRUE_;
	}
	// else if(choice == 315) { self.classname = "func_weapon_grabbable"; self.weapon = 23; func_weapon_grabbable(); }
	if (choice == 315.0f)
	{
		game::self ().set (&qfields::classname, qstr::func_weapon_grabbable);
		game::self ().set (&qfields::weapon, 23.0f);
		qc::func_weapon_grabbable (game::self ());
		// return TRUE;
		return G->TRUE_;
	}
	// else if(choice == 317) { self.classname = "func_weapon_grabbable"; self.weapon = 25; func_weapon_grabbable(); }
	if (choice == 317.0f)
	{
		game::self ().set (&qfields::classname, qstr::func_weapon_grabbable);
		game::self ().set (&qfields::weapon, 25.0f);
		qc::func_weapon_grabbable (game::self ());
		// return TRUE;
		return G->TRUE_;
	}
	// else if(choice == 318) { self.classname = "func_weapon_grabbable"; self.weapon = 26; func_weapon_grabbable(); }
	if (choice == 318.0f)
	{
		game::self ().set (&qfields::classname, qstr::func_weapon_grabbable);
		game::self ().set (&qfields::weapon, 26.0f);
		qc::func_weapon_grabbable (game::self ());
		// return TRUE;
		return G->TRUE_;
	}
	// else if(choice == 319) { self.classname = "func_weapon_grabbable"; self.weapon = 27; func_weapon_grabbable(); }
	if (choice == 319.0f)
	{
		game::self ().set (&qfields::classname, qstr::func_weapon_grabbable);
		game::self ().set (&qfields::weapon, 27.0f);
		qc::func_weapon_grabbable (game::self ());
		// return TRUE;
		return G->TRUE_;
	}
	// else if(choice == 325) { self.classname = "func_weapon_grabbable"; self.weapon = 28; func_weapon_grabbable(); }
	if (choice == 325.0f)
	{
		game::self ().set (&qfields::classname, qstr::func_weapon_grabbable);
		game::self ().set (&qfields::weapon, 28.0f);
		qc::func_weapon_grabbable (game::self ());
		// return TRUE;
		return G->TRUE_;
	}
	// else if(choice == 340) { self.classname = "func_weapon_grabbable"; self.weapon = 13; self.weaponflags = 256; func_weapon_grabbable(); }
	if (choice == 340.0f)
	{
		game::self ().set (&qfields::classname, qstr::func_weapon_grabbable);
		game::self ().set (&qfields::weapon, 13.0f);
		game::self ().set (&qfields::weaponflags, 256.0f);
		qc::func_weapon_grabbable (game::self ());
		// return TRUE;
		return G->TRUE_;
	}
	// else if(choice == 341) { self.classname = "func_weapon_grabbable"; self.weapon = 13; self.weaponflags = 512; func_weapon_grabbable(); }
	if (choice == 341.0f)
	{
		game::self ().set (&qfields::classname, qstr::func_weapon_grabbable);
		game::self ().set (&qfields::weapon, 13.0f);
		game::self ().set (&qfields::weaponflags, 512.0f);
		qc::func_weapon_grabbable (game::self ());
		// return TRUE;
		return G->TRUE_;
	}
	// else if(choice == 342) { self.classname = "func_weapon_grabbable"; self.weapon = 13; self.weaponflags = 768; func_weapon_grabbable(); }
	if (choice == 342.0f)
	{
		game::self ().set (&qfields::classname, qstr::func_weapon_grabbable);
		game::self ().set (&qfields::weapon, 13.0f);
		game::self ().set (&qfields::weaponflags, 768.0f);
		qc::func_weapon_grabbable (game::self ());
		// return TRUE;
		return G->TRUE_;
	}
	// else if(choice == 343) { self.classname = "func_weapon_grabbable"; self.weapon = 13; self.weaponflags = 1024; func_weapon_grabbable(); }
	if (choice == 343.0f)
	{
		game::self ().set (&qfields::classname, qstr::func_weapon_grabbable);
		game::self ().set (&qfields::weapon, 13.0f);
		game::self ().set (&qfields::weaponflags, 1024.0f);
		qc::func_weapon_grabbable (game::self ());
		// return TRUE;
		return G->TRUE_;
	}
	// else if(choice == 344) { self.classname = "func_weapon_grabbable"; self.weapon = 13; self.weaponflags = 1280; func_weapon_grabbable(); }
	if (choice == 344.0f)
	{
		game::self ().set (&qfields::classname, qstr::func_weapon_grabbable);
		game::self ().set (&qfields::weapon, 13.0f);
		game::self ().set (&qfields::weaponflags, 1280.0f);
		qc::func_weapon_grabbable (game::self ());
		// return TRUE;
		return G->TRUE_;
	}
	// else if(choice == 345) { self.classname = "func_weapon_grabbable"; self.weapon = 13; self.weaponflags = 1536; func_weapon_grabbable(); }
	if (choice == 345.0f)
	{
		game::self ().set (&qfields::classname, qstr::func_weapon_grabbable);
		game::self ().set (&qfields::weapon, 13.0f);
		game::self ().set (&qfields::weaponflags, 1536.0f);
		qc::func_weapon_grabbable (game::self ());
		// return TRUE;
		return G->TRUE_;
	}
	// else if(choice == 346) { self.classname = "func_weapon_grabbable"; self.weapon = 13; self.weaponflags = 2816; func_weapon_grabbable(); }
	if (choice == 346.0f)
	{
		game::self ().set (&qfields::classname, qstr::func_weapon_grabbable);
		game::self ().set (&qfields::weapon, 13.0f);
		game::self ().set (&qfields::weaponflags, 2816.0f);
		qc::func_weapon_grabbable (game::self ());
		// return TRUE;
		return G->TRUE_;
	}
	// dprint(sprintf("admon: no AD monster %g\n", choice));
	bi::dprint (bi::sprintf (qstr::admon_no_ad_monster_g_nl, choice));
	// remove(self);
	bi::remove (G->self);
	// return TRUE;
	return G->TRUE_;
}

// vr_ad_monsters.qc:1030
void VR_AD_DispenserBossPrepare (Ent self, float choice)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_DispenserBossPrepare);
	float t1;
	// if((choice == 239 || choice == 242) && self.targetname == "")
	t1 = choice == 242.0f;
	if (((choice == 239.0f) || t1) && QCPP_SEQ (self->targetname, qstr::empty))
	{
		// self.targetname = "vr_test_boss";
		self.set (&qfields::targetname, qstr::vr_test_boss);
	}
	// };
}

// vr_ad_monsters.qc:1038
void VR_AD_DispenserBossWake ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_DispenserBossWake);
	float t;
	int t1 = I (86632); // (read before written on a path: the VM's slot)
	int was, t0;
	// if(self.targetname != "vr_test_boss" || !self.use)
	t0 = QI (QCPP_SNE (E (G->self)->targetname, qstr::vr_test_boss));
	if (!t0)
	{
		t1 = QI (!(E (G->self)->use));
	}
	if (QF (t0) || QF (t1))
	{
		// return;
		return;
	}
	// entity was = activator;
	was = G->activator.ofs ();
	// if(activator.classname != "player")
	if (QI (QCPP_SNE (E (G->activator)->classname, qstr::player)))
	{
		// activator = VR_Player();
		G->activator = Ent (bi::find (G->world, fld::classname, qstr::player).ofs ());
	}
	// float t = self.ad_classtype;
	t = E (G->self)->ad_classtype;
	// self.use();
	QCALLD (E (G->self)->use);
	// if(t == ad_CT_MONICEGOLEM && self.use == ad_iceg_wake1)
	t0 = QI (t == G->ad_CT_MONICEGOLEM);
	if (t0)
	{
		t1 = QI (E (G->self)->use == G->ad_iceg_wake1);
	}
	if (QF (t0) && QF (t1))
	{
		// self.use(); // (its statue set up: now it breaks free)
		QCALLD (E (G->self)->use);
	}
	// activator = was;
	G->activator = Ent (was);
	// self.health, self.solid));
	bi::dprint (bi::sprintf (qstr::admon_s_woken_a_scripted_boss,
	                         E (G->self)->classname.bits (),
	                         E (G->self)->health,
	                         E (G->self)->solid));
	// };
}

// vr_ad_monsters.qc:1063
void VR_AD_LiveBossStart ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_LiveBossStart);
	int t0, t1;
	// if(self.targetname != "" || self.use || self.health <= 0)
	t1 = E (G->self)->use.num ();
	t0 = QI (QCPP_SNE (E (G->self)->targetname, qstr::empty) || QF (t1));
	if (!t0)
	{
		t1 = QI (E (G->self)->health <= 0.0f);
	}
	if (QF (t0) || QF (t1))
	{
		// return;
		return;
	}
	// if(self.ad_classtype == ad_CT_MONJUDGE)
	if (E (G->self)->ad_classtype == G->ad_CT_MONJUDGE)
	{
		// self.targetname = "vr_test_boss";
		game::self ().set (&qfields::targetname, qstr::vr_test_boss);
		// ad_monster_judicator();
		qc::ad_monster_judicator (game::self ());
		// else if(self.ad_classtype == ad_CT_MONICEGOLEM)
	}
	else if (E (G->self)->ad_classtype == G->ad_CT_MONICEGOLEM)
	{
		// self.targetname = "vr_test_boss";
		game::self ().set (&qfields::targetname, qstr::vr_test_boss);
		// ad_monster_icegolem();
		qc::ad_monster_icegolem (game::self ());
		// else
		// return;
	}
	else
	{
		return;
		// VR_AD_DispenserBossWake();
	}
	qc::VR_AD_DispenserBossWake ();
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_PainCrySound ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_PainCrySound (Ent (I (OFS_PARM0))).id ();
}
void VR_AD_Mon ()
{
	float* const qg = qcvm->globals;
	qc::VR_AD_Mon (game::self (), F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3), F (OFS_PARM4));
	QCPP_DONEG ();
}
void VR_AD_ZombiePain ()
{
	float* const qg = qcvm->globals;
	qc::VR_AD_ZombiePain (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_AD_DeathPrecache ()
{
	float* const qg = qcvm->globals;
	qc::VR_AD_DeathPrecache ();
	QCPP_DONEG ();
}
void VR_AD_MonsterSetup ()
{
	float* const qg = qcvm->globals;
	qc::VR_AD_MonsterSetup ();
	QCPP_DONEG ();
}
void VR_AD_PositionalHead ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AD_PositionalHead (Ent (I (OFS_PARM0)));
}
void VR_AD_HeadModel ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_AD_HeadModel (Ent (I (OFS_PARM0))).id ();
}
void VR_AD_CorpseParts ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AD_CorpseParts (Ent (I (OFS_PARM0)));
}
void VR_AD_Pain ()
{
	float* const qg = qcvm->globals;
	qc::VR_AD_Pain (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2), F (OFS_PARM3));
	QCPP_DONEG ();
}
void VR_AD_ZombieDie ()
{
	float* const qg = qcvm->globals;
	qc::VR_AD_ZombieDie ();
	QCPP_DONEG ();
}
void VR_AD_ZombieKilled ()
{
	float* const qg = qcvm->globals;
	qc::VR_AD_ZombieKilled (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_AD_NeckSnapKilled ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AD_NeckSnapKilled (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
}
void VR_AD_IsRunning ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AD_IsRunning (Ent (I (OFS_PARM0)));
}
void VR_AD_RunNow ()
{
	float* const qg = qcvm->globals;
	qc::VR_AD_RunNow (game::self ());
	QCPP_DONEG ();
}
void VR_AD_KdSave ()
{
	float* const qg = qcvm->globals;
	qc::VR_AD_KdSave (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_AD_PainDown ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AD_PainDown (Ent (I (OFS_PARM0)));
}
void VR_AD_DropChainsaw ()
{
	float* const qg = qcvm->globals;
	qc::VR_AD_DropChainsaw (game::self ());
	QCPP_DONEG ();
}
void VR_AD_Dying ()
{
	float* const qg = qcvm->globals;
	qc::VR_AD_Dying (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_AD_Died ()
{
	float* const qg = qcvm->globals;
	qc::VR_AD_Died ();
	QCPP_DONEG ();
}
void VR_AD_BodySolid ()
{
	float* const qg = qcvm->globals;
	qc::VR_AD_BodySolid (game::self ());
	QCPP_DONEG ();
}
void VR_AD_GibsOurs ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AD_GibsOurs (Ent (I (OFS_PARM0)));
}
void VR_AD_FleshGibs ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AD_FleshGibs (Ent (I (OFS_PARM0)));
}
void VR_AD_Gibbed ()
{
	float* const qg = qcvm->globals;
	qc::VR_AD_Gibbed (game::self ());
	QCPP_DONEG ();
}
void VR_AD_GibThrown ()
{
	float* const qg = qcvm->globals;
	qc::VR_AD_GibThrown (game::self (), Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_AD_DispenserModel ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_AD_DispenserModel (F (OFS_PARM0)).id ();
}
void VR_AD_DispenserSpawn ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AD_DispenserSpawn (F (OFS_PARM0));
}
void VR_AD_DispenserBossPrepare ()
{
	float* const qg = qcvm->globals;
	qc::VR_AD_DispenserBossPrepare (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_AD_DispenserBossWake ()
{
	float* const qg = qcvm->globals;
	qc::VR_AD_DispenserBossWake ();
	QCPP_DONEG ();
}
void VR_AD_LiveBossStart ()
{
	float* const qg = qcvm->globals;
	qc::VR_AD_LiveBossStart ();
	QCPP_DONEG ();
}
} // namespace qct
