// vr_ad_test.cpp -- the game code of QuakeC's vr_ad_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "world.h" // (MOVE_)
#include "game_consts.h"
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
#include "vr/vr_weapon_ids.h"

#ifdef QVR_TESTS

namespace
{
namespace fld
{
constexpr int classname = 28;
constexpr int ad_moditems = 3188;
} // namespace fld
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
constexpr int SUB_Null = 879;
constexpr int monster_hell_knight = 5501;
constexpr int monster_army = 6104;
constexpr int ad_item_healthvial = 10517;
constexpr int ad_item_artifact_sharp_shooter = 10570;
constexpr int ad_item_artifact_nail_piercer = 10571;
constexpr int ad_item_artifact_airtank = 10572;
constexpr int ad_item_artifact_lavashield = 10574;
constexpr int ad_item_artifact_blastbelt = 10575;
constexpr int ad_item_artifact_jumpboots = 10576;
constexpr int ad_monster_army = 12708;
constexpr int ad_monster_army_rocket = 12709;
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
	int os = G->self.ofs ();
	int e = bi::spawn ().ofs ();
	Ent (e).set (&qfields::classname, xClass);
	bi::setorigin (Ent (e), xAt);
	G->self = Ent (e);
	QCALLD (xSpawn);
	G->self = Ent (os);
	return Ent (e);
}

// vr_ad_test.qc:35
void AD_TestTouch (Ent e, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_TestTouch);
	int os = G->self.ofs ();
	int oo = G->other.ofs ();
	G->self = e;
	G->other = p;
	QCALLD (E (e)->ad_touch2);
	G->self = Ent (os);
	G->other = Ent (oo);
}

// vr_ad_test.qc:44
void AD_TestPelletPain (Ent, Ent, float)
{
	const FnFrame frame (fnum::AD_TestPelletPain);
}

// vr_ad_test.qc:48
void AD_TestPelletReport (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_TestPelletReport);
	bi::bprint (bi::sprintf (qstr::adhits_wid_g_distance_g_damage,
	                         self->weapon,
	                         self->speed,
	                         10000.0f - E (self->enemy)->health,
	                         E (self->enemy)->model.bits ()));
	bi::remove (self->enemy);
	bi::remove (self);
}

// vr_ad_test.qc:57
void AD_MenuAmmoReport (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_MenuAmmoReport);
	int box = self->enemy.ofs ();
	bi::bprint (bi::sprintf (qstr::admenu_ammo_kind_g_big_g,
	                         self->weapon,
	                         self->count,
	                         E (box)->model.bits (),
	                         E (box)->aflag,
	                         E (box)->vr_rigid));
	bi::bprint (bi::sprintf (qstr::admenu_box_bounds_v_v_origin, E (box)->mins, E (box)->maxs, E (box)->origin));
	bi::remove (Ent (box));
	bi::remove (self);
}

// vr_ad_test.qc:74
void AD_HealthItemsTest (float request, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_HealthItemsTest);
	int os = G->self.ofs ();
	int oo = G->other.ofs ();
	if (request == 142.0f)
	{
		p.set (&qfields::ad_mega_health, 0.0f);
		bi::bprint (bi::sprintf (qstr::adhealth_cap_cleared_g_health_g, E (p)->ad_mega_health, E (p)->health));
		return;
	}
	if (request == 144.0f)
	{
		float clip = qc::VRGetEntWeaponClip (p, qk::cVR_MainHand);
		bi::bprint (bi::sprintf (qstr::adhealth_after_attack_and_jump_clip,
		                         G->vr_ad_test_clip,
		                         clip,
		                         float (clip < G->vr_ad_test_clip),
		                         E (p)->origin.z - G->vr_ad_test_z,
		                         E (p)->health,
		                         E (p)->deadflag));
		return;
	}
	float t90 = qc::VR_MegaHealthCap (p);
	bi::bprint (bi::sprintf (qstr::adhealth_cap_now_g_quake_vr, E (p)->ad_mega_health, t90));
	bi::makevectors (E (p)->angles);
	float savedbits = E (p)->vrbits0;
	float savedhotspot = E (p)->mainhand_hotspot;
	float savedflags = E (p)->flags;
	p.set (&qfields::flags, E (p)->flags - (float)((int)E (p)->flags & (int)qk::FL_NOTARGET));
	p.set (&qfields::vrbits0, (float)((int)E (p)->vrbits0 | (int)qk::QVR_VRBITS0_HANDSTRACKED));
	float k = 0.0f;
	while (frame.turn () && (k < 2.0f))
	{
		int e = bi::spawn ().ofs ();
		Ent (e).set (&qfields::classname, game::Str (k == 0.0f ? qstr::item_healthvial.id () : qstr::item_healthgem.id ()));
		bi::setorigin (Ent (e), E (p)->origin + (G->v_forward * 48.0f));
		G->self = Ent (e);
		if (k == 0.0f)
		{
			qc::item_healthvial (game::self ());
		}
		else
		{
			qc::item_healthgem (game::self ());
		}
		qc::VRPlaceItemNow ();
		G->self = p;
		float eligible = qc::VR_Forcegrab_IsEligible (Ent (e));
		float amount = E (e)->healamount;
		bi::bprint (bi::sprintf (qstr::adhealth_s_drawn_x_g_model,
		                         E (e)->classname.bits (),
		                         E (e)->vr_pickup_scale,
		                         E (e)->model_scale,
		                         E (e)->size));
		p.set (&qfields::health, 50.0f);
		// setorigin(e, VRGetEntHandPos(p, cVR_MainHand));
		bi::setorigin (Ent (e), (E (p)->handpos * 1.0f) + (E (p)->offhandpos * 0.0f));
		p.set (&qfields::touchinghand, qk::cVR_MainHand);
		qc::VRSetMainHandGrabbingBit (p, 1.0f);
		qc::VRSetMainHandPrevGrabbingBit (p, 0.0f);
		G->forcegrabCatching = 1.0f;
		G->self = Ent (e);
		G->other = p;
		QCALLD (E (e)->handtouch);
		G->forcegrabCatching = 0.0f;
		float held = qc::VR_Carry_Held (p, qk::cVR_MainHand).ofs () == e;
		qc::VRSetMainHandGrabbingBit (p, 0.0f);
		p.set (&qfields::mainhand_hotspot, qk::QVR_HS_RIGHT_SHOULDER_HOLSTER);
		G->self = p;
		qc::VR_Carry_HandFrame (qk::cVR_MainHand);
		bi::bprint (bi::sprintf (qstr::adhealth_s_grabbable_g_eligible_g,
		                         E (e)->classname.bits (),
		                         float ((float)((int)E (e)->flags & (int)qk::FL_FORCEGRABBABLE) != 0.0f),
		                         eligible,
		                         held,
		                         E (p)->health,
		                         amount,
		                         float (QCPP_SEQ (E (e)->model, G->string_null))));
		k = k + 1.0f;
	}
	p.set (&qfields::mainhand_hotspot, savedhotspot);
	p.set (&qfields::vrbits0, savedbits);
	p.set (&qfields::flags, savedflags);
	int a = qc::AD_TestSpawn (qstr::item_healthvial, game::Fn (fnum::ad_item_healthvial), E (p)->origin + (G->v_forward * 48.0f))
	            .ofs ();
	p.set (&qfields::health, 50.0f);
	qc::AD_TestTouch (Ent (a), p);
	bi::bprint (bi::sprintf (qstr::adhealth_ad_s_own_vial_health, E (p)->health, E (a)->healamount));
	bi::remove (Ent (a));
	p.set (&qfields::health, 100.0f);
	G->self = p;
	qc::VRGiveEntWeapon (p, qk::cVR_MainHand, WID_SHOTGUN, 0.0f, qc::WeaponIdToBaseClipSize (WID_SHOTGUN));
	qc::W_SetCurrentAmmoFor (game::self (), qk::cVR_MainHand);
	G->vr_ad_test_clip = qc::VRGetEntWeaponClip (p, qk::cVR_MainHand);
	G->vr_ad_test_z = E (p)->origin.z;
	bi::bprint (bi::sprintf (qstr::adhealth_shotgun_clip_g_at_height, G->vr_ad_test_clip, G->vr_ad_test_z));
	G->self = Ent (os);
	G->other = Ent (oo);
}

// vr_ad_test.qc:148
void AD_BuiltinsCheck (Str xWhat, float xOk, Str xDetail)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_BuiltinsCheck);
	int ternary;
	if (xOk != 0.0f)
	{
		G->vr_adb_pass = G->vr_adb_pass + 1.0f;
	}
	else
	{
		G->vr_adb_fail = G->vr_adb_fail + 1.0f;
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
}

// vr_ad_test.qc:154
void AD_BuiltinsCheckF (Str xWhat, float xGot, float xWant)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_BuiltinsCheckF);
	float t0 = xGot == xWant;
	bi::sprintf (qstr::g_want_g, xGot, xWant);
	qc::AD_BuiltinsCheck (xWhat, t0, Str (QI (F (OFS_RETURN))));
}

// vr_ad_test.qc:160
Str AD_BuiltinsSurface (Str xWhat, glm::vec3 xFrom, glm::vec3 xDir, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_BuiltinsSurface);
	bi::traceline (xFrom, xFrom + (xDir * 4096.0f), 1.0f, p);
	float s = bi::getsurfacenearpoint (G->world, G->trace_endpos);
	int tex = bi::getsurfacetexture (G->world, s).id ();
	float sky = bi::pointcontents (G->trace_endpos + (xDir * 2.0f)) == qk::CONTENT_SKY;
	bi::sprintf (qstr::s_surface_found, xWhat);
	float t1 = F (OFS_RETURN);
	float t0 = (s >= 0.0f) && QCPP_SNE (tex, qstr::empty);
	bi::sprintf (qstr::surface_g_s_at_v_fraction, s, tex, G->trace_endpos, G->trace_fraction);
	qc::AD_BuiltinsCheck (Str (QI (t1)), t0, Str (QI (F (OFS_RETURN))));
	bi::sprintf (qstr::s_sky_test_agrees_with_pointcontents, xWhat);
	t0 = F (OFS_RETURN);
	t1 = bi::strncasecmp (Str (tex), qstr::sky, 3.0f) == 0.0f;
	t1 = t1 == sky;
	bi::sprintf (qstr::sky_contents_g, sky);
	qc::AD_BuiltinsCheck (Str (QI (t0)), t1, Str (QI (F (OFS_RETURN))));
	return Str (tex);
}

// vr_ad_test.qc:173
float AD_BuiltinsShift (float xNumber, float xQuantity)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_BuiltinsShift);
	return bi::bitshift (xNumber, xQuantity);
}

// vr_ad_test.qc:178
void AD_BuiltinsTest (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_BuiltinsTest);
	float t0;
	G->vr_adb_fail = 0.0f;
	G->vr_adb_pass = 0.0f;
	qc::AD_BuiltinsCheckF (qstr::bitshift_1_4, qc::AD_BuiltinsShift (1.0f, 4.0f), 16.0f);
	qc::AD_BuiltinsCheckF (qstr::bitshift_256_4, qc::AD_BuiltinsShift (256.0f, -4.0f), 16.0f);
	qc::AD_BuiltinsCheckF (qstr::bitshift_16_2, qc::AD_BuiltinsShift (-16.0f, -2.0f), -4.0f);
	qc::AD_BuiltinsCheckF (qstr::bitshift_by_0, qc::AD_BuiltinsShift (3.0f, 0.0f), 3.0f);
	qc::AD_BuiltinsCheckF (qstr::bitshift_1_23, qc::AD_BuiltinsShift (1.0f, 23.0f), 8388608.0f);
	qc::AD_BuiltinsCheckF (qstr::bitshift_truncates, qc::AD_BuiltinsShift (5.9000001f, 1.0f), 10.0f);
	qc::AD_BuiltinsCheckF (qstr::bitshift_by_40, qc::AD_BuiltinsShift (1.0f, 40.0f), 0.0f);
	qc::AD_BuiltinsCheckF (qstr::bitshift_1_40, qc::AD_BuiltinsShift (-1.0f, -40.0f), -1.0f);
	qc::AD_BuiltinsCheckF (qstr::strncasecmp_sky1_sky_3, bi::strncasecmp (qstr::sky1, qstr::sky, 3.0f), 0.0f);
	qc::AD_BuiltinsCheckF (qstr::strncasecmp_skz_sky_3, bi::strncasecmp (qstr::skz, qstr::sky_2, 3.0f), 1.0f);
	qc::AD_BuiltinsCheckF (qstr::strncasecmp_abc_abd_2, bi::strncasecmp (qstr::abc, qstr::abd, 2.0f), 0.0f);
	qc::AD_BuiltinsCheckF (qstr::strncasecmp_abc_abd_3, bi::strncasecmp (qstr::abc, qstr::abd, 3.0f), -1.0f);
	qc::AD_BuiltinsCheckF (qstr::strncasecmp_ab_abc_3, bi::strncasecmp (qstr::ab, qstr::abc, 3.0f), -1.0f);
	qc::AD_BuiltinsCheckF (qstr::strncasecmp_len_0, bi::strncasecmp (qstr::a, qstr::b, 0.0f), 0.0f);
	qc::AD_BuiltinsCheckF (qstr::strncasecmp_empty_empty, bi::strncasecmp (qstr::empty, qstr::empty, 3.0f), 0.0f);
	qc::AD_BuiltinsCheckF (qstr::strncasecmp_water_sky, bi::strncasecmp (qstr::water1, qstr::sky, 3.0f), -1.0f);
	qc::AD_BuiltinsCheckF (qstr::particleeffectnum_te_explosion, bi::particleeffectnum (qstr::te_explosion), 1.0f);
	qc::AD_BuiltinsCheckF (qstr::particleeffectnum_te_teleport, bi::particleeffectnum (qstr::te_teleport), 8.0f);
	bi::particleeffectnum (qstr::te_plasma);
	qc::AD_BuiltinsCheckF (qstr::particleeffectnum_te_plasma_ad_s, F (OFS_RETURN), 0.0f);
	qc::AD_BuiltinsCheckF (qstr::particleeffectnum_empty, bi::particleeffectnum (qstr::empty), 0.0f);
	glm::vec3 o = E (p)->origin + glm::vec3 (0.0f, 0.0f, 64.0f);
	float i = 0.0f;
	while (frame.turn () && (i <= 9.0f))
	{
		bi::pointparticles (i, o, glm::vec3 (0.0f, 0.0f, 1.0f), 2.0f);
		i = i + 1.0f;
	}
	bi::pointparticles (bi::particleeffectnum (qstr::te_gunshot), o);
	bi::pointparticles (bi::particleeffectnum (qstr::te_spike), o, glm::vec3 (0.0f, 0.0f, 0.0f), 0.0f);
	bi::te_explosion2 (o, 192.0f, 8.0f);
	bi::te_explosion2 (o, 192.0f, 0.0f);
	bi::te_particlerain (o - glm::vec3 (64.0f, 64.0f, 64.0f),
	                     o + glm::vec3 (64.0f, 64.0f, 64.0f),
	                     glm::vec3 (0.0f, 0.0f, -800.0f),
	                     100.0f,
	                     15.0f);
	bi::te_particlesnow (o - glm::vec3 (64.0f, 64.0f, 64.0f),
	                     o + glm::vec3 (64.0f, 64.0f, 64.0f),
	                     glm::vec3 (0.0f, 0.0f, -40.0f),
	                     100.0f,
	                     15.0f);
	bi::addstat (-1.0f, qk::ad_EV_FLOAT, fld::ad_moditems);
	qc::AD_BuiltinsCheck (qstr::effects_sent, 1.0f, qstr::pointparticles_0_9_te_explosion2_te);
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->angles.y);
	int floor = qc::AD_BuiltinsSurface (qstr::floor, E (p)->origin, glm::vec3 (0.0f, 0.0f, -1.0f), p).id ();
	int wall = qc::AD_BuiltinsSurface (qstr::wall, E (p)->origin, G->v_forward, p).id ();
	int up = qc::AD_BuiltinsSurface (qstr::up, E (p)->origin, glm::vec3 (0.0f, 0.0f, 1.0f), p).id ();
	// (the faces a brute-force search of e1m1.bsp finds nearest: 5048, 4024, 5036)
	if (QCPP_SEQ (G->mapname, qstr::e1m1))
	{
		qc::AD_BuiltinsCheck (qstr::e1m1_floor_texture, float (QCPP_SEQ (floor, qstr::n0slipbot)), Str (floor));
		qc::AD_BuiltinsCheck (qstr::e1m1_wall_texture, float (QCPP_SEQ (wall, qstr::tech08_1)), Str (wall));
		qc::AD_BuiltinsCheck (qstr::e1m1_up_texture, float (QCPP_SEQ (up, qstr::tech04_3)), Str (up));
		float s = bi::getsurfacenearpoint (G->world, glm::vec3 (160.0f, 2824.0f, 236.0f));
		int sky = bi::getsurfacetexture (G->world, s).id ();
		t0 = s == 335.0f && bi::strncasecmp (Str (sky), qstr::sky, 3.0f) == 0.0f;
		bi::sprintf (qstr::surface_g_s, s, sky);
		qc::AD_BuiltinsCheck (qstr::e1m1_sky_face, t0, Str (QI (F (OFS_RETURN))));
	}
	bi::getsurfacenearpoint (p, E (p)->origin);
	qc::AD_BuiltinsCheckF (qstr::getsurfacenearpoint_on_the_player_no, F (OFS_RETURN), -1.0f);
	t0 = QCPP_SEQ (bi::getsurfacetexture (G->world, -1.0f).id (), qstr::empty);
	qc::AD_BuiltinsCheck (qstr::getsurfacetexture_1, t0, Str (QI (bi::getsurfacetexture (G->world, -1.0f).bits ())));
	t0 = QCPP_SEQ (bi::getsurfacetexture (G->world, 1000000.0f).id (), qstr::empty);
	qc::AD_BuiltinsCheck (qstr::getsurfacetexture_past_the_last,
	                      t0,
	                      Str (QI (bi::getsurfacetexture (G->world, 1000000.0f).bits ())));
	bi::bprint (bi::sprintf (qstr::adbuiltins_d_passed_d_failed_nl, G->vr_adb_pass, G->vr_adb_fail));
}

// vr_ad_test.qc:237
void AD_RulesTest (float request, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_RulesTest);
	float t0, t1, t3, t4;
	// AD's health vials and gems
	if ((request >= 142.0f) && (request <= 144.0f))
	{
		qc::AD_HealthItemsTest (request, p);
		return;
	}
	// AD support
	if ((request >= 61.0f) && (request <= 64.0f))
	{
		qc::AD_WorldTest (request, p);
		return;
	}
	// the fuelled guns' tanks lying about: vr_ad_enemyguns_test.qc (161-164: bursting)
	if ((request >= 150.0f) && (request <= 164.0f))
	{
		qc::AD_GunTest (request, p);
		return;
	}
	// the hose cut: vr_ad_enemyguns_test.qc
	if ((request >= 191.0f) && (request <= 197.0f))
	{
		qc::AD_GunTest (request, p);
		return;
	}
	// the crossbow in your main hand: vr_ad_enemyguns_test.qc
	if (request == 184.0f)
	{
		qc::AD_GunTest (request, p);
		return;
	}
	// the map's Dwell boss fought through its phases: dwell/dw_test.qc
	if (request == 200.0f)
	{
		qc::DW_BossTest (p);
		return;
	}
	// Dwell's weapons kept and fired, their models: dwell/dw_test.qc
	if ((request >= 201.0f) && (request <= 208.0f))
	{
		qc::DW_WeaponsTest (p, request);
		return;
	}
	// the Sculptor's ring hit, its hole not: dwell/dw_test.qc
	if (request == 210.0f)
	{
		qc::DW_RingHitTest (p);
		return;
	}
	// the Kamikaze chases, bursts near, its explosion drawn: dwell/dw_test.qc
	if (request == 215.0f)
	{
		qc::DW_KamiTest (p);
		return;
	}
	// the Crystal Lance as a lance, and as the pistol: dwell/dw_test.qc
	if (request == 217.0f)
	{
		qc::DW_LanceTest (p);
		return;
	}
	// the Crystal Lance's charged shot: dwell/dw_test.qc
	if (request == 224.0f)
	{
		qc::DW_ChargeTest (p);
		return;
	}
	// the Crystal Lance's beam moves a crate and a ragdoll: dwell/dw_test.qc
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
	// variants owned per player: dwell/dw_test.qc
	if ((request >= 231.0f) && (request <= 234.0f))
	{
		qc::DW_OwnedTests (p, request);
		return;
	}
	// the Rotary Shotgun as a gauntlet, its shell port: dwell/dw_test.qc
	if (request == 218.0f)
	{
		qc::DW_RotaryTest (p);
		return;
	}
	// d2end: the Sculptor puts a player out of its box: dwell/dw_test.qc
	if (request == 216.0f)
	{
		qc::DW_StuckTest (p);
		return;
	}
	// Dwell's start: runes placed open walkable gates: dwell/dw_test.qc
	if (request == 214.0f)
	{
		qc::DW_GateTest (p);
		return;
	}
	// Dwell's pickups taken, the toolgun's Dwell and bloody props: dwell/dw_test.qc
	if (request == 213.0f)
	{
		qc::DW_PickupTest (p);
		return;
	}
	// Quoth's targetname2 and spawners: vr_quoth_test.qc
	if (request == 211.0f)
	{
		qc::VR_Quoth_Test (p);
		return;
	}
	// a Quoth map's flow driven to its last stage: vr_quoth_test.qc
	if (request == 212.0f)
	{
		qc::VR_Quoth_Play (p);
		return;
	}
	// kellbase1's energy field: drawn, monsters keep off it: vr_quoth_test.qc
	if (request == 223.0f)
	{
		qc::VR_Quoth_FieldTest (p);
		return;
	}
	// AD's and Quoth's humanoid variants armed, their looks: vr_humrepl_test.qc
	if (request == 219.0f)
	{
		qc::VR_HUM_Test (p);
		return;
	}
	// the map's variants census (one line): vr_humrepl_test.qc
	if (request == 220.0f)
	{
		qc::VR_HUM_Census ();
		return;
	}
	// a row of armed humanoids, one per recolour (scratch1 the row): vr_humrepl_test.qc
	if (request == 221.0f)
	{
		qc::VR_HUM_Lineup (p);
		return;
	}
	// an AD humanoid model beside and over its nearest armed row's (scratch1 the pair): vr_humrepl_test.qc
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
	// the ruleset's numbers through our touches: vr_rules_test.qc
	if (request == 209.0f)
	{
		qc::VR_RN_Test (p);
		return;
	}
	// our monsters on AD's and Copper's path_corners, the th_* guard: vr_rules_test.qc
	if (request == 199.0f)
	{
		qc::VR_Rules_PathCornerTest (p);
		return;
	}
	// AD's projectile pellets into a tank, a crate, a grunt: vr_ad_shots_test.qc
	if (request == 183.0f)
	{
		qc::AD_PelletMatTest (p);
		return;
	}
	// the tanks' burst field, armed monsters' tanks (182: their loops on death), no blood:
	if ((request >= 175.0f) && (request <= 182.0f))
	{
		qc::AD_GunTest (request, p);
		return;
	}
	// AD guns: vr_ad_enemyguns.qc (102: Freddie gibbed drops his super nailgun; 91: the fla
	if ((request >= 70.0f) && (request <= 102.0f))
	{
		qc::AD_GunTest (request, p);
		return;
	}
	// AD melee weapons: vr_ad_melee.qc (126 the fury's curve, 127 the holsters, 128-129
	if ((request >= 110.0f) && (request <= 129.0f))
	{
		qc::AD_MeleeTest (request, p);
		return;
	}
	// the four monster swords: vr_ad_melee.qc (131-134 killed and swung, 135 the holster
	if ((request >= 131.0f) && (request <= 139.0f))
	{
		qc::AD_MeleeTest (request, p);
		return;
	}
	// the death sergeant's flail: vr_ad_melee.qc (145 killed and taken, 146 in the main
	if ((request >= 145.0f) && (request <= 147.0f))
	{
		qc::AD_MeleeTest (request, p);
		return;
	}
	// the flail lying about with its head: vr_ad_melee.qc VR_FlailHead_Test
	if ((request >= 165.0f) && (request <= 170.0f))
	{
		qc::AD_MeleeTest (request, p);
		return;
	}
	// flatparry2: the fury's, the judicator's sword, the hammer, the mace alone in the m
	if ((request >= 171.0f) && (request <= 174.0f))
	{
		qc::AD_MeleeTest (request, p);
		return;
	}
	// the u
	if (((request >= 103.0f) && (request <= 106.0f)) || (request == 140.0f) || (request == 141.0f) ||
	    (request == 148.0f) || (request == 149.0f))
	{
		qc::AD_UpgradesTest (request, p);
		return;
	}
	bi::makevectors (E (p)->angles);
	glm::vec3 ahead = E (p)->origin + (G->v_forward * 64.0f);
	int os = G->self.ofs ();
	if (request == 66.0f)
	{
		G->ad_trig_skybox = qstr::adgreensky;
		qc::VR_AD_Skybox (p);
		qc::VR_AD_SkyFog (p, 0.300000012f);
		bi::bprint (bi::sprintf (qstr::adrules_sky_s_sent_g_sky, G->ad_trig_skybox, G->vr_ad_skysent, E (p)->vr_ad_skyfog));
		return;
	}
	if (request == 65.0f)
	{
		int mainBefore = E (p)->weaponmodel.id ();
		int offBefore = E (p)->weaponmodel2.id ();
		int standIn = bi::spawn ().ofs ();
		// standIn.ad_moditems = ad_IT_UPGRADE_AXE | ad_IT_UPGRADE_SSG | ad_IT_UPGRADE_LG;
		Ent (standIn).set (&qfields::ad_moditems, 4162.0f);
		Ent (standIn).set (&qfields::ad_resist_nails, 0.5f);
		Ent (standIn).set (&qfields::ad_classtype, qk::ad_CT_MONARMY);
		Ent (standIn).set (&qfields::flags, qk::FL_MONSTER);
		// (an axe's record with the Shadow Axe: the upgrades are the weapons')
		int upInst = bi::spawn ().ofs ();
		Ent (upInst).set (&qfields::wi_adup, qk::ad_IT_UPGRADE_AXE);
		t0 = qc::AD_Rules ();
		t1 = qbi::cvar_hget (G->cvarh_vr_ad_mounted);
		float t2 = qc::VR_AD_FeatureScope (qbi::cvar_hget (G->cvarh_vr_ad_ammo_models));
		t3 = qc::VR_AD_FeatureScope (qbi::cvar_hget (G->cvarh_vr_ad_resistance));
		t4 = qc::VR_AD_FeatureScope (qc::AD_UpgradeScope ());
		bi::bprint (bi::sprintf (qstr::admenu_map_g_mounted_g_ammo, t0, t1, t2, t3, t4, qc::AD_ProjectileRules ()));
		t0 = qbi::cvar_hget (G->cvarh_vr_ad_pellet_speed);
		bi::bprint (bi::sprintf (qstr::admenu_speed_player_g_enemy_g, t0, qc::VR_AD_PelletSpeed (Ent (standIn), 1000.0f)));
		t0 = qc::AD_Resists (Ent (standIn));
		t1 = qc::ad_Resist_Damage (Ent (standIn), qk::IT_NAILS, 10.0f);
		bi::bprint (bi::sprintf (qstr::admenu_rules_resist_g_importeddamage_g,
		                         t0,
		                         t1,
		                         qc::AD_WeaponUpgraded (Ent (standIn), Ent (upInst), qk::ad_IT_UPGRADE_AXE)));
		bi::remove (Ent (standIn));
		bi::remove (Ent (upInst));
		float kind = 0.0f;
		while (frame.turn () && (kind < 4.0f))
		{
			float big = 0.0f;
			while (frame.turn () && (big < 2.0f))
			{
				int box = bi::spawn ().ofs ();
				G->self = Ent (box);
				Ent (box).set (&qfields::spawnflags, big);
				// The player's verified floor; narrow AD corridors cannot fit a sideways row.
				bi::setorigin (Ent (box), E (p)->origin + glm::vec3 (0.0f, 0.0f, 64.0f));
				switch (qcpp_case (kind))
				{
					case 0:
						qc::item_shells (game::self ());
						break;
					case 1:
						qc::item_spikes (game::self ());
						break;
					case 2:
						qc::item_rockets (game::self ());
						break;
					default:
						qc::item_cells (game::self ());
						break;
				}
				int report = bi::spawn ().ofs ();
				Ent (report).set (&qfields::enemy, Ent (box));
				Ent (report).set (&qfields::weapon, kind);
				Ent (report).set (&qfields::count, big);
				Ent (report).set (&qfields::think, game::Fn (fnum::AD_MenuAmmoReport));
				Ent (report).set (&qfields::nextthink, G->time + 0.899999976f);
				big = big + 1.0f;
			}
			kind = kind + 1.0f;
		}
		G->self = Ent (os);
		bi::bprint (bi::sprintf (qstr::admenu_hands_main_g_off_g,
		                         float (QCPP_SEQ (E (p)->weaponmodel, mainBefore)),
		                         float (QCPP_SEQ (E (p)->weaponmodel2, offBefore)),
		                         E (p)->weaponmodel.bits (),
		                         E (p)->weaponmodel2.bits ()));
		return;
	}
	// every projectile's one path: vr_projhit_test.qc
	if (request == 130.0f)
	{
		qc::AD_ProjHitTest (request, p);
		return;
	}
	if ((request >= 50.0f) && (request <= 60.0f))
	{
		qc::AD_ShotsTest (request, p);
		return;
	}
	if ((request >= 40.0f) && (request <= 42.0f))
	{
		G->self = p;
		float wid = request == 40.0f ? WID_SHOTGUN : (request == 41.0f ? WID_SUPER_SHOTGUN : WID_GRUNTGUN);
		qc::VRGiveEntWeapon (p, qk::cVR_MainHand, wid, 0.0f, qc::WeaponIdToBaseClipSize (wid));
		qc::W_SetCurrentAmmoFor (game::self (), qk::cVR_MainHand);
		glm::vec3 dir = G->v_forward;
		dir.z = 0.0f;
		dir = qbi::normalize (dir);
		glm::vec3 muzzle = (E (p)->origin + (dir * 32.0f)) + glm::vec3 (0.0f, 0.0f, 24.0f);
		float distance = qbi::cvar_hget (G->cvarh_scratch1);
		if (distance <= 0.0f)
		{
			distance = 128.0f;
		}
		int g_ = qc::AD_TestSpawn (qstr::monster_army, game::Fn (fnum::ad_monster_army), muzzle + (dir * distance)).ofs ();
		bi::setmodel (Ent (g_), E (g_)->mdl);
		bi::setsize (Ent (g_), glm::vec3 (-16.0f, -16.0f, -24.0f), glm::vec3 (16.0f, 16.0f, 32.0f));
		Ent (g_).set (&qfields::solid, qk::SOLID_SLIDEBOX);
		Ent (g_).set (&qfields::movetype, qk::MOVETYPE_NONE);
		Ent (g_).set (&qfields::health, 10000.0f);
		Ent (g_).set (&qfields::think, game::Fn (fnum::SUB_Null));
		Ent (g_).set (&qfields::nextthink, -1.0f);
		int report_77524 = bi::spawn ().ofs ();
		Ent (report_77524).set (&qfields::enemy, Ent (g_));
		Ent (report_77524).set (&qfields::weapon, wid);
		Ent (report_77524).set (&qfields::speed, distance);
		Ent (report_77524).set (&qfields::think, game::Fn (fnum::AD_TestPelletReport));
		Ent (report_77524).set (&qfields::nextthink, G->time + 0.800000012f);
		Ent (g_).set (&qfields::ad_th_pain, game::Fn (fnum::AD_TestPelletPain));
		Ent (g_).set (&qfields::ad_th_missile, game::Fn (fnum::SUB_Null));
		Ent (g_).set (&qfields::ad_th_walk, game::Fn (fnum::SUB_Null));
		Ent (g_).set (&qfields::ad_th_stand, game::Fn (fnum::SUB_Null));
		Ent (g_).set (&qfields::ad_th_run, game::Fn (fnum::SUB_Null));
		Ent (g_).set (&qfields::takedamage, qk::DAMAGE_AIM);
		Ent (g_).set (&qfields::weapon, wid);
		Ent (g_).set (&qfields::speed, distance);
		bi::setorigin (Ent (g_), E (g_)->origin);
		bi::traceline (muzzle, muzzle + (dir * distance), MOVE_HITMODEL, p);
		bi::bprint (bi::sprintf (qstr::adhits_source_v_target_v_dir,
		                         muzzle,
		                         E (g_)->origin,
		                         dir,
		                         G->trace_fraction,
		                         E (G->trace_ent)->classname.bits (),
		                         E (g_)->solid,
		                         E (g_)->flags));
		G->vr_pellet_damage = wid == WID_GRUNTGUN ? qbi::cvar_hget (G->cvarh_vr_gruntgun_damage) : 4.0f;
		qc::AD_FirePellets (game::self (),
		                    qk::cVR_MainHand,
		                    wid == WID_GRUNTGUN ? 1.0f : (wid == WID_SHOTGUN ? 6.0f : 14.0f),
		                    dir,
		                    wid == WID_GRUNTGUN ? qk::VR_BURST_SPREAD : glm::vec3 (0.00999999978f, 0.00999999978f, 0.0f),
		                    muzzle);
		G->vr_pellet_damage = 0.0f;
		G->self = Ent (os);
		return;
	}
	if (request == 198.0f)
	{
		qc::VR_Test_BeginFlags (qstr::adrepl, qk::VR_TEST_LOUD);
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->v_angle.y);
		glm::vec3 at = E (p)->origin + (G->v_forward * 160.0f);
		float scope = qc::VR_AGR_InScope ();
		t0 = scope && (G->vr_agr_made > 0.0f);
		t1 = qc::AD_Rules ();
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_campaign);
		bi::sprintf (qstr::the_map_s_own_grunts_replaced, t1, F (OFS_RETURN), scope, G->vr_agr_made);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		int g1 = qc::AD_TestSpawn (qstr::monster_army, game::Fn (fnum::monster_army), at).ofs ();
		qc::VR_Test_Check (E (g1)->vr_ag, qstr::a_plain_monster_army_armed);
		int k1 = qc::AD_TestSpawn (qstr::monster_hell_knight, game::Fn (fnum::monster_hell_knight), at + (G->v_right * 80.0f))
		             .ofs ();
		qc::VR_Test_Check (float (E (k1)->vr_ag || !qbi::cvar_hget (G->cvarh_vr_agdknight)),
		                   qstr::a_plain_monster_hell_knight_armed);
		int k2 = bi::spawn ().ofs ();
		Ent (k2).set (&qfields::classname, qstr::monster_hell_knight);
		// (AD's MON_POINT_KNIGHT)
		Ent (k2).set (&qfields::spawnflags, 8192.0f);
		bi::setorigin (Ent (k2), at - (G->v_right * 80.0f));
		G->self = Ent (k2);
		qc::monster_hell_knight ();
		G->self = Ent (os);
		qc::VR_Test_Check (float (!E (k2)->vr_ag), qstr::ad_s_point_knight_spawnflags_8192);
		int r1 = qc::AD_TestSpawn (qstr::monster_army_rocket,
		                           game::Fn (fnum::ad_monster_army_rocket),
		                           at + (G->v_forward * 80.0f))
		             .ofs ();
		t0 = E (r1)->vr_ag != 0.0f;
		t0 = t0 == float (qbi::cvar_hget (G->cvarh_vr_agrunt_repl_variants) != 0.0f);
		bi::sprintf (qstr::ad_s_rocket_soldier_monster_army, E (r1)->vr_ag);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::VR_Test_Verdict ();
		return;
	}
	if (request == 44.0f)
	{
		G->self = p;
		qc::VRGiveEntWeapon (p, qk::cVR_MainHand, WID_SHOTGUN, 0.0f, 6.0f);
		qc::W_SetCurrentAmmoFor (game::self (), qk::cVR_MainHand);
		qc::VRGiveEntWeapon (p, qk::cVR_OffHand, WID_SUPER_SHOTGUN, 0.0f, 2.0f);
		qc::W_SetCurrentAmmoFor (game::self (), qk::cVR_OffHand);
		int offModel = E (p)->weaponmodel2.id ();
		int model = E (p)->weaponmodel.id ();
		float wid_77541 = E (p)->weapon;
		qc::ad_W_SetCurrentAmmo (p);
		bi::bprint (
		    bi::sprintf (qstr::adhits_ammo_update_wid_g_g, wid_77541, E (p)->weapon, model, E (p)->weaponmodel.bits ()));
		bi::bprint (bi::sprintf (qstr::adhits_off_hand_wid_g_model, E (p)->weapon2, offModel, E (p)->weaponmodel2.bits ()));
		G->self = Ent (os);
		return;
	}
	if (request == 10.0f)
	{
		qc::AD_TestTouch (Ent (QI (qc::AD_TestSpawn (qstr::item_artifact_lavashield, game::Fn (fnum::ad_item_artifact_lavashield), ahead)
		                               .bits ())),
		                  p);
		qc::AD_TestTouch (Ent (QI (qc::AD_TestSpawn (qstr::item_artifact_airtank, game::Fn (fnum::ad_item_artifact_airtank), ahead)
		                               .bits ())),
		                  p);
		qc::AD_TestTouch (Ent (QI (qc::AD_TestSpawn (qstr::item_artifact_blastbelt, game::Fn (fnum::ad_item_artifact_blastbelt), ahead)
		                               .bits ())),
		                  p);
		qc::AD_TestTouch (Ent (QI (qc::AD_TestSpawn (qstr::item_artifact_jumpboots, game::Fn (fnum::ad_item_artifact_jumpboots), ahead)
		                               .bits ())),
		                  p);
		qc::AD_TestTouch (Ent (QI (qc::AD_TestSpawn (qstr::item_artifact_sharp_shooter,
		                                             game::Fn (fnum::ad_item_artifact_sharp_shooter),
		                                             ahead)
		                               .bits ())),
		                  p);
		G->self = p;
		qc::AD_ArtifactsTick (game::self ());
		G->self = Ent (os);
		// p.ad_moditems & (ad_IT_ARTLAVASHIELD | ad_IT_ARTAIRTANK | ad_IT_ARTBLASTBELT | ad_IT_ARTJUMPBOOTS | ad_IT_ARTSHARP | ad_IT_ARTPIERCE),
		// p.vr_ad_hud, p.vr_ad_hudtime, (p.items & IT_QUAD) != 0, p.ad_sharpshoot_finished - time,
		bi::bprint (bi::sprintf (qstr::adrules_artifacts_moditems_g_hud_g,
		                         (float)((int)E (p)->ad_moditems & (int)8257536.0f),
		                         E (p)->vr_ad_hud,
		                         E (p)->vr_ad_hudtime,
		                         float ((float)((int)E (p)->items & 4194304) != 0.0f),
		                         E (p)->ad_sharpshoot_finished - G->time,
		                         E (p)->ad_jumpboots_airmax,
		                         E (p)->ad_jumpboots_height));
		return;
	}
	if (request == 11.0f)
	{
		G->self = p;
		glm::vec3 sg = qc::AD_SharpSpread (game::self (), glm::vec3 (0.0399999991f, 0.0399999991f, 0.0f));
		glm::vec3 ssg = qc::AD_SharpSpread (game::self (), glm::vec3 (0.140000001f, 0.0799999982f, 0.0f));
		G->self = Ent (os);
		int boom = bi::spawn ().ofs ();
		bi::setorigin (Ent (boom), E (p)->origin + (G->v_forward * 32.0f));
		float h0 = E (p)->health;
		float a0 = E (p)->armorvalue;
		glm::vec3 v0 = E (p)->velocity;
		qc::T_RadiusDamage (Ent (boom), G->world, 40.0f, G->world);
		float beltHealth = E (p)->health - h0;
		float beltArmor = E (p)->armorvalue - a0;
		float beltPush = qbi::vlen (E (p)->velocity - v0);
		qc::ad_ResetPowerBlastbelt (p, 0.0f);
		h0 = E (p)->health;
		qc::T_RadiusDamage (Ent (boom), G->world, 40.0f, G->world);
		float bareHealth = E (p)->health - h0;
		bi::remove (Ent (boom));
		p.set (&qfields::air_finished, G->time);
		G->self = p;
		qc::AD_ArtifactsTick (game::self ());
		float air = E (p)->air_finished - G->time;
		p.set (&qfields::flags,
		       (float)((int)(E (p)->flags - (float)((int)E (p)->flags & (int)qk::FL_ONGROUND)) | (int)qk::FL_JUMPRELEASED));
		p.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		qc::AD_JumpBoots (game::self ());
		float jump1 = E (p)->velocity.z;
		p.set (&qfields::flags, (float)((int)E (p)->flags | (int)qk::FL_JUMPRELEASED));
		p.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		qc::AD_JumpBoots (game::self ());
		float jump2 = E (p)->velocity.z;
		G->self = Ent (os);
		bi::bprint (
		    bi::sprintf (qstr::adrules_effects_sharp_v_v_belt, sg, ssg, beltHealth, beltArmor, beltPush, bareHealth));
		bi::bprint (bi::sprintf (qstr::lava_g_air_0f_jumps_g, qc::AD_LavaShieldOn (p), air, jump1, jump2));
		return;
	}
	if (request == 12.0f)
	{
		qc::ad_ResetPowerSharp (p, 0.0f);
		qc::AD_TestTouch (Ent (QI (qc::AD_TestSpawn (qstr::item_artifact_nail_piercer,
		                                             game::Fn (fnum::ad_item_artifact_nail_piercer),
		                                             ahead)
		                               .bits ())),
		                  p);
		glm::vec3 flat = G->v_forward;
		flat.z = 0.0f;
		flat = qbi::normalize (flat);
		G->vr_ad_test_a = qc::AD_TestSpawn (qstr::monster_army, game::Fn (fnum::monster_army), E (p)->origin + (flat * 96.0f));
		G->vr_ad_test_b = qc::AD_TestSpawn (qstr::monster_army, game::Fn (fnum::monster_army), E (p)->origin + (flat * 168.0f));
		bi::vectoyaw (flat * -1.0f);
		G->vr_ad_test_b.set (&qfields::ideal_yaw, F (OFS_RETURN));
		G->vr_ad_test_a.set (&qfields::ideal_yaw, F (OFS_RETURN));
		G->vr_ad_test_b.set (&qfields::takedamage, qk::DAMAGE_AIM);
		G->vr_ad_test_a.set (&qfields::takedamage, qk::DAMAGE_AIM);
		G->self = p;
		int n = qc::launch_spike (E (p)->origin + (flat * 40.0f), flat).ofs ();
		G->self = Ent (os);
		Ent (n).set (&qfields::velocity, flat * 1000.0f);
		bi::bprint (bi::sprintf (qstr::adrules_piercer_g_grunts_g_g,
		                         float ((float)((int)E (p)->ad_moditems & (int)qk::ad_IT_ARTPIERCE) != 0.0f),
		                         E (G->vr_ad_test_a)->health,
		                         E (G->vr_ad_test_b)->health));
		return;
	}
	if (request == 13.0f)
	{
		bi::bprint (
		    bi::sprintf (qstr::adrules_pierced_grunts_g_g_nl, E (G->vr_ad_test_a)->health, E (G->vr_ad_test_b)->health));
		G->vr_ad_test_b.set (&qfields::health, -1.0f);
		G->vr_ad_test_a.set (&qfields::health, -1.0f);
		qc::VR_Scene_Remove (G->vr_ad_test_a);
		qc::VR_Scene_Remove (G->vr_ad_test_b);
		return;
	}
	if (request == 20.0f)
	{
		int k = bi::spawn ().ofs ();
		Ent (k).set (&qfields::classname, qstr::item_keyx);
		Ent (k).set (&qfields::mdl, qstr::progs_w_g_key_mdl);
		Ent (k).set (&qfields::spawnflags, qk::ad_ITEM_CKEY1);
		Ent (k).set (&qfields::skin, 2.0f);
		bi::setorigin (Ent (k), ahead);
		G->self = Ent (k);
		qc::ad_item_keyx ();
		G->self = Ent (os);
		qc::AD_TestTouch (Ent (k), p);
		G->self = p;
		qc::AD_ArtifactsTick (game::self ());
		G->self = Ent (os);
		bi::bprint (bi::sprintf (qstr::adrules_custom_key_g_name_s,
		                         float ((float)((int)E (p)->ad_moditems & (int)qk::ad_IT_CKEY1) != 0.0f),
		                         E (p)->ad_ckeyname1.bits (),
		                         (float)((int)E (p)->vr_ad_hud & (int)7680.0f),
		                         E (p)->vr_ad_hudkeys));
		return;
	}
	if (request == 14.0f)
	{
		int pyro = bi::spawn ().ofs ();
		Ent (pyro).set (&qfields::classname, qstr::ad_test_pyro);
		G->self = Ent (pyro);
		qc::ad_BurnDeBuff (game::self (), p);
		G->self = Ent (os);
		bi::remove (Ent (pyro));
		G->vr_ad_test_health = E (p)->health;
		float t91 = qc::AD_Burning (p);
		bi::bprint (bi::sprintf (qstr::adrules_burning_g_ad_g_for,
		                         t91,
		                         E (E (p)->burn_fire)->vr_ad_burn,
		                         E (E (p)->burn_fire)->burn_end - G->time,
		                         E (p)->ad_burning,
		                         E (p)->ad_burning_qty));
		return;
	}
	if (request == 15.0f)
	{
		t0 = G->vr_ad_test_health - E (p)->health;
		float t92 = qc::AD_Burning (p);
		bi::bprint (bi::sprintf (qstr::adrules_burnt_g_health_lost_burning, t0, t92, E (p)->vr_ad_hud));
		return;
	}
	if (request == 16.0f)
	{
		qc::ad_PoisonDeBuff (p);
		G->vr_ad_test_health = E (p)->health;
		bi::bprint (bi::sprintf (qstr::adrules_poisoned_g_for_g_nl, E (p)->ad_poisoned, E (p)->ad_poisoned_qty));
		return;
	}
	if (request == 17.0f)
	{
		bi::bprint (bi::sprintf (qstr::adrules_poison_g_health_lost_poisoned,
		                         G->vr_ad_test_health - E (p)->health,
		                         E (p)->ad_poisoned,
		                         E (p)->vr_ad_hud));
		return;
	}
	if (request == 18.0f)
	{
		G->vr_ad_test_health = E (p)->health;
		int claw = bi::spawn ().ofs ();
		G->self = Ent (claw);
		qc::ad_BleedDeBuff (p);
		G->self = Ent (os);
		bi::remove (Ent (claw));
		bi::bprint (bi::sprintf (qstr::adrules_bleeding_g_health_g_g,
		                         E (p)->ad_bleeding,
		                         G->vr_ad_test_health,
		                         E (p)->health,
		                         E (p)->ad_bleeding_qty));
		return;
	}
	if (request == 19.0f)
	{
		bi::bprint (bi::sprintf (qstr::adrules_bled_health_g_was_g,
		                         E (p)->health,
		                         G->vr_ad_test_health,
		                         E (p)->ad_bleeding,
		                         E (p)->vr_ad_hud));
		return;
	}
	if (request == 21.0f)
	{
		int g__77568 = qc::AD_TestSpawn (qstr::monster_army, game::Fn (fnum::monster_army), ahead).ofs ();
		Ent (g__77568).set (&qfields::health, 200.0f);
		Ent (g__77568).set (&qfields::takedamage, qk::DAMAGE_AIM);
		Ent (g__77568).set (&qfields::ad_resist_shells, 0.5f);
		Ent (g__77568).set (&qfields::ad_resist_nails, 1.0f);
		Ent (g__77568).set (&qfields::ad_resist_rockets, -0.5f);
		int nail = bi::spawn ().ofs ();
		Ent (nail).set (&qfields::classname, qstr::spike);
		int rocket = bi::spawn ().ofs ();
		Ent (rocket).set (&qfields::classname, qstr::missile);
		float h = E (g__77568)->health;
		qc::VR_Hit_Begin (qk::QVR_HITKIND_SHOT, qk::cVR_MainHand, glm::vec3 (0.0f, 0.0f, 0.0f), G->v_forward);
		qc::T_Damage (Ent (g__77568), p, p, 10.0f);
		qc::VR_Hit_End ();
		float dShot = h - E (g__77568)->health;
		h = E (g__77568)->health;
		qc::T_Damage (Ent (g__77568), Ent (nail), p, 10.0f);
		float dNail = h - E (g__77568)->health;
		h = E (g__77568)->health;
		qc::VR_Hit_Begin (qk::QVR_HITKIND_MELEE, qk::cVR_MainHand, glm::vec3 (0.0f, 0.0f, 0.0f), G->v_forward);
		qc::T_Damage (Ent (g__77568), p, p, 10.0f);
		qc::VR_Hit_End ();
		float dBlow = h - E (g__77568)->health;
		h = E (g__77568)->health;
		qc::T_Damage (Ent (g__77568), Ent (rocket), p, 10.0f);
		float dRocket = h - E (g__77568)->health;
		h = E (g__77568)->health;
		G->vr_ad_ammo = qk::AD_AMMO_CELLS;
		qc::T_Damage (Ent (g__77568), p, p, 10.0f);
		G->vr_ad_ammo = 0.0f;
		float dBolt = h - E (g__77568)->health;
		int standIn_77577 = bi::spawn ().ofs ();
		Ent (standIn_77577).set (&qfields::ad_classtype, qk::ad_CT_MONDKNIGHT);
		Ent (standIn_77577).set (&qfields::ad_resist_nails, 0.5f);
		float adOne = qc::AD_Resist (Ent (standIn_77577), Ent (nail), p, 10.0f, 0.0f);
		Ent (standIn_77577).set (&qfields::ad_classtype, 0.0f);
		float ourOne = qc::AD_Resist (Ent (standIn_77577), Ent (nail), p, 10.0f, 0.0f);
		bi::bprint (bi::sprintf (qstr::adrules_resist_rules_g_shot_g, qc::AD_Rules (), dShot, dNail, dBlow, dRocket, dBolt));
		bi::bprint (bi::sprintf (qstr::ad_s_g_ours_g_nl, adOne, ourOne));
		bi::remove (Ent (nail));
		bi::remove (Ent (rocket));
		bi::remove (Ent (standIn_77577));
		Ent (g__77568).set (&qfields::health, -1.0f);
		qc::VR_Scene_Remove (Ent (g__77568));
		return;
	}
	if (request == 22.0f)
	{
		G->self = p;
		float axe = qc::AD_AxeScale (qk::cVR_MainHand);
		G->self = Ent (os);
		t0 = qc::AD_Evil ();
		bi::bprint (bi::sprintf (qstr::adrules_evil_g_on_g_cvar,
		                         t0,
		                         G->vr_ad_evil_on,
		                         qbi::cvar_hget (G->cvarh_vr_ad_evil),
		                         G->skill,
		                         G->ad_skill));
		float t93 = qc::VR_MegaHealthCap (p);
		bi::bprint (bi::sprintf (qstr::health_g_g_mega_g_axe, E (p)->health, E (p)->max_health, t93, axe));
		return;
	}
	if (request == 23.0f)
	{
		qc::VR_AD_SetSkill (4.0f);
		float s4 = qbi::cvar_hget (G->cvarh_skill);
		float e4 = qbi::cvar_hget (G->cvarh_vr_ad_evil);
		qc::VR_AD_SetSkill (1.0f);
		bi::bprint (bi::sprintf (qstr::adrules_setskill_4_skill_g_evil,
		                         s4,
		                         e4,
		                         qbi::cvar_hget (G->cvarh_skill),
		                         qbi::cvar_hget (G->cvarh_vr_ad_evil)));
		return;
	}
	if (request == 24.0f)
	{
		float n_77583 = 0.0f;
		int first = G->world.ofs ();
		int l = bi::find (G->world, fld::classname, qstr::trigger_ladder).ofs ();
		while (frame.turn () && l)
		{
			n_77583 = n_77583 + 1.0f;
			if (!first)
			{
				first = l;
			}
			l = bi::find (Ent (l), fld::classname, qstr::trigger_ladder).ofs ();
		}
		if (!first)
		{
			bi::bprint (qstr::adrules_ladders_0_nl);
			return;
		}
		glm::vec3 mid = (E (first)->absmin + E (first)->absmax) * 0.5f;
		bi::bprint (bi::sprintf (qstr::adrules_ladders_g_first_v_v,
		                         n_77583,
		                         E (first)->absmin,
		                         E (first)->absmax,
		                         E (first)->vr_climb_ladder,
		                         E (first)->solid));
		bi::localcmd (bi::sprintf (qstr::vr_climb_try_g_g_g, mid.x, mid.y, mid.z));
		bi::localcmd (bi::sprintf (qstr::vr_climb_try_g_g_g, mid.x, mid.y, E (first)->absmax.z + 64.0f));
		return;
	}
	if (request == 27.0f)
	{
		// VRHasBit(p.vrbits0, QVR_VRBITS0_CROUCHED), p.view_ofs, VR_SightOfs(p), VR_AD_ViewOfs(p), p.headpos - p.origin));
		t3 = !(!(float)((int)E (p)->vrbits0 & (int)8388608.0f));
		glm::vec3 v0_77595 = qc::VR_SightOfs (p);
		QSETV (OFS_RETURN, qc::VR_AD_ViewOfs (p));
		bi::bprint (bi::sprintf (qstr::adrules_sight_crouched_g_view_ofs,
		                         t3,
		                         E (p)->view_ofs,
		                         v0_77595,
		                         QV (OFS_RETURN),
		                         E (p)->headpos - E (p)->origin));
		return;
	}
	if (request == 26.0f)
	{
		int mon = bi::spawn ().ofs ();
		Ent (mon).set (&qfields::spawnflags, 224.0f);
		int item = bi::spawn ().ofs ();
		Ent (item).set (&qfields::spawnflags, 80.0f);
		int art = bi::spawn ().ofs ();
		Ent (art).set (&qfields::spawnflags, 16.0f);
		Ent (art).set (&qfields::ad_classtype, qk::ad_CT_ARTJUMPBOOTS);
		// VR_Ruleset(), VR_OtherFlags(), VR_SF_Has(mon, VR_SF_MON_DELAYED), VR_SF_Has(mon, VR_SF_MON_ANGRY),
		t0 = qc::VR_Ruleset ();
		t3 = qc::VR_OtherFlags ();
		t4 = qc::VR_SF_Has (Ent (mon), qk::VR_SF_MON_DELAYED);
		float t5 = qc::VR_SF_Has (Ent (mon), 2.0f);
		float t6 = qc::VR_SF_Has (Ent (mon), qk::VR_SF_MON_NOSPAWNFX);
		float t7 = qc::VR_SF_Has (Ent (item), qk::VR_SF_ITEM_RESPAWN);
		bi::bprint (
		    bi::sprintf (qstr::adrules_spawnflags_map_g_other_g, t0, t3, t4, t5, t6, t7, qc::VR_SF_Has (Ent (item), qk::VR_SF_STARTOFF)));
		t0 = qc::VR_SF_Ruleset (Ent (art));
		bi::bprint (bi::sprintf (qstr::ad_s_artifact_g_respawn_g, t0, qc::VR_SF_Has (Ent (art), qk::VR_SF_ITEM_RESPAWN)));
		bi::remove (Ent (mon));
		bi::remove (Ent (item));
		bi::remove (Ent (art));
		return;
	}
	if (request == 25.0f)
	{
		bi::bprint (bi::sprintf (qstr::adrules_player_at_v_onground_g,
		                         E (p)->origin,
		                         float ((float)((int)E (p)->flags & (int)qk::FL_ONGROUND) != 0.0f),
		                         E (p)->velocity,
		                         E (p)->handpos,
		                         E (p)->offhandpos));
		// VRHasBit(p.vrbits0, QVR_VRBITS0_CROUCHED), p.mins, p.maxs));
		bi::bprint (bi::sprintf (qstr::adrules_eyes_view_ofs_v_head,
		                         E (p)->view_ofs,
		                         E (p)->headpos - E (p)->origin,
		                         float (!(!(float)((int)E (p)->vrbits0 & (int)8388608.0f))),
		                         E (p)->mins,
		                         E (p)->maxs));
		return;
	}
	bi::bprint (bi::sprintf (qstr::adrules_unknown_test_g_nl, request));
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
