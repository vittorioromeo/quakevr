// vr_armedgrunt_guard.cpp -- the game code of QuakeC's vr_armedgrunt_guard.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr_armedgrunt.h"
#include "decls/base.h"
#include "decls/vr_armedgrunt_play.h"
#include "decls/vr_armedgrunt_pose.h"
#include "decls/vr_melee.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "gview/vr_armedgrunt_guard.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int vr_agg_until = 936;
constexpr int classname = 28;
constexpr int vr_agg_next = 938;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_AGG_Cat = 20298;
constexpr int VR_AGG_ThreatHand = 20299;
constexpr int VR_AGG_Mult = 20300;
constexpr int VR_AGG_Odds = 20301;
constexpr int VR_AGG_Rand = 20302;
constexpr int VR_AGG_RaisedHand = 20303;
constexpr int VR_AGG_Roll = 20304;
constexpr int VR_AGG_Drop = 20305;
constexpr int VR_AGG_ReadReach = 20306;
constexpr int VR_AGG_Frame = 20307;
constexpr int VR_AGG_HoldFire = 20308;
constexpr int VR_AGG_Label = 20309;
constexpr int VR_AG_ThinkLod = 20310;
constexpr int VR_AG_ThinkLodKeep = 20311;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm guard_dropped_recovering_2f_s {71957}; // "guard: dropped, recovering %.2f s"
constexpr game::StrImm guard_raised_for_2f_s {71958}; // "guard: raised for %.2f s"
constexpr game::StrImm guard_s_not_raised_chance_2f {71955}; // "guard: %s: not raised (chance %.2f, rolled %.2f)"
constexpr game::StrImm guard_s_raised_in_2f_s {71956}; // "guard: %s: raised in %.2f s (chance %.2f, rolled %.2f)"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm preparry {71959}; // "preparry"
constexpr game::StrImm recovering_2f_s {71962}; // "recovering %.2f s"
constexpr game::StrImm s_2f_s {71961}; // "%s %.2f s"
constexpr game::StrImm s_in_2f_s {71960}; // "%s in %.2f s"
constexpr game::StrImm windup {61257}; // "windup"
constexpr game::StrImm you_up_close {71953}; // "you up close"
constexpr game::StrImm your_wind_up {71954}; // "your wind-up"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_armedgrunt_guard.qc:56
float VR_AGG_Cat (Ent pl, float h)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGG_Cat);
	float t, ternary, t0;
	// float t = VR_Melee_Thing(pl, h);
	t = qc::VR_Melee_Thing (pl, h);
	// if(t == VR_MTHING_NONE)
	if (t == qk::VR_MTHING_NONE)
	{
		// return -1;
		return -1.0f;
	}
	// if(t == VR_MTHING_GUN)
	if (t == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// return VR_AGG_CAT_GUN;
		return qk::VR_AGG_CAT_GUN;
	}
	// if(t == VR_MTHING_CLUB)
	if (t == qk::VR_MTHING_CLUB)
	{
		// return VR_AGG_CAT_PROP;
		return qk::VR_AGG_CAT_PROP;
	}
	// if(t == VR_MTHING_FIST)
	if (t == G->cVR_OffHand)
	{
		// if(!VRIsHandEmpty(pl, h))
		t0 = qc::VRIsHandEmpty (pl, h);
		if (!QI (t0))
		{
			// return VR_AGG_CAT_PROP; // (a carried thing)
			return qk::VR_AGG_CAT_PROP;
		}
		// return VR_AG_HandStrikes(pl, h) ? VR_AGG_CAT_FIST : -1;
		t0 = qc::VR_AG_HandStrikes (pl, h) != 0.0f;
		if (QI (t0))
		{
			ternary = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
			return ternary;
		}
		ternary = -1.0f;
		return ternary;
	}
	// return VR_AGG_CAT_MELEE;
	return 0.0f;
}

// vr_armedgrunt_guard.qc:83
float VR_AGG_ThreatHand (Ent pl)
{
	const FnFrame frame (fnum::VR_AGG_ThreatHand);
	float best, bestRank, h, c;
	// float best = 0;
	best = 0.0f;
	// float bestRank = 100;
	bestRank = 100.0f;
	// for(h = 0; h < 2; h++)
	h = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(h < 2.0f))
			break;
		// float c = VR_AGG_Cat(pl, h);
		c = qc::VR_AGG_Cat (pl, h);
		// if(c >= 0 && c < bestRank)
		if ((c >= 0.0f) && (c < bestRank))
		{
			// bestRank = c;
			bestRank = c;
			// best = h + 1;
			best = h + 1.0f;
		}
		// }
		h = h + 1.0f;
	}
	// return best;
	return best;
}

// vr_armedgrunt_guard.qc:101
float VR_AGG_Mult (float cat, float k)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGG_Mult);
	float v;
	// if(cat == VR_AGG_CAT_MELEE)
	if (cat == G->cVR_OffHand)
	{
		// if(k == VR_AGG_M_CHANCE) { v = cvar_hget(cvarh_vr_agrunt_pcat_melee_chance); }
		if (k == G->cVR_OffHand)
		{
			v = qbi::cvar_hget (G->cvarh_vr_agrunt_pcat_melee_chance);
			// else if(k == VR_AGG_M_DELAY) { v = cvar_hget(cvarh_vr_agrunt_pcat_melee_delay); }
		}
		else if (k == G->TRUE_)
		{
			v = qbi::cvar_hget (G->cvarh_vr_agrunt_pcat_melee_delay);
			// else if(k == VR_AGG_M_GUARD) { v = cvar_hget(cvarh_vr_agrunt_pcat_melee_guard); }
		}
		else if (k == G->VR_ATT_DAGGER_)
		{
			v = qbi::cvar_hget (G->cvarh_vr_agrunt_pcat_melee_guard);
			// else if(k == VR_AGG_M_RANGE) { v = cvar_hget(cvarh_vr_agrunt_pcat_melee_range); }
		}
		else if (k == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
		{
			v = qbi::cvar_hget (G->cvarh_vr_agrunt_pcat_melee_range);
			// else if(k == VR_AGG_M_WINDUP) { v = cvar_hget(cvarh_vr_agrunt_pcat_melee_windup); }
		}
		else if (k == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
		{
			v = qbi::cvar_hget (G->cvarh_vr_agrunt_pcat_melee_windup);
			// else { v = cvar_hget(cvarh_vr_agrunt_pcat_melee_pre); }
		}
		else
		{
			v = qbi::cvar_hget (G->cvarh_vr_agrunt_pcat_melee_pre);
			// else if(cat == VR_AGG_CAT_GUN)
		}
	}
	else if (cat == G->TRUE_)
	{
		// if(k == VR_AGG_M_CHANCE) { v = cvar_hget(cvarh_vr_agrunt_pcat_gun_chance); }
		if (k == G->cVR_OffHand)
		{
			v = qbi::cvar_hget (G->cvarh_vr_agrunt_pcat_gun_chance);
			// else if(k == VR_AGG_M_DELAY) { v = cvar_hget(cvarh_vr_agrunt_pcat_gun_delay); }
		}
		else if (k == G->TRUE_)
		{
			v = qbi::cvar_hget (G->cvarh_vr_agrunt_pcat_gun_delay);
			// else if(k == VR_AGG_M_GUARD) { v = cvar_hget(cvarh_vr_agrunt_pcat_gun_guard); }
		}
		else if (k == G->VR_ATT_DAGGER_)
		{
			v = qbi::cvar_hget (G->cvarh_vr_agrunt_pcat_gun_guard);
			// else if(k == VR_AGG_M_RANGE) { v = cvar_hget(cvarh_vr_agrunt_pcat_gun_range); }
		}
		else if (k == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
		{
			v = qbi::cvar_hget (G->cvarh_vr_agrunt_pcat_gun_range);
			// else if(k == VR_AGG_M_WINDUP) { v = cvar_hget(cvarh_vr_agrunt_pcat_gun_windup); }
		}
		else if (k == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
		{
			v = qbi::cvar_hget (G->cvarh_vr_agrunt_pcat_gun_windup);
			// else { v = cvar_hget(cvarh_vr_agrunt_pcat_gun_pre); }
		}
		else
		{
			v = qbi::cvar_hget (G->cvarh_vr_agrunt_pcat_gun_pre);
			// else if(cat == VR_AGG_CAT_PROP)
		}
	}
	else if (cat == G->VR_ATT_DAGGER_)
	{
		// if(k == VR_AGG_M_CHANCE) { v = cvar_hget(cvarh_vr_agrunt_pcat_prop_chance); }
		if (k == G->cVR_OffHand)
		{
			v = qbi::cvar_hget (G->cvarh_vr_agrunt_pcat_prop_chance);
			// else if(k == VR_AGG_M_DELAY) { v = cvar_hget(cvarh_vr_agrunt_pcat_prop_delay); }
		}
		else if (k == G->TRUE_)
		{
			v = qbi::cvar_hget (G->cvarh_vr_agrunt_pcat_prop_delay);
			// else if(k == VR_AGG_M_GUARD) { v = cvar_hget(cvarh_vr_agrunt_pcat_prop_guard); }
		}
		else if (k == G->VR_ATT_DAGGER_)
		{
			v = qbi::cvar_hget (G->cvarh_vr_agrunt_pcat_prop_guard);
			// else if(k == VR_AGG_M_RANGE) { v = cvar_hget(cvarh_vr_agrunt_pcat_prop_range); }
		}
		else if (k == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
		{
			v = qbi::cvar_hget (G->cvarh_vr_agrunt_pcat_prop_range);
			// else if(k == VR_AGG_M_WINDUP) { v = cvar_hget(cvarh_vr_agrunt_pcat_prop_windup); }
		}
		else if (k == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
		{
			v = qbi::cvar_hget (G->cvarh_vr_agrunt_pcat_prop_windup);
			// else { v = cvar_hget(cvarh_vr_agrunt_pcat_prop_pre); }
		}
		else
		{
			v = qbi::cvar_hget (G->cvarh_vr_agrunt_pcat_prop_pre);
			// else
			// if(k == VR_AGG_M_CHANCE) { v = cvar_hget(cvarh_vr_agrunt_pcat_fist_chance); }
		}
	}
	else if (k == G->cVR_OffHand)
	{
		v = qbi::cvar_hget (G->cvarh_vr_agrunt_pcat_fist_chance);
		// else if(k == VR_AGG_M_DELAY) { v = cvar_hget(cvarh_vr_agrunt_pcat_fist_delay); }
	}
	else if (k == G->TRUE_)
	{
		v = qbi::cvar_hget (G->cvarh_vr_agrunt_pcat_fist_delay);
		// else if(k == VR_AGG_M_GUARD) { v = cvar_hget(cvarh_vr_agrunt_pcat_fist_guard); }
	}
	else if (k == G->VR_ATT_DAGGER_)
	{
		v = qbi::cvar_hget (G->cvarh_vr_agrunt_pcat_fist_guard);
		// else if(k == VR_AGG_M_RANGE) { v = cvar_hget(cvarh_vr_agrunt_pcat_fist_range); }
	}
	else if (k == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		v = qbi::cvar_hget (G->cvarh_vr_agrunt_pcat_fist_range);
		// else if(k == VR_AGG_M_WINDUP) { v = cvar_hget(cvarh_vr_agrunt_pcat_fist_windup); }
	}
	else if (k == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		v = qbi::cvar_hget (G->cvarh_vr_agrunt_pcat_fist_windup);
		// else { v = cvar_hget(cvarh_vr_agrunt_pcat_fist_pre); }
	}
	else
	{
		v = qbi::cvar_hget (G->cvarh_vr_agrunt_pcat_fist_pre);
		// return max(0, v);
	}
	return qbi::max_ (0.0f, v);
}

// vr_armedgrunt_guard.qc:144
float VR_AGG_Odds (float c, float m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGG_Odds);
	float t0;
	// c = min(1, max(0, c));
	c = qbi::min_ (1.0f, qbi::max_ (0.0f, c));
	// if(c >= 1 || c <= 0)
	if ((c >= 1.0f) || (c <= 0.0f))
	{
		// return c;
		return c;
	}
	// return 1 - pow(1 - c, max(0, m));
	t0 = 1.0f - c;
	F (OFS_RETURN) = qbi::max_ (0.0f, m);
	t0 = 1.0f - bi::pow (t0, F (OFS_RETURN));
	return t0;
}

// vr_armedgrunt_guard.qc:154
float VR_AGG_Rand (float lo, float hi)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGG_Rand);
	float t0, t1;
	// float(float lo, float hi) VR_AGG_Rand = { return max(0, lo) + random() * max(0, hi - lo); };
	t0 = qbi::max_ (0.0f, lo);
	F (OFS_RETURN) = qbi::random ();
	F (OFS_PARM0) = 0.0f;
	F (OFS_PARM1) = hi - lo;
	t1 = F (OFS_RETURN);
	QCPP_BUILTIN (674508, 2, 58); // max
	return t0 + (t1 * F (OFS_RETURN));
}

// vr_armedgrunt_guard.qc:158
float VR_AGG_RaisedHand (Ent g_, Ent pl, float h, float m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGG_RaisedHand);
	float mu, shoulders, ahead, side, t1, t6;
	glm::vec3 head, hp, fw, ternary, rt, rel, v3;
	// float mu = VRMetersToUnits();
	mu = qc::VRMetersToUnits ();
	// vector head = VRGetHeadPos(pl);
	head = qc::VRGetHeadPos (pl);
	// vector hp = VRGetEntHandPos(pl, h);
	hp = (E (pl)->handpos * float (h != G->cVR_OffHand)) + (E (pl)->offhandpos * float (h == G->cVR_OffHand));
	// vector fw = g.origin - head;
	fw = E (g_)->origin - head;
	// fw_z = 0;
	fw.z = 0.0f;
	// fw = vlen(fw) > 0.1 ? normalize(fw) : '1 0 0';
	t1 = qbi::vlen (fw) > 0.100000001f;
	if (QI (t1))
	{
		v3 = qbi::normalize (fw);
		ternary = v3;
	}
	else
	{
		ternary = glm::vec3 (1.0f, 0.0f, 0.0f);
	}
	fw = ternary;
	// vector rt = VR_Cross(fw, '0 0 1');
	rt = qc::VR_Cross (fw, glm::vec3 (0.0f, 0.0f, 1.0f));
	// vector rel = hp - head;
	rel = hp - head;
	// float shoulders = head_z - VR_AGG_SHOULDER * mu;
	shoulders = head.z - (qk::VR_AGG_SHOULDER * mu);
	// if(hp_z - shoulders >= cvar_hget(cvarh_vr_agrunt_windup_high) * m * mu)
	t1 = hp.z - shoulders;
	t6 = qbi::cvar_hget (G->cvarh_vr_agrunt_windup_high) * m;
	t6 = t6 * mu;
	if (t1 >= t6)
	{
		// return TRUE; // (overhead)
		return G->TRUE_;
	}
	// if(rel_z < -cvar_hget(cvarh_vr_agrunt_windup_low) * mu)
	t1 = 0.0f - qbi::cvar_hget (G->cvarh_vr_agrunt_windup_low);
	if (rel.z < (t1 * mu))
	{
		// return FALSE; // (low: at rest)
		return 0.0f;
	}
	// float ahead = rel * fw;
	ahead = qdot (rel, fw);
	// float side = fabs(rel * rt);
	side = qbi::fabs (qdot (rel, rt));
	// if(side >= cvar_hget(cvarh_vr_agrunt_windup_side) * m * mu && ahead <= cvar_hget(cvarh_vr_agrunt_windup_ahead) * mu)
	t1 = qbi::cvar_hget (G->cvarh_vr_agrunt_windup_side) * m;
	t1 = side >= (t1 * mu);
	if (QI (t1))
	{
		t6 = qbi::cvar_hget (G->cvarh_vr_agrunt_windup_ahead) * mu;
		t6 = ahead <= t6;
	}
	if (t1 && t6)
	{
		// return TRUE; // (cocked to the side)
		return G->TRUE_;
	}
	// return ahead <= -cvar_hget(cvarh_vr_agrunt_windup_back) * m * mu; // (drawn back)
	t1 = 0.0f - qbi::cvar_hget (G->cvarh_vr_agrunt_windup_back);
	return ahead <= ((t1 * m) * mu);
}

// vr_armedgrunt_guard.qc:188
float VR_AGG_Roll (Ent g_, Ent pl, float h, float kind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGG_Roll);
	float cat, ternary, th, ternary_77506, pre, c, ternary_77509, m, ternary_77511, chance, dm, delay, ternary_77515,
	    roll, ternary_77519, t0, t1;
	int what, ternary_77518;
	// float cat = h >= 0 ? VR_AGG_Cat(pl, h) : -1;
	if (h >= 0.0f)
	{
		t0 = qc::VR_AGG_Cat (pl, h);
		ternary = t0;
	}
	else
	{
		ternary = -1.0f;
	}
	cat = ternary;
	// if(h < 0)
	if (h < 0.0f)
	{
		// float th = VR_AGG_ThreatHand(pl);
		th = qc::VR_AGG_ThreatHand (pl);
		// cat = th ? VR_AGG_Cat(pl, th - 1) : -1;
		if (th != 0.0f)
		{
			t0 = qc::VR_AGG_Cat (pl, th - 1.0f);
			ternary_77506 = t0;
		}
		else
		{
			ternary_77506 = -1.0f;
		}
		cat = ternary_77506;
	}
	// float pre = kind == VR_AGG_KIND_PRE;
	pre = kind == qk::VR_AGG_KIND_PRE;
	// float c = pre ? cvar_hget(cvarh_vr_agrunt_preparry_chance) : cvar_hget(cvarh_vr_agrunt_windup_chance);
	if (pre != 0.0f)
	{
		t0 = qbi::cvar_hget (G->cvarh_vr_agrunt_preparry_chance);
		ternary_77509 = t0;
	}
	else
	{
		ternary_77509 = qbi::cvar_hget (G->cvarh_vr_agrunt_windup_chance);
	}
	c = ternary_77509;
	// float m = VR_AGG_Mult(cat, VR_AGG_M_CHANCE) * (pre ? VR_AGG_Mult(cat, VR_AGG_M_PRE) : 1);
	t1 = qc::VR_AGG_Mult (cat, G->cVR_OffHand);
	if (pre != 0.0f)
	{
		t0 = qc::VR_AGG_Mult (cat, G->AID_LAVA_NAILS_);
		ternary_77511 = t0;
	}
	else
	{
		ternary_77511 = 1.0f;
	}
	m = t1 * ternary_77511;
	// float chance = VR_AGG_Odds(min(1, max(0, c) * VR_AGPar_SkillChance()), m);
	t0 = qbi::max_ (0.0f, c);
	t0 = t0 * qc::VR_AGPar_SkillChance ();
	chance = qc::VR_AGG_Odds (qbi::min_ (1.0f, t0), m);
	// float dm = VR_AGG_Mult(cat, VR_AGG_M_DELAY) * VR_AGPar_SkillReact();
	t0 = qc::VR_AGG_Mult (cat, qk::VR_AGG_M_DELAY);
	dm = t0 * qc::VR_AGPar_SkillReact ();
	// float delay = dm * (pre ? VR_AGG_Rand(cvar_hget(cvarh_vr_agrunt_preparry_delay_min), cvar_hget(cvarh_vr_agrunt_preparry_delay_max))
	if (pre != 0.0f)
	{
		t0 = qbi::cvar_hget (G->cvarh_vr_agrunt_preparry_delay_min);
		t0 = qc::VR_AGG_Rand (t0, qbi::cvar_hget (G->cvarh_vr_agrunt_preparry_delay_max));
		ternary_77515 = t0;
		// : VR_AGG_Rand(cvar_hget(cvarh_vr_agrunt_windup_delay_min), cvar_hget(cvarh_vr_agrunt_windup_delay_max)));
	}
	else
	{
		t0 = qbi::cvar_hget (G->cvarh_vr_agrunt_windup_delay_min);
		ternary_77515 = qc::VR_AGG_Rand (t0, qbi::cvar_hget (G->cvarh_vr_agrunt_windup_delay_max));
	}
	delay = dm * ternary_77515;
	// vr_agg_rolls = vr_agg_rolls + 1;
	G->vr_agg_rolls = G->vr_agg_rolls + 1.0f;
	// float roll = random();
	roll = qbi::random ();
	// string what = pre ? "you up close" : "your wind-up";
	if (pre != 0.0f)
	{
		ternary_77518 = qstr::you_up_close.id ();
	}
	else
	{
		ternary_77518 = qstr::your_wind_up.id ();
	}
	what = ternary_77518;
	// if(roll >= chance)
	if (roll >= chance)
	{
		// VR_AG_Log(sprintf("guard: %s: not raised (chance %.2f, rolled %.2f)", what, chance, roll));
		qc::VR_AG_Log (game::Str (QI (bi::sprintf (qstr::guard_s_not_raised_chance_2f, what, chance, roll).bits ())));
		// vr_agg_force_ok = FALSE;
		G->vr_agg_force_ok = G->cVR_OffHand;
		// return FALSE;
		return 0.0f;
	}
	// vr_agg_won = vr_agg_won + 1;
	G->vr_agg_won = G->vr_agg_won + 1.0f;
	// vr_agg_last_delay = delay;
	G->vr_agg_last_delay = delay;
	// vr_agg_force_ok = TRUE;
	G->vr_agg_force_ok = G->TRUE_;
	// g.vr_agg_state = VR_AGG_REACTING;
	g_.set (&qfields::vr_agg_state, qk::VR_AGG_REACTING);
	// g.vr_agg_kind = kind;
	g_.set (&qfields::vr_agg_kind, kind);
	// g.vr_agg_until = time + delay;
	g_.set (&qfields::vr_agg_until, G->time + delay);
	// g.vr_agg_pl = pl;
	g_.set (&qfields::vr_agg_pl, pl);
	// g.vr_agg_hand = h >= 0 ? h + 1 : VR_AGG_ThreatHand(pl);
	if (h >= 0.0f)
	{
		ternary_77519 = h + 1.0f;
	}
	else
	{
		ternary_77519 = qc::VR_AGG_ThreatHand (pl);
	}
	g_.set (&qfields::vr_agg_hand, ternary_77519);
	// VR_AG_Log(sprintf("guard: %s: raised in %.2f s (chance %.2f, rolled %.2f)", what, delay, chance, roll));
	qc::VR_AG_Log (game::Str (QI (bi::sprintf (qstr::guard_s_raised_in_2f_s, what, delay, chance, roll).bits ())));
	// return TRUE;
	return G->TRUE_;
}

// vr_armedgrunt_guard.qc:225
void VR_AGG_Drop (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGG_Drop);
	[[maybe_unused]] float cat;
	float th, ternary, ternary_77504, pre, r, ternary_77507, t0;
	int pl;
	// entity pl = g.vr_agg_pl;
	pl = E (g_)->vr_agg_pl.ofs ();
	// float th = pl ? VR_AGG_ThreatHand(pl) : 0;
	if (pl)
	{
		t0 = qc::VR_AGG_ThreatHand (Ent (pl));
		ternary = t0;
	}
	else
	{
		ternary = 0.0f;
	}
	th = ternary;
	// float cat = th ? VR_AGG_Cat(pl, th - 1) : -1;
	if (th != 0.0f)
	{
		t0 = qc::VR_AGG_Cat (Ent (pl), th - 1.0f);
		ternary_77504 = t0;
	}
	else
	{
		ternary_77504 = -1.0f;
	}
	cat = ternary_77504;
	// float pre = g.vr_agg_kind == VR_AGG_KIND_PRE;
	pre = E (g_)->vr_agg_kind == qk::VR_AGG_KIND_PRE;
	// float r = pre ? VR_AGG_Rand(cvar_hget(cvarh_vr_agrunt_preparry_recover_min), cvar_hget(cvarh_vr_agrunt_preparry_recover_max))
	if (pre != 0.0f)
	{
		t0 = qbi::cvar_hget (G->cvarh_vr_agrunt_preparry_recover_min);
		t0 = qc::VR_AGG_Rand (t0, qbi::cvar_hget (G->cvarh_vr_agrunt_preparry_recover_max));
		ternary_77507 = t0;
		// : VR_AGG_Rand(cvar_hget(cvarh_vr_agrunt_windup_recover_min), cvar_hget(cvarh_vr_agrunt_windup_recover_max));
	}
	else
	{
		t0 = qbi::cvar_hget (G->cvarh_vr_agrunt_windup_recover_min);
		ternary_77507 = qc::VR_AGG_Rand (t0, qbi::cvar_hget (G->cvarh_vr_agrunt_windup_recover_max));
	}
	r = ternary_77507;
	// vr_agg_last_recover = r;
	G->vr_agg_last_recover = r;
	// g.vr_agg_state = VR_AGG_RECOVERING;
	g_.set (&qfields::vr_agg_state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// g.vr_agg_until = time + r;
	g_.set (&qfields::vr_agg_until, G->time + r);
	// g.vr_agpar_ready = -1;
	g_.set (&qfields::vr_agpar_ready, -1.0f);
	// g.vr_agpar_since = 0;
	g_.set (&qfields::vr_agpar_since, 0.0f);
	// VR_AG_Log(sprintf("guard: dropped, recovering %.2f s", r));
	qc::VR_AG_Log (game::Str (QI (bi::sprintf (qstr::guard_dropped_recovering_2f_s, r).bits ())));
	// };
}

// vr_armedgrunt_guard.qc:244
float VR_AGG_ReadReach ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGG_ReadReach);
	float t0, t1, t2;
	// if(vr_agg_reach_at != time)
	if (G->vr_agg_reach_at != G->time)
	{
		// vr_agg_reach_at = time;
		G->vr_agg_reach_at = G->time;
		// vr_agg_reach = cvar_hget(cvarh_vr_agrunt_windup_range) *
		// max(max(VR_AGG_Mult(VR_AGG_CAT_MELEE, VR_AGG_M_RANGE), VR_AGG_Mult(VR_AGG_CAT_GUN, VR_AGG_M_RANGE)),
		t0 = qbi::cvar_hget (G->cvarh_vr_agrunt_windup_range);
		t1 = qc::VR_AGG_Mult (G->cVR_OffHand, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		F (OFS_RETURN) = qc::VR_AGG_Mult (G->TRUE_, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		F (OFS_RETURN) = qbi::max_ (t1, F (OFS_RETURN));
		// max(VR_AGG_Mult(VR_AGG_CAT_PROP, VR_AGG_M_RANGE), VR_AGG_Mult(VR_AGG_CAT_FIST, VR_AGG_M_RANGE)));
		t1 = F (OFS_RETURN);
		t2 = qc::VR_AGG_Mult (G->VR_ATT_DAGGER_, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		G->vr_agg_reach = t0 * qbi::max_ (t1,
		                                  qbi::max_ (t2,
		                                             qc::VR_AGG_Mult (G->QVR_HS_LEFT_SHOULDER_HOLSTER_,
		                                                              G->QVR_HS_LEFT_SHOULDER_HOLSTER_)));
	}
	// return vr_agg_reach;
	return G->vr_agg_reach;
}

// syshands2 (2026-12-04; part A Armed 4): the player the guard reads. A living player with a hand raised for a wind-up
// within its reach comes first (the most dangerous kind first, VR_AGG_Cat's lowest, then the nearest), else the nearest
// living player, as before: in coop, P2 idling closer no longer hides P1's overhead swing. The tests are the wind-up read's
// own (VR_AGG_Frame's per-hand loop), so with one player nothing changes. Returns world when no player lives; *dist gets the
// chosen player's flat distance (100000 then).
static int VR_AGG_Threat (Ent g_, float wup, float* dist)
{
	QCPP_VM ();
	int nearest = G->world.ofs ();
	float nearD = 100000.0f;
	int top = G->world.ofs ();
	float topCat = 100.0f;
	float topD = 100000.0f;
	const float reach = (wup != 0.0f) ? qc::VR_AGG_ReadReach () : 0.0f;
	for (int pl = bi::find (G->world, fld::classname, qstr::player).ofs (); pl;
	     pl = bi::find (Ent (pl), fld::classname, qstr::player).ofs ())
	{
		if (!(E (pl)->health > 0.0f))
		{
			continue;
		}
		glm::vec3 d = E (pl)->origin - E (g_)->origin;
		d.z = 0.0f;
		const float dl = qbi::vlen (d);
		if (dl < nearD)
		{
			nearD = dl;
			nearest = pl;
		}
		if ((wup == 0.0f) || (dl > reach))
		{
			continue;
		}
		for (float h = 0.0f; h < 2.0f; h = h + 1.0f)
		{
			const float hc = qc::VR_AGG_Cat (Ent (pl), h);
			if (hc < 0.0f)
			{
				continue;
			}
			// (VR_AGG_M_RANGE, as the per-hand loop below spells it)
			if (dl > qbi::cvar_hget (G->cvarh_vr_agrunt_windup_range) *
			             qc::VR_AGG_Mult (hc, G->QVR_HS_LEFT_SHOULDER_HOLSTER_))
			{
				continue;
			}
			if (qc::VR_AGG_RaisedHand (g_, Ent (pl), h, qc::VR_AGG_Mult (hc, qk::VR_AGG_M_WINDUP)) == 0.0f)
			{
				continue;
			}
			if ((hc < topCat) || ((hc == topCat) && (dl < topD)))
			{
				topCat = hc;
				topD = dl;
				top = pl;
			}
		}
	}
	if (top)
	{
		*dist = topD;
		return top;
	}
	*dist = nearD;
	return nearest;
}

// vr_armedgrunt_guard.qc:258
float VR_AGG_Frame (Ent self, Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGG_Frame);
	float t1 = F (77532); // (read before written on a path: the VM's slot)
	float t3 = F (87337); // (read before written on a path: the VM's slot)
	float pre, wup, bestD, th, ternary, cat, ternary_77512, gm, dur, ternary_77515, h, far_, hc, raised, since,
	    ternary_77521, read, ternary_77523, need, ph, pc, ternary_77527, shoveDown, melee, why, t0;
	int pl, gp;

	// float pre = cvar_hget(cvarh_vr_agrunt_preparry);
	pre = qbi::cvar_hget (G->cvarh_vr_agrunt_preparry);
	// float wup = cvar_hget(cvarh_vr_agrunt_windup_parry);
	wup = qbi::cvar_hget (G->cvarh_vr_agrunt_windup_parry);
	// if(!VR_AGPar_Guards(g) || g.health <= 0 || (!pre && !wup))
	t0 = !qc::VR_AGPar_Guards (g_);
	if (!QI (t0))
	{
		t1 = E (g_)->health <= 0.0f;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t3 = !wup;
		t1 = (!pre) && t3;
	}
	if (t0 || t1)
	{
		// if(g.vr_agg_state == VR_AGG_RAISED)
		if (E (g_)->vr_agg_state == qk::VR_AGG_RAISED)
		{
			// g.vr_agpar_ready = -1;
			g_.set (&qfields::vr_agpar_ready, -1.0f);
		}
		// g.vr_agg_state = VR_AGG_IDLE;
		g_.set (&qfields::vr_agg_state, 0.0f);
		// return VR_AGG_IDLE;
		return 0.0f;
	}
	// (syshands2: the player who threatens most, VR_AGG_Threat; was the nearest living player)
	pl = VR_AGG_Threat (g_, wup, &bestD);
	// if(g.vr_agg_state == VR_AGG_REACTING && time >= g.vr_agg_until)
	t0 = E (g_)->vr_agg_state == qk::VR_AGG_REACTING;
	if (QI (t0))
	{
		t1 = G->time >= E (g_)->vr_agg_until;
	}
	if (t0 && t1)
	{
		// if(g.vr_agg_pl && VR_AGPar_Able(g, g.vr_agg_pl))
		t0 = E (g_)->vr_agg_pl.bits ();
		if (QI (t0))
		{
			F (OFS_RETURN) = qc::VR_AGPar_Able (g_, E (g_)->vr_agg_pl);
		}
		if (t0 && F (OFS_RETURN))
		{
			// entity gp = g.vr_agg_pl;
			gp = E (g_)->vr_agg_pl.ofs ();
			// float th = g.vr_agg_hand ? g.vr_agg_hand : VR_AGG_ThreatHand(gp);
			if (E (g_)->vr_agg_hand != 0.0f)
			{
				ternary = E (g_)->vr_agg_hand;
			}
			else
			{
				ternary = qc::VR_AGG_ThreatHand (Ent (gp));
			}
			th = ternary;
			// float cat = th ? VR_AGG_Cat(gp, th - 1) : -1;
			if (th != 0.0f)
			{
				t0 = qc::VR_AGG_Cat (Ent (gp), th - 1.0f);
				ternary_77512 = t0;
			}
			else
			{
				ternary_77512 = -1.0f;
			}
			cat = ternary_77512;
			// float gm = VR_AGG_Mult(cat, VR_AGG_M_GUARD);
			gm = qc::VR_AGG_Mult (cat, qk::VR_AGG_M_GUARD);
			// float dur = gm * (g.vr_agg_kind == VR_AGG_KIND_PRE ?
			if (E (g_)->vr_agg_kind == qk::VR_AGG_KIND_PRE)
			{
				// VR_AGG_Rand(cvar_hget(cvarh_vr_agrunt_preparry_guard_min), cvar_hget(cvarh_vr_agrunt_preparry_guard_max)) :
				t0 = qbi::cvar_hget (G->cvarh_vr_agrunt_preparry_guard_min);
				t0 = qc::VR_AGG_Rand (t0, qbi::cvar_hget (G->cvarh_vr_agrunt_preparry_guard_max));
				ternary_77515 = t0;
				// VR_AGG_Rand(cvar_hget(cvarh_vr_agrunt_windup_guard_min), cvar_hget(cvarh_vr_agrunt_windup_guard_max)));
			}
			else
			{
				t0 = qbi::cvar_hget (G->cvarh_vr_agrunt_windup_guard_min);
				ternary_77515 = qc::VR_AGG_Rand (t0, qbi::cvar_hget (G->cvarh_vr_agrunt_windup_guard_max));
			}
			dur = gm * ternary_77515;
			// vr_agg_last_guard = dur;
			G->vr_agg_last_guard = dur;
			// vr_agg_raised_n = vr_agg_raised_n + 1;
			G->vr_agg_raised_n = G->vr_agg_raised_n + 1.0f;
			// g.vr_agg_state = VR_AGG_RAISED;
			g_.set (&qfields::vr_agg_state, qk::VR_AGG_RAISED);
			// g.vr_agg_from = time;
			g_.set (&qfields::vr_agg_from, G->time);
			// g.vr_agg_until = time + dur;
			t1 = QF (QCPP_ADDRESS (g_, fld::vr_agg_until, 674949));
			QCPP_STOREP (QI (t1), QI (G->time + dur));
			// g.vr_agpar_ready = time;
			g_.set (&qfields::vr_agpar_ready, G->time);
			// g.vr_agpar_since = time;
			g_.set (&qfields::vr_agpar_since, G->time);
			// VR_AG_Log(sprintf("guard: raised for %.2f s", dur));
			qc::VR_AG_Log (game::Str (QI (bi::sprintf (qstr::guard_raised_for_2f_s, dur).bits ())));
			// else
			// g.vr_agg_state = VR_AGG_IDLE; // (it can't now: in pain, unaware)
		}
		else
		{
			g_.set (&qfields::vr_agg_state, 0.0f);
			// else if(g.vr_agg_state == VR_AGG_RAISED && (time >= g.vr_agg_until || !g.vr_agg_pl || !VR_AGPar_Able(g, g.vr_agg_pl)))
		}
	}
	else
	{
		t0 = E (g_)->vr_agg_state == G->VR_ATT_DAGGER_;
		if (QI (t0))
		{
			t1 = G->time >= E (g_)->vr_agg_until;
			if (!QI (t1))
			{
				t3 = QCPP_ENOT (E (g_)->vr_agg_pl);
			}
			t1 = t1 || t3;
			if (!QI (t1))
			{
				t3 = !qc::VR_AGPar_Able (g_, E (g_)->vr_agg_pl);
			}
			t1 = t1 || t3;
		}
		if (t0 && t1)
		{
			// VR_AGG_Drop(g);
			qc::VR_AGG_Drop (g_);
			// else if(g.vr_agg_state == VR_AGG_RECOVERING && time >= g.vr_agg_until)
		}
		else
		{
			t0 = E (g_)->vr_agg_state == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
			if (QI (t0))
			{
				t1 = G->time >= E (g_)->vr_agg_until;
			}
			if (t0 && t1)
			{
				// g.vr_agg_state = VR_AGG_IDLE;
				g_.set (&qfields::vr_agg_state, 0.0f);
				// g.vr_agg_next = time;
				g_.set (&qfields::vr_agg_next, G->time);
			}
			// if(!pl)
		}
	}
	if (!pl)
	{
		// return g.vr_agg_state;
		return E (g_)->vr_agg_state;
	}
	// float far = !wup || bestD > VR_AGG_ReadReach();
	t0 = !wup;
	if (!QI (t0))
	{
		t1 = bestD > qc::VR_AGG_ReadReach ();
	}
	far_ = t0 || t1;
	// if(far)
	if (far_ != 0.0f)
	{
		// g.vr_agg_wup0 = 0;
		g_.set (&qfields::vr_agg_wup0, 0.0f);
		// g.vr_agg_wread0 = 0;
		g_.set (&qfields::vr_agg_wread0, 0.0f);
		// g.vr_agg_wup1 = 0;
		g_.set (&qfields::vr_agg_wup1, 0.0f);
		// g.vr_agg_wread1 = 0;
		g_.set (&qfields::vr_agg_wread1, 0.0f);
	}
	// for(h = 0; h < 2 && !far; h++)
	h = 0.0f;
	for (;;)
	{
		frame.loop ();
		t1 = !far_;
		if (!((h < 2.0f) && t1))
			break;
		// float hc = VR_AGG_Cat(pl, h);
		hc = qc::VR_AGG_Cat (Ent (pl), h);
		// float raised = FALSE;
		raised = 0.0f;
		// if(wup && hc >= 0 && bestD <= cvar_hget(cvarh_vr_agrunt_windup_range) * VR_AGG_Mult(hc, VR_AGG_M_RANGE))
		t0 = wup && (hc >= 0.0f);
		if (QI (t0))
		{
			t1 = qbi::cvar_hget (G->cvarh_vr_agrunt_windup_range);
			t1 = t1 * qc::VR_AGG_Mult (hc, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
			t1 = bestD <= t1;
		}
		if (t0 && t1)
		{
			// raised = VR_AGG_RaisedHand(g, pl, h, VR_AGG_Mult(hc, VR_AGG_M_WINDUP));
			raised = qc::VR_AGG_RaisedHand (g_, Ent (pl), h, qc::VR_AGG_Mult (hc, qk::VR_AGG_M_WINDUP));
		}
		// float since = h == 0 ? g.vr_agg_wup0 : g.vr_agg_wup1;
		if (h == 0.0f)
		{
			ternary_77521 = E (g_)->vr_agg_wup0;
		}
		else
		{
			ternary_77521 = E (g_)->vr_agg_wup1;
		}
		since = ternary_77521;
		// float read = h == 0 ? g.vr_agg_wread0 : g.vr_agg_wread1;
		if (h == 0.0f)
		{
			ternary_77523 = E (g_)->vr_agg_wread0;
		}
		else
		{
			ternary_77523 = E (g_)->vr_agg_wread1;
		}
		read = ternary_77523;
		// if(!raised)
		if (!QI (raised))
		{
			// since = 0;
			since = 0.0f;
			// read = 0;
			read = 0.0f;
			// else
			// if(!since)
		}
		else
		{
			if (!QI (since))
			{
				// since = time;
				since = G->time;
			}
			// float need = max(0, cvar_hget(cvarh_vr_agrunt_windup_read)) * VR_AGG_Mult(hc, VR_AGG_M_WINDUP);
			F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_agrunt_windup_read);
			t0 = qbi::max_ (0.0f, F (OFS_RETURN));
			need = t0 * qc::VR_AGG_Mult (hc, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			// if(!read && time - since >= need && g.vr_agg_state == VR_AGG_IDLE && VR_AGPar_Able(g, pl))
			t0 = !read;
			if (QI (t0))
			{
				t1 = (G->time - since) >= need;
			}
			t0 = t0 && t1;
			if (QI (t0))
			{
				t1 = E (g_)->vr_agg_state == G->cVR_OffHand;
			}
			t0 = t0 && t1;
			if (QI (t0))
			{
				F (OFS_RETURN) = qc::VR_AGPar_Able (g_, Ent (pl));
			}
			if (t0 && F (OFS_RETURN))
			{
				// read = 1;
				read = 1.0f;
				// VR_AGG_Roll(g, pl, h, VR_AGG_KIND_WINDUP);
				qc::VR_AGG_Roll (g_, Ent (pl), h, qk::VR_AGG_KIND_WINDUP);
				// else if(read && !cvar_hget(cvarh_vr_agrunt_windup_rearm) && g.vr_agg_state == VR_AGG_IDLE)
			}
			else
			{
				t0 = read != 0.0f;
				if (QI (t0))
				{
					t0 = !qbi::cvar_hget (G->cvarh_vr_agrunt_windup_rearm);
				}
				t0 = read && t0;
				if (QI (t0))
				{
					t1 = E (g_)->vr_agg_state == G->cVR_OffHand;
				}
				if (t0 && t1)
				{
					// read = 0; // (held: read again once its recovery is over)
					read = 0.0f;
					// since = time;
					since = G->time;
				}
				// if(h == 0) { g.vr_agg_wup0 = since; g.vr_agg_wread0 = read; }
			}
		}
		if (h == 0.0f)
		{
			g_.set (&qfields::vr_agg_wup0, since);
			g_.set (&qfields::vr_agg_wread0, read);
			// else { g.vr_agg_wup1 = since; g.vr_agg_wread1 = read; }
		}
		else
		{
			g_.set (&qfields::vr_agg_wup1, since);
			g_.set (&qfields::vr_agg_wread1, read);
			// }
		}
		h = h + 1.0f;
	}
	// if(pre && g.vr_agg_state == VR_AGG_IDLE && time >= g.vr_agg_next)
	t0 = pre != 0.0f;
	if (QI (t0))
	{
		t0 = E (g_)->vr_agg_state == G->cVR_OffHand;
	}
	t0 = pre && t0;
	if (QI (t0))
	{
		t1 = G->time >= E (g_)->vr_agg_next;
	}
	if (t0 && t1)
	{
		// g.vr_agg_next = time + max(0.05, cvar_hget(cvarh_vr_agrunt_preparry_interval));
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_agrunt_preparry_interval);
		F (OFS_RETURN) = qbi::max_ (0.0500000007f, F (OFS_RETURN));
		t1 = QF (QCPP_ADDRESS (g_, fld::vr_agg_next, 675138));
		QCPP_STOREP (QI (t1), QI (G->time + F (OFS_RETURN)));
		// float ph = VR_AGG_ThreatHand(pl);
		ph = qc::VR_AGG_ThreatHand (Ent (pl));
		// float pc = ph ? VR_AGG_Cat(pl, ph - 1) : -1;
		if (ph != 0.0f)
		{
			t0 = qc::VR_AGG_Cat (Ent (pl), ph - 1.0f);
			ternary_77527 = t0;
		}
		else
		{
			ternary_77527 = -1.0f;
		}
		pc = ternary_77527;
		// float shoveDown = !cvar_hget(cvarh_vr_enemy_shove) || !g.th_vrshove || time < g.vr_eshove_next;
		t0 = !qbi::cvar_hget (G->cvarh_vr_enemy_shove);
		if (!QI (t0))
		{
			t1 = !qc::VR_EnemyShove_Can (Ent (g_));
		}
		t0 = t0 || t1;
		if (!QI (t0))
		{
			t1 = G->time < E (g_)->vr_eshove_next;
		}
		shoveDown = t0 || t1;
		// float melee = VR_AG_Class(g.vr_ag_prop.weapon) == VR_AG_CLASS_MELEE;
		melee = qc::VR_AG_Class (E (E (g_)->vr_ag_prop)->weapon) == 1.0f;
		// float why = (shoveDown && cvar_hget(cvarh_vr_agrunt_preparry_shove)) || (melee && cvar_hget(cvarh_vr_agrunt_preparry_melee));
		if (shoveDown != 0.0f)
		{
			F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_agrunt_preparry_shove);
		}
		t0 = shoveDown && F (OFS_RETURN);
		if (!QI (t0))
		{
			if (melee != 0.0f)
			{
				F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_agrunt_preparry_melee);
			}
			t1 = melee && F (OFS_RETURN);
		}
		why = t0 || t1;
		// if(why && bestD <= cvar_hget(cvarh_vr_agrunt_preparry_range) * VR_AGG_Mult(pc, VR_AGG_M_RANGE) &&
		t0 = why != 0.0f;
		if (QI (t0))
		{
			t0 = qbi::cvar_hget (G->cvarh_vr_agrunt_preparry_range);
			t0 = t0 * qc::VR_AGG_Mult (pc, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
			t0 = bestD <= t0;
		}
		t0 = why && t0;
		if (QI (t0))
		{
			// VR_AGPar_Able(g, pl) && visible(pl))
			F (OFS_RETURN) = qc::VR_AGPar_Able (g_, Ent (pl));
		}
		if ((t0 && F (OFS_RETURN)) && qc::visible (self, Ent (pl)))
		{
			// VR_AGG_Roll(g, pl, -1, VR_AGG_KIND_PRE);
			qc::VR_AGG_Roll (g_, Ent (pl), -1.0f, G->TRUE_);
		}
		// return g.vr_agg_state;
	}
	return E (g_)->vr_agg_state;
}

// vr_armedgrunt_guard.qc:392
float VR_AGG_HoldFire (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGG_HoldFire);
	float t0;
	// return (g.vr_agg_state == VR_AGG_RAISED || g.vr_agg_state == VR_AGG_REACTING) &&
	t0 = E (g_)->vr_agg_state == G->VR_ATT_DAGGER_ || E (g_)->vr_agg_state == G->TRUE_;
	if (QI (t0))
	{
		// cvar_hget(cvarh_vr_agrunt_guard_holdfire);
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_agrunt_guard_holdfire);
	}
	return t0 && F (OFS_RETURN);
}

// vr_armedgrunt_guard.qc:399
game::Str VR_AGG_Label (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGG_Label);
	int k, ternary;
	// string k = g.vr_agg_kind == VR_AGG_KIND_PRE ? "preparry" : "windup";
	if (E (g_)->vr_agg_kind == qk::VR_AGG_KIND_PRE)
	{
		ternary = qstr::preparry.id ();
	}
	else
	{
		ternary = qstr::windup.id ();
	}
	k = ternary;
	// if(g.vr_agg_state == VR_AGG_REACTING)
	if (E (g_)->vr_agg_state == qk::VR_AGG_REACTING)
	{
		// return sprintf("%s in %.2f s", k, g.vr_agg_until - time);
		return bi::sprintf (qstr::s_in_2f_s, k, E (g_)->vr_agg_until - G->time);
	}
	// if(g.vr_agg_state == VR_AGG_RAISED)
	if (E (g_)->vr_agg_state == qk::VR_AGG_RAISED)
	{
		// return sprintf("%s %.2f s", k, g.vr_agg_until - time);
		return bi::sprintf (qstr::s_2f_s, k, E (g_)->vr_agg_until - G->time);
	}
	// if(g.vr_agg_state == VR_AGG_RECOVERING)
	if (E (g_)->vr_agg_state == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// return sprintf("recovering %.2f s", g.vr_agg_until - time);
		return bi::sprintf (qstr::recovering_2f_s, E (g_)->vr_agg_until - G->time);
	}
	// return "";
	return qstr::empty;
}

// vr_armedgrunt_guard.qc:444
float VR_AG_ThinkLod (Ent g_, float still)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_ThinkLod);
	float t2 = F (87337); // (read before written on a path: the VM's slot)
	float n, on, t0, t1;
	int p, p2;
	// if(g.vr_aglod_t == time)
	if (E (g_)->vr_aglod_t == G->time)
	{
		// return g.vr_aglod_on;
		return E (g_)->vr_aglod_on;
	}
	// g.vr_aglod_t = time;
	g_.set (&qfields::vr_aglod_t, G->time);
	// float n = floor(cvar_hget(cvarh_vr_agrunt_think_lod_frames));
	n = qbi::floor (qbi::cvar_hget (G->cvarh_vr_agrunt_think_lod_frames));
	// entity p = g.vr_ag_prop;
	p = E (g_)->vr_ag_prop.ofs ();
	// entity p2 = g.vr_ag_prop2;
	p2 = E (g_)->vr_ag_prop2.ofs ();
	// float on = (cvar_hget(cvarh_vr_agrunt_think_lod) && n >= 2 && g.vr_aglod_n < n - 1 && p != world);
	t0 = qbi::cvar_hget (G->cvarh_vr_agrunt_think_lod);
	t1 = n >= 2.0f;
	t0 = t0 && t1;
	if (QI (t0))
	{
		t2 = n - 1.0f;
		t1 = E (g_)->vr_aglod_n < t2;
	}
	t0 = t0 && t1;
	t1 = p != G->world.ofs ();
	on = t0 && t1;
	// if(on)
	if (on != 0.0f)
	{
		// on = (VR_AGP_LodIdle(g, still) && g.vr_ag_aim == '0 0 0' && !g.vr_ag_tug_pl && !g.vr_knockdown &&
		t0 = qc::VR_AGP_LodIdle (g_, still);
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = qveq (E (g_)->vr_ag_aim, glm::vec3 (0.0f, 0.0f, 0.0f));
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = QCPP_ENOT (E (g_)->vr_ag_tug_pl);
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = !E (g_)->vr_knockdown;
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			// !g.vr_adgun_stream && p.weapon != WID_CHAINSAW && !p.vr_ags_pend &&
			t1 = !E (g_)->vr_adgun_stream;
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = E (p)->weapon != 14.0f;
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = !E (p)->vr_ags_pend;
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			// (!p2 || (p2.weapon != WID_CHAINSAW && !p2.vr_ags_pend)));
			t1 = QCPP_ENOT (p2);
			if (!QI (t1))
			{
				t2 = E (p2)->weapon != 14.0f && !E (p2)->vr_ags_pend;
			}
			t1 = t1 || t2;
		}
		on = t0 && t1;
	}
	// if(on)
	if (on != 0.0f)
	{
		// on = (g.vr_agpar_w == 0 && g.vr_agpar_since == 0 && time - g.vr_agpar_seen >= 0.35 && g.vr_agg_state == VR_AGG_IDLE &&
		t0 = E (g_)->vr_agpar_w == 0.0f;
		if (QI (t0))
		{
			t1 = E (g_)->vr_agpar_since == 0.0f;
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = (G->time - E (g_)->vr_agpar_seen) >= 0.349999994f;
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = E (g_)->vr_agg_state == G->cVR_OffHand;
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			// !g.vr_agg_wup0 && !g.vr_agg_wup1 && !g.vr_agg_wread0 && !g.vr_agg_wread1 &&
			t1 = !E (g_)->vr_agg_wup0;
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = !E (g_)->vr_agg_wup1;
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = !E (g_)->vr_agg_wread0;
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = !E (g_)->vr_agg_wread1;
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			// !(cvar_hget(cvarh_vr_agrunt_preparry) && time >= g.vr_agg_next));
			t1 = qbi::cvar_hget (G->cvarh_vr_agrunt_preparry);
			t2 = t1 != 0.0f;
			if (QI (t2))
			{
				t2 = G->time >= E (g_)->vr_agg_next;
			}
			t1 = !(t1 && t2);
		}
		on = t0 && t1;
	}
	// if(on)
	if (on != 0.0f)
	{
		// on = unseenfar(g, cvar_hget(cvarh_vr_agrunt_pose_lod_near), p);
		on = bi::unseenfar (g_, qbi::cvar_hget (G->cvarh_vr_agrunt_pose_lod_near), Ent (p));
	}
	// if(on)
	if (on != 0.0f)
	{
		// on = (!movernear(p.origin, 128 + VR_AG_LINE_REACH) && (!p2 || !movernear(p2.origin, 128 + VR_AG_LINE_REACH)));
		on = !bi::movernear (E (p)->origin, 320.0f) && (QCPP_ENOT (p2) || !bi::movernear (E (p2)->origin, 320.0f));
	}
	// g.vr_aglod_on = on;
	g_.set (&qfields::vr_aglod_on, on);
	// if(on)
	if (on != 0.0f)
	{
		// g.vr_aglod_n = g.vr_aglod_n + 1;
		g_.set (&qfields::vr_aglod_n, E (g_)->vr_aglod_n + 1.0f);
		// vr_aglod_skips = vr_aglod_skips + 1;
		G->vr_aglod_skips = G->vr_aglod_skips + 1.0f;
		// g.vr_agp_lod_skip = g.vr_agp_lod_skip + 1; // (its pose's LOD counts it: VR_AGP_Lod's cadence, its eases' time)
		g_.set (&qfields::vr_agp_lod_skip, E (g_)->vr_agp_lod_skip + 1.0f);
		// return on;
		return on;
	}
	// g.vr_aglod_n = 0;
	g_.set (&qfields::vr_aglod_n, 0.0f);
	// return on;
	return on;
}

// vr_armedgrunt_guard.qc:491
float VR_AG_ThinkLodKeep (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_ThinkLodKeep);
	float t1 = F (87330); // (read before written on a path: the VM's slot)
	float t0;
	// if(!g.vr_agpar_w && !g.vr_agpar_since && g.vr_agg_state == VR_AGG_IDLE)
	t0 = !E (g_)->vr_agpar_w;
	if (QI (t0))
	{
		t1 = !E (g_)->vr_agpar_since;
	}
	if ((t0 && t1) && E (g_)->vr_agg_state == G->cVR_OffHand)
	{
		// return TRUE;
		return G->TRUE_;
	}
	// g.vr_aglod_on = FALSE;
	g_.set (&qfields::vr_aglod_on, 0.0f);
	// g.vr_aglod_n = 0;
	g_.set (&qfields::vr_aglod_n, 0.0f);
	// g.vr_agp_lod_skip = max(0, g.vr_agp_lod_skip - 1);
	g_.set (&qfields::vr_agp_lod_skip, qbi::max_ (0.0f, E (g_)->vr_agp_lod_skip - 1.0f));
	// return FALSE;
	return 0.0f;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_AGG_Cat ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGG_Cat (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_AGG_ThreatHand ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGG_ThreatHand (Ent (I (OFS_PARM0)));
}
void VR_AGG_Mult ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGG_Mult (F (OFS_PARM0), F (OFS_PARM1));
}
void VR_AGG_Odds ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGG_Odds (F (OFS_PARM0), F (OFS_PARM1));
}
void VR_AGG_Rand ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGG_Rand (F (OFS_PARM0), F (OFS_PARM1));
}
void VR_AGG_RaisedHand ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGG_RaisedHand (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2), F (OFS_PARM3));
}
void VR_AGG_Roll ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGG_Roll (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2), F (OFS_PARM3));
}
void VR_AGG_Drop ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGG_Drop (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_AGG_ReadReach ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGG_ReadReach ();
}
void VR_AGG_Frame ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGG_Frame (game::self (), Ent (I (OFS_PARM0)));
}
void VR_AGG_HoldFire ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGG_HoldFire (Ent (I (OFS_PARM0)));
}
void VR_AGG_Label ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_AGG_Label (Ent (I (OFS_PARM0))).id ();
}
void VR_AG_ThinkLod ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_ThinkLod (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_AG_ThinkLodKeep ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_ThinkLodKeep (Ent (I (OFS_PARM0)));
}
} // namespace qct
