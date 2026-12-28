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
#include "vr/vr_agpose_shared.h"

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
	return qc::VR_AM_Fit (g_, qk::VR_AGPAR_CHEST);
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
	return E (g_)->vr_ag && E (g_)->vr_ag_prop.bits () && qbi::cvar_hget (G->cvarh_vr_agrunt_parry);
}

// vr_armedgrunt_parry.qc:55
float VR_AGPar_Able (Ent g_, Ent by)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGPar_Able);
	G->vr_agpar_why = qstr::empty;
	if ((!qc::VR_AGPar_Guards (g_) || E (g_)->health <= 0.0f || E (g_)->vr_ag_tug_pl.bits ()) || E (g_)->vr_ag_took_at > 0.0f)
	{
		G->vr_agpar_why = qstr::no_weapon_in_hand;
		return 0.0f;
	}
	float t0 = E (g_)->vr_knockdown || E (g_)->vr_kd_stagger;
	if (!QI (t0))
	{
		bi::isragdoll (g_);
	}
	if ((t0 || F (OFS_RETURN)) || E (g_)->vr_parry_stagger_until > G->time)
	{
		G->vr_agpar_why = qstr::staggered_or_down;
		return 0.0f;
	}
	if (E (g_)->pain_finished > G->time)
	{
		G->vr_agpar_why = qstr::in_pain;
		return 0.0f;
	}
	if (qc::VR_AG_Striking (g_) != 0.0f)
	{
		G->vr_agpar_why = qstr::swinging_itself;
		return 0.0f;
	}
	// (VR_AGG_RECOVERING: vr_armedgrunt_guard.qc)
	if (E (g_)->vr_agg_state == 3.0f)
	{
		G->vr_agpar_why = qstr::its_guard_dropped_recovering;
		return 0.0f;
	}
	if (E (g_)->enemy != by && E (by)->enemy != g_)
	{
		G->vr_agpar_why = qstr::unaware_of_it;
		return 0.0f;
	}
	glm::vec3 d = E (by)->origin - E (g_)->origin;
	d.z = 0.0f;
	if (qbi::vlen (d) > 1.0f)
	{
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (g_)->angles.y);
		// if(normalize(d) * v_forward < cos(VR_AGPAR_FOV * 0.017453292))
		if (qdot (qbi::normalize (d), G->v_forward) < 0.342020154f)
		{
			G->vr_agpar_why = qstr::from_behind;
			return 0.0f;
		}
	}
	return 1.0f;
}

// vr_armedgrunt_parry.qc:104
float VR_AGPar_SweepMeets (glm::vec3 a0, glm::vec3 a1, glm::vec3 b0, glm::vec3 b1, glm::vec3 wa, glm::vec3 wb, float r)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGPar_SweepMeets);
	float k = 0.0f;
	while (frame.turn () && (k <= 4.0f))
	{
		float t = k * 0.25f;
		glm::vec3 p0 = a0 + ((b0 - a0) * t);
		glm::vec3 p1 = a1 + ((b1 - a1) * t);
		if (qc::VR_AG_SegDist (p0, p1, wa, wb) <= r)
		{
			glm::vec3 w = wb - wa;
			glm::vec3 m = (p0 + p1) * 0.5f;
			float f = qdot (w, w) > 0.00999999978f ? qbi::min_ (1.0f, qbi::max_ (0.0f, qdot (m - wa, w) / qdot (w, w))) : 0.0f;
			G->vr_agpar_x = wa + (w * f);
			return t;
		}
		k = k + 1.0f;
	}
	return -1.0f;
}

// vr_armedgrunt_parry.qc:126
float VR_AGPar_SweepHeld (Ent g_, glm::vec3 a0, glm::vec3 a1, glm::vec3 b0, glm::vec3 b1, float r)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGPar_SweepHeld);
	float t = -1.0f;
	if (E (g_)->vr_ag_prop)
	{
		qc::VR_AG_WeaponLine (E (g_)->vr_ag_prop);
		t = qc::VR_AGPar_SweepMeets (a0, a1, b0, b1, G->vr_ag_wa, G->vr_ag_wb, r);
	}
	if (E (g_)->vr_ag_prop2)
	{
		qc::VR_AG_WeaponLine (E (g_)->vr_ag_prop2);
		float t2 = qc::VR_AGPar_SweepMeets (a0, a1, b0, b1, G->vr_ag_wa, G->vr_ag_wb, r);
		if ((t2 >= 0.0f) && ((t < 0.0f) || (t2 < t)))
		{
			t = t2;
		}
	}
	return t;
}

// vr_armedgrunt_parry.qc:147
float VR_AGPar_SweepAt (glm::vec3 a0, glm::vec3 a1, glm::vec3 b0, glm::vec3 b1, glm::vec3 c)
{
	const FnFrame frame (fnum::VR_AGPar_SweepAt);
	float best = 0.0f;
	float bestD = 100000.0f;
	float k = 0.0f;
	while (frame.turn () && (k <= 4.0f))
	{
		float t = k * 0.25f;
		float d = qc::VR_AG_SegDist (a0 + ((b0 - a0) * t), a1 + ((b1 - a1) * t), c, c);
		if (d < bestD)
		{
			bestD = d;
			best = t;
		}
		k = k + 1.0f;
	}
	return best;
}

// vr_armedgrunt_parry.qc:167
float VR_AGPar_PlayerMeets (Ent g_, Ent pl, float h, glm::vec3 bodyAt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGPar_PlayerMeets);
	int b;
	{
		const SelfScope selfScope (pl);
		b = qc::VR_Blow (game::self (), h).ofs ();
	}
	float n = E (b)->mh_n;
	if (n < 1.0f)
	{
		return -1.0f;
	}
	glm::vec3 a0 = E (b)->mh_pp_0_;
	glm::vec3 a1 = QCPP_LOADV3 (b, QI (F (g::mh_pp + game::arrayIndex ((n - 1.0f) * 3.0f, 27))));
	glm::vec3 b0 = E (b)->mh_cp_0_;
	glm::vec3 b1 = QCPP_LOADV3 (b, QI (F (g::mh_cp + game::arrayIndex ((n - 1.0f) * 3.0f, 27))));
	float t = qc::VR_AGPar_SweepHeld (g_, a0, a1, b0, b1, qk::VR_AGPAR_R);
	if ((t < 0.0f) || qveq (bodyAt, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		return t;
	}
	float tb = qc::VR_AGPar_SweepAt (a0, a1, b0, b1, bodyAt);
	if (t > (tb + 0.25f))
	{
		G->vr_agpar_why = qstr::its_body_met_first;
		return -1.0f;
	}
	return t;
}

// vr_armedgrunt_parry.qc:198
float VR_AGPar_MonsterMeets (Ent g_, Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGPar_MonsterMeets);
	float t1;
	glm::vec3 chest, from, to, ternary, wa, wb, v0, v1;
	qc::VR_AGP_Body (g_);
	v0 = E (g_)->origin;
	chest = v0 + qc::VR_AGP_ToWorld (qc::VR_AGPar_Chest (g_));
	to = chest - E (m)->origin;
	to.z = 0.0f;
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
	t1 = E (m)->vr_ag;
	if (t1 && E (m)->vr_ag_prop.bits ())
	{
		qc::VR_AG_WeaponLine (E (m)->vr_ag_prop);
		from = G->vr_ag_wb;
		wa = G->vr_ag_wa;
		wb = G->vr_ag_wb;
		t1 = qc::VR_AGPar_SweepHeld (g_, wa, wb, wa, wb, qk::VR_AGPAR_R) >= 0.0f;
		if (!QI (t1))
			goto s671658;
		return 1.0f;
	}
	v0 = E (m)->origin;
	v1 = to * qbi::max_ (8.0f, E (m)->maxs.x);
	v0 = v0 + v1;
	from = v0 + (glm::vec3 (0.0f, 0.0f, 1.0f) * (E (m)->mins.z + ((E (m)->maxs.z - E (m)->mins.z) * 0.600000024f)));
s671658:
	t1 = qc::VR_AGPar_SweepHeld (g_, from, chest, from, chest, qk::VR_AGPAR_RMON) >= 0.0f;
	return t1;
}

// vr_armedgrunt_parry.qc:227
float VR_AGPar_Parried (Ent g_, Ent by, float h, float damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGPar_Parried);
	float t1 = F (77515); // (read before written on a path: the VM's slot)
	G->vr_agpar_now = 1.0f;
	// (from it to the attacker)
	glm::vec3 away = E (by)->origin - E (g_)->origin;
	away.z = 0.0f;
	away = qbi::vlen (away) > 1.0f ? qbi::normalize (away) : glm::vec3 (1.0f, 0.0f, 0.0f);
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_agrunt_parry_damage);
	float kept = qbi::min_ (1.0f, qbi::max_ (0.0f, F (OFS_RETURN)));
	float t0 = E (g_)->vr_agpar_by == by;
	if (QI (t0))
	{
		t1 = G->time - E (g_)->vr_agpar_last;
		t1 = t1 < qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_parry_cooldown));
	}
	float quiet = t0 && t1;
	g_.set (&qfields::vr_agpar_by, by);
	g_.set (&qfields::vr_agpar_last, G->time);
	g_.set (&qfields::vr_agpar_hand, h + 1.0f);
	if ((float)((int)E (by)->flags & (int)qk::FL_CLIENT) != 0.0f)
	{
		// (your try at its weapon: it turns on you)
		qc::VR_AG_DisarmTry (g_, by, qk::VR_AG_TRY_PARRIED);
		if (h == qk::cVR_OffHand)
		{
			by.set (&qfields::vr_ag_knock_off, G->time);
		}
		else
		{
			by.set (&qfields::vr_ag_knock_at, G->time);
		}
	}
	if (quiet != 0.0f)
	{
		G->vr_agpar_quiet = G->vr_agpar_quiet + 1.0f;
		qc::VR_AG_Log (game::Str (QI (
		    bi::sprintf (qstr::parry_s_s_blow_again_cooldown, E (by)->classname.bits (), damage * kept, damage).bits ())));
		return damage * kept;
	}
	G->vr_agpar_n = G->vr_agpar_n + 1.0f;
	qc::sound (g_, qk::CHAN_AUTO, qstr::vr_parry_wav, 1.0f, qk::ATTN_NORM);
	qc::VR_SoundVaried (g_, qk::CHAN_AUTO, qstr::player_axhit2_wav, 0.349999994f, qk::ATTN_NORM);
	bi::particle2 (G->vr_agpar_x + (away * 2.0f),
	               (away + glm::vec3 (0.0f, 0.0f, 0.5f)) * 80.0f,
	               qk::QVR_PARTICLE_PRESET_SPARKS,
	               24.0f);
	if ((float)((int)E (by)->flags & (int)qk::FL_CLIENT) && (h >= 0.0f))
	{
		{
			const SelfScope selfScope (by);
			bi::haptic (h, 0.0f, 0.300000012f, 90.0f, 1.0f);
			bi::handimpact (h, 5.0f, away);
			if (!((!(float)((int)E (G->self)->vrbits0 & (int)qk::QVR_VRBITS0_2H_AIMING)) != 0.0f))
			{
				bi::haptic ((0.0f * (h != qk::cVR_OffHand)) + float (h == qk::cVR_OffHand), 0.0f, 0.25f, 90.0f, 0.800000012f);
				bi::handimpact ((0.0f * (h != qk::cVR_OffHand)) + float (h == qk::cVR_OffHand), 3.0f, away);
			}
		}
		qc::VR_Push (by,
		             away,
		             160.0f * qbi::cvar_hget (G->cvarh_vr_parry_push_player),
		             30.0f * qbi::cvar_hget (G->cvarh_vr_parry_push_player));
	}
	else
	{
		qc::VR_Push (by,
		             away,
		             260.0f * qbi::cvar_hget (G->cvarh_vr_parry_push_enemy),
		             80.0f * qbi::cvar_hget (G->cvarh_vr_parry_push_enemy));
	}
	qc::VR_Push (g_, away * -1.0f, 140.0f, 30.0f);
	float count = qbi::max_ (0.100000001f, qbi::cvar_hget (G->cvarh_vr_agrunt_parry_count)) * qc::VR_AG_DisarmResist (g_);
	float t7 = E (g_)->vr_agpar_load;
	float t8 = G->time - E (g_)->vr_agpar_load_at;
	t8 = t8 * qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_parry_recover));
	float load = qbi::max_ (0.0f, t7 - t8);
	load = load + qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_parry_cost));
	if (qc::VR_AG_DisarmResist (g_) > 1.0f)
	{
		load = qbi::min_ (load, count); // (spent by light blows it is no emptier: its strength comes back as soon)
	}
	g_.set (&qfields::vr_agpar_load_at, G->time);
	g_.set (&qfields::vr_agpar_load, load);
	qc::VR_AG_Log (game::Str (QI (
	    bi::sprintf (qstr::parry_s_s_blow_on_its, E (by)->classname.bits (), G->vr_agpar_x, damage * kept, damage, load, count)
	        .bits ())));
	t7 = 0.5f * qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_parry_cost));
	// (ogretough: a tough one's grip outlasts light blows: only one hard enough to disarm it, VR_AG_DisarmDamage, spends the
	// last of its strength.)
	const bool gives = qc::VR_AG_DisarmResist (g_) <= 1.0f || damage >= qc::VR_AG_DisarmDamage (g_);
	if (load >= ((count - t7) - 0.00100000005f) && gives)
	{
		g_.set (&qfields::vr_agpar_load, 0.0f);
		G->vr_agpar_dis = G->vr_agpar_dis + 1.0f;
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
			// (the weapon that took the blow)
			qc::VR_AG_Swap (g_);
		}
		qc::VR_AG_DisarmBy (g_, by, away * -1.0f, 140.0f, qstr::parried_until_its_strength_gave_out);
		if (G->vr_dv_on != 0.0f)
		{
			qc::VR_DV_Mark (g_, G->vr_agpar_x, qk::VR_DV_DISARM, qstr::parried_its_strength_gave_out);
		}
	}
	else if (G->vr_dv_on != 0.0f)
	{
		bi::sprintf (qstr::parry_stamina_2f_of_g, load, count);
		qc::VR_DV_Mark (E (g_)->vr_ag_prop, G->vr_agpar_x, qk::VR_DV_PARRY, game::Str (QI (F (OFS_RETURN))));
	}
	return damage * kept;
}

// vr_armedgrunt_parry.qc:345
float VR_AG_StrikeGap (glm::vec3 a, glm::vec3 b, float r, float extra)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_StrikeGap);
	float grow = qbi::cvar_hget (G->cvarh_vr_agrunt_vol_strike);
	float dw = qc::VR_AGS_HullGap (G->vr_ag_strike_g, G->vr_ag_strike_p, 1.0f, a, b, grow);
	float dh = qc::VR_AGS_HullGap (G->vr_ag_strike_g, G->vr_ag_strike_p, 2.0f, a, b, grow);
	// (the strike's own size reaches 5 units round it: one on the forearm is no blow on the hand or the weapon beside it)
	const float off = qbi::min_ (dw, dh);
	const bool onForearm = off > 0.0f && off <= r &&
	                       qc::VR_AGS_OnForearm (G->vr_ag_strike_g, G->vr_ag_strike_p, a, b, off + qbi::max_ (0.0f, grow));
	dw = qbi::max_ (0.0f, dw);
	dh = qbi::max_ (0.0f, dh);
	G->vr_ag_strike_part = dh < dw ? 2.0f : 1.0f;
	G->vr_ag_strike_near = qbi::max_ (0.0f, dh - extra);
	glm::vec3 w = G->vr_ag_wb - G->vr_ag_wa;
	glm::vec3 m = (a + b) * 0.5f;
	float f = qdot (w, w) > 0.00999999978f ? qbi::min_ (1.0f, qbi::max_ (0.0f, qdot (m - G->vr_ag_wa, w) / qdot (w, w)))
	                                       : 0.0f;
	G->vr_ag_strike_x = G->vr_ag_wa + (w * f);
	return onForearm ? 1000.0f : (qbi::min_ (dw, dh) - r);
}

// vr_armedgrunt_parry.qc:365
void VR_AG_BoxAdd (glm::vec3 v)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_BoxAdd);
	glm::vec3 v0;
	float t0 = qbi::min_ (G->vr_ag_bx_lo.x, v.x);
	float t1 = qbi::min_ (G->vr_ag_bx_lo.y, v.y);
	float t90 = qbi::min_ (G->vr_ag_bx_lo.z, v.z);
	v0.x = t0;
	v0.y = t1;
	v0.z = t90;
	G->vr_ag_bx_lo = v0;
	t0 = qbi::max_ (G->vr_ag_bx_hi.x, v.x);
	t1 = qbi::max_ (G->vr_ag_bx_hi.y, v.y);
	float t91 = qbi::max_ (G->vr_ag_bx_hi.z, v.z);
	v0.x = t0;
	v0.y = t1;
	v0.z = t91;
	G->vr_ag_bx_hi = v0;
}

// vr_armedgrunt_parry.qc:376
void VR_AG_StrikeBroad ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_StrikeBroad);
	float ternary;
	int g_ = I (OFS_PARM0);
	int p = I (OFS_PARM1);
	glm::vec3 a0 = QV (OFS_PARM2);
	glm::vec3 a1 = QV (OFS_PARM3);
	glm::vec3 b0 = QV (OFS_PARM4);
	glm::vec3 b1 = QV (OFS_PARM5);
	glm::vec3 hp = QV (OFS_PARM6);
	glm::vec3 mz = QV (OFS_PARM7);
	// float(entity g, entity p, vector a0, vector a1, vector b0, vector b1, vector hp, vector mz, vector c0, vector c1, float r, float cr) VR_AG_StrikeBroad =
	glm::vec3 c0 = QV (54559);
	glm::vec3 c1 = QV (54562);
	float r = F (54605);
	float cr = F (54608);
	G->vr_ag_bx_lo = a0;
	G->vr_ag_bx_hi = a0;
	qc::VR_AG_BoxAdd (a1);
	qc::VR_AG_BoxAdd (b0);
	qc::VR_AG_BoxAdd (b1);
	qc::VR_AG_BoxAdd (hp);
	qc::VR_AG_BoxAdd (mz);
	if (cr > 0.0f)
	{
		qc::VR_AG_BoxAdd (c0);
		qc::VR_AG_BoxAdd (c1);
	}
	float grow = qbi::cvar_hget (G->cvarh_vr_agrunt_vol_strike);
	// (a hundredth of a unit over: the two distance queries' rounding)
	float clear = (r + cr) + 0.00999999978f;
	glm::vec3 v = bi::disarmhull (Ent (p), 30.0f, G->vr_ag_bx_lo, G->vr_ag_bx_hi, grow);
	if ((!v.z) || (v.x <= clear))
	{
		F (OFS_RETURN) = 0.0f;
		return;
	}
	if (E (p)->vr_ag_left != 0.0f)
	{
		ternary = 32.0f;
	}
	else
	{
		ternary = 31.0f;
	}
	v = bi::disarmhull (Ent (g_), ternary, G->vr_ag_bx_lo, G->vr_ag_bx_hi, grow);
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
	qc::VR_AG_WeaponLine (p);
	qc::VR_AGS_HandLine (g_, p);
	G->vr_ag_strike_g = g_;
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
	{
		const SelfScope selfScope (pl);
		b = qc::VR_Blow (game::self (), h).ofs ();
	}
	hp = (E (pl)->handpos * float (h != qk::cVR_OffHand)) + (E (pl)->offhandpos * float (h == qk::cVR_OffHand));
	n = E (b)->mh_n;
	t1 = n >= 1.0f;
	if (QI (t1))
	{
		t2 = E (b)->mh_thing != qk::VR_MTHING_NONE;
	}
	t1 = t1 && t2;
	if (QI (t1))
	{
		t2 = qbi::fabs (G->time - E (b)->mh_time) <= 0.200000003f;
	}
	if (t1 && t2)
	{
		G->vr_ag_sw_a0 = E (b)->mh_pp_0_;
		t1 = (n - 1.0f) * 3.0f;
		v3.x = F (g::mh_pp + game::arrayIndex (t1, 27));
		v3.y = F (g::mh_pp + game::arrayIndex (t1 + 1.0f, 27));
		v3.z = F (g::mh_pp + game::arrayIndex (t1 + 2.0f, 27));
		G->vr_ag_sw_a1 = QCPP_LOADV3 (b, QI (v3.x));
		G->vr_ag_sw_b0 = E (b)->mh_cp_0_;
		t1 = (n - 1.0f) * 3.0f;
		v3.x = F (g::mh_cp + game::arrayIndex (t1, 27));
		v3.y = F (g::mh_cp + game::arrayIndex (t1 + 1.0f, 27));
		v3.z = F (g::mh_cp + game::arrayIndex (t1 + 2.0f, 27));
		G->vr_ag_sw_b1 = QCPP_LOADV3 (b, QI (v3.x));
	}
	else
	{
		G->vr_ag_sw_a0 = hp;
		G->vr_ag_sw_a1 = hp;
		G->vr_ag_sw_b0 = hp;
		G->vr_ag_sw_b1 = hp;
	}
	t1 = h == qk::cVR_OffHand;
	if (QI (t1))
	{
		ternary = E (pl)->offhand_held.ofs ();
	}
	else
	{
		ternary = E (pl)->mainhand_held.ofs ();
	}
	c = ternary;
	cr = 0.0f;
	c0 = glm::vec3 (0.0f, 0.0f, 0.0f);
	c1 = glm::vec3 (0.0f, 0.0f, 0.0f);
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
		t1 = E (c)->size.x + E (c)->size.y;
		cr = qbi::min_ (16.0f, qbi::max_ (2.0f, (t1 + E (c)->size.z) / 6.0f));
		c1 = (E (c)->absmin + E (c)->absmax) * 0.5f;
		c0 = c1 - (G->vr_ag_sw_b0 - G->vr_ag_sw_a0);
	}
	if (h == qk::VR_HAND_FIELD)
	{
		ternary_77521 = E (pl)->muzzlepos;
	}
	else
	{
		ternary_77521 = E (pl)->offmuzzlepos;
	}
	mz = ternary_77521;
	t1 = qc::VRIsHandEmpty (pl, h);
	t2 = t1 != 0.0f;
	if (!QI (t2))
	{
		t2 = qbi::vlen (mz - hp) > 48.0f;
	}
	if (t1 || t2)
	{
		mz = hp;
	}
sweep:
	broad = qbi::cvar_hget (G->cvarh_vr_agrunt_strike_broad);
	clear = 0.0f;
	if (broad != 0.0f)
	{
		QSETV (54559, c0);
		QSETV (54562, c1);
		F (54605) = qk::VR_AG_STRIKE_R;
		F (54608) = cr;
		clear = QCALLF (qc::VR_AG_StrikeBroad, g_, p, G->vr_ag_sw_a0, G->vr_ag_sw_a1, G->vr_ag_sw_b0, G->vr_ag_sw_b1, hp, mz);
		if (clear && (broad != 2.0f))
		{
			return -1.0f;
		}
	}
	t1 = qbi::vlen (G->vr_ag_sw_b0 - G->vr_ag_sw_a0);
	way = qbi::max_ (t1, qbi::vlen (G->vr_ag_sw_b1 - G->vr_ag_sw_a1));
	steps = qbi::min_ (16.0f, qbi::max_ (4.0f, qbi::ceil (way / 2.5f)));
	met = -1.0f;
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i <= steps))
			break;
		t = i / steps;
		p0 = G->vr_ag_sw_a0 + ((G->vr_ag_sw_b0 - G->vr_ag_sw_a0) * t);
		p1 = G->vr_ag_sw_a1 + ((G->vr_ag_sw_b1 - G->vr_ag_sw_a1) * t);
		gap = qc::VR_AG_StrikeGap (p0, p1, qk::VR_AG_STRIKE_R, 0.0f);
		t2 = cr > 0.0f;
		if ((gap > 0.0f) && t2)
		{
			cc = c0 + ((c1 - c0) * t);
			gap = qc::VR_AG_StrikeGap (cc, cc, qk::VR_AG_STRIKE_R + cr, cr);
		}
		if (gap <= 0.0f)
		{
			met = t;
			break;
		}
		i = i + 1.0f;
	}
	if (met < 0.0f && qc::VR_AG_StrikeGap (hp, mz, qk::VR_AG_STRIKE_R, 0.0f) <= 0.0f)
	{
		met = 1.0f;
	}
	// (the check: both, every disagreement printed)
	if (broad == 2.0f)
	{
		G->vr_ag_bx_n = G->vr_ag_bx_n + 1.0f;
		if (clear != 0.0f)
		{
			ternary_77541 = 1.0f;
		}
		else
		{
			ternary_77541 = 0.0f;
		}
		G->vr_ag_bx_skip = G->vr_ag_bx_skip + ternary_77541;
		if (clear && (met >= 0.0f))
		{
			G->vr_ag_bx_bad = G->vr_ag_bx_bad + 1.0f;
			bi::dprint (bi::sprintf (qstr::vr_agrunt_strike_broad_disagrees_the, met, E (g_)->classname.bits ()));
		}
		if ((float)((int)G->vr_ag_bx_n & (int)255.0f) == 0.0f)
		{
			bi::dprint (
			    bi::sprintf (qstr::vr_agrunt_strike_broad_g_sweeps, G->vr_ag_bx_n, G->vr_ag_bx_skip, G->vr_ag_bx_bad));
		}
	}
	return met;
}

// vr_armedgrunt_parry.qc:499
float VR_AG_HandLineDist (Ent g_, Ent p, glm::vec3 at)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_HandLineDist);
	qc::VR_AGS_HandLine (g_, p);
	return qc::VR_AG_SegDist (at, at, G->vr_ags_ha, G->vr_ags_hb);
}

// vr_armedgrunt_parry.qc:507
float VR_AG_BlowGap (Ent g_, Ent p, glm::vec3 at)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_BlowGap);
	float t0 = qc::VR_AGS_HullGap (g_, p, 1.0f, at, at, 0.0f);
	return qbi::min_ (t0, qc::VR_AGS_HullGap (g_, p, 2.0f, at, at, 0.0f));
}

// vr_armedgrunt_parry.qc:526
float VR_AG_BladeMarked (Ent g_, Ent pl, float h)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_BladeMarked);
	return (E (g_)->vr_agbc_by == pl) && (E (g_)->vr_agbc_mark.x == (h + 1.0f)) &&
	       ((G->time - E (g_)->vr_agbc_mark.y) < qk::VR_AGPAR_MARK);
}

// vr_armedgrunt_parry.qc:532
void VR_AG_BladeContact (Ent g_, Ent p, Ent pl, float h, glm::vec3 x, float swing, float off)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_BladeContact);
	glm::vec3 v0;
	// (a blow on its weapon: it turns on you; before its stagger below)
	qc::VR_AG_DisarmTry (g_, pl, qk::VR_AG_TRY_HELD);
	g_.set (&qfields::vr_agbc_by, pl);
	v0.x = h + 1.0f;
	v0.y = G->time;
	v0.z = 0.0f;
	g_.set (&qfields::vr_agbc_mark, v0);
	if (h == qk::cVR_MainHand)
	{
		pl.set (&qfields::vr_ag_knock_at, G->time);
	}
	else
	{
		pl.set (&qfields::vr_ag_knock_off, G->time);
	}
	G->vr_agbc_n = G->vr_agbc_n + 1.0f;
	glm::vec3 hv = qc::VRGetEntHandVelU (pl, h);
	glm::vec3 way = qbi::vlen (hv) > 1.0f ? qbi::normalize (hv) : qbi::normalize (x - E (pl)->origin);
	{
		const SelfScope selfScope (pl);
		int b = qc::VR_Blow (game::self (), h).ofs ();
		float thing = E (b)->mh_thing;
		// (the blow's strength: 1 at 6 m/s)
		float k = qbi::min_ (2.0f, qbi::max_ (0.25f, swing / 6.0f));
		float fx = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_blade_fx));
		if (fx > 0.0f)
		{
			int t0 = QI (qc::VR_Clash_MatOf (thing));
			float t90 = qc::VR_Clash_MatOfWid (E (p)->weapon);
			if (qc::VR_Clash_Fx (p,
			                     QF (t0),
			                     t90,
			                     x,
			                     (way * -1.0f) + glm::vec3 (0.0f, 0.0f, 0.5f),
			                     (60.0f * k) * fx,
			                     (0.449999988f + (0.349999994f * k)) * fx,
			                     1.0f) > 0.0f)
			{
				G->vr_agbc_sparks = G->vr_agbc_sparks + 1.0f;
			}
		}
		F (OFS_RETURN) = qbi::min_ (1.0f, 0.400000006f + (0.400000006f * k));
		bi::haptic (h, 0.0f, 0.25f, 90.0f, F (OFS_RETURN));
		bi::handimpact (h, 5.0f * qbi::min_ (1.5f, k), way * -1.0f);
		if (!((!(float)((int)E (G->self)->vrbits0 & (int)qk::QVR_VRBITS0_2H_AIMING)) != 0.0f))
		{
			float t6 = (0.0f * (h != qk::cVR_OffHand)) + (h == qk::cVR_OffHand);
			F (OFS_RETURN) = qbi::min_ (1.0f, 0.300000012f + (0.300000012f * k));
			bi::haptic (t6, 0.0f, 0.200000003f, 90.0f, F (OFS_RETURN));
			bi::handimpact ((0.0f * (h != qk::cVR_OffHand)) + (h == qk::cVR_OffHand), 3.0f * qbi::min_ (1.5f, k), way * -1.0f);
		}
	}
	float need = qbi::cvar_hget (G->cvarh_vr_agrunt_blade_stagger_speed);
	int st = qstr::empty.id ();
	if ((need > 0.0f) && (swing >= need))
	{
		float share = qbi::min_ (1.0f, (qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_blade_arm)) * swing) / 10.0f);
		if (share > 0.0f && qbi::cvar_hget (G->cvarh_vr_hit_react))
		{
			qc::VR_AGS_HandLine (g_, p);
			bi::hitreact (g_, G->vr_ags_ha, way, 2.0f, qbi::min_ (255.0f, qbi::floor (swing * 10.0f)), share);
			G->vr_agbc_kicks = G->vr_agbc_kicks + 1.0f;
		}
		// (a flinch on its feet, its weapon in hand)
		G->vr_parry_noragdoll = 1.0f;
		F (OFS_RETURN) = qbi::min_ (3.0f, qbi::max_ (0.0500000007f, qbi::cvar_hget (G->cvarh_vr_agrunt_blade_stagger_time)));
		qc::VR_Parry_InterruptFor (g_, pl, F (OFS_RETURN));
		G->vr_parry_noragdoll = 0.0f;
		st = bi::sprintf (qstr::staggered_its_arm_knocked_2f, share).id ();
	}
	G->vr_agbc_why = game::Str (bi::sprintf (qstr::blade_contact_a_1f_m_s, swing, off, st).id ());
	qc::VR_AG_Log (game::Str (QI (bi::sprintf (qstr::blade_s, G->vr_agbc_why).bits ())));
	if (G->vr_dv_on != 0.0f)
	{
		bi::sprintf (qstr::blade_1f_m_s, swing);
		qc::VR_DV_Mark (p, x, qk::VR_DV_PARRY, game::Str (QI (F (OFS_RETURN))));
	}
}

// vr_armedgrunt_parry.qc:593
float VR_AG_BladeMet (Ent g_, Ent p, Ent pl, float h, glm::vec3 x, float off)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_BladeMet);
	if (!QI (qc::VR_AG_HandStrikes (pl, h)))
	{
		// (an open hand on its blade: a reach)
		return -1.0f;
	}
	float swing = qc::VR_AG_SwingSpeed (pl, h);
	if (swing < qbi::cvar_hget (G->cvarh_vr_agrunt_blade_least))
	{
		return -1.0f;
	}
	qc::VR_AG_WeaponLine (p);
	float sp = qc::VR_AG_StrikeSpeed (g_, p, pl, h, 1.0f);
	float t0 = qbi::cvar_hget (G->cvarh_vr_agrunt_parry);
	float t1 = t0 != 0.0f;
	if (QI (t1))
	{
		F (OFS_RETURN) = qc::VR_AGPar_Able (g_, pl);
	}
	if (t0 && F (OFS_RETURN))
	{
		t0 = E (g_)->vr_agpar_ready > 0.0f;
		if (QI (t0))
		{
			t1 = G->time >= E (g_)->vr_agpar_ready;
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = E (g_)->vr_agpar_w;
			t1 = t1 >= qbi::cvar_hget (G->cvarh_vr_agrunt_strike_raised);
		}
		float raised = t0 && t1;
		if ((sp > 0.0f) && raised)
		{
			G->vr_ag_strike_why = game::Str (bi::sprintf (qstr::a_1f_m_s_strike_on, sp, off).id ());
			qc::VR_AG_Log (game::Str (QI (bi::sprintf (qstr::strike_parried_s, G->vr_ag_strike_why).bits ())));
			G->vr_agpar_x = x;
			return qk::VR_AG_STRIKE_PARRY;
		}
		if (sp <= 0.0f && swing >= qc::VR_Melee_MinSpeed ())
		{
			// (a blow, no deliberate strike: the parry's own rule, VR_AGPar_HandParries)
			return -1.0f;
		}
	}
	qc::VR_AG_BladeContact (g_, p, pl, h, x, swing, off);
	return qk::VR_AG_STRIKE_BLADE;
}

// vr_armedgrunt_parry.qc:630
float VR_AG_BlowOnWeapon (Ent g_, Ent pl, float h, glm::vec3 bodyAt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_BlowOnWeapon);
	int why;
	G->vr_ag_strike_why = qstr::empty;
	G->vr_agbc_why = qstr::empty;
	float t0 = !qbi::cvar_hget (G->cvarh_vr_agrunt_disarm) || QCPP_ENOT (E (g_)->vr_ag_prop);
	int t1 = E (g_)->vr_ag_tug_pl.ofs ();
	t0 = t0 || QF (t1);
	if (!QI (t0))
	{
		t1 = QI (E (g_)->health <= 0.0f);
	}
	t0 = t0 || QF (t1);
	if (!QI (t0))
	{
		t1 = QI (!(float)((int)E (pl)->flags & (int)qk::FL_CLIENT));
	}
	t0 = t0 || QF (t1);
	if (!QI (t0))
	{
		F (OFS_RETURN) = qc::VR_AG_Still (g_);
	}
	if (t0 || F (OFS_RETURN))
	{
		// (every frame: the gates' trace, vr_agrunt_debug 3)
		if (qbi::cvar_hget (G->cvarh_vr_agrunt_debug) >= 3.0f)
		{
			float t90 = qbi::cvar_hget (G->cvarh_vr_agrunt_disarm);
			t0 = E (g_)->vr_ag_prop != G->world;
			t1 = QI (E (g_)->vr_ag_tug_pl != G->world);
			float t2 = t90;
			float t91 = qc::VR_AG_Still (g_);
			qc::VR_AG_Log (game::Str (
			    QI (bi::sprintf (qstr::strike_none_hand_g_disarm_g, h, t2, t0, t1, E (g_)->health, t91).bits ())));
		}
		return -1.0f;
	}
	// (kickmelee: the kick's foot, hand -1, its own speed: FootBlow)
	const qvr::flatkick::FootBlow& foot = qvr::flatkick::gameFoot ();
	t0 = foot.on ? foot.speed : qc::VR_AG_SwingSpeed (pl, h);
	F (OFS_PARM0) = qbi::cvar_hget (G->cvarh_vr_agrunt_disarm_swing);
	F (OFS_PARM1) = qk::VR_AG_DOWN_SWING;
	QCPP_BUILTIN (672718, 2, 57); // min
	if (t0 < F (OFS_RETURN))
	{
		if (qbi::cvar_hget (G->cvarh_vr_agrunt_debug) >= 3.0f)
		{
			F (OFS_RETURN) = qc::VR_AG_SwingSpeed (pl, h);
			t0 = F (OFS_RETURN);
			F (OFS_PARM0) = qbi::cvar_hget (G->cvarh_vr_agrunt_disarm_swing);
			F (OFS_PARM1) = qk::VR_AG_DOWN_SWING;
			QCPP_BUILTIN (672733, 2, 57); // min
			qc::VR_AG_Log (game::Str (QI (bi::sprintf (qstr::strike_none_hand_g_its_swing, h, t0, F (OFS_RETURN)).bits ())));
		}
		// (too slow for any strike: VR_AG_StrikeSpeed's least need; the swept test spared)
		return -1.0f;
	}
	int p = G->world.ofs ();
	float t = -1.0f;
	float near_ = 0.0f;
	float part = 0.0f;
	glm::vec3 x = glm::vec3 (0.0f, 0.0f, 0.0f);
	int q = E (g_)->vr_ag_prop.ofs ();
	float k = 0.0f;
	while (frame.turn () && (k < 2.0f))
	{
		if (q)
		{
			float tq = qc::VR_AG_StrikeMeets (g_, Ent (q), pl, h);
			t0 = tq >= 0.0f;
			if (QI (t0))
			{
				t1 = QI ((t < 0.0f) || (tq < t));
			}
			if (t0 && QF (t1))
			{
				t = tq;
				p = q;
				near_ = G->vr_ag_strike_near;
				part = G->vr_ag_strike_part;
				x = G->vr_ag_strike_x;
			}
		}
		q = E (g_)->vr_ag_prop2.ofs ();
		k = k + 1.0f;
	}
	if (t < 0.0f)
	{
		if (qbi::cvar_hget (G->cvarh_vr_agrunt_debug) >= 3.0f)
		{
			float t92 = qc::VR_AG_StrikeGap (G->vr_ag_sw_b0, G->vr_ag_sw_b1, qk::VR_AG_STRIKE_R, 0.0f);
			qc::VR_AG_Log (game::Str (QI (bi::sprintf (qstr::strike_none_hand_g_its_sweep, h, t92).bits ())));
		}
		return -1.0f;
	}
	t0 = qvne (bodyAt, glm::vec3 (0.0f, 0.0f, 0.0f));
	if (QI (t0))
	{
		t1 = QI (qc::VR_AGPar_SweepAt (G->vr_ag_sw_a0, G->vr_ag_sw_a1, G->vr_ag_sw_b0, G->vr_ag_sw_b1, bodyAt) + 0.25f);
		t1 = QI (t > QF (t1));
	}
	if (t0 && QF (t1))
	{
		G->vr_ag_strike_why = qstr::its_body_met_first;
		float t93 = qc::VR_AGPar_SweepAt (G->vr_ag_sw_a0, G->vr_ag_sw_a1, G->vr_ag_sw_b0, G->vr_ag_sw_b1, bodyAt);
		qc::VR_AG_Log (game::Str (QI (bi::sprintf (qstr::strike_none_hand_g_its_body, h, t, t93).bits ())));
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
		qc::VR_AGS_HandLine (g_, Ent (p));
		float off = qc::VR_AG_SegDist (x, x, G->vr_ags_ha, G->vr_ags_hb);
		if (off > qbi::cvar_hget (G->cvarh_vr_agrunt_blade_hand_zone))
		{
			return qc::VR_AG_BladeMet (g_, Ent (p), pl, h, x, off);
		}
	}
	qc::VR_AG_WeaponLine (Ent (p));
	float sp = qc::VR_AG_StrikeSpeed (g_, Ent (p), pl, h, 1.0f);
	if (sp <= 0.0f)
	{
		float t94 = qc::VR_AG_SwingSpeed (pl, h);
		qc::VR_AG_Log (game::Str (QI (bi::sprintf (qstr::strike_none_hand_g_not_a, h, t94).bits ())));
		// (no deliberate strike: an open hand, a jolt, too slow)
		return -1.0f;
	}
	int where = bi::sprintf (qstr::s_1f_units_from_its_grip,
	                         part == 2.0f ? qstr::its_gun_hand.id () : qstr::its_weapon.id (),
	                         near_)
	                .id ();
	float able = qc::VR_AGPar_Able (g_, pl);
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
		t1 = QI (E (g_)->vr_agpar_w);
		t1 = QI (QF (t1) >= qbi::cvar_hget (G->cvarh_vr_agrunt_strike_raised));
	}
	float raised = t0 && QF (t1);
	if (!QI (raised))
	{
		if (!QI (able))
		{
			why = G->vr_agpar_why.id ();
		}
		else if (E (g_)->vr_agpar_ready <= 0.0f)
		{
			why = qstr::its_parry_caught_out.id ();
		}
		else if (G->time < E (g_)->vr_agpar_ready)
		{
			why = qstr::its_parry_not_up_yet.id ();
		}
		else
		{
			why = bi::sprintf (qstr::its_parry_only_2f_up, E (g_)->vr_agpar_w).id ();
		}
	}
	else
	{
		const float resist = qc::VR_AG_DisarmResist (g_);
		float need = qbi::max_ (0.00999999978f, qbi::cvar_hget (G->cvarh_vr_agrunt_disarm_swing)) * resist;
		float precise = near_ <= qbi::cvar_hget (G->cvarh_vr_agrunt_strike_precise);
		F (OFS_RETURN) = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_strike_beat));
		t0 = F (OFS_RETURN) *
		     (precise != 0.0f ? qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_strike_precise_mult)) : 1.0f);
		float chance = (t0 * qbi::min_ (2.0f, sp / need)) / resist;
		float roll = qbi::random ();
		if (roll >= chance)
		{
			G->vr_ag_strike_why = game::Str (bi::sprintf (qstr::a_1f_m_s_strike_on_2, sp, where, chance, roll).id ());
			qc::VR_AG_Log (game::Str (QI (bi::sprintf (qstr::strike_parried_s, G->vr_ag_strike_why).bits ())));
			G->vr_agpar_x = x;
			return qk::VR_AG_STRIKE_PARRY;
		}
		why = bi::sprintf (qstr::beat_its_raised_parry_chance_2f, chance, roll).id ();
	}
	if (!foot.on) // (a hand's: its next strike's wait, its haptics)
	{
		qc::VR_AG_StrikeKnock (pl, h);
	}
	if (p == E (g_)->vr_ag_prop2.ofs ())
	{
		// (the weapon it struck)
		qc::VR_AG_Swap (g_);
	}
	G->vr_ag_strike_dis = G->vr_ag_strike_dis + 1.0f;
	G->vr_ag_strike_where = part;
	G->vr_ag_strike_why = game::Str (bi::sprintf (qstr::a_1f_m_s_strike_on_3, sp, where, why).id ());
	qc::VR_AG_Log (game::Str (QI (bi::sprintf (qstr::strike_disarmed_s, G->vr_ag_strike_why).bits ())));
	if (G->vr_dv_on != 0.0f)
	{
		bi::sprintf (qstr::strike_1f_m_s_on_s, sp, where);
		qc::VR_DV_Mark (E (g_)->vr_ag_prop, x, qk::VR_DV_DISARM, game::Str (QI (F (OFS_RETURN))));
	}
	QSETV (OFS_RETURN, foot.on ? foot.vel : qc::VRGetEntHandVelU (pl, h));
	qc::VR_AG_DisarmBy (g_, pl, QV (OFS_RETURN), 100.0f + (sp * 15.0f), G->vr_ag_strike_why);
	return qk::VR_AG_STRIKE_DISARM;
}

// vr_armedgrunt_parry.qc:772
float VR_AG_ThrowOnWeapon (Ent g_, Ent e, Ent by)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_ThrowOnWeapon);
	// (e.flags & (FL_CLIENT | FL_MONSTER)) || !(e.classname == "thrown_weapon" || e.vr_gib || (e.flags & FL_FORCEGRABBABLE)))
	if (QCPP_ENOT (E (g_)->vr_ag_prop) || qc::VR_AG_Still (g_) || ((G->time - E (e)->vr_ag_knock_at) <= 0.5f) ||
	    (float)((int)E (e)->flags & (int)40.0f) ||
	    !(QCPP_SEQ (E (e)->classname, qstr::thrown_weapon) || E (e)->vr_gib ||
	      (float)((int)E (e)->flags & (int)qk::FL_FORCEGRABBABLE)))
	{
		return 0.0f;
	}
	float spd = qbi::vlen (E (e)->velocity);
	if (spd < 100.0f)
	{
		qc::VR_AG_Log (
		    game::Str (QI (bi::sprintf (qstr::strike_a_thrown_s_too_slow, E (e)->classname.bits (), spd).bits ())));
		return 0.0f;
	}
	glm::vec3 c = (E (e)->absmin + E (e)->absmax) * 0.5f;
	glm::vec3 mid = (E (g_)->absmin + E (g_)->absmax) * 0.5f;
	glm::vec3 dir = qbi::normalize (E (e)->velocity);
	if (qdot (dir, mid - c) <= 0.0f)
	{
		// (bounced off it already: its way in was towards it)
		dir = qbi::normalize (mid - c);
	}
	float reach = qk::VR_AG_STRIKE_R + qbi::min_ (12.0f, qbi::max_ (4.0f, qbi::max_ (E (e)->maxs.x, E (e)->maxs.z)));
	glm::vec3 a = c - (dir * ((spd * G->frametime) + reach));
	glm::vec3 b = c + (dir * 2.0f);
	int hit = G->world.ofs ();
	float part = 0.0f;
	int q = E (g_)->vr_ag_prop.ofs ();
	float k = 0.0f;
	while (frame.turn () && (k < 2.0f) && QCPP_ENOT (hit))
	{
		if (q)
		{
			qc::VR_AG_WeaponLine (Ent (q));
			qc::VR_AGS_HandLine (g_, Ent (q));
			// (StrikeGap's hulls: this one's, not the last strike's)
			G->vr_ag_strike_g = g_;
			G->vr_ag_strike_p = Ent (q);
			if (qc::VR_AG_StrikeGap (a, b, reach, 0.0f) <= 0.0f)
			{
				hit = q;
				part = G->vr_ag_strike_part;
			}
		}
		q = E (g_)->vr_ag_prop2.ofs ();
		k = k + 1.0f;
	}
	if (!hit)
	{
		qc::VR_AG_Log (game::Str (QI (bi::sprintf (qstr::strike_a_thrown_s_s_way, E (e)->classname.bits ()).bits ())));
		return 0.0f;
	}
	e.set (&qfields::vr_ag_knock_at, G->time);
	int t0 = QI (qc::VR_Thrown_Mass (e) * spd);
	float mom = QF (t0) / qc::VRMetersToUnits ();
	int what = bi::sprintf (qstr::a_s_thrown_at_its_s,
	                        E (e)->classname.bits (),
	                        part == 2.0f ? qstr::gun_hand.id () : qstr::weapon.id (),
	                        mom)
	               .id ();
	if (mom < (qbi::cvar_hget (G->cvarh_vr_agrunt_disarm_throw) * qc::VR_AG_DisarmResist (g_)))
	{
		qc::VR_AG_Log (game::Str (QI (
		    bi::sprintf (qstr::strike_kept_s_under_g, what, qbi::cvar_hget (G->cvarh_vr_agrunt_disarm_throw)).bits ())));
		qc::VR_AG_DisarmTry (g_, by, qk::VR_AG_TRY_HELD);
		return 0.0f;
	}
	if (hit == E (g_)->vr_ag_prop2.ofs ())
	{
		qc::VR_AG_Swap (g_);
	}
	G->vr_ag_strike_dis = G->vr_ag_strike_dis + 1.0f;
	G->vr_ag_strike_why = game::Str (what);
	qc::VR_AG_Log (game::Str (QI (bi::sprintf (qstr::strike_disarmed_s, what).bits ())));
	if (G->vr_dv_on != 0.0f)
	{
		qc::VR_DV_Mark (E (g_)->vr_ag_prop, c, qk::VR_DV_DISARM, game::Str (what));
	}
	qc::VR_AG_DisarmBy (g_, by, dir, 120.0f, game::Str (what));
	return 1.0f;
}

// vr_armedgrunt_parry.qc:846
float VR_AGPar_Blow (Ent targ, Ent inflictor, Ent attacker, float damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGPar_Blow);
	float h, strike, t0;
	int t2 = I (87306); // (read before written on a path: the VM's slot)
	glm::vec3 d;
	G->vr_agpar_now = 0.0f;
	G->vr_agpar_why = qstr::empty;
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
		t2 = QI (E (targ)->health <= 0.0f);
	}
	if (t0 || QF (t2))
	{
		return damage;
	}
	h = -1.0f;
	if ((float)((int)E (attacker)->flags & (int)qk::FL_CLIENT) != 0.0f)
	{
		t0 = (G->hit_kind != qk::QVR_HITKIND_MELEE) || (G->hit_hand < 0.0f);
		if (t0 || (inflictor != attacker))
		{
			return damage;
		}
		h = G->hit_hand;
		t0 = qbi::cvar_hget (G->cvarh_vr_agrunt_parry_strikes_only);
		t2 = QI (t0 != 0.0f);
		if (t2)
		{
			t2 = QI (!qc::VR_AG_HandStrikes (attacker, h));
		}
		if (t0 && QF (t2))
		{
			// (an open hand: no strike to parry)
			return damage;
		}
		t0 = qc::VR_AG_BladeMarked (targ, attacker, h) != 0.0f;
		if (QI (t0))
		{
			G->vr_agbc_stopped = 1.0f;
			return 0.0f;
		}
		t0 = E (targ)->vr_agpar_by == attacker;
		if (QI (t0))
		{
			t2 = QI (E (targ)->vr_agpar_hand == (h + 1.0f));
		}
		t0 = t0 && QF (t2);
		if (QI (t0))
		{
			t2 = QI ((G->time - E (targ)->vr_agpar_last) < qk::VR_AGPAR_MARK);
		}
		if (t0 && QF (t2))
		{
			G->vr_agpar_x = G->hit_pos;
			return qc::VR_AGPar_Parried (targ, attacker, h, damage);
		}
		strike = qc::VR_AG_BlowOnWeapon (targ, attacker, h, G->hit_pos);
		if (strike == qk::VR_AG_STRIKE_DISARM)
		{
			return damage;
		}
		if (strike == qk::VR_AG_STRIKE_PARRY)
		{
			return qc::VR_AGPar_Parried (targ, attacker, h, damage);
		}
		if (strike == qk::VR_AG_STRIKE_BLADE)
		{
			G->vr_agbc_stopped = 1.0f;
			return 0.0f;
		}
		t0 = qc::VR_AGPar_PlayerMeets (targ, attacker, h, G->hit_pos) < 0.0f;
		if (!QI (t0))
			goto s673335;
		if (QCPP_SEQ (G->vr_agpar_why, qstr::empty))
		{
			G->vr_agpar_why = qstr::missed_its_weapon;
		}
		qc::VR_AG_Log (game::Str (QI (bi::sprintf (qstr::parry_none_your_blow_s, G->vr_agpar_why).bits ())));
		return damage;
	}
	t0 = (float)((int)E (attacker)->flags & (int)qk::FL_MONSTER);
	t0 = t0 && (inflictor == attacker);
	if (QI (t0))
	{
		F (OFS_RETURN) = qc::VR_Parry_MeleeMonster (attacker);
	}
	if (t0 && F (OFS_RETURN))
	{
		d = E (attacker)->origin - E (targ)->origin;
		d.z = 0.0f;
		t0 = qbi::vlen (d) > 160.0f;
		if (QI (t0))
		{
			return damage;
		}
		t0 = qc::VR_AGPar_MonsterMeets (targ, attacker);
		if (QI (t0))
			goto s673335;
		G->vr_agpar_why = qstr::missed_its_weapon;
		qc::VR_AG_Log (
		    game::Str (QI (bi::sprintf (qstr::parry_none_s_s_blow_missed, E (attacker)->classname.bits ()).bits ())));
		return damage;
	}
	return damage;
s673335:
	t0 = qc::VR_AGPar_Able (targ, attacker);
	if (!QI (t0))
	{
		qc::VR_AG_Log (game::Str (
		    QI (bi::sprintf (qstr::parry_none_s_s_blow_on, E (attacker)->classname.bits (), G->vr_agpar_why).bits ())));
		return damage;
	}
	return qc::VR_AGPar_Parried (targ, attacker, h, damage);
}

// vr_armedgrunt_parry.qc:935
float VR_AGPar_HandParries (Ent g_, Ent pl, float h)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGPar_HandParries);
	float t1 = F (77507); // (read before written on a path: the VM's slot)
	int b;
	{
		const SelfScope selfScope (pl);
		b = qc::VR_Blow (game::self (), h).ofs ();
	}
	float lenient = E (b)->mh_lenient > 0.0f ? E (b)->mh_lenient : 1.0f;
	float t0 = !E (b)->mh_fresh;
	if (!QI (t0))
	{
		t1 = E (b)->mh_dt <= 0.0f;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = E (b)->mh_thing == qk::VR_MTHING_NONE;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = E (b)->mh_fast;
		float t2 = qc::VR_Melee_MinSpeed () * lenient;
		t1 = t1 < t2;
	}
	if (t0 || t1)
	{
		return 0.0f;
	}
	if (qbi::cvar_hget (G->cvarh_vr_agrunt_parry_strikes_only) && !qc::VR_AG_HandStrikes (pl, h))
	{
		// (an open hand reaching for its weapon: no blow to parry, VR_AGPar_Frame)
		return 0.0f;
	}
	if (qc::VR_AGPar_PlayerMeets (g_, pl, h, glm::vec3 (0.0f, 0.0f, 0.0f)) >= 0.0f && qc::VR_AGPar_Able (g_, pl))
	{
		qc::VR_AGPar_Parried (g_, pl, h, 0.0f);
		G->vr_agpar_now = 0.0f;
		return 1.0f;
	}
	return 0.0f;
}

// vr_armedgrunt_parry.qc:960
float VR_AGPar_Marked (Ent g_, Ent pl, float h)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGPar_Marked);
	return (E (g_)->vr_agpar_by == pl) && (E (g_)->vr_agpar_hand == (h + 1.0f)) &&
	       ((G->time - E (g_)->vr_agpar_last) < qk::VR_AGPAR_MARK);
}

// vr_armedgrunt_parry.qc:968
float VR_AG_StrikeFrame (Ent g_, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_StrikeFrame);
	float parry, h, r;
	int t1 = I (87306); // (read before written on a path: the VM's slot)
	int pl, t0;
	t0 = QI (QCPP_ENOT (E (g_)->vr_ag_prop));
	if (!t0)
	{
		t1 = QI (p != E (g_)->vr_ag_prop);
	}
	if (QF (t0) || QF (t1))
	{
		// (once a frame: both its weapons are tested)
		return 0.0f;
	}
	parry = qbi::cvar_hget (G->cvarh_vr_agrunt_parry);
	pl = bi::find (G->world, fld::classname, qstr::player).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!pl)
			break;
		t0 = QI (E (pl)->health > 0.0f);
		if (t0)
		{
			t1 = QI (qbi::vlen (E (pl)->origin - E (g_)->origin) < 160.0f);
		}
		if (QF (t0) && QF (t1))
		{
			// (a player's blow may move things: the throw scan looks for itself)
			G->vr_ags_quiet = G->world;
			h = 0.0f;
			for (;;)
			{
				frame.loop ();
				if (!(h < 2.0f))
					break;
				t0 = QI (qc::VR_AGPar_Marked (g_, Ent (pl), h));
				t1 = QI (QF (t0) != 0.0f);
				if (!t1)
				{
					F (OFS_RETURN) = qc::VR_AG_BladeMarked (g_, Ent (pl), h);
				}
				if (QF (t0) || F (OFS_RETURN))
				{
				}
				else
				{
					r = qc::VR_AG_BlowOnWeapon (g_, Ent (pl), h, glm::vec3 (0.0f, 0.0f, 0.0f));
					if (r == qk::VR_AG_STRIKE_DISARM)
					{
						return 1.0f;
					}
					if (r == qk::VR_AG_STRIKE_BLADE)
					{
						// (stopped on its blade)
					}
					else
					{
						if (r == qk::VR_AG_STRIKE_PARRY)
						{
							qc::VR_AGPar_Parried (g_, Ent (pl), h, 0.0f);
							G->vr_agpar_now = 0.0f;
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
								goto s673508;
							}
						}
						if (!E (g_)->vr_ag_prop)
						{
							// (its last strength spent on the parry)
							return 1.0f;
						}
					}
				}
			s673508:
				h = h + 1.0f;
			}
		}
		pl = bi::find (Ent (pl), fld::classname, qstr::player).ofs ();
	}
	return 0.0f;
}

// vr_armedgrunt_parry.qc:1026
void VR_AGPar_Frame (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGPar_Frame);
	if (!QI (bi::agparry (g_)))
	{
		qc::VR_AGPar_FrameQC (g_);
	}
}

// vr_armedgrunt_parry.qc:1035
void VR_AGPar_FrameQC (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGPar_FrameQC);
	float t1 = F (77582); // (read before written on a path: the VM's slot)
	int ternary_77561;
	glm::vec3 ternary_77565;
	if (!QI (qc::VR_AGPar_Guards (g_)))
	{
		g_.set (&qfields::vr_agpar_w, 0.0f);
		g_.set (&qfields::vr_agpar_since, 0.0f);
		return;
	}
	float mu = qc::VRMetersToUnits ();
	// (its guard: the preventive and wind-up parries, vr_armedgrunt_guard.qc)
	float guard = qc::VR_AGG_Frame (game::self (), g_);
	float t0 = guard != qk::VR_AGG_RAISED;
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
		int near_ = bi::find (G->world, fld::classname, qstr::player).ofs ();
		while (frame.turn ())
		{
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
			near_ = bi::find (Ent (near_), fld::classname, qstr::player).ofs ();
		}
		if (!near_)
		{
			g_.set (&qfields::vr_agpar_since, 0.0f);
			return;
		}
	}
	float react = qbi::cvar_hget (G->cvarh_vr_agrunt_react_parry);
	qc::VR_AGP_Body (g_);
	glm::vec3 v0 = E (g_)->origin;
	glm::vec3 chest = v0 + qc::VR_AGP_ToWorld (qc::VR_AGPar_Chest (g_));
	int by = G->world.ofs ();
	glm::vec3 at = glm::vec3 (0.0f, 0.0f, 0.0f);
	float byHand = -1.0f;
	float bestD = 100000.0f;
	int pl = bi::find (G->world, fld::classname, qstr::player).ofs ();
	while (frame.turn () && pl)
	{
		t0 = E (pl)->health > 0.0f;
		if (QI (t0))
		{
			t1 = qbi::vlen (E (pl)->origin - E (g_)->origin) < 160.0f;
		}
		if (t0 && t1)
		{
			float h = 0.0f;
			while (frame.turn () && (h < 2.0f))
			{
				F (OFS_RETURN) = qc::VR_Melee_Thing (Ent (pl), h);
				if (F (OFS_RETURN) == qk::VR_MTHING_NONE)
				{
				}
				else
				{
					glm::vec3 hp = (E (pl)->handpos * float (h != qk::cVR_OffHand)) +
					               (E (pl)->offhandpos * float (h == qk::cVR_OffHand));
					glm::vec3 tip = h == qk::VR_HAND_FIELD ? E (pl)->muzzlepos : E (pl)->offmuzzlepos;
					if (qc::VRIsHandEmpty (Ent (pl), h) || (qbi::vlen (tip - hp) > 48.0f))
					{
						tip = hp;
					}
					t1 = qbi::cvar_hget (G->cvarh_vr_agrunt_parry_strikes_only) && !qc::VR_AG_HandStrikes (Ent (pl), h);
					if (QI (t1))
					{
						// (its way)
					}
					else
					{
						glm::vec3 hv = qc::VRGetEntHandVelU (Ent (pl), h);
						float sp = qbi::cvar_hget (G->cvarh_vr_agrunt_parry_strikes_only) != 0.0f
						               ? qc::VR_AG_SwingSpeed (Ent (pl), h)
						               : qbi::vlen (hv) / mu;
						float need = qk::VR_AGPAR_SWING;
						t1 = qc::VRIsHandEmpty (Ent (pl), h);
						if (t1 != 0.0f)
						{
							F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_agrunt_parry_strikes_only);
						}
						if (t1 && F (OFS_RETURN))
						{
							// (a punch: the melee's least blow)
							need = qc::VR_Melee_MinSpeed ();
						}
						glm::vec3 ahead = tip + (hv * 0.25f);
						float dNow = qbi::vlen (tip - chest);
						float dWay = qc::VR_AG_SegDist (tip, ahead, chest, chest);
						int ternary_77536 = qbi::cvar_hget (G->cvarh_vr_agrunt_parry_strikes_only) != 0.0f
						                        ? QI ((sp >= need) && (dNow < 30.0f))
						                        : QI (dNow < 30.0f);
						float near__77535 = QF (ternary_77536);
						t1 = near__77535 || ((sp >= need) && (dWay < 40.0f) && (qdot (chest - tip, hv) > 0.0f));
						if (QI (t1))
						{
							t1 = dNow < bestD;
							if (QI (t1))
							{
								bestD = dNow;
								by = pl;
								byHand = h;
								at = (hp + tip) * 0.5f;
							}
						}
					}
				}
				h = h + 1.0f;
			}
		}
		pl = bi::find (Ent (pl), fld::classname, qstr::player).ofs ();
	}
	RadiusList inRange = (G->time - G->vr_melee_begun_last) < 1.5f ? RadiusList (E (g_)->origin, 170.0f)
	                                                               : RadiusList::none ();
	int m = inRange.next ();
	while (frame.turn () && m)
	{
		t1 = (float)((int)E (m)->flags & (int)qk::FL_MONSTER) && (m != g_.ofs ()) && (E (m)->health > 0.0f) &&
		     (E (m)->enemy == g_) && (E (m)->vr_melee_begun > 0.0f) && ((G->time - E (m)->vr_melee_begun) < 1.5f);
		if (QI (t1))
		{
			F (OFS_RETURN) = qc::VR_Parry_MeleeMonster (Ent (m));
		}
		if (t1 && F (OFS_RETURN))
		{
			float dm = qbi::vlen (E (m)->origin - E (g_)->origin);
			if (dm < bestD)
			{
				bestD = dm;
				by = m;
				byHand = -1.0f;
				if (E (m)->vr_ag && E (m)->vr_ag_prop.bits ())
				{
					qc::VR_AG_WeaponLine (E (m)->vr_ag_prop);
					at = (G->vr_ag_wa + G->vr_ag_wb) * 0.5f;
				}
				else
				{
					glm::vec3 tm = chest - E (m)->origin;
					tm.z = 0.0f;
					glm::vec3 v3 = E (m)->origin;
					QSETV (OFS_RETURN, qbi::normalize (tm));
					v3 = v3 + (QV (OFS_RETURN) * qbi::max_ (8.0f, E (m)->maxs.x));
					at = v3 + (glm::vec3 (0.0f, 0.0f, 1.0f) *
					           (E (m)->mins.z + ((E (m)->maxs.z - E (m)->mins.z) * 0.600000024f)));
				}
			}
		}
		m = inRange.next ();
	}
	float t2 = E (g_)->vr_agg_pl.bits ();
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
		int gp = E (g_)->vr_agg_pl.ofs ();
		float gh = E (g_)->vr_agg_hand != 0.0f ? E (g_)->vr_agg_hand - 1.0f : qk::cVR_MainHand;
		glm::vec3 ghp = (E (gp)->handpos * float (gh != 0.0f)) + (E (gp)->offhandpos * float (gh == 0.0f));
		glm::vec3 gtip = gh == qk::VR_HAND_FIELD ? E (gp)->muzzlepos : E (gp)->offmuzzlepos;
		t2 = qc::VRIsHandEmpty (Ent (gp), gh);
		t2 = t2 || float ((t2 != 0.0f) || (qbi::vlen (gtip - ghp) > 48.0f));
		if (QI (t2))
		{
			gtip = ghp;
		}
		by = gp;
		at = (ghp + gtip) * 0.5f;
	}
	if (by)
	{
		t2 = react || (guard == 2.0f);
	}
	if (QF (by) && t2 && qc::VR_AGPar_Able (g_, Ent (by)))
	{
		if (guard == 2.0f)
		{
			g_.set (&qfields::vr_agpar_since, E (g_)->vr_agg_from);
			QSETF (g_, fld::vr_agpar_ready, 673884, E (g_)->vr_agg_from);
		}
		else
		{
			if (!E (g_)->vr_agpar_since || ((G->time - E (g_)->vr_agpar_seen) > 0.349999994f))
			{
				g_.set (&qfields::vr_agpar_since, G->time);
				float cat = 0.0f;
				if (byHand >= 0.0f)
				{
					cat = qc::VR_AGG_Cat (Ent (by), byHand);
				}
				t2 = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_parry_chance));
				float t3 = qbi::min_ (1.0f, t2 * qc::VR_AGPar_SkillChance ());
				float chance = qc::VR_AGG_Odds (t3, byHand >= 0.0f ? qc::VR_AGG_Mult (cat, 0.0f) : 1.0f);
				t2 = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_parry_react));
				float rt = t2 + (qbi::random () * qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_parry_react_rand)));
				t2 = rt * qc::VR_AGPar_SkillReact ();
				rt = t2 * (byHand >= 0.0f ? qc::VR_AGG_Mult (cat, 1.0f) : 1.0f);
				g_.set (&qfields::vr_agpar_ready, qbi::random () < chance ? G->time + rt : -1.0f);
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
		}
		g_.set (&qfields::vr_agpar_seen, G->time);
		g_.set (&qfields::vr_agpar_tby, Ent (by));
		glm::vec3 tl = qc::VR_AGP_ToLocal (at - E (g_)->origin);
		// Damp small tracking corrections, retaining full response to a swing.
		if (E (g_)->vr_agpar_w > 0.00999999978f)
		{
			glm::vec3 v6 = E (g_)->vr_agpar_t;
			glm::vec3 v7 = tl - E (g_)->vr_agpar_t;
			const float rate = 6.f + 8.f * qc::VR_Smooth (glm::dot (v7, v7) / 36.f);
			ternary_77565 = v6 + (v7 * qbi::min_ (1.f, G->frametime * rate));
		}
		else
		{
			ternary_77565 = tl;
		}
		g_.set (&qfields::vr_agpar_t, ternary_77565);
	}
	float up = (E (g_)->vr_agpar_ready > 0.0f) && (G->time >= E (g_)->vr_agpar_ready) &&
	           ((G->time - E (g_)->vr_agpar_seen) < 0.349999994f) && qc::VR_AGPar_Able (g_, E (g_)->vr_agpar_tby);
	if (!up && ((G->time - E (g_)->vr_agpar_seen) >= 0.349999994f))
	{
		g_.set (&qfields::vr_agpar_since, 0.0f);
	}
	float ternary_77569 = up != 0.0f ? 1.0f : 0.0f;
	float ternary_77570 = up != 0.0f ? 9.0f : (qc::VR_AG_Striking (g_) != 0.0f ? qk::VR_AGPAR_OWN_DROP : 3.0f);
	g_.set (&qfields::vr_agpar_w, qc::VR_AGP_Ease (E (g_)->vr_agpar_w, ternary_77569, ternary_77570));
}

// vr_armedgrunt_parry.qc:1203
void VR_AGPar_Pose (Ent g_, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGPar_Pose);
	float w = E (g_)->vr_agpar_w;
	if (((w <= 0.0f) || QCPP_ENOT (p)) || p != E (g_)->vr_ag_prop)
	{
		return;
	}
	glm::vec3 chest = qc::VR_AGPar_Chest (g_);
	glm::vec3 d = E (g_)->vr_agpar_t - chest;
	if (qbi::vlen (d) < 1.0f)
	{
		d = glm::vec3 (1.0f, 0.0f, 0.0f);
	}
	d = qbi::normalize (d);
	// (in front of it)
	d.x = qbi::max_ (d.x, 0.349999994f);
	d = qbi::normalize (d);
	glm::vec3 mid = chest + (d * 17.0f);
	mid.x = qbi::max_ (mid.x, chest.x + 6.0f);
	mid.z = qbi::min_ (chest.z + 16.0f, qbi::max_ (chest.z - 16.0f, mid.z));
	glm::vec3 up = glm::vec3 (0.0f, 0.0f, 1.0f) - (d * d.z);
	up = qbi::vlen (up) > 0.00999999978f ? qbi::normalize (up) : glm::vec3 (0.0f, 0.0f, 1.0f);
	// (to its left)
	glm::vec3 across = qc::VR_Cross (glm::vec3 (0.0f, 0.0f, 1.0f), d);
	across = qbi::vlen (across) > 0.00999999978f ? qbi::normalize (across) : glm::vec3 (0.0f, 1.0f, 0.0f);
	float high = qc::VR_Smooth ((d.z - 0.150000006f) / 0.449999988f);
	glm::vec3 a = qbi::normalize ((up * (1.0f - high)) + (across * (high + (0.300000012f * (1.0f - high)))));
	float cls_ = qc::VR_AG_Class (E (p)->weapon);
	if ((cls_ != VR_AG_CLASS_MELEE) && (cls_ != VR_AG_CLASS_FISTS))
	{
		a = qbi::normalize (across + (glm::vec3 (0.0f, 0.0f, 0.270000011f) * (1.0f - high)));
		mid = chest + (d * 12.0f);
		mid.x = qbi::max_ (mid.x, chest.x + 8.0f);
		// Use the same continuous high-guard blend as the barrel. Switching
		// limits at halfway popped the hands roughly ten units in one tick.
		mid.z = qbi::min_ (chest.z - 5.f + 19.f * high, qbi::max_ (chest.z - 12.0f, mid.z));
	}
	QSETV (OFS_RETURN, qc::weaponmuzzle (p));
	float len = qbi::min_ (40.0f, qbi::max_ (8.0f, qbi::vlen (QV (OFS_RETURN) - E (p)->origin)));
	glm::vec3 grip = mid - (a * ((len * 0.5f) - 4.0f));
	glm::vec3 edge = d - (a * qdot (d, a));
	edge = qbi::vlen (edge) > 0.00999999978f ? qbi::normalize (edge) : glm::vec3 (1.0f, 0.0f, 0.0f);
	qc::VR_AGP_Body (g_);
	G->vr_agp_v = (G->vr_agp_v * (1.0f - w)) + (grip * w);
	G->vr_agp_wr = G->vr_agp_wr * (1.0f - w);
	QSETV (OFS_RETURN, qc::VR_AGP_ToWorld (a));
	G->vr_agp_fw = qc::VR_AGP_Nlerp (G->vr_agp_fw, QV (OFS_RETURN), w);
	QSETV (OFS_RETURN, qc::VR_AGP_ToWorld (edge));
	G->vr_agp_up = qc::VR_AGP_Nlerp (G->vr_agp_up, QV (OFS_RETURN), w);
	G->vr_agp_up = G->vr_agp_up - (G->vr_agp_fw * qdot (G->vr_agp_up, G->vr_agp_fw));
	G->vr_agp_up = qbi::vlen (G->vr_agp_up) > 0.00999999978f ? qbi::normalize (G->vr_agp_up) : glm::vec3 (0.0f, 0.0f, 1.0f);
	G->vr_agp_wo = G->vr_agp_wo * (1.0f - w);
	// (VR_AGPar_Meet: the weapon put there after the pose's last word)
	G->vr_agpar_mid = mid;
	G->vr_agpar_mw = w;
}

// vr_armedgrunt_parry.qc:1262
glm::vec3 VR_AGPar_Meet (Ent g_, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGPar_Meet);
	float w = G->vr_agpar_mw;
	G->vr_agpar_mw = 0.0f;
	if ((w <= 0.0f) || QCPP_ENOT (p))
	{
		return glm::vec3 (0.0f, 0.0f, 0.0f);
	}
	// (its line as the game has it: as placed and turned this frame)
	qc::VR_AG_WeaponLine (p);
	qc::VR_AGP_Body (g_);
	glm::vec3 wa = qc::VR_AGP_ToLocal (G->vr_ag_wa - E (g_)->origin);
	glm::vec3 wb = qc::VR_AGP_ToLocal (G->vr_ag_wb - E (g_)->origin);
	glm::vec3 err = G->vr_agpar_mid - ((wa + wb) * 0.5f);
	glm::vec3 ax = wb - wa;
	if (qbi::vlen (ax) > 0.00999999978f)
	{
		ax = qbi::normalize (ax);
		err = err - (ax * qdot (err, ax));
	}
	if (qbi::vlen (err) > qk::VR_AGPAR_AIM_MAX)
	{
		err = qbi::normalize (err) * qk::VR_AGPAR_AIM_MAX;
	}
	return err * w;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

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
