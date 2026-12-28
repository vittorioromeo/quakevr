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
namespace fld
{
constexpr int classname = 28;
} // namespace fld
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
constexpr int HIP_LaserTouch = 2794;
constexpr int T_MissileTouch = 2856;
constexpr int GrenadeTouch = 2873;
constexpr int ProximityGrenadeTouch = 2878;
constexpr int spike_touch = 2888;
constexpr int superspike_touch = 2889;
constexpr int VR_RifleLaser_Touch = 3545;
constexpr int VR_NailPistol_SpikeTouch = 3582;
constexpr int lavaspike_touch = 7397;
constexpr int superlavaspike_touch = 7398;
constexpr int MultiGrenadeTouch = 7708;
constexpr int MultiRocketTouch = 7711;
constexpr int PlasmaTouch = 7719;
constexpr int ad_Touch_PlasmaProjectile = 10235;
constexpr int VR_ADGun_PlasmaTouch = 19626;
constexpr int VR_ADGun_BoltTouch = 19628;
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
	if (qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_debug) != 0.0f)
	{
		// (without developer 1: a debug view)
		bi::bprint (bi::sprintf (qstr::shotdisarm_s_nl, s));
	}
}

// vr_armedgrunt_shot.qc:77
game::Str VR_AGS_KindName (float kind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGS_KindName);
	if (kind == qk::QVR_AGS_PELLET)
	{
		return qstr::pellet;
	}
	if (kind == qk::QVR_AGS_NAIL)
	{
		return qstr::nail;
	}
	if (kind == qk::QVR_AGS_LIGHTNING)
	{
		return qstr::bolt;
	}
	if (kind == qk::QVR_AGS_BLAST)
	{
		return qstr::blast;
	}
	return qstr::splash;
}

// vr_armedgrunt_shot.qc:86
float VR_AGS_KindWeight (float kind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGS_KindWeight);
	if (kind == qk::QVR_AGS_PELLET)
	{
		return qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_w_pellet);
	}
	if (kind == qk::QVR_AGS_NAIL)
	{
		return qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_w_nail);
	}
	if (kind == qk::QVR_AGS_LIGHTNING)
	{
		return qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_w_lightning);
	}
	if (kind == qk::QVR_AGS_BLAST)
	{
		return qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_w_blast);
	}
	return qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_w_splash);
}

// vr_armedgrunt_shot.qc:96
float VR_AGS_Closest (glm::vec3 a0, glm::vec3 a1, glm::vec3 b0, glm::vec3 b1)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGS_Closest);
	glm::vec3 d1 = a1 - a0;
	glm::vec3 d2 = b1 - b0;
	glm::vec3 r = a0 - b0;
	float a = qdot (d1, d1);
	float e = qdot (d2, d2);
	float f = qdot (d2, r);
	float s = 0.0f;
	float t = 0.0f;
	if ((a <= 0.00100000005f) && (e <= 0.00100000005f))
	{
		G->vr_ags_s = 0.0f;
		return qbi::vlen (r);
	}
	if (a <= 0.00100000005f)
	{
		t = qbi::min_ (1.0f, qbi::max_ (0.0f, f / e));
	}
	else
	{
		float c = qdot (d1, r);
		if (e <= 0.00100000005f)
		{
			s = qbi::min_ (1.0f, qbi::max_ (0.0f, (0.0f - c) / a));
		}
		else
		{
			float b = qdot (d1, d2);
			float den = (a * e) - (b * b);
			s = den != 0.0f ? qbi::min_ (1.0f, qbi::max_ (0.0f, ((b * f) - (c * e)) / den)) : 0.0f;
			t = ((b * s) + f) / e;
			if (t < 0.0f)
			{
				t = 0.0f;
				s = qbi::min_ (1.0f, qbi::max_ (0.0f, (0.0f - c) / a));
			}
			else if (t > 1.0f)
			{
				t = 1.0f;
				s = qbi::min_ (1.0f, qbi::max_ (0.0f, (b - c) / a));
			}
		}
	}
	G->vr_ags_s = s;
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
	glm::vec3 sh = glm::vec3 (0.0f, 0.0f, 0.0f);
	float rowed = 0.0f;
	float t0 = E (p)->vr_ag_rb;
	if (t0 != 0.0f)
	{
		bi::isragdoll (g_);
	}
	if (t0 && F (OFS_RETURN))
	{
		glm::vec3 lm = bi::ragdollpoint (g_, E (p)->vr_ag_rb - 1.0f, glm::vec3 (0.0f, 0.0f, 0.0f), 1.0f);
		if (qbi::vlen (lm - E (p)->origin) >= 3.0f)
		{
			G->vr_ags_ha = E (p)->origin;
			// vr_ags_hb = p.origin + normalize(lm - p.origin) * VR_AGS_FOREARM;
			G->vr_ags_hb = E (p)->origin + (qbi::normalize (lm - E (p)->origin) * upTo);
			return;
		}
	}
	glm::vec3 an = qc::VR_AM_Anchor (g_);
	if (G->trace_fraction != 0.0f)
	{
		qc::VR_AM_Row (E (g_)->vr_ag_kind);
		glm::vec3 l = (E (p)->vr_ag_left != 0.0f ? G->vr_am_sh_l : G->vr_am_sh_r) - G->vr_am_anchor_at;
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (g_)->angles.y);
		sh = ((an + (G->v_forward * l.x)) - (G->v_right * l.y)) + (glm::vec3 (0.0f, 0.0f, 1.0f) * l.z);
		float side = E (p)->vr_ag_left != 0.0f ? -1.0f : 1.0f;
		sh = (((sh + E (p)->origin) * 0.5f) + (glm::vec3 (0.0f, 0.0f, -0.300000012f) * G->vr_am_arm)) +
		     (G->v_right * ((side * 0.200000003f) * G->vr_am_arm));
		rowed = 1.0f;
	}
	if (!QI (rowed))
	{
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (g_)->angles.y);
		sh = (E (g_)->origin + (G->v_right * (E (p)->vr_ag_left != 0.0f ? -7.0f : 7.0f))) +
		     (glm::vec3 (0.0f, 0.0f, 1.0f) * (E (g_)->maxs.z * 0.449999988f));
	}
	qc::VR_AG_DrawnFrame (p);
	glm::vec3 d = sh - G->vr_ag_df_o;
	G->vr_ags_ha = G->vr_ag_df_o;
	// vr_ags_hb = vlen(d) > 1 ? vr_ag_df_o + normalize(d) * min(VR_AGS_FOREARM, vlen(d)) : vr_ag_df_o;
	G->vr_ags_hb = qbi::vlen (d) > 1.0f ? G->vr_ag_df_o + (qbi::normalize (d) * qbi::min_ (upTo, qbi::vlen (d)))
	                                    : G->vr_ag_df_o;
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
		gap = qc::VR_AGS_Closest (a, b, G->vr_ags_ha + up * (handLength / len), G->vr_ags_hb) - 3.5f;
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
	if (G->time < E (h)->vr_ags_cool)
	{
		return 0.0f;
	}
	float t0 = E (h)->vr_ags_acc <= 0.0f;
	if (!QI (t0))
	{
		t1 = G->time - E (h)->vr_ags_start;
		t1 = t1 > qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_window);
	}
	if (t0 || t1)
	{
		h.set (&qfields::vr_ags_acc, 0.0f);
		h.set (&qfields::vr_ags_start, G->time);
		h.set (&qfields::vr_ags_dir, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	h.set (&qfields::vr_ags_acc, E (h)->vr_ags_acc + amount);
	h.set (&qfields::vr_ags_dir, E (h)->vr_ags_dir + (qbi::normalize (dir) * amount));
	if (E (h)->vr_ags_acc >= qbi::max_ (0.00999999978f, qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_damage)))
	{
		h.set (&qfields::vr_ags_pend, 1.0f);
	}
	return 1.0f;
}

// vr_armedgrunt_shot.qc:225
float VR_Disarm_Roll (Ent h, float scale)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Disarm_Roll);
	h.set (&qfields::vr_ags_pend, 0.0f);
	float need = qbi::max_ (0.00999999978f, qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_damage));
	float acc = E (h)->vr_ags_acc;
	int t0 = QI (qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_chance));
	float chance = QF (t0) + (qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_chance_scale) * ((acc / need) - 1.0f));
	chance = qbi::min_ (qk::VR_AGS_MAX_CHANCE, qbi::max_ (0.0f, chance));
	if (scale != 1.0f)
	{
		chance = qbi::min_ (1.0f, qbi::max_ (0.0f, chance * scale));
	}
	G->vr_disarm_chance = chance;
	G->vr_disarm_r = qbi::random ();
	G->vr_disarm_acc = acc;
	G->vr_disarm_dir = E (h)->vr_ags_dir;
	h.set (&qfields::vr_ags_acc, 0.0f);
	if (G->vr_disarm_r >= chance)
	{
		h.set (&qfields::vr_ags_cool, G->time + qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_cooldown)));
		return 0.0f;
	}
	return 1.0f;
}

// vr_armedgrunt_shot.qc:252
float VR_Disarm_ProjChance (float dmg, float kind, float best, float scale)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Disarm_ProjChance);
	float ref = qbi::max_ (0.00999999978f, qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_proj_ref));
	float most = qbi::min_ (1.0f, qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_proj_max)));
	float t0 = qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_proj_chance) * dmg;
	t0 = t0 / ref;
	float chance = qbi::min_ (most, t0 * qc::VR_AGS_KindWeight (kind)) * best;
	chance = qbi::min_ (most, qbi::max_ (0.0f, chance));
	if (scale != 1.0f)
	{
		chance = qbi::min_ (1.0f, qbi::max_ (0.0f, chance * scale));
	}
	return chance;
}

// vr_armedgrunt_shot.qc:271
float VR_AGS_HullGap (Ent g_, Ent p, float part, glm::vec3 a, glm::vec3 b, float grow)
{
	QCPP_ENTERF (20243);
	float d;
	glm::vec3 v = part == 1.0f ? bi::disarmhull (p, 0.0f, a, b, grow)
	                           : bi::disarmhull (g_, E (p)->vr_ag_left != 0.0f ? 2.0f : 1.0f, a, b, grow);
	if (v.z != 0.0f)
	{
		G->vr_ags_hs = v.y;
		QSETV (OFS_RETURN, v);
		QCPP_LEAVE ();
		return F (OFS_RETURN);
	}
	if (part == 1.0f)
	{
		qc::VR_AG_WeaponLine (p);
		float t90 = qc::VR_AGS_Closest (a, b, G->vr_ag_wa, G->vr_ag_wb);
		d = t90 - G->vr_ag_wr;
	}
	else
	{
		qc::VR_AGS_HandLine (g_, p);
		d = qc::VR_AGS_Closest (a, b, G->vr_ags_ha, G->vr_ags_hb) - qk::VR_AGS_H_RADIUS;
	}
	G->vr_ags_hs = G->vr_ags_s;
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
	float ternary, ternary_77510, d, ternary_77512, ternary_77513, ternary_77514, ternary_77515;
	if (qc::VR_AGS_Closest (a, b, E (p)->origin, E (p)->origin) > 96.0f)
	{
		return;
	}
	if (G->vr_ags_exact != 0.0f)
	{
		ternary = 2.0f;
	}
	else
	{
		ternary = qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_parts);
	}
	float parts = ternary;
	if (G->vr_ags_exact != 0.0f)
	{
		ternary_77510 = 0.0f;
	}
	else
	{
		ternary_77510 = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_near));
	}
	float near_ = ternary_77510;
	if (parts != 1.0f)
	{
		if (G->vr_ags_exact != 0.0f)
		{
			ternary_77512 = 0.0f;
		}
		else
		{
			ternary_77512 = qbi::cvar_hget (G->cvarh_vr_agrunt_vol_shot_weapon);
		}
		d = qc::VR_AGS_HullGap (g_, p, 1.0f, a, b, ternary_77512);
		if ((d <= near_) && (G->vr_ags_hs < G->vr_ags_ms) && !OnForearmKept (g_, p, a, b, d))
		{
			G->vr_ags_mp = p;
			G->vr_ags_mpart = 1.0f;
			if (d <= 0.0f)
			{
				ternary_77513 = 1.0f;
			}
			else
			{
				ternary_77513 = 0.5f;
			}
			G->vr_ags_mf = ternary_77513;
			G->vr_ags_ms = G->vr_ags_hs;
		}
	}
	if (parts != 0.0f)
	{
		if (G->vr_ags_exact != 0.0f)
		{
			ternary_77514 = 0.0f;
		}
		else
		{
			ternary_77514 = qbi::cvar_hget (G->cvarh_vr_agrunt_vol_shot_hand);
		}
		d = qc::VR_AGS_HullGap (g_, p, 2.0f, a, b, ternary_77514);
		if ((d <= near_) && (G->vr_ags_hs < G->vr_ags_ms) && !OnForearmKept (g_, p, a, b, d))
		{
			G->vr_ags_mp = p;
			G->vr_ags_mpart = 2.0f;
			if (d <= 0.0f)
			{
				ternary_77515 = 1.0f;
			}
			else
			{
				ternary_77515 = 0.5f;
			}
			G->vr_ags_mf = ternary_77515;
			G->vr_ags_ms = G->vr_ags_hs;
		}
	}
}

// vr_armedgrunt_shot.qc:330
float VR_AGS_Held (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGS_Held);
	int g_ = E (p)->owner.ofs ();
	float t0 = E (g_)->vr_ag;
	float t1 = (t0 != 0.0f) && (E (g_)->health > 0.0f);
	return t0 && t1 && QCPP_ENOT (E (g_)->vr_ag_tug_pl) && ((E (g_)->vr_ag_prop == p) || (E (g_)->vr_ag_prop2 == p));
}

// vr_armedgrunt_shot.qc:337
void VR_AGS_Meet (glm::vec3 a, glm::vec3 b)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGS_Meet);
	G->vr_ags_mp = G->world;
	G->vr_ags_ms = 2.0f;
	int p = bi::find (G->world, fld::classname, qstr::vr_ag_weapon).ofs ();
	while (frame.turn () && p)
	{
		if ((qc::VR_AGS_Held (Ent (p)) != 0.0f) &&
		    (agsShotFrom.get () == 0 || E (p)->owner.ofs () != agsShotFrom.get ())) // (agregress: never the shooter's own)
		{
			qc::VR_AGS_MeetOne (E (p)->owner, Ent (p), a, b);
		}
		p = bi::find (Ent (p), fld::classname, qstr::vr_ag_weapon).ofs ();
	}
}

// vr_armedgrunt_shot.qc:353
void VR_AGS_Add (Ent p, float amount, glm::vec3 dir, float part, glm::vec3 at, float kind, Ent by)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGS_Add);
	if (amount <= 0.0f)
	{
		return;
	}
	p.set (&qfields::vr_ags_shooter, by);
	// (a shot on its weapon or hand: it turns on you)
	qc::VR_AG_DisarmTry (E (p)->owner, by, qk::VR_AG_TRY_MET);
	I (OFS_RETURN) = qc::VR_AGS_KindName (kind).id ();
	int what = bi::sprintf (qstr::s_on_its_s_s_s,
	                        F (OFS_RETURN),
	                        part == 1.0f ? qstr::weapon.id () : qstr::hand.id (),
	                        (G->vr_ags_mf < 1.0f) && (kind != qk::QVR_AGS_SPLASH) ? qstr::near_.id () : qstr::empty.id (),
	                        E (p)->netname.bits ())
	               .id ();
	if (G->vr_dv_on != 0.0f)
	{
		bi::sprintf (qstr::s_1f, what, amount);
		qc::VR_DV_Mark (p, at, qk::VR_DV_SHOT, game::Str (QI (F (OFS_RETURN))));
	}
	if (!QI (qc::VR_Disarm_Add (p, amount, dir)))
	{
		qc::VR_AGS_Log (game::Str (
		    QI (bi::sprintf (qstr::s_1f_cooling_down_2f_s, what, amount, E (p)->vr_ags_cool - G->time).bits ())));
		return;
	}
	if (part == 1.0f)
	{
		G->vr_ags_hits_w = G->vr_ags_hits_w + 1.0f;
	}
	else
	{
		G->vr_ags_hits_h = G->vr_ags_hits_h + 1.0f;
	}
	if ((part == 1.0f) && (kind != qk::QVR_AGS_SPLASH))
	{
		// (metal struck)
		bi::particle2 (at, glm::vec3 (0.0f, 0.0f, 20.0f), qk::QVR_PARTICLE_PRESET_SPARKS, 2.0f);
	}
	float t91 = qbi::max_ (0.00999999978f, qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_damage));
	qc::VR_AGS_Log (game::Str (QI (
	    bi::sprintf (qstr::s_1f_1f_of_g_in, what, amount, E (p)->vr_ags_acc, t91, G->time - E (p)->vr_ags_start).bits ())));
}

// vr_armedgrunt_shot.qc:388
float VR_AGS_Blocks (Ent xOnly, glm::vec3 a, glm::vec3 b, Ent xEnd, float xBody)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGS_Blocks);
	G->vr_ags_bp = G->world;
	if (!QI (qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_block)))
	{
		return 0.0f;
	}
	int kp = G->vr_ags_mp.ofs ();
	float kpart = G->vr_ags_mpart;
	float kf = G->vr_ags_mf;
	float ks = G->vr_ags_ms;
	G->vr_ags_exact = 1.0f;
	if (xOnly)
	{
		G->vr_ags_mp = G->world;
		G->vr_ags_ms = 2.0f;
		qc::VR_AGS_MeetOne (E (xOnly)->owner, xOnly, a, b);
	}
	else
	{
		qc::VR_AGS_Meet (a, b);
	}
	G->vr_ags_exact = 0.0f;
	float len = qbi::vlen (b - a);
	float ok = (G->vr_ags_mp.bits () && (G->vr_ags_mpart == 1.0f)) && float (G->vr_ags_mf >= 1.0f);
	if ((ok && xEnd.bits () && (xEnd == E (G->vr_ags_mp)->owner)) && ((1.0f - G->vr_ags_ms) * len) < 0.5f)
	{
		// (its body where the weapon is: the body's)
		ok = 0.0f;
	}
	if ((ok && (xBody >= 0.0f)) && ((G->vr_ags_ms * len) + 0.5f) > (xBody * len))
	{
		ok = 0.0f;
	}
	if (ok != 0.0f)
	{
		G->vr_ags_bp = G->vr_ags_mp;
		G->vr_ags_bs = G->vr_ags_ms;
	}
	G->vr_ags_mp = Ent (kp);
	G->vr_ags_mpart = kpart;
	G->vr_ags_mf = kf;
	G->vr_ags_ms = ks;
	return ok;
}

// vr_armedgrunt_shot.qc:434
void VR_AGS_Stopped (Ent p, glm::vec3 at, float kind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGS_Stopped);
	G->vr_ags_absorbed = G->vr_ags_absorbed + 1.0f;
	bi::particle2 (at, glm::vec3 (0.0f, 0.0f, 40.0f), qk::QVR_PARTICLE_PRESET_SPARKS, 4.0f);
	if ((G->time - E (p)->vr_ags_tink_at) >= 0.100000001f)
	{
		p.set (&qfields::vr_ags_tink_at, G->time);
		qc::sound (p,
		           qk::CHAN_AUTO,
		           game::Str (kind == qk::QVR_AGS_NAIL
		                          ? qstr::weapons_tink1_wav.id ()
		                          : bi::sprintf (qstr::weapons_ric_g_wav,
		                                         1.0f + qbi::min_ (2.0f, qbi::floor (qbi::random () * 3.0f)))
		                                .id ()),
		           1.0f,
		           qk::ATTN_NORM);
	}
	int t90 = qc::VR_AGS_KindName (kind).id ();
	qc::VR_AGS_Log (
	    game::Str (QI (bi::sprintf (qstr::s_stopped_on_its_weapon_s, QF (t90), E (p)->netname.bits ()).bits ())));
	if (G->vr_dv_on != 0.0f)
	{
		I (OFS_RETURN) = qc::VR_AGS_KindName (kind).id ();
		bi::sprintf (qstr::s_stopped_on_its_weapon, F (OFS_RETURN));
		qc::VR_DV_Mark (p, at, qk::VR_DV_BLOCKED, game::Str (QI (F (OFS_RETURN))));
	}
}

// vr_armedgrunt_shot.qc:451
float VR_AGS_Shot (Ent xFrom, glm::vec3 xA, glm::vec3 xB, glm::vec3 xDir, float xDamage, float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGS_Shot);
	float counts = qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm);
	float blocks = xKind == qk::QVR_AGS_PELLET && qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_block);
	// if(!(counts || blocks) || !(xFrom.flags & FL_CLIENT))
	// (sysdmg, A Armed 3: any shooter, a player or a monster (infighting): decided by the shot, not by who)
	if (!(counts || blocks) || !((int)E (xFrom)->flags & (8 | 32)))
	{
		return 0.0f;
	}
	glm::vec3 fw = G->v_forward;
	glm::vec3 rt = G->v_right;
	glm::vec3 up = G->v_up;
	int te = G->trace_ent.ofs ();
	glm::vec3 tp = G->trace_endpos;
	float tf = G->trace_fraction;
	glm::vec3 tn = G->trace_plane_normal;
	float stopped = 0.0f;
	const int outerShotFrom = agsShotFrom.get ();
	agsShotFrom.get () = xFrom.ofs (); // (agregress: the meet and the block below skip the shooter's own weapons)
	if (blocks != 0.0f)
	{
		stopped = qc::VR_AGS_Blocks (G->world, xA, xB, Ent (tf < 1.0f ? te : G->world.ofs ()), -1.0f);
	}
	if (counts != 0.0f)
	{
		qc::VR_AGS_Meet (xA, xB);
	}
	else
	{
		G->vr_ags_mp = G->world;
	}
	if (G->vr_ags_mp)
	{
		glm::vec3 at = xA + ((xB - xA) * G->vr_ags_ms);
		float w = G->vr_ags_mpart == 1.0f ? qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_weapon_w)
		                                  : qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_hand_w);
		float t0 = xDamage * qc::VR_AGS_KindWeight (xKind);
		qc::VR_AGS_Add (G->vr_ags_mp, (t0 * w) * G->vr_ags_mf, xDir, G->vr_ags_mpart, at, xKind, xFrom);
	}
	else
	{
		if ((counts && E (te)->vr_ag) && E (te)->health > 0.0f)
		{
			int t90 = qc::VR_AGS_KindName (xKind).id ();
			qc::VR_AGS_Log (game::Str (QI (bi::sprintf (qstr::s_on_its_body, QF (t90)).bits ())));
		}
	}
	if (stopped != 0.0f)
	{
		qc::VR_AGS_Stopped (G->vr_ags_bp, xA + ((xB - xA) * G->vr_ags_bs), xKind);
	}
	G->v_forward = fw;
	G->v_right = rt;
	G->v_up = up;
	G->trace_ent = Ent (te);
	G->trace_endpos = tp;
	G->trace_fraction = tf;
	G->trace_plane_normal = tn;
	agsShotFrom.get () = outerShotFrom;
	return stopped;
}

// vr_armedgrunt_shot.qc:504
float VR_AGS_Hit (Ent targ, Ent inflictor, Ent attacker, float take)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGS_Hit);
	glm::vec3 v0;
	// if(!cvar_hget(cvarh_vr_agrunt_shotdisarm) || !targ.vr_ag || !(attacker.flags & FL_CLIENT))
	// (sysdmg, A Armed 3: any shooter's hit, a monster's too, never its own)
	if (!qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm) || !E (targ)->vr_ag || !((int)E (attacker)->flags & (8 | 32)) ||
	    attacker == targ)
	{
		return 0.0f;
	}
	if (G->hit_kind == qk::QVR_HITKIND_SPLASH)
	{
		float w = qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_w_splash) *
		          qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_weapon_w);
		if (((w > 0.0f) && (E (targ)->health > 0.0f) && QCPP_ENOT (E (targ)->vr_ag_tug_pl)) &&
		    qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_parts) != 1.0f)
		{
			G->vr_ags_mf = 1.0f;
			if (E (targ)->vr_ag_prop)
			{
				v0 = E (E (targ)->vr_ag_prop)->origin - E (inflictor)->origin;
				qc::VR_AGS_Add (E (targ)->vr_ag_prop, take * w, v0, 1.0f, E (E (targ)->vr_ag_prop)->origin, qk::QVR_AGS_SPLASH, attacker);
			}
			if (E (targ)->vr_ag_prop2)
			{
				v0 = E (E (targ)->vr_ag_prop2)->origin - E (inflictor)->origin;
				qc::VR_AGS_Add (E (targ)->vr_ag_prop2,
				                take * w,
				                v0,
				                1.0f,
				                E (E (targ)->vr_ag_prop2)->origin,
				                qk::QVR_AGS_SPLASH,
				                attacker);
			}
		}
		return 0.0f;
	}
	return G->hit_kind == qk::QVR_HITKIND_SHOT;
}

// vr_armedgrunt_shot.qc:533
float VR_AGS_ProjKind (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGS_ProjKind);
	if (E (e)->vr_ags_kind > 0.0f)
	{
		// (tagged at launch: the nail pistol's, lava nails, mods' nails)
		return E (e)->vr_ags_kind - 1.0f;
	}
	if ((E (e)->touch == game::Fn (fnum::spike_touch)) || (E (e)->touch == game::Fn (fnum::superspike_touch)))
	{
		return qk::QVR_AGS_NAIL;
	}
	if ((E (e)->touch == game::Fn (fnum::T_MissileTouch)) || (E (e)->touch == game::Fn (fnum::GrenadeTouch)))
	{
		return qk::QVR_AGS_BLAST;
	}
	return -1.0f;
}

// vr_armedgrunt_shot.qc:550
float VR_AGS_ProjDamage (Ent e, float kind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGS_ProjDamage);
	if (E (e)->touch == game::Fn (fnum::VR_NailPistol_SpikeTouch))
	{
		return qc::VR_WpnDmg (E (e)->owner, G->cvarh_vr_dmg_nailpistol, 9.0f);
	}
	// (agbrain: the bolts' own damage, HeldProjKind)
	if (E (e)->touch == game::Fn (fnum::VR_ADGun_BoltTouch) || E (e)->touch == game::Fn (fnum::VR_ADGun_PlasmaTouch))
		return E (e)->vr_adgun_dmg;
	if (E (e)->touch == game::Fn (fnum::VR_RifleLaser_Touch))
		return E (e)->vr_laser_damage;
	if (E (e)->touch == game::Fn (fnum::HIP_LaserTouch))
		return E (e)->dmg;
	if (E (e)->touch == game::Fn (fnum::ad_Touch_PlasmaProjectile))
		return G->ad_map_plasmagundmg.x;
	if ((E (e)->touch == game::Fn (fnum::superspike_touch)) || (E (e)->touch == game::Fn (fnum::superlavaspike_touch)))
	{
		return qc::VR_WpnDmg (E (e)->owner, G->cvarh_vr_dmg_super_nail, 18.0f);
	}
	if (kind == qk::QVR_AGS_NAIL)
	{
		return qc::VR_WpnDmg (E (e)->owner, G->cvarh_vr_dmg_nail, 9.0f);
	}
	int t0 = QI (110.0f * qc::VR_WpnDmgScale (E (e)->owner, G->cvarh_vr_dmg_rocket, 100.0f));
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
	if (touch == game::Fn (fnum::lavaspike_touch) || touch == game::Fn (fnum::superlavaspike_touch) ||
	    touch == game::Fn (fnum::VR_ADGun_BoltTouch) || touch == game::Fn (fnum::VR_ADGun_PlasmaTouch) ||
	    touch == game::Fn (fnum::ad_Touch_PlasmaProjectile) || touch == game::Fn (fnum::VR_RifleLaser_Touch) ||
	    touch == game::Fn (fnum::HIP_LaserTouch))
		return qk::QVR_AGS_NAIL;
	if (touch == game::Fn (fnum::MultiGrenadeTouch) || touch == game::Fn (fnum::MultiRocketTouch) ||
	    touch == game::Fn (fnum::ProximityGrenadeTouch) || touch == game::Fn (fnum::PlasmaTouch))
		return 3.0f; // (QVR_AGS_BLAST)
	return -1.0f;
}

void VR_AGS_ProjRoll (Ent g_, Ent p, Ent e, float kind, glm::vec3 a, glm::vec3 b)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGS_ProjRoll);
	float d, f;
	if (qc::VR_AGS_Closest (a, b, E (p)->origin, E (p)->origin) > 96.0f)
	{
		return;
	}
	float parts = qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_parts);
	float near_ = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_proj_near));
	float best = 0.0f;
	float part = 0.0f;
	float s = 0.0f;
	bool approaching = false;
	if (parts != 1.0f)
	{
		d = qc::VR_AGS_HullGap (g_, p, 1.0f, a, b, qbi::cvar_hget (G->cvarh_vr_agrunt_vol_shot_weapon));
		f = d <= 0.0f ? 1.0f : (near_ > 0.0f ? qbi::max_ (0.0f, 1.0f - (d / near_)) : 0.0f);
		if (f > 0.0f && OnForearmKept (g_, p, a, b, d))
			f = 0.0f;
		f = f * qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_weapon_w);
		if (f > best)
		{
			best = f;
			part = 1.0f;
			s = G->vr_ags_hs;
			approaching = d > 0.0f && s >= 1.0f;
		}
	}
	if (parts != 0.0f)
	{
		d = qc::VR_AGS_HullGap (g_, p, 2.0f, a, b, qbi::cvar_hget (G->cvarh_vr_agrunt_vol_shot_hand));
		f = d <= 0.0f ? 1.0f : (near_ > 0.0f ? qbi::max_ (0.0f, 1.0f - (d / near_)) : 0.0f);
		if (f > 0.0f && OnForearmKept (g_, p, a, b, d))
			f = 0.0f;
		f = f * qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_hand_w);
		if (f > best)
		{
			best = f;
			part = 2.0f;
			s = G->vr_ags_hs;
			approaching = d > 0.0f && s >= 1.0f;
		}
	}
	if (best <= 0.0f)
	{
		return;
	}
	float len = qbi::vlen (b - a);
	float body = bi::hitmodel_segment (g_, a, b, 0.0f, qk::HITCLASS_GUNS);
	if (body >= 0.0f && ((body * len) + 4.0f) < (s * len))
	{
		// (its body first: that it hits)
		return;
	}
	// A nail can end this look-ahead just short of the hull. The next frame's
	// overlapping sweep sees its closest pass. Don't spend its one roll early.
	if (kind == qk::QVR_AGS_NAIL && approaching)
		return;
	e.set (&qfields::vr_ags_by, p);
	float dmg = qc::VR_AGS_ProjDamage (e, kind);
	float chance = qc::VR_Disarm_ProjChance (dmg, kind, best, 1.0f / qc::VR_AG_DisarmResist (g_));
	float r = qbi::random ();
	G->vr_ags_rolls = G->vr_ags_rolls + 1.0f;
	G->vr_ags_last_chance = chance;
	if (part == 1.0f)
	{
		G->vr_ags_hits_w = G->vr_ags_hits_w + 1.0f;
	}
	else
	{
		G->vr_ags_hits_h = G->vr_ags_hits_h + 1.0f;
	}
	float t1 = qc::VR_AGS_KindName (kind).bits ();
	int what = bi::sprintf (qstr::s_on_its_s_s_s,
	                        t1,
	                        part == 1.0f ? qstr::weapon.id () : qstr::hand.id (),
	                        best < 1.0f ? qstr::near_.id () : qstr::empty.id (),
	                        E (p)->netname.bits ())
	               .id ();
	if (r >= chance)
	{
		qc::VR_AGS_Log (game::Str (QI (bi::sprintf (qstr::s_0f_damage_chance_2f_rolled, what, dmg, chance, r).bits ())));
		qc::VR_AG_DisarmTry (g_, E (e)->owner, qk::VR_AG_TRY_HELD);
		return;
	}
	qc::VR_AGS_Log (game::Str (QI (bi::sprintf (qstr::s_0f_damage_chance_2f_rolled_2, what, dmg, chance, r).bits ())));
	G->vr_ags_proj_won = 1.0f;
	G->vr_ags_proj_dir = E (e)->velocity;
	G->vr_ags_proj_by = E (e)->owner;
	G->vr_ags_proj_dmg = dmg;
}

// vr_armedgrunt_shot.qc:633
void VR_AGS_Projectiles (Ent g_, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGS_Projectiles);
	float ternary, ternary_77513;
	// if(findradiusmoving(p.origin, 128 + VR_AG_LINE_REACH, 0) == world)
	if (!RadiusList::moving (E (p)->origin, 320.0f, 0.0f).next ())
	{
		// (the throw scan's first look settled too: vr_qc_scan_share)
		G->vr_ags_quiet = p;
		G->vr_ags_quiet_at = E (p)->origin;
		return;
	}
	qc::VR_AG_WeaponLine (p);
	RadiusList inRange = RadiusList::moving ((G->vr_ag_wa + G->vr_ag_wb) * 0.5f, 128.0f, 0.0f);
	int e = inRange.next ();
	while (frame.turn () && e)
	{
		// float kind = ((e.owner.flags & FL_CLIENT) && e.vr_ags_by != p && e.velocity != '0 0 0') ? VR_AGS_ProjKind(e) : -1;
		// (sysdmg, A Armed 3: anyone's missile, a monster's too (infighting), never its own)
		// (agregress: "its own" is its holder g's: p is the weapon prop, never a missile's owner; g's own nails and flares,
		// leaving its muzzle, shot the gun out of its hand)
		float t0 = (float)((int)E (E (e)->owner)->flags & (8 | 32)) * (E (e)->owner != g_ && E (e)->owner != p);
		if (t0 && (t0 != 0.0f) && qvne (E (e)->velocity, glm::vec3 (0.0f, 0.0f, 0.0f)))
		{
			t0 = HeldProjKind (Ent (e));
			ternary = t0;
		}
		else
		{
			ternary = -1.0f;
		}
		float kind = ternary;
		// (agbrain: counted or rolled for once, as it came near the grown weapon; the weapon itself met a frame later still
		// stops it: half of the nails on a hammer's haft went through)
		const bool counted = E (e)->vr_ags_by == p;
		if (kind >= 0.0f)
		{
			glm::vec3 a = E (e)->origin - (E (e)->velocity * G->frametime);
			glm::vec3 b = E (e)->origin + (E (e)->velocity * G->frametime);
			float len = qbi::vlen (b - a);
			float body = -1.0f;
			t0 = qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm);
			if (t0 != 0.0f)
			{
				F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_proj);
			}
			if (counted)
			{
			}
			else if (t0 && F (OFS_RETURN))
			{
				qc::VR_AGS_ProjRoll (g_, p, Ent (e), kind, a, b);
			}
			else
			{
				t0 = qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm) != 0.0f;
				if (QI (t0))
				{
					G->vr_ags_mp = G->world;
					G->vr_ags_ms = 2.0f;
					qc::VR_AGS_MeetOne (g_, p, a, b);
					if (G->vr_ags_mp)
					{
						t0 = bi::hitmodel_segment (g_, a, b, 0.0f, qk::HITCLASS_GUNS);
						ternary_77513 = t0;
					}
					else
					{
						ternary_77513 = -1.0f;
					}
					body = ternary_77513;
					// (its body first: that it hits)
					if (G->vr_ags_mp)
					{
						t0 = (body < 0.0f) || (((body * len) + 4.0f) >= (G->vr_ags_ms * len));
					}
					if (G->vr_ags_mp.bits () && t0)
					{
						Ent (e).set (&qfields::vr_ags_by, p);
						glm::vec3 at = a + ((b - a) * G->vr_ags_ms);
						float w = G->vr_ags_mpart == 1.0f ? qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_weapon_w)
						                                  : qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_hand_w);
						F (OFS_RETURN) = qc::VR_AGS_ProjDamage (Ent (e), kind);
						t0 = F (OFS_RETURN);
						t0 = t0 * qc::VR_AGS_KindWeight (kind);
						qc::VR_AGS_Add (p, (t0 * w) * G->vr_ags_mf, E (e)->velocity, G->vr_ags_mpart, at, kind, E (e)->owner);
					}
				}
			}
			t0 = kind == qk::QVR_AGS_NAIL;
			if (QI (t0))
			{
				F (OFS_RETURN) = qc::VR_AGS_Blocks (p, a, b, G->world, -1.0f);
			}
			if (t0 && F (OFS_RETURN))
			{
				body = bi::hitmodel_segment (g_, a, b, 0.0f, qk::HITCLASS_GUNS);
				if ((body < 0.0f) || (((G->vr_ags_bs * len) + 0.5f) <= (body * len)))
				{
					qc::VR_AGS_Stopped (p, a + ((b - a) * G->vr_ags_bs), kind);
					bi::remove (Ent (e));
				}
			}
		}
		e = inRange.next ();
	}
}

// vr_armedgrunt_shot.qc:689
void VR_AGS_Show (Ent g_, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGS_Show);
	if ((G->time - E (p)->vr_ags_shown) < 0.150000006f)
	{
		return;
	}
	p.set (&qfields::vr_ags_shown, G->time);
	qc::VR_AG_WeaponLine (p);
	float k = 0.0f;
	while (frame.turn () && (k <= 6.0f))
	{
		bi::particle2 (G->vr_ag_wa + ((G->vr_ag_wb - G->vr_ag_wa) * (k / 6.0f)),
		               glm::vec3 (0.0f, 0.0f, 0.0f),
		               qk::QVR_PARTICLE_PRESET_CONTACTSPARKS,
		               1.0f);
		k = k + 1.0f;
	}
	qc::VR_AGS_HandLine (g_, p);
	k = 0.0f;
	while (frame.turn () && (k <= 3.0f))
	{
		bi::particle2 (G->vr_ags_ha + ((G->vr_ags_hb - G->vr_ags_ha) * (k / 3.0f)),
		               glm::vec3 (0.0f, 0.0f, 0.0f),
		               qk::QVR_PARTICLE_PRESET_SPARKS,
		               1.0f);
		k = k + 1.0f;
	}
}

// vr_armedgrunt_shot.qc:710
void VR_AGS_ShotOut (Ent g_, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGS_ShotOut);
	qc::VR_AG_WeaponLine (p);
	bi::particle2 ((G->vr_ag_wa + G->vr_ag_wb) * 0.5f, glm::vec3 (0.0f, 0.0f, 60.0f), qk::QVR_PARTICLE_PRESET_SPARKS, 12.0f);
	// sound(g, CHAN_AUTO, sprintf("weapons/ric%g.wav", 1 + min(2, floor(random() * 3))), 1, ATTN_NORM);
	F (OFS_RETURN) = qbi::floor (qbi::random () * 3.0f);
	bi::sprintf (qstr::weapons_ric_g_wav, 1.0f + qbi::min_ (2.0f, F (OFS_RETURN)));
	qc::sound (g_, qk::CHAN_AUTO, game::Str (QI (F (OFS_RETURN))), 1.0f, 1.0f);
	G->vr_ags_disarms = G->vr_ags_disarms + 1.0f;
}

// vr_armedgrunt_shot.qc:720
float VR_AGS_Frame (Ent g_, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGS_Frame);
	float t0 = qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm);
	if (!(t0 != 0.0f))
	{
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_block);
	}
	if ((!(t0 || F (OFS_RETURN))) || E (g_)->vr_ag_tug_pl.bits () || (E (g_)->vr_ag_prop != p))
	{
		p.set (&qfields::vr_ags_pend, 0.0f);
		return 0.0f;
	}
	if (qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_debug) >= 2.0f)
	{
		qc::VR_AGS_Show (g_, p);
	}
	G->vr_ags_proj_won = 0.0f;
	// (the nails it stops even with shot disarms off: vr_agrunt_shotdisarm_block)
	qc::VR_AGS_Projectiles (g_, p);
	if (!QI (qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm)))
	{
		p.set (&qfields::vr_ags_pend, 0.0f);
		return 0.0f;
	}
	if (G->vr_ags_proj_won != 0.0f)
	{
		G->vr_ags_proj_won = 0.0f;
		qc::VR_AGS_ShotOut (g_, p);
		t0 = 150.0f + qbi::min_ (150.0f, G->vr_ags_proj_dmg * 3.0f);
		bi::sprintf (qstr::shot_out_of_its_hand_by, G->vr_ags_proj_dmg);
		qc::VR_AG_DisarmBy (g_, G->vr_ags_proj_by, G->vr_ags_proj_dir, t0, game::Str (QI (F (OFS_RETURN))));
		return 1.0f;
	}
	if (!QI (E (p)->vr_ags_pend))
	{
		return 0.0f;
	}
	// (a roll's outcome below: the throw scan looks for itself)
	G->vr_ags_quiet = G->world;
	float won = qc::VR_Disarm_Roll (p, 1.0f / qc::VR_AG_DisarmResist (g_));
	float acc = G->vr_disarm_acc;
	float chance = G->vr_disarm_chance;
	float r = G->vr_disarm_r;
	glm::vec3 dir = G->vr_disarm_dir;
	G->vr_ags_rolls = G->vr_ags_rolls + 1.0f;
	G->vr_ags_last_acc = acc;
	if (!QI (won))
	{
		qc::VR_AGS_Log (game::Str (
		    QI (bi::sprintf (qstr::roll_on_s_1f_damage_chance, E (p)->netname.bits (), acc, chance, r).bits ())));
		qc::VR_AG_DisarmTry (g_, E (p)->vr_ags_shooter, qk::VR_AG_TRY_HELD);
		return 0.0f;
	}
	qc::VR_AGS_Log (game::Str (
	    QI (bi::sprintf (qstr::roll_on_s_1f_damage_chance_2, E (p)->netname.bits (), acc, chance, r).bits ())));
	qc::VR_AGS_ShotOut (g_, p);
	t0 = 150.0f + qbi::min_ (150.0f, acc * 3.0f);
	bi::sprintf (qstr::shot_out_of_its_hand_1f, acc);
	qc::VR_AG_DisarmBy (g_, E (p)->vr_ags_shooter, dir, t0, game::Str (QI (F (OFS_RETURN))));
	return 1.0f;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
