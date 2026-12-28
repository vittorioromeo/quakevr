// vr_dirparry.cpp -- the game code of QuakeC's vr_dirparry.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/combat.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_armedgrunt_play.h"
#include "decls/vr_armedgrunt_pose.h"
#include "decls/vr_melee.h"
#include "decls/vr_util.h"
#include "gview/vr_dirparry.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_radiuslist.h"
#include "vr/vr_weapon_ids.h"
#include "vr/vr_agpose_shared.h"

namespace
{
namespace fld
{
constexpr int vr_drp_pend_at = 4202;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_DRP_PlayerSeg = 20315;
constexpr int VR_DRP_Lunge = 20316;
constexpr int VR_DRP_LungeLine = 20317;
constexpr int VR_DRP_Baked = 20318;
constexpr int VR_DRP_Applies = 20319;
constexpr int VR_DRP_Done = 20320;
constexpr int VR_DRP_Stretch = 20321;
constexpr int VR_DRP_Marks = 20322;
constexpr int VR_DRP_PvpApplies = 20323;
constexpr int VR_DRP_PvpPair = 20324;
constexpr int VR_DRP_Eval = 20325;
constexpr int VR_DRP_Show = 20326;
constexpr int VR_DRP_Debug = 20327;
constexpr int VR_DRP_DebugLine = 20328;
constexpr int VR_DRP_DropHeld = 20329;
constexpr int VR_DRP_Frame = 20330;
constexpr int VR_DRP_HandLines = 20331;
constexpr int VR_DRP_TimingShare = 20332;
constexpr int VR_DRP_BecameValid = 20333;
constexpr int VR_DRP_Timing = 20334;
constexpr int VR_DRP_HeldThink = 20335;
constexpr int VR_DRP_Blow = 20336;
constexpr int VR_DRP_Effects = 20337;
constexpr int VR_DRP_ShowLines = 20338;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm ago {71975}; // "ago"
constexpr game::StrImm ahead {71974}; // "ahead"
constexpr game::StrImm dirparry_2f {71977}; // "dirparry %.2f"
constexpr game::StrImm dirparry_2f_s_0f_deg_off {71966}; // "dirparry %.2f%s: %.0f deg off square, gap %.1f"
constexpr game::StrImm dirparry_s_s_blow_held_back {71971}; // "dirparry: %s's blow held back %.2f s: your weapon %.1f un..."
constexpr game::StrImm dirparry_s_s_blow_lands_score {71972}; // "dirparry: %s's blow lands: score %.2f (%.0f deg off squar..."
constexpr game::StrImm dirparry_s_s_blow_parried_by {71973}; // "dirparry: %s's blow parried by hand %g: score %.2f (%.0f ..."
constexpr game::StrImm dirparry_s_s_held_blow_dropped {71968}; // "dirparry: %s's held blow dropped: %s\n"
constexpr game::StrImm dirparry_timing_in_place_2f_s {71976}; // "dirparry: timing: in place %.2f s before, %.2f s late: x%..."
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm its_swing_cut_short {71969}; // "its swing cut short"
constexpr game::StrImm parried {71967}; // " PARRIED"
constexpr game::StrImm vr_drp_held {71970}; // "vr_drp_held"
constexpr game::StrImm well_timed {53795}; // " (well timed)"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_dirparry.qc:114
float VR_DRP_PlayerSeg (Ent pl, float h)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DRP_PlayerSeg);
	float ok;
	glm::vec3 grip;
	// (VR_Melee_Line's helpers read self: VR_Parry_HandFor)
	{
		const SelfScope selfScope (pl);
		ok = qc::VR_Parry_WeaponLine (pl, h);
		grip = G->vr_mline_grip;
	}
	if (!QI (ok))
	{
		return 0.0f;
	}
	G->vr_drp_pa = grip;
	G->vr_drp_pb = G->vr_parry_end;
	if (qbi::vlen (G->vr_drp_pb - G->vr_drp_pa) < 8.0f)
	{
		// (held near its far end: all of it)
		G->vr_drp_pa = G->vr_parry_butt;
	}
	return 1.0f;
}

// vr_dirparry.qc:135
float VR_DRP_Lunge (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DRP_Lunge);
	if (((E (g_)->vr_ag || E (g_)->vr_eshove_striking || E (g_)->vr_dummy_striking) || G->vr_parry_test_force) ||
	    qbi::cvar_hget (G->cvarh_vr_parry_test_guard))
	{
		return 0.0f;
	}
	return bi::blowlunge (g_);
}

// vr_dirparry.qc:148
void VR_DRP_LungeLine (Ent g_, Ent pl, glm::vec3 a, glm::vec3 b)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DRP_LungeLine);
	glm::vec3 v0;
	glm::vec3 from = E (g_)->origin;
	glm::vec3 to = E (pl)->origin;
	b.z = 0.0f;
	a.z = 0.0f;
	to.z = 0.0f;
	from.z = 0.0f;
	qc::VR_AG_SegDist (from, to, a, b);
	glm::vec3 at = from + ((to - from) * G->vr_ag_seg_s);
	glm::vec3 head = qc::VRGetHeadPos (pl);
	float t90 = qbi::min_ (E (g_)->absmin.z, E (pl)->absmin.z);
	v0.x = at.x;
	v0.y = at.y;
	v0.z = t90;
	G->vr_drp_la = v0;
	float t91 = qbi::max_ (E (g_)->absmax.z, head.z);
	v0.x = at.x;
	v0.y = at.y;
	v0.z = t91;
	G->vr_drp_lb = v0;
}

// vr_dirparry.qc:162
float VR_DRP_Baked (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DRP_Baked);
	// if((!(g.flags & FL_ONGROUND) && !(g.flags & (FL_FLY | FL_SWIM))) || g.vr_eshove_striking || g.vr_dummy_striking ||
	if ((((!(float)((int)E (g_)->flags & (int)qk::FL_ONGROUND) && !(float)((int)E (g_)->flags & (int)3.0f)) ||
	      E (g_)->vr_eshove_striking || E (g_)->vr_dummy_striking) ||
	     G->vr_parry_test_force) ||
	    qbi::cvar_hget (G->cvarh_vr_parry_test_guard))
	{
		return 0.0f;
	}
	return bi::blowline (g_, 0.0f, 0.0f);
}

// vr_dirparry.qc:174
float VR_DRP_Applies (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DRP_Applies);
	if (!QI (E (g_)->vr_ag))
	{
		return qc::VR_DRP_Lunge (g_) || (qc::VR_DRP_Baked (g_) > 0.0f);
	}
	float t0 = (E (g_)->vr_ag_act != qk::VR_AGP_SWING) || E (g_)->vr_eshove_striking;
	if (QI (t0))
	{
		return 0.0f;
	}
	int w = G->vr_drp_w ? G->vr_drp_w.ofs () : E (g_)->vr_ag_prop.ofs ();
	// return w && VR_AG_Class(w.weapon) == VR_AG_CLASS_MELEE && w.weapon != WID_CHAINSAW;
	if (w)
	{
		t0 = qc::VR_AG_Class (E (w)->weapon) == VR_AG_CLASS_MELEE;
	}
	return QF (w) && t0 && (E (w)->weapon != 14.0f);
}

// vr_dirparry.qc:189
float VR_DRP_Done (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DRP_Done);
	int ternary;
	if (E (g_)->vr_drp_swing <= 0.0f)
	{
		return 0.0f;
	}
	if (E (g_)->vr_ag != 0.0f)
	{
		return E (g_)->vr_drp_swing == E (g_)->vr_ag_act_at;
	}
	if (E (g_)->vr_melee_begun > 0.0f)
	{
		ternary = QI (E (g_)->vr_drp_swing == E (g_)->vr_melee_begun);
		return QF (ternary);
	}
	ternary = QI ((G->time - E (g_)->vr_drp_swing) < 0.5f);
	return QF (ternary);
}

// vr_dirparry.qc:204
glm::vec3 VR_DRP_Stretch (Ent g_, glm::vec3 m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DRP_Stretch);
	glm::vec3 v0;
	float y = E (g_)->angles.y * 0.0174532998f;
	float t0 = qbi::cos (y);
	float t90 = qbi::sin (y);
	v0.x = t0;
	v0.y = t90;
	v0.z = 0.0f;
	glm::vec3 fw = v0;
	return fw * qbi::min_ (qk::VR_DRP_STRETCH, qbi::max_ (0.0f, qdot (m - E (g_)->origin, fw) - G->vr_blow_more_x));
}

// vr_dirparry.qc:216
float VR_DRP_Marks (glm::vec3 px, glm::vec3 sq, float gap)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DRP_Marks);
	float contact = qbi::max_ (0.5f, qbi::cvar_hget (G->cvarh_vr_dirparry_contact));
	float lenient = qbi::min_ (89.0f, qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_dirparry_angle)));
	// (the angle's marks none)
	float zero = qbi::min_ (90.0f, qbi::max_ (lenient + 1.0f, qbi::cvar_hget (G->cvarh_vr_dirparry_angle_zero)));
	// (the meeting's marks none this past it)
	float fall = contact * (qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_dirparry_falloff)) - 1.0f);
	float t0 = qbi::vlen (qc::VR_Cross (px, sq));
	G->vr_drp_m_off = bi::atan2 (t0, qbi::fabs (qdot (px, sq))) * 57.2957802f;
	G->vr_drp_m_angle = G->vr_drp_m_off <= lenient
	                        ? 1.0f
	                        : qbi::max_ (0.0f, (zero - G->vr_drp_m_off) / qbi::max_ (1.0f, zero - lenient));
	G->vr_drp_m_contact = gap <= contact ? 1.0f : (fall <= 0.0f ? 0.0f : qbi::max_ (0.0f, 1.0f - ((gap - contact) / fall)));
	return G->vr_drp_m_angle * G->vr_drp_m_contact;
}

// vr_dirparry.qc:241
float VR_DRP_PvpApplies (Ent g_, float blowhand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DRP_PvpApplies);
	G->vr_drp_pvp = 0.0f;
	if (blowhand <= 0.0f || !(float)((int)E (g_)->flags & (int)qk::FL_CLIENT))
	{
		return 0.0f;
	}
	float t4 = blowhand - 1.0f;
	float wid = (E (g_)->weapon * (t4 != 0.0f)) + (E (g_)->weapon2 * (t4 == 0.0f));
	// (kept while his hands are tracked or posed: VR, bots and flat-screen play,
	// whose button swings pose the hand along the swing: syshands2, vr_systems_test 74)
	float at = bi::handlineat (g_, blowhand - 1.0f, 0.0f);
	if (((qc::VR_AG_Class (wid) != VR_AG_CLASS_MELEE) || (wid == WID_CHAINSAW) || (at < 0.0f)) ||
	    (G->time - at) > qk::VR_DRP_LOOKBACK || qveq (G->vr_blow_a, G->vr_blow_b))
	{
		return 0.0f;
	}
	G->vr_drp_pvp = blowhand;
	return 1.0f;
}

// vr_dirparry.qc:261
float VR_DRP_PvpPair (Ent g_, Ent pl)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DRP_PvpPair);
	float h = G->vr_drp_pvp - 1.0f;
	float best = 99999.0f;
	float span = -1.0f;
	float t1 = bi::handlineat (g_, h, 0.0f);
	glm::vec3 na = G->vr_blow_a;
	glm::vec3 nb = G->vr_blow_b;
	float back = 1.0f;
	while (frame.turn ())
	{
		float t1_87340 = t1 >= 0.0f;
		float t0_87317 = (back < 32.0f) && t1_87340;
		if (QI (t0_87317))
		{
			t1_87340 = (G->time - t1) <= qk::VR_DRP_LOOKBACK;
		}
		if (!(t0_87317 && t1_87340))
			break;
		float t0 = bi::handlineat (g_, h, back);
		glm::vec3 oa = G->vr_blow_a;
		glm::vec3 ob = G->vr_blow_b;
		if ((t0 < 0.0f) || (t0 >= t1))
		{
			return span;
		}
		// (his hand held the weapon in both)
		if (qvne (na, nb) && qvne (oa, ob))
		{
			float ph = 0.0f;
			while (frame.turn () && (ph < 2.0f))
			{
				t0_87317 = qc::VR_DRP_PlayerSeg (pl, ph);
				if (!QI (t0_87317))
				{
				}
				else
				{
					float k = 0.0f;
					while (frame.turn () && (k <= 8.0f))
					{
						float s = k / 8.0f;
						float d = qc::VR_AG_SegDist (oa + ((na - oa) * s), ob + ((nb - ob) * s), G->vr_drp_pa, G->vr_drp_pb);
						if (d < best)
						{
							best = d;
							span = t1 - t0;
							G->vr_drp_ka0 = oa;
							G->vr_drp_kb0 = ob;
							G->vr_drp_ka1 = na;
							G->vr_drp_kb1 = nb;
						}
						k = k + 1.0f;
					}
				}
				ph = ph + 1.0f;
			}
		}
		t1 = t0;
		na = oa;
		nb = ob;
		back = back + 1.0f;
	}
	return span;
}

// vr_dirparry.qc:312
float VR_DRP_Eval (Ent g_, Ent w, Ent pl, float ahead)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DRP_Eval);
	glm::vec3 v0;
	G->vr_drp_hand = -1.0f;
	G->vr_drp_score = 0.0f;
	G->vr_drp_gap = 9999.0f;
	G->vr_drp_off = 90.0f;
	G->vr_drp_tau = 0.0f;
	G->vr_drp_evals = G->vr_drp_evals + 1.0f;
	float pvp = (G->vr_drp_pvp > 0.0f) && (float)((int)E (g_)->flags & (int)qk::FL_CLIENT);
	float baked = (!E (g_)->vr_ag) && (!pvp);
	if (baked != 0.0f)
	{
		F (OFS_RETURN) = qc::VR_DRP_Lunge (g_);
	}
	float lunge = baked && F (OFS_RETURN);
	float strikers = 1.0f;
	glm::vec3 a1 = glm::vec3 (0.0f, 0.0f, 0.0f);
	glm::vec3 b1 = glm::vec3 (0.0f, 0.0f, 0.0f);
	// (an armed humanoid's, another player's: its line last frame)
	glm::vec3 a0 = glm::vec3 (0.0f, 0.0f, 0.0f);
	glm::vec3 b0 = glm::vec3 (0.0f, 0.0f, 0.0f);
	float dt = 0.0f;
	glm::vec3 va = glm::vec3 (0.0f, 0.0f, 0.0f);
	glm::vec3 vb = glm::vec3 (0.0f, 0.0f, 0.0f);
	if (lunge != 0.0f)
	{
		// (read at the blow)
		ahead = 0.0f;
	}
	else if (pvp != 0.0f)
	{
		// (his swing as it went: no way ahead to follow, it is his hand's)
		ahead = 0.0f;
		G->vr_drp_pvp_n = G->vr_drp_pvp_n + 1.0f;
		dt = qc::VR_DRP_PvpPair (g_, pl);
		a0 = G->vr_drp_ka0;
		b0 = G->vr_drp_kb0;
		a1 = G->vr_drp_ka1;
		b1 = G->vr_drp_kb1;
		if ((dt > 0.00100000005f) && (dt <= 0.25f))
		{
			va = (a1 - a0) * (1.0f / dt);
			vb = (b1 - b0) * (1.0f / dt);
		}
		else
		{
			dt = 0.0f;
			// (no line of his swing: nothing to meet)
			strikers = 0.0f;
		}
	}
	else if (baked != 0.0f)
	{
		strikers = qc::VR_DRP_Baked (g_);
		if (strikers > 0.0f)
		{
			a1 = G->vr_blow_a;
			b1 = G->vr_blow_b;
		}
		dt = qbi::max_ (0.0f, G->vr_drp_back);
	}
	else
	{
		qc::VR_AG_WeaponLine (w);
		a1 = G->vr_ag_wa;
		b1 = G->vr_ag_wb;
		a0 = E (w)->vr_drp_a0;
		b0 = E (w)->vr_drp_b0;
		dt = G->time - E (w)->vr_drp_t0;
		if ((E (w)->vr_drp_t0 > 0.0f) && (dt > 0.00100000005f) && (dt < 0.100000001f))
		{
			va = (a1 - a0) * (1.0f / dt);
			vb = (b1 - b0) * (1.0f / dt);
		}
		else
		{
			dt = 0.0f;
		}
	}
	G->vr_drp_na = a1;
	G->vr_drp_nb = b1;
	float contact = qbi::max_ (0.5f, qbi::cvar_hget (G->cvarh_vr_dirparry_contact));
	float lenient = qbi::min_ (89.0f, qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_dirparry_angle)));
	// (the angle's marks none)
	float zero = qbi::min_ (90.0f, qbi::max_ (lenient + 1.0f, qbi::cvar_hget (G->cvarh_vr_dirparry_angle_zero)));
	// (the meeting's marks none this past it)
	float fall = contact * (qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_dirparry_falloff)) - 1.0f);
	float span = dt + qbi::max_ (0.0f, ahead);
	// (samples along its way: two a frame)
	float n = 4.0f + (2.0f * qbi::ceil ((baked != 0.0f ? span : qbi::max_ (0.0f, ahead)) * 72.0f));
	if (pvp != 0.0f)
	{
		// (another player's: its one frame's sweep finely, where it crossed your weapon)
		n = 16.0f;
	}
	glm::vec3 keepA = glm::vec3 (0.0f, 0.0f, 0.0f);
	glm::vec3 keepB = glm::vec3 (0.0f, 0.0f, 0.0f);
	float h = 0.0f;
	while (frame.turn () && (h < 2.0f))
	{
		if (!QI (qc::VR_DRP_PlayerSeg (pl, h)))
		{
		}
		else
		{
			glm::vec3 pa = G->vr_drp_pa;
			glm::vec3 pb = G->vr_drp_pb;
			float st = 0.0f;
			while (frame.turn () && (st < strikers))
			{
				// (a baked line's stretch)
				glm::vec3 on = glm::vec3 (0.0f, 0.0f, 0.0f);
				if (baked && (!lunge))
				{
					bi::blowline (g_, 0.0f, st);
					on = qc::VR_DRP_Stretch (g_, (pa + pb) * 0.5f);
				}
				float best = 9999.0f;
				float bt = 0.0f;
				float bs = 0.0f;
				float bp = 0.0f;
				glm::vec3 ea = glm::vec3 (0.0f, 0.0f, 0.0f);
				glm::vec3 eb = glm::vec3 (0.0f, 0.0f, 0.0f);
				if (lunge != 0.0f)
				{
					qc::VR_DRP_LungeLine (g_, pl, pa, pb);
					ea = G->vr_drp_la;
					eb = G->vr_drp_lb;
					best = qc::VR_AG_SegDist (ea, eb, pa, pb);
					bs = G->vr_ag_seg_s;
					bp = G->vr_ag_seg_t;
				}
				float k = 0.0f;
				while (frame.turn () && (!lunge) && (k <= n))
				{
					float tau = (0.0f - dt) + ((span * k) / n);
					glm::vec3 sa = a1 + (va * tau);
					glm::vec3 sb = b1 + (vb * tau);
					if (baked != 0.0f)
					{
						bi::blowline (g_, tau, st);
						sa = G->vr_blow_a + on;
						sb = G->vr_blow_b + on;
					}
					float d = qc::VR_AG_SegDist (sa, sb, pa, pb);
					if (d < best)
					{
						best = d;
						bt = tau;
						bs = G->vr_ag_seg_s;
						bp = G->vr_ag_seg_t;
						ea = sa;
						eb = sb;
					}
					if (d <= contact)
					{
						// (the first meeting on its way)
						break;
					}
					k = k + 1.0f;
				}
				glm::vec3 axis = qbi::normalize (eb - ea);
				glm::vec3 sw = glm::vec3 (0.0f, 0.0f, 0.0f);
				glm::vec3 v = va + ((vb - va) * bs);
				glm::vec3 turn = glm::vec3 (0.0f, 0.0f, 0.0f);
				if (lunge != 0.0f)
				{
					// (towards you)
					v = E (pl)->origin - E (g_)->origin;
					v.z = 0.0f;
					v = qbi::normalize (v) * 1000.0f;
				}
				else if (baked != 0.0f)
				{
					bi::blowline (g_, bt - 0.0199999996f, st);
					glm::vec3 ba0 = G->vr_blow_a;
					glm::vec3 bb0 = G->vr_blow_b;
					bi::blowline (g_, bt + 0.0199999996f, st);
					v0 = qbi::normalize (G->vr_blow_b - G->vr_blow_a);
					turn = v0 - qbi::normalize (bb0 - ba0);
					v = (((G->vr_blow_a + ((G->vr_blow_b - G->vr_blow_a) * bs)) - ba0) - ((bb0 - ba0) * bs)) * 25.0f;
				}
				else if (dt > 0.0f)
				{
					v0 = qbi::normalize (b1 - a1);
					turn = v0 - qbi::normalize (b0 - a0);
				}
				sw = turn - (axis * qdot (turn, axis));
				sw = qbi::vlen (sw) > 0.00999999978f ? sw * 1000.0f : glm::vec3 (0.0f, 0.0f, 0.0f);
				if (qveq (sw, glm::vec3 (0.0f, 0.0f, 0.0f)))
				{
					sw = v - (axis * qdot (v, axis));
				}
				if (qbi::vlen (sw) < 20.0f)
				{
					// (its blade still: its way taken as towards you)
					sw = E (pl)->origin - E (g_)->origin;
					sw = sw - (axis * qdot (sw, axis));
				}
				sw = qbi::normalize (sw);
				// (square to its blade and its way)
				glm::vec3 sq = qbi::normalize (qc::VR_Cross (axis, sw));
				glm::vec3 px = qbi::normalize (pb - pa);
				float score = qc::VR_DRP_Marks (px, sq, best);
				float off = G->vr_drp_m_off;
				float angleScore = G->vr_drp_m_angle;
				float cs = G->vr_drp_m_contact;
				if ((G->vr_drp_hand < 0.0f) || (score > G->vr_drp_score))
				{
					G->vr_drp_hand = h;
					G->vr_drp_score = score;
					G->vr_drp_gap = best;
					G->vr_drp_off = off;
					G->vr_drp_tau = bt;
					G->vr_drp_ea = ea;
					G->vr_drp_eb = eb;
					G->vr_drp_sweep = sw;
					G->vr_drp_ne = ea + ((eb - ea) * bs);
					G->vr_drp_np = pa + ((pb - pa) * bp);
					G->vr_drp_at = (G->vr_drp_ne + G->vr_drp_np) * 0.5f;
					G->vr_drp_sq = sq;
					v0.x = lenient;
					v0.y = zero;
					v0.z = contact;
					G->vr_drp_lims = v0;
					G->vr_drp_limz = contact + fall;
					G->vr_drp_amark = angleScore;
					G->vr_drp_cmark = cs;
					if (lunge != 0.0f)
					{
						G->vr_drp_s1a = ea;
						G->vr_drp_s0a = ea;
						G->vr_drp_s1b = eb;
						G->vr_drp_s0b = eb;
					}
					else if (baked != 0.0f)
					{
						bi::blowline (g_, 0.0f - dt, st);
						G->vr_drp_s0a = G->vr_blow_a + on;
						G->vr_drp_s0b = G->vr_blow_b + on;
						bi::blowline (g_, span - dt, st);
						G->vr_drp_s1a = G->vr_blow_a + on;
						G->vr_drp_s1b = G->vr_blow_b + on;
					}
					else
					{
						G->vr_drp_s0a = a1 - (va * dt);
						G->vr_drp_s0b = b1 - (vb * dt);
						G->vr_drp_s1a = a1 + (va * (span - dt));
						G->vr_drp_s1b = b1 + (vb * (span - dt));
					}
					keepA = pa;
					keepB = pb;
				}
				st = st + 1.0f;
			}
		}
		h = h + 1.0f;
	}
	if (G->vr_drp_hand >= 0.0f)
	{
		G->vr_drp_pa = keepA;
		G->vr_drp_pb = keepB;
	}
	return G->vr_drp_score;
}

// vr_dirparry.qc:552
void VR_DRP_Show (Ent, Ent w, float parried)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DRP_Show);
	float ternary;
	int ternary_77503;
	if ((!G->vr_dv_on) || (G->vr_drp_hand < 0.0f))
	{
		return;
	}
	if (parried != 0.0f)
	{
		ternary = 1.0f;
	}
	else
	{
		ternary = 0.0f;
	}
	bi::debugdisarm (w, qk::VR_DV_DIR_YOURS, G->vr_drp_pa, G->vr_drp_pb, ternary);
	bi::debugdisarm (w, qk::VR_DV_DIR_BLADE, G->vr_drp_ea, G->vr_drp_eb, 0.0f);
	bi::debugdisarm (w, qk::VR_DV_DIR_WAY, G->vr_drp_at, G->vr_drp_at + (G->vr_drp_sweep * 12.0f), 0.0f);
	glm::vec3 v0 = G->vr_drp_at + glm::vec3 (0.0f, 0.0f, 4.0f);
	if (parried != 0.0f)
	{
		ternary_77503 = qstr::parried.id ();
	}
	else
	{
		ternary_77503 = qstr::empty.id ();
	}
	bi::sprintf (qstr::dirparry_2f_s_0f_deg_off, G->vr_drp_score, ternary_77503, G->vr_drp_off, G->vr_drp_gap);
	bi::debugdisarmnote (w, 0.0f, v0, Str (QI (F (OFS_RETURN))));
}

// vr_dirparry.qc:574
void VR_DRP_Debug (Ent g_, float verdict)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DRP_Debug);
	glm::vec3 v0, v1, v2, v3, v4;
	if (!qbi::cvar_hget (G->cvarh_vr_dirparry_debug) || (G->vr_drp_hand < 0.0f))
	{
		return;
	}
	bi::debugdirparry (1.0f, G->vr_drp_ea, G->vr_drp_eb);
	bi::debugdirparry (2.0f, G->vr_drp_s0a, G->vr_drp_s0b);
	bi::debugdirparry (3.0f, G->vr_drp_s1a, G->vr_drp_s1b);
	bi::debugdirparry (4.0f, G->vr_drp_pa, G->vr_drp_pb);
	bi::debugdirparry (5.0f, G->vr_drp_at, G->vr_drp_at + (G->vr_drp_sweep * 12.0f));
	float half = qbi::max_ (6.0f, qbi::vlen (G->vr_drp_pb - G->vr_drp_pa) * 0.5f);
	bi::debugdirparry (6.0f, G->vr_drp_np - (G->vr_drp_sq * half), G->vr_drp_np + (G->vr_drp_sq * half));
	bi::debugdirparry (7.0f, G->vr_drp_ne, G->vr_drp_np);
	float t90 = qbi::cvar_hget (G->cvarh_vr_dirparry_threshold);
	v0.x = G->vr_drp_score;
	v0.y = t90;
	v0.z = G->vr_drp_cut;
	v1.x = G->vr_drp_off;
	v1.y = G->vr_drp_lims.x;
	v1.z = G->vr_drp_lims.y;
	v2.x = G->vr_drp_gap;
	v2.y = G->vr_drp_lims.z;
	v2.z = G->vr_drp_limz;
	v3.x = G->vr_drp_amark;
	v3.y = G->vr_drp_cmark;
	v3.z = 0.0f;
	float ternary = G->vr_drp_hand == qk::cVR_MainHand ? 1.0f : 0.0f;
	float t91 = qc::VR_AGP_Speed (g_);
	v4.x = ternary;
	v4.y = G->vr_drp_tau;
	v4.z = t91;
	float shown = bi::debugdirparrynote (verdict, G->vr_drp_at, v0, v1, v2, v3, v4);
	G->vr_drp_dbg_n = G->vr_drp_dbg_n + shown;
	if (verdict < qk::VR_DRP_SHOW_LIVE)
	{
		G->vr_drp_dbg_final = G->vr_drp_dbg_final + shown;
	}
}

// vr_dirparry.qc:606
void VR_DRP_DebugLine (Ent w)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DRP_DebugLine);
	glm::vec3 ternary, ternary_77505;
	if (!qbi::cvar_hget (G->cvarh_vr_dirparry_debug) || E (w)->vr_drp_dbg_t == G->time)
	{
		return;
	}
	qc::VR_AG_WeaponLine (w);
	float fresh = E (w)->vr_drp_dbg_t > 0.0f && (G->time - E (w)->vr_drp_dbg_t) < 0.100000001f;
	if (fresh != 0.0f)
	{
		ternary = E (w)->vr_drp_dbg_a0;
	}
	else
	{
		ternary = G->vr_ag_wa;
	}
	if (fresh != 0.0f)
	{
		ternary_77505 = E (w)->vr_drp_dbg_b0;
	}
	else
	{
		ternary_77505 = G->vr_ag_wb;
	}
	float gap = bi::debugdirparryline (w, G->vr_ag_wa, G->vr_ag_wb, ternary, ternary_77505);
	if (gap >= 0.0f)
	{
		G->vr_drp_line_n = G->vr_drp_line_n + 1.0f;
		G->vr_drp_line_worst = qbi::max_ (G->vr_drp_line_worst, gap);
	}
	w.set (&qfields::vr_drp_dbg_a0, G->vr_ag_wa);
	w.set (&qfields::vr_drp_dbg_b0, G->vr_ag_wb);
	w.set (&qfields::vr_drp_dbg_t, G->time);
}

// vr_dirparry.qc:630
void VR_DRP_DropHeld (Ent g_, Str why)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DRP_DropHeld);
	if (E (g_)->vr_drp_pend > 0.0f)
	{
		// (dropped: an end too)
		G->vr_drp_held_done = G->vr_drp_held_done + 1.0f;
		bi::dprint (bi::sprintf (qstr::dirparry_s_s_held_blow_dropped, E (g_)->classname.bits (), why));
	}
	g_.set (&qfields::vr_drp_pend, 0.0f);
}

// vr_dirparry.qc:641
void VR_DRP_Frame (Ent g_, Ent w)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DRP_Frame);
	if (QCPP_ENOT (w) || (E (w)->vr_drp_t0 == G->time))
	{
		// (once a frame)
		return;
	}
	qc::VR_DRP_DebugLine (w);
	int pl = E (g_)->enemy.ofs ();
	// float live = g.vr_ag_act == VR_AGP_SWING && w.weapon != WID_CHAINSAW && g.health > 0 &&
	float live = ((((E (g_)->vr_ag_act == qk::VR_AGP_SWING) && (E (w)->weapon != 14.0f) && (E (g_)->health > 0.0f)) &&
	               QF (pl) && (float)((int)E (pl)->flags & (int)qk::FL_CLIENT)) &&
	              E (pl)->health > 0.0f) &&
	             !(!(float)((int)E (pl)->vrbits0 & (int)qk::QVR_VRBITS0_HANDSTRACKED));
	if (!QI (live))
	{
		w.set (&qfields::vr_drp_t0, 0.0f);
		qc::VR_DRP_DropHeld (g_, qstr::its_swing_cut_short);
		return;
	}
	qc::VR_AGP_Times (g_);
	float s = G->time - E (g_)->vr_ag_act_at;
	float left = E (w)->vr_ag_left && E (g_)->vr_ag_prop2.bits ();
	float struck = left != 0.0f ? E (g_)->vr_ag_act_hitl : E (g_)->vr_ag_act_hit;
	float pending = E (g_)->vr_drp_pend > 0.0f;
	float parried = 0.0f;
	if ((s >= G->vr_agp_tw) && (((s < (G->vr_agp_tw + G->vr_agp_ts)) && (!struck)) || pending) &&
	    !qc::VR_DRP_Done (g_) && (qbi::vlen (E (pl)->origin - E (g_)->origin) < 150.0f))
	{
		qc::VR_DRP_Eval (g_, w, Ent (pl), 0.0f);
		parried = ((G->vr_drp_hand >= 0.0f) &&
		           (G->vr_drp_gap <= qbi::max_ (0.5f, qbi::cvar_hget (G->cvarh_vr_dirparry_contact))) &&
		           (G->vr_drp_score >= qbi::cvar_hget (G->cvarh_vr_dirparry_threshold))) &&
		          qc::VR_PoseParries (Ent (pl));
		qc::VR_DRP_Show (g_, w, parried);
		if (!QI (parried))
		{
			float thr = qbi::cvar_hget (G->cvarh_vr_dirparry_threshold);
			qc::VR_DRP_Debug (g_,
			                  pending != 0.0f
			                      ? qk::VR_DRP_SHOW_HELD
			                      : qk::VR_DRP_SHOW_LIVE +
			                            (G->vr_drp_score >= thr
			                                 ? qk::VR_DRP_SHOW_PARRIED
			                                 : (G->vr_drp_score > 0.0f ? qk::VR_DRP_SHOW_PARTIAL : qk::VR_DRP_SHOW_MISS)));
		}
		if (parried != 0.0f)
		{
			G->vr_drp_forced = 1.0f;
			G->vr_drp_w = w;
			G->vr_drp_due = pending != 0.0f ? E (g_)->vr_drp_pend_at : 0.0f;
			// (the parry's events; dealt: vr_dirparry_through_armed's)
			float through = qc::VR_Parry (Ent (pl), g_, g_, pending != 0.0f ? E (g_)->vr_drp_pend : 20.0f);
			G->vr_drp_due = 0.0f;
			G->vr_drp_w = G->world;
			G->vr_drp_forced = 0.0f;
			if (through > 0.0f)
			{
				G->vr_dmg_dealonly = 1.0f;
				qc::T_Damage (Ent (pl), g_, g_, through);
			}
			G->vr_drp_early = G->vr_drp_early + 1.0f;
			// (no blow from this swing)
			g_.set (&qfields::vr_ag_act_hit, 1.0f);
			g_.set (&qfields::vr_ag_act_hitl, 1.0f);
			if (pending != 0.0f)
			{
				// (a held blow parried)
				G->vr_drp_held_done = G->vr_drp_held_done + 1.0f;
			}
			g_.set (&qfields::vr_drp_pend, 0.0f);
		}
	}
	if ((pending && (E (g_)->vr_drp_pend > 0.0f)) && G->time >= E (g_)->vr_drp_pend_until)
	{
		G->vr_drp_held_done = G->vr_drp_held_done + 1.0f;
		float hurt = E (g_)->vr_drp_pend;
		g_.set (&qfields::vr_drp_pend, 0.0f);
		G->vr_drp_release = 1.0f;
		G->vr_drp_w = w;
		qc::T_Damage (Ent (pl), g_, g_, hurt);
		G->vr_drp_w = G->world;
		G->vr_drp_release = 0.0f;
	}
	qc::VR_AG_WeaponLine (w);
	w.set (&qfields::vr_drp_a0, G->vr_ag_wa);
	w.set (&qfields::vr_drp_b0, G->vr_ag_wb);
	w.set (&qfields::vr_drp_t0, G->time);
}

// vr_dirparry.qc:719
void VR_DRP_HandLines (Ent pl)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DRP_HandLines);
	// (the last reading's)
	glm::vec3 keepA = G->vr_drp_pa;
	glm::vec3 keepB = G->vr_drp_pb;
	float h = 0.0f;
	while (frame.turn () && (h < 2.0f))
	{
		if (qc::VR_DRP_PlayerSeg (pl, h) != 0.0f)
		{
			bi::handlineadd (pl, h, G->vr_drp_pa, G->vr_drp_pb);
		}
		else
		{
			bi::handlineadd (pl, h, glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
		}
		h = h + 1.0f;
	}
	G->vr_drp_pa = keepA;
	G->vr_drp_pb = keepB;
}

// vr_dirparry.qc:741
float VR_DRP_TimingShare (float lead, float late)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DRP_TimingShare);
	float least = qbi::min_ (1.0f, qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_dirparry_offtime)));
	float t0 = lead - qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_dirparry_timed_window));
	float early = qbi::max_ (0.0f, t0) / qbi::max_ (0.00100000005f, qbi::cvar_hget (G->cvarh_vr_dirparry_offtime_fade));
	t0 = late - qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_dirparry_late_grace));
	float tardy = qbi::max_ (0.0f, t0) / qbi::max_ (0.00100000005f, qbi::cvar_hget (G->cvarh_vr_dirparry_late_fade));
	float x = qbi::min_ (1.0f, qbi::max_ (early, tardy));
	return 1.0f - ((((1.0f - least) * x) * x) * (3.0f - (2.0f * x)));
}

// vr_dirparry.qc:756
float VR_DRP_BecameValid (Ent g_, Ent pl, float h)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DRP_BecameValid);
	float window = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_dirparry_timed_window));
	float span = window + qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_dirparry_offtime_fade));
	float threshold = qbi::cvar_hget (G->cvarh_vr_dirparry_threshold);
	float lunge = !E (g_)->vr_ag && qc::VR_DRP_Lunge (g_);
	glm::vec3 ea = G->vr_drp_ea;
	glm::vec3 eb = G->vr_drp_eb;
	glm::vec3 sq = G->vr_drp_sq;
	G->vr_drp_lead = 0.0f;
	float back = 0.0f;
	while (frame.turn () && (back < 128.0f))
	{
		float at = bi::handlineat (pl, h, back);
		if (at < 0.0f || (G->time - at) > span)
		{
			// (held there all along: early)
			G->vr_drp_lead = qbi::max_ (G->vr_drp_lead, span + 0.00100000005f);
			return 0.0f;
		}
		G->vr_drp_lead = G->time - at;
		glm::vec3 a = G->vr_blow_a;
		glm::vec3 b = G->vr_blow_b;
		if (qveq (a, b))
		{
			// (no weapon in that hand then)
			return G->vr_drp_lead <= window;
		}
		if (lunge != 0.0f)
		{
			// (a lunge's line is wherever its way meets your weapon)
			qc::VR_DRP_LungeLine (g_, pl, a, b);
			ea = G->vr_drp_la;
			eb = G->vr_drp_lb;
		}
		glm::vec3 v0 = qbi::normalize (b - a);
		float t91 = qc::VR_AG_SegDist (ea, eb, a, b);
		if (qc::VR_DRP_Marks (v0, sq, t91) < threshold)
		{
			return G->vr_drp_lead <= window;
		}
		back = back + 1.0f;
	}
	return 0.0f;
}

// vr_dirparry.qc:800
float VR_DRP_Timing (Ent g_, Ent pl, float h)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DRP_Timing);
	float timed = qc::VR_DRP_BecameValid (g_, pl, h);
	G->vr_drp_late = G->vr_drp_forced && (G->vr_drp_due > 0.0f)
	                     ? qbi::max_ (0.0f, (G->time - G->vr_drp_lead) - G->vr_drp_due)
	                     : 0.0f;
	G->vr_drp_share = qc::VR_DRP_TimingShare (G->vr_drp_lead, G->vr_drp_late);
	return timed;
}

// vr_dirparry.qc:810
void VR_DRP_HeldThink ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DRP_HeldThink);
	int f = G->self.ofs ();
	int g_ = E (f)->owner.ofs ();
	int pl = E (f)->enemy.ofs ();
	float keep = 0.0f;
	// (modelindex: removed
	if (((QF (g_) && E (g_)->modelindex && (E (g_)->health > 0.0f) &&
	      (float)((int)E (g_)->flags & (int)qk::FL_MONSTER) && (E (g_)->vr_drp_pend > 0.0f)) &&
	     QF (pl) && (float)((int)E (pl)->flags & (int)qk::FL_CLIENT)) &&
	    E (pl)->health > 0.0f && !(!(float)((int)E (pl)->vrbits0 & (int)qk::QVR_VRBITS0_HANDSTRACKED)) &&
	    (E (g_)->vr_parry_stagger_until <= G->time))
	{
		G->self = Ent (g_);
		float thr = qbi::cvar_hget (G->cvarh_vr_dirparry_threshold);
		G->vr_drp_back = qbi::max_ (0.00100000005f, G->frametime);
		qc::VR_DRP_Eval (Ent (g_), Ent (g_), Ent (pl), 0.0f);
		float parried = ((G->vr_drp_hand >= 0.0f) &&
		                 (G->vr_drp_gap <= qbi::max_ (0.5f, qbi::cvar_hget (G->cvarh_vr_dirparry_contact))) &&
		                 (G->vr_drp_score >= thr)) &&
		                qc::VR_PoseParries (Ent (pl));
		qc::VR_DRP_Show (Ent (g_), Ent (g_), parried);
		float hurt = E (g_)->vr_drp_pend;
		if (parried != 0.0f)
		{
			Ent (g_).set (&qfields::vr_drp_pend, 0.0f);
			G->vr_drp_forced = 1.0f;
			G->vr_drp_due = E (g_)->vr_drp_pend_at;
			float rest = qc::VR_Parry (Ent (pl), Ent (g_), Ent (g_), hurt);
			G->vr_drp_due = 0.0f;
			G->vr_drp_forced = 0.0f;
			G->vr_drp_early = G->vr_drp_early + 1.0f;
			if (rest > 0.0f)
			{
				G->vr_dmg_dealonly = 1.0f;
				// (what a parry lets through: vr_parry_reduction)
				qc::T_Damage (Ent (pl), Ent (g_), Ent (g_), rest);
			}
		}
		else if (G->time >= E (g_)->vr_drp_pend_until)
		{
			Ent (g_).set (&qfields::vr_drp_pend, 0.0f);
			G->vr_drp_release = 1.0f;
			qc::T_Damage (Ent (pl), Ent (g_), Ent (g_), hurt);
			G->vr_drp_release = 0.0f;
		}
		else
		{
			qc::VR_DRP_Debug (Ent (g_), qk::VR_DRP_SHOW_HELD);
			keep = 1.0f;
		}
		G->self = Ent (f);
	}
	else if (g_)
	{
		// (dead, staggered, you gone: a held blow dropped)
		Ent (g_).set (&qfields::vr_drp_pend, 0.0f);
	}
	if (keep != 0.0f)
	{
		// (the next server frame)
		Ent (f).set (&qfields::nextthink, G->time + 0.00100000005f);
		return;
	}
	bi::remove (Ent (f));
}

// vr_dirparry.qc:871
float VR_DRP_Blow (Ent pl, Ent g_, float damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DRP_Blow);
	float ternary, ternary_77507, ternary_77508, t0;
	float threshold = qbi::cvar_hget (G->cvarh_vr_dirparry_threshold);
	// (another player's swing: read as it went, never held back)
	float pvp = (G->vr_drp_pvp > 0.0f) && (float)((int)E (g_)->flags & (int)qk::FL_CLIENT);
	float baked = (!E (g_)->vr_ag) && (!pvp);
	if (pvp != 0.0f)
	{
		ternary = 0.0f;
	}
	else
	{
		if (baked != 0.0f)
		{
			F (OFS_RETURN) = qc::VR_DRP_Lunge (g_);
		}
		if (baked && F (OFS_RETURN))
		{
			ternary_77507 = 0.0f;
		}
		else
		{
			if (baked != 0.0f)
			{
				ternary_77508 = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_dirparry_stroke));
				// (a slowed swing's: as long a way)
			}
			else
			{
				t0 = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_dirparry_window));
				ternary_77508 = t0 / qc::VR_AGP_Speed (g_);
			}
			ternary_77507 = ternary_77508;
		}
		ternary = ternary_77507;
	}
	float window = ternary;
	G->vr_drp_deferred = 0.0f;
	G->vr_drp_cut = 0.0f;
	// (flatparry: a flat player's blow is read as ever -- the weapon it met is jolted, and one near it held back, the key
	// still in time -- but only a pose that may parry stops it or cuts it)
	const bool poseParries = qc::VR_PoseParries (pl);
	if (!QI (G->vr_drp_forced))
	{
		if ((baked && (E (g_)->vr_drp_pend > 0.0f)) && (!G->vr_drp_release))
		{
			g_.set (&qfields::vr_drp_pend, E (g_)->vr_drp_pend + damage);
			G->vr_drp_deferred = 1.0f;
			return -1.0f;
		}
		int w = baked || pvp ? g_.ofs () : (G->vr_drp_w ? G->vr_drp_w.ofs () : E (g_)->vr_ag_prop.ofs ());
		G->vr_drp_back = qk::VR_DRP_LOOKBACK;
		qc::VR_DRP_Eval (g_, Ent (w), pl, baked && G->vr_drp_release ? 0.0f : window);
		qc::VR_DRP_Show (g_, Ent (w), float (poseParries && G->vr_drp_score >= threshold));
		float met = (G->vr_drp_gap <= qbi::max_ (0.5f, qbi::cvar_hget (G->cvarh_vr_dirparry_contact))) &&
		            (G->vr_drp_score >= threshold) && poseParries;
		// (!met || (baked && vr_drp_tau > VR_DRP_SOON)))
		if ((!G->vr_drp_release) && (window > 0.0f) && (G->vr_drp_hand >= 0.0f) && (G->vr_drp_gap < qk::VR_DRP_NEAR) &&
		    (!met || (baked && (G->vr_drp_tau > 0.0199999996f))))
		{
			if (E (g_)->vr_drp_pend <= 0.0f)
			{
				F (OFS_RETURN) = qbi::min_ (window, qbi::max_ (0.0f, G->vr_drp_tau));
				QSETF (g_, fld::vr_drp_pend_at, 677407, G->time + F (OFS_RETURN));
			}
			if (!baked && E (g_)->vr_drp_pend <= 0.0f)
			{
				// (an armed one's: let go, parried or dropped by VR_DRP_Frame)
				G->vr_drp_held_n = G->vr_drp_held_n + 1.0f;
			}
			g_.set (&qfields::vr_drp_pend, qbi::max_ (E (g_)->vr_drp_pend, damage));
			g_.set (&qfields::vr_drp_pend_until, G->time + window);
			G->vr_drp_deferred = 1.0f;
			if (baked != 0.0f)
			{
				int f = bi::spawn ().ofs ();
				Ent (f).set (&qfields::classname, qstr::vr_drp_held);
				Ent (f).set (&qfields::owner, g_);
				Ent (f).set (&qfields::enemy, pl);
				Ent (f).set (&qfields::think, game::Fn (fnum::VR_DRP_HeldThink));
				Ent (f).set (&qfields::nextthink, G->time + 0.00100000005f);
			}
			bi::dprint (bi::sprintf (qstr::dirparry_s_s_blow_held_back, E (g_)->classname.bits (), window, G->vr_drp_gap));
			qc::VR_DRP_Debug (g_, qk::VR_DRP_SHOW_HELD);
			return -1.0f;
		}
	}
	if (((G->vr_drp_hand < 0.0f) || (G->vr_drp_score < threshold) || (G->vr_drp_score <= 0.0f)) || !poseParries)
	{
		if ((G->vr_drp_score > 0.0f) && (threshold > 0.0f) && poseParries)
		{
			F (OFS_RETURN) = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_dirparry_partial));
			F (OFS_PARM0) = 1.0f;
			F (OFS_PARM1) = G->vr_drp_score / threshold;
			t0 = F (OFS_RETURN);
			QCPP_BUILTIN (677470, 2, 57); // min
			G->vr_drp_cut = t0 * F (OFS_RETURN);
		}
		bi::dprint (bi::sprintf (qstr::dirparry_s_s_blow_lands_score,
		                         E (g_)->classname.bits (),
		                         G->vr_drp_score,
		                         G->vr_drp_off,
		                         G->vr_drp_gap,
		                         G->vr_drp_cut));
		qc::VR_DRP_Debug (g_, G->vr_drp_score > 0.0f ? qk::VR_DRP_SHOW_PARTIAL : qk::VR_DRP_SHOW_MISS);
		return -1.0f;
	}
	// (a player's swing: one blow, his own rearm after it)
	if (!QI (pvp))
	{
		g_.set (&qfields::vr_drp_swing,
		        !QI (baked) ? E (g_)->vr_ag_act_at : (E (g_)->vr_melee_begun > 0.0f ? E (g_)->vr_melee_begun : G->time));
	}
	g_.set (&qfields::vr_drp_by, G->vr_drp_hand);
	float t92 = qc::VR_DRP_Timing (g_, pl, G->vr_drp_hand);
	G->vr_drp_ag_timed = t92;
	g_.set (&qfields::vr_drp_timed, t92);
	G->vr_drp_ag_timing = G->vr_drp_share;
	g_.set (&qfields::vr_drp_timing, G->vr_drp_share);
	G->vr_drp_parries = G->vr_drp_parries + 1.0f;
	G->vr_parry_at = G->vr_drp_at;
	F (OFS_RETURN) = qbi::fabs (G->vr_drp_tau);
	bi::dprint (bi::sprintf (qstr::dirparry_s_s_blow_parried_by,
	                         E (g_)->classname.bits (),
	                         G->vr_drp_hand,
	                         G->vr_drp_score,
	                         G->vr_drp_off,
	                         G->vr_drp_gap,
	                         F (OFS_RETURN),
	                         G->vr_drp_tau > 0.0f ? qstr::ahead.id () : qstr::ago.id ()));
	bi::dprint (bi::sprintf (qstr::dirparry_timing_in_place_2f_s,
	                         G->vr_drp_lead,
	                         G->vr_drp_late,
	                         G->vr_drp_share,
	                         E (g_)->vr_drp_timed != 0.0f ? qstr::well_timed.id () : qstr::empty.id ()));
	if (G->vr_dv_on != 0.0f)
	{
		int ternary_77520 = baked || pvp ? g_.ofs () : (G->vr_drp_w ? G->vr_drp_w.ofs () : E (g_)->vr_ag_prop.ofs ());
		bi::sprintf (qstr::dirparry_2f, G->vr_drp_score);
		qc::VR_DV_Mark (Ent (ternary_77520), G->vr_drp_at, qk::VR_DV_PARRY, Str (QI (F (OFS_RETURN))));
	}
	qc::VR_DRP_Debug (g_, qk::VR_DRP_SHOW_PARRIED);
	return G->vr_drp_hand;
}

// vr_dirparry.qc:963
void VR_DRP_Effects (Ent pl, Ent g_, float h)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DRP_Effects);
	glm::vec3 x = G->vr_parry_at;
	glm::vec3 way = qvne (G->vr_drp_sweep, glm::vec3 (0.0f, 0.0f, 0.0f))
	                    ? G->vr_drp_sweep
	                    : qbi::normalize (E (pl)->origin - E (g_)->origin);
	// (a monster's own limb: as a blade)
	int w = G->vr_drp_w ? G->vr_drp_w.ofs () : (E (g_)->vr_ag != 0.0f ? E (g_)->vr_ag_prop.ofs () : G->world.ofs ());
	float mat = w ? qc::VR_Clash_MatOfWid (E (w)->weapon) : qk::VR_CLASH_BLADE;
	if (G->vr_drp_pvp > 0.0f && (float)((int)E (g_)->flags & (int)qk::FL_CLIENT))
	{
		// (another player's weapon: what it is)
		mat = qc::VR_Clash_MatOf (qc::VR_Melee_Thing (g_, G->vr_drp_pvp - 1.0f));
	}
	qc::VR_Clash_Fx (g_,
	                 qc::VR_Clash_MatOf (qc::VR_Melee_Thing (pl, h)),
	                 mat,
	                 x,
	                 (way * -1.0f) + glm::vec3 (0.0f, 0.0f, 0.5f),
	                 60.0f,
	                 0.899999976f,
	                 1.0f);
	G->vr_drp_fx_n = G->vr_drp_fx_n + 1.0f;
	G->vr_drp_fx_at = x;
}

// vr_dirparry.qc:980
void VR_DRP_ShowLines (Ent pl)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DRP_ShowLines);
	RadiusList inRange (E (pl)->origin, 300.0f);
	int e = inRange.next ();
	while (frame.turn () && e)
	{
		float t0 = (float)((int)E (e)->flags & (int)qk::FL_MONSTER);
		if (t0 && (t0 != 0.0f) && !E (e)->vr_ag && (E (e)->health > 0.0f))
		{
			float n = bi::blowline (Ent (e), 0.0f, 0.0f);
			float st = 0.0f;
			while (frame.turn () && (st < n))
			{
				bi::blowline (Ent (e), 0.0f, st);
				// (the second limb's: its own colour)
				bi::debugdisarm (Ent (e), st == 0.0f ? qk::VR_DV_DIR_BLADE : qk::VR_DV_DIR_WAY, G->vr_blow_a, G->vr_blow_b, 0.0f);
				st = st + 1.0f;
			}
		}
		e = inRange.next ();
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
