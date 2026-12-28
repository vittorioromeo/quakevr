// vr_armedgrunt_dazzle.cpp -- the game code of QuakeC's vr_armedgrunt_dazzle.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "vr_armedkinds.h"
#include "game_consts.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr.h"
#include "decls/vr_ad.h"
#include "decls/vr_armedgrunt_pose.h"
#include "decls/vr_stealth.h"
#include "decls/vr_util.h"
#include "gview/vr_armedgrunt_dazzle.h"
#include "game_fields.h"
#include "game_ent.h"
#include "../vr/vr_dazzledata.hpp"
#include "../vr/tunables/vr_tunables_agrunt.hpp"
#include "vr/vr_agpose_shared.h"

namespace
{
namespace fld
{
constexpr int classname = 28;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_AG_DazzleEye = 20161;
constexpr int VR_AG_DazzleFrom = 20162;
constexpr int VR_AG_DazzleTick = 20163;
constexpr int VR_AG_DazzleShare = 20164;
constexpr int VR_AG_GunTwoHands = 20165;
constexpr int VR_AG_DazzleAim = 20166;
constexpr int VR_AG_ShieldDual = 20167;
constexpr int VR_AG_ShieldingLeft = 20168;
constexpr int VR_AGP_ShieldAt = 20169;
constexpr int VR_AG_DazzleTweak = 20170;
constexpr int VR_AG_DazzleTurn = 20171;
constexpr int VR_AG_ShieldPole = 20172;
constexpr int VR_AG_ShieldGunTurn = 20173;
constexpr int VR_AGP_Shield = 20174;
constexpr int VR_DazzleStudio_WeaponName = 20175;
constexpr int VR_DazzleStudio_Bayonet = 20176;
constexpr int VR_DazzleStudio_Held = 20177;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm plasma_gun {68118}; // "Plasma Gun"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm shadow_axe {68115}; // "Shadow Axe"
constexpr game::StrImm widowmaker {70372}; // "Widowmaker"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_armedgrunt_dazzle.qc:23
glm::vec3 VR_AG_DazzleEye (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_DazzleEye);
	qc::VR_AM_Row (E (g_)->vr_ag_kind);
	glm::vec3 l = G->vr_am_eye;
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (g_)->angles.y);
	glm::vec3 v0 = E (g_)->origin + (G->v_forward * l.x);
	v0 = v0 - (G->v_right * l.y);
	return v0 + (glm::vec3 (0.0f, 0.0f, 1.0f) * l.z);
}

// vr_armedgrunt_dazzle.qc:34
float VR_AG_DazzleFrom (Ent g_, Ent pl)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_DazzleFrom);
	glm::vec3 b = bi::flashlightbeam (pl, 2.0f);
	if (b.x < 1.0f)
	{
		return 0.0f;
	}
	glm::vec3 lens = bi::flashlightbeam (pl, 0.0f);
	glm::vec3 dir = bi::flashlightbeam (pl, 1.0f);
	glm::vec3 eye = qc::VR_AG_DazzleEye (g_);
	glm::vec3 to = eye - lens;
	float d = qbi::vlen (to);
	float far_ = qbi::min_ (b.y, qbi::cvar_hget (G->cvarh_vr_agrunt_dazzle_range));
	if ((d < 1.0f) || (d >= far_))
	{
		return 0.0f;
	}
	glm::vec3 n = to * (1.0f / d);
	float c = qdot (n, dir);
	if (c <= 0.0f)
	{
		return 0.0f;
	}
	float cone = qbi::max_ (0.5f, qbi::cvar_hget (G->cvarh_vr_agrunt_dazzle_cone));
	float ang = bi::atan2 (qbi::vlen (n - (dir * c)), c) * 57.2957802f;
	float ax = qbi::min_ (1.0f, qbi::max_ (0.0f, (cone - ang) / (cone * 0.600000024f)));
	if (ax <= 0.0f)
	{
		return 0.0f;
	}
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (g_)->angles.y);
	if (qdot (n * -1.0f, G->v_forward) < qk::VR_AG_DAZZLE_FACE_COS)
	{
		// (its back or its side to the lens)
		return 0.0f;
	}
	float near_ = qbi::min_ (far_ - 1.0f, qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_dazzle_near)));
	float dk = d <= near_ ? 1.0f : (far_ - d) / (far_ - near_);
	qc::VR_Stealth_Line (lens, eye, 0.0f, pl);
	if ((G->trace_fraction < 1.0f) && (G->trace_ent != g_))
	{
		return 0.0f;
	}
	float lt = bi::stealthlight (eye);
	float dark = lt < 0.0f ? 0.0f : 1.0f - qbi::min_ (1.0f, lt / 160.0f);
	return (ax * dk) * (1.0f + (qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_dazzle_dark)) * dark));
}

// vr_armedgrunt_dazzle.qc:85
void VR_AG_DazzleTick (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_DazzleTick);
	float dt = G->time - E (g_)->vr_ag_dazzle_at;
	if ((dt <= 0.0f) || G->vr_agp_quiet)
	{
		return;
	}
	g_.set (&qfields::vr_ag_dazzle_at, G->time);
	if (E (g_)->vr_ag_dazzle_hold > 0.0f)
	{
		// (the Dazzle Studio's subject: held, frozen or rising and falling)
		g_.set (&qfields::vr_ag_dazzle, qbi::min_ (1.0f, E (g_)->vr_ag_dazzle_hold));
		g_.set (&qfields::vr_ag_dazzle_lit, 0.0f);
		return;
	}
	dt = qbi::min_ (dt, 0.25f);
	if (!qbi::cvar_hget (G->cvarh_vr_agrunt_dazzle) || (E (g_)->health <= 0.0f))
	{
		g_.set (&qfields::vr_ag_dazzle, 0.0f);
		g_.set (&qfields::vr_ag_dazzle_lit, 0.0f);
		return;
	}
	float lit = 0.0f;
	glm::vec3 keepF = G->v_forward;
	glm::vec3 keepR = G->v_right;
	glm::vec3 keepU = G->v_up;
	int pl = bi::find (G->world, fld::classname, qstr::player).ofs ();
	while (frame.turn () && pl)
	{
		if (E (pl)->health > 0.0f)
		{
			lit = qbi::max_ (lit, qc::VR_AG_DazzleFrom (g_, Ent (pl)));
		}
		pl = bi::find (Ent (pl), fld::classname, qstr::player).ofs ();
	}
	G->v_forward = keepF;
	G->v_right = keepR;
	G->v_up = keepU;
	g_.set (&qfields::vr_ag_dazzle_lit, lit);
	float to = qbi::min_ (1.0f, lit);
	if (E (g_)->vr_ag_dazzle < to)
	{
		g_.set (&qfields::vr_ag_dazzle,
		        qbi::min_ (to,
		                   E (g_)->vr_ag_dazzle +
		                       (dt / qbi::max_ (0.0500000007f, qbi::cvar_hget (G->cvarh_vr_agrunt_dazzle_build)))));
		return;
	}
	g_.set (&qfields::vr_ag_dazzle,
	        qbi::max_ (to,
	                   E (g_)->vr_ag_dazzle -
	                       (dt / qbi::max_ (0.0500000007f, qbi::cvar_hget (G->cvarh_vr_agrunt_dazzle_fade)))));
}

// vr_armedgrunt_dazzle.qc:133
float VR_AG_DazzleShare (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_DazzleShare);
	float thr = qbi::min_ (0.949999988f, qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_dazzle_threshold)));
	float t0 = qc::VR_Smooth ((E (g_)->vr_ag_dazzle - thr) / (1.0f - thr));
	return t0 * qbi::min_ (1.0f, qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_dazzle_pose)));
}

// The dazzle shield only while its body is upright (his words 2026-12-01, item 18: crouching, recovering, "the dazzle pose
// looks completely wrong and makes the humanoid raise the arm way above their head"; archive/ROUND26.md "dazzleup"). The shield's
// hand goes before its standing eyes (VR_AGP_ShieldAt: its row's vr_am_eye), so in a crouch, a fall or getting up it rose
// far over its lowered head. Its head's height in `frame` of its model, a share of standing (dazzledata::headHeightShare:
// the standing frame's vertices about its eyes, 9 of the grunt's units, followed into that frame).
float VR_AG_DazzleHeadShare (Ent g_, float frame)
{
	QCPP_VM ();
	qc::VR_AM_Row (E (g_)->vr_ag_kind);
	const float s = G->vr_am_arm / 15.1999998f;
	return qvr::dazzledata::headHeightShare ((int)E (g_)->modelindex, (int)frame, (int)G->vr_am_f_stand, G->vr_am_eye, 9.0f * s);
}

// The shield's share in its body's pose now: none at or below vr_agrunt_dazzle_upright_lo of its standing head height, all
// of it from vr_agrunt_dazzle_upright_hi up (smoothly between), none knocked down (lying or getting up); 1 with
// vr_agrunt_dazzle_upright 0 (before). VR_AGP_Shield's target times this: its hand eases down and back up (VR_AGP_Ease).
float VR_AG_DazzleUpright (Ent g_)
{
	QCPP_VM ();
	if (qvr::vr_agrunt_dazzle_upright.value == 0.0f)
	{
		return 1.0f;
	}
	if (E (g_)->vr_knockdown != 0.0f)
	{
		return 0.0f;
	}
	const float lo = qvr::vr_agrunt_dazzle_upright_lo.value;
	const float hi = qbi::max_ (lo + 0.01f, qvr::vr_agrunt_dazzle_upright_hi.value);
	return qc::VR_Smooth ((qc::VR_AG_DazzleHeadShare (g_, E (g_)->frame) - lo) / (hi - lo));
}

// vr_armedgrunt_dazzle.qc:141
float VR_AG_GunTwoHands (Ent g_, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_GunTwoHands);
	// if(!p || g.vr_ag_prop2 || VR_AG_Class(p.weapon) == VR_AG_CLASS_MELEE || VR_AG_Class(p.weapon) == VR_AG_CLASS_FISTS)
	int t1 = E (g_)->vr_ag_prop2.ofs ();
	if (QCPP_ENOT (p) || QF (t1) || (qc::VR_AG_Class (E (p)->weapon) == 1.0f) || (qc::VR_AG_Class (E (p)->weapon) == 0.0f))
	{
		return 0.0f;
	}
	if (!QI (qc::VR_AGP_Long (p)))
	{
		return 0.0f;
	}
	float keepSet = G->vr_agh_set;
	float h = qc::VR_AGH_Hands (g_, p);
	G->vr_agh_set = keepSet;
	return h != 1.0f;
}

// vr_armedgrunt_dazzle.qc:159
float VR_AG_DazzleAim (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_DazzleAim);
	if ((E (g_)->vr_ag_dazzle <= 0.0f) && (E (g_)->vr_ag_shieldw <= 0.0f))
	{
		return 1.0f;
	}
	float m = 1.0f + (E (g_)->vr_ag_dazzle * qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_dazzle_spread)));
	if ((E (g_)->vr_ag_shieldw > 0.0f) && qc::VR_AG_GunTwoHands (g_, E (g_)->vr_ag_prop))
	{
		float t0 = qc::VR_Smooth (E (g_)->vr_ag_shieldw);
		m = m + (t0 * ((1.0f / qbi::max_ (0.0500000007f, qbi::cvar_hget (G->cvarh_vr_2h_spread_reduction))) - 1.0f));
	}
	return m;
}

// vr_armedgrunt_dazzle.qc:174
float VR_AG_ShieldDual (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_ShieldDual);
	float t1 = F (87048); // (read before written on a path: the VM's slot)
	// float(entity g) VR_AG_ShieldDual = { return g.vr_ag_prop2 && (cvar_hget(cvarh_vr_agrunt_dazzle_dual) || g.vr_ag_dazzle_hold > 0); };
	int t0 = E (g_)->vr_ag_prop2.ofs ();
	if (t0)
	{
		t1 = qbi::cvar_hget (G->cvarh_vr_agrunt_dazzle_dual) || (E (g_)->vr_ag_dazzle_hold > 0.0f);
	}
	return QF (t0) && t1;
}

// vr_armedgrunt_dazzle.qc:177
float VR_AG_ShieldingLeft (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_ShieldingLeft);
	// float(entity g) VR_AG_ShieldingLeft = { return g.vr_ag_shieldw > 0.5 && VR_AG_ShieldDual(g); };
	return (E (g_)->vr_ag_shieldw > 0.5f) && qc::VR_AG_ShieldDual (g_);
}

// vr_armedgrunt_dazzle.qc:184
glm::vec3 VR_AGP_ShieldAt (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_ShieldAt);
	qc::VR_AM_Row (E (g_)->vr_ag_kind);
	float s = G->vr_am_arm / 15.1999998f;
	glm::vec3 at = G->vr_am_eye;
	at.x = at.x + (s * qbi::cvar_hget (G->cvarh_vr_agrunt_dazzle_face_fwd));
	at.y = at.y + (s * qbi::cvar_hget (G->cvarh_vr_agrunt_dazzle_face_left));
	at.z = at.z + (s * qbi::cvar_hget (G->cvarh_vr_agrunt_dazzle_face_up));
	glm::vec3 off = at - G->vr_am_sh_l;
	float most = qbi::max_ (0.300000012f, qbi::cvar_hget (G->cvarh_vr_agrunt_dazzle_bend)) *
	             ((0.930000007f * G->vr_am_arm) + 2.5f);
	if (qbi::vlen (off) > most)
	{
		at = G->vr_am_sh_l + (qbi::normalize (off) * most);
	}
	return at;
}

// vr_armedgrunt_dazzle.qc:212
glm::vec3 VR_AG_DazzleTweak (Ent g_, float f)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_DazzleTweak);
	float ternary;
	qc::VR_AM_Row (E (g_)->vr_ag_kind);
	if (E (g_)->vr_ag_prop2)
	{
		ternary = 1.0f;
	}
	else
	{
		ternary = 0.0f;
	}
	return bi::dazzletweak (G->vr_am_kind, ternary, f);
}

// vr_armedgrunt_dazzle.qc:219
glm::vec3 VR_AG_DazzleTurn (glm::vec3 v, glm::vec3 turn)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_DazzleTurn);
	if (qveq (turn, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		return v;
	}
	glm::vec3 keepF = G->v_forward;
	glm::vec3 keepR = G->v_right;
	glm::vec3 keepU = G->v_up;
	bi::makevectors (turn);
	glm::vec3 v0 = (G->v_forward * v.x) - (G->v_right * v.y);
	glm::vec3 o = v0 + (G->v_up * v.z);
	G->v_forward = keepF;
	G->v_right = keepR;
	G->v_up = keepU;
	return o;
}

// vr_armedgrunt_dazzle.qc:238
glm::vec3 VR_AG_ShieldPole (Ent g_, glm::vec3 face)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_ShieldPole);
	QSETV (OFS_RETURN, qc::VR_AG_DazzleTweak (g_, qk::VR_AG_DZT_ELBOW));
	glm::vec3 pole = qbi::normalize (qk::VR_AG_SHIELD_POLE + QV (OFS_RETURN));
	glm::vec3 tw = qc::VR_AG_DazzleTweak (g_, qk::VR_AG_DZT_TWIST);
	if (tw.x != 0.0f)
	{
		qc::VR_AM_Row (E (g_)->vr_ag_kind);
		glm::vec3 a = qbi::normalize (face - G->vr_am_sh_l);
		float r = tw.x * 0.0174532905f;
		float c = qbi::cos (r);
		glm::vec3 v0 = pole * c;
		glm::vec3 v1 = qc::VR_Cross (a, pole);
		v1 = v1 * qbi::sin (r);
		v0 = v0 + v1;
		pole = v0 + (a * (qdot (a, pole) * (1.0f - c)));
	}
	return pole;
}

// vr_armedgrunt_dazzle.qc:260
void VR_AG_ShieldGunTurn (Ent g_, float w)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_ShieldGunTurn);
	glm::vec3 turn = qc::VR_AG_DazzleTweak (g_, qk::VR_AG_DZT_GUNTURN) * w;
	if (qveq (turn, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		return;
	}
	glm::vec3 fw = qc::VR_AG_DazzleTurn (qc::VR_AGP_ToLocal (G->vr_agp_fw), turn);
	glm::vec3 up = qc::VR_AG_DazzleTurn (qc::VR_AGP_ToLocal (G->vr_agp_up), turn);
	G->vr_agp_fw = qbi::normalize (qc::VR_AGP_ToWorld (fw));
	G->vr_agp_up = qbi::normalize (qc::VR_AGP_ToWorld (up));
}

// vr_armedgrunt_dazzle.qc:273
void VR_AGP_Shield (Ent g_, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_Shield);
	glm::vec3 v2;
	G->vr_agp_shpole = glm::vec3 (0.0f, 0.0f, 0.0f);
	G->vr_agp_shturn = glm::vec3 (0.0f, 0.0f, 0.0f);
	G->vr_agp_shstretch = 0.0f;
	float target = 0.0f;
	float c = p ? qc::VR_AG_Class (E (p)->weapon) : VR_AG_CLASS_FISTS;
	float keepSet = G->vr_agh_set;
	float dual = qc::VR_AG_ShieldDual (g_);
	if ((QCPP_ENOT (E (g_)->vr_ag_prop2) || dual) && (E (g_)->health > 0.0f) && (E (g_)->vr_ag_took_at <= 0.0f))
	{
		target = qc::VR_AG_DazzleShare (g_);
		if (E (g_)->vr_ag_act && (((c == VR_AG_CLASS_FISTS) || (E (g_)->vr_ag_act == qk::VR_AGP_CAST)) ||
		                          (c == VR_AG_CLASS_MELEE && qc::VR_AGP_TwoHanded (p))))
		{
			target = 0.0f;
		}
		// (only while its body is upright: its hand eased down in a crouch, a fall, getting up; dazzleup)
		if (target > 0.0f)
		{
			target = target * qc::VR_AG_DazzleUpright (g_);
		}
	}
	G->vr_agh_set = keepSet;
	if (!QI (G->vr_agp_quiet))
	{
		g_.set (&qfields::vr_ag_shieldw, qc::VR_AGP_Ease (E (g_)->vr_ag_shieldw, target, 4.0f));
	}
	float w = qc::VR_Smooth (E (g_)->vr_ag_shieldw);
	if (w <= 0.0f || (E (g_)->vr_ag_prop2.bits () && (!dual)))
	{
		return;
	}
	qc::VR_AM_Row (E (g_)->vr_ag_kind);
	qc::VR_AGP_Body (g_);
	glm::vec3 v0 = qc::VR_AGP_ShieldAt (g_);
	glm::vec3 face = v0 + qc::VR_AG_DazzleTweak (g_, qk::VR_AG_DZT_HAND);
	v0 = qc::VR_AG_ShieldPole (g_, face);
	G->vr_agp_shpole = v0 * (w * qbi::min_ (1.0f, qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_dazzle_elbow))));
	glm::vec3 gunOff = qc::VR_AG_DazzleTweak (g_, qk::VR_AG_DZT_GUN) * w;
	glm::vec3 dzst = qc::VR_AG_DazzleTweak (g_, qk::VR_AG_DZT_STRETCH);
	G->vr_agp_shstretch = qbi::min_ (0.5f, qbi::max_ (0.0f, dzst.x)) * w;
	if (E (g_)->vr_ag_prop2.bits () && ((float)((int)G->vr_agp_flags & (int)qk::VR_AGP_LEFTWPN)))
	{
		qc::VR_AM_Row (E (g_)->vr_ag_kind);
		glm::vec3 fromL = (G->vr_am_anchor_at * G->vr_agp_wl) + G->vr_agp_vl;
		glm::vec3 turn = qc::VR_AG_DazzleTweak (g_, qk::VR_AG_DZT_TURN);
		glm::vec3 upFw = qbi::normalize (
		    qc::VR_AGP_ToWorld (qc::VR_AG_DazzleTurn (glm::vec3 (0.150000006f, 0.449999988f, 1.0f), turn)));
		glm::vec3 upUp = qc::VR_AGP_ToWorld (qc::VR_AG_DazzleTurn (glm::vec3 (-1.0f, 0.0f, 0.0f), turn));
		// (its right weapon's hand moved away by the tweak)
		G->vr_agp_v = G->vr_agp_v + gunOff;
		qc::VR_AG_ShieldGunTurn (g_, w);
		upUp = qbi::normalize (upUp - (upFw * qdot (upUp, upFw)));
		G->vr_agp_fwl = qc::VR_AGP_Nlerp (G->vr_agp_fwl, upFw, w);
		G->vr_agp_upl = qc::VR_AGP_Nlerp (G->vr_agp_upl, upUp, w);
		G->vr_agp_wl = 1.0f;
		G->vr_agp_vl = (fromL + ((face - fromL) * w)) - G->vr_am_anchor_at;
		if (!QI (G->vr_agp_quiet))
		{
			v2 = E (g_)->origin;
			g_.set (&qfields::vr_ag_shield_at, v2 + qc::VR_AGP_ToWorld (fromL + ((face - fromL) * w)));
		}
		return;
	}
	if (E (g_)->vr_ag_prop2)
	{
		G->vr_agp_shpole = glm::vec3 (0.0f, 0.0f, 0.0f);
		G->vr_agp_shstretch = 0.0f;
		// (its left weapon not on its own target this frame: a take, a swap)
		return;
	}
	glm::vec3 from = qc::VR_AGP_Hang (1.0f);
	if ((float)((int)G->vr_agp_flags & (int)qk::VR_AGP_LEFT) != 0.0f)
	{
		from = (G->vr_am_anchor_at * G->vr_agp_wl) + G->vr_agp_vl;
	}
	else
	{
		if (qc::VR_AG_GunTwoHands (g_, p) != 0.0f)
		{
			glm::vec3 keepV = G->vr_agp_v;
			glm::vec3 keepFw = G->vr_agp_fw;
			glm::vec3 keepUp = G->vr_agp_up;
			glm::vec3 keepL = G->vr_agp_vl;
			float keepWl = G->vr_agp_wl;
			float keepFl = G->vr_agp_flags;
			float keepAim = E (g_)->vr_ag_aimw;
			glm::vec3 fwL = qc::VR_AGP_ToLocal (keepFw);
			glm::vec3 upL = qc::VR_AGP_ToLocal (keepUp);
			glm::vec3 sec = qvne (E (p)->vr_agp_sec, glm::vec3 (0.0f, 0.0f, 0.0f)) && E (p)->vr_agp_sec.z < 999.0f
			                    ? E (p)->vr_agp_sec
			                    : E (p)->vr_agp_muz * 0.400000006f;
			v2 = (keepV + G->vr_am_anchor_at) + (fwL * sec.x);
			from = (v2 + (qc::VR_Cross (upL, fwL) * sec.y)) + (upL * sec.z);
			G->vr_agp_onehand = 1.0f;
			qc::VR_AGP_ArmsGun (g_, p, G->world);
			G->vr_agp_onehand = 0.0f;
			// (eased once this frame already)
			g_.set (&qfields::vr_ag_aimw, keepAim);
			G->vr_agp_v = keepV + ((G->vr_agp_v - keepV) * w);
			G->vr_agp_fw = qc::VR_AGP_Nlerp (keepFw, G->vr_agp_fw, w);
			G->vr_agp_up = qc::VR_AGP_Nlerp (keepUp, G->vr_agp_up, w);
			G->vr_agp_vl = keepL;
			G->vr_agp_wl = keepWl;
			G->vr_agp_flags = keepFl;
			qc::VR_AGP_Body (g_);
		}
		// (the gun hand moved away by the tweak)
	}
	G->vr_agp_v = G->vr_agp_v + gunOff;
	if (p)
	{
		qc::VR_AG_ShieldGunTurn (g_, w);
	}
	G->vr_agp_shturn = qc::VR_AG_DazzleTweak (g_, qk::VR_AG_DZT_TURNVEC) * w;
	qc::VR_AM_Row (E (g_)->vr_ag_kind);
	// vr_agp_flags =(vr_agp_flags - (vr_agp_flags & (VR_AGP_TWO | VR_AGP_LEFTWPN))) | VR_AGP_LEFT;
	G->vr_agp_flags = (float)((int)(G->vr_agp_flags - (float)((int)G->vr_agp_flags & (int)24.0f)) | (int)qk::VR_AGP_LEFT);
	G->vr_agp_wl = 1.0f;
	G->vr_agp_vl = (from + ((face - from) * w)) - G->vr_am_anchor_at;
	if (!QI (G->vr_agp_quiet))
	{
		// (the tests: where its hand is sent)
		glm::vec3 v8 = E (g_)->origin;
		g_.set (&qfields::vr_ag_shield_at, v8 + qc::VR_AGP_ToWorld (from + ((face - from) * w)));
	}
}

// vr_armedgrunt_dazzle.qc:390
game::Str VR_DazzleStudio_WeaponName (float kind, float code, float with)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DazzleStudio_WeaponName);
	// if(kind < 0 || kind >= VR_AM_ROWS || code <= 0 || !VR_AG_Decode(code) || vr_ag_dec_wid == WID_FIST)
	float t0 = (kind < 0.0f) || (kind >= armed::rows);
	bool t1 = code <= 0.0f;
	t0 = (t0 || t1) || !qc::VR_AG_Decode (code);
	t1 = G->vr_ag_dec_wid == WID_FIST;
	if (t0 || t1)
	{
		return qstr::empty;
	}
	float wid = G->vr_ag_dec_wid;
	float fl = G->vr_ag_dec_flags;
	qc::VR_AM_Row (kind);
	float t91 = qbi::floor (bi::pow (2.0f, qc::VR_AG_Class (wid)));
	if (!QI ((float)((int)G->vr_am_classes & (int)t91)))
	{
		return qstr::empty;
	}
	if (with == 0.0f && !qc::VR_AG_Pairable (wid, fl))
	{
		return qstr::empty;
	}
	if (with > 0.0f && (!qc::VR_AG_Decode (with) || !qc::VR_AG_Pairs (G->vr_ag_dec_wid, G->vr_ag_dec_flags, wid, fl)))
	{
		return qstr::empty;
	}
	if (code == qk::VR_AG_CODE_SHADOWAXE)
	{
		return qstr::shadow_axe;
	}
	if (code == qk::VR_AG_CODE_WIDOWMAKER)
	{
		return qstr::widowmaker;
	}
	if (code == qk::VR_AG_CODE_PLASMAGUN)
	{
		return qstr::plasma_gun;
	}
	return qc::VR_AG_NameOf (wid, fl, G->world);
}

// vr_armedgrunt_dazzle.qc:419
float VR_DazzleStudio_Bayonet (float on)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DazzleStudio_Bayonet);
	int g_ = G->vr_dzs_subject.ofs ();
	int p = g_ ? E (g_)->vr_ag_prop.ofs () : G->world.ofs ();
	// if(!p || g.vr_ag_prop2 || !p.weaponinst || VR_AG_Class(p.weapon) == VR_AG_CLASS_MELEE)
	int t2 = E (g_)->vr_ag_prop2.ofs ();
	if (QCPP_ENOT (p) || QF (t2) || QCPP_ENOT (E (p)->weaponinst) || (qc::VR_AG_Class (E (p)->weapon) == 1.0f))
	{
		return 0.0f;
	}
	F (OFS_PARM0) = qc::AD_WeaponModel (E (p)->weapon, E (p)->weaponflags, E (p)->weaponinst).bits ();
	F (OFS_PARM1) = qk::VR_ATT_BAYONET;
	F (OFS_PARM2) = 0.0f;
	QCPP_BUILTIN (665523, 3, 126); // attachinfo
	glm::vec3 fits = QV (OFS_RETURN);
	if (on && (fits.x > 0.0f))
	{
		E (p)->weaponinst.set (&qfields::wi_attach, qk::VR_ATT_BAYONET);
		return 1.0f;
	}
	if (E (E (p)->weaponinst)->wi_attach == qk::VR_ATT_BAYONET)
	{
		E (p)->weaponinst.set (&qfields::wi_attach, 0.0f);
	}
	return 0.0f;
}

// vr_armedgrunt_dazzle.qc:442
glm::vec3 VR_DazzleStudio_Held ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DazzleStudio_Held);
	int t4 = I (87048); // (read before written on a path: the VM's slot)
	int g_ = G->vr_dzs_subject.ofs ();
	if (!g_)
	{
		return glm::vec3 (-2.0f, 0.0f, 0.0f);
	}
	glm::vec3 r = glm::vec3 (-1.0f, 0.0f, 0.0f);
	if (E (g_)->vr_ag_prop)
	{
		r.x = E (E (g_)->vr_ag_prop)->weapon;
		int t3 = E (E (g_)->vr_ag_prop)->weaponinst.ofs ();
		if (t3)
		{
			t4 = QI (E (E (E (g_)->vr_ag_prop)->weaponinst)->wi_attach == qk::VR_ATT_BAYONET);
		}
		if (QF (t3) && QF (t4))
		{
			r.z = 1.0f;
		}
	}
	if (E (g_)->vr_ag_prop2)
	{
		r.y = E (E (g_)->vr_ag_prop2)->weapon;
	}
	return r;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
