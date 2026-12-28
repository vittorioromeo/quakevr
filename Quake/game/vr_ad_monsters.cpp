// vr_ad_monsters.cpp -- the game code of QuakeC's vr_ad_monsters.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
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
#include "vr/vr_weapon_ids.h"

namespace
{
namespace fld
{
constexpr int health = 48;
constexpr int classname = 28;
} // namespace fld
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
constexpr int SUB_Remove = 881;
constexpr int HeadThink = 2570;
constexpr int ad_SUB_Null = 9730;
constexpr int ad_zombie_painb2 = 12944;
constexpr int ad_zombie_paine2 = 12972;
constexpr int ad_zombie_paine13 = 12983;
constexpr int ad_zombie_pain = 13001;
constexpr int ad_zombiek_paind2 = 18027;
constexpr int ad_zombiek_paine2 = 18062;
constexpr int ad_zombiek_paine13 = 18073;
constexpr int ad_zombiek_pain = 18092;
constexpr int ad_iceg_wake1 = 19132;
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
	int ternary, ternary_77502;
	if (QI (QCPP_SNE (E (m)->ad_pain_sound, qstr::empty)))
	{
		if (QCPP_SNE (E (m)->ad_pain_sound2, qstr::empty) && (qbi::random () < 0.5f))
		{
			ternary = E (m)->ad_pain_sound2.id ();
			return Str (ternary);
		}
		ternary = E (m)->ad_pain_sound.id ();
		return Str (ternary);
	}
	float t = 0.0f;
	while (frame.turn () && (t < qk::VR_DUMMY_TYPES))
	{
		qc::VR_Dummy_Type (t);
		if (QCPP_SEQ (G->vr_dt_class, E (m)->classname))
		{
			if (QCPP_SNE (G->vr_dt_snd2, qstr::empty) && (qbi::random () < 0.5f))
			{
				ternary_77502 = G->vr_dt_snd2.id ();
				return Str (ternary_77502);
			}
			ternary_77502 = G->vr_dt_snd1.id ();
			return Str (ternary_77502);
		}
		t = t + 1.0f;
	}
	return qstr::empty;
}

// vr_ad_monsters.qc:41
void VR_AD_Mon (Ent self, float xBits, float xForward, float xUp, float xRadius, float xCorpseH)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_Mon);
	self.set (&qfields::vr_ad_mon, (float)((int)qk::VR_ADM_ON | (int)xBits));
	self.set (&qfields::vr_ad_headf, xForward);
	self.set (&qfields::vr_ad_headu, xUp);
	self.set (&qfields::vr_ad_headr, xRadius);
	self.set (&qfields::vr_ad_headl, 0.0f);
	self.set (&qfields::vr_ad_corpseh, xCorpseH);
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
	// float xLastB, float xFirstB) VR_AD_MonKd =
	float xLastB = F (54559);
	float xFirstB = F (54562);
	qc::VR_AD_Mon (game::self (), xBits, xForward, xUp, xRadius, xCorpseH);
	qc::VR_Knockdown_SetupReverse (game::self (), xKdH, xLastA, xFirstA, xLastB, xFirstB);
	QCPP_DONE ();
	return;
}

// vr_ad_monsters.qc:63
void VR_AD_ZombiePain (Ent xInflictor, Ent xAttacker, float xTake)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_ZombiePain);
	const Ent self = game::self ();
	if (self->ad_classtype == qk::ad_CT_MONZOMBIEK)
	{
		qc::ad_zombiek_pain (xInflictor, xAttacker, xTake);
	}
	else
	{
		qc::ad_zombie_pain (xInflictor, xAttacker, xTake);
	}
	if ((self->health <= 0.0f) || self->vr_knockdown)
	{
		return;
	}
	int t = self->think.num ();
	if ((t == game::Fn (fnum::ad_zombie_paine2).num ()) || (t == game::Fn (fnum::ad_zombie_painb2).num ()) ||
	    (t == game::Fn (fnum::ad_zombiek_paine2).num ()) || (t == game::Fn (fnum::ad_zombiek_paind2).num ()))
	{
		qc::VR_Knockdown_ZombieFall (G->self, xAttacker);
	}
}

// vr_ad_monsters.qc:91
void VR_AD_DeathPrecache ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_DeathPrecache);
	if (!(G->vr_ad_deathprecached != 0.0f))
	{
		F (OFS_RETURN) = qc::AD_Rules ();
	}
	if ((G->vr_ad_deathprecached || F (OFS_RETURN)) || (!G->vr_ad_data))
	{
		return;
	}
	G->vr_ad_deathprecached = 1.0f;
	bi::precache_model (Str (G->ad_MODEL_BACKPACK));
	bi::precache_model (Str (G->ad_GIB1_BLOOD));
	bi::precache_model (Str (G->ad_GIB2_BLOOD));
	bi::precache_model (Str (G->ad_GIB3_BLOOD));
	bi::precache_model (Str (G->ad_GIB4_BLOOD));
	bi::precache_model (Str (G->ad_GIB5_BLOOD));
	bi::precache_model (Str (G->ad_MODEL_EMPTY));
	bi::precache_model (Str (G->ad_SEXP_SMALL));
	bi::precache_model (Str (G->ad_SEXP_MED));
	bi::precache_model (Str (G->ad_SEXP_BIG));
	bi::precache_model (Str (G->ad_SEXP_PLASMA_SMALL));
	bi::precache_model (Str (G->ad_SEXP_PLASMA_BIG));
	bi::precache_model (Str (G->ad_SEXP_POISON_SMALL));
	bi::precache_model (Str (G->ad_SEXP_POISON_MED));
	bi::precache_model (Str (G->ad_SEXP_ELECTRIC));
	bi::precache_model (Str (G->ad_SBURST_SMOKE));
	bi::precache_model (Str (G->ad_MODEL_PROJ_SMOKE));
	bi::precache_model (Str (G->ad_MODEL_PROJ_FLESH));
	bi::precache_model (Str (G->ad_MODEL_PROJ_FLESHP));
	// (its first load in a fight: 160 ms)
	bi::precache_model (Str (G->ad_MODEL_PROJ_DIAM2));
	bi::precache_model (Str (G->ad_MODEL_PROJ_SHELLC));
	bi::precache_model (Str (G->ad_MODEL_PROJ_NG));
	bi::precache_model (Str (G->ad_MODEL_PROJ_SNG));
	bi::precache_model (Str (G->ad_MODEL_PROJ_GRENADE));
	bi::precache_model (Str (G->ad_MODEL_PROJ_ROCKET));
	bi::precache_sound (Str (G->ad_SOUND_REXP3));
	bi::precache_sound (Str (G->ad_SOUND_RESIST_ROCKET));
	bi::precache_sound (qstr::weapons_gl_loadshort_wav);
	// (the soldiers' shell casings falling)
	bi::precache_sound (qstr::weapons_shellc_wav);
	bi::precache_sound (qstr::demon_dland2_wav);
	bi::precache_sound (Str (G->ad_GIB_SOUND_UDEATH));
	bi::precache_sound (Str (G->ad_GIB_SOUND_HEAVY));
	bi::precache_sound (Str (G->ad_GIB_SOUND_HEAVY2));
	bi::precache_sound (Str (G->ad_GIB1_SOUND));
	bi::precache_sound (Str (G->ad_GIB3_SOUND));
	bi::precache_sound (Str (G->ad_GIB5_SOUND));
	bi::precache_sound (Str (G->ad_GIBHIT1_SOUND));
	bi::precache_sound (Str (G->ad_GIBHIT2_SOUND));
	bi::precache_sound (Str (G->ad_GIBHIT3_SOUND));
	bi::precache_sound (Str (G->ad_GIBHIT4_SOUND));
	bi::precache_sound (Str (G->ad_GIBHIT5_SOUND));
	bi::precache_sound (Str (G->ad_GIBHIT1_STONESOUND));
	bi::precache_sound (Str (G->ad_GIBHIT3_STONESOUND));
	bi::precache_sound (Str (G->ad_GIBHIT5_STONESOUND));
	bi::precache_sound (Str (G->ad_GIBHIT1_METALSOUND));
	bi::precache_sound (Str (G->ad_GIBHIT3_METALSOUND));
	bi::precache_sound (Str (G->ad_GIBHIT5_METALSOUND));
	bi::precache_sound (Str (G->ad_GIB_SOUND_METALA));
	bi::precache_sound (Str (G->ad_GIB_SOUND_METALB));
	bi::precache_sound (Str (G->ad_GIB_SOUND_CHAIN));
	bi::precache_sound (Str (G->ad_GIB_SOUND_WOOD));
	bi::precache_sound (Str (G->ad_GIB_SOUND_ACID));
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
}

// vr_ad_monsters.qc:190
void VR_AD_MonsterSetup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_MonsterSetup);
	const Ent self = game::self ();
	float t = self->ad_classtype;
	qc::VR_AD_DeathPrecache ();
	self.set (&qfields::vr_ad_mon, 0.0f);
	// (an armed soldier's gun: made and precached as it spawns, not at its death: vr_ad_enemyguns.qc)
	qc::VR_ADGun_Prepare (t);
	// (a melee monster's weapons likewise: vr_ad_melee.qc)
	qc::VR_ADMelee_Prepare (t);
	if ((t == qk::ad_CT_MONDKNIGHT) || (t == qk::ad_CT_MONDPRINCE))
	{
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
		return;
	}
	if ((t == qk::ad_CT_MONARMYROCKET) || (t == qk::ad_CT_MONARMYGRENADE) || (t == qk::ad_CT_MONARMYPLASMA) ||
	    (t == qk::ad_CT_MONARMY))
	{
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
		return;
	}
	if (t == qk::ad_CT_MONZOMBIEK)
	{
		// VR_AD_Mon(VR_ADM_MELEE | VR_ADM_ARMOUR | VR_ADM_ZOMBIE, 3, 21.5, 7, cvarh_vr_corpse_health_zombie);
		qc::VR_AD_Mon (self, 14.0f, 3.0f, 21.5f, 7.0f, G->cvarh_vr_corpse_health_zombie);
		self.set (&qfields::vr_ad_headl, 3.0f);
		qc::VR_Knockdown_SetupOwn (self, G->cvarh_vr_knockdown_chance_zombie, 132.0f, game::Fn (fnum::ad_zombiek_paine13));
		if (!(self->ad_th_pain == game::Fn (fnum::ad_zombiek_pain)))
		{
			return;
		}
		// (its fall a ragdoll's)
		self.set (&qfields::ad_th_pain, game::Fn (fnum::VR_AD_ZombiePain));
		return;
	}
	if (t == qk::ad_CT_MONDCROSS)
	{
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
		return;
	}
	if (t == qk::ad_CT_MONHOGRE)
	{
		F (54559) = 187.0f;
		F (54562) = 174.0f;
		QCALL (qc::VR_AD_MonKd,
		       2.0f,
		       10.5f,
		       27.0f,
		       7.5f,
		       G->cvarh_vr_corpse_health_ogre,
		       G->cvarh_vr_knockdown_chance_ogre,
		       173.0f,
		       164.0f);
		return;
	}
	if (t == qk::ad_CT_MONHOGREMAC)
	{
		F (54559) = 155.0f;
		F (54562) = 142.0f;
		QCALL (qc::VR_AD_MonKd,
		       2.0f,
		       10.0f,
		       26.5f,
		       7.5f,
		       G->cvarh_vr_corpse_health_ogre,
		       G->cvarh_vr_knockdown_chance_ogre,
		       141.0f,
		       132.0f);
		return;
	}
	if ((t == qk::ad_CT_MONSPIDER) || (t == qk::ad_CT_MINIONSPIDER))
	{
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
		return;
	}
	if (t == qk::ad_CT_MONDGUARD)
	{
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
		return;
	}
	if (t == qk::ad_CT_MONSKULLW)
	{
		// (its death throws its skull: never beheaded)
		qc::VR_AD_Mon (self, qk::VR_ADM_NOHEAD, 5.0f, 25.0f, 7.0f, G->cvarh_vr_corpse_health_grunt);
		qc::VR_Knockdown_SetupReverse (self, G->cvarh_vr_knockdown_chance_army, 14.0f, 0.0f, -1.0f, -1.0f);
		return;
	}
	if (t == qk::ad_CT_MONHOGREHAM)
	{
		F (54559) = 160.0f;
		F (54562) = 147.0f;
		QCALL (qc::VR_AD_MonKd,
		       2.0f,
		       7.0f,
		       28.5f,
		       7.5f,
		       G->cvarh_vr_corpse_health_ogre,
		       G->cvarh_vr_knockdown_chance_ogre,
		       146.0f,
		       137.0f);
		return;
	}
	if (t == qk::ad_CT_MONMINOTAUR)
	{
		F (54559) = -1.0f;
		F (54562) = -1.0f;
		QCALL (qc::VR_AD_MonKd,
		       2.0f,
		       14.0f,
		       58.0f,
		       11.0f,
		       G->cvarh_vr_corpse_health_shambler,
		       G->cvarh_vr_knockdown_chance_shambler,
		       60.0f,
		       36.0f);
		return;
	}
	if (t == qk::ad_CT_MONDFURY)
	{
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
		return;
	}
	if ((t == qk::ad_CT_MONDEFENDER) || (t == qk::ad_CT_MONELIMATOR) || (t == qk::ad_CT_MONENFORCER))
	{
		F (54559) = 65.0f;
		F (54562) = 55.0f;
		QCALL (qc::VR_AD_MonKd,
		       4.0f,
		       -4.0f,
		       29.0f,
		       6.0f,
		       G->cvarh_vr_corpse_health_enforcer,
		       G->cvarh_vr_knockdown_chance_enforcer,
		       54.0f,
		       41.0f);
		return;
	}
	if ((t == qk::ad_CT_MONGARGOYLE) || (t == qk::ad_CT_MINIONGARGOYLE))
	{
		qc::VR_AD_Mon (self, qk::VR_ADM_MELEE, 10.0f, 21.0f, 8.0f, G->cvarh_vr_corpse_health_scrag);
		return;
	}
	if ((t == qk::ad_CT_MONGAUNT) || (t == qk::ad_CT_MINIONGAUNT))
	{
		qc::VR_AD_Mon (self, 0.0f, 8.0f, 3.0f, 6.0f, G->cvarh_vr_corpse_health_scrag);
		return;
	}
	if ((t == qk::ad_CT_MONSWAMPLING) || (t == qk::ad_CT_MONVORELING) || (t == qk::ad_CT_MINIONVORELING))
	{
		F (54559) = 70.0f;
		F (54562) = 64.0f;
		QCALL (qc::VR_AD_MonKd, 2.0f, 0.0f, -4.5f, 4.0f, G->cvarh_vr_corpse_health_dog, G->cvarh_vr_knockdown_chance_dog, 63.0f, 58.0f);
		return;
	}
	if (t == qk::ad_CT_MONCENTURION)
	{
		qc::VR_AD_Mon (self, qk::VR_ADM_ARMOUR, 0.0f, 36.5f, 5.5f, G->cvarh_vr_corpse_health_enforcer);
		return;
	}
	if (t == qk::ad_CT_MONDROLE)
	{
		F (54559) = -1.0f;
		F (54562) = -1.0f;
		QCALL (qc::VR_AD_MonKd,
		       2.0f,
		       17.0f,
		       51.0f,
		       7.0f,
		       G->cvarh_vr_corpse_health_shambler,
		       G->cvarh_vr_knockdown_chance_shambler,
		       194.0f,
		       169.0f);
		return;
	}
	if ((t == qk::ad_CT_MONSCORPION) || (t == qk::ad_CT_MINIONSCORPION))
	{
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
		return;
	}
	if (t == qk::ad_CT_MONGOLEM)
	{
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
		return;
	}
	if (t == qk::ad_CT_MONDSERG)
	{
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
		return;
	}
	if (t == qk::ad_CT_MONBOGLORD)
	{
		F (54559) = -1.0f;
		F (54562) = -1.0f;
		QCALL (qc::VR_AD_MonKd,
		       2.0f,
		       18.0f,
		       81.0f,
		       15.5f,
		       G->cvarh_vr_corpse_health_shambler,
		       G->cvarh_vr_knockdown_chance_shambler,
		       93.0f,
		       83.0f);
		return;
	}
	if (t == qk::ad_CT_MONSEEKER)
	{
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
		return;
	}
	if ((t == qk::ad_CT_MONPYRO) || (t == qk::ad_CT_MONFUMIGATOR))
	{
		F (54559) = 65.0f;
		F (54562) = 55.0f;
		QCALL (qc::VR_AD_MonKd,
		       4.0f,
		       -4.5f,
		       29.0f,
		       5.5f,
		       G->cvarh_vr_corpse_health_enforcer,
		       G->cvarh_vr_knockdown_chance_enforcer,
		       54.0f,
		       41.0f);
		return;
	}
	if (t == qk::ad_CT_MONFREDDIE)
	{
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
		return;
	}
	if (t == qk::ad_CT_MONJUSTICE)
	{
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
		return;
	}
	if (t == qk::ad_CT_MONEEL)
	{
		qc::VR_AD_Mon (self, qk::VR_ADM_MELEE, 18.0f, 0.0f, 4.5f, G->cvarh_vr_corpse_health_eel);
		return;
	}
	if ((t == qk::ad_CT_MONHELLK) || (t == qk::ad_CT_MONDLORD) || (t == qk::ad_CT_MONDGUARDQ))
	{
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
		return;
	}
	if (t == qk::ad_CT_MONKNIGHT)
	{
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
		return;
	}
	if (t == qk::ad_CT_MONOGRE)
	{
		F (54559) = 135.0f;
		F (54562) = 126.0f;
		QCALL (qc::VR_AD_MonKd,
		       2.0f,
		       10.5f,
		       28.5f,
		       7.5f,
		       G->cvarh_vr_corpse_health_ogre,
		       G->cvarh_vr_knockdown_chance_ogre,
		       125.0f,
		       112.0f);
		return;
	}
	if (t == qk::ad_CT_MONDEFLECTOR)
	{
		F (54559) = 75.0f;
		F (54562) = 65.0f;
		QCALL (qc::VR_AD_MonKd,
		       4.0f,
		       -4.0f,
		       29.0f,
		       6.0f,
		       G->cvarh_vr_corpse_health_enforcer,
		       G->cvarh_vr_knockdown_chance_enforcer,
		       64.0f,
		       51.0f);
		return;
	}
	if (t == qk::ad_CT_MONWRAITH)
	{
		qc::VR_AD_Mon (self, 0.0f, -1.0f, 36.0f, 6.0f, 0.0f);
		return;
	}
	if (t == qk::ad_CT_MONOGREFISH)
	{
		qc::VR_AD_Mon (self, qk::VR_ADM_NOHEAD, -8.5f, 29.0f, 7.0f, 0.0f);
		return;
	}
	if ((t == qk::ad_CT_MONLOSTSOUL) || (t == qk::ad_CT_MINIONLOSTSOUL))
	{
		// (its bite: parried)
		qc::VR_AD_Mon (self, qk::VR_ADM_MELEE, 0.0f, 0.0f, 0.0f, 0.0f);
		return;
	}
	if ((t == qk::ad_CT_MONBOIL) || (t == qk::ad_CT_MONJIM) || (t == qk::ad_CT_MONJIMROCKET))
	{
		qc::VR_AD_Mon (self, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
		return;
	}
	if ((t == qk::ad_CT_MONELF) || (t == qk::ad_CT_MONRAINDEER) || (t == qk::ad_CT_MONSANTA) || (t == qk::ad_CT_MONSNOWMAN))
	{
		self.set (&qfields::vr_ad_parried, 1.0f);
		return;
	}
	if (t == qk::ad_CT_MONJUDGE)
	{
		// VR_AD_Mon(VR_ADM_MELEE | VR_ADM_ARMOUR, 4, 63.5, 9, 0);
		qc::VR_AD_Mon (self, 6.0f, 4.0f, 63.5f, 9.0f, 0.0f);
		return;
	}
	if ((t == qk::ad_CT_MONICEGOLEM) || (t == qk::ad_CT_MONICEGOLEMWAVE))
	{
		// VR_AD_Mon(VR_ADM_MELEE | VR_ADM_ARMOUR, 8, 74, 10, 0);
		qc::VR_AD_Mon (self, 6.0f, 8.0f, 74.0f, 10.0f, 0.0f);
		return;
	}
	if (t == qk::ad_CT_MONNOUR)
	{
		qc::VR_AD_Mon (self, 0.0f, 8.0f, 30.0f, 8.0f, 0.0f);
		return;
	}
	if ((t == qk::ad_CT_MONWIZARD) || (t == qk::ad_CT_MINIONWIZARD))
	{
		qc::VR_AD_Mon (self, 0.0f, 7.0f, 25.0f, 6.0f, G->cvarh_vr_corpse_health_scrag);
		return;
	}
	if (t == qk::ad_CT_MONSTEELCLAW)
	{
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
		return;
	}
	if ((t == qk::ad_CT_MONZOMBIE) || (t == qk::ad_CT_MONMUMMY))
	{
		// VR_AD_Mon(VR_ADM_MELEE | VR_ADM_ZOMBIE, 0, 21.5, 5.5, cvarh_vr_corpse_health_zombie);
		qc::VR_AD_Mon (self, 10.0f, 0.0f, 21.5f, 5.5f, G->cvarh_vr_corpse_health_zombie);
		qc::VR_Knockdown_SetupOwn (self, G->cvarh_vr_knockdown_chance_zombie, 173.0f, game::Fn (fnum::ad_zombie_paine13));
		if (self->ad_th_pain == game::Fn (fnum::ad_zombie_pain))
		{
			// (its fall a ragdoll's; not a crucified one's pain)
			self.set (&qfields::ad_th_pain, game::Fn (fnum::VR_AD_ZombiePain));
		}
	}
}

// vr_ad_monsters.qc:478
float VR_AD_PositionalHead (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_PositionalHead);
	if (E (e)->vr_ad_headr <= 0.0f)
	{
		return 0.0f;
	}
	G->xHeadForward = E (e)->vr_ad_headf;
	G->xHeadUp = E (e)->vr_ad_headu;
	G->xHeadRadius = E (e)->vr_ad_headr;
	G->xHeadLeft = E (e)->vr_ad_headl;
	return 1.0f;
}

// vr_ad_monsters.qc:492
Str VR_AD_HeadModel (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_HeadModel);
	if ((E (e)->vr_ad_headr <= 0.0f) || QCPP_SEQ (E (e)->ad_headmdl, qstr::empty) ||
	    (float)((int)E (e)->vr_ad_mon & (int)qk::VR_ADM_NOHEAD))
	{
		return qstr::empty;
	}
	return E (e)->ad_headmdl;
}

// vr_ad_monsters.qc:502
float VR_AD_CorpseParts (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_CorpseParts);
	if (!QI (E (e)->vr_ad_corpseh))
	{
		return 0.0f;
	}
	G->vr_corpse_head = E (e)->ad_headmdl;
	if (QI (QCPP_SNE (E (e)->ad_gib1mdl, qstr::empty)))
	{
		G->vr_corpse_gib1 = E (e)->ad_gib1mdl;
	}
	G->vr_corpse_healthh = E (e)->vr_ad_corpseh;
	return 1.0f;
}

// vr_ad_monsters.qc:519
void VR_AD_Pain (Ent e, Ent attacker, float damage, float xStagger)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_Pain);
	if (!(E (e)->ad_th_pain) || (E (e)->health <= 0.0f))
	{
		return;
	}
	const SelfScope selfScope (e);
	e.set (&qfields::ad_pain_finished, 0.0f);
	QCALLD (E (e)->ad_th_pain, attacker, attacker, damage);
	if (xStagger > 0.0f)
	{
		e.set (&qfields::ad_attack_finished, qbi::max_ (E (e)->ad_attack_finished, G->time + xStagger));
	}
}

// vr_ad_monsters.qc:537
void VR_AD_ZombieDie ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_ZombieDie);
	// (dead, no think; its health -1 gibs nothing)
	qc::ad_monster_death_precheck ();
	game::self ().set (&qfields::ad_inpain, 0.0f);
	game::self ().set (&qfields::solid, qk::SOLID_NOT);
	game::self ().set (&qfields::use, game::Fn (fnum::ad_SUB_Null));
}

// vr_ad_monsters.qc:547
void VR_AD_ZombieKilled (Ent e, Ent by)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_ZombieKilled);
	e.set (&qfields::ad_th_die, game::Fn (fnum::VR_AD_ZombieDie));
	qc::ad_Killed (e, by);
}

// vr_ad_monsters.qc:555
float VR_AD_NeckSnapKilled (Ent e, Ent by)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_NeckSnapKilled);
	if (!QI (qc::VR_AD_Code (e)))
	{
		return 0.0f;
	}
	if (qc::VR_Limb_IsZombie (e) != 0.0f)
	{
		qc::VR_AD_ZombieKilled (e, by);
		return 1.0f;
	}
	qc::ad_Killed (e, by);
	return 1.0f;
}

// vr_ad_monsters.qc:572
float VR_AD_IsRunning (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_IsRunning);
	return qc::VR_AD_Code (e) && E (e)->ad_th_run.bits () && (E (e)->think == E (e)->ad_th_run);
}

// vr_ad_monsters.qc:577
void VR_AD_RunNow (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_RunNow);
	self.set (&qfields::think, self->ad_th_run);
	self.set (&qfields::nextthink, G->time + 0.100000001f);
}

// vr_ad_monsters.qc:594
void VR_AD_KdSave (Ent targ, Ent inflictor)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_KdSave);
	G->vr_ad_inflictor = inflictor;
	if (!QI (E (targ)->vr_knockdown))
	{
		return;
	}
	G->vr_ad_kd_ent = targ;
	G->vr_ad_kd_frame = E (targ)->frame;
	G->vr_ad_kd_think = E (targ)->think;
	G->vr_ad_kd_next = E (targ)->nextthink;
}

// vr_ad_monsters.qc:609
float VR_AD_PainDown (Ent targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_PainDown);
	if ((!E (targ)->vr_knockdown) || (targ != G->vr_ad_kd_ent))
	{
		return 0.0f;
	}
	G->vr_ad_kd_ent = G->world;
	targ.set (&qfields::frame, G->vr_ad_kd_frame);
	targ.set (&qfields::think, G->vr_ad_kd_think);
	targ.set (&qfields::nextthink, G->vr_ad_kd_next);
	if (E (targ)->vr_knockdown == 1.0f)
	{
		qc::VR_Knockdown_Keep (targ, qbi::cvar_hget (G->cvarh_vr_knockdown_hit_time), qstr::hit);
	}
	if ((float)((int)E (targ)->vr_ad_mon & (int)qk::VR_ADM_ZOMBIE) != 0.0f)
	{
		// (a zombie's rule down there too: only one hit of its whole health gibs it)
		QSETF (targ, fld::health, 624949, E (targ)->max_health);
	}
	if (QCPP_SNE (E (targ)->ad_pain_sound, qstr::empty) && (E (targ)->ad_pain_finished < G->time))
	{
		qc::sound (targ, qk::CHAN_VOICE, E (targ)->ad_pain_sound, 1.0f, qk::ATTN_NORM);
		targ.set (&qfields::ad_pain_finished, G->time + 0.600000024f);
	}
	return 1.0f;
}

// vr_ad_monsters.qc:645
void VR_AD_DropChainsaw (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_DropChainsaw);
	if (self->ad_classtype != qk::ad_CT_MONOGRE && self->ad_classtype != qk::ad_CT_MONHOGRE)
	{
		return;
	}
	qc::VR_DropOgreChainsaw (self);
	if (QCPP_SEQ (self->ad_gib1mdl, qstr::progs_w_chainsaw_mdl))
	{
		self.set (&qfields::ad_gib1mdl, G->ad_string_null);
	}
	bi::dprint (bi::sprintf (qstr::adogre_s_drops_its_chainsaw_nl, self->classname.bits ()));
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
	if (self->vr_mg3_infected == 0.0f || !((int)self->flags & (int)qk::FL_MONSTER) || self->vr_corpse != 0.0f)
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
	return 1.0f;
}

void VR_AD_Dying (Ent attacker)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_Dying);
	G->vr_ad_kd_down = 0.0f;
	G->vr_ad_hl_score = 0.0f;
	// its own weapons, a melee monster's (vr_ad_melee.qc; Quoth's too, not set up as ours)
	qc::VR_ADMelee_Drop (game::self ());
	// an ogre's chainsaw
	qc::VR_AD_DropChainsaw (game::self ());
	if (!QI (E (G->self)->vr_ad_mon))
	{
		return;
	}
	G->vr_ad_hl_score = qc::VR_Highlight_Kill (G->self, G->vr_ad_inflictor, attacker, G->vr_ad_melee);
	G->vr_ad_hl_what = G->vr_hl_what;
	qc::VR_Stealth_Died (G->self);
	// its own gun, an armed soldier's (vr_ad_enemyguns.qc)
	qc::VR_ADGun_Drop (game::self ());
	game::self ().set (&qfields::vr_ai_gate, 0.0f);
	qc::VR_Parry_Unsway (G->self);
	qc::VR_Corpse_DieWhole (G->self);
	// (the armed blow beheads it or cuts a limb off; an explosion's pops limbs)
	qc::VR_Decap_Killed (G->self);
	float t0 = E (G->self)->vr_headless;
	float t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = (float)((int)E (G->self)->vr_ad_mon & (int)qk::VR_ADM_ZOMBIE);
	}
	if (t0 && t1)
	{
		// (its own death gibs it)
		game::self ().set (&qfields::ad_th_die, game::Fn (fnum::VR_AD_ZombieDie));
	}
	qc::VR_Shock_Killed (G->self);
	G->vr_ad_kd_down = E (G->self)->vr_knockdown == 1.0f;
	G->vr_ad_kd_model = E (G->self)->modelindex;
	game::self ().set (&qfields::vr_knockdown, 0.0f);
}

// vr_ad_monsters.qc:688
void VR_AD_Died ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_Died);
	if (!QI (E (G->self)->vr_ad_mon))
	{
		return;
	}
	if ((G->vr_ad_kd_down && (G->vr_ad_kd_down != 0.0f) && (E (G->self)->modelindex == G->vr_ad_kd_model)) &&
	    !E (G->self)->ad_gibbed)
	{
		// (its ragdoll stays as it lies)
		qc::VR_Knockdown_FastForwardDeath ();
	}
	G->vr_ad_kd_down = 0.0f;
	qc::VR_Highlight_Killed (G->self, G->vr_ad_hl_score, G->vr_ad_hl_what);
	G->vr_ad_hl_score = 0.0f;
	if (!QI (E (G->self)->ad_gibbed))
	{
		qc::VR_Corpse_Watch (G->self);
		if ((E (G->self)->vr_corpse == 1.0f && E (G->self)->solid == qk::SOLID_NOT_BUT_TOUCHABLE) &&
		    qbi::cvar_hget (G->cvarh_vr_corpse_dying))
		{
			// (its death over already: knocked down, VR_AD_BodySolid made it so)
			qc::VR_Corpse_ArmDying (G->self);
		}
		qc::VR_Gore_Killed (G->self);
	}
}

// vr_ad_monsters.qc:714
void VR_AD_BodySolid (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_BodySolid);
	if (self->vr_ad_mon && !self->ad_gibbed)
	{
		self.set (&qfields::solid, qk::SOLID_NOT_BUT_TOUCHABLE);
		if (self->vr_corpse == 1.0f && qbi::cvar_hget (G->cvarh_vr_corpse_dying))
		{
			// (not solid now: as Quake VR's when its death code makes it so, VR_Corpse_Think2)
			qc::VR_Corpse_ArmDying (self);
		}
	}
}

// vr_ad_monsters.qc:736
float VR_AD_GibsOurs (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_GibsOurs);
	return ((float)((int)E (m)->flags & (int)qk::FL_MONSTER) || E (m)->vr_ad_mon) && qbi::cvar_hget (G->cvarh_vr_grab_gibs);
}

// vr_ad_monsters.qc:743
float VR_AD_FleshGibs (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_FleshGibs);
	return ((E (m)->ad_gibtype == qk::ad_GIBTYPE_BLOOD) || (E (m)->ad_gibtype == qk::ad_GIBTYPE_POISON)) &&
	       (E (m)->ad_classtype != qk::ad_CT_MONFLOYD) && (E (m)->ad_classtype != qk::ad_CT_MONSNOWMAN);
}

// vr_ad_monsters.qc:749
void VR_AD_Gibbed (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_Gibbed);
	// (his super nailgun, whoever's gibs: vr_ad_enemyguns.qc)
	qc::VR_ADGun_FreddieGibbed (self);
	if (!qc::VR_AD_GibsOurs (self) || !qc::VR_AD_FleshGibs (self))
	{
		return;
	}
	bi::dprint (bi::sprintf (qstr::gibbed_s_ad_s_nl, self->classname.bits ()));
	qc::VR_Gore_Gibbed (self);
	qc::VR_SmallGib_Gibbed (self, self->health);
	qc::VR_Limb_GibAll (self, self->health);
}

// vr_ad_monsters.qc:762
void VR_AD_GibThrown (Ent self, Ent g_, float xNo)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_GibThrown);
	if (!qc::VR_AD_GibsOurs (self) || (E (g_)->ad_gib1dmg > 0.0f) || !qc::VR_AD_FleshGibs (self))
	{
		return;
	}
	if ((xNo >= 11.0f) &&
	    (QCPP_SEQ (bi::substring (E (g_)->mdl, 0.0f, 8.0f).id (), qstr::progs_w) ||
	     ((xNo <= 13.0f) && ((E (g_)->weapon >= qk::ad_GIB_IMPACT_STONE) || QCPP_SNE (E (g_)->noise, qstr::empty)))))
	{
		// (a weapon or armour: its own impact sound, AD's)
		return;
	}
	if (xNo < 10.0f && !qc::VR_Limb_GibsWanted (self))
	{
		// (its limbs instead of the meat gibs: vr_gib_limbs 2, as ThrowGib)
		bi::setmodel (g_, qstr::empty);
		g_.set (&qfields::think, game::Fn (fnum::SUB_Remove));
		g_.set (&qfields::nextthink, G->time);
		return;
	}
	float head = xNo == 25.0f;
	if (head && self->vr_headless)
	{
		// (its head cut off already: vr_decap.qc threw it)
		bi::setmodel (g_, qstr::empty);
		g_.set (&qfields::think, game::Fn (fnum::SUB_Remove));
		g_.set (&qfields::nextthink, G->time);
		return;
	}
	g_.set (&qfields::flags, 0.0f);
	// (AD's floor checks and particles: its think, no longer run)
	g_.set (&qfields::ad_gibpartstyle, 0.0f);
	// (monsters seeing it are alerted: vr_stealth.qc)
	g_.set (&qfields::stl_notice, qk::STL_NOTICE_BODY);
	if (head != 0.0f)
	{
		g_.set (&qfields::classname, self->classname);
		g_.set (&qfields::gorging, 1.0f);
		g_.set (&qfields::view_ofs, glm::vec3 (0.0f, 0.0f, 8.0f));
		g_.set (&qfields::think, game::Fn (fnum::HeadThink));
		g_.set (&qfields::nextthink, G->time + 1.5f);
		qc::VR_MakeGibGrabbable (g_);
		qc::VR_Gib_MakeDestroyable (g_, 1.5f);
		// (its share of its ragdoll's mass, as a head cut off; no rig: its hull's)
		qc::VR_Limb_SetMass (g_, self, -1.0f);
		// (VR_MakeGibGrabbable: they lie about longer, to be played with)
	}
	else
	{
		g_.set (&qfields::think, game::Fn (fnum::SUB_Remove));
		qc::VR_MakeGibGrabbable (g_);
		qc::VR_Gib_MakeDestroyable (g_, 1.0f);
		// (it carries this monster's small gib and brain counts: vr_smallgibs.qc)
	}
	qc::VR_SmallGib_CarryMults (self, g_);
	// (it may stick to a ceiling or a wall: vr_gore_stick)
	qc::VR_Gore_WatchFling (g_);
}

// vr_ad_monsters.qc:818
Str VR_AD_DispenserModel (float choice)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_DispenserModel);
	if (choice == 200.0f)
	{
		return qstr::progs_mon_dknight_mdl;
	}
	if (choice == 201.0f)
	{
		return qstr::progs_mon_zombiek_mdl;
	}
	if (choice == 202.0f)
	{
		return qstr::progs_mon_dcrossbow_mdl;
	}
	if (choice == 203.0f)
	{
		return qstr::progs_mon_hogre_mdl;
	}
	if (choice == 204.0f)
	{
		return qstr::progs_mon_spiderg_mdl;
	}
	if (choice == 205.0f)
	{
		return qstr::progs_mon_dguard_mdl;
	}
	if (choice == 206.0f)
	{
		return qstr::progs_mon_skullwiz_mdl;
	}
	if (choice == 207.0f)
	{
		return qstr::progs_mon_lostsoul_mdl;
	}
	if (choice == 208.0f)
	{
		return qstr::progs_mon_hogremac_mdl;
	}
	if (choice == 209.0f)
	{
		return qstr::progs_mon_boil_mdl;
	}
	if (choice == 210.0f)
	{
		return qstr::progs_mon_gaunt_mdl;
	}
	if (choice == 211.0f)
	{
		return qstr::progs_mon_soldier_mdl;
	}
	if (choice == 212.0f)
	{
		return qstr::progs_mon_enforcer_mdl;
	}
	if (choice == 213.0f)
	{
		return qstr::progs_mon_hogreham_mdl;
	}
	if (choice == 214.0f)
	{
		return qstr::progs_mon_gargoyle_mdl;
	}
	if (choice == 215.0f)
	{
		return qstr::progs_mon_minotaur_mdl;
	}
	if (choice == 216.0f)
	{
		return qstr::progs_mon_dfury_mdl;
	}
	if (choice == 217.0f)
	{
		return qstr::progs_mon_enforcer_mdl;
	}
	if (choice == 218.0f)
	{
		return qstr::progs_mon_jim_mdl;
	}
	if (choice == 219.0f)
	{
		return qstr::progs_mon_swampling_mdl;
	}
	if (choice == 220.0f)
	{
		return qstr::progs_mon_centurion_mdl;
	}
	if (choice == 221.0f)
	{
		return qstr::progs_mon_voreling_mdl;
	}
	if (choice == 222.0f)
	{
		return qstr::progs_mon_golem_mdl;
	}
	if (choice == 223.0f)
	{
		return qstr::progs_mon_soldier_mdl;
	}
	if (choice == 224.0f)
	{
		return qstr::progs_mon_wraith_mdl;
	}
	if (choice == 225.0f)
	{
		return qstr::progs_mon_dsergeant_mdl;
	}
	if (choice == 226.0f)
	{
		return qstr::progs_mon_drole_mdl;
	}
	if (choice == 227.0f)
	{
		return qstr::progs_mon_soldier_mdl;
	}
	if (choice == 228.0f)
	{
		return qstr::progs_mon_bossboglord_mdl;
	}
	if (choice == 229.0f)
	{
		return qstr::progs_mon_scorpion_mdl;
	}
	if (choice == 230.0f)
	{
		return qstr::progs_mon_seeker_mdl;
	}
	if (choice == 231.0f)
	{
		return qstr::progs_mon_justice_mdl;
	}
	if (choice == 232.0f)
	{
		return qstr::progs_mon_pyro_mdl;
	}
	if (choice == 233.0f)
	{
		return qstr::progs_mon_eel_mdl;
	}
	if (choice == 234.0f)
	{
		return qstr::progs_mon_freddie_mdl;
	}
	if (choice == 235.0f)
	{
		return qstr::progs_mon_fumigator_mdl;
	}
	if (choice == 236.0f)
	{
		return qstr::progs_mon_ogrefish_mdl;
	}
	if (choice == 237.0f)
	{
		return qstr::progs_mon_bossnour_mdl;
	}
	if (choice == 238.0f)
	{
		return qstr::progs_mon_zombie_mdl;
	}
	if (choice == 239.0f)
	{
		return qstr::progs_mon_bossicegolem_mdl;
	}
	if (choice == 241.0f)
	{
		return qstr::progs_mon_steelclaw_mdl;
	}
	if (choice == 242.0f)
	{
		return qstr::progs_mon_judge_mdl;
	}
	if (choice == 245.0f)
	{
		return qstr::progs_mon_wizard_mdl;
	}
	if (choice == 250.0f)
	{
		return qstr::progs_mon_hknight_mdl;
	}
	if (choice == 251.0f)
	{
		return qstr::progs_mon_bossboglord_mdl;
	}
	if (choice == 252.0f)
	{
		return qstr::progs_mon_gaunt_mdl;
	}
	if (choice == 253.0f)
	{
		return qstr::progs_mon_ogre_mdl;
	}
	if (choice == 254.0f)
	{
		return qstr::progs_mon_floyd_mdl;
	}
	if (choice == 255.0f)
	{
		return qstr::progs_mon_deflector_mdl;
	}
	if (choice == 256.0f)
	{
		return qstr::progs_mon_dprince_mdl;
	}
	if (choice == 257.0f)
	{
		return qstr::progs_mon_bossnour_mdl;
	}
	if (choice == 258.0f)
	{
		return qstr::progs_mon_dguardq_mdl;
	}
	if (choice == 259.0f)
	{
		return qstr::progs_mon_dlord_mdl;
	}
	if (choice == 260.0f)
	{
		return qstr::progs_mon_sentinel_mdl;
	}
	if (choice == 261.0f)
	{
		return qstr::progs_mon_knight_mdl;
	}
	if (choice == 300.0f)
	{
		return qstr::progs_artifact_tome_mdl;
	}
	if (choice == 301.0f)
	{
		return qstr::progs_artifact_sharp_mdl;
	}
	if (choice == 302.0f)
	{
		return qstr::progs_artifact_piercer_mdl;
	}
	if (choice == 303.0f)
	{
		return qstr::progs_artifact_airtank_mdl;
	}
	if (choice == 304.0f)
	{
		return qstr::progs_artifact_lavashield_mdl;
	}
	if (choice == 305.0f)
	{
		return qstr::progs_artifact_blastbelt_mdl;
	}
	if (choice == 306.0f)
	{
		return qstr::progs_artifact_jumpboots_mdl;
	}
	if (choice == 307.0f)
	{
		return qstr::progs_health_5_mdl;
	}
	if (choice == 308.0f)
	{
		return qstr::progs_health_5_mdl;
	}
	if (choice == 309.0f)
	{
		return qstr::progs_g_shadaxe_mdl;
	}
	if (choice == 310.0f)
	{
		return qstr::progs_g_shot3_mdl;
	}
	if (choice == 311.0f)
	{
		return qstr::progs_g_plasma_mdl;
	}
	if (choice == 320.0f)
	{
		return qstr::progs_w_backpack_mdl;
	}
	if (choice == 321.0f)
	{
		return qstr::progs_w_backpack_mdl;
	}
	if (choice == 322.0f)
	{
		return qstr::progs_w_backpack_mdl;
	}
	if (choice == 323.0f)
	{
		return qstr::progs_w_backpack_mdl;
	}
	if (choice == 324.0f)
	{
		return qstr::progs_w_backpack_mdl;
	}
	if (choice == 312.0f)
	{
		return qstr::progs_mon_soldier_mdl;
	}
	if (choice == 313.0f)
	{
		return qstr::progs_mon_soldier_mdl;
	}
	if (choice == 314.0f)
	{
		return qstr::progs_mon_soldier_mdl;
	}
	if (choice == 315.0f)
	{
		return qstr::progs_mon_enforcer_mdl;
	}
	if (choice == 317.0f)
	{
		return qstr::progs_mon_centurion_mdl;
	}
	if (choice == 318.0f)
	{
		return qstr::progs_mon_pyro_mdl;
	}
	if (choice == 319.0f)
	{
		return qstr::progs_mon_fumigator_mdl;
	}
	if (choice == 325.0f)
	{
		return qstr::progs_w_dcrossbow_mdl;
	}
	if (choice == 340.0f)
	{
		return qstr::progs_w_dfurysword1_mdl;
	}
	if (choice == 341.0f)
	{
		return qstr::progs_w_dknightsword_mdl;
	}
	if (choice == 342.0f)
	{
		return qstr::progs_w_zombiesword_mdl;
	}
	if (choice == 343.0f)
	{
		return qstr::progs_w_dguardsword_mdl;
	}
	if (choice == 344.0f)
	{
		return qstr::progs_w_ogreham_mdl;
	}
	if (choice == 345.0f)
	{
		return qstr::progs_w_ogremac_mdl;
	}
	if (choice == 346.0f)
	{
		return qstr::progs_w_blueflail_mdl;
	}
	return qstr::empty;
}

// vr_ad_monsters.qc:910
float VR_AD_DispenserSpawn (float choice)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_DispenserSpawn);
	bool t1 = choice >= 400.0f;
	if ((choice < 200.0f) || t1)
	{
		return 0.0f;
	}
	if (!qbi::cvar_hget (G->cvarh_vr_ad_mounted) || (!qc::AD_Rules () && !qbi::cvar_hget (G->cvarh_vr_ad_everywhere)))
	{
		bi::remove (G->self);
		return 1.0f;
	}
	// (only in an AD map: QVR_AD_SPAWN_MAP)
	if (!qc::AD_Rules () &&
	    ((choice == 320.0f) || (choice == 321.0f) || (choice == 322.0f) || (choice == 323.0f) || (choice == 324.0f)))
	{
		bi::remove (G->self);
		return 1.0f;
	}
	if (!QI (qc::AD_Rules ()))
	{
		qc::VR_AD_WorldOnDemand ();
	}
	if (choice == 200.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_dknight);
		qc::ad_monster_dknight ();
		return 1.0f;
	}
	if (choice == 201.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_zombiek);
		qc::ad_monster_zombiek ();
		return 1.0f;
	}
	if (choice == 202.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_dcrossbow);
		qc::ad_monster_dcrossbow ();
		return 1.0f;
	}
	if (choice == 203.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_hogre);
		qc::ad_monster_hogre ();
		return 1.0f;
	}
	if (choice == 204.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_spider);
		qc::ad_monster_spider ();
		return 1.0f;
	}
	if (choice == 205.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_dguard);
		qc::ad_monster_dguard ();
		return 1.0f;
	}
	if (choice == 206.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_skullwiz);
		qc::ad_monster_skullwiz ();
		return 1.0f;
	}
	if (choice == 207.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_lostsoul);
		qc::ad_monster_lostsoul ();
		return 1.0f;
	}
	if (choice == 208.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_hogremac);
		qc::ad_monster_hogremac ();
		return 1.0f;
	}
	if (choice == 209.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_boil);
		qc::ad_monster_boil ();
		return 1.0f;
	}
	if (choice == 210.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_gaunt);
		qc::ad_monster_gaunt ();
		return 1.0f;
	}
	if (choice == 211.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_army_rocket);
		qc::ad_monster_army_rocket ();
		return 1.0f;
	}
	if (choice == 212.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_defender);
		qc::ad_monster_defender ();
		return 1.0f;
	}
	if (choice == 213.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_hogreham);
		qc::ad_monster_hogreham ();
		return 1.0f;
	}
	if (choice == 214.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_gargoyle);
		qc::ad_monster_gargoyle ();
		return 1.0f;
	}
	if (choice == 215.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_minotaur);
		qc::ad_monster_minotaur ();
		return 1.0f;
	}
	if (choice == 216.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_dfury);
		qc::ad_monster_dfury ();
		return 1.0f;
	}
	if (choice == 217.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_eliminator);
		qc::ad_monster_eliminator ();
		return 1.0f;
	}
	if (choice == 218.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_jim);
		qc::ad_monster_jim ();
		return 1.0f;
	}
	if (choice == 219.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_swampling);
		qc::ad_monster_swampling ();
		return 1.0f;
	}
	if (choice == 220.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_centurion);
		qc::ad_monster_centurion ();
		return 1.0f;
	}
	if (choice == 221.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_voreling);
		qc::ad_monster_voreling ();
		return 1.0f;
	}
	if (choice == 222.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_golem);
		qc::ad_monster_golem ();
		return 1.0f;
	}
	if (choice == 223.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_army_plasma);
		qc::ad_monster_army_plasma ();
		return 1.0f;
	}
	if (choice == 224.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_wraith);
		qc::ad_monster_wraith ();
		return 1.0f;
	}
	if (choice == 225.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_dsergeant);
		qc::ad_monster_dsergeant ();
		return 1.0f;
	}
	if (choice == 226.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_drole);
		qc::ad_monster_drole ();
		return 1.0f;
	}
	if (choice == 227.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_army_grenade);
		qc::ad_monster_army_grenade ();
		return 1.0f;
	}
	if (choice == 228.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_boglord);
		qc::ad_monster_boglord ();
		return 1.0f;
	}
	if (choice == 229.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_scorpion);
		qc::ad_monster_scorpion ();
		return 1.0f;
	}
	if (choice == 230.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_seeker);
		qc::ad_monster_seeker ();
		return 1.0f;
	}
	if (choice == 231.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_justice);
		qc::ad_monster_justice ();
		return 1.0f;
	}
	if (choice == 232.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_pyro);
		qc::ad_monster_pyro ();
		return 1.0f;
	}
	if (choice == 233.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_eel);
		qc::ad_monster_eel ();
		return 1.0f;
	}
	if (choice == 234.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_freddie);
		qc::ad_monster_freddie ();
		return 1.0f;
	}
	if (choice == 235.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_fumigator);
		qc::ad_monster_fumigator ();
		return 1.0f;
	}
	if (choice == 236.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_ogre_fishing);
		qc::ad_monster_ogre_fishing ();
		return 1.0f;
	}
	if (choice == 237.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_nour);
		qc::ad_monster_nour ();
		return 1.0f;
	}
	if (choice == 238.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_mummy);
		qc::ad_monster_mummy ();
		return 1.0f;
	}
	if (choice == 239.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_icegolem);
		qc::ad_monster_icegolem (game::self ());
		return 1.0f;
	}
	if (choice == 241.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_steelclaw);
		qc::ad_monster_steelclaw ();
		return 1.0f;
	}
	if (choice == 242.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_judicator);
		qc::ad_monster_judicator (game::self ());
		return 1.0f;
	}
	if (choice == 245.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_wizard);
		qc::ad_monster_wizard ();
		return 1.0f;
	}
	if (choice == 250.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_hell_knight);
		qc::ad_monster_hell_knight ();
		return 1.0f;
	}
	if (choice == 251.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_gug);
		qc::ad_monster_gug ();
		return 1.0f;
	}
	if (choice == 252.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_polyp);
		qc::ad_monster_polyp ();
		return 1.0f;
	}
	if (choice == 253.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_ogre_flak);
		qc::ad_monster_ogre_flak ();
		return 1.0f;
	}
	if (choice == 254.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_floyd);
		qc::ad_monster_floyd ();
		return 1.0f;
	}
	if (choice == 255.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_deflector);
		qc::ad_monster_deflector ();
		return 1.0f;
	}
	if (choice == 256.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_dprince);
		qc::ad_monster_dprince ();
		return 1.0f;
	}
	if (choice == 257.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_vermis);
		qc::ad_monster_vermis ();
		return 1.0f;
	}
	if (choice == 258.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_death_guard);
		qc::ad_monster_death_guard ();
		return 1.0f;
	}
	if (choice == 259.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_death_lord);
		qc::ad_monster_death_lord ();
		return 1.0f;
	}
	if (choice == 260.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_sentinel);
		qc::ad_monster_sentinel ();
		return 1.0f;
	}
	if (choice == 261.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_knight);
		qc::ad_monster_knight ();
		return 1.0f;
	}
	if (choice == 300.0f)
	{
		game::self ().set (&qfields::classname, qstr::item_artifact_tomeofpower);
		qc::ad_item_artifact_tomeofpower ();
		return 1.0f;
	}
	if (choice == 301.0f)
	{
		game::self ().set (&qfields::classname, qstr::item_artifact_sharp_shooter);
		qc::ad_item_artifact_sharp_shooter ();
		return 1.0f;
	}
	if (choice == 302.0f)
	{
		game::self ().set (&qfields::classname, qstr::item_artifact_nail_piercer);
		qc::ad_item_artifact_nail_piercer ();
		return 1.0f;
	}
	if (choice == 303.0f)
	{
		game::self ().set (&qfields::classname, qstr::item_artifact_airtank);
		qc::ad_item_artifact_airtank ();
		return 1.0f;
	}
	if (choice == 304.0f)
	{
		game::self ().set (&qfields::classname, qstr::item_artifact_lavashield);
		qc::ad_item_artifact_lavashield ();
		return 1.0f;
	}
	if (choice == 305.0f)
	{
		game::self ().set (&qfields::classname, qstr::item_artifact_blastbelt);
		qc::ad_item_artifact_blastbelt ();
		return 1.0f;
	}
	if (choice == 306.0f)
	{
		game::self ().set (&qfields::classname, qstr::item_artifact_jumpboots);
		qc::ad_item_artifact_jumpboots ();
		return 1.0f;
	}
	if (choice == 307.0f)
	{
		game::self ().set (&qfields::classname, qstr::item_healthvial);
		qc::item_healthvial (game::self ());
		return 1.0f;
	}
	if (choice == 308.0f)
	{
		game::self ().set (&qfields::classname, qstr::item_healthgem);
		qc::item_healthgem (game::self ());
		return 1.0f;
	}
	if (choice == 309.0f)
	{
		qc::AD_UpgradeProp (game::self (), WID_AXE);
		return 1.0f;
	}
	if (choice == 310.0f)
	{
		qc::AD_UpgradeProp (game::self (), WID_SUPER_SHOTGUN);
		return 1.0f;
	}
	if (choice == 311.0f)
	{
		qc::AD_UpgradeProp (game::self (), WID_LIGHTNING);
		return 1.0f;
	}
	if (choice == 320.0f)
	{
		game::self ().set (&qfields::classname, qstr::item_backpack);
		game::self ().set (&qfields::spawnflags, 15.0f);
		qc::ad_item_backpack (game::self ());
		return 1.0f;
	}
	if (choice == 321.0f)
	{
		game::self ().set (&qfields::classname, qstr::item_backpack_armour);
		game::self ().set (&qfields::spawnflags, 0.0f);
		qc::ad_item_backpack_armour (game::self ());
		return 1.0f;
	}
	if (choice == 322.0f)
	{
		game::self ().set (&qfields::classname, qstr::item_backpack_armour);
		game::self ().set (&qfields::spawnflags, 1.0f);
		qc::ad_item_backpack_armour (game::self ());
		return 1.0f;
	}
	if (choice == 323.0f)
	{
		game::self ().set (&qfields::classname, qstr::item_backpack_armour);
		game::self ().set (&qfields::spawnflags, 2.0f);
		qc::ad_item_backpack_armour (game::self ());
		return 1.0f;
	}
	if (choice == 324.0f)
	{
		game::self ().set (&qfields::classname, qstr::item_backpack_armour);
		game::self ().set (&qfields::spawnflags, 4.0f);
		qc::ad_item_backpack_armour (game::self ());
		return 1.0f;
	}
	if (choice == 312.0f)
	{
		game::self ().set (&qfields::classname, qstr::func_weapon_grabbable);
		game::self ().set (&qfields::weapon, 20.0f);
		qc::func_weapon_grabbable (game::self ());
		return 1.0f;
	}
	if (choice == 313.0f)
	{
		game::self ().set (&qfields::classname, qstr::func_weapon_grabbable);
		game::self ().set (&qfields::weapon, 21.0f);
		qc::func_weapon_grabbable (game::self ());
		return 1.0f;
	}
	if (choice == 314.0f)
	{
		game::self ().set (&qfields::classname, qstr::func_weapon_grabbable);
		game::self ().set (&qfields::weapon, 22.0f);
		qc::func_weapon_grabbable (game::self ());
		return 1.0f;
	}
	if (choice == 315.0f)
	{
		game::self ().set (&qfields::classname, qstr::func_weapon_grabbable);
		game::self ().set (&qfields::weapon, 23.0f);
		qc::func_weapon_grabbable (game::self ());
		return 1.0f;
	}
	if (choice == 317.0f)
	{
		game::self ().set (&qfields::classname, qstr::func_weapon_grabbable);
		game::self ().set (&qfields::weapon, 25.0f);
		qc::func_weapon_grabbable (game::self ());
		return 1.0f;
	}
	if (choice == 318.0f)
	{
		game::self ().set (&qfields::classname, qstr::func_weapon_grabbable);
		game::self ().set (&qfields::weapon, 26.0f);
		qc::func_weapon_grabbable (game::self ());
		return 1.0f;
	}
	if (choice == 319.0f)
	{
		game::self ().set (&qfields::classname, qstr::func_weapon_grabbable);
		game::self ().set (&qfields::weapon, 27.0f);
		qc::func_weapon_grabbable (game::self ());
		return 1.0f;
	}
	if (choice == 325.0f)
	{
		game::self ().set (&qfields::classname, qstr::func_weapon_grabbable);
		game::self ().set (&qfields::weapon, 28.0f);
		qc::func_weapon_grabbable (game::self ());
		return 1.0f;
	}
	if (choice == 340.0f)
	{
		game::self ().set (&qfields::classname, qstr::func_weapon_grabbable);
		game::self ().set (&qfields::weapon, 13.0f);
		game::self ().set (&qfields::weaponflags, 256.0f);
		qc::func_weapon_grabbable (game::self ());
		return 1.0f;
	}
	if (choice == 341.0f)
	{
		game::self ().set (&qfields::classname, qstr::func_weapon_grabbable);
		game::self ().set (&qfields::weapon, 13.0f);
		game::self ().set (&qfields::weaponflags, 512.0f);
		qc::func_weapon_grabbable (game::self ());
		return 1.0f;
	}
	if (choice == 342.0f)
	{
		game::self ().set (&qfields::classname, qstr::func_weapon_grabbable);
		game::self ().set (&qfields::weapon, 13.0f);
		game::self ().set (&qfields::weaponflags, 768.0f);
		qc::func_weapon_grabbable (game::self ());
		return 1.0f;
	}
	if (choice == 343.0f)
	{
		game::self ().set (&qfields::classname, qstr::func_weapon_grabbable);
		game::self ().set (&qfields::weapon, 13.0f);
		game::self ().set (&qfields::weaponflags, 1024.0f);
		qc::func_weapon_grabbable (game::self ());
		return 1.0f;
	}
	if (choice == 344.0f)
	{
		game::self ().set (&qfields::classname, qstr::func_weapon_grabbable);
		game::self ().set (&qfields::weapon, 13.0f);
		game::self ().set (&qfields::weaponflags, 1280.0f);
		qc::func_weapon_grabbable (game::self ());
		return 1.0f;
	}
	if (choice == 345.0f)
	{
		game::self ().set (&qfields::classname, qstr::func_weapon_grabbable);
		game::self ().set (&qfields::weapon, 13.0f);
		game::self ().set (&qfields::weaponflags, 1536.0f);
		qc::func_weapon_grabbable (game::self ());
		return 1.0f;
	}
	if (choice == 346.0f)
	{
		game::self ().set (&qfields::classname, qstr::func_weapon_grabbable);
		game::self ().set (&qfields::weapon, 13.0f);
		game::self ().set (&qfields::weaponflags, 2816.0f);
		qc::func_weapon_grabbable (game::self ());
		return 1.0f;
	}
	bi::dprint (bi::sprintf (qstr::admon_no_ad_monster_g_nl, choice));
	bi::remove (G->self);
	return 1.0f;
}

// vr_ad_monsters.qc:1030
void VR_AD_DispenserBossPrepare (Ent self, float choice)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_DispenserBossPrepare);
	if (((choice == 239.0f) || (choice == 242.0f)) && QCPP_SEQ (self->targetname, qstr::empty))
	{
		self.set (&qfields::targetname, qstr::vr_test_boss);
	}
}

// vr_ad_monsters.qc:1038
void VR_AD_DispenserBossWake ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_DispenserBossWake);
	if (QCPP_SNE (E (G->self)->targetname, qstr::vr_test_boss) || !(E (G->self)->use))
	{
		return;
	}
	int was = G->activator.ofs ();
	if (QI (QCPP_SNE (E (G->activator)->classname, qstr::player)))
	{
		G->activator = Ent (bi::find (G->world, fld::classname, qstr::player).ofs ());
	}
	float t = E (G->self)->ad_classtype;
	QCALLD (E (G->self)->use);
	if ((t == qk::ad_CT_MONICEGOLEM) && (E (G->self)->use == game::Fn (fnum::ad_iceg_wake1)))
	{
		// (its statue set up: now it breaks free)
		QCALLD (E (G->self)->use);
	}
	G->activator = Ent (was);
	bi::dprint (bi::sprintf (qstr::admon_s_woken_a_scripted_boss,
	                         E (G->self)->classname.bits (),
	                         E (G->self)->health,
	                         E (G->self)->solid));
}

// vr_ad_monsters.qc:1063
void VR_AD_LiveBossStart ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_LiveBossStart);
	int t1 = E (G->self)->use.num ();
	if (QCPP_SNE (E (G->self)->targetname, qstr::empty) || QF (t1) || (E (G->self)->health <= 0.0f))
	{
		return;
	}
	if (E (G->self)->ad_classtype == qk::ad_CT_MONJUDGE)
	{
		game::self ().set (&qfields::targetname, qstr::vr_test_boss);
		qc::ad_monster_judicator (game::self ());
	}
	else if (E (G->self)->ad_classtype == qk::ad_CT_MONICEGOLEM)
	{
		game::self ().set (&qfields::targetname, qstr::vr_test_boss);
		qc::ad_monster_icegolem (game::self ());
	}
	else
	{
		return;
	}
	qc::VR_AD_DispenserBossWake ();
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
