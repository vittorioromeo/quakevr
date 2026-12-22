// vr_dirparry.cpp -- the game code of QuakeC's vr_dirparry.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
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

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int vr_drp_pend_at = 4202;
} // namespace fld
namespace qb
{
} // namespace qb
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
	bool t0;
	// entity was = self;
	// self = pl; // (VR_Melee_Line's helpers read self: VR_Parry_HandFor)
	{
		const SelfScope selfScope (pl);
		// float ok = VR_Parry_WeaponLine(pl, h);
		ok = qc::VR_Parry_WeaponLine (pl, h);
		// vector grip = vr_mline_grip;
		grip = G->vr_mline_grip;
		// self = was;
	}
	// if(!ok)
	if (!QI (ok))
	{
		// return FALSE;
		return 0.0f;
	}
	// vr_drp_pa = grip;
	G->vr_drp_pa = grip;
	// vr_drp_pb = vr_parry_end;
	G->vr_drp_pb = G->vr_parry_end;
	// if(vlen(vr_drp_pb - vr_drp_pa) < 8)
	t0 = qbi::vlen (G->vr_drp_pb - G->vr_drp_pa) < 8.0f;
	if (t0)
	{
		// vr_drp_pa = vr_parry_butt; // (held near its far end: all of it)
		G->vr_drp_pa = G->vr_parry_butt;
	}
	// return TRUE;
	return G->TRUE_;
}

// vr_dirparry.qc:135
float VR_DRP_Lunge (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DRP_Lunge);
	float t0;
	// if(g.vr_ag || g.vr_eshove_striking || g.vr_dummy_striking || vr_parry_test_force || cvar_hget(cvarh_vr_parry_test_guard))
	t0 = E (g_)->vr_ag;
	t0 = t0 || E (g_)->vr_eshove_striking;
	if (((t0 || E (g_)->vr_dummy_striking) || G->vr_parry_test_force) || qbi::cvar_hget (G->cvarh_vr_parry_test_guard))
	{
		// return FALSE;
		return 0.0f;
	}
	// return blowlunge(g);
	return bi::blowlunge (g_);
}

// vr_dirparry.qc:148
void VR_DRP_LungeLine (Ent g_, Ent pl, glm::vec3 a, glm::vec3 b)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DRP_LungeLine);
	glm::vec3 from, to, at, head, v0;
	// vector from = g.origin;
	from = E (g_)->origin;
	// vector to = pl.origin;
	to = E (pl)->origin;
	// from_z = to_z = a_z = b_z = 0;
	b.z = 0.0f;
	a.z = 0.0f;
	to.z = 0.0f;
	from.z = 0.0f;
	// VR_AG_SegDist(from, to, a, b);
	qc::VR_AG_SegDist (from, to, a, b);
	// vector at = from + (to - from) * vr_ag_seg_s;
	at = from + ((to - from) * G->vr_ag_seg_s);
	// vector head = VRGetHeadPos(pl);
	head = qc::VRGetHeadPos (pl);
	// vr_drp_la = [at_x, at_y, min(g.absmin_z, pl.absmin_z)];
	F (OFS_RETURN) = qbi::min_ (E (g_)->absmin.z, E (pl)->absmin.z);
	v0.x = at.x;
	v0.y = at.y;
	v0.z = F (OFS_RETURN);
	G->vr_drp_la = v0;
	// vr_drp_lb = [at_x, at_y, max(g.absmax_z, head_z)];
	F (OFS_RETURN) = qbi::max_ (E (g_)->absmax.z, head.z);
	v0.x = at.x;
	v0.y = at.y;
	v0.z = F (OFS_RETURN);
	G->vr_drp_lb = v0;
	// };
}

// vr_dirparry.qc:162
float VR_DRP_Baked (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DRP_Baked);
	float t1 = F (87330); // (read before written on a path: the VM's slot)
	float t0;
	// if((!(g.flags & FL_ONGROUND) && !(g.flags & (FL_FLY | FL_SWIM))) || g.vr_eshove_striking || g.vr_dummy_striking ||
	t0 = !(float)((int)E (g_)->flags & (int)G->FL_ONGROUND_);
	if (QI (t0))
	{
		t1 = !(float)((int)E (g_)->flags & (int)3.0f);
	}
	t0 = t0 && t1;
	t0 = t0 || E (g_)->vr_eshove_striking;
	// vr_parry_test_force || cvar_hget(cvarh_vr_parry_test_guard))
	if (((t0 || E (g_)->vr_dummy_striking) || G->vr_parry_test_force) || qbi::cvar_hget (G->cvarh_vr_parry_test_guard))
	{
		// return 0;
		return 0.0f;
	}
	// return blowline(g, 0, 0);
	return bi::blowline (g_, 0.0f, 0.0f);
}

// vr_dirparry.qc:174
float VR_DRP_Applies (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DRP_Applies);
	float t0, t1;
	int w, ternary;
	// if(!g.vr_ag)
	if (!QI (E (g_)->vr_ag))
	{
		// return VR_DRP_Lunge(g) || VR_DRP_Baked(g) > 0;
		t0 = qc::VR_DRP_Lunge (g_);
		t1 = t0 != 0.0f;
		if (!QI (t1))
		{
			t1 = qc::VR_DRP_Baked (g_) > 0.0f;
		}
		return t0 || t1;
	}
	// if(g.vr_ag_act != VR_AGP_SWING || g.vr_eshove_striking)
	t1 = E (g_)->vr_eshove_striking;
	t0 = (E (g_)->vr_ag_act != G->VR_ATT_DAGGER_) || t1;
	if (QI (t0))
	{
		// return FALSE;
		return 0.0f;
	}
	// entity w = vr_drp_w ? vr_drp_w : g.vr_ag_prop;
	if (G->vr_drp_w)
	{
		ternary = G->vr_drp_w.ofs ();
	}
	else
	{
		ternary = E (g_)->vr_ag_prop.ofs ();
	}
	w = ternary;
	// return w && VR_AG_Class(w.weapon) == VR_AG_CLASS_MELEE && w.weapon != WID_CHAINSAW;
	if (w)
	{
		t0 = qc::VR_AG_Class (E (w)->weapon) == 1.0f;
	}
	t0 = QF (w) && t0;
	if (QI (t0))
	{
		t1 = E (w)->weapon != 14.0f;
	}
	return t0 && t1;
}

// vr_dirparry.qc:189
float VR_DRP_Done (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DRP_Done);
	int ternary;
	// if(g.vr_drp_swing <= 0)
	if (E (g_)->vr_drp_swing <= 0.0f)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(g.vr_ag)
	if (E (g_)->vr_ag != 0.0f)
	{
		// return g.vr_drp_swing == g.vr_ag_act_at;
		return E (g_)->vr_drp_swing == E (g_)->vr_ag_act_at;
	}
	// return g.vr_melee_begun > 0 ? g.vr_drp_swing == g.vr_melee_begun : time - g.vr_drp_swing < 0.5;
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
	float y, t0;
	glm::vec3 fw, v0;
	// float y = g.angles_y * 0.0174533;
	y = E (g_)->angles.y * 0.0174532998f;
	// vector fw = [cos(y), sin(y), 0];
	t0 = qbi::cos (y);
	F (OFS_RETURN) = qbi::sin (y);
	v0.x = t0;
	v0.y = F (OFS_RETURN);
	v0.z = 0.0f;
	fw = v0;
	// return fw * min(VR_DRP_STRETCH, max(0, (m - g.origin) * fw - vr_blow_more_x));
	v0 = fw * qbi::min_ (G->IID_ANTIGRAV_, qbi::max_ (0.0f, qdot (m - E (g_)->origin, fw) - G->vr_blow_more_x));
	return v0;
}

// vr_dirparry.qc:216
float VR_DRP_Marks (glm::vec3 px, glm::vec3 sq, float gap)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DRP_Marks);
	float contact, lenient, zero, fall, ternary, ternary_77511, ternary_77512, t0;
	// float contact = max(0.5, cvar_hget(cvarh_vr_dirparry_contact));
	contact = qbi::max_ (0.5f, qbi::cvar_hget (G->cvarh_vr_dirparry_contact));
	// float lenient = min(89, max(0, cvar_hget(cvarh_vr_dirparry_angle)));
	lenient = qbi::min_ (89.0f, qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_dirparry_angle)));
	// float zero = min(90, max(lenient + 1, cvar_hget(cvarh_vr_dirparry_angle_zero))); // (the angle's marks none)
	t0 = lenient + 1.0f;
	zero = qbi::min_ (90.0f, qbi::max_ (t0, qbi::cvar_hget (G->cvarh_vr_dirparry_angle_zero)));
	// float fall = contact * (max(1, cvar_hget(cvarh_vr_dirparry_falloff)) - 1); // (the meeting's marks none this past it)
	t0 = qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_dirparry_falloff)) - 1.0f;
	fall = contact * t0;
	// vr_drp_m_off = atan2(vlen(VR_Cross(px, sq)), fabs(px * sq)) * 57.29578;
	t0 = qbi::vlen (qc::VR_Cross (px, sq));
	F (OFS_RETURN) = qbi::fabs (qdot (px, sq));
	G->vr_drp_m_off = bi::atan2 (t0, F (OFS_RETURN)) * 57.2957802f;
	// vr_drp_m_angle = vr_drp_m_off <= lenient ? 1 : max(0, (zero - vr_drp_m_off) / max(1, zero - lenient));
	if (G->vr_drp_m_off <= lenient)
	{
		ternary = 1.0f;
	}
	else
	{
		t0 = zero - G->vr_drp_m_off;
		t0 = t0 / qbi::max_ (1.0f, zero - lenient);
		ternary = qbi::max_ (0.0f, t0);
	}
	G->vr_drp_m_angle = ternary;
	// vr_drp_m_contact = gap <= contact ? 1 : fall <= 0 ? 0 : max(0, 1 - (gap - contact) / fall);
	if (gap <= contact)
	{
		ternary_77511 = 1.0f;
	}
	else
	{
		if (fall <= 0.0f)
		{
			ternary_77512 = 0.0f;
		}
		else
		{
			ternary_77512 = qbi::max_ (0.0f, 1.0f - ((gap - contact) / fall));
		}
		ternary_77511 = ternary_77512;
	}
	G->vr_drp_m_contact = ternary_77511;
	// return vr_drp_m_angle * vr_drp_m_contact;
	return G->vr_drp_m_angle * G->vr_drp_m_contact;
}

// vr_dirparry.qc:241
float VR_DRP_PvpApplies (Ent g_, float blowhand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DRP_PvpApplies);
	float wid, at, t4, t5;
	// vr_drp_pvp = 0;
	G->vr_drp_pvp = 0.0f;
	// if(blowhand <= 0 || !(g.flags & FL_CLIENT))
	if (blowhand <= 0.0f || !(float)((int)E (g_)->flags & (int)G->FL_CLIENT_))
	{
		// return FALSE;
		return 0.0f;
	}
	// float wid = VRGetEntWeapon(g, blowhand - 1);
	t4 = blowhand - 1.0f;
	wid = (E (g_)->weapon * (t4 != G->cVR_OffHand)) + (E (g_)->weapon2 * (t4 == G->cVR_OffHand));
	// float at = handlineat(g, blowhand - 1, 0); // (kept while his hands are tracked or posed: VR, bots and flat-screen play,
	// whose button swings pose the hand along the swing: syshands2, vr_systems_test 74)
	at = bi::handlineat (g_, blowhand - 1.0f, 0.0f);
	// if(VR_AG_Class(wid) != VR_AG_CLASS_MELEE || wid == WID_CHAINSAW || at < 0 || time - at > VR_DRP_LOOKBACK ||
	t4 = qc::VR_AG_Class (wid) != 1.0f;
	t4 = t4 || (wid == 14.0f);
	t5 = at < 0.0f;
	t4 = (t4 || t5) || (G->time - at) > G->VR_MELEE_RELOAD_FROM_;
	// vr_blow_a == vr_blow_b)
	if (t4 || qveq (G->vr_blow_a, G->vr_blow_b))
	{
		// return FALSE;
		return 0.0f;
	}
	// vr_drp_pvp = blowhand;
	G->vr_drp_pvp = blowhand;
	// return TRUE;
	return G->TRUE_;
}

// vr_dirparry.qc:261
float VR_DRP_PvpPair (Ent g_, Ent pl)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DRP_PvpPair);
	float h, best, span, t1, back, t0, ph, k, s, d, t0_87317, t1_87340;
	glm::vec3 na, nb, oa, ob;
	// float h = vr_drp_pvp - 1;
	h = G->vr_drp_pvp - 1.0f;
	// float best = 99999;
	best = 99999.0f;
	// float span = -1;
	span = -1.0f;
	// float t1 = handlineat(g, h, 0);
	t1 = bi::handlineat (g_, h, 0.0f);
	// vector na = vr_blow_a;
	na = G->vr_blow_a;
	// vector nb = vr_blow_b;
	nb = G->vr_blow_b;
	// for(float back = 1; back < 32 && t1 >= 0 && time - t1 <= VR_DRP_LOOKBACK; back++)
	back = 1.0f;
	for (;;)
	{
		frame.loop ();
		t1_87340 = t1 >= 0.0f;
		t0_87317 = (back < 32.0f) && t1_87340;
		if (QI (t0_87317))
		{
			t1_87340 = (G->time - t1) <= G->VR_MELEE_RELOAD_FROM_;
		}
		if (!(t0_87317 && t1_87340))
			break;
		// float t0 = handlineat(g, h, back);
		t0 = bi::handlineat (g_, h, back);
		// vector oa = vr_blow_a;
		oa = G->vr_blow_a;
		// vector ob = vr_blow_b;
		ob = G->vr_blow_b;
		// if(t0 < 0 || t0 >= t1)
		if ((t0 < 0.0f) || (t0 >= t1))
		{
			// return span;
			return span;
		}
		// if(na != nb && oa != ob) // (his hand held the weapon in both)
		if (qvne (na, nb) && qvne (oa, ob))
		{
			// for(float ph = 0; ph < 2; ph++)
			ph = 0.0f;
			for (;;)
			{
				frame.loop ();
				if (!(ph < 2.0f))
					break;
				// if(!VR_DRP_PlayerSeg(pl, ph))
				t0_87317 = qc::VR_DRP_PlayerSeg (pl, ph);
				if (!QI (t0_87317))
				{
					// continue;
					// for(float k = 0; k <= 8; k++)
				}
				else
				{
					k = 0.0f;
					for (;;)
					{
						frame.loop ();
						if (!(k <= 8.0f))
							break;
						// float s = k / 8;
						s = k / 8.0f;
						// float d = VR_AG_SegDist(oa + (na - oa) * s, ob + (nb - ob) * s, vr_drp_pa, vr_drp_pb);
						d = qc::VR_AG_SegDist (oa + ((na - oa) * s), ob + ((nb - ob) * s), G->vr_drp_pa, G->vr_drp_pb);
						// if(d < best)
						if (d < best)
						{
							// best = d;
							best = d;
							// span = t1 - t0;
							span = t1 - t0;
							// vr_drp_ka0 = oa;
							G->vr_drp_ka0 = oa;
							// vr_drp_kb0 = ob;
							G->vr_drp_kb0 = ob;
							// vr_drp_ka1 = na;
							G->vr_drp_ka1 = na;
							// vr_drp_kb1 = nb;
							G->vr_drp_kb1 = nb;
						}
						// }
						k = k + 1.0f;
					}
					// }
				}
				ph = ph + 1.0f;
			}
		}
		// t1 = t0;
		t1 = t0;
		// na = oa;
		na = oa;
		// nb = ob;
		nb = ob;
		// }
		back = back + 1.0f;
	}
	// return span;
	return span;
}

// vr_dirparry.qc:312
float VR_DRP_Eval (Ent g_, Ent w, Ent pl, float ahead)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DRP_Eval);
	float t2 = F (87340); // (read before written on a path: the VM's slot)
	float pvp, baked, lunge, strikers, dt, contact, lenient, zero, fall, span, n, ternary, h, st, best, bt, bs, bp, k,
	    tau, d, score, off, angleScore, cs, t0;
	glm::vec3 a1, b1, a0, b0, va, vb, keepA, keepB, pa, pb, on, ea, eb, sa, sb, axis, sw, v, turn, ba0, bb0,
	    ternary_77587, sq, px, v0;
	// vr_drp_hand = -1;
	G->vr_drp_hand = -1.0f;
	// vr_drp_score = 0;
	G->vr_drp_score = 0.0f;
	// vr_drp_gap = 9999;
	G->vr_drp_gap = 9999.0f;
	// vr_drp_off = 90;
	G->vr_drp_off = 90.0f;
	// vr_drp_tau = 0;
	G->vr_drp_tau = 0.0f;
	// vr_drp_evals = vr_drp_evals + 1;
	G->vr_drp_evals = G->vr_drp_evals + 1.0f;
	// float pvp = vr_drp_pvp > 0 && (g.flags & FL_CLIENT);
	t0 = G->vr_drp_pvp > 0.0f;
	if (QI (t0))
	{
		t2 = (float)((int)E (g_)->flags & (int)G->FL_CLIENT_);
	}
	pvp = t0 && t2;
	// float baked = !g.vr_ag && !pvp;
	baked = (!E (g_)->vr_ag) && (!pvp);
	// float lunge = baked && VR_DRP_Lunge(g);
	if (baked != 0.0f)
	{
		F (OFS_RETURN) = qc::VR_DRP_Lunge (g_);
	}
	lunge = baked && F (OFS_RETURN);
	// float strikers = 1;
	strikers = 1.0f;
	// vector a1 = '0 0 0';
	a1 = glm::vec3 (0.0f, 0.0f, 0.0f);
	// vector b1 = '0 0 0';
	b1 = glm::vec3 (0.0f, 0.0f, 0.0f);
	// vector a0 = '0 0 0'; // (an armed humanoid's, another player's: its line last frame)
	a0 = glm::vec3 (0.0f, 0.0f, 0.0f);
	// vector b0 = '0 0 0';
	b0 = glm::vec3 (0.0f, 0.0f, 0.0f);
	// float dt = 0;
	dt = 0.0f;
	// vector va = '0 0 0';
	va = glm::vec3 (0.0f, 0.0f, 0.0f);
	// vector vb = '0 0 0';
	vb = glm::vec3 (0.0f, 0.0f, 0.0f);
	// if(lunge)
	if (lunge != 0.0f)
	{
		// ahead = 0; // (read at the blow)
		ahead = 0.0f;
		// else if(pvp)
	}
	else if (pvp != 0.0f)
	{
		// ahead = 0; // (his swing as it went: no way ahead to follow, it is his hand's)
		ahead = 0.0f;
		// vr_drp_pvp_n = vr_drp_pvp_n + 1;
		G->vr_drp_pvp_n = G->vr_drp_pvp_n + 1.0f;
		// dt = VR_DRP_PvpPair(g, pl);
		dt = qc::VR_DRP_PvpPair (g_, pl);
		// a0 = vr_drp_ka0;
		a0 = G->vr_drp_ka0;
		// b0 = vr_drp_kb0;
		b0 = G->vr_drp_kb0;
		// a1 = vr_drp_ka1;
		a1 = G->vr_drp_ka1;
		// b1 = vr_drp_kb1;
		b1 = G->vr_drp_kb1;
		// if(dt > 0.001 && dt <= 0.25)
		if ((dt > 0.00100000005f) && (dt <= 0.25f))
		{
			// va = (a1 - a0) * (1 / dt);
			va = (a1 - a0) * (1.0f / dt);
			// vb = (b1 - b0) * (1 / dt);
			vb = (b1 - b0) * (1.0f / dt);
			// else
			// dt = 0;
		}
		else
		{
			dt = 0.0f;
			// strikers = 0; // (no line of his swing: nothing to meet)
			strikers = 0.0f;
			// else if(baked)
		}
	}
	else if (baked != 0.0f)
	{
		// strikers = VR_DRP_Baked(g);
		strikers = qc::VR_DRP_Baked (g_);
		// if(strikers > 0)
		if (strikers > 0.0f)
		{
			// a1 = vr_blow_a;
			a1 = G->vr_blow_a;
			// b1 = vr_blow_b;
			b1 = G->vr_blow_b;
		}
		// dt = max(0, vr_drp_back);
		dt = qbi::max_ (0.0f, G->vr_drp_back);
		// else
		// VR_AG_WeaponLine(w);
	}
	else
	{
		qc::VR_AG_WeaponLine (w);
		// a1 = vr_ag_wa;
		a1 = G->vr_ag_wa;
		// b1 = vr_ag_wb;
		b1 = G->vr_ag_wb;
		// a0 = w.vr_drp_a0;
		a0 = E (w)->vr_drp_a0;
		// b0 = w.vr_drp_b0;
		b0 = E (w)->vr_drp_b0;
		// dt = time - w.vr_drp_t0;
		dt = G->time - E (w)->vr_drp_t0;
		// if(w.vr_drp_t0 > 0 && dt > 0.001 && dt < 0.1)
		t0 = (E (w)->vr_drp_t0 > 0.0f) && (dt > 0.00100000005f);
		if (t0 && (dt < 0.100000001f))
		{
			// va = (a1 - a0) * (1 / dt);
			va = (a1 - a0) * (1.0f / dt);
			// vb = (b1 - b0) * (1 / dt);
			vb = (b1 - b0) * (1.0f / dt);
			// else
			// dt = 0;
		}
		else
		{
			dt = 0.0f;
			// vr_drp_na = a1;
		}
	}
	G->vr_drp_na = a1;
	// vr_drp_nb = b1;
	G->vr_drp_nb = b1;
	// float contact = max(0.5, cvar_hget(cvarh_vr_dirparry_contact));
	contact = qbi::max_ (0.5f, qbi::cvar_hget (G->cvarh_vr_dirparry_contact));
	// float lenient = min(89, max(0, cvar_hget(cvarh_vr_dirparry_angle)));
	lenient = qbi::min_ (89.0f, qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_dirparry_angle)));
	// float zero = min(90, max(lenient + 1, cvar_hget(cvarh_vr_dirparry_angle_zero))); // (the angle's marks none)
	t0 = lenient + 1.0f;
	zero = qbi::min_ (90.0f, qbi::max_ (t0, qbi::cvar_hget (G->cvarh_vr_dirparry_angle_zero)));
	// float fall = contact * (max(1, cvar_hget(cvarh_vr_dirparry_falloff)) - 1); // (the meeting's marks none this past it)
	t0 = qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_dirparry_falloff)) - 1.0f;
	fall = contact * t0;
	// float span = dt + max(0, ahead);
	span = dt + qbi::max_ (0.0f, ahead);
	// float n = 4 + 2 * ceil((baked ? span : max(0, ahead)) * 72); // (samples along its way: two a frame)
	if (baked != 0.0f)
	{
		ternary = span;
	}
	else
	{
		ternary = qbi::max_ (0.0f, ahead);
	}
	t0 = 2.0f * qbi::ceil (ternary * 72.0f);
	n = 4.0f + t0;
	// if(pvp)
	if (pvp != 0.0f)
	{
		// n = 16; // (another player's: its one frame's sweep finely, where it crossed your weapon)
		n = 16.0f;
	}
	// vector keepA = '0 0 0';
	keepA = glm::vec3 (0.0f, 0.0f, 0.0f);
	// vector keepB = '0 0 0';
	keepB = glm::vec3 (0.0f, 0.0f, 0.0f);
	// for(float h = 0; h < 2; h++)
	h = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(h < 2.0f))
			break;
		// if(!VR_DRP_PlayerSeg(pl, h))
		t0 = qc::VR_DRP_PlayerSeg (pl, h);
		if (!QI (t0))
		{
			// continue;
			// vector pa = vr_drp_pa;
		}
		else
		{
			pa = G->vr_drp_pa;
			// vector pb = vr_drp_pb;
			pb = G->vr_drp_pb;
			// for(float st = 0; st < strikers; st++)
			st = 0.0f;
			for (;;)
			{
				frame.loop ();
				if (!(st < strikers))
					break;
				// vector on = '0 0 0'; // (a baked line's stretch)
				on = glm::vec3 (0.0f, 0.0f, 0.0f);
				// if(baked && !lunge)
				if (baked && (!lunge))
				{
					// blowline(g, 0, st);
					bi::blowline (g_, 0.0f, st);
					// on = VR_DRP_Stretch(g, (pa + pb) * 0.5);
					on = qc::VR_DRP_Stretch (g_, (pa + pb) * 0.5f);
				}
				// float best = 9999;
				best = 9999.0f;
				// float bt = 0;
				bt = 0.0f;
				// float bs = 0;
				bs = 0.0f;
				// float bp = 0;
				bp = 0.0f;
				// vector ea = '0 0 0';
				ea = glm::vec3 (0.0f, 0.0f, 0.0f);
				// vector eb = '0 0 0';
				eb = glm::vec3 (0.0f, 0.0f, 0.0f);
				// if(lunge)
				if (lunge != 0.0f)
				{
					// VR_DRP_LungeLine(g, pl, pa, pb);
					qc::VR_DRP_LungeLine (g_, pl, pa, pb);
					// ea = vr_drp_la;
					ea = G->vr_drp_la;
					// eb = vr_drp_lb;
					eb = G->vr_drp_lb;
					// best = VR_AG_SegDist(ea, eb, pa, pb);
					best = qc::VR_AG_SegDist (ea, eb, pa, pb);
					// bs = vr_ag_seg_s;
					bs = G->vr_ag_seg_s;
					// bp = vr_ag_seg_t;
					bp = G->vr_ag_seg_t;
				}
				// for(float k = 0; !lunge && k <= n; k++)
				k = 0.0f;
				for (;;)
				{
					frame.loop ();
					if (!((!lunge) && (k <= n)))
						break;
					// float tau = -dt + span * k / n;
					tau = (0.0f - dt) + ((span * k) / n);
					// vector sa = a1 + va * tau;
					sa = a1 + (va * tau);
					// vector sb = b1 + vb * tau;
					sb = b1 + (vb * tau);
					// if(baked)
					if (baked != 0.0f)
					{
						// blowline(g, tau, st);
						bi::blowline (g_, tau, st);
						// sa = vr_blow_a + on;
						sa = G->vr_blow_a + on;
						// sb = vr_blow_b + on;
						sb = G->vr_blow_b + on;
					}
					// float d = VR_AG_SegDist(sa, sb, pa, pb);
					d = qc::VR_AG_SegDist (sa, sb, pa, pb);
					// if(d < best)
					if (d < best)
					{
						// best = d;
						best = d;
						// bt = tau;
						bt = tau;
						// bs = vr_ag_seg_s;
						bs = G->vr_ag_seg_s;
						// bp = vr_ag_seg_t;
						bp = G->vr_ag_seg_t;
						// ea = sa;
						ea = sa;
						// eb = sb;
						eb = sb;
					}
					// if(d <= contact)
					if (d <= contact)
					{
						// break; // (the first meeting on its way)
						break;
					}
					// }
					k = k + 1.0f;
				}
				// vector axis = normalize(eb - ea);
				axis = qbi::normalize (eb - ea);
				// vector sw = '0 0 0';
				sw = glm::vec3 (0.0f, 0.0f, 0.0f);
				// vector v = va + (vb - va) * bs;
				v = va + ((vb - va) * bs);
				// vector turn = '0 0 0';
				turn = glm::vec3 (0.0f, 0.0f, 0.0f);
				// if(lunge)
				if (lunge != 0.0f)
				{
					// v = pl.origin - g.origin; // (towards you)
					v = E (pl)->origin - E (g_)->origin;
					// v_z = 0;
					v.z = 0.0f;
					// v = normalize(v) * 1000;
					v = qbi::normalize (v) * 1000.0f;
					// else if(baked)
				}
				else if (baked != 0.0f)
				{
					// blowline(g, bt - 0.02, st);
					bi::blowline (g_, bt - 0.0199999996f, st);
					// vector ba0 = vr_blow_a;
					ba0 = G->vr_blow_a;
					// vector bb0 = vr_blow_b;
					bb0 = G->vr_blow_b;
					// blowline(g, bt + 0.02, st);
					bi::blowline (g_, bt + 0.0199999996f, st);
					// turn = normalize(vr_blow_b - vr_blow_a) - normalize(bb0 - ba0);
					v0 = qbi::normalize (G->vr_blow_b - G->vr_blow_a);
					turn = v0 - qbi::normalize (bb0 - ba0);
					// v = (vr_blow_a + (vr_blow_b - vr_blow_a) * bs - ba0 - (bb0 - ba0) * bs) * 25;
					v = (((G->vr_blow_a + ((G->vr_blow_b - G->vr_blow_a) * bs)) - ba0) - ((bb0 - ba0) * bs)) * 25.0f;
					// else if(dt > 0)
				}
				else if (dt > 0.0f)
				{
					// turn = normalize(b1 - a1) - normalize(b0 - a0);
					v0 = qbi::normalize (b1 - a1);
					turn = v0 - qbi::normalize (b0 - a0);
				}
				// sw = turn - axis * (turn * axis);
				sw = turn - (axis * qdot (turn, axis));
				// sw = vlen(sw) > 0.01 ? sw * 1000 : '0 0 0';
				t0 = qbi::vlen (sw) > 0.00999999978f;
				if (QI (t0))
				{
					ternary_77587 = sw * 1000.0f;
				}
				else
				{
					ternary_77587 = glm::vec3 (0.0f, 0.0f, 0.0f);
				}
				sw = ternary_77587;
				// if(sw == '0 0 0')
				if (qveq (sw, glm::vec3 (0.0f, 0.0f, 0.0f)))
				{
					// sw = v - axis * (v * axis);
					sw = v - (axis * qdot (v, axis));
				}
				// if(vlen(sw) < 20)
				t0 = qbi::vlen (sw) < 20.0f;
				if (QI (t0))
				{
					// sw = pl.origin - g.origin; // (its blade still: its way taken as towards you)
					sw = E (pl)->origin - E (g_)->origin;
					// sw = sw - axis * (sw * axis);
					sw = sw - (axis * qdot (sw, axis));
				}
				// sw = normalize(sw);
				sw = qbi::normalize (sw);
				// vector sq = normalize(VR_Cross(axis, sw)); // (square to its blade and its way)
				sq = qbi::normalize (qc::VR_Cross (axis, sw));
				// vector px = normalize(pb - pa);
				px = qbi::normalize (pb - pa);
				// float score = VR_DRP_Marks(px, sq, best);
				score = qc::VR_DRP_Marks (px, sq, best);
				// float off = vr_drp_m_off;
				off = G->vr_drp_m_off;
				// float angleScore = vr_drp_m_angle;
				angleScore = G->vr_drp_m_angle;
				// float cs = vr_drp_m_contact;
				cs = G->vr_drp_m_contact;
				// if(vr_drp_hand < 0 || score > vr_drp_score)
				if ((G->vr_drp_hand < 0.0f) || (score > G->vr_drp_score))
				{
					// vr_drp_hand = h;
					G->vr_drp_hand = h;
					// vr_drp_score = score;
					G->vr_drp_score = score;
					// vr_drp_gap = best;
					G->vr_drp_gap = best;
					// vr_drp_off = off;
					G->vr_drp_off = off;
					// vr_drp_tau = bt;
					G->vr_drp_tau = bt;
					// vr_drp_ea = ea;
					G->vr_drp_ea = ea;
					// vr_drp_eb = eb;
					G->vr_drp_eb = eb;
					// vr_drp_sweep = sw;
					G->vr_drp_sweep = sw;
					// vr_drp_ne = ea + (eb - ea) * bs;
					G->vr_drp_ne = ea + ((eb - ea) * bs);
					// vr_drp_np = pa + (pb - pa) * bp;
					G->vr_drp_np = pa + ((pb - pa) * bp);
					// vr_drp_at = (vr_drp_ne + vr_drp_np) * 0.5;
					G->vr_drp_at = (G->vr_drp_ne + G->vr_drp_np) * 0.5f;
					// vr_drp_sq = sq;
					G->vr_drp_sq = sq;
					// vr_drp_lims = [lenient, zero, contact];
					v0.x = lenient;
					v0.y = zero;
					v0.z = contact;
					G->vr_drp_lims = v0;
					// vr_drp_limz = contact + fall;
					G->vr_drp_limz = contact + fall;
					// vr_drp_amark = angleScore;
					G->vr_drp_amark = angleScore;
					// vr_drp_cmark = cs;
					G->vr_drp_cmark = cs;
					// if(lunge)
					if (lunge != 0.0f)
					{
						// vr_drp_s0a = vr_drp_s1a = ea;
						G->vr_drp_s1a = ea;
						G->vr_drp_s0a = ea;
						// vr_drp_s0b = vr_drp_s1b = eb;
						G->vr_drp_s1b = eb;
						G->vr_drp_s0b = eb;
						// else if(baked)
					}
					else if (baked != 0.0f)
					{
						// blowline(g, -dt, st);
						bi::blowline (g_, 0.0f - dt, st);
						// vr_drp_s0a = vr_blow_a + on;
						G->vr_drp_s0a = G->vr_blow_a + on;
						// vr_drp_s0b = vr_blow_b + on;
						G->vr_drp_s0b = G->vr_blow_b + on;
						// blowline(g, span - dt, st);
						bi::blowline (g_, span - dt, st);
						// vr_drp_s1a = vr_blow_a + on;
						G->vr_drp_s1a = G->vr_blow_a + on;
						// vr_drp_s1b = vr_blow_b + on;
						G->vr_drp_s1b = G->vr_blow_b + on;
						// else
						// vr_drp_s0a = a1 - va * dt;
					}
					else
					{
						G->vr_drp_s0a = a1 - (va * dt);
						// vr_drp_s0b = b1 - vb * dt;
						G->vr_drp_s0b = b1 - (vb * dt);
						// vr_drp_s1a = a1 + va * (span - dt);
						G->vr_drp_s1a = a1 + (va * (span - dt));
						// vr_drp_s1b = b1 + vb * (span - dt);
						G->vr_drp_s1b = b1 + (vb * (span - dt));
						// keepA = pa;
					}
					keepA = pa;
					// keepB = pb;
					keepB = pb;
				}
				// }
				st = st + 1.0f;
			}
			// }
		}
		h = h + 1.0f;
	}
	// if(vr_drp_hand >= 0)
	if (G->vr_drp_hand >= 0.0f)
	{
		// vr_drp_pa = keepA;
		G->vr_drp_pa = keepA;
		// vr_drp_pb = keepB;
		G->vr_drp_pb = keepB;
	}
	// return vr_drp_score;
	return G->vr_drp_score;
}

// vr_dirparry.qc:552
void VR_DRP_Show (Ent, Ent w, float parried)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DRP_Show);
	float ternary;
	int ternary_77503;
	glm::vec3 v0;
	// if(!vr_dv_on || vr_drp_hand < 0)
	if ((!G->vr_dv_on) || (G->vr_drp_hand < 0.0f))
	{
		// return;
		return;
	}
	// debugdisarm(w, VR_DV_DIR_YOURS, vr_drp_pa, vr_drp_pb, parried ? 1 : 0);
	if (parried != 0.0f)
	{
		ternary = 1.0f;
	}
	else
	{
		ternary = 0.0f;
	}
	bi::debugdisarm (w, G->IID_EMPATHY_SHIELDS_, G->vr_drp_pa, G->vr_drp_pb, ternary);
	// debugdisarm(w, VR_DV_DIR_BLADE, vr_drp_ea, vr_drp_eb, 0);
	bi::debugdisarm (w, G->IID_HORN_OF_CONJURING_, G->vr_drp_ea, G->vr_drp_eb, 0.0f);
	// debugdisarm(w, VR_DV_DIR_WAY, vr_drp_at, vr_drp_at + vr_drp_sweep * 12, 0);
	bi::debugdisarm (w, G->VR_GRAB_GRENADE_POUCH_, G->vr_drp_at, G->vr_drp_at + (G->vr_drp_sweep * 12.0f), 0.0f);
	// debugdisarmnote(w, 0, vr_drp_at + '0 0 4', sprintf("dirparry %.2f%s: %.0f deg off square, gap %.1f", vr_drp_score,
	v0 = G->vr_drp_at + glm::vec3 (0.0f, 0.0f, 4.0f);
	// parried ? " PARRIED" : "", vr_drp_off, vr_drp_gap));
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
	// };
}

// vr_dirparry.qc:574
void VR_DRP_Debug (Ent g_, float verdict)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DRP_Debug);
	float half, shown, ternary, t0;
	glm::vec3 v0, v1, v2, v3, v4;
	// if(!cvar_hget(cvarh_vr_dirparry_debug) || vr_drp_hand < 0)
	t0 = !qbi::cvar_hget (G->cvarh_vr_dirparry_debug);
	if (t0 || (G->vr_drp_hand < 0.0f))
	{
		// return;
		return;
	}
	// debugdirparry(1, vr_drp_ea, vr_drp_eb);
	bi::debugdirparry (1.0f, G->vr_drp_ea, G->vr_drp_eb);
	// debugdirparry(2, vr_drp_s0a, vr_drp_s0b);
	bi::debugdirparry (2.0f, G->vr_drp_s0a, G->vr_drp_s0b);
	// debugdirparry(3, vr_drp_s1a, vr_drp_s1b);
	bi::debugdirparry (3.0f, G->vr_drp_s1a, G->vr_drp_s1b);
	// debugdirparry(4, vr_drp_pa, vr_drp_pb);
	bi::debugdirparry (4.0f, G->vr_drp_pa, G->vr_drp_pb);
	// debugdirparry(5, vr_drp_at, vr_drp_at + vr_drp_sweep * 12);
	bi::debugdirparry (5.0f, G->vr_drp_at, G->vr_drp_at + (G->vr_drp_sweep * 12.0f));
	// float half = max(6, vlen(vr_drp_pb - vr_drp_pa) * 0.5);
	t0 = qbi::vlen (G->vr_drp_pb - G->vr_drp_pa) * 0.5f;
	half = qbi::max_ (6.0f, t0);
	// debugdirparry(6, vr_drp_np - vr_drp_sq * half, vr_drp_np + vr_drp_sq * half);
	bi::debugdirparry (6.0f, G->vr_drp_np - (G->vr_drp_sq * half), G->vr_drp_np + (G->vr_drp_sq * half));
	// debugdirparry(7, vr_drp_ne, vr_drp_np);
	bi::debugdirparry (7.0f, G->vr_drp_ne, G->vr_drp_np);
	// float shown = debugdirparrynote(verdict, vr_drp_at, [vr_drp_score, cvar_hget(cvarh_vr_dirparry_threshold), vr_drp_cut],
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_dirparry_threshold);
	v0.x = G->vr_drp_score;
	v0.y = F (OFS_RETURN);
	v0.z = G->vr_drp_cut;
	// [vr_drp_off, vr_drp_lims_x, vr_drp_lims_y], [vr_drp_gap, vr_drp_lims_z, vr_drp_limz],
	v1.x = G->vr_drp_off;
	v1.y = G->vr_drp_lims.x;
	v1.z = G->vr_drp_lims.y;
	v2.x = G->vr_drp_gap;
	v2.y = G->vr_drp_lims.z;
	v2.z = G->vr_drp_limz;
	// [vr_drp_amark, vr_drp_cmark, 0], [vr_drp_hand == cVR_MainHand ? 1 : 0, vr_drp_tau, VR_AGP_Speed(g)]);
	v3.x = G->vr_drp_amark;
	v3.y = G->vr_drp_cmark;
	v3.z = 0.0f;
	if (G->vr_drp_hand == G->TRUE_)
	{
		ternary = 1.0f;
	}
	else
	{
		ternary = 0.0f;
	}
	F (OFS_RETURN) = qc::VR_AGP_Speed (g_);
	v4.x = ternary;
	v4.y = G->vr_drp_tau;
	v4.z = F (OFS_RETURN);
	shown = bi::debugdirparrynote (verdict, G->vr_drp_at, v0, v1, v2, v3, v4);
	// vr_drp_dbg_n = vr_drp_dbg_n + shown;
	G->vr_drp_dbg_n = G->vr_drp_dbg_n + shown;
	// if(verdict < VR_DRP_SHOW_LIVE)
	if (verdict < G->MOVETYPE_BOUNCE_)
	{
		// vr_drp_dbg_final = vr_drp_dbg_final + shown;
		G->vr_drp_dbg_final = G->vr_drp_dbg_final + shown;
	}
	// };
}

// vr_dirparry.qc:606
void VR_DRP_DebugLine (Ent w)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DRP_DebugLine);
	float fresh, gap;
	glm::vec3 ternary, ternary_77505;
	// if(!cvar_hget(cvarh_vr_dirparry_debug) || w.vr_drp_dbg_t == time)
	if (!qbi::cvar_hget (G->cvarh_vr_dirparry_debug) || E (w)->vr_drp_dbg_t == G->time)
	{
		// return;
		return;
	}
	// VR_AG_WeaponLine(w);
	qc::VR_AG_WeaponLine (w);
	// float fresh = w.vr_drp_dbg_t > 0 && time - w.vr_drp_dbg_t < 0.1;
	fresh = E (w)->vr_drp_dbg_t > 0.0f && (G->time - E (w)->vr_drp_dbg_t) < 0.100000001f;
	// float gap = debugdirparryline(w, vr_ag_wa, vr_ag_wb, fresh ? w.vr_drp_dbg_a0 : vr_ag_wa,
	if (fresh != 0.0f)
	{
		ternary = E (w)->vr_drp_dbg_a0;
	}
	else
	{
		ternary = G->vr_ag_wa;
		// fresh ? w.vr_drp_dbg_b0 : vr_ag_wb);
	}
	if (fresh != 0.0f)
	{
		ternary_77505 = E (w)->vr_drp_dbg_b0;
	}
	else
	{
		ternary_77505 = G->vr_ag_wb;
	}
	gap = bi::debugdirparryline (w, G->vr_ag_wa, G->vr_ag_wb, ternary, ternary_77505);
	// if(gap >= 0)
	if (gap >= 0.0f)
	{
		// vr_drp_line_n = vr_drp_line_n + 1;
		G->vr_drp_line_n = G->vr_drp_line_n + 1.0f;
		// vr_drp_line_worst = max(vr_drp_line_worst, gap);
		G->vr_drp_line_worst = qbi::max_ (G->vr_drp_line_worst, gap);
	}
	// w.vr_drp_dbg_a0 = vr_ag_wa;
	w.set (&qfields::vr_drp_dbg_a0, G->vr_ag_wa);
	// w.vr_drp_dbg_b0 = vr_ag_wb;
	w.set (&qfields::vr_drp_dbg_b0, G->vr_ag_wb);
	// w.vr_drp_dbg_t = time;
	w.set (&qfields::vr_drp_dbg_t, G->time);
	// };
}

// vr_dirparry.qc:630
void VR_DRP_DropHeld (Ent g_, Str why)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DRP_DropHeld);
	// if(g.vr_drp_pend > 0)
	if (E (g_)->vr_drp_pend > 0.0f)
	{
		// vr_drp_held_done = vr_drp_held_done + 1; // (dropped: an end too)
		G->vr_drp_held_done = G->vr_drp_held_done + 1.0f;
		// dprint(sprintf("dirparry: %s's held blow dropped: %s\n", g.classname, why));
		bi::dprint (bi::sprintf (qstr::dirparry_s_s_held_blow_dropped, E (g_)->classname.bits (), why));
	}
	// g.vr_drp_pend = 0;
	g_.set (&qfields::vr_drp_pend, 0.0f);
	// };
}

// vr_dirparry.qc:641
void VR_DRP_Frame (Ent g_, Ent w)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DRP_Frame);
	float t1 = F (77518); // (read before written on a path: the VM's slot)
	float t4 = F (87343); // (read before written on a path: the VM's slot)
	float live, s, left, struck, ternary, pending, parried, thr, ternary_77510, ternary_77511, ternary_77512,
	    ternary_77513, through, ternary_77515, hurt, t0;
	int pl;
	// if(!w || w.vr_drp_t0 == time)
	t0 = QCPP_ENOT (w);
	if (!QI (t0))
	{
		t1 = E (w)->vr_drp_t0 == G->time;
	}
	if (t0 || t1)
	{
		// return; // (once a frame)
		return;
	}
	// VR_DRP_DebugLine(w);
	qc::VR_DRP_DebugLine (w);
	// entity pl = g.enemy;
	pl = E (g_)->enemy.ofs ();
	// float live = g.vr_ag_act == VR_AGP_SWING && w.weapon != WID_CHAINSAW && g.health > 0 &&
	t0 = E (g_)->vr_ag_act == G->VR_ATT_DAGGER_;
	if (QI (t0))
	{
		t1 = E (w)->weapon != 14.0f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = E (g_)->health > 0.0f;
	}
	// pl && (pl.flags & FL_CLIENT) && pl.health > 0 && VRHandsTracked(pl);
	t0 = (t0 && t1) && QF (pl);
	if (QI (t0))
	{
		t1 = (float)((int)E (pl)->flags & (int)G->FL_CLIENT_);
	}
	live = ((t0 && t1) && E (pl)->health > 0.0f) && !(!(float)((int)E (pl)->vrbits0 & (int)G->QVR_VRBITS0_HANDSTRACKED_));
	// if(!live)
	if (!QI (live))
	{
		// w.vr_drp_t0 = 0;
		w.set (&qfields::vr_drp_t0, 0.0f);
		// VR_DRP_DropHeld(g, "its swing cut short");
		qc::VR_DRP_DropHeld (g_, qstr::its_swing_cut_short);
		// return;
		return;
	}
	// VR_AGP_Times(g);
	qc::VR_AGP_Times (g_);
	// float s = time - g.vr_ag_act_at;
	s = G->time - E (g_)->vr_ag_act_at;
	// float left = w.vr_ag_left && g.vr_ag_prop2;
	t0 = E (w)->vr_ag_left;
	t4 = E (g_)->vr_ag_prop2.bits ();
	left = t0 && t4;
	// float struck = left ? g.vr_ag_act_hitl : g.vr_ag_act_hit;
	if (left != 0.0f)
	{
		ternary = E (g_)->vr_ag_act_hitl;
	}
	else
	{
		ternary = E (g_)->vr_ag_act_hit;
	}
	struck = ternary;
	// float pending = g.vr_drp_pend > 0;
	pending = E (g_)->vr_drp_pend > 0.0f;
	// float parried = FALSE;
	parried = 0.0f;
	// if((s >= vr_agp_tw) && (((s < vr_agp_tw + vr_agp_ts) && !struck) || pending) && !VR_DRP_Done(g) &&
	t0 = s >= G->vr_agp_tw;
	if (QI (t0))
	{
		t4 = ((s < (G->vr_agp_tw + G->vr_agp_ts)) && (!struck)) || pending;
	}
	t0 = t0 && t4;
	if (QI (t0))
	{
		t4 = !qc::VR_DRP_Done (g_);
	}
	t0 = t0 && t4;
	if (QI (t0))
	{
		// (vlen(pl.origin - g.origin) < 150))
		t4 = qbi::vlen (E (pl)->origin - E (g_)->origin) < 150.0f;
	}
	if (t0 && t4)
	{
		// VR_DRP_Eval(g, w, pl, 0);
		qc::VR_DRP_Eval (g_, w, Ent (pl), 0.0f);
		// parried = ((vr_drp_hand >= 0) && (vr_drp_gap <= max(0.5, cvar_hget(cvarh_vr_dirparry_contact))) &&
		t0 = G->vr_drp_hand >= 0.0f;
		if (QI (t0))
		{
			t4 = G->vr_drp_gap <= qbi::max_ (0.5f, qbi::cvar_hget (G->cvarh_vr_dirparry_contact));
		}
		t0 = t0 && t4;
		if (QI (t0))
		{
			// (vr_drp_score >= cvar_hget(cvarh_vr_dirparry_threshold)));
			t4 = G->vr_drp_score >= qbi::cvar_hget (G->cvarh_vr_dirparry_threshold);
		}
		parried = (t0 && t4) && qc::VR_PoseParries (Ent (pl));
		// VR_DRP_Show(g, w, parried);
		qc::VR_DRP_Show (g_, w, parried);
		// if(!parried)
		if (!QI (parried))
		{
			// float thr = cvar_hget(cvarh_vr_dirparry_threshold);
			thr = qbi::cvar_hget (G->cvarh_vr_dirparry_threshold);
			// VR_DRP_Debug(g, pending ? VR_DRP_SHOW_HELD : VR_DRP_SHOW_LIVE + (vr_drp_score >= thr ? VR_DRP_SHOW_PARRIED :
			if (pending != 0.0f)
			{
				ternary_77510 = G->IID_HORN_OF_CONJURING_;
			}
			else
			{
				if (G->vr_drp_score >= thr)
				{
					ternary_77511 = G->VR_ATT_DAGGER_;
					// vr_drp_score > 0 ? VR_DRP_SHOW_PARTIAL : VR_DRP_SHOW_MISS));
				}
				else
				{
					if (G->vr_drp_score > 0.0f)
					{
						ternary_77512 = G->TRUE_;
					}
					else
					{
						ternary_77512 = G->cVR_OffHand;
					}
					ternary_77511 = ternary_77512;
				}
				ternary_77510 = G->MOVETYPE_BOUNCE_ + ternary_77511;
			}
			qc::VR_DRP_Debug (g_, ternary_77510);
		}
		// if(parried)
		if (parried != 0.0f)
		{
			// vr_drp_forced = TRUE;
			G->vr_drp_forced = G->TRUE_;
			// vr_drp_w = w;
			G->vr_drp_w = w;
			// vr_drp_due = pending ? g.vr_drp_pend_at : 0;
			if (pending != 0.0f)
			{
				ternary_77513 = E (g_)->vr_drp_pend_at;
			}
			else
			{
				ternary_77513 = 0.0f;
			}
			G->vr_drp_due = ternary_77513;
			// float through = VR_Parry(pl, g, g, pending ? g.vr_drp_pend : 20); // (the parry's events; dealt: vr_dirparry_through_armed's)
			if (pending != 0.0f)
			{
				ternary_77515 = E (g_)->vr_drp_pend;
			}
			else
			{
				ternary_77515 = 20.0f;
			}
			through = qc::VR_Parry (Ent (pl), g_, g_, ternary_77515);
			// vr_drp_due = 0;
			G->vr_drp_due = 0.0f;
			// vr_drp_w = world;
			G->vr_drp_w = G->world;
			// vr_drp_forced = FALSE;
			G->vr_drp_forced = G->cVR_OffHand;
			// if(through > 0)
			if (through > 0.0f)
			{
				// vr_dmg_dealonly = TRUE;
				G->vr_dmg_dealonly = G->TRUE_;
				// T_Damage(pl, g, g, through);
				qc::T_Damage (Ent (pl), g_, g_, through);
			}
			// vr_drp_early = vr_drp_early + 1;
			G->vr_drp_early = G->vr_drp_early + 1.0f;
			// g.vr_ag_act_hit = 1; // (no blow from this swing)
			g_.set (&qfields::vr_ag_act_hit, 1.0f);
			// g.vr_ag_act_hitl = 1;
			g_.set (&qfields::vr_ag_act_hitl, 1.0f);
			// if(pending)
			if (pending != 0.0f)
			{
				// vr_drp_held_done = vr_drp_held_done + 1; // (a held blow parried)
				G->vr_drp_held_done = G->vr_drp_held_done + 1.0f;
			}
			// g.vr_drp_pend = 0;
			g_.set (&qfields::vr_drp_pend, 0.0f);
		}
		// if(pending && g.vr_drp_pend > 0 && time >= g.vr_drp_pend_until)
	}
	t0 = pending != 0.0f;
	if (QI (t0))
	{
		t0 = E (g_)->vr_drp_pend > 0.0f;
	}
	if ((pending && t0) && G->time >= E (g_)->vr_drp_pend_until)
	{
		// vr_drp_held_done = vr_drp_held_done + 1;
		G->vr_drp_held_done = G->vr_drp_held_done + 1.0f;
		// float hurt = g.vr_drp_pend;
		hurt = E (g_)->vr_drp_pend;
		// g.vr_drp_pend = 0;
		g_.set (&qfields::vr_drp_pend, 0.0f);
		// vr_drp_release = TRUE;
		G->vr_drp_release = G->TRUE_;
		// vr_drp_w = w;
		G->vr_drp_w = w;
		// T_Damage(pl, g, g, hurt);
		qc::T_Damage (Ent (pl), g_, g_, hurt);
		// vr_drp_w = world;
		G->vr_drp_w = G->world;
		// vr_drp_release = FALSE;
		G->vr_drp_release = G->cVR_OffHand;
	}
	// VR_AG_WeaponLine(w);
	qc::VR_AG_WeaponLine (w);
	// w.vr_drp_a0 = vr_ag_wa;
	w.set (&qfields::vr_drp_a0, G->vr_ag_wa);
	// w.vr_drp_b0 = vr_ag_wb;
	w.set (&qfields::vr_drp_b0, G->vr_ag_wb);
	// w.vr_drp_t0 = time;
	w.set (&qfields::vr_drp_t0, G->time);
	// };
}

// vr_dirparry.qc:719
void VR_DRP_HandLines (Ent pl)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DRP_HandLines);
	float h;
	glm::vec3 keepA, keepB;
	bool t0;
	// vector keepA = vr_drp_pa; // (the last reading's)
	keepA = G->vr_drp_pa;
	// vector keepB = vr_drp_pb;
	keepB = G->vr_drp_pb;
	// for(float h = 0; h < 2; h++)
	h = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(h < 2.0f))
			break;
		// if(VR_DRP_PlayerSeg(pl, h))
		t0 = qc::VR_DRP_PlayerSeg (pl, h) != 0.0f;
		if (t0)
		{
			// handlineadd(pl, h, vr_drp_pa, vr_drp_pb);
			bi::handlineadd (pl, h, G->vr_drp_pa, G->vr_drp_pb);
			// else
			// handlineadd(pl, h, '0 0 0', '0 0 0');
		}
		else
		{
			bi::handlineadd (pl, h, glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
			// }
		}
		h = h + 1.0f;
	}
	// vr_drp_pa = keepA;
	G->vr_drp_pa = keepA;
	// vr_drp_pb = keepB;
	G->vr_drp_pb = keepB;
	// };
}

// vr_dirparry.qc:741
float VR_DRP_TimingShare (float lead, float late)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DRP_TimingShare);
	float least, early, tardy, x, t0;
	// float least = min(1, max(0, cvar_hget(cvarh_vr_dirparry_offtime)));
	least = qbi::min_ (1.0f, qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_dirparry_offtime)));
	// float early = max(0, lead - max(0, cvar_hget(cvarh_vr_dirparry_timed_window))) /
	t0 = lead - qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_dirparry_timed_window));
	// max(0.001, cvar_hget(cvarh_vr_dirparry_offtime_fade));
	t0 = qbi::max_ (0.0f, t0);
	early = t0 / qbi::max_ (0.00100000005f, qbi::cvar_hget (G->cvarh_vr_dirparry_offtime_fade));
	// float tardy = max(0, late - max(0, cvar_hget(cvarh_vr_dirparry_late_grace))) /
	t0 = late - qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_dirparry_late_grace));
	// max(0.001, cvar_hget(cvarh_vr_dirparry_late_fade));
	t0 = qbi::max_ (0.0f, t0);
	tardy = t0 / qbi::max_ (0.00100000005f, qbi::cvar_hget (G->cvarh_vr_dirparry_late_fade));
	// float x = min(1, max(early, tardy));
	x = qbi::min_ (1.0f, qbi::max_ (early, tardy));
	// return 1 - (1 - least) * x * x * (3 - 2 * x);
	return 1.0f - ((((1.0f - least) * x) * x) * (3.0f - (2.0f * x)));
}

// vr_dirparry.qc:756
float VR_DRP_BecameValid (Ent g_, Ent pl, float h)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DRP_BecameValid);
	float window, span, threshold, lunge, back, at, t0;
	glm::vec3 ea, eb, sq, a, b, v0;
	// float window = max(0, cvar_hget(cvarh_vr_dirparry_timed_window));
	window = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_dirparry_timed_window));
	// float span = window + max(0, cvar_hget(cvarh_vr_dirparry_offtime_fade));
	span = window + qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_dirparry_offtime_fade));
	// float threshold = cvar_hget(cvarh_vr_dirparry_threshold);
	threshold = qbi::cvar_hget (G->cvarh_vr_dirparry_threshold);
	// float lunge = !g.vr_ag && VR_DRP_Lunge(g);
	t0 = !E (g_)->vr_ag;
	if (QI (t0))
	{
		F (OFS_RETURN) = qc::VR_DRP_Lunge (g_);
	}
	lunge = t0 && F (OFS_RETURN);
	// vector ea = vr_drp_ea;
	ea = G->vr_drp_ea;
	// vector eb = vr_drp_eb;
	eb = G->vr_drp_eb;
	// vector sq = vr_drp_sq;
	sq = G->vr_drp_sq;
	// vr_drp_lead = 0;
	G->vr_drp_lead = 0.0f;
	// for(float back = 0; back < 128; back++)
	back = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(back < 128.0f))
			break;
		// float at = handlineat(pl, h, back);
		at = bi::handlineat (pl, h, back);
		// if(at < 0 || time - at > span)
		if (at < 0.0f || (G->time - at) > span)
		{
			// vr_drp_lead = max(vr_drp_lead, span + 0.001); // (held there all along: early)
			G->vr_drp_lead = qbi::max_ (G->vr_drp_lead, span + 0.00100000005f);
			// return FALSE;
			return 0.0f;
		}
		// vr_drp_lead = time - at;
		G->vr_drp_lead = G->time - at;
		// vector a = vr_blow_a;
		a = G->vr_blow_a;
		// vector b = vr_blow_b;
		b = G->vr_blow_b;
		// if(a == b)
		if (qveq (a, b))
		{
			// return vr_drp_lead <= window; // (no weapon in that hand then)
			return G->vr_drp_lead <= window;
		}
		// if(lunge)
		if (lunge != 0.0f)
		{
			// VR_DRP_LungeLine(g, pl, a, b); // (a lunge's line is wherever its way meets your weapon)
			qc::VR_DRP_LungeLine (g_, pl, a, b);
			// ea = vr_drp_la;
			ea = G->vr_drp_la;
			// eb = vr_drp_lb;
			eb = G->vr_drp_lb;
		}
		// if(VR_DRP_Marks(normalize(b - a), sq, VR_AG_SegDist(ea, eb, a, b)) < threshold)
		v0 = qbi::normalize (b - a);
		F (OFS_RETURN) = qc::VR_AG_SegDist (ea, eb, a, b);
		t0 = qc::VR_DRP_Marks (v0, sq, F (OFS_RETURN)) < threshold;
		if (QI (t0))
		{
			// return vr_drp_lead <= window;
			return G->vr_drp_lead <= window;
		}
		// }
		back = back + 1.0f;
	}
	// return FALSE;
	return 0.0f;
}

// vr_dirparry.qc:800
float VR_DRP_Timing (Ent g_, Ent pl, float h)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DRP_Timing);
	float timed, ternary, t0;
	// float timed = VR_DRP_BecameValid(g, pl, h);
	timed = qc::VR_DRP_BecameValid (g_, pl, h);
	// vr_drp_late = (vr_drp_forced && vr_drp_due > 0) ? max(0, time - vr_drp_lead - vr_drp_due) : 0;
	if (G->vr_drp_forced && (G->vr_drp_due > 0.0f))
	{
		t0 = qbi::max_ (0.0f, (G->time - G->vr_drp_lead) - G->vr_drp_due);
		ternary = t0;
	}
	else
	{
		ternary = 0.0f;
	}
	G->vr_drp_late = ternary;
	// vr_drp_share = VR_DRP_TimingShare(vr_drp_lead, vr_drp_late);
	G->vr_drp_share = qc::VR_DRP_TimingShare (G->vr_drp_lead, G->vr_drp_late);
	// return timed;
	return timed;
}

// vr_dirparry.qc:810
void VR_DRP_HeldThink ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DRP_HeldThink);
	float t1 = F (77508); // (read before written on a path: the VM's slot)
	float t4 = F (87352); // (read before written on a path: the VM's slot)
	float keep, thr, parried, hurt, rest, t0;
	int f, g_, pl;
	// entity f = self;
	f = G->self.ofs ();
	// entity g = f.owner;
	g_ = E (f)->owner.ofs ();
	// entity pl = f.enemy;
	pl = E (f)->enemy.ofs ();
	// float keep = FALSE;
	keep = 0.0f;
	// if(g && g.modelindex && g.health > 0 && (g.flags & FL_MONSTER) && g.vr_drp_pend > 0 && pl && (pl.flags & FL_CLIENT) && pl.health > 0 && // (modelindex: removed
	t0 = QF (g_) && E (g_)->modelindex;
	if (QI (t0))
	{
		t1 = E (g_)->health > 0.0f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = (float)((int)E (g_)->flags & (int)G->FL_MONSTER_);
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = E (g_)->vr_drp_pend > 0.0f;
	}
	t0 = (t0 && t1) && QF (pl);
	if (QI (t0))
	{
		t1 = (float)((int)E (pl)->flags & (int)G->FL_CLIENT_);
	}
	t0 = (t0 && t1) && E (pl)->health > 0.0f;
	if (QI (t0))
	{
		// VRHandsTracked(pl) && g.vr_parry_stagger_until <= time)
		t4 = !(!(float)((int)E (pl)->vrbits0 & (int)G->QVR_VRBITS0_HANDSTRACKED_));
	}
	t0 = t0 && t4;
	if (QI (t0))
	{
		t4 = E (g_)->vr_parry_stagger_until <= G->time;
	}
	if (t0 && t4)
	{
		// self = g;
		G->self = Ent (g_);
		// float thr = cvar_hget(cvarh_vr_dirparry_threshold);
		thr = qbi::cvar_hget (G->cvarh_vr_dirparry_threshold);
		// vr_drp_back = max(0.001, frametime);
		G->vr_drp_back = qbi::max_ (0.00100000005f, G->frametime);
		// VR_DRP_Eval(g, g, pl, 0);
		qc::VR_DRP_Eval (Ent (g_), Ent (g_), Ent (pl), 0.0f);
		// float parried = ((vr_drp_hand >= 0) && (vr_drp_gap <= max(0.5, cvar_hget(cvarh_vr_dirparry_contact))) && (vr_drp_score >= thr));
		t0 = G->vr_drp_hand >= 0.0f;
		if (QI (t0))
		{
			t4 = G->vr_drp_gap <= qbi::max_ (0.5f, qbi::cvar_hget (G->cvarh_vr_dirparry_contact));
		}
		t0 = t0 && t4;
		parried = (t0 && (G->vr_drp_score >= thr)) && qc::VR_PoseParries (Ent (pl));
		// VR_DRP_Show(g, g, parried);
		qc::VR_DRP_Show (Ent (g_), Ent (g_), parried);
		// float hurt = g.vr_drp_pend;
		hurt = E (g_)->vr_drp_pend;
		// if(parried)
		if (parried != 0.0f)
		{
			// g.vr_drp_pend = 0;
			Ent (g_).set (&qfields::vr_drp_pend, 0.0f);
			// vr_drp_forced = TRUE;
			G->vr_drp_forced = G->TRUE_;
			// vr_drp_due = g.vr_drp_pend_at;
			G->vr_drp_due = E (g_)->vr_drp_pend_at;
			// float rest = VR_Parry(pl, g, g, hurt);
			rest = qc::VR_Parry (Ent (pl), Ent (g_), Ent (g_), hurt);
			// vr_drp_due = 0;
			G->vr_drp_due = 0.0f;
			// vr_drp_forced = FALSE;
			G->vr_drp_forced = G->cVR_OffHand;
			// vr_drp_early = vr_drp_early + 1;
			G->vr_drp_early = G->vr_drp_early + 1.0f;
			// if(rest > 0)
			if (rest > 0.0f)
			{
				// vr_dmg_dealonly = TRUE;
				G->vr_dmg_dealonly = G->TRUE_;
				// T_Damage(pl, g, g, rest); // (what a parry lets through: vr_parry_reduction)
				qc::T_Damage (Ent (pl), Ent (g_), Ent (g_), rest);
			}
			// else if(time >= g.vr_drp_pend_until)
		}
		else if (G->time >= E (g_)->vr_drp_pend_until)
		{
			// g.vr_drp_pend = 0;
			Ent (g_).set (&qfields::vr_drp_pend, 0.0f);
			// vr_drp_release = TRUE;
			G->vr_drp_release = G->TRUE_;
			// T_Damage(pl, g, g, hurt);
			qc::T_Damage (Ent (pl), Ent (g_), Ent (g_), hurt);
			// vr_drp_release = FALSE;
			G->vr_drp_release = G->cVR_OffHand;
			// else
			// VR_DRP_Debug(g, VR_DRP_SHOW_HELD);
		}
		else
		{
			qc::VR_DRP_Debug (Ent (g_), G->IID_HORN_OF_CONJURING_);
			// keep = TRUE;
			keep = G->TRUE_;
			// self = f;
		}
		G->self = Ent (f);
		// else if(g)
	}
	else if (g_)
	{
		// g.vr_drp_pend = 0; // (dead, staggered, you gone: a held blow dropped)
		Ent (g_).set (&qfields::vr_drp_pend, 0.0f);
	}
	// if(keep)
	if (keep != 0.0f)
	{
		// f.nextthink = time + 0.001; // (the next server frame)
		Ent (f).set (&qfields::nextthink, G->time + 0.00100000005f);
		// };
		return;
	}
	// remove(f);
	bi::remove (Ent (f));
	// };
}

// vr_dirparry.qc:871
float VR_DRP_Blow (Ent pl, Ent g_, float damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DRP_Blow);
	float t1 = F (87352); // (read before written on a path: the VM's slot)
	float threshold, pvp, baked, window, ternary, ternary_77507, ternary_77508, ternary_77512, met, ternary_77515,
	    ternary_77516, ternary_77517, t0;
	int w, ternary_77510, ternary_77511, f, ternary_77518, ternary_77519, ternary_77520, ternary_77521;
	// float threshold = cvar_hget(cvarh_vr_dirparry_threshold);
	threshold = qbi::cvar_hget (G->cvarh_vr_dirparry_threshold);
	// float pvp = vr_drp_pvp > 0 && (g.flags & FL_CLIENT); // (another player's swing: read as it went, never held back)
	t0 = G->vr_drp_pvp > 0.0f;
	if (QI (t0))
	{
		t1 = (float)((int)E (g_)->flags & (int)G->FL_CLIENT_);
	}
	pvp = t0 && t1;
	// float baked = !g.vr_ag && !pvp;
	baked = (!E (g_)->vr_ag) && (!pvp);
	// float window = pvp ? 0 : (baked && VR_DRP_Lunge(g)) ? 0 : baked ? max(0, cvar_hget(cvarh_vr_dirparry_stroke)) :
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
				t0 = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_dirparry_stroke));
				ternary_77508 = t0;
				// max(0, cvar_hget(cvarh_vr_dirparry_window)) / VR_AGP_Speed(g); // (a slowed swing's: as long a way)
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
	window = ternary;
	// vr_drp_deferred = FALSE;
	G->vr_drp_deferred = G->cVR_OffHand;
	// vr_drp_cut = 0;
	G->vr_drp_cut = 0.0f;
	// (flatparry: a flat player's blow is read as ever -- the weapon it met is jolted, and one near it held back, the key
	// still in time -- but only a pose that may parry stops it or cuts it)
	const bool poseParries = qc::VR_PoseParries (pl);
	// if(!vr_drp_forced)
	if (!QI (G->vr_drp_forced))
	{
		// if(baked && g.vr_drp_pend > 0 && !vr_drp_release)
		t0 = baked != 0.0f;
		if (QI (t0))
		{
			t0 = E (g_)->vr_drp_pend > 0.0f;
		}
		if ((baked && t0) && (!G->vr_drp_release))
		{
			// g.vr_drp_pend = g.vr_drp_pend + damage;
			g_.set (&qfields::vr_drp_pend, E (g_)->vr_drp_pend + damage);
			// vr_drp_deferred = TRUE;
			G->vr_drp_deferred = G->TRUE_;
			// return -1;
			return -1.0f;
		}
		// entity w = (baked || pvp) ? g : (vr_drp_w ? vr_drp_w : g.vr_ag_prop);
		if (baked || pvp)
		{
			ternary_77510 = g_.ofs ();
		}
		else
		{
			if (G->vr_drp_w)
			{
				ternary_77511 = G->vr_drp_w.ofs ();
			}
			else
			{
				ternary_77511 = E (g_)->vr_ag_prop.ofs ();
			}
			ternary_77510 = ternary_77511;
		}
		w = ternary_77510;
		// vr_drp_back = VR_DRP_LOOKBACK;
		G->vr_drp_back = G->VR_MELEE_RELOAD_FROM_;
		// VR_DRP_Eval(g, w, pl, (baked && vr_drp_release) ? 0 : window);
		if (baked && G->vr_drp_release)
		{
			ternary_77512 = 0.0f;
		}
		else
		{
			ternary_77512 = window;
		}
		qc::VR_DRP_Eval (g_, Ent (w), pl, ternary_77512);
		// VR_DRP_Show(g, w, vr_drp_score >= threshold);
		qc::VR_DRP_Show (g_, Ent (w), float (poseParries && G->vr_drp_score >= threshold));
		// float met = ((vr_drp_gap <= max(0.5, cvar_hget(cvarh_vr_dirparry_contact))) && (vr_drp_score >= threshold));
		met = (G->vr_drp_gap <= qbi::max_ (0.5f, qbi::cvar_hget (G->cvarh_vr_dirparry_contact))) &&
		      (G->vr_drp_score >= threshold) && poseParries;
		// if(!vr_drp_release && window > 0 && vr_drp_hand >= 0 && vr_drp_gap < VR_DRP_NEAR &&
		t0 = (!G->vr_drp_release) && (window > 0.0f);
		t0 = t0 && (G->vr_drp_hand >= 0.0f);
		t1 = G->vr_drp_gap < G->VR_MELEE_RIBS_;
		t0 = t0 && t1;
		if (QI (t0))
		{
			// (!met || (baked && vr_drp_tau > VR_DRP_SOON)))
			t1 = !met || (baked && (G->vr_drp_tau > G->VR_THROWARC_STEP_));
		}
		if (t0 && t1)
		{
			// if(g.vr_drp_pend <= 0)
			if (E (g_)->vr_drp_pend <= 0.0f)
			{
				// g.vr_drp_pend_at = time + min(window, max(0, vr_drp_tau));
				F (OFS_RETURN) = qbi::max_ (0.0f, G->vr_drp_tau);
				F (OFS_RETURN) = qbi::min_ (window, F (OFS_RETURN));
				t1 = QF (QCPP_ADDRESS (g_, fld::vr_drp_pend_at, 677407));
				QCPP_STOREP (QI (t1), QI (G->time + F (OFS_RETURN)));
			}
			// if(!baked && g.vr_drp_pend <= 0)
			if (!baked && E (g_)->vr_drp_pend <= 0.0f)
			{
				// vr_drp_held_n = vr_drp_held_n + 1; // (an armed one's: let go, parried or dropped by VR_DRP_Frame)
				G->vr_drp_held_n = G->vr_drp_held_n + 1.0f;
			}
			// g.vr_drp_pend = max(g.vr_drp_pend, damage);
			g_.set (&qfields::vr_drp_pend, qbi::max_ (E (g_)->vr_drp_pend, damage));
			// g.vr_drp_pend_until = time + window;
			g_.set (&qfields::vr_drp_pend_until, G->time + window);
			// vr_drp_deferred = TRUE;
			G->vr_drp_deferred = G->TRUE_;
			// if(baked)
			if (baked != 0.0f)
			{
				// entity f = spawn();
				f = bi::spawn ().ofs ();
				// f.classname = "vr_drp_held";
				Ent (f).set (&qfields::classname, qstr::vr_drp_held);
				// f.owner = g;
				Ent (f).set (&qfields::owner, g_);
				// f.enemy = pl;
				Ent (f).set (&qfields::enemy, pl);
				// f.think = VR_DRP_HeldThink;
				Ent (f).set (&qfields::think, G->VR_DRP_HeldThink);
				// f.nextthink = time + 0.001;
				Ent (f).set (&qfields::nextthink, G->time + 0.00100000005f);
			}
			// window, vr_drp_gap));
			bi::dprint (bi::sprintf (qstr::dirparry_s_s_blow_held_back, E (g_)->classname.bits (), window, G->vr_drp_gap));
			// VR_DRP_Debug(g, VR_DRP_SHOW_HELD);
			qc::VR_DRP_Debug (g_, G->IID_HORN_OF_CONJURING_);
			// return -1;
			return -1.0f;
		}
		// if(vr_drp_hand < 0 || vr_drp_score < threshold || vr_drp_score <= 0)
	}
	t0 = (G->vr_drp_hand < 0.0f) || (G->vr_drp_score < threshold);
	if ((t0 || (G->vr_drp_score <= 0.0f)) || !poseParries)
	{
		// if(vr_drp_score > 0 && threshold > 0)
		if ((G->vr_drp_score > 0.0f) && (threshold > 0.0f) && poseParries)
		{
			// vr_drp_cut = max(0, cvar_hget(cvarh_vr_dirparry_partial)) * min(1, vr_drp_score / threshold);
			F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_dirparry_partial);
			F (OFS_RETURN) = qbi::max_ (0.0f, F (OFS_RETURN));
			F (OFS_PARM0) = 1.0f;
			F (OFS_PARM1) = G->vr_drp_score / threshold;
			t0 = F (OFS_RETURN);
			QCPP_BUILTIN (677470, 2, 57); // min
			G->vr_drp_cut = t0 * F (OFS_RETURN);
		}
		// g.classname, vr_drp_score, vr_drp_off, vr_drp_gap, vr_drp_cut));
		bi::dprint (bi::sprintf (qstr::dirparry_s_s_blow_lands_score,
		                         E (g_)->classname.bits (),
		                         G->vr_drp_score,
		                         G->vr_drp_off,
		                         G->vr_drp_gap,
		                         G->vr_drp_cut));
		// VR_DRP_Debug(g, vr_drp_score > 0 ? VR_DRP_SHOW_PARTIAL : VR_DRP_SHOW_MISS);
		if (G->vr_drp_score > 0.0f)
		{
			ternary_77515 = G->TRUE_;
		}
		else
		{
			ternary_77515 = G->cVR_OffHand;
		}
		qc::VR_DRP_Debug (g_, ternary_77515);
		// return -1;
		return -1.0f;
	}
	// if(!pvp) // (a player's swing: one blow, his own rearm after it)
	if (!QI (pvp))
	{
		// g.vr_drp_swing = !baked ? g.vr_ag_act_at : g.vr_melee_begun > 0 ? g.vr_melee_begun : time;
		if (!QI (baked))
		{
			ternary_77516 = E (g_)->vr_ag_act_at;
		}
		else
		{
			if (E (g_)->vr_melee_begun > 0.0f)
			{
				ternary_77517 = E (g_)->vr_melee_begun;
			}
			else
			{
				ternary_77517 = G->time;
			}
			ternary_77516 = ternary_77517;
		}
		g_.set (&qfields::vr_drp_swing, ternary_77516);
	}
	// g.vr_drp_by = vr_drp_hand;
	g_.set (&qfields::vr_drp_by, G->vr_drp_hand);
	// g.vr_drp_timed = vr_drp_ag_timed = VR_DRP_Timing(g, pl, vr_drp_hand);
	F (OFS_RETURN) = qc::VR_DRP_Timing (g_, pl, G->vr_drp_hand);
	G->vr_drp_ag_timed = F (OFS_RETURN);
	g_.set (&qfields::vr_drp_timed, F (OFS_RETURN));
	// g.vr_drp_timing = vr_drp_ag_timing = vr_drp_share;
	G->vr_drp_ag_timing = G->vr_drp_share;
	g_.set (&qfields::vr_drp_timing, G->vr_drp_share);
	// vr_drp_parries = vr_drp_parries + 1;
	G->vr_drp_parries = G->vr_drp_parries + 1.0f;
	// vr_parry_at = vr_drp_at;
	G->vr_parry_at = G->vr_drp_at;
	// g.classname, vr_drp_hand, vr_drp_score, vr_drp_off, vr_drp_gap, fabs(vr_drp_tau),
	F (OFS_RETURN) = qbi::fabs (G->vr_drp_tau);
	// vr_drp_tau > 0 ? "ahead" : "ago"));
	t1 = F (OFS_RETURN);
	if (G->vr_drp_tau > 0.0f)
	{
		ternary_77518 = qstr::ahead.id ();
	}
	else
	{
		ternary_77518 = qstr::ago.id ();
	}
	bi::dprint (bi::sprintf (qstr::dirparry_s_s_blow_parried_by,
	                         E (g_)->classname.bits (),
	                         G->vr_drp_hand,
	                         G->vr_drp_score,
	                         G->vr_drp_off,
	                         G->vr_drp_gap,
	                         t1,
	                         ternary_77518));
	// vr_drp_share, g.vr_drp_timed ? " (well timed)" : ""));
	if (E (g_)->vr_drp_timed != 0.0f)
	{
		ternary_77519 = qstr::well_timed.id ();
	}
	else
	{
		ternary_77519 = qstr::empty.id ();
	}
	bi::dprint (
	    bi::sprintf (qstr::dirparry_timing_in_place_2f_s, G->vr_drp_lead, G->vr_drp_late, G->vr_drp_share, ternary_77519));
	// if(vr_dv_on)
	if (G->vr_dv_on != 0.0f)
	{
		// VR_DV_Mark((baked || pvp) ? g : (vr_drp_w ? vr_drp_w : g.vr_ag_prop), vr_drp_at, VR_DV_PARRY, sprintf("dirparry %.2f", vr_drp_score));
		if (baked || pvp)
		{
			ternary_77520 = g_.ofs ();
		}
		else
		{
			if (G->vr_drp_w)
			{
				ternary_77521 = G->vr_drp_w.ofs ();
			}
			else
			{
				ternary_77521 = E (g_)->vr_ag_prop.ofs ();
			}
			ternary_77520 = ternary_77521;
		}
		bi::sprintf (qstr::dirparry_2f, G->vr_drp_score);
		qc::VR_DV_Mark (Ent (ternary_77520), G->vr_drp_at, G->TRUE_, Str (QI (F (OFS_RETURN))));
	}
	// VR_DRP_Debug(g, VR_DRP_SHOW_PARRIED);
	qc::VR_DRP_Debug (g_, G->VR_ATT_DAGGER_);
	// return vr_drp_hand;
	return G->vr_drp_hand;
}

// vr_dirparry.qc:963
void VR_DRP_Effects (Ent pl, Ent g_, float h)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DRP_Effects);
	float mat, ternary_77515, t0;
	int w, ternary_77512, ternary_77513;
	glm::vec3 x, way, ternary;
	// vector x = vr_parry_at;
	x = G->vr_parry_at;
	// vector way = vr_drp_sweep != '0 0 0' ? vr_drp_sweep : normalize(pl.origin - g.origin);
	if (qvne (G->vr_drp_sweep, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		ternary = G->vr_drp_sweep;
	}
	else
	{
		ternary = qbi::normalize (E (pl)->origin - E (g_)->origin);
	}
	way = ternary;
	// entity w = vr_drp_w ? vr_drp_w : g.vr_ag ? g.vr_ag_prop : world; // (a monster's own limb: as a blade)
	if (G->vr_drp_w)
	{
		ternary_77512 = G->vr_drp_w.ofs ();
	}
	else
	{
		if (E (g_)->vr_ag != 0.0f)
		{
			ternary_77513 = E (g_)->vr_ag_prop.ofs ();
		}
		else
		{
			ternary_77513 = G->world.ofs ();
		}
		ternary_77512 = ternary_77513;
	}
	w = ternary_77512;
	// float mat = w ? VR_Clash_MatOfWid(w.weapon) : VR_CLASH_BLADE;
	if (w)
	{
		t0 = qc::VR_Clash_MatOfWid (E (w)->weapon);
		ternary_77515 = t0;
	}
	else
	{
		ternary_77515 = G->TRUE_;
	}
	mat = ternary_77515;
	// if(vr_drp_pvp > 0 && (g.flags & FL_CLIENT))
	if (G->vr_drp_pvp > 0.0f && (float)((int)E (g_)->flags & (int)G->FL_CLIENT_))
	{
		// mat = VR_Clash_MatOf(VR_Melee_Thing(g, vr_drp_pvp - 1)); // (another player's weapon: what it is)
		mat = qc::VR_Clash_MatOf (qc::VR_Melee_Thing (g_, G->vr_drp_pvp - 1.0f));
	}
	// VR_Clash_Fx(g, VR_Clash_MatOf(VR_Melee_Thing(pl, h)), mat, x, way * -1 + '0 0 0.5', 60, 0.9, 1);
	qc::VR_Clash_Fx (g_,
	                 qc::VR_Clash_MatOf (qc::VR_Melee_Thing (pl, h)),
	                 mat,
	                 x,
	                 (way * -1.0f) + glm::vec3 (0.0f, 0.0f, 0.5f),
	                 60.0f,
	                 0.899999976f,
	                 1.0f);
	// vr_drp_fx_n = vr_drp_fx_n + 1;
	G->vr_drp_fx_n = G->vr_drp_fx_n + 1.0f;
	// vr_drp_fx_at = x;
	G->vr_drp_fx_at = x;
	// };
}

// vr_dirparry.qc:980
void VR_DRP_ShowLines (Ent pl)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DRP_ShowLines);
	float n, st, ternary, t0, t1;
	int e;
	// for(entity e = findradius(pl.origin, 300); e; e = e.chain)
	RadiusList inRange (E (pl)->origin, 300.0f);
	e = inRange.next ();
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if((e.flags & FL_MONSTER) && !e.vr_ag && e.health > 0)
		t0 = (float)((int)E (e)->flags & (int)G->FL_MONSTER_);
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = !E (e)->vr_ag;
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = E (e)->health > 0.0f;
		}
		if (t0 && t1)
		{
			// float n = blowline(e, 0, 0);
			n = bi::blowline (Ent (e), 0.0f, 0.0f);
			// for(float st = 0; st < n; st++)
			st = 0.0f;
			for (;;)
			{
				frame.loop ();
				if (!(st < n))
					break;
				// blowline(e, 0, st);
				bi::blowline (Ent (e), 0.0f, st);
				// debugdisarm(e, st == 0 ? VR_DV_DIR_BLADE : VR_DV_DIR_WAY, vr_blow_a, vr_blow_b, 0); // (the second limb's: its own colour)
				if (st == 0.0f)
				{
					ternary = G->IID_HORN_OF_CONJURING_;
				}
				else
				{
					ternary = G->VR_GRAB_GRENADE_POUCH_;
				}
				bi::debugdisarm (Ent (e), ternary, G->vr_blow_a, G->vr_blow_b, 0.0f);
				// }
				st = st + 1.0f;
			}
		}
		// }
		e = inRange.next ();
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_DRP_PlayerSeg ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_DRP_PlayerSeg (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_DRP_Lunge ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_DRP_Lunge (Ent (I (OFS_PARM0)));
}
void VR_DRP_LungeLine ()
{
	float* const qg = qcvm->globals;
	qc::VR_DRP_LungeLine (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), QV (OFS_PARM2), QV (OFS_PARM3));
	QCPP_DONEG ();
}
void VR_DRP_Baked ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_DRP_Baked (Ent (I (OFS_PARM0)));
}
void VR_DRP_Applies ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_DRP_Applies (Ent (I (OFS_PARM0)));
}
void VR_DRP_Done ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_DRP_Done (Ent (I (OFS_PARM0)));
}
void VR_DRP_Stretch ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_DRP_Stretch (Ent (I (OFS_PARM0)), QV (OFS_PARM1));
	QSETV (OFS_RETURN, r);
}
void VR_DRP_Marks ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_DRP_Marks (QV (OFS_PARM0), QV (OFS_PARM1), F (OFS_PARM2));
}
void VR_DRP_PvpApplies ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_DRP_PvpApplies (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_DRP_PvpPair ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_DRP_PvpPair (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
}
void VR_DRP_Eval ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_DRP_Eval (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), Ent (I (OFS_PARM2)), F (OFS_PARM3));
}
void VR_DRP_Show ()
{
	float* const qg = qcvm->globals;
	qc::VR_DRP_Show (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_DRP_Debug ()
{
	float* const qg = qcvm->globals;
	qc::VR_DRP_Debug (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_DRP_DebugLine ()
{
	float* const qg = qcvm->globals;
	qc::VR_DRP_DebugLine (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_DRP_DropHeld ()
{
	float* const qg = qcvm->globals;
	qc::VR_DRP_DropHeld (Ent (I (OFS_PARM0)), Str (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_DRP_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_DRP_Frame (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_DRP_HandLines ()
{
	float* const qg = qcvm->globals;
	qc::VR_DRP_HandLines (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_DRP_TimingShare ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_DRP_TimingShare (F (OFS_PARM0), F (OFS_PARM1));
}
void VR_DRP_BecameValid ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_DRP_BecameValid (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
}
void VR_DRP_Timing ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_DRP_Timing (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
}
void VR_DRP_HeldThink ()
{
	float* const qg = qcvm->globals;
	qc::VR_DRP_HeldThink ();
	QCPP_DONEG ();
}
void VR_DRP_Blow ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_DRP_Blow (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
}
void VR_DRP_Effects ()
{
	float* const qg = qcvm->globals;
	qc::VR_DRP_Effects (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_DRP_ShowLines ()
{
	float* const qg = qcvm->globals;
	qc::VR_DRP_ShowLines (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
} // namespace qct
