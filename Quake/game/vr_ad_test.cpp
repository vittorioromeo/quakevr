// vr_ad_test.cpp -- the game code of QuakeC's vr_ad_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr_ad.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_client.h"
#include "decls/ad_items.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/dwell.h"
#include "decls/items.h"
#include "decls/orig_mon_hknight.h"
#include "decls/vr.h"
#include "decls/vr_carry.h"
#include "decls/vr_util.h"
#include "decls/weapons.h"
#include "gview/vr_ad_test.h"
#include "game_fields.h"
#include "game_ent.h"

#ifdef QVR_TESTS

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int classname = 28;
constexpr int ad_moditems = 3188;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int AD_TestSpawn = 19532;
constexpr int AD_TestTouch = 19533;
constexpr int AD_TestPelletPain = 19534;
constexpr int AD_TestPelletReport = 19535;
constexpr int AD_MenuAmmoReport = 19536;
constexpr int AD_HealthItemsTest = 19537;
constexpr int AD_BuiltinsCheck = 19538;
constexpr int AD_BuiltinsCheckF = 19539;
constexpr int AD_BuiltinsSurface = 19540;
constexpr int AD_BuiltinsShift = 19541;
constexpr int AD_BuiltinsTest = 19542;
constexpr int AD_RulesTest = 19543;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a {55407}; // "a"
constexpr game::StrImm a_plain_monster_army_armed {70526}; // "a plain monster_army armed"
constexpr game::StrImm a_plain_monster_hell_knight_armed {70527}; // "a plain monster_hell_knight armed"
constexpr game::StrImm ab {58840}; // "ab"
constexpr game::StrImm abc {55054}; // "abc"
constexpr game::StrImm abd {70482}; // "abd"
constexpr game::StrImm ad_s_artifact_g_respawn_g {70563}; // " AD's artifact %g respawn %g\n"
constexpr game::StrImm ad_s_g_ours_g_nl {70554}; // " AD's %g ours %g\n"
constexpr game::StrImm ad_s_point_knight_spawnflags_8192 {70528}; // "AD's point knight (spawnflags 8192) skipped"
constexpr game::StrImm ad_s_rocket_soldier_monster_army {70529}; // "AD's rocket soldier (monster_army_rocket) armed as vr_agr..."
constexpr game::StrImm ad_test_pyro {70546}; // "ad_test_pyro"
constexpr game::StrImm adbuiltins_d_passed_d_failed_nl {70516}; // "adbuiltins: %d passed, %d failed\n"
constexpr game::StrImm adbuiltins_s_s_s_nl {70461}; // "adbuiltins: %s %s: %s\n"
constexpr game::StrImm adgreensky {70517}; // "adgreensky"
constexpr game::StrImm adhealth_ad_s_own_vial_health {70459}; // "adhealth: AD's own vial: health %g (+%g)\n"
constexpr game::StrImm adhealth_after_attack_and_jump_clip {70453}; // "adhealth: after attack and jump: clip %g -> %g (fired %g)..."
constexpr game::StrImm adhealth_cap_cleared_g_health_g {70452}; // "adhealth: cap cleared %g health %g\n"
constexpr game::StrImm adhealth_cap_now_g_quake_vr {70454}; // "adhealth: cap now %g (Quake VR's %g)\n"
constexpr game::StrImm adhealth_s_drawn_x_g_model {70457}; // "adhealth: %s drawn x%g (model_scale %v), box %v\n"
constexpr game::StrImm adhealth_s_grabbable_g_eligible_g {70458}; // "adhealth: %s grabbable %g eligible %g held %g -> health %..."
constexpr game::StrImm adhealth_shotgun_clip_g_at_height {70460}; // "adhealth: shotgun clip %g at height %g\n"
constexpr game::StrImm adhits_ammo_update_wid_g_g {70530}; // "adhits: ammo update wid %g -> %g model %s -> %s\n"
constexpr game::StrImm adhits_off_hand_wid_g_model {70531}; // "adhits: off hand wid %g model %s -> %s\n"
constexpr game::StrImm adhits_source_v_target_v_dir {70523}; // "adhits: source %v target %v dir %v trace %g %s solid %g f..."
constexpr game::StrImm adhits_wid_g_distance_g_damage {70449}; // "adhits: wid %g distance %g damage %g model %s\n"
constexpr game::StrImm admenu_ammo_kind_g_big_g {70450}; // "admenu-ammo: kind %g big %g model %s count %g rigid %g\n"
constexpr game::StrImm admenu_box_bounds_v_v_origin {70451}; // "admenu-box: bounds %v..%v origin %v\n"
constexpr game::StrImm admenu_hands_main_g_off_g {70522}; // "admenu-hands: main %g off %g %s %s\n"
constexpr game::StrImm admenu_map_g_mounted_g_ammo {70519}; // "admenu: map %g mounted %g ammo %g resistance %g upgrades ..."
constexpr game::StrImm admenu_rules_resist_g_importeddamage_g {70521}; // "admenu-rules: resist %g importedDamage %g upgrade %g\n"
constexpr game::StrImm admenu_speed_player_g_enemy_g {70520}; // "admenu-speed: player %g enemy %g\n"
constexpr game::StrImm adrepl {70524}; // "adrepl"
constexpr game::StrImm adrules_artifacts_moditems_g_hud_g {70537}; // "adrules: artifacts moditems %g hud %g time %g quad %g sha..."
constexpr game::StrImm adrules_bled_health_g_was_g {70552}; // "adrules: bled health %g (was %g); bleeding %g hud %g\n"
constexpr game::StrImm adrules_bleeding_g_health_g_g {70551}; // "adrules: bleeding %g health %g -> %g, %g to come back\n"
constexpr game::StrImm adrules_burning_g_ad_g_for {70547}; // "adrules: burning %g ad %g for %.1f s; ad counters %g %g\n"
constexpr game::StrImm adrules_burnt_g_health_lost_burning {70548}; // "adrules: burnt %g health lost; burning %g hud %g\n"
constexpr game::StrImm adrules_custom_key_g_name_s {70544}; // "adrules: custom key %g name %s hud %g keys %g\n"
constexpr game::StrImm adrules_effects_sharp_v_v_belt {70538}; // "adrules: effects sharp %v %v belt health %g armour %g pus..."
constexpr game::StrImm adrules_evil_g_on_g_cvar {70555}; // "adrules: evil %g on %g cvar %g skill %g adskill %g"
constexpr game::StrImm adrules_eyes_view_ofs_v_head {70565}; // "adrules: eyes view_ofs %v head %v crouched %g box %v..%v\n"
constexpr game::StrImm adrules_ladders_0_nl {70558}; // "adrules: ladders 0\n"
constexpr game::StrImm adrules_ladders_g_first_v_v {70559}; // "adrules: ladders %g first %v..%v climbable %g solid %g\n"
constexpr game::StrImm adrules_pierced_grunts_g_g_nl {70542}; // "adrules: pierced grunts %g %g\n"
constexpr game::StrImm adrules_piercer_g_grunts_g_g {70541}; // "adrules: piercer %g grunts %g %g fired\n"
constexpr game::StrImm adrules_player_at_v_onground_g {70564}; // "adrules: player at %v onground %g velocity %v hands %v %v\n"
constexpr game::StrImm adrules_poison_g_health_lost_poisoned {70550}; // "adrules: poison %g health lost; poisoned %g hud %g\n"
constexpr game::StrImm adrules_poisoned_g_for_g_nl {70549}; // "adrules: poisoned %g for %g\n"
constexpr game::StrImm adrules_resist_rules_g_shot_g {70553}; // "adrules: resist rules %g shot %g nail %g blow %g rocket %..."
constexpr game::StrImm adrules_setskill_4_skill_g_evil {70557}; // "adrules: setskill 4 -> skill %g evil %g; 1 -> skill %g ev..."
constexpr game::StrImm adrules_sight_crouched_g_view_ofs {70561}; // "adrules: sight crouched %g view_ofs %v ours %v AD's %v he..."
constexpr game::StrImm adrules_sky_s_sent_g_sky {70518}; // "adrules: sky %s sent %g, sky fog field %g\n"
constexpr game::StrImm adrules_spawnflags_map_g_other_g {70562}; // "adrules: spawnflags map %g other %g; ours delayed %g angr..."
constexpr game::StrImm adrules_unknown_test_g_nl {70566}; // "adrules: unknown test %g\n"
constexpr game::StrImm b {55408}; // "b"
constexpr game::StrImm bitshift_16_2 {70469}; // "bitshift -16 >> 2"
constexpr game::StrImm bitshift_1_23 {70471}; // "bitshift 1 << 23"
constexpr game::StrImm bitshift_1_4 {70467}; // "bitshift 1 << 4"
constexpr game::StrImm bitshift_1_40 {70475}; // "bitshift -1 >> 40"
constexpr game::StrImm bitshift_256_4 {70468}; // "bitshift 256 >> 4"
constexpr game::StrImm bitshift_by_0 {70470}; // "bitshift by 0"
constexpr game::StrImm bitshift_by_40 {70474}; // "bitshift by 40"
constexpr game::StrImm bitshift_truncates {70472}; // "bitshift truncates"
constexpr game::StrImm e1m1 {56156}; // "e1m1"
constexpr game::StrImm e1m1_floor_texture {70501}; // "e1m1 floor texture"
constexpr game::StrImm e1m1_sky_face {70510}; // "e1m1 sky face"
constexpr game::StrImm e1m1_up_texture {70505}; // "e1m1 up texture"
constexpr game::StrImm e1m1_wall_texture {70503}; // "e1m1 wall texture"
constexpr game::StrImm effects_sent {70499}; // "effects sent"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm fail {53507}; // "FAIL"
constexpr game::StrImm floor {61084}; // "floor"
constexpr game::StrImm g_want_g {70462}; // "%g (want %g)"
constexpr game::StrImm getsurfacenearpoint_on_the_player_no {70513}; // "getsurfacenearpoint on the player (no brush model)"
constexpr game::StrImm getsurfacetexture_1 {70514}; // "getsurfacetexture -1"
constexpr game::StrImm getsurfacetexture_past_the_last {70515}; // "getsurfacetexture past the last"
constexpr game::StrImm health_g_g_mega_g_axe {70556}; // " health %g/%g mega %g axe %g\n"
constexpr game::StrImm item_artifact_airtank {70533}; // "item_artifact_airtank"
constexpr game::StrImm item_artifact_blastbelt {70534}; // "item_artifact_blastbelt"
constexpr game::StrImm item_artifact_jumpboots {70535}; // "item_artifact_jumpboots"
constexpr game::StrImm item_artifact_lavashield {70532}; // "item_artifact_lavashield"
constexpr game::StrImm item_artifact_nail_piercer {70540}; // "item_artifact_nail_piercer"
constexpr game::StrImm item_artifact_sharp_shooter {70536}; // "item_artifact_sharp_shooter"
constexpr game::StrImm item_healthgem {70456}; // "item_healthgem"
constexpr game::StrImm item_healthvial {70455}; // "item_healthvial"
constexpr game::StrImm item_keyx {70543}; // "item_keyx"
constexpr game::StrImm lava_g_air_0f_jumps_g {70539}; // " lava %g air %.0f jumps %g %g\n"
constexpr game::StrImm missile {55215}; // "missile"
constexpr game::StrImm monster_army {53651}; // "monster_army"
constexpr game::StrImm monster_army_rocket {57089}; // "monster_army_rocket"
constexpr game::StrImm monster_hell_knight {53638}; // "monster_hell_knight"
constexpr game::StrImm n0slipbot {70502}; // "+0slipbot"
constexpr game::StrImm particleeffectnum_empty {70493}; // "particleeffectnum empty"
constexpr game::StrImm particleeffectnum_te_explosion {70489}; // "particleeffectnum TE_EXPLOSION"
constexpr game::StrImm particleeffectnum_te_plasma_ad_s {70492}; // "particleeffectnum TE_PLASMA (AD's effectinfo)"
constexpr game::StrImm particleeffectnum_te_teleport {70490}; // "particleeffectnum te_teleport"
constexpr game::StrImm pass {53506}; // "PASS"
constexpr game::StrImm pointparticles_0_9_te_explosion2_te {70500}; // "pointparticles 0-9, te_explosion2, te_particlerain/snow, ..."
constexpr game::StrImm progs_w_g_key_mdl {53982}; // "progs/w_g_key.mdl"
constexpr game::StrImm s_sky_test_agrees_with_pointcontents {70465}; // "%s sky test agrees with pointcontents"
constexpr game::StrImm s_surface_found {70463}; // "%s surface found"
constexpr game::StrImm sky {66938}; // "SKY"
constexpr game::StrImm sky1 {70477}; // "sky1"
constexpr game::StrImm sky_2 {70480}; // "sky"
constexpr game::StrImm sky_contents_g {70466}; // "sky contents %g"
constexpr game::StrImm skz {70479}; // "skz"
constexpr game::StrImm spike {55218}; // "spike"
constexpr game::StrImm strncasecmp_ab_abc_3 {70484}; // "strncasecmp ab / abc 3"
constexpr game::StrImm strncasecmp_abc_abd_2 {70481}; // "strncasecmp abc / abd 2"
constexpr game::StrImm strncasecmp_abc_abd_3 {70483}; // "strncasecmp abc / abd 3"
constexpr game::StrImm strncasecmp_empty_empty {70486}; // "strncasecmp empty / empty"
constexpr game::StrImm strncasecmp_len_0 {70485}; // "strncasecmp len 0"
constexpr game::StrImm strncasecmp_sky1_sky_3 {70476}; // "strncasecmp sky1 / SKY 3"
constexpr game::StrImm strncasecmp_skz_sky_3 {70478}; // "strncasecmp skz / sky 3"
constexpr game::StrImm strncasecmp_water_sky {70487}; // "strncasecmp *water / sky"
constexpr game::StrImm surface_g_s {70512}; // "surface %g \"%s\""
constexpr game::StrImm surface_g_s_at_v_fraction {70464}; // "surface %g \"%s\" at %v (fraction %g)"
constexpr game::StrImm te_explosion {67467}; // "TE_EXPLOSION"
constexpr game::StrImm te_gunshot {70494}; // "TE_GUNSHOT"
constexpr game::StrImm te_plasma {67468}; // "TE_PLASMA"
constexpr game::StrImm te_spike {70495}; // "TE_SPIKE"
constexpr game::StrImm te_teleport {70491}; // "te_teleport"
constexpr game::StrImm tech04_3 {70506}; // "tech04_3"
constexpr game::StrImm tech08_1 {70504}; // "tech08_1"
constexpr game::StrImm the_map_s_own_grunts_replaced {70525}; // "the map's own grunts replaced (AD rules %g, campaign %g, ..."
constexpr game::StrImm trigger_ladder {70438}; // "trigger_ladder"
constexpr game::StrImm up {54791}; // "up"
constexpr game::StrImm vr_climb_try_g_g_g {70560}; // "vr_climb_try %g %g %g main\n"
constexpr game::StrImm wall {61087}; // "wall"
constexpr game::StrImm water1 {70488}; // "*water1"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_ad_test.qc:22
Ent AD_TestSpawn (Str xClass, game::Fn xSpawn, glm::vec3 xAt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_TestSpawn);
	int os, e;
	// entity os = self;
	os = G->self.ofs ();
	// entity e = spawn();
	e = bi::spawn ().ofs ();
	// e.classname = xClass;
	Ent (e).set (&qfields::classname, xClass);
	// setorigin(e, xAt);
	bi::setorigin (Ent (e), xAt);
	// self = e;
	G->self = Ent (e);
	// xSpawn();
	QCALLD (xSpawn);
	// self = os;
	G->self = Ent (os);
	// return e;
	return Ent (e);
}

// vr_ad_test.qc:35
void AD_TestTouch (Ent e, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_TestTouch);
	int os, oo;
	// entity os = self, oo = other;
	os = G->self.ofs ();
	oo = G->other.ofs ();
	// self = e;
	G->self = e;
	// other = p;
	G->other = p;
	// e.ad_touch2();
	QCALLD (E (e)->ad_touch2);
	// self = os;
	G->self = Ent (os);
	// other = oo;
	G->other = Ent (oo);
	// };
}

// vr_ad_test.qc:44
void AD_TestPelletPain (Ent, Ent, float)
{
	const FnFrame frame (fnum::AD_TestPelletPain);
	// void(entity inflictor, entity attacker, float damage) AD_TestPelletPain = {};
}

// vr_ad_test.qc:48
void AD_TestPelletReport (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_TestPelletReport);
	// 10000 - self.enemy.health, self.enemy.model));
	bi::bprint (bi::sprintf (qstr::adhits_wid_g_distance_g_damage,
	                         self->weapon,
	                         self->speed,
	                         10000.0f - E (self->enemy)->health,
	                         E (self->enemy)->model.bits ()));
	// remove(self.enemy);
	bi::remove (self->enemy);
	// remove(self);
	bi::remove (self);
	// };
}

// vr_ad_test.qc:57
void AD_MenuAmmoReport (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_MenuAmmoReport);
	int box;
	// entity box = self.enemy;
	box = self->enemy.ofs ();
	// self.weapon, self.count, box.model, box.aflag, box.vr_rigid));
	bi::bprint (bi::sprintf (qstr::admenu_ammo_kind_g_big_g,
	                         self->weapon,
	                         self->count,
	                         E (box)->model.bits (),
	                         E (box)->aflag,
	                         E (box)->vr_rigid));
	// bprint(sprintf("admenu-box: bounds %v..%v origin %v\n", box.mins, box.maxs, box.origin));
	bi::bprint (bi::sprintf (qstr::admenu_box_bounds_v_v_origin, E (box)->mins, E (box)->maxs, E (box)->origin));
	// remove(box);
	bi::remove (Ent (box));
	// remove(self);
	bi::remove (self);
	// };
}

// vr_ad_test.qc:74
void AD_HealthItemsTest (float request, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_HealthItemsTest);
	float clip, savedbits, savedhotspot, savedflags, k, eligible, amount, held, t0;
	int os, oo, e, ternary, a;
	// entity os = self, oo = other;
	os = G->self.ofs ();
	oo = G->other.ofs ();
	// if(request == 142)
	if (request == 142.0f)
	{
		// p.ad_mega_health = 0;
		p.set (&qfields::ad_mega_health, 0.0f);
		// bprint(sprintf("adhealth: cap cleared %g health %g\n", p.ad_mega_health, p.health));
		bi::bprint (bi::sprintf (qstr::adhealth_cap_cleared_g_health_g, E (p)->ad_mega_health, E (p)->health));
		// return;
		return;
	}
	// if(request == 144)
	if (request == 144.0f)
	{
		// float clip = VRGetEntWeaponClip(p, cVR_MainHand);
		clip = qc::VRGetEntWeaponClip (p, G->TRUE_);
		// vr_ad_test_clip, clip, clip < vr_ad_test_clip, p.origin_z - vr_ad_test_z, p.health, p.deadflag));
		bi::bprint (bi::sprintf (qstr::adhealth_after_attack_and_jump_clip,
		                         G->vr_ad_test_clip,
		                         clip,
		                         float (clip < G->vr_ad_test_clip),
		                         E (p)->origin.z - G->vr_ad_test_z,
		                         E (p)->health,
		                         E (p)->deadflag));
		// return;
		return;
	}
	// bprint(sprintf("adhealth: cap now %g (Quake VR's %g)\n", p.ad_mega_health, VR_MegaHealthCap(p)));
	F (OFS_RETURN) = qc::VR_MegaHealthCap (p);
	bi::bprint (bi::sprintf (qstr::adhealth_cap_now_g_quake_vr, E (p)->ad_mega_health, F (OFS_RETURN)));
	// makevectors(p.angles);
	bi::makevectors (E (p)->angles);
	// float savedbits = p.vrbits0, savedhotspot = p.mainhand_hotspot, savedflags = p.flags;
	savedbits = E (p)->vrbits0;
	savedhotspot = E (p)->mainhand_hotspot;
	savedflags = E (p)->flags;
	// p.flags -= p.flags & FL_NOTARGET;
	t0 = E (p)->flags - (float)((int)E (p)->flags & (int)G->VR_HANDGUARD_MAIN_);
	p.set (&qfields::flags, t0);
	// p.vrbits0 |= QVR_VRBITS0_HANDSTRACKED;
	p.set (&qfields::vrbits0, (float)((int)E (p)->vrbits0 | (int)G->QVR_VRBITS0_HANDSTRACKED_));
	// float k = 0;
	k = 0.0f;
	// while(k < 2)
	for (;;)
	{
		frame.loop ();
		if (!(k < 2.0f))
			break;
		// entity e = spawn();
		e = bi::spawn ().ofs ();
		// e.classname = k == 0 ? "item_healthvial" : "item_healthgem";
		if (k == 0.0f)
		{
			ternary = qstr::item_healthvial.id ();
		}
		else
		{
			ternary = qstr::item_healthgem.id ();
		}
		Ent (e).set (&qfields::classname, game::Str (ternary));
		// setorigin(e, p.origin + v_forward * 48);
		bi::setorigin (Ent (e), E (p)->origin + (G->v_forward * 48.0f));
		// self = e;
		G->self = Ent (e);
		// if(k == 0) item_healthvial(); else item_healthgem();
		if (k == 0.0f)
		{
			qc::item_healthvial (game::self ());
		}
		else
		{
			qc::item_healthgem (game::self ());
			// VRPlaceItemNow();
		}
		qc::VRPlaceItemNow ();
		// self = p;
		G->self = p;
		// float eligible = VR_Forcegrab_IsEligible(e);
		eligible = qc::VR_Forcegrab_IsEligible (Ent (e));
		// float amount = e.healamount;
		amount = E (e)->healamount;
		// e.size));
		bi::bprint (bi::sprintf (qstr::adhealth_s_drawn_x_g_model,
		                         E (e)->classname.bits (),
		                         E (e)->vr_pickup_scale,
		                         E (e)->model_scale,
		                         E (e)->size));
		// p.health = 50;
		p.set (&qfields::health, 50.0f);
		// setorigin(e, VRGetEntHandPos(p, cVR_MainHand));
		bi::setorigin (Ent (e), (E (p)->handpos * 1.0f) + (E (p)->offhandpos * 0.0f));
		// p.touchinghand = cVR_MainHand;
		p.set (&qfields::touchinghand, G->TRUE_);
		// VRSetMainHandGrabbingBit(p, TRUE); VRSetMainHandPrevGrabbingBit(p, FALSE);
		qc::VRSetMainHandGrabbingBit (p, G->TRUE_);
		qc::VRSetMainHandPrevGrabbingBit (p, G->cVR_OffHand);
		// forcegrabCatching = TRUE;
		G->forcegrabCatching = G->TRUE_;
		// self = e; other = p; e.handtouch();
		G->self = Ent (e);
		G->other = p;
		QCALLD (E (e)->handtouch);
		// forcegrabCatching = FALSE;
		G->forcegrabCatching = G->cVR_OffHand;
		// float held = VR_Carry_Held(p, cVR_MainHand) == e;
		held = qc::VR_Carry_Held (p, G->TRUE_).ofs () == e;
		// VRSetMainHandGrabbingBit(p, FALSE);
		qc::VRSetMainHandGrabbingBit (p, G->cVR_OffHand);
		// p.mainhand_hotspot = QVR_HS_RIGHT_SHOULDER_HOLSTER;
		p.set (&qfields::mainhand_hotspot, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// self = p; VR_Carry_HandFrame(cVR_MainHand);
		G->self = p;
		qc::VR_Carry_HandFrame (G->TRUE_);
		// e.classname, (e.flags & FL_FORCEGRABBABLE) != 0, eligible, held,
		// p.health, amount, e.model == string_null));
		bi::bprint (bi::sprintf (qstr::adhealth_s_grabbable_g_eligible_g,
		                         E (e)->classname.bits (),
		                         float ((float)((int)E (e)->flags & (int)G->FL_FORCEGRABBABLE_) != 0.0f),
		                         eligible,
		                         held,
		                         E (p)->health,
		                         amount,
		                         float (QCPP_SEQ (E (e)->model, G->string_null))));
		// k = k + 1;
		k = k + 1.0f;
	}
	// }
	// p.mainhand_hotspot = savedhotspot;
	p.set (&qfields::mainhand_hotspot, savedhotspot);
	// p.vrbits0 = savedbits;
	p.set (&qfields::vrbits0, savedbits);
	// p.flags = savedflags;
	p.set (&qfields::flags, savedflags);
	// entity a = AD_TestSpawn("item_healthvial", ad_item_healthvial, p.origin + v_forward * 48);
	a = qc::AD_TestSpawn (qstr::item_healthvial, G->ad_item_healthvial, E (p)->origin + (G->v_forward * 48.0f)).ofs ();
	// p.health = 50;
	p.set (&qfields::health, 50.0f);
	// AD_TestTouch(a, p);
	qc::AD_TestTouch (Ent (a), p);
	// bprint(sprintf("adhealth: AD's own vial: health %g (+%g)\n", p.health, a.healamount));
	bi::bprint (bi::sprintf (qstr::adhealth_ad_s_own_vial_health, E (p)->health, E (a)->healamount));
	// remove(a);
	bi::remove (Ent (a));
	// p.health = 100;
	p.set (&qfields::health, 100.0f);
	// self = p;
	G->self = p;
	// VRGiveEntWeapon(p, cVR_MainHand, WID_SHOTGUN, 0, WeaponIdToBaseClipSize(WID_SHOTGUN));
	F (OFS_RETURN) = qc::WeaponIdToBaseClipSize (4.0f);
	qc::VRGiveEntWeapon (p, G->TRUE_, 4.0f, 0.0f, F (OFS_RETURN));
	// W_SetCurrentAmmoFor(cVR_MainHand);
	qc::W_SetCurrentAmmoFor (game::self (), G->TRUE_);
	// vr_ad_test_clip = VRGetEntWeaponClip(p, cVR_MainHand);
	G->vr_ad_test_clip = qc::VRGetEntWeaponClip (p, G->TRUE_);
	// vr_ad_test_z = p.origin_z;
	G->vr_ad_test_z = E (p)->origin.z;
	// bprint(sprintf("adhealth: shotgun clip %g at height %g\n", vr_ad_test_clip, vr_ad_test_z));
	bi::bprint (bi::sprintf (qstr::adhealth_shotgun_clip_g_at_height, G->vr_ad_test_clip, G->vr_ad_test_z));
	// self = os; other = oo;
	G->self = Ent (os);
	G->other = Ent (oo);
	// };
}

// vr_ad_test.qc:148
void AD_BuiltinsCheck (Str xWhat, float xOk, Str xDetail)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_BuiltinsCheck);
	int ternary;
	// if(xOk) vr_adb_pass = vr_adb_pass + 1;
	if (xOk != 0.0f)
	{
		G->vr_adb_pass = G->vr_adb_pass + 1.0f;
		// else vr_adb_fail = vr_adb_fail + 1;
	}
	else
	{
		G->vr_adb_fail = G->vr_adb_fail + 1.0f;
		// bprint(sprintf("adbuiltins: %s %s: %s\n", xOk ? "PASS" : "FAIL", xWhat, xDetail));
	}
	if (xOk != 0.0f)
	{
		ternary = qstr::pass.id ();
	}
	else
	{
		ternary = qstr::fail.id ();
	}
	bi::bprint (bi::sprintf (qstr::adbuiltins_s_s_s_nl, ternary, xWhat, xDetail));
	// };
}

// vr_ad_test.qc:154
void AD_BuiltinsCheckF (Str xWhat, float xGot, float xWant)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_BuiltinsCheckF);
	float t0;
	// AD_BuiltinsCheck(xWhat, xGot == xWant, sprintf("%g (want %g)", xGot, xWant));
	t0 = xGot == xWant;
	bi::sprintf (qstr::g_want_g, xGot, xWant);
	qc::AD_BuiltinsCheck (xWhat, t0, Str (QI (F (OFS_RETURN))));
	// };
}

// vr_ad_test.qc:160
Str AD_BuiltinsSurface (Str xWhat, glm::vec3 xFrom, glm::vec3 xDir, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_BuiltinsSurface);
	float s, sky, t0, t1;
	int tex;
	// traceline(xFrom, xFrom + xDir * 4096, TRUE, p);
	bi::traceline (xFrom, xFrom + (xDir * 4096.0f), G->TRUE_, p);
	// float s = getsurfacenearpoint(world, trace_endpos);
	s = bi::getsurfacenearpoint (G->world, G->trace_endpos);
	// string tex = getsurfacetexture(world, s);
	tex = bi::getsurfacetexture (G->world, s).id ();
	// float sky = pointcontents(trace_endpos + xDir * 2) == CONTENT_SKY;
	sky = bi::pointcontents (G->trace_endpos + (xDir * 2.0f)) == G->CONTENT_SKY_;
	// AD_BuiltinsCheck(sprintf("%s surface found", xWhat), s >= 0 && tex != "",
	bi::sprintf (qstr::s_surface_found, xWhat);
	t1 = F (OFS_RETURN);
	t0 = (s >= 0.0f) && QCPP_SNE (tex, qstr::empty);
	// sprintf("surface %g \"%s\" at %v (fraction %g)", s, tex, trace_endpos, trace_fraction));
	bi::sprintf (qstr::surface_g_s_at_v_fraction, s, tex, G->trace_endpos, G->trace_fraction);
	qc::AD_BuiltinsCheck (Str (QI (t1)), t0, Str (QI (F (OFS_RETURN))));
	// AD_BuiltinsCheck(sprintf("%s sky test agrees with pointcontents", xWhat), (strncasecmp(tex, "SKY", 3) == 0) == sky,
	bi::sprintf (qstr::s_sky_test_agrees_with_pointcontents, xWhat);
	t0 = F (OFS_RETURN);
	t1 = bi::strncasecmp (Str (tex), qstr::sky, 3.0f) == 0.0f;
	t1 = t1 == sky;
	// sprintf("sky contents %g", sky));
	bi::sprintf (qstr::sky_contents_g, sky);
	qc::AD_BuiltinsCheck (Str (QI (t0)), t1, Str (QI (F (OFS_RETURN))));
	// return tex;
	return Str (tex);
}

// vr_ad_test.qc:173
float AD_BuiltinsShift (float xNumber, float xQuantity)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_BuiltinsShift);
	// return bitshift(xNumber, xQuantity);
	return bi::bitshift (xNumber, xQuantity);
}

// vr_ad_test.qc:178
void AD_BuiltinsTest (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_BuiltinsTest);
	float i, s, t0;
	int floor, wall, up, sky;
	glm::vec3 o;
	// vr_adb_pass = vr_adb_fail = 0;
	G->vr_adb_fail = 0.0f;
	G->vr_adb_pass = 0.0f;
	// AD_BuiltinsCheckF("bitshift 1 << 4", AD_BuiltinsShift(1, 4), 16);
	qc::AD_BuiltinsCheckF (qstr::bitshift_1_4, qc::AD_BuiltinsShift (1.0f, 4.0f), 16.0f);
	// AD_BuiltinsCheckF("bitshift 256 >> 4", AD_BuiltinsShift(256, -4), 16);
	qc::AD_BuiltinsCheckF (qstr::bitshift_256_4, qc::AD_BuiltinsShift (256.0f, -4.0f), 16.0f);
	// AD_BuiltinsCheckF("bitshift -16 >> 2", AD_BuiltinsShift(-16, -2), -4);
	qc::AD_BuiltinsCheckF (qstr::bitshift_16_2, qc::AD_BuiltinsShift (-16.0f, -2.0f), -4.0f);
	// AD_BuiltinsCheckF("bitshift by 0", AD_BuiltinsShift(3, 0), 3);
	qc::AD_BuiltinsCheckF (qstr::bitshift_by_0, qc::AD_BuiltinsShift (3.0f, 0.0f), 3.0f);
	// AD_BuiltinsCheckF("bitshift 1 << 23", AD_BuiltinsShift(1, 23), 8388608);
	qc::AD_BuiltinsCheckF (qstr::bitshift_1_23, qc::AD_BuiltinsShift (1.0f, 23.0f), 8388608.0f);
	// AD_BuiltinsCheckF("bitshift truncates", AD_BuiltinsShift(5.9, 1), 10);
	qc::AD_BuiltinsCheckF (qstr::bitshift_truncates, qc::AD_BuiltinsShift (5.9000001f, 1.0f), 10.0f);
	// AD_BuiltinsCheckF("bitshift by 40", AD_BuiltinsShift(1, 40), 0);
	qc::AD_BuiltinsCheckF (qstr::bitshift_by_40, qc::AD_BuiltinsShift (1.0f, 40.0f), 0.0f);
	// AD_BuiltinsCheckF("bitshift -1 >> 40", AD_BuiltinsShift(-1, -40), -1);
	qc::AD_BuiltinsCheckF (qstr::bitshift_1_40, qc::AD_BuiltinsShift (-1.0f, -40.0f), -1.0f);
	// AD_BuiltinsCheckF("strncasecmp sky1 / SKY 3", strncasecmp("sky1", "SKY", 3), 0);
	qc::AD_BuiltinsCheckF (qstr::strncasecmp_sky1_sky_3, bi::strncasecmp (qstr::sky1, qstr::sky, 3.0f), 0.0f);
	// AD_BuiltinsCheckF("strncasecmp skz / sky 3", strncasecmp("skz", "sky", 3), 1);
	qc::AD_BuiltinsCheckF (qstr::strncasecmp_skz_sky_3, bi::strncasecmp (qstr::skz, qstr::sky_2, 3.0f), 1.0f);
	// AD_BuiltinsCheckF("strncasecmp abc / abd 2", strncasecmp("abc", "abd", 2), 0);
	qc::AD_BuiltinsCheckF (qstr::strncasecmp_abc_abd_2, bi::strncasecmp (qstr::abc, qstr::abd, 2.0f), 0.0f);
	// AD_BuiltinsCheckF("strncasecmp abc / abd 3", strncasecmp("abc", "abd", 3), -1);
	qc::AD_BuiltinsCheckF (qstr::strncasecmp_abc_abd_3, bi::strncasecmp (qstr::abc, qstr::abd, 3.0f), -1.0f);
	// AD_BuiltinsCheckF("strncasecmp ab / abc 3", strncasecmp("ab", "abc", 3), -1);
	qc::AD_BuiltinsCheckF (qstr::strncasecmp_ab_abc_3, bi::strncasecmp (qstr::ab, qstr::abc, 3.0f), -1.0f);
	// AD_BuiltinsCheckF("strncasecmp len 0", strncasecmp("a", "b", 0), 0);
	qc::AD_BuiltinsCheckF (qstr::strncasecmp_len_0, bi::strncasecmp (qstr::a, qstr::b, 0.0f), 0.0f);
	// AD_BuiltinsCheckF("strncasecmp empty / empty", strncasecmp("", "", 3), 0);
	qc::AD_BuiltinsCheckF (qstr::strncasecmp_empty_empty, bi::strncasecmp (qstr::empty, qstr::empty, 3.0f), 0.0f);
	// AD_BuiltinsCheckF("strncasecmp *water / sky", strncasecmp("*water1", "SKY", 3), -1);
	qc::AD_BuiltinsCheckF (qstr::strncasecmp_water_sky, bi::strncasecmp (qstr::water1, qstr::sky, 3.0f), -1.0f);
	// AD_BuiltinsCheckF("particleeffectnum TE_EXPLOSION", particleeffectnum("TE_EXPLOSION"), 1);
	qc::AD_BuiltinsCheckF (qstr::particleeffectnum_te_explosion, bi::particleeffectnum (qstr::te_explosion), 1.0f);
	// AD_BuiltinsCheckF("particleeffectnum te_teleport", particleeffectnum("te_teleport"), 8);
	qc::AD_BuiltinsCheckF (qstr::particleeffectnum_te_teleport, bi::particleeffectnum (qstr::te_teleport), 8.0f);
	// AD_BuiltinsCheckF("particleeffectnum TE_PLASMA (AD's effectinfo)", particleeffectnum("TE_PLASMA"), 0);
	bi::particleeffectnum (qstr::te_plasma);
	qc::AD_BuiltinsCheckF (qstr::particleeffectnum_te_plasma_ad_s, F (OFS_RETURN), 0.0f);
	// AD_BuiltinsCheckF("particleeffectnum empty", particleeffectnum(""), 0);
	qc::AD_BuiltinsCheckF (qstr::particleeffectnum_empty, bi::particleeffectnum (qstr::empty), 0.0f);
	// vector o = p.origin + '0 0 64';
	o = E (p)->origin + glm::vec3 (0.0f, 0.0f, 64.0f);
	// for(i = 0; i <= 9; i++) pointparticles(i, o, '0 0 1', 2);
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i <= 9.0f))
			break;
		bi::pointparticles (i, o, glm::vec3 (0.0f, 0.0f, 1.0f), 2.0f);
		i = i + 1.0f;
	}
	// pointparticles(particleeffectnum("TE_GUNSHOT"), o);
	bi::pointparticles (bi::particleeffectnum (qstr::te_gunshot), o);
	// pointparticles(particleeffectnum("TE_SPIKE"), o, '0 0 0', 0);
	bi::pointparticles (bi::particleeffectnum (qstr::te_spike), o, glm::vec3 (0.0f, 0.0f, 0.0f), 0.0f);
	// te_explosion2(o, 192, 8);
	bi::te_explosion2 (o, 192.0f, 8.0f);
	// te_explosion2(o, 192, 0);
	bi::te_explosion2 (o, 192.0f, 0.0f);
	// te_particlerain(o - '64 64 64', o + '64 64 64', '0 0 -800', 100, 15);
	bi::te_particlerain (o - glm::vec3 (64.0f, 64.0f, 64.0f),
	                     o + glm::vec3 (64.0f, 64.0f, 64.0f),
	                     glm::vec3 (0.0f, 0.0f, -800.0f),
	                     100.0f,
	                     15.0f);
	// te_particlesnow(o - '64 64 64', o + '64 64 64', '0 0 -40', 100, 15);
	bi::te_particlesnow (o - glm::vec3 (64.0f, 64.0f, 64.0f),
	                     o + glm::vec3 (64.0f, 64.0f, 64.0f),
	                     glm::vec3 (0.0f, 0.0f, -40.0f),
	                     100.0f,
	                     15.0f);
	// addstat(-1, ad_EV_FLOAT, ad_moditems);
	bi::addstat (-1.0f, G->VR_ATT_DAGGER_, fld::ad_moditems);
	// AD_BuiltinsCheck("effects sent", TRUE, "pointparticles 0-9, te_explosion2, te_particlerain/snow, addstat");
	qc::AD_BuiltinsCheck (qstr::effects_sent, G->TRUE_, qstr::pointparticles_0_9_te_explosion2_te);
	// makevectors([0, p.angles_y, 0]);
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->angles.y);
	// string floor = AD_BuiltinsSurface("floor", p.origin, '0 0 -1', p);
	floor = qc::AD_BuiltinsSurface (qstr::floor, E (p)->origin, glm::vec3 (0.0f, 0.0f, -1.0f), p).id ();
	// string wall = AD_BuiltinsSurface("wall", p.origin, v_forward, p);
	wall = qc::AD_BuiltinsSurface (qstr::wall, E (p)->origin, G->v_forward, p).id ();
	// string up = AD_BuiltinsSurface("up", p.origin, '0 0 1', p);
	up = qc::AD_BuiltinsSurface (qstr::up, E (p)->origin, glm::vec3 (0.0f, 0.0f, 1.0f), p).id ();
	// if(mapname == "e1m1") // (the faces a brute-force search of e1m1.bsp finds nearest: 5048, 4024, 5036)
	if (QCPP_SEQ (G->mapname, qstr::e1m1))
	{
		// AD_BuiltinsCheck("e1m1 floor texture", floor == "+0slipbot", floor);
		qc::AD_BuiltinsCheck (qstr::e1m1_floor_texture, float (QCPP_SEQ (floor, qstr::n0slipbot)), Str (floor));
		// AD_BuiltinsCheck("e1m1 wall texture", wall == "tech08_1", wall);
		qc::AD_BuiltinsCheck (qstr::e1m1_wall_texture, float (QCPP_SEQ (wall, qstr::tech08_1)), Str (wall));
		// AD_BuiltinsCheck("e1m1 up texture", up == "tech04_3", up);
		qc::AD_BuiltinsCheck (qstr::e1m1_up_texture, float (QCPP_SEQ (up, qstr::tech04_3)), Str (up));
		// float s = getsurfacenearpoint(world, '160 2824 236');
		s = bi::getsurfacenearpoint (G->world, glm::vec3 (160.0f, 2824.0f, 236.0f));
		// string sky = getsurfacetexture(world, s);
		sky = bi::getsurfacetexture (G->world, s).id ();
		// AD_BuiltinsCheck("e1m1 sky face", s == 335 && strncasecmp(sky, "SKY", 3) == 0, sprintf("surface %g \"%s\"", s, sky));
		t0 = s == 335.0f && bi::strncasecmp (Str (sky), qstr::sky, 3.0f) == 0.0f;
		bi::sprintf (qstr::surface_g_s, s, sky);
		qc::AD_BuiltinsCheck (qstr::e1m1_sky_face, t0, Str (QI (F (OFS_RETURN))));
	}
	// AD_BuiltinsCheckF("getsurfacenearpoint on the player (no brush model)", getsurfacenearpoint(p, p.origin), -1);
	bi::getsurfacenearpoint (p, E (p)->origin);
	qc::AD_BuiltinsCheckF (qstr::getsurfacenearpoint_on_the_player_no, F (OFS_RETURN), -1.0f);
	// AD_BuiltinsCheck("getsurfacetexture -1", getsurfacetexture(world, -1) == "", getsurfacetexture(world, -1));
	t0 = QCPP_SEQ (bi::getsurfacetexture (G->world, -1.0f).id (), qstr::empty);
	qc::AD_BuiltinsCheck (qstr::getsurfacetexture_1, t0, Str (QI (bi::getsurfacetexture (G->world, -1.0f).bits ())));
	// AD_BuiltinsCheck("getsurfacetexture past the last", getsurfacetexture(world, 1000000) == "", getsurfacetexture(world, 1000000));
	t0 = QCPP_SEQ (bi::getsurfacetexture (G->world, 1000000.0f).id (), qstr::empty);
	qc::AD_BuiltinsCheck (qstr::getsurfacetexture_past_the_last,
	                      t0,
	                      Str (QI (bi::getsurfacetexture (G->world, 1000000.0f).bits ())));
	// bprint(sprintf("adbuiltins: %d passed, %d failed\n", vr_adb_pass, vr_adb_fail));
	bi::bprint (bi::sprintf (qstr::adbuiltins_d_passed_d_failed_nl, G->vr_adb_pass, G->vr_adb_fail));
	// };
}

// vr_ad_test.qc:237
void AD_RulesTest (float request, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_RulesTest);
	float kind, big, wid, ternary, ternary_77515, distance, ternary_77525, ternary_77526, ternary_77527, scope,
	    wid_77541, h0, a0, beltHealth, beltArmor, beltPush, bareHealth, air, jump1, jump2, h, dShot, dNail, dBlow,
	    dRocket, dBolt, adOne, ourOne, axe, s4, e4, n_77583, t0, t1, t2, t3, t4, t5, t6, t7;
	int os, mainBefore, offBefore, standIn, upInst, box, report, g_, report_77524, g1, k1, k2, r1, offModel, model,
	    boom, n, k, pyro, claw, g__77568, nail, rocket, standIn_77577, first, l, mon, item, art;
	glm::vec3 ahead, dir, muzzle, ternary_77528, at, sg, ssg, v0, flat, mid, v0_77595;
	// if(request >= 142 && request <= 144) { AD_HealthItemsTest(request, p); return; } // AD's health vials and gems
	if ((request >= 142.0f) && (request <= 144.0f))
	{
		qc::AD_HealthItemsTest (request, p);
		return;
	}
	// if(request >= 61 && request <= 64) { AD_WorldTest(request, p); return; } // AD support
	if ((request >= 61.0f) && (request <= 64.0f))
	{
		qc::AD_WorldTest (request, p);
		return;
	}
	// if(request >= 150 && request <= 164) { AD_GunTest(request, p); return; } // the fuelled guns' tanks lying about: vr_ad_enemyguns_test.qc (161-164: bursting)
	if ((request >= 150.0f) && (request <= 164.0f))
	{
		qc::AD_GunTest (request, p);
		return;
	}
	// if(request >= 191 && request <= 197) { AD_GunTest(request, p); return; } // the hose cut: vr_ad_enemyguns_test.qc
	if ((request >= 191.0f) && (request <= 197.0f))
	{
		qc::AD_GunTest (request, p);
		return;
	}
	// if(request == 184) { AD_GunTest(request, p); return; } // the crossbow in your main hand: vr_ad_enemyguns_test.qc
	if (request == 184.0f)
	{
		qc::AD_GunTest (request, p);
		return;
	}
	// if(request == 200) { DW_BossTest(p); return; } // the map's Dwell boss fought through its phases: dwell/dw_test.qc
	if (request == 200.0f)
	{
		qc::DW_BossTest (p);
		return;
	}
	// if(request >= 201 && request <= 208) { DW_WeaponsTest(p, request); return; } // Dwell's weapons kept and fired, their models: dwell/dw_test.qc
	if ((request >= 201.0f) && (request <= 208.0f))
	{
		qc::DW_WeaponsTest (p, request);
		return;
	}
	// if(request == 210) { DW_RingHitTest(p); return; } // the Sculptor's ring hit, its hole not: dwell/dw_test.qc
	if (request == 210.0f)
	{
		qc::DW_RingHitTest (p);
		return;
	}
	// if(request == 215) { DW_KamiTest(p); return; } // the Kamikaze chases, bursts near, its explosion drawn: dwell/dw_test.qc
	if (request == 215.0f)
	{
		qc::DW_KamiTest (p);
		return;
	}
	// if(request == 217) { DW_LanceTest(p); return; } // the Crystal Lance as a lance, and as the pistol: dwell/dw_test.qc
	if (request == 217.0f)
	{
		qc::DW_LanceTest (p);
		return;
	}
	// if(request == 224) { DW_ChargeTest(p); return; } // the Crystal Lance's charged shot: dwell/dw_test.qc
	if (request == 224.0f)
	{
		qc::DW_ChargeTest (p);
		return;
	}
	// if(request == 225) { DW_PushTest(p); return; } // the Crystal Lance's beam moves a crate and a ragdoll: dwell/dw_test.qc
	if (request == 225.0f)
	{
		qc::DW_PushTest (p);
		return;
	}
	// if(request == 226) { DW_CoexistTest(p); return; } // the Crystal Lance and AD's Plasma Gun side by side: dwell/dw_test.qc
	if (request == 226.0f)
	{
		qc::DW_CoexistTest (p.ofs ());
		return;
	}
	// if(request == 235) { WeaponIdentTest(p); return; } // weaponident: every pair of weapons sharing a weapon id stays itself
	if (request == 235.0f)
	{
		qc::WeaponIdentTest (p.ofs ());
		return;
	}
	// if(request == 239) { VR_Boil_ChainTest(p); return; } // an AD boil bursting near an explosive box: vr_rules_test.cpp
	if (request == 239.0f)
	{
		qc::VR_Boil_ChainTest (p.ofs ());
		return;
	}
	// if(request == 236) { WeaponIdentLay(p); return; } // weaponident's aid: every weapon sharing a weapon id laid for him
	if (request == 236.0f)
	{
		qc::WeaponIdentLay (p.ofs ());
		return;
	}
	// if(request >= 231 && request <= 234) { DW_OwnedTests(p, request); return; } // variants owned per player: dwell/dw_test.qc
	if ((request >= 231.0f) && (request <= 234.0f))
	{
		qc::DW_OwnedTests (p, request);
		return;
	}
	// if(request == 218) { DW_RotaryTest(p); return; } // the Rotary Shotgun as a gauntlet, its shell port: dwell/dw_test.qc
	if (request == 218.0f)
	{
		qc::DW_RotaryTest (p);
		return;
	}
	// if(request == 216) { DW_StuckTest(p); return; } // d2end: the Sculptor puts a player out of its box: dwell/dw_test.qc
	if (request == 216.0f)
	{
		qc::DW_StuckTest (p);
		return;
	}
	// if(request == 214) { DW_GateTest(p); return; } // Dwell's start: runes placed open walkable gates: dwell/dw_test.qc
	if (request == 214.0f)
	{
		qc::DW_GateTest (p);
		return;
	}
	// if(request == 213) { DW_PickupTest(p); return; } // Dwell's pickups taken, the toolgun's Dwell and bloody props: dwell/dw_test.qc
	if (request == 213.0f)
	{
		qc::DW_PickupTest (p);
		return;
	}
	// if(request == 211) { VR_Quoth_Test(p); return; } // Quoth's targetname2 and spawners: vr_quoth_test.qc
	if (request == 211.0f)
	{
		qc::VR_Quoth_Test (p);
		return;
	}
	// if(request == 212) { VR_Quoth_Play(p); return; } // a Quoth map's flow driven to its last stage: vr_quoth_test.qc
	if (request == 212.0f)
	{
		qc::VR_Quoth_Play (p);
		return;
	}
	// if(request == 223) { VR_Quoth_FieldTest(p); return; } // kellbase1's energy field: drawn, monsters keep off it: vr_quoth_test.qc
	if (request == 223.0f)
	{
		qc::VR_Quoth_FieldTest (p);
		return;
	}
	// if(request == 219) { VR_HUM_Test(p); return; } // AD's and Quoth's humanoid variants armed, their looks: vr_humrepl_test.qc
	if (request == 219.0f)
	{
		qc::VR_HUM_Test (p);
		return;
	}
	// if(request == 220) { VR_HUM_Census(); return; } // the map's variants census (one line): vr_humrepl_test.qc
	if (request == 220.0f)
	{
		qc::VR_HUM_Census ();
		return;
	}
	// if(request == 221) { VR_HUM_Lineup(p); return; } // a row of armed humanoids, one per recolour (scratch1 the row): vr_humrepl_test.qc
	if (request == 221.0f)
	{
		qc::VR_HUM_Lineup (p);
		return;
	}
	// if(request == 222) { VR_HUM_Overlay(p); return; } // an AD humanoid model beside and over its nearest armed row's (scratch1 the pair): vr_humrepl_test.qc
	if (request == 222.0f)
	{
		qc::VR_HUM_Overlay (p);
		return;
	}
	// if(request == 237) { VR_HUM_HeadPair(p); return; } // adhead: an armed Death Guard and Crossbow Knight before the player
	if (request == 237.0f)
	{
		qc::VR_HUM_HeadPair (p);
		return;
	}
	// if(request == 238) { VR_HUM_HeadPairCut(p); return; } // adhead: they beheaded, their heads AD's own (adhead_shots.sh)
	if (request == 238.0f)
	{
		qc::VR_HUM_HeadPairCut (p);
		return;
	}
	// if(request == 209) { VR_RN_Test(p); return; } // the ruleset's numbers through our touches: vr_rules_test.qc
	if (request == 209.0f)
	{
		qc::VR_RN_Test (p);
		return;
	}
	// if(request == 199) { VR_Rules_PathCornerTest(p); return; } // our monsters on AD's and Copper's path_corners, the th_* guard: vr_rules_test.qc
	if (request == 199.0f)
	{
		qc::VR_Rules_PathCornerTest (p);
		return;
	}
	// if(request == 183) { AD_PelletMatTest(p); return; } // AD's projectile pellets into a tank, a crate, a grunt: vr_ad_shots_test.qc
	if (request == 183.0f)
	{
		qc::AD_PelletMatTest (p);
		return;
	}
	// if(request >= 175 && request <= 182) { AD_GunTest(request, p); return; } // the tanks' burst field, armed monsters' tanks (182: their loops on death), no blood:
	if ((request >= 175.0f) && (request <= 182.0f))
	{
		qc::AD_GunTest (request, p);
		return;
	}
	// if(request >= 70 && request <= 102) { AD_GunTest(request, p); return; } // AD guns: vr_ad_enemyguns.qc (102: Freddie gibbed drops his super nailgun; 91: the fla
	if ((request >= 70.0f) && (request <= 102.0f))
	{
		qc::AD_GunTest (request, p);
		return;
	}
	// if(request >= 110 && request <= 129) { AD_MeleeTest(request, p); return; } // AD melee weapons: vr_ad_melee.qc (126 the fury's curve, 127 the holsters, 128-129
	if ((request >= 110.0f) && (request <= 129.0f))
	{
		qc::AD_MeleeTest (request, p);
		return;
	}
	// if(request >= 131 && request <= 139) { AD_MeleeTest(request, p); return; } // the four monster swords: vr_ad_melee.qc (131-134 killed and swung, 135 the holster
	if ((request >= 131.0f) && (request <= 139.0f))
	{
		qc::AD_MeleeTest (request, p);
		return;
	}
	// if(request >= 145 && request <= 147) { AD_MeleeTest(request, p); return; } // the death sergeant's flail: vr_ad_melee.qc (145 killed and taken, 146 in the main
	if ((request >= 145.0f) && (request <= 147.0f))
	{
		qc::AD_MeleeTest (request, p);
		return;
	}
	// if(request >= 165 && request <= 170) { AD_MeleeTest(request, p); return; } // the flail lying about with its head: vr_ad_melee.qc VR_FlailHead_Test
	if ((request >= 165.0f) && (request <= 170.0f))
	{
		qc::AD_MeleeTest (request, p);
		return;
	}
	// if(request >= 171 && request <= 174) { AD_MeleeTest(request, p); return; } // flatparry2: the fury's, the judicator's sword, the hammer, the mace alone in the m
	if ((request >= 171.0f) && (request <= 174.0f))
	{
		qc::AD_MeleeTest (request, p);
		return;
	}
	// if((request >= 103 && request <= 106) || request == 140 || request == 141 || request == 148 || request == 149) { AD_UpgradesTest(request, p); return; } // the u
	t0 = (request >= 103.0f) && (request <= 106.0f);
	t0 = t0 || (request == 140.0f);
	t0 = t0 || (request == 141.0f);
	t0 = t0 || (request == 148.0f);
	if (t0 || (request == 149.0f))
	{
		qc::AD_UpgradesTest (request, p);
		return;
	}
	// makevectors(p.angles);
	bi::makevectors (E (p)->angles);
	// vector ahead = p.origin + v_forward * 64;
	ahead = E (p)->origin + (G->v_forward * 64.0f);
	// entity os = self;
	os = G->self.ofs ();
	// if(request == 66)
	if (request == 66.0f)
	{
		// ad_trig_skybox = "adgreensky";
		G->ad_trig_skybox = qstr::adgreensky;
		// VR_AD_Skybox(p);
		qc::VR_AD_Skybox (p);
		// VR_AD_SkyFog(p, 0.3);
		qc::VR_AD_SkyFog (p, 0.300000012f);
		// bprint(sprintf("adrules: sky %s sent %g, sky fog field %g\n", ad_trig_skybox, vr_ad_skysent, p.vr_ad_skyfog));
		bi::bprint (bi::sprintf (qstr::adrules_sky_s_sent_g_sky, G->ad_trig_skybox, G->vr_ad_skysent, E (p)->vr_ad_skyfog));
		// return;
		return;
	}
	// if(request == 65)
	if (request == 65.0f)
	{
		// string mainBefore = p.weaponmodel, offBefore = p.weaponmodel2;
		mainBefore = E (p)->weaponmodel.id ();
		offBefore = E (p)->weaponmodel2.id ();
		// entity standIn = spawn();
		standIn = bi::spawn ().ofs ();
		// standIn.ad_moditems = ad_IT_UPGRADE_AXE | ad_IT_UPGRADE_SSG | ad_IT_UPGRADE_LG;
		Ent (standIn).set (&qfields::ad_moditems, 4162.0f);
		// standIn.ad_resist_nails = 0.5;
		Ent (standIn).set (&qfields::ad_resist_nails, 0.5f);
		// standIn.ad_classtype = ad_CT_MONARMY;
		Ent (standIn).set (&qfields::ad_classtype, G->VR_DUMMY_HEALTH_);
		// standIn.flags = FL_MONSTER;
		Ent (standIn).set (&qfields::flags, G->FL_MONSTER_);
		// entity upInst = spawn(); // (an axe's record with the Shadow Axe: the upgrades are the weapons')
		upInst = bi::spawn ().ofs ();
		// upInst.wi_adup = ad_IT_UPGRADE_AXE;
		Ent (upInst).set (&qfields::wi_adup, G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
		// AD_Rules(), cvar_hget(cvarh_vr_ad_mounted), VR_AD_FeatureScope(cvar_hget(cvarh_vr_ad_ammo_models)),
		t0 = qc::AD_Rules ();
		t1 = qbi::cvar_hget (G->cvarh_vr_ad_mounted);
		// VR_AD_FeatureScope(cvar_hget(cvarh_vr_ad_resistance)), VR_AD_FeatureScope(AD_UpgradeScope()), AD_ProjectileRules()));
		t2 = qc::VR_AD_FeatureScope (qbi::cvar_hget (G->cvarh_vr_ad_ammo_models));
		t3 = qc::VR_AD_FeatureScope (qbi::cvar_hget (G->cvarh_vr_ad_resistance));
		t4 = qc::VR_AD_FeatureScope (qc::AD_UpgradeScope ());
		bi::bprint (bi::sprintf (qstr::admenu_map_g_mounted_g_ammo, t0, t1, t2, t3, t4, qc::AD_ProjectileRules ()));
		// bprint(sprintf("admenu-speed: player %g enemy %g\n", cvar_hget(cvarh_vr_ad_pellet_speed), VR_AD_PelletSpeed(standIn, 1000)));
		t0 = qbi::cvar_hget (G->cvarh_vr_ad_pellet_speed);
		bi::bprint (bi::sprintf (qstr::admenu_speed_player_g_enemy_g, t0, qc::VR_AD_PelletSpeed (Ent (standIn), 1000.0f)));
		// bprint(sprintf("admenu-rules: resist %g importedDamage %g upgrade %g\n", AD_Resists(standIn),
		// ad_Resist_Damage(standIn, ad_IT_NAILS, 10), AD_WeaponUpgraded(standIn, upInst, ad_IT_UPGRADE_AXE)));
		t0 = qc::AD_Resists (Ent (standIn));
		t1 = qc::ad_Resist_Damage (Ent (standIn), G->FL_ONGROUND_, 10.0f);
		bi::bprint (
		    bi::sprintf (qstr::admenu_rules_resist_g_importeddamage_g,
		                 t0,
		                 t1,
		                 qc::AD_WeaponUpgraded (Ent (standIn), Ent (upInst), G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_)));
		// remove(standIn);
		bi::remove (Ent (standIn));
		// remove(upInst);
		bi::remove (Ent (upInst));
		// float kind = 0;
		kind = 0.0f;
		// while(kind < 4)
		for (;;)
		{
			frame.loop ();
			if (!(kind < 4.0f))
				break;
			// float big = 0;
			big = 0.0f;
			// while(big < 2)
			for (;;)
			{
				frame.loop ();
				if (!(big < 2.0f))
					break;
				// entity box = spawn();
				box = bi::spawn ().ofs ();
				// self = box;
				G->self = Ent (box);
				// box.spawnflags = big;
				Ent (box).set (&qfields::spawnflags, big);
				// setorigin(box, p.origin + '0 0 64'); // The player's verified floor; narrow AD corridors cannot fit a sideways row.
				bi::setorigin (Ent (box), E (p)->origin + glm::vec3 (0.0f, 0.0f, 64.0f));
				// if(kind == 0) item_shells();
				switch (qcpp_case (kind))
				{
					case 0:
						qc::item_shells (game::self ());
						// else if(kind == 1) item_spikes();
						break;
					case 1:
						qc::item_spikes (game::self ());
						// else if(kind == 2) item_rockets();
						break;
					case 2:
						qc::item_rockets (game::self ());
						// else item_cells();
						break;
					default:
						qc::item_cells (game::self ());
						// entity report = spawn();
						break;
				}
				report = bi::spawn ().ofs ();
				// report.enemy = box;
				Ent (report).set (&qfields::enemy, Ent (box));
				// report.weapon = kind;
				Ent (report).set (&qfields::weapon, kind);
				// report.count = big;
				Ent (report).set (&qfields::count, big);
				// report.think = AD_MenuAmmoReport;
				Ent (report).set (&qfields::think, G->AD_MenuAmmoReport);
				// report.nextthink = time + 0.9;
				Ent (report).set (&qfields::nextthink, G->time + 0.899999976f);
				// big = big + 1;
				big = big + 1.0f;
			}
			// }
			// kind = kind + 1;
			kind = kind + 1.0f;
		}
		// }
		// self = os;
		G->self = Ent (os);
		// bprint(sprintf("admenu-hands: main %g off %g %s %s\n", p.weaponmodel == mainBefore,
		// p.weaponmodel2 == offBefore, p.weaponmodel, p.weaponmodel2));
		bi::bprint (bi::sprintf (qstr::admenu_hands_main_g_off_g,
		                         float (QCPP_SEQ (E (p)->weaponmodel, mainBefore)),
		                         float (QCPP_SEQ (E (p)->weaponmodel2, offBefore)),
		                         E (p)->weaponmodel.bits (),
		                         E (p)->weaponmodel2.bits ()));
		// return;
		return;
	}
	// if(request == 130) { AD_ProjHitTest(request, p); return; } // every projectile's one path: vr_projhit_test.qc
	if (request == 130.0f)
	{
		qc::AD_ProjHitTest (request, p);
		return;
	}
	// if(request >= 50 && request <= 60)
	if ((request >= 50.0f) && (request <= 60.0f))
	{
		// AD_ShotsTest(request, p);
		qc::AD_ShotsTest (request, p);
		// return;
		return;
	}
	// if(request >= 40 && request <= 42)
	if ((request >= 40.0f) && (request <= 42.0f))
	{
		// self = p;
		G->self = p;
		// float wid = request == 40 ? WID_SHOTGUN : (request == 41 ? WID_SUPER_SHOTGUN : WID_GRUNTGUN);
		if (request == 40.0f)
		{
			ternary = 4.0f;
		}
		else
		{
			if (request == 41.0f)
			{
				ternary_77515 = 5.0f;
			}
			else
			{
				ternary_77515 = 15.0f;
			}
			ternary = ternary_77515;
		}
		wid = ternary;
		// VRGiveEntWeapon(p, cVR_MainHand, wid, 0, WeaponIdToBaseClipSize(wid));
		F (OFS_RETURN) = qc::WeaponIdToBaseClipSize (wid);
		qc::VRGiveEntWeapon (p, G->TRUE_, wid, 0.0f, F (OFS_RETURN));
		// W_SetCurrentAmmoFor(cVR_MainHand);
		qc::W_SetCurrentAmmoFor (game::self (), G->TRUE_);
		// vector dir = v_forward;
		dir = G->v_forward;
		// dir_z = 0;
		dir.z = 0.0f;
		// dir = normalize(dir);
		dir = qbi::normalize (dir);
		// vector muzzle = p.origin + dir * 32 + '0 0 24';
		muzzle = (E (p)->origin + (dir * 32.0f)) + glm::vec3 (0.0f, 0.0f, 24.0f);
		// float distance = cvar_hget(cvarh_scratch1);
		distance = qbi::cvar_hget (G->cvarh_scratch1);
		// if(distance <= 0) distance = 128;
		if (distance <= 0.0f)
		{
			distance = 128.0f;
		}
		// entity g = AD_TestSpawn("monster_army", ad_monster_army, muzzle + dir * distance);
		g_ = qc::AD_TestSpawn (qstr::monster_army, G->ad_monster_army, muzzle + (dir * distance)).ofs ();
		// setmodel(g, g.mdl);
		bi::setmodel (Ent (g_), E (g_)->mdl);
		// setsize(g, '-16 -16 -24', '16 16 32');
		bi::setsize (Ent (g_), glm::vec3 (-16.0f, -16.0f, -24.0f), glm::vec3 (16.0f, 16.0f, 32.0f));
		// g.solid = SOLID_SLIDEBOX;
		Ent (g_).set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// g.movetype = MOVETYPE_NONE;
		Ent (g_).set (&qfields::movetype, 0.0f);
		// g.health = 10000;
		Ent (g_).set (&qfields::health, 10000.0f);
		// g.think = SUB_Null;
		Ent (g_).set (&qfields::think, G->SUB_Null);
		// g.nextthink = -1;
		Ent (g_).set (&qfields::nextthink, -1.0f);
		// entity report = spawn();
		report_77524 = bi::spawn ().ofs ();
		// report.enemy = g;
		Ent (report_77524).set (&qfields::enemy, Ent (g_));
		// report.weapon = wid;
		Ent (report_77524).set (&qfields::weapon, wid);
		// report.speed = distance;
		Ent (report_77524).set (&qfields::speed, distance);
		// report.think = AD_TestPelletReport;
		Ent (report_77524).set (&qfields::think, G->AD_TestPelletReport);
		// report.nextthink = time + 0.8;
		Ent (report_77524).set (&qfields::nextthink, G->time + 0.800000012f);
		// g.ad_th_pain = AD_TestPelletPain;
		Ent (g_).set (&qfields::ad_th_pain, G->AD_TestPelletPain);
		// g.ad_th_run = g.ad_th_stand = g.ad_th_walk = g.ad_th_missile = SUB_Null;
		Ent (g_).set (&qfields::ad_th_missile, G->SUB_Null);
		Ent (g_).set (&qfields::ad_th_walk, G->SUB_Null);
		Ent (g_).set (&qfields::ad_th_stand, G->SUB_Null);
		Ent (g_).set (&qfields::ad_th_run, G->SUB_Null);
		// g.takedamage = DAMAGE_AIM;
		Ent (g_).set (&qfields::takedamage, G->VR_ATT_DAGGER_);
		// g.weapon = wid;
		Ent (g_).set (&qfields::weapon, wid);
		// g.speed = distance;
		Ent (g_).set (&qfields::speed, distance);
		// setorigin(g, g.origin);
		bi::setorigin (Ent (g_), E (g_)->origin);
		// traceline(muzzle, muzzle + dir * distance, MOVE_HITMODEL, p);
		bi::traceline (muzzle, muzzle + (dir * distance), G->FL_ONGROUND_, p);
		// dir, trace_fraction, trace_ent.classname, g.solid, g.flags));
		bi::bprint (bi::sprintf (qstr::adhits_source_v_target_v_dir,
		                         muzzle,
		                         E (g_)->origin,
		                         dir,
		                         G->trace_fraction,
		                         E (G->trace_ent)->classname.bits (),
		                         E (g_)->solid,
		                         E (g_)->flags));
		// vr_pellet_damage = wid == WID_GRUNTGUN ? cvar_hget(cvarh_vr_gruntgun_damage) : 4;
		if (wid == 15.0f)
		{
			t0 = qbi::cvar_hget (G->cvarh_vr_gruntgun_damage);
			ternary_77525 = t0;
		}
		else
		{
			ternary_77525 = 4.0f;
		}
		G->vr_pellet_damage = ternary_77525;
		// AD_FirePellets(cVR_MainHand, wid == WID_GRUNTGUN ? 1 : (wid == WID_SHOTGUN ? 6 : 14), dir,
		if (wid == 15.0f)
		{
			ternary_77526 = 1.0f;
		}
		else
		{
			if (wid == 4.0f)
			{
				ternary_77527 = 6.0f;
			}
			else
			{
				ternary_77527 = 14.0f;
			}
			ternary_77526 = ternary_77527;
			// wid == WID_GRUNTGUN ? VR_BURST_SPREAD : '0.01 0.01 0', muzzle);
		}
		if (wid == 15.0f)
		{
			ternary_77528 = G->VR_BURST_SPREAD_;
		}
		else
		{
			ternary_77528 = glm::vec3 (0.00999999978f, 0.00999999978f, 0.0f);
		}
		qc::AD_FirePellets (game::self (), G->TRUE_, ternary_77526, dir, ternary_77528, muzzle);
		// vr_pellet_damage = 0;
		G->vr_pellet_damage = 0.0f;
		// self = os;
		G->self = Ent (os);
		// return;
		return;
	}
	// if(request == 198)
	if (request == 198.0f)
	{
		// VR_Test_BeginFlags("adrepl", VR_TEST_LOUD);
		qc::VR_Test_BeginFlags (qstr::adrepl, G->TRUE_);
		// makevectors([0, p.v_angle_y, 0]);
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->v_angle.y);
		// vector at = p.origin + v_forward * 160;
		at = E (p)->origin + (G->v_forward * 160.0f);
		// float scope = VR_AGR_InScope();
		scope = qc::VR_AGR_InScope ();
		// VR_Test_Check(scope && vr_agr_made > 0, sprintf("the map's own grunts replaced (AD rules %g, campaign %g, in scope %g, %g made)",
		t0 = scope && (G->vr_agr_made > 0.0f);
		// AD_Rules(), cvar_hget(cvarh_vr_campaign), scope, vr_agr_made));
		t1 = qc::AD_Rules ();
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_campaign);
		bi::sprintf (qstr::the_map_s_own_grunts_replaced, t1, F (OFS_RETURN), scope, G->vr_agr_made);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// entity g1 = AD_TestSpawn("monster_army", monster_army, at);
		g1 = qc::AD_TestSpawn (qstr::monster_army, G->monster_army, at).ofs ();
		// VR_Test_Check(g1.vr_ag, "a plain monster_army armed");
		qc::VR_Test_Check (E (g1)->vr_ag, qstr::a_plain_monster_army_armed);
		// entity k1 = AD_TestSpawn("monster_hell_knight", monster_hell_knight, at + v_right * 80);
		k1 = qc::AD_TestSpawn (qstr::monster_hell_knight, G->monster_hell_knight, at + (G->v_right * 80.0f)).ofs ();
		// VR_Test_Check(k1.vr_ag || !cvar_hget(cvarh_vr_agdknight), "a plain monster_hell_knight armed");
		t0 = E (k1)->vr_ag;
		t1 = t0 != 0.0f;
		if (!QI (t1))
		{
			t1 = !qbi::cvar_hget (G->cvarh_vr_agdknight);
		}
		qc::VR_Test_Check (float (t0 || t1), qstr::a_plain_monster_hell_knight_armed);
		// entity k2 = spawn();
		k2 = bi::spawn ().ofs ();
		// k2.classname = "monster_hell_knight";
		Ent (k2).set (&qfields::classname, qstr::monster_hell_knight);
		// k2.spawnflags = 8192; // (AD's MON_POINT_KNIGHT)
		Ent (k2).set (&qfields::spawnflags, 8192.0f);
		// setorigin(k2, at - v_right * 80);
		bi::setorigin (Ent (k2), at - (G->v_right * 80.0f));
		// self = k2;
		G->self = Ent (k2);
		// monster_hell_knight();
		qc::monster_hell_knight ();
		// self = os;
		G->self = Ent (os);
		// VR_Test_Check(!k2.vr_ag, "AD's point knight (spawnflags 8192) skipped");
		qc::VR_Test_Check (float (!E (k2)->vr_ag), qstr::ad_s_point_knight_spawnflags_8192);
		// entity r1 = AD_TestSpawn("monster_army_rocket", ad_monster_army_rocket, at + v_forward * 80);
		r1 = qc::AD_TestSpawn (qstr::monster_army_rocket, G->ad_monster_army_rocket, at + (G->v_forward * 80.0f)).ofs ();
		// VR_Test_Check((r1.vr_ag != 0) == (cvar_hget(cvarh_vr_agrunt_repl_variants) != 0),
		t0 = E (r1)->vr_ag != 0.0f;
		t1 = qbi::cvar_hget (G->cvarh_vr_agrunt_repl_variants) != 0.0f;
		t0 = t0 == t1;
		// sprintf("AD's rocket soldier (monster_army_rocket) armed as vr_agrunt_repl_variants says (%g)", r1.vr_ag));
		bi::sprintf (qstr::ad_s_rocket_soldier_monster_army, E (r1)->vr_ag);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_Test_Verdict();
		qc::VR_Test_Verdict ();
		// return;
		return;
	}
	// if(request == 44)
	if (request == 44.0f)
	{
		// self = p;
		G->self = p;
		// VRGiveEntWeapon(p, cVR_MainHand, WID_SHOTGUN, 0, 6);
		qc::VRGiveEntWeapon (p, G->TRUE_, 4.0f, 0.0f, 6.0f);
		// W_SetCurrentAmmoFor(cVR_MainHand);
		qc::W_SetCurrentAmmoFor (game::self (), G->TRUE_);
		// VRGiveEntWeapon(p, cVR_OffHand, WID_SUPER_SHOTGUN, 0, 2);
		qc::VRGiveEntWeapon (p, G->cVR_OffHand, 5.0f, 0.0f, 2.0f);
		// W_SetCurrentAmmoFor(cVR_OffHand);
		qc::W_SetCurrentAmmoFor (game::self (), G->cVR_OffHand);
		// string offModel = p.weaponmodel2;
		offModel = E (p)->weaponmodel2.id ();
		// string model = p.weaponmodel;
		model = E (p)->weaponmodel.id ();
		// float wid = p.weapon;
		wid_77541 = E (p)->weapon;
		// ad_W_SetCurrentAmmo(p);
		qc::ad_W_SetCurrentAmmo (p);
		// bprint(sprintf("adhits: ammo update wid %g -> %g model %s -> %s\n", wid, p.weapon, model, p.weaponmodel));
		bi::bprint (
		    bi::sprintf (qstr::adhits_ammo_update_wid_g_g, wid_77541, E (p)->weapon, model, E (p)->weaponmodel.bits ()));
		// bprint(sprintf("adhits: off hand wid %g model %s -> %s\n", p.weapon2, offModel, p.weaponmodel2));
		bi::bprint (bi::sprintf (qstr::adhits_off_hand_wid_g_model, E (p)->weapon2, offModel, E (p)->weaponmodel2.bits ()));
		// self = os;
		G->self = Ent (os);
		// return;
		return;
	}
	// if(request == 10)
	if (request == 10.0f)
	{
		// AD_TestTouch(AD_TestSpawn("item_artifact_lavashield", ad_item_artifact_lavashield, ahead), p);
		qc::AD_TestTouch (Ent (QI (qc::AD_TestSpawn (qstr::item_artifact_lavashield, G->ad_item_artifact_lavashield, ahead)
		                               .bits ())),
		                  p);
		// AD_TestTouch(AD_TestSpawn("item_artifact_airtank", ad_item_artifact_airtank, ahead), p);
		qc::AD_TestTouch (Ent (QI (qc::AD_TestSpawn (qstr::item_artifact_airtank, G->ad_item_artifact_airtank, ahead).bits ())),
		                  p);
		// AD_TestTouch(AD_TestSpawn("item_artifact_blastbelt", ad_item_artifact_blastbelt, ahead), p);
		qc::AD_TestTouch (Ent (QI (
		                      qc::AD_TestSpawn (qstr::item_artifact_blastbelt, G->ad_item_artifact_blastbelt, ahead).bits ())),
		                  p);
		// AD_TestTouch(AD_TestSpawn("item_artifact_jumpboots", ad_item_artifact_jumpboots, ahead), p);
		qc::AD_TestTouch (Ent (QI (
		                      qc::AD_TestSpawn (qstr::item_artifact_jumpboots, G->ad_item_artifact_jumpboots, ahead).bits ())),
		                  p);
		// AD_TestTouch(AD_TestSpawn("item_artifact_sharp_shooter", ad_item_artifact_sharp_shooter, ahead), p);
		qc::AD_TestTouch (Ent (QI (qc::AD_TestSpawn (qstr::item_artifact_sharp_shooter, G->ad_item_artifact_sharp_shooter, ahead)
		                               .bits ())),
		                  p);
		// self = p;
		G->self = p;
		// AD_ArtifactsTick();
		qc::AD_ArtifactsTick (game::self ());
		// self = os;
		G->self = Ent (os);
		// p.ad_moditems & (ad_IT_ARTLAVASHIELD | ad_IT_ARTAIRTANK | ad_IT_ARTBLASTBELT | ad_IT_ARTJUMPBOOTS | ad_IT_ARTSHARP | ad_IT_ARTPIERCE),
		// p.vr_ad_hud, p.vr_ad_hudtime, (p.items & IT_QUAD) != 0, p.ad_sharpshoot_finished - time,
		// p.ad_jumpboots_airmax, p.ad_jumpboots_height));
		bi::bprint (bi::sprintf (qstr::adrules_artifacts_moditems_g_hud_g,
		                         (float)((int)E (p)->ad_moditems & (int)8257536.0f),
		                         E (p)->vr_ad_hud,
		                         E (p)->vr_ad_hudtime,
		                         float ((float)((int)E (p)->items & (int)G->QVR_VRBITS0_MAINHAND_PRIMARY_) != 0.0f),
		                         E (p)->ad_sharpshoot_finished - G->time,
		                         E (p)->ad_jumpboots_airmax,
		                         E (p)->ad_jumpboots_height));
		// return;
		return;
	}
	// if(request == 11)
	if (request == 11.0f)
	{
		// self = p;
		G->self = p;
		// vector sg = AD_SharpSpread('0.04 0.04 0');
		sg = qc::AD_SharpSpread (game::self (), glm::vec3 (0.0399999991f, 0.0399999991f, 0.0f));
		// vector ssg = AD_SharpSpread('0.14 0.08 0');
		ssg = qc::AD_SharpSpread (game::self (), glm::vec3 (0.140000001f, 0.0799999982f, 0.0f));
		// self = os;
		G->self = Ent (os);
		// entity boom = spawn();
		boom = bi::spawn ().ofs ();
		// setorigin(boom, p.origin + v_forward * 32);
		bi::setorigin (Ent (boom), E (p)->origin + (G->v_forward * 32.0f));
		// float h0 = p.health, a0 = p.armorvalue;
		h0 = E (p)->health;
		a0 = E (p)->armorvalue;
		// vector v0 = p.velocity;
		v0 = E (p)->velocity;
		// T_RadiusDamage(boom, world, 40, world);
		qc::T_RadiusDamage (Ent (boom), G->world, 40.0f, G->world);
		// float beltHealth = p.health - h0, beltArmor = p.armorvalue - a0, beltPush = vlen(p.velocity - v0);
		beltHealth = E (p)->health - h0;
		beltArmor = E (p)->armorvalue - a0;
		beltPush = qbi::vlen (E (p)->velocity - v0);
		// ad_ResetPowerBlastbelt(p, 0);
		qc::ad_ResetPowerBlastbelt (p, 0.0f);
		// h0 = p.health;
		h0 = E (p)->health;
		// T_RadiusDamage(boom, world, 40, world);
		qc::T_RadiusDamage (Ent (boom), G->world, 40.0f, G->world);
		// float bareHealth = p.health - h0;
		bareHealth = E (p)->health - h0;
		// remove(boom);
		bi::remove (Ent (boom));
		// p.air_finished = time;
		p.set (&qfields::air_finished, G->time);
		// self = p;
		G->self = p;
		// AD_ArtifactsTick();
		qc::AD_ArtifactsTick (game::self ());
		// float air = p.air_finished - time;
		air = E (p)->air_finished - G->time;
		// p.flags = (p.flags - (p.flags & FL_ONGROUND)) | FL_JUMPRELEASED;
		t0 = (float)((int)(E (p)->flags - (float)((int)E (p)->flags & (int)G->FL_ONGROUND_)) |
		             (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
		p.set (&qfields::flags, t0);
		// p.velocity = '0 0 0';
		p.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// AD_JumpBoots();
		qc::AD_JumpBoots (game::self ());
		// float jump1 = p.velocity_z;
		jump1 = E (p)->velocity.z;
		// p.flags = p.flags | FL_JUMPRELEASED;
		p.set (&qfields::flags, (float)((int)E (p)->flags | (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_));
		// p.velocity = '0 0 0';
		p.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// AD_JumpBoots();
		qc::AD_JumpBoots (game::self ());
		// float jump2 = p.velocity_z;
		jump2 = E (p)->velocity.z;
		// self = os;
		G->self = Ent (os);
		// beltArmor, beltPush, bareHealth));
		bi::bprint (
		    bi::sprintf (qstr::adrules_effects_sharp_v_v_belt, sg, ssg, beltHealth, beltArmor, beltPush, bareHealth));
		// bprint(sprintf(" lava %g air %.0f jumps %g %g\n", AD_LavaShieldOn(p), air, jump1, jump2));
		bi::bprint (bi::sprintf (qstr::lava_g_air_0f_jumps_g, qc::AD_LavaShieldOn (p), air, jump1, jump2));
		// return;
		return;
	}
	// if(request == 12)
	if (request == 12.0f)
	{
		// ad_ResetPowerSharp(p, 0);
		qc::ad_ResetPowerSharp (p, 0.0f);
		// AD_TestTouch(AD_TestSpawn("item_artifact_nail_piercer", ad_item_artifact_nail_piercer, ahead), p);
		qc::AD_TestTouch (Ent (QI (qc::AD_TestSpawn (qstr::item_artifact_nail_piercer, G->ad_item_artifact_nail_piercer, ahead)
		                               .bits ())),
		                  p);
		// vector flat = v_forward;
		flat = G->v_forward;
		// flat_z = 0;
		flat.z = 0.0f;
		// flat = normalize(flat);
		flat = qbi::normalize (flat);
		// vr_ad_test_a = AD_TestSpawn("monster_army", monster_army, p.origin + flat * 96);
		G->vr_ad_test_a = qc::AD_TestSpawn (qstr::monster_army, G->monster_army, E (p)->origin + (flat * 96.0f));
		// vr_ad_test_b = AD_TestSpawn("monster_army", monster_army, p.origin + flat * 168);
		G->vr_ad_test_b = qc::AD_TestSpawn (qstr::monster_army, G->monster_army, E (p)->origin + (flat * 168.0f));
		// vr_ad_test_a.ideal_yaw = vr_ad_test_b.ideal_yaw = vectoyaw(flat * -1);
		bi::vectoyaw (flat * -1.0f);
		G->vr_ad_test_b.set (&qfields::ideal_yaw, F (OFS_RETURN));
		G->vr_ad_test_a.set (&qfields::ideal_yaw, F (OFS_RETURN));
		// vr_ad_test_a.takedamage = vr_ad_test_b.takedamage = DAMAGE_AIM;
		G->vr_ad_test_b.set (&qfields::takedamage, G->VR_ATT_DAGGER_);
		G->vr_ad_test_a.set (&qfields::takedamage, G->VR_ATT_DAGGER_);
		// self = p;
		G->self = p;
		// entity n = launch_spike(p.origin + flat * 40, flat);
		n = qc::launch_spike (E (p)->origin + (flat * 40.0f), flat).ofs ();
		// self = os;
		G->self = Ent (os);
		// n.velocity = flat * 1000;
		Ent (n).set (&qfields::velocity, flat * 1000.0f);
		// bprint(sprintf("adrules: piercer %g grunts %g %g fired\n", (p.ad_moditems & ad_IT_ARTPIERCE) != 0,
		// vr_ad_test_a.health, vr_ad_test_b.health));
		bi::bprint (bi::sprintf (qstr::adrules_piercer_g_grunts_g_g,
		                         float ((float)((int)E (p)->ad_moditems & (int)G->QVR_VRBITS0_MAINHAND_PRIMARY_) != 0.0f),
		                         E (G->vr_ad_test_a)->health,
		                         E (G->vr_ad_test_b)->health));
		// return;
		return;
	}
	// if(request == 13)
	if (request == 13.0f)
	{
		// bprint(sprintf("adrules: pierced grunts %g %g\n", vr_ad_test_a.health, vr_ad_test_b.health));
		bi::bprint (
		    bi::sprintf (qstr::adrules_pierced_grunts_g_g_nl, E (G->vr_ad_test_a)->health, E (G->vr_ad_test_b)->health));
		// vr_ad_test_a.health = vr_ad_test_b.health = -1;
		G->vr_ad_test_b.set (&qfields::health, -1.0f);
		G->vr_ad_test_a.set (&qfields::health, -1.0f);
		// VR_Scene_Remove(vr_ad_test_a);
		qc::VR_Scene_Remove (G->vr_ad_test_a);
		// VR_Scene_Remove(vr_ad_test_b);
		qc::VR_Scene_Remove (G->vr_ad_test_b);
		// return;
		return;
	}
	// if(request == 20)
	if (request == 20.0f)
	{
		// entity k = spawn();
		k = bi::spawn ().ofs ();
		// k.classname = "item_keyx";
		Ent (k).set (&qfields::classname, qstr::item_keyx);
		// k.mdl = "progs/w_g_key.mdl";
		Ent (k).set (&qfields::mdl, qstr::progs_w_g_key_mdl);
		// k.spawnflags = ad_ITEM_CKEY1;
		Ent (k).set (&qfields::spawnflags, G->TRUE_);
		// k.skin = 2;
		Ent (k).set (&qfields::skin, 2.0f);
		// setorigin(k, ahead);
		bi::setorigin (Ent (k), ahead);
		// self = k;
		G->self = Ent (k);
		// ad_item_keyx();
		qc::ad_item_keyx ();
		// self = os;
		G->self = Ent (os);
		// AD_TestTouch(k, p);
		qc::AD_TestTouch (Ent (k), p);
		// self = p;
		G->self = p;
		// AD_ArtifactsTick();
		qc::AD_ArtifactsTick (game::self ());
		// self = os;
		G->self = Ent (os);
		// bprint(sprintf("adrules: custom key %g name %s hud %g keys %g\n", (p.ad_moditems & ad_IT_CKEY1) != 0,
		// p.ad_ckeyname1, p.vr_ad_hud & 7680, p.vr_ad_hudkeys));
		bi::bprint (
		    bi::sprintf (qstr::adrules_custom_key_g_name_s,
		                 float ((float)((int)E (p)->ad_moditems & (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_) != 0.0f),
		                 E (p)->ad_ckeyname1.bits (),
		                 (float)((int)E (p)->vr_ad_hud & (int)7680.0f),
		                 E (p)->vr_ad_hudkeys));
		// return;
		return;
	}
	// if(request == 14)
	if (request == 14.0f)
	{
		// entity pyro = spawn();
		pyro = bi::spawn ().ofs ();
		// pyro.classname = "ad_test_pyro";
		Ent (pyro).set (&qfields::classname, qstr::ad_test_pyro);
		// self = pyro;
		G->self = Ent (pyro);
		// ad_BurnDeBuff(p);
		qc::ad_BurnDeBuff (game::self (), p);
		// self = os;
		G->self = Ent (os);
		// remove(pyro);
		bi::remove (Ent (pyro));
		// vr_ad_test_health = p.health;
		G->vr_ad_test_health = E (p)->health;
		// bprint(sprintf("adrules: burning %g ad %g for %.1f s; ad counters %g %g\n", AD_Burning(p),
		F (OFS_RETURN) = qc::AD_Burning (p);
		// p.burn_fire.vr_ad_burn, p.burn_fire.burn_end - time, p.ad_burning, p.ad_burning_qty));
		bi::bprint (bi::sprintf (qstr::adrules_burning_g_ad_g_for,
		                         F (OFS_RETURN),
		                         E (E (p)->burn_fire)->vr_ad_burn,
		                         E (E (p)->burn_fire)->burn_end - G->time,
		                         E (p)->ad_burning,
		                         E (p)->ad_burning_qty));
		// return;
		return;
	}
	// if(request == 15)
	if (request == 15.0f)
	{
		// bprint(sprintf("adrules: burnt %g health lost; burning %g hud %g\n", vr_ad_test_health - p.health, AD_Burning(p),
		t0 = G->vr_ad_test_health - E (p)->health;
		F (OFS_RETURN) = qc::AD_Burning (p);
		// p.vr_ad_hud));
		bi::bprint (bi::sprintf (qstr::adrules_burnt_g_health_lost_burning, t0, F (OFS_RETURN), E (p)->vr_ad_hud));
		// return;
		return;
	}
	// if(request == 16)
	if (request == 16.0f)
	{
		// ad_PoisonDeBuff(p);
		qc::ad_PoisonDeBuff (p);
		// vr_ad_test_health = p.health;
		G->vr_ad_test_health = E (p)->health;
		// bprint(sprintf("adrules: poisoned %g for %g\n", p.ad_poisoned, p.ad_poisoned_qty));
		bi::bprint (bi::sprintf (qstr::adrules_poisoned_g_for_g_nl, E (p)->ad_poisoned, E (p)->ad_poisoned_qty));
		// return;
		return;
	}
	// if(request == 17)
	if (request == 17.0f)
	{
		// bprint(sprintf("adrules: poison %g health lost; poisoned %g hud %g\n", vr_ad_test_health - p.health,
		// p.ad_poisoned, p.vr_ad_hud));
		bi::bprint (bi::sprintf (qstr::adrules_poison_g_health_lost_poisoned,
		                         G->vr_ad_test_health - E (p)->health,
		                         E (p)->ad_poisoned,
		                         E (p)->vr_ad_hud));
		// return;
		return;
	}
	// if(request == 18)
	if (request == 18.0f)
	{
		// vr_ad_test_health = p.health;
		G->vr_ad_test_health = E (p)->health;
		// entity claw = spawn();
		claw = bi::spawn ().ofs ();
		// self = claw;
		G->self = Ent (claw);
		// ad_BleedDeBuff(p);
		qc::ad_BleedDeBuff (p);
		// self = os;
		G->self = Ent (os);
		// remove(claw);
		bi::remove (Ent (claw));
		// p.health, p.ad_bleeding_qty));
		bi::bprint (bi::sprintf (qstr::adrules_bleeding_g_health_g_g,
		                         E (p)->ad_bleeding,
		                         G->vr_ad_test_health,
		                         E (p)->health,
		                         E (p)->ad_bleeding_qty));
		// return;
		return;
	}
	// if(request == 19)
	if (request == 19.0f)
	{
		// p.ad_bleeding, p.vr_ad_hud));
		bi::bprint (bi::sprintf (qstr::adrules_bled_health_g_was_g,
		                         E (p)->health,
		                         G->vr_ad_test_health,
		                         E (p)->ad_bleeding,
		                         E (p)->vr_ad_hud));
		// return;
		return;
	}
	// if(request == 21)
	if (request == 21.0f)
	{
		// entity g = AD_TestSpawn("monster_army", monster_army, ahead);
		g__77568 = qc::AD_TestSpawn (qstr::monster_army, G->monster_army, ahead).ofs ();
		// g.health = 200;
		Ent (g__77568).set (&qfields::health, 200.0f);
		// g.takedamage = DAMAGE_AIM;
		Ent (g__77568).set (&qfields::takedamage, G->VR_ATT_DAGGER_);
		// g.ad_resist_shells = 0.5;
		Ent (g__77568).set (&qfields::ad_resist_shells, 0.5f);
		// g.ad_resist_nails = 1;
		Ent (g__77568).set (&qfields::ad_resist_nails, 1.0f);
		// g.ad_resist_rockets = -0.5;
		Ent (g__77568).set (&qfields::ad_resist_rockets, -0.5f);
		// entity nail = spawn();
		nail = bi::spawn ().ofs ();
		// nail.classname = "spike";
		Ent (nail).set (&qfields::classname, qstr::spike);
		// entity rocket = spawn();
		rocket = bi::spawn ().ofs ();
		// rocket.classname = "missile";
		Ent (rocket).set (&qfields::classname, qstr::missile);
		// float h = g.health;
		h = E (g__77568)->health;
		// VR_Hit_Begin(QVR_HITKIND_SHOT, cVR_MainHand, '0 0 0', v_forward);
		qc::VR_Hit_Begin (G->AID_LAVA_NAILS_, G->TRUE_, glm::vec3 (0.0f, 0.0f, 0.0f), G->v_forward);
		// T_Damage(g, p, p, 10);
		qc::T_Damage (Ent (g__77568), p, p, 10.0f);
		// VR_Hit_End();
		qc::VR_Hit_End ();
		// float dShot = h - g.health;
		dShot = h - E (g__77568)->health;
		// h = g.health;
		h = E (g__77568)->health;
		// T_Damage(g, nail, p, 10);
		qc::T_Damage (Ent (g__77568), Ent (nail), p, 10.0f);
		// float dNail = h - g.health;
		dNail = h - E (g__77568)->health;
		// h = g.health;
		h = E (g__77568)->health;
		// VR_Hit_Begin(QVR_HITKIND_MELEE, cVR_MainHand, '0 0 0', v_forward);
		qc::VR_Hit_Begin (G->TRUE_, G->TRUE_, glm::vec3 (0.0f, 0.0f, 0.0f), G->v_forward);
		// T_Damage(g, p, p, 10);
		qc::T_Damage (Ent (g__77568), p, p, 10.0f);
		// VR_Hit_End();
		qc::VR_Hit_End ();
		// float dBlow = h - g.health;
		dBlow = h - E (g__77568)->health;
		// h = g.health;
		h = E (g__77568)->health;
		// T_Damage(g, rocket, p, 10);
		qc::T_Damage (Ent (g__77568), Ent (rocket), p, 10.0f);
		// float dRocket = h - g.health;
		dRocket = h - E (g__77568)->health;
		// h = g.health;
		h = E (g__77568)->health;
		// vr_ad_ammo = AD_AMMO_CELLS;
		G->vr_ad_ammo = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
		// T_Damage(g, p, p, 10);
		qc::T_Damage (Ent (g__77568), p, p, 10.0f);
		// vr_ad_ammo = 0;
		G->vr_ad_ammo = 0.0f;
		// float dBolt = h - g.health;
		dBolt = h - E (g__77568)->health;
		// entity standIn = spawn();
		standIn_77577 = bi::spawn ().ofs ();
		// standIn.ad_classtype = ad_CT_MONDKNIGHT;
		Ent (standIn_77577).set (&qfields::ad_classtype, G->ad_CT_MONDKNIGHT);
		// standIn.ad_resist_nails = 0.5;
		Ent (standIn_77577).set (&qfields::ad_resist_nails, 0.5f);
		// float adOne = AD_Resist(standIn, nail, p, 10, FALSE);
		adOne = qc::AD_Resist (Ent (standIn_77577), Ent (nail), p, 10.0f, G->cVR_OffHand);
		// standIn.ad_classtype = 0;
		Ent (standIn_77577).set (&qfields::ad_classtype, 0.0f);
		// float ourOne = AD_Resist(standIn, nail, p, 10, FALSE);
		ourOne = qc::AD_Resist (Ent (standIn_77577), Ent (nail), p, 10.0f, G->cVR_OffHand);
		// bprint(sprintf("adrules: resist rules %g shot %g nail %g blow %g rocket %g bolt %g;", AD_Rules(),
		// dShot, dNail, dBlow, dRocket, dBolt));
		bi::bprint (bi::sprintf (qstr::adrules_resist_rules_g_shot_g, qc::AD_Rules (), dShot, dNail, dBlow, dRocket, dBolt));
		// bprint(sprintf(" AD's %g ours %g\n", adOne, ourOne));
		bi::bprint (bi::sprintf (qstr::ad_s_g_ours_g_nl, adOne, ourOne));
		// remove(nail);
		bi::remove (Ent (nail));
		// remove(rocket);
		bi::remove (Ent (rocket));
		// remove(standIn);
		bi::remove (Ent (standIn_77577));
		// g.health = -1;
		Ent (g__77568).set (&qfields::health, -1.0f);
		// VR_Scene_Remove(g);
		qc::VR_Scene_Remove (Ent (g__77568));
		// return;
		return;
	}
	// if(request == 22)
	if (request == 22.0f)
	{
		// self = p;
		G->self = p;
		// float axe = AD_AxeScale(cVR_MainHand);
		axe = qc::AD_AxeScale (G->TRUE_);
		// self = os;
		G->self = Ent (os);
		// bprint(sprintf("adrules: evil %g on %g cvar %g skill %g adskill %g", AD_Evil(), vr_ad_evil_on, cvar_hget(cvarh_vr_ad_evil),
		t0 = qc::AD_Evil ();
		// skill, ad_skill));
		bi::bprint (bi::sprintf (qstr::adrules_evil_g_on_g_cvar,
		                         t0,
		                         G->vr_ad_evil_on,
		                         qbi::cvar_hget (G->cvarh_vr_ad_evil),
		                         G->skill,
		                         G->ad_skill));
		// bprint(sprintf(" health %g/%g mega %g axe %g\n", p.health, p.max_health, VR_MegaHealthCap(p), axe));
		F (OFS_RETURN) = qc::VR_MegaHealthCap (p);
		bi::bprint (bi::sprintf (qstr::health_g_g_mega_g_axe, E (p)->health, E (p)->max_health, F (OFS_RETURN), axe));
		// return;
		return;
	}
	// if(request == 23)
	if (request == 23.0f)
	{
		// VR_AD_SetSkill(4);
		qc::VR_AD_SetSkill (4.0f);
		// float s4 = cvar_hget(cvarh_skill), e4 = cvar_hget(cvarh_vr_ad_evil);
		s4 = qbi::cvar_hget (G->cvarh_skill);
		e4 = qbi::cvar_hget (G->cvarh_vr_ad_evil);
		// VR_AD_SetSkill(1);
		qc::VR_AD_SetSkill (1.0f);
		// bprint(sprintf("adrules: setskill 4 -> skill %g evil %g; 1 -> skill %g evil %g\n", s4, e4, cvar_hget(cvarh_skill),
		// cvar_hget(cvarh_vr_ad_evil)));
		t0 = qbi::cvar_hget (G->cvarh_skill);
		bi::bprint (bi::sprintf (qstr::adrules_setskill_4_skill_g_evil, s4, e4, t0, qbi::cvar_hget (G->cvarh_vr_ad_evil)));
		// return;
		return;
	}
	// if(request == 24)
	if (request == 24.0f)
	{
		// float n = 0;
		n_77583 = 0.0f;
		// entity first = world;
		first = G->world.ofs ();
		// for(entity l = find(world, classname, "trigger_ladder"); l; l = find(l, classname, "trigger_ladder"))
		l = bi::find (G->world, fld::classname, qstr::trigger_ladder).ofs ();
		for (;;)
		{
			frame.loop ();
			if (!l)
				break;
			// n = n + 1;
			n_77583 = n_77583 + 1.0f;
			// if(!first) first = l;
			if (!first)
			{
				first = l;
			}
			// }
			l = bi::find (Ent (l), fld::classname, qstr::trigger_ladder).ofs ();
		}
		// if(!first)
		if (!first)
		{
			// bprint("adrules: ladders 0\n");
			bi::bprint (qstr::adrules_ladders_0_nl);
			// return;
			return;
		}
		// vector mid = (first.absmin + first.absmax) * 0.5;
		mid = (E (first)->absmin + E (first)->absmax) * 0.5f;
		// first.vr_climb_ladder, first.solid));
		bi::bprint (bi::sprintf (qstr::adrules_ladders_g_first_v_v,
		                         n_77583,
		                         E (first)->absmin,
		                         E (first)->absmax,
		                         E (first)->vr_climb_ladder,
		                         E (first)->solid));
		// localcmd(sprintf("vr_climb_try %g %g %g main\n", mid_x, mid_y, mid_z));
		bi::localcmd (bi::sprintf (qstr::vr_climb_try_g_g_g, mid.x, mid.y, mid.z));
		// localcmd(sprintf("vr_climb_try %g %g %g main\n", mid_x, mid_y, first.absmax_z + 64));
		bi::localcmd (bi::sprintf (qstr::vr_climb_try_g_g_g, mid.x, mid.y, E (first)->absmax.z + 64.0f));
		// return;
		return;
	}
	// if(request == 27)
	if (request == 27.0f)
	{
		// VRHasBit(p.vrbits0, QVR_VRBITS0_CROUCHED), p.view_ofs, VR_SightOfs(p), VR_AD_ViewOfs(p), p.headpos - p.origin));
		t3 = !(!(float)((int)E (p)->vrbits0 & (int)8388608.0f));
		v0_77595 = qc::VR_SightOfs (p);
		QSETV (OFS_RETURN, qc::VR_AD_ViewOfs (p));
		bi::bprint (bi::sprintf (qstr::adrules_sight_crouched_g_view_ofs,
		                         t3,
		                         E (p)->view_ofs,
		                         v0_77595,
		                         QV (OFS_RETURN),
		                         E (p)->headpos - E (p)->origin));
		// return;
		return;
	}
	// if(request == 26)
	if (request == 26.0f)
	{
		// entity mon = spawn();
		mon = bi::spawn ().ofs ();
		// mon.spawnflags = 64 | 128 | 32;
		Ent (mon).set (&qfields::spawnflags, 224.0f);
		// entity item = spawn();
		item = bi::spawn ().ofs ();
		// item.spawnflags = 16 | 64;
		Ent (item).set (&qfields::spawnflags, 80.0f);
		// entity art = spawn();
		art = bi::spawn ().ofs ();
		// art.spawnflags = 16;
		Ent (art).set (&qfields::spawnflags, 16.0f);
		// art.ad_classtype = ad_CT_ARTJUMPBOOTS;
		Ent (art).set (&qfields::ad_classtype, G->ad_CT_ARTJUMPBOOTS);
		// VR_Ruleset(), VR_OtherFlags(), VR_SF_Has(mon, VR_SF_MON_DELAYED), VR_SF_Has(mon, VR_SF_MON_ANGRY),
		t0 = qc::VR_Ruleset ();
		t3 = qc::VR_OtherFlags ();
		t4 = qc::VR_SF_Has (Ent (mon), G->TRUE_);
		// VR_SF_Has(mon, VR_SF_MON_NOSPAWNFX), VR_SF_Has(item, VR_SF_ITEM_RESPAWN), VR_SF_Has(item, VR_SF_STARTOFF)));
		t5 = qc::VR_SF_Has (Ent (mon), G->VR_ATT_DAGGER_);
		t6 = qc::VR_SF_Has (Ent (mon), G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		t7 = qc::VR_SF_Has (Ent (item), G->AID_LAVA_NAILS_);
		bi::bprint (bi::sprintf (qstr::adrules_spawnflags_map_g_other_g,
		                         t0,
		                         t3,
		                         t4,
		                         t5,
		                         t6,
		                         t7,
		                         qc::VR_SF_Has (Ent (item), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)));
		// bprint(sprintf(" AD's artifact %g respawn %g\n", VR_SF_Ruleset(art), VR_SF_Has(art, VR_SF_ITEM_RESPAWN)));
		t0 = qc::VR_SF_Ruleset (Ent (art));
		bi::bprint (bi::sprintf (qstr::ad_s_artifact_g_respawn_g, t0, qc::VR_SF_Has (Ent (art), G->AID_LAVA_NAILS_)));
		// remove(mon);
		bi::remove (Ent (mon));
		// remove(item);
		bi::remove (Ent (item));
		// remove(art);
		bi::remove (Ent (art));
		// return;
		return;
	}
	// if(request == 25)
	if (request == 25.0f)
	{
		// (p.flags & FL_ONGROUND) != 0, p.velocity, p.handpos, p.offhandpos));
		bi::bprint (bi::sprintf (qstr::adrules_player_at_v_onground_g,
		                         E (p)->origin,
		                         float ((float)((int)E (p)->flags & (int)G->FL_ONGROUND_) != 0.0f),
		                         E (p)->velocity,
		                         E (p)->handpos,
		                         E (p)->offhandpos));
		// bprint(sprintf("adrules: eyes view_ofs %v head %v crouched %g box %v..%v\n", p.view_ofs, p.headpos - p.origin,
		// VRHasBit(p.vrbits0, QVR_VRBITS0_CROUCHED), p.mins, p.maxs));
		bi::bprint (bi::sprintf (qstr::adrules_eyes_view_ofs_v_head,
		                         E (p)->view_ofs,
		                         E (p)->headpos - E (p)->origin,
		                         float (!(!(float)((int)E (p)->vrbits0 & (int)8388608.0f))),
		                         E (p)->mins,
		                         E (p)->maxs));
		// return;
		return;
	}
	// bprint(sprintf("adrules: unknown test %g\n", request));
	bi::bprint (bi::sprintf (qstr::adrules_unknown_test_g_nl, request));
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void AD_TestSpawn ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::AD_TestSpawn (Str (I (OFS_PARM0)), game::Fn (I (OFS_PARM1)), QV (OFS_PARM2)).ofs ();
}
void AD_TestTouch ()
{
	float* const qg = qcvm->globals;
	qc::AD_TestTouch (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void AD_TestPelletPain ()
{
	float* const qg = qcvm->globals;
	qc::AD_TestPelletPain (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void AD_TestPelletReport ()
{
	float* const qg = qcvm->globals;
	qc::AD_TestPelletReport (game::self ());
	QCPP_DONEG ();
}
void AD_MenuAmmoReport ()
{
	float* const qg = qcvm->globals;
	qc::AD_MenuAmmoReport (game::self ());
	QCPP_DONEG ();
}
void AD_HealthItemsTest ()
{
	float* const qg = qcvm->globals;
	qc::AD_HealthItemsTest (F (OFS_PARM0), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void AD_BuiltinsCheck ()
{
	float* const qg = qcvm->globals;
	qc::AD_BuiltinsCheck (Str (I (OFS_PARM0)), F (OFS_PARM1), Str (I (OFS_PARM2)));
	QCPP_DONEG ();
}
void AD_BuiltinsCheckF ()
{
	float* const qg = qcvm->globals;
	qc::AD_BuiltinsCheckF (Str (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2));
	QCPP_DONEG ();
}
void AD_BuiltinsSurface ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::AD_BuiltinsSurface (Str (I (OFS_PARM0)), QV (OFS_PARM1), QV (OFS_PARM2), Ent (I (OFS_PARM3))).id ();
}
void AD_BuiltinsShift ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::AD_BuiltinsShift (F (OFS_PARM0), F (OFS_PARM1));
}
void AD_BuiltinsTest ()
{
	float* const qg = qcvm->globals;
	qc::AD_BuiltinsTest (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void AD_RulesTest ()
{
	float* const qg = qcvm->globals;
	qc::AD_RulesTest (F (OFS_PARM0), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
