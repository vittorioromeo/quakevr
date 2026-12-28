// vr_armedgrunt_parry.cpp -- the game code of QuakeC's vr_armedgrunt_parry.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr_armedgrunt.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "decls/vr_armedgrunt_play.h"
#include "decls/vr_armedgrunt_pose.h"
#include "decls/vr_carry.h"
#include "decls/vr_melee.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "gview/vr_armedgrunt_parry.h"
#include "../vr/vr_flatkick.hpp"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_radiuslist.h"

namespace
{
namespace g
{
constexpr int mh_cp = 6534;
constexpr int mh_pp = 6507;
} // namespace g
namespace fld
{
constexpr int classname = 28;
constexpr int vr_agpar_ready = 912;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_AGPar_Chest = 20268;
constexpr int VR_AGPar_SkillChance = 20269;
constexpr int VR_AGPar_SkillReact = 20270;
constexpr int VR_AGPar_Guards = 20271;
constexpr int VR_AGPar_Able = 20272;
constexpr int VR_AGPar_SweepMeets = 20273;
constexpr int VR_AGPar_SweepHeld = 20274;
constexpr int VR_AGPar_SweepAt = 20275;
constexpr int VR_AGPar_PlayerMeets = 20276;
constexpr int VR_AGPar_MonsterMeets = 20277;
constexpr int VR_AGPar_Parried = 20278;
constexpr int VR_AG_StrikeGap = 20279;
constexpr int VR_AG_BoxAdd = 20280;
constexpr int VR_AG_StrikeBroad = 20281;
constexpr int VR_AG_StrikeMeets = 20282;
constexpr int VR_AG_HandLineDist = 20283;
constexpr int VR_AG_BlowGap = 20284;
constexpr int VR_AG_BladeMarked = 20285;
constexpr int VR_AG_BladeContact = 20286;
constexpr int VR_AG_BladeMet = 20287;
constexpr int VR_AG_BlowOnWeapon = 20288;
constexpr int VR_AG_ThrowOnWeapon = 20289;
constexpr int VR_AGPar_Blow = 20290;
constexpr int VR_AGPar_HandParries = 20291;
constexpr int VR_AGPar_Marked = 20292;
constexpr int VR_AG_StrikeFrame = 20293;
constexpr int VR_AGPar_Frame = 20294;
constexpr int VR_AGPar_FrameQC = 20295;
constexpr int VR_AGPar_Pose = 20296;
constexpr int VR_AGPar_Meet = 20297;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a_1f_m_s_strike_on {71920}; // "a %.1f m/s strike on its blade, %.1f units off its hand, ..."
constexpr game::StrImm a_1f_m_s_strike_on_2 {71933}; // "a %.1f m/s strike on %s into its raised parry: chance %.2..."
constexpr game::StrImm a_1f_m_s_strike_on_3 {71935}; // "a %.1f m/s strike on %s: %s"
constexpr game::StrImm a_s_thrown_at_its_s {71940}; // "a %s thrown at its %s, %.1f kg m/s"
constexpr game::StrImm beat_its_raised_parry_chance_2f {71934}; // "beat its raised parry: chance %.2f, rolled %.2f"
constexpr game::StrImm blade_1f_m_s {71919}; // "blade %.1f m/s"
constexpr game::StrImm blade_contact_a_1f_m_s {71917}; // "; blade contact: a %.1f m/s blow %.1f units off its hand%s"
constexpr game::StrImm blade_s {71918}; // "blade: %s"
constexpr game::StrImm caught_out {71949}; // "caught out"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm from_behind {71907}; // "from behind"
constexpr game::StrImm gun_hand {71941}; // "gun hand"
constexpr game::StrImm in_pain {71902}; // "in pain"
constexpr game::StrImm its_body_met_first {71908}; // "its body met first"
constexpr game::StrImm its_guard_dropped_recovering {71904}; // "its guard dropped (recovering)"
constexpr game::StrImm its_gun_hand {71928}; // "its gun hand"
constexpr game::StrImm its_parry_caught_out {71930}; // "its parry caught out"
constexpr game::StrImm its_parry_not_up_yet {71931}; // "its parry not up yet"
constexpr game::StrImm its_parry_only_2f_up {71932}; // "its parry only %.2f up"
constexpr game::StrImm its_weapon {71929}; // "its weapon"
constexpr game::StrImm missed_its_weapon {71943}; // "missed its weapon"
constexpr game::StrImm no_weapon_in_hand {71900}; // "no weapon in hand"
constexpr game::StrImm parried_its_strength_gave_out {71912}; // "parried: its strength gave out"
constexpr game::StrImm parried_until_its_strength_gave_out {71911}; // "parried until its strength gave out"
constexpr game::StrImm parry_none_s_s_blow_missed {71945}; // "parry: none: %s's blow missed its weapon"
constexpr game::StrImm parry_none_s_s_blow_on {71946}; // "parry: none: %s's blow on its weapon, but %s"
constexpr game::StrImm parry_none_your_blow_s {71944}; // "parry: none: your blow %s"
constexpr game::StrImm parry_s_s_blow_again_cooldown {71909}; // "parry: %s's blow again (cooldown): %g of %g"
constexpr game::StrImm parry_s_s_blow_coming_s {71947}; // "parry: %s's blow coming: %s"
constexpr game::StrImm parry_s_s_blow_on_its {71910}; // "parry: %s's blow on its weapon at %v: %g of %g damage, st..."
constexpr game::StrImm parry_stamina_2f_of_g {71913}; // "parry: stamina %.2f of %g"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm player_axhit2_wav {53747}; // "player/axhit2.wav"
constexpr game::StrImm raised_in_2f_s {71948}; // "raised in %.2f s"
constexpr game::StrImm s_1f_units_from_its_grip {71927}; // "%s, %.1f units from its grip or hand"
constexpr game::StrImm staggered_its_arm_knocked_2f {71916}; // ", staggered (its arm knocked, %.2f)"
constexpr game::StrImm staggered_or_down {71901}; // "staggered or down"
constexpr game::StrImm strike_1f_m_s_on_s {71937}; // "strike %.1f m/s on %s"
constexpr game::StrImm strike_a_thrown_s_s_way {71939}; // "strike: a thrown %s's way in missed its weapon and hand"
constexpr game::StrImm strike_a_thrown_s_too_slow {71938}; // "strike: a thrown %s too slow (%.0f)"
constexpr game::StrImm strike_disarmed_s {71936}; // "strike: disarmed (%s)"
constexpr game::StrImm strike_kept_s_under_g {71942}; // "strike: kept (%s: under %g)"
constexpr game::StrImm strike_none_hand_g_disarm_g {71922}; // "strike: none (hand %g): disarm %g, armed %g, tug %g, heal..."
constexpr game::StrImm strike_none_hand_g_its_body {71925}; // "strike: none (hand %g): its body met first (weapon at %.2..."
constexpr game::StrImm strike_none_hand_g_its_sweep {71924}; // "strike: none (hand %g): its sweep missed its weapon and h..."
constexpr game::StrImm strike_none_hand_g_its_swing {71923}; // "strike: none (hand %g): its swing %.1f m/s, under %g"
constexpr game::StrImm strike_none_hand_g_not_a {71926}; // "strike: none (hand %g): not a deliberate strike (swing %...."
constexpr game::StrImm strike_parried_s {71921}; // "strike: parried (%s)"
constexpr game::StrImm swinging_itself {71903}; // "swinging itself"
constexpr game::StrImm thrown_weapon {53762}; // "thrown_weapon"
constexpr game::StrImm unaware_of_it {71905}; // "unaware of it"
constexpr game::StrImm vr_agrunt_strike_broad_disagrees_the {71914}; // "vr_agrunt_strike_broad: DISAGREES: the box clear, the swe..."
constexpr game::StrImm vr_agrunt_strike_broad_g_sweeps {71915}; // "vr_agrunt_strike_broad: %g sweeps, %g skipped by the box,..."
constexpr game::StrImm vr_parry_wav {53825}; // "vr/parry.wav"
constexpr game::StrImm weapon {54574}; // "weapon"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_armedgrunt_parry.qc:33
glm::vec3 VR_AGPar_Chest (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGPar_Chest);
	// vector(entity g) VR_AGPar_Chest = { return VR_AM_Fit(g, VR_AGPAR_CHEST); };
	return qc::VR_AM_Fit (g_, G->VR_AGPAR_CHEST_);
}

// vr_armedgrunt_parry.qc:43
float VR_AGPar_SkillChance ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGPar_SkillChance);
	// float() VR_AGPar_SkillChance = { return VR_AGAI_Skill(0.6, 1.15, 1.3); };
	return qc::VR_AGAI_Skill (0.600000024f, 1.14999998f, 1.29999995f);
}

// vr_armedgrunt_parry.qc:44
float VR_AGPar_SkillReact ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGPar_SkillReact);
	// float() VR_AGPar_SkillReact = { return VR_AGAI_Skill(1.4, 0.85, 0.7); };
	return qc::VR_AGAI_Skill (1.39999998f, 0.850000024f, 0.699999988f);
}

// vr_armedgrunt_parry.qc:49
float VR_AGPar_Guards (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGPar_Guards);
	float t0;
	// return g.vr_ag && g.vr_ag_prop && cvar_hget(cvarh_vr_agrunt_parry);
	t0 = E (g_)->vr_ag;
	t0 = t0 && E (g_)->vr_ag_prop.bits ();
	if (QI (t0))
	{
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_agrunt_parry);
	}
	return t0 && F (OFS_RETURN);
}

// vr_armedgrunt_parry.qc:55
float VR_AGPar_Able (Ent g_, Ent by)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGPar_Able);
	float t2 = F (87267); // (read before written on a path: the VM's slot)
	float t0;
	glm::vec3 d;
	// vr_agpar_why = "";
	G->vr_agpar_why = qstr::empty;
	// if(!VR_AGPar_Guards(g) || g.health <= 0 || g.vr_ag_tug_pl || g.vr_ag_took_at > 0)
	t0 = !qc::VR_AGPar_Guards (g_) || E (g_)->health <= 0.0f;
	t2 = E (g_)->vr_ag_tug_pl.bits ();
	if ((t0 || t2) || E (g_)->vr_ag_took_at > 0.0f)
	{
		// vr_agpar_why = "no weapon in hand";
		G->vr_agpar_why = qstr::no_weapon_in_hand;
		// return FALSE;
		return 0.0f;
	}
	// if(g.vr_knockdown || g.vr_kd_stagger || isragdoll(g) || g.vr_parry_stagger_until > time)
	t0 = E (g_)->vr_knockdown;
	t2 = E (g_)->vr_kd_stagger;
	t0 = t0 || t2;
	if (!QI (t0))
	{
		bi::isragdoll (g_);
	}
	if ((t0 || F (OFS_RETURN)) || E (g_)->vr_parry_stagger_until > G->time)
	{
		// vr_agpar_why = "staggered or down";
		G->vr_agpar_why = qstr::staggered_or_down;
		// return FALSE;
		return 0.0f;
	}
	// if(g.pain_finished > time)
	if (E (g_)->pain_finished > G->time)
	{
		// vr_agpar_why = "in pain";
		G->vr_agpar_why = qstr::in_pain;
		// return FALSE;
		return 0.0f;
	}
	// if(VR_AG_Striking(g))
	t0 = qc::VR_AG_Striking (g_) != 0.0f;
	if (QI (t0))
	{
		// vr_agpar_why = "swinging itself";
		G->vr_agpar_why = qstr::swinging_itself;
		// return FALSE;
		return 0.0f;
	}
	// if(g.vr_agg_state == 3) // (VR_AGG_RECOVERING: vr_armedgrunt_guard.qc)
	if (E (g_)->vr_agg_state == 3.0f)
	{
		// vr_agpar_why = "its guard dropped (recovering)";
		G->vr_agpar_why = qstr::its_guard_dropped_recovering;
		// return FALSE;
		return 0.0f;
	}
	// if(g.enemy != by && by.enemy != g)
	if (E (g_)->enemy != by && E (by)->enemy != g_)
	{
		// vr_agpar_why = "unaware of it";
		G->vr_agpar_why = qstr::unaware_of_it;
		// return FALSE;
		return 0.0f;
	}
	// vector d = by.origin - g.origin;
	d = E (by)->origin - E (g_)->origin;
	// d_z = 0;
	d.z = 0.0f;
	// if(vlen(d) > 1)
	t0 = qbi::vlen (d) > 1.0f;
	if (QI (t0))
	{
		// makevectors([0, g.angles_y, 0]);
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (g_)->angles.y);
		// if(normalize(d) * v_forward < cos(VR_AGPAR_FOV * 0.017453292))
		if (qdot (qbi::normalize (d), G->v_forward) < 0.342020154f)
		{
			// vr_agpar_why = "from behind";
			G->vr_agpar_why = qstr::from_behind;
			// return FALSE;
			return 0.0f;
		}
		// return TRUE;
	}
	return G->TRUE_;
}

// vr_armedgrunt_parry.qc:104
float VR_AGPar_SweepMeets (glm::vec3 a0, glm::vec3 a1, glm::vec3 b0, glm::vec3 b1, glm::vec3 wa, glm::vec3 wb, float r)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGPar_SweepMeets);
	float k, t, f, ternary, t0;
	glm::vec3 p0, p1, w, m;
	// for(k = 0; k <= 4; k++)
	k = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(k <= 4.0f))
			break;
		// float t = k * 0.25;
		t = k * 0.25f;
		// vector p0 = a0 + (b0 - a0) * t;
		p0 = a0 + ((b0 - a0) * t);
		// vector p1 = a1 + (b1 - a1) * t;
		p1 = a1 + ((b1 - a1) * t);
		// if(VR_AG_SegDist(p0, p1, wa, wb) <= r)
		t0 = qc::VR_AG_SegDist (p0, p1, wa, wb) <= r;
		if (QI (t0))
		{
			// vector w = wb - wa;
			w = wb - wa;
			// vector m = (p0 + p1) * 0.5;
			m = (p0 + p1) * 0.5f;
			// float f = (w * w) > 0.01 ? min(1, max(0, ((m - wa) * w) / (w * w))) : 0;
			if (qdot (w, w) > 0.00999999978f)
			{
				t0 = qbi::min_ (1.0f, qbi::max_ (0.0f, qdot (m - wa, w) / qdot (w, w)));
				ternary = t0;
			}
			else
			{
				ternary = 0.0f;
			}
			f = ternary;
			// vr_agpar_x = wa + w * f;
			G->vr_agpar_x = wa + (w * f);
			// return t;
			return t;
		}
		// }
		k = k + 1.0f;
	}
	// return -1;
	return -1.0f;
}

// vr_armedgrunt_parry.qc:126
float VR_AGPar_SweepHeld (Ent g_, glm::vec3 a0, glm::vec3 a1, glm::vec3 b0, glm::vec3 b1, float r)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGPar_SweepHeld);
	float t1 = F (87267); // (read before written on a path: the VM's slot)
	float t, t2;
	int t0;
	// float t = -1;
	t = -1.0f;
	// if(g.vr_ag_prop)
	if (E (g_)->vr_ag_prop)
	{
		// VR_AG_WeaponLine(g.vr_ag_prop);
		qc::VR_AG_WeaponLine (E (g_)->vr_ag_prop);
		// t = VR_AGPar_SweepMeets(a0, a1, b0, b1, vr_ag_wa, vr_ag_wb, r);
		t = qc::VR_AGPar_SweepMeets (a0, a1, b0, b1, G->vr_ag_wa, G->vr_ag_wb, r);
	}
	// if(g.vr_ag_prop2)
	if (E (g_)->vr_ag_prop2)
	{
		// VR_AG_WeaponLine(g.vr_ag_prop2);
		qc::VR_AG_WeaponLine (E (g_)->vr_ag_prop2);
		// float t2 = VR_AGPar_SweepMeets(a0, a1, b0, b1, vr_ag_wa, vr_ag_wb, r);
		t2 = qc::VR_AGPar_SweepMeets (a0, a1, b0, b1, G->vr_ag_wa, G->vr_ag_wb, r);
		// if(t2 >= 0 && (t < 0 || t2 < t))
		t0 = QI (t2 >= 0.0f);
		if (t0)
		{
			t1 = (t < 0.0f) || (t2 < t);
		}
		if (QF (t0) && t1)
		{
			// t = t2;
			t = t2;
		}
		// return t;
	}
	return t;
}

// vr_armedgrunt_parry.qc:147
float VR_AGPar_SweepAt (glm::vec3 a0, glm::vec3 a1, glm::vec3 b0, glm::vec3 b1, glm::vec3 c)
{
	const FnFrame frame (fnum::VR_AGPar_SweepAt);
	float best, bestD, k, t, d;
	// float best = 0;
	best = 0.0f;
	// float bestD = 100000;
	bestD = 100000.0f;
	// for(k = 0; k <= 4; k++)
	k = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(k <= 4.0f))
			break;
		// float t = k * 0.25;
		t = k * 0.25f;
		// float d = VR_AG_SegDist(a0 + (b0 - a0) * t, a1 + (b1 - a1) * t, c, c);
		d = qc::VR_AG_SegDist (a0 + ((b0 - a0) * t), a1 + ((b1 - a1) * t), c, c);
		// if(d < bestD)
		if (d < bestD)
		{
			// bestD = d;
			bestD = d;
			// best = t;
			best = t;
		}
		// }
		k = k + 1.0f;
	}
	// return best;
	return best;
}

// vr_armedgrunt_parry.qc:167
float VR_AGPar_PlayerMeets (Ent g_, Ent pl, float h, glm::vec3 bodyAt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGPar_PlayerMeets);
	[[maybe_unused]] float t2;
	[[maybe_unused]] float t3;
	float n, t, tb, t0, t1;
	int b;
	glm::vec3 a0, a1, b0, b1;
	// entity was = self;
	// self = pl;
	{
		const SelfScope selfScope (pl);
		// entity b = VR_Blow(h);
		b = qc::VR_Blow (game::self (), h).ofs ();
		// self = was;
	}
	// float n = b.mh_n;
	n = E (b)->mh_n;
	// if(n < 1)
	if (n < 1.0f)
	{
		// return -1;
		return -1.0f;
	}
	// vector a0 = b.mh_pp[0];
	a0 = E (b)->mh_pp_0_;
	// vector a1 = b.mh_pp[n - 1];
	t0 = (n - 1.0f) * 3.0f;
	t1 = F (g::mh_pp + game::arrayIndex (t0, 27));
	t2 = F (g::mh_pp + game::arrayIndex (t0 + 1.0f, 27));
	t3 = F (g::mh_pp + game::arrayIndex (t0 + 2.0f, 27));
	a1 = QCPP_LOADV3 (b, QI (t1));
	// vector b0 = b.mh_cp[0];
	b0 = E (b)->mh_cp_0_;
	// vector b1 = b.mh_cp[n - 1];
	t0 = (n - 1.0f) * 3.0f;
	t1 = F (g::mh_cp + game::arrayIndex (t0, 27));
	t2 = F (g::mh_cp + game::arrayIndex (t0 + 1.0f, 27));
	t3 = F (g::mh_cp + game::arrayIndex (t0 + 2.0f, 27));
	b1 = QCPP_LOADV3 (b, QI (t1));
	// float t = VR_AGPar_SweepHeld(g, a0, a1, b0, b1, VR_AGPAR_R);
	t = qc::VR_AGPar_SweepHeld (g_, a0, a1, b0, b1, qk::VR_AGPAR_R);
	// if(t < 0 || bodyAt == '0 0 0')
	if ((t < 0.0f) || qveq (bodyAt, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// return t;
		return t;
	}
	// float tb = VR_AGPar_SweepAt(a0, a1, b0, b1, bodyAt);
	tb = qc::VR_AGPar_SweepAt (a0, a1, b0, b1, bodyAt);
	// if(t > tb + 0.25)
	if (t > (tb + 0.25f))
	{
		// vr_agpar_why = "its body met first";
		G->vr_agpar_why = qstr::its_body_met_first;
		// return -1;
		return -1.0f;
	}
	// return t;
	return t;
}

// vr_armedgrunt_parry.qc:198
float VR_AGPar_MonsterMeets (Ent g_, Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGPar_MonsterMeets);
	float t1;
	glm::vec3 chest, from, to, ternary, wa, wb, v0, v1;
	// VR_AGP_Body(g);
	qc::VR_AGP_Body (g_);
	// vector chest = g.origin + VR_AGP_ToWorld(VR_AGPar_Chest(g));
	v0 = E (g_)->origin;
	chest = v0 + qc::VR_AGP_ToWorld (qc::VR_AGPar_Chest (g_));
	// vector to = chest - m.origin;
	to = chest - E (m)->origin;
	// to_z = 0;
	to.z = 0.0f;
	// to = vlen(to) > 1 ? normalize(to) : '1 0 0';
	t1 = qbi::vlen (to) > 1.0f;
	if (QI (t1))
	{
		v0 = qbi::normalize (to);
		ternary = v0;
	}
	else
	{
		ternary = glm::vec3 (1.0f, 0.0f, 0.0f);
	}
	to = ternary;
	// if(m.vr_ag && m.vr_ag_prop)
	t1 = E (m)->vr_ag;
	if (t1 && E (m)->vr_ag_prop.bits ())
	{
		// VR_AG_WeaponLine(m.vr_ag_prop);
		qc::VR_AG_WeaponLine (E (m)->vr_ag_prop);
		// from = vr_ag_wb;
		from = G->vr_ag_wb;
		// vector wa = vr_ag_wa;
		wa = G->vr_ag_wa;
		// vector wb = vr_ag_wb;
		wb = G->vr_ag_wb;
		// if(VR_AGPar_SweepHeld(g, wa, wb, wa, wb, VR_AGPAR_R) >= 0)
		t1 = qc::VR_AGPar_SweepHeld (g_, wa, wb, wa, wb, G->AID_LAVA_NAILS_) >= 0.0f;
		if (!QI (t1))
			goto s671658;
		// return 1;
		return 1.0f;
	}
	// from = m.origin + to * max(8, m.maxs_x) + '0 0 1' * (m.mins_z + (m.maxs_z - m.mins_z) * 0.6);
	v0 = E (m)->origin;
	v1 = to * qbi::max_ (8.0f, E (m)->maxs.x);
	v0 = v0 + v1;
	from = v0 + (glm::vec3 (0.0f, 0.0f, 1.0f) * (E (m)->mins.z + ((E (m)->maxs.z - E (m)->mins.z) * 0.600000024f)));
	// return VR_AGPar_SweepHeld(g, from, chest, from, chest, VR_AGPAR_RMON) >= 0;
s671658:
	t1 = qc::VR_AGPar_SweepHeld (g_, from, chest, from, chest, G->AID_LAVA_NAILS_) >= 0.0f;
	return t1;
}

// vr_armedgrunt_parry.qc:227
float VR_AGPar_Parried (Ent g_, Ent by, float h, float damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGPar_Parried);
	float t1 = F (77515); // (read before written on a path: the VM's slot)
	float kept, quiet, count, load, t0, t7, t8;
	glm::vec3 away, ternary, v0;
	// vr_agpar_now = TRUE;
	G->vr_agpar_now = G->TRUE_;
	// vector away = by.origin - g.origin; // (from it to the attacker)
	away = E (by)->origin - E (g_)->origin;
	// away_z = 0;
	away.z = 0.0f;
	// away = vlen(away) > 1 ? normalize(away) : '1 0 0';
	t0 = qbi::vlen (away) > 1.0f;
	if (QI (t0))
	{
		v0 = qbi::normalize (away);
		ternary = v0;
	}
	else
	{
		ternary = glm::vec3 (1.0f, 0.0f, 0.0f);
	}
	away = ternary;
	// float kept = min(1, max(0, cvar_hget(cvarh_vr_agrunt_parry_damage)));
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_agrunt_parry_damage);
	kept = qbi::min_ (1.0f, qbi::max_ (0.0f, F (OFS_RETURN)));
	// float quiet = g.vr_agpar_by == by && time - g.vr_agpar_last < max(0, cvar_hget(cvarh_vr_parry_cooldown));
	t0 = E (g_)->vr_agpar_by == by;
	if (QI (t0))
	{
		t1 = G->time - E (g_)->vr_agpar_last;
		t1 = t1 < qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_parry_cooldown));
	}
	quiet = t0 && t1;
	// g.vr_agpar_by = by;
	g_.set (&qfields::vr_agpar_by, by);
	// g.vr_agpar_last = time;
	g_.set (&qfields::vr_agpar_last, G->time);
	// g.vr_agpar_hand = h + 1;
	g_.set (&qfields::vr_agpar_hand, h + 1.0f);
	// if(by.flags & FL_CLIENT)
	if ((float)((int)E (by)->flags & (int)qk::FL_CLIENT) != 0.0f)
	{
		// VR_AG_DisarmTry(g, by, VR_AG_TRY_PARRIED); // (your try at its weapon: it turns on you)
		qc::VR_AG_DisarmTry (g_, by, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// if(h == cVR_OffHand) { by.vr_ag_knock_off = time; } else { by.vr_ag_knock_at = time; }
		if (h == G->cVR_OffHand)
		{
			by.set (&qfields::vr_ag_knock_off, G->time);
		}
		else
		{
			by.set (&qfields::vr_ag_knock_at, G->time);
			// if(quiet)
		}
	}
	if (quiet != 0.0f)
	{
		// vr_agpar_quiet = vr_agpar_quiet + 1;
		G->vr_agpar_quiet = G->vr_agpar_quiet + 1.0f;
		// VR_AG_Log(sprintf("parry: %s's blow again (cooldown): %g of %g", by.classname, damage * kept, damage));
		qc::VR_AG_Log (game::Str (QI (
		    bi::sprintf (qstr::parry_s_s_blow_again_cooldown, E (by)->classname.bits (), damage * kept, damage).bits ())));
		// return damage * kept;
		return damage * kept;
	}
	// vr_agpar_n = vr_agpar_n + 1;
	G->vr_agpar_n = G->vr_agpar_n + 1.0f;
	// sound(g, CHAN_AUTO, "vr/parry.wav", 1, ATTN_NORM);
	qc::sound (g_, G->cVR_OffHand, qstr::vr_parry_wav, 1.0f, G->TRUE_);
	// VR_SoundVaried(g, CHAN_AUTO, "player/axhit2.wav", 0.35, ATTN_NORM);
	qc::VR_SoundVaried (g_, G->cVR_OffHand, qstr::player_axhit2_wav, 0.349999994f, G->TRUE_);
	// particle2(vr_agpar_x + away * 2, (away + '0 0 0.5') * 80, QVR_PARTICLE_PRESET_SPARKS, 24);
	bi::particle2 (G->vr_agpar_x + (away * 2.0f), (away + glm::vec3 (0.0f, 0.0f, 0.5f)) * 80.0f, G->AID_LAVA_NAILS_, 24.0f);
	// if((by.flags & FL_CLIENT) && h >= 0)
	t0 = (float)((int)E (by)->flags & (int)G->FL_CLIENT_);
	if (t0 && (h >= 0.0f))
	{
		// entity was = self;
		// self = by;
		{
			const SelfScope selfScope (by);
			// haptic(h, 0.0, 0.3, 90, 1.0);
			bi::haptic (h, 0.0f, 0.300000012f, 90.0f, 1.0f);
			// handimpact(h, 5, away);
			bi::handimpact (h, 5.0f, away);
			// if(VRGet2HAiming(self))
			if (!((!(float)((int)E (G->self)->vrbits0 & (int)G->FL_MONSTER_)) != 0.0f))
			{
				// haptic(VRGetOtherHand(h), 0.0, 0.25, 90, 0.8);
				bi::haptic ((G->cVR_OffHand * (h != G->cVR_OffHand)) + float (h == G->cVR_OffHand), 0.0f, 0.25f, 90.0f, 0.800000012f);
				// handimpact(VRGetOtherHand(h), 3, away);
				bi::handimpact ((G->cVR_OffHand * (h != G->cVR_OffHand)) + float (h == G->cVR_OffHand), 3.0f, away);
			}
			// self = was;
		}
		// VR_Push(by, away, 160 * cvar_hget(cvarh_vr_parry_push_player), 30 * cvar_hget(cvarh_vr_parry_push_player));
		t7 = 160.0f * qbi::cvar_hget (G->cvarh_vr_parry_push_player);
		t8 = 30.0f * qbi::cvar_hget (G->cvarh_vr_parry_push_player);
		qc::VR_Push (by, away, t7, t8);
		// else
		// VR_Push(by, away, 260 * cvar_hget(cvarh_vr_parry_push_enemy), 80 * cvar_hget(cvarh_vr_parry_push_enemy));
	}
	else
	{
		t7 = 260.0f * qbi::cvar_hget (G->cvarh_vr_parry_push_enemy);
		t8 = 80.0f * qbi::cvar_hget (G->cvarh_vr_parry_push_enemy);
		qc::VR_Push (by, away, t7, t8);
		// VR_Push(g, away * -1, 140, 30);
	}
	qc::VR_Push (g_, away * -1.0f, 140.0f, 30.0f);
	// float count = max(0.1, cvar_hget(cvarh_vr_agrunt_parry_count));
	count = qbi::max_ (0.100000001f, qbi::cvar_hget (G->cvarh_vr_agrunt_parry_count)) * qc::VR_AG_DisarmResist (g_);
	// float load = max(0, g.vr_agpar_load - (time - g.vr_agpar_load_at) * max(0, cvar_hget(cvarh_vr_agrunt_parry_recover)));
	t7 = E (g_)->vr_agpar_load;
	t8 = G->time - E (g_)->vr_agpar_load_at;
	t8 = t8 * qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_parry_recover));
	load = qbi::max_ (0.0f, t7 - t8);
	// load = load + max(0, cvar_hget(cvarh_vr_agrunt_parry_cost));
	load = load + qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_parry_cost));
	if (qc::VR_AG_DisarmResist (g_) > 1.0f)
	{
		load = qbi::min_ (load, count); // (spent by light blows it is no emptier: its strength comes back as soon)
	}
	// g.vr_agpar_load_at = time;
	g_.set (&qfields::vr_agpar_load_at, G->time);
	// g.vr_agpar_load = load;
	g_.set (&qfields::vr_agpar_load, load);
	// vr_agpar_x, damage * kept, damage, load, count));
	qc::VR_AG_Log (game::Str (QI (
	    bi::sprintf (qstr::parry_s_s_blow_on_its, E (by)->classname.bits (), G->vr_agpar_x, damage * kept, damage, load, count)
	        .bits ())));
	// if(load >= count - 0.5 * max(0, cvar_hget(cvarh_vr_agrunt_parry_cost)) - 0.001)
	t7 = 0.5f * qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_parry_cost));
	// (ogretough: a tough one's grip outlasts light blows: only one hard enough to disarm it, VR_AG_DisarmDamage, spends the
	// last of its strength.)
	const bool gives = qc::VR_AG_DisarmResist (g_) <= 1.0f || damage >= qc::VR_AG_DisarmDamage (g_);
	if (load >= ((count - t7) - 0.00100000005f) && gives)
	{
		// g.vr_agpar_load = 0;
		g_.set (&qfields::vr_agpar_load, 0.0f);
		// vr_agpar_dis = vr_agpar_dis + 1;
		G->vr_agpar_dis = G->vr_agpar_dis + 1.0f;
		// if(g.vr_ag_prop2 && !g.vr_ag_tug_pl && vlen(vr_agpar_x - g.vr_ag_prop2.origin) < vlen(vr_agpar_x - g.vr_ag_prop.origin))
		t7 = E (g_)->vr_ag_prop2.bits ();
		if (QI (t7))
		{
			t8 = QCPP_ENOT (E (g_)->vr_ag_tug_pl);
		}
		t7 = t7 && t8;
		if (QI (t7))
		{
			F (OFS_RETURN) = qbi::vlen (G->vr_agpar_x - E (E (g_)->vr_ag_prop2)->origin);
			QSETV (OFS_PARM0, G->vr_agpar_x - E (E (g_)->vr_ag_prop)->origin);
			t8 = F (OFS_RETURN);
			QCPP_BUILTIN (671898, 1, 11); // vlen
			t8 = t8 < F (OFS_RETURN);
		}
		if (t7 && t8)
		{
			// VR_AG_Swap(g); // (the weapon that took the blow)
			qc::VR_AG_Swap (g_);
		}
		// VR_AG_DisarmBy(g, by, away * -1, 140, "parried until its strength gave out");
		qc::VR_AG_DisarmBy (g_, by, away * -1.0f, 140.0f, qstr::parried_until_its_strength_gave_out);
		// if(vr_dv_on)
		if (G->vr_dv_on != 0.0f)
		{
			// VR_DV_Mark(g, vr_agpar_x, VR_DV_DISARM, "parried: its strength gave out");
			qc::VR_DV_Mark (g_, G->vr_agpar_x, qk::VR_DV_DISARM, qstr::parried_its_strength_gave_out);
		}
		// else if(vr_dv_on)
	}
	else if (G->vr_dv_on != 0.0f)
	{
		// VR_DV_Mark(g.vr_ag_prop, vr_agpar_x, VR_DV_PARRY, sprintf("parry: stamina %.2f of %g", load, count));
		bi::sprintf (qstr::parry_stamina_2f_of_g, load, count);
		qc::VR_DV_Mark (E (g_)->vr_ag_prop, G->vr_agpar_x, G->TRUE_, game::Str (QI (F (OFS_RETURN))));
	}
	// return damage * kept;
	return damage * kept;
}

// vr_armedgrunt_parry.qc:345
float VR_AG_StrikeGap (glm::vec3 a, glm::vec3 b, float r, float extra)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_StrikeGap);
	float grow, dw, dh, ternary, f, ternary_77518, t0;
	glm::vec3 w, m;
	// float grow = cvar_hget(cvarh_vr_agrunt_vol_strike);
	grow = qbi::cvar_hget (G->cvarh_vr_agrunt_vol_strike);
	// float dw = max(0, VR_AGS_HullGap(vr_ag_strike_g, vr_ag_strike_p, 1, a, b, grow));
	dw = qc::VR_AGS_HullGap (G->vr_ag_strike_g, G->vr_ag_strike_p, 1.0f, a, b, grow);
	// float dh = max(0, VR_AGS_HullGap(vr_ag_strike_g, vr_ag_strike_p, 2, a, b, grow));
	dh = qc::VR_AGS_HullGap (G->vr_ag_strike_g, G->vr_ag_strike_p, 2.0f, a, b, grow);
	// (the strike's own size reaches 5 units round it: one on the forearm is no blow on the hand or the weapon beside it)
	const float off = qbi::min_ (dw, dh);
	const bool onForearm = off > 0.0f && off <= r &&
	                       qc::VR_AGS_OnForearm (G->vr_ag_strike_g, G->vr_ag_strike_p, a, b, off + qbi::max_ (0.0f, grow));
	dw = qbi::max_ (0.0f, dw);
	dh = qbi::max_ (0.0f, dh);
	// vr_ag_strike_part = dh < dw ? 2 : 1;
	if (dh < dw)
	{
		ternary = 2.0f;
	}
	else
	{
		ternary = 1.0f;
	}
	G->vr_ag_strike_part = ternary;
	// vr_ag_strike_near = max(0, dh - extra);
	G->vr_ag_strike_near = qbi::max_ (0.0f, dh - extra);
	// vector w = vr_ag_wb - vr_ag_wa;
	w = G->vr_ag_wb - G->vr_ag_wa;
	// vector m = (a + b) * 0.5;
	m = (a + b) * 0.5f;
	// float f = (w * w) > 0.01 ? min(1, max(0, ((m - vr_ag_wa) * w) / (w * w))) : 0;
	if (qdot (w, w) > 0.00999999978f)
	{
		t0 = qbi::min_ (1.0f, qbi::max_ (0.0f, qdot (m - G->vr_ag_wa, w) / qdot (w, w)));
		ternary_77518 = t0;
	}
	else
	{
		ternary_77518 = 0.0f;
	}
	f = ternary_77518;
	// vr_ag_strike_x = vr_ag_wa + w * f;
	G->vr_ag_strike_x = G->vr_ag_wa + (w * f);
	// return min(dw, dh) - r;
	t0 = qbi::min_ (dw, dh) - r;
	return onForearm ? 1000.0f : t0;
}

// vr_armedgrunt_parry.qc:365
void VR_AG_BoxAdd (glm::vec3 v)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_BoxAdd);
	float t0, t1;
	glm::vec3 v0;
	// vr_ag_bx_lo = [min(vr_ag_bx_lo_x, v_x), min(vr_ag_bx_lo_y, v_y), min(vr_ag_bx_lo_z, v_z)];
	t0 = qbi::min_ (G->vr_ag_bx_lo.x, v.x);
	t1 = qbi::min_ (G->vr_ag_bx_lo.y, v.y);
	F (OFS_RETURN) = qbi::min_ (G->vr_ag_bx_lo.z, v.z);
	v0.x = t0;
	v0.y = t1;
	v0.z = F (OFS_RETURN);
	G->vr_ag_bx_lo = v0;
	// vr_ag_bx_hi = [max(vr_ag_bx_hi_x, v_x), max(vr_ag_bx_hi_y, v_y), max(vr_ag_bx_hi_z, v_z)];
	t0 = qbi::max_ (G->vr_ag_bx_hi.x, v.x);
	t1 = qbi::max_ (G->vr_ag_bx_hi.y, v.y);
	F (OFS_RETURN) = qbi::max_ (G->vr_ag_bx_hi.z, v.z);
	v0.x = t0;
	v0.y = t1;
	v0.z = F (OFS_RETURN);
	G->vr_ag_bx_hi = v0;
	// };
}

// vr_armedgrunt_parry.qc:376
void VR_AG_StrikeBroad ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_StrikeBroad);
	float r, cr, grow, clear, ternary;
	int g_ = I (OFS_PARM0);
	int p = I (OFS_PARM1);
	glm::vec3 a0 = QV (OFS_PARM2);
	glm::vec3 a1 = QV (OFS_PARM3);
	glm::vec3 b0 = QV (OFS_PARM4);
	glm::vec3 b1 = QV (OFS_PARM5);
	glm::vec3 hp = QV (OFS_PARM6);
	glm::vec3 mz = QV (OFS_PARM7);
	glm::vec3 c0, c1, v;
	// float(entity g, entity p, vector a0, vector a1, vector b0, vector b1, vector hp, vector mz, vector c0, vector c1, float r, float cr) VR_AG_StrikeBroad =
	c0 = QV (54559);
	c1 = QV (54562);
	r = F (54605);
	cr = F (54608);
	// vr_ag_bx_lo = a0;
	G->vr_ag_bx_lo = a0;
	// vr_ag_bx_hi = a0;
	G->vr_ag_bx_hi = a0;
	// VR_AG_BoxAdd(a1);
	qc::VR_AG_BoxAdd (a1);
	// VR_AG_BoxAdd(b0);
	qc::VR_AG_BoxAdd (b0);
	// VR_AG_BoxAdd(b1);
	qc::VR_AG_BoxAdd (b1);
	// VR_AG_BoxAdd(hp);
	qc::VR_AG_BoxAdd (hp);
	// VR_AG_BoxAdd(mz);
	qc::VR_AG_BoxAdd (mz);
	// if(cr > 0)
	if (cr > 0.0f)
	{
		// VR_AG_BoxAdd(c0);
		qc::VR_AG_BoxAdd (c0);
		// VR_AG_BoxAdd(c1);
		qc::VR_AG_BoxAdd (c1);
	}
	// float grow = cvar_hget(cvarh_vr_agrunt_vol_strike);
	grow = qbi::cvar_hget (G->cvarh_vr_agrunt_vol_strike);
	// float clear = r + cr + 0.01; // (a hundredth of a unit over: the two distance queries' rounding)
	clear = (r + cr) + 0.00999999978f;
	// vector v = disarmhull(p, 30, vr_ag_bx_lo, vr_ag_bx_hi, grow);
	v = bi::disarmhull (Ent (p), 30.0f, G->vr_ag_bx_lo, G->vr_ag_bx_hi, grow);
	// if(!v_z || v_x <= clear)
	if ((!v.z) || (v.x <= clear))
	{
		// return FALSE;
		F (OFS_RETURN) = 0.0f;
		return;
	}
	// v = disarmhull(g, p.vr_ag_left ? 32 : 31, vr_ag_bx_lo, vr_ag_bx_hi, grow);
	if (E (p)->vr_ag_left != 0.0f)
	{
		ternary = 32.0f;
	}
	else
	{
		ternary = 31.0f;
	}
	v = bi::disarmhull (Ent (g_), ternary, G->vr_ag_bx_lo, G->vr_ag_bx_hi, grow);
	// return v_z && v_x > clear;
	F (OFS_RETURN) = v.z && (v.x > clear);
	return;
}

namespace
{
// kickdisarm2 (his words 2026-12-01: "The kick seems a bit too effective at disarming, I think we need to make its aim/cone a
// bit more narrow and only disarm if the kick ends up hitting the weapon almost exactly"): the kick's foot (FootBlow: a ball
// of its radius from the hip to full extension) on `p`, `g`'s weapon: where along its path (0..1) the foot's surface first
// comes within foot.margin of the weapon's own shape (its mesh hull: VR_AGS_HullGap's part 1, no strike padding, not the
// hand holding it), unless the foot's centre there is on its torso: under foot.torso sideways from `g`'s middle (its
// vertical axis, across the kick's heading) and under foot.front in front of it: a weapon held against its chest is
// pressed into it, a body hit, not knocked away (its end sticking out to the side, or an aimed barrel, is); -1
// otherwise (a body hit: the kick's shove and damage only). The strike's globals then as a punch's contact sets them
// (VR_AG_StrikeGap: its nearest point on the weapon).
// The foot's ball along `from`..`to`: where (0..1) its surface first comes within foot.margin of `p`'s own shape (-1
// never), its centre there, and its nearest gap on the way (units, less its radius).
struct FootMeet
{
	float met = -1.0f;
	float best = 1e9f;
	glm::vec3 at {0.0f};
};

FootMeet kickFootMeets (Ent g_, Ent p, const qvr::flatkick::FootBlow& foot, glm::vec3 from, glm::vec3 to)
{
	QCPP_VM ();
	FootMeet m;
	const glm::vec3 d = to - from;
	const float steps = qbi::min_ (64.0f, qbi::max_ (4.0f, qbi::ceil (qbi::vlen (d)))); // (about a unit a step)
	m.at = from;
	for (float i = 0.0f; i <= steps; i += 1.0f)
	{
		m.at = from + d * (i / steps);
		const float gap = qc::VR_AGS_HullGap (g_, p, 1.0f, m.at, m.at, 0.0f) - foot.radius;
		m.best = qbi::min_ (m.best, gap);
		if (gap <= foot.margin)
		{
			m.met = i / steps;
			break;
		}
	}
	return m;
}

float kickWeaponMet (Ent g_, Ent p, const qvr::flatkick::FootBlow& foot)
{
	QCPP_VM ();
	qvr::flatkick::GameReport& report = qvr::flatkick::gameReport ();
	const glm::vec3 d = foot.to - foot.from;
	const FootMeet path = kickFootMeets (g_, p, foot, foot.from, foot.to);
	// (Sideways: across the kick's level heading, off the line through its middle along it; in front: towards him.)
	const glm::vec3 level (d.x, d.y, 0.0f);
	const float len = qbi::vlen (level);
	const glm::vec3 dir = len > 0.001f ? level / len : glm::vec3 (0.0f);
	const auto asideOf = [&] (glm::vec3 at)
	{
		const glm::vec3 off (at.x - E (g_)->origin.x, at.y - E (g_)->origin.y, 0.0f);
		return qbi::vlen (off - dir * qdot (off, dir));
	};
	const auto aheadOf = [&] (glm::vec3 at)
	{ return -qdot (glm::vec3 (at.x - E (g_)->origin.x, at.y - E (g_)->origin.y, 0.0f), dir); };
	const auto onTorso = [&] (glm::vec3 at) { return asideOf (at) < foot.torso && aheadOf (at) < foot.front; };
	if (path.best < report.footWeaponGap) // (the nearest of its weapons: a second one asked after)
	{
		report.footWeaponGap = path.best;
		report.footWeaponAt = path.met;
		report.footWeaponAside = path.met >= 0.0f ? asideOf (path.at) : -1.0f;
		report.footWeaponAhead = path.met >= 0.0f ? aheadOf (path.at) : 0.0f;
		report.footWeaponA = G->vr_ag_wa; // (VR_AG_WeaponLine's, set by VR_AG_StrikeMeets)
		report.footWeaponB = G->vr_ag_wb;
	}
	if (path.met >= 0.0f && !onTorso (path.at))
	{
		qc::VR_AG_StrikeGap (path.at, path.at, 0.0f, 0.0f);
		G->vr_ag_strike_part = 1.0f; // (its weapon, not its gun hand)
		return path.met;
	}
	// kickdisarm3 (his words 2026-12-01, words_1201flat5 item 6: "with the debug visualization clearly showing that the
	// kick target is the enemy's gun disarm volume, the kick fails to disarm the enemy"): the blow lands at its spot (the
	// sweep's: vr_flat_kick_debug's marker); seen on the weapon (the line from his eyes to the spot within the margin of
	// its shape, as exactly) it strikes the weapon, the torso zone not asked: the drawn path, aimed vr_flat_kick_aim_up
	// over the torso height, passes over a gun held low, or meets a gun held across the body or aimed at him near its
	// middle (the torso zone: 10-18 units in front of it) while the blow lands on that gun (vr_flat_kick_disarm_spot).
	if (foot.spotOfs == g_.ofs ())
	{
		const FootMeet way = kickFootMeets (g_, p, foot, foot.eye, foot.spot);
		report.spotWeaponGap = qbi::min_ (report.spotWeaponGap, way.best);
		if (way.met >= 0.0f)
		{
			// (The strike's share: where along the drawn path its point lies.)
			const float dd = qdot (d, d);
			report.spotStrikes++;
			qc::VR_AG_StrikeGap (way.at, way.at, 0.0f, 0.0f);
			G->vr_ag_strike_part = 1.0f;
			return dd > 0.001f ? qc::clamp (qdot (way.at - foot.from, d) / dd, 0.0f, 1.0f) : 1.0f;
		}
	}
	if (path.met >= 0.0f)
	{
		G->vr_ag_strike_why = qstr::its_body_met_first; // (on its torso: a gun held against its chest pressed into it)
	}
	return -1.0f;
}
} // namespace

// vr_armedgrunt_parry.qc:403
float VR_AG_StrikeMeets (Ent g_, Ent p, Ent pl, float h)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_StrikeMeets);
	float t2 = F (87275); // (read before written on a path: the VM's slot)
	float n, cr, broad, clear, way, steps, met, i, t, gap, ternary_77541, t1;
	int b, c, ternary;
	glm::vec3 hp, c0, c1, mz, ternary_77521, p0, p1, cc, v3;
	// VR_AG_WeaponLine(p);
	qc::VR_AG_WeaponLine (p);
	// VR_AGS_HandLine(g, p);
	qc::VR_AGS_HandLine (g_, p);
	// vr_ag_strike_g = g;
	G->vr_ag_strike_g = g_;
	// vr_ag_strike_p = p;
	G->vr_ag_strike_p = p;
	const qvr::flatkick::FootBlow& foot = qvr::flatkick::gameFoot ();
	if (foot.on && foot.exact)
	{
		// kickdisarm2: only on the weapon itself, before its body (kickWeaponMet).
		G->vr_ag_sw_a0 = foot.from;
		G->vr_ag_sw_a1 = foot.from;
		G->vr_ag_sw_b0 = foot.to;
		G->vr_ag_sw_b1 = foot.to;
		return kickWeaponMet (g_, p, foot);
	}
	if (foot.on)
	{
		// kickmelee: the kick's foot (FootBlow): a ball of its radius from the hip to full extension, swept as a carried
		// thing's is (cr), its end the hand's point and muzzle.
		G->vr_ag_sw_a0 = foot.from;
		G->vr_ag_sw_a1 = foot.from;
		G->vr_ag_sw_b0 = foot.to;
		G->vr_ag_sw_b1 = foot.to;
		hp = foot.to;
		mz = foot.to;
		cr = foot.radius;
		c0 = foot.from;
		c1 = foot.to;
		goto sweep;
	}
	// entity was = self;
	// self = pl;
	{
		const SelfScope selfScope (pl);
		// entity b = VR_Blow(h);
		b = qc::VR_Blow (game::self (), h).ofs ();
		// self = was;
	}
	// vector hp = VRGetEntHandPos(pl, h);
	hp = (E (pl)->handpos * float (h != G->cVR_OffHand)) + (E (pl)->offhandpos * float (h == G->cVR_OffHand));
	// float n = b.mh_n;
	n = E (b)->mh_n;
	// if(n >= 1 && b.mh_thing != VR_MTHING_NONE && fabs(time - b.mh_time) <= 0.2)
	t1 = n >= 1.0f;
	if (QI (t1))
	{
		t2 = E (b)->mh_thing != G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	}
	t1 = t1 && t2;
	if (QI (t1))
	{
		t2 = qbi::fabs (G->time - E (b)->mh_time) <= 0.200000003f;
	}
	if (t1 && t2)
	{
		// vr_ag_sw_a0 = b.mh_pp[0];
		G->vr_ag_sw_a0 = E (b)->mh_pp_0_;
		// vr_ag_sw_a1 = b.mh_pp[n - 1];
		t1 = (n - 1.0f) * 3.0f;
		v3.x = F (g::mh_pp + game::arrayIndex (t1, 27));
		v3.y = F (g::mh_pp + game::arrayIndex (t1 + 1.0f, 27));
		v3.z = F (g::mh_pp + game::arrayIndex (t1 + 2.0f, 27));
		G->vr_ag_sw_a1 = QCPP_LOADV3 (b, QI (v3.x));
		// vr_ag_sw_b0 = b.mh_cp[0];
		G->vr_ag_sw_b0 = E (b)->mh_cp_0_;
		// vr_ag_sw_b1 = b.mh_cp[n - 1];
		t1 = (n - 1.0f) * 3.0f;
		v3.x = F (g::mh_cp + game::arrayIndex (t1, 27));
		v3.y = F (g::mh_cp + game::arrayIndex (t1 + 1.0f, 27));
		v3.z = F (g::mh_cp + game::arrayIndex (t1 + 2.0f, 27));
		G->vr_ag_sw_b1 = QCPP_LOADV3 (b, QI (v3.x));
		// else
		// vr_ag_sw_a0 = hp;
	}
	else
	{
		G->vr_ag_sw_a0 = hp;
		// vr_ag_sw_a1 = hp;
		G->vr_ag_sw_a1 = hp;
		// vr_ag_sw_b0 = hp;
		G->vr_ag_sw_b0 = hp;
		// vr_ag_sw_b1 = hp;
		G->vr_ag_sw_b1 = hp;
		// entity c = VR_Hand_Thing(pl, h);
	}
	t1 = h == G->cVR_OffHand;
	if (QI (t1))
	{
		ternary = E (pl)->offhand_held.ofs ();
	}
	else
	{
		ternary = E (pl)->mainhand_held.ofs ();
	}
	c = ternary;
	// float cr = 0;
	cr = 0.0f;
	// vector c0 = '0 0 0';
	c0 = glm::vec3 (0.0f, 0.0f, 0.0f);
	// vector c1 = '0 0 0';
	c1 = glm::vec3 (0.0f, 0.0f, 0.0f);
	// if(c && !isragdoll(c) && c.size != '0 0 0')
	if (c)
	{
		t1 = !bi::isragdoll (Ent (c));
	}
	t1 = QF (c) && t1;
	if (QI (t1))
	{
		t2 = qvne (E (c)->size, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	if (t1 && t2)
	{
		// cr = min(16, max(2, (c.size_x + c.size_y + c.size_z) / 6));
		t1 = E (c)->size.x + E (c)->size.y;
		cr = qbi::min_ (16.0f, qbi::max_ (2.0f, (t1 + E (c)->size.z) / 6.0f));
		// c1 = (c.absmin + c.absmax) * 0.5;
		c1 = (E (c)->absmin + E (c)->absmax) * 0.5f;
		// c0 = c1 - (vr_ag_sw_b0 - vr_ag_sw_a0);
		c0 = c1 - (G->vr_ag_sw_b0 - G->vr_ag_sw_a0);
	}
	// vector mz = VR_HAND_FIELD(pl, h, muzzlepos, offmuzzlepos);
	if (h == qk::VR_HAND_FIELD)
	{
		ternary_77521 = E (pl)->muzzlepos;
	}
	else
	{
		ternary_77521 = E (pl)->offmuzzlepos;
	}
	mz = ternary_77521;
	// if(VRIsHandEmpty(pl, h) || vlen(mz - hp) > 48)
	t1 = qc::VRIsHandEmpty (pl, h);
	t2 = t1 != 0.0f;
	if (!QI (t2))
	{
		t2 = qbi::vlen (mz - hp) > 48.0f;
	}
	if (t1 || t2)
	{
		// mz = hp;
		mz = hp;
	}
sweep:
	// float broad = cvar_hget(cvarh_vr_agrunt_strike_broad);
	broad = qbi::cvar_hget (G->cvarh_vr_agrunt_strike_broad);
	// float clear = FALSE;
	clear = 0.0f;
	// if(broad)
	if (broad != 0.0f)
	{
		// clear = VR_AG_StrikeBroad(g, p, vr_ag_sw_a0, vr_ag_sw_a1, vr_ag_sw_b0, vr_ag_sw_b1, hp, mz, c0, c1, VR_AG_STRIKE_R, cr);
		QSETV (54559, c0);
		QSETV (54562, c1);
		F (54605) = G->AID_LAVA_NAILS_;
		F (54608) = cr;
		clear = QCALLF (qc::VR_AG_StrikeBroad, g_, p, G->vr_ag_sw_a0, G->vr_ag_sw_a1, G->vr_ag_sw_b0, G->vr_ag_sw_b1, hp, mz);
		// if(clear && broad != 2)
		if (clear && (broad != 2.0f))
		{
			// return -1;
			return -1.0f;
		}
		// float way = max(vlen(vr_ag_sw_b0 - vr_ag_sw_a0), vlen(vr_ag_sw_b1 - vr_ag_sw_a1));
	}
	t1 = qbi::vlen (G->vr_ag_sw_b0 - G->vr_ag_sw_a0);
	way = qbi::max_ (t1, qbi::vlen (G->vr_ag_sw_b1 - G->vr_ag_sw_a1));
	// float steps = min(16, max(4, ceil(way / 2.5)));
	steps = qbi::min_ (16.0f, qbi::max_ (4.0f, qbi::ceil (way / 2.5f)));
	// float met = -1;
	met = -1.0f;
	// for(i = 0; i <= steps; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i <= steps))
			break;
		// float t = i / steps;
		t = i / steps;
		// vector p0 = vr_ag_sw_a0 + (vr_ag_sw_b0 - vr_ag_sw_a0) * t;
		p0 = G->vr_ag_sw_a0 + ((G->vr_ag_sw_b0 - G->vr_ag_sw_a0) * t);
		// vector p1 = vr_ag_sw_a1 + (vr_ag_sw_b1 - vr_ag_sw_a1) * t;
		p1 = G->vr_ag_sw_a1 + ((G->vr_ag_sw_b1 - G->vr_ag_sw_a1) * t);
		// float gap = VR_AG_StrikeGap(p0, p1, VR_AG_STRIKE_R, 0);
		gap = qc::VR_AG_StrikeGap (p0, p1, G->AID_LAVA_NAILS_, 0.0f);
		// if(gap > 0 && cr > 0)
		t2 = cr > 0.0f;
		if ((gap > 0.0f) && t2)
		{
			// vector cc = c0 + (c1 - c0) * t;
			cc = c0 + ((c1 - c0) * t);
			// gap = VR_AG_StrikeGap(cc, cc, VR_AG_STRIKE_R + cr, cr);
			gap = qc::VR_AG_StrikeGap (cc, cc, qk::VR_AG_STRIKE_R + cr, cr);
		}
		// if(gap <= 0)
		if (gap <= 0.0f)
		{
			// met = t;
			met = t;
			// break;
			break;
		}
		// }
		i = i + 1.0f;
	}
	// if(met < 0 && VR_AG_StrikeGap(hp, mz, VR_AG_STRIKE_R, 0) <= 0)
	if (met < 0.0f && qc::VR_AG_StrikeGap (hp, mz, G->AID_LAVA_NAILS_, 0.0f) <= 0.0f)
	{
		// met = 1;
		met = 1.0f;
	}
	// if(broad == 2) // (the check: both, every disagreement printed)
	if (broad == 2.0f)
	{
		// vr_ag_bx_n++;
		G->vr_ag_bx_n = G->vr_ag_bx_n + 1.0f;
		// vr_ag_bx_skip += clear ? 1 : 0;
		if (clear != 0.0f)
		{
			ternary_77541 = 1.0f;
		}
		else
		{
			ternary_77541 = 0.0f;
		}
		G->vr_ag_bx_skip = G->vr_ag_bx_skip + ternary_77541;
		// if(clear && met >= 0)
		if (clear && (met >= 0.0f))
		{
			// vr_ag_bx_bad++;
			G->vr_ag_bx_bad = G->vr_ag_bx_bad + 1.0f;
			// dprint(sprintf("vr_agrunt_strike_broad: DISAGREES: the box clear, the sweep met at %g (%s)\n", met, g.classname));
			bi::dprint (bi::sprintf (qstr::vr_agrunt_strike_broad_disagrees_the, met, E (g_)->classname.bits ()));
		}
		// if((vr_ag_bx_n & 255) == 0)
		if ((float)((int)G->vr_ag_bx_n & (int)255.0f) == 0.0f)
		{
			// dprint(sprintf("vr_agrunt_strike_broad: %g sweeps, %g skipped by the box, %g disagreements\n", vr_ag_bx_n, vr_ag_bx_skip, vr_ag_bx_bad));
			bi::dprint (
			    bi::sprintf (qstr::vr_agrunt_strike_broad_g_sweeps, G->vr_ag_bx_n, G->vr_ag_bx_skip, G->vr_ag_bx_bad));
		}
		// return met;
	}
	return met;
}

// vr_armedgrunt_parry.qc:499
float VR_AG_HandLineDist (Ent g_, Ent p, glm::vec3 at)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_HandLineDist);
	// VR_AGS_HandLine(g, p);
	qc::VR_AGS_HandLine (g_, p);
	// return VR_AG_SegDist(at, at, vr_ags_ha, vr_ags_hb);
	return qc::VR_AG_SegDist (at, at, G->vr_ags_ha, G->vr_ags_hb);
}

// vr_armedgrunt_parry.qc:507
float VR_AG_BlowGap (Ent g_, Ent p, glm::vec3 at)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_BlowGap);
	float t0;
	// return min(VR_AGS_HullGap(g, p, 1, at, at, 0), VR_AGS_HullGap(g, p, 2, at, at, 0));
	t0 = qc::VR_AGS_HullGap (g_, p, 1.0f, at, at, 0.0f);
	return qbi::min_ (t0, qc::VR_AGS_HullGap (g_, p, 2.0f, at, at, 0.0f));
}

// vr_armedgrunt_parry.qc:526
float VR_AG_BladeMarked (Ent g_, Ent pl, float h)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_BladeMarked);
	float t1 = F (87275); // (read before written on a path: the VM's slot)
	int t0;
	// return g.vr_agbc_by == pl && g.vr_agbc_mark_x == h + 1 && time - g.vr_agbc_mark_y < VR_AGPAR_MARK;
	t0 = QI (E (g_)->vr_agbc_by == pl);
	if (t0)
	{
		t1 = E (g_)->vr_agbc_mark.x == (h + 1.0f);
	}
	t0 = QI (QF (t0) && t1);
	if (t0)
	{
		t1 = (G->time - E (g_)->vr_agbc_mark.y) < G->VR_BLADE_FROM_CLUB_;
	}
	return QF (t0) && t1;
}

// vr_armedgrunt_parry.qc:532
void VR_AG_BladeContact (Ent g_, Ent p, Ent pl, float h, glm::vec3 x, float swing, float off)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_BladeContact);
	float thing, k, fx, need, share, t6, t7, t8;
	int b, st, t0;
	glm::vec3 hv, way, ternary, v0;
	// VR_AG_DisarmTry(g, pl, VR_AG_TRY_HELD); // (a blow on its weapon: it turns on you; before its stagger below)
	qc::VR_AG_DisarmTry (g_, pl, qk::VR_AG_TRY_HELD);
	// g.vr_agbc_by = pl;
	g_.set (&qfields::vr_agbc_by, pl);
	// g.vr_agbc_mark = [h + 1, time, 0];
	v0.x = h + 1.0f;
	v0.y = G->time;
	v0.z = 0.0f;
	g_.set (&qfields::vr_agbc_mark, v0);
	// if(h == cVR_MainHand) { pl.vr_ag_knock_at = time; } else { pl.vr_ag_knock_off = time; }
	if (h == G->TRUE_)
	{
		pl.set (&qfields::vr_ag_knock_at, G->time);
	}
	else
	{
		pl.set (&qfields::vr_ag_knock_off, G->time);
		// vr_agbc_n = vr_agbc_n + 1;
	}
	G->vr_agbc_n = G->vr_agbc_n + 1.0f;
	// vector hv = VRGetEntHandVelU(pl, h);
	hv = qc::VRGetEntHandVelU (pl, h);
	// vector way = vlen(hv) > 1 ? normalize(hv) : normalize(x - pl.origin);
	t0 = QI (qbi::vlen (hv) > 1.0f);
	if (t0)
	{
		v0 = qbi::normalize (hv);
		ternary = v0;
	}
	else
	{
		ternary = qbi::normalize (x - E (pl)->origin);
	}
	way = ternary;
	// entity was = self;
	// self = pl;
	{
		const SelfScope selfScope (pl);
		// entity b = VR_Blow(h);
		b = qc::VR_Blow (game::self (), h).ofs ();
		// float thing = b.mh_thing;
		thing = E (b)->mh_thing;
		// float k = min(2, max(0.25, swing / 6)); // (the blow's strength: 1 at 6 m/s)
		k = qbi::min_ (2.0f, qbi::max_ (0.25f, swing / 6.0f));
		// float fx = max(0, cvar_hget(cvarh_vr_agrunt_blade_fx));
		fx = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_blade_fx));
		// if(fx > 0)
		if (fx > 0.0f)
		{
			// if(VR_Clash_Fx(p, VR_Clash_MatOf(thing), VR_Clash_MatOfWid(p.weapon), x, way * -1 + '0 0 0.5', 60 * k * fx,
			t0 = QI (qc::VR_Clash_MatOf (thing));
			F (OFS_RETURN) = qc::VR_Clash_MatOfWid (E (p)->weapon);
			// (0.45 + 0.35 * k) * fx, 1) > 0)
			t0 = QI (qc::VR_Clash_Fx (p,
			                          QF (t0),
			                          F (OFS_RETURN),
			                          x,
			                          (way * -1.0f) + glm::vec3 (0.0f, 0.0f, 0.5f),
			                          (60.0f * k) * fx,
			                          (0.449999988f + (0.349999994f * k)) * fx,
			                          1.0f) > 0.0f);
			if (t0)
			{
				// vr_agbc_sparks = vr_agbc_sparks + 1;
				G->vr_agbc_sparks = G->vr_agbc_sparks + 1.0f;
			}
			// haptic(h, 0.0, 0.25, 90, min(1, 0.4 + 0.4 * k));
		}
		F (OFS_RETURN) = qbi::min_ (1.0f, 0.400000006f + (0.400000006f * k));
		bi::haptic (h, 0.0f, 0.25f, 90.0f, F (OFS_RETURN));
		// handimpact(h, 5 * min(1.5, k), way * -1);
		t0 = QI (5.0f * qbi::min_ (1.5f, k));
		bi::handimpact (h, QF (t0), way * -1.0f);
		// if(VRGet2HAiming(self))
		if (!((!(float)((int)E (G->self)->vrbits0 & (int)G->FL_MONSTER_)) != 0.0f))
		{
			// haptic(VRGetOtherHand(h), 0.0, 0.2, 90, min(1, 0.3 + 0.3 * k));
			t6 = (G->cVR_OffHand * (h != G->cVR_OffHand)) + (h == G->cVR_OffHand);
			F (OFS_RETURN) = qbi::min_ (1.0f, 0.300000012f + (0.300000012f * k));
			bi::haptic (t6, 0.0f, 0.200000003f, 90.0f, F (OFS_RETURN));
			// handimpact(VRGetOtherHand(h), 3 * min(1.5, k), way * -1);
			t8 = (G->cVR_OffHand * (h != G->cVR_OffHand)) + (h == G->cVR_OffHand);
			t7 = 3.0f * qbi::min_ (1.5f, k);
			bi::handimpact (t8, t7, way * -1.0f);
		}
		// self = was;
	}
	// float need = cvar_hget(cvarh_vr_agrunt_blade_stagger_speed);
	need = qbi::cvar_hget (G->cvarh_vr_agrunt_blade_stagger_speed);
	// string st = "";
	st = qstr::empty.id ();
	// if(need > 0 && swing >= need)
	if ((need > 0.0f) && (swing >= need))
	{
		// float share = min(1, max(0, cvar_hget(cvarh_vr_agrunt_blade_arm)) * swing / 10);
		t7 = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_blade_arm)) * swing;
		share = qbi::min_ (1.0f, t7 / 10.0f);
		// if(share > 0 && cvar_hget(cvarh_vr_hit_react))
		if (share > 0.0f && qbi::cvar_hget (G->cvarh_vr_hit_react))
		{
			// VR_AGS_HandLine(g, p);
			qc::VR_AGS_HandLine (g_, p);
			// hitreact(g, vr_ags_ha, way, 2, min(255, floor(swing * 10)), share);
			F (OFS_RETURN) = qbi::floor (swing * 10.0f);
			F (OFS_RETURN) = qbi::min_ (255.0f, F (OFS_RETURN));
			bi::hitreact (g_, G->vr_ags_ha, way, 2.0f, F (OFS_RETURN), share);
			// vr_agbc_kicks = vr_agbc_kicks + 1;
			G->vr_agbc_kicks = G->vr_agbc_kicks + 1.0f;
		}
		// vr_parry_noragdoll = TRUE; // (a flinch on its feet, its weapon in hand)
		G->vr_parry_noragdoll = G->TRUE_;
		// VR_Parry_InterruptFor(g, pl, min(3, max(0.05, cvar_hget(cvarh_vr_agrunt_blade_stagger_time))));
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_agrunt_blade_stagger_time);
		F (OFS_RETURN) = qbi::max_ (0.0500000007f, F (OFS_RETURN));
		F (OFS_RETURN) = qbi::min_ (3.0f, F (OFS_RETURN));
		qc::VR_Parry_InterruptFor (g_, pl, F (OFS_RETURN));
		// vr_parry_noragdoll = FALSE;
		G->vr_parry_noragdoll = G->cVR_OffHand;
		// st = sprintf(", staggered (its arm knocked, %.2f)", share);
		st = bi::sprintf (qstr::staggered_its_arm_knocked_2f, share).id ();
	}
	// vr_agbc_why =sprintf("; blade contact: a %.1f m/s blow %.1f units off its hand%s", swing, off, st);
	G->vr_agbc_why = game::Str (bi::sprintf (qstr::blade_contact_a_1f_m_s, swing, off, st).id ());
	// VR_AG_Log(sprintf("blade: %s", vr_agbc_why));
	qc::VR_AG_Log (game::Str (QI (bi::sprintf (qstr::blade_s, G->vr_agbc_why).bits ())));
	// if(vr_dv_on)
	if (G->vr_dv_on != 0.0f)
	{
		// VR_DV_Mark(p, x, VR_DV_PARRY, sprintf("blade %.1f m/s", swing));
		bi::sprintf (qstr::blade_1f_m_s, swing);
		qc::VR_DV_Mark (p, x, G->TRUE_, game::Str (QI (F (OFS_RETURN))));
	}
	// };
}

// vr_armedgrunt_parry.qc:593
float VR_AG_BladeMet (Ent g_, Ent p, Ent pl, float h, glm::vec3 x, float off)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_BladeMet);
	float swing, sp, raised, t0, t1;
	// if(!VR_AG_HandStrikes(pl, h))
	t0 = qc::VR_AG_HandStrikes (pl, h);
	if (!QI (t0))
	{
		// return -1; // (an open hand on its blade: a reach)
		return -1.0f;
	}
	// float swing = VR_AG_SwingSpeed(pl, h);
	swing = qc::VR_AG_SwingSpeed (pl, h);
	// if(swing < cvar_hget(cvarh_vr_agrunt_blade_least))
	t0 = swing < qbi::cvar_hget (G->cvarh_vr_agrunt_blade_least);
	if (QI (t0))
	{
		// return -1;
		return -1.0f;
	}
	// VR_AG_WeaponLine(p);
	qc::VR_AG_WeaponLine (p);
	// float sp = VR_AG_StrikeSpeed(g, p, pl, h, 1);
	sp = qc::VR_AG_StrikeSpeed (g_, p, pl, h, 1.0f);
	// if(cvar_hget(cvarh_vr_agrunt_parry) && VR_AGPar_Able(g, pl))
	t0 = qbi::cvar_hget (G->cvarh_vr_agrunt_parry);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		F (OFS_RETURN) = qc::VR_AGPar_Able (g_, pl);
	}
	if (t0 && F (OFS_RETURN))
	{
		// float raised = (g.vr_agpar_ready > 0 && time >= g.vr_agpar_ready &&
		t0 = E (g_)->vr_agpar_ready > 0.0f;
		if (QI (t0))
		{
			t1 = G->time >= E (g_)->vr_agpar_ready;
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			// g.vr_agpar_w >= cvar_hget(cvarh_vr_agrunt_strike_raised));
			t1 = E (g_)->vr_agpar_w;
			t1 = t1 >= qbi::cvar_hget (G->cvarh_vr_agrunt_strike_raised);
		}
		raised = t0 && t1;
		// if(sp > 0 && raised)
		if ((sp > 0.0f) && raised)
		{
			// off);
			G->vr_ag_strike_why = game::Str (bi::sprintf (qstr::a_1f_m_s_strike_on, sp, off).id ());
			// VR_AG_Log(sprintf("strike: parried (%s)", vr_ag_strike_why));
			qc::VR_AG_Log (game::Str (QI (bi::sprintf (qstr::strike_parried_s, G->vr_ag_strike_why).bits ())));
			// vr_agpar_x = x;
			G->vr_agpar_x = x;
			// return VR_AG_STRIKE_PARRY;
			return qk::VR_AG_STRIKE_PARRY;
		}
		// if(sp <= 0 && swing >= VR_Melee_MinSpeed())
		if (sp <= 0.0f && swing >= qc::VR_Melee_MinSpeed ())
		{
			// return -1; // (a blow, no deliberate strike: the parry's own rule, VR_AGPar_HandParries)
			return -1.0f;
		}
		// VR_AG_BladeContact(g, p, pl, h, x, swing, off);
	}
	qc::VR_AG_BladeContact (g_, p, pl, h, x, swing, off);
	// return VR_AG_STRIKE_BLADE;
	return G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
}

// vr_armedgrunt_parry.qc:630
float VR_AG_BlowOnWeapon (Ent g_, Ent pl, float h, glm::vec3 bodyAt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_BlowOnWeapon);
	float t, near_, part, k, tq, off, sp, able, raised, need, precise, chance, ternary_77525, roll, t0, t2;
	int t1 = I (77528); // (read before written on a path: the VM's slot)
	int p, q, where, ternary, why;
	glm::vec3 x;
	// vr_ag_strike_why = "";
	G->vr_ag_strike_why = qstr::empty;
	// vr_agbc_why = "";
	G->vr_agbc_why = qstr::empty;
	// if(!cvar_hget(cvarh_vr_agrunt_disarm) || !g.vr_ag_prop || g.vr_ag_tug_pl ||
	t0 = !qbi::cvar_hget (G->cvarh_vr_agrunt_disarm);
	if (!QI (t0))
	{
		t1 = QI (QCPP_ENOT (E (g_)->vr_ag_prop));
	}
	t0 = t0 || QF (t1);
	t1 = E (g_)->vr_ag_tug_pl.ofs ();
	t0 = t0 || QF (t1);
	if (!QI (t0))
	{
		// g.health <= 0 || !(pl.flags & FL_CLIENT) || VR_AG_Still(g))
		t1 = QI (E (g_)->health <= 0.0f);
	}
	t0 = t0 || QF (t1);
	if (!QI (t0))
	{
		t1 = QI (!(float)((int)E (pl)->flags & (int)G->FL_CLIENT_));
	}
	t0 = t0 || QF (t1);
	if (!QI (t0))
	{
		F (OFS_RETURN) = qc::VR_AG_Still (g_);
	}
	if (t0 || F (OFS_RETURN))
	{
		// if(cvar_hget(cvarh_vr_agrunt_debug) >= 3) // (every frame: the gates' trace, vr_agrunt_debug 3)
		t0 = qbi::cvar_hget (G->cvarh_vr_agrunt_debug) >= 3.0f;
		if (QI (t0))
		{
			// h, cvar_hget(cvarh_vr_agrunt_disarm), g.vr_ag_prop != world,
			F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_agrunt_disarm);
			t0 = E (g_)->vr_ag_prop != G->world;
			// g.vr_ag_tug_pl != world, g.health, VR_AG_Still(g)));
			t1 = QI (E (g_)->vr_ag_tug_pl != G->world);
			t2 = F (OFS_RETURN);
			F (OFS_RETURN) = qc::VR_AG_Still (g_);
			qc::VR_AG_Log (game::Str (QI (
			    bi::sprintf (qstr::strike_none_hand_g_disarm_g, h, t2, t0, t1, E (g_)->health, F (OFS_RETURN)).bits ())));
		}
		// return -1;
		return -1.0f;
	}
	// if(VR_AG_SwingSpeed(pl, h) < min(cvar_hget(cvarh_vr_agrunt_disarm_swing), VR_AG_DOWN_SWING))
	// (kickmelee: the kick's foot, hand -1, its own speed: FootBlow)
	const qvr::flatkick::FootBlow& foot = qvr::flatkick::gameFoot ();
	t0 = foot.on ? foot.speed : qc::VR_AG_SwingSpeed (pl, h);
	F (OFS_PARM0) = qbi::cvar_hget (G->cvarh_vr_agrunt_disarm_swing);
	F (OFS_PARM1) = G->VR_MELEE_RELOAD_DOWN_;
	QCPP_BUILTIN (672718, 2, 57); // min
	if (t0 < F (OFS_RETURN))
	{
		// if(cvar_hget(cvarh_vr_agrunt_debug) >= 3)
		t0 = qbi::cvar_hget (G->cvarh_vr_agrunt_debug) >= 3.0f;
		if (QI (t0))
		{
			// VR_AG_Log(sprintf("strike: none (hand %g): its swing %.1f m/s, under %g", h, VR_AG_SwingSpeed(pl, h),
			F (OFS_RETURN) = qc::VR_AG_SwingSpeed (pl, h);
			// min(cvar_hget(cvarh_vr_agrunt_disarm_swing), VR_AG_DOWN_SWING)));
			t0 = F (OFS_RETURN);
			F (OFS_PARM0) = qbi::cvar_hget (G->cvarh_vr_agrunt_disarm_swing);
			F (OFS_PARM1) = G->VR_MELEE_RELOAD_DOWN_;
			QCPP_BUILTIN (672733, 2, 57); // min
			qc::VR_AG_Log (game::Str (QI (bi::sprintf (qstr::strike_none_hand_g_its_swing, h, t0, F (OFS_RETURN)).bits ())));
		}
		// return -1; // (too slow for any strike: VR_AG_StrikeSpeed's least need; the swept test spared)
		return -1.0f;
	}
	// entity p = world;
	p = G->world.ofs ();
	// float t = -1;
	t = -1.0f;
	// float near = 0;
	near_ = 0.0f;
	// float part = 0;
	part = 0.0f;
	// vector x = '0 0 0';
	x = glm::vec3 (0.0f, 0.0f, 0.0f);
	// entity q = g.vr_ag_prop;
	q = E (g_)->vr_ag_prop.ofs ();
	// for(k = 0; k < 2; k++)
	k = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(k < 2.0f))
			break;
		// if(q)
		if (q)
		{
			// float tq = VR_AG_StrikeMeets(g, q, pl, h);
			tq = qc::VR_AG_StrikeMeets (g_, Ent (q), pl, h);
			// if(tq >= 0 && (t < 0 || tq < t))
			t0 = tq >= 0.0f;
			if (QI (t0))
			{
				t1 = QI ((t < 0.0f) || (tq < t));
			}
			if (t0 && QF (t1))
			{
				// t = tq;
				t = tq;
				// p = q;
				p = q;
				// near = vr_ag_strike_near;
				near_ = G->vr_ag_strike_near;
				// part = vr_ag_strike_part;
				part = G->vr_ag_strike_part;
				// x = vr_ag_strike_x;
				x = G->vr_ag_strike_x;
			}
			// q = g.vr_ag_prop2;
		}
		q = E (g_)->vr_ag_prop2.ofs ();
		// }
		k = k + 1.0f;
	}
	// if(t < 0)
	if (t < 0.0f)
	{
		// if(cvar_hget(cvarh_vr_agrunt_debug) >= 3)
		t0 = qbi::cvar_hget (G->cvarh_vr_agrunt_debug) >= 3.0f;
		if (QI (t0))
		{
			// VR_AG_StrikeGap(vr_ag_sw_b0, vr_ag_sw_b1, VR_AG_STRIKE_R, 0)));
			F (OFS_RETURN) = qc::VR_AG_StrikeGap (G->vr_ag_sw_b0, G->vr_ag_sw_b1, G->AID_LAVA_NAILS_, 0.0f);
			qc::VR_AG_Log (game::Str (QI (bi::sprintf (qstr::strike_none_hand_g_its_sweep, h, F (OFS_RETURN)).bits ())));
		}
		// return -1;
		return -1.0f;
	}
	// if(bodyAt != '0 0 0' && t > VR_AGPar_SweepAt(vr_ag_sw_a0, vr_ag_sw_a1, vr_ag_sw_b0, vr_ag_sw_b1, bodyAt) + 0.25)
	t0 = qvne (bodyAt, glm::vec3 (0.0f, 0.0f, 0.0f));
	if (QI (t0))
	{
		t1 = QI (qc::VR_AGPar_SweepAt (G->vr_ag_sw_a0, G->vr_ag_sw_a1, G->vr_ag_sw_b0, G->vr_ag_sw_b1, bodyAt) + 0.25f);
		t1 = QI (t > QF (t1));
	}
	if (t0 && QF (t1))
	{
		// vr_ag_strike_why = "its body met first";
		G->vr_ag_strike_why = qstr::its_body_met_first;
		// VR_AGPar_SweepAt(vr_ag_sw_a0, vr_ag_sw_a1, vr_ag_sw_b0, vr_ag_sw_b1, bodyAt)));
		F (OFS_RETURN) = qc::VR_AGPar_SweepAt (G->vr_ag_sw_a0, G->vr_ag_sw_a1, G->vr_ag_sw_b0, G->vr_ag_sw_b1, bodyAt);
		qc::VR_AG_Log (game::Str (QI (bi::sprintf (qstr::strike_none_hand_g_its_body, h, t, F (OFS_RETURN)).bits ())));
		// return -1;
		return -1.0f;
	}
	// if(part == 1 && VR_AG_Class(p.weapon) == VR_AG_CLASS_MELEE)
	// (kickmelee: not the kick's foot: a blade's contact holds a hand on its edge; a boot on it strikes its weapon)
	t0 = part == 1.0f && !foot.on;
	if (QI (t0))
	{
		t1 = QI (qc::VR_AG_Class (E (p)->weapon) == 1.0f);
	}
	if (t0 && QF (t1))
	{
		// VR_AGS_HandLine(g, p);
		qc::VR_AGS_HandLine (g_, Ent (p));
		// float off = VR_AG_SegDist(x, x, vr_ags_ha, vr_ags_hb);
		off = qc::VR_AG_SegDist (x, x, G->vr_ags_ha, G->vr_ags_hb);
		// if(off > cvar_hget(cvarh_vr_agrunt_blade_hand_zone))
		t0 = off > qbi::cvar_hget (G->cvarh_vr_agrunt_blade_hand_zone);
		if (QI (t0))
		{
			// return VR_AG_BladeMet(g, p, pl, h, x, off);
			return qc::VR_AG_BladeMet (g_, Ent (p), pl, h, x, off);
		}
		// VR_AG_WeaponLine(p);
	}
	qc::VR_AG_WeaponLine (Ent (p));
	// float sp = VR_AG_StrikeSpeed(g, p, pl, h, 1);
	sp = qc::VR_AG_StrikeSpeed (g_, Ent (p), pl, h, 1.0f);
	// if(sp <= 0)
	if (sp <= 0.0f)
	{
		// VR_AG_Log(sprintf("strike: none (hand %g): not a deliberate strike (swing %.1f m/s)", h, VR_AG_SwingSpeed(pl, h)));
		F (OFS_RETURN) = qc::VR_AG_SwingSpeed (pl, h);
		qc::VR_AG_Log (game::Str (QI (bi::sprintf (qstr::strike_none_hand_g_not_a, h, F (OFS_RETURN)).bits ())));
		// return -1; // (no deliberate strike: an open hand, a jolt, too slow)
		return -1.0f;
	}
	// string where =sprintf("%s, %.1f units from its grip or hand", part == 2 ? "its gun hand" : "its weapon", near);
	if (part == 2.0f)
	{
		ternary = qstr::its_gun_hand.id ();
	}
	else
	{
		ternary = qstr::its_weapon.id ();
	}
	where = bi::sprintf (qstr::s_1f_units_from_its_grip, ternary, near_).id ();
	// float able = VR_AGPar_Able(g, pl);
	able = qc::VR_AGPar_Able (g_, pl);
	// float raised = able && cvar_hget(cvarh_vr_agrunt_parry) && g.vr_agpar_ready > 0 && time >= g.vr_agpar_ready &&
	if (able != 0.0f)
	{
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_agrunt_parry);
	}
	t0 = able && F (OFS_RETURN);
	if (QI (t0))
	{
		t1 = QI (E (g_)->vr_agpar_ready > 0.0f);
	}
	t0 = t0 && QF (t1);
	if (QI (t0))
	{
		t1 = QI (G->time >= E (g_)->vr_agpar_ready);
	}
	t0 = t0 && QF (t1);
	if (QI (t0))
	{
		// g.vr_agpar_w >= cvar_hget(cvarh_vr_agrunt_strike_raised);
		t1 = QI (E (g_)->vr_agpar_w);
		t1 = QI (QF (t1) >= qbi::cvar_hget (G->cvarh_vr_agrunt_strike_raised));
	}
	raised = t0 && QF (t1);
	// if(!raised)
	if (!QI (raised))
	{
		// if(!able)
		if (!QI (able))
		{
			// why = vr_agpar_why;
			why = G->vr_agpar_why.id ();
			// else if(g.vr_agpar_ready <= 0)
		}
		else if (E (g_)->vr_agpar_ready <= 0.0f)
		{
			// why = "its parry caught out";
			why = qstr::its_parry_caught_out.id ();
			// else if(time < g.vr_agpar_ready)
		}
		else if (G->time < E (g_)->vr_agpar_ready)
		{
			// why = "its parry not up yet";
			why = qstr::its_parry_not_up_yet.id ();
			// else
			// why = sprintf("its parry only %.2f up", g.vr_agpar_w);
		}
		else
		{
			why = bi::sprintf (qstr::its_parry_only_2f_up, E (g_)->vr_agpar_w).id ();
			// else
			// float need = max(0.01, cvar_hget(cvarh_vr_agrunt_disarm_swing));
		}
	}
	else
	{
		const float resist = qc::VR_AG_DisarmResist (g_);
		need = qbi::max_ (0.00999999978f, qbi::cvar_hget (G->cvarh_vr_agrunt_disarm_swing)) * resist;
		// float precise = near <= cvar_hget(cvarh_vr_agrunt_strike_precise);
		precise = near_ <= qbi::cvar_hget (G->cvarh_vr_agrunt_strike_precise);
		// float chance = max(0, cvar_hget(cvarh_vr_agrunt_strike_beat)) *
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_agrunt_strike_beat);
		F (OFS_RETURN) = qbi::max_ (0.0f, F (OFS_RETURN));
		// (precise ? max(0, cvar_hget(cvarh_vr_agrunt_strike_precise_mult)) : 1) * min(2, sp / need);
		t1 = QI (F (OFS_RETURN));
		if (precise != 0.0f)
		{
			t0 = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_strike_precise_mult));
			ternary_77525 = t0;
		}
		else
		{
			ternary_77525 = 1.0f;
		}
		t0 = QF (t1) * ternary_77525;
		chance = (t0 * qbi::min_ (2.0f, sp / need)) / resist;
		// float roll = random();
		roll = qbi::random ();
		// if(roll >= chance)
		if (roll >= chance)
		{
			// where, chance, roll);
			G->vr_ag_strike_why = game::Str (bi::sprintf (qstr::a_1f_m_s_strike_on_2, sp, where, chance, roll).id ());
			// VR_AG_Log(sprintf("strike: parried (%s)", vr_ag_strike_why));
			qc::VR_AG_Log (game::Str (QI (bi::sprintf (qstr::strike_parried_s, G->vr_ag_strike_why).bits ())));
			// vr_agpar_x = x;
			G->vr_agpar_x = x;
			// return VR_AG_STRIKE_PARRY;
			return qk::VR_AG_STRIKE_PARRY;
		}
		// why = sprintf("beat its raised parry: chance %.2f, rolled %.2f", chance, roll);
		why = bi::sprintf (qstr::beat_its_raised_parry_chance_2f, chance, roll).id ();
		// VR_AG_StrikeKnock(pl, h);
	}
	if (!foot.on) // (a hand's: its next strike's wait, its haptics)
	{
		qc::VR_AG_StrikeKnock (pl, h);
	}
	// if(p == g.vr_ag_prop2)
	if (p == E (g_)->vr_ag_prop2.ofs ())
	{
		// VR_AG_Swap(g); // (the weapon it struck)
		qc::VR_AG_Swap (g_);
	}
	// vr_ag_strike_dis = vr_ag_strike_dis + 1;
	G->vr_ag_strike_dis = G->vr_ag_strike_dis + 1.0f;
	// vr_ag_strike_where = part;
	G->vr_ag_strike_where = part;
	// vr_ag_strike_why = sprintf("a %.1f m/s strike on %s: %s", sp, where, why);
	G->vr_ag_strike_why = game::Str (bi::sprintf (qstr::a_1f_m_s_strike_on_3, sp, where, why).id ());
	// VR_AG_Log(sprintf("strike: disarmed (%s)", vr_ag_strike_why));
	qc::VR_AG_Log (game::Str (QI (bi::sprintf (qstr::strike_disarmed_s, G->vr_ag_strike_why).bits ())));
	// if(vr_dv_on)
	if (G->vr_dv_on != 0.0f)
	{
		// VR_DV_Mark(g.vr_ag_prop, x, VR_DV_DISARM, sprintf("strike %.1f m/s on %s", sp, where));
		bi::sprintf (qstr::strike_1f_m_s_on_s, sp, where);
		qc::VR_DV_Mark (E (g_)->vr_ag_prop, x, G->VR_ATT_DAGGER_, game::Str (QI (F (OFS_RETURN))));
	}
	// VR_AG_DisarmBy(g, pl, VRGetEntHandVelU(pl, h), 100 + sp * 15, vr_ag_strike_why);
	QSETV (OFS_RETURN, foot.on ? foot.vel : qc::VRGetEntHandVelU (pl, h));
	qc::VR_AG_DisarmBy (g_, pl, QV (OFS_RETURN), 100.0f + (sp * 15.0f), G->vr_ag_strike_why);
	// return VR_AG_STRIKE_DISARM;
	return qk::VR_AG_STRIKE_DISARM;
}

// vr_armedgrunt_parry.qc:772
float VR_AG_ThrowOnWeapon (Ent g_, Ent e, Ent by)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_ThrowOnWeapon);
	float t1 = F (87306); // (read before written on a path: the VM's slot)
	float spd, reach, part, k, mom, t2;
	int hit, q, what, ternary, t0;
	glm::vec3 c, mid, dir, a, b;
	// if(!g.vr_ag_prop || VR_AG_Still(g) || time - e.vr_ag_knock_at <= 0.5 ||
	t0 = QI (QCPP_ENOT (E (g_)->vr_ag_prop));
	if (!t0)
	{
		F (OFS_RETURN) = qc::VR_AG_Still (g_);
	}
	t0 = QI (QF (t0) || F (OFS_RETURN));
	if (!t0)
	{
		t1 = (G->time - E (e)->vr_ag_knock_at) <= 0.5f;
	}
	t0 = QI (QF (t0) || t1);
	if (!t0)
	{
		// (e.flags & (FL_CLIENT | FL_MONSTER)) || !(e.classname == "thrown_weapon" || e.vr_gib || (e.flags & FL_FORCEGRABBABLE)))
		t1 = (float)((int)E (e)->flags & (int)40.0f);
	}
	t0 = QI (QF (t0) || t1);
	if (!t0)
	{
		t2 = E (e)->vr_gib;
		t1 = QCPP_SEQ (E (e)->classname, qstr::thrown_weapon) || t2;
		if (!QI (t1))
		{
			t2 = (float)((int)E (e)->flags & (int)G->FL_FORCEGRABBABLE_);
		}
		t1 = !(t1 || t2);
	}
	if (QF (t0) || t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// float spd = vlen(e.velocity);
	spd = qbi::vlen (E (e)->velocity);
	// if(spd < 100)
	if (spd < 100.0f)
	{
		// VR_AG_Log(sprintf("strike: a thrown %s too slow (%.0f)", e.classname, spd));
		qc::VR_AG_Log (
		    game::Str (QI (bi::sprintf (qstr::strike_a_thrown_s_too_slow, E (e)->classname.bits (), spd).bits ())));
		// return FALSE;
		return 0.0f;
	}
	// vector c = (e.absmin + e.absmax) * 0.5;
	c = (E (e)->absmin + E (e)->absmax) * 0.5f;
	// vector mid = (g.absmin + g.absmax) * 0.5;
	mid = (E (g_)->absmin + E (g_)->absmax) * 0.5f;
	// vector dir = normalize(e.velocity);
	dir = qbi::normalize (E (e)->velocity);
	// if(dir * (mid - c) <= 0)
	if (qdot (dir, mid - c) <= 0.0f)
	{
		// dir = normalize(mid - c); // (bounced off it already: its way in was towards it)
		dir = qbi::normalize (mid - c);
	}
	// float reach = VR_AG_STRIKE_R + min(12, max(4, max(e.maxs_x, e.maxs_z)));
	F (OFS_RETURN) = qbi::max_ (E (e)->maxs.x, E (e)->maxs.z);
	F (OFS_RETURN) = qbi::max_ (4.0f, F (OFS_RETURN));
	reach = G->AID_LAVA_NAILS_ + qbi::min_ (12.0f, F (OFS_RETURN));
	// vector a = c - dir * (spd * frametime + reach);
	a = c - (dir * ((spd * G->frametime) + reach));
	// vector b = c + dir * 2;
	b = c + (dir * 2.0f);
	// entity hit = world;
	hit = G->world.ofs ();
	// float part = 0;
	part = 0.0f;
	// entity q = g.vr_ag_prop;
	q = E (g_)->vr_ag_prop.ofs ();
	// for(k = 0; k < 2 && !hit; k++)
	k = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!((k < 2.0f) && QCPP_ENOT (hit)))
			break;
		// if(q)
		if (q)
		{
			// VR_AG_WeaponLine(q);
			qc::VR_AG_WeaponLine (Ent (q));
			// VR_AGS_HandLine(g, q);
			qc::VR_AGS_HandLine (g_, Ent (q));
			// vr_ag_strike_g = g; // (StrikeGap's hulls: this one's, not the last strike's)
			G->vr_ag_strike_g = g_;
			// vr_ag_strike_p = q;
			G->vr_ag_strike_p = Ent (q);
			// if(VR_AG_StrikeGap(a, b, reach, 0) <= 0)
			t0 = QI (qc::VR_AG_StrikeGap (a, b, reach, 0.0f) <= 0.0f);
			if (t0)
			{
				// hit = q;
				hit = q;
				// part = vr_ag_strike_part;
				part = G->vr_ag_strike_part;
			}
			// q = g.vr_ag_prop2;
		}
		q = E (g_)->vr_ag_prop2.ofs ();
		// }
		k = k + 1.0f;
	}
	// if(!hit)
	if (!hit)
	{
		// VR_AG_Log(sprintf("strike: a thrown %s's way in missed its weapon and hand", e.classname));
		qc::VR_AG_Log (game::Str (QI (bi::sprintf (qstr::strike_a_thrown_s_s_way, E (e)->classname.bits ()).bits ())));
		// return FALSE;
		return 0.0f;
	}
	// e.vr_ag_knock_at = time;
	e.set (&qfields::vr_ag_knock_at, G->time);
	// float mom = VR_Thrown_Mass(e) * spd / VRMetersToUnits();
	t0 = QI (qc::VR_Thrown_Mass (e) * spd);
	mom = QF (t0) / qc::VRMetersToUnits ();
	// string what = sprintf("a %s thrown at its %s, %.1f kg m/s", e.classname, part == 2 ? "gun hand" : "weapon", mom);
	if (part == 2.0f)
	{
		ternary = qstr::gun_hand.id ();
	}
	else
	{
		ternary = qstr::weapon.id ();
	}
	what = bi::sprintf (qstr::a_s_thrown_at_its_s, E (e)->classname.bits (), ternary, mom).id ();
	// if(mom < cvar_hget(cvarh_vr_agrunt_disarm_throw))
	t0 = QI (mom < (qbi::cvar_hget (G->cvarh_vr_agrunt_disarm_throw) * qc::VR_AG_DisarmResist (g_)));
	if (t0)
	{
		// VR_AG_Log(sprintf("strike: kept (%s: under %g)", what, cvar_hget(cvarh_vr_agrunt_disarm_throw)));
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_agrunt_disarm_throw);
		qc::VR_AG_Log (game::Str (QI (bi::sprintf (qstr::strike_kept_s_under_g, what, F (OFS_RETURN)).bits ())));
		// VR_AG_DisarmTry(g, by, VR_AG_TRY_HELD);
		qc::VR_AG_DisarmTry (g_, by, qk::VR_AG_TRY_HELD);
		// return FALSE;
		return 0.0f;
	}
	// if(hit == g.vr_ag_prop2)
	if (hit == E (g_)->vr_ag_prop2.ofs ())
	{
		// VR_AG_Swap(g);
		qc::VR_AG_Swap (g_);
	}
	// vr_ag_strike_dis = vr_ag_strike_dis + 1;
	G->vr_ag_strike_dis = G->vr_ag_strike_dis + 1.0f;
	// vr_ag_strike_why = what;
	G->vr_ag_strike_why = game::Str (what);
	// VR_AG_Log(sprintf("strike: disarmed (%s)", what));
	qc::VR_AG_Log (game::Str (QI (bi::sprintf (qstr::strike_disarmed_s, what).bits ())));
	// if(vr_dv_on)
	if (G->vr_dv_on != 0.0f)
	{
		// VR_DV_Mark(g.vr_ag_prop, c, VR_DV_DISARM, what);
		qc::VR_DV_Mark (E (g_)->vr_ag_prop, c, qk::VR_DV_DISARM, game::Str (what));
	}
	// VR_AG_DisarmBy(g, by, dir, 120, what);
	qc::VR_AG_DisarmBy (g_, by, dir, 120.0f, game::Str (what));
	// return TRUE;
	return G->TRUE_;
}

// vr_armedgrunt_parry.qc:846
float VR_AGPar_Blow (Ent targ, Ent inflictor, Ent attacker, float damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGPar_Blow);
	float h, strike, t0;
	int t2 = I (87306); // (read before written on a path: the VM's slot)
	glm::vec3 d;
	// vr_agpar_now = FALSE;
	G->vr_agpar_now = G->cVR_OffHand;
	// vr_agpar_why = "";
	G->vr_agpar_why = qstr::empty;
	// if(!targ.vr_ag || !targ.vr_ag_prop || targ == attacker || damage <= 0 || !cvar_hget(cvarh_vr_agrunt_parry) ||
	t0 = !E (targ)->vr_ag;
	if (!QI (t0))
	{
		t2 = QI (QCPP_ENOT (E (targ)->vr_ag_prop));
	}
	t0 = t0 || QF (t2);
	t0 = t0 || (targ == attacker);
	t2 = QI (damage <= 0.0f);
	t0 = t0 || QF (t2);
	if (!QI (t0))
	{
		t2 = QI (!qbi::cvar_hget (G->cvarh_vr_agrunt_parry));
	}
	t0 = t0 || QF (t2);
	if (!QI (t0))
	{
		// targ.health <= 0)
		t2 = QI (E (targ)->health <= 0.0f);
	}
	if (t0 || QF (t2))
	{
		// return damage;
		return damage;
	}
	// float h = -1;
	h = -1.0f;
	// if(attacker.flags & FL_CLIENT)
	if ((float)((int)E (attacker)->flags & (int)qk::FL_CLIENT) != 0.0f)
	{
		// if(hit_kind != QVR_HITKIND_MELEE || hit_hand < 0 || inflictor != attacker)
		t0 = (G->hit_kind != G->TRUE_) || (G->hit_hand < 0.0f);
		if (t0 || (inflictor != attacker))
		{
			// return damage;
			return damage;
		}
		// h = hit_hand;
		h = G->hit_hand;
		// if(cvar_hget(cvarh_vr_agrunt_parry_strikes_only) && !VR_AG_HandStrikes(attacker, h))
		t0 = qbi::cvar_hget (G->cvarh_vr_agrunt_parry_strikes_only);
		t2 = QI (t0 != 0.0f);
		if (t2)
		{
			t2 = QI (!qc::VR_AG_HandStrikes (attacker, h));
		}
		if (t0 && QF (t2))
		{
			// return damage; // (an open hand: no strike to parry)
			return damage;
		}
		// if(VR_AG_BladeMarked(targ, attacker, h))
		t0 = qc::VR_AG_BladeMarked (targ, attacker, h) != 0.0f;
		if (QI (t0))
		{
			// vr_agbc_stopped = TRUE;
			G->vr_agbc_stopped = G->TRUE_;
			// return 0;
			return 0.0f;
		}
		// if(targ.vr_agpar_by == attacker && targ.vr_agpar_hand == h + 1 && time - targ.vr_agpar_last < VR_AGPAR_MARK)
		t0 = E (targ)->vr_agpar_by == attacker;
		if (QI (t0))
		{
			t2 = QI (E (targ)->vr_agpar_hand == (h + 1.0f));
		}
		t0 = t0 && QF (t2);
		if (QI (t0))
		{
			t2 = QI ((G->time - E (targ)->vr_agpar_last) < G->VR_BLADE_FROM_CLUB_);
		}
		if (t0 && QF (t2))
		{
			// vr_agpar_x = hit_pos;
			G->vr_agpar_x = G->hit_pos;
			// return VR_AGPar_Parried(targ, attacker, h, damage);
			return qc::VR_AGPar_Parried (targ, attacker, h, damage);
		}
		// float strike = VR_AG_BlowOnWeapon(targ, attacker, h, hit_pos);
		strike = qc::VR_AG_BlowOnWeapon (targ, attacker, h, G->hit_pos);
		// if(strike == VR_AG_STRIKE_DISARM)
		if (strike == qk::VR_AG_STRIKE_DISARM)
		{
			// return damage;
			return damage;
		}
		// if(strike == VR_AG_STRIKE_PARRY)
		if (strike == qk::VR_AG_STRIKE_PARRY)
		{
			// return VR_AGPar_Parried(targ, attacker, h, damage);
			return qc::VR_AGPar_Parried (targ, attacker, h, damage);
		}
		// if(strike == VR_AG_STRIKE_BLADE)
		if (strike == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
		{
			// vr_agbc_stopped = TRUE;
			G->vr_agbc_stopped = G->TRUE_;
			// return 0;
			return 0.0f;
		}
		// if(VR_AGPar_PlayerMeets(targ, attacker, h, hit_pos) < 0)
		t0 = qc::VR_AGPar_PlayerMeets (targ, attacker, h, G->hit_pos) < 0.0f;
		if (!QI (t0))
			goto s673335;
		// if(vr_agpar_why == "")
		if (QCPP_SEQ (G->vr_agpar_why, qstr::empty))
		{
			// vr_agpar_why = "missed its weapon";
			G->vr_agpar_why = qstr::missed_its_weapon;
		}
		// VR_AG_Log(sprintf("parry: none: your blow %s", vr_agpar_why));
		qc::VR_AG_Log (game::Str (QI (bi::sprintf (qstr::parry_none_your_blow_s, G->vr_agpar_why).bits ())));
		// return damage;
		return damage;
	}
	// else if((attacker.flags & FL_MONSTER) && inflictor == attacker && VR_Parry_MeleeMonster(attacker))
	t0 = (float)((int)E (attacker)->flags & (int)qk::FL_MONSTER);
	t0 = t0 && (inflictor == attacker);
	if (QI (t0))
	{
		F (OFS_RETURN) = qc::VR_Parry_MeleeMonster (attacker);
	}
	if (t0 && F (OFS_RETURN))
	{
		// vector d = attacker.origin - targ.origin;
		d = E (attacker)->origin - E (targ)->origin;
		// d_z = 0;
		d.z = 0.0f;
		// if(vlen(d) > 160)
		t0 = qbi::vlen (d) > 160.0f;
		if (QI (t0))
		{
			// return damage;
			return damage;
		}
		// if(!VR_AGPar_MonsterMeets(targ, attacker))
		t0 = qc::VR_AGPar_MonsterMeets (targ, attacker);
		if (QI (t0))
			goto s673335;
		// vr_agpar_why = "missed its weapon";
		G->vr_agpar_why = qstr::missed_its_weapon;
		// VR_AG_Log(sprintf("parry: none: %s's blow missed its weapon", attacker.classname));
		qc::VR_AG_Log (
		    game::Str (QI (bi::sprintf (qstr::parry_none_s_s_blow_missed, E (attacker)->classname.bits ()).bits ())));
		// return damage;
		return damage;
	}
	// return damage;
	return damage;
	// if(!VR_AGPar_Able(targ, attacker))
s673335:
	t0 = qc::VR_AGPar_Able (targ, attacker);
	if (!QI (t0))
	{
		// VR_AG_Log(sprintf("parry: none: %s's blow on its weapon, but %s", attacker.classname, vr_agpar_why));
		qc::VR_AG_Log (game::Str (
		    QI (bi::sprintf (qstr::parry_none_s_s_blow_on, E (attacker)->classname.bits (), G->vr_agpar_why).bits ())));
		// return damage;
		return damage;
	}
	// return VR_AGPar_Parried(targ, attacker, h, damage);
	return qc::VR_AGPar_Parried (targ, attacker, h, damage);
}

// vr_armedgrunt_parry.qc:935
float VR_AGPar_HandParries (Ent g_, Ent pl, float h)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGPar_HandParries);
	float t1 = F (77507); // (read before written on a path: the VM's slot)
	float lenient, ternary, t0, t2;
	int b;
	// entity was = self;
	// self = pl;
	{
		const SelfScope selfScope (pl);
		// entity b = VR_Blow(h);
		b = qc::VR_Blow (game::self (), h).ofs ();
		// self = was;
	}
	// float lenient = b.mh_lenient > 0 ? b.mh_lenient : 1;
	if (E (b)->mh_lenient > 0.0f)
	{
		ternary = E (b)->mh_lenient;
	}
	else
	{
		ternary = 1.0f;
	}
	lenient = ternary;
	// if(!b.mh_fresh || b.mh_dt <= 0 || b.mh_thing == VR_MTHING_NONE || b.mh_fast < VR_Melee_MinSpeed() * lenient)
	t0 = !E (b)->mh_fresh;
	if (!QI (t0))
	{
		t1 = E (b)->mh_dt <= 0.0f;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = E (b)->mh_thing == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = E (b)->mh_fast;
		t2 = qc::VR_Melee_MinSpeed () * lenient;
		t1 = t1 < t2;
	}
	if (t0 || t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(cvar_hget(cvarh_vr_agrunt_parry_strikes_only) && !VR_AG_HandStrikes(pl, h))
	t0 = qbi::cvar_hget (G->cvarh_vr_agrunt_parry_strikes_only);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = !qc::VR_AG_HandStrikes (pl, h);
	}
	if (t0 && t1)
	{
		// return FALSE; // (an open hand reaching for its weapon: no blow to parry, VR_AGPar_Frame)
		return 0.0f;
	}
	// if(VR_AGPar_PlayerMeets(g, pl, h, '0 0 0') >= 0 && VR_AGPar_Able(g, pl))
	if (qc::VR_AGPar_PlayerMeets (g_, pl, h, glm::vec3 (0.0f, 0.0f, 0.0f)) >= 0.0f && qc::VR_AGPar_Able (g_, pl))
	{
		// VR_AGPar_Parried(g, pl, h, 0);
		qc::VR_AGPar_Parried (g_, pl, h, 0.0f);
		// vr_agpar_now = FALSE;
		G->vr_agpar_now = G->cVR_OffHand;
		// return TRUE;
		return G->TRUE_;
	}
	// return FALSE;
	return 0.0f;
}

// vr_armedgrunt_parry.qc:960
float VR_AGPar_Marked (Ent g_, Ent pl, float h)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGPar_Marked);
	float t1 = F (87306); // (read before written on a path: the VM's slot)
	int t0;
	// return g.vr_agpar_by == pl && g.vr_agpar_hand == h + 1 && time - g.vr_agpar_last < VR_AGPAR_MARK;
	t0 = QI (E (g_)->vr_agpar_by == pl);
	if (t0)
	{
		t1 = E (g_)->vr_agpar_hand == (h + 1.0f);
	}
	t0 = QI (QF (t0) && t1);
	if (t0)
	{
		t1 = (G->time - E (g_)->vr_agpar_last) < G->VR_BLADE_FROM_CLUB_;
	}
	return QF (t0) && t1;
}

// vr_armedgrunt_parry.qc:968
float VR_AG_StrikeFrame (Ent g_, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_StrikeFrame);
	float parry, h, r;
	int t1 = I (87306); // (read before written on a path: the VM's slot)
	int pl, t0;
	// if(!g.vr_ag_prop || p != g.vr_ag_prop)
	t0 = QI (QCPP_ENOT (E (g_)->vr_ag_prop));
	if (!t0)
	{
		t1 = QI (p != E (g_)->vr_ag_prop);
	}
	if (QF (t0) || QF (t1))
	{
		// return FALSE; // (once a frame: both its weapons are tested)
		return 0.0f;
	}
	// float parry = cvar_hget(cvarh_vr_agrunt_parry);
	parry = qbi::cvar_hget (G->cvarh_vr_agrunt_parry);
	// entity pl = VR_Player();
	pl = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// while(pl)
	for (;;)
	{
		frame.loop ();
		if (!pl)
			break;
		// if(pl.health > 0 && vlen(pl.origin - g.origin) < 160)
		t0 = QI (E (pl)->health > 0.0f);
		if (t0)
		{
			t1 = QI (qbi::vlen (E (pl)->origin - E (g_)->origin) < 160.0f);
		}
		if (QF (t0) && QF (t1))
		{
			// vr_ags_quiet = world; // (a player's blow may move things: the throw scan looks for itself)
			G->vr_ags_quiet = G->world;
			// for(h = 0; h < 2; h++)
			h = 0.0f;
			for (;;)
			{
				frame.loop ();
				if (!(h < 2.0f))
					break;
				// if(VR_AGPar_Marked(g, pl, h) || VR_AG_BladeMarked(g, pl, h))
				t0 = QI (qc::VR_AGPar_Marked (g_, Ent (pl), h));
				t1 = QI (QF (t0) != 0.0f);
				if (!t1)
				{
					F (OFS_RETURN) = qc::VR_AG_BladeMarked (g_, Ent (pl), h);
				}
				if (QF (t0) || F (OFS_RETURN))
				{
					// continue;
					// float r = VR_AG_BlowOnWeapon(g, pl, h, '0 0 0');
				}
				else
				{
					r = qc::VR_AG_BlowOnWeapon (g_, Ent (pl), h, glm::vec3 (0.0f, 0.0f, 0.0f));
					// if(r == VR_AG_STRIKE_DISARM)
					if (r == qk::VR_AG_STRIKE_DISARM)
					{
						// return TRUE;
						return G->TRUE_;
					}
					// if(r == VR_AG_STRIKE_BLADE)
					if (r == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
					{
						// continue; // (stopped on its blade)
						// if(r == VR_AG_STRIKE_PARRY)
					}
					else
					{
						if (r == G->TRUE_)
						{
							// VR_AGPar_Parried(g, pl, h, 0);
							qc::VR_AGPar_Parried (g_, Ent (pl), h, 0.0f);
							// vr_agpar_now = FALSE;
							G->vr_agpar_now = G->cVR_OffHand;
							// else if(!parry || !VR_AGPar_HandParries(g, pl, h))
						}
						else
						{
							t0 = QI (!parry);
							if (!t0)
							{
								t1 = QI (!qc::VR_AGPar_HandParries (g_, Ent (pl), h));
							}
							if (QF (t0) || QF (t1))
							{
								// continue;
								goto s673508;
							}
							// if(!g.vr_ag_prop)
						}
						if (!E (g_)->vr_ag_prop)
						{
							// return TRUE; // (its last strength spent on the parry)
							return G->TRUE_;
						}
						// }
					}
				}
			s673508:
				h = h + 1.0f;
			}
		}
		// pl = VR_NextPlayer(pl);
		pl = bi::find (Ent (pl), fld::classname, qstr::player).ofs ();
	}
	// }
	// return FALSE;
	return 0.0f;
}

// vr_armedgrunt_parry.qc:1026
void VR_AGPar_Frame (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGPar_Frame);
	float t0;
	// if(!agparry(g))
	t0 = bi::agparry (g_);
	if (!QI (t0))
	{
		// VR_AGPar_FrameQC(g);
		qc::VR_AGPar_FrameQC (g_);
	}
	// };
}

// vr_armedgrunt_parry.qc:1035
void VR_AGPar_FrameQC (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGPar_FrameQC);
	float t1 = F (77582); // (read before written on a path: the VM's slot)
	float t3 = F (77593); // (read before written on a path: the VM's slot)
	float mu, guard, react, byHand, bestD, h, sp, ternary_77528, need, dNow, dWay, near__77535, dm, gh, ternary_77545,
	    cat, chance, ternary_77557, rt, ternary_77559, ternary_77560, up, ternary_77569, ternary_77570, ternary_77571,
	    t0, t2;
	int near_, by, pl, ternary_77536, m, gp, ternary_77561;
	glm::vec3 chest, at, hp, tip, ternary, hv, ahead, tm, ghp, gtip, ternary_77552, tl, ternary_77565, v0, v3, v4, v6, v7;
	// if(!VR_AGPar_Guards(g))
	t0 = qc::VR_AGPar_Guards (g_);
	if (!QI (t0))
	{
		// g.vr_agpar_w = 0;
		g_.set (&qfields::vr_agpar_w, 0.0f);
		// g.vr_agpar_since = 0;
		g_.set (&qfields::vr_agpar_since, 0.0f);
		// return;
		return;
	}
	// float mu = VRMetersToUnits();
	mu = qc::VRMetersToUnits ();
	// float guard = VR_AGG_Frame(g); // (its guard: the preventive and wind-up parries, vr_armedgrunt_guard.qc)
	guard = qc::VR_AGG_Frame (game::self (), g_);
	// if(guard != VR_AGG_RAISED && g.vr_agpar_w == 0 && time - g.vr_agpar_seen >= 0.35 && time - vr_melee_begun_last >= 1.5)
	t0 = guard != G->VR_ATT_DAGGER_;
	if (QI (t0))
	{
		t1 = E (g_)->vr_agpar_w == 0.0f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = (G->time - E (g_)->vr_agpar_seen) >= 0.349999994f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = (G->time - G->vr_melee_begun_last) >= 1.5f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		// entity near = VR_Player();
		near_ = bi::find (G->world, fld::classname, qstr::player).ofs ();
		// while(near && !(near.health > 0 && vlen(near.origin - g.origin) < 160))
		for (;;)
		{
			frame.loop ();
			if (near_)
			{
				t0 = E (near_)->health > 0.0f;
				if (QI (t0))
				{
					t1 = qbi::vlen (E (near_)->origin - E (g_)->origin) < 160.0f;
				}
				t0 = !(t0 && t1);
			}
			t0 = QF (near_) && t0;
			if (!QI (t0))
				break;
			// near = VR_NextPlayer(near);
			near_ = bi::find (Ent (near_), fld::classname, qstr::player).ofs ();
		}
		// }
		// if(!near)
		if (!near_)
		{
			// g.vr_agpar_since = 0;
			g_.set (&qfields::vr_agpar_since, 0.0f);
			// return;
			return;
		}
		// float react = cvar_hget(cvarh_vr_agrunt_react_parry);
	}
	react = qbi::cvar_hget (G->cvarh_vr_agrunt_react_parry);
	// VR_AGP_Body(g);
	qc::VR_AGP_Body (g_);
	// vector chest = g.origin + VR_AGP_ToWorld(VR_AGPar_Chest(g));
	v0 = E (g_)->origin;
	chest = v0 + qc::VR_AGP_ToWorld (qc::VR_AGPar_Chest (g_));
	// entity by = world;
	by = G->world.ofs ();
	// vector at = '0 0 0';
	at = glm::vec3 (0.0f, 0.0f, 0.0f);
	// float byHand = -1;
	byHand = -1.0f;
	// float bestD = 100000;
	bestD = 100000.0f;
	// entity pl = VR_Player();
	pl = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// while(pl)
	for (;;)
	{
		frame.loop ();
		if (!pl)
			break;
		// if(pl.health > 0 && vlen(pl.origin - g.origin) < 160)
		t0 = E (pl)->health > 0.0f;
		if (QI (t0))
		{
			t1 = qbi::vlen (E (pl)->origin - E (g_)->origin) < 160.0f;
		}
		if (t0 && t1)
		{
			// for(h = 0; h < 2; h++)
			h = 0.0f;
			for (;;)
			{
				frame.loop ();
				if (!(h < 2.0f))
					break;
				// if(VR_Melee_Thing(pl, h) == VR_MTHING_NONE)
				F (OFS_RETURN) = qc::VR_Melee_Thing (Ent (pl), h);
				if (F (OFS_RETURN) == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
				{
					// continue;
					// vector hp = VRGetEntHandPos(pl, h);
				}
				else
				{
					hp = (E (pl)->handpos * float (h != G->cVR_OffHand)) +
					     (E (pl)->offhandpos * float (h == G->cVR_OffHand));
					// vector tip = VR_HAND_FIELD(pl, h, muzzlepos, offmuzzlepos);
					if (h == qk::VR_HAND_FIELD)
					{
						ternary = E (pl)->muzzlepos;
					}
					else
					{
						ternary = E (pl)->offmuzzlepos;
					}
					tip = ternary;
					// if(VRIsHandEmpty(pl, h) || vlen(tip - hp) > 48)
					t1 = qc::VRIsHandEmpty (Ent (pl), h);
					t2 = t1 != 0.0f;
					if (!QI (t2))
					{
						t2 = qbi::vlen (tip - hp) > 48.0f;
					}
					if (t1 || t2)
					{
						// tip = hp;
						tip = hp;
					}
					// if(cvar_hget(cvarh_vr_agrunt_parry_strikes_only) && !VR_AG_HandStrikes(pl, h))
					t1 = qbi::cvar_hget (G->cvarh_vr_agrunt_parry_strikes_only);
					t2 = t1 != 0.0f;
					if (QI (t2))
					{
						t2 = !qc::VR_AG_HandStrikes (Ent (pl), h);
					}
					t1 = t1 && t2;
					if (QI (t1))
					{
						// continue;
						// vector hv = VRGetEntHandVelU(pl, h); // (its way)
					}
					else
					{
						hv = qc::VRGetEntHandVelU (Ent (pl), h);
						// float sp = cvar_hget(cvarh_vr_agrunt_parry_strikes_only) ? VR_AG_SwingSpeed(pl, h) : vlen(hv) / mu;
						t1 = qbi::cvar_hget (G->cvarh_vr_agrunt_parry_strikes_only) != 0.0f;
						if (QI (t1))
						{
							t1 = qc::VR_AG_SwingSpeed (Ent (pl), h);
							ternary_77528 = t1;
						}
						else
						{
							ternary_77528 = qbi::vlen (hv) / mu;
						}
						sp = ternary_77528;
						// float need = VR_AGPAR_SWING;
						need = qk::VR_AGPAR_SWING;
						// if(VRIsHandEmpty(pl, h) && cvar_hget(cvarh_vr_agrunt_parry_strikes_only))
						t1 = qc::VRIsHandEmpty (Ent (pl), h);
						if (t1 != 0.0f)
						{
							F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_agrunt_parry_strikes_only);
						}
						if (t1 && F (OFS_RETURN))
						{
							// need = VR_Melee_MinSpeed(); // (a punch: the melee's least blow)
							need = qc::VR_Melee_MinSpeed ();
						}
						// vector ahead = tip + hv * 0.25;
						ahead = tip + (hv * 0.25f);
						// float dNow = vlen(tip - chest);
						dNow = qbi::vlen (tip - chest);
						// float dWay = VR_AG_SegDist(tip, ahead, chest, chest);
						dWay = qc::VR_AG_SegDist (tip, ahead, chest, chest);
						// float near = cvar_hget(cvarh_vr_agrunt_parry_strikes_only) ? (sp >= need && dNow < 30) : dNow < 30;
						t1 = qbi::cvar_hget (G->cvarh_vr_agrunt_parry_strikes_only) != 0.0f;
						if (QI (t1))
						{
							ternary_77536 = QI ((sp >= need) && (dNow < 30.0f));
						}
						else
						{
							ternary_77536 = QI (dNow < 30.0f);
						}
						near__77535 = QF (ternary_77536);
						// if(near || (sp >= need && dWay < 40 && (chest - tip) * hv > 0))
						t1 = near__77535 != 0.0f;
						if (!QI (t1))
						{
							t2 = dWay < 40.0f;
							t1 = (sp >= need) && t2;
							if (QI (t1))
							{
								t2 = qdot (chest - tip, hv) > 0.0f;
							}
							t1 = t1 && t2;
						}
						t1 = near__77535 || t1;
						if (QI (t1))
						{
							// if(dNow < bestD)
							t1 = dNow < bestD;
							if (QI (t1))
							{
								// bestD = dNow;
								bestD = dNow;
								// by = pl;
								by = pl;
								// byHand = h;
								byHand = h;
								// at = (hp + tip) * 0.5;
								at = (hp + tip) * 0.5f;
							}
							// }
						}
					}
				}
				h = h + 1.0f;
			}
		}
		// pl = VR_NextPlayer(pl);
		pl = bi::find (Ent (pl), fld::classname, qstr::player).ofs ();
	}
	// }
	// entity m = time - vr_melee_begun_last < 1.5 ? findradius(g.origin, 170) : world;
	RadiusList inRange = (G->time - G->vr_melee_begun_last) < 1.5f ? RadiusList (E (g_)->origin, 170.0f)
	                                                               : RadiusList::none ();
	m = inRange.next ();
	// while(m)
	for (;;)
	{
		frame.loop ();
		if (!m)
			break;
		// if((m.flags & FL_MONSTER) && m != g && m.health > 0 && m.enemy == g && m.vr_melee_begun > 0 &&
		t1 = (float)((int)E (m)->flags & (int)G->FL_MONSTER_);
		t2 = m != g_.ofs ();
		t1 = t1 && t2;
		if (QI (t1))
		{
			t2 = E (m)->health > 0.0f;
		}
		t1 = t1 && t2;
		if (QI (t1))
		{
			t2 = E (m)->enemy == g_;
		}
		t1 = t1 && t2;
		if (QI (t1))
		{
			t2 = E (m)->vr_melee_begun > 0.0f;
		}
		t1 = t1 && t2;
		if (QI (t1))
		{
			// time - m.vr_melee_begun < 1.5 && VR_Parry_MeleeMonster(m))
			t2 = (G->time - E (m)->vr_melee_begun) < 1.5f;
		}
		t1 = t1 && t2;
		if (QI (t1))
		{
			F (OFS_RETURN) = qc::VR_Parry_MeleeMonster (Ent (m));
		}
		if (t1 && F (OFS_RETURN))
		{
			// float dm = vlen(m.origin - g.origin);
			dm = qbi::vlen (E (m)->origin - E (g_)->origin);
			// if(dm < bestD)
			if (dm < bestD)
			{
				// bestD = dm;
				bestD = dm;
				// by = m;
				by = m;
				// byHand = -1;
				byHand = -1.0f;
				// if(m.vr_ag && m.vr_ag_prop)
				t1 = E (m)->vr_ag;
				if (t1 && E (m)->vr_ag_prop.bits ())
				{
					// VR_AG_WeaponLine(m.vr_ag_prop);
					qc::VR_AG_WeaponLine (E (m)->vr_ag_prop);
					// at = (vr_ag_wa + vr_ag_wb) * 0.5;
					at = (G->vr_ag_wa + G->vr_ag_wb) * 0.5f;
					// else
					// vector tm = chest - m.origin;
				}
				else
				{
					tm = chest - E (m)->origin;
					// tm_z = 0;
					tm.z = 0.0f;
					// at = m.origin + normalize(tm) * max(8, m.maxs_x) + '0 0 1' * (m.mins_z + (m.maxs_z - m.mins_z) * 0.6);
					v3 = E (m)->origin;
					QSETV (OFS_RETURN, qbi::normalize (tm));
					v4 = QV (OFS_RETURN);
					v4 = v4 * qbi::max_ (8.0f, E (m)->maxs.x);
					v3 = v3 + v4;
					t3 = E (m)->mins.z;
					at = v3 + (glm::vec3 (0.0f, 0.0f, 1.0f) * (E (m)->mins.z + ((E (m)->maxs.z - t3) * 0.600000024f)));
					// m = m.chain;
				}
			}
		}
		m = inRange.next ();
	}
	// }
	// if(guard == 2 && g.vr_agg_pl && !(by && VR_AGPar_Able(g, by)))
	t2 = E (g_)->vr_agg_pl.bits ();
	t1 = (guard == 2.0f) && t2;
	if (QI (t1))
	{
		if (by)
		{
			F (OFS_RETURN) = qc::VR_AGPar_Able (g_, Ent (by));
		}
		t2 = !(QF (by) && F (OFS_RETURN));
	}
	if (t1 && t2)
	{
		// entity gp = g.vr_agg_pl;
		gp = E (g_)->vr_agg_pl.ofs ();
		// float gh = g.vr_agg_hand ? g.vr_agg_hand - 1 : cVR_MainHand;
		if (E (g_)->vr_agg_hand != 0.0f)
		{
			ternary_77545 = E (g_)->vr_agg_hand - 1.0f;
		}
		else
		{
			ternary_77545 = G->TRUE_;
		}
		gh = ternary_77545;
		// vector ghp = VRGetEntHandPos(gp, gh);
		ghp = (E (gp)->handpos * float (gh != G->cVR_OffHand)) + (E (gp)->offhandpos * float (gh == G->cVR_OffHand));
		// vector gtip = VR_HAND_FIELD(gp, gh, muzzlepos, offmuzzlepos);
		if (gh == qk::VR_HAND_FIELD)
		{
			ternary_77552 = E (gp)->muzzlepos;
		}
		else
		{
			ternary_77552 = E (gp)->offmuzzlepos;
		}
		gtip = ternary_77552;
		// if(VRIsHandEmpty(gp, gh) || vlen(gtip - ghp) > 48)
		t2 = qc::VRIsHandEmpty (Ent (gp), gh);
		t3 = t2 != 0.0f;
		if (!QI (t3))
		{
			t3 = qbi::vlen (gtip - ghp) > 48.0f;
		}
		t2 = t2 || t3;
		if (QI (t2))
		{
			// gtip = ghp;
			gtip = ghp;
		}
		// by = gp;
		by = gp;
		// at = (ghp + gtip) * 0.5;
		at = (ghp + gtip) * 0.5f;
	}
	// if(by && (react || guard == 2) && VR_AGPar_Able(g, by))
	if (by)
	{
		t2 = react || (guard == 2.0f);
	}
	t2 = QF (by) && t2;
	if (QI (t2))
	{
		F (OFS_RETURN) = qc::VR_AGPar_Able (g_, Ent (by));
	}
	if (t2 && F (OFS_RETURN))
	{
		// if(guard == 2)
		if (guard == 2.0f)
		{
			// g.vr_agpar_since = g.vr_agg_from;
			g_.set (&qfields::vr_agpar_since, E (g_)->vr_agg_from);
			// g.vr_agpar_ready = g.vr_agg_from;
			t3 = QF (QCPP_ADDRESS (g_, fld::vr_agpar_ready, 673884));
			QCPP_STOREP (QI (t3), QI (E (g_)->vr_agg_from));
			// else if(!g.vr_agpar_since || time - g.vr_agpar_seen > 0.35)
		}
		else
		{
			t2 = !E (g_)->vr_agpar_since;
			if (!QI (t2))
			{
				t3 = (G->time - E (g_)->vr_agpar_seen) > 0.349999994f;
			}
			if (t2 || t3)
			{
				// g.vr_agpar_since = time;
				g_.set (&qfields::vr_agpar_since, G->time);
				// float cat = 0;
				cat = 0.0f;
				// if(byHand >= 0)
				if (byHand >= 0.0f)
				{
					// cat = VR_AGG_Cat(by, byHand);
					cat = qc::VR_AGG_Cat (Ent (by), byHand);
				}
				// float chance = VR_AGG_Odds(min(1, max(0, cvar_hget(cvarh_vr_agrunt_parry_chance)) * VR_AGPar_SkillChance()),
				t2 = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_parry_chance));
				t2 = t2 * qc::VR_AGPar_SkillChance ();
				F (OFS_RETURN) = qbi::min_ (1.0f, t2);
				// byHand >= 0 ? VR_AGG_Mult(cat, 0) : 1);
				t3 = F (OFS_RETURN);
				if (byHand >= 0.0f)
				{
					t2 = qc::VR_AGG_Mult (cat, 0.0f);
					ternary_77557 = t2;
				}
				else
				{
					ternary_77557 = 1.0f;
				}
				chance = qc::VR_AGG_Odds (t3, ternary_77557);
				// float rt = max(0, cvar_hget(cvarh_vr_agrunt_parry_react)) + random() * max(0, cvar_hget(cvarh_vr_agrunt_parry_react_rand));
				t2 = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_parry_react));
				F (OFS_RETURN) = qbi::random ();
				t3 = F (OFS_RETURN);
				t3 = t3 * qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_parry_react_rand));
				rt = t2 + t3;
				// rt = rt * VR_AGPar_SkillReact() * (byHand >= 0 ? VR_AGG_Mult(cat, 1) : 1);
				t2 = rt * qc::VR_AGPar_SkillReact ();
				t3 = byHand >= 0.0f;
				if (QI (t3))
				{
					t3 = qc::VR_AGG_Mult (cat, 1.0f);
					ternary_77559 = t3;
				}
				else
				{
					ternary_77559 = 1.0f;
				}
				rt = t2 * ternary_77559;
				// g.vr_agpar_ready = random() < chance ? time + rt : -1;
				t2 = qbi::random () < chance;
				if (QI (t2))
				{
					ternary_77560 = G->time + rt;
				}
				else
				{
					ternary_77560 = -1.0f;
				}
				g_.set (&qfields::vr_agpar_ready, ternary_77560);
				// g.vr_agpar_ready > 0 ? sprintf("raised in %.2f s", rt) : "caught out"));
				if (E (g_)->vr_agpar_ready > 0.0f)
				{
					t2 = bi::sprintf (qstr::raised_in_2f_s, rt).bits ();
					ternary_77561 = QI (t2);
				}
				else
				{
					ternary_77561 = qstr::caught_out.id ();
				}
				qc::VR_AG_Log (game::Str (
				    QI (bi::sprintf (qstr::parry_s_s_blow_coming_s, E (by)->classname.bits (), ternary_77561).bits ())));
			}
			// g.vr_agpar_seen = time;
		}
		g_.set (&qfields::vr_agpar_seen, G->time);
		// g.vr_agpar_tby = by;
		g_.set (&qfields::vr_agpar_tby, Ent (by));
		// vector tl = VR_AGP_ToLocal(at - g.origin);
		tl = qc::VR_AGP_ToLocal (at - E (g_)->origin);
		// Damp small tracking corrections, retaining full response to a swing.
		if (E (g_)->vr_agpar_w > 0.00999999978f)
		{
			v6 = E (g_)->vr_agpar_t;
			v7 = tl - E (g_)->vr_agpar_t;
			const float rate = 6.f + 8.f * qc::VR_Smooth (glm::dot (v7, v7) / 36.f);
			v7 = v7 * qbi::min_ (1.f, G->frametime * rate);
			ternary_77565 = v6 + v7;
		}
		else
		{
			ternary_77565 = tl;
		}
		g_.set (&qfields::vr_agpar_t, ternary_77565);
	}
	// float up = g.vr_agpar_ready > 0 && time >= g.vr_agpar_ready && time - g.vr_agpar_seen < 0.35 &&
	t2 = E (g_)->vr_agpar_ready > 0.0f;
	if (QI (t2))
	{
		t3 = G->time >= E (g_)->vr_agpar_ready;
	}
	t2 = t2 && t3;
	if (QI (t2))
	{
		t3 = (G->time - E (g_)->vr_agpar_seen) < 0.349999994f;
	}
	t2 = t2 && t3;
	if (QI (t2))
	{
		// VR_AGPar_Able(g, g.vr_agpar_tby);
		F (OFS_RETURN) = qc::VR_AGPar_Able (g_, E (g_)->vr_agpar_tby);
	}
	up = t2 && F (OFS_RETURN);
	// if(!up && time - g.vr_agpar_seen >= 0.35)
	t2 = !up;
	if (QI (t2))
	{
		t3 = (G->time - E (g_)->vr_agpar_seen) >= 0.349999994f;
	}
	if (t2 && t3)
	{
		// g.vr_agpar_since = 0;
		g_.set (&qfields::vr_agpar_since, 0.0f);
	}
	// g.vr_agpar_w = VR_AGP_Ease(g.vr_agpar_w, up ? 1 : 0, up ? 9 : VR_AG_Striking(g) ? VR_AGPAR_OWN_DROP : 3);
	if (up != 0.0f)
	{
		ternary_77569 = 1.0f;
	}
	else
	{
		ternary_77569 = 0.0f;
	}
	if (up != 0.0f)
	{
		ternary_77570 = 9.0f;
	}
	else
	{
		t2 = qc::VR_AG_Striking (g_) != 0.0f;
		if (QI (t2))
		{
			ternary_77571 = G->FL_CLIENT_;
		}
		else
		{
			ternary_77571 = 3.0f;
		}
		ternary_77570 = ternary_77571;
	}
	F (OFS_RETURN) = qc::VR_AGP_Ease (E (g_)->vr_agpar_w, ternary_77569, ternary_77570);
	g_.set (&qfields::vr_agpar_w, F (OFS_RETURN));
	// };
}

// vr_armedgrunt_parry.qc:1203
void VR_AGPar_Pose (Ent g_, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGPar_Pose);
	float w, high, cls_, len, t0, t7;
	glm::vec3 chest, d, mid, up, ternary, across, ternary_77520, a, grip, edge, ternary_77536, ternary_77539, v0;
	// float w = g.vr_agpar_w;
	w = E (g_)->vr_agpar_w;
	// if(w <= 0 || !p || p != g.vr_ag_prop)
	t7 = QCPP_ENOT (p);
	if (((w <= 0.0f) || t7) || p != E (g_)->vr_ag_prop)
	{
		// return;
		return;
	}
	// vector chest = VR_AGPar_Chest(g);
	chest = qc::VR_AGPar_Chest (g_);
	// vector d = g.vr_agpar_t - chest;
	d = E (g_)->vr_agpar_t - chest;
	// if(vlen(d) < 1)
	t0 = qbi::vlen (d) < 1.0f;
	if (QI (t0))
	{
		// d = '1 0 0';
		d = glm::vec3 (1.0f, 0.0f, 0.0f);
	}
	// d = normalize(d);
	d = qbi::normalize (d);
	// d_x = max(d_x, 0.35); // (in front of it)
	d.x = qbi::max_ (d.x, 0.349999994f);
	// d = normalize(d);
	d = qbi::normalize (d);
	// vector mid = chest + d * 17;
	mid = chest + (d * 17.0f);
	// mid_x = max(mid_x, chest_x + 6);
	mid.x = qbi::max_ (mid.x, chest.x + 6.0f);
	// mid_z = min(chest_z + 16, max(chest_z - 16, mid_z));
	t0 = chest.z + 16.0f;
	mid.z = qbi::min_ (t0, qbi::max_ (chest.z - 16.0f, mid.z));
	// vector up = '0 0 1' - d * d_z;
	up = glm::vec3 (0.0f, 0.0f, 1.0f) - (d * d.z);
	// up = vlen(up) > 0.01 ? normalize(up) : '0 0 1';
	t0 = qbi::vlen (up) > 0.00999999978f;
	if (QI (t0))
	{
		v0 = qbi::normalize (up);
		ternary = v0;
	}
	else
	{
		ternary = glm::vec3 (0.0f, 0.0f, 1.0f);
	}
	up = ternary;
	// vector across = VR_Cross('0 0 1', d); // (to its left)
	across = qc::VR_Cross (glm::vec3 (0.0f, 0.0f, 1.0f), d);
	// across = vlen(across) > 0.01 ? normalize(across) : '0 1 0';
	t0 = qbi::vlen (across) > 0.00999999978f;
	if (QI (t0))
	{
		v0 = qbi::normalize (across);
		ternary_77520 = v0;
	}
	else
	{
		ternary_77520 = glm::vec3 (0.0f, 1.0f, 0.0f);
	}
	across = ternary_77520;
	// float high = VR_Smooth((d_z - 0.15) / 0.45);
	high = qc::VR_Smooth ((d.z - 0.150000006f) / 0.449999988f);
	// vector a = normalize(up * (1 - high) + across * (high + 0.3 * (1 - high)));
	v0 = up * (1.0f - high);
	a = qbi::normalize (v0 + (across * (high + (0.300000012f * (1.0f - high)))));
	// float cls = VR_AG_Class(p.weapon);
	cls_ = qc::VR_AG_Class (E (p)->weapon);
	// if(cls != VR_AG_CLASS_MELEE && cls != VR_AG_CLASS_FISTS)
	if ((cls_ != 1.0f) && (cls_ != 0.0f))
	{
		// a = normalize(across + '0 0 0.27' * (1 - high));
		a = qbi::normalize (across + (glm::vec3 (0.0f, 0.0f, 0.270000011f) * (1.0f - high)));
		// mid = chest + d * 12;
		mid = chest + (d * 12.0f);
		// mid_x = max(mid_x, chest_x + 8);
		mid.x = qbi::max_ (mid.x, chest.x + 8.0f);
		// Use the same continuous high-guard blend as the barrel. Switching
		// limits at halfway popped the hands roughly ten units in one tick.
		t0 = chest.z - 5.f + 19.f * high;
		mid.z = qbi::min_ (t0, qbi::max_ (chest.z - 12.0f, mid.z));
	}
	// float len = min(40, max(8, vlen(weaponmuzzle(p) - p.origin)));
	QSETV (OFS_RETURN, qc::weaponmuzzle (p));
	F (OFS_RETURN) = qbi::vlen (QV (OFS_RETURN) - E (p)->origin);
	len = qbi::min_ (40.0f, qbi::max_ (8.0f, F (OFS_RETURN)));
	// vector grip = mid - a * (len * 0.5 - 4);
	grip = mid - (a * ((len * 0.5f) - 4.0f));
	// vector edge = d - a * (d * a);
	edge = d - (a * qdot (d, a));
	// edge = vlen(edge) > 0.01 ? normalize(edge) : '1 0 0';
	t0 = qbi::vlen (edge) > 0.00999999978f;
	if (QI (t0))
	{
		v0 = qbi::normalize (edge);
		ternary_77536 = v0;
	}
	else
	{
		ternary_77536 = glm::vec3 (1.0f, 0.0f, 0.0f);
	}
	edge = ternary_77536;
	// VR_AGP_Body(g);
	qc::VR_AGP_Body (g_);
	// vr_agp_v = vr_agp_v * (1 - w) + grip * w;
	G->vr_agp_v = (G->vr_agp_v * (1.0f - w)) + (grip * w);
	// vr_agp_wr = vr_agp_wr * (1 - w);
	G->vr_agp_wr = G->vr_agp_wr * (1.0f - w);
	// vr_agp_fw = VR_AGP_Nlerp(vr_agp_fw, VR_AGP_ToWorld(a), w);
	QSETV (OFS_RETURN, qc::VR_AGP_ToWorld (a));
	G->vr_agp_fw = qc::VR_AGP_Nlerp (G->vr_agp_fw, QV (OFS_RETURN), w);
	// vr_agp_up = VR_AGP_Nlerp(vr_agp_up, VR_AGP_ToWorld(edge), w);
	QSETV (OFS_RETURN, qc::VR_AGP_ToWorld (edge));
	G->vr_agp_up = qc::VR_AGP_Nlerp (G->vr_agp_up, QV (OFS_RETURN), w);
	// vr_agp_up = vr_agp_up - vr_agp_fw * (vr_agp_up * vr_agp_fw);
	G->vr_agp_up = G->vr_agp_up - (G->vr_agp_fw * qdot (G->vr_agp_up, G->vr_agp_fw));
	// vr_agp_up = vlen(vr_agp_up) > 0.01 ? normalize(vr_agp_up) : '0 0 1';
	t0 = qbi::vlen (G->vr_agp_up) > 0.00999999978f;
	if (QI (t0))
	{
		v0 = qbi::normalize (G->vr_agp_up);
		ternary_77539 = v0;
	}
	else
	{
		ternary_77539 = glm::vec3 (0.0f, 0.0f, 1.0f);
	}
	G->vr_agp_up = ternary_77539;
	// vr_agp_wo = vr_agp_wo * (1 - w);
	G->vr_agp_wo = G->vr_agp_wo * (1.0f - w);
	// vr_agpar_mid = mid; // (VR_AGPar_Meet: the weapon put there after the pose's last word)
	G->vr_agpar_mid = mid;
	// vr_agpar_mw = w;
	G->vr_agpar_mw = w;
	// };
}

// vr_armedgrunt_parry.qc:1262
glm::vec3 VR_AGPar_Meet (Ent g_, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGPar_Meet);
	float w, t0;
	glm::vec3 wa, wb, err, ax;
	// float w = vr_agpar_mw;
	w = G->vr_agpar_mw;
	// vr_agpar_mw = 0;
	G->vr_agpar_mw = 0.0f;
	// if(w <= 0 || !p)
	if ((w <= 0.0f) || QCPP_ENOT (p))
	{
		// return '0 0 0';
		return glm::vec3 (0.0f, 0.0f, 0.0f);
	}
	// VR_AG_WeaponLine(p); // (its line as the game has it: as placed and turned this frame)
	qc::VR_AG_WeaponLine (p);
	// VR_AGP_Body(g);
	qc::VR_AGP_Body (g_);
	// vector wa = VR_AGP_ToLocal(vr_ag_wa - g.origin);
	wa = qc::VR_AGP_ToLocal (G->vr_ag_wa - E (g_)->origin);
	// vector wb = VR_AGP_ToLocal(vr_ag_wb - g.origin);
	wb = qc::VR_AGP_ToLocal (G->vr_ag_wb - E (g_)->origin);
	// vector err = vr_agpar_mid - (wa + wb) * 0.5;
	err = G->vr_agpar_mid - ((wa + wb) * 0.5f);
	// vector ax = wb - wa;
	ax = wb - wa;
	// if(vlen(ax) > 0.01)
	t0 = qbi::vlen (ax) > 0.00999999978f;
	if (QI (t0))
	{
		// ax = normalize(ax);
		ax = qbi::normalize (ax);
		// err = err - ax * (err * ax);
		err = err - (ax * qdot (err, ax));
	}
	// if(vlen(err) > VR_AGPAR_AIM_MAX)
	if (qbi::vlen (err) > G->QVR_VRBITS0_MAINHAND_PREVGRABBING_)
	{
		// err = normalize(err) * VR_AGPAR_AIM_MAX;
		err = qbi::normalize (err) * G->QVR_VRBITS0_MAINHAND_PREVGRABBING_;
	}
	// return err * w;
	return err * w;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_AGPar_Chest ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_AGPar_Chest (Ent (I (OFS_PARM0)));
	QSETV (OFS_RETURN, r);
}
void VR_AGPar_SkillChance ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGPar_SkillChance ();
}
void VR_AGPar_SkillReact ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGPar_SkillReact ();
}
void VR_AGPar_Guards ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGPar_Guards (Ent (I (OFS_PARM0)));
}
void VR_AGPar_Able ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGPar_Able (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
}
void VR_AGPar_SweepMeets ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGPar_SweepMeets (QV (OFS_PARM0),
	                                          QV (OFS_PARM1),
	                                          QV (OFS_PARM2),
	                                          QV (OFS_PARM3),
	                                          QV (OFS_PARM4),
	                                          QV (OFS_PARM5),
	                                          F (OFS_PARM6));
}
void VR_AGPar_SweepHeld ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGPar_SweepHeld (Ent (I (OFS_PARM0)),
	                                         QV (OFS_PARM1),
	                                         QV (OFS_PARM2),
	                                         QV (OFS_PARM3),
	                                         QV (OFS_PARM4),
	                                         F (OFS_PARM5));
}
void VR_AGPar_SweepAt ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGPar_SweepAt (QV (OFS_PARM0), QV (OFS_PARM1), QV (OFS_PARM2), QV (OFS_PARM3), QV (OFS_PARM4));
}
void VR_AGPar_PlayerMeets ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGPar_PlayerMeets (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2), QV (OFS_PARM3));
}
void VR_AGPar_MonsterMeets ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGPar_MonsterMeets (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
}
void VR_AGPar_Parried ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGPar_Parried (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2), F (OFS_PARM3));
}
void VR_AG_StrikeGap ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_StrikeGap (QV (OFS_PARM0), QV (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3));
}
void VR_AG_BoxAdd ()
{
	float* const qg = qcvm->globals;
	qc::VR_AG_BoxAdd (QV (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_AG_StrikeMeets ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_StrikeMeets (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), Ent (I (OFS_PARM2)), F (OFS_PARM3));
}
void VR_AG_HandLineDist ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_HandLineDist (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), QV (OFS_PARM2));
}
void VR_AG_BlowGap ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_BlowGap (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), QV (OFS_PARM2));
}
void VR_AG_BladeMarked ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_BladeMarked (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
}
void VR_AG_BladeContact ()
{
	float* const qg = qcvm->globals;
	qc::VR_AG_BladeContact (Ent (I (OFS_PARM0)),
	                        Ent (I (OFS_PARM1)),
	                        Ent (I (OFS_PARM2)),
	                        F (OFS_PARM3),
	                        QV (OFS_PARM4),
	                        F (OFS_PARM5),
	                        F (OFS_PARM6));
	QCPP_DONEG ();
}
void VR_AG_BladeMet ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_BladeMet (Ent (I (OFS_PARM0)),
	                                     Ent (I (OFS_PARM1)),
	                                     Ent (I (OFS_PARM2)),
	                                     F (OFS_PARM3),
	                                     QV (OFS_PARM4),
	                                     F (OFS_PARM5));
}
void VR_AG_BlowOnWeapon ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_BlowOnWeapon (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2), QV (OFS_PARM3));
}
void VR_AG_ThrowOnWeapon ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_ThrowOnWeapon (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), Ent (I (OFS_PARM2)));
}
void VR_AGPar_Blow ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGPar_Blow (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), Ent (I (OFS_PARM2)), F (OFS_PARM3));
}
void VR_AGPar_HandParries ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGPar_HandParries (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
}
void VR_AGPar_Marked ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGPar_Marked (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
}
void VR_AG_StrikeFrame ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_StrikeFrame (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
}
void VR_AGPar_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGPar_Frame (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_AGPar_FrameQC ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGPar_FrameQC (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_AGPar_Pose ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGPar_Pose (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_AGPar_Meet ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_AGPar_Meet (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
	QSETV (OFS_RETURN, r);
}
} // namespace qct

namespace qvr::flatkick
{
bool gameWeaponLine (int gruntOfs, glm::vec3& a, glm::vec3& b)
{
	QCPP_VM ();
	if (gruntOfs <= 0 || !E (gruntOfs)->vr_ag_prop)
	{
		return false;
	}
	qc::VR_AG_WeaponLine (E (gruntOfs)->vr_ag_prop);
	a = G->vr_ag_wa;
	b = G->vr_ag_wb;
	return true;
}

float gameWeaponGap (int gruntOfs, const glm::vec3& a, const glm::vec3& b)
{
	QCPP_VM ();
	if (gruntOfs <= 0 || !E (gruntOfs)->vr_ag_prop)
	{
		return 999.0f;
	}
	return qc::VR_AGS_HullGap (Ent (gruntOfs), E (gruntOfs)->vr_ag_prop, 1.0f, a, b, 0.0f);
}
} // namespace qvr::flatkick
