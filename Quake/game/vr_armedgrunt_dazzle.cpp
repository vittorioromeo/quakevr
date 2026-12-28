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
	// VR_AM_Row(g.vr_ag_kind);
	qc::VR_AM_Row (E (g_)->vr_ag_kind);
	// vector l = vr_am_eye;
	glm::vec3 l = G->vr_am_eye;
	// makevectors([0, g.angles_y, 0]);
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (g_)->angles.y);
	// return g.origin + v_forward * l_x - v_right * l_y + '0 0 1' * l_z;
	glm::vec3 v0 = E (g_)->origin + (G->v_forward * l.x);
	v0 = v0 - (G->v_right * l.y);
	return v0 + (glm::vec3 (0.0f, 0.0f, 1.0f) * l.z);
}

// vr_armedgrunt_dazzle.qc:34
float VR_AG_DazzleFrom (Ent g_, Ent pl)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_DazzleFrom);
	// vector b = flashlightbeam(pl, 2);
	glm::vec3 b = bi::flashlightbeam (pl, 2.0f);
	// if(b_x < 1)
	if (b.x < 1.0f)
	{
		// return 0;
		return 0.0f;
	}
	// vector lens = flashlightbeam(pl, 0);
	glm::vec3 lens = bi::flashlightbeam (pl, 0.0f);
	// vector dir = flashlightbeam(pl, 1);
	glm::vec3 dir = bi::flashlightbeam (pl, 1.0f);
	// vector eye = VR_AG_DazzleEye(g);
	glm::vec3 eye = qc::VR_AG_DazzleEye (g_);
	// vector to = eye - lens;
	glm::vec3 to = eye - lens;
	// float d = vlen(to);
	float d = qbi::vlen (to);
	// float far = min(b_y, cvar_hget(cvarh_vr_agrunt_dazzle_range));
	float far_ = qbi::min_ (b.y, qbi::cvar_hget (G->cvarh_vr_agrunt_dazzle_range));
	// if(d < 1 || d >= far)
	if ((d < 1.0f) || (d >= far_))
	{
		// return 0;
		return 0.0f;
	}
	// vector n = to * (1 / d);
	glm::vec3 n = to * (1.0f / d);
	// float c = n * dir;
	float c = qdot (n, dir);
	// if(c <= 0)
	if (c <= 0.0f)
	{
		// return 0;
		return 0.0f;
	}
	// float cone = max(0.5, cvar_hget(cvarh_vr_agrunt_dazzle_cone));
	float cone = qbi::max_ (0.5f, qbi::cvar_hget (G->cvarh_vr_agrunt_dazzle_cone));
	// float ang = atan2(vlen(n - dir * c), c) * 57.29578;
	float ang = bi::atan2 (qbi::vlen (n - (dir * c)), c) * 57.2957802f;
	// float ax = min(1, max(0, (cone - ang) / (cone * 0.6)));
	float ax = qbi::min_ (1.0f, qbi::max_ (0.0f, (cone - ang) / (cone * 0.600000024f)));
	// if(ax <= 0)
	if (ax <= 0.0f)
	{
		// return 0;
		return 0.0f;
	}
	// makevectors([0, g.angles_y, 0]);
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (g_)->angles.y);
	// if((n * -1) * v_forward < VR_AG_DAZZLE_FACE_COS)
	if (qdot (n * -1.0f, G->v_forward) < qk::VR_AG_DAZZLE_FACE_COS)
	{
		// return 0; // (its back or its side to the lens)
		return 0.0f;
	}
	// float near = min(far - 1, max(0, cvar_hget(cvarh_vr_agrunt_dazzle_near)));
	float near_ = qbi::min_ (far_ - 1.0f, qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_dazzle_near)));
	// float dk = d <= near ? 1 : (far - d) / (far - near);
	float dk = d <= near_ ? 1.0f : (far_ - d) / (far_ - near_);
	// VR_Stealth_Line(lens, eye, FALSE, pl);
	qc::VR_Stealth_Line (lens, eye, 0.0f, pl);
	// if(trace_fraction < 1 && trace_ent != g)
	if ((G->trace_fraction < 1.0f) && (G->trace_ent != g_))
	{
		// return 0;
		return 0.0f;
	}
	// float lt = stealthlight(eye);
	float lt = bi::stealthlight (eye);
	// float dark = lt < 0 ? 0 : 1 - min(1, lt / 160);
	float dark = lt < 0.0f ? 0.0f : 1.0f - qbi::min_ (1.0f, lt / 160.0f);
	// return ax * dk * (1 + max(0, cvar_hget(cvarh_vr_agrunt_dazzle_dark)) * dark);
	return (ax * dk) * (1.0f + (qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_dazzle_dark)) * dark));
}

// vr_armedgrunt_dazzle.qc:85
void VR_AG_DazzleTick (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_DazzleTick);
	// float dt = time - g.vr_ag_dazzle_at;
	float dt = G->time - E (g_)->vr_ag_dazzle_at;
	// if(dt <= 0 || vr_agp_quiet)
	if ((dt <= 0.0f) || G->vr_agp_quiet)
	{
		// return;
		return;
	}
	// g.vr_ag_dazzle_at = time;
	g_.set (&qfields::vr_ag_dazzle_at, G->time);
	// if(g.vr_ag_dazzle_hold > 0)
	if (E (g_)->vr_ag_dazzle_hold > 0.0f)
	{
		// g.vr_ag_dazzle = min(1, g.vr_ag_dazzle_hold); // (the Dazzle Studio's subject: held, frozen or rising and falling)
		g_.set (&qfields::vr_ag_dazzle, qbi::min_ (1.0f, E (g_)->vr_ag_dazzle_hold));
		// g.vr_ag_dazzle_lit = 0;
		g_.set (&qfields::vr_ag_dazzle_lit, 0.0f);
		// return;
		return;
	}
	// dt = min(dt, 0.25);
	dt = qbi::min_ (dt, 0.25f);
	// if(!cvar_hget(cvarh_vr_agrunt_dazzle) || g.health <= 0)
	if (!qbi::cvar_hget (G->cvarh_vr_agrunt_dazzle) || (E (g_)->health <= 0.0f))
	{
		// g.vr_ag_dazzle = 0;
		g_.set (&qfields::vr_ag_dazzle, 0.0f);
		// g.vr_ag_dazzle_lit = 0;
		g_.set (&qfields::vr_ag_dazzle_lit, 0.0f);
		// return;
		return;
	}
	// float lit = 0;
	float lit = 0.0f;
	// vector keepF = v_forward;
	glm::vec3 keepF = G->v_forward;
	// vector keepR = v_right;
	glm::vec3 keepR = G->v_right;
	// vector keepU = v_up;
	glm::vec3 keepU = G->v_up;
	// for(entity pl = VR_Player(); pl; pl = VR_NextPlayer(pl))
	int pl = bi::find (G->world, fld::classname, qstr::player).ofs ();
	while (frame.turn () && pl)
	{
		// if(pl.health > 0)
		if (E (pl)->health > 0.0f)
		{
			// lit = max(lit, VR_AG_DazzleFrom(g, pl));
			lit = qbi::max_ (lit, qc::VR_AG_DazzleFrom (g_, Ent (pl)));
		}
		// }
		pl = bi::find (Ent (pl), fld::classname, qstr::player).ofs ();
	}
	// v_forward = keepF;
	G->v_forward = keepF;
	// v_right = keepR;
	G->v_right = keepR;
	// v_up = keepU;
	G->v_up = keepU;
	// g.vr_ag_dazzle_lit = lit;
	g_.set (&qfields::vr_ag_dazzle_lit, lit);
	// float to = min(1, lit);
	float to = qbi::min_ (1.0f, lit);
	// if(g.vr_ag_dazzle < to)
	if (E (g_)->vr_ag_dazzle < to)
	{
		// g.vr_ag_dazzle = min(to, g.vr_ag_dazzle + dt / max(0.05, cvar_hget(cvarh_vr_agrunt_dazzle_build)));
		g_.set (&qfields::vr_ag_dazzle,
		        qbi::min_ (to,
		                   E (g_)->vr_ag_dazzle +
		                       (dt / qbi::max_ (0.0500000007f, qbi::cvar_hget (G->cvarh_vr_agrunt_dazzle_build)))));
		// };
		return;
	}
	// g.vr_ag_dazzle = max(to, g.vr_ag_dazzle - dt / max(0.05, cvar_hget(cvarh_vr_agrunt_dazzle_fade)));
	g_.set (&qfields::vr_ag_dazzle,
	        qbi::max_ (to,
	                   E (g_)->vr_ag_dazzle -
	                       (dt / qbi::max_ (0.0500000007f, qbi::cvar_hget (G->cvarh_vr_agrunt_dazzle_fade)))));
	// };
}

// vr_armedgrunt_dazzle.qc:133
float VR_AG_DazzleShare (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_DazzleShare);
	// float thr = min(0.95, max(0, cvar_hget(cvarh_vr_agrunt_dazzle_threshold)));
	float thr = qbi::min_ (0.949999988f, qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_dazzle_threshold)));
	// return VR_Smooth((g.vr_ag_dazzle - thr) / (1 - thr)) * min(1, max(0, cvar_hget(cvarh_vr_agrunt_dazzle_pose)));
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
		// return FALSE;
		return 0.0f;
	}
	// if(!VR_AGP_Long(p))
	if (!QI (qc::VR_AGP_Long (p)))
	{
		// return FALSE;
		return 0.0f;
	}
	// float keepSet = vr_agh_set;
	float keepSet = G->vr_agh_set;
	// float h = VR_AGH_Hands(g, p);
	float h = qc::VR_AGH_Hands (g_, p);
	// vr_agh_set = keepSet;
	G->vr_agh_set = keepSet;
	// return h != 1;
	return h != 1.0f;
}

// vr_armedgrunt_dazzle.qc:159
float VR_AG_DazzleAim (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_DazzleAim);
	// if(g.vr_ag_dazzle <= 0 && g.vr_ag_shieldw <= 0)
	if ((E (g_)->vr_ag_dazzle <= 0.0f) && (E (g_)->vr_ag_shieldw <= 0.0f))
	{
		// return 1;
		return 1.0f;
	}
	// float m = 1 + g.vr_ag_dazzle * max(0, cvar_hget(cvarh_vr_agrunt_dazzle_spread));
	float m = 1.0f + (E (g_)->vr_ag_dazzle * qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_dazzle_spread)));
	// if(g.vr_ag_shieldw > 0 && VR_AG_GunTwoHands(g, g.vr_ag_prop))
	if ((E (g_)->vr_ag_shieldw > 0.0f) && qc::VR_AG_GunTwoHands (g_, E (g_)->vr_ag_prop))
	{
		// m = m + VR_Smooth(g.vr_ag_shieldw) * (1 / max(0.05, cvar_hget(cvarh_vr_2h_spread_reduction)) - 1);
		float t0 = qc::VR_Smooth (E (g_)->vr_ag_shieldw);
		m = m + (t0 * ((1.0f / qbi::max_ (0.0500000007f, qbi::cvar_hget (G->cvarh_vr_2h_spread_reduction))) - 1.0f));
	}
	// return m;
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
	// VR_AM_Row(g.vr_ag_kind);
	qc::VR_AM_Row (E (g_)->vr_ag_kind);
	// float s = vr_am_arm / 15.2;
	float s = G->vr_am_arm / 15.1999998f;
	// vector at = vr_am_eye;
	glm::vec3 at = G->vr_am_eye;
	// at_x = at_x + s * cvar_hget(cvarh_vr_agrunt_dazzle_face_fwd);
	at.x = at.x + (s * qbi::cvar_hget (G->cvarh_vr_agrunt_dazzle_face_fwd));
	// at_y = at_y + s * cvar_hget(cvarh_vr_agrunt_dazzle_face_left);
	at.y = at.y + (s * qbi::cvar_hget (G->cvarh_vr_agrunt_dazzle_face_left));
	// at_z = at_z + s * cvar_hget(cvarh_vr_agrunt_dazzle_face_up);
	at.z = at.z + (s * qbi::cvar_hget (G->cvarh_vr_agrunt_dazzle_face_up));
	// vector off = at - vr_am_sh_l;
	glm::vec3 off = at - G->vr_am_sh_l;
	// float most = max(0.3, cvar_hget(cvarh_vr_agrunt_dazzle_bend)) * (0.93 * vr_am_arm + 2.5);
	float most = qbi::max_ (0.300000012f, qbi::cvar_hget (G->cvarh_vr_agrunt_dazzle_bend)) *
	             ((0.930000007f * G->vr_am_arm) + 2.5f);
	// if(vlen(off) > most)
	if (qbi::vlen (off) > most)
	{
		// at = vr_am_sh_l + normalize(off) * most;
		at = G->vr_am_sh_l + (qbi::normalize (off) * most);
	}
	// return at;
	return at;
}

// vr_armedgrunt_dazzle.qc:212
glm::vec3 VR_AG_DazzleTweak (Ent g_, float f)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_DazzleTweak);
	float ternary;
	// VR_AM_Row(g.vr_ag_kind);
	qc::VR_AM_Row (E (g_)->vr_ag_kind);
	// return dazzletweak(vr_am_kind, g.vr_ag_prop2 ? 1 : 0, f);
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
	// if(turn == '0 0 0')
	if (qveq (turn, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// return v;
		return v;
	}
	// vector keepF = v_forward;
	glm::vec3 keepF = G->v_forward;
	// vector keepR = v_right;
	glm::vec3 keepR = G->v_right;
	// vector keepU = v_up;
	glm::vec3 keepU = G->v_up;
	// makevectors(turn);
	bi::makevectors (turn);
	// vector o = v_forward * v_x - v_right * v_y + v_up * v_z;
	glm::vec3 v0 = (G->v_forward * v.x) - (G->v_right * v.y);
	glm::vec3 o = v0 + (G->v_up * v.z);
	// v_forward = keepF;
	G->v_forward = keepF;
	// v_right = keepR;
	G->v_right = keepR;
	// v_up = keepU;
	G->v_up = keepU;
	// return o;
	return o;
}

// vr_armedgrunt_dazzle.qc:238
glm::vec3 VR_AG_ShieldPole (Ent g_, glm::vec3 face)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_ShieldPole);
	// vector pole = normalize(VR_AG_SHIELD_POLE + VR_AG_DazzleTweak(g, VR_AG_DZT_ELBOW));
	QSETV (OFS_RETURN, qc::VR_AG_DazzleTweak (g_, qk::VR_AG_DZT_ELBOW));
	glm::vec3 pole = qbi::normalize (qk::VR_AG_SHIELD_POLE + QV (OFS_RETURN));
	// vector tw = VR_AG_DazzleTweak(g, VR_AG_DZT_TWIST);
	glm::vec3 tw = qc::VR_AG_DazzleTweak (g_, qk::VR_AG_DZT_TWIST);
	// if(tw_x != 0)
	if (tw.x != 0.0f)
	{
		// VR_AM_Row(g.vr_ag_kind);
		qc::VR_AM_Row (E (g_)->vr_ag_kind);
		// vector a = normalize(face - vr_am_sh_l);
		glm::vec3 a = qbi::normalize (face - G->vr_am_sh_l);
		// float r = tw_x * 0.01745329;
		float r = tw.x * 0.0174532905f;
		// float c = cos(r);
		float c = qbi::cos (r);
		// pole = pole * c + VR_Cross(a, pole) * sin(r) + a * ((a * pole) * (1 - c));
		glm::vec3 v0 = pole * c;
		glm::vec3 v1 = qc::VR_Cross (a, pole);
		v1 = v1 * qbi::sin (r);
		v0 = v0 + v1;
		pole = v0 + (a * (qdot (a, pole) * (1.0f - c)));
	}
	// return pole;
	return pole;
}

// vr_armedgrunt_dazzle.qc:260
void VR_AG_ShieldGunTurn (Ent g_, float w)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_ShieldGunTurn);
	// vector turn = VR_AG_DazzleTweak(g, VR_AG_DZT_GUNTURN) * w;
	glm::vec3 turn = qc::VR_AG_DazzleTweak (g_, qk::VR_AG_DZT_GUNTURN) * w;
	// if(turn == '0 0 0')
	if (qveq (turn, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// return;
		return;
	}
	// vector fw = VR_AG_DazzleTurn(VR_AGP_ToLocal(vr_agp_fw), turn);
	glm::vec3 fw = qc::VR_AG_DazzleTurn (qc::VR_AGP_ToLocal (G->vr_agp_fw), turn);
	// vector up = VR_AG_DazzleTurn(VR_AGP_ToLocal(vr_agp_up), turn);
	glm::vec3 up = qc::VR_AG_DazzleTurn (qc::VR_AGP_ToLocal (G->vr_agp_up), turn);
	// vr_agp_fw = normalize(VR_AGP_ToWorld(fw));
	G->vr_agp_fw = qbi::normalize (qc::VR_AGP_ToWorld (fw));
	// vr_agp_up = normalize(VR_AGP_ToWorld(up));
	G->vr_agp_up = qbi::normalize (qc::VR_AGP_ToWorld (up));
	// };
}

// vr_armedgrunt_dazzle.qc:273
void VR_AGP_Shield (Ent g_, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_Shield);
	glm::vec3 v2;
	// vr_agp_shpole = '0 0 0';
	G->vr_agp_shpole = glm::vec3 (0.0f, 0.0f, 0.0f);
	// vr_agp_shturn = '0 0 0';
	G->vr_agp_shturn = glm::vec3 (0.0f, 0.0f, 0.0f);
	// vr_agp_shstretch = 0;
	G->vr_agp_shstretch = 0.0f;
	// float target = 0;
	float target = 0.0f;
	// float c = p ? VR_AG_Class(p.weapon) : VR_AG_CLASS_FISTS;
	float c = p ? qc::VR_AG_Class (E (p)->weapon) : VR_AG_CLASS_FISTS;
	// float keepSet = vr_agh_set;
	float keepSet = G->vr_agh_set;
	// float dual = VR_AG_ShieldDual(g);
	float dual = qc::VR_AG_ShieldDual (g_);
	// if((!g.vr_ag_prop2 || dual) && g.health > 0 && g.vr_ag_took_at <= 0)
	if ((QCPP_ENOT (E (g_)->vr_ag_prop2) || dual) && (E (g_)->health > 0.0f) && (E (g_)->vr_ag_took_at <= 0.0f))
	{
		// target = VR_AG_DazzleShare(g);
		target = qc::VR_AG_DazzleShare (g_);
		// if(g.vr_ag_act && (c == VR_AG_CLASS_FISTS || g.vr_ag_act == VR_AGP_CAST || (c == VR_AG_CLASS_MELEE && VR_AGP_TwoHanded(p))))
		if (E (g_)->vr_ag_act && (((c == VR_AG_CLASS_FISTS) || (E (g_)->vr_ag_act == qk::VR_AGP_CAST)) ||
		                          (c == VR_AG_CLASS_MELEE && qc::VR_AGP_TwoHanded (p))))
		{
			// target = 0;
			target = 0.0f;
		}
		// (only while its body is upright: its hand eased down in a crouch, a fall, getting up; dazzleup)
		if (target > 0.0f)
		{
			target = target * qc::VR_AG_DazzleUpright (g_);
		}
		// vr_agh_set = keepSet;
	}
	G->vr_agh_set = keepSet;
	// if(!vr_agp_quiet)
	if (!QI (G->vr_agp_quiet))
	{
		// g.vr_ag_shieldw = VR_AGP_Ease(g.vr_ag_shieldw, target, 4);
		g_.set (&qfields::vr_ag_shieldw, qc::VR_AGP_Ease (E (g_)->vr_ag_shieldw, target, 4.0f));
	}
	// float w = VR_Smooth(g.vr_ag_shieldw);
	float w = qc::VR_Smooth (E (g_)->vr_ag_shieldw);
	// if(w <= 0 || (g.vr_ag_prop2 && !dual))
	if (w <= 0.0f || (E (g_)->vr_ag_prop2.bits () && (!dual)))
	{
		// return;
		return;
	}
	// VR_AM_Row(g.vr_ag_kind);
	qc::VR_AM_Row (E (g_)->vr_ag_kind);
	// VR_AGP_Body(g);
	qc::VR_AGP_Body (g_);
	// vector face = VR_AGP_ShieldAt(g) + VR_AG_DazzleTweak(g, VR_AG_DZT_HAND);
	glm::vec3 v0 = qc::VR_AGP_ShieldAt (g_);
	glm::vec3 face = v0 + qc::VR_AG_DazzleTweak (g_, qk::VR_AG_DZT_HAND);
	// vr_agp_shpole = VR_AG_ShieldPole(g, face) * (w * min(1, max(0, cvar_hget(cvarh_vr_agrunt_dazzle_elbow))));
	v0 = qc::VR_AG_ShieldPole (g_, face);
	G->vr_agp_shpole = v0 * (w * qbi::min_ (1.0f, qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_dazzle_elbow))));
	// vector gunOff = VR_AG_DazzleTweak(g, VR_AG_DZT_GUN) * w;
	glm::vec3 gunOff = qc::VR_AG_DazzleTweak (g_, qk::VR_AG_DZT_GUN) * w;
	// vector dzst = VR_AG_DazzleTweak(g, VR_AG_DZT_STRETCH);
	glm::vec3 dzst = qc::VR_AG_DazzleTweak (g_, qk::VR_AG_DZT_STRETCH);
	// vr_agp_shstretch = min(0.5, max(0, dzst_x)) * w;
	G->vr_agp_shstretch = qbi::min_ (0.5f, qbi::max_ (0.0f, dzst.x)) * w;
	// if(g.vr_ag_prop2 && (vr_agp_flags & VR_AGP_LEFTWPN))
	if (E (g_)->vr_ag_prop2.bits () && ((float)((int)G->vr_agp_flags & (int)qk::VR_AGP_LEFTWPN)))
	{
		// VR_AM_Row(g.vr_ag_kind);
		qc::VR_AM_Row (E (g_)->vr_ag_kind);
		// vector fromL = vr_am_anchor_at * vr_agp_wl + vr_agp_vl;
		glm::vec3 fromL = (G->vr_am_anchor_at * G->vr_agp_wl) + G->vr_agp_vl;
		// vector turn = VR_AG_DazzleTweak(g, VR_AG_DZT_TURN);
		glm::vec3 turn = qc::VR_AG_DazzleTweak (g_, qk::VR_AG_DZT_TURN);
		// vector upFw = normalize(VR_AGP_ToWorld(VR_AG_DazzleTurn('0.15 0.45 1', turn)));
		glm::vec3 upFw = qbi::normalize (
		    qc::VR_AGP_ToWorld (qc::VR_AG_DazzleTurn (glm::vec3 (0.150000006f, 0.449999988f, 1.0f), turn)));
		// vector upUp = VR_AGP_ToWorld(VR_AG_DazzleTurn('-1 0 0', turn));
		glm::vec3 upUp = qc::VR_AGP_ToWorld (qc::VR_AG_DazzleTurn (glm::vec3 (-1.0f, 0.0f, 0.0f), turn));
		// vr_agp_v = vr_agp_v + gunOff; // (its right weapon's hand moved away by the tweak)
		G->vr_agp_v = G->vr_agp_v + gunOff;
		// VR_AG_ShieldGunTurn(g, w);
		qc::VR_AG_ShieldGunTurn (g_, w);
		// upUp = normalize(upUp - upFw * (upUp * upFw));
		upUp = qbi::normalize (upUp - (upFw * qdot (upUp, upFw)));
		// vr_agp_fwl = VR_AGP_Nlerp(vr_agp_fwl, upFw, w);
		G->vr_agp_fwl = qc::VR_AGP_Nlerp (G->vr_agp_fwl, upFw, w);
		// vr_agp_upl = VR_AGP_Nlerp(vr_agp_upl, upUp, w);
		G->vr_agp_upl = qc::VR_AGP_Nlerp (G->vr_agp_upl, upUp, w);
		// vr_agp_wl = 1;
		G->vr_agp_wl = 1.0f;
		// vr_agp_vl = VR_Lerp(fromL, face, w) - vr_am_anchor_at;
		G->vr_agp_vl = (fromL + ((face - fromL) * w)) - G->vr_am_anchor_at;
		// if(!vr_agp_quiet)
		if (!QI (G->vr_agp_quiet))
		{
			// g.vr_ag_shield_at = g.origin + VR_AGP_ToWorld(VR_Lerp(fromL, face, w));
			v2 = E (g_)->origin;
			g_.set (&qfields::vr_ag_shield_at, v2 + qc::VR_AGP_ToWorld (fromL + ((face - fromL) * w)));
		}
		// return;
		return;
	}
	// if(g.vr_ag_prop2)
	if (E (g_)->vr_ag_prop2)
	{
		// vr_agp_shpole = '0 0 0';
		G->vr_agp_shpole = glm::vec3 (0.0f, 0.0f, 0.0f);
		// vr_agp_shstretch = 0;
		G->vr_agp_shstretch = 0.0f;
		// return; // (its left weapon not on its own target this frame: a take, a swap)
		return;
	}
	// vector from = VR_AGP_Hang(1);
	glm::vec3 from = qc::VR_AGP_Hang (1.0f);
	// if(vr_agp_flags & VR_AGP_LEFT)
	if ((float)((int)G->vr_agp_flags & (int)qk::VR_AGP_LEFT) != 0.0f)
	{
		// from = vr_am_anchor_at * vr_agp_wl + vr_agp_vl;
		from = (G->vr_am_anchor_at * G->vr_agp_wl) + G->vr_agp_vl;
		// else if(VR_AG_GunTwoHands(g, p))
	}
	else
	{
		if (qc::VR_AG_GunTwoHands (g_, p) != 0.0f)
		{
			// vector keepV = vr_agp_v;
			glm::vec3 keepV = G->vr_agp_v;
			// vector keepFw = vr_agp_fw;
			glm::vec3 keepFw = G->vr_agp_fw;
			// vector keepUp = vr_agp_up;
			glm::vec3 keepUp = G->vr_agp_up;
			// vector keepL = vr_agp_vl;
			glm::vec3 keepL = G->vr_agp_vl;
			// float keepWl = vr_agp_wl;
			float keepWl = G->vr_agp_wl;
			// float keepFl = vr_agp_flags;
			float keepFl = G->vr_agp_flags;
			// float keepAim = g.vr_ag_aimw;
			float keepAim = E (g_)->vr_ag_aimw;
			// vector fwL = VR_AGP_ToLocal(keepFw);
			glm::vec3 fwL = qc::VR_AGP_ToLocal (keepFw);
			// vector upL = VR_AGP_ToLocal(keepUp);
			glm::vec3 upL = qc::VR_AGP_ToLocal (keepUp);
			// vector sec = (p.vr_agp_sec != '0 0 0' && p.vr_agp_sec_z < 999) ? p.vr_agp_sec : p.vr_agp_muz * 0.4;
			glm::vec3 sec = qvne (E (p)->vr_agp_sec, glm::vec3 (0.0f, 0.0f, 0.0f)) && E (p)->vr_agp_sec.z < 999.0f
			                    ? E (p)->vr_agp_sec
			                    : E (p)->vr_agp_muz * 0.400000006f;
			// from = keepV + vr_am_anchor_at + fwL * sec_x + VR_Cross(upL, fwL) * sec_y + upL * sec_z;
			v2 = (keepV + G->vr_am_anchor_at) + (fwL * sec.x);
			from = (v2 + (qc::VR_Cross (upL, fwL) * sec.y)) + (upL * sec.z);
			// vr_agp_onehand = 1;
			G->vr_agp_onehand = 1.0f;
			// VR_AGP_ArmsGun(g, p, world);
			qc::VR_AGP_ArmsGun (g_, p, G->world);
			// vr_agp_onehand = 0;
			G->vr_agp_onehand = 0.0f;
			// g.vr_ag_aimw = keepAim; // (eased once this frame already)
			g_.set (&qfields::vr_ag_aimw, keepAim);
			// vr_agp_v = VR_Lerp(keepV, vr_agp_v, w);
			G->vr_agp_v = keepV + ((G->vr_agp_v - keepV) * w);
			// vr_agp_fw = VR_AGP_Nlerp(keepFw, vr_agp_fw, w);
			G->vr_agp_fw = qc::VR_AGP_Nlerp (keepFw, G->vr_agp_fw, w);
			// vr_agp_up = VR_AGP_Nlerp(keepUp, vr_agp_up, w);
			G->vr_agp_up = qc::VR_AGP_Nlerp (keepUp, G->vr_agp_up, w);
			// vr_agp_vl = keepL;
			G->vr_agp_vl = keepL;
			// vr_agp_wl = keepWl;
			G->vr_agp_wl = keepWl;
			// vr_agp_flags = keepFl;
			G->vr_agp_flags = keepFl;
			// VR_AGP_Body(g);
			qc::VR_AGP_Body (g_);
		}
		// vr_agp_v = vr_agp_v + gunOff; // (the gun hand moved away by the tweak)
	}
	G->vr_agp_v = G->vr_agp_v + gunOff;
	// if(p)
	if (p)
	{
		// VR_AG_ShieldGunTurn(g, w);
		qc::VR_AG_ShieldGunTurn (g_, w);
	}
	// vr_agp_shturn = VR_AG_DazzleTweak(g, VR_AG_DZT_TURNVEC) * w;
	G->vr_agp_shturn = qc::VR_AG_DazzleTweak (g_, qk::VR_AG_DZT_TURNVEC) * w;
	// VR_AM_Row(g.vr_ag_kind);
	qc::VR_AM_Row (E (g_)->vr_ag_kind);
	// vr_agp_flags =(vr_agp_flags - (vr_agp_flags & (VR_AGP_TWO | VR_AGP_LEFTWPN))) | VR_AGP_LEFT;
	G->vr_agp_flags = (float)((int)(G->vr_agp_flags - (float)((int)G->vr_agp_flags & (int)24.0f)) | (int)qk::VR_AGP_LEFT);
	// vr_agp_wl = 1;
	G->vr_agp_wl = 1.0f;
	// vr_agp_vl = VR_Lerp(from, face, w) - vr_am_anchor_at;
	G->vr_agp_vl = (from + ((face - from) * w)) - G->vr_am_anchor_at;
	// if(!vr_agp_quiet)
	if (!QI (G->vr_agp_quiet))
	{
		// g.vr_ag_shield_at = g.origin + VR_AGP_ToWorld(VR_Lerp(from, face, w)); // (the tests: where its hand is sent)
		glm::vec3 v8 = E (g_)->origin;
		g_.set (&qfields::vr_ag_shield_at, v8 + qc::VR_AGP_ToWorld (from + ((face - from) * w)));
	}
	// };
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
		// return "";
		return qstr::empty;
	}
	// float wid = vr_ag_dec_wid;
	float wid = G->vr_ag_dec_wid;
	// float fl = vr_ag_dec_flags;
	float fl = G->vr_ag_dec_flags;
	// VR_AM_Row(kind);
	qc::VR_AM_Row (kind);
	// if(!(vr_am_classes & (1 << VR_AG_Class(wid))))
	float t91 = qbi::floor (bi::pow (2.0f, qc::VR_AG_Class (wid)));
	if (!QI ((float)((int)G->vr_am_classes & (int)t91)))
	{
		// return "";
		return qstr::empty;
	}
	// if(with == 0 && !VR_AG_Pairable(wid, fl))
	if (with == 0.0f && !qc::VR_AG_Pairable (wid, fl))
	{
		// return "";
		return qstr::empty;
	}
	// if(with > 0 && (!VR_AG_Decode(with) || !VR_AG_Pairs(vr_ag_dec_wid, vr_ag_dec_flags, wid, fl)))
	if (with > 0.0f && (!qc::VR_AG_Decode (with) || !qc::VR_AG_Pairs (G->vr_ag_dec_wid, G->vr_ag_dec_flags, wid, fl)))
	{
		// return "";
		return qstr::empty;
	}
	// if(code == VR_AG_CODE_SHADOWAXE) { return "Shadow Axe"; }
	if (code == qk::VR_AG_CODE_SHADOWAXE)
	{
		return qstr::shadow_axe;
	}
	// if(code == VR_AG_CODE_WIDOWMAKER) { return "Widowmaker"; }
	if (code == qk::VR_AG_CODE_WIDOWMAKER)
	{
		return qstr::widowmaker;
	}
	// if(code == VR_AG_CODE_PLASMAGUN) { return "Plasma Gun"; }
	if (code == qk::VR_AG_CODE_PLASMAGUN)
	{
		return qstr::plasma_gun;
	}
	// return VR_AG_NameOf(wid, fl, world);
	return qc::VR_AG_NameOf (wid, fl, G->world);
}

// vr_armedgrunt_dazzle.qc:419
float VR_DazzleStudio_Bayonet (float on)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DazzleStudio_Bayonet);
	// entity g = vr_dzs_subject;
	int g_ = G->vr_dzs_subject.ofs ();
	// entity p = g ? g.vr_ag_prop : world;
	int p = g_ ? E (g_)->vr_ag_prop.ofs () : G->world.ofs ();
	// if(!p || g.vr_ag_prop2 || !p.weaponinst || VR_AG_Class(p.weapon) == VR_AG_CLASS_MELEE)
	int t2 = E (g_)->vr_ag_prop2.ofs ();
	if (QCPP_ENOT (p) || QF (t2) || QCPP_ENOT (E (p)->weaponinst) || (qc::VR_AG_Class (E (p)->weapon) == 1.0f))
	{
		// return FALSE;
		return 0.0f;
	}
	// vector fits = attachinfo(AD_WeaponModel(p.weapon, p.weaponflags, p.weaponinst), VR_ATT_BAYONET, 0);
	F (OFS_PARM0) = qc::AD_WeaponModel (E (p)->weapon, E (p)->weaponflags, E (p)->weaponinst).bits ();
	F (OFS_PARM1) = qk::VR_ATT_BAYONET;
	F (OFS_PARM2) = 0.0f;
	QCPP_BUILTIN (665523, 3, 126); // attachinfo
	glm::vec3 fits = QV (OFS_RETURN);
	// if(on && fits_x > 0)
	if (on && (fits.x > 0.0f))
	{
		// p.weaponinst.wi_attach = VR_ATT_BAYONET;
		E (p)->weaponinst.set (&qfields::wi_attach, qk::VR_ATT_BAYONET);
		// return TRUE;
		return 1.0f;
	}
	// if(p.weaponinst.wi_attach == VR_ATT_BAYONET)
	if (E (E (p)->weaponinst)->wi_attach == qk::VR_ATT_BAYONET)
	{
		// p.weaponinst.wi_attach = 0;
		E (p)->weaponinst.set (&qfields::wi_attach, 0.0f);
	}
	// return FALSE;
	return 0.0f;
}

// vr_armedgrunt_dazzle.qc:442
glm::vec3 VR_DazzleStudio_Held ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DazzleStudio_Held);
	int t4 = I (87048); // (read before written on a path: the VM's slot)
	// entity g = vr_dzs_subject;
	int g_ = G->vr_dzs_subject.ofs ();
	// if(!g)
	if (!g_)
	{
		// return '-2 0 0';
		return glm::vec3 (-2.0f, 0.0f, 0.0f);
	}
	// vector r = '-1 0 0';
	glm::vec3 r = glm::vec3 (-1.0f, 0.0f, 0.0f);
	// if(g.vr_ag_prop)
	if (E (g_)->vr_ag_prop)
	{
		// r_x = g.vr_ag_prop.weapon;
		r.x = E (E (g_)->vr_ag_prop)->weapon;
		// if(g.vr_ag_prop.weaponinst && g.vr_ag_prop.weaponinst.wi_attach == VR_ATT_BAYONET)
		int t3 = E (E (g_)->vr_ag_prop)->weaponinst.ofs ();
		if (t3)
		{
			t4 = QI (E (E (E (g_)->vr_ag_prop)->weaponinst)->wi_attach == qk::VR_ATT_BAYONET);
		}
		if (QF (t3) && QF (t4))
		{
			// r_z = 1;
			r.z = 1.0f;
		}
		// if(g.vr_ag_prop2)
	}
	if (E (g_)->vr_ag_prop2)
	{
		// r_y = g.vr_ag_prop2.weapon;
		r.y = E (E (g_)->vr_ag_prop2)->weapon;
	}
	// return r;
	return r;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
