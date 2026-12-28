// vr_skewer.cpp -- the game code of QuakeC's vr_skewer.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_carry.h"
#include "decls/vr_melee.h"
#include "decls/vr_smallgibs.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "decls/weapons.h"
#include "gview/vr_skewer.h"
#include "game_fields.h"
#include "game_ent.h"
#include "../vr/vr_box3d.hpp"

namespace
{
namespace fld
{
constexpr int angles = 19;
constexpr int classname = 28;
constexpr int vr_gib = 554; // (1 on every skewered gib: findflags () steps through the gibs by the edict index)
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_Skewer_ToBasis = 3783;
constexpr int VR_Skewer_FromBasis = 3784;
constexpr int VR_Skewer_Bit = 3785;
constexpr int VR_Skewer_HasBlade = 3786;
constexpr int VR_Skewer_Most = 3787;
constexpr int VR_Skewer_CutBlade = 3788;
constexpr int VR_Skewer_Radius = 3789;
constexpr int VR_Skewer_Mass = 3790;
constexpr int VR_Skewer_Place0 = 3791;
constexpr int VR_Skewer_Back = 3792;
constexpr int VR_Skewer_Basis = 3793;
constexpr int VR_Skewer_Line = 3794;
constexpr int VR_Skewer_SetAt = 3795;
constexpr int VR_Skewer_Place = 3796;
constexpr int VR_Skewer_Clear = 3797;
constexpr int VR_Skewer_Off = 3798;
constexpr int VR_Skewer_Take = 3799;
constexpr int VR_Skewer_Find = 3800;
constexpr int VR_Skewer_Gripper = 3801;
constexpr int VR_Skewer_ForGrip = 3802;
constexpr int VR_Skewer_GripEnd = 3803;
constexpr int VR_Skewer_Grip = 3804;
constexpr int VR_Skewer_ThrownBounce = 3805;
constexpr int VR_Skewer_Impact = 3806;
constexpr int VR_Skewer_Tally = 3807;
constexpr int VR_Skewer_Fling = 3808;
constexpr int VR_Skewer_Think = 3809;
constexpr int VR_Skewer_FreeSlot = 3810;
constexpr int VR_Skewer_Thrust = 3811;
constexpr int VR_Skewer_Through = 3812;
constexpr int VR_Skewer_Can = 3813;
constexpr int VR_Skewer_GoesBy = 3814;
constexpr int VR_Skewer_SweepPasses = 3815;
constexpr int VR_Skewer_AirTarget = 3816;
constexpr int VR_Skewer_Blow = 3817;
constexpr int VR_Skewer_SwingHit = 3818;
constexpr int VR_Skewer_CutOn = 3819;
constexpr int VR_Skewer_AllOff = 3820;
constexpr int SUB_Remove = 881;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm s_not_skewered_s {58414}; // "%s NOT SKEWERED: %s"
constexpr game::StrImm s_not_skewered_the_blade_is {58415}; // "%s NOT SKEWERED: the blade is full"
constexpr game::StrImm s_not_skewered_the_blade_s {58413}; // "%s NOT SKEWERED: the blade's line goes by it"
constexpr game::StrImm s_skewered_1f_m_s {58416}; // "%s skewered: %.1f m/s"
constexpr game::StrImm skewer_depth {58404}; // "skewer_depth"
constexpr game::StrImm skewer_most {58403}; // "skewer_most"
constexpr game::StrImm skewer_s_bursts_on_what_it {58411}; // "skewer: %s bursts on what it met at %.1f m/s\n"
constexpr game::StrImm skewer_s_bursts_the_swing_s {58418}; // "skewer: %s bursts: the swing's contact at it, %.1f m/s\n"
constexpr game::StrImm skewer_s_cut_off_not_onto {58419}; // "skewer: %s cut off, not onto a blade: no edge at the cut\n"
constexpr game::StrImm skewer_s_cut_off_not_onto_2 {58420}; // "skewer: %s cut off, not onto the blade: it has %g already\n"
constexpr game::StrImm skewer_s_cut_off_s_onto {58421}; // "skewer: %s cut off %s onto hand %g's blade (its edge %.1f..."
constexpr game::StrImm skewer_s_falls_off_nl {58405}; // "skewer: %s falls off\n"
constexpr game::StrImm skewer_s_flung_off_the_edge {58412}; // "skewer: %s flung off the edge: %.1f m/s, stopped to %.1f\n"
constexpr game::StrImm skewer_s_held_by_hand_g {58407}; // "skewer: %s held by hand %g\n"
constexpr game::StrImm skewer_s_slid_off_the_tip {58409}; // "skewer: %s slid off the tip\n"
constexpr game::StrImm skewer_s_taken_by_hand_g {58406}; // "skewer: %s taken by hand %g\n"
constexpr game::StrImm skewer_s_tugged_off_1f_m {58408}; // "skewer: %s tugged off: %.1f m/s, %.0f cm\n"
constexpr game::StrImm skewer_the_thrown_s_a_gib {58410}; // "skewer: the thrown %s a gib is on bounced off %s\n"
constexpr game::StrImm the_level {54288}; // "the level"
constexpr game::StrImm thrown_weapon {53762}; // "thrown_weapon"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_skewer.qc:70
glm::vec3 VR_Skewer_ToBasis (glm::vec3 d)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Skewer_ToBasis);
	glm::vec3 r;
	r.x = qdot (d, G->v_forward);
	r.y = qdot (d, G->v_right);
	r.z = qdot (d, G->v_up);
	return r;
}

// vr_skewer.qc:80
glm::vec3 VR_Skewer_FromBasis (glm::vec3 d)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Skewer_FromBasis);
	glm::vec3 v0 = (G->v_forward * d.x) + (G->v_right * d.y);
	return v0 + (G->v_up * d.z);
}

// vr_skewer.qc:86
float VR_Skewer_Bit (float xSlot)
{
	const FnFrame frame (fnum::VR_Skewer_Bit);
	float bit = 1.0f;
	float i = 0.0f;
	while (frame.turn () && (i < xSlot))
	{
		bit = bit * 2.0f;
		i = i + 1.0f;
	}
	return bit;
}

// vr_skewer.qc:97
float VR_Skewer_HasBlade (Ent p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Skewer_HasBlade);
	float t14 = F (77516); // (read before written on a path: the VM's slot)
	float flags = (E (p)->weaponflags * (xHand != qk::cVR_OffHand)) + (E (p)->weaponflags2 * (xHand == qk::cVR_OffHand));
	float t9 = E (p)->weapon2 * (xHand == qk::cVR_OffHand);
	float t8 = !(((E (p)->weapon * (xHand != qk::cVR_OffHand)) + t9) == 0.0f) &&
	           !(float)((int)flags & (int)qk::QVR_WPNFLAG_FOREGRIP_CARRIED);
	if (QI (t8))
	{
		t14 = qc::WeaponIdToModel ((E (p)->weapon * (xHand != qk::cVR_OffHand)) +
		                               (E (p)->weapon2 * (xHand == qk::cVR_OffHand)),
		                           flags)
		          .bits ();
		int t90 = qc::VRGetEntWeaponInst (p, xHand).ofs ();
		t14 = qc::VR_Attach_Embed (Str (QI (t14)), Ent (t90)) == qk::AXESTICK_POINT;
	}
	return t8 && t14;
}

// vr_skewer.qc:105
float VR_Skewer_Most (Ent p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Skewer_Most);
	float ternary;
	float most = qbi::cvar_hget (G->cvarh_vr_embed_skewer_most);
	if ((((E (p)->weapon * (xHand != qk::cVR_OffHand)) + (E (p)->weapon2 * (xHand == qk::cVR_OffHand))) == 0.0f) != 0.0f)
	{
		ternary = 0.0f;
	}
	else
	{
		float t13 = (E (p)->weapon * (xHand != qk::cVR_OffHand)) + (E (p)->weapon2 * (xHand == qk::cVR_OffHand));
		ternary = bi::weaponvalue (Str (QI (qc::WeaponIdToModel (t13,
		                                                         (E (p)->weaponflags * (xHand != qk::cVR_OffHand)) +
		                                                             (E (p)->weaponflags2 * (xHand == qk::cVR_OffHand)))
		                                        .bits ())),
		                           qstr::skewer_most);
	}
	float own = ternary;
	if (own > 0.0f)
	{
		return qbi::min_ (most, own);
	}
	return most;
}

// vr_skewer.qc:113
float VR_Skewer_CutBlade (Ent p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Skewer_CutBlade);
	float on = qbi::cvar_hget (G->cvarh_vr_embed_cuton);
	float flags = (E (p)->weaponflags * (xHand != qk::cVR_OffHand)) + (E (p)->weaponflags2 * (xHand == qk::cVR_OffHand));
	if (((on <= 0.0f) ||
	     (((E (p)->weapon * (xHand != qk::cVR_OffHand)) + (E (p)->weapon2 * (xHand == qk::cVR_OffHand))) == 0.0f)) ||
	    (float)((int)flags & (int)qk::QVR_WPNFLAG_FOREGRIP_CARRIED))
	{
		return 0.0f;
	}
	float t13 = qc::WeaponIdToModel ((E (p)->weapon * (xHand != qk::cVR_OffHand)) +
	                                     (E (p)->weapon2 * (xHand == qk::cVR_OffHand)),
	                                 flags)
	                .bits ();
	float kind = qc::VR_Attach_Embed (Str (QI (t13)), Ent (QI (qc::VRGetEntWeaponInst (p, xHand).bits ())));
	return (kind == qk::AXESTICK_EDGE) || ((kind == qk::AXESTICK_POINT) && (on >= 2.0f));
}

// vr_skewer.qc:126
float VR_Skewer_Radius (Ent g_)
{
	const FnFrame frame (fnum::VR_Skewer_Radius);
	glm::vec3 size = E (g_)->maxs - E (g_)->mins;
	return qbi::max_ (2.0f, ((size.x + size.y) + size.z) / 6.0f);
}

// vr_skewer.qc:136
float VR_Skewer_Mass (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Skewer_Mass);
	if (E (g_)->vr_gib_healthmult >= 1.5f)
	{
		return qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_embed_skewer_mass_head));
	}
	float t0 = qbi::max_ (0.0f,
	                      qbi::cvar_hget (E (g_)->vr_prop_mass > 0.0f ? G->cvarh_vr_embed_skewer_mass_limb
	                                                                  : G->cvarh_vr_embed_skewer_mass_gib));
	return t0 * qbi::min_ (1.5f, qbi::max_ (0.5f, qc::VR_Skewer_Radius (g_) / qk::VR_SKEWER_MIDDLING));
}

// vr_skewer.qc:150
float VR_Skewer_Place0 (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Skewer_Place0);
	int ternary, t0;
	// string m = g.vr_skewer_w != world ? g.vr_skewer_w.model : WeaponIdToModel(VRGetEntWeapon(g.vr_skewer_p, g.vr_skewer_hand), VRGetEntWeaponFlags(g.vr_skewer_p, g.
	if (E (g_)->vr_skewer_w != G->world)
	{
		ternary = E (E (g_)->vr_skewer_w)->model.id ();
	}
	else
	{
		t0 = E (g_)->vr_skewer_p.ofs ();
		float t1 = E (g_)->vr_skewer_hand;
		float t10 = (E (t0)->weapon * (t1 != 0.0f)) + (E (t0)->weapon2 * (t1 == 0.0f));
		t0 = E (g_)->vr_skewer_p.ofs ();
		t1 = E (g_)->vr_skewer_hand;
		ternary = qc::WeaponIdToModel (t10, (E (t0)->weaponflags * (t1 != 0.0f)) + (E (t0)->weaponflags2 * (t1 == 0.0f)))
		              .id ();
	}
	int m = ternary;
	float share = bi::weaponvalue (Str (m), qstr::skewer_depth);
	t0 = QI (qbi::cvar_hget (G->cvarh_vr_embed_skewer_depth) * (share > 0.0f ? share : 1.0f));
	return QF (t0) + (E (g_)->vr_skewer_slot * qbi::cvar_hget (G->cvarh_vr_embed_skewer_gap));
}

// vr_skewer.qc:159
float VR_Skewer_Back (Ent g_, float xLen)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Skewer_Back);
	float t90 = qc::VR_Skewer_Place0 (g_);
	return qbi::min_ (t90 + E (g_)->vr_skewer_shift, xLen * qk::VR_SKEWER_HILT);
}

// vr_skewer.qc:165
void VR_Skewer_Basis (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Skewer_Basis);
	if (E (g_)->vr_skewer_w != G->world)
	{
		glm::vec3 a = E (E (g_)->vr_skewer_w)->angles;
		a.x = 0.0f - a.x;
		bi::makevectors (a);
		G->vr_skewer_o = E (E (g_)->vr_skewer_w)->origin;
		return;
	}
	int t2 = E (g_)->vr_skewer_p.ofs ();
	float t3 = E (g_)->vr_skewer_hand;
	bi::makevectors ((E (t2)->handrot * float (t3 != 0.0f)) + (E (t2)->offhandrot * float (t3 == 0.0f)));
	t2 = E (g_)->vr_skewer_p.ofs ();
	t3 = E (g_)->vr_skewer_hand;
	G->vr_skewer_o = (E (t2)->handpos * float (t3 != 0.0f)) + (E (t2)->offhandpos * float (t3 == 0.0f));
}

// vr_skewer.qc:182
float VR_Skewer_Line (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Skewer_Line);
	int w = E (g_)->vr_skewer_w.ofs ();
	if (w != G->world.ofs ())
	{
		qc::VR_Skewer_Basis (g_);
		G->vr_skewer_way = qc::VR_Skewer_FromBasis (E (g_)->vr_skewer_axis);
		G->vr_skewer_tip = qc::weaponmuzzle (Ent (w));
		return qbi::vlen (G->vr_skewer_tip - E (w)->origin);
	}
	float t90 = qc::VR_Melee_Thing (E (g_)->vr_skewer_p, E (g_)->vr_skewer_hand);
	if (!QI (qc::VR_Melee_Line (E (g_)->vr_skewer_p, E (g_)->vr_skewer_hand, t90)))
	{
		return 0.0f;
	}
	G->vr_skewer_tip = G->vr_mline_far;
	G->vr_skewer_way = qbi::normalize (G->vr_mline_far - G->vr_mline_grip);
	return qbi::vlen (G->vr_mline_far - G->vr_mline_grip);
}

// vr_skewer.qc:202
void VR_Skewer_SetAt (Ent g_, float xLen)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Skewer_SetAt);
	qc::VR_Skewer_Basis (g_);
	float t90 = qc::VR_Skewer_Back (g_, xLen);
	QSETV (OFS_RETURN,
	       qc::VR_Skewer_ToBasis ((G->vr_skewer_tip - (G->vr_skewer_way * t90)) - E (E (g_)->vr_skewer_w)->origin));
	g_.set (&qfields::vr_skewer_at, QV (OFS_RETURN));
}

// vr_skewer.qc:209
float VR_Skewer_Place (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Skewer_Place);
	glm::vec3 c = glm::vec3 (0.0f, 0.0f, 0.0f);
	glm::vec3 line = glm::vec3 (0.0f, 0.0f, 0.0f);
	int p = E (g_)->vr_skewer_p.ofs ();
	float h = E (g_)->vr_skewer_hand;
	if (E (g_)->vr_skewer_cut != 0.0f)
	{
		qc::VR_Skewer_Basis (g_);
		QSETV (OFS_RETURN, qc::VR_Skewer_FromBasis (E (g_)->vr_skewer_at));
		c = G->vr_skewer_o + QV (OFS_RETURN);
	}
	else
	{
		if (E (g_)->vr_skewer_w == G->world)
		{
			if (!QI (qc::VR_Melee_Line (Ent (p), h, qc::VR_Melee_Thing (Ent (p), h))))
			{
				return 0.0f;
			}
			line = G->vr_mline_far - G->vr_mline_grip;
			glm::vec3 v0 = qbi::normalize (line);
			v0 = v0 * qc::VR_Skewer_Back (g_, qbi::vlen (line));
			c = G->vr_mline_far - v0;
		}
		qc::VR_Skewer_Basis (g_);
		if (E (g_)->vr_skewer_w == G->world)
		{
			g_.set (&qfields::vr_skewer_axis, qc::VR_Skewer_ToBasis (qbi::normalize (line)));
		}
		else
		{
			QSETV (OFS_RETURN, qc::VR_Skewer_FromBasis (E (g_)->vr_skewer_at));
			c = G->vr_skewer_o + QV (OFS_RETURN);
		}
	}
	glm::vec3 f = qc::VR_Skewer_FromBasis (E (g_)->vr_skewer_fw);
	glm::vec3 u = qc::VR_Skewer_FromBasis (E (g_)->vr_skewer_up);
	glm::vec3 ang = qc::VR_AxeStick_Angles (f, u);
	bi::makevectors (ang);
	glm::vec3 mid = qvr::box3d::limbMid (PROG_TO_EDICT (g_.ofs ())); // (limbsys: a limb by the part on the blade)
	g_.set (&qfields::angles, ang);
	QSETF (g_, fld::angles, 256361, 0.0f - ang.x);
	g_.set (&qfields::vr_skewer_c, c);
	bi::setorigin (g_, c - (((G->v_forward * mid.x) - (G->v_right * mid.y)) + (G->v_up * mid.z)));
	return 1.0f;
}

// vr_skewer.qc:255
void VR_Skewer_Clear (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Skewer_Clear);
	float ternary;
	g_.set (&qfields::think, E (g_)->vr_skewer_think);
	if (E (g_)->vr_skewer_next > 0.0f)
	{
		ternary = G->time + E (g_)->vr_skewer_next;
	}
	else
	{
		ternary = 0.0f;
	}
	g_.set (&qfields::nextthink, ternary);
	if (E (g_)->think == game::Fn (fnum::SUB_Remove))
	{
		qc::VR_Gib_FadeAnew (g_);
	}
	g_.set (&qfields::flags, (float)((int)E (g_)->flags | (int)qk::FL_FORCEGRABBABLE));
	g_.set (&qfields::vr_skewer_cut, 0.0f);
	qc::VR_Skewer_Gone (g_);
}

// vr_skewer.qc:269
void VR_Skewer_Off (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Skewer_Off);
	glm::vec3 ternary, ternary_77509;
	int p = E (g_)->vr_skewer_p.ofs ();
	float h = E (g_)->vr_skewer_hand;
	float inHand = (E (g_)->vr_skewer_w == G->world) && QCPP_SEQ (E (p)->classname, qstr::player);
	if (E (g_)->vr_skewer_w != G->world)
	{
		ternary = E (E (g_)->vr_skewer_w)->velocity;
	}
	else
	{
		if (inHand != 0.0f)
		{
			glm::vec3 v4 = (E (p)->handvel * float (h != qk::cVR_OffHand)) +
			               (E (p)->offhandvel * float (h == qk::cVR_OffHand));
			ternary_77509 = v4 * qc::VRMetersToUnits ();
		}
		else
		{
			ternary_77509 = glm::vec3 (0.0f, 0.0f, 0.0f);
		}
		ternary = ternary_77509;
	}
	glm::vec3 v = ternary;
	if (inHand != 0.0f)
	{
		bi::traceline ((E (p)->handpos * float (h != qk::cVR_OffHand)) + (E (p)->offhandpos * float (h == qk::cVR_OffHand)),
		               E (g_)->origin,
		               1.0f,
		               Ent (p));
		if (G->trace_fraction < 1.0f)
		{
			bi::setorigin (g_, G->trace_endpos + (G->trace_plane_normal * 2.0f));
		}
		// (no blow of that hand's follow-through)
		g_.set (&qfields::vr_gib_releasetime, G->time);
		g_.set (&qfields::vr_gib_releasehand, h);
		g_.set (&qfields::carry_letgo, Ent (p));
		g_.set (&qfields::carry_letgo_time, G->time);
	}
	qc::VR_Skewer_Clear (g_);
	qc::VR_Carry_Loose (g_);
	g_.set (&qfields::velocity, v);
	bi::dprint (bi::sprintf (qstr::skewer_s_falls_off_nl, E (g_)->classname.bits ()));
}

// vr_skewer.qc:295
void VR_Skewer_Take (Ent g_, Ent p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Skewer_Take);
	float asHeld = E (g_)->vr_skewer_grip == (xHand + 1.0f) && qvne (E (g_)->vr_skewer_gripd, glm::vec3 (0.0f, 0.0f, 0.0f));
	if (asHeld != 0.0f)
	{
		glm::vec3 v6 = (E (p)->handpos * float (xHand != qk::cVR_OffHand)) +
		               (E (p)->offhandpos * float (xHand == qk::cVR_OffHand));
		bi::setorigin (g_,
		               bi::skewerplace (g_,
		                                v6,
		                                (E (p)->handrot * float (xHand != qk::cVR_OffHand)) +
		                                    (E (p)->offhandrot * float (xHand == qk::cVR_OffHand)),
		                                E (g_)->vr_skewer_gripl,
		                                E (g_)->vr_skewer_gript));
	}
	qc::VR_Skewer_Clear (g_);
	G->vr_carry_asheld = asHeld;
	qc::VR_Carry_Start (p, xHand, g_);
	G->vr_carry_asheld = 0.0f;
	bi::dprint (bi::sprintf (qstr::skewer_s_taken_by_hand_g, E (g_)->classname.bits (), xHand));
}

// vr_skewer.qc:317
float VR_Skewer_Find (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Skewer_Find);
	float ternary = F (77504); // (read before written on a path: the VM's slot)
	float t1 = F (83602); // (read before written on a path: the VM's slot)
	float h, ternary_77506, ternary_77507, t0;
	int p, inst, w, e;
	t0 = qbi::cvar_hget (G->cvarh_vr_embed);
	if (!QI (t0))
	{
		return 0.0f;
	}
	p = E (g_)->vr_skewer_p.ofs ();
	inst = E (g_)->vr_skewer_inst.ofs ();
	w = E (g_)->vr_skewer_w.ofs ();
	if (w != G->world.ofs ())
	{
		// (a removed one keeps its classname)
		t0 = E (w)->modelindex;
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = QCPP_SEQ (E (w)->classname, qstr::thrown_weapon);
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = E (w)->weaponinst.ofs () == inst;
		}
		if (!(t0 && t1))
			goto s256570;
		return 1.0f;
	}
	t0 = QCPP_SEQ (E (p)->classname, qstr::player);
	if (QI (t0))
	{
		t1 = E (p)->health > 0.0f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = qc::VRGetEntWeaponInst (Ent (p), E (g_)->vr_skewer_hand).ofs () == inst;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = E (g_)->vr_skewer_cut != 0.0f;
		if (QI (t1))
		{
			t1 = qc::VR_Skewer_CutBlade (Ent (p), E (g_)->vr_skewer_hand);
			ternary = t1;
		}
		else
		{
			ternary = qc::VR_Skewer_HasBlade (Ent (p), E (g_)->vr_skewer_hand);
		}
	}
	if (t0 && ternary)
	{
		return 1.0f;
	}
s256570:
	if (E (g_)->vr_skewer_cut != 0.0f)
	{
		// (on the edge only in the hand that cut it)
		return 0.0f;
	}
	e = bi::find (G->world, fld::classname, qstr::thrown_weapon).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		if (E (e)->weaponinst.ofs () == inst)
		{
			g_.set (&qfields::vr_skewer_w, Ent (e));
			Ent (e).set (&qfields::vr_skewer_gen, E (e)->vr_skewer_gen + 1.0f);
			F (OFS_RETURN) = qc::VR_Skewer_Line (g_);
			qc::VR_Skewer_SetAt (g_, F (OFS_RETURN));
			g_.set (&qfields::vr_skewer_lastt, 0.0f);
			// (until its way across says it was thrown: VR_Skewer_Impact)
			g_.set (&qfields::vr_skewer_gentle, 1.0f);
			return 1.0f;
		}
		e = bi::find (Ent (e), fld::classname, qstr::thrown_weapon).ofs ();
	}
	e = bi::find (G->world, fld::classname, qstr::player).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		t0 = qc::VRGetEntWeaponInst (Ent (e), qk::cVR_MainHand).ofs () == inst;
		if (QI (t0))
		{
			ternary_77506 = qk::cVR_MainHand;
		}
		else
		{
			t0 = qc::VRGetEntWeaponInst (Ent (e), qk::cVR_OffHand).ofs () == inst;
			if (QI (t0))
			{
				ternary_77507 = qk::cVR_OffHand;
			}
			else
			{
				ternary_77507 = -1.0f;
			}
			ternary_77506 = ternary_77507;
		}
		h = ternary_77506;
		t0 = h >= 0.0f;
		if (QI (t0))
		{
			t1 = E (e)->health > 0.0f;
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			F (OFS_RETURN) = qc::VR_Skewer_HasBlade (Ent (e), h);
		}
		if (t0 && F (OFS_RETURN))
		{
			// (off the thrown one)
			qc::VR_Skewer_Gone (g_);
			g_.set (&qfields::vr_skewer_p, Ent (e));
			// (the shots' list: VR_Gib_TraceHeld)
			qc::VR_Skewer_Link (g_);
			g_.set (&qfields::vr_skewer_hand, h);
			g_.set (&qfields::vr_skewer_lastt, 0.0f);
			g_.set (&qfields::vr_skewer_grip, 0.0f);
			return 1.0f;
		}
		e = bi::find (Ent (e), fld::classname, qstr::player).ofs ();
	}
	return 0.0f;
}

// vr_skewer.qc:374
float VR_Skewer_Gripper (Ent g_, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Skewer_Gripper);
	int t0;
	float hand = -1.0f;
	// (carryreach: self's hand)
	const SelfScope selfScope (p);
	if ((E (g_)->vr_skewer_w != G->world) || (E (g_)->vr_skewer_hand != qk::cVR_MainHand))
	{
		// if(VR_Carry_GripPressed(p, cVR_MainHand) && VR_Hand_Free(p, cVR_MainHand, 0) && !VR_Carry_IsHolding(p, cVR_MainHand) && carryreach(g, VRGetHandPos(cVR_MainHand)
		t0 = QI (qc::VR_Carry_GripPressed (p, qk::cVR_MainHand));
		if (QF (t0) != 0.0f)
		{
			F (OFS_RETURN) = qc::VR_Hand_Free (p, qk::cVR_MainHand, 0.0f);
		}
		t0 = QI (QF (t0) && F (OFS_RETURN) && !qc::VR_Carry_IsHolding (p, qk::cVR_MainHand));
		if (t0)
		{
			bi::carryreach (g_, (E (G->self)->handpos * 1.0f) + (E (G->self)->offhandpos * 0.0f), qk::cVR_MainHand);
		}
		if (QF (t0) && F (OFS_RETURN))
		{
			hand = qk::cVR_MainHand;
		}
	}
	if ((hand < 0.0f) && (E (g_)->vr_skewer_w != G->world || E (g_)->vr_skewer_hand != qk::cVR_OffHand))
	{
		// if(VR_Carry_GripPressed(p, cVR_OffHand) && VR_Hand_Free(p, cVR_OffHand, 0) && !VR_Carry_IsHolding(p, cVR_OffHand) && carryreach(g, VRGetHandPos(cVR_OffHand), cV
		t0 = QI (qc::VR_Carry_GripPressed (p, 0.0f));
		if (QF (t0) != 0.0f)
		{
			F (OFS_RETURN) = qc::VR_Hand_Free (p, 0.0f, 0.0f);
		}
		t0 = QI (QF (t0) && F (OFS_RETURN) && !qc::VR_Carry_IsHolding (p, 0.0f));
		if (t0)
		{
			bi::carryreach (g_, (E (G->self)->handpos * 0.0f) + (E (G->self)->offhandpos * 1.0f), 0.0f);
		}
		if (QF (t0) && F (OFS_RETURN))
		{
			hand = qk::cVR_OffHand;
		}
	}
	return hand;
}

// vr_skewer.qc:398
Ent VR_Skewer_ForGrip (Ent p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Skewer_ForGrip);
	int best = G->world.ofs ();
	float bestD = 0.0f;
	glm::vec3 at = (E (p)->handpos * float (xHand != qk::cVR_OffHand)) +
	               (E (p)->offhandpos * float (xHand == qk::cVR_OffHand));
	int e = bi::findflags (G->world, fld::vr_gib, 1.0f).ofs ();
	while (frame.turn () && e)
	{
		if (E (e)->vr_skewer_p == p)
		{
			if (E (e)->vr_skewer_grip == (xHand + 1.0f))
			{
				return Ent (e);
			}
			float d = qbi::vlen (E (e)->vr_skewer_c - at);
			if ((best == G->world.ofs ()) || (d < bestD))
			{
				best = e;
				bestD = d;
			}
		}
		e = bi::findflags (Ent (e), fld::vr_gib, 1.0f).ofs ();
	}
	return Ent (best);
}

// vr_skewer.qc:423
void VR_Skewer_GripEnd (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Skewer_GripEnd);
	g_.set (&qfields::vr_skewer_grip, 0.0f);
	if (E (g_)->vr_skewer_w != G->world)
	{
		E (g_)->vr_skewer_w.set (&qfields::vr_skewer_gen, E (E (g_)->vr_skewer_w)->vr_skewer_gen + 1.0f);
	}
}

// vr_skewer.qc:434
float VR_Skewer_Grip (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Skewer_Grip);
	float len, along, yank, stretch, ternary_77525, ternary_77526, t11;
	glm::vec3 d, ternary_77520;
	int p = E (g_)->vr_skewer_p.ofs ();
	float h = E (g_)->vr_skewer_grip - 1.0f;
	if (h < 0.0f)
	{
		h = qc::VR_Skewer_Gripper (g_, Ent (p));
		len = (h >= 0.0f) && (qc::VR_Skewer_ForGrip (Ent (p), h) == g_) ? qc::VR_Skewer_Line (g_) : 0.0f;
		if (len > 0.0f)
		{
			d = ((E (p)->handpos * float (h != qk::cVR_OffHand)) + (E (p)->offhandpos * float (h == qk::cVR_OffHand))) -
			    G->vr_skewer_tip;
			along = 0.0f - qdot (d, G->vr_skewer_way);
			g_.set (&qfields::vr_skewer_grip, h + 1.0f);
			g_.set (&qfields::vr_skewer_gripat, qc::VR_Skewer_Back (g_, len) - along);
			g_.set (&qfields::vr_skewer_gripoff, qbi::vlen (d + (G->vr_skewer_way * along)));
			bi::makevectors (
			    (E (p)->handrot * float (h != qk::cVR_OffHand)) + (E (p)->offhandrot * float (h == qk::cVR_OffHand)));
			glm::vec3 palmWay = h == qk::cVR_MainHand ? G->v_right * -1.0f : G->v_right;
			glm::vec3 v10 = (E (p)->handpos * float (h != qk::cVR_OffHand)) +
			                (E (p)->offhandpos * float (h == qk::cVR_OffHand));
			v10 = v10 - bi::carryfit (g_, v10, palmWay, G->v_forward, G->v_up);
			g_.set (&qfields::vr_skewer_gripd, v10 - E (g_)->vr_skewer_c);
			v10 = E (g_)->vr_skewer_c + E (g_)->vr_skewer_gripd;
			g_.set (&qfields::vr_skewer_gripl,
			        bi::skewerhold (g_,
			                        v10,
			                        (E (p)->handrot * float (h != qk::cVR_OffHand)) +
			                            (E (p)->offhandrot * float (h == qk::cVR_OffHand)),
			                        0.0f));
			g_.set (&qfields::vr_skewer_gript,
			        bi::skewerhold (g_,
			                        glm::vec3 (0.0f, 0.0f, 0.0f),
			                        (E (p)->handrot * float (h != qk::cVR_OffHand)) +
			                            (E (p)->offhandrot * float (h == qk::cVR_OffHand)),
			                        1.0f));
			if (E (g_)->vr_skewer_cut != 0.0f)
			{
				qc::VR_Skewer_Basis (g_);
				QSETV (OFS_RETURN,
				       qc::VR_Skewer_ToBasis (((E (p)->handpos * float (h != qk::cVR_OffHand)) +
				                               (E (p)->offhandpos * float (h == qk::cVR_OffHand))) -
				                              G->vr_skewer_o));
				g_.set (&qfields::vr_skewer_gripv, QV (OFS_RETURN));
			}
			qc::VRMeleeHapticByHand (game::self (), h);
			bi::dprint (bi::sprintf (qstr::skewer_s_held_by_hand_g, E (g_)->classname.bits (), h));
		}
		return 0.0f;
	}
	len = qc::VR_Skewer_Line (g_);
	if (!len ||
	    !(((!(!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_MAINHAND_GRABBING))) * (h != qk::cVR_OffHand)) +
	      ((!(!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_OFFHAND_GRABBING))) * (h == qk::cVR_OffHand))) ||
	    !qc::VR_Hand_Free (Ent (p), h, 0.0f) || qc::VR_Carry_IsHolding (Ent (p), h))
	{
		qc::VR_Skewer_GripEnd (g_);
		return 0.0f;
	}
	d = ((E (p)->handpos * float (h != qk::cVR_OffHand)) + (E (p)->offhandpos * float (h == qk::cVR_OffHand))) -
	    G->vr_skewer_tip;
	along = 0.0f - qdot (d, G->vr_skewer_way);
	glm::vec3 across = d + (G->vr_skewer_way * along);
	glm::vec3 v28 = (E (p)->handvel * float (h != qk::cVR_OffHand)) + (E (p)->offhandvel * float (h == qk::cVR_OffHand));
	if (E (g_)->vr_skewer_w != G->world)
	{
		glm::vec3 v27 = E (E (g_)->vr_skewer_w)->velocity;
		ternary_77520 = v27 * (1.0f / qc::VRMetersToUnits ());
	}
	else
	{
		float t9 = E (g_)->vr_skewer_hand;
		ternary_77520 = (E (p)->handvel * float (t9 != 0.0f)) + (E (p)->offhandvel * float (t9 == 0.0f));
	}
	glm::vec3 rel = v28 - ternary_77520;
	if (E (g_)->vr_skewer_cut != 0.0f)
	{
		qc::VR_Skewer_Basis (g_);
		glm::vec3 v33 = (E (p)->handpos * float (h != qk::cVR_OffHand)) +
		                (E (p)->offhandpos * float (h == qk::cVR_OffHand));
		QSETV (OFS_RETURN, qc::VR_Skewer_FromBasis (E (g_)->vr_skewer_gripv));
		across = v33 - (G->vr_skewer_o + QV (OFS_RETURN));
		if (qbi::vlen (across) > 1.0f)
		{
			ternary_77525 = qdot (rel, qbi::normalize (across));
		}
		else
		{
			ternary_77525 = qbi::vlen (rel);
		}
		yank = ternary_77525;
		t11 = qbi::vlen (across);
		stretch = t11 * (100.0f / qc::VRMetersToUnits ());
	}
	else
	{
		rel = rel - (G->vr_skewer_way * qdot (rel, G->vr_skewer_way));
		if (qbi::vlen (across) > 1.0f)
		{
			ternary_77526 = qdot (rel, qbi::normalize (across));
		}
		else
		{
			ternary_77526 = qbi::vlen (rel);
		}
		yank = ternary_77526;
		t11 = qbi::vlen (across) - E (g_)->vr_skewer_gripoff;
		stretch = t11 * (100.0f / qc::VRMetersToUnits ());
	}
	float tugSpeed = qbi::cvar_hget (G->cvarh_vr_embed_skewer_tug_speed);
	float tugStretch = qbi::cvar_hget (G->cvarh_vr_embed_skewer_tug_stretch);
	if (((tugSpeed > 0.0f) && (yank >= tugSpeed) && (stretch >= qbi::max_ (qk::VR_SKEWER_YANK_FROM, tugStretch * 0.5f))) ||
	    ((tugStretch > 0.0f) && (stretch >= tugStretch)))
	{
		bi::dprint (bi::sprintf (qstr::skewer_s_tugged_off_1f_m, E (g_)->classname.bits (), yank, stretch));
		qc::VR_Skewer_Take (g_, Ent (p), h);
		return 1.0f;
	}
	if (E (g_)->vr_skewer_cut != 0.0f)
	{
		return 0.0f;
	}
	float t12 = len * qk::VR_SKEWER_HILT;
	float want = qbi::min_ (along + E (g_)->vr_skewer_gripat, t12);
	float now = qc::VR_Skewer_Back (g_, len);
	float gap = qbi::cvar_hget (G->cvarh_vr_embed_skewer_gap);
	int e = bi::findflags (G->world, fld::vr_gib, 1.0f).ofs ();
	while (frame.turn () && e)
	{
		t11 = e != g_.ofs ();
		if (QI (t11))
		{
			t12 = E (e)->vr_skewer_p.ofs () == p;
		}
		t11 = t11 && t12;
		if (QI (t11))
		{
			t12 = E (e)->vr_skewer_inst == E (g_)->vr_skewer_inst;
		}
		t11 = t11 && t12;
		if (QI (t11))
		{
			t12 = !E (e)->vr_skewer_cut;
		}
		if (t11 && t12)
		{
			float place = qc::VR_Skewer_Back (Ent (e), len);
			t11 = place < now;
			if (QI (t11))
			{
				t12 = want < (place + gap);
			}
			if (t11 && t12)
			{
				want = qbi::min_ (now, place + gap);
			}
			else
			{
				t11 = place >= now;
				if (QI (t11))
				{
					t12 = want > (place - gap);
				}
				if (t11 && t12)
				{
					want = qbi::max_ (now, place - gap);
				}
			}
		}
		e = bi::findflags (Ent (e), fld::vr_gib, 1.0f).ofs ();
	}
	g_.set (&qfields::vr_skewer_shift, want - qc::VR_Skewer_Place0 (g_));
	float slid = want - now;
	if (qbi::fabs (slid) > 0.00999999978f)
	{
		qc::VR_Embed_SlideFlesh (g_, slid, 0.00999999978f * qc::VRMetersToUnits ());
		if (G->time >= E (g_)->vr_hold_buzz)
		{
			g_.set (&qfields::vr_hold_buzz, G->time + 0.0599999987f);
			// (by its speed along)
			t11 = qbi::fabs (slid);
			t11 = t11 / qbi::max_ (0.00100000005f, G->frametime);
			float buzz = qbi::min_ (0.600000024f, 0.200000003f + ((t11 / qc::VRMetersToUnits ()) * 0.300000012f));
			qc::VR_Embed_Haptic (Ent (p), h, 0.0500000007f, 45.0f, buzz);
			qc::VR_Embed_Haptic (Ent (p), E (g_)->vr_skewer_hand, 0.0500000007f, 45.0f, buzz * 0.600000024f);
		}
	}
	t11 = 0.0f - qc::VR_Skewer_Radius (g_);
	if (want <= t11)
	{
		bi::dprint (bi::sprintf (qstr::skewer_s_slid_off_the_tip, E (g_)->classname.bits ()));
		qc::VR_Skewer_Take (g_, Ent (p), h);
		return 1.0f;
	}
	if (E (g_)->vr_skewer_w != G->world)
	{
		qc::VR_Skewer_SetAt (g_, len);
	}
	return 0.0f;
}

// vr_skewer.qc:565
float VR_Skewer_ThrownBounce (Ent g_, Ent w, glm::vec3 xLastV, glm::vec3 xV, float xReach)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Skewer_ThrownBounce);
	float lastLen = qbi::vlen (xLastV);
	if (lastLen < 0.00999999978f || qc::VR_AxeStick_IsStuck (w) ||
	    (qdot (xV, xLastV * (1.0f / lastLen)) > (0.5f * lastLen)))
	{
		return 0.0f;
	}
	glm::vec3 way = xLastV * (1.0f / lastLen);
	glm::vec3 tip = qc::weaponmuzzle (w);
	float far_ = xReach + lastLen;
	float i = 0.0f;
	while (frame.turn () && (i < 3.0f))
	{
		glm::vec3 at = E (w)->origin + ((tip - E (w)->origin) * (i * 0.5f));
		bi::traceline (at, at + (way * far_), qk::MOVE_HITMODEL_MELEE, w);
		if (G->trace_fraction < 1.0f && G->trace_ent != E (g_)->vr_skewer_p && (G->trace_ent != g_) &&
		    ((E (G->trace_ent)->carry_player != E (g_)->vr_skewer_p) || (G->trace_ent == G->world)))
		{
			bi::dprint (bi::sprintf (qstr::skewer_the_thrown_s_a_gib,
			                         E (w)->netname.bits (),
			                         G->trace_ent == G->world ? qstr::the_level.id () : E (G->trace_ent)->classname.id ()));
			return 1.0f;
		}
		i = i + 1.0f;
	}
	return 0.0f;
}

// vr_skewer.qc:592
float VR_Skewer_Impact (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Skewer_Impact);
	int w = E (g_)->vr_skewer_w.ofs ();
	int p = E (g_)->vr_skewer_p.ofs ();
	float dt = G->time - E (g_)->vr_skewer_lastt;
	glm::vec3 v = E (g_)->vr_skewer_c - E (g_)->vr_skewer_lastc;
	glm::vec3 lastv = E (g_)->vr_skewer_lastv;
	float lastsp = E (g_)->vr_skewer_lastsp;
	float first = ((!E (g_)->vr_skewer_lastt) || (dt <= 0.0f)) ||
	              qc::VR_Blade_Jumped (E (g_)->vr_skewer_lastc, E (g_)->vr_skewer_c);
	glm::vec3 from = E (g_)->vr_skewer_lastc;
	g_.set (&qfields::vr_skewer_lastt, G->time);
	g_.set (&qfields::vr_skewer_lastc, E (g_)->vr_skewer_c);
	if (first != 0.0f)
	{
		g_.set (&qfields::vr_skewer_lastsp, 0.0f);
		g_.set (&qfields::vr_skewer_lastv, glm::vec3 (0.0f, 0.0f, 0.0f));
		return 0.0f;
	}
	glm::vec3 own = w != G->world.ofs () ? v : v - (E (p)->velocity * dt);
	float t0 = qbi::vlen (own) * (1.0f / dt);
	float t1 = 1.0f / qc::VRMetersToUnits ();
	float sp = t0 * t1;
	glm::vec3 across = own;
	across.z = 0.0f;
	t0 = w != G->world.ofs ();
	if (QI (t0))
	{
		t1 = qbi::vlen (across) * (1.0f / dt);
		t1 = t1 * (1.0f / qc::VRMetersToUnits ());
		t1 = t1 >= (0.5f * qbi::cvar_hget (G->cvarh_vr_embed_skewer_throw_burst));
	}
	if (t0 && t1)
	{
		g_.set (&qfields::vr_skewer_gentle, 0.0f);
	}
	float snap = (w == G->world.ofs ()) && (sp > qk::VR_SKEWER_SNAP);
	if (snap != 0.0f)
	{
		sp = 0.0f;
	}
	// (a snap: no speed read, for VR_Skewer_Fling neither a fast move nor a stop)
	g_.set (&qfields::vr_skewer_lastsp, snap != 0.0f ? -1.0f : sp);
	g_.set (&qfields::vr_skewer_lastv, v);
	if (E (g_)->vr_skewer_cut && (G->time < (E (g_)->vr_skewer_cutt + qk::VR_SKEWER_CUT_SETTLE)))
	{
		// (the swing that cut it, still going on through the body it came from)
		return 0.0f;
	}
	if (w == G->world.ofs () && !qc::VR_HandMotionTracked (Ent (p), E (g_)->vr_skewer_hand))
	{
		return 0.0f;
	}
	if ((qbi::max_ (sp, lastsp) < qbi::cvar_hget (w != G->world.ofs () ? G->cvarh_vr_embed_skewer_throw_burst
	                                                                   : G->cvarh_vr_embed_skewer_swing_burst)) ||
	    ((w != G->world.ofs ()) && E (g_)->vr_skewer_gentle))
	{
		return 0.0f;
	}
	int ignore = w != G->world.ofs () ? w : p;
	if (w == G->world.ofs ())
	{
		qc::VR_Skewer_Line (g_);
		if (qdot (qbi::normalize (own), G->vr_skewer_way) >= qk::VR_SKEWER_THRUST)
		{
			return 0.0f;
		}
	}
	float reach = qc::VR_Skewer_Radius (g_) + 2.0f;
	glm::vec3 dir = v;
	if (sp < lastsp)
	{
		dir = lastv;
	}
	float hit = 0.0f;
	float vLen = qbi::vlen (v);
	if (vLen > 0.00999999978f)
	{
		glm::vec3 ahead = qbi::normalize (v) * reach;
		bi::traceline (from, E (g_)->vr_skewer_c + ahead, qk::MOVE_HITMODEL_MELEE, Ent (ignore));
		hit = (G->trace_fraction < 1.0f) && (G->trace_ent.ofs () != p) &&
		      ((E (G->trace_ent)->carry_player.ofs () != p) || (G->trace_ent == G->world));
	}
	if (!hit && (qbi::vlen (lastv) > 0.00999999978f))
	{
		glm::vec3 ahead2 = qbi::normalize (lastv) * reach;
		bi::traceline (E (g_)->vr_skewer_c, E (g_)->vr_skewer_c + ahead2, qk::MOVE_HITMODEL_MELEE, Ent (ignore));
		hit = ((G->trace_fraction < 1.0f) && (G->trace_ent.ofs () != p)) &&
		      ((E (G->trace_ent)->carry_player.ofs () != p) || (G->trace_ent == G->world));
	}
	if ((!hit) && (w != G->world.ofs ()))
	{
		hit = qc::VR_Skewer_ThrownBounce (g_, Ent (w), lastv, v, reach);
	}
	if (!QI (hit))
	{
		return 0.0f;
	}
	bi::dprint (bi::sprintf (qstr::skewer_s_bursts_on_what_it, E (g_)->classname.bits (), qbi::max_ (sp, lastsp)));
	if (w == G->world.ofs ())
	{
		qc::VRMeleeHapticByHand (game::self (), E (g_)->vr_skewer_hand);
	}
	qc::VR_Gib_Burst (g_, qbi::normalize (dir));
	return 1.0f;
}

// vr_skewer.qc:687
void VR_Skewer_Tally (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Skewer_Tally);
	int p = E (g_)->vr_skewer_p.ofs ();
	float m = qc::VR_Skewer_Mass (g_);
	float t0 = E (g_)->vr_skewer_hand;
	t0 = qbi::vlen (
	    E (g_)->vr_skewer_c - ((E (p)->handpos * float (t0 != 0.0f)) + (E (p)->offhandpos * float (t0 == 0.0f))));
	float d = t0 * (1.0f / qc::VRMetersToUnits ());
	glm::vec3 add = ((glm::vec3 (1.0f, 0.0f, 0.0f) * m) + (glm::vec3 (0.0f, 1.0f, 0.0f) * (m * d))) +
	                (glm::vec3 (0.0f, 0.0f, 1.0f) * ((m * d) * d));
	if (E (g_)->vr_skewer_hand == qk::cVR_MainHand)
	{
		Ent (p).set (&qfields::vr_skewer_sum_main, E (p)->vr_skewer_sum_main + add);
		return;
	}
	Ent (p).set (&qfields::vr_skewer_sum_off, E (p)->vr_skewer_sum_off + add);
}

// vr_skewer.qc:711
float VR_Skewer_Fling (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Skewer_Fling);
	float t1 = F (83708); // (read before written on a path: the VM's slot)
	float fling, sp, t0;
	int p;
	glm::vec3 ternary, v, v0;
	fling = qbi::cvar_hget (G->cvarh_vr_embed_cuton_fling);
	sp = E (g_)->vr_skewer_lastsp;
	t0 = fling <= 0.0f;
	if (!QI (t0))
	{
		t1 = G->time < (E (g_)->vr_skewer_cutt + qk::VR_SKEWER_CUT_SETTLE);
	}
	if (t0 || t1)
	{
		g_.set (&qfields::vr_skewer_peak, 0.0f);
		return 0.0f;
	}
	if (sp < 0.0f)
	{
		return 0.0f;
	}
	t0 = qc::VR_HandMotionTracked (E (g_)->vr_skewer_p, E (g_)->vr_skewer_hand);
	if (!QI (t0))
	{
		if ((G->time - E (g_)->vr_skewer_peakt) > qk::VR_SKEWER_FLING_WINDOW)
		{
			// (the hand's own move long past: none)
			g_.set (&qfields::vr_skewer_peak, 0.0f);
			return 0.0f;
		}
		if (!(sp >= E (g_)->vr_skewer_peak))
			goto s257628;
		// (the look turning on: no stop, and no fast move of the hand's)
		return 0.0f;
	}
	t0 = sp >= E (g_)->vr_skewer_peak;
	if (!QI (t0))
	{
		t1 = (G->time - E (g_)->vr_skewer_peakt) > qk::VR_SKEWER_FLING_WINDOW;
	}
	if (t0 || t1)
	{
		g_.set (&qfields::vr_skewer_peak, sp);
		t0 = qbi::vlen (E (g_)->vr_skewer_lastv) > 0.00100000005f;
		if (QI (t0))
		{
			v0 = qbi::normalize (E (g_)->vr_skewer_lastv) * sp;
			ternary = v0 * qc::VRMetersToUnits ();
		}
		else
		{
			ternary = glm::vec3 (0.0f, 0.0f, 0.0f);
		}
		g_.set (&qfields::vr_skewer_peakv, ternary);
		g_.set (&qfields::vr_skewer_peakt, G->time);
		return 0.0f;
	}
s257628:
	if (E (g_)->vr_skewer_peak < fling || sp > (E (g_)->vr_skewer_peak * 0.5f))
	{
		return 0.0f;
	}
	p = E (g_)->vr_skewer_p.ofs ();
	v = E (g_)->vr_skewer_peakv + E (p)->velocity;
	bi::dprint (bi::sprintf (qstr::skewer_s_flung_off_the_edge, E (g_)->classname.bits (), E (g_)->vr_skewer_peak, sp));
	qc::VR_Skewer_Off (g_);
	g_.set (&qfields::velocity, v);
	return 1.0f;
}

// vr_skewer.qc:756
void VR_Skewer_Think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Skewer_Think);
	int t1 = I (77501); // (read before written on a path: the VM's slot)
	int g_ = G->self.ofs ();
	Ent (g_).set (&qfields::nextthink, G->time);
	// (a fade on its other think)
	qc::VR_Carry_KeepAlive (Ent (g_));
	if (!QI (qc::VR_Skewer_Find (Ent (g_))))
	{
		qc::VR_Skewer_Off (Ent (g_));
		return;
	}
	if (qc::VR_Skewer_Grip (Ent (g_)) != 0.0f)
	{
		return;
	}
	if (!QI (qc::VR_Skewer_Place (Ent (g_))))
	{
		qc::VR_Skewer_Off (Ent (g_));
		return;
	}
	int t0 = QI (!qc::VR_Skewer_Impact (Ent (g_)));
	if (t0)
	{
		t1 = QI (E (g_)->vr_skewer_w == G->world);
	}
	t0 = QI (QF (t0) && QF (t1));
	if (t0)
	{
		t1 = QI (E (g_)->vr_skewer_cut);
		if (QF (t1) != 0.0f)
		{
			F (OFS_RETURN) = qc::VR_Skewer_Fling (Ent (g_));
		}
		t1 = QI (!(QF (t1) && F (OFS_RETURN)));
	}
	if (QF (t0) && QF (t1))
	{
		qc::VR_Skewer_Tally (Ent (g_));
	}
}

// vr_skewer.qc:782
float VR_Skewer_FreeSlot (Ent p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Skewer_FreeSlot);
	int t1 = I (83708); // (read before written on a path: the VM's slot)
	float most = qc::VR_Skewer_Most (p, xHand);
	float taken = 0.0f;
	int e = bi::findflags (G->world, fld::vr_gib, 1.0f).ofs ();
	while (frame.turn () && e)
	{
		int t0 = QI (E (e)->vr_skewer_p == p);
		if (t0)
		{
			t1 = QI (E (e)->vr_skewer_w == G->world);
		}
		t0 = QI (QF (t0) && QF (t1));
		if (t0)
		{
			t1 = QI (E (e)->vr_skewer_hand == xHand);
		}
		t0 = QI (QF (t0) && QF (t1));
		if (t0)
		{
			t1 = QI (!E (e)->vr_skewer_cut);
		}
		if (QF (t0) && QF (t1))
		{
			taken = (float)((int)taken | (int)qc::VR_Skewer_Bit (E (e)->vr_skewer_slot));
		}
		e = bi::findflags (Ent (e), fld::vr_gib, 1.0f).ofs ();
	}
	float s = 0.0f;
	while (frame.turn () && (s < most))
	{
		if (!((float)((int)taken & (int)qc::VR_Skewer_Bit (s))))
		{
			return s;
		}
		s = s + 1.0f;
	}
	return -1.0f;
}

// vr_skewer.qc:804
float VR_Skewer_Thrust (Ent p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Skewer_Thrust);
	if (!qbi::cvar_hget (G->cvarh_vr_embed) || !qbi::cvar_hget (G->cvarh_vr_embed_skewer_most) ||
	    !qc::VR_Skewer_HasBlade (p, xHand) || !qc::VR_Melee_Line (p, xHand, qc::VR_Melee_Thing (p, xHand)))
	{
		return 0.0f;
	}
	glm::vec3 v3 = qbi::normalize (
	    (E (p)->handvel * float (xHand != qk::cVR_OffHand)) + (E (p)->offhandvel * float (xHand == qk::cVR_OffHand)));
	float t1 = qdot (v3, qbi::normalize (G->vr_mline_far - G->vr_mline_grip));
	return t1 >= qk::VR_SKEWER_THRUST;
}

// vr_skewer.qc:816
float VR_Skewer_Through (Ent b, Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Skewer_Through);
	glm::vec3 v0 = E (b)->mh_far;
	glm::vec3 v1 = qbi::normalize (E (b)->mh_far - E (b)->mh_grip) * 2.0f;
	glm::vec3 far_ = v0 + v1;
	float thick = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_embed_skewer_thick));
	float t = bi::hitmodel_any (g_, E (b)->mh_grip, far_, thick);
	if (t == -2.0f)
	{
		glm::vec3 pad = glm::vec3 (1.0f, 1.0f, 1.0f) * thick;
		v0 = (E (g_)->origin + E (g_)->mins) - pad;
		t = qc::VR_SegmentBox (E (b)->mh_grip, far_, v0, (E (g_)->origin + E (g_)->maxs) + pad);
	}
	return t >= 0.0f;
}

// vr_skewer.qc:830
float VR_Skewer_Can (Ent p, float xHand, Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Skewer_Can);
	float t0 = qbi::cvar_hget (G->cvarh_vr_embed) && (qbi::cvar_hget (G->cvarh_vr_embed_skewer_most) > 0.0f);
	float t1 = E (p)->ishuman;
	return t0 && t1 && !E (g_)->vr_sgib && (E (g_)->carry_player == G->world) && (E (g_)->vr_skewer_p == G->world) &&
	       qc::VR_Skewer_HasBlade (p, xHand);
}

// vr_skewer.qc:838
float VR_Skewer_GoesBy (Ent self, float xHand, Ent b)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Skewer_GoesBy);
	float t1 = F (83709); // (read before written on a path: the VM's slot)
	int g_ = E (b)->mh_c_ent.ofs ();
	float t0 = !E (g_)->vr_gib;
	if (!QI (t0))
	{
		t1 = !qc::VR_Skewer_Can (self, xHand, Ent (g_));
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		int t90 = qc::VR_Embed_StabWhy (b, E (b)->mh_c_pos, E (b)->mh_c_dir, E (b)->mh_speed, 0.0f, E (b)->mh_kind).id ();
		t1 = QCPP_SNE (t90, G->string_null);
	}
	if (t0 || t1 || qc::VR_Skewer_Through (b, Ent (g_)))
	{
		return 0.0f;
	}
	if (qbi::cvar_hget (G->cvarh_vr_debug_embed) != 0.0f)
	{
		bi::embedsay (bi::sprintf (qstr::s_not_skewered_the_blade_s, E (g_)->classname.bits ()));
	}
	return 1.0f;
}

// vr_skewer.qc:855
float VR_Skewer_SweepPasses (Ent self, float xHand, Ent b, Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Skewer_SweepPasses);
	float t0 = E (e)->vr_gib;
	if (t0 != 0.0f)
	{
		F (OFS_RETURN) = qc::VR_Skewer_Can (self, xHand, e);
	}
	return (t0 && F (OFS_RETURN)) && qc::VR_Skewer_Thrust (self, xHand) && !qc::VR_Skewer_Through (b, e);
}

// vr_skewer.qc:864
float VR_Skewer_AirTarget (Ent self, float xHand, Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Skewer_AirTarget);
	return (E (e)->vr_gib && (E (e)->owner == self) && (E (e)->carry_player == G->world)) &&
	       E (e)->solid == qk::SOLID_NOT_BUT_TOUCHABLE && E (e)->takedamage && qc::VR_Skewer_Can (self, xHand, e) &&
	       qc::VR_Skewer_Thrust (self, xHand);
}

// vr_skewer.qc:871
float VR_Skewer_Blow (Ent self, float xHand, Ent b, Ent g_, glm::vec3 xAt, glm::vec3 xDir, float xSpeed, float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Skewer_Blow);
	float t1;
	int ternary_77513, ternary_77514;
	if (!QI (qc::VR_Skewer_Can (self, xHand, g_)))
	{
		return 0.0f;
	}
	int why = qc::VR_Embed_StabWhy (b, xAt, xDir, xSpeed, 0.0f, xKind).id ();
	float slot = QCPP_SEQ (why, G->string_null) ? qc::VR_Skewer_FreeSlot (self, xHand) : -1.0f;
	if (qbi::cvar_hget (G->cvarh_vr_debug_embed) != 0.0f)
	{
		if (QI (QCPP_SNE (why, G->string_null)))
		{
			t1 = bi::sprintf (qstr::s_not_skewered_s, E (g_)->classname.bits (), why).bits ();
			ternary_77513 = QI (t1);
		}
		else
		{
			if (slot < 0.0f)
			{
				t1 = bi::sprintf (qstr::s_not_skewered_the_blade_is, E (g_)->classname.bits ()).bits ();
				ternary_77514 = QI (t1);
			}
			else
			{
				ternary_77514 = bi::sprintf (qstr::s_skewered_1f_m_s, E (g_)->classname.bits (), xSpeed).id ();
			}
			ternary_77513 = ternary_77514;
		}
		bi::embedsay (Str (ternary_77513));
	}
	if (slot < 0.0f)
	{
		return 0.0f;
	}
	qc::VR_Head_StopFlies (g_);
	// (limbsys: a jointed limb is on the blade by the part it went through, the rest hanging from it)
	qvr::box3d::limbGrip (PROG_TO_EDICT (g_.ofs ()), xAt);
	g_.set (&qfields::vr_skewer_cut, 0.0f);
	g_.set (&qfields::vr_skewer_p, self);
	// (the shots' list: VR_Gib_TraceHeld)
	qc::VR_Skewer_Link (g_);
	g_.set (&qfields::vr_skewer_hand, xHand);
	g_.set (&qfields::vr_skewer_slot, slot);
	g_.set (&qfields::vr_skewer_shift, 0.0f);
	g_.set (&qfields::vr_skewer_grip, 0.0f);
	g_.set (&qfields::vr_skewer_lastt, 0.0f);
	g_.set (&qfields::vr_skewer_inst, qc::VRGetEntWeaponInst (self, xHand));
	g_.set (&qfields::vr_skewer_w, G->world);
	g_.set (&qfields::vr_skewer_mass, qc::VR_Skewer_Mass (g_));
	g_.set (&qfields::vr_skewer_think, E (g_)->think);
	g_.set (&qfields::vr_skewer_next, E (g_)->nextthink > G->time ? E (g_)->nextthink - G->time : 0.0f);
	g_.set (&qfields::think, game::Fn (fnum::VR_Skewer_Think));
	g_.set (&qfields::nextthink, G->time);
	g_.set (&qfields::movetype, qk::MOVETYPE_NONE);
	g_.set (&qfields::solid, qk::SOLID_NOT);
	g_.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	g_.set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	g_.set (&qfields::vr_spin, glm::vec3 (0.0f, 0.0f, 0.0f));
	g_.set (&qfields::vr_gib_flight, 0.0f);
	// (skewered in the air: its throw is over, VR_Skewer_AirTarget)
	g_.set (&qfields::owner, G->world);
	g_.set (&qfields::carry_thrown, 0.0f);
	g_.set (&qfields::vr_throw_self, 0.0f);
	// g.flags = g.flags - (g.flags & (FL_FORCEGRABBABLE | FL_ONGROUND));
	g_.set (&qfields::flags, E (g_)->flags - (float)((int)E (g_)->flags & (int)33280.0f));
	glm::vec3 a = E (g_)->angles;
	a.x = 0.0f - a.x;
	bi::makevectors (a);
	glm::vec3 f = G->v_forward;
	glm::vec3 u = G->v_up;
	qc::VR_Skewer_Basis (g_);
	g_.set (&qfields::vr_skewer_fw, qc::VR_Skewer_ToBasis (f));
	g_.set (&qfields::vr_skewer_up, qc::VR_Skewer_ToBasis (u));
	qc::VR_Skewer_Place (g_);
	qc::VRSetMeleeHitSoundPlayed (self, xHand, 1.0f);
	qc::VRMeleeHapticByHand (self, xHand);
	qc::VR_Gib_Squish (g_, 0.800000012f);
	return 1.0f;
}

// vr_skewer.qc:932
void VR_Skewer_SwingHit (Ent self, float xHand, Ent b)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Skewer_SwingHit);
	float ternary;
	int t0 = QI (E (E (b)->mh_c_ent)->vr_gib);
	float t1 = (QF (t0) != 0.0f) || (E (b)->mh_kind == qk::VR_MKIND_STAB);
	t0 = QI (QF (t0) || t1);
	if (!t0)
	{
		t1 = qveq (E (b)->mh_c_pos, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	t0 = QI (QF (t0) || t1);
	if (!t0)
	{
		t1 = E (b)->mh_speed;
		t1 = t1 < qbi::cvar_hget (G->cvarh_vr_embed_skewer_swing_burst);
	}
	if (QF (t0) || t1)
	{
		return;
	}
	glm::vec3 line = E (b)->mh_far - E (b)->mh_grip;
	// (from the tip)
	float at = qdot (E (b)->mh_far - E (b)->mh_c_pos, qbi::normalize (line));
	float reach = qbi::cvar_hget (G->cvarh_vr_embed_skewer_swing_reach);
	int e = bi::findflags (G->world, fld::vr_gib, 1.0f).ofs ();
	while (frame.turn () && e)
	{
		t0 = QI (E (e)->vr_skewer_p == self);
		if (t0)
		{
			t1 = E (e)->vr_skewer_w == G->world;
		}
		t0 = QI (QF (t0) && t1);
		if (t0)
		{
			t1 = E (e)->vr_skewer_hand == xHand;
		}
		t0 = QI (QF (t0) && t1);
		if (t0)
		{
			t1 = !(E (e)->vr_skewer_cut && (G->time < (E (e)->vr_skewer_cutt + qk::VR_SKEWER_CUT_SETTLE)));
		}
		t0 = QI (QF (t0) && t1);
		if (t0)
		{
			if (E (e)->vr_skewer_cut != 0.0f)
			{
				ternary = qdot (E (b)->mh_far - E (e)->vr_skewer_c, qbi::normalize (line));
			}
			else
			{
				ternary = qc::VR_Skewer_Back (Ent (e), qbi::vlen (line));
			}
			t1 = qbi::fabs (at - ternary);
			float t2 = qc::VR_Skewer_Radius (Ent (e)) + reach;
			t1 = t1 <= t2;
		}
		if (QF (t0) && t1)
		{
			bi::dprint (bi::sprintf (qstr::skewer_s_bursts_the_swing_s, E (e)->classname.bits (), E (b)->mh_speed));
			qc::VR_Gib_Burst (Ent (e), E (b)->mh_c_dir);
		}
		e = bi::findflags (Ent (e), fld::vr_gib, 1.0f).ofs ();
	}
}

// vr_skewer.qc:958
float VR_Skewer_CutOn (Ent g_, Ent c, Ent by, float xHow, glm::vec3 xCut)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Skewer_CutOn);
	float t0 = g_ == G->world || !E (g_)->vr_gib;
	float t9 = xHow != qk::QVR_DECAP_SWING;
	t0 = t0 || t9;
	if (!QI (t0))
	{
		t9 = !(float)((int)E (by)->flags & (int)qk::FL_CLIENT);
	}
	t0 = t0 || t9;
	if (!QI (t0))
	{
		t9 = !E (by)->ishuman;
	}
	t0 = t0 || t9;
	if (!QI (t0))
	{
		t9 = E (by)->health <= 0.0f;
	}
	t0 = t0 || t9;
	if (!QI (t0))
	{
		t9 = !qbi::cvar_hget (G->cvarh_vr_embed);
	}
	t0 = t0 || t9;
	if (!QI (t0))
	{
		t9 = E (g_)->carry_player != G->world;
	}
	t0 = t0 || t9;
	if (!QI (t0))
	{
		t9 = E (g_)->vr_skewer_p != G->world;
	}
	if (t0 || t9)
	{
		return 0.0f;
	}
	float hand = -1.0f;
	float bestD = qk::VR_SKEWER_CUT_REACH;
	glm::vec3 on = glm::vec3 (0.0f, 0.0f, 0.0f);
	float h = 0.0f;
	while (frame.turn () && (h < 2.0f))
	{
		float th = qc::VR_Melee_Thing (by, h);
		t0 = !qc::VR_Skewer_CutBlade (by, h);
		if (!QI (t0))
		{
			t9 = !qc::VR_Melee_Line (by, h, th);
		}
		if (t0 || t9)
		{
			// (the drawn edge's nearest point: its curve, from its Blade Start)
		}
		else
		{
			glm::vec3 at = qc::VR_Blade_EdgePoint (th, xCut);
			float d = qbi::vlen (xCut - at);
			if (d < bestD)
			{
				hand = h;
				bestD = d;
				on = at;
			}
		}
		h = h + 1.0f;
	}
	if (hand < 0.0f)
	{
		bi::dprint (bi::sprintf (qstr::skewer_s_cut_off_not_onto, E (g_)->classname.bits ()));
		return 0.0f;
	}
	float n = 0.0f;
	int e = bi::findflags (G->world, fld::vr_gib, 1.0f).ofs ();
	while (frame.turn () && e)
	{
		if ((E (e)->vr_skewer_p == by) && E (e)->vr_skewer_cut && (E (e)->vr_skewer_hand == hand))
		{
			n = n + 1.0f;
		}
		e = bi::findflags (Ent (e), fld::vr_gib, 1.0f).ofs ();
	}
	if (n >= qc::VR_Skewer_Most (by, hand))
	{
		bi::dprint (bi::sprintf (qstr::skewer_s_cut_off_not_onto_2, E (g_)->classname.bits (), n));
		return 0.0f;
	}
	qc::VR_Head_StopFlies (g_);
	// (its cut end on the edge)
	bi::setorigin (g_, E (g_)->origin + (on - xCut));
	qvr::box3d::limbGrip (PROG_TO_EDICT (g_.ofs ()), on); // (limbsys: as VR_Skewer_Blow)
	float depthShare = qbi::max_ (0.0f, qbi::min_ (1.0f, qbi::cvar_hget (G->cvarh_vr_embed_cuton_depth)));
	if ((depthShare > 0.0f) && qc::VR_Melee_Line (by, hand, qc::VR_Melee_Thing (by, hand)))
	{
		glm::vec3 lw = qbi::normalize (G->vr_mline_far - G->vr_mline_grip);
		glm::vec3 a0 = E (g_)->angles;
		a0.x = 0.0f - a0.x;
		bi::makevectors (a0);
		glm::vec3 mid0 = qvr::box3d::limbMid (PROG_TO_EDICT (g_.ofs ()));
		glm::vec3 cNow = ((E (g_)->origin + (G->v_forward * mid0.x)) - (G->v_right * mid0.y)) + (G->v_up * mid0.z);
		glm::vec3 sw = (E (by)->handvel * float (hand != qk::cVR_OffHand)) +
		               (E (by)->offhandvel * float (hand == qk::cVR_OffHand));
		sw = sw - (lw * qdot (sw, lw));
		// (m/s: no swing to go by)
		if (qbi::vlen (sw) < 1.0f)
		{
			sw = cNow - on;
			sw = sw - (lw * qdot (sw, lw));
		}
		if (qbi::vlen (sw) > 0.00100000005f)
		{
			glm::vec3 v3 = qbi::normalize (sw);
			glm::vec3 want = on + (v3 * (qc::VR_Skewer_Radius (g_) * (1.0f - depthShare)));
			bi::setorigin (g_, E (g_)->origin + (want - cNow));
		}
	}
	g_.set (&qfields::vr_skewer_cut, 1.0f);
	g_.set (&qfields::vr_skewer_cutt, G->time);
	g_.set (&qfields::vr_skewer_peak, 0.0f);
	g_.set (&qfields::vr_skewer_p, by);
	// (the shots' list: VR_Gib_TraceHeld)
	qc::VR_Skewer_Link (g_);
	g_.set (&qfields::vr_skewer_hand, hand);
	g_.set (&qfields::vr_skewer_slot, 0.0f);
	g_.set (&qfields::vr_skewer_shift, 0.0f);
	g_.set (&qfields::vr_skewer_grip, 0.0f);
	g_.set (&qfields::vr_skewer_lastt, 0.0f);
	g_.set (&qfields::vr_skewer_inst, qc::VRGetEntWeaponInst (by, hand));
	g_.set (&qfields::vr_skewer_w, G->world);
	g_.set (&qfields::vr_skewer_mass, qc::VR_Skewer_Mass (g_));
	g_.set (&qfields::vr_skewer_think, E (g_)->think);
	g_.set (&qfields::vr_skewer_next, E (g_)->nextthink > G->time ? E (g_)->nextthink - G->time : 0.0f);
	g_.set (&qfields::think, game::Fn (fnum::VR_Skewer_Think));
	g_.set (&qfields::nextthink, G->time);
	g_.set (&qfields::movetype, qk::MOVETYPE_NONE);
	g_.set (&qfields::solid, qk::SOLID_NOT);
	g_.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	g_.set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	g_.set (&qfields::vr_spin, glm::vec3 (0.0f, 0.0f, 0.0f));
	g_.set (&qfields::vr_gib_flight, 0.0f);
	// (no wall to stick to: its fling watch ends)
	g_.set (&qfields::vr_gib_flingtill, 0.0f);
	// g.flags = g.flags - (g.flags & (FL_FORCEGRABBABLE | FL_ONGROUND));
	g_.set (&qfields::flags, E (g_)->flags - (float)((int)E (g_)->flags & (int)33280.0f));
	glm::vec3 a = E (g_)->angles;
	a.x = 0.0f - a.x;
	bi::makevectors (a);
	glm::vec3 f = G->v_forward;
	glm::vec3 u = G->v_up;
	glm::vec3 mid = qvr::box3d::limbMid (PROG_TO_EDICT (g_.ofs ())); // (limbsys: a limb by the part on the blade)
	glm::vec3 c0 = ((E (g_)->origin + (G->v_forward * mid.x)) - (G->v_right * mid.y)) + (G->v_up * mid.z);
	qc::VR_Skewer_Basis (g_);
	g_.set (&qfields::vr_skewer_fw, qc::VR_Skewer_ToBasis (f));
	g_.set (&qfields::vr_skewer_up, qc::VR_Skewer_ToBasis (u));
	g_.set (&qfields::vr_skewer_at, qc::VR_Skewer_ToBasis (c0 - G->vr_skewer_o));
	qc::VR_Skewer_Place (g_);
	qc::VRMeleeHapticByHand (game::self (), hand);
	bi::dprint (
	    bi::sprintf (qstr::skewer_s_cut_off_s_onto, E (g_)->classname.bits (), E (c)->classname.bits (), hand, bestD));
	return 1.0f;
}

// vr_skewer.qc:1072
void VR_Skewer_AllOff (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Skewer_AllOff);
	int e = bi::nextent (G->world).ofs ();
	while (frame.turn () && e)
	{
		if (E (e)->vr_skewer_p == p)
		{
			qc::VR_Skewer_Off (Ent (e));
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
