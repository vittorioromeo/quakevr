// vr_armedgrunt_shot.cpp -- the game code of QuakeC's vr_armedgrunt_shot.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "vr/vr_shared_world.hpp"
#include "game_consts.h"
#include "decls/vr_armedgrunt.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "decls/vr_armedgrunt_play.h"
#include "decls/vr_armedgrunt_pose.h"
#include "decls/vr_wpnholster.h"
#include "decls/weapons.h"
#include "gview/vr_armedgrunt_shot.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_radiuslist.h"
#include "../vr/tunables/vr_tunables_agrunt.hpp"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int classname = 28;
} // namespace fld
namespace qb
{
} // namespace qb
// agregress: the shooter of the shot VR_AGS_Shot is weighing (its entity offset; 0 none), whose own weapons VR_AGS_Meet
// skips. Since sysdmg (A Armed 3) a monster's shot counts on others' guns (infighting); its shot from its own muzzle met
// its own gun and hand (near) and loosened them: armed humanoids disarmed themselves within a few shots.
qvr::seat::SharedWorld<int, qvr::seat::Replication::Authoritative> agsShotFrom {"current shooter"};
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_AGS_Log = 20235;
constexpr int VR_AGS_KindName = 20236;
constexpr int VR_AGS_KindWeight = 20237;
constexpr int VR_AGS_Closest = 20238;
constexpr int VR_AGS_HandLine = 20239;
constexpr int VR_Disarm_Add = 20240;
constexpr int VR_Disarm_Roll = 20241;
constexpr int VR_Disarm_ProjChance = 20242;
constexpr int VR_AGS_MeetOne = 20244;
constexpr int VR_AGS_Held = 20245;
constexpr int VR_AGS_Meet = 20246;
constexpr int VR_AGS_Add = 20247;
constexpr int VR_AGS_Blocks = 20248;
constexpr int VR_AGS_Stopped = 20249;
constexpr int VR_AGS_Shot = 20250;
constexpr int VR_AGS_Hit = 20251;
constexpr int VR_AGS_ProjKind = 20252;
constexpr int VR_AGS_ProjDamage = 20253;
constexpr int VR_AGS_ProjRoll = 20254;
constexpr int VR_AGS_Projectiles = 20255;
constexpr int VR_AGS_Show = 20256;
constexpr int VR_AGS_ShotOut = 20257;
constexpr int VR_AGS_Frame = 20258;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm blast {63823}; // "blast"
constexpr game::StrImm bolt {71876}; // "bolt"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm hand {57368}; // "hand"
constexpr game::StrImm nail {57641}; // "nail"
constexpr game::StrImm near_ {71881}; // ", near"
constexpr game::StrImm pellet {60452}; // "pellet"
constexpr game::StrImm roll_on_s_1f_damage_chance {71892}; // "roll on %s: %.1f damage, chance %.2f, rolled %.2f: holds on"
constexpr game::StrImm roll_on_s_1f_damage_chance_2 {71893}; // "roll on %s: %.1f damage, chance %.2f, rolled %.2f: shot o..."
constexpr game::StrImm s_0f_damage_chance_2f_rolled {71889}; // "%s: %.0f damage, chance %.2f, rolled %.2f: holds on"
constexpr game::StrImm s_0f_damage_chance_2f_rolled_2 {71890}; // "%s: %.0f damage, chance %.2f, rolled %.2f: shot out of it..."
constexpr game::StrImm s_1f {71882}; // "%s: %.1f"
constexpr game::StrImm s_1f_1f_of_g_in {71884}; // "%s: %.1f, %.1f of %g in %.2f s"
constexpr game::StrImm s_1f_cooling_down_2f_s {71883}; // "%s: %.1f, cooling down (%.2f s)"
constexpr game::StrImm s_on_its_body {71888}; // "%s on its body"
constexpr game::StrImm s_on_its_s_s_s {71880}; // "%s on its %s%s (%s)"
constexpr game::StrImm s_stopped_on_its_weapon {71887}; // "%s stopped on its weapon"
constexpr game::StrImm s_stopped_on_its_weapon_s {71886}; // "%s stopped on its weapon (%s): no damage to it"
constexpr game::StrImm shot_out_of_its_hand_1f {71894}; // "shot out of its hand, %.1f damage"
constexpr game::StrImm shot_out_of_its_hand_by {71891}; // "shot out of its hand by a projectile, %.0f damage"
constexpr game::StrImm shotdisarm_s_nl {71875}; // "shotdisarm: %s\n"
constexpr game::StrImm splash {70627}; // "splash"
constexpr game::StrImm vr_ag_weapon {54163}; // "vr_ag_weapon"
constexpr game::StrImm weapon {54574}; // "weapon"
constexpr game::StrImm weapons_ric_g_wav {71885}; // "weapons/ric%g.wav"
constexpr game::StrImm weapons_tink1_wav {54603}; // "weapons/tink1.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_armedgrunt_shot.qc:69
void VR_AGS_Log (game::Str s)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGS_Log);
	bool t0;
	// if(cvar_hget(cvarh_vr_agrunt_shotdisarm_debug))
	t0 = qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_debug) != 0.0f;
	if (t0)
	{
		// bprint(sprintf("shotdisarm: %s\n", s)); // (without developer 1: a debug view)
		bi::bprint (bi::sprintf (qstr::shotdisarm_s_nl, s));
	}
	// };
}

// vr_armedgrunt_shot.qc:77
game::Str VR_AGS_KindName (float kind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGS_KindName);
	// if(kind == QVR_AGS_PELLET) { return "pellet"; }
	if (kind == G->cVR_OffHand)
	{
		return qstr::pellet;
	}
	// if(kind == QVR_AGS_NAIL) { return "nail"; }
	if (kind == qk::QVR_AGS_NAIL)
	{
		return qstr::nail;
	}
	// if(kind == QVR_AGS_LIGHTNING) { return "bolt"; }
	if (kind == qk::QVR_AGS_LIGHTNING)
	{
		return qstr::bolt;
	}
	// if(kind == QVR_AGS_BLAST) { return "blast"; }
	if (kind == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		return qstr::blast;
	}
	// return "splash";
	return qstr::splash;
}

// vr_armedgrunt_shot.qc:86
float VR_AGS_KindWeight (float kind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGS_KindWeight);
	// if(kind == QVR_AGS_PELLET) { return cvar_hget(cvarh_vr_agrunt_shotdisarm_w_pellet); }
	if (kind == G->cVR_OffHand)
	{
		return qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_w_pellet);
	}
	// if(kind == QVR_AGS_NAIL) { return cvar_hget(cvarh_vr_agrunt_shotdisarm_w_nail); }
	if (kind == qk::QVR_AGS_NAIL)
	{
		return qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_w_nail);
	}
	// if(kind == QVR_AGS_LIGHTNING) { return cvar_hget(cvarh_vr_agrunt_shotdisarm_w_lightning); }
	if (kind == qk::QVR_AGS_LIGHTNING)
	{
		return qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_w_lightning);
	}
	// if(kind == QVR_AGS_BLAST) { return cvar_hget(cvarh_vr_agrunt_shotdisarm_w_blast); }
	if (kind == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		return qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_w_blast);
	}
	// return cvar_hget(cvarh_vr_agrunt_shotdisarm_w_splash);
	return qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_w_splash);
}

// vr_armedgrunt_shot.qc:96
float VR_AGS_Closest (glm::vec3 a0, glm::vec3 a1, glm::vec3 b0, glm::vec3 b1)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGS_Closest);
	float a, e, f, s, t, c, b, den, ternary, t0;
	glm::vec3 d1, d2, r;
	// vector d1 = a1 - a0;
	d1 = a1 - a0;
	// vector d2 = b1 - b0;
	d2 = b1 - b0;
	// vector r = a0 - b0;
	r = a0 - b0;
	// float a = d1 * d1;
	a = qdot (d1, d1);
	// float e = d2 * d2;
	e = qdot (d2, d2);
	// float f = d2 * r;
	f = qdot (d2, r);
	// float s = 0;
	s = 0.0f;
	// float t = 0;
	t = 0.0f;
	// if(a <= 0.001 && e <= 0.001)
	if ((a <= 0.00100000005f) && (e <= 0.00100000005f))
	{
		// vr_ags_s = 0;
		G->vr_ags_s = 0.0f;
		// return vlen(r);
		return qbi::vlen (r);
	}
	// if(a <= 0.001)
	if (a <= 0.00100000005f)
	{
		// t = min(1, max(0, f / e));
		t = qbi::min_ (1.0f, qbi::max_ (0.0f, f / e));
		// else
		// float c = d1 * r;
	}
	else
	{
		c = qdot (d1, r);
		// if(e <= 0.001)
		if (e <= 0.00100000005f)
		{
			// s = min(1, max(0, -c / a));
			s = qbi::min_ (1.0f, qbi::max_ (0.0f, (0.0f - c) / a));
			// else
			// float b = d1 * d2;
		}
		else
		{
			b = qdot (d1, d2);
			// float den = a * e - b * b;
			den = (a * e) - (b * b);
			// s = den != 0 ? min(1, max(0, (b * f - c * e) / den)) : 0;
			if (den != 0.0f)
			{
				t0 = qbi::min_ (1.0f, qbi::max_ (0.0f, ((b * f) - (c * e)) / den));
				ternary = t0;
			}
			else
			{
				ternary = 0.0f;
			}
			s = ternary;
			// t = (b * s + f) / e;
			t = ((b * s) + f) / e;
			// if(t < 0)
			if (t < 0.0f)
			{
				// t = 0;
				t = 0.0f;
				// s = min(1, max(0, -c / a));
				s = qbi::min_ (1.0f, qbi::max_ (0.0f, (0.0f - c) / a));
				// else if(t > 1)
			}
			else if (t > 1.0f)
			{
				// t = 1;
				t = 1.0f;
				// s = min(1, max(0, (b - c) / a));
				s = qbi::min_ (1.0f, qbi::max_ (0.0f, (b - c) / a));
			}
			// vr_ags_s = s;
		}
	}
	G->vr_ags_s = s;
	// return vlen(a0 + d1 * s - (b0 + d2 * t));
	return qbi::vlen ((a0 + (d1 * s)) - (b0 + (d2 * t)));
}

// vr_armedgrunt_shot.qc:145
namespace
{
constexpr float handLength = 3.5f; // units from its grip to its wrist, towards its shoulder: its hand where none is drawn
constexpr float forearmLength = 11.0f; // ... to its elbow

// The line from `p`'s grip `upTo` units up `g_`'s arm into vr_ags_ha, vr_ags_hb.
void ArmLine (Ent g_, Ent p, float upTo)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGS_HandLine);
	float rowed, side, ternary_77518, ternary_77519, t0;
	glm::vec3 sh, lm, an, l, ternary, d, ternary_77523, v0;
	// vector sh = '0 0 0';
	sh = glm::vec3 (0.0f, 0.0f, 0.0f);
	// float rowed = FALSE;
	rowed = 0.0f;
	// if(p.vr_ag_rb && isragdoll(g))
	t0 = E (p)->vr_ag_rb;
	if (t0 != 0.0f)
	{
		bi::isragdoll (g_);
	}
	if (t0 && F (OFS_RETURN))
	{
		// vector lm = ragdollpoint(g, p.vr_ag_rb - 1, '0 0 0', 1);
		lm = bi::ragdollpoint (g_, E (p)->vr_ag_rb - 1.0f, glm::vec3 (0.0f, 0.0f, 0.0f), 1.0f);
		// if(vlen(lm - p.origin) >= 3)
		t0 = qbi::vlen (lm - E (p)->origin) >= 3.0f;
		if (QI (t0))
		{
			// vr_ags_ha = p.origin;
			G->vr_ags_ha = E (p)->origin;
			// vr_ags_hb = p.origin + normalize(lm - p.origin) * VR_AGS_FOREARM;
			v0 = E (p)->origin;
			G->vr_ags_hb = v0 + (qbi::normalize (lm - E (p)->origin) * upTo);
			// return;
			return;
		}
		// vector an = VR_AM_Anchor(g);
	}
	an = qc::VR_AM_Anchor (g_);
	// if(trace_fraction != 0)
	if (G->trace_fraction != 0.0f)
	{
		// VR_AM_Row(g.vr_ag_kind);
		qc::VR_AM_Row (E (g_)->vr_ag_kind);
		// vector l = (p.vr_ag_left ? vr_am_sh_l : vr_am_sh_r) - vr_am_anchor_at;
		if (E (p)->vr_ag_left != 0.0f)
		{
			ternary = G->vr_am_sh_l;
		}
		else
		{
			ternary = G->vr_am_sh_r;
		}
		l = ternary - G->vr_am_anchor_at;
		// makevectors('0 1 0' * g.angles_y);
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (g_)->angles.y);
		// sh = an + v_forward * l_x - v_right * l_y + '0 0 1' * l_z;
		v0 = (an + (G->v_forward * l.x)) - (G->v_right * l.y);
		sh = v0 + (glm::vec3 (0.0f, 0.0f, 1.0f) * l.z);
		// float side = p.vr_ag_left ? -1 : 1;
		if (E (p)->vr_ag_left != 0.0f)
		{
			ternary_77518 = -1.0f;
		}
		else
		{
			ternary_77518 = 1.0f;
		}
		side = ternary_77518;
		// sh = (sh + p.origin) * 0.5 + ('0 0 -0.3' * vr_am_arm) + v_right * (side * 0.2 * vr_am_arm);
		v0 = ((sh + E (p)->origin) * 0.5f) + (glm::vec3 (0.0f, 0.0f, -0.300000012f) * G->vr_am_arm);
		sh = v0 + (G->v_right * ((side * 0.200000003f) * G->vr_am_arm));
		// rowed = TRUE;
		rowed = G->TRUE_;
	}
	// if(!rowed)
	if (!QI (rowed))
	{
		// makevectors('0 1 0' * g.angles_y);
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (g_)->angles.y);
		// sh = g.origin + v_right * (p.vr_ag_left ? -7 : 7) + '0 0 1' * (g.maxs_z * 0.45);
		v0 = E (g_)->origin;
		if (E (p)->vr_ag_left != 0.0f)
		{
			ternary_77519 = -7.0f;
		}
		else
		{
			ternary_77519 = 7.0f;
		}
		v0 = v0 + (G->v_right * ternary_77519);
		sh = v0 + (glm::vec3 (0.0f, 0.0f, 1.0f) * (E (g_)->maxs.z * 0.449999988f));
	}
	// VR_AG_DrawnFrame(p);
	qc::VR_AG_DrawnFrame (p);
	// vector d = sh - vr_ag_df_o;
	d = sh - G->vr_ag_df_o;
	// vr_ags_ha = vr_ag_df_o;
	G->vr_ags_ha = G->vr_ag_df_o;
	// vr_ags_hb = vlen(d) > 1 ? vr_ag_df_o + normalize(d) * min(VR_AGS_FOREARM, vlen(d)) : vr_ag_df_o;
	t0 = qbi::vlen (d) > 1.0f;
	if (QI (t0))
	{
		v0 = qbi::normalize (d);
		v0 = v0 * qbi::min_ (upTo, qbi::vlen (d));
		ternary_77523 = G->vr_ag_df_o + v0;
	}
	else
	{
		ternary_77523 = G->vr_ag_df_o;
	}
	G->vr_ags_hb = ternary_77523;
	// };
}
} // namespace

void VR_AGS_HandLine (Ent g_, Ent p)
{
	ArmLine (g_, p, handLength);
}

// Whether a..b, `near_` units off `p` and the hand of `g_` on it at the nearest, is on that hand's forearm instead: nearer
// to it by more than the wrist (vr_agrunt_wrist). His note 2026-12-24 20:45: "the actual hand only and the actual weapon
// only"; met (near_ 0 or less) it is on them.
bool VR_AGS_OnForearm (Ent g_, Ent p, glm::vec3 a, glm::vec3 b, float near_)
{
	QCPP_VM ();
	if (near_ <= 0.0f)
		return false;
	const glm::vec3 fore = bi::disarmhull (g_, E (p)->vr_ag_left != 0.0f ? 6.0f : 5.0f, a, b, 0.0f);
	float gap = fore.x;
	if (fore.z == 0.0f)
	{
		ArmLine (g_, p, forearmLength);
		const glm::vec3 up = G->vr_ags_hb - G->vr_ags_ha;
		const float len = qbi::vlen (up);
		if (len <= handLength)
			return false;
		gap = qc::VR_AGS_Closest (a, b, G->vr_ags_ha + up * (handLength / len), G->vr_ags_hb) - G->VR_HEAD_MARGIN_;
	}
	const float wrist = qbi::max_ (0.0f, qvr::vr_agrunt_wrist.value) * 0.01f * qc::VRMetersToUnits ();
	return qbi::max_ (gap, 0.0f) + wrist < near_;
}

// vr_armedgrunt_shot.qc:202
float VR_Disarm_Add (Ent h, float amount, glm::vec3 dir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Disarm_Add);
	float t1 = F (77505); // (read before written on a path: the VM's slot)
	float t0;
	glm::vec3 v0, v1;
	// if(time < h.vr_ags_cool)
	if (G->time < E (h)->vr_ags_cool)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(h.vr_ags_acc <= 0 || time - h.vr_ags_start > cvar_hget(cvarh_vr_agrunt_shotdisarm_window))
	t0 = E (h)->vr_ags_acc <= 0.0f;
	if (!QI (t0))
	{
		t1 = G->time - E (h)->vr_ags_start;
		t1 = t1 > qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_window);
	}
	if (t0 || t1)
	{
		// h.vr_ags_acc = 0;
		h.set (&qfields::vr_ags_acc, 0.0f);
		// h.vr_ags_start = time;
		h.set (&qfields::vr_ags_start, G->time);
		// h.vr_ags_dir = '0 0 0';
		h.set (&qfields::vr_ags_dir, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	// h.vr_ags_acc = h.vr_ags_acc + amount;
	h.set (&qfields::vr_ags_acc, E (h)->vr_ags_acc + amount);
	// h.vr_ags_dir = h.vr_ags_dir + normalize(dir) * amount;
	v0 = E (h)->vr_ags_dir;
	v1 = qbi::normalize (dir) * amount;
	h.set (&qfields::vr_ags_dir, v0 + v1);
	// if(h.vr_ags_acc >= max(0.01, cvar_hget(cvarh_vr_agrunt_shotdisarm_damage)))
	t0 = E (h)->vr_ags_acc;
	t0 = t0 >= qbi::max_ (0.00999999978f, qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_damage));
	if (QI (t0))
	{
		// h.vr_ags_pend = TRUE;
		h.set (&qfields::vr_ags_pend, G->TRUE_);
	}
	// return TRUE;
	return G->TRUE_;
}

// vr_armedgrunt_shot.qc:225
float VR_Disarm_Roll (Ent h, float scale)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Disarm_Roll);
	float need, acc, chance;
	int t0;
	// h.vr_ags_pend = FALSE;
	h.set (&qfields::vr_ags_pend, 0.0f);
	// float need = max(0.01, cvar_hget(cvarh_vr_agrunt_shotdisarm_damage));
	need = qbi::max_ (0.00999999978f, qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_damage));
	// float acc = h.vr_ags_acc;
	acc = E (h)->vr_ags_acc;
	// float chance = cvar_hget(cvarh_vr_agrunt_shotdisarm_chance) +
	// cvar_hget(cvarh_vr_agrunt_shotdisarm_chance_scale) * (acc / need - 1);
	t0 = QI (qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_chance));
	chance = QF (t0) + (qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_chance_scale) * ((acc / need) - 1.0f));
	// chance = min(VR_AGS_MAX_CHANCE, max(0, chance));
	chance = qbi::min_ (G->VR_AGS_MAX_CHANCE_, qbi::max_ (0.0f, chance));
	// if(scale != 1)
	if (scale != 1.0f)
	{
		// chance = min(1, max(0, chance * scale));
		chance = qbi::min_ (1.0f, qbi::max_ (0.0f, chance * scale));
	}
	// vr_disarm_chance = chance;
	G->vr_disarm_chance = chance;
	// vr_disarm_r = random();
	G->vr_disarm_r = qbi::random ();
	// vr_disarm_acc = acc;
	G->vr_disarm_acc = acc;
	// vr_disarm_dir = h.vr_ags_dir;
	G->vr_disarm_dir = E (h)->vr_ags_dir;
	// h.vr_ags_acc = 0;
	h.set (&qfields::vr_ags_acc, 0.0f);
	// if(vr_disarm_r >= chance)
	if (G->vr_disarm_r >= chance)
	{
		// h.vr_ags_cool = time + max(0, cvar_hget(cvarh_vr_agrunt_shotdisarm_cooldown));
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_cooldown);
		F (OFS_RETURN) = qbi::max_ (0.0f, F (OFS_RETURN));
		h.set (&qfields::vr_ags_cool, G->time + F (OFS_RETURN));
		// return FALSE;
		return 0.0f;
	}
	// return TRUE;
	return G->TRUE_;
}

// vr_armedgrunt_shot.qc:252
float VR_Disarm_ProjChance (float dmg, float kind, float best, float scale)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Disarm_ProjChance);
	float ref, most, chance, t0;
	// float ref = max(0.01, cvar_hget(cvarh_vr_agrunt_shotdisarm_proj_ref));
	ref = qbi::max_ (0.00999999978f, qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_proj_ref));
	// float most = min(1, max(0, cvar_hget(cvarh_vr_agrunt_shotdisarm_proj_max)));
	most = qbi::min_ (1.0f, qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_proj_max)));
	// float chance = min(most, cvar_hget(cvarh_vr_agrunt_shotdisarm_proj_chance) * dmg / ref * VR_AGS_KindWeight(kind)) * best;
	t0 = qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_proj_chance) * dmg;
	t0 = t0 / ref;
	t0 = t0 * qc::VR_AGS_KindWeight (kind);
	chance = qbi::min_ (most, t0) * best;
	// chance = min(most, max(0, chance));
	chance = qbi::min_ (most, qbi::max_ (0.0f, chance));
	// if(scale != 1)
	if (scale != 1.0f)
	{
		// chance = min(1, max(0, chance * scale));
		chance = qbi::min_ (1.0f, qbi::max_ (0.0f, chance * scale));
	}
	// return chance;
	return chance;
}

// vr_armedgrunt_shot.qc:271
float VR_AGS_HullGap (Ent g_, Ent p, float part, glm::vec3 a, glm::vec3 b, float grow)
{
	QCPP_ENTERF (20243);
	float ternary_77515, d;
	glm::vec3 v, ternary, v0;
	// vector v = part == 1 ? disarmhull(p, 0, a, b, grow) : disarmhull(g, p.vr_ag_left ? 2 : 1, a, b, grow);
	if (part == 1.0f)
	{
		v0 = bi::disarmhull (p, 0.0f, a, b, grow);
		ternary = v0;
	}
	else
	{
		if (E (p)->vr_ag_left != 0.0f)
		{
			ternary_77515 = 2.0f;
		}
		else
		{
			ternary_77515 = 1.0f;
		}
		ternary = bi::disarmhull (g_, ternary_77515, a, b, grow);
	}
	v = ternary;
	// if(v_z)
	if (v.z != 0.0f)
	{
		// vr_ags_hs = v_y;
		G->vr_ags_hs = v.y;
		// return v_x;
		QSETV (OFS_RETURN, v);
		QCPP_LEAVE ();
		return F (OFS_RETURN);
	}
	// if(part == 1)
	if (part == 1.0f)
	{
		// VR_AG_WeaponLine(p);
		qc::VR_AG_WeaponLine (p);
		// d = VR_AGS_Closest(a, b, vr_ag_wa, vr_ag_wb) - vr_ag_wr;
		F (OFS_RETURN) = qc::VR_AGS_Closest (a, b, G->vr_ag_wa, G->vr_ag_wb);
		d = F (OFS_RETURN) - G->vr_ag_wr;
		// else
		// VR_AGS_HandLine(g, p);
	}
	else
	{
		qc::VR_AGS_HandLine (g_, p);
		// d = VR_AGS_Closest(a, b, vr_ags_ha, vr_ags_hb) - VR_AGS_H_RADIUS;
		F (OFS_RETURN) = qc::VR_AGS_Closest (a, b, G->vr_ags_ha, G->vr_ags_hb);
		d = F (OFS_RETURN) - G->VR_HEAD_MARGIN_;
		// vr_ags_hs = vr_ags_s;
	}
	G->vr_ags_hs = G->vr_ags_s;
	// return d - grow;
	return QRET (d - grow);
}

namespace
{
// VR_AGS_OnForearm for a miss `d` off, the share along a..b of the volume just measured (vr_ags_hs) kept.
bool OnForearmKept (Ent g_, Ent p, glm::vec3 a, glm::vec3 b, float d)
{
	QCPP_VM ();
	if (d <= 0.0f)
		return false;
	const float at = G->vr_ags_hs;
	const bool on = qc::VR_AGS_OnForearm (g_, p, a, b, d);
	G->vr_ags_hs = at;
	return on;
}
} // namespace

// vr_armedgrunt_shot.qc:296
void VR_AGS_MeetOne (Ent g_, Ent p, glm::vec3 a, glm::vec3 b)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGS_MeetOne);
	float parts, ternary, near_, ternary_77510, d, ternary_77512, ternary_77513, ternary_77514, ternary_77515;
	bool t0;
	// if(VR_AGS_Closest(a, b, p.origin, p.origin) > 96)
	t0 = qc::VR_AGS_Closest (a, b, E (p)->origin, E (p)->origin) > 96.0f;
	if (t0)
	{
		// return;
		return;
	}
	// float parts = vr_ags_exact ? 2 : cvar_hget(cvarh_vr_agrunt_shotdisarm_parts);
	if (G->vr_ags_exact != 0.0f)
	{
		ternary = 2.0f;
	}
	else
	{
		ternary = qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_parts);
	}
	parts = ternary;
	// float near = vr_ags_exact ? 0 : max(0, cvar_hget(cvarh_vr_agrunt_shotdisarm_near));
	if (G->vr_ags_exact != 0.0f)
	{
		ternary_77510 = 0.0f;
	}
	else
	{
		ternary_77510 = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_near));
	}
	near_ = ternary_77510;
	// if(parts != 1)
	if (parts != 1.0f)
	{
		// d = VR_AGS_HullGap(g, p, 1, a, b, vr_ags_exact ? 0 : cvar_hget(cvarh_vr_agrunt_vol_shot_weapon));
		if (G->vr_ags_exact != 0.0f)
		{
			ternary_77512 = 0.0f;
		}
		else
		{
			ternary_77512 = qbi::cvar_hget (G->cvarh_vr_agrunt_vol_shot_weapon);
		}
		d = qc::VR_AGS_HullGap (g_, p, 1.0f, a, b, ternary_77512);
		// if(d <= near && vr_ags_hs < vr_ags_ms)
		if ((d <= near_) && (G->vr_ags_hs < G->vr_ags_ms) && !OnForearmKept (g_, p, a, b, d))
		{
			// vr_ags_mp = p;
			G->vr_ags_mp = p;
			// vr_ags_mpart = 1;
			G->vr_ags_mpart = 1.0f;
			// vr_ags_mf = d <= 0 ? 1 : 0.5;
			if (d <= 0.0f)
			{
				ternary_77513 = 1.0f;
			}
			else
			{
				ternary_77513 = 0.5f;
			}
			G->vr_ags_mf = ternary_77513;
			// vr_ags_ms = vr_ags_hs;
			G->vr_ags_ms = G->vr_ags_hs;
		}
		// if(parts != 0)
	}
	if (parts != 0.0f)
	{
		// d = VR_AGS_HullGap(g, p, 2, a, b, vr_ags_exact ? 0 : cvar_hget(cvarh_vr_agrunt_vol_shot_hand));
		if (G->vr_ags_exact != 0.0f)
		{
			ternary_77514 = 0.0f;
		}
		else
		{
			ternary_77514 = qbi::cvar_hget (G->cvarh_vr_agrunt_vol_shot_hand);
		}
		d = qc::VR_AGS_HullGap (g_, p, 2.0f, a, b, ternary_77514);
		// if(d <= near && vr_ags_hs < vr_ags_ms)
		if ((d <= near_) && (G->vr_ags_hs < G->vr_ags_ms) && !OnForearmKept (g_, p, a, b, d))
		{
			// vr_ags_mp = p;
			G->vr_ags_mp = p;
			// vr_ags_mpart = 2;
			G->vr_ags_mpart = 2.0f;
			// vr_ags_mf = d <= 0 ? 1 : 0.5;
			if (d <= 0.0f)
			{
				ternary_77515 = 1.0f;
			}
			else
			{
				ternary_77515 = 0.5f;
			}
			G->vr_ags_mf = ternary_77515;
			// vr_ags_ms = vr_ags_hs;
			G->vr_ags_ms = G->vr_ags_hs;
		}
		// };
	}
}

// vr_armedgrunt_shot.qc:330
float VR_AGS_Held (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGS_Held);
	float t0, t1;
	int t2 = I (87265); // (read before written on a path: the VM's slot)
	int g_;
	// entity g = p.owner;
	g_ = E (p)->owner.ofs ();
	// return g.vr_ag && g.health > 0 && !g.vr_ag_tug_pl && (g.vr_ag_prop == p || g.vr_ag_prop2 == p);
	t0 = E (g_)->vr_ag;
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = E (g_)->health > 0.0f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = QCPP_ENOT (E (g_)->vr_ag_tug_pl);
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = E (g_)->vr_ag_prop == p;
		if (!QI (t1))
		{
			t2 = QI (E (g_)->vr_ag_prop2 == p);
		}
		t1 = t1 || QF (t2);
	}
	return t0 && t1;
}

// vr_armedgrunt_shot.qc:337
void VR_AGS_Meet (glm::vec3 a, glm::vec3 b)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGS_Meet);
	int p;
	bool t0;
	// vr_ags_mp = world;
	G->vr_ags_mp = G->world;
	// vr_ags_ms = 2;
	G->vr_ags_ms = 2.0f;
	// entity p = find(world, classname, "vr_ag_weapon");
	p = bi::find (G->world, fld::classname, qstr::vr_ag_weapon).ofs ();
	// while(p)
	for (;;)
	{
		frame.loop ();
		if (!p)
			break;
		// if(VR_AGS_Held(p))
		t0 = qc::VR_AGS_Held (Ent (p)) != 0.0f;
		if (t0 && (agsShotFrom.get () == 0 || E (p)->owner.ofs () != agsShotFrom.get ())) // (agregress: never the shooter's own)
		{
			// VR_AGS_MeetOne(p.owner, p, a, b);
			qc::VR_AGS_MeetOne (E (p)->owner, Ent (p), a, b);
		}
		// p = find(p, classname, "vr_ag_weapon");
		p = bi::find (Ent (p), fld::classname, qstr::vr_ag_weapon).ofs ();
	}
	// }
	// };
}

// vr_armedgrunt_shot.qc:353
void VR_AGS_Add (Ent p, float amount, glm::vec3 dir, float part, glm::vec3 at, float kind, Ent by)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGS_Add);
	float t0, t1;
	int what, ternary, ternary_77512;
	// if(amount <= 0)
	if (amount <= 0.0f)
	{
		// return;
		return;
	}
	// p.vr_ags_shooter = by;
	p.set (&qfields::vr_ags_shooter, by);
	// VR_AG_DisarmTry(p.owner, by, VR_AG_TRY_MET); // (a shot on its weapon or hand: it turns on you)
	qc::VR_AG_DisarmTry (E (p)->owner, by, qk::VR_AG_TRY_MET);
	// string what = sprintf("%s on its %s%s (%s)", VR_AGS_KindName(kind), part == 1 ? "weapon" : "hand",
	I (OFS_RETURN) = qc::VR_AGS_KindName (kind).id ();
	t1 = F (OFS_RETURN);
	if (part == 1.0f)
	{
		ternary = qstr::weapon.id ();
	}
	else
	{
		ternary = qstr::hand.id ();
		// (vr_ags_mf < 1 && kind != QVR_AGS_SPLASH) ? ", near" : "", p.netname);
	}
	if ((G->vr_ags_mf < 1.0f) && (kind != G->QVR_HS_RIGHT_SHOULDER_HOLSTER_))
	{
		ternary_77512 = qstr::near_.id ();
	}
	else
	{
		ternary_77512 = qstr::empty.id ();
	}
	what = bi::sprintf (qstr::s_on_its_s_s_s, t1, ternary, ternary_77512, E (p)->netname.bits ()).id ();
	// if(vr_dv_on)
	if (G->vr_dv_on != 0.0f)
	{
		// VR_DV_Mark(p, at, VR_DV_SHOT, sprintf("%s: %.1f", what, amount));
		bi::sprintf (qstr::s_1f, what, amount);
		qc::VR_DV_Mark (p, at, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, game::Str (QI (F (OFS_RETURN))));
	}
	// if(!VR_Disarm_Add(p, amount, dir))
	t0 = qc::VR_Disarm_Add (p, amount, dir);
	if (!QI (t0))
	{
		// VR_AGS_Log(sprintf("%s: %.1f, cooling down (%.2f s)", what, amount, p.vr_ags_cool - time));
		qc::VR_AGS_Log (game::Str (
		    QI (bi::sprintf (qstr::s_1f_cooling_down_2f_s, what, amount, E (p)->vr_ags_cool - G->time).bits ())));
		// return;
		return;
	}
	// if(part == 1) { vr_ags_hits_w = vr_ags_hits_w + 1; } else { vr_ags_hits_h = vr_ags_hits_h + 1; }
	if (part == 1.0f)
	{
		G->vr_ags_hits_w = G->vr_ags_hits_w + 1.0f;
	}
	else
	{
		G->vr_ags_hits_h = G->vr_ags_hits_h + 1.0f;
		// if(part == 1 && kind != QVR_AGS_SPLASH)
	}
	if ((part == 1.0f) && (kind != G->QVR_HS_RIGHT_SHOULDER_HOLSTER_))
	{
		// particle2(at, '0 0 20', QVR_PARTICLE_PRESET_SPARKS, 2); // (metal struck)
		bi::particle2 (at, glm::vec3 (0.0f, 0.0f, 20.0f), G->AID_LAVA_NAILS_, 2.0f);
	}
	// max(0.01, cvar_hget(cvarh_vr_agrunt_shotdisarm_damage)), time - p.vr_ags_start));
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_damage);
	F (OFS_RETURN) = qbi::max_ (0.00999999978f, F (OFS_RETURN));
	qc::VR_AGS_Log (game::Str (QI (
	    bi::sprintf (qstr::s_1f_1f_of_g_in, what, amount, E (p)->vr_ags_acc, F (OFS_RETURN), G->time - E (p)->vr_ags_start)
	        .bits ())));
	// };
}

// vr_armedgrunt_shot.qc:388
float VR_AGS_Blocks (Ent xOnly, glm::vec3 a, glm::vec3 b, Ent xEnd, float xBody)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGS_Blocks);
	float kpart, kf, ks, len, ok, t0, t1;
	int kp;
	// vr_ags_bp = world;
	G->vr_ags_bp = G->world;
	// if(!cvar_hget(cvarh_vr_agrunt_shotdisarm_block))
	t0 = qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_block);
	if (!QI (t0))
	{
		// return FALSE;
		return 0.0f;
	}
	// entity kp = vr_ags_mp;
	kp = G->vr_ags_mp.ofs ();
	// float kpart = vr_ags_mpart;
	kpart = G->vr_ags_mpart;
	// float kf = vr_ags_mf;
	kf = G->vr_ags_mf;
	// float ks = vr_ags_ms;
	ks = G->vr_ags_ms;
	// vr_ags_exact = TRUE;
	G->vr_ags_exact = G->TRUE_;
	// if(xOnly)
	if (xOnly)
	{
		// vr_ags_mp = world;
		G->vr_ags_mp = G->world;
		// vr_ags_ms = 2;
		G->vr_ags_ms = 2.0f;
		// VR_AGS_MeetOne(xOnly.owner, xOnly, a, b);
		qc::VR_AGS_MeetOne (E (xOnly)->owner, xOnly, a, b);
		// else
		// VR_AGS_Meet(a, b);
	}
	else
	{
		qc::VR_AGS_Meet (a, b);
		// vr_ags_exact = FALSE;
	}
	G->vr_ags_exact = G->cVR_OffHand;
	// float len = vlen(b - a);
	len = qbi::vlen (b - a);
	// float ok = vr_ags_mp && vr_ags_mpart == 1 && vr_ags_mf >= 1;
	t1 = G->vr_ags_mf >= 1.0f;
	ok = (G->vr_ags_mp.bits () && (G->vr_ags_mpart == 1.0f)) && t1;
	// if(ok && xEnd && xEnd == vr_ags_mp.owner && (1 - vr_ags_ms) * len < 0.5)
	t0 = ok && xEnd.bits ();
	if (QI (t0))
	{
		t1 = xEnd == E (G->vr_ags_mp)->owner;
	}
	if ((t0 && t1) && ((1.0f - G->vr_ags_ms) * len) < 0.5f)
	{
		// ok = FALSE; // (its body where the weapon is: the body's)
		ok = G->cVR_OffHand;
	}
	// if(ok && xBody >= 0 && vr_ags_ms * len + 0.5 > xBody * len)
	if ((ok && (xBody >= 0.0f)) && ((G->vr_ags_ms * len) + 0.5f) > (xBody * len))
	{
		// ok = FALSE;
		ok = G->cVR_OffHand;
	}
	// if(ok)
	if (ok != 0.0f)
	{
		// vr_ags_bp = vr_ags_mp;
		G->vr_ags_bp = G->vr_ags_mp;
		// vr_ags_bs = vr_ags_ms;
		G->vr_ags_bs = G->vr_ags_ms;
	}
	// vr_ags_mp = kp;
	G->vr_ags_mp = Ent (kp);
	// vr_ags_mpart = kpart;
	G->vr_ags_mpart = kpart;
	// vr_ags_mf = kf;
	G->vr_ags_mf = kf;
	// vr_ags_ms = ks;
	G->vr_ags_ms = ks;
	// return ok;
	return ok;
}

// vr_armedgrunt_shot.qc:434
void VR_AGS_Stopped (Ent p, glm::vec3 at, float kind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGS_Stopped);
	float t0;
	int ternary;
	// vr_ags_absorbed = vr_ags_absorbed + 1;
	G->vr_ags_absorbed = G->vr_ags_absorbed + 1.0f;
	// particle2(at, '0 0 40', QVR_PARTICLE_PRESET_SPARKS, 4);
	bi::particle2 (at, glm::vec3 (0.0f, 0.0f, 40.0f), G->AID_LAVA_NAILS_, 4.0f);
	// if(time - p.vr_ags_tink_at >= 0.1)
	if ((G->time - E (p)->vr_ags_tink_at) >= 0.100000001f)
	{
		// p.vr_ags_tink_at = time;
		p.set (&qfields::vr_ags_tink_at, G->time);
		// sound(p, CHAN_AUTO, kind == QVR_AGS_NAIL ? "weapons/tink1.wav" : sprintf("weapons/ric%g.wav", 1 + min(2,
		if (kind == G->TRUE_)
		{
			ternary = qstr::weapons_tink1_wav.id ();
			// floor(random() * 3))), 1, ATTN_NORM);
		}
		else
		{
			t0 = 1.0f + qbi::min_ (2.0f, qbi::floor (qbi::random () * 3.0f));
			ternary = bi::sprintf (qstr::weapons_ric_g_wav, t0).id ();
		}
		qc::sound (p, G->cVR_OffHand, game::Str (ternary), 1.0f, G->TRUE_);
	}
	// VR_AGS_Log(sprintf("%s stopped on its weapon (%s): no damage to it", VR_AGS_KindName(kind), p.netname));
	I (OFS_RETURN) = qc::VR_AGS_KindName (kind).id ();
	qc::VR_AGS_Log (
	    game::Str (QI (bi::sprintf (qstr::s_stopped_on_its_weapon_s, F (OFS_RETURN), E (p)->netname.bits ()).bits ())));
	// if(vr_dv_on)
	if (G->vr_dv_on != 0.0f)
	{
		// VR_DV_Mark(p, at, VR_DV_BLOCKED, sprintf("%s stopped on its weapon", VR_AGS_KindName(kind)));
		I (OFS_RETURN) = qc::VR_AGS_KindName (kind).id ();
		bi::sprintf (qstr::s_stopped_on_its_weapon, F (OFS_RETURN));
		qc::VR_DV_Mark (p, at, G->AID_LAVA_NAILS_, game::Str (QI (F (OFS_RETURN))));
	}
	// };
}

// vr_armedgrunt_shot.qc:451
float VR_AGS_Shot (Ent xFrom, glm::vec3 xA, glm::vec3 xB, glm::vec3 xDir, float xDamage, float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGS_Shot);
	float t1 = F (87264); // (read before written on a path: the VM's slot)
	float counts, blocks, tf, stopped, w, ternary_77536, t0;
	int te, ternary;
	glm::vec3 fw, rt, up, tp, tn, at;
	// float counts = cvar_hget(cvarh_vr_agrunt_shotdisarm);
	counts = qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm);
	// float blocks = xKind == QVR_AGS_PELLET && cvar_hget(cvarh_vr_agrunt_shotdisarm_block);
	blocks = xKind == G->cVR_OffHand && qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_block);
	// if(!(counts || blocks) || !(xFrom.flags & FL_CLIENT))
	t0 = !(counts || blocks);
	if (!QI (t0))
	{
		// (sysdmg, A Armed 3: any shooter, a player or a monster (infighting): decided by the shot, not by who)
		t1 = !((int)E (xFrom)->flags & (8 | 32));
	}
	if (t0 || t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// vector fw = v_forward;
	fw = G->v_forward;
	// vector rt = v_right;
	rt = G->v_right;
	// vector up = v_up;
	up = G->v_up;
	// entity te = trace_ent;
	te = G->trace_ent.ofs ();
	// vector tp = trace_endpos;
	tp = G->trace_endpos;
	// float tf = trace_fraction;
	tf = G->trace_fraction;
	// vector tn = trace_plane_normal;
	tn = G->trace_plane_normal;
	// float stopped = FALSE;
	stopped = 0.0f;
	const int outerShotFrom = agsShotFrom.get ();
	agsShotFrom.get () = xFrom.ofs (); // (agregress: the meet and the block below skip the shooter's own weapons)
	// if(blocks)
	if (blocks != 0.0f)
	{
		// stopped = VR_AGS_Blocks(world, xA, xB, tf < 1 ? te : world, -1);
		if (tf < 1.0f)
		{
			ternary = te;
		}
		else
		{
			ternary = G->world.ofs ();
		}
		stopped = qc::VR_AGS_Blocks (G->world, xA, xB, Ent (ternary), -1.0f);
	}
	// if(counts)
	if (counts != 0.0f)
	{
		// VR_AGS_Meet(xA, xB);
		qc::VR_AGS_Meet (xA, xB);
		// else
		// vr_ags_mp = world;
	}
	else
	{
		G->vr_ags_mp = G->world;
		// if(vr_ags_mp)
	}
	if (G->vr_ags_mp)
	{
		// vector at = xA + (xB - xA) * vr_ags_ms;
		at = xA + ((xB - xA) * G->vr_ags_ms);
		// float w = vr_ags_mpart == 1 ? cvar_hget(cvarh_vr_agrunt_shotdisarm_weapon_w) : cvar_hget(cvarh_vr_agrunt_shotdisarm_hand_w);
		if (G->vr_ags_mpart == 1.0f)
		{
			t0 = qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_weapon_w);
			ternary_77536 = t0;
		}
		else
		{
			ternary_77536 = qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_hand_w);
		}
		w = ternary_77536;
		// VR_AGS_Add(vr_ags_mp, xDamage * VR_AGS_KindWeight(xKind) * w * vr_ags_mf, xDir, vr_ags_mpart, at, xKind, xFrom);
		t0 = xDamage * qc::VR_AGS_KindWeight (xKind);
		qc::VR_AGS_Add (G->vr_ags_mp, (t0 * w) * G->vr_ags_mf, xDir, G->vr_ags_mpart, at, xKind, xFrom);
		// else if(counts && te.vr_ag && te.health > 0)
	}
	else
	{
		if ((counts && E (te)->vr_ag) && E (te)->health > 0.0f)
		{
			// VR_AGS_Log(sprintf("%s on its body", VR_AGS_KindName(xKind)));
			I (OFS_RETURN) = qc::VR_AGS_KindName (xKind).id ();
			qc::VR_AGS_Log (game::Str (QI (bi::sprintf (qstr::s_on_its_body, F (OFS_RETURN)).bits ())));
		}
		// if(stopped)
	}
	if (stopped != 0.0f)
	{
		// VR_AGS_Stopped(vr_ags_bp, xA + (xB - xA) * vr_ags_bs, xKind);
		qc::VR_AGS_Stopped (G->vr_ags_bp, xA + ((xB - xA) * G->vr_ags_bs), xKind);
	}
	// v_forward = fw;
	G->v_forward = fw;
	// v_right = rt;
	G->v_right = rt;
	// v_up = up;
	G->v_up = up;
	// trace_ent = te;
	G->trace_ent = Ent (te);
	// trace_endpos = tp;
	G->trace_endpos = tp;
	// trace_fraction = tf;
	G->trace_fraction = tf;
	// trace_plane_normal = tn;
	G->trace_plane_normal = tn;
	agsShotFrom.get () = outerShotFrom;
	// return stopped;
	return stopped;
}

// vr_armedgrunt_shot.qc:504
float VR_AGS_Hit (Ent targ, Ent inflictor, Ent attacker, float take)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGS_Hit);
	float t1 = F (87264); // (read before written on a path: the VM's slot)
	float w, t0;
	glm::vec3 v0;
	// if(!cvar_hget(cvarh_vr_agrunt_shotdisarm) || !targ.vr_ag || !(attacker.flags & FL_CLIENT))
	t0 = !qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm);
	if (!QI (t0))
	{
		t1 = !E (targ)->vr_ag;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		// (sysdmg, A Armed 3: any shooter's hit, a monster's too, never its own)
		t1 = !((int)E (attacker)->flags & (8 | 32)) || attacker == targ;
	}
	if (t0 || t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(hit_kind == QVR_HITKIND_SPLASH)
	if (G->hit_kind == qk::QVR_HITKIND_SPLASH)
	{
		// float w = cvar_hget(cvarh_vr_agrunt_shotdisarm_w_splash) * cvar_hget(cvarh_vr_agrunt_shotdisarm_weapon_w);
		t0 = qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_w_splash);
		w = t0 * qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_weapon_w);
		// if(w > 0 && targ.health > 0 && !targ.vr_ag_tug_pl && cvar_hget(cvarh_vr_agrunt_shotdisarm_parts) != 1)
		t0 = w > 0.0f;
		if (QI (t0))
		{
			t1 = E (targ)->health > 0.0f;
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = QCPP_ENOT (E (targ)->vr_ag_tug_pl);
		}
		if ((t0 && t1) && qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_parts) != 1.0f)
		{
			// vr_ags_mf = 1;
			G->vr_ags_mf = 1.0f;
			// if(targ.vr_ag_prop)
			if (E (targ)->vr_ag_prop)
			{
				// VR_AGS_Add(targ.vr_ag_prop, take * w, targ.vr_ag_prop.origin - inflictor.origin, 1, targ.vr_ag_prop.origin,
				v0 = E (E (targ)->vr_ag_prop)->origin - E (inflictor)->origin;
				// QVR_AGS_SPLASH, attacker);
				qc::VR_AGS_Add (E (targ)->vr_ag_prop, take * w, v0, 1.0f, E (E (targ)->vr_ag_prop)->origin, qk::QVR_AGS_SPLASH, attacker);
			}
			// if(targ.vr_ag_prop2)
			if (E (targ)->vr_ag_prop2)
			{
				// VR_AGS_Add(targ.vr_ag_prop2, take * w, targ.vr_ag_prop2.origin - inflictor.origin, 1,
				v0 = E (E (targ)->vr_ag_prop2)->origin - E (inflictor)->origin;
				// targ.vr_ag_prop2.origin, QVR_AGS_SPLASH, attacker);
				qc::VR_AGS_Add (E (targ)->vr_ag_prop2,
				                take * w,
				                v0,
				                1.0f,
				                E (E (targ)->vr_ag_prop2)->origin,
				                qk::QVR_AGS_SPLASH,
				                attacker);
			}
			// return FALSE;
		}
		return 0.0f;
	}
	// return hit_kind == QVR_HITKIND_SHOT;
	return G->hit_kind == qk::QVR_HITKIND_SHOT;
}

// vr_armedgrunt_shot.qc:533
float VR_AGS_ProjKind (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGS_ProjKind);
	float t0;
	int t1 = I (87264); // (read before written on a path: the VM's slot)
	// if(e.vr_ags_kind > 0)
	if (E (e)->vr_ags_kind > 0.0f)
	{
		// return e.vr_ags_kind - 1; // (tagged at launch: the nail pistol's, lava nails, mods' nails)
		return E (e)->vr_ags_kind - 1.0f;
	}
	// if(e.touch == spike_touch || e.touch == superspike_touch)
	t0 = E (e)->touch == G->spike_touch;
	if (!QI (t0))
	{
		t1 = QI (E (e)->touch == G->superspike_touch);
	}
	if (t0 || QF (t1))
	{
		// return QVR_AGS_NAIL;
		return qk::QVR_AGS_NAIL;
	}
	// if(e.touch == T_MissileTouch || e.touch == GrenadeTouch)
	t0 = E (e)->touch == G->T_MissileTouch;
	if (!QI (t0))
	{
		t1 = QI (E (e)->touch == G->GrenadeTouch);
	}
	if (t0 || QF (t1))
	{
		// return QVR_AGS_BLAST;
		return G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	}
	// return -1;
	return -1.0f;
}

// vr_armedgrunt_shot.qc:550
float VR_AGS_ProjDamage (Ent e, float kind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGS_ProjDamage);
	int t1 = I (87264); // (read before written on a path: the VM's slot)
	int t0;
	// if(e.touch == VR_NailPistol_SpikeTouch)
	if (E (e)->touch == G->VR_NailPistol_SpikeTouch)
	{
		// return VR_WpnDmg(e.owner, cvarh_vr_dmg_nailpistol, 9);
		return qc::VR_WpnDmg (E (e)->owner, G->cvarh_vr_dmg_nailpistol, 9.0f);
	}
	// (agbrain: the bolts' own damage, HeldProjKind)
	if (E (e)->touch == G->VR_ADGun_BoltTouch || E (e)->touch == G->VR_ADGun_PlasmaTouch)
		return E (e)->vr_adgun_dmg;
	if (E (e)->touch == G->VR_RifleLaser_Touch)
		return E (e)->vr_laser_damage;
	if (E (e)->touch == G->HIP_LaserTouch)
		return E (e)->dmg;
	if (E (e)->touch == G->ad_Touch_PlasmaProjectile)
		return G->ad_map_plasmagundmg.x;
	// if(e.touch == superspike_touch || e.touch == superlavaspike_touch)
	t0 = QI (E (e)->touch == G->superspike_touch);
	if (!t0)
	{
		t1 = QI (E (e)->touch == G->superlavaspike_touch);
	}
	if (QF (t0) || QF (t1))
	{
		// return VR_WpnDmg(e.owner, cvarh_vr_dmg_super_nail, 18);
		return qc::VR_WpnDmg (E (e)->owner, G->cvarh_vr_dmg_super_nail, 18.0f);
	}
	// if(kind == QVR_AGS_NAIL)
	if (kind == qk::QVR_AGS_NAIL)
	{
		// return VR_WpnDmg(e.owner, cvarh_vr_dmg_nail, 9);
		return qc::VR_WpnDmg (E (e)->owner, G->cvarh_vr_dmg_nail, 9.0f);
	}
	// return 110 * VR_WpnDmgScale(e.owner, cvarh_vr_dmg_rocket, 100);
	t0 = QI (110.0f * qc::VR_WpnDmgScale (E (e)->owner, G->cvarh_vr_dmg_rocket, 100.0f));
	return QF (t0);
}

// vr_armedgrunt_shot.qc:571
// What projectile `e` is to the weapon in an armed one's hands (agbrain): VR_AGS_ProjKind's, and the add-ons' that flew past
// it unseen: lava nails, crossbow bolts and the bolts of energy guns stop on it as nails do, the add-ons' grenades and
// rockets count as id's do. Not in VR_AGS_ProjKind: your own held weapon asks that one too (vr_playerdisarm.cpp).
static float HeldProjKind (Ent e)
{
	QCPP_VM ();
	const float kind = qc::VR_AGS_ProjKind (e);
	if (kind >= 0.0f)
		return kind;
	const game::Fn touch = E (e)->touch;
	if (touch == G->lavaspike_touch || touch == G->superlavaspike_touch || touch == G->VR_ADGun_BoltTouch ||
	    touch == G->VR_ADGun_PlasmaTouch || touch == G->ad_Touch_PlasmaProjectile || touch == G->VR_RifleLaser_Touch ||
	    touch == G->HIP_LaserTouch)
		return qk::QVR_AGS_NAIL;
	if (touch == G->MultiGrenadeTouch || touch == G->MultiRocketTouch || touch == G->ProximityGrenadeTouch ||
	    touch == G->PlasmaTouch)
		return G->QVR_HS_LEFT_SHOULDER_HOLSTER_; // (QVR_AGS_BLAST)
	return -1.0f;
}

void VR_AGS_ProjRoll (Ent g_, Ent p, Ent e, float kind, glm::vec3 a, glm::vec3 b)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGS_ProjRoll);
	float t1 = F (87264); // (read before written on a path: the VM's slot)
	float parts, near_, best, part, s, d, f, ternary, ternary_77517, ternary_77518, ternary_77519, len, body, dmg,
	    chance, r, t0;
	int what, ternary_77526, ternary_77527;
	// if(VR_AGS_Closest(a, b, p.origin, p.origin) > 96)
	t0 = qc::VR_AGS_Closest (a, b, E (p)->origin, E (p)->origin) > 96.0f;
	if (QI (t0))
	{
		// return;
		return;
	}
	// float parts = cvar_hget(cvarh_vr_agrunt_shotdisarm_parts);
	parts = qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_parts);
	// float near = max(0, cvar_hget(cvarh_vr_agrunt_shotdisarm_proj_near));
	near_ = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_proj_near));
	// float best = 0;
	best = 0.0f;
	// float part = 0;
	part = 0.0f;
	// float s = 0;
	s = 0.0f;
	bool approaching = false;
	// if(parts != 1)
	if (parts != 1.0f)
	{
		// d = VR_AGS_HullGap(g, p, 1, a, b, cvar_hget(cvarh_vr_agrunt_vol_shot_weapon));
		d = qc::VR_AGS_HullGap (g_, p, 1.0f, a, b, qbi::cvar_hget (G->cvarh_vr_agrunt_vol_shot_weapon));
		// f = d <= 0 ? 1 : (near > 0 ? max(0, 1 - d / near) : 0);
		if (d <= 0.0f)
		{
			ternary = 1.0f;
		}
		else
		{
			if (near_ > 0.0f)
			{
				t0 = qbi::max_ (0.0f, 1.0f - (d / near_));
				ternary_77517 = t0;
			}
			else
			{
				ternary_77517 = 0.0f;
			}
			ternary = ternary_77517;
		}
		f = ternary;
		if (f > 0.0f && OnForearmKept (g_, p, a, b, d))
			f = 0.0f;
		// f = f * cvar_hget(cvarh_vr_agrunt_shotdisarm_weapon_w);
		f = f * qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_weapon_w);
		// if(f > best) { best = f; part = 1; s = vr_ags_hs; }
		if (f > best)
		{
			best = f;
			part = 1.0f;
			s = G->vr_ags_hs;
			approaching = d > 0.0f && s >= 1.0f;
		}
		// if(parts != 0)
	}
	if (parts != 0.0f)
	{
		// d = VR_AGS_HullGap(g, p, 2, a, b, cvar_hget(cvarh_vr_agrunt_vol_shot_hand));
		d = qc::VR_AGS_HullGap (g_, p, 2.0f, a, b, qbi::cvar_hget (G->cvarh_vr_agrunt_vol_shot_hand));
		// f = d <= 0 ? 1 : (near > 0 ? max(0, 1 - d / near) : 0);
		if (d <= 0.0f)
		{
			ternary_77518 = 1.0f;
		}
		else
		{
			if (near_ > 0.0f)
			{
				t0 = qbi::max_ (0.0f, 1.0f - (d / near_));
				ternary_77519 = t0;
			}
			else
			{
				ternary_77519 = 0.0f;
			}
			ternary_77518 = ternary_77519;
		}
		f = ternary_77518;
		if (f > 0.0f && OnForearmKept (g_, p, a, b, d))
			f = 0.0f;
		// f = f * cvar_hget(cvarh_vr_agrunt_shotdisarm_hand_w);
		f = f * qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_hand_w);
		// if(f > best) { best = f; part = 2; s = vr_ags_hs; }
		if (f > best)
		{
			best = f;
			part = 2.0f;
			s = G->vr_ags_hs;
			approaching = d > 0.0f && s >= 1.0f;
		}
		// if(best <= 0)
	}
	if (best <= 0.0f)
	{
		// return;
		return;
	}
	// float len = vlen(b - a);
	len = qbi::vlen (b - a);
	// float body = hitmodel_segment(g, a, b, 0, HITCLASS_GUNS);
	body = bi::hitmodel_segment (g_, a, b, 0.0f, G->cVR_OffHand);
	// if(body >= 0 && body * len + 4 < s * len)
	if (body >= 0.0f && ((body * len) + 4.0f) < (s * len))
	{
		// return; // (its body first: that it hits)
		return;
	}
	// A nail can end this look-ahead just short of the hull. The next frame's
	// overlapping sweep sees its closest pass. Don't spend its one roll early.
	if (kind == qk::QVR_AGS_NAIL && approaching)
		return;
	// e.vr_ags_by = p;
	e.set (&qfields::vr_ags_by, p);
	// float dmg = VR_AGS_ProjDamage(e, kind);
	dmg = qc::VR_AGS_ProjDamage (e, kind);
	// float chance = VR_Disarm_ProjChance(dmg, kind, best, 1);
	chance = qc::VR_Disarm_ProjChance (dmg, kind, best, 1.0f / qc::VR_AG_DisarmResist (g_));
	// float r = random();
	r = qbi::random ();
	// vr_ags_rolls = vr_ags_rolls + 1;
	G->vr_ags_rolls = G->vr_ags_rolls + 1.0f;
	// vr_ags_last_chance = chance;
	G->vr_ags_last_chance = chance;
	// if(part == 1) { vr_ags_hits_w = vr_ags_hits_w + 1; } else { vr_ags_hits_h = vr_ags_hits_h + 1; }
	if (part == 1.0f)
	{
		G->vr_ags_hits_w = G->vr_ags_hits_w + 1.0f;
	}
	else
	{
		G->vr_ags_hits_h = G->vr_ags_hits_h + 1.0f;
		// string what = sprintf("%s on its %s%s (%s)", VR_AGS_KindName(kind), part == 1 ? "weapon" : "hand", best < 1 ? ", near" : "",
	}
	t1 = qc::VR_AGS_KindName (kind).bits ();
	if (part == 1.0f)
	{
		ternary_77526 = qstr::weapon.id ();
	}
	else
	{
		ternary_77526 = qstr::hand.id ();
	}
	if (best < 1.0f)
	{
		ternary_77527 = qstr::near_.id ();
	}
	else
	{
		ternary_77527 = qstr::empty.id ();
		// p.netname);
	}
	what = bi::sprintf (qstr::s_on_its_s_s_s, t1, ternary_77526, ternary_77527, E (p)->netname.bits ()).id ();
	// if(r >= chance)
	if (r >= chance)
	{
		// VR_AGS_Log(sprintf("%s: %.0f damage, chance %.2f, rolled %.2f: holds on", what, dmg, chance, r));
		qc::VR_AGS_Log (game::Str (QI (bi::sprintf (qstr::s_0f_damage_chance_2f_rolled, what, dmg, chance, r).bits ())));
		// VR_AG_DisarmTry(g, e.owner, VR_AG_TRY_HELD);
		qc::VR_AG_DisarmTry (g_, E (e)->owner, qk::VR_AG_TRY_HELD);
		// return;
		return;
	}
	// VR_AGS_Log(sprintf("%s: %.0f damage, chance %.2f, rolled %.2f: shot out of its hand", what, dmg, chance, r));
	qc::VR_AGS_Log (game::Str (QI (bi::sprintf (qstr::s_0f_damage_chance_2f_rolled_2, what, dmg, chance, r).bits ())));
	// vr_ags_proj_won = TRUE;
	G->vr_ags_proj_won = G->TRUE_;
	// vr_ags_proj_dir = e.velocity;
	G->vr_ags_proj_dir = E (e)->velocity;
	// vr_ags_proj_by = e.owner;
	G->vr_ags_proj_by = E (e)->owner;
	// vr_ags_proj_dmg = dmg;
	G->vr_ags_proj_dmg = dmg;
	// };
}

// vr_armedgrunt_shot.qc:633
void VR_AGS_Projectiles (Ent g_, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGS_Projectiles);
	float kind, ternary, len, body, ternary_77513, w, ternary_77518, t0, t1;
	int e;
	glm::vec3 a, b, at;
	// if(findradiusmoving(p.origin, 128 + VR_AG_LINE_REACH, 0) == world)
	if (!RadiusList::moving (E (p)->origin, 320.0f, 0.0f).next ())
	{
		// vr_ags_quiet = p; // (the throw scan's first look settled too: vr_qc_scan_share)
		G->vr_ags_quiet = p;
		// vr_ags_quiet_at = p.origin;
		G->vr_ags_quiet_at = E (p)->origin;
		// return;
		return;
	}
	// VR_AG_WeaponLine(p);
	qc::VR_AG_WeaponLine (p);
	// entity e = findradiusmoving((vr_ag_wa + vr_ag_wb) * 0.5, 128, 0);
	RadiusList inRange = RadiusList::moving ((G->vr_ag_wa + G->vr_ag_wb) * 0.5f, 128.0f, 0.0f);
	e = inRange.next ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// float kind = ((e.owner.flags & FL_CLIENT) && e.vr_ags_by != p && e.velocity != '0 0 0') ? VR_AGS_ProjKind(e) : -1;
		// (sysdmg, A Armed 3: anyone's missile, a monster's too (infighting), never its own)
		// (agregress: "its own" is its holder g's: p is the weapon prop, never a missile's owner; g's own nails and flares,
		// leaving its muzzle, shot the gun out of its hand)
		t0 = (float)((int)E (E (e)->owner)->flags & (8 | 32)) * (E (e)->owner != g_ && E (e)->owner != p);
		t1 = t0 != 0.0f;
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = qvne (E (e)->velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		}
		if (t0 && t1)
		{
			t0 = HeldProjKind (Ent (e));
			ternary = t0;
		}
		else
		{
			ternary = -1.0f;
		}
		kind = ternary;
		// (agbrain: counted or rolled for once, as it came near the grown weapon; the weapon itself met a frame later still
		// stops it: half of the nails on a hammer's haft went through)
		const bool counted = E (e)->vr_ags_by == p;
		// if(kind >= 0)
		if (kind >= 0.0f)
		{
			// vector a = e.origin - e.velocity * frametime;
			a = E (e)->origin - (E (e)->velocity * G->frametime);
			// vector b = e.origin + e.velocity * frametime;
			b = E (e)->origin + (E (e)->velocity * G->frametime);
			// float len = vlen(b - a);
			len = qbi::vlen (b - a);
			// float body = -1;
			body = -1.0f;
			// if(cvar_hget(cvarh_vr_agrunt_shotdisarm) && cvar_hget(cvarh_vr_agrunt_shotdisarm_proj))
			t0 = qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm);
			t1 = t0 != 0.0f;
			if (QI (t1))
			{
				F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_proj);
			}
			if (counted)
			{
			}
			else if (t0 && F (OFS_RETURN))
			{
				// VR_AGS_ProjRoll(g, p, e, kind, a, b);
				qc::VR_AGS_ProjRoll (g_, p, Ent (e), kind, a, b);
				// else if(cvar_hget(cvarh_vr_agrunt_shotdisarm))
			}
			else
			{
				t0 = qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm) != 0.0f;
				if (QI (t0))
				{
					// vr_ags_mp = world;
					G->vr_ags_mp = G->world;
					// vr_ags_ms = 2;
					G->vr_ags_ms = 2.0f;
					// VR_AGS_MeetOne(g, p, a, b);
					qc::VR_AGS_MeetOne (g_, p, a, b);
					// body = vr_ags_mp ? hitmodel_segment(g, a, b, 0, HITCLASS_GUNS) : -1;
					if (G->vr_ags_mp)
					{
						t0 = bi::hitmodel_segment (g_, a, b, 0.0f, G->cVR_OffHand);
						ternary_77513 = t0;
					}
					else
					{
						ternary_77513 = -1.0f;
					}
					body = ternary_77513;
					// if(vr_ags_mp && (body < 0 || body * len + 4 >= vr_ags_ms * len)) // (its body first: that it hits)
					if (G->vr_ags_mp)
					{
						t0 = body < 0.0f;
						if (!QI (t0))
						{
							t1 = ((body * len) + 4.0f) >= (G->vr_ags_ms * len);
						}
						t0 = t0 || t1;
					}
					if (G->vr_ags_mp.bits () && t0)
					{
						// e.vr_ags_by = p;
						Ent (e).set (&qfields::vr_ags_by, p);
						// vector at = a + (b - a) * vr_ags_ms;
						at = a + ((b - a) * G->vr_ags_ms);
						// float w = vr_ags_mpart == 1 ? cvar_hget(cvarh_vr_agrunt_shotdisarm_weapon_w) :
						if (G->vr_ags_mpart == 1.0f)
						{
							t0 = qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_weapon_w);
							ternary_77518 = t0;
							// cvar_hget(cvarh_vr_agrunt_shotdisarm_hand_w);
						}
						else
						{
							ternary_77518 = qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_hand_w);
						}
						w = ternary_77518;
						// VR_AGS_Add(p, VR_AGS_ProjDamage(e, kind) * VR_AGS_KindWeight(kind) * w * vr_ags_mf, e.velocity,
						F (OFS_RETURN) = qc::VR_AGS_ProjDamage (Ent (e), kind);
						t0 = F (OFS_RETURN);
						t0 = t0 * qc::VR_AGS_KindWeight (kind);
						// vr_ags_mpart, at, kind, e.owner);
						qc::VR_AGS_Add (p, (t0 * w) * G->vr_ags_mf, E (e)->velocity, G->vr_ags_mpart, at, kind, E (e)->owner);
					}
					// if(kind == QVR_AGS_NAIL && VR_AGS_Blocks(p, a, b, world, -1))
				}
			}
			t0 = kind == G->TRUE_;
			if (QI (t0))
			{
				F (OFS_RETURN) = qc::VR_AGS_Blocks (p, a, b, G->world, -1.0f);
			}
			if (t0 && F (OFS_RETURN))
			{
				// body = hitmodel_segment(g, a, b, 0, HITCLASS_GUNS);
				body = bi::hitmodel_segment (g_, a, b, 0.0f, G->cVR_OffHand);
				// if(body < 0 || vr_ags_bs * len + 0.5 <= body * len)
				t0 = body < 0.0f;
				if (!QI (t0))
				{
					t1 = ((G->vr_ags_bs * len) + 0.5f) <= (body * len);
				}
				if (t0 || t1)
				{
					// VR_AGS_Stopped(p, a + (b - a) * vr_ags_bs, kind);
					qc::VR_AGS_Stopped (p, a + ((b - a) * G->vr_ags_bs), kind);
					// remove(e);
					bi::remove (Ent (e));
				}
				// e = next;
			}
		}
		e = inRange.next ();
	}
	// }
	// };
}

// vr_armedgrunt_shot.qc:689
void VR_AGS_Show (Ent g_, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGS_Show);
	float k;
	// if(time - p.vr_ags_shown < 0.15)
	if ((G->time - E (p)->vr_ags_shown) < 0.150000006f)
	{
		// return;
		return;
	}
	// p.vr_ags_shown = time;
	p.set (&qfields::vr_ags_shown, G->time);
	// VR_AG_WeaponLine(p);
	qc::VR_AG_WeaponLine (p);
	// for(k = 0; k <= 6; k++)
	k = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(k <= 6.0f))
			break;
		// particle2(vr_ag_wa + (vr_ag_wb - vr_ag_wa) * (k / 6), '0 0 0', QVR_PARTICLE_PRESET_CONTACTSPARKS, 1);
		bi::particle2 (G->vr_ag_wa + ((G->vr_ag_wb - G->vr_ag_wa) * (k / 6.0f)),
		               glm::vec3 (0.0f, 0.0f, 0.0f),
		               G->QVR_PARTICLE_PRESET_CONTACTSPARKS_,
		               1.0f);
		// }
		k = k + 1.0f;
	}
	// VR_AGS_HandLine(g, p);
	qc::VR_AGS_HandLine (g_, p);
	// for(k = 0; k <= 3; k++)
	k = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(k <= 3.0f))
			break;
		// particle2(vr_ags_ha + (vr_ags_hb - vr_ags_ha) * (k / 3), '0 0 0', QVR_PARTICLE_PRESET_SPARKS, 1);
		bi::particle2 (G->vr_ags_ha + ((G->vr_ags_hb - G->vr_ags_ha) * (k / 3.0f)),
		               glm::vec3 (0.0f, 0.0f, 0.0f),
		               G->AID_LAVA_NAILS_,
		               1.0f);
		// }
		k = k + 1.0f;
	}
	// };
}

// vr_armedgrunt_shot.qc:710
void VR_AGS_ShotOut (Ent g_, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGS_ShotOut);
	float t0;
	// VR_AG_WeaponLine(p);
	qc::VR_AG_WeaponLine (p);
	// particle2((vr_ag_wa + vr_ag_wb) * 0.5, '0 0 60', QVR_PARTICLE_PRESET_SPARKS, 12);
	bi::particle2 ((G->vr_ag_wa + G->vr_ag_wb) * 0.5f, glm::vec3 (0.0f, 0.0f, 60.0f), G->AID_LAVA_NAILS_, 12.0f);
	// sound(g, CHAN_AUTO, sprintf("weapons/ric%g.wav", 1 + min(2, floor(random() * 3))), 1, ATTN_NORM);
	F (OFS_RETURN) = qbi::floor (qbi::random () * 3.0f);
	t0 = 1.0f + qbi::min_ (2.0f, F (OFS_RETURN));
	bi::sprintf (qstr::weapons_ric_g_wav, t0);
	qc::sound (g_, G->cVR_OffHand, game::Str (QI (F (OFS_RETURN))), 1.0f, G->TRUE_);
	// vr_ags_disarms = vr_ags_disarms + 1;
	G->vr_ags_disarms = G->vr_ags_disarms + 1.0f;
	// };
}

// vr_armedgrunt_shot.qc:720
float VR_AGS_Frame (Ent g_, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGS_Frame);
	float won, acc, chance, r, t0, t1;
	glm::vec3 dir;
	// if(!(cvar_hget(cvarh_vr_agrunt_shotdisarm) || cvar_hget(cvarh_vr_agrunt_shotdisarm_block)) || g.vr_ag_tug_pl ||
	t0 = qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm);
	if (!(t0 != 0.0f))
	{
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_block);
	}
	t1 = E (g_)->vr_ag_tug_pl.bits ();
	t0 = (!(t0 || F (OFS_RETURN))) || t1;
	if (!QI (t0))
	{
		// g.vr_ag_prop != p)
		t1 = E (g_)->vr_ag_prop != p;
	}
	if (t0 || t1)
	{
		// p.vr_ags_pend = FALSE;
		p.set (&qfields::vr_ags_pend, 0.0f);
		// return FALSE;
		return 0.0f;
	}
	// if(cvar_hget(cvarh_vr_agrunt_shotdisarm_debug) >= 2)
	t0 = qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_debug) >= 2.0f;
	if (QI (t0))
	{
		// VR_AGS_Show(g, p);
		qc::VR_AGS_Show (g_, p);
	}
	// vr_ags_proj_won = FALSE;
	G->vr_ags_proj_won = G->cVR_OffHand;
	// VR_AGS_Projectiles(g, p); // (the nails it stops even with shot disarms off: vr_agrunt_shotdisarm_block)
	qc::VR_AGS_Projectiles (g_, p);
	// if(!cvar_hget(cvarh_vr_agrunt_shotdisarm))
	t0 = qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm);
	if (!QI (t0))
	{
		// p.vr_ags_pend = FALSE;
		p.set (&qfields::vr_ags_pend, 0.0f);
		// return FALSE;
		return 0.0f;
	}
	// if(vr_ags_proj_won)
	if (G->vr_ags_proj_won != 0.0f)
	{
		// vr_ags_proj_won = FALSE;
		G->vr_ags_proj_won = G->cVR_OffHand;
		// VR_AGS_ShotOut(g, p);
		qc::VR_AGS_ShotOut (g_, p);
		// VR_AG_DisarmBy(g, vr_ags_proj_by, vr_ags_proj_dir, 150 + min(150, vr_ags_proj_dmg * 3), sprintf("shot out of its hand by a projectile, %.0f damage",
		t0 = 150.0f + qbi::min_ (150.0f, G->vr_ags_proj_dmg * 3.0f);
		// vr_ags_proj_dmg));
		bi::sprintf (qstr::shot_out_of_its_hand_by, G->vr_ags_proj_dmg);
		qc::VR_AG_DisarmBy (g_, G->vr_ags_proj_by, G->vr_ags_proj_dir, t0, game::Str (QI (F (OFS_RETURN))));
		// return TRUE;
		return G->TRUE_;
	}
	// if(!p.vr_ags_pend)
	if (!QI (E (p)->vr_ags_pend))
	{
		// return FALSE;
		return 0.0f;
	}
	// vr_ags_quiet = world; // (a roll's outcome below: the throw scan looks for itself)
	G->vr_ags_quiet = G->world;
	// float won = VR_Disarm_Roll(p, 1);
	won = qc::VR_Disarm_Roll (p, 1.0f / qc::VR_AG_DisarmResist (g_));
	// float acc = vr_disarm_acc;
	acc = G->vr_disarm_acc;
	// float chance = vr_disarm_chance;
	chance = G->vr_disarm_chance;
	// float r = vr_disarm_r;
	r = G->vr_disarm_r;
	// vector dir = vr_disarm_dir;
	dir = G->vr_disarm_dir;
	// vr_ags_rolls = vr_ags_rolls + 1;
	G->vr_ags_rolls = G->vr_ags_rolls + 1.0f;
	// vr_ags_last_acc = acc;
	G->vr_ags_last_acc = acc;
	// if(!won)
	if (!QI (won))
	{
		// VR_AGS_Log(sprintf("roll on %s: %.1f damage, chance %.2f, rolled %.2f: holds on", p.netname, acc, chance, r));
		qc::VR_AGS_Log (game::Str (
		    QI (bi::sprintf (qstr::roll_on_s_1f_damage_chance, E (p)->netname.bits (), acc, chance, r).bits ())));
		// VR_AG_DisarmTry(g, p.vr_ags_shooter, VR_AG_TRY_HELD);
		qc::VR_AG_DisarmTry (g_, E (p)->vr_ags_shooter, qk::VR_AG_TRY_HELD);
		// return FALSE;
		return 0.0f;
	}
	// VR_AGS_Log(sprintf("roll on %s: %.1f damage, chance %.2f, rolled %.2f: shot out of its hand", p.netname, acc, chance, r));
	qc::VR_AGS_Log (game::Str (
	    QI (bi::sprintf (qstr::roll_on_s_1f_damage_chance_2, E (p)->netname.bits (), acc, chance, r).bits ())));
	// VR_AGS_ShotOut(g, p);
	qc::VR_AGS_ShotOut (g_, p);
	// VR_AG_DisarmBy(g, p.vr_ags_shooter, dir, 150 + min(150, acc * 3), sprintf("shot out of its hand, %.1f damage", acc));
	t0 = 150.0f + qbi::min_ (150.0f, acc * 3.0f);
	bi::sprintf (qstr::shot_out_of_its_hand_1f, acc);
	qc::VR_AG_DisarmBy (g_, E (p)->vr_ags_shooter, dir, t0, game::Str (QI (F (OFS_RETURN))));
	// return TRUE;
	return G->TRUE_;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_AGS_Log ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGS_Log (game::Str (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_AGS_KindName ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_AGS_KindName (F (OFS_PARM0)).id ();
}
void VR_AGS_KindWeight ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGS_KindWeight (F (OFS_PARM0));
}
void VR_AGS_Closest ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGS_Closest (QV (OFS_PARM0), QV (OFS_PARM1), QV (OFS_PARM2), QV (OFS_PARM3));
}
void VR_AGS_HandLine ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGS_HandLine (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_Disarm_Add ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Disarm_Add (Ent (I (OFS_PARM0)), F (OFS_PARM1), QV (OFS_PARM2));
}
void VR_Disarm_Roll ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Disarm_Roll (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_Disarm_ProjChance ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Disarm_ProjChance (F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3));
}
void VR_AGS_HullGap ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGS_HullGap (Ent (I (OFS_PARM0)),
	                                     Ent (I (OFS_PARM1)),
	                                     F (OFS_PARM2),
	                                     QV (OFS_PARM3),
	                                     QV (OFS_PARM4),
	                                     F (OFS_PARM5));
}
void VR_AGS_MeetOne ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGS_MeetOne (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), QV (OFS_PARM2), QV (OFS_PARM3));
	QCPP_DONEG ();
}
void VR_AGS_Held ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGS_Held (Ent (I (OFS_PARM0)));
}
void VR_AGS_Meet ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGS_Meet (QV (OFS_PARM0), QV (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_AGS_Add ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGS_Add (Ent (I (OFS_PARM0)),
	                F (OFS_PARM1),
	                QV (OFS_PARM2),
	                F (OFS_PARM3),
	                QV (OFS_PARM4),
	                F (OFS_PARM5),
	                Ent (I (OFS_PARM6)));
	QCPP_DONEG ();
}
void VR_AGS_Blocks ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGS_Blocks (Ent (I (OFS_PARM0)), QV (OFS_PARM1), QV (OFS_PARM2), Ent (I (OFS_PARM3)), F (OFS_PARM4));
}
void VR_AGS_Stopped ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGS_Stopped (Ent (I (OFS_PARM0)), QV (OFS_PARM1), F (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_AGS_Shot ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGS_Shot (Ent (I (OFS_PARM0)), QV (OFS_PARM1), QV (OFS_PARM2), QV (OFS_PARM3), F (OFS_PARM4), F (OFS_PARM5));
}
void VR_AGS_Hit ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGS_Hit (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), Ent (I (OFS_PARM2)), F (OFS_PARM3));
}
void VR_AGS_ProjKind ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGS_ProjKind (Ent (I (OFS_PARM0)));
}
void VR_AGS_ProjDamage ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGS_ProjDamage (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_AGS_ProjRoll ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGS_ProjRoll (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), Ent (I (OFS_PARM2)), F (OFS_PARM3), QV (OFS_PARM4), QV (OFS_PARM5));
	QCPP_DONEG ();
}
void VR_AGS_Projectiles ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGS_Projectiles (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_AGS_Show ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGS_Show (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_AGS_ShotOut ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGS_ShotOut (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_AGS_Frame ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGS_Frame (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
}
} // namespace qct
