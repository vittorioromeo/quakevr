// vr_armedgrunt_guard.cpp -- the game code of QuakeC's vr_armedgrunt_guard.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr_armedgrunt.h"
#include "decls/base.h"
#include "decls/vr.h" // (VR_EnemyShove_Can)
#include "decls/vr_armedgrunt_play.h"
#include "decls/vr_armedgrunt_pose.h"
#include "decls/vr_melee.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "gview/vr_armedgrunt_guard.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr/vr_weapon_ids.h"
#include "vr/vr_agpose_shared.h"

namespace
{
namespace fld
{
constexpr int vr_agg_until = 936;
constexpr int classname = 28;
constexpr int vr_agg_next = 938;
} // namespace fld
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
	float ternary;
	float t = qc::VR_Melee_Thing (pl, h);
	if (t == qk::VR_MTHING_NONE)
	{
		return -1.0f;
	}
	if (t == qk::VR_MTHING_GUN)
	{
		return qk::VR_AGG_CAT_GUN;
	}
	if (t == qk::VR_MTHING_CLUB)
	{
		return qk::VR_AGG_CAT_PROP;
	}
	if (t == qk::VR_MTHING_FIST)
	{
		if (!QI (qc::VRIsHandEmpty (pl, h)))
		{
			// (a carried thing)
			return qk::VR_AGG_CAT_PROP;
		}
		if (qc::VR_AG_HandStrikes (pl, h) != 0.0f)
		{
			ternary = qk::VR_AGG_CAT_FIST;
			return ternary;
		}
		ternary = -1.0f;
		return ternary;
	}
	return qk::VR_AGG_CAT_MELEE;
}

// vr_armedgrunt_guard.qc:83
float VR_AGG_ThreatHand (Ent pl)
{
	const FnFrame frame (fnum::VR_AGG_ThreatHand);
	float best = 0.0f;
	float bestRank = 100.0f;
	float h = 0.0f;
	while (frame.turn () && (h < 2.0f))
	{
		float c = qc::VR_AGG_Cat (pl, h);
		if ((c >= 0.0f) && (c < bestRank))
		{
			bestRank = c;
			best = h + 1.0f;
		}
		h = h + 1.0f;
	}
	return best;
}

// vr_armedgrunt_guard.qc:101
float VR_AGG_Mult (float cat, float k)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGG_Mult);
	float v;
	if (cat == qk::VR_AGG_CAT_MELEE)
	{
		if (k == qk::VR_AGG_M_CHANCE)
		{
			v = qbi::cvar_hget (G->cvarh_vr_agrunt_pcat_melee_chance);
		}
		else if (k == qk::VR_AGG_M_DELAY)
		{
			v = qbi::cvar_hget (G->cvarh_vr_agrunt_pcat_melee_delay);
		}
		else if (k == qk::VR_AGG_M_GUARD)
		{
			v = qbi::cvar_hget (G->cvarh_vr_agrunt_pcat_melee_guard);
		}
		else if (k == qk::VR_AGG_M_RANGE)
		{
			v = qbi::cvar_hget (G->cvarh_vr_agrunt_pcat_melee_range);
		}
		else if (k == qk::VR_AGG_M_WINDUP)
		{
			v = qbi::cvar_hget (G->cvarh_vr_agrunt_pcat_melee_windup);
		}
		else
		{
			v = qbi::cvar_hget (G->cvarh_vr_agrunt_pcat_melee_pre);
		}
	}
	else if (cat == qk::VR_AGG_CAT_GUN)
	{
		if (k == qk::VR_AGG_M_CHANCE)
		{
			v = qbi::cvar_hget (G->cvarh_vr_agrunt_pcat_gun_chance);
		}
		else if (k == qk::VR_AGG_M_DELAY)
		{
			v = qbi::cvar_hget (G->cvarh_vr_agrunt_pcat_gun_delay);
		}
		else if (k == qk::VR_AGG_M_GUARD)
		{
			v = qbi::cvar_hget (G->cvarh_vr_agrunt_pcat_gun_guard);
		}
		else if (k == qk::VR_AGG_M_RANGE)
		{
			v = qbi::cvar_hget (G->cvarh_vr_agrunt_pcat_gun_range);
		}
		else if (k == qk::VR_AGG_M_WINDUP)
		{
			v = qbi::cvar_hget (G->cvarh_vr_agrunt_pcat_gun_windup);
		}
		else
		{
			v = qbi::cvar_hget (G->cvarh_vr_agrunt_pcat_gun_pre);
		}
	}
	else if (cat == qk::VR_AGG_CAT_PROP)
	{
		if (k == qk::VR_AGG_M_CHANCE)
		{
			v = qbi::cvar_hget (G->cvarh_vr_agrunt_pcat_prop_chance);
		}
		else if (k == qk::VR_AGG_M_DELAY)
		{
			v = qbi::cvar_hget (G->cvarh_vr_agrunt_pcat_prop_delay);
		}
		else if (k == qk::VR_AGG_M_GUARD)
		{
			v = qbi::cvar_hget (G->cvarh_vr_agrunt_pcat_prop_guard);
		}
		else if (k == qk::VR_AGG_M_RANGE)
		{
			v = qbi::cvar_hget (G->cvarh_vr_agrunt_pcat_prop_range);
		}
		else if (k == qk::VR_AGG_M_WINDUP)
		{
			v = qbi::cvar_hget (G->cvarh_vr_agrunt_pcat_prop_windup);
		}
		else
		{
			v = qbi::cvar_hget (G->cvarh_vr_agrunt_pcat_prop_pre);
		}
	}
	else if (k == qk::VR_AGG_M_CHANCE)
	{
		v = qbi::cvar_hget (G->cvarh_vr_agrunt_pcat_fist_chance);
	}
	else if (k == qk::VR_AGG_M_DELAY)
	{
		v = qbi::cvar_hget (G->cvarh_vr_agrunt_pcat_fist_delay);
	}
	else if (k == qk::VR_AGG_M_GUARD)
	{
		v = qbi::cvar_hget (G->cvarh_vr_agrunt_pcat_fist_guard);
	}
	else if (k == qk::VR_AGG_M_RANGE)
	{
		v = qbi::cvar_hget (G->cvarh_vr_agrunt_pcat_fist_range);
	}
	else if (k == qk::VR_AGG_M_WINDUP)
	{
		v = qbi::cvar_hget (G->cvarh_vr_agrunt_pcat_fist_windup);
	}
	else
	{
		v = qbi::cvar_hget (G->cvarh_vr_agrunt_pcat_fist_pre);
	}
	return qbi::max_ (0.0f, v);
}

// vr_armedgrunt_guard.qc:144
float VR_AGG_Odds (float c, float m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGG_Odds);
	c = qbi::min_ (1.0f, qbi::max_ (0.0f, c));
	if ((c >= 1.0f) || (c <= 0.0f))
	{
		return c;
	}
	return 1.0f - bi::pow (1.0f - c, qbi::max_ (0.0f, m));
}

// vr_armedgrunt_guard.qc:154
float VR_AGG_Rand (float lo, float hi)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGG_Rand);
	// float(float lo, float hi) VR_AGG_Rand = { return max(0, lo) + random() * max(0, hi - lo); };
	float t0 = qbi::max_ (0.0f, lo);
	F (OFS_RETURN) = qbi::random ();
	F (OFS_PARM0) = 0.0f;
	F (OFS_PARM1) = hi - lo;
	float t1 = F (OFS_RETURN);
	QCPP_BUILTIN (674508, 2, 58); // max
	return t0 + (t1 * F (OFS_RETURN));
}

// vr_armedgrunt_guard.qc:158
float VR_AGG_RaisedHand (Ent g_, Ent pl, float h, float m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGG_RaisedHand);
	float mu = qc::VRMetersToUnits ();
	glm::vec3 head = qc::VRGetHeadPos (pl);
	glm::vec3 hp = (E (pl)->handpos * float (h != qk::cVR_OffHand)) + (E (pl)->offhandpos * float (h == qk::cVR_OffHand));
	glm::vec3 fw = E (g_)->origin - head;
	fw.z = 0.0f;
	fw = qbi::vlen (fw) > 0.100000001f ? qbi::normalize (fw) : glm::vec3 (1.0f, 0.0f, 0.0f);
	glm::vec3 rt = qc::VR_Cross (fw, glm::vec3 (0.0f, 0.0f, 1.0f));
	glm::vec3 rel = hp - head;
	float shoulders = head.z - (qk::VR_AGG_SHOULDER * mu);
	float t1 = hp.z - shoulders;
	float t6 = qbi::cvar_hget (G->cvarh_vr_agrunt_windup_high) * m;
	t6 = t6 * mu;
	if (t1 >= t6)
	{
		// (overhead)
		return 1.0f;
	}
	if (rel.z < ((0.0f - qbi::cvar_hget (G->cvarh_vr_agrunt_windup_low)) * mu))
	{
		// (low: at rest)
		return 0.0f;
	}
	float ahead = qdot (rel, fw);
	float side = qbi::fabs (qdot (rel, rt));
	t1 = qbi::cvar_hget (G->cvarh_vr_agrunt_windup_side) * m;
	t1 = side >= (t1 * mu);
	if (QI (t1))
	{
		t6 = qbi::cvar_hget (G->cvarh_vr_agrunt_windup_ahead) * mu;
		t6 = ahead <= t6;
	}
	if (t1 && t6)
	{
		// (cocked to the side)
		return 1.0f;
	}
	// (drawn back)
	return ahead <= (((0.0f - qbi::cvar_hget (G->cvarh_vr_agrunt_windup_back)) * m) * mu);
}

// vr_armedgrunt_guard.qc:188
float VR_AGG_Roll (Ent g_, Ent pl, float h, float kind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGG_Roll);
	float ternary_77515;
	float cat = h >= 0.0f ? qc::VR_AGG_Cat (pl, h) : -1.0f;
	if (h < 0.0f)
	{
		float th = qc::VR_AGG_ThreatHand (pl);
		cat = th != 0.0f ? qc::VR_AGG_Cat (pl, th - 1.0f) : -1.0f;
	}
	float pre = kind == qk::VR_AGG_KIND_PRE;
	float c = pre != 0.0f ? qbi::cvar_hget (G->cvarh_vr_agrunt_preparry_chance)
	                      : qbi::cvar_hget (G->cvarh_vr_agrunt_windup_chance);
	// float m = VR_AGG_Mult(cat, VR_AGG_M_CHANCE) * (pre ? VR_AGG_Mult(cat, VR_AGG_M_PRE) : 1);
	float t1 = qc::VR_AGG_Mult (cat, 0.0f);
	float m = t1 * (pre != 0.0f ? qc::VR_AGG_Mult (cat, qk::VR_AGG_M_PRE) : 1.0f);
	float t0 = qbi::max_ (0.0f, c);
	float chance = qc::VR_AGG_Odds (qbi::min_ (1.0f, t0 * qc::VR_AGPar_SkillChance ()), m);
	t0 = qc::VR_AGG_Mult (cat, qk::VR_AGG_M_DELAY);
	float dm = t0 * qc::VR_AGPar_SkillReact ();
	if (pre != 0.0f)
	{
		ternary_77515 = qc::VR_AGG_Rand (qbi::cvar_hget (G->cvarh_vr_agrunt_preparry_delay_min),
		                                 qbi::cvar_hget (G->cvarh_vr_agrunt_preparry_delay_max));
	}
	else
	{
		ternary_77515 = qc::VR_AGG_Rand (qbi::cvar_hget (G->cvarh_vr_agrunt_windup_delay_min),
		                                 qbi::cvar_hget (G->cvarh_vr_agrunt_windup_delay_max));
	}
	float delay = dm * ternary_77515;
	G->vr_agg_rolls = G->vr_agg_rolls + 1.0f;
	float roll = qbi::random ();
	int what = pre != 0.0f ? qstr::you_up_close.id () : qstr::your_wind_up.id ();
	if (roll >= chance)
	{
		qc::VR_AG_Log (game::Str (QI (bi::sprintf (qstr::guard_s_not_raised_chance_2f, what, chance, roll).bits ())));
		G->vr_agg_force_ok = 0.0f;
		return 0.0f;
	}
	G->vr_agg_won = G->vr_agg_won + 1.0f;
	G->vr_agg_last_delay = delay;
	G->vr_agg_force_ok = 1.0f;
	g_.set (&qfields::vr_agg_state, qk::VR_AGG_REACTING);
	g_.set (&qfields::vr_agg_kind, kind);
	g_.set (&qfields::vr_agg_until, G->time + delay);
	g_.set (&qfields::vr_agg_pl, pl);
	g_.set (&qfields::vr_agg_hand, h >= 0.0f ? h + 1.0f : qc::VR_AGG_ThreatHand (pl));
	qc::VR_AG_Log (game::Str (QI (bi::sprintf (qstr::guard_s_raised_in_2f_s, what, delay, chance, roll).bits ())));
	return 1.0f;
}

// vr_armedgrunt_guard.qc:225
void VR_AGG_Drop (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGG_Drop);
	[[maybe_unused]] float cat;
	float ternary_77507;
	int pl = E (g_)->vr_agg_pl.ofs ();
	float th = pl ? qc::VR_AGG_ThreatHand (Ent (pl)) : 0.0f;
	cat = th != 0.0f ? qc::VR_AGG_Cat (Ent (pl), th - 1.0f) : -1.0f;
	float pre = E (g_)->vr_agg_kind == qk::VR_AGG_KIND_PRE;
	if (pre != 0.0f)
	{
		ternary_77507 = qc::VR_AGG_Rand (qbi::cvar_hget (G->cvarh_vr_agrunt_preparry_recover_min),
		                                 qbi::cvar_hget (G->cvarh_vr_agrunt_preparry_recover_max));
	}
	else
	{
		ternary_77507 = qc::VR_AGG_Rand (qbi::cvar_hget (G->cvarh_vr_agrunt_windup_recover_min),
		                                 qbi::cvar_hget (G->cvarh_vr_agrunt_windup_recover_max));
	}
	float r = ternary_77507;
	G->vr_agg_last_recover = r;
	g_.set (&qfields::vr_agg_state, qk::VR_AGG_RECOVERING);
	g_.set (&qfields::vr_agg_until, G->time + r);
	g_.set (&qfields::vr_agpar_ready, -1.0f);
	g_.set (&qfields::vr_agpar_since, 0.0f);
	qc::VR_AG_Log (game::Str (QI (bi::sprintf (qstr::guard_dropped_recovering_2f_s, r).bits ())));
}

// vr_armedgrunt_guard.qc:244
float VR_AGG_ReadReach ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGG_ReadReach);
	if (G->vr_agg_reach_at != G->time)
	{
		G->vr_agg_reach_at = G->time;
		// max(max(VR_AGG_Mult(VR_AGG_CAT_MELEE, VR_AGG_M_RANGE), VR_AGG_Mult(VR_AGG_CAT_GUN, VR_AGG_M_RANGE)),
		float t0 = qbi::cvar_hget (G->cvarh_vr_agrunt_windup_range);
		float t1 = qc::VR_AGG_Mult (qk::VR_AGG_CAT_MELEE, qk::VR_AGG_M_RANGE);
		t1 = qbi::max_ (t1, qc::VR_AGG_Mult (qk::VR_AGG_CAT_GUN, qk::VR_AGG_M_RANGE));
		float t2 = qc::VR_AGG_Mult (qk::VR_AGG_CAT_PROP, qk::VR_AGG_M_RANGE);
		G->vr_agg_reach = t0 * qbi::max_ (t1, qbi::max_ (t2, qc::VR_AGG_Mult (qk::VR_AGG_CAT_FIST, qk::VR_AGG_M_RANGE)));
	}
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
			if (dl > qbi::cvar_hget (G->cvarh_vr_agrunt_windup_range) * qc::VR_AGG_Mult (hc, qk::VR_AGG_M_RANGE))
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
	float t91;
	float t1;
	float bestD, ternary_77515, t0;

	float pre = qbi::cvar_hget (G->cvarh_vr_agrunt_preparry);
	float wup = qbi::cvar_hget (G->cvarh_vr_agrunt_windup_parry);
	if (!qc::VR_AGPar_Guards (g_) || (E (g_)->health <= 0.0f) || ((!pre) && !wup))
	{
		if (E (g_)->vr_agg_state == qk::VR_AGG_RAISED)
		{
			g_.set (&qfields::vr_agpar_ready, -1.0f);
		}
		g_.set (&qfields::vr_agg_state, qk::VR_AGG_IDLE);
		return qk::VR_AGG_IDLE;
	}
	// (syshands2: the player who threatens most, VR_AGG_Threat; was the nearest living player)
	int pl = VR_AGG_Threat (g_, wup, &bestD);
	if ((E (g_)->vr_agg_state == qk::VR_AGG_REACTING) && (G->time >= E (g_)->vr_agg_until))
	{
		t0 = E (g_)->vr_agg_pl.bits ();
		if (QI (t0))
		{
			F (OFS_RETURN) = qc::VR_AGPar_Able (g_, E (g_)->vr_agg_pl);
		}
		if (t0 && F (OFS_RETURN))
		{
			int gp = E (g_)->vr_agg_pl.ofs ();
			float th = E (g_)->vr_agg_hand != 0.0f ? E (g_)->vr_agg_hand : qc::VR_AGG_ThreatHand (Ent (gp));
			float cat = th != 0.0f ? qc::VR_AGG_Cat (Ent (gp), th - 1.0f) : -1.0f;
			float gm = qc::VR_AGG_Mult (cat, qk::VR_AGG_M_GUARD);
			if (E (g_)->vr_agg_kind == qk::VR_AGG_KIND_PRE)
			{
				ternary_77515 = qc::VR_AGG_Rand (qbi::cvar_hget (G->cvarh_vr_agrunt_preparry_guard_min),
				                                 qbi::cvar_hget (G->cvarh_vr_agrunt_preparry_guard_max));
			}
			else
			{
				ternary_77515 = qc::VR_AGG_Rand (qbi::cvar_hget (G->cvarh_vr_agrunt_windup_guard_min),
				                                 qbi::cvar_hget (G->cvarh_vr_agrunt_windup_guard_max));
			}
			float dur = gm * ternary_77515;
			G->vr_agg_last_guard = dur;
			G->vr_agg_raised_n = G->vr_agg_raised_n + 1.0f;
			g_.set (&qfields::vr_agg_state, qk::VR_AGG_RAISED);
			g_.set (&qfields::vr_agg_from, G->time);
			QSETF (g_, fld::vr_agg_until, 674949, G->time + dur);
			g_.set (&qfields::vr_agpar_ready, G->time);
			g_.set (&qfields::vr_agpar_since, G->time);
			qc::VR_AG_Log (game::Str (QI (bi::sprintf (qstr::guard_raised_for_2f_s, dur).bits ())));
			// (it can't now: in pain, unaware)
		}
		else
		{
			g_.set (&qfields::vr_agg_state, qk::VR_AGG_IDLE);
		}
	}
	else
	{
		if ((E (g_)->vr_agg_state == qk::VR_AGG_RAISED) &&
		    ((G->time >= E (g_)->vr_agg_until) || QCPP_ENOT (E (g_)->vr_agg_pl) ||
		     !qc::VR_AGPar_Able (g_, E (g_)->vr_agg_pl)))
		{
			qc::VR_AGG_Drop (g_);
		}
		else
		{
			if ((E (g_)->vr_agg_state == qk::VR_AGG_RECOVERING) && (G->time >= E (g_)->vr_agg_until))
			{
				g_.set (&qfields::vr_agg_state, qk::VR_AGG_IDLE);
				g_.set (&qfields::vr_agg_next, G->time);
			}
		}
	}
	if (!pl)
	{
		return E (g_)->vr_agg_state;
	}
	float far_ = !wup || (bestD > qc::VR_AGG_ReadReach ());
	if (far_ != 0.0f)
	{
		g_.set (&qfields::vr_agg_wup0, 0.0f);
		g_.set (&qfields::vr_agg_wread0, 0.0f);
		g_.set (&qfields::vr_agg_wup1, 0.0f);
		g_.set (&qfields::vr_agg_wread1, 0.0f);
	}
	float h = 0.0f;
	while (frame.turn ())
	{
		t1 = !far_;
		if (!((h < 2.0f) && t1))
			break;
		float hc = qc::VR_AGG_Cat (Ent (pl), h);
		float raised = 0.0f;
		t0 = wup && (hc >= 0.0f);
		if (QI (t0))
		{
			t1 = qbi::cvar_hget (G->cvarh_vr_agrunt_windup_range);
			t1 = t1 * qc::VR_AGG_Mult (hc, qk::VR_AGG_M_RANGE);
			t1 = bestD <= t1;
		}
		if (t0 && t1)
		{
			raised = qc::VR_AGG_RaisedHand (g_, Ent (pl), h, qc::VR_AGG_Mult (hc, qk::VR_AGG_M_WINDUP));
		}
		float since = h == 0.0f ? E (g_)->vr_agg_wup0 : E (g_)->vr_agg_wup1;
		float read = h == 0.0f ? E (g_)->vr_agg_wread0 : E (g_)->vr_agg_wread1;
		if (!QI (raised))
		{
			since = 0.0f;
			read = 0.0f;
		}
		else
		{
			if (!QI (since))
			{
				since = G->time;
			}
			t0 = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_windup_read));
			float need = t0 * qc::VR_AGG_Mult (hc, qk::VR_AGG_M_WINDUP);
			t0 = !read && ((G->time - since) >= need) && (E (g_)->vr_agg_state == qk::VR_AGG_IDLE);
			if (QI (t0))
			{
				t91 = qc::VR_AGPar_Able (g_, Ent (pl));
			}
			if (t0 && t91)
			{
				read = 1.0f;
				qc::VR_AGG_Roll (g_, Ent (pl), h, qk::VR_AGG_KIND_WINDUP);
			}
			else
			{
				if (read && !qbi::cvar_hget (G->cvarh_vr_agrunt_windup_rearm) && (E (g_)->vr_agg_state == qk::VR_AGG_IDLE))
				{
					// (held: read again once its recovery is over)
					read = 0.0f;
					since = G->time;
				}
			}
		}
		if (h == 0.0f)
		{
			g_.set (&qfields::vr_agg_wup0, since);
			g_.set (&qfields::vr_agg_wread0, read);
		}
		else
		{
			g_.set (&qfields::vr_agg_wup1, since);
			g_.set (&qfields::vr_agg_wread1, read);
		}
		h = h + 1.0f;
	}
	if (pre && (E (g_)->vr_agg_state == qk::VR_AGG_IDLE) && (G->time >= E (g_)->vr_agg_next))
	{
		F (OFS_RETURN) = qbi::max_ (0.0500000007f, qbi::cvar_hget (G->cvarh_vr_agrunt_preparry_interval));
		t1 = QF (QCPP_ADDRESS (g_, fld::vr_agg_next, 675138));
		QCPP_STOREP (QI (t1), QI (G->time + F (OFS_RETURN)));
		float ph = qc::VR_AGG_ThreatHand (Ent (pl));
		float pc = ph != 0.0f ? qc::VR_AGG_Cat (Ent (pl), ph - 1.0f) : -1.0f;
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
		float shoveDown = t0 || t1;
		float melee = qc::VR_AG_Class (E (E (g_)->vr_ag_prop)->weapon) == VR_AG_CLASS_MELEE;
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
		float why = t0 || t1;
		t0 = why != 0.0f;
		if (QI (t0))
		{
			t0 = qbi::cvar_hget (G->cvarh_vr_agrunt_preparry_range);
			t0 = t0 * qc::VR_AGG_Mult (pc, qk::VR_AGG_M_RANGE);
			t0 = bestD <= t0;
		}
		t0 = why && t0;
		if (QI (t0))
		{
			F (OFS_RETURN) = qc::VR_AGPar_Able (g_, Ent (pl));
		}
		if ((t0 && F (OFS_RETURN)) && qc::visible (self, Ent (pl)))
		{
			qc::VR_AGG_Roll (g_, Ent (pl), -1.0f, qk::VR_AGG_KIND_PRE);
		}
	}
	return E (g_)->vr_agg_state;
}

// vr_armedgrunt_guard.qc:392
float VR_AGG_HoldFire (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGG_HoldFire);
	return (E (g_)->vr_agg_state == qk::VR_AGG_RAISED || E (g_)->vr_agg_state == qk::VR_AGG_REACTING) &&
	       qbi::cvar_hget (G->cvarh_vr_agrunt_guard_holdfire);
}

// vr_armedgrunt_guard.qc:399
game::Str VR_AGG_Label (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGG_Label);
	int ternary;
	if (E (g_)->vr_agg_kind == qk::VR_AGG_KIND_PRE)
	{
		ternary = qstr::preparry.id ();
	}
	else
	{
		ternary = qstr::windup.id ();
	}
	int k = ternary;
	if (E (g_)->vr_agg_state == qk::VR_AGG_REACTING)
	{
		return bi::sprintf (qstr::s_in_2f_s, k, E (g_)->vr_agg_until - G->time);
	}
	if (E (g_)->vr_agg_state == qk::VR_AGG_RAISED)
	{
		return bi::sprintf (qstr::s_2f_s, k, E (g_)->vr_agg_until - G->time);
	}
	if (E (g_)->vr_agg_state == qk::VR_AGG_RECOVERING)
	{
		return bi::sprintf (qstr::recovering_2f_s, E (g_)->vr_agg_until - G->time);
	}
	return qstr::empty;
}

// vr_armedgrunt_guard.qc:444
float VR_AG_ThinkLod (Ent g_, float still)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_ThinkLod);
	if (E (g_)->vr_aglod_t == G->time)
	{
		return E (g_)->vr_aglod_on;
	}
	g_.set (&qfields::vr_aglod_t, G->time);
	float n = qbi::floor (qbi::cvar_hget (G->cvarh_vr_agrunt_think_lod_frames));
	int p = E (g_)->vr_ag_prop.ofs ();
	int p2 = E (g_)->vr_ag_prop2.ofs ();
	// float on = (n >= 2 && g.vr_aglod_n < n - 1 && p != world);
	float on = float ((n >= 2.0f) && (E (g_)->vr_aglod_n < (n - 1.0f))) && float (p != G->world.ofs ());
	if (on != 0.0f)
	{
		on = qc::VR_AGP_LodIdle (g_, still) && qveq (E (g_)->vr_ag_aim, glm::vec3 (0.0f, 0.0f, 0.0f)) &&
		     QCPP_ENOT (E (g_)->vr_ag_tug_pl) && !E (g_)->vr_knockdown && !E (g_)->vr_adgun_stream &&
		     (E (p)->weapon != WID_CHAINSAW) && !E (p)->vr_ags_pend &&
		     (QCPP_ENOT (p2) || (E (p2)->weapon != WID_CHAINSAW && !E (p2)->vr_ags_pend));
	}
	if (on != 0.0f)
	{
		// on = (g.vr_agpar_w == 0 && g.vr_agpar_since == 0 && time - g.vr_agpar_seen >= 0.35 && g.vr_agg_state == VR_AGG_IDLE &&
		on = (E (g_)->vr_agpar_w == 0.0f) && (E (g_)->vr_agpar_since == 0.0f) &&
		     ((G->time - E (g_)->vr_agpar_seen) >= 0.349999994f) && (E (g_)->vr_agg_state == 0.0f) &&
		     !E (g_)->vr_agg_wup0 && !E (g_)->vr_agg_wup1 && !E (g_)->vr_agg_wread0 && !E (g_)->vr_agg_wread1 &&
		     !(qbi::cvar_hget (G->cvarh_vr_agrunt_preparry) && (G->time >= E (g_)->vr_agg_next));
	}
	if (on != 0.0f)
	{
		on = bi::unseenfar (g_, qbi::cvar_hget (G->cvarh_vr_agrunt_pose_lod_near), Ent (p));
	}
	if (on != 0.0f)
	{
		// on = (!movernear(p.origin, 128 + VR_AG_LINE_REACH) && (!p2 || !movernear(p2.origin, 128 + VR_AG_LINE_REACH)));
		on = !bi::movernear (E (p)->origin, 320.0f) && (QCPP_ENOT (p2) || !bi::movernear (E (p2)->origin, 320.0f));
	}
	g_.set (&qfields::vr_aglod_on, on);
	if (on != 0.0f)
	{
		g_.set (&qfields::vr_aglod_n, E (g_)->vr_aglod_n + 1.0f);
		G->vr_aglod_skips = G->vr_aglod_skips + 1.0f;
		// (its pose's LOD counts it: VR_AGP_Lod's cadence, its eases' time)
		g_.set (&qfields::vr_agp_lod_skip, E (g_)->vr_agp_lod_skip + 1.0f);
		return on;
	}
	g_.set (&qfields::vr_aglod_n, 0.0f);
	return on;
}

// vr_armedgrunt_guard.qc:491
float VR_AG_ThinkLodKeep (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_ThinkLodKeep);
	if ((!E (g_)->vr_agpar_w && !E (g_)->vr_agpar_since) && E (g_)->vr_agg_state == qk::VR_AGG_IDLE)
	{
		return 1.0f;
	}
	g_.set (&qfields::vr_aglod_on, 0.0f);
	g_.set (&qfields::vr_aglod_n, 0.0f);
	g_.set (&qfields::vr_agp_lod_skip, qbi::max_ (0.0f, E (g_)->vr_agp_lod_skip - 1.0f));
	return 0.0f;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
