// vr_revolver.cpp -- the game code of QuakeC's vr_revolver.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/items.h"
#include "decls/rogue.h"
#include "decls/vr_carry.h"
#include "decls/vr_reload.h"
#include "decls/vr_stealth.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "decls/weapons.h"
#include "gview/vr_revolver.h"
#include "game_fields.h"
#include "game_ent.h"
#include "console.h"
#include "vr_mpwpnhands.h"
#include "../vr/tunables/vr_tunables_revolver.hpp"
#include "../vr/vr_server.hpp"
#include "vr/vr_weapon_ids.h"

namespace
{
namespace fld
{
constexpr int punchangle_x = 25;
constexpr int rvh_shot_at = 2367;
constexpr int rvh_ejframes = 2386;
constexpr int rvh_ejpeak = 2385;
constexpr int rvh_fot = 2373;
constexpr int rvh_fct = 2374;
constexpr int rvh_fc = 2371;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_Revolver_Precache = 3590;
constexpr int VR_Revolver_Chambers = 3591;
constexpr int VR_Revolver_CycleStep = 3592;
constexpr int VR_RV_Wrap = 3593;
constexpr int VR_RV_Pow4 = 3594;
constexpr int VR_Revolver_Chamber = 3595;
constexpr int VR_Revolver_SetChamber = 3596;
constexpr int VR_Revolver_Count = 3597;
constexpr int VR_Revolver_Desc = 3598;
constexpr int VR_Revolver_Sync = 3599;
constexpr int VR_Revolver_CylAngle = 3600;
constexpr int VR_Revolver_Advance = 3601;
constexpr int VR_Revolver_Hand = 3602;
constexpr int VR_RV_AngleNorm = 3603;
constexpr int VR_Revolver_Frame = 3604;
constexpr int VR_Revolver_ChamberFor = 3605;
constexpr int VR_RV_Sound = 3606;
constexpr int VR_Revolver_SlugBegin = 3607;
constexpr int VR_Revolver_SlugEnd = 3608;
constexpr int VR_Revolver_SlugFrom = 3609;
constexpr int W_FireRevolver = 3610;
constexpr int VR_Revolver_Fall = 3611;
constexpr int VR_Revolver_Attack = 3612;
constexpr int VR_Revolver_Open = 3613;
constexpr int VR_Revolver_IsOut = 3614;
constexpr int VR_Revolver_Home = 3615;
constexpr int VR_Revolver_Close = 3616;
constexpr int VR_Revolver_Eject = 3617;
constexpr int VR_Revolver_EjectReady = 3618;
constexpr int VR_Revolver_LoadInto = 3619;
constexpr int VR_Revolver_FlickForce = 3620;
constexpr int VR_Revolver_FlickRate = 3621;
constexpr int VR_Revolver_ArmShare = 3622;
constexpr int VR_Revolver_SwingGuard = 3623;
constexpr int VR_Revolver_Flick = 3624;
constexpr int VR_Revolver_PushStep = 3625;
constexpr int VR_Revolver_Push = 3626;
constexpr int VR_Revolver_OtherHand = 3627;
constexpr int VR_Revolver_SpinStep = 3628;
constexpr int VR_Revolver_ReloadFrame = 3629;
constexpr int VR_Revolver_HandFrame = 3630;
constexpr int VR_Revolver_PlayerFrame = 3631;
constexpr int weapon_revolver = 3632;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a_dry_click_the_revolver_hand {58155}; // "a dry click: the revolver (hand %g) is open"
constexpr game::StrImm a_flick_0f_deg_at_0f {58167}; // "a flick (%.0f deg at %.0f deg/s)"
constexpr game::StrImm a_loose_one_by_contact {54763}; // ", a loose one by contact"
constexpr game::StrImm a_pair {58164}; // "a pair"
constexpr game::StrImm a_push_from_below_2f_m {58174}; // "a push from below (%.2f m/s)"
constexpr game::StrImm a_push_of_the_hand_2f {58180}; // "a push of the hand (%.2f m/s over %.0f cm)"
constexpr game::StrImm a_shell {54729}; // "a shell"
constexpr game::StrImm and_g {58092}; // " and %g"
constexpr game::StrImm dash {58150}; // "-"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm gunclick_wav {54712}; // "gunclick.wav"
constexpr game::StrImm l {58149}; // "L"
constexpr game::StrImm nothing {54842}; // "nothing"
constexpr game::StrImm progs_v_revolver_mdl {54147}; // "progs/v_revolver.mdl"
constexpr game::StrImm qmark {55948}; // "?"
constexpr game::StrImm revolver {58166}; // "revolver"
constexpr game::StrImm revolver_click_hand_g_chamber_g {58154}; // "revolver: click, hand %g (chamber %g: %s)\n"
constexpr game::StrImm revolver_hand_g_fired_from_v {58153}; // "revolver: hand %g fired from %v (%g left, chambers %s): %..."
constexpr game::StrImm revolver_hand_g_s_wrist_rolls {58168}; // "revolver: hand %g's wrist rolls %.0f deg/s towards the cy..."
constexpr game::StrImm revolver_s_refused_a_melee_swing {58177}; // "revolver: %s refused: a melee swing (the arm's share %.2f..."
constexpr game::StrImm revolver_the_trigger_hand_g_cocked {58157}; // "revolver: the trigger, hand %g: cocked, chamber %g under ..."
constexpr game::StrImm rv_hand {58152}; // "rv_hand"
constexpr game::StrImm s {56271}; // "S"
constexpr game::StrImm s_into_the_revolver_s_chamber {58163}; // "%s into the revolver's chamber %g%s (hand %g%s): %s, %g i..."
constexpr game::StrImm s_the_arm_s_share_2f {58178}; // "%s, the arm's share %.2f"
constexpr game::StrImm the_button {54755}; // "the button"
constexpr game::StrImm the_eject_button {58179}; // "the eject button"
constexpr game::StrImm the_ejector_rod_pushed_2f_m {58171}; // "the ejector rod pushed (%.2f m/s)"
constexpr game::StrImm the_revolver_hand_g_its_shells {58160}; // "the revolver (hand %g): its shells out by %s: %g spent, %..."
constexpr game::StrImm the_revolver_hand_g_swung_home {58159}; // "the revolver (hand %g) swung home by %s: %s, %g live"
constexpr game::StrImm the_revolver_hand_g_swung_out {58158}; // "the revolver (hand %g) swung out by %s: %s"
constexpr game::StrImm the_revolver_is_shut_swing_its {58162}; // "the revolver is shut: swing its cylinder out first"
constexpr game::StrImm the_revolver_s_chambers_are_full {58161}; // "the revolver's chambers are full"
constexpr game::StrImm the_revolver_s_chambers_are_full_2 {58165}; // "the revolver's chambers are full now"
constexpr game::StrImm the_revolver_s_cylinder_a_swipe {58175}; // "the revolver's cylinder: a swipe (%.2f m/s) right after l..."
constexpr game::StrImm the_revolver_s_cylinder_is_out {58156}; // "the revolver's cylinder is out: it doesn't fire"
constexpr game::StrImm the_revolver_s_cylinder_spun_a {58176}; // "the revolver's cylinder spun (a swipe at %.2f m/s): %.0f ..."
constexpr game::StrImm vr_derived_revolver_shot_wav {58147}; // "vr/derived/revolver_shot.wav"
constexpr game::StrImm vr_gadget_click_on_wav {58148}; // "vr/gadget_click_on.wav"
constexpr game::StrImm vr_reload_blocked_wav {54707}; // "vr/reload_blocked.wav"
constexpr game::StrImm vr_reload_full_wav {54708}; // "vr/reload_full.wav"
constexpr game::StrImm vr_reload_ssg_close_wav {54711}; // "vr/reload_ssg_close.wav"
constexpr game::StrImm vr_reload_ssg_eject_wav {54710}; // "vr/reload_ssg_eject.wav"
constexpr game::StrImm vr_reload_ssg_open_wav {54709}; // "vr/reload_ssg_open.wav"
constexpr game::StrImm weapons_guncock_wav {56970}; // "weapons/guncock.wav"
constexpr game::StrImm weapons_shotgn2_wav {56974}; // "weapons/shotgn2.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_revolver.qc:117
void VR_Revolver_Precache ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Revolver_Precache);
	bi::precache_model (qstr::progs_v_revolver_mdl);
	bi::precache_sound (qstr::weapons_shotgn2_wav);
	bi::precache_sound (qstr::weapons_guncock_wav);
	// (its shot: layered from the game's own as it loads, vr_audio.cpp)
	bi::precache_sound (qstr::vr_derived_revolver_shot_wav);
	bi::precache_sound (qstr::gunclick_wav);
	bi::precache_sound (qstr::vr_reload_ssg_open_wav);
	bi::precache_sound (qstr::vr_reload_ssg_close_wav);
	bi::precache_sound (qstr::vr_reload_ssg_eject_wav);
	bi::precache_sound (qstr::vr_gadget_click_on_wav);
}

// vr_revolver.qc:129
float VR_Revolver_Chambers ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Revolver_Chambers);
	// float() VR_Revolver_Chambers = { return RV_CHAMBERS; };
	return qk::RV_CHAMBERS;
}

// vr_revolver.qc:134
float VR_Revolver_CycleStep (float xWeapon, float xDir)
{
	const FnFrame frame (fnum::VR_Revolver_CycleStep);
	if (xDir > 0.0f)
	{
		if (xWeapon == WID_SHOTGUN)
		{
			return WID_REVOLVER;
		}
		if (!(xWeapon == WID_REVOLVER))
		{
			return qc::VR_NailPistol_CycleStep (xWeapon, xDir);
		}
		return WID_SUPER_SHOTGUN;
	}
	if (xWeapon == WID_SUPER_SHOTGUN)
	{
		return WID_REVOLVER;
	}
	if (xWeapon == WID_REVOLVER)
	{
		return WID_SHOTGUN;
	}
	return qc::VR_NailPistol_CycleStep (xWeapon, xDir);
}

// vr_revolver.qc:151
float VR_RV_Wrap (float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RV_Wrap);
	// float(float i) VR_RV_Wrap = { return i - floor(i / RV_CHAMBERS) * RV_CHAMBERS; };
	return i - (qbi::floor (i / qk::RV_CHAMBERS) * qk::RV_CHAMBERS);
}

// vr_revolver.qc:154
float VR_RV_Pow4 (float i)
{
	const FnFrame frame (fnum::VR_RV_Pow4);
	if (i <= 0.0f)
	{
		return 1.0f;
	}
	if (i == 1.0f)
	{
		return 4.0f;
	}
	if (i == 2.0f)
	{
		return 16.0f;
	}
	if (i == 3.0f)
	{
		return 64.0f;
	}
	if (i == 4.0f)
	{
		return 256.0f;
	}
	return 1024.0f;
}

// vr_revolver.qc:165
float VR_Revolver_Chamber (Ent r, float i)
{
	const FnFrame frame (fnum::VR_Revolver_Chamber);
	float t0 = E (r)->wi_rv;
	float d = qbi::floor (t0 / qc::VR_RV_Pow4 (qc::VR_RV_Wrap (i)));
	return d - (qbi::floor (d / 4.0f) * 4.0f);
}

// vr_revolver.qc:171
void VR_Revolver_SetChamber (Ent r, float i, float xState)
{
	const FnFrame frame (fnum::VR_Revolver_SetChamber);
	i = qc::VR_RV_Wrap (i);
	float t0 = E (r)->wi_rv;
	float t1 = xState - qc::VR_Revolver_Chamber (r, i);
	r.set (&qfields::wi_rv, t0 + (t1 * qc::VR_RV_Pow4 (i)));
}

// vr_revolver.qc:178
float VR_Revolver_Count (Ent r, float xState)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Revolver_Count);
	float n = 0.0f;
	float i = 0.0f;
	while (frame.turn () && (i < qk::RV_CHAMBERS))
	{
		if (qc::VR_Revolver_Chamber (r, i) == xState)
		{
			n = n + 1.0f;
		}
		i = i + 1.0f;
	}
	return n;
}

// vr_revolver.qc:189
Str VR_Revolver_Desc (Ent r)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Revolver_Desc);
	int ternary, ternary_77504;
	int s = qstr::empty.id ();
	float k = 0.0f;
	while (frame.turn () && (k < qk::RV_CHAMBERS))
	{
		float c = qc::VR_Revolver_Chamber (r, E (r)->wi_rv_at + k);
		if (c == 1.0f)
		{
			ternary = qstr::l.id ();
		}
		else
		{
			if (c == 2.0f)
			{
				ternary_77504 = qstr::s.id ();
			}
			else
			{
				ternary_77504 = qstr::dash.id ();
			}
			ternary = ternary_77504;
		}
		s = bi::strcat (Str (s), Str (ternary)).id ();
		k = k + 1.0f;
	}
	return Str (s);
}

// vr_revolver.qc:203
void VR_Revolver_Sync (Ent r, float xLive)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Revolver_Sync);
	float k, i;
	xLive = qbi::max_ (0.0f, qbi::min_ (qk::RV_CHAMBERS, xLive));
	float live = qc::VR_Revolver_Count (r, 1.0f);
	float pass = 0.0f;
	while (frame.turn () && (pass < 2.0f) && (live < xLive))
	{
		k = 1.0f;
		while (frame.turn () && (k <= qk::RV_CHAMBERS) && (live < xLive))
		{
			i = qc::VR_RV_Wrap (E (r)->wi_rv_at + k);
			if (qc::VR_Revolver_Chamber (r, i) == (pass * 2.0f))
			{
				qc::VR_Revolver_SetChamber (r, i, 1.0f);
				live = live + 1.0f;
			}
			k = k + 1.0f;
		}
		pass = pass + 1.0f;
	}
	k = qk::RV_CHAMBERS;
	while (frame.turn () && (k >= 1.0f) && (live > xLive))
	{
		i = qc::VR_RV_Wrap (E (r)->wi_rv_at + k);
		if (qc::VR_Revolver_Chamber (r, i) == 1.0f)
		{
			qc::VR_Revolver_SetChamber (r, i, 0.0f);
			live = live + -1.0f;
		}
		k = k + -1.0f;
	}
}

// vr_revolver.qc:232
float VR_Revolver_CylAngle (Ent r)
{
	const FnFrame frame (fnum::VR_Revolver_CylAngle);
	// float(entity r) VR_Revolver_CylAngle = { return -60 * r.wi_rv_at + r.wi_rv_ofs; };
	return (-60.0f * E (r)->wi_rv_at) + E (r)->wi_rv_ofs;
}

// vr_revolver.qc:236
void VR_Revolver_Advance (Ent r)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Revolver_Advance);
	r.set (&qfields::wi_rv_at, qc::VR_RV_Wrap (E (r)->wi_rv_at + 1.0f));
	// r.wi_rv_ofs = 0; (closed, a line-up turn still under way goes on from where it is: VR_Revolver_LineUp)
	if (E (r)->wi_rv_open != 0.0f)
	{
		r.set (&qfields::wi_rv_ofs, 0.0f);
	}
	r.set (&qfields::wi_rv_spin, 0.0f);
}

// vr_revolver.qc:244
Ent VR_Revolver_Hand (Ent p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Revolver_Hand);
	int ternary;
	if (xHand == qk::cVR_OffHand)
	{
		ternary = E (p)->vr_rv_h2.ofs ();
	}
	else
	{
		ternary = E (p)->vr_rv_h.ofs ();
	}
	int h = ternary;
	if (!h)
	{
		h = bi::spawn ().ofs ();
		Ent (h).set (&qfields::classname, qstr::rv_hand);
		Ent (h).set (&qfields::owner, p);
		if (xHand == qk::cVR_OffHand)
		{
			p.set (&qfields::vr_rv_h2, Ent (h));
			return Ent (h);
		}
		// if(xHand == cVR_OffHand) { p.vr_rv_h2 = h; } else { p.vr_rv_h = h; }
		p.set (&qfields::vr_rv_h, Ent (h));
	}
	return Ent (h);
}

// vr_revolver.qc:257
float VR_RV_AngleNorm (float a)
{
	const FnFrame frame (fnum::VR_RV_AngleNorm);
	a = a - (qbi::floor (a / 360.0f) * 360.0f);
	if (a > 180.0f)
	{
		return a - 360.0f;
	}
	return a;
}

// vr_revolver.qc:267
float VR_Revolver_Frame (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Revolver_Frame);
	G->vr_rv_port = xHand == qk::VR_HAND_FIELD ? self->loadportpos : self->offloadportpos;
	glm::vec3 ax = xHand == qk::VR_HAND_FIELD ? self->loadportaxis : self->offloadportaxis;
	bi::makevectors (
	    (self->handrot * float (xHand != qk::cVR_OffHand)) + (self->offhandrot * float (xHand == qk::cVR_OffHand)));
	glm::vec3 ternary_77509 = qveq (ax, glm::vec3 (0.0f, 0.0f, 0.0f)) ? G->v_forward : qbi::normalize (ax);
	G->vr_rv_axis = ternary_77509;
	G->vr_rv_up = qbi::normalize (G->v_up - (G->vr_rv_axis * qdot (G->v_up, G->vr_rv_axis)));
	G->vr_rv_left = qc::VR_Cross (G->vr_rv_up, G->vr_rv_axis);
	// if(xHand == cVR_OffHand) (propguns: a gun not in a hand worked on it is not mirrored: reloadFreeRevolverFrame)
	if (xHand == qk::cVR_OffHand && !qc::reloadFreeGunOnNow ())
	{
		// (the model's +y: the gun mirrored in the off hand)
		G->vr_rv_left = glm::vec3 (0.0f, 0.0f, 0.0f) - G->vr_rv_left;
	}
	return qvne (ax, glm::vec3 (0.0f, 0.0f, 0.0f)) &&
	       (qbi::vlen (G->vr_rv_port - ((self->handpos * float (xHand != qk::cVR_OffHand)) +
	                                    (self->offhandpos * float (xHand == qk::cVR_OffHand)))) < 64.0f);
}

// vr_revolver.qc:284
float VR_Revolver_ChamberFor (Ent self, float xGunHand, Ent r, glm::vec3 xAt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Revolver_ChamberFor);
	float i;
	float best = -1.0f;
	float bestOff = 1000.0f;
	glm::vec3 d = glm::vec3 (0.0f, 0.0f, 0.0f);
	if (qc::VR_Revolver_Frame (self, xGunHand) != 0.0f)
	{
		d = xAt - G->vr_rv_port;
		d = d - (G->vr_rv_axis * qdot (d, G->vr_rv_axis));
	}
	if (qbi::vlen (d) < 0.100000001f)
	{
		i = 1.0f;
		while (frame.turn () && (i <= qk::RV_CHAMBERS))
		{
			if (qc::VR_Revolver_Chamber (r, E (r)->wi_rv_at + i) == 0.0f)
			{
				return qc::VR_RV_Wrap (E (r)->wi_rv_at + i);
			}
			i = i + 1.0f;
		}
		return -1.0f;
	}
	float a = bi::atan2 (qdot (d, G->vr_rv_up), qdot (d, G->vr_rv_left)) * 57.2957802f;
	float t1 = qc::VR_Revolver_CylAngle (r);
	float turn = t1 + (E (r)->wi_rv_open != 0.0f ? qk::RV_SWING : 0.0f);
	i = 0.0f;
	while (frame.turn () && (i < qk::RV_CHAMBERS))
	{
		if (qc::VR_Revolver_Chamber (r, i) != 0.0f)
		{
		}
		else
		{
			float off = qbi::fabs (qc::VR_RV_AngleNorm (((90.0f + (60.0f * i)) + turn) - a));
			if (off < bestOff)
			{
				bestOff = off;
				best = i;
			}
		}
		i = i + 1.0f;
	}
	return best;
}

// vr_revolver.qc:328
void VR_RV_Sound (Ent p, float xChannel, Str xSample, float xVolume, float xPitch)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RV_Sound);
	float v = xVolume * qbi::cvar_hget (G->cvarh_vr_reload_volume);
	if (v > 0.0f)
	{
		// sound_pitch(p, xChannel, xSample, min(1, v), ATTN_NORM, xPitch + crandom() * 2);
		qc::sound_pitch (p, xChannel, xSample, qbi::min_ (1.0f, v), 1.0f, xPitch + (qc::crandom () * 2.0f));
	}
}

// vr_revolver.qc:340
void VR_Revolver_SlugBegin (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Revolver_SlugBegin);
	float base = qc::VR_WpnDmg (self, G->cvarh_vr_dmg_revolver, 15.0f);
	G->vr_pellet_damage = base *
	                      (1.0f + (qbi::random () *
	                               qbi::max_ (0.0f, qbi::min_ (1.0f, qbi::cvar_hget (G->cvarh_vr_revolver_dmg_random)))));
	if ((float)((int)self->flags & (int)qk::FL_CLIENT) != 0.0f)
	{
		G->vr_pellet_heavy_mult = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_revolver_heavy_mult));
		G->vr_pellet_heavy_health = qbi::cvar_hget (G->cvarh_vr_revolver_heavy_health);
		// (head pops: vr_decap.qc)
		G->vr_decap_weapon = qk::QVR_DECAP_REVOLVER;
	}
	G->vr_pellet_last = 0.0f;
	G->vr_pellet_last_ent = G->world;
}

// vr_revolver.qc:354
void VR_Revolver_SlugEnd ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Revolver_SlugEnd);
	G->vr_decap_weapon = 0.0f;
	G->vr_pellet_damage = 0.0f;
	G->vr_pellet_heavy_mult = 0.0f;
	G->vr_pellet_heavy_health = 0.0f;
}

// vr_revolver.qc:364
void VR_Revolver_SlugFrom (glm::vec3 xFrom, glm::vec3 xDir, float xRange)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Revolver_SlugFrom);
	qc::VR_DamageCredit_FromHand (G->self, G->self, qk::cVR_MainHand);
	qc::VR_Hit_Begin (qk::QVR_HITKIND_SHOT, qk::cVR_MainHand, glm::vec3 (0.0f, 0.0f, 0.0f), xDir);
	G->vr_tracer_hand = qk::cVR_MainHand;
	G->vr_tracer_from = xFrom;
	qc::VR_Revolver_SlugBegin (game::self ());
	qc::FireBulletsImpl (1.0f, xDir, glm::vec3 (0.0f, 0.0f, 0.0f), xFrom, xRange, 0.0f);
	G->vr_rv_lastdmg = G->vr_pellet_last;
	G->vr_rv_lastpart = G->vr_pellet_last_part;
	G->vr_rv_lasthit = G->vr_pellet_last_ent;
	qc::VR_Revolver_SlugEnd ();
	qc::VR_Hit_End ();
}

// vr_revolver.qc:381
void W_FireRevolver (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::W_FireRevolver);
	int ternary;
	if (qc::getCurrentAmmoOrClip (game::self (), xHand) < 1.0f)
	{
		return;
	}
	float client = (float)((int)E (G->self)->flags & (int)qk::FL_CLIENT) != 0.0f;
	G->vr_rv_bot_slugs = G->vr_rv_bot_slugs + (client && !E (G->self)->ishuman);
	float vol = qbi::max_ (0.0f, qbi::min_ (4.0f, qbi::cvar_hget (G->cvarh_vr_revolver_volume)));
	float t3 = (xHand != qk::cVR_OffHand) + (qk::CHAN_WEAPON2 * (xHand == qk::cVR_OffHand));
	qc::sound_pitch (G->self, t3, qstr::vr_derived_revolver_shot_wav, vol, qk::ATTN_NORM, 100.0f + (qc::crandom () * 3.0f));
	qc::delAmmoOrClipAndUpdateCounter (game::self (), xHand, qk::AID_SHELLS, 1.0f);
	int rec = qc::VRGetEntWeaponInst (G->self, xHand).ofs ();
	if (client && QF (rec))
	{
		qc::VR_Revolver_SetChamber (Ent (rec), E (rec)->wi_rv_at, 2.0f);
	}
	qc::VR_Revolver_SlugBegin (game::self ());
	// (radians: small, its tangent)
	float k = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_revolver_spread)) * 0.0174532998f;
	qc::FireBullets (xHand, 1.0f, qc::VRGetWeaponFireRotFwd (game::self (), xHand), glm::vec3 (1.0f, 1.0f, 0.0f) * k);
	qc::VR_Revolver_SlugEnd ();
	game::self ().set (&qfields::effects, (float)((int)E (G->self)->effects | (int)qk::EF_MUZZLEFLASH));
	QSETF (G->self, fld::punchangle_x, 244236, -4.0f);
	// VR: its drawn kick and muzzle flash (vr_weaponfx.cpp; slot 38's Recoil, Flash)
	qc::VR_WeaponFired (game::self (), xHand);
	qc::VRGunHaptic (game::self (), xHand, 0.159999996f, 50.0f, 1.0f);
	bi::particle2 ((E (G->self)->muzzlepos * float (xHand != qk::cVR_OffHand)) +
	                   (E (G->self)->offmuzzlepos * float (xHand == qk::cVR_OffHand)),
	               glm::vec3 (0.0f, 0.0f, 0.0f),
	               qk::QVR_PARTICLE_PRESET_GUNSMOKE,
	               2.0f);
	if (client != 0.0f)
	{
		int h = qc::VR_Revolver_Hand (G->self, xHand).ofs ();
		Ent (h).set (&qfields::rvh_smoke, G->time + 0.25f);
		G->vr_rv_shots = G->vr_rv_shots + 1.0f;
		G->vr_rv_lastdmg = G->vr_pellet_last;
		G->vr_rv_lastpart = G->vr_pellet_last_part;
		G->vr_rv_lasthit = G->vr_pellet_last_ent;
	}
	if (qbi::cvar_hget (G->cvarh_vr_debug_shots) != 0.0f)
	{
		glm::vec3 v6 = (E (G->self)->muzzlepos * float (xHand != qk::cVR_OffHand)) +
		               (E (G->self)->offmuzzlepos * float (xHand == qk::cVR_OffHand));
		int t4 = QI (qc::getCurrentAmmoOrClip (game::self (), xHand));
		if (rec)
		{
			float t5 = qc::VR_Revolver_Desc (Ent (rec)).bits ();
			ternary = QI (t5);
		}
		else
		{
			ternary = qstr::qmark.id ();
		}
		bi::dprint (bi::sprintf (qstr::revolver_hand_g_fired_from_v,
		                         xHand,
		                         v6,
		                         t4,
		                         ternary,
		                         G->vr_pellet_last,
		                         G->vr_pellet_last_ent ? E (G->vr_pellet_last_ent)->classname.id () : qstr::nothing.id (),
		                         G->vr_pellet_last_part));
	}
}

// vr_revolver.qc:429
void VR_Revolver_Fall (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Revolver_Fall);
	int ternary_77503;
	int h = qc::VR_Revolver_Hand (G->self, xHand).ofs ();
	int rec = qc::VRGetEntWeaponInst (G->self, xHand).ofs ();
	Ent (h).set (&qfields::rvh_fire_at, 0.0f);
	int t0 = QCPP_ADDRESS (h, fld::rvh_shot_at, 244316);
	QCPP_STOREP (t0, QI (G->time));
	if (rec)
	{
		t0 = QI (qc::VR_Revolver_Chamber (Ent (rec), E (rec)->wi_rv_at) == 1.0f);
	}
	if (QF (rec) && QF (t0) && (qc::getCurrentAmmoOrClip (game::self (), xHand) >= 1.0f))
	{
		game::self ().set (&qfields::show_hostile, G->time + 1.0f);
		// QVR: heard by its loudness (vr_stealth.qc)
		qc::VR_Stealth_Shot (G->self, WID_REVOLVER);
		qc::RuneApplyBlackNoise (G->self);
		qc::SuperDamageSound (game::self ());
		qc::W_FireRevolver (xHand);
		return;
	}
	qc::sound (G->self,
	           (qk::CHAN_HAND * (xHand != qk::cVR_OffHand)) + (qk::CHAN_HAND2 * (xHand == qk::cVR_OffHand)),
	           qstr::gunclick_wav,
	           1.0f,
	           qk::ATTN_NORM);
	qc::VRGunHaptic (game::self (), xHand, 0.0299999993f, 180.0f, 0.400000006f);
	G->vr_rv_dry = G->vr_rv_dry + 1.0f;
	if (qbi::cvar_hget (G->cvarh_vr_debug_shots) != 0.0f)
	{
		float ternary = rec ? E (rec)->wi_rv_at : -1.0f;
		if (rec)
		{
			float t3 = qc::VR_Revolver_Desc (Ent (rec)).bits ();
			ternary_77503 = QI (t3);
		}
		else
		{
			ternary_77503 = qstr::qmark.id ();
		}
		bi::dprint (bi::sprintf (qstr::revolver_click_hand_g_chamber_g, xHand, ternary, ternary_77503));
	}
}

// vr_revolver.qc:458
void VR_Revolver_Attack (float xHand, float, int xOutAttackFinished)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Revolver_Attack);
	int h = qc::VR_Revolver_Hand (G->self, xHand).ofs ();
	// (hasted, full auto: VR_Haste_FullAuto)
	float t0 = E (h)->rvh_rearm;
	float t1 = (t0 != 0.0f) && !qc::VR_Haste_FullAuto (G->self);
	if (t0 && t1)
	{
		return;
	}
	Ent (h).set (&qfields::rvh_rearm, 1.0f);
	int rec = qc::VRGetEntWeaponInst (G->self, xHand).ofs ();
	if (QCPP_ENOT (rec) || (E (h)->rvh_fire_at > 0.0f))
	{
		return;
	}
	if (E (rec)->wi_rv_open != 0.0f)
	{
		if (qc::VR_FlatPlay (G->self) != 0.0f)
		{
			qc::sound (G->self,
			           (qk::CHAN_HAND * (xHand != qk::cVR_OffHand)) + (qk::CHAN_HAND2 * (xHand == qk::cVR_OffHand)),
			           qstr::gunclick_wav,
			           1.0f,
			           qk::ATTN_NORM);
			QCPP_STOREP (xOutAttackFinished, QI (G->time + 0.5f));
			qc::VR_Reload_Log (Str (Str (QI (bi::sprintf (qstr::a_dry_click_the_revolver_hand, xHand).bits ()))));
			return;
		}
		qc::VR_Reload_Log (qstr::the_revolver_s_cylinder_is_out);
		return;
	}
	float cool = qbi::max_ (0.0500000007f, qbi::cvar_hget (G->cvarh_vr_revolver_cooldown));
	float t90 = qc::RuneApplyHell (cool, G->self);
	QCPP_STOREP (xOutAttackFinished, QI (G->time + t90));
	qc::VR_Revolver_Advance (Ent (rec));
	// (the hammer cocked)
	qc::VRSetWeaponFrame (game::self (), xHand, 1.0f);
	float cock = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_revolver_cock_time));
	Ent (h).set (&qfields::rvh_fire_at, G->time + cock);
	if (qbi::cvar_hget (G->cvarh_vr_debug_shots) >= 2.0f)
	{
		int t91 = qc::VR_Revolver_Desc (Ent (rec)).id ();
		bi::dprint (bi::sprintf (qstr::revolver_the_trigger_hand_g_cocked, xHand, E (rec)->wi_rv_at, QF (t91)));
	}
	if (cock <= 0.0f)
	{
		qc::VR_Revolver_Fall (xHand);
	}
}

// vr_revolver.qc:506
void VR_Revolver_Open (float xHand, Ent r, Str xHow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Revolver_Open);
	int h = qc::VR_Revolver_Hand (G->self, xHand).ofs ();
	r.set (&qfields::wi_rv_open, 1.0f);
	r.set (&qfields::wi_rv_spin, 0.0f);
	r.set (&qfields::wi_rv_ofs, 0.0f);
	Ent (h).set (&qfields::rvh_toggled, G->time);
	Ent (h).set (&qfields::rvh_ejframes, 0.0f);
	Ent (h).set (&qfields::rvh_ejpeak, 0.0f);
	Ent (h).set (&qfields::rvh_ejrun, 0.0f);
	qc::VR_RV_Sound (G->self,
	                 (xHand != qk::cVR_OffHand) + (qk::CHAN_WEAPON2 * (xHand == qk::cVR_OffHand)),
	                 qstr::vr_reload_ssg_open_wav,
	                 0.899999976f,
	                 135.0f);
	qc::VR_Reload_Haptic (G->self, xHand, 0.0599999987f, 90.0f, 0.800000012f);
	G->vr_rv_opened = G->vr_rv_opened + 1.0f;
	G->vr_rv_lasthow = xHow;
	int t90 = qc::VR_Revolver_Desc (r).id ();
	qc::VR_Reload_Log (Str (Str (QI (bi::sprintf (qstr::the_revolver_hand_g_swung_out, xHand, xHow, QF (t90)).bits ()))));
}

// vr_revolver.qc:522
float VR_Revolver_IsOut (Ent r)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Revolver_IsOut);
	return (r != G->world) && E (r)->wi_rv_open;
}

// rvreload (his words 2026-12-01: "Interrupting the flatscreen revolver reload by firing seems to sometimes leave it in an
// inconsistent state"): flat-screen play's reload fills the chambers its drawn hand reaches (VR_Revolver_ChamberFor), so a
// reload cut short by a shot left its rounds anywhere on the cylinder, and the counter (the clip) said N while the trigger
// clicked on empty chambers first, the rounds firing pulls later. A flat-screen player's cylinder swings home with its live
// rounds lined up behind the hammer: the next N pulls fire them, one a pull, as the counter says (the cylinder turned to
// the longest run of live chambers, a straggler swapped into the chamber after it). VR keeps the chambers the hand chose
// (the clicks a real revolver gives). Every flat close goes through here: Close and Home.
// Returns the drawn turn still to go (degrees, the cylinder's wi_rv_ofs once home): the turn is drawn, not snapped (his
// note 2026-12-01: the drawn cylinder jumped up to 180 degrees as it closed); VR_Revolver_SpinStep winds it down to 0
// over vr_revolver_lineup_turn_time a half turn. 0: no turn (VR, nothing live, already lined up).
static float VR_Revolver_LineUp (int r)
{
	QCPP_VM ();
	if (!r || !qc::VR_FlatPlay (Ent (G->self)))
	{
		return 0.0f;
	}
	const int n = static_cast<int> (qc::VR_Revolver_Chambers ());
	const int live = static_cast<int> (qc::VR_Revolver_Count (Ent (Ent (r)), 1.0f));
	if (live <= 0)
	{
		return 0.0f;
	}
	const int at0 = static_cast<int> (E (r)->wi_rv_at);
	int bestAt = at0, bestRun = -1;
	for (int k = 0; k < n; k++) // (the chamber under the hammer now first: a lined-up cylinder doesn't turn)
	{
		const int a = (at0 + k) % n;
		int run = 0;
		while (run < n && qc::VR_Revolver_Chamber (Ent (Ent (r)), static_cast<float> (a + 1 + run)) == 1.0f)
		{
			run++;
		}
		if (run > bestRun)
		{
			bestRun = run;
			bestAt = a;
		}
	}
	Ent (r).set (&qfields::wi_rv_at, static_cast<float> (bestAt));
	// The stragglers (live rounds past an empty or spent chamber): each swapped into the first chamber after the run.
	for (int k = bestRun + 1; k <= live; k++)
	{
		const float to = static_cast<float> (bestAt + k);
		const float was = qc::VR_Revolver_Chamber (Ent (Ent (r)), to);
		for (int j = live + 1; j <= n && was != 1.0f; j++)
		{
			const float from = static_cast<float> (bestAt + j);
			if (qc::VR_Revolver_Chamber (Ent (Ent (r)), from) == 1.0f)
			{
				qc::VR_Revolver_SetChamber (Ent (Ent (r)), from, was);
				qc::VR_Revolver_SetChamber (Ent (Ent (r)), to, 1.0f);
				break;
			}
		}
	}
	// The drawn angle (VR_Revolver_CylAngle: -60 * at + ofs) kept as it was: the new chamber's turn made up by the offset,
	// the short way round (at most half a turn).
	float turn = E (r)->wi_rv_ofs + 60.0f * static_cast<float> (bestAt - at0);
	while (turn > 180.0f)
	{
		turn -= 360.0f;
	}
	while (turn < -180.0f)
	{
		turn += 360.0f;
	}
	if (qvr::vr_revolver_lineup_turn_time.value <= 0.0f)
	{
		turn = 0.0f;
	}
	if (bestAt != at0 || bestRun < live)
	{
		Con_DPrintf (
		    "revolver: lined up for flat-screen play: chamber %d under the hammer (was %d), %d live, %d moved, "
		    "turning %.1f deg\n",
		    bestAt,
		    at0,
		    live,
		    live - bestRun,
		    turn);
	}
	return turn;
}

// vr_revolver.qc:528
void VR_Revolver_Home (Ent r)
{
	const float turn = VR_Revolver_LineUp (r.ofs ());
	const FnFrame frame (fnum::VR_Revolver_Home);
	r.set (&qfields::wi_rv_open, 0.0f);
	r.set (&qfields::wi_rv_spin, 0.0f);
	// r.wi_rv_ofs = 0; (or the line-up's turn still to draw)
	r.set (&qfields::wi_rv_ofs, turn);
}

// vr_revolver.qc:536
void VR_Revolver_Close (float xHand, Ent r, Str xHow)
{
	const float turn = VR_Revolver_LineUp (r.ofs ());
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Revolver_Close);
	int h = qc::VR_Revolver_Hand (G->self, xHand).ofs ();
	r.set (&qfields::wi_rv_open, 0.0f);
	r.set (&qfields::wi_rv_spin, 0.0f);
	// r.wi_rv_ofs = 0; (or the line-up's turn still to draw)
	r.set (&qfields::wi_rv_ofs, turn);
	Ent (h).set (&qfields::rvh_toggled, G->time);
	qc::VR_RV_Sound (G->self,
	                 (xHand != qk::cVR_OffHand) + (qk::CHAN_WEAPON2 * (xHand == qk::cVR_OffHand)),
	                 qstr::vr_reload_ssg_close_wav,
	                 1.0f,
	                 125.0f);
	qc::VR_Reload_Haptic (G->self, xHand, 0.0799999982f, 60.0f, 1.0f);
	G->vr_rv_closed = G->vr_rv_closed + 1.0f;
	G->vr_rv_lasthow = xHow;
	float t2 = qc::VR_Revolver_Desc (r).bits ();
	float t90 = qc::VR_Revolver_Count (r, 1.0f);
	qc::VR_Reload_Log (Str (Str (QI (bi::sprintf (qstr::the_revolver_hand_g_swung_home, xHand, xHow, t2, t90).bits ()))));
}

// vr_revolver.qc:560
void VR_Revolver_Eject (float xHand, Ent r, Str xHow, glm::vec3 xPush)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Revolver_Eject);
	const Ent self = game::self ();
	float spent, keep, live, ternary, c, ternary_77511, i, a, t0, t1, t3;
	int h, s;
	glm::vec3 at, from, v6, v9, v10;
	h = qc::VR_Revolver_Hand (G->self, xHand).ofs ();
	spent = qc::VR_Revolver_Count (r, 2.0f);
	t0 = G->vr_rv_keep_live != 0.0f;
	if (!QI (t0))
	{
		t0 = qbi::cvar_hget (G->cvarh_vr_revolver_spent_first);
		t0 = t0 && (spent > 0.0f);
	}
	keep = G->vr_rv_keep_live || t0;
	if (keep != 0.0f)
	{
		ternary = 0.0f;
	}
	else
	{
		ternary = qc::VR_Revolver_Count (r, 1.0f);
	}
	live = ternary;
	if (keep != 0.0f)
	{
		c = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(c < qk::RV_CHAMBERS))
				goto s244631;
			t0 = qc::VR_Revolver_Chamber (r, c) == 2.0f;
			if (QI (t0))
			{
				qc::VR_Revolver_SetChamber (r, c, 0.0f);
			}
			c = c + 1.0f;
		}
	}
	r.set (&qfields::wi_rv, 0.0f);
	qc::VRSetEntWeaponClip (G->self, xHand, 0.0f);
s244631:
	qc::VR_Reload_AmmoChanged (G->self);
	Ent (h).set (&qfields::rvh_rod, G->time + 0.349999994f);
	qc::VR_RV_Sound (G->self, qk::CHAN_AUTO, qstr::vr_reload_ssg_eject_wav, 0.899999976f, 115.0f);
	qc::VR_Reload_Haptic (G->self, xHand, 0.0500000007f, 140.0f, 0.600000024f);
	// if(spent > 0) (propguns: the client's casings come out of the gun drawn in that hand: none for a gun not in it)
	if (spent > 0.0f && !qc::reloadFreeGunOnNow ())
	{
		// (blue, as the chambers' spent slugs)
		if (qveq (xPush, glm::vec3 (0.0f, 0.0f, 0.0f)))
		{
			ternary_77511 = 0.0f;
		}
		else
		{
			ternary_77511 = qk::QVR_CASING_PUSHED;
		}
		bi::ejectcasings (xHand, qk::QVR_CASING_SLUG, spent, 0.0199999996f, ternary_77511);
	}
	else if (spent > 0.0f)
	{
		// propguns2 (his VR note 2026-12-04 17:17: a revolver prop's ejector "the spent shells do not get ejected. Only
		// unspent shells"): out of that gun's swung-out cylinder where it is, as every client draws it
		const int pushed = qveq (xPush, glm::vec3 (0.0f)) ? 0 : 2; // (QVR_CASING_PUSHED, as above)
		qvr::server::sendEjectGun (Ent (qc::reloadFreeGunOnNow ()).ed (), 1, (int)spent, pushed, 0.0199999996f);
	}
	qc::VR_Revolver_Frame (self, xHand);
	at = G->vr_rv_port;
	t1 = qbi::vlen (at - ((self->handpos * float (xHand != qk::cVR_OffHand)) +
	                      (self->offhandpos * float (xHand == qk::cVR_OffHand)))) > 64.0f;
	if (QI (t1))
	{
		// (no load point reported: a bot's, a test's)
		at = (self->handpos * float (xHand != qk::cVR_OffHand)) + (self->offhandpos * float (xHand == qk::cVR_OffHand));
	}
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < live))
			break;
		a = (90.0f + (60.0f * i)) * 0.0174532998f;
		v6 = G->vr_rv_left * qbi::cos (a);
		v6 = at + ((v6 + (G->vr_rv_up * qbi::sin (a))) * 0.899999976f);
		from = v6 - (G->vr_rv_axis * 1.5f);
		s = qc::VR_Reload_MakeRound (0.0f, qk::AID_SHELLS, 1.0f, from, bi::vectoangles (G->vr_rv_axis)).ofs ();
		// (the blue slug, as in its chambers: vr_shell_live.mdl's skin 1)
		Ent (s).set (&qfields::skin, 1.0f);
		// (not back in by contact until it has left the cylinder)
		qc::VR_Reload_MarkFresh (Ent (s), G->self);
		// wpnany (his VR note vrtesthall_2026-12-03_01-10-30: "If I eject revolver shells that are not spent towards the
		// ammo pouch and they physically collide with the ammo pouch, they should be ... put back in the pouch"): an
		// unspent round thrown out goes back into his pouch when it meets it (VR_Reload_PouchCatchFrame), as a magazine.
		Ent (s).set (&qfields::vr_ammo_ejected_by, G->self);
		Ent (s).set (&qfields::vr_ammo_ejected_hand, xHand);
		if (qveq (xPush, glm::vec3 (0.0f, 0.0f, 0.0f)))
		{
			v10 = (self->handvel * float (xHand != qk::cVR_OffHand)) +
			      (self->offhandvel * float (xHand == qk::cVR_OffHand));
			v9 = (v10 * qc::VRMetersToUnits ()) + qc::VR_Reload_CarrierVel (G->self.ofs ()); // (+ the motion he carries)
			v9 = v9 - (G->vr_rv_axis * 40.0f);
			t3 = qbi::random () * 20.0f;
			v9 = v9 + (glm::vec3 (0.0f, 0.0f, 1.0f) * (20.0f + t3));
			F (OFS_RETURN) = qc::crandom ();
			v10 = G->vr_rv_left * F (OFS_RETURN);
			F (OFS_RETURN) = qc::crandom ();
			Ent (s).set (&qfields::velocity, v9 + ((v10 + (G->vr_rv_up * F (OFS_RETURN))) * 15.0f));
		}
		else
		{
			v9 = xPush * qc::VRMetersToUnits ();
			v9 = (v9 * qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_revolver_eject_impulse))) +
			     qc::VR_Reload_CarrierVel (G->self.ofs ());
			F (OFS_RETURN) = qc::crandom ();
			v10 = G->vr_rv_left * F (OFS_RETURN);
			F (OFS_RETURN) = qc::crandom ();
			Ent (s).set (&qfields::velocity, v9 + ((v10 + (G->vr_rv_up * F (OFS_RETURN))) * 4.0f));
		}
		G->vr_rv_ej_vel = E (s)->velocity;
		t3 = qc::crandom () * 300.0f;
		v9 = glm::vec3 (0.0f, 1.0f, 0.0f) * t3;
		t3 = qc::crandom () * 300.0f;
		v9 = v9 + (glm::vec3 (1.0f, 0.0f, 0.0f) * t3);
		Ent (s).set (&qfields::avelocity, v9);
		t3 = E (s)->flags - (float)((int)E (s)->flags & (int)qk::FL_ONGROUND);
		Ent (s).set (&qfields::flags, t3);
		i = i + 1.0f;
	}
	G->vr_rv_ej_spent = G->vr_rv_ej_spent + spent;
	G->vr_rv_ej_live = G->vr_rv_ej_live + live;
	G->vr_rv_lasthow = xHow;
	qc::VR_Reload_Log (
	    Str (Str (QI (bi::sprintf (qstr::the_revolver_hand_g_its_shells, xHand, xHow, spent, live).bits ()))));
}

// vr_revolver.qc:625
float VR_Revolver_EjectReady (Ent h)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Revolver_EjectReady);
	return !qbi::cvar_hget (G->cvarh_vr_revolver_spent_first) || (G->time >= E (h)->rvh_rod);
}

// vr_revolver.qc:632
float VR_Revolver_LoadInto (float xGunHand, Ent xRound, float xHeld)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Revolver_LoadInto);
	float ternary, t6;
	int ternary_77513;
	float xHand = (0.0f * (xGunHand != 0.0f)) + (xGunHand == 0.0f);
	int g_ = qc::VRGetEntWeaponInst (G->self, xGunHand).ofs ();
	if (!g_)
	{
		return 0.0f;
	}
	if (E (g_)->wi_rv_open != 0.0f)
	{
		QSETV (OFS_RETURN, qc::VR_Reload_RoundRef (xRound));
		ternary = qc::VR_Revolver_ChamberFor (game::self (), xGunHand, Ent (g_), QV (OFS_RETURN));
	}
	else
	{
		ternary = -1.0f;
	}
	float i = ternary;
	if (i < 0.0f)
	{
		if (!QI (E (xRound)->vr_ammo_full))
		{
			xRound.set (&qfields::vr_ammo_full, 1.0f);
			qc::VR_Reload_Haptic (G->self, xHeld != 0.0f ? xHand : xGunHand, 0.0599999987f, 40.0f, 0.600000024f);
			qc::VR_Reload_Sound (G->self,
			                     (xGunHand != 0.0f) + (qk::CHAN_WEAPON2 * (xGunHand == 0.0f)),
			                     qstr::vr_reload_blocked_wav,
			                     1.0f);
			qc::VR_Reload_Log (Str (E (g_)->wi_rv_open != 0.0f ? qstr::the_revolver_s_chambers_are_full.id ()
			                                                   : qstr::the_revolver_is_shut_swing_its.id ()));
		}
		return 0.0f;
	}
	qc::VR_Revolver_SetChamber (Ent (g_), i, 1.0f);
	float j = -1.0f;
	if ((E (xRound)->vr_ammo_count >= 2.0f) && bi::clientpref (G->self, G->cvarh_vr_revolver_shell_pairs))
	{
		j = qc::VR_Revolver_ChamberFor (game::self (), xGunHand, Ent (g_), qc::VR_Reload_RoundRef (xRound));
	}
	float n = 1.0f;
	if (j >= 0.0f)
	{
		qc::VR_Revolver_SetChamber (Ent (g_), j, 1.0f);
		n = 2.0f;
	}
	int rh = qc::VR_Revolver_Hand (G->self, xGunHand).ofs ();
	// (no spin from the swipe away after it, nor a push out: vr_revolver_spin_hold)
	if (rh)
	{
		Ent (rh).set (&qfields::rvh_loaded_at, G->time);
		Ent (rh).set (&qfields::rvh_held_at, G->time);
	}
	float clip = qc::VRGetEntWeaponClip (G->self, xGunHand);
	qc::VRSetEntWeaponClip (G->self, xGunHand, clip + n);
	xRound.set (&qfields::vr_ammo_count, E (xRound)->vr_ammo_count - n);
	qc::VR_Reload_AmmoChanged (G->self);
	qc::VR_Reload_ShellsIn (G->self, (xGunHand != 0.0f) + (qk::CHAN_WEAPON2 * (xGunHand == 0.0f)), n);
	if (xHeld != 0.0f)
	{
		// the shell pushed home
		qc::VR_Reload_Haptic (G->self, xHand, 0.0500000007f, 160.0f, 0.800000012f);
	}
	qc::VR_Reload_Haptic (G->self, xGunHand, 0.0599999987f, 80.0f, 0.600000024f);
	G->vr_rv_loaded = G->vr_rv_loaded + n;
	G->vr_rv_lastch = i;
	G->vr_rv_lastch2 = j;
	int ternary_77512 = n == 2.0f ? qstr::a_pair.id () : qstr::a_shell.id ();
	if (n == 2.0f)
	{
		t6 = bi::sprintf (qstr::and_g, j).bits ();
		ternary_77513 = QI (t6);
	}
	else
	{
		ternary_77513 = qstr::empty.id ();
	}
	int ternary_77514 = xHeld != 0.0f ? qstr::empty.id () : qstr::a_loose_one_by_contact.id ();
	t6 = qc::VR_Revolver_Desc (Ent (g_)).bits ();
	float t91 = qc::VR_AmmoUtil_GetAmmoCountByAmmoId (G->self, qk::AID_SHELLS);
	qc::VR_Reload_Log (Str (Str (QI (
	    bi::sprintf (qstr::s_into_the_revolver_s_chamber, ternary_77512, i, ternary_77513, xGunHand, ternary_77514, t6, t91)
	        .bits ()))));
	if (qc::VR_Revolver_Count (Ent (g_), 0.0f) == 0.0f)
	{
		qc::VR_Reload_Sound (G->self, qk::CHAN_AUTO, qstr::vr_reload_full_wav, 0.800000012f);
		qc::VR_Reload_Log (qstr::the_revolver_s_chambers_are_full_2);
	}
	if (n == 2.0f)
	{
		qc::VR_Reload_SetModel (xRound);
		bi::collectfx (xHand,
		               G->world,
		               qk::QVR_CFX_INTO_CHAMBER + j,
		               E (xRound)->modelindex,
		               E (xRound)->origin,
		               E (xRound)->angles);
	}
	if (E (xRound)->vr_ammo_count <= 0.0f)
	{
		// (into its hole)
		bi::collectfx (xHand,
		               xRound,
		               qk::QVR_CFX_INTO_CHAMBER + i,
		               E (xRound)->modelindex,
		               E (xRound)->origin,
		               E (xRound)->angles);
		if (xHeld != 0.0f)
		{
			qc::VR_Hand_Release (G->self, xHand, qstr::revolver);
			xRound.set (&qfields::carry_player, G->world);
		}
		bi::remove (xRound);
		return 1.0f;
	}
	// (a pair's other shell, still in the fingers)
	qc::VR_Reload_SetModel (xRound);
	bi::collectfx (xHand, G->world, qk::QVR_CFX_INTO_CHAMBER + i, E (xRound)->modelindex, E (xRound)->origin, E (xRound)->angles);
	return 0.0f;
}

// vr_revolver.qc:716
float VR_Revolver_FlickForce (float xRoll, float xAlong)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Revolver_FlickForce);
	float s = xRoll < 0.0f ? -1.0f : 1.0f;
	F (OFS_RETURN) = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_revolver_flick_hand_weight));
	F (OFS_PARM0) = 0.0f;
	F (OFS_PARM1) = xAlong * s;
	float t0 = F (OFS_RETURN);
	QCPP_BUILTIN (245039, 2, 58); // max
	float help = t0 * F (OFS_RETURN);
	return xRoll +
	       (s * qbi::min_ (qbi::fabs (xRoll) * qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_revolver_flick_hand_cap)), help));
}

// vr_revolver.qc:727
float VR_Revolver_FlickRate (Ent h, float xRate, float xDt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Revolver_FlickRate);
	float needO = qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_revolver_open_flick_speed));
	float needC = qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_revolver_close_flick_speed));
	float sus = qbi::min_ (1.0f, qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_revolver_flick_sustain)));
	float winO = qbi::cvar_hget (G->cvarh_vr_revolver_open_flick_time);
	float winC = qbi::cvar_hget (G->cvarh_vr_revolver_close_flick_time);
	if (xRate > (needO * sus))
	{
		QSETF (h, fld::rvh_fot, 245087, E (h)->rvh_fot + xDt);
		if ((winO > 0.0f) && (E (h)->rvh_fot > winO))
		{
			h.set (&qfields::rvh_fop, 0.0f);
			h.set (&qfields::rvh_fo, 0.0f);
			h.set (&qfields::rvh_fot, xDt);
		}
		h.set (&qfields::rvh_fo, E (h)->rvh_fo + (xRate * xDt));
		h.set (&qfields::rvh_fop, qbi::max_ (E (h)->rvh_fop, xRate));
	}
	else
	{
		h.set (&qfields::rvh_fot, 0.0f);
		h.set (&qfields::rvh_fop, 0.0f);
		h.set (&qfields::rvh_fo, 0.0f);
	}
	if ((0.0f - xRate) > (needC * sus))
	{
		QSETF (h, fld::rvh_fct, 245124, E (h)->rvh_fct + xDt);
		if ((winC > 0.0f) && (E (h)->rvh_fct > winC))
		{
			h.set (&qfields::rvh_fcp, 0.0f);
			h.set (&qfields::rvh_fc, 0.0f);
			h.set (&qfields::rvh_fct, xDt);
		}
		QSETF (h, fld::rvh_fc, 245141, E (h)->rvh_fc - (xRate * xDt));
		h.set (&qfields::rvh_fcp, qbi::max_ (E (h)->rvh_fcp, 0.0f - xRate));
	}
	else
	{
		h.set (&qfields::rvh_fct, 0.0f);
		h.set (&qfields::rvh_fcp, 0.0f);
		h.set (&qfields::rvh_fc, 0.0f);
	}
	if ((E (h)->rvh_fo >= qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_revolver_open_flick_angle))) &&
	    (E (h)->rvh_fop >= needO))
	{
		G->vr_rv_lasthow = game::Str (bi::sprintf (qstr::a_flick_0f_deg_at_0f, E (h)->rvh_fo, E (h)->rvh_fop).id ());
		h.set (&qfields::rvh_fot, 0.0f);
		h.set (&qfields::rvh_fop, 0.0f);
		h.set (&qfields::rvh_fo, 0.0f);
		return 1.0f;
	}
	if ((E (h)->rvh_fc >= qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_revolver_close_flick_angle))) &&
	    (E (h)->rvh_fcp >= needC))
	{
		G->vr_rv_lasthow = game::Str (bi::sprintf (qstr::a_flick_0f_deg_at_0f, E (h)->rvh_fc, E (h)->rvh_fcp).id ());
		h.set (&qfields::rvh_fct, 0.0f);
		h.set (&qfields::rvh_fcp, 0.0f);
		h.set (&qfields::rvh_fc, 0.0f);
		return -1.0f;
	}
	return 0.0f;
}

// vr_revolver.qc:781
float VR_Revolver_ArmShare (Ent h)
{
	const FnFrame frame (fnum::VR_Revolver_ArmShare);
	float ternary;
	float all = E (h)->rvh_arm + E (h)->rvh_wrist;
	if (all > 0.0f)
	{
		ternary = E (h)->rvh_arm / all;
		return ternary;
	}
	ternary = 0.0f;
	return ternary;
}

// vr_revolver.qc:792
float VR_Revolver_SwingGuard (Ent h, float xShare, float xBlowAgo)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Revolver_SwingGuard);
	float most = qbi::cvar_hget (G->cvarh_vr_revolver_open_flick_arm_share);
	if (most >= 1.0f)
	{
		return 0.0f;
	}
	float hold = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_revolver_open_swing_hold));
	if (xShare > most)
	{
		h.set (&qfields::rvh_swing, G->time);
		return 1.0f;
	}
	return ((E (h)->rvh_swing > 0.0f) && (G->time < (E (h)->rvh_swing + hold))) ||
	       ((xBlowAgo >= 0.0f) && (xBlowAgo < hold));
}

// vr_revolver.qc:815
float VR_Revolver_Flick (Ent self, Ent h, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Revolver_Flick);
	if (!QI (qc::VR_HandMotionTracked (self, xHand)))
	{
		h.set (&qfields::rvh_upok, 0.0f);
		G->vr_rv_turnrate = 0.0f;
		G->vr_rv_rollrate = 0.0f;
		h.set (&qfields::rvh_wrist, 0.0f);
		h.set (&qfields::rvh_arm, 0.0f);
		return qc::VR_Revolver_FlickRate (h, 0.0f, G->frametime);
	}
	bi::makevectors (
	    (self->handrot * float (xHand != qk::cVR_OffHand)) + (self->offhandrot * float (xHand == qk::cVR_OffHand)));
	glm::vec3 up = G->v_up;
	glm::vec3 side = xHand == qk::cVR_OffHand ? G->v_right : glm::vec3 (0.0f, 0.0f, 0.0f) - G->v_right;
	float roll = 0.0f;
	G->vr_rv_turnrate = 0.0f;
	if (E (h)->rvh_upok && (G->frametime > 0.0f))
	{
		float t1 = qdot (up, E (h)->rvh_side);
		float t2 = qdot (up, E (h)->rvh_up);
		t1 = bi::atan2 (t1, t2) * 57.2957802f;
		roll = t1 / G->frametime;
		G->vr_rv_turnrate = (qbi::max_ (qbi::vlen (up - E (h)->rvh_up), qbi::vlen (G->v_forward - E (h)->rvh_fwd)) *
		                     57.2957802f) /
		                    G->frametime;
	}
	h.set (&qfields::rvh_up, up);
	h.set (&qfields::rvh_side, side);
	h.set (&qfields::rvh_fwd, G->v_forward);
	h.set (&qfields::rvh_upok, 1.0f);
	G->vr_rv_rollrate = roll;
	if (qbi::fabs (G->vr_rv_rollrate) > qbi::fabs (G->vr_rv_rollmax))
	{
		G->vr_rv_rollmax = G->vr_rv_rollrate;
	}
	if ((qbi::cvar_hget (G->cvarh_vr_reload_debug) >= 2.0f) && (qbi::fabs (G->vr_rv_rollrate) > 60.0f))
	{
		bi::dprint (bi::sprintf (qstr::revolver_hand_g_s_wrist_rolls, xHand, G->vr_rv_rollrate));
	}
	glm::vec3 hv = (self->handvel * float (xHand != qk::cVR_OffHand)) +
	               (self->offhandvel * float (xHand == qk::cVR_OffHand));
	float lever = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_revolver_flick_wrist_lever));
	float span = qbi::cvar_hget (G->cvarh_vr_revolver_flick_motion_time);
	float keep = span > 0.0f ? qbi::max_ (0.0f, 1.0f - (G->frametime / span)) : 0.0f;
	h.set (&qfields::rvh_arm,
	       (E (h)->rvh_arm * keep) +
	           (qbi::max_ (0.0f, qbi::vlen (hv) - ((G->vr_rv_turnrate / 57.2957802f) * lever)) * G->frametime));
	h.set (&qfields::rvh_wrist, (E (h)->rvh_wrist * keep) + (((qbi::fabs (roll) / 57.2957802f) * lever) * G->frametime));
	float t90 = qc::VR_Revolver_FlickForce (G->vr_rv_rollrate, qdot (hv, side));
	return qc::VR_Revolver_FlickRate (h, t90, G->frametime);
}

// vr_revolver.qc:869
float VR_Revolver_PushStep (Ent h, float xSpeed, float xOff, float xTurn, float xDt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Revolver_PushStep);
	float turn = qbi::cvar_hget (G->cvarh_vr_revolver_eject_turn);
	float leak = qbi::max_ (0.0f,
	                        1.0f - (xDt / qbi::max_ (0.0199999996f, qbi::cvar_hget (G->cvarh_vr_revolver_eject_window))));
	h.set (&qfields::rvh_ejrun, E (h)->rvh_ejrun * leak);
	int t1 = QCPP_ADDRESS (h, fld::rvh_ejpeak, 245419);
	QCPP_STOREP (t1, QI (E (h)->rvh_ejpeak * leak));
	float t0 = xSpeed > 0.0f;
	if (QI (t0))
	{
		t1 = QI (xOff <= qbi::cvar_hget (G->cvarh_vr_revolver_eject_cone));
	}
	t0 = t0 && QF (t1);
	if (QI (t0))
	{
		t1 = QI ((turn <= 0.0f) || (xTurn <= turn));
	}
	if (t0 && QF (t1))
	{
		h.set (&qfields::rvh_ejrun, E (h)->rvh_ejrun + (xSpeed * xDt));
		h.set (&qfields::rvh_ejpeak, qbi::max_ (E (h)->rvh_ejpeak, xSpeed));
		t1 = QCPP_ADDRESS (h, fld::rvh_ejframes, 245445);
		QCPP_STOREP (t1, QI (E (h)->rvh_ejframes + 1.0f));
	}
	else if (xSpeed < 0.0f)
	{
		t1 = QI (xSpeed * xDt);
		h.set (&qfields::rvh_ejrun, qbi::max_ (0.0f, E (h)->rvh_ejrun + QF (t1)));
	}
	if (E (h)->rvh_ejrun < 0.00200000009f)
	{
		h.set (&qfields::rvh_ejframes, 0.0f);
	}
	t0 = E (h)->rvh_ejframes >= 2.0f;
	if (QI (t0))
	{
		t1 = QI (E (h)->rvh_ejpeak);
		t1 = QI (QF (t1) >= qbi::max_ (0.0500000007f, qbi::cvar_hget (G->cvarh_vr_revolver_eject_speed)));
	}
	t0 = t0 && QF (t1);
	if (QI (t0))
	{
		t1 = QI (E (h)->rvh_ejrun);
		t1 = QI (QF (t1) >= qbi::cvar_hget (G->cvarh_vr_revolver_eject_travel));
	}
	return t0 && QF (t1);
}

// vr_revolver.qc:898
float VR_Revolver_Push (Ent self, Ent h, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Revolver_Push);
	qc::VR_Revolver_Frame (self, xHand);
	G->vr_rv_push = (self->handvel * float (xHand != qk::cVR_OffHand)) +
	                (self->offhandvel * float (xHand == qk::cVR_OffHand));
	glm::vec3 way = glm::vec3 (0.0f, 0.0f, 0.0f) - G->vr_rv_axis;
	float speed = qdot (G->vr_rv_push, way);
	if (speed > G->vr_rv_pushmax)
	{
		G->vr_rv_pushmax = speed;
		G->vr_rv_pushturn = G->vr_rv_turnrate;
	}
	float off = bi::atan2 (qbi::vlen (G->vr_rv_push - (way * speed)), speed) * 57.2957802f;
	return qc::VR_Revolver_PushStep (h, speed, off, G->vr_rv_turnrate, G->frametime);
}

// vr_revolver.qc:915
void VR_Revolver_OtherHand (float xHand, Ent h, Ent r)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Revolver_OtherHand);
	const Ent self = game::self ();
	float ternary;
	float other = (0.0f * (xHand != qk::cVR_OffHand)) + (xHand == qk::cVR_OffHand);
	if (!QI (qc::VRIsHandEmpty (G->self, other)))
	{
		// (a shell in it: its swipe away after loading spins nothing, vr_revolver_spin_hold)
		h.set (&qfields::rvh_held_at, G->time);
		return;
	}
	if (!QI (qc::VR_Revolver_Frame (self, xHand)))
	{
		return;
	}
	glm::vec3 hp = (self->handpos * float (other != 0.0f)) + (self->offhandpos * float (other == 0.0f));
	// (m/s)
	glm::vec3 v9 = (self->handvel * float (other != 0.0f)) + (self->offhandvel * float (other == 0.0f));
	glm::vec3 rel = v9 - ((self->handvel * float (xHand != qk::cVR_OffHand)) +
	                      (self->offhandvel * float (xHand == qk::cVR_OffHand)));
	// vector tip = vr_rv_port + vr_rv_axis * (RV_ROD_TIP * RV_SCALE);
	glm::vec3 tip = G->vr_rv_port + (G->vr_rv_axis * 2.43899989f);
	float t5 = qbi::cvar_hget (G->cvarh_vr_revolver_eject_rod);
	float t6 = t5 != 0.0f;
	if (QI (t6))
	{
		F (OFS_RETURN) = qc::VR_Revolver_Count (r, 0.0f);
		t6 = F (OFS_RETURN) < qk::RV_CHAMBERS;
	}
	t5 = (t5 && t6) && qc::VR_Revolver_EjectReady (h);
	if (QI (t5))
	{
		t6 = qbi::vlen (hp - tip);
		t6 = t6 <= qbi::cvar_hget (G->cvarh_vr_revolver_eject_rod_reach);
	}
	t5 = t5 && t6;
	if (QI (t5))
	{
		t6 = qdot (rel, glm::vec3 (0.0f, 0.0f, 0.0f) - G->vr_rv_axis);
		t6 = t6 >= qbi::cvar_hget (G->cvarh_vr_revolver_eject_rod_speed);
	}
	if (t5 && t6)
	{
		bi::sprintf (qstr::the_ejector_rod_pushed_2f_m, qdot (rel, glm::vec3 (0.0f, 0.0f, 0.0f) - G->vr_rv_axis));
		qc::VR_Revolver_Eject (xHand, r, Str (Str (QI (F (OFS_RETURN)))), glm::vec3 (0.0f, 0.0f, 0.0f));
		return;
	}
	// float half = RV_CYL_LEN * 0.5 * RV_SCALE;
	float half = 0.99000001f;
	glm::vec3 mid = G->vr_rv_port + (G->vr_rv_axis * half);
	glm::vec3 d = hp - mid;
	float along = qdot (d, G->vr_rv_axis);
	glm::vec3 radial = d - (G->vr_rv_axis * along);
	float rr = qbi::vlen (radial);
	// float radius = RV_CYL_RADIUS * RV_SCALE;
	float radius = 1.01249993f;
	t5 = qbi::fabs (along) > (half + 1.0f);
	if (!QI (t5))
	{
		t6 = radius + qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_revolver_hand_reach));
		t6 = rr > t6;
	}
	if (t5 || t6)
	{
		return;
	}
	glm::vec3 home = qbi::normalize ((G->vr_rv_left * -0.136999995f) + (G->vr_rv_up * 0.99000001f));
	t5 = qbi::cvar_hget (G->cvarh_vr_revolver_close_push);
	t6 = t5 != 0.0f;
	if (QI (t6))
	{
		t6 = qdot (rel, home);
		t6 = t6 >= qbi::cvar_hget (G->cvarh_vr_revolver_close_push_speed);
	}
	if ((t5 && t6) && qdot (d, home) < 0.0f)
	{
		bi::sprintf (qstr::a_push_from_below_2f_m, qdot (rel, home));
		qc::VR_Revolver_Close (xHand, r, Str (Str (QI (F (OFS_RETURN)))));
		return;
	}
	if ((!qbi::cvar_hget (G->cvarh_vr_revolver_spin) || (rr < 0.100000001f)) || G->time < (E (h)->rvh_spun + 0.200000003f))
	{
		return;
	}
	// (a turn's way there, right-handed about the axis in the world)
	glm::vec3 t = qc::VR_Cross (G->vr_rv_axis, radial * (1.0f / rr));
	float vt = qdot (rel, t);
	if (qbi::fabs (vt) < qbi::cvar_hget (G->cvarh_vr_revolver_spin_speed))
	{
		return;
	}
	if (G->time < (E (h)->rvh_held_at + qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_revolver_spin_hold))))
	{
		if (G->time > (G->vr_rv_spinrefused + 0.5f))
		{
			qc::VR_Reload_Log (Str (Str (QI (bi::sprintf (qstr::the_revolver_s_cylinder_a_swipe, vt).bits ()))));
		}
		G->vr_rv_spinrefused = G->time;
		G->vr_rv_refusals = G->vr_rv_refusals + 1.0f;
		return;
	}
	h.set (&qfields::rvh_spun, G->time);
	// (the model's own sense: mirrored in the off hand)
	if (xHand == qk::cVR_OffHand && !qc::reloadFreeGunOnNow ()) // (propguns: a prop's own sense, not mirrored)
	{
		ternary = -1.0f;
	}
	else
	{
		ternary = 1.0f;
	}
	float sense = ternary;
	t5 = vt * qc::VRMetersToUnits ();
	float w = (((t5 / radius) * 57.2957802f) * qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_revolver_spin_mult))) * sense;
	float most = qbi::max_ (60.0f, qbi::cvar_hget (G->cvarh_vr_revolver_spin_max));
	r.set (&qfields::wi_rv_spin, qbi::max_ (0.0f - most, qbi::min_ (most, E (r)->wi_rv_spin + w)));
	qc::VR_RV_Sound (G->self, qk::CHAN_AUTO, qstr::vr_gadget_click_on_wav, 0.5f, 70.0f);
	qc::VR_Reload_Haptic (G->self, other, 0.0399999991f, 200.0f, 0.400000006f);
	qc::VR_Reload_Log (Str (Str (QI (bi::sprintf (qstr::the_revolver_s_cylinder_spun_a, vt, E (r)->wi_rv_spin).bits ()))));
}

// vr_revolver.qc:989
void VR_Revolver_SpinStep (Ent self, Ent r)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Revolver_SpinStep);
	float step;
	if (!QI (E (r)->wi_rv_open))
	{
		r.set (&qfields::wi_rv_spin, 0.0f);
		// r.wi_rv_ofs = 0; closed, a line-up's turn (VR_Revolver_LineUp) winds down to 0 at a half turn each
		// vr_revolver_lineup_turn_time seconds: the drawn cylinder turns, it doesn't snap
		const float ofs = E (r)->wi_rv_ofs;
		const float half = qvr::vr_revolver_lineup_turn_time.value;
		const float step = half > 0.0f ? 180.0f / half * G->frametime : 360.0f;
		if (ofs != 0.0f)
		{
			const float left = qbi::fabs (ofs) <= step ? 0.0f : ofs - (ofs > 0.0f ? step : -step);
			r.set (&qfields::wi_rv_ofs, left);
			Con_DPrintf ("revolver: line-up turn: %.1f deg to go\n", left); // (rvinterrupt_check.py: the steps)
		}
		return;
	}
	if ((E (r)->wi_rv_spin == 0.0f) && (E (r)->wi_rv_ofs == 0.0f))
	{
		return;
	}
	float w = E (r)->wi_rv_spin;
	float slow = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_revolver_spin_friction)) * G->frametime;
	w = w > 0.0f ? qbi::max_ (0.0f, w - slow) : qbi::min_ (0.0f, w + slow);
	if (qbi::fabs (w) < 90.0f)
	{
		w = 0.0f;
		step = 240.0f * G->frametime;
		if (qbi::fabs (E (r)->wi_rv_ofs) <= step)
		{
			r.set (&qfields::wi_rv_ofs, 0.0f);
			qc::sound (self, qk::CHAN_AUTO, qstr::gunclick_wav, 0.400000006f, qk::ATTN_NORM);
		}
		else
		{
			r.set (&qfields::wi_rv_ofs, E (r)->wi_rv_ofs - (step * (E (r)->wi_rv_ofs > 0.0f ? 1.0f : -1.0f)));
		}
	}
	r.set (&qfields::wi_rv_ofs, E (r)->wi_rv_ofs + (w * G->frametime));
	while (frame.turn () && (E (r)->wi_rv_ofs > 30.0f))
	{
		r.set (&qfields::wi_rv_ofs, E (r)->wi_rv_ofs - 60.0f);
		r.set (&qfields::wi_rv_at, qc::VR_RV_Wrap (E (r)->wi_rv_at - 1.0f));
	}
	while (frame.turn () && (E (r)->wi_rv_ofs < -30.0f))
	{
		r.set (&qfields::wi_rv_ofs, E (r)->wi_rv_ofs + 60.0f);
		r.set (&qfields::wi_rv_at, qc::VR_RV_Wrap (E (r)->wi_rv_at + 1.0f));
	}
	r.set (&qfields::wi_rv_spin, w);
}

// vr_revolver.qc:1034
void VR_Revolver_ReloadFrame (float xHand, Ent h, Ent r)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Revolver_ReloadFrame);
	const Ent self = game::self ();
	float t9 = F (77517); // (read before written on a path: the VM's slot)
	float sec = !(!(float)((int)self->vrbits0 & (int)(xHand == qk::cVR_MainHand ? qk::QVR_VRBITS0_MAINHAND_SECONDARY
	                                                                            : qk::QVR_VRBITS0_OFFHAND_SECONDARY)));
	float secEdge = sec && !E (h)->rvh_sec;
	h.set (&qfields::rvh_sec, sec);
	float flick = qc::VR_Revolver_Flick (self, h, xHand);
	if (!((!(float)((int)self->vrbits0 & (int)qk::QVR_VRBITS0_2H_AIMING)) != 0.0f))
	{
		// (both hands on it: the wrist's roll is the aim's)
		flick = 0.0f;
	}
	float blowAgo = self->vr_blow_time > 0.0f ? G->time - self->vr_blow_time : -1.0f;
	G->vr_rv_armshare = qc::VR_Revolver_ArmShare (h);
	float t5 = (flick > 0.0f) && !E (r)->wi_rv_open;
	if (QI (t5))
	{
		F (OFS_RETURN) = qc::VR_Revolver_SwingGuard (h, G->vr_rv_armshare, blowAgo);
	}
	if (t5 && F (OFS_RETURN))
	{
		if (qbi::cvar_hget (G->cvarh_vr_reload_debug) != 0.0f)
		{
			t5 = qbi::cvar_hget (G->cvarh_vr_revolver_open_flick_arm_share);
			F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_revolver_open_swing_hold);
			bi::dprint (bi::sprintf (qstr::revolver_s_refused_a_melee_swing,
			                         G->vr_rv_lasthow,
			                         G->vr_rv_armshare,
			                         E (h)->rvh_arm,
			                         E (h)->rvh_wrist,
			                         t5,
			                         F (OFS_RETURN)));
		}
		G->vr_rv_swingrefused = G->vr_rv_swingrefused + 1.0f;
		flick = 0.0f;
	}
	else
	{
		if ((flick > 0.0f) && !E (r)->wi_rv_open)
		{
			G->vr_rv_lasthow = game::Str (
			    bi::sprintf (qstr::s_the_arm_s_share_2f, G->vr_rv_lasthow, G->vr_rv_armshare).id ());
		}
	}
	if ((G->time < (E (h)->rvh_toggled + 0.300000012f)) || (E (h)->rvh_fire_at > 0.0f))
	{
		// (just swung out or home; firing)
		return;
	}
	if (!QI (E (r)->wi_rv_open))
	{
		if (secEdge != 0.0f)
		{
			F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_revolver_open_button);
		}
		if (secEdge && F (OFS_RETURN))
		{
			qc::VR_Revolver_Open (xHand, r, qstr::the_eject_button);
			return;
		}
		if ((flick > 0.0f) && qbi::cvar_hget (G->cvarh_vr_revolver_open_flick))
		{
			qc::VR_Revolver_Open (xHand, r, G->vr_rv_lasthow);
		}
		return;
	}
	if (secEdge != 0.0f)
	{
		if (qbi::cvar_hget (G->cvarh_vr_revolver_close_button) != 0.0f)
		{
			qc::VR_Revolver_Close (xHand, r, qstr::the_button);
			return;
		}
		qc::VR_Revolver_Eject (xHand, r, qstr::the_eject_button, glm::vec3 (0.0f, 0.0f, 0.0f));
		return;
	}
	if (flick < 0.0f)
	{
		qc::VR_Revolver_Close (xHand, r, G->vr_rv_lasthow);
		return;
	}
	t5 = qc::VR_Revolver_Push (self, h, xHand);
	float t6 = t5 != 0.0f;
	if (QI (t6))
	{
		F (OFS_RETURN) = qc::VR_Revolver_Count (r, 0.0f);
		t6 = F (OFS_RETURN) < qk::RV_CHAMBERS;
	}
	t5 = t5 && t6;
	if (QI (t5))
	{
		t9 = !(!(!(float)((int)self->vrbits0 & (int)qk::QVR_VRBITS0_2H_AIMING)));
	}
	t5 = (t5 && t9) && qc::VR_Revolver_EjectReady (h);
	if (QI (t5))
	{
		t9 = E (h)->rvh_loaded_at;
		t9 = t9 + qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_revolver_spin_hold));
		t9 = G->time >= t9;
	}
	if (t5 && t9)
	{
		bi::sprintf (qstr::a_push_of_the_hand_2f, E (h)->rvh_ejpeak, E (h)->rvh_ejrun * 100.0f);
		qc::VR_Revolver_Eject (xHand, r, Str (Str (QI (F (OFS_RETURN)))), G->vr_rv_push);
		h.set (&qfields::rvh_ejframes, 0.0f);
		h.set (&qfields::rvh_ejpeak, 0.0f);
		h.set (&qfields::rvh_ejrun, 0.0f);
	}
	qc::VR_Revolver_OtherHand (xHand, h, r);
}

// vr_revolver.qc:1108
void VR_Revolver_HandFrame (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Revolver_HandFrame);
	float t13;
	int ternary_77504;
	float w = (E (G->self)->weapon * (xHand != qk::cVR_OffHand)) + (E (G->self)->weapon2 * (xHand == qk::cVR_OffHand));
	int h = xHand == qk::cVR_OffHand ? E (G->self)->vr_rv_h2.ofs () : E (G->self)->vr_rv_h.ofs ();
	if (w == WID_REVOLVER)
	{
		float t4 = qc::VRGetEntWeaponInst (G->self, xHand).bits ();
		ternary_77504 = QI (t4);
	}
	else
	{
		ternary_77504 = G->world.ofs ();
	}
	int r = ternary_77504;
	// wpnstate (his VR note vrtesthall_2026-12-02_17-38-46: an embedded revolver opened, let go: "the cylinder will
	// automatically and suddenly reset to this closed position so it doesn't retain its state"): a revolver that leaves
	// the hand (let go where it is stuck, dropped, holstered, thrown) keeps its cylinder as it is. Its state is its
	// record's (.wi_rv*, docs/vr-port/WEAPON_STATE.md), never the hand's: this used to swing it home here.
	if (h)
	{
		Ent (h).set (&qfields::rvh_inst, Ent (r));
	}
	if ((w != WID_REVOLVER) || QCPP_ENOT (r))
	{
		if (h)
		{
			Ent (h).set (&qfields::rvh_rearm, 0.0f);
			Ent (h).set (&qfields::rvh_fire_at, 0.0f);
			Ent (h).set (&qfields::rvh_smoke, 0.0f);
		}
		if (xHand == qk::cVR_OffHand)
		{
			game::self ().set (&qfields::vr_rv_hud2, 0.0f);
			return;
		}
		// if(xHand == cVR_OffHand) { self.vr_rv_hud2 = 0; } else { self.vr_rv_hud = 0; }
		game::self ().set (&qfields::vr_rv_hud, 0.0f);
		return;
	}
	h = qc::VR_Revolver_Hand (G->self, xHand).ofs ();
	Ent (h).set (&qfields::rvh_inst, Ent (r));
	if (!QI ((E (G->self)->button0 * (xHand != qk::cVR_OffHand)) + (E (G->self)->button3 * (xHand == qk::cVR_OffHand))))
	{
		Ent (h).set (&qfields::rvh_rearm, 0.0f);
	}
	float reloads = qc::VRIsWeaponReloadingEnabledFor (game::self (), G->self, xHand);
	qc::VR_Revolver_Sync (Ent (r),
	                      reloads != 0.0f ? qc::VRGetEntWeaponClip (G->self, xHand)
	                                      : qc::getCurrentAmmoCount (game::self (), xHand));
	if (E (h)->rvh_fire_at > 0.0f && G->time >= E (h)->rvh_fire_at)
	{
		qc::VR_Revolver_Fall (xHand);
	}
	if (E (G->self)->ishuman && (E (G->self)->health > 0.0f) && qc::VR_Reload_ManualInHand (G->self, xHand))
	{
		if (!QI (qc::VR_FlatPlay (G->self)))
		{
			qc::VR_Revolver_ReloadFrame (xHand, Ent (h), Ent (r));
		}
	}
	else
	{
		float t8 = E (r)->wi_rv_open;
		float t9 = (t8 != 0.0f) && !qc::VR_FlatReload_Busy (G->self, xHand);
		if (t8 && t9 && (E (G->self)->vr_fprl_closeh != (xHand + 1.0f)) &&
		    !(qc::VR_FlatReload_RevolverOpens (game::self (), xHand) && (qc::VRGetEntWeaponClip (G->self, xHand) <= 0.0f)))
		{
			qc::VR_Revolver_Home (Ent (r));
		}
	}
	qc::VR_Revolver_SpinStep (game::self (), Ent (r));
	float fr = 0.0f;
	if (E (h)->rvh_fire_at > 0.0f)
	{
		fr = 1.0f;
	}
	else
	{
		t13 = E (G->self)->button3 * (xHand == qk::cVR_OffHand);
		if ((E (G->self)->button0 * (xHand != qk::cVR_OffHand)) + t13 && (E (h)->rvh_shot_at > 0.0f) &&
		    (G->time >= E (h)->rvh_shot_at))
		{
			fr = 2.0f;
		}
	}
	qc::VRSetWeaponFrame (game::self (), xHand, fr);
	if ((E (h)->rvh_smoke > 0.0f) && (G->time >= E (h)->rvh_smoke))
	{
		if (qbi::cvar_hget (G->cvarh_vr_revolver_smoke) > 0.0f)
		{
			glm::vec3 v3 = (E (G->self)->muzzlepos * float (xHand != qk::cVR_OffHand)) +
			               (E (G->self)->offmuzzlepos * float (xHand == qk::cVR_OffHand));
			bi::particle2 (v3,
			               glm::vec3 (0.0f, 0.0f, 0.0f),
			               qk::QVR_PARTICLE_PRESET_SMOKE,
			               qbi::rint (3.0f * qbi::cvar_hget (G->cvarh_vr_revolver_smoke)));
		}
		Ent (h).set (&qfields::rvh_smoke, 0.0f);
	}
	t13 = E (r)->wi_rv;
	t13 = t13 + (E (r)->wi_rv_open != 0.0f ? 4096.0f : 0.0f);
	float hud = ((t13 + (G->time < E (h)->rvh_rod ? 8192.0f : 0.0f)) + (16384.0f * E (r)->wi_rv_at)) + 131072.0f;
	if (xHand == qk::cVR_OffHand)
	{
		game::self ().set (&qfields::vr_rv_hud2, hud);
		float t91 = qc::VR_Revolver_CylAngle (Ent (r));
		game::self ().set (&qfields::vr_rv_cyl2, t91);
		return;
	}
	game::self ().set (&qfields::vr_rv_hud, hud);
	float t92 = qc::VR_Revolver_CylAngle (Ent (r));
	game::self ().set (&qfields::vr_rv_cyl, t92);
}

// vr_revolver.qc:1198
void VR_Revolver_PlayerFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Revolver_PlayerFrame);
	qc::VR_PropFire_With (qk::cVR_MainHand, game::Fn (fnum::VR_Revolver_HandFrame));
	qc::VR_PropFire_With (qk::cVR_OffHand, game::Fn (fnum::VR_Revolver_HandFrame));
}

/*QUAKED weapon_revolver (0 .5 .8) (-16 -16 0) (16 16 32)
Quake VR's heavy revolver: one-handed, double action, six chambers of your shells fired as slugs. Picked up as the other
weapons are (with 12 shells); its own model lies there (no classic pickup model).
*/
// vr_revolver.qc:1208
void weapon_revolver (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::weapon_revolver);
	qc::impl_weapon_item (self, qstr::progs_v_revolver_mdl, WID_REVOLVER);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
