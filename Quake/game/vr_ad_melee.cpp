// vr_ad_melee.cpp -- the game code of QuakeC's vr_ad_melee.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr_ad.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "decls/vr_carry.h"
#include "decls/vr_melee.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "decls/weapons.h"
#include "gview/vr_ad_melee.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_radiuslist.h"
#include "vr/vr_weapon_ids.h"

namespace
{
namespace fld
{
constexpr int classname = 28;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_ADMelee_ForClass = 19686;
constexpr int VR_ADMelee_Ensure = 19687;
constexpr int VR_ADMelee_Prepare = 19688;
constexpr int VR_ADMelee_Placed = 19689;
constexpr int VR_ADMelee_EnsureCarried = 19690;
constexpr int VR_ADMelee_DropOne = 19691;
constexpr int VR_ADMelee_KnightSwordOf = 19692;
constexpr int VR_ADMelee_PhantomDrop = 19693;
constexpr int VR_ADMelee_Drop = 19694;
constexpr int VR_Flail_Rattle = 19695;
constexpr int VR_Flail_Hit = 19696;
constexpr int VR_FlailHead_IsFlail = 19697;
constexpr int VR_FlailHead_Of = 19698;
constexpr int VR_FlailHead_Handle = 19699;
constexpr int VR_FlailHead_Think = 19700;
constexpr int VR_FlailHead_Impact = 19701;
constexpr int VR_FlailHead_Attach = 19702;
constexpr int VR_FlailHead_Taken = 19703;
constexpr int VR_FlailHead_Frame = 19704;
constexpr int VR_ADMelee_Report = 19705;
constexpr int VR_ADMelee_Take = 19706;
constexpr int VR_ADMelee_Hand = 19707;
constexpr int VR_ADMelee_Blow = 19708;
constexpr int VR_ADMelee_Hold = 19709;
constexpr int VR_ADMelee_ClassOf = 19710;
constexpr int VR_ADMelee_Finish = 19711;
constexpr int VR_ADMelee_Think = 19712;
constexpr int VR_ADMelee_Carried = 19713;
constexpr int VR_ADMelee_TakeNearest = 19714;
constexpr int VR_ADMelee_ReportCarried = 19715;
constexpr int VR_ADMelee_CurveTest = 19716;
constexpr int VR_ADMelee_HolsterTest = 19717;
constexpr int VR_FlailHead_Nearest = 19718;
constexpr int VR_FlailHead_Test = 19719;
constexpr int AD_MeleeTest = 19720;
constexpr int SUB_Null = 879;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a_head_blunt {70837}; // "a head (blunt)"
constexpr game::StrImm a_living_s_near_you {70827}; // "a living %s near you"
constexpr game::StrImm a_sword {59445}; // "a sword"
constexpr game::StrImm ad_s_gibs_throw_none_gib1 {70829}; // "AD's gibs throw none (gib1 '%s', gib2 '%s')"
constexpr game::StrImm admelee_a_flail_s_head_at {70818}; // "admelee: a flail's head at %v goes with its handle\n"
constexpr game::StrImm admelee_a_flail_s_head_made {70821}; // "admelee: a flail's head made at %v, %.1f from its handle ..."
constexpr game::StrImm admelee_a_flail_s_head_met {70819}; // "admelee: a flail's head met %s at %.1f m/s (its owner %s,..."
constexpr game::StrImm admelee_arcane_dimensions_data_is_not {70874}; // "admelee: Arcane Dimensions' data is not loaded\n"
constexpr game::StrImm admelee_carried_ad_melee_weapons_on {70858}; // "admelee: carried AD melee weapons on their own models: %g\n"
constexpr game::StrImm admelee_curve_2f_at_2f_2f {70860}; // "admelee curve: %.2f at %.2f %.2f %.2f, off its line %.2f ..."
constexpr game::StrImm admelee_curve_kind_g_bent_g {70861}; // "admelee curve: kind %g bent %g, %.2f units off the line a..."
constexpr game::StrImm admelee_curve_main_hand_s_nl {70859}; // "admelee curve: main hand %s\n"
constexpr game::StrImm admelee_curve_the_bow_s_outside {70862}; // "admelee curve: the bow's outside struck by the curved poi..."
constexpr game::StrImm admelee_hold_hand_g_s_tip {70824}; // "admelee: hold (hand %g, %s): tip %.1f from the hand (%.1f..."
constexpr game::StrImm admelee_holster_s_holsterable_g_in {70863}; // "admelee holster: %s: holsterable %g, in the holster %g, h..."
constexpr game::StrImm admelee_holster_s_nl {70864}; // "admelee holster: %s\n"
constexpr game::StrImm admelee_no_ad_melee_weapon_lying {70846}; // "admelee: no AD melee weapon lying near you: FAIL\n"
constexpr game::StrImm admelee_s_drops_a_s_nl {70812}; // "admelee: %s drops a %s\n"
constexpr game::StrImm admelee_s_drops_its_s_nl {70811}; // "admelee: %s drops its %s\n"
constexpr game::StrImm admelee_s_drops_its_s_s {70814}; // "admelee: %s drops its %s%s\n"
constexpr game::StrImm admelee_s_s_nl {70823}; // "admelee: %s: %s\n"
constexpr game::StrImm admelee_s_taken_holstered_at_the {70848}; // "admelee: %s taken, holstered at the right hip (kind %g): ..."
constexpr game::StrImm admelee_s_taken_holstered_drawn_s {70851}; // "admelee: %s taken, holstered, drawn: %s\n"
constexpr game::StrImm admelee_s_test_s_nl {70826}; // "admelee: %s test %s\n"
constexpr game::StrImm admelee_s_weapon_g_kind_g {70844}; // "admelee: %s: weapon %g, kind %g, model %s%s\n"
constexpr game::StrImm beside_it {70620}; // "beside it"
constexpr game::StrImm dash {58150}; // "-"
constexpr game::StrImm dual_wielded_main_g_kind_g {70842}; // "dual-wielded (main %g kind %g, off %g kind %g)"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm fail {53507}; // "FAIL"
constexpr game::StrImm flail_hand_g_hit_s_at {70816}; // "flail: hand %g hit %s at %.1f m/s, %.1f kg%s: damage %.1f..."
constexpr game::StrImm flail_head {70820}; // "flail head"
constexpr game::StrImm flailhead_dropped_s_from_the_main {70868}; // "flailhead: dropped %s from the main hand (its head was at..."
constexpr game::StrImm flailhead_g_handles_lying_about_g {70866}; // "flailhead: %g handles lying about, %g heads, %g paired, %..."
constexpr game::StrImm flailhead_g_made_g_from_a {70867}; // "flailhead: %g made (%g from a hand), %g handed to a hand;..."
constexpr game::StrImm flailhead_handle_at_v_head_at {70865}; // "flailhead: handle at %v, head at %v, %.1f units apart, he..."
constexpr game::StrImm flailhead_head_s_carried_by_s {70873}; // "flailhead: head %s, carried by %s\n"
constexpr game::StrImm flailhead_made_s_its_head_s {70869}; // "flailhead: made %s, its head %s\n"
constexpr game::StrImm flailhead_no_flail_lying_about_nl {70870}; // "flailhead: no flail lying about\n"
constexpr game::StrImm flailhead_the_flail_at_v_its {70871}; // "flailhead: the flail at %v (its head %s at %v) taken\n"
constexpr game::StrImm flailhead_the_flail_kicked_from_v {70872}; // "flailhead: the flail kicked from %v\n"
constexpr game::StrImm gibs_gibchain_wav {67573}; // "gibs/gibchain.wav"
constexpr game::StrImm held_a_moment_on_s_its {70825}; // "held a moment on (%s, its tip %.1f from the hand)"
constexpr game::StrImm hell_knight_s_sword {70813}; // "hell knight's sword"
constexpr game::StrImm holster_0 {70852}; // "holster 0"
constexpr game::StrImm holster_1 {70853}; // "holster 1"
constexpr game::StrImm holster_2 {70854}; // "holster 2"
constexpr game::StrImm holster_3 {70855}; // "holster 3"
constexpr game::StrImm holster_4 {70856}; // "holster 4"
constexpr game::StrImm holster_5 {70857}; // "holster 5"
constexpr game::StrImm holsterable_g_very_heavy_g {70838}; // "holsterable %g, very heavy %g"
constexpr game::StrImm its_body_gone_model_index_g {70830}; // "its body gone (model index %g)"
constexpr game::StrImm its_handle_strikes_nothing_thing_g {70834}; // "its handle strikes nothing (thing %g)"
constexpr game::StrImm its_own {70845}; // " (its own)"
constexpr game::StrImm its_s_lying_g_s_model {70831}; // "its %s lying (%g, %s, model index %g, named %s)"
constexpr game::StrImm its_second_sword_lying {70841}; // "its second sword lying"
constexpr game::StrImm killed_health_g_dropped_g {70828}; // "killed (health %g); dropped %g"
constexpr game::StrImm knight_s_sword {59826}; // "knight's sword"
constexpr game::StrImm left_hip_holster {70849}; // "left hip holster"
constexpr game::StrImm lying_s {70847}; // "lying (%s)"
constexpr game::StrImm main_hand {55897}; // "main hand"
constexpr game::StrImm monster {55539}; // "monster"
constexpr game::StrImm monster_sword {53775}; // "monster_sword"
constexpr game::StrImm n1 {54853}; // "1"
constexpr game::StrImm no_holster_takes_it_g {70835}; // "no holster takes it (%g)"
constexpr game::StrImm none {53498}; // "none"
constexpr game::StrImm nothing {54842}; // "nothing"
constexpr game::StrImm off_hand {55896}; // "off hand"
constexpr game::StrImm off_hand_drawn {70850}; // "off hand (drawn)"
constexpr game::StrImm ok {61735}; // "ok"
constexpr game::StrImm one_hand_1f_two_hands_1f {70839}; // "one hand %.1f, two hands %.1f (one hand's share %.2f, set..."
constexpr game::StrImm one_hand_1f_two_hands_1f_2 {70840}; // "one hand %.1f, two hands %.1f (a sword: the same)"
constexpr game::StrImm pass {53506}; // "PASS"
constexpr game::StrImm progs_w_blueflail_mdl_flailhead {70810}; // "progs/w_blueflail.mdl#flailhead"
constexpr game::StrImm strikes_as_s {70836}; // "strikes as %s"
constexpr game::StrImm taken_into_the_main_hand_weapon {70832}; // "taken into the main hand (weapon %g, kind %g, model %s)"
constexpr game::StrImm the_hand_s {70822}; // "the hand's"
constexpr game::StrImm the_level {54288}; // "the level"
constexpr game::StrImm the_off_hand_s_blow_1f {70843}; // "the off hand's blow %.1f"
constexpr game::StrImm there {61806}; // "there"
constexpr game::StrImm thrown_weapon {53762}; // "thrown_weapon"
constexpr game::StrImm two {70815}; // " (two)"
constexpr game::StrImm two_hands {53787}; // ", two hands"
constexpr game::StrImm vr_admelee_test {70875}; // "vr_admelee_test"
constexpr game::StrImm vr_flailhead {70817}; // "vr_flailhead"
constexpr game::StrImm vr_weapon_grip_mode {53387}; // "vr_weapon_grip_mode"
constexpr game::StrImm wrong {61736}; // "WRONG"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_ad_melee.qc:25
float VR_ADMelee_ForClass (float t)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADMelee_ForClass);
	if (t == qk::ad_CT_MONDFURY)
	{
		return qk::VR_ADMELEE_FURY;
	}
	if (t == qk::ad_CT_MONDKNIGHT)
	{
		return qk::VR_ADMELEE_DKNIGHT;
	}
	if (t == qk::ad_CT_MONZOMBIEK)
	{
		return qk::VR_ADMELEE_ZKNIGHT;
	}
	if (t == qk::ad_CT_MONDGUARD)
	{
		return qk::VR_ADMELEE_DGUARD;
	}
	if (t == qk::ad_CT_MONHOGREHAM)
	{
		return qk::VR_ADMELEE_HAMMER;
	}
	if (t == qk::ad_CT_MONHOGREMAC)
	{
		return qk::VR_ADMELEE_MACE;
	}
	if (t == qk::ad_CT_MONDPRINCE)
	{
		return qk::VR_ADMELEE_DPRINCE;
	}
	if (t == qk::ad_CT_MONJUSTICE)
	{
		return qk::VR_ADMELEE_JUSTICE;
	}
	if (t == qk::ad_CT_MONJUDGE)
	{
		return qk::VR_ADMELEE_JUDGE;
	}
	if (t == qk::ad_CT_MONDSERG)
	{
		return qk::VR_ADMELEE_FLAIL;
	}
	return 0.0f;
}

// vr_ad_melee.qc:42
void VR_ADMelee_Ensure (float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADMelee_Ensure);
	if (xKind <= 0.0f)
	{
		return;
	}
	int e = bi::spawn ().ofs ();
	bi::setmodel (Ent (e), Str (QI (qc::VR_ADMelee_Model (xKind).bits ())));
	bi::remove (Ent (e));
	if (xKind == qk::VR_ADMELEE_FLAIL && qbi::cvar_hget (G->cvarh_vr_ad_mounted))
	{
		// (its chain's rattle: VR_Flail_Rattle)
		bi::precache_sound (qstr::gibs_gibchain_wav);
		// (its head lying about: VR_FlailHead_Attach)
		bi::precache_model (qstr::progs_w_blueflail_mdl_flailhead);
	}
}

// vr_ad_melee.qc:58
void VR_ADMelee_Prepare (float xClass)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADMelee_Prepare);
	if (qbi::cvar_hget (G->cvarh_vr_admelee_drops) != 0.0f)
	{
		qc::VR_ADMelee_Ensure (qc::VR_ADMelee_ForClass (xClass));
	}
}

// vr_ad_melee.qc:66
void VR_ADMelee_Placed (float wid, float xFlags)
{
	const FnFrame frame (fnum::VR_ADMelee_Placed);
	if (wid == WID_SWORD)
	{
		qc::VR_ADMelee_Ensure (qc::VR_ADMelee_Kind (xFlags));
	}
}

// vr_ad_melee.qc:76
void VR_ADMelee_EnsureCarried (Ent p)
{
	const FnFrame frame (fnum::VR_ADMelee_EnsureCarried);
	qc::VR_ADMelee_Placed (E (p)->weapon, E (p)->weaponflags);
	qc::VR_ADMelee_Placed (E (p)->weapon2, E (p)->weaponflags2);
	qc::VR_ADMelee_Placed (E (p)->holsterweapon0, E (p)->holsterweaponflags0);
	qc::VR_ADMelee_Placed (E (p)->holsterweapon1, E (p)->holsterweaponflags1);
	qc::VR_ADMelee_Placed (E (p)->holsterweapon2, E (p)->holsterweaponflags2);
	qc::VR_ADMelee_Placed (E (p)->holsterweapon3, E (p)->holsterweaponflags3);
	qc::VR_ADMelee_Placed (E (p)->holsterweapon4, E (p)->holsterweaponflags4);
	qc::VR_ADMelee_Placed (E (p)->holsterweapon5, E (p)->holsterweaponflags5);
}

// vr_ad_melee.qc:89
void VR_ADMelee_DropOne (Ent self, float xKind, float xSide)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADMelee_DropOne);
	bi::makevectors (self->angles);
	glm::vec3 v0 = self->origin + (G->v_forward * 10.0f);
	v0 = v0 + (G->v_right * (8.0f * xSide));
	glm::vec3 at = v0 +
	               (qc::VR_ADMelee_Heavy (xKind) != 0.0f ? glm::vec3 (0.0f, 0.0f, 16.0f) : glm::vec3 (0.0f, 0.0f, 8.0f));
	glm::vec3 vel = ((G->v_forward * 60.0f) + (G->v_right * ((xSide * 30.0f) + (qc::crandom () * 20.0f)))) +
	                glm::vec3 (0.0f, 0.0f, 120.0f);
	// entity w = CreateThrownWeapon(self, WID_SWORD, VR_ADMelee_Flags(xKind), WeaponInst_New(0),
	float t0 = qc::VR_ADMelee_Flags (xKind);
	float t1 = qc::WeaponInst_New (0.0f).bits ();
	// WeaponIdToThrowDamage(WID_SWORD));
	v0 = qc::randomVec (60.0f);
	float t90 = qc::WeaponIdToThrowDamage (13.0f);
	F (54559) = 0.0f;
	F (54562) = 0.0f;
	F (54605) = t90;
	int w = QCALLI (qc::CreateThrownWeapon, self, 13.0f, t0, t1, at, self->angles, vel, v0);
	// (vr_enemy_held_drops 0)
	qc::VR_EnemyHeld_Scenery (Ent (w));
	if (w != G->world.ofs ())
	{
		G->vr_admelee_dropped = G->vr_admelee_dropped + 1.0f;
	}
}

// vr_ad_melee.qc:108
float VR_ADMelee_KnightSwordOf (float t)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADMelee_KnightSwordOf);
	if (t == qk::ad_CT_MONKNIGHT)
	{
		return 1.0f;
	}
	if ((t == qk::ad_CT_MONHELLK) || (t == qk::ad_CT_MONDLORD) || (t == qk::ad_CT_MONDGUARDQ))
	{
		return 2.0f;
	}
	return 0.0f;
}

// vr_ad_melee.qc:117
float VR_ADMelee_PhantomDrop (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADMelee_PhantomDrop);
	if (!qbi::cvar_hget (G->cvarh_vr_admelee_drops) || QCPP_SNE (self->classname, qstr::monster_sword))
	{
		return 0.0f;
	}
	qc::VR_ADMelee_DropOne (self, qk::VR_ADMELEE_PHANTOM, 1.0f);
	int t90 = qc::VR_ADMelee_Name (qk::VR_ADMELEE_PHANTOM).id ();
	bi::dprint (bi::sprintf (qstr::admelee_s_drops_its_s_nl, self->classname.bits (), QF (t90)));
	return 1.0f;
}

// vr_ad_melee.qc:128
void VR_ADMelee_Drop (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADMelee_Drop);
	if (!QI (qbi::cvar_hget (G->cvarh_vr_admelee_drops)))
	{
		return;
	}
	// (AD's: its class is its knight's, its sword no knight's sword)
	if (QCPP_SEQ (self->classname, qstr::monster_sword))
	{
		if (qc::VR_ADMelee_PhantomDrop (self) != 0.0f)
		{
			self.set (&qfields::ad_gib3mdl, G->ad_string_null);
			self.set (&qfields::ad_gib2mdl, G->ad_string_null);
			self.set (&qfields::ad_gib1mdl, G->ad_string_null);
			bi::setmodel (self, G->ad_string_null);
		}
		return;
	}
	float ks = qc::VR_ADMelee_KnightSwordOf (self->ad_classtype);
	if (ks != 0.0f)
	{
		qc::VR_DropKnightSword (self, float (ks == 2.0f));
		G->vr_admelee_dropped = G->vr_admelee_dropped + 1.0f;
		if (self->ad_classtype == qk::ad_CT_MONDLORD)
		{
			// (the death lord's sword is its second gib, its head the first)
			self.set (&qfields::ad_gib2mdl, G->ad_string_null);
		}
		else
		{
			self.set (&qfields::ad_gib1mdl, G->ad_string_null);
		}
		bi::dprint (bi::sprintf (qstr::admelee_s_drops_a_s_nl,
		                         self->classname.bits (),
		                         ks == 2.0f ? qstr::hell_knight_s_sword.id () : qstr::knight_s_sword.id ()));
		return;
	}
	float kind = qc::VR_ADMelee_ForClass (self->ad_classtype);
	if (!QI (kind))
	{
		return;
	}
	qc::VR_ADMelee_DropOne (self, kind, 1.0f);
	// (it fell as ours: AD's gibs throw no second one)
	self.set (&qfields::ad_gib1mdl, G->ad_string_null);
	if (kind == qk::VR_ADMELEE_FURY)
	{
		// (its left hand's)
		qc::VR_ADMelee_DropOne (self, kind, -1.0f);
		self.set (&qfields::ad_gib2mdl, G->ad_string_null);
	}
	float t1 = qc::VR_ADMelee_Name (kind).bits ();
	bi::dprint (bi::sprintf (qstr::admelee_s_drops_its_s_s,
	                         self->classname.bits (),
	                         t1,
	                         kind == qk::VR_ADMELEE_FURY ? qstr::two.id () : qstr::empty.id ()));
}

// vr_ad_melee.qc:190
void VR_Flail_Rattle (Ent p, float, float xSpeed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Flail_Rattle);
	if (!qbi::cvar_hget (G->cvarh_vr_flail_rattle) || !qbi::cvar_hget (G->cvarh_vr_ad_mounted))
	{
		return;
	}
	G->vr_flail_rattles = G->vr_flail_rattles + 1.0f;
	// sound(p, CHAN_AUTO, VR_FLAIL_RATTLE, min(1, cvar_hget(cvarh_vr_flail_rattle) * (0.25 + xSpeed / 25)), ATTN_NORM);
	float t91 = qbi::min_ (1.0f, qbi::cvar_hget (G->cvarh_vr_flail_rattle) * (0.25f + (xSpeed / 25.0f)));
	qc::sound (p, qk::CHAN_AUTO, Str (G->VR_FLAIL_RATTLE_), t91, qk::ATTN_NORM);
}

// vr_ad_melee.qc:202
void VR_Flail_Hit (Ent p, float xHand, Ent t, glm::vec3 xAt, glm::vec3 xDir, float xSpeed, float xMass)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Flail_Hit);
	float before;
	float least = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_flail_min_speed));
	if (((xSpeed <= least) || (E (p)->health <= 0.0f)) || !(float)((int)E (p)->flags & (int)qk::FL_CLIENT))
	{
		return;
	}
	// (the other hand on its handle)
	float t3 = !(!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_2H_AIMING));
	if (t3 != 0.0f)
	{
		F (OFS_RETURN) = qc::VRIsHandEmpty (p, (0.0f * (xHand != qk::cVR_OffHand)) + float (xHand == qk::cVR_OffHand));
	}
	float xBoth = t3 && F (OFS_RETURN);
	if ((t != G->world) && !E (t)->takedamage && (E (t)->solid != qk::SOLID_BSP))
	{
		// (a prop that takes no damage: the head knocks it, in the physics)
		return;
	}
	t3 = qbi::cvar_hget (G->cvarh_vr_flail_damage) * xMass;
	float dmg = (t3 * (xSpeed - least)) * (xBoth != 0.0f ? qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_flail_2h)) : 1.0f);
	float most = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_flail_max_damage));
	dmg = qbi::min_ (qbi::max_ (dmg, qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_flail_min_damage))), most);
	if (dmg <= 0.0f)
	{
		return;
	}
	{
		const SelfScope selfScope (p);
		int b = qc::VR_Blow (game::self (), xHand).ofs ();
		int cEnt = E (b)->mh_c_ent.ofs ();
		glm::vec3 cPos = E (b)->mh_c_pos;
		glm::vec3 cDir = E (b)->mh_c_dir;
		glm::vec3 cNormal = E (b)->mh_c_normal;
		float strength = E (b)->mh_strength;
		float counter = E (b)->mh_counter;
		float speed = E (b)->mh_speed;
		float dmgSpeed = E (b)->mh_dmgspeed;
		Ent (b).set (&qfields::mh_c_ent, t);
		Ent (b).set (&qfields::mh_c_pos, xAt);
		Ent (b).set (&qfields::mh_c_dir, qbi::normalize (xDir));
		Ent (b).set (&qfields::mh_c_normal, glm::vec3 (0.0f, 0.0f, 0.0f) - E (b)->mh_c_dir);
		Ent (b).set (&qfields::mh_strength, 1.0f);
		Ent (b).set (&qfields::mh_counter, 0.0f);
		Ent (b).set (&qfields::mh_speed, xSpeed);
		Ent (b).set (&qfields::mh_dmgspeed, xSpeed);
		qc::VRSetMeleeHitSoundPlayed (game::self (), xHand, 0.0f);
		qc::VR_Hit_Begin (qk::QVR_HITKIND_MELEE, xHand, glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
		// (no strength cap: its damage is its own)
		G->vr_mdmg_core = 0.0f;
		G->vr_melee_blunt = 1.0f;
		G->vr_sgib_at = xAt;
		G->vr_melee_blowhand = xHand + 1.0f;
		G->vr_flail_damage = dmg;
		before = E (t)->health;
		qc::VR_Flail_Rattle (p, xHand, xSpeed);
		qc::W_SwordMelee (xHand);
		G->vr_flail_damage = 0.0f;
		G->vr_melee_blowhand = 0.0f;
		G->vr_melee_blunt = 0.0f;
		G->vr_sgib_at = glm::vec3 (0.0f, 0.0f, 0.0f);
		qc::VR_Hit_End ();
		Ent (b).set (&qfields::mh_c_ent, Ent (cEnt));
		Ent (b).set (&qfields::mh_c_pos, cPos);
		Ent (b).set (&qfields::mh_c_dir, cDir);
		Ent (b).set (&qfields::mh_c_normal, cNormal);
		Ent (b).set (&qfields::mh_strength, strength);
		Ent (b).set (&qfields::mh_counter, counter);
		Ent (b).set (&qfields::mh_speed, speed);
		Ent (b).set (&qfields::mh_dmgspeed, dmgSpeed);
	}
	G->vr_flail_hits = G->vr_flail_hits + 1.0f;
	G->vr_flail_last = dmg;
	G->vr_flail_last_speed = xSpeed;
	if (qbi::cvar_hget (G->cvarh_vr_flail_debug) != 0.0f)
	{
		bi::bprint (bi::sprintf (qstr::flail_hand_g_hit_s_at,
		                         xHand,
		                         t == G->world ? qstr::the_level.id () : E (t)->classname.id (),
		                         xSpeed,
		                         xMass,
		                         xBoth != 0.0f ? qstr::two_hands.id () : qstr::empty.id (),
		                         dmg,
		                         before));
	}
}

// vr_ad_melee.qc:296
float VR_FlailHead_IsFlail (Ent w)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlailHead_IsFlail);
	return QCPP_SEQ (E (w)->classname, qstr::thrown_weapon) && (E (w)->weapon == WID_SWORD) &&
	       (qc::VR_ADMelee_Kind (E (w)->weaponflags) == qk::VR_ADMELEE_FLAIL);
}

// vr_ad_melee.qc:302
Ent VR_FlailHead_Of (Ent w)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlailHead_Of);
	int h = E (w)->vr_fuellink.ofs ();
	if ((QCPP_ENOT (h) || !E (h)->modelindex || QCPP_SNE (E (h)->classname, qstr::vr_flailhead)) || E (h)->vr_fuellink != w)
	{
		return G->world;
	}
	return Ent (h);
}

// vr_ad_melee.qc:313
Ent VR_FlailHead_Handle (Ent h)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlailHead_Handle);
	int w = E (h)->vr_fuellink.ofs ();
	if ((QCPP_ENOT (w) || !E (w)->modelindex || (E (w)->vr_fuellink != h)) || !qc::VR_FlailHead_IsFlail (Ent (w)))
	{
		return G->world;
	}
	return Ent (w);
}

// vr_ad_melee.qc:323
void VR_FlailHead_Think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlailHead_Think);
	int w = qc::VR_FlailHead_Handle (self).ofs ();
	if (QCPP_ENOT (w) || !qbi::cvar_hget (G->cvarh_vr_flail_world))
	{
		if (w)
		{
			Ent (w).set (&qfields::vr_fuellink, G->world);
		}
		if (qbi::cvar_hget (G->cvarh_developer) != 0.0f)
		{
			bi::dprint (bi::sprintf (qstr::admelee_a_flail_s_head_at, self->origin));
		}
		bi::remove (self);
		return;
	}
	if (self->vr_flailhead_grace && (G->time >= self->vr_flailhead_grace))
	{
		self.set (&qfields::vr_flailhead_grace, 0.0f);
		// (it meets its dropper again; its handle never: the rope's joint keeps them apart)
		self.set (&qfields::owner, Ent (w));
	}
	self.set (&qfields::nextthink, G->time + 0.00999999978f);
}

// vr_ad_melee.qc:353
void VR_FlailHead_Impact (float xSpeed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlailHead_Impact);
	float ternary;
	int w = qc::VR_FlailHead_Handle (G->self).ofs ();
	float t0 = qbi::cvar_hget (G->cvarh_developer);
	float t1 = G->other != G->world;
	if (t0 && t1)
	{
		t0 = E (G->self)->owner.bits ();
		t1 = E (G->self)->vr_flailhead_grace != 0.0f;
		if (QI (t1))
		{
			t1 = E (G->self)->vr_flailhead_grace;
			ternary = t1 - G->time;
		}
		else
		{
			ternary = 0.0f;
		}
		bi::dprint (bi::sprintf (qstr::admelee_a_flail_s_head_met,
		                         E (G->other)->classname.bits (),
		                         xSpeed,
		                         E (QI (t0))->classname.bits (),
		                         ternary));
	}
	t0 = G->other != G->world;
	if (QI (t0))
	{
		t1 = E (G->self)->vr_flailhead_grace;
		float t2 = (t1 != 0.0f) && (G->other == E (G->self)->owner);
		t1 = t1 && t2;
		if (!QI (t1))
		{
			if (w)
			{
				t2 = E (w)->fg_state != 0.0f;
			}
			t2 = QF (w) && t2 && (G->other == E (w)->fg_player);
		}
		t1 = t1 || t2;
	}
	if (t0 && t1)
	{
		G->vr_flailhead_spared = G->vr_flailhead_spared + 1.0f;
		return;
	}
	int was = E (G->self)->owner.ofs ();
	float spare = E (G->self)->vr_flailhead_grace > 0.0f && E (G->self)->throwhit != qk::QVR_THROWHIT_NEVER_HIT;
	qc::VR_SolidProp_Impact (xSpeed);
	if (spare && (E (G->self)->owner.ofs () != was))
	{
		game::self ().set (&qfields::owner, Ent (was));
	}
}

// vr_ad_melee.qc:375
void VR_FlailHead_Attach (Ent xGun, Ent xFrom)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlailHead_Attach);
	int t90;
	float t0 = (!qc::VR_FlailHead_IsFlail (xGun) || !qbi::cvar_hget (G->cvarh_vr_flail_world)) ||
	           !qbi::cvar_hget (G->cvarh_vr_ad_mounted);
	if (!QI (t0))
	{
		t90 = qc::VR_FlailHead_Of (xGun).ofs ();
	}
	if (t0 || QF (t90))
	{
		// (without AD's data there is no head to make: the handle is the knight's sword standing in)
		return;
	}
	int h = bi::spawn ().ofs ();
	Ent (h).set (&qfields::classname, qstr::vr_flailhead);
	Ent (h).set (&qfields::netname, qstr::flail_head);
	Ent (h).set (&qfields::movetype, qk::MOVETYPE_TOSS);
	Ent (h).set (&qfields::solid, qk::SOLID_NOT_BUT_TOUCHABLE);
	// setmodel(h, VR_FLAILHEAD_MODEL);
	bi::setmodel (Ent (h), Str (G->VR_FLAILHEAD_MODEL_));
	glm::vec3 v0 = bi::modelbounds (Ent (h), 0.0f);
	bi::setsize (Ent (h), v0, bi::modelbounds (Ent (h), 1.0f));
	Ent (h).set (&qfields::owner, xGun);
	glm::vec3 at = glm::vec3 (0.0f, 0.0f, 0.0f);
	glm::vec3 vel = glm::vec3 (0.0f, 0.0f, 0.0f);
	if ((float)((int)E (xFrom)->flags & (int)qk::FL_CLIENT) != 0.0f)
	{
		float dm = qvne (E (xFrom)->vr_flail_head, glm::vec3 (0.0f, 0.0f, 0.0f))
		               ? qbi::vlen (E (xFrom)->vr_flail_head - E (xGun)->origin)
		               : 1000000.0f;
		float doff = qvne (E (xFrom)->vr_flail_offhead, glm::vec3 (0.0f, 0.0f, 0.0f))
		                 ? qbi::vlen (E (xFrom)->vr_flail_offhead - E (xGun)->origin)
		                 : 1000000.0f;
		if ((dm < 1000000.0f) && (dm <= doff))
		{
			at = E (xFrom)->vr_flail_head;
			vel = E (xFrom)->vr_flail_headvel;
			// (taken: not a second flail's)
			xFrom.set (&qfields::vr_flail_head, glm::vec3 (0.0f, 0.0f, 0.0f));
		}
		else if (doff < 1000000.0f)
		{
			at = E (xFrom)->vr_flail_offhead;
			vel = E (xFrom)->vr_flail_offheadvel;
			xFrom.set (&qfields::vr_flail_offhead, glm::vec3 (0.0f, 0.0f, 0.0f));
		}
	}
	if (qvne (at, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// (out of his body before it meets it)
		Ent (h).set (&qfields::owner, xFrom);
		Ent (h).set (&qfields::vr_flailhead_grace, G->time + 1.0f);
		G->vr_flailhead_handed = G->vr_flailhead_handed + 1.0f;
	}
	else
	{
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (xGun)->angles.y);
		v0 = E (xGun)->origin;
		t0 = qbi::cvar_hget (G->cvarh_vr_flail_chain);
		t0 = t0 * qc::VRMetersToUnits ();
		at = (v0 + (G->v_right * qbi::min_ (24.0f, qbi::max_ (2.0f, t0 * 0.899999976f)))) + glm::vec3 (0.0f, 0.0f, 4.0f);
		bi::traceline (E (xGun)->origin, at, 1.0f, xGun);
		if (G->trace_fraction < 1.0f)
		{
			// (short of a wall)
			at = E (xGun)->origin + ((G->trace_endpos - E (xGun)->origin) * 0.699999988f);
		}
		vel = E (xGun)->velocity;
		if ((float)((int)E (xFrom)->flags & (int)qk::FL_MONSTER) != 0.0f)
		{
			// (a monster's drop or throw: out of its body before it meets it)
			Ent (h).set (&qfields::owner, xFrom);
			Ent (h).set (&qfields::vr_flailhead_grace, G->time + 1.0f);
		}
		// (a monster's: not on a player just yet, as its handle: VR_Prop_Flung)
	}
	Ent (h).set (&qfields::vr_monster_drop, E (xGun)->vr_monster_drop);
	// (its ring, +x, towards the handle)
	Ent (h).set (&qfields::angles, bi::vectoangles (E (xGun)->origin - at));
	bi::setorigin (Ent (h), at);
	Ent (h).set (&qfields::velocity, vel);
	Ent (h).set (&qfields::vr_fuellink, xGun);
	xGun.set (&qfields::vr_fuellink, Ent (h));
	Ent (h).set (&qfields::vr_prop_mass, qbi::max_ (0.200000003f, qbi::cvar_hget (G->cvarh_vr_flail_mass)));
	Ent (h).set (&qfields::touch, game::Fn (fnum::SUB_Null));
	Ent (h).set (&qfields::vr_impact, game::Fn (fnum::VR_FlailHead_Impact));
	// (not thrown yet: QVR_THROWHIT_NEVER_HIT, 0, is a throw in flight)
	Ent (h).set (&qfields::throwhit, qk::QVR_THROWHIT_HIT);
	t0 = E (h)->vr_flailhead_grace;
	float t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = (float)((int)E (xFrom)->flags & (int)qk::FL_CLIENT);
	}
	if (t0 && t1)
	{
		// (his: the flung hit's attacker, and spared as it leaves the hand: VR_Prop_Flung)
		Ent (h).set (&qfields::carry_letgo, xFrom);
		Ent (h).set (&qfields::carry_letgo_time, G->time);
	}
	// (nothing to take: a hand carries it, VR_Carry_Setup)
	Ent (h).set (&qfields::handtouch, game::Fn (fnum::SUB_Null));
	qc::VR_Carry_Setup (Ent (h));
	Ent (h).set (&qfields::think, game::Fn (fnum::VR_FlailHead_Think));
	Ent (h).set (&qfields::nextthink, G->time + 0.00999999978f);
	G->vr_flailhead_made = G->vr_flailhead_made + 1.0f;
	if (qbi::cvar_hget (G->cvarh_developer) != 0.0f)
	{
		bi::dprint (bi::sprintf (qstr::admelee_a_flail_s_head_made,
		                         at,
		                         qbi::vlen (at - E (xGun)->origin),
		                         E (h)->vr_flailhead_grace != 0.0f ? qstr::the_hand_s.id () : qstr::beside_it.id ()));
	}
}

// vr_ad_melee.qc:459
void VR_FlailHead_Taken (Ent xGun, Ent xPlayer, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlailHead_Taken);
	int h = qc::VR_FlailHead_Of (xGun).ofs ();
	if (!h)
	{
		return;
	}
	if ((float)((int)E (xPlayer)->flags & (int)qk::FL_CLIENT) != 0.0f)
	{
		if (xHand == qk::cVR_MainHand)
		{
			xPlayer.set (&qfields::vr_flail_head, E (h)->origin);
			xPlayer.set (&qfields::vr_flail_headvel, E (h)->velocity);
			xPlayer.set (&qfields::vr_flail_taken, G->time);
		}
		else
		{
			xPlayer.set (&qfields::vr_flail_offhead, E (h)->origin);
			xPlayer.set (&qfields::vr_flail_offheadvel, E (h)->velocity);
			xPlayer.set (&qfields::vr_flail_offtaken, G->time);
		}
		G->vr_flailhead_taken = G->vr_flailhead_taken + 1.0f;
	}
	xGun.set (&qfields::vr_fuellink, G->world);
	bi::remove (Ent (h));
}

// vr_ad_melee.qc:486
void VR_FlailHead_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlailHead_Frame);
	if (G->time < G->vr_flailhead_next)
	{
		return;
	}
	G->vr_flailhead_next = G->time + 0.5f;
	if (!qbi::cvar_hget (G->cvarh_vr_flail_world) || !qbi::cvar_hget (G->cvarh_vr_ad_mounted))
	{
		return;
	}
	int w = bi::find (G->world, fld::classname, qstr::thrown_weapon).ofs ();
	while (frame.turn () && w)
	{
		if (qc::VR_FlailHead_IsFlail (Ent (w)) && QCPP_ENOT (qc::VR_FlailHead_Of (Ent (w))))
		{
			qc::VR_FlailHead_Attach (Ent (w), G->world);
		}
		w = bi::find (Ent (w), fld::classname, qstr::thrown_weapon).ofs ();
	}
}

// vr_ad_melee.qc:516
void VR_ADMelee_Report (Str xWhat, float xOk)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADMelee_Report);
	int ternary;
	if (xOk != 0.0f)
	{
		ternary = qstr::pass.id ();
	}
	else
	{
		ternary = qstr::fail.id ();
	}
	bi::bprint (bi::sprintf (qstr::admelee_s_s_nl, xWhat, ternary));
	G->vr_admelee_ok = G->vr_admelee_ok && xOk;
}

// vr_ad_melee.qc:523
void VR_ADMelee_Take (Ent p, Ent w, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADMelee_Take);
	// VRGiveEntWeapon(p, xHand, WID_FIST, 0, 0);
	qc::VRGiveEntWeapon (p, xHand, 0.0f, 0.0f, 0.0f);
	int was = G->self.ofs ();
	int wasOther = G->other.ofs ();
	p.set (&qfields::touchinghand, xHand);
	w.set (&qfields::handtouch_hand, xHand);
	w.set (&qfields::handtouch_ent, p);
	G->other = p;
	G->self = w;
	float catching = G->forcegrabCatching;
	G->forcegrabCatching = 1.0f;
	QCALLD (E (w)->handtouch);
	G->forcegrabCatching = catching;
	G->self = Ent (was);
	G->other = Ent (wasOther);
}

// vr_ad_melee.qc:542
void VR_ADMelee_Hand (Ent p, float xHand, float xFlags)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADMelee_Hand);
	// entity w = CreateThrownWeapon(p, WID_SWORD, xFlags, WeaponInst_New(0), p.origin, p.angles, '0 0 0', '0 0 0',
	int t90 = qc::WeaponInst_New (0.0f).ofs ();
	F (54559) = 0.0f;
	F (54562) = 0.0f;
	F (54605) = 0.0f;
	int w = QCALLI (qc::CreateThrownWeapon,
	                p,
	                13.0f,
	                xFlags,
	                QF (t90),
	                E (p)->origin,
	                E (p)->angles,
	                glm::vec3 (0.0f, 0.0f, 0.0f),
	                glm::vec3 (0.0f, 0.0f, 0.0f));
	if (w != G->world.ofs ())
	{
		qc::VR_ADMelee_Take (p, Ent (w), xHand);
	}
}

// vr_ad_melee.qc:555
float VR_ADMelee_Blow (Ent p, float xHand, float xBoth)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADMelee_Blow);
	float ternary;
	int t = G->vr_adgun_test_target.ofs ();
	Ent (t).set (&qfields::health, 100000.0f);
	{
		const SelfScope selfScope (p);
		int b = qc::VR_Blow (game::self (), xHand).ofs ();
		bi::makevectors (E (p)->v_angle);
		Ent (b).set (&qfields::mh_c_ent, Ent (t));
		Ent (b).set (&qfields::mh_c_pos, E (t)->origin + glm::vec3 (0.0f, 0.0f, 16.0f));
		Ent (b).set (&qfields::mh_c_dir, G->v_forward);
		Ent (b).set (&qfields::mh_c_normal, glm::vec3 (0.0f, 0.0f, 0.0f) - G->v_forward);
		Ent (b).set (&qfields::mh_strength, 1.0f);
		Ent (b).set (&qfields::mh_counter, 0.0f);
		float bits = E (p)->vrbits0;
		if (xBoth != 0.0f)
		{
			ternary = (float)((int)E (p)->vrbits0 | (int)qk::QVR_VRBITS0_2H_AIMING);
		}
		else
		{
			ternary = E (p)->vrbits0 - (float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_2H_AIMING);
		}
		p.set (&qfields::vrbits0, ternary);
		qc::VRSetMeleeHitSoundPlayed (game::self (), xHand, 0.0f);
		// (as client.qc's blow)
		G->vr_melee_blunt = qc::VR_ADMelee_Blunt (qc::VR_ADMelee_Kind (
		    (E (p)->weaponflags * (xHand != qk::cVR_OffHand)) + (E (p)->weaponflags2 * (xHand == qk::cVR_OffHand))));
		qc::W_SwordMelee (xHand);
		G->vr_melee_blunt = 0.0f;
		p.set (&qfields::vrbits0, bits);
		Ent (b).set (&qfields::mh_c_ent, G->world);
		Ent (b).set (&qfields::mh_c_pos, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	return 100000.0f - E (t)->health;
}

// vr_ad_melee.qc:583
void VR_ADMelee_Hold (Ent p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADMelee_Hold);
	glm::vec3 d;
	{
		const SelfScope selfScope (p);
		glm::vec3 v6 = (E (G->self)->muzzlepos * float (xHand != qk::cVR_OffHand)) +
		               (E (G->self)->offmuzzlepos * float (xHand == qk::cVR_OffHand));
		d = v6 - ((E (G->self)->handpos * float (xHand != qk::cVR_OffHand)) +
		          (E (G->self)->offhandpos * float (xHand == qk::cVR_OffHand)));
		bi::makevectors (qc::VRGetWeaponFireRot (game::self (), xHand));
	}
	bi::bprint (bi::sprintf (qstr::admelee_hold_hand_g_s_tip,
	                         xHand,
	                         xHand == qk::cVR_OffHand ? E (p)->weaponmodel2.id () : E (p)->weaponmodel.id (),
	                         qbi::vlen (d),
	                         qdot (d, G->v_forward),
	                         qdot (d, G->v_right),
	                         qdot (d, G->v_up)));
}

// vr_ad_melee.qc:594
float VR_ADMelee_ClassOf (float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADMelee_ClassOf);
	if (xKind == qk::VR_ADMELEE_FURY)
	{
		return qk::ad_CT_MONDFURY;
	}
	if (xKind == qk::VR_ADMELEE_DKNIGHT)
	{
		return qk::ad_CT_MONDKNIGHT;
	}
	if (xKind == qk::VR_ADMELEE_ZKNIGHT)
	{
		return qk::ad_CT_MONZOMBIEK;
	}
	if (xKind == qk::VR_ADMELEE_DGUARD)
	{
		return qk::ad_CT_MONDGUARD;
	}
	if (xKind == qk::VR_ADMELEE_HAMMER)
	{
		return qk::ad_CT_MONHOGREHAM;
	}
	// (Rogue's: found by its classname, monster_sword)
	if (xKind == qk::VR_ADMELEE_PHANTOM)
	{
		return -1.0f;
	}
	if (xKind == qk::VR_ADMELEE_DPRINCE)
	{
		return qk::ad_CT_MONDPRINCE;
	}
	if (xKind == qk::VR_ADMELEE_JUSTICE)
	{
		return qk::ad_CT_MONJUSTICE;
	}
	if (xKind == qk::VR_ADMELEE_JUDGE)
	{
		return qk::ad_CT_MONJUDGE;
	}
	if (xKind == qk::VR_ADMELEE_FLAIL)
	{
		return qk::ad_CT_MONDSERG;
	}
	return qk::ad_CT_MONHOGREMAC;
}

// vr_ad_melee.qc:610
void VR_ADMelee_Finish ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADMelee_Finish);
	float reach;
	int p = E (G->self)->owner.ofs ();
	{
		const SelfScope selfScope {Ent (p)};
		// float reach = vlen(VRGetMuzzlePos(cVR_MainHand) - VRGetHandPos(cVR_MainHand));
		glm::vec3 v6 = (E (G->self)->muzzlepos * 1.0f) + (E (G->self)->offmuzzlepos * 0.0f);
		reach = qbi::vlen (v6 - ((E (G->self)->handpos * 1.0f) + (E (G->self)->offhandpos * 0.0f)));
	}
	bi::sprintf (qstr::held_a_moment_on_s_its, E (p)->weaponmodel.bits (), reach);
	// p.weaponmodel == WeaponIdToModel(WID_SWORD, vr_admelee_flags) && reach > 15);
	int t0 = E (p)->weaponmodel.id ();
	float t1 = F (OFS_RETURN);
	t0 = QI (QCPP_SEQ (t0, qc::WeaponIdToModel (13.0f, G->vr_admelee_flags)));
	qc::VR_ADMelee_Report (Str (QI (t1)), float (QF (t0) && (reach > 15.0f)));
	qc::VR_ADMelee_Hold (Ent (p), qk::cVR_MainHand);
	if (qc::VR_ADMelee_Kind (G->vr_admelee_flags) == qk::VR_ADMELEE_FURY)
	{
		qc::VR_ADMelee_Hold (Ent (p), qk::cVR_OffHand);
	}
	bi::cvar_set (qstr::vr_weapon_grip_mode, Str (QI (bi::ftos (G->vr_admelee_grip).bits ())));
	t1 = qc::WeaponNameOf (WID_SWORD, G->vr_admelee_flags).bits ();
	bi::bprint (bi::sprintf (qstr::admelee_s_test_s_nl, t1, G->vr_admelee_ok != 0.0f ? qstr::pass.id () : qstr::fail.id ()));
	bi::remove (G->self);
}

// vr_ad_melee.qc:629
void VR_ADMelee_Think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADMelee_Think);
	float t1 = F (77525); // (read before written on a path: the VM's slot)
	float t2 = F (77526); // (read before written on a path: the VM's slot)
	float t10 = F (77534); // (read before written on a path: the VM's slot)
	float k, want, ternary, n, ternary_77513, thing, ternary_77518, one, two, share, ternary_77522, off, t0, t5, t7, t8,
	    t11, t13, t16, t20, t24, t27;
	int t3 = I (77527); // (read before written on a path: the VM's slot)
	int t25 = I (77549); // (read before written on a path: the VM's slot)
	int t28 = I (86908); // (read before written on a path: the VM's slot)
	int p, m, e, ternary_77505, ternary_77506, ternary_77507, w1, w2, t, ternary_77512, ternary_77514, ternary_77516,
	    ternary_77517, t17, t21;
	p = E (G->self)->owner.ofs ();
	k = qc::VR_ADMelee_Kind (G->vr_admelee_flags);
	if (k == qk::VR_ADMELEE_FURY)
	{
		ternary = 2.0f;
	}
	else
	{
		ternary = 1.0f;
	}
	want = ternary;
	if (G->vr_admelee_step == 0.0f)
	{
		m = G->world.ofs ();
		e = bi::nextent (G->world).ofs ();
		for (;;)
		{
			frame.loop ();
			if (!e)
				break;
			if (G->vr_admelee_class < 0.0f)
			{
				t0 = E (e)->classname.bits ();
				ternary_77505 = QI (QCPP_SEQ (QI (t0), qstr::monster_sword));
			}
			else
			{
				t0 = E (e)->ad_classtype;
				ternary_77505 = QI (t0 == G->vr_admelee_class);
			}
			if (ternary_77505)
			{
				t0 = E (e)->health > 0.0f;
			}
			t0 = QF (ternary_77505) && t0;
			if (QI (t0))
			{
				t1 = QCPP_ENOT (m);
				if (!QI (t1))
				{
					t2 = qbi::vlen (E (e)->origin - E (p)->origin);
					t2 = t2 < qbi::vlen (E (m)->origin - E (p)->origin);
				}
				t1 = t1 || t2;
			}
			if (t0 && t1)
			{
				m = e;
			}
			e = bi::nextent (Ent (e)).ofs ();
		}
		if (m)
		{
			ternary_77506 = E (m)->classname.id ();
		}
		else
		{
			ternary_77506 = qstr::monster.id ();
		}
		bi::sprintf (qstr::a_living_s_near_you, ternary_77506);
		qc::VR_ADMelee_Report (Str (QI (F (OFS_RETURN))), float (m != G->world.ofs ()));
		if (!m)
		{
			bi::remove (G->self);
			return;
		}
		G->vr_admelee_count = G->vr_admelee_dropped;
		qc::T_Damage (Ent (m), Ent (p), Ent (p), E (m)->health + 5.0f);
		bi::sprintf (qstr::killed_health_g_dropped_g, E (m)->health, G->vr_admelee_dropped - G->vr_admelee_count);
		t0 = E (m)->health <= 0.0f;
		t1 = F (OFS_RETURN);
		if (QI (t0))
		{
			t2 = (G->vr_admelee_dropped - G->vr_admelee_count) == want;
		}
		qc::VR_ADMelee_Report (Str (QI (t1)), float (t0 && t2));
		bi::sprintf (qstr::ad_s_gibs_throw_none_gib1, E (m)->ad_gib1mdl.bits (), E (m)->ad_gib2mdl.bits ());
		t1 = F (OFS_RETURN);
		if (G->vr_admelee_class == qk::ad_CT_MONDLORD)
		{
			ternary_77507 = QI (QCPP_SEQ (E (m)->ad_gib2mdl, G->ad_string_null));
		}
		else
		{
			t0 = QCPP_SEQ (E (m)->ad_gib1mdl, G->ad_string_null);
			if (QI (t0))
			{
				t2 = want == 1.0f;
				if (!QI (t2))
				{
					t3 = QI (QCPP_SEQ (E (m)->ad_gib2mdl, G->ad_string_null));
				}
				t2 = t2 || QF (t3);
			}
			ternary_77507 = QI (t0 && t2);
		}
		qc::VR_ADMelee_Report (Str (QI (t1)), QF (ternary_77507));
		if (k == qk::VR_ADMELEE_PHANTOM)
		{
			bi::sprintf (qstr::its_body_gone_model_index_g, E (m)->modelindex);
			qc::VR_ADMelee_Report (Str (QI (F (OFS_RETURN))), float (E (m)->modelindex == 0.0f));
		}
		G->vr_admelee_step = 1.0f;
		// (the drop lands)
		game::self ().set (&qfields::nextthink, G->time + 1.5f);
		return;
	}
	w1 = G->world.ofs ();
	w2 = G->world.ofs ();
	n = 0.0f;
	t = bi::find (G->world, fld::classname, qstr::thrown_weapon).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!t)
			break;
		t0 = E (t)->weapon == WID_SWORD;
		if (QI (t0))
		{
			t1 = E (t)->weaponflags == G->vr_admelee_flags;
		}
		if (t0 && t1)
		{
			n = n + 1.0f;
			w2 = w1;
			w1 = t;
		}
		t = bi::find (Ent (t), fld::classname, qstr::thrown_weapon).ofs ();
	}
	t0 = qc::WeaponNameOf (WID_SWORD, G->vr_admelee_flags).bits ();
	if (w1)
	{
		ternary_77512 = E (w1)->model.id ();
	}
	else
	{
		ternary_77512 = qstr::none.id ();
	}
	if (w1)
	{
		ternary_77513 = E (w1)->modelindex;
	}
	else
	{
		ternary_77513 = 0.0f;
	}
	if (w1)
	{
		ternary_77514 = E (w1)->netname.id ();
	}
	else
	{
		ternary_77514 = qstr::dash.id ();
	}
	bi::sprintf (qstr::its_s_lying_g_s_model, t0, n, ternary_77512, ternary_77513, ternary_77514);
	t0 = n >= want;
	t1 = F (OFS_RETURN);
	if (QI (t0))
	{
		t2 = E (w1)->modelindex > 0.0f;
	}
	t0 = t0 && t2;
	if (QI (t0))
	{
		// w1.model == WeaponIdToModel(WID_SWORD, vr_admelee_flags) && w1.netname == WeaponNameOf(WID_SWORD, vr_admelee_flags));
		t2 = E (w1)->model.bits ();
		t2 = QCPP_SEQ (QI (t2), qc::WeaponIdToModel (13.0f, G->vr_admelee_flags));
	}
	t0 = t0 && t2;
	if (QI (t0))
	{
		t2 = E (w1)->netname.bits ();
		t2 = QCPP_SEQ (QI (t2), qc::WeaponNameOf (13.0f, G->vr_admelee_flags));
	}
	qc::VR_ADMelee_Report (Str (QI (t1)), float (t0 && t2));
	if (!w1)
	{
		bi::remove (G->self);
		return;
	}
	qc::VRSetHandEmpty (Ent (p), qk::cVR_OffHand);
	qc::VR_ADMelee_Take (Ent (p), Ent (w1), qk::cVR_MainHand);
	// VR_ADMelee_Report(sprintf("taken into the main hand (weapon %g, kind %g, model %s)", VRGetEntWeapon(p, cVR_MainHand),
	t0 = E (p)->weapon;
	t3 = QI (t0 + (E (p)->weapon2 * 0.0f));
	// VR_ADMelee_Kind(VRGetEntWeaponFlags(p, cVR_MainHand)), p.weaponmodel),
	t2 = E (p)->weaponflags;
	F (OFS_RETURN) = qc::VR_ADMelee_Kind (t2 + (E (p)->weaponflags2 * 0.0f));
	// VRGetEntWeapon(p, cVR_MainHand) == WID_SWORD &&
	t3 = QI (bi::sprintf (qstr::taken_into_the_main_hand_weapon, t3, F (OFS_RETURN), E (p)->weaponmodel.bits ()).bits ());
	t5 = E (p)->weapon;
	t7 = (t5 + (E (p)->weapon2 * 0.0f)) == WID_SWORD;
	if (QI (t7))
	{
		// (VRGetEntWeaponFlags(p, cVR_MainHand) & (QVR_WPNFLAG_SWORD_KIND | QVR_WPNFLAG_USE_SECONDARY_AMMO)) == vr_admelee_flags);
		t8 = E (p)->weaponflags;
		t10 = (float)((int)(t8 + (E (p)->weaponflags2 * 0.0f)) & (int)3841.0f) == G->vr_admelee_flags;
	}
	qc::VR_ADMelee_Report (Str (t3), float (t7 && t10));
	thing = qc::VR_Melee_Thing (Ent (p), qk::cVR_MainHand);
	t3 = QI (qc::VR_ADMelee_Flail (k) != 0.0f);
	if (t3)
	{
		bi::sprintf (qstr::its_handle_strikes_nothing_thing_g, thing);
		qc::VR_ADMelee_Report (Str (QI (F (OFS_RETURN))), float (thing == qk::VR_MTHING_NONE));
		F (OFS_RETURN) = qc::WeaponIdToHolsterable (WID_SWORD, G->vr_admelee_flags);
		bi::sprintf (qstr::no_holster_takes_it_g, F (OFS_RETURN));
		t3 = QI (F (OFS_RETURN));
		t7 = !qc::WeaponIdToHolsterable (WID_SWORD, G->vr_admelee_flags);
		qc::VR_ADMelee_Report (Str (t3), t7);
		I (OFS_RETURN) = qc::WeaponNameOf (WID_SWORD, G->vr_admelee_flags).id ();
		t7 = F (OFS_RETURN);
		if (G->vr_admelee_ok != 0.0f)
		{
			ternary_77516 = qstr::pass.id ();
		}
		else
		{
			ternary_77516 = qstr::fail.id ();
		}
		bi::bprint (bi::sprintf (qstr::admelee_s_test_s_nl, t7, ternary_77516));
		bi::cvar_set (qstr::vr_weapon_grip_mode, Str (QI (bi::ftos (G->vr_admelee_grip).bits ())));
		bi::remove (G->self);
		return;
	}
	if (thing == qk::VR_MTHING_AXE)
	{
		ternary_77517 = qstr::a_head_blunt.id ();
	}
	else
	{
		ternary_77517 = qstr::a_sword.id ();
	}
	bi::sprintf (qstr::strikes_as_s, ternary_77517);
	t3 = QI (F (OFS_RETURN));
	t7 = qc::VR_ADMelee_Blunt (k) != 0.0f;
	if (QI (t7))
	{
		ternary_77518 = qk::VR_MTHING_AXE;
	}
	else
	{
		ternary_77518 = qk::VR_MTHING_SWORD;
	}
	qc::VR_ADMelee_Report (Str (t3), float (thing == ternary_77518));
	t3 = QI (qc::VR_ADMelee_Holsterable (k));
	F (OFS_RETURN) = qc::VR_ADMelee_VeryHeavy (Ent (p), qk::cVR_MainHand);
	bi::sprintf (qstr::holsterable_g_very_heavy_g, t3, F (OFS_RETURN));
	t3 = QI (F (OFS_RETURN));
	F (OFS_RETURN) = qc::VR_ADMelee_VeryHeavy (Ent (p), qk::cVR_MainHand);
	t7 = F (OFS_RETURN);
	t7 = t7 == qc::VR_ADMelee_Heavy (k);
	qc::VR_ADMelee_Report (Str (t3), t7);
#ifdef QVR_TESTS
	qc::VR_ADGun_TestPlace (Ent (p), 32.0f);
#endif
	one = qc::VR_ADMelee_Blow (Ent (p), qk::cVR_MainHand, 0.0f);
	two = qc::VR_ADMelee_Blow (Ent (p), qk::cVR_MainHand, 1.0f);
	t3 = QI (qc::VR_ADMelee_Heavy (k) != 0.0f);
	if (t3)
	{
		share = qbi::cvar_hget (G->cvarh_vr_admelee_heavy_1h);
		if (two > 0.0f)
		{
			ternary_77522 = one / two;
		}
		else
		{
			ternary_77522 = 0.0f;
		}
		bi::sprintf (qstr::one_hand_1f_two_hands_1f, one, two, ternary_77522, share);
		t3 = QI (two > 0.0f);
		t7 = F (OFS_RETURN);
		if (t3)
		{
			t10 = qbi::fabs ((one / two) - share) < 0.0199999996f;
		}
		qc::VR_ADMelee_Report (Str (QI (t7)), float (QF (t3) && t10));
	}
	else
	{
		bi::sprintf (qstr::one_hand_1f_two_hands_1f_2, one, two);
		qc::VR_ADMelee_Report (Str (QI (F (OFS_RETURN))), float ((one > 0.0f) && (one == two)));
	}
	if (k == qk::VR_ADMELEE_FURY)
	{
		qc::VR_ADMelee_Report (qstr::its_second_sword_lying, float (w2 != G->world.ofs ()));
		if (w2)
		{
			qc::VR_ADMelee_Take (Ent (p), Ent (w2), qk::cVR_OffHand);
			// VR_ADMelee_Report(sprintf("dual-wielded (main %g kind %g, off %g kind %g)", VRGetEntWeapon(p, cVR_MainHand),
			t3 = QI (E (p)->weapon);
			t11 = QF (t3) + (E (p)->weapon2 * 0.0f);
			// VR_ADMelee_Kind(VRGetEntWeaponFlags(p, cVR_MainHand)), VRGetEntWeapon(p, cVR_OffHand),
			t10 = E (p)->weaponflags;
			t13 = qc::VR_ADMelee_Kind (t10 + (E (p)->weaponflags2 * 0.0f));
			t16 = E (p)->weapon2;
			t17 = QI ((E (p)->weapon * 0.0f) + t16);
			// VR_ADMelee_Kind(VRGetEntWeaponFlags(p, cVR_OffHand))),
			t20 = E (p)->weaponflags2;
			F (OFS_RETURN) = qc::VR_ADMelee_Kind ((E (p)->weaponflags * 0.0f) + t20);
			// VRGetEntWeapon(p, cVR_MainHand) == WID_SWORD && VRGetEntWeapon(p, cVR_OffHand) == WID_SWORD &&
			t11 = bi::sprintf (qstr::dual_wielded_main_g_kind_g, t11, t13, t17, F (OFS_RETURN)).bits ();
			t13 = E (p)->weapon;
			t21 = QI ((t13 + (E (p)->weapon2 * 0.0f)) == 13.0f);
			if (t21)
			{
				t24 = E (p)->weapon2;
				t25 = QI (((E (p)->weapon * 0.0f) + t24) == 13.0f);
			}
			t21 = QI (QF (t21) && QF (t25));
			if (t21)
			{
				// VR_ADMelee_Kind(VRGetEntWeaponFlags(p, cVR_OffHand)) == k);
				t27 = E (p)->weaponflags2;
				t28 = QI (qc::VR_ADMelee_Kind ((E (p)->weaponflags * 0.0f) + t27) == k);
			}
			qc::VR_ADMelee_Report (Str (QI (t11)), float (QF (t21) && QF (t28)));
			off = qc::VR_ADMelee_Blow (Ent (p), qk::cVR_OffHand, 0.0f);
			bi::sprintf (qstr::the_off_hand_s_blow_1f, off);
			qc::VR_ADMelee_Report (Str (QI (F (OFS_RETURN))), float (off > 0.0f));
		}
	}
	bi::remove (G->vr_adgun_test_target);
	G->vr_adgun_test_target = G->world;
	game::self ().set (&qfields::think, game::Fn (fnum::VR_ADMelee_Finish));
	// (the hands' new weapons placed: their tips)
	game::self ().set (&qfields::nextthink, G->time + 0.300000012f);
}

// vr_ad_melee.qc:744
float VR_ADMelee_Carried (Str xWhere, float wid, float xFlags, Str xModel)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADMelee_Carried);
	float k = wid == WID_SWORD ? qc::VR_ADMelee_Kind (xFlags) : 0.0f;
	float ok = k > 0.0f && QCPP_SEQ (xModel, qc::VR_ADMelee_Model (k));
	bi::bprint (bi::sprintf (qstr::admelee_s_weapon_g_kind_g,
	                         xWhere,
	                         wid,
	                         k,
	                         xModel,
	                         ok != 0.0f ? qstr::its_own.id () : qstr::empty.id ()));
	return ok;
}

// vr_ad_melee.qc:756
void VR_ADMelee_TakeNearest (Ent p, float xKeep)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADMelee_TakeNearest);
	float t1 = F (77513); // (read before written on a path: the VM's slot)
	int t14 = I (86920); // (read before written on a path: the VM's slot)
	int best = G->world.ofs ();
	float bestD = 1000.0f;
	int e = bi::nextent (G->world).ofs ();
	while (frame.turn () && e)
	{
		int t0 = QI (QCPP_SEQ (E (e)->classname, qstr::thrown_weapon));
		if (t0)
		{
			t1 = E (e)->weapon == WID_SWORD;
		}
		t0 = QI (QF (t0) && t1);
		if (t0)
		{
			t1 = qc::VR_ADMelee_Kind (E (e)->weaponflags) > 0.0f;
		}
		t0 = QI (QF (t0) && t1);
		if (t0)
		{
			t1 = qbi::vlen (E (e)->origin - E (p)->origin) < bestD;
		}
		if (QF (t0) && t1)
		{
			best = e;
			bestD = qbi::vlen (E (e)->origin - E (p)->origin);
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
	if (!best)
	{
		bi::bprint (qstr::admelee_no_ad_melee_weapon_lying);
		return;
	}
	float flags = E (best)->weaponflags;
	bi::sprintf (qstr::lying_s, E (best)->classname.bits ());
	float ok = qc::VR_ADMelee_Carried (Str (QI (F (OFS_RETURN))), E (best)->weapon, E (best)->weaponflags, E (best)->model);
	qc::VR_ADMelee_Take (p, Ent (best), qk::cVR_MainHand);
	// ok = (VR_ADMelee_Carried("main hand", VRGetEntWeapon(p, cVR_MainHand), VRGetEntWeaponFlags(p, cVR_MainHand),
	ok = qc::VR_ADMelee_Carried (qstr::main_hand,
	                             E (p)->weapon + (E (p)->weapon2 * 0.0f),
	                             E (p)->weaponflags + (E (p)->weaponflags2 * 0.0f),
	                             E (p)->weaponmodel) &&
	     ok;
	int was = G->self.ofs ();
	float hs = xKeep != 0.0f ? qk::QVR_HS_RIGHT_HIP_HOLSTER : qk::QVR_HS_LEFT_HIP_HOLSTER;
	G->self = p;
	qc::setHolsterWeapon (game::self (), hs, WID_FIST);
	// setHolsterWeaponModel(hs, WeaponIdToModel(WID_FIST, 0));
	qc::setHolsterWeaponModel (game::self (), hs, Str (QI (qc::WeaponIdToModel (0.0f, 0.0f).bits ())));
	qc::setHolsterWeaponFlags (game::self (), hs, 0.0f);
	qc::VRSetEntHolsterWeaponInst (p, hs, G->world);
	qc::VRHolsterHandWeapon (game::self (), p, qk::cVR_MainHand, hs);
	float kept = qc::getHolsterWeaponFlags (game::self (), hs);
	G->self = Ent (was);
	if (xKeep != 0.0f)
	{
		float t3 = qc::WeaponNameOf (WID_SWORD, flags).bits ();
		float t5 = qc::VR_ADMelee_Kind (kept);
		bi::bprint (bi::sprintf (qstr::admelee_s_taken_holstered_at_the,
		                         t3,
		                         t5,
		                         ok && (kept == flags) ? qstr::pass.id () : qstr::fail.id ()));
		return;
	}
	ok = qc::VR_ADMelee_Carried (qstr::left_hip_holster,
	                             E (p)->holsterweapon2,
	                             E (p)->holsterweaponflags2,
	                             E (p)->holsterweaponmodel2) &&
	     ok;
	G->self = p;
	qc::VRSetHandEmpty (p, qk::cVR_OffHand);
	qc::VRDrawHolsterWeapon (game::self (), p, qk::cVR_OffHand, qk::QVR_HS_LEFT_HIP_HOLSTER);
	G->self = Ent (was);
	// ok = (VR_ADMelee_Carried("off hand (drawn)", VRGetEntWeapon(p, cVR_OffHand), VRGetEntWeaponFlags(p, cVR_OffHand),
	// p.weaponmodel2) && VRGetEntWeaponFlags(p, cVR_OffHand) == flags && ok);
	int t13 = QI (qc::VR_ADMelee_Carried (qstr::off_hand_drawn,
	                                      (E (p)->weapon * 0.0f) + E (p)->weapon2,
	                                      (E (p)->weaponflags * 0.0f) + E (p)->weaponflags2,
	                                      E (p)->weaponmodel2));
	if (QF (t13) != 0.0f)
	{
		t14 = QI (((E (p)->weaponflags * 0.0f) + E (p)->weaponflags2) == flags);
	}
	ok = (QF (t13) && QF (t14)) && ok;
	// bprint(sprintf("admelee: %s taken, holstered, drawn: %s\n", WeaponNameOf(WID_SWORD, flags), ok ? "PASS" : "FAIL"));
	t14 = QI (qc::WeaponNameOf (13.0f, flags).bits ());
	bi::bprint (
	    bi::sprintf (qstr::admelee_s_taken_holstered_drawn_s, t14, ok != 0.0f ? qstr::pass.id () : qstr::fail.id ()));
}

// vr_ad_melee.qc:805
void VR_ADMelee_ReportCarried (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADMelee_ReportCarried);
	float n = 0.0f;
	n = n + qc::VR_ADMelee_Carried (qstr::main_hand, E (p)->weapon, E (p)->weaponflags, E (p)->weaponmodel);
	n = n + qc::VR_ADMelee_Carried (qstr::off_hand, E (p)->weapon2, E (p)->weaponflags2, E (p)->weaponmodel2);
	n = n +
	    qc::VR_ADMelee_Carried (qstr::holster_0, E (p)->holsterweapon0, E (p)->holsterweaponflags0, E (p)->holsterweaponmodel0);
	n = n +
	    qc::VR_ADMelee_Carried (qstr::holster_1, E (p)->holsterweapon1, E (p)->holsterweaponflags1, E (p)->holsterweaponmodel1);
	n = n +
	    qc::VR_ADMelee_Carried (qstr::holster_2, E (p)->holsterweapon2, E (p)->holsterweaponflags2, E (p)->holsterweaponmodel2);
	n = n +
	    qc::VR_ADMelee_Carried (qstr::holster_3, E (p)->holsterweapon3, E (p)->holsterweaponflags3, E (p)->holsterweaponmodel3);
	n = n +
	    qc::VR_ADMelee_Carried (qstr::holster_4, E (p)->holsterweapon4, E (p)->holsterweaponflags4, E (p)->holsterweaponmodel4);
	n = n +
	    qc::VR_ADMelee_Carried (qstr::holster_5, E (p)->holsterweapon5, E (p)->holsterweaponflags5, E (p)->holsterweaponmodel5);
	bi::bprint (bi::sprintf (qstr::admelee_carried_ad_melee_weapons_on, n));
}

// vr_ad_melee.qc:825
void VR_ADMelee_CurveTest (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADMelee_CurveTest);
	int was = G->self.ofs ();
	G->self = p;
	bi::bprint (bi::sprintf (qstr::admelee_curve_main_hand_s_nl, E (p)->weaponmodel.bits ()));
	float ok = qc::VR_Melee_Line (p, qk::cVR_MainHand, qk::VR_MTHING_SWORD);
	// float kind = VR_ADMelee_Kind(VRGetEntWeaponFlags(p, cVR_MainHand));
	float kind = qc::VR_ADMelee_Kind (E (p)->weaponflags + (E (p)->weaponflags2 * 0.0f));
	glm::vec3 grip = G->vr_mline_grip;
	glm::vec3 far_ = G->vr_mline_far;
	float bend = G->vr_mline_bend;
	glm::vec3 across = qbi::normalize (G->vr_mline_bend_y);
	if (!QI (bend))
	{
		// makevectors(VRGetEntHandRot(p, cVR_MainHand));
		bi::makevectors ((E (p)->handrot * 1.0f) + (E (p)->offhandrot * 0.0f));
		across = G->v_right * -1.0f;
	}
	float most = 0.0f;
	glm::vec3 mostAt = grip;
	float f = 0.270000011f;
	while (frame.turn () && (f < 1.00999999f))
	{
		glm::vec3 at = qc::VR_Melee_At (qbi::min_ (1.0f, f));
		glm::vec3 line = grip + ((far_ - grip) * qbi::min_ (1.0f, f));
		if (qbi::vlen (at - line) > most)
		{
			most = qbi::vlen (at - line);
			mostAt = at;
		}
		f = f + 0.100000001f;
	}
	float s = 0.0f;
	while (frame.turn () && (s < 4.0f))
	{
		f = s == 0.0f ? 0.270000011f : (s == 1.0f ? 0.569999993f : (s == 2.0f ? 0.860000014f : 1.0f));
		glm::vec3 pt = qc::VR_Melee_At (f);
		glm::vec3 off = pt - (grip + ((far_ - grip) * f));
		bi::bprint (bi::sprintf (qstr::admelee_curve_2f_at_2f_2f, f, pt.x, pt.y, pt.z, off.x, off.y, off.z));
		s = s + 1.0f;
	}
	glm::vec3 d = across * 24.0f;
	glm::vec3 v3 = far_ - grip;
	float t2 = qdot (mostAt - grip, far_ - grip);
	glm::vec3 out = qbi::normalize (
	    mostAt - (grip + (v3 * (t2 / qbi::max_ (0.00100000005f, qdot (far_ - grip, far_ - grip))))));
	glm::vec3 outer = (mostAt + (out * 1.5f)) + (d * 0.5f);
	glm::vec3 inner = (mostAt - (out * (most + 1.5f))) + (d * 0.5f);
	// vector half = '1 1 1' * (1 + VR_MELEE_RADIUS);
	glm::vec3 half = glm::vec3 (4.0f, 4.0f, 4.0f);
	float curvedOuter = 0.0f;
	float curvedInner = 0.0f;
	float straightOuter = 0.0f;
	float straightInner = 0.0f;
	qc::VR_Melee_Layout (qk::VR_MTHING_SWORD);
	float i = 0.0f;
	while (frame.turn () && (i < G->vr_mpt_n))
	{
		float t90 = game::at (G->vr_mpt_kind, i);
		if (t90 != qk::VR_MPT_EDGE)
		{
		}
		else
		{
			glm::vec3 c0 = qc::VR_Melee_At (game::at (G->vr_mpt_f, i));
			v3 = far_ - grip;
			v3 = v3 * game::at (G->vr_mpt_f, i);
			glm::vec3 l0 = grip + v3;
			curvedOuter = curvedOuter + float (qc::VR_SegmentBox (c0, c0 + d, outer - half, outer + half) >= 0.0f);
			curvedInner = curvedInner + float (qc::VR_SegmentBox (c0, c0 + d, inner - half, inner + half) >= 0.0f);
			straightOuter = straightOuter + float (qc::VR_SegmentBox (l0, l0 + d, outer - half, outer + half) >= 0.0f);
			straightInner = straightInner + float (qc::VR_SegmentBox (l0, l0 + d, inner - half, inner + half) >= 0.0f);
		}
		i = i + 1.0f;
	}
	G->self = Ent (was);
	float pass = ((ok && (kind == qk::VR_ADMELEE_FURY)) && bend) && (most > 3.0f) && (curvedOuter > 0.0f) &&
	             (curvedInner == 0.0f) && (straightOuter == 0.0f) && (straightInner > 0.0f);
	bi::bprint (bi::sprintf (qstr::admelee_curve_kind_g_bent_g, kind, bend, most));
	bi::bprint (bi::sprintf (qstr::admelee_curve_the_bow_s_outside,
	                         curvedOuter,
	                         straightOuter,
	                         curvedInner,
	                         straightInner,
	                         pass != 0.0f ? qstr::pass.id () : qstr::fail.id ()));
}

// vr_ad_melee.qc:897
void VR_ADMelee_HolsterTest (Ent p, float xNew)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADMelee_HolsterTest);
	float pass = 1.0f;
	float hs = qk::QVR_HS_LEFT_HIP_HOLSTER;
	float k = 0.0f;
	while (frame.turn ())
	{
		float ternary = xNew != 0.0f ? 4.0f : 3.0f;
		if (!(k < ternary))
			break;
		float kind = k == 0.0f ? qk::VR_ADMELEE_HAMMER : (k == 1.0f ? qk::VR_ADMELEE_MACE : qk::VR_ADMELEE_FURY);
		// (`vr_ad_test 135`: the four monster swords)
		if (xNew != 0.0f)
		{
			kind = qk::VR_ADMELEE_PHANTOM + k;
		}
		float flags = qc::VR_ADMelee_Flags (kind);
		qc::VR_ADMelee_Ensure (kind);
		qc::VR_ADMelee_Hand (p, qk::cVR_MainHand, flags);
		int was = G->self.ofs ();
		G->self = p;
		qc::setHolsterWeapon (game::self (), hs, WID_FIST);
		// setHolsterWeaponModel(hs, WeaponIdToModel(WID_FIST, 0));
		qc::setHolsterWeaponModel (game::self (), hs, Str (QI (qc::WeaponIdToModel (0.0f, 0.0f).bits ())));
		qc::setHolsterWeaponFlags (game::self (), hs, 0.0f);
		qc::VRSetEntHolsterWeaponInst (p, hs, G->world);
		float refused = G->vr_holster_refused;
		// VRLetGoAtHolster(p, cVR_MainHand, hs, VRGetEntWeapon(p, cVR_MainHand), VRGetEntWeaponFlags(p, cVR_MainHand), TRUE);
		float t3 = E (p)->weapon + (E (p)->weapon2 * 0.0f);
		float t2 = E (p)->weaponflags;
		float t5 = E (p)->weaponflags2 * 0.0f;
		qc::VRLetGoAtHolster (game::self (), p, 1.0f, hs, t3, t2 + t5, 1.0f);
		t3 = qc::getHolsterWeapon (game::self (), hs) == WID_SWORD;
		if (QI (t3))
		{
			t5 = qc::VR_ADMelee_Kind (qc::getHolsterWeaponFlags (game::self (), hs)) == kind;
		}
		float inHolster = t3 && t5;
		float handEmpty = qc::VRIsHandEmpty (p, qk::cVR_MainHand);
		int lying = G->world.ofs ();
		RadiusList inRange (E (p)->origin, 96.0f);
		int e = inRange.next ();
		while (frame.turn () && e)
		{
			// if((e.classname == "thrown_weapon") && (e.weapon == WID_SWORD) && (VR_ADMelee_Kind(e.weaponflags) == kind))
			t3 = QCPP_SEQ (E (e)->classname, qstr::thrown_weapon);
			if (QI (t3))
			{
				t5 = E (e)->weapon == 13.0f;
			}
			t3 = t3 && t5;
			if (QI (t3))
			{
				t5 = qc::VR_ADMelee_Kind (E (e)->weaponflags) == kind;
			}
			if (t3 && t5)
			{
				lying = e;
			}
			e = inRange.next ();
		}
		G->self = Ent (was);
		float want = qc::VR_ADMelee_Holsterable (kind);
		int ternary_77517 = want != 0.0f ? QI (inHolster && handEmpty)
		                                 : QI (((!inHolster) && handEmpty) && (lying != G->world.ofs ()) &&
		                                       (G->vr_holster_refused > refused));
		float good = QF (ternary_77517);
		int t90 = qc::VR_ADMelee_Name (kind).id ();
		bi::bprint (bi::sprintf (qstr::admelee_holster_s_holsterable_g_in,
		                         QF (t90),
		                         want,
		                         inHolster,
		                         handEmpty,
		                         float (lying != G->world.ofs ()),
		                         G->vr_holster_refused - refused,
		                         good != 0.0f ? qstr::ok.id () : qstr::wrong.id ()));
		pass = pass && good;
		if (lying != G->world.ofs ())
		{
			bi::remove (Ent (lying));
		}
		k = k + 1.0f;
	}
	bi::bprint (bi::sprintf (qstr::admelee_holster_s_nl, pass != 0.0f ? qstr::pass.id () : qstr::fail.id ()));
}

// vr_ad_melee.qc:949
Ent VR_FlailHead_Nearest (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlailHead_Nearest);
	float t2 = F (77504); // (read before written on a path: the VM's slot)
	int best = G->world.ofs ();
	int w = bi::find (G->world, fld::classname, qstr::thrown_weapon).ofs ();
	while (frame.turn () && w)
	{
		float t0 = qc::VR_FlailHead_IsFlail (Ent (w));
		bool t1 = t0 != 0.0f;
		if (t1)
		{
			t1 = QCPP_ENOT (best);
			if (!t1)
			{
				t2 = qbi::vlen (E (w)->origin - E (p)->origin);
				t2 = t2 < qbi::vlen (E (best)->origin - E (p)->origin);
			}
			t1 = t1 || t2;
		}
		if (t0 && t1)
		{
			best = w;
		}
		w = bi::find (Ent (w), fld::classname, qstr::thrown_weapon).ofs ();
	}
	return Ent (best);
}

// vr_ad_melee.qc:962
void VR_FlailHead_Test (float request, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlailHead_Test);
	int was = G->self.ofs ();
	if (request == 165.0f)
	{
		float handles = 0.0f;
		float heads = 0.0f;
		float paired = 0.0f;
		float orphans = 0.0f;
		float bare = 0.0f;
		int e = bi::nextent (G->world).ofs ();
		while (frame.turn () && e)
		{
			if (QCPP_SEQ (E (e)->classname, qstr::vr_flailhead))
			{
				heads = heads + 1.0f;
				int g_ = qc::VR_FlailHead_Handle (Ent (e)).ofs ();
				if (g_)
				{
					paired = paired + 1.0f;
					bi::bprint (bi::sprintf (qstr::flailhead_handle_at_v_head_at,
					                         E (g_)->origin,
					                         E (e)->origin,
					                         qbi::vlen (E (e)->origin - E (g_)->origin),
					                         qbi::vlen (E (e)->velocity)));
				}
				else
				{
					orphans = orphans + 1.0f;
				}
			}
			else
			{
				if (qc::VR_FlailHead_IsFlail (Ent (e)) != 0.0f)
				{
					handles = handles + 1.0f;
					bare = bare + (QI (qc::VR_FlailHead_Of (Ent (e)).bits ()) ? 0.0f : 1.0f);
				}
			}
			e = bi::nextent (Ent (e)).ofs ();
		}
		bi::bprint (bi::sprintf (qstr::flailhead_g_handles_lying_about_g, handles, heads, paired, orphans, bare));
		float t90 = qc::VR_ADMelee_Kind (E (p)->weaponflags);
		bi::bprint (bi::sprintf (qstr::flailhead_g_made_g_from_a,
		                         G->vr_flailhead_made,
		                         G->vr_flailhead_handed,
		                         G->vr_flailhead_taken,
		                         E (p)->weapon,
		                         t90));
		return;
	}
	if (request == 166.0f)
	{
		// float dw = VRGetEntWeapon(p, cVR_MainHand);
		float dw = E (p)->weapon + (E (p)->weapon2 * 0.0f);
		G->self = p;
		qc::DropWeaponInHand (game::self (), p, qk::cVR_MainHand, dw, E (p)->weaponflags + (E (p)->weaponflags2 * 0.0f));
		G->self = Ent (was);
		int t91 = qc::WeaponIdToWeaponName (dw).id ();
		bi::bprint (bi::sprintf (qstr::flailhead_dropped_s_from_the_main, QF (t91), E (p)->vr_flail_head));
		return;
	}
	int n = qc::VR_FlailHead_Nearest (p).ofs ();
	if (request == 169.0f)
	{
		int m = qc::VR_ADWeapons_Make (p, 346.0f, 64.0f).ofs ();
		int ternary_77513 = m ? E (m)->netname.id () : qstr::nothing.id ();
		bi::bprint (bi::sprintf (qstr::flailhead_made_s_its_head_s,
		                         ternary_77513,
		                         QI (qc::VR_FlailHead_Of (Ent (m)).bits ()) ? qstr::there.id () : qstr::none.id ()));
		return;
	}
	if (!n)
	{
		bi::bprint (qstr::flailhead_no_flail_lying_about_nl);
		return;
	}
	int h = qc::VR_FlailHead_Of (Ent (n)).ofs ();
	if (request == 167.0f)
	{
		bi::bprint (bi::sprintf (qstr::flailhead_the_flail_at_v_its,
		                         E (n)->origin,
		                         h ? qstr::there.id () : qstr::none.id (),
		                         E (h)->origin));
		qc::VR_ADMelee_Take (p, Ent (n), qk::cVR_MainHand);
		return;
	}
	if (request == 168.0f)
	{
		bi::makevectors (E (p)->angles.y * glm::vec3 (0.0f, 1.0f, 0.0f));
		Ent (n).set (&qfields::velocity, (G->v_right * 700.0f) + glm::vec3 (0.0f, 0.0f, 250.0f));
		bi::bprint (bi::sprintf (qstr::flailhead_the_flail_kicked_from_v, E (n)->origin));
		return;
	}
	if (request == 170.0f)
	{
		if (h)
		{
			qc::VRSetHandEmpty (p, qk::cVR_MainHand);
			qc::VR_Carry_Start (p, qk::cVR_MainHand, Ent (h));
		}
		bi::bprint (bi::sprintf (qstr::flailhead_head_s_carried_by_s,
		                         h ? qstr::there.id () : qstr::none.id (),
		                         E (E (h)->carry_player)->classname.bits ()));
		return;
	}
}

// vr_ad_melee.qc:1044
void AD_MeleeTest (float request, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_MeleeTest);
	if (!QI (qbi::cvar_hget (G->cvarh_vr_ad_mounted)))
	{
		bi::bprint (qstr::admelee_arcane_dimensions_data_is_not);
		return;
	}
	if ((request >= 165.0f) && (request <= 170.0f))
	{
		qc::VR_FlailHead_Test (request, p);
		return;
	}
	if ((request == 123.0f) || (request == 125.0f))
	{
		qc::VR_ADMelee_TakeNearest (p, float (request == 125.0f));
		return;
	}
	if (request == 124.0f)
	{
		qc::VR_ADMelee_ReportCarried (p);
		return;
	}
	if (request == 126.0f)
	{
		qc::VR_ADMelee_CurveTest (p);
		return;
	}
	if ((request == 127.0f) || (request == 135.0f))
	{
		qc::VR_ADMelee_HolsterTest (p, float (request == 135.0f));
		return;
	}
	if ((request >= 136.0f) && (request <= 139.0f))
	{
		float m1 = request == 136.0f
		               ? qk::VR_ADMELEE_PHANTOM
		               : (request == 137.0f ? qk::VR_ADMELEE_DPRINCE
		                                    : (request == 138.0f ? qk::VR_ADMELEE_JUSTICE : qk::VR_ADMELEE_JUDGE));
		float m2 = request == 136.0f
		               ? qk::VR_ADMELEE_JUSTICE
		               : (request == 137.0f ? qk::VR_ADMELEE_JUDGE
		                                    : (request == 138.0f ? qk::VR_ADMELEE_PHANTOM : qk::VR_ADMELEE_DPRINCE));
		qc::VR_ADMelee_Ensure (m1);
		qc::VR_ADMelee_Ensure (m2);
		qc::VR_ADMelee_Hand (p, qk::cVR_MainHand, qc::VR_ADMelee_Flags (m1));
		qc::VR_ADMelee_Hand (p, qk::cVR_OffHand, qc::VR_ADMelee_Flags (m2));
		qc::VR_ADMelee_Hold (p, qk::cVR_MainHand);
		qc::VR_ADMelee_Hold (p, qk::cVR_OffHand);
		return;
	}
	if (request == 147.0f)
	{
		// (the hold as drawn now: the tip from the hand)
		qc::VR_ADMelee_Hold (p, qk::cVR_MainHand);
		return;
	}
	if (request == 146.0f)
	{
		qc::VR_ADMelee_Ensure (qk::VR_ADMELEE_FLAIL);
		qc::VRSetHandEmpty (p, qk::cVR_OffHand);
		qc::VR_ADMelee_Hand (p, qk::cVR_MainHand, qc::VR_ADMelee_Flags (qk::VR_ADMELEE_FLAIL));
		qc::VR_ADMelee_Hold (p, qk::cVR_MainHand);
		return;
	}
	if ((request >= 171.0f) && (request <= 174.0f))
	{
		float lone = request == 171.0f
		                 ? qk::VR_ADMELEE_FURY
		                 : (request == 172.0f ? qk::VR_ADMELEE_JUDGE
		                                      : (request == 173.0f ? qk::VR_ADMELEE_HAMMER : qk::VR_ADMELEE_MACE));
		qc::VR_ADMelee_Ensure (lone);
		qc::VRSetHandEmpty (p, qk::cVR_OffHand);
		qc::VR_ADMelee_Hand (p, qk::cVR_MainHand, qc::VR_ADMelee_Flags (lone));
		qc::VR_ADMelee_Hold (p, qk::cVR_MainHand);
		return;
	}
	if ((request == 128.0f) || (request == 129.0f))
	{
		float heavy = request == 128.0f ? qk::VR_ADMELEE_HAMMER : qk::VR_ADMELEE_MACE;
		qc::VR_ADMelee_Ensure (heavy);
		qc::VR_ADMelee_Hand (p, qk::cVR_MainHand, qc::VR_ADMelee_Flags (heavy));
		qc::VR_ADMelee_Hold (p, qk::cVR_MainHand);
		return;
	}
	if ((request >= 116.0f) && (request <= 119.0f))
	{
		float a = request == 116.0f
		              ? qk::VR_ADMELEE_FURY
		              : (request == 117.0f ? qk::VR_ADMELEE_DKNIGHT
		                                   : (request == 118.0f ? qk::VR_ADMELEE_DGUARD : qk::VR_ADMELEE_MACE));
		float b = request == 116.0f
		              ? qk::VR_ADMELEE_FURY
		              : (request == 117.0f ? qk::VR_ADMELEE_ZKNIGHT : (request == 118.0f ? qk::VR_ADMELEE_HAMMER : 0.0f));
		qc::VR_ADMelee_Ensure (a);
		qc::VR_ADMelee_Ensure (b);
		qc::VR_ADMelee_Hand (p, qk::cVR_MainHand, qc::VR_ADMelee_Flags (a));
		if (b != 0.0f)
		{
			qc::VR_ADMelee_Hand (p, qk::cVR_OffHand, qc::VR_ADMelee_Flags (b));
			// (the knight's own sword beside it, to compare)
		}
		else
		{
			qc::VR_ADMelee_Hand (p, qk::cVR_OffHand, 0.0f);
		}
		qc::VR_ADMelee_Hold (p, qk::cVR_MainHand);
		if (b != 0.0f)
		{
			qc::VR_ADMelee_Hold (p, qk::cVR_OffHand);
		}
		return;
	}
	int t = bi::spawn ().ofs ();
	Ent (t).set (&qfields::classname, qstr::vr_admelee_test);
	Ent (t).set (&qfields::owner, p);
	if ((request >= 120.0f) && (request <= 122.0f))
	{
		G->vr_admelee_class = request == 120.0f ? qk::ad_CT_MONHELLK
		                                        : (request == 121.0f ? qk::ad_CT_MONDLORD : qk::ad_CT_MONDGUARDQ);
		// (Quake VR's hell knight's sword)
		G->vr_admelee_flags = qk::QVR_WPNFLAG_USE_SECONDARY_AMMO;
	}
	else if (request == 145.0f)
	{
		// (the death sergeant's flail)
		G->vr_admelee_class = qk::ad_CT_MONDSERG;
		G->vr_admelee_flags = qc::VR_ADMelee_Flags (qk::VR_ADMELEE_FLAIL);
		// (131-134: the four monster swords, kinds 7-10)
	}
	else
	{
		float kind = request >= 131.0f ? request - 124.0f : request - 109.0f;
		G->vr_admelee_class = qc::VR_ADMelee_ClassOf (kind);
		G->vr_admelee_flags = qc::VR_ADMelee_Flags (kind);
	}
	G->vr_admelee_step = 0.0f;
	G->vr_admelee_ok = 1.0f;
	G->vr_admelee_grip = bi::hostpref (G->cvarh_vr_weapon_grip_mode);
	// (the weapons stay in hands not gripping; as it was again at the end)
	bi::cvar_set (qstr::vr_weapon_grip_mode, qstr::n1);
	Ent (t).set (&qfields::think, game::Fn (fnum::VR_ADMelee_Think));
	Ent (t).set (&qfields::nextthink, G->time + 0.100000001f);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
